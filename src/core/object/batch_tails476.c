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

static void frame_out(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }
static void frame_s0_out(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}
static void tail_s0_s1(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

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

void f_088E376C(Cpu *c); void f_0887C4CC(Cpu *c); void f_088D34F4(Cpu *c); void f_08837098(Cpu *c);
void f_088616EC(Cpu *c); void f_08822EAC(Cpu *c);

/* (key, slot): the order list of 0x08A2B594 (four slots, -1 empty, bit 0x80 locked): key 2 swaps the
 * slot with the nearest free entry before it, key 1 with the nearest after it (both only when the slot
 * and its partner slot ^ 1 are set); other keys lock the slot (bit 0x80) with sound 0x39 when bit 0x80
 * of the key and 0x088E376C allow (s0, s1 and ra kept at +16). */
SFA_FUNC(088A0EA8, order_list_key) {
    const uint32_t base = 0x08A2B594u;
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = ARG(0) & 0xFFFF;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = (uint32_t)(int32_t)(int8_t)c->r[5];
    ARG(0) = 2;
    *W(c->r[29] + 24) = c->r[31];
    if (c->r[17] == 2 || c->r[17] == 1) {
        int up = c->r[17] == 2;
        c->r[7] = up ? c->r[16] - 1 : c->r[16] + 1;
        if (up ? (int32_t)c->r[7] >= 0 : (int32_t)c->r[7] < 4) {
            c->r[6] = base;
            c->r[5] = c->r[16] + c->r[6];
            ARG(0) = (uint32_t)S8(c->r[5]);
            c->r[8] = c->r[16] ^ 1;
            if ((int32_t)ARG(0) >= 0) {
                c->r[8] = (uint32_t)S8(c->r[8] + c->r[6]);
                c->r[16] = 0xFFFFFFFFu;
                c->r[7] <<= 24;
                if (c->r[8] != c->r[16]) {
                    c->r[7] = (uint32_t)((int32_t)c->r[7] >> 24);
                    int found = 0;
                    for (;;) {
                        c->r[9] = c->r[7] + c->r[6];
                        c->r[8] = (uint32_t)S8(c->r[9]);
                        if ((int32_t)c->r[8] >= 0 || c->r[8] == c->r[16]) { found = 1; break; }
                        c->r[7] = (uint32_t)(int32_t)(int8_t)(up ? c->r[7] - 1 : c->r[7] + 1);
                        if (up ? (int32_t)c->r[7] < 0 : !((int32_t)c->r[7] < 4)) break;
                    }
                    if (up) {
                        if (found && (int32_t)c->r[7] >= 0) {
                            *B(c->r[5]) = (uint8_t)c->r[8];
                            *B(c->r[9]) = (uint8_t)ARG(0);
                        }
                    } else {
                        c->r[8] = (int32_t)c->r[7] < 4;
                        c->r[6] = c->r[7] + c->r[6];
                        if (c->r[8] != 0) {
                            c->r[7] = (uint32_t)S8(c->r[6]);
                            *B(c->r[5]) = (uint8_t)c->r[7];
                            *B(c->r[6]) = (uint8_t)ARG(0);
                        }
                    }
                }
            }
        } else {
            c->r[6] = 0x08A30000u;
        }
    } else {
        c->r[31] = 0x088A0FE4u; f_088E376C(c);
        ARG(0) = c->r[17] & 0x80;
        if (c->r[2] != 0 && ARG(0) != 0) {
            c->r[5] = c->r[16] + base;
            ARG(0) = (uint32_t)S8(c->r[5]);
            int set = (int32_t)ARG(0) >= 0;
            ARG(0) |= 0x80;
            if (set) {
                *B(c->r[5]) = (uint8_t)ARG(0);
                ARG(0) = 0; c->r[5] = 0x39; c->r[6] = 0xC0;
                c->r[31] = 0x088A101Cu; f_0887C4CC(c);
            }
        }
    }
    tail_s0_s1(c);
}

/* (fighter): the next step, +310 set; rising, a push by +194 (0x10000, 0x18000, 0x20000) on +96 the way
 * it runs (the facing when still) and +108 -0x2000 from 41 up; 0x088D34F4 (4), 0x08837098; then by
 * +194: 0 drops (+828 0x7F, speeds 0 but +100 -0x30000, step 0x15), 1 and 2 are steps 0x1C and 0x1D
 * with +828 2; +262 set. */
SFA_FUNC(089CAAF8, jump_kick_by_194) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 1;
    c->r[6] = *W(c->r[16] + 100);
    *B(c->r[16] + 310) = 1;
    c->r[5] = 0;
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = *W(c->r[16] + 96);
    if ((int32_t)c->r[6] >= 0) {
        c->r[7] = (int32_t)((uint32_t)S16(c->r[16] + 22) - (uint32_t)S16(c->r[16] + 132)) < 41;
        if (c->r[7] == 0) *W(c->r[16] + 108) = 0xFFFFE000u;
        int32_t k = (int32_t)S8(c->r[16] + 194);
        c->r[6] = (uint32_t)k;
        if (k == 0) c->r[5] = 0x10000;
        else if (k == 1) c->r[5] = 0x18000;
        else if (k == 2) c->r[5] = 0x20000;
    }
    if (ARG(0) == 0) ARG(0) = *B(c->r[16] + 11) != 0 ? ARG(0) + c->r[5] : ARG(0) - c->r[5];
    else ARG(0) = (int32_t)ARG(0) >= 0 ? ARG(0) + c->r[5] : ARG(0) - c->r[5];
    *W(c->r[16] + 96) = ARG(0);
    *W(c->r[16] + 104) = 0;
    ARG(0) = c->r[16]; c->r[5] = 4;
    c->r[31] = 0x089CABD4u; f_088D34F4(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089CABDCu; f_08837098(c);
    int32_t k = (int32_t)S8(c->r[16] + 194);
    c->r[6] = (uint32_t)k;
    if (k == 0) {
        *W(c->r[16] + 828) = 0x7F;
        *W(c->r[16] + 96) = 0;
        *W(c->r[16] + 104) = 0;
        *W(c->r[16] + 100) = 0xFFFD0000u;
        *W(c->r[16] + 108) = 0;
        ARG(0) = c->r[16]; c->r[5] = 0x15;
        c->r[31] = 0x089CAC14u; f_088616EC(c);
    } else if (k == 1 || k == 2) {
        *W(c->r[16] + 828) = 2;
        ARG(0) = c->r[16]; c->r[5] = k == 1 ? 0x1C : 0x1D;
        c->r[31] = k == 1 ? 0x089CAC4Cu : 0x089CAC64u; f_088616EC(c);
    } else {
        ARG(0) = k < 0 ? 0x7F : 2;
    }
    *B(c->r[16] + 262) = (uint8_t)c->r[17];
    tail_s0_s1(c);
}

/* (object): +82 from +138 and a 0x4B object of kind 0x35 off it (+112/+114 its offset) copied from it
 * (facing, +12 1, +24, +13 from +137, +118..+120, +80, +136..+138, +73 0xA, +116 0x14, shown, +86, +148)
 * with its offset and speeds from the +136 row of 0x08AB6948. */
SFA_FUNC(089D8EF4, spawn_4b_by_136) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = (uint32_t)S8(c->r[16] + 138);
    *H(c->r[16] + 82) = (uint16_t)c->r[5];
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = 0x4B; c->r[5] = 0x35;
    c->r[31] = 0x089D8F20u; f_08822EAC(c);
    ARG(0) = c->r[2];
    if (ARG(0) != 0) {
        uint32_t o = ARG(0), s = c->r[16];
        *H(o + 18) = (uint16_t)((uint32_t)S16(s + 18) + (uint32_t)S16(s + 112));
        *H(o + 22) = (uint16_t)((uint32_t)S16(s + 22) + (uint32_t)S16(s + 114));
        *B(o + 11) = *B(s + 11);
        *B(o + 12) = 1;
        *H(o + 24) = *H(s + 24);
        *B(o + 13) = (uint8_t)S8(s + 137);
        *B(o + 118) = *B(s + 118);
        *B(o + 119) = *B(s + 119);
        *B(o + 120) = *B(s + 120);
        *B(o + 80) = (uint8_t)S8(s + 80);
        *B(o + 136) = (uint8_t)S8(s + 136);
        *B(o + 137) = (uint8_t)S8(s + 137);
        *B(o + 138) = (uint8_t)S8(s + 138);
        *B(o + 73) = 0xA;
        *B(o + 116) = 0x14;
        c->r[6] = 0x08AB6948u;
        c->r[7] = 0x14;
        uint32_t row = ((uint32_t)S8(s + 136) << 4) + c->r[6];
        *H(o + 112) = (uint16_t)*W(row);
        row = ((uint32_t)S8(s + 136) << 4) + c->r[6];
        *H(o + 114) = (uint16_t)*W(row + 4);
        row = ((uint32_t)S8(s + 136) << 4) + c->r[6];
        *W(o + 96) = *W(row + 8);
        row = ((uint32_t)S8(s + 136) << 4) + c->r[6];
        c->r[5] = *W(row + 12);
        *W(o + 108) = 0;
        *W(o + 100) = c->r[5];
        *W(o + 104) = 0;
        *B(o + 9) = 1;
        *H(o + 86) = *H(s + 86);
        c->r[5] = *W(s + 148);
        *W(o + 148) = c->r[5];
    }
    frame_s0_out(c);
}

void f_08822B88(Cpu *c); void f_08848654(Cpu *c);

/* (): r2 the character of the chosen side: the sides of 0x08A17F88 without +373 sorted by their +775
 * slot (0, 1, 2), the slot picked by +5 of 0x0950FF40 in mode 0xD of 0x08E75910 (+114), else by the
 * lowest of bits 1, 2, 4 of its +89 (side 0 otherwise); its +338. */
SFA_FUNC(088356E8, chosen_side_character) {
    c->r[4] = 0x08A17F88u;
    c->r[11] = 0x08E75910u;
    c->r[8] = 0; c->r[7] = 0; c->r[6] = 0; c->r[5] = 0;
    c->r[13] = 0;
    c->r[10] = 1;
    c->r[9] = 2;
    c->r[12] = c->r[4];
    c->r[2] = (uint32_t)S8(c->r[11] + 114);
    do {
        c->r[3] = *W(c->r[12]);
        c->r[14] = (uint32_t)S8(c->r[3] + 373);
        if ((int32_t)c->r[14] <= 0) {
            c->r[3] = (uint32_t)S8(c->r[3] + 775);
            if (c->r[3] == 0) c->r[7] = (uint32_t)(int32_t)(int8_t)c->r[13];
            if (c->r[3] == c->r[10]) c->r[6] = (uint32_t)(int32_t)(int8_t)c->r[13];
            if (c->r[3] == c->r[9]) c->r[5] = (uint32_t)(int32_t)(int8_t)c->r[13];
        }
        c->r[13] += 1;
        c->r[3] = (int32_t)c->r[13] < 4;
        c->r[12] += 4;
    } while (c->r[3] != 0);
    c->r[3] = 0xD;
    if (c->r[2] == c->r[3]) {
        c->r[11] = *B(0x0950FF40u + 5);
        if (c->r[11] == 0) c->r[8] = c->r[7];
        else if (c->r[11] == c->r[10]) c->r[8] = c->r[6];
        else if (c->r[11] == c->r[9]) c->r[8] = c->r[5];
    } else {
        c->r[11] = (uint32_t)S8(c->r[11] + 89);
        c->r[9] = c->r[11] & 1;
        if (c->r[9] != 0) c->r[8] = c->r[7];
        else {
            c->r[7] = c->r[11] & 2;
            if (c->r[7] != 0) c->r[8] = c->r[6];
            else {
                c->r[6] = c->r[11] & 4;
                if (c->r[6] != 0) c->r[8] = c->r[5];
            }
        }
    }
    c->r[5] = c->r[8] << 2;
    ARG(0) = *W(c->r[5] + c->r[4]);
    c->r[2] = (uint32_t)S8(ARG(0) + 338);
}

/* (tail, a0 a choice, a1 the picked item, s0 the menu): item 8 is 0x08822B88 with +10 of 0x0950FF40
 * set and page 8; others as 0x08848AC4 (batch 473): pages for items 4 (2, +22 clear, +27 from +48 of
 * 0x08E75910), 1 (5, +23 set), a0 (3), 7 (6, +3 set) and 3 (9, +22 clear), each with sound 0x39; then
 * 0x08848654 (0x08A134E8, 9) and s0, s1 and ra back from +16 and the 0x20 frame gone. */
SFA_FUNC(08848A78, menu_pick_tail_8) {
    static const uint32_t ra[6] = { 0x08848ABCu, 0x08848B04u, 0x08848B40u, 0x08848B70u, 0x08848BA8u, 0x08848BE0u };
    static const uint8_t page[6] = { 8, 2, 5, 3, 6, 9 };
    int k = -1;
    if (c->r[5] == 8) {
        c->r[31] = 0x08848A8Cu; f_08822B88(c);
        *B(0x0950FF40u + 10) = 1;
        k = 0;
    } else if (c->r[5] == 4) k = 1;
    else if (c->r[5] == 1) k = 2;
    else if (c->r[5] == ARG(0)) k = 3;
    else if (c->r[5] == 7) k = 4;
    else if (c->r[5] == 3) k = 5;
    c->r[6] = 1;
    if (k >= 0) {
        *B(c->r[16] + 1) = page[k];
        *B(c->r[16] + 2) = 0;
        *B(c->r[16] + 3) = k == 4 ? 1 : 0;
        if (k == 1 || k == 5) *B(c->r[16] + 22) = 0;
        if (k == 1) *B(c->r[16] + 27) = (uint8_t)S8(0x08E75910u + 48);
        if (k == 2) *B(c->r[16] + 23) = 1;
        ARG(0) = 6; c->r[5] = 0x39; c->r[6] = 0xC0;
        c->r[31] = ra[k]; f_0887C4CC(c);
    }
    ARG(0) = 0x08A134E8u; c->r[5] = 9;
    c->r[31] = 0x08848BF0u; f_08848654(c);
    tail_s0_s1(c);
}

/* The step of a scroll layer: its +10/+11 speed (signed by +10) added to the half and, unless +1, wrapped
 * into the screen by span (adding span below lo, taking it off from top on); the half kept to 10 bits. */
static void scroll_wrap(Cpu *c, uint32_t at, int32_t lo_add, int32_t top, uint32_t span) {
    c->r[7] = (uint32_t)S8(ARG(0) + 10);
    c->r[6] = *B(ARG(0) + 11);
    if ((int32_t)c->r[7] < 0) c->r[6] = (uint32_t)(int32_t)(int16_t)(0 - c->r[6]);
    else c->r[6] = (uint32_t)(int32_t)(int16_t)(c->r[6] & 0xFF);
    c->r[7] = (uint32_t)S16(ARG(0) + at);
    c->r[8] = *B(ARG(0) + 1);
    c->r[6] = (uint32_t)(int32_t)(int16_t)(c->r[6] + c->r[7]);
    if (c->r[8] == 0) {
        if ((int32_t)c->r[6] < lo_add) c->r[6] += span;
        c->r[7] = (uint32_t)(int32_t)(int16_t)c->r[6];
        c->r[6] = c->r[7];
        c->r[8] = (int32_t)c->r[6] < top;
        if (c->r[8] == 0) c->r[6] = (uint32_t)(int32_t)(int16_t)(c->r[7] - span);
    }
    c->r[6] &= 0x3FF;
    *H(ARG(0) + at) = (uint16_t)c->r[6];
}

/* (layers): two scroll layers (+0x20, +0x30) stepped down (+4, wrapped over 0xF0) and three more
 * (+0x40..) across (+2, wrapped over 0x190 between 64 and 464). */
SFA_FUNC(08886C98, scroll_layers_step) {
    ARG(0) += 0x20;
    for (int k = 0; k < 2; k++, ARG(0) += 0x10) scroll_wrap(c, 4, 0, 241, 0xF0);
    for (int k = 0; k < 3; k++, ARG(0) += 0x10) scroll_wrap(c, 2, 64, 465, 0x190);
    c->r[5] = 0xFFFFFFFFu;
}

void f_0880A39C(Cpu *c); void f_08821F58(Cpu *c); void f_08822444(Cpu *c); void f_0882E0D0(Cpu *c);
void f_089E0B64(Cpu *c); void f_088D5E44(Cpu *c); void f_0880A6CC(Cpu *c);

/* (mode, pad): the +18 count runs out: 0x0880A39C, 0x08821F58, 0x08822444, 0x0882E0D0, +123 of the
 * layer 0x092E88A0 clear and 0x089E0B64 (black); then in mode 3 (+114) without the pad's +150 the
 * +900 continue state of 0x09517A78: set (to 2) or, the first time, the mode's counters cleared (+43,
 * +54 set, +72 -1, +920 0, the sides' +1 flags clear); at 2 the mode goes to phase 5; otherwise the pad's
 * +36 cleared and +4 on (s0..s2 and ra kept at +16). */
SFA_FUNC(0883B184, continue_count_out) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S16(ARG(0) + 18) - 1;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    c->r[16] = ARG(0);
    *H(ARG(0) + 18) = (uint16_t)c->r[6];
    c->r[17] = 0x09517A78u;
    ARG(0) = (uint32_t)(int32_t)(int16_t)c->r[6];
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[31];
    c->r[18] = c->r[5];
    if (ARG(0) == 0) {
        c->r[31] = 0x0883B1C8u; f_0880A39C(c);
        c->r[31] = 0x0883B1D0u; f_08821F58(c);
        c->r[31] = 0x0883B1D8u; f_08822444(c);
        c->r[31] = 0x0883B1E0u; f_0882E0D0(c);
        *B(0x092E88A0u + 123) = 0;
        ARG(0) = 0xFF000000u; c->r[5] = ARG(0); c->r[6] = ARG(0);
        c->r[31] = 0x0883B1FCu; f_089E0B64(c);
        if (S8(c->r[16] + 114) != 3 || S8(c->r[18] + 150) != 0) {
            *B(c->r[18] + 36) = 0;
            *H(c->r[16] + 4) = (uint16_t)(*H(c->r[16] + 4) + 1);
        } else {
            c->r[5] = (uint32_t)S8(c->r[17] + 900);
            ARG(0) = 2;
            if (c->r[5] != 0) {
                *B(c->r[17] + 900) = 2;
            } else {
                static const uint8_t halves[8] = { 22, 20, 18, 16, 10, 8, 6, 4 };
                for (int k = 0; k < 8; k++) *H(c->r[16] + halves[k]) = 0;
                *B(c->r[16] + 43) = 1;
                *B(c->r[16] + 54) = 1;
                *B(c->r[16] + 72) = 0xFF;
                *W(c->r[17] + 920) = 0;
                *B(0x092E4C68u + 1) = 0;
                *B(0x092E47D0u + 1) = 0;
                *B(0x092E4338u + 1) = 0;
                *B(0x092E3EA0u + 1) = 0;
                c->r[5] = 0x092E3EA0u; c->r[6] = 0xFFFFFFFFu;
            }
            c->r[17] = (uint32_t)S8(c->r[17] + 900);
            if (c->r[17] == ARG(0)) {
                ARG(0) = 5;
                *H(c->r[16] + 4) = 5;
                *H(c->r[16] + 6) = 0;
                *H(c->r[16] + 8) = 0;
                *H(c->r[16] + 10) = 0;
            } else {
                ARG(0) = 5;
            }
        }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (window): for rows 1..3 (+92) its place from the 0x08A269D8 pair for the cursor (+22 of 0x08E75910
 * plus 1, or 5 in mode 6 with 0x088D5E44) and its red-ish colour (+48..+51) pulsing between 0x40 and
 * 0xF0 by 4 (+131 the direction) (s0..s2 and ra kept at +0, 0x10 frame). */
SFA_FUNC(0888A590, row_window_pulse) {
    c->r[29] -= 0x10;
    *W(c->r[29]) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 92);
    *W(c->r[29] + 4) = c->r[17];
    *W(c->r[29] + 8) = c->r[18];
    *W(c->r[29] + 12) = c->r[31];
    if ((int32_t)ARG(0) > 0 && (int32_t)ARG(0) < 4) {
        c->r[5] = 0x08E75910u;
        c->r[18] = (uint32_t)S16(c->r[5] + 22);
        c->r[5] = (uint32_t)S8(c->r[5] + 114);
        ARG(0) = 6;
        c->r[17] = 1;
        if (c->r[5] == ARG(0)) {
            c->r[31] = 0x0888A5DCu; f_088D5E44(c);
            if (c->r[2] != 0) c->r[17] = 5;
        }
        ARG(0) = c->r[18] + c->r[17];
        ARG(0) = (ARG(0) * 6) & 0xFF;
        ARG(0) = ARG(0) + ARG(0) + 0x08A269D8u;
        c->r[5] = (uint32_t)S16(ARG(0));
        ARG(0) += 2;
        *H(c->r[16] + 6) = (uint16_t)c->r[5];
        c->r[5] = (uint32_t)S16(ARG(0));
        ARG(0) = *B(c->r[16] + 131);
        *H(c->r[16] + 10) = (uint16_t)c->r[5];
        c->r[18] = *B(c->r[16] + 48);
        if (ARG(0) == 0) {
            c->r[18] -= 4;
            c->r[5] = (int32_t)c->r[18] < 64;
            ARG(0) ^= 1;
            if (c->r[5] != 0) {
                c->r[5] = 0x40;
                *B(c->r[16] + 131) = (uint8_t)ARG(0);
                for (int k = 3; k >= 0; k--) *B(c->r[16] + 48 + k) = 0x40;
            } else {
                *B(c->r[16] + 48) = (uint8_t)c->r[18];
                for (int k = 1; k < 4; k++) *B(c->r[16] + 48 + k) = (uint8_t)(*B(c->r[16] + 48 + k) - 4);
            }
        } else {
            c->r[18] += 4;
            c->r[5] = (int32_t)c->r[18] < 241;
            ARG(0) ^= 1;
            if (c->r[5] == 0) {
                c->r[5] = 0xF0;
                *B(c->r[16] + 131) = (uint8_t)ARG(0);
                for (int k = 3; k >= 0; k--) *B(c->r[16] + 48 + k) = 0xF0;
            } else {
                *B(c->r[16] + 48) = (uint8_t)c->r[18];
                for (int k = 1; k < 4; k++) *B(c->r[16] + 48 + k) = (uint8_t)(*B(c->r[16] + 48 + k) + 4);
            }
        }
    } else if ((int32_t)ARG(0) > 0) {
        c->r[5] = 0x08E70000u;
    }
    c->r[16] = *W(c->r[29]);
    c->r[17] = *W(c->r[29] + 4);
    c->r[18] = *W(c->r[29] + 8);
    c->r[31] = *W(c->r[29] + 12);
    c->r[29] += 0x10;
}

/* (credits): the scroll (+28 by +20) steps the 16-line window (+30 up, +40 the first line) every 16
 * pixels; each line of the 0x08A3E1F8 list (0xFFFF ends it: the next step at +4; 0 is a gap) drawn by
 * 0x0880A6CC from its 8-byte entry of 0x08A3D378 (colour, x offset, text) at (+26 + x, y) (s0..s6 and ra
 * kept at +32, 0x40 frame). */
SFA_FUNC(088D2970, credits_scroll_lines) {
    c->r[29] -= 0x40;
    *W(ARG(0) + 28) = *W(ARG(0) + 28) - *W(ARG(0) + 20);
    *W(c->r[29] + 52) = c->r[21];
    c->r[21] = (uint32_t)S16(ARG(0) + 30);
    *W(c->r[29] + 32) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (int32_t)c->r[21] < -15;
    for (int k = 1; k < 5; k++) *W(c->r[29] + 32 + 4 * k) = c->r[16 + k];
    *W(c->r[29] + 56) = c->r[22];
    *W(c->r[29] + 60) = c->r[31];
    if (ARG(0) != 0) {
        *H(c->r[16] + 40) = (uint16_t)((uint32_t)S16(c->r[16] + 40) + 1);
        *H(c->r[16] + 30) = (uint16_t)(c->r[21] + 0x10);
        c->r[21] = (uint32_t)S16(c->r[16] + 30);
    }
    c->r[17] = 0x08A3D378u;
    c->r[22] = (uint32_t)S16(c->r[16] + 26);
    c->r[20] = 0;
    c->r[18] = 0xFFFF;
    c->r[19] = 0x08A3E1F8u;
    do {
        ARG(0) = *H(((uint32_t)S16(c->r[16] + 40) + c->r[20]) * 2 + c->r[19]);
        if (ARG(0) == c->r[18]) {
            *B(c->r[16] + 4) = (uint8_t)(*B(c->r[16] + 4) + 1);
            break;
        }
        c->r[5] = c->r[20] + 1;
        if (ARG(0) != 0) {
            ARG(0) = (ARG(0) << 3) + c->r[17];
            c->r[5] = (uint32_t)S16(ARG(0) + 2);
            c->r[8] = *H(ARG(0));
            c->r[6] = (uint32_t)(int32_t)(int16_t)(c->r[22] + c->r[5]);
            ARG(0) = *W(ARG(0) + 4);
            c->r[8] &= 0xFF;
            c->r[5] = 7;
            c->r[7] = c->r[21];
            c->r[31] = 0x088D2A78u; f_0880A6CC(c);
            c->r[5] = c->r[20] + 1;
        }
        ARG(0) = c->r[21] + 0x10;
        c->r[20] = (uint32_t)(int32_t)(int16_t)c->r[5];
        c->r[21] = (uint32_t)(int32_t)(int16_t)ARG(0);
        ARG(0) = (int32_t)c->r[20] < 16;
    } while (ARG(0) != 0);
    for (int k = 0; k < 7; k++) c->r[16 + k] = *W(c->r[29] + 32 + 4 * k);
    c->r[31] = *W(c->r[29] + 60);
    c->r[29] += 0x40;
}

void f_08863114(Cpu *c); void f_0886CA2C(Cpu *c); void f_08861674(Cpu *c); void f_0886D678(Cpu *c);
void f_08822D2C(Cpu *c); void f_0893B604(Cpu *c); void f_08861848(Cpu *c); void f_08987440(Cpu *c);
void f_0887C614(Cpu *c); void f_08864740(Cpu *c); void f_0886DB2C(Cpu *c);

/* (fighter): step 0 is the next step, faces +697, +235 set, 0x08863114, 0x0886CA2C (+194) and
 * 0x08861674 with +194 * 2 + 6, one on (with +373 or +386 not above 0) when the +194 half of 0x08A64322
 * is under +508, else when pad +290 bit 1 is clear; at +194 2 with +290 bit 2 and +386 not -1 instead
 * step 2 (+502 set, or clear with 0x0886CA2C (1) without +540) with 0x1F; step 1 is 0x0886D678; step 2
 * takes a +77 nudge (cleared) of +18 the facing way and 0x0886D678. */
SFA_FUNC(08918754, attack_or_nudge_4322) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = 1;
    if (ARG(0) == 0) {
        *B(c->r[16] + 7) = 1;
        *B(c->r[16] + 11) = (uint8_t)S8(c->r[16] + 697);
        *B(c->r[16] + 235) = 1;
        ARG(0) = c->r[16]; c->r[31] = 0x08918790u; f_08863114(c);
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        ARG(0) = c->r[16]; c->r[31] = 0x0891879Cu; f_0886CA2C(c);
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        c->r[6] = (uint32_t)S8(c->r[16] + 373);
        ARG(0) = (c->r[5] << 1) + 6;
        if (c->r[6] != 0 || !((int32_t)S8(c->r[16] + 386) > 0)) {
            c->r[7] = 0x08A64322u;
            c->r[6] = (int32_t)*H(c->r[5] + c->r[5] + c->r[7]) < (int32_t)(uint32_t)S16(c->r[16] + 508);
            if (c->r[6] != 0) ARG(0) += 1;
        } else {
            c->r[6] = *H(c->r[16] + 290) & 1;
            if (c->r[6] == 0) ARG(0) += 1;
        }
        c->r[6] = 2;
        if (c->r[5] == c->r[6] && (*H(c->r[16] + 290) & 2) && (uint32_t)S8(c->r[16] + 386) != 0xFFFFFFFFu) {
            *B(c->r[16] + 7) = 2;
            ARG(0) = (uint32_t)S8(c->r[16] + 540);
            *B(c->r[16] + 502) = (uint8_t)c->r[17];
            if (ARG(0) == 0) {
                *B(c->r[16] + 502) = 0;
                ARG(0) = c->r[16]; c->r[5] = 1;
                c->r[31] = 0x08918848u; f_0886CA2C(c);
            }
            ARG(0) = 0x1F;
        }
        c->r[5] = ARG(0) & 0xFFFF;
        ARG(0) = c->r[16]; c->r[31] = 0x08918858u; f_08861674(c);
    } else if (ARG(0) == c->r[17]) {
        c->r[5] = 2;
        ARG(0) = c->r[16]; c->r[31] = 0x08918870u; f_0886D678(c);
    } else if (ARG(0) == 2) {
        ARG(0) = (uint32_t)S8(c->r[16] + 77);
        if (ARG(0) != 0) {
            c->r[5] = *B(c->r[16] + 11);
            if (c->r[5] == 0) ARG(0) = 0 - ARG(0);
            c->r[5] = (uint32_t)S16(c->r[16] + 18);
            *B(c->r[16] + 77) = 0;
            *H(c->r[16] + 18) = (uint16_t)(c->r[5] + ARG(0));
        }
        ARG(0) = c->r[16]; c->r[31] = 0x089188B8u; f_0886D678(c);
    } else {
        c->r[5] = 2;
    }
    tail_s0_s1(c);
}

/* A 0x08822D2C child of kind 0xE set up by 0x0893B604 (+255/+347 clear, +346 from +78, +112 0, +260
 * 0xC, +311 2, +312 8) with the fighter stopped (+96/+100 0) and linked (+228, +536 on). */
static int spawn_child_e(Cpu *c, uint32_t ra_spawn, uint32_t ra_setup) {
    ARG(0) = c->r[16]; c->r[5] = 0xE; c->r[6] = 0;
    c->r[31] = ra_spawn; f_08822D2C(c);
    c->r[20] = c->r[2];
    ARG(0) = c->r[20];
    if (c->r[20] == 0) return 0;
    c->r[5] = c->r[16];
    c->r[31] = ra_setup; f_0893B604(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 78);
    *B(c->r[20] + 255) = 0;
    *B(c->r[20] + 346) = (uint8_t)ARG(0);
    *B(c->r[20] + 347) = 0;
    *W(c->r[16] + 100) = 0;
    *W(c->r[16] + 96) = 0;
    *H(c->r[20] + 112) = 0;
    *W(c->r[16] + 228) = c->r[20];
    *B(c->r[16] + 536) = (uint8_t)(*B(c->r[16] + 536) + 1);
    return 1;
}

/* (fighter): at a +77 of 1 a child (and with +251 and +286 at least +662 a second with +280 from +662),
 * then the next step with +77 clear and 2 at +0x53; then 0x08861848 (s0..s4 and ra kept at +16, 0x30
 * frame). */
SFA_FUNC(08935C5C, spawn_children_e) {
    c->r[29] -= 0x30;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    c->r[6] = 1;
    for (int k = 0; k < 5; k++) *W(c->r[29] + 16 + 4 * k) = c->r[16 + k];
    *W(c->r[29] + 36) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == c->r[6]) {
        c->r[18] = 2;
        if (spawn_child_e(c, 0x08935C98u, 0x08935CB0u)) {
            c->r[19] = 0xC;
            *B(c->r[20] + 260) = 0xC;
            c->r[17] = 8;
            *B(c->r[20] + 311) = 2;
            *B(c->r[20] + 312) = 8;
            if (S8(c->r[16] + 251) != 0
                && !((int32_t)((uint32_t)S16(c->r[16] + 286) & 0xFFFF) < (int32_t)((uint32_t)S16(c->r[16] + 662) & 0xFFFF))
                && spawn_child_e(c, 0x08935D24u, 0x08935D38u)) {
                c->r[5] = (uint32_t)S16(c->r[16] + 662);
                *B(c->r[20] + 280) = (uint8_t)(c->r[5] & 0xFF);
                *B(c->r[20] + 260) = (uint8_t)c->r[19];
                *B(c->r[20] + 311) = (uint8_t)c->r[18];
                *B(c->r[20] + 312) = (uint8_t)c->r[17];
            }
        }
        *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
        *B(c->r[16] + 77) = 0;
        c->r[5] = c->r[16] + 0x52;
        *B(c->r[5] + 1) = (uint8_t)c->r[18];
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08935DA0u; f_08861848(c);
    for (int k = 0; k < 5; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}

/* (fighter): step 0 is the next step with +262 set, +696 clear and step +194 + 0x2B; step 1
 * 0x08861848 and, once +77 is clear, the next step in the air with the speeds of the +194 row of
 * 0x08A94664, and 0x08861848; step 2 0x08987440 and, landing (coming down onto the floor +132), the next
 * step with +262/+73 clear, 0x0887C614 and step +194 + 0x2E, else 0x08861848; step 3 0x08864740 with +75
 * negative, else 0x0886DB2C and 0x08861848. */
SFA_FUNC(08986510, leap_steps_4664) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = 1;
    if (ARG(0) == 0) {
        *B(c->r[16] + 7) = 1;
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        *B(c->r[16] + 262) = 1;
        *B(c->r[16] + 696) = 0;
        c->r[5] += 0x2B;
        ARG(0) = c->r[16]; c->r[31] = 0x08986550u; f_088616EC(c);
    } else if (ARG(0) == c->r[17]) {
        c->r[5] = 2;
        ARG(0) = c->r[16]; c->r[31] = 0x08986568u; f_08861848(c);
        if (S8(c->r[16] + 77) == 0) {
            *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
            ARG(0) = ((uint32_t)S8(c->r[16] + 194) << 4) + 0x08A94664u;
            *B(c->r[16] + 73) = 1;
            *W(c->r[16] + 96) = *W(ARG(0));
            *W(c->r[16] + 104) = *W(ARG(0) + 4);
            *W(c->r[16] + 100) = *W(ARG(0) + 8);
            *W(c->r[16] + 108) = *W(ARG(0) + 12);
        }
        ARG(0) = c->r[16]; c->r[31] = 0x089865C4u; f_08861848(c);
    } else if (ARG(0) == 2) {
        c->r[5] = 3;
        ARG(0) = c->r[16]; c->r[31] = 0x089865DCu; f_08987440(c);
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        if ((int32_t)*W(c->r[16] + 100) < 0 && !((int32_t)ARG(0) < (int32_t)(uint32_t)S16(c->r[16] + 22))) {
            c->r[5] = *B(c->r[16] + 7);
            *H(c->r[16] + 22) = (uint16_t)ARG(0);
            *B(c->r[16] + 7) = (uint8_t)(c->r[5] + 1);
            *B(c->r[16] + 262) = 0;
            *B(c->r[16] + 73) = 0;
            *H(c->r[16] + 20) = 0;
            ARG(0) = c->r[16]; c->r[31] = 0x08986628u; f_0887C614(c);
            c->r[5] = (uint32_t)S8(c->r[16] + 194) + 0x2E;
            ARG(0) = c->r[16]; c->r[31] = 0x08986638u; f_088616EC(c);
        } else {
            ARG(0) = c->r[16]; c->r[31] = 0x08986648u; f_08861848(c);
        }
    } else if (ARG(0) == 3) {
        if (S8(c->r[16] + 75) < 0) {
            ARG(0) = c->r[16]; c->r[31] = 0x0898666Cu; f_08864740(c);
        } else {
            ARG(0) = c->r[16]; c->r[31] = 0x0898667Cu; f_0886DB2C(c);
            ARG(0) = c->r[16]; c->r[31] = 0x08986684u; f_08861848(c);
        }
    } else {
        c->r[5] = 3;
    }
    tail_s0_s1(c);
}

void f_0884A2D0(Cpu *c); void f_0884AB58(Cpu *c); void f_08849E9C(Cpu *c); void f_08849F44(Cpu *c);
void f_088487E8(Cpu *c);

/* (tail, a0 the phase, s0 and s1 the players, s2 the state): phases 0 and 1 play the demo pad: s0's
 * +362 from the next half of 0x09525888 (+44 the index; bit 0x2000 ends it: +42 10 and phase 2 at
 * +40), its left/right swapped when the facing and side agree, and 0x0884A2D0 with it; phase 2 runs the
 * +42 count (its end: phase 1) with the pad clear; then 0x0884AB58 (1), 0x08849E9C for both,
 * 0x08849F44 and 0x088487E8; then s0..s4 and ra back from +32 and the 0x40 frame gone. */
SFA_FUNC(0884A988, demo_pad_tail) {
    c->r[5] = (int32_t)ARG(0) < 2;
    ARG(0) = (int32_t)ARG(0) < 3;
    if (c->r[5] != 0) {
        *H(c->r[16] + 362) = 0;
        ARG(0) = c->r[18] + 0x2C;
        c->r[5] = (uint32_t)S16(ARG(0));
        c->r[6] = 0x09520000u;
        c->r[7] = c->r[5] + c->r[5];
        *H(ARG(0)) = (uint16_t)(c->r[5] + 1);
        *H(c->r[16] + 362) = *H(c->r[7] + 0x09525888u);
        ARG(0) = *H(c->r[16] + 362) & 0x2000;
        if (ARG(0) != 0) {
            *H(c->r[16] + 362) = 0;
            *H(c->r[18] + 44) = 0;
            *H(c->r[18] + 42) = 0xA;
            *B(c->r[18] + 40) = 2;
            c->r[5] = *H(c->r[16] + 362);
        } else {
            int facing = *B(c->r[16] + 11) != 0;
            int side = S8(c->r[16] + 337) != 0;
            if (facing == side) {
                ARG(0) = *H(c->r[16] + 362);
                *H(c->r[16] + 362) = (uint16_t)(ARG(0) & 0xFFFFFFFCu);
                c->r[5] = (uint32_t)((int32_t)(ARG(0) & 2) >> 1);
                ARG(0) = (ARG(0) & 1) << 1;
                c->r[6] = *H(c->r[16] + 362);
                *H(c->r[16] + 362) = (uint16_t)(c->r[5] | ARG(0) | c->r[6]);
            }
            c->r[5] = *H(c->r[16] + 362);
        }
        ARG(0) = c->r[16]; c->r[31] = 0x0884AABCu; f_0884A2D0(c);
    } else if (ARG(0) != 0) {
        ARG(0) = (uint32_t)S16(c->r[18] + 42) - 1;
        *H(c->r[18] + 42) = (uint16_t)ARG(0);
        if ((int16_t)ARG(0) < 0) {
            *H(c->r[18] + 42) = 0;
            *B(c->r[18] + 40) = 1;
        }
        *H(c->r[16] + 362) = 0;
    }
    ARG(0) = c->r[18]; c->r[5] = c->r[16]; c->r[6] = c->r[17]; c->r[7] = 1;
    c->r[31] = 0x0884AB00u; f_0884AB58(c);
    ARG(0) = c->r[18]; c->r[5] = c->r[17];
    c->r[31] = 0x0884AB0Cu; f_08849E9C(c);
    ARG(0) = c->r[18]; c->r[5] = c->r[16];
    c->r[31] = 0x0884AB18u; f_08849E9C(c);
    ARG(0) = c->r[18]; c->r[5] = c->r[16]; c->r[6] = c->r[17];
    c->r[31] = 0x0884AB28u; f_08849F44(c);
    ARG(0) = c->r[18]; c->r[5] = c->r[16]; c->r[6] = c->r[17];
    c->r[31] = 0x0884AB38u; f_088487E8(c);
    for (int k = 0; k < 5; k++) c->r[16 + k] = *W(c->r[29] + 32 + 4 * k);
    c->r[31] = *W(c->r[29] + 52);
    c->r[29] += 0x40;
}

/* (window): the option texts (0x089FEF98, 0x089FEFA4 unless the side's block (0x09358528 / 0x0935887C
 * by bit 1 of +53 of 0x08E75910) has +58, 0x089FEFB0, 0x089FEFB8), +10 the cursor row from 0x08A26B64,
 * and its green (+42) pulsing between 8 and 0x80 by 4 into +43..+45 (s0..s2 and ra kept at +32, 0x30
 * frame). */
SFA_FUNC(0888ACAC, options_texts_pulse_b) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 36) = c->r[17];
    c->r[17] = 0x08E75910u;
    *W(c->r[29] + 32) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S8(c->r[17] + 53);
    *W(c->r[29] + 40) = c->r[18];
    *W(c->r[29] + 44) = c->r[31];
    c->r[18] = (ARG(0) & 1) ? 0x09358528u : 0x0935887Cu;
    ARG(0) = 0x089FEF98u; c->r[5] = 2; c->r[6] = 0x78; c->r[7] = 0x14; c->r[8] = 3;
    c->r[31] = 0x0888AD0Cu; f_0880A6CC(c);
    if (S8(c->r[18] + 58) == 0) {
        ARG(0) = 0x089FEFA4u; c->r[5] = 2; c->r[6] = 0x78; c->r[7] = 0x44; c->r[8] = 9;
        c->r[31] = 0x0888AD34u; f_0880A6CC(c);
    }
    ARG(0) = 0x089FEFB0u; c->r[5] = 2; c->r[6] = 0xA0; c->r[7] = 0x74; c->r[8] = 9;
    c->r[31] = 0x0888AD50u; f_0880A6CC(c);
    ARG(0) = 0x089FEFB8u; c->r[5] = 2; c->r[6] = 0xA0; c->r[7] = 0xA4; c->r[8] = 9;
    c->r[31] = 0x0888AD6Cu; f_0880A6CC(c);
    c->r[5] = (uint32_t)S16(*H(c->r[17] + 8) * 2 + 0x08A26B64u);
    ARG(0) = *B(c->r[16] + 131);
    *H(c->r[16] + 10) = (uint16_t)c->r[5];
    c->r[17] = *B(c->r[16] + 42);
    if (ARG(0) != 0) {
        c->r[17] -= 4;
        c->r[5] = (int32_t)c->r[17] < 8;
        ARG(0) ^= 1;
        if (c->r[5] != 0) { c->r[5] = 8; *B(c->r[16] + 131) = (uint8_t)ARG(0); *B(c->r[16] + 42) = 8; }
        else *B(c->r[16] + 42) = (uint8_t)c->r[17];
    } else {
        c->r[17] += 4;
        c->r[5] = (int32_t)c->r[17] < 129;
        ARG(0) ^= 1;
        if (c->r[5] == 0) { c->r[5] = 0x80; *B(c->r[16] + 131) = (uint8_t)ARG(0); *B(c->r[16] + 42) = 0x80; }
        else *B(c->r[16] + 42) = (uint8_t)c->r[17];
    }
    c->r[17] = *B(c->r[16] + 42);
    *B(c->r[16] + 45) = (uint8_t)c->r[17];
    *B(c->r[16] + 44) = (uint8_t)c->r[17];
    *B(c->r[16] + 43) = (uint8_t)c->r[17];
    c->r[16] = *W(c->r[29] + 32);
    c->r[17] = *W(c->r[29] + 36);
    c->r[18] = *W(c->r[29] + 40);
    c->r[31] = *W(c->r[29] + 44);
    c->r[29] += 0x30;
}

void f_088DD114(Cpu *c); void f_088DD380(Cpu *c); void f_08861A14(Cpu *c); void f_08861BCC(Cpu *c);

/* (league): for each player from the 0x088DD114 count down, its match against the opponent (by
 * 0x08B03F50 and the 7-byte rows of 0x08B03EE0 at round +37 - 1) scored into the 0x08B03F18 rows: a
 * 0x088DD380 result 4 is a win (1 / -1), 5 a loss (-1 / 1) (s0..s7, fp and ra kept at +20, 0x40 frame). */
SFA_FUNC(088E4CF0, league_score_round) {
    c->r[29] -= 0x40;
    for (int k = 0; k < 8; k++) *W(c->r[29] + 20 + 4 * k) = c->r[16 + k];
    *W(c->r[29] + 52) = c->r[30];
    *W(c->r[29] + 56) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x088E4D24u; f_088DD114(c);
    c->r[19] = *B(c->r[16] + 37) - 1;
    c->r[17] = c->r[2];
    if ((int32_t)c->r[17] >= 0) {
        *W(c->r[29] + 16) = 0x08B03EE0u;
        c->r[20] = 0x08B03F18u;
        c->r[18] = c->r[17] * 7 + c->r[19] + c->r[20];
        c->r[16] = 0x08B03F50u;
        c->r[30] = 4;
        c->r[22] = 1;
        c->r[21] = 0xFFFFFFFFu;
        c->r[23] = 5;
        do {
            ARG(0) = c->r[17];
            c->r[31] = 0x088E4D78u; f_088DD380(c);
            c->r[5] = (uint32_t)S8(c->r[17] + c->r[16]);
            c->r[5] = (uint32_t)S8(c->r[5] * 7 + c->r[19] + *W(c->r[29] + 16));
            ARG(0) = c->r[2];
            for (c->r[6] = 7; ; ) {
                c->r[7] = (uint32_t)S8(c->r[6] + c->r[16]);
                if (c->r[7] == c->r[5]) break;
                c->r[6] -= 1;
                if ((int32_t)c->r[6] < 0) { c->r[6] = 0; break; }
            }
            if (ARG(0) != 0) {
                ARG(0) = *B(ARG(0) + 2);
                uint32_t other = c->r[6] * 7 + c->r[19] + c->r[20];
                if (ARG(0) == c->r[30]) {
                    *B(c->r[18]) = (uint8_t)c->r[22];
                    *B(other) = (uint8_t)c->r[21];
                } else if (ARG(0) == c->r[23]) {
                    *B(c->r[18]) = (uint8_t)c->r[21];
                    *B(other) = (uint8_t)c->r[22];
                } else {
                    ARG(0) = c->r[6] << 3;
                }
            }
            c->r[17] -= 1;
            c->r[18] -= 7;
        } while ((int32_t)c->r[17] >= 0);
    }
    for (int k = 0; k < 8; k++) c->r[16 + k] = *W(c->r[29] + 20 + 4 * k);
    c->r[30] = *W(c->r[29] + 52);
    c->r[31] = *W(c->r[29] + 56);
    c->r[29] += 0x40;
}

/* The +82 wait run down, its end setting the fighter's bit (+337) in +11 of 0x092E1228. */
static void wait_82_then_flag(Cpu *c) {
    ARG(0) = (uint32_t)S16(c->r[16] + 82);
    if (ARG(0) != 0) {
        ARG(0) -= 1;
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
        if ((int16_t)ARG(0) == 0) {
            c->r[5] = 0x092E1228u;
            ARG(0) = 1u << ((uint32_t)S8(c->r[16] + 337) & 31);
            *B(c->r[5] + 11) = (uint8_t)((uint32_t)S8(c->r[5] + 11) | ARG(0));
        }
    }
}

/* (fighter, +92 the partner): outside move 7 (+692) the +82 wait and 0x08861848; in move 7 it walks
 * (+16 by +96) up to within 80 of the partner, then places itself 80 the facing side (-0xA0 facing
 * left), the next step, 0x0886163C (0x31) and 0x08861A14 (0x32, 0); later steps the +82 wait,
 * 0x08861848 and 0x08861BCC. */
SFA_FUNC(088F23BC, walk_to_partner) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 692);
    c->r[6] = 7;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != c->r[6]) {
        wait_82_then_flag(c);
        ARG(0) = c->r[16]; c->r[31] = 0x088F2420u; f_08861848(c);
        frame_s0_out(c);
        return;
    }
    c->r[5] = *B(c->r[16] + 7);
    ARG(0) = *W(c->r[16] + 92);
    if (c->r[5] != 0) {
        wait_82_then_flag(c);
        ARG(0) = c->r[16]; c->r[31] = 0x088F2518u; f_08861848(c);
        ARG(0) = c->r[16]; c->r[31] = 0x088F2520u; f_08861BCC(c);
        frame_s0_out(c);
        return;
    }
    ARG(0) = (uint32_t)S16(ARG(0) + 18);
    c->r[7] = (uint32_t)S16(c->r[16] + 18);
    c->r[6] = ARG(0) - c->r[7];
    if ((int32_t)c->r[6] < 0) c->r[6] = c->r[7] - ARG(0);
    c->r[7] = (int32_t)(c->r[6] + 0x50) < 161;
    if (c->r[7] == 0) {
        c->r[5] = *W(c->r[16] + 16);
        c->r[6] = *W(c->r[16] + 96);
        *W(c->r[16] + 16) = c->r[5] + c->r[6];
        ARG(0) = c->r[16]; c->r[31] = 0x088F24C8u; f_08861848(c);
    } else {
        c->r[6] = *B(c->r[16] + 11);
        ARG(0) += 0x50;
        if (c->r[6] != 0) ARG(0) = (uint32_t)(int32_t)(int16_t)ARG(0) - 0xA0;
        *H(c->r[16] + 18) = (uint16_t)ARG(0);
        *B(c->r[16] + 7) = (uint8_t)(c->r[5] + 1);
        ARG(0) = c->r[16]; c->r[5] = 0x31;
        c->r[31] = 0x088F249Cu; f_0886163C(c);
        ARG(0) = c->r[16]; c->r[5] = 0x32; c->r[6] = 0;
        c->r[31] = 0x088F24ACu; f_08861A14(c);
    }
    frame_s0_out(c);
}

void f_088A507C(Cpu *c); void f_088A21C4(Cpu *c); void f_088A4EB4(Cpu *c); void f_08823338(Cpu *c);
void f_088A4E90(Cpu *c); void f_0886A6D4(Cpu *c); void f_0886DEC8(Cpu *c); void f_0886B144(Cpu *c);
void f_0886E3CC(Cpu *c); void f_0887DD30(Cpu *c); void f_0886DDCC(Cpu *c); void f_0894CBCC(Cpu *c);

/* (cursor): the key (0x088A507C) when 0x088A21C4 takes or with a select key (0x3F0): in mode 0xD the
 * first press (+6) opens the 0x0A menu piece (kind 0xD + 0x088A4EB4's pick, +124 the cursor, +140) with
 * 600 at +82, the second closes it; elsewhere the cursor is done (+78 bit 4, +5 on, 8 at +82); both with
 * 0x088A4E90; the side keys (0xC) instead flip +79 or +81 (by +6) of the round's 0x09358410 block with
 * sound 0x38 (s0, s1 and ra kept at +16). */
SFA_FUNC(088A3298, cursor_key_step) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x088A32B0u; f_088A507C(c);
    c->r[17] = (uint32_t)(int32_t)(int16_t)c->r[2];
    ARG(0) = c->r[16]; c->r[31] = 0x088A32C0u; f_088A21C4(c);
    int sel = c->r[2] != 0 || (c->r[17] & 0x3F0) != 0;
    if (sel) {
        c->r[6] = (uint32_t)S8(0x08E75910u + 114);
        c->r[5] = 0xD;
        ARG(0) = *B(c->r[16] + 6);
        if (c->r[6] == c->r[5] && ARG(0) == 0) {
            *B(c->r[16] + 6) = 1;
            *B(c->r[16] + 438) = 0;
            ARG(0) = c->r[16]; c->r[31] = 0x088A3304u; f_088A4EB4(c);
            c->r[5] = ((uint32_t)(int32_t)(int8_t)c->r[2] + 0xD) & 0xFF;
            ARG(0) = 0xA;
            c->r[31] = 0x088A331Cu; f_08823338(c);
            ARG(0) = c->r[2];
            if (ARG(0) != 0) {
                *W(ARG(0) + 124) = c->r[16];
                c->r[5] = *B(c->r[16] + 6);
                *B(ARG(0) + 140) = (uint8_t)c->r[5];
            }
            ARG(0) = 0x258;
            *H(c->r[16] + 82) = 0x258;
            c->r[31] = 0x088A3370u; f_088A4E90(c);
        } else {
            int mode13 = c->r[6] == c->r[5];
            c->r[5] = (uint32_t)S8(c->r[16] + 78) | 4;
            c->r[6] = *B(c->r[16] + 5);
            *B(c->r[16] + 78) = (uint8_t)c->r[5];
            *B(c->r[16] + 438) = 0;
            *B(c->r[16] + 5) = (uint8_t)(c->r[6] + 1);
            *B(c->r[16] + 6) = mode13 ? 0 : (uint8_t)(ARG(0) + 1);
            ARG(0) = mode13 ? 8 : ARG(0) + 1;
            c->r[5] = 8;
            *H(c->r[16] + 82) = 8;
            c->r[31] = mode13 ? 0x088A3370u : 0x088A33A8u; f_088A4E90(c);
        }
    } else {
        ARG(0) = c->r[17] & 0xC;
        if (ARG(0) != 0) {
            ARG(0) = 0; c->r[5] = 0x38; c->r[6] = 0xC0;
            c->r[31] = 0x088A33C4u; f_0887C4CC(c);
            ARG(0) = *B(c->r[16] + 6);
            c->r[5] = 0x09358410u;
            c->r[16] = (uint32_t)S16(0x092E1228u + 56) + c->r[5];
            uint32_t at = ARG(0) != 0 ? 81 : 79;
            ARG(0) = (uint32_t)S8(c->r[16] + at) ^ 1;
            *B(c->r[16] + at) = (uint8_t)ARG(0);
        }
    }
    tail_s0_s1(c);
}

/* (window): the next step (+128), shown (layer 7, frame 0x12) with its place from the +92 pair of
 * 0x08A3B178 and size/scroll from its 16-byte row of 0x08A3B120; the current one (+3 of 0x08E75910)
 * bright (0xFF, slightly bigger, +56 clear), the others dim (0x80, +136 0x80); +138 set. */
SFA_FUNC(088BFDD8, menu_window_by_92) {
    *B(ARG(0) + 128) = (uint8_t)(*B(ARG(0) + 128) + 1);
    c->r[6] = 1;
    *B(ARG(0) + 93) = 1;
    *B(ARG(0) + 55) = 7;
    *B(ARG(0) + 56) = 1;
    *B(ARG(0) + 1) = 1;
    c->r[5] = *B(ARG(0) + 92);
    *B(ARG(0) + 3) = 0;
    *B(ARG(0) + 89) = 1;
    *B(ARG(0) + 54) = 0x12;
    *B(ARG(0) + 88) = 1;
    c->r[6] = (c->r[5] << 2) + 0x08A3B178u;
    *H(ARG(0) + 6) = *H(c->r[6]);
    *H(ARG(0) + 10) = *H(c->r[6] + 2);
    *B(ARG(0) + 136) = 0xFF;
    c->r[6] = (c->r[5] << 4) + 0x08A3B120u;
    *H(ARG(0) + 12) = 0;
    *H(ARG(0) + 24) = 0;
    *H(ARG(0) + 14) = *H(c->r[6]);
    *H(ARG(0) + 26) = *H(c->r[6] + 2);
    *W(ARG(0) + 60) = *W(c->r[6] + 4);
    *H(ARG(0) + 64) = *H(c->r[6] + 8);
    *H(ARG(0) + 76) = *H(c->r[6] + 10);
    *H(ARG(0) + 66) = *H(c->r[6] + 12);
    c->r[7] = *H(c->r[6] + 14);
    *H(ARG(0) + 78) = (uint16_t)c->r[7];
    c->r[8] = 0x08E70000u;
    c->r[7] = 0x08E75910u;
    c->r[6] = (uint32_t)S8(c->r[7] + 2 + 1);
    if (c->r[6] == c->r[5]) {
        *B(ARG(0) + 56) = 0;
        *H(ARG(0) + 12) = 0xFFFC;
        *H(ARG(0) + 24) = 0xFFFC;
        *H(ARG(0) + 14) = 0xC8;
        *H(ARG(0) + 26) = 0x48;
        c->r[5] = 0xFF;
    } else {
        *B(ARG(0) + 136) = 0x80;
        *H(ARG(0) + 12) = 0;
        *H(ARG(0) + 24) = 0;
        *H(ARG(0) + 14) = 0xC0;
        *H(ARG(0) + 26) = 0x40;
        c->r[5] = 0x80;
    }
    for (int k = 0; k < 4; k++) {
        *B(ARG(0) + 36 + k) = (uint8_t)c->r[5];
        *B(ARG(0) + 42 + k) = (uint8_t)c->r[5];
        *B(ARG(0) + 48 + k) = (uint8_t)c->r[5];
    }
    c->r[6] = 1;
    *B(ARG(0) + 138) = 1;
}

/* (fighter, +92 the partner): step 0 the next step with 0; step 1 once +75 goes negative 0x0886A6D4
 * (0xB5) (failing: the next step with 1) turned round (kept with pad +752 bit 2 and no +373) with 4 and
 * 0x0886DEC8; step 2 a +76 hit: positive the next step with 0x0886B144 (0xB5) and 0x0886E3CC (9, 8) on
 * both, negative (cleared) 0x0887DD30 (0xB6); steps 1 and 2 then 0x08861848 and 0x0886DDCC (0x0886DEC8
 * with +77); step 3 0x0894CBCC with +75 negative, else 0x08861848. */
SFA_FUNC(0894C908, grab_steps_b5) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 92);
    int tail = 0;
    if (ARG(0) == 0) {
        *B(c->r[16] + 7) = 1;
        ARG(0) = c->r[16]; c->r[5] = 0;
        c->r[31] = 0x0894C93Cu; f_088616EC(c);
    } else if (ARG(0) == 1) {
        c->r[5] = (uint32_t)S8(c->r[16] + 75);
        ARG(0) += 1;
        if ((int32_t)c->r[5] >= 0) {
            tail = 1;
        } else {
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            ARG(0) = c->r[16]; c->r[5] = 0xB5;
            c->r[31] = 0x0894C96Cu; f_0886A6D4(c);
            if (c->r[2] == 0) {
                c->r[5] = *B(c->r[16] + 7) + 1;
                *B(c->r[16] + 7) = (uint8_t)c->r[5];
                ARG(0) = c->r[16]; c->r[5] = 1;
                c->r[31] = 0x0894C98Cu; f_088616EC(c);
            } else {
                ARG(0) = *B(c->r[16] + 11) ^ 1;
                c->r[5] = (uint32_t)S8(c->r[16] + 373);
                if (c->r[5] != 0 || (*H(c->r[16] + 752) & 2) == 0) *B(c->r[16] + 11) = (uint8_t)ARG(0);
                ARG(0) = c->r[16]; c->r[5] = 4;
                c->r[31] = 0x0894C9CCu; f_088616EC(c);
                ARG(0) = c->r[16]; c->r[31] = 0x0894C9D4u; f_0886DEC8(c);
            }
        }
    } else if (ARG(0) == 2) {
        c->r[5] = (uint32_t)S8(c->r[16] + 76);
        if (c->r[5] != 0) {
            ARG(0) += 1;
            if ((int32_t)c->r[5] < 0) {
                *B(c->r[16] + 76) = 0;
                ARG(0) = c->r[16]; c->r[5] = 0xB6;
                c->r[31] = 0x0894CA40u; f_0887DD30(c);
            } else {
                *B(c->r[16] + 7) = (uint8_t)ARG(0);
                ARG(0) = c->r[16]; c->r[5] = 0xB5;
                c->r[31] = 0x0894CA08u; f_0886B144(c);
                ARG(0) = c->r[16]; c->r[5] = 9; c->r[6] = 8;
                c->r[31] = 0x0894CA18u; f_0886E3CC(c);
                ARG(0) = c->r[17]; c->r[5] = 9; c->r[6] = 8;
                c->r[31] = 0x0894CA28u; f_0886E3CC(c);
            }
        }
        tail = 1;
    } else if (ARG(0) == 3) {
        if (S8(c->r[16] + 75) < 0) { ARG(0) = c->r[16]; c->r[31] = 0x0894CA90u; f_0894CBCC(c); }
        else { ARG(0) = c->r[16]; c->r[31] = 0x0894CAA0u; f_08861848(c); }
    } else {
        c->r[5] = 3;
    }
    if (tail) {
        ARG(0) = c->r[16]; c->r[31] = 0x0894CA48u; f_08861848(c);
        if (S8(c->r[16] + 77) == 0) { ARG(0) = c->r[16]; c->r[31] = 0x0894CA5Cu; f_0886DDCC(c); }
        else { ARG(0) = c->r[16]; c->r[31] = 0x0894CA6Cu; f_0886DEC8(c); }
    }
    tail_s0_s1(c);
}

void f_0887CA88(Cpu *c); void f_0887CAF4(Cpu *c); void f_088215C4(Cpu *c); void f_088231C8(Cpu *c);

/* (sprite, +88 its owner): set up from the owner's look (+24), shown on layer 2, with 0x0887CA88 /
 * 0x0887CAF4; then (unless paused by +37 of 0x092E1228) each time its +82 wait runs out it restarts
 * (+32 back to +34) and, while its script (+100 bit 0x80 for look 2, else the owner's +4 word being a
 * 0x0107.. / 0x01000700 command) runs, 0x0887CA88 / 0x0887CAF4 again, else step 2; otherwise +32 on; drawn
 * by 0x088215C4 while the owner's +1 is set; later steps 0x088231C8. */
SFA_FUNC(089AFC34, script_sprite_step) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 4);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 88);
    if (ARG(0) == 0) {
        *B(c->r[16] + 4) = 1;
        *B(c->r[16] + 9) = 2;
        *B(c->r[16] + 12) = 0xFF;
        c->r[5] = *H(c->r[17] + 24);
        *H(c->r[16] + 24) = (uint16_t)c->r[5];
        ARG(0) = c->r[16]; c->r[31] = 0x089AFC7Cu; f_0887CA88(c);
        ARG(0) = c->r[16]; c->r[5] = c->r[2];
        c->r[31] = 0x089AFC88u; f_0887CAF4(c);
        tail_s0_s1(c);
        return;
    }
    if (ARG(0) != 1) {
        ARG(0) = c->r[16]; c->r[31] = 0x089AFD9Cu; f_088231C8(c);
        tail_s0_s1(c);
        return;
    }
    int restart = 0;
    if (S8(0x092E1228u + 37) == 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
        restart = (int16_t)ARG(0) < 0;
    }
    if (restart) {
        ARG(0) = (uint32_t)S16(c->r[16] + 34);
        *H(c->r[16] + 82) = 0;
        c->r[5] = *B(c->r[16] + 3);
        *H(c->r[16] + 32) = (uint16_t)ARG(0);
        int run;
        if (c->r[5] == 2) {
            run = (*B(*W(c->r[16] + 100)) & 0x80) == 0;
        } else {
            ARG(0) = *W(c->r[17] + 4);
            run = (ARG(0) & 0xFFFFFF00u) == 0x01000700u || (ARG(0) & 0xFFFF0000u) == 0x01070000u;
        }
        if (!run) {
            ARG(0) = 2;
            *B(c->r[16] + 4) = 2;
            tail_s0_s1(c);
            return;
        }
        ARG(0) = c->r[16]; c->r[31] = 0x089AFD00u; f_0887CA88(c);
        ARG(0) = c->r[16]; c->r[5] = c->r[2];
        c->r[31] = 0x089AFD0Cu; f_0887CAF4(c);
    } else {
        ARG(0) = (uint32_t)S16(c->r[16] + 32) + 1;
        *H(c->r[16] + 32) = (uint16_t)ARG(0);
    }
    c->r[17] = *B(c->r[17] + 1);
    if (c->r[17] != 0) { ARG(0) = c->r[16]; c->r[31] = 0x089AFD8Cu; f_088215C4(c); }
    tail_s0_s1(c);
}

/* (object, count): until the count's +2 reaches its +119 the next step at +4; once past its +120 (+5)
 * every +0x52 wait (restarting at +73 - 1) a 0x4D object of kind 2 placed by the next pair (+0x53, by
 * 2) of 0x08AB6C34 (+118, +119, +116, +13, facing, +86, +148 from it, +12 -1, +88 it), until past 16 when
 * it moves on (s0, s1 and ra kept at +16). */
SFA_FUNC(089DAFA8, spawn_4d_by_pairs) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[6] = *B(c->r[16] + 119);
    ARG(0) = (uint32_t)S16(c->r[5] + 2);
    c->r[5] = (uint32_t)(int32_t)(int16_t)(c->r[6] & 0xFF);
    c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    if (c->r[5] == 0) {
        *B(c->r[16] + 4) = (uint8_t)(*B(c->r[16] + 4) + 1);
        tail_s0_s1(c);
        return;
    }
    c->r[5] = *B(c->r[16] + 5);
    if (c->r[5] == 0) {
        c->r[6] = (uint32_t)(int32_t)(int16_t)(*B(c->r[16] + 120) & 0xFF);
        int early = (int32_t)ARG(0) < (int32_t)c->r[6];
        ARG(0) = c->r[5] + 1;
        if (!early) {
            *B(c->r[16] + 5) = (uint8_t)ARG(0);
            c->r[5] = *B(c->r[16] + 5);
        }
    }
    ARG(0) = c->r[16] + 0x52;
    if (c->r[5] != 0) {
        c->r[5] = (uint32_t)S8(ARG(0)) - 1;
        *B(ARG(0)) = (uint8_t)c->r[5];
        if ((int8_t)c->r[5] < 0) {
            c->r[5] = (uint32_t)S8(c->r[16] + 73) - 1;
            c->r[6] = (uint32_t)S8(ARG(0) + 1);
            c->r[7] = c->r[6] + 2;
            *B(ARG(0)) = (uint8_t)c->r[5];
            *B(ARG(0) + 1) = (uint8_t)c->r[7];
            ARG(0) = (uint32_t)S8(ARG(0) + 1);
            c->r[17] = (uint32_t)(int32_t)(int8_t)c->r[6];
            c->r[5] = 0x10;
            if ((int32_t)c->r[5] < (int32_t)ARG(0)) {
                *B(c->r[16] + 4) = (uint8_t)(*B(c->r[16] + 4) + 1);
            } else {
                ARG(0) = 0x4D; c->r[5] = 2;
                c->r[31] = 0x089DB088u; f_08822EAC(c);
                ARG(0) = c->r[2];
                if (ARG(0) != 0) {
                    *B(ARG(0) + 118) = *B(c->r[16] + 118);
                    *B(ARG(0) + 12) = 0xFF;
                    *B(ARG(0) + 119) = *B(c->r[16] + 119);
                    *B(ARG(0) + 116) = *B(c->r[16] + 116);
                    *B(ARG(0) + 13) = *B(c->r[16] + 13);
                    *W(ARG(0) + 88) = c->r[16];
                    *B(ARG(0) + 11) = *B(c->r[16] + 11);
                    c->r[5] = c->r[17] + c->r[17] + 0x08AB6C34u;
                    *H(ARG(0) + 18) = (uint16_t)S16(c->r[5]);
                    *H(ARG(0) + 22) = (uint16_t)S16(c->r[5] + 2);
                    *H(ARG(0) + 86) = *H(c->r[16] + 86);
                    c->r[5] = *W(c->r[16] + 148);
                    *W(ARG(0) + 148) = c->r[5];
                    c->r[6] = c->r[17] + c->r[17];
                }
            }
        }
    }
    tail_s0_s1(c);
}

void f_088D3E9C(Cpu *c); void f_088D3D94(Cpu *c); void f_08830334(Cpu *c);

/* (object, x, y): r2 the 8-bit angle from the object (+18, +22) to the point: 0x40 / 0xC0 straight
 * across, else the octant of the signs and the 0x08A85EE0 / 0x08A85EE4 tables with the ratio of the
 * smaller to the larger distance * 32. */
SFA_FUNC(08961498, angle_to_point) {
    c->r[7] = (uint32_t)S16(ARG(0) + 18);
    c->r[5] = (uint32_t)(int32_t)(int16_t)c->r[5];
    c->r[6] = (uint32_t)(int32_t)(int16_t)c->r[6];
    c->r[8] = (uint32_t)S16(ARG(0) + 22);
    c->r[6] -= c->r[8];
    ARG(0) = c->r[5] - c->r[7];
    if (c->r[6] == 0) {
        c->r[2] = (int32_t)ARG(0) > 0 ? 0x40 : 0xC0;
        return;
    }
    c->r[7] = (int32_t)c->r[6] >= 0 ? 0 : 0x80;
    c->r[2] = c->r[7];
    c->r[5] = (int32_t)c->r[6] < 0 ? 0 - c->r[6] : c->r[6];
    if (ARG(0) == 0) return;
    c->r[6] = (uint32_t)((int32_t)c->r[7] >> 1);
    c->r[6] = (int32_t)ARG(0) < 0 ? (c->r[6] | 0x80) & 0xFF : c->r[6] & 0xFF;
    c->r[7] = (int32_t)ARG(0) < 0 ? 0 - ARG(0) : ARG(0);
    ARG(0) = c->r[7];
    c->r[8] = (int32_t)c->r[7] < (int32_t)c->r[5];
    if (ARG(0) == c->r[5]) {
        ARG(0) = (uint32_t)((int32_t)c->r[6] >> 6) + 0x08A85EE0u;
        c->r[5] = 0x08A85EE0u;
        c->r[2] = *B(ARG(0));
        return;
    }
    c->r[6] = (uint32_t)((int32_t)c->r[6] >> 1);
    if (c->r[8] != 0) {
        c->r[6] &= 0xFF;
        ARG(0) = c->r[5];
        c->r[8] = c->r[6] & 0xE0;
        c->r[5] = ((uint32_t)((int32_t)c->r[8] >> 5) | ((c->r[6] & 0x1F) << 3)) & 0xFF;
        c->r[6] = c->r[7] << 16;
    } else {
        c->r[6] |= 0x80;
        c->r[7] = c->r[6] & 0xFF;
        c->r[6] = c->r[5] << 16;
        c->r[8] = c->r[7] & 0xE0;
        c->r[5] = ((uint32_t)((int32_t)c->r[8] >> 5) | ((c->r[7] & 0x1F) << 3)) & 0xFF;
    }
    DIV(c, c->r[6], ARG(0));
    c->r[5] = *B(c->r[5] + 0x08A85EE4u);
    c->r[6] = c->r[5] & 1;
    c->r[7] = c->lo << 5;
    ARG(0) = (((c->r[7] & 0xFFFF0000u) >> 16) | ((c->r[7] & 0xFFFF) << 16)) & 0x1F;
    c->r[7] = (c->r[7] & 0xFFFF) << 16;
    if (c->r[6] != 0) {
        c->r[5] = (c->r[5] - 1) & 0xFF;
        c->r[2] = (c->r[5] - ARG(0)) & 0xFF;
    } else {
        c->r[2] = (c->r[5] + ARG(0)) & 0xFF;
    }
}

/* (object, +88 the owner): the next step at +4, its offsets and states clear, +255 5 and its tables
 * (+356 0x08AAE4AC, +128 0x08AAF22C, +200 0x08AAEFA6), 0x088D3E9C (0); thrown from the owner 0xA0 / 0x80
 * / 0x60 (+194 0..2) behind its facing at 0xD0 up (+96 0x80000 the other way, +100 -0x90000), 0x088D3D94
 * (0x08AAE05C, 0), with the owner's look, +12, +13, facing, shown, +140 -1 and +171 set. */
SFA_FUNC(089C5C70, throw_from_owner_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(c->r[16] + 88);
    *H(c->r[16] + 112) = 0;
    *B(c->r[16] + 4) = (uint8_t)(*B(c->r[16] + 4) + 1);
    *B(c->r[16] + 7) = 0;
    *H(c->r[16] + 114) = (uint16_t)S16(c->r[16] + 112);
    *B(c->r[16] + 123) = 0;
    *B(c->r[16] + 255) = 5;
    *W(c->r[16] + 356) = 0x08AAE4ACu;
    *W(c->r[16] + 128) = 0x08AAF22Cu;
    *W(c->r[16] + 200) = 0x08AAEFA6u;
    ARG(0) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[5] = 0;
    c->r[31] = 0x089C5CE0u; f_088D3E9C(c);
    int32_t k = (int32_t)S8(c->r[17] + 194);
    ARG(0) = (uint32_t)S16(c->r[17] + 18);
    if (k == 0) c->r[5] = 0xA0;
    else if (k == 1) c->r[5] = 0x80;
    else if (k == 2) c->r[5] = 0x60;
    else if (k > 2) c->r[5] = 0;
    else c->r[5] = (uint32_t)k;
    c->r[6] = *B(c->r[17] + 11);
    if (c->r[6] != 0) {
        *H(c->r[16] + 18) = (uint16_t)(ARG(0) - c->r[5]);
        *W(c->r[16] + 96) = 0x80000;
    } else {
        *H(c->r[16] + 18) = (uint16_t)(ARG(0) + c->r[5]);
        *W(c->r[16] + 96) = 0xFFF80000u;
    }
    *H(c->r[16] + 22) = (uint16_t)((uint32_t)S16(c->r[17] + 22) + 0xD0);
    *W(c->r[16] + 100) = 0xFFF70000u;
    *W(c->r[16] + 108) = 0;
    ARG(0) = c->r[16]; c->r[5] = 0x08AAE05Cu; c->r[6] = 0;
    c->r[31] = 0x089C5D84u; f_088D3D94(c);
    *H(c->r[16] + 24) = *H(c->r[17] + 24);
    *B(c->r[16] + 140) = 0xFF;
    *B(c->r[16] + 12) = (uint8_t)S8(c->r[17] + 12);
    *B(c->r[16] + 13) = *B(c->r[17] + 13);
    ARG(0) = *B(c->r[17] + 11);
    *B(c->r[16] + 1) = 1;
    *B(c->r[16] + 11) = (uint8_t)ARG(0);
    *B(c->r[16] + 123) = 0;
    *B(c->r[16] + 142) = 0;
    ARG(0) = 1; c->r[5] = 1;
    *B(c->r[16] + 171) = 1;
    tail_s0_s1(c);
}

/* (fighter, record, slot, character, colour, mode): the record's pick for the slot (+3, +6, +9, +18
 * clear): colour 3 and mode 6 rolled from 0x08A12000 / 0x08A12008, the shadow characters swapped (4 <->
 * 0x12, 6 <-> 0x14) by colour -1, and the mode moved on (kept under 6) when the same character (or the
 * 0x15 / 0x25 pair, by 0x08830334) already uses it (s0..s6 and ra kept at +16, 0x30 frame). */
SFA_FUNC(08838E98, record_pick) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[19];
    *W(c->r[29] + 32) = c->r[20];
    *W(c->r[29] + 36) = c->r[21];
    c->r[18] = (uint32_t)(int32_t)(int8_t)c->r[6];
    c->r[19] = (uint32_t)(int32_t)(int8_t)c->r[7];
    c->r[20] = (uint32_t)(int32_t)(int8_t)c->r[8];
    c->r[21] = (uint32_t)(int32_t)(int8_t)c->r[9];
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 40) = c->r[22];
    c->r[6] = 3;
    c->r[22] = 6;
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 44) = c->r[31];
    c->r[17] = c->r[5];
    if (c->r[20] == c->r[6]) {
        c->r[31] = 0x08838EF8u; f_08821368(c);
        c->r[5] = 0x08A12000u;
        c->r[20] = (uint32_t)S8((c->r[2] & 7) + c->r[5]);
    }
    if (c->r[21] == c->r[22]) {
        c->r[31] = 0x08838F1Cu; f_08821368(c);
        c->r[5] = 0x08A12008u;
        c->r[21] = (uint32_t)S8((c->r[2] & 7) + c->r[5]);
    }
    ARG(0) = 0xFFFFFFFFu;
    if (c->r[20] == ARG(0)) {
        if (c->r[19] == 4) c->r[19] = 0x12;
        if (c->r[19] == c->r[22]) c->r[19] = 0x14;
    } else {
        if (c->r[19] == 0x12) c->r[19] = 4;
        if (c->r[19] == 0x14) c->r[19] = 6;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 338);
    c->r[31] = 0x08838F78u; f_08830334(c);
    c->r[22] = c->r[2] & 0xFF;
    ARG(0) = c->r[19];
    c->r[31] = 0x08838F84u; f_08830334(c);
    ARG(0) = c->r[2] & 0xFF;
    c->r[5] = 0x15;
    c->r[6] = 0x25;
    int same = c->r[22] == ARG(0) || (c->r[22] == c->r[5] && ARG(0) == c->r[6])
               || (c->r[22] == c->r[6] && ARG(0) == c->r[5]);
    if (same) {
        ARG(0) = (uint32_t)S8(c->r[16] + 376);
        if (ARG(0) == c->r[21]) {
            c->r[21] = (uint32_t)(int32_t)(int8_t)(c->r[21] + 1);
            if (!((int32_t)c->r[21] < 6)) c->r[21] = 0;
        }
    }
    ARG(0) = c->r[17] + c->r[18];
    *B(ARG(0) + 3) = (uint8_t)c->r[19];
    *B(ARG(0) + 6) = (uint8_t)c->r[20];
    *B(ARG(0) + 9) = (uint8_t)c->r[21];
    *B(ARG(0) + 18) = 0;
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[19] = *W(c->r[29] + 28);
    c->r[20] = *W(c->r[29] + 32);
    c->r[21] = *W(c->r[29] + 36);
    c->r[22] = *W(c->r[29] + 40);
    c->r[31] = *W(c->r[29] + 44);
    c->r[29] += 0x30;
}

/* a * b into lo/hi, the low word back. */
static uint32_t mul_lo(Cpu *c, uint32_t a, uint32_t b) {
    int64_t m = (int64_t)(int32_t)a * (int32_t)b;
    c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
    return c->lo;
}

/* (window): in mode 1 sub 2 or mode 4 (+8/+10 of 0x08E75910) the yes/no prompt (0x08A12DBE with +9 -0x64,
 * then 0x089FE9D4 / 0x089FE9D8 lit by the choice +1 of 0x09524AE8, +10 0x85 / 0x67); otherwise the five
 * 12-byte entries of 0x08A12D78 drawn with the chosen one lit and +10 from 0x08A12DB4 (s0..s3 and ra kept
 * at +32, 0x40 frame). */
SFA_FUNC(088432FC, prompt_or_list_texts) {
    c->r[29] -= 0x40;
    *W(c->r[29] + 32) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 0x08E75910u;
    *W(c->r[29] + 36) = c->r[17];
    c->r[5] = *H(ARG(0) + 8);
    c->r[17] = 0x08A12D78u;
    *W(c->r[29] + 40) = c->r[18];
    c->r[18] = 0x09524AE8u;
    c->r[6] = 1;
    *W(c->r[29] + 44) = c->r[19];
    *W(c->r[29] + 48) = c->r[31];
    int prompt = (c->r[5] == c->r[6] && *H(ARG(0) + 10) == 2) || c->r[5] == 4;
    if (prompt) {
        ARG(0) = 0x08A12DBEu;
        *B(ARG(0) + 9) = 0x9C;
        c->r[5] = 3; c->r[6] = 0x8A; c->r[7] = 0x52; c->r[8] = 9;
        c->r[31] = 0x0884337Cu; f_0880A6CC(c);
        c->r[5] = *B(c->r[18] + 1);
        c->r[8] = c->r[5] == 0 ? 3 : 9;
        ARG(0) = 0x089FE9D4u; c->r[5] = 3; c->r[6] = 0xAE; c->r[7] = 0x6C;
        c->r[31] = 0x088433A8u; f_0880A6CC(c);
        c->r[5] = *B(c->r[18] + 1);
        c->r[8] = c->r[5] != 0 ? 3 : 9;
        ARG(0) = 0x089FE9D8u; c->r[5] = 3; c->r[6] = 0xB4; c->r[7] = 0x8A;
        c->r[31] = 0x088433D4u; f_0880A6CC(c);
        c->r[5] = *B(c->r[18] + 1);
        ARG(0) = c->r[5] == 0 ? 0x85 : 0x67;
        *H(c->r[16] + 10) = (uint16_t)ARG(0);
    } else {
        c->r[19] = 0;
        do {
            c->r[5] = *B(c->r[18] + 1);
            c->r[8] = c->r[19] == c->r[5] ? 3 : 9;
            ARG(0) = *W(c->r[17]);
            c->r[5] = *B(c->r[17] + 4);
            c->r[6] = (uint32_t)S16(c->r[17] + 6);
            c->r[7] = (uint32_t)S16(c->r[17] + 8);
            c->r[31] = 0x08843418u; f_0880A6CC(c);
            c->r[19] = (c->r[19] + 1) & 0xFF;
            c->r[17] += 0xC;
            c->r[5] = (int32_t)c->r[19] < 5;
        } while (c->r[5] != 0);
        ARG(0) = *B(c->r[18] + 1);
        c->r[5] = 0x08A12DB4u;
        *H(c->r[16] + 10) = (uint16_t)S16(ARG(0) + ARG(0) + c->r[5]);
    }
    c->r[16] = *W(c->r[29] + 32);
    c->r[17] = *W(c->r[29] + 36);
    c->r[18] = *W(c->r[29] + 40);
    c->r[19] = *W(c->r[29] + 44);
    c->r[31] = *W(c->r[29] + 48);
    c->r[29] += 0x40;
}

/* (counter): the win counter shown (look 7 at (0x100, 0xC8), frame list 0x08B026D4 at +156): the side's
 * wins (+478 of 0x092E3EA0 / 0x092E4338, +116 when 2 or more) as three digit glyphs 0x232 + digit
 * (leading zeros blank 0x4000) at -0x60, -0x20 and 0x20 (the last marked 0x8000), then 0x0882196C
 * (0x08A25198). */
SFA_FUNC(08883C0C, win_counter_setup) {
    c->r[29] -= 0x20;
    *B(ARG(0) + 4) = (uint8_t)(*B(ARG(0) + 4) + 1);
    c->r[10] = 1;
    *B(ARG(0) + 9) = 1;
    *H(ARG(0) + 86) = 8;
    *W(ARG(0) + 148) = 6;
    *B(ARG(0) + 14) = 0;
    *B(ARG(0) + 13) = 3;
    *B(ARG(0) + 12) = 1;
    *H(ARG(0) + 24) = 7;
    *H(ARG(0) + 18) = 0x100;
    *H(ARG(0) + 22) = 0xC8;
    *H(ARG(0) + 20) = 0;
    c->r[8] = 0x08B026D4u;
    *H(ARG(0) + 16) = 0;
    *W(ARG(0) + 156) = c->r[8];
    c->r[5] = (uint32_t)S8(0x08E75910u + 53);
    c->r[7] = 0x20;
    c->r[9] = c->r[5] & 1;
    c->r[6] = 0x232;
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = c->r[8] + 6;
    c->r[9] = *H((c->r[9] != 0 ? 0x092E3EA0u : 0x092E4338u) + 478);
    c->r[11] = c->r[9] < 2u;
    *B(ARG(0) + 116) = c->r[11] != 0 ? 0 : (uint8_t)c->r[10];
    c->r[10] = 0x64;
    DIVU(c, c->r[9], c->r[10]);
    c->r[2] = 0xA;
    c->r[11] = 0xFFFFFFA0u;
    *H(c->r[8]) = (uint16_t)c->r[11];
    *H(c->r[8] + 2) = (uint16_t)c->r[7];
    c->r[3] = c->hi;
    DIVU(c, c->r[9], c->r[10]);
    c->r[11] = c->lo;
    DIVU(c, c->r[3], c->r[2]);
    c->r[11] += 0x232;
    c->r[10] = c->lo;
    DIVU(c, c->r[3], c->r[2]);
    c->r[10] += 0x232;
    c->r[9] = c->hi + 0x232;
    if (c->r[11] == c->r[6]) { c->r[2] = 0x4000; *H(c->r[8] + 4) = 0x4000; }
    else *H(c->r[8] + 4) = (uint16_t)c->r[11];
    c->r[8] = c->r[5];
    c->r[5] = 0xFFFFFFE0u;
    *H(c->r[8]) = (uint16_t)c->r[5];
    *H(c->r[8] + 2) = (uint16_t)c->r[7];
    if (c->r[11] == c->r[6] && c->r[10] == c->r[6]) { c->r[5] = 0x4000; *H(c->r[8] + 4) = 0x4000; }
    else *H(c->r[8] + 4) = (uint16_t)c->r[10];
    c->r[5] = c->r[8] + 6;
    *H(c->r[5]) = (uint16_t)c->r[7];
    c->r[6] = c->r[9] | 0x8000;
    *H(c->r[5] + 2) = (uint16_t)c->r[7];
    *H(c->r[5] + 4) = (uint16_t)c->r[6];
    c->r[5] = 0x08A25198u;
    c->r[31] = 0x08883D7Cu; f_0882196C(c);
    frame_out(c);
}

/* (fader, scene): until its +82 step passes +137 (then step 2) the +136 * 16 colours of the scene's
 * (+284) +80 palette faded towards their grey by +82 / +137 into palette entry +120 of 0x092DF980, the
 * dirty flag at 0x092E0980 set and +82 on. */
SFA_FUNC(089CEC04, palette_fade_to_grey) {
    c->r[6] = *B(ARG(0) + 120);
    c->r[8] = (uint32_t)S8(ARG(0) + 80);
    c->r[7] = (c->r[6] << 5) + 0x092DF980u;
    c->r[5] = *W(c->r[5] + 284);
    c->r[9] = (uint32_t)S8(ARG(0) + 136);
    c->r[6] = c->r[5] + (c->r[8] << 5);
    c->r[5] = c->r[9] << 4;
    c->r[8] = (uint32_t)S8(ARG(0) + 137);
    c->r[9] = (uint32_t)S16(ARG(0) + 82);
    c->r[8] = (int32_t)c->r[8] < (int32_t)c->r[9];
    c->r[5] &= 0xFFFF;
    if (c->r[8] != 0) {
        c->r[5] = 2;
        *B(ARG(0) + 4) = 2;
        return;
    }
    c->r[3] = 0;
    c->r[8] = (int32_t)c->r[3] < (int32_t)c->r[5];
    if (c->r[8] != 0) {
        do {
            c->r[9] = *H(c->r[6]);
            c->r[10] = (uint32_t)((int32_t)c->r[9] >> 5) & 0x1F;
            c->r[11] = (uint32_t)((int32_t)c->r[9] >> 10) & 0x1F;
            c->r[2] = (uint32_t)((int32_t)c->r[9] >> 15) & 0xFF;
            c->r[9] &= 0x1F;
            c->r[8] = (uint32_t)((int32_t)(c->r[11] * 2 + c->r[10] * 12 + c->r[9] * 2) >> 5) & 0xFF;
            c->r[12] = (int32_t)c->r[8] < 32;
            if (c->r[12] == 0) c->r[8] = 0x1F;
            c->r[12] = (uint32_t)S16(ARG(0) + 82);
            c->r[13] = c->r[8] - c->r[11];
            c->r[15] = mul_lo(c, c->r[13], c->r[12]);
            c->r[13] = c->r[8] - c->r[10];
            c->r[14] = (uint32_t)S8(ARG(0) + 137);
            c->r[8] -= c->r[9];
            c->r[13] = mul_lo(c, c->r[13], c->r[12]);
            DIV(c, c->r[15], c->r[14]);
            c->r[2] <<= 15;
            c->r[3] = (c->r[3] + 1) & 0xFFFF;
            c->r[6] += 2;
            c->r[15] = (int32_t)c->r[3] < (int32_t)c->r[5];
            c->r[24] = c->lo;
            c->r[8] = mul_lo(c, c->r[8], c->r[12]);
            DIV(c, c->r[13], c->r[14]);
            c->r[11] = (((c->r[11] + c->r[24]) & 0xFF) << 10) + c->r[2];
            c->r[2] = c->lo;
            DIV(c, c->r[8], c->r[14]);
            c->r[8] = (((c->r[10] + c->r[2]) & 0xFF) << 5) + c->r[11];
            c->r[10] = c->lo;
            c->r[9] = (c->r[9] + c->r[10]) & 0xFF;
            c->r[8] += c->r[9];
            *H(c->r[7]) = (uint16_t)c->r[8];
            c->r[7] += 2;
        } while (c->r[15] != 0);
    }
    c->r[5] = 1;
    *W(0x092E0980u) = c->r[5];
    c->r[5] = (uint32_t)S16(ARG(0) + 82) + 1;
    *H(ARG(0) + 82) = (uint16_t)c->r[5];
}

void f_0881781C(Cpu *c); void f_08819498(Cpu *c); void f_0881A8E0(Cpu *c); void f_0881B7C8(Cpu *c);
void f_0881AB28(Cpu *c); void f_08830384(Cpu *c); void f_0883021C(Cpu *c);

/* (menu): the three-line choice (+1) moved by the pad word 0x08B014D8 (bit 8 up, bit 4 down, wrapped
 * 0..2; sound 0x38), bit 0x100 cancels (sound 0x2F, +0 4), 0x8080 confirms (sound 0x39, +0 the choice
 * + 2, 0x0881781C); then the three texts 0x089FE080 / 0x089FE088 / 0x089FE090 at (0x98, 0x68 / 0x88 /
 * 0xA8) lit from the choice's row of 0x08A077E4 (s0, s1 and ra kept at +32, 0x30 frame). */
SFA_FUNC(0881753C, three_choice_menu) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 36) = c->r[17];
    c->r[17] = 0x08B00000u;
    c->r[5] = *W(c->r[17] + 5336);
    *W(c->r[29] + 32) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 40) = c->r[31];
    if (c->r[5] & 8) {
        *B(c->r[16] + 1) = (uint8_t)((uint32_t)S8(c->r[16] + 1) - 1);
        if (S8(c->r[16] + 1) < 0) *B(c->r[16] + 1) = 2;
    }
    if (*W(c->r[17] + 5336) & 4) {
        *B(c->r[16] + 1) = (uint8_t)((uint32_t)S8(c->r[16] + 1) + 1);
        if (!(S8(c->r[16] + 1) < 3)) *B(c->r[16] + 1) = 0;
    }
    ARG(0) = *W(c->r[17] + 5336);
    if (ARG(0) & 0xC) {
        ARG(0) = 0; c->r[5] = 0x38; c->r[6] = 0xC0;
        c->r[31] = 0x088175D0u; f_0887C4CC(c);
        ARG(0) = *W(c->r[17] + 5336);
    }
    c->r[5] = ARG(0) & 0x100;
    ARG(0) &= 0x8080;
    if (c->r[5] != 0) {
        ARG(0) = 0; c->r[5] = 0x2F; c->r[6] = 0xC0;
        c->r[31] = 0x088175F0u; f_0887C4CC(c);
        *B(c->r[16]) = 4;
    } else if (ARG(0) != 0) {
        ARG(0) = 0; c->r[5] = 0x39; c->r[6] = 0xC0;
        c->r[31] = 0x08817610u; f_0887C4CC(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 1) + 2;
        *B(c->r[16]) = (uint8_t)ARG(0);
        c->r[31] = 0x08817620u; f_0881781C(c);
    }
    static const uint32_t txt[3] = { 0x089FE080u, 0x089FE088u, 0x089FE090u };
    static const uint32_t ra[3] = { 0x08817654u, 0x08817680u, 0x088176ACu };
    c->r[17] = 0x08A077E4u;
    for (int k = 0; k < 3; k++) {
        c->r[8] = *B((uint32_t)S8(c->r[16] + 1) * 3 + c->r[17] + (uint32_t)k);
        ARG(0) = txt[k]; c->r[5] = 2; c->r[6] = 0x98; c->r[7] = 0x68 + 0x20 * (uint32_t)k;
        c->r[31] = ra[k]; f_0880A6CC(c);
    }
    c->r[16] = *W(c->r[29] + 32);
    c->r[17] = *W(c->r[29] + 36);
    c->r[31] = *W(c->r[29] + 40);
    c->r[29] += 0x30;
}

/* (tail, a0 the step, s0 the player, s1..s3 the three objects): s2 at the step after a0 with +60 0; s1
 * at step 0 to state 8 and step 1, otherwise (with 0x0951F950) its look: 0x7A by 0x08819498 for the
 * player's +308 row 0, else 0xFF by 0x0881A8E0 with the row's word of 0x08A07918; then s3 as 0x0881A510
 * (batch 473): at step 0 state 6 and step 1, otherwise (with +304 of 0x0951F950) by the row's +8:
 * 0x0881B7C8 for row 2, else 0x0881AB28 (+3 0xDA for row 0, else 0xFF); then s0..s4 and ra back from +16
 * and the 0x30 frame gone. */
SFA_FUNC(0881A48C, three_objects_tail) {
    *W(c->r[18] + 60) = 0;
    *B(c->r[18] + 7) = (uint8_t)(ARG(0) + 1);
    ARG(0) = *B(c->r[17] + 7);
    c->r[5] = 8;
    if (ARG(0) == 0) {
        *W(c->r[17] + 60) = c->r[5];
        *B(c->r[17] + 131) = 0;
        *B(c->r[17] + 7) = (uint8_t)(ARG(0) + 1);
    } else if (*B(0x0951F950u) != 0) {
        if (*W(c->r[16] + 308) == 0) {
            *B(c->r[17] + 3) = 0x7A;
            ARG(0) = c->r[17]; c->r[31] = 0x0881A4D0u; f_08819498(c);
        } else {
            *B(c->r[17] + 3) = 0xFF;
            c->r[5] = *W(*W(c->r[16] + 308) * 12 + 0x08A07918u);
            ARG(0) = c->r[17]; c->r[31] = 0x0881A508u; f_0881A8E0(c);
        }
    }
    ARG(0) = *B(c->r[19] + 7);
    c->r[5] = 6;
    if (ARG(0) == 0) {
        *W(c->r[19] + 60) = c->r[5];
        *B(c->r[19] + 131) = 0;
        *B(c->r[19] + 7) = (uint8_t)(ARG(0) + 1);
    } else if (*B(0x0951F950u + 304) != 0) {
        ARG(0) = *W(c->r[16] + 308);
        c->r[5] = 0x08A07918u;
        if (ARG(0) == 2) {
            *B(c->r[19] + 3) = 0xFF;
            c->r[5] = *W(*W(c->r[16] + 308) * 12 + c->r[5] + 8);
            ARG(0) = c->r[19];
            c->r[31] = 0x0881A580u; f_0881B7C8(c);
        } else {
            *B(c->r[19] + 3) = ARG(0) == 0 ? 0xDA : 0xFF;
            c->r[16] = *W(*W(c->r[16] + 308) * 12 + c->r[5] + 8);
            ARG(0) = c->r[19]; c->r[5] = c->r[16];
            c->r[31] = 0x0881A5DCu; f_0881AB28(c);
        }
    }
    for (int k = 0; k < 5; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}

/* (mode, state): the partner pair (0x092E47D0, 0x092E4C68) for the side by +53: the first CPU of the
 * +72 list (0x09517988) that 0x08830384 turns down picks its two characters from the 3-byte rows of
 * 0x08A0EEA8 (from row 10 with +191), shadowed (4 -> 0x12, 6 -> 0x14) for colour 0xFF of 0x095179B0, and
 * its colour; then the state's +100 from 0x0883021C (s0..s5 and ra kept at +20, 0x30 frame). */
SFA_FUNC(0882F630, pick_partner_pair) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 40) = c->r[21];
    c->r[6] = (uint32_t)S8(ARG(0) + 53);
    c->r[21] = 0x095179B0u;
    c->r[7] = 2;
    for (int k = 0; k < 5; k++) *W(c->r[29] + 20 + 4 * k) = c->r[16 + k];
    *W(c->r[29] + 44) = c->r[31];
    c->r[16] = c->r[5];
    c->r[18] = c->r[6] == c->r[7] ? 0x092E4338u : 0x092E3EA0u;
    c->r[17] = S8(ARG(0) + 191) != 0 ? 0x1E : 0;
    c->r[19] = 0;
    if ((int32_t)S16(c->r[16] + 72) >= 0) {
        c->r[20] = 0x09517988u;
        for (;;) {
            ARG(0) = *B(c->r[19] + c->r[20]);
            c->r[5] = c->r[18];
            c->r[31] = 0x0882F6B4u; f_08830384(c);
            if (c->r[2] == 0) break;
            c->r[19] += 1;
            c->r[17] += 3;
            if ((int32_t)S16(c->r[16] + 72) < (int32_t)c->r[19]) break;
        }
    }
    ARG(0) = c->r[17] + 0x08A0EEA8u;
    c->r[5] = (uint32_t)S8(ARG(0));
    ARG(0) = (uint32_t)S8(ARG(0) + 1);
    *B(c->r[29] + 16) = (uint8_t)c->r[5];
    c->r[17] = *B(c->r[19] + c->r[21]);
    *B(c->r[29] + 17) = (uint8_t)ARG(0);
    ARG(0) = 0xFF;
    if (c->r[17] == ARG(0)) {
        for (ARG(0) = 0; (int32_t)ARG(0) < 2; ARG(0)++) {
            c->r[5] = c->r[29] + ARG(0);
            c->r[10] = *B(c->r[5] + 16);
            if (c->r[10] == 4) *B(c->r[5] + 16) = 0x12;
            c->r[10] = *B(c->r[5] + 16);
            if (c->r[10] == 6) *B(c->r[5] + 16) = 0x14;
        }
        c->r[5] = 1; c->r[6] = 4; c->r[7] = 0x12; c->r[8] = 6; c->r[9] = 0x14;
    }
    c->r[5] = 0x092E47D0u;
    c->r[6] = 0x092E4C68u;
    *B(c->r[5] + 338) = *B(c->r[29] + 16);
    *B(c->r[6] + 338) = *B(c->r[29] + 17);
    ARG(0) = (uint32_t)S8(c->r[5] + 338);
    *B(c->r[5] + 386) = (uint8_t)c->r[17];
    *B(c->r[6] + 386) = (uint8_t)c->r[17];
    c->r[31] = 0x0882F76Cu; f_0883021C(c);
    *H(c->r[16] + 100) = (uint16_t)c->r[2];
    for (int k = 0; k < 6; k++) c->r[16 + k] = *W(c->r[29] + 20 + 4 * k);
    c->r[31] = *W(c->r[29] + 44);
    c->r[29] += 0x30;
}

/* (tail, s3, s5..s7 the texts, s1 the line, fp the third line's number, s2 the slot, s4 the rows): the
 * four lines (x 0x68, y 0x98..0xC8; lit for lines 9, fp and 0xB), then the slot's (+4) 20-byte row of
 * seven halves: each from 15 up drawn by its text of 0x08A37B44 at (0xB0, 0x18 + 16 per entry); then
 * s0..s7, fp and ra back from +32 and the 0x50 frame gone. */
SFA_FUNC(088B99B0, menu_four_lines_seven_tail_b) {
    ARG(0) = c->r[19]; c->r[5] = 1; c->r[6] = 0x68; c->r[7] = 0x98; c->r[8] = 0xA;
    c->r[31] = 0x088B99C8u; f_0880A6CC(c);
    ARG(0) = c->r[21]; c->r[5] = 1; c->r[6] = 0x68; c->r[7] = 0xA8;
    if (c->r[17] == 9) { c->r[8] = 0xB; c->r[31] = 0x088B99ECu; }
    else { c->r[8] = 0xA; c->r[31] = 0x088B9A08u; }
    f_0880A6CC(c);
    ARG(0) = c->r[22]; c->r[5] = 1; c->r[6] = 0x68; c->r[7] = 0xB8;
    if (c->r[17] == c->r[30]) { c->r[8] = 0xB; c->r[31] = 0x088B9A28u; }
    else { c->r[8] = 0xA; c->r[31] = 0x088B9A48u; }
    f_0880A6CC(c);
    ARG(0) = c->r[23]; c->r[5] = 1; c->r[6] = 0x68; c->r[7] = 0xC8;
    if (c->r[17] == 0xB) { c->r[8] = 0xB; c->r[31] = 0x088B9A6Cu; }
    else { c->r[8] = 0xA; c->r[31] = 0x088B9A98u; }
    f_0880A6CC(c);
    ARG(0) = (uint32_t)S8(c->r[18] + 4);
    c->r[5] = ARG(0) << 4;
    ARG(0) <<= 2;
    c->r[16] = c->r[20] + c->r[5] + ARG(0);
    c->r[18] = 0x08A37B44u;
    c->r[17] = 0;
    do {
        ARG(0) = *H(c->r[16]);
        c->r[5] = (int32_t)ARG(0) < 15;
        c->r[16] += 2;
        if (c->r[5] == 0) {
            ARG(0) = *W((ARG(0) << 2) + c->r[18]);
            c->r[7] = (c->r[17] << 4) + 0x18;
            c->r[5] = 1; c->r[6] = 0xB0; c->r[8] = 0xB;
            c->r[31] = 0x088B9AECu; f_0880A6CC(c);
        }
        c->r[17] = (c->r[17] + 1) & 0xFF;
        ARG(0) = (int32_t)c->r[17] < 7;
    } while (ARG(0) != 0);
    for (int k = 0; k < 8; k++) c->r[16 + k] = *W(c->r[29] + 32 + 4 * k);
    c->r[30] = *W(c->r[29] + 64);
    c->r[31] = *W(c->r[29] + 68);
    c->r[29] += 0x50;
}

void f_08863A50(Cpu *c); void f_08902528(Cpu *c); void f_0886CA2C(Cpu *c); void f_08861674(Cpu *c);
void f_088D2E04(Cpu *c); void f_0886163C(Cpu *c);

/* (fighter): +192 2 and +235 1; with +373, a negative +386 and +491 bit 8 the 7 move (+4 1, +6 7,
 * +236 2) by 0x08902528; otherwise step 3 with 0x08863A50, then, for +193 set and +194 1 with the
 * +290 low nibble 4, the 5 move (+4 1, +6 5) with look 1, +123 / +199 clear and action 0x20 (0x21 by
 * +78); else the look from the +194 half of 0x08A5146C and action 0x12 (0x18 by +78, +3 with +193)
 * + +194 (s0, s1 and ra kept at +16). */
SFA_FUNC(089017A8, fighter_pick_action_192) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 2;
    c->r[5] = (uint32_t)S8(c->r[16] + 373);
    *B(c->r[16] + 192) = 2;
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = 1;
    int seven = 0;
    if (c->r[5] != 0) {
        c->r[5] = (uint32_t)S8(c->r[16] + 386);
        if ((int32_t)c->r[5] < 0) {
            c->r[5] = (uint32_t)S8(c->r[16] + 491) & 8;
            seven = c->r[5] != 0;
            c->r[5] = 1;
        }
    }
    if (seven) {
        *B(c->r[16] + 4) = 1;
        c->r[5] = 7;
        *B(c->r[16] + 5) = 0;
        *B(c->r[16] + 6) = 7;
        *B(c->r[16] + 7) = 0;
        *B(c->r[16] + 236) = (uint8_t)ARG(0);
        *B(c->r[16] + 235) = (uint8_t)c->r[17];
        ARG(0) = c->r[16]; c->r[31] = 0x0890183Cu; f_08902528(c);
        tail_s0_s1(c);
        return;
    }
    ARG(0) = 3;
    *B(c->r[16] + 7) = 3;
    *B(c->r[16] + 235) = (uint8_t)c->r[17];
    ARG(0) = c->r[16]; c->r[31] = 0x08901800u; f_08863A50(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 193);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    if (c->r[5] != 0 && ARG(0) == c->r[17]) {
        c->r[5] = *H(c->r[16] + 290) & 0xF;
        c->r[6] = 4;
        if (c->r[5] == c->r[6]) {
            *B(c->r[16] + 4) = 1;
            ARG(0) = 5;
            *B(c->r[16] + 5) = 0;
            *B(c->r[16] + 6) = 5;
            *B(c->r[16] + 7) = 0;
            ARG(0) = c->r[16]; c->r[5] = 1;
            c->r[31] = 0x08901890u; f_0886CA2C(c);
            *B(c->r[16] + 123) = 0;
            *B(c->r[16] + 199) = 0;
            c->r[5] = (uint32_t)S8(c->r[16] + 78);
            ARG(0) = c->r[5] != 0 ? 0x21 : 0x20;
            c->r[5] = ARG(0) & 0xFFFF;
            ARG(0) = c->r[16]; c->r[31] = 0x089018B4u; f_08861674(c);
            tail_s0_s1(c);
            return;
        }
    }
    c->r[5] = 0x08A5146Cu;
    ARG(0) = ARG(0) + ARG(0) + c->r[5];
    c->r[5] = (uint32_t)S16(ARG(0));
    ARG(0) = c->r[16]; c->r[31] = 0x089018E0u; f_0886CA2C(c);
    c->r[6] = (uint32_t)S8(c->r[16] + 78);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[5] = c->r[6] == 0 ? 0x12 : 0x18;
    c->r[7] = (uint32_t)S8(c->r[16] + 193);
    c->r[6] = c->r[5];
    if (c->r[7] != 0) {
        c->r[5] += 3;
        c->r[6] = (uint32_t)(int32_t)(int16_t)c->r[5];
    }
    c->r[5] = (c->r[6] + ARG(0)) & 0xFFFF;
    ARG(0) = c->r[16]; c->r[31] = 0x0890191Cu; f_08861674(c);
    tail_s0_s1(c);
}

/* (object): +7 on; the pick (5 with +844 or +692 6, else byte +692 - 1 of 0x08AB5CBC, or a roll mod 6
 * into it for 0): under 6 it sets +828 and 0x088D2E04 (0: 0x24 / 0x11, 1: 0xE4 / 0x12, 2: 0x7E / 0x25,
 * 3: 0x60 / 0x26, 4: rolled 0x72 / 0x13 or 0x5A / 0x24, 5: 0x3C alone) with action 0x23 + (0, 1, 2, 2,
 * 3, 4), else action 0x23; by 0x0886163C (s0..s2 and ra kept at +16, 0x20 frame). */
SFA_FUNC(089C5EA4, pick_action_by_692) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 7) + 1;
    c->r[6] = *W(ARG(0) + 844);
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[6] != 0) {
        c->r[17] = 5;
    } else {
        ARG(0) = (uint32_t)S8(c->r[16] + 692);
        c->r[18] = 6;
        if (ARG(0) == c->r[18]) {
            c->r[17] = 5;
        } else {
            c->r[17] = 0x08AB5CBCu;
            if (ARG(0) == 0) {
                c->r[31] = 0x089C5F04u; f_08821368(c);
                DIV(c, c->r[2], c->r[18]);
                ARG(0) = c->hi + c->r[17];
                c->r[17] = *B(ARG(0));
            } else {
                ARG(0) += c->r[17];
                c->r[17] = *B(ARG(0) - 1);
            }
        }
    }
    ARG(0) = c->r[17] < 6u;
    c->r[5] = ARG(0) + 0x23;
    if (ARG(0) != 0) {
        static const uint32_t at[6] = { 5, 2, 3, 4, 5, 5 };
        c->r[1] = at[c->r[17]];
        switch (c->r[17]) {
        case 0:
            *W(c->r[16] + 828) = 0x24;
            ARG(0) = c->r[16]; c->r[5] = 0x11;
            c->r[31] = 0x089C5F60u; f_088D2E04(c);
            ARG(0) = 0;
            break;
        case 1:
            *W(c->r[16] + 828) = 0xE4;
            ARG(0) = c->r[16]; c->r[5] = 0x12;
            c->r[31] = 0x089C5F7Cu; f_088D2E04(c);
            ARG(0) = 1;
            break;
        case 2:
            *W(c->r[16] + 828) = 0x7E;
            ARG(0) = c->r[16]; c->r[5] = 0x25;
            c->r[31] = 0x089C5F98u; f_088D2E04(c);
            ARG(0) = 2;
            break;
        case 3:
            *W(c->r[16] + 828) = 0x60;
            ARG(0) = c->r[16]; c->r[5] = 0x26;
            c->r[31] = 0x089C5FB4u; f_088D2E04(c);
            ARG(0) = 2;
            break;
        case 4:
            c->r[31] = 0x089C5FC4u; f_08821368(c);
            ARG(0) = c->r[2] & 1;
            if ((int32_t)c->r[2] < 0) ARG(0) = 0 - ARG(0);
            if (ARG(0) != 0) {
                *W(c->r[16] + 828) = 0x5A;
                ARG(0) = c->r[16]; c->r[5] = 0x24;
                c->r[31] = 0x089C6008u; f_088D2E04(c);
            } else {
                *W(c->r[16] + 828) = 0x72;
                ARG(0) = c->r[16]; c->r[5] = 0x13;
                c->r[31] = 0x089C5FF0u; f_088D2E04(c);
            }
            ARG(0) = 3;
            break;
        default:
            *W(c->r[16] + 828) = 0x3C;
            ARG(0) = 4;
            break;
        }
        c->r[5] = ARG(0) + 0x23;
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089C6028u; f_0886163C(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

void f_089F3430(Cpu *c); void f_0881BD28(Cpu *c); void f_088192C0(Cpu *c); void f_0881C354(Cpu *c);

/* The script reader's words at 0x08AD9284..0x08AD9298: the two cursors (+4 / +0x0C the current, +8 /
 * +0x10 the next), the run flag (+0x14), the count (+0x16) and its limit (+0x18). */
#define SCR_CUR_A  0x08AD9284u
#define SCR_NEXT_A 0x08AD9288u
#define SCR_CUR_B  0x08AD928Cu
#define SCR_NEXT_B 0x08AD9290u
#define SCR_RUN    0x08AD9294u
#define SCR_COUNT  0x08AD9296u
#define SCR_LIMIT  0x08AD9298u

/* (): r2 the script step: both cursors move to their next; a new run skips a 0x17 (20 bytes) and an 8
 * (4) entry and takes the limit from a 0x41 entry, then counts on from 0; while the count is under the
 * limit it goes on (0); at the end of the limit the next half (0xFF: stop, -1) is the new limit (its
 * size) and both cursors step 2 more; -1 for an 0xFF entry. */
SFA_FUNC(08806028, script_step) {
    c->r[11] = 0x08AE0000u; c->r[10] = 0x08AE0000u; c->r[8] = 0x08AE0000u; c->r[7] = 0x08AE0000u;
    c->r[3] = 0x08AE0000u;
    c->r[9] = *W(SCR_NEXT_A);
    *W(SCR_CUR_A) = c->r[9];
    ARG(0) = *W(SCR_NEXT_B);
    *W(SCR_CUR_B) = ARG(0);
    ARG(0) = (uint32_t)S16(SCR_RUN);
    if (ARG(0) != 0) {
        c->r[6] = *W(SCR_CUR_B);
    } else {
        c->r[2] = (uint32_t)S16(c->r[9]);
        ARG(0) = c->r[2] & 0xFF;
        if (c->r[2] == 0xFF) { c->r[2] = 0xFFFFFFFFu; return; }
        c->r[5] = 0x17;
        if (ARG(0) == c->r[5]) {
            ARG(0) = *W(SCR_CUR_B);
            c->r[9] += 0x14;
            *W(SCR_CUR_A) = c->r[9];
            ARG(0) += 0x14;
            *W(SCR_CUR_B) = ARG(0);
            c->r[2] = (uint32_t)S16(c->r[9]);
            ARG(0) = c->r[2] & 0xFF;
        }
        c->r[5] = 8;
        if (ARG(0) == c->r[5]) {
            ARG(0) = *W(SCR_CUR_B);
            c->r[9] += 4;
            *W(SCR_CUR_A) = c->r[9];
            ARG(0) += 4;
            *W(SCR_CUR_B) = ARG(0);
        }
        c->r[5] = (uint32_t)S16(c->r[9]);
        c->r[9] += 2;
        c->r[5] &= 0xFF;
        c->r[6] = 0x41;
        *W(SCR_CUR_A) = c->r[9];
        if (c->r[5] == c->r[6]) {
            c->r[9] += 4;
            ARG(0) = (uint32_t)S16(c->r[9]);
            c->r[5] = 0x08AE0000u;
            c->r[6] = *W(SCR_CUR_B);
            c->r[9] += 2;
            *H(SCR_LIMIT) = (uint16_t)ARG(0);
            *W(SCR_CUR_A) = c->r[9];
            ARG(0) = c->r[6] + 8;
            *W(SCR_CUR_B) = ARG(0);
        }
        *H(SCR_RUN) = 1;
        ARG(0) = 0x08AE0000u;
        *H(SCR_COUNT) = 0;
        c->r[6] = *W(SCR_CUR_B);
    }
    ARG(0) = c->r[9] + 6;
    c->r[5] = c->r[6] + 6;
    *W(SCR_NEXT_A) = ARG(0);
    *W(SCR_NEXT_B) = c->r[5];
    ARG(0) = 0x08AE0000u;
    c->r[2] = (uint32_t)S16(SCR_COUNT);
    c->r[5] = 0x08AE0000u;
    c->r[12] = (uint32_t)S16(SCR_LIMIT);
    c->r[12] = (int32_t)c->r[2] < (int32_t)c->r[12];
    if (c->r[12] != 0) {
        c->r[5] = c->r[2] + 1;
        *H(SCR_COUNT) = (uint16_t)c->r[5];
        c->r[2] = 0;
        return;
    }
    c->r[2] = (uint32_t)S16(c->r[9]);
    c->r[12] = 0xFF;
    if (c->r[2] == c->r[12]) { *H(SCR_RUN) = 0; c->r[2] = 0xFFFFFFFFu; return; }
    if ((int32_t)c->r[2] < 0) c->r[2] = 0 - c->r[2];
    c->r[9] += 2;
    *H(SCR_LIMIT) = (uint16_t)c->r[2];
    c->r[5] = c->r[6] + 2;
    *W(SCR_CUR_A) = c->r[9];
    c->r[6] = c->r[9] + 6;
    *W(SCR_CUR_B) = c->r[5];
    c->r[5] += 6;
    *W(SCR_NEXT_A) = c->r[6];
    c->r[6] = 1;
    *W(SCR_NEXT_B) = c->r[5];
    *H(SCR_COUNT) = 1;
    c->r[2] = 0;
}

/* (base, x, words): the sixteen 8-byte pairs at words copied into the 0x20-strided column of base picked
 * by ((x - base) >> 7) & 0xFF from the 16-entry offset table 0x08A04BA0 (copied to the stack first; s0..s2
 * and ra kept at +80, 0x60 frame). */
SFA_FUNC(0880EC54, copy_pairs_to_column) {
    c->r[29] -= 0x60;
    *W(c->r[29] + 80) = c->r[16];
    *W(c->r[29] + 84) = c->r[17];
    *W(c->r[29] + 88) = c->r[18];
    c->r[17] = c->r[5];
    c->r[16] = c->r[6];
    c->r[18] = ARG(0);
    ARG(0) = c->r[29] + 0x10; c->r[5] = 0x08A04BA0u; c->r[6] = 0x40;
    *W(c->r[29] + 92) = c->r[31];
    c->r[31] = 0x0880EC88u; f_089F3430(c);
    ARG(0) = (((c->r[17] - c->r[18]) >> 7) & 0xFF) << 2;
    ARG(0) = *W(c->r[29] + ARG(0) + 16);
    c->r[7] = *W(c->r[16] + 4);
    c->r[6] = *W(c->r[16]);
    ARG(0) = c->r[18] + ARG(0);
    *W(ARG(0) + 4) = c->r[7];
    c->r[5] = c->r[16] + 8;
    *W(ARG(0)) = c->r[6];
    for (int k = 1; k < 16; k++) {
        c->r[7] = *W(c->r[5] + 4);
        c->r[6] = *W(c->r[5]);
        ARG(0) += 0x20;
        *W(ARG(0) + 4) = c->r[7];
        if (k < 15) c->r[5] += 8;
        *W(ARG(0)) = c->r[6];
    }
    c->r[16] = *W(c->r[29] + 80);
    c->r[17] = *W(c->r[29] + 84);
    c->r[18] = *W(c->r[29] + 88);
    c->r[31] = *W(c->r[29] + 92);
    c->r[29] += 0x60;
}

/* The shared end of 0x08819E1C / 0x08819E60, with a0 the +7 step of s4: s4 started (or, with bit 8 of
 * s2's +123, 0x088192C0 on s2); s1 started (look 0x70 + the low byte of the half at s0) or, with bit 1,
 * its look moved on (0x7A / 0x8E by 0x08819498, 0x90 by 0x0881C354 with 0x092E8A00, else 0x0881A8E0 or
 * 0x0881AB28 by +155); s3 started (look 0xD0 + that byte) or, with bit 4, by its look (0xE5: 0x0881AB28
 * with 0x092ECE00, 0xF0: with 0x092EDE00, else 0x092ECA00 by 0x0881A8E0 / 0x0881AB28 by +155); then
 * s0..s4 and ra back from +16 and the 0x30 frame gone. */
static void three_objects_step_end(Cpu *c) {
    if (ARG(0) == 0) {
        ARG(0) = 1;
        *B(c->r[20] + 7) = 1;
    } else {
        ARG(0) = *B(c->r[18] + 123) & 8;
        if (ARG(0) != 0) { ARG(0) = c->r[18]; c->r[31] = 0x08819EB0u; f_088192C0(c); }
    }
    ARG(0) = *B(c->r[17] + 7);
    if (ARG(0) == 0) {
        c->r[5] = (uint32_t)S16(c->r[16]);
        ARG(0) = 1;
        c->r[5] = (c->r[5] & 0xFF) + 0x70;
        *B(c->r[17] + 3) = (uint8_t)c->r[5];
        *B(c->r[17] + 7) = 1;
    } else if ((*B(c->r[18] + 123) & 1) != 0) {
        ARG(0) = *B(c->r[17] + 3);
        c->r[5] = 0x8E;
        if (ARG(0) == 0x7A || ARG(0) == 0x8E) {
            ARG(0) = c->r[17]; c->r[31] = 0x08819EFCu; f_08819498(c);
        } else {
            c->r[5] = ARG(0);
            c->r[6] = 0x90;
            ARG(0) = 0x092E8A00u;
            if (c->r[5] == c->r[6]) {
                c->r[5] = ARG(0);
                ARG(0) = c->r[17]; c->r[31] = 0x08819F24u; f_0881C354(c);
            } else {
                c->r[5] = (uint32_t)S8(c->r[17] + 155);
                int lit = c->r[5] != 0;
                c->r[5] = ARG(0);
                ARG(0) = c->r[17];
                if (lit) { c->r[31] = 0x08819F44u; f_0881A8E0(c); }
                else { c->r[31] = 0x08819F58u; f_0881AB28(c); }
            }
        }
    }
    ARG(0) = *B(c->r[19] + 7);
    if (ARG(0) == 0) {
        c->r[5] = (uint32_t)S16(c->r[16]);
        ARG(0) = 1;
        c->r[5] = (c->r[5] & 0xFF) + 0xD0;
        *B(c->r[19] + 3) = (uint8_t)c->r[5];
        *B(c->r[19] + 7) = 1;
    } else if ((*B(c->r[18] + 123) & 4) != 0) {
        c->r[5] = *B(c->r[19] + 3);
        c->r[6] = 0xE5;
        ARG(0) = 0x092E8A00u;
        if (c->r[5] == c->r[6]) {
            c->r[5] = ARG(0) + 0x4400;
            ARG(0) = c->r[19]; c->r[31] = 0x08819FB4u; f_0881AB28(c);
        } else {
            c->r[6] = 0xF0;
            int f0 = c->r[5] == c->r[6];
            c->r[5] = ARG(0) + 0x5400;
            if (f0) {
                ARG(0) = c->r[19]; c->r[31] = 0x08819FD0u; f_0881AB28(c);
            } else {
                c->r[5] = (uint32_t)S8(c->r[19] + 155);
                ARG(0) += 0x4000;
                int lit = c->r[5] != 0;
                c->r[5] = ARG(0);
                ARG(0) = c->r[19];
                if (lit) { c->r[31] = 0x08819FF0u; f_0881A8E0(c); }
                else { c->r[31] = 0x0881A004u; f_0881AB28(c); }
            }
        }
    }
    for (int k = 0; k < 5; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}

/* (tail, a0 s2's look): s2 by its look (0xB5: 0x0881A8E0 with 0x092EAE00, 0xC0: with 0x092EBE00, else
 * 0x0881BD28 with 0x092EAA00), then the three objects' shared end. */
SFA_FUNC(08819E1C, three_objects_by_look) {
    c->r[5] = 0x092E8A00u;
    c->r[6] = 0xB5;
    if (ARG(0) == c->r[6]) {
        c->r[5] += 0x2400;
        ARG(0) = c->r[18]; c->r[31] = 0x08819E38u; f_0881A8E0(c);
    } else {
        c->r[6] = 0xC0;
        if (ARG(0) != c->r[6]) {
            c->r[5] += 0x2000;
            ARG(0) = c->r[18]; c->r[31] = 0x08819E6Cu; f_0881BD28(c);
        } else {
            c->r[5] += 0x3400;
            ARG(0) = c->r[18]; c->r[31] = 0x08819E58u; f_0881A8E0(c);
        }
    }
    ARG(0) = *B(c->r[20] + 7);
    three_objects_step_end(c);
}

/* (tail, r5 the base): s2 by 0x0881BD28 with r5 + 0x2000, then the three objects' shared end (as
 * 0x08819E1C). */
SFA_FUNC(08819E60, three_objects_default_look) {
    c->r[5] += 0x2000;
    ARG(0) = c->r[18]; c->r[31] = 0x08819E6Cu; f_0881BD28(c);
    ARG(0) = *B(c->r[20] + 7);
    three_objects_step_end(c);
}

void f_089E0CF4(Cpu *c); void f_089E0EA4(Cpu *c); void f_0880A3C4(Cpu *c); void f_089E1618(Cpu *c);

/* (): the gauge strip: the quad list at 0x08B014DC (the corners 0x08B014EC, the colours 0x08B014FC from
 * the grey +23620 of 0x08E70000 tripled, the texture box 0x08B0150C, 4 corners) and the texture by the
 * +23634 entry of 0x08A054D0 (0x089E0CF4), 0xD0 at 0x08B0155C; then for the 0x092E88A0 object (started
 * on its first +7 step; drawn with bit 2 of +123) the scroll (+16 - +8) / +128 of 0x092E5F78 negated
 * into its +28, and four 256-wide quads (textures from 0x08A08AC8, 0x089E0EA4 each) from the object's
 * place scaled by the screen's +23016 / +23020 factors and the +23044 / +23052 centre, each drawn by
 * 0x089E1618 (0x80000060) with 0x0880A3C4 (1, 4) (f20 / f22 / f24, s0..s7, fp and ra kept, 0x50 frame). */
SFA_FUNC(0881A614, gauge_strip_quads) {
    c->r[29] -= 0x50;
    *W(c->r[29] + 60) = c->r[30];
    c->r[30] = 0x08B00000u;
    *W(c->r[29] + 44) = c->r[20];
    *W(c->r[29] + 56) = c->r[23];
    c->r[23] = 0x08B00000u;
    c->r[20] = 0x08B014ECu;
    *W(0x08B014DCu) = c->r[20];
    c->r[5] = 0x08B00000u;
    *W(c->r[29] + 40) = c->r[19];
    c->r[23] = 0x08B014DCu;
    c->r[6] = 0x08B014FCu;
    c->r[19] = 0x08B0150Cu;
    *W(c->r[23] + 4) = c->r[6];
    *W(c->r[23] + 8) = c->r[19];
    c->r[7] = (uint32_t)S16(0x08E75C44u);
    ARG(0) = 4;
    *W(c->r[23] + 12) = 4;
    ARG(0) = c->r[7] + (c->r[7] << 8) + (c->r[7] << 16) - 0x01000000u;
    c->r[7] <<= 16;
    *W(c->r[6] + 12) = ARG(0);
    *W(c->r[6] + 8) = ARG(0);
    c->r[7] = *H(0x08E75C52u);
    *W(c->r[6] + 4) = ARG(0);
    c->r[6] = c->r[7] << 2;
    c->r[7] = 0x08A054D0u;
    *W(c->r[5] + 5372) = ARG(0);
    ARG(0) = c->r[6] + c->r[7];
    *W(c->r[29] + 16) = c->f[20];
    *W(c->r[29] + 20) = c->f[22];
    *W(c->r[29] + 24) = c->f[24];
    *W(c->r[29] + 28) = c->r[16];
    *W(c->r[29] + 32) = c->r[17];
    *W(c->r[29] + 36) = c->r[18];
    *W(c->r[29] + 48) = c->r[21];
    *W(c->r[29] + 52) = c->r[22];
    *W(c->r[29] + 64) = c->r[31];
    ARG(0) = *W(ARG(0));
    c->r[31] = 0x0881A6D0u; f_089E0CF4(c);
    ARG(0) = 0xD0;
    c->r[5] = 0x08B00000u;
    *W(0x08B0155Cu) = 0xD0;
    ARG(0) = 0x092E88A0u;
    c->r[5] = *B(ARG(0) + 7);
    int first = c->r[5] == 0;
    c->r[5] += 1;
    if (first) {
        *B(ARG(0) + 7) = (uint8_t)c->r[5];
    } else if ((c->r[5] = *B(ARG(0) + 123) & 2) != 0) {
        c->r[5] = *W(ARG(0) + 16);
        c->r[6] = *W(ARG(0) + 8);
        c->r[7] = 0x092E5F78u;
        c->r[5] -= c->r[6];
        c->r[6] = (uint32_t)S16(c->r[7] + 128);
        DIV(c, c->r[5], c->r[6]);
        c->r[21] = 0x08E70000u;
        c->r[5] = 0x08E70000u;
        c->f[22] = *W(c->r[21] + 23016);
        c->f[12] = *W(c->r[5] + 23044);
        c->r[5] = 0x3F000000u;
        c->f[13] = c->r[5];
        c->r[5] = 0x08E70000u;
        c->f[14] = *W(c->r[5] + 23052);
        FSET(c, 20, FS(c, 12) + FS(c, 13));
        c->f[15] = *W(c->r[5] + 23020);
        c->r[5] = 0x43800000u;
        c->f[24] = c->r[5];
        c->r[9] = 0x43700000u;
        FSET(c, 13, FS(c, 14) + FS(c, 13));
        c->f[12] = c->r[9];
        FSET(c, 12, FS(c, 15) * FS(c, 12));
        c->r[8] = 0x08B00000u;
        c->r[6] = 0x100;
        c->r[9] = 0x10;
        c->r[18] = 0x08A08AC8u;
        c->r[22] = 0x80000060u;
        c->r[5] = 0 - c->lo;
        *W(c->r[7] + 28) = c->r[5];
        c->r[7] = (uint32_t)S16(ARG(0) + 18);
        ARG(0) = (uint32_t)S16(ARG(0) + 22);
        c->f[14] = c->r[7];
        c->f[16] = ARG(0);
        FSET(c, 16, (float)(int32_t)c->f[16]);
        ARG(0) = c->r[5] << 8;
        FSET(c, 14, (float)(int32_t)c->f[14]);
        c->r[5] <<= 4;
        ARG(0) = (uint32_t)((int32_t)(ARG(0) - c->r[5]) >> 16);
        FSET(c, 15, FS(c, 16) * FS(c, 15));
        *H(c->r[19] + 12) = 0;
        FSET(c, 14, FS(c, 14) * FS(c, 22));
        *H(c->r[8] + 5388) = 0;
        *H(c->r[19] + 8) = (uint16_t)c->r[6];
        c->f[16] = ARG(0);
        FSET(c, 16, (float)(int32_t)c->f[16]);
        *H(c->r[19] + 4) = (uint16_t)c->r[6];
        FSET(c, 13, FS(c, 13) + FS(c, 15));
        *H(c->r[19] + 6) = (uint16_t)c->r[9];
        c->f[14] ^= 0x80000000u;
        *H(c->r[19] + 2) = (uint16_t)c->r[9];
        FSET(c, 20, FS(c, 20) + FS(c, 14));
        *H(c->r[19] + 14) = (uint16_t)c->r[6];
        FSET(c, 22, FS(c, 16) * FS(c, 22));
        *H(c->r[19] + 10) = (uint16_t)c->r[6];
        FSET(c, 12, FS(c, 13) + FS(c, 12));
        c->f[17] = (uint32_t)CVT_TRUNC(c, FS(c, 13));
        c->r[19] = 0;
        c->f[15] = (uint32_t)CVT_TRUNC(c, FS(c, 20));
        FSET(c, 14, FS(c, 20) + FS(c, 22));
        c->f[12] = (uint32_t)CVT_TRUNC(c, FS(c, 12));
        ARG(0) = c->f[17];
        *H(c->r[20] + 6) = (uint16_t)ARG(0);
        c->r[17] = c->f[15];
        c->f[14] = (uint32_t)CVT_TRUNC(c, FS(c, 14));
        *H(c->r[20] + 2) = (uint16_t)ARG(0);
        ARG(0) = c->f[12];
        *H(c->r[20] + 14) = (uint16_t)ARG(0);
        *H(c->r[20] + 10) = (uint16_t)ARG(0);
        c->r[16] = c->f[14];
        do {
            ARG(0) = *W(c->r[18]);
            c->r[31] = 0x0881A834u; f_089E0EA4(c);
            c->f[12] = *W(c->r[21] + 23016);
            FSET(c, 12, FS(c, 12) * FS(c, 24));
            *H(c->r[30] + 5356) = (uint16_t)c->r[17];
            *H(c->r[20] + 12) = (uint16_t)c->r[16];
            ARG(0) = 1;
            FSET(c, 20, FS(c, 20) + FS(c, 12));
            c->r[5] = 4;
            FSET(c, 13, FS(c, 20) + FS(c, 22));
            c->f[14] = (uint32_t)CVT_TRUNC(c, FS(c, 20));
            c->f[13] = (uint32_t)CVT_TRUNC(c, FS(c, 13));
            c->r[17] = c->f[14];
            *H(c->r[20] + 4) = (uint16_t)c->r[17];
            c->r[16] = c->f[13];
            *H(c->r[20] + 8) = (uint16_t)c->r[16];
            c->r[31] = 0x0881A870u; f_0880A3C4(c);
            c->f[12] = c->r[2];
            ARG(0) = c->r[23];
            FSET(c, 12, (float)(int32_t)c->f[12]);
            c->r[5] = 4; c->r[6] = c->r[22];
            c->r[31] = 0x0881A888u; f_089E1618(c);
            c->r[19] += 1;
            ARG(0) = (int32_t)c->r[19] < 4;
            c->r[18] += 4;
        } while (ARG(0) != 0);
    }
    c->f[20] = *W(c->r[29] + 16);
    c->f[22] = *W(c->r[29] + 20);
    c->f[24] = *W(c->r[29] + 24);
    for (int k = 0; k < 8; k++) c->r[16 + k] = *W(c->r[29] + 28 + 4 * k);
    c->r[30] = *W(c->r[29] + 60);
    c->r[31] = *W(c->r[29] + 64);
    c->r[29] += 0x50;
}

/* The four corners of the tile quad (0x08B014EC; its first half mirrored at 0x08B014EC by the +5356
 * of 0x08B00000) from the tile's x0 (+42), x1 (+44), y0 (+46) and y1 (+48), flipped across by bit
 * 0x10000000 and up by bit 0x20000000 of its cell. */
static void tile_quad_corners(Cpu *c, int flip_x, int flip_y) {
    static const uint8_t lo_x[2] = { 12, 8 }, lo_x2[2] = { 0, 4 };
    static const uint8_t lo_y[2] = { 6, 14 }, lo_y2[2] = { 2, 10 };
    for (int k = 0; k < 2; k++) {
        ARG(0) = (uint32_t)S16(c->r[16] + 42 + 2 * k);
        int at = k ^ flip_x;
        *H(c->r[17] + lo_x[at]) = (uint16_t)ARG(0);
        if (at == 0) *H(c->r[19] + 5356) = (uint16_t)ARG(0);
        else *H(c->r[17] + lo_x2[at]) = (uint16_t)ARG(0);
    }
    for (int k = 0; k < 2; k++) {
        ARG(0) = (uint32_t)S16(c->r[16] + 46 + 2 * k);
        int at = k ^ flip_y;
        *H(c->r[17] + lo_y[at]) = (uint16_t)ARG(0);
        *H(c->r[17] + lo_y2[at]) = (uint16_t)ARG(0);
    }
}

/* (tail, s0 the tile map, r4 / r5 0x08E70000, r6 the scroll, r7 the cells): the scroll wrapped under
 * 768 (into +54), the map's start (+12, +32 the screen of the scroll by +23020 / +23016, +36 / +54 /
 * +92 / +88 the cell counts and +20 the first cell, +28 / +30 the +23044 / +23052 centre, +84 / +86 0x18,
 * +14 / +48 the rows), then 9 rows of 13 cells (+4, +0): each row from +20 (jumping by +92 cells at the
 * +36 one), each cell (+16, back +86 at the +34 one) with a negative word drawn: its texture (+58 >> 8,
 * 0x089E0EA4), the quad corners flipped by the cell's top bits, the texture box from the +58 low byte
 * (0x08B0150C) and 0x089E1618 (0x80000060 / 0x80000020 by bit 0x40000000) with 0x0880A3C4 (1, +122 of
 * the +116 word); then s0..s7, fp and ra back from +124 and the 0xB0 frame gone. */
SFA_FUNC(0881B898, tile_map_draw_tail) {
    if (!((int32_t)c->r[6] < 768)) {
        c->r[6] -= 0x300;
        for (;;) {
            c->r[6] = (uint32_t)(int32_t)(int16_t)c->r[6];
            if ((int32_t)c->r[6] < 768) break;
            c->r[6] -= 0x300;
        }
        *H(c->r[16] + 54) = (uint16_t)c->r[6];
        c->r[6] = (uint32_t)S16(c->r[16] + 54);
    }
    c->r[8] = (uint32_t)S16(c->r[16] + 56);
    c->f[12] = *W(ARG(0) + 23020);
    ARG(0) = c->r[8] & 0x1F;
    c->f[13] = ARG(0);
    FSET(c, 13, (float)(int32_t)c->f[13]);
    ARG(0) = c->r[6] & 0x1F;
    c->f[14] = ARG(0);
    *W(c->r[29] + 120) = c->r[7];
    FSET(c, 14, (float)(int32_t)c->f[14]);
    FSET(c, 12, FS(c, 13) * FS(c, 12));
    ARG(0) = (uint32_t)((int32_t)c->r[6] >> 5);
    c->r[6] = c->r[8] & 0xFFE0;
    c->f[12] ^= 0x80000000u;
    c->f[12] = (uint32_t)CVT_TRUNC(c, FS(c, 12));
    c->r[9] = c->f[12];
    *H(c->r[16] + 12) = (uint16_t)c->r[9];
    c->f[13] = *W(c->r[5] + 23016);
    FSET(c, 13, FS(c, 14) * FS(c, 13));
    *H(c->r[16] + 54) = (uint16_t)ARG(0);
    c->r[5] = (uint32_t)((int32_t)c->r[6] >> 2);
    *W(c->r[16] + 20) = c->r[7];
    ARG(0) = (uint32_t)((int32_t)c->r[8] >> 5);
    c->f[13] ^= 0x80000000u;
    c->r[6] = 0x40;
    c->f[13] = (uint32_t)CVT_TRUNC(c, FS(c, 13));
    c->r[8] = c->r[5] + c->r[5];
    ARG(0) = c->r[6] - ARG(0);
    c->r[5] += c->r[8];
    c->r[9] = c->f[13];
    *H(c->r[16] + 32) = (uint16_t)c->r[9];
    *H(c->r[16] + 36) = (uint16_t)ARG(0);
    *H(c->r[16] + 92) = (uint16_t)c->r[6];
    ARG(0) = c->r[5] << 2;
    c->r[5] = (uint32_t)S16(c->r[16] + 54);
    ARG(0) = c->r[7] + ARG(0);
    c->r[6] = 0x18;
    c->r[7] = c->r[6] - c->r[5];
    *W(c->r[16] + 20) = ARG(0);
    c->r[5] <<= 2;
    *H(c->r[16] + 88) = (uint16_t)c->r[7];
    ARG(0) += c->r[5];
    *W(c->r[16] + 20) = ARG(0);
    c->f[12] = *W(0x08E75A04u);
    ARG(0) = 0x3F000000u;
    c->f[13] = ARG(0);
    FSET(c, 12, FS(c, 12) + FS(c, 13));
    c->r[5] = (uint32_t)S16(c->r[16] + 12);
    ARG(0) = 0x08E70000u;
    c->f[12] = (uint32_t)CVT_TRUNC(c, FS(c, 12));
    c->r[7] = c->f[12];
    *H(c->r[16] + 28) = (uint16_t)c->r[7];
    c->f[14] = *W(0x08E75A0Cu);
    *H(c->r[16] + 14) = (uint16_t)c->r[5];
    FSET(c, 13, FS(c, 14) + FS(c, 13));
    ARG(0) = (uint32_t)S16(c->r[16] + 14);
    *H(c->r[16] + 84) = (uint16_t)c->r[6];
    *H(c->r[16] + 86) = (uint16_t)c->r[6];
    c->f[13] = (uint32_t)CVT_TRUNC(c, FS(c, 13));
    c->r[5] = 0;
    c->r[6] = c->f[13];
    *H(c->r[16] + 30) = (uint16_t)c->r[6];
    c->r[6] = (uint32_t)S16(c->r[16] + 30);
    *W(c->r[16] + 4) = 0;
    ARG(0) += c->r[6];
    *H(c->r[16] + 48) = (uint16_t)ARG(0);
    c->r[19] = 0x08B00000u;
    c->r[22] = 0x08B00000u;
    c->r[17] = 0x08B014ECu;
    c->r[18] = 0x08B0150Cu;
    c->r[20] = 0x08B014DCu;
    c->r[30] = 0x80000060u;
    c->r[23] = 0x80000020u;
    c->r[21] = 0x30000000u;
    ARG(0) = (uint32_t)S16(c->r[16] + 36);
    do {
        if (c->r[5] == ARG(0)) {
            c->r[6] = (uint32_t)S16(c->r[16] + 54);
            c->r[7] = *W(c->r[29] + 120);
            c->r[6] <<= 2;
            c->r[8] = (uint32_t)S16(c->r[16] + 92);
            c->r[6] = c->r[7] + c->r[6];
            *W(c->r[16] + 20) = c->r[6];
            ARG(0) += c->r[8];
            *H(c->r[16] + 36) = (uint16_t)ARG(0);
        }
        c->r[6] = (uint32_t)S16(c->r[16] + 12);
        c->r[7] = (uint32_t)S16(c->r[16] + 26);
        ARG(0) = *W(c->r[16] + 20);
        c->r[8] = (uint32_t)S16(c->r[16] + 32);
        c->r[6] += c->r[7];
        *W(c->r[16] + 16) = ARG(0);
        c->r[7] = (uint32_t)S16(c->r[16] + 48);
        *H(c->r[16] + 8) = (uint16_t)c->r[8];
        *H(c->r[16] + 12) = (uint16_t)c->r[6];
        *H(c->r[16] + 46) = (uint16_t)c->r[7];
        c->r[6] = (uint32_t)S16(c->r[16] + 12);
        c->r[7] = (uint32_t)S16(c->r[16] + 30);
        c->r[8] = (uint32_t)S16(c->r[16] + 88);
        c->r[6] += c->r[7];
        *H(c->r[16] + 48) = (uint16_t)c->r[6];
        *H(c->r[16] + 34) = (uint16_t)c->r[8];
        c->r[6] = 0;
        c->r[7] = 1;
        *W(c->r[16]) = 0;
        c->r[5] = (uint32_t)S16(c->r[16] + 34);
        do {
            ARG(0) = *W(c->r[16] + 16);
            if (c->r[6] == c->r[5]) {
                c->r[5] = (uint32_t)S16(c->r[16] + 86) << 2;
                ARG(0) -= c->r[5];
                *W(c->r[16] + 16) = ARG(0);
            }
            c->r[5] = *W(ARG(0));
            if ((int32_t)c->r[5] >= 0) {
                c->r[5] = (uint32_t)S16(c->r[16] + 8);
            } else {
                *H(c->r[16] + 58) = (uint16_t)c->r[5];
                ARG(0) = *H(c->r[16] + 58) >> 8;
                c->r[31] = 0x0881BABCu; f_089E0EA4(c);
                ARG(0) = (uint32_t)S16(c->r[16] + 8);
                c->r[5] = (uint32_t)S16(c->r[16] + 28);
                c->r[6] = (uint32_t)S16(c->r[16] + 24);
                c->r[7] = ARG(0) + c->r[5];
                ARG(0) += c->r[6];
                *H(c->r[16] + 42) = (uint16_t)c->r[7];
                ARG(0) += c->r[5];
                c->r[5] = *W(c->r[16] + 16);
                *H(c->r[16] + 44) = (uint16_t)ARG(0);
                c->r[5] = *W(c->r[5]) & c->r[21];
                if (c->r[5] == 0x30000000u) {
                    ARG(0) = 0x20000000u;
                    tile_quad_corners(c, 1, 1);
                    ARG(0) = *H(c->r[16] + 58);
                } else if (c->r[5] == 0x20000000u) {
                    tile_quad_corners(c, 0, 1);
                    ARG(0) = *H(c->r[16] + 58);
                } else if (c->r[5] == 0x10000000u) {
                    tile_quad_corners(c, 1, 0);
                    ARG(0) = *H(c->r[16] + 58);
                } else if (c->r[5] != 0) {
                    ARG(0) = *H(c->r[16] + 58);
                } else {
                    tile_quad_corners(c, 0, 0);
                    ARG(0) = *H(c->r[16] + 58);
                }
                c->r[5] = (ARG(0) & 0xF) << 4;
                *H(c->r[16] + 38) = (uint16_t)c->r[5];
                ARG(0) &= 0xF0;
                c->r[5] = (uint32_t)S16(c->r[16] + 38);
                *H(c->r[16] + 40) = (uint16_t)ARG(0);
                *H(c->r[18] + 12) = (uint16_t)c->r[5];
                *H(c->r[22] + 5388) = (uint16_t)c->r[5];
                ARG(0) = (uint32_t)S16(c->r[16] + 38) + 0x20;
                *H(c->r[18] + 8) = (uint16_t)ARG(0);
                *H(c->r[18] + 4) = (uint16_t)ARG(0);
                ARG(0) = (uint32_t)S16(c->r[16] + 40);
                *H(c->r[18] + 6) = (uint16_t)ARG(0);
                *H(c->r[18] + 2) = (uint16_t)ARG(0);
                ARG(0) = (uint32_t)S16(c->r[16] + 40);
                c->r[6] = 0x40000000u;
                ARG(0) += 0x20;
                *H(c->r[18] + 14) = (uint16_t)ARG(0);
                *H(c->r[18] + 10) = (uint16_t)ARG(0);
                ARG(0) = *W(c->r[16] + 16);
                c->r[5] = *W(c->r[29] + 116);
                ARG(0) = *W(ARG(0));
                c->r[6] = ARG(0) & c->r[6];
                ARG(0) = *B(c->r[5] + 122);
                int light = c->r[6] != 0;
                c->r[5] = ARG(0);
                ARG(0) = 1;
                c->r[31] = light ? 0x0881BC48u : 0x0881BC78u; f_0880A3C4(c);
                c->f[12] = c->r[2];
                ARG(0) = c->r[20];
                FSET(c, 12, (float)(int32_t)c->f[12]);
                c->r[5] = 4;
                c->r[6] = light ? c->r[30] : c->r[23];
                c->r[31] = light ? 0x0881BC60u : 0x0881BC90u; f_089E1618(c);
                ARG(0) = *W(c->r[16] + 16);
                c->r[6] = *W(c->r[16]);
                c->r[5] = (uint32_t)S16(c->r[16] + 8);
            }
            c->r[6] += 1;
            c->r[7] = (uint32_t)S16(c->r[16] + 24);
            ARG(0) += 4;
            *W(c->r[16]) = c->r[6];
            *W(c->r[16] + 16) = ARG(0);
            ARG(0) = c->r[5] + c->r[7];
            *H(c->r[16] + 8) = (uint16_t)ARG(0);
            ARG(0) = (int32_t)c->r[6] < 13;
            if (ARG(0) != 0) c->r[5] = (uint32_t)S16(c->r[16] + 34);
        } while (ARG(0) != 0);
        ARG(0) = *W(c->r[16] + 20);
        c->r[5] = *W(c->r[16] + 4);
        c->r[6] = (uint32_t)S16(c->r[16] + 84);
        c->r[5] += 1;
        c->r[6] <<= 2;
        *W(c->r[16] + 4) = c->r[5];
        ARG(0) += c->r[6];
        *W(c->r[16] + 20) = ARG(0);
        ARG(0) = (int32_t)c->r[5] < 9;
        if (ARG(0) != 0) ARG(0) = (uint32_t)S16(c->r[16] + 36);
        else break;
    } while (1);
    for (int k = 0; k < 8; k++) c->r[16 + k] = *W(c->r[29] + 124 + 4 * k);
    c->r[30] = *W(c->r[29] + 156);
    c->r[31] = *W(c->r[29] + 160);
    c->r[29] += 0xB0;
}

void f_0882B8EC(Cpu *c); void f_088261A0(Cpu *c); void f_08830348(Cpu *c); void f_08825FF8(Cpu *c);
void f_0882134C(Cpu *c); void f_0882F024(Cpu *c);

/* The +20 wait of s0 down by one, or, when 0x0882B8EC said go (r2) or the wait ran out, +20 clear and
 * the +8 step on; 1 when it stepped. */
static int wait20_or_step(Cpu *c) {
    if (c->r[2] != 0) {
        ARG(0) = *H(c->r[16] + 8);
    } else {
        ARG(0) = (uint32_t)S16(c->r[16] + 20) - 1;
        c->r[5] = ARG(0) << 16;
        *H(c->r[16] + 20) = (uint16_t)ARG(0);
        ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
        if (ARG(0) != 0) return 0;
        ARG(0) = *H(c->r[16] + 8);
    }
    *H(c->r[16] + 20) = 0;
    ARG(0) += 1;
    *H(c->r[16] + 8) = (uint16_t)ARG(0);
    return 1;
}

/* (mode, round): for a round with a fighter (+155, or mode 7 with +79) the fighter (+112) and its rival
 * (0x092E3EA0 / 0x092E4338 by +337): unless the mode's +59 bit 1, each counter (+112 / +114 to the +420
 * end) one on (the rival's for +79 4 or 5); then 0x0882B8EC or the +20 wait steps the mode on (+8), and
 * a step puts the counters back to +420 (the rival's for +79 4 / 5); without a fighter only the step
 * (s0..s3 and ra kept at +16, 0x30 frame). */
SFA_FUNC(08826B80, round_counters_step) {
    c->r[29] -= 0x30;
    c->r[6] = (uint32_t)S8(ARG(0) + 114);
    *W(c->r[29] + 16) = c->r[16];
    c->r[7] = 7;
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[19];
    *W(c->r[29] + 32) = c->r[31];
    c->r[17] = c->r[5];
    int fighter = c->r[6] == c->r[7] && S8(c->r[17] + 79) != 0;
    if (!fighter) {
        ARG(0) = (uint32_t)S8(c->r[17] + 155);
        fighter = ARG(0) != 0;
        ARG(0) = c->r[16];
        if (!fighter) {
            c->r[5] = c->r[17];
            c->r[31] = 0x08826CF4u; f_0882B8EC(c);
            wait20_or_step(c);
            goto out;
        }
    }
    c->r[18] = *W(c->r[17] + 112);
    c->r[19] = S8(c->r[18] + 337) != 0 ? 0x092E3EA0u : 0x092E4338u;
    ARG(0) = c->r[16];
    if ((S8(c->r[16] + 59) & 1) == 0) {
        c->r[5] = (uint32_t)S16(c->r[18] + 112);
        ARG(0) = (uint32_t)S16(c->r[18] + 420);
        c->r[7] = 0xFFFFFFFFu;
        c->r[6] = 4;
        if (c->r[5] != c->r[7] && c->r[5] != ARG(0)) {
            ARG(0) = (uint32_t)S16(c->r[18] + 114);
            c->r[5] += 1;
            *H(c->r[18] + 112) = (uint16_t)c->r[5];
            ARG(0) += 1;
            *H(c->r[18] + 114) = (uint16_t)ARG(0);
        }
        ARG(0) = (uint32_t)S8(c->r[17] + 79);
        c->r[5] = 5;
        if (ARG(0) == c->r[6] || ARG(0) == c->r[5]) {
            c->r[5] = (uint32_t)S16(c->r[19] + 112);
            ARG(0) = (uint32_t)S16(c->r[19] + 420);
            if (c->r[5] != c->r[7] && c->r[5] != ARG(0)) {
                ARG(0) = (uint32_t)S16(c->r[19] + 114);
                c->r[5] += 1;
                *H(c->r[19] + 112) = (uint16_t)c->r[5];
                ARG(0) += 1;
                *H(c->r[19] + 114) = (uint16_t)ARG(0);
            }
        }
        ARG(0) = c->r[16];
    }
    c->r[5] = c->r[17];
    c->r[31] = 0x08826C6Cu; f_0882B8EC(c);
    if (wait20_or_step(c)) {
        c->r[5] = (uint32_t)S16(c->r[18] + 112);
        c->r[16] = 0xFFFFFFFFu;
        ARG(0) = 4;
        if (c->r[5] != c->r[16]) {
            c->r[5] = (uint32_t)S16(c->r[18] + 420);
            *H(c->r[18] + 114) = (uint16_t)c->r[5];
            *H(c->r[18] + 112) = (uint16_t)c->r[5];
        }
        c->r[17] = (uint32_t)S8(c->r[17] + 79);
        int rival = c->r[17] == ARG(0);
        ARG(0) = 5;
        if (rival || c->r[17] == ARG(0)) {
            ARG(0) = (uint32_t)S16(c->r[19] + 112);
            if (ARG(0) != c->r[16]) {
                ARG(0) = (uint32_t)S16(c->r[19] + 420);
                *H(c->r[19] + 114) = (uint16_t)ARG(0);
                *H(c->r[19] + 112) = (uint16_t)ARG(0);
            }
        }
    }
out:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[19] = *W(c->r[29] + 28);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

/* A side's +426 win streak one on, kept under 100, shown at +451. */
static void streak_on(Cpu *c, gaddr side) {
    ARG(0) = (uint32_t)S16(side + 426) + 1;
    c->r[5] = ARG(0) << 16;
    *H(side + 426) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
    ARG(0) = (int32_t)ARG(0) < 100;
    int under = ARG(0) != 0;
    ARG(0) = 0x63;
    if (!under) *H(side + 426) = 0x63;
    ARG(0) = (uint32_t)S16(side + 426);
    *B(side + 451) = (uint8_t)ARG(0);
}

/* The partner's pick taken over after a round (s0 the mode, s1 the round, s2 the winner, s3 / s4 the
 * others, s6 1, s7 the -1 end, fp the human side): the 0x092E1228 +64 flag from the two partners'
 * +112 (with +337 bit 2), the round's +50 from s4's +338 for the human side, then by 0x088261A0's bit 1:
 * a loss marks +407 / +1172 and s2's +374 on, a win (with both +112 ended, +83) both +374 on and
 * s4's +1172; once +8 reaches the count the round is over (+5, +32 / +55 for the last but one), and with
 * +61 the streaks (+426) move, else the human side's next pick (0x08830334 / 0x08830348, +400 / +404
 * kept for a win) or 0x08825FF8 in mode 7; then s0..s7, fp and ra back from +32 and the 0x50 frame
 * gone. */
SFA_FUNC(08829FC0, round_over_tail) {
    ARG(0) = (uint32_t)S8(c->r[18] + 337) & 2;
    if (ARG(0) != 0) {
        c->r[5] = (uint32_t)S16(0x092E4C68u + 112);
        ARG(0) = (uint32_t)S16(0x092E47D0u + 112);
        if ((int32_t)c->r[5] < 0) c->r[7] = 0x092E0000u;
        if ((int32_t)c->r[5] < 0 && (int32_t)ARG(0) >= 0) {
            c->r[7] = 0x092E1228u;
            c->r[6] = 2;
            *B(0x092E1268u) = 2;
        }
        if ((int32_t)ARG(0) < 0) {
            int set = (int32_t)c->r[5] >= 0;
            ARG(0) = 0x092E0000u;
            if (set) { ARG(0) = 0x092E1228u; *B(0x092E1268u) = (uint8_t)c->r[30]; }
        }
    }
    c->r[5] = (uint32_t)S16(c->r[17] + 56);
    *B(c->r[17] + 83) = 0;
    ARG(0) = (uint32_t)S8(c->r[17] + 64);
    if (c->r[5] == c->r[30]) {
        ARG(0) &= 1;
        if (ARG(0) != 0) {
            ARG(0) = (uint32_t)S8(c->r[20] + 338);
            *B(c->r[17] + 50) = (uint8_t)ARG(0);
        }
    } else if (ARG(0) == c->r[30]) {
        ARG(0) = (uint32_t)S8(c->r[20] + 338);
        *B(c->r[17] + 50) = (uint8_t)ARG(0);
    }
    ARG(0) = c->r[17]; c->r[31] = 0x0882A188u; f_088261A0(c);
    ARG(0) = c->r[2];
    c->r[5] = ARG(0) & 1;
    if (c->r[5] == 0) {
        *B(c->r[19] + 407) = (uint8_t)c->r[22];
        *B(c->r[20] + 407) = (uint8_t)c->r[22];
        *B(c->r[20] + 1172) = (uint8_t)c->r[22];
        c->r[6] = (uint32_t)S16(c->r[18] + 112);
        if (c->r[6] == c->r[23]) *B(c->r[17] + 83) = (uint8_t)c->r[22];
        c->r[6] = (uint32_t)S8(c->r[18] + 374) + 1;
        *B(c->r[18] + 374) = (uint8_t)c->r[6];
        c->r[21] = (uint32_t)S8(c->r[18] + 374);
    } else {
        c->r[6] = (uint32_t)S16(c->r[18] + 112);
        if (c->r[6] == c->r[23]) {
            c->r[6] = (uint32_t)S16(c->r[20] + 112);
            if (c->r[6] == c->r[23]) *B(c->r[17] + 83) = (uint8_t)c->r[22];
        }
        c->r[6] = (uint32_t)S8(c->r[18] + 374) + 1;
        *B(c->r[18] + 374) = (uint8_t)c->r[6];
        c->r[6] = (uint32_t)S8(c->r[20] + 374);
        *B(c->r[20] + 1172) = (uint8_t)c->r[21];
        c->r[6] += 1;
        *B(c->r[20] + 374) = (uint8_t)c->r[6];
        c->r[21] = (uint32_t)S8(c->r[18] + 374);
    }
    c->r[6] = (uint32_t)S8(c->r[17] + 8);
    if (c->r[6] == c->r[21]) {
        *B(c->r[17] + 5) = (uint8_t)c->r[22];
        *B(c->r[17] + 32) = 0;
        c->r[7] = c->r[6] - 1;
        c->r[8] = (uint32_t)S16(c->r[17] + 2);
        c->r[6] = (uint32_t)S8(c->r[17] + 61);
        if (c->r[7] == c->r[8]) {
            c->r[7] = (uint32_t)S8(c->r[17] + 55);
            *B(c->r[17] + 32) = (uint8_t)c->r[22];
            c->r[7] += 1;
            *B(c->r[17] + 55) = (uint8_t)c->r[7];
        }
        int streaks = c->r[6] != 0;
        c->r[6] = c->r[5];
        if (streaks) {
            if (c->r[5] == 0) {
                streak_on(c, c->r[18]);
                *H(c->r[19] + 426) = 0;
                *H(c->r[20] + 426) = 0;
            } else {
                streak_on(c, c->r[18]);
                streak_on(c, c->r[20]);
                *H(c->r[19] + 426) = 0;
            }
        } else {
            int won = c->r[6] != 0;
            c->r[5] = (uint32_t)S16(c->r[17] + 56);
            if (won ? c->r[5] == c->r[30] : c->r[5] != c->r[30]) {
                c->r[5] = (uint32_t)S8(c->r[16] + 114);
                c->r[6] = 7;
                int mode7 = c->r[5] == c->r[6];
                ARG(0) &= 2;
                if (mode7) {
                    int skip = ARG(0) != 0;
                    ARG(0) = c->r[16];
                    if (!skip) {
                        c->r[5] = c->r[17]; c->r[6] = c->r[18]; c->r[7] = c->r[19]; c->r[8] = c->r[20];
                        c->r[31] = won ? 0x0882A3E0u : 0x0882A350u; f_08825FF8(c);
                    }
                } else if (ARG(0) == 0) {
                    ARG(0) = (uint32_t)S8(c->r[19] + 338);
                    c->r[31] = won ? 0x0882A380u : 0x0882A300u; f_08830334(c);
                    ARG(0) = c->r[18]; c->r[5] = c->r[2];
                    c->r[31] = won ? 0x0882A38Cu : 0x0882A30Cu; f_08830348(c);
                    if (won) {
                        ARG(0) = *W(c->r[18] + 400);
                        *W(c->r[20] + 400) = ARG(0);
                        ARG(0) = (uint32_t)S16(c->r[18] + 404);
                        *H(c->r[20] + 404) = (uint16_t)ARG(0);
                    }
                    ARG(0) = (uint32_t)S8(c->r[17] + 85);
                    if (ARG(0) == 0) {
                        ARG(0) = (uint32_t)S16(c->r[17] + 20);
                        c->r[5] = (uint32_t)S16(c->r[17] + 72);
                        if (ARG(0) == c->r[5]) {
                            *B(c->r[17] + 70) = (uint8_t)c->r[22];
                            *B(c->r[16] + 72) = (uint8_t)c->r[22];
                        }
                    }
                }
            }
        }
    }
    for (int k = 0; k < 8; k++) c->r[16 + k] = *W(c->r[29] + 32 + 4 * k);
    c->r[30] = *W(c->r[29] + 64);
    c->r[31] = *W(c->r[29] + 68);
    c->r[29] += 0x50;
}

/* (mode, team): the team's +33 voice (0x0882134C, 0x1C3 + it), then each member (+72 the last) its
 * character and colour: a -1 character in the 0x08A0F2FA row (from 10 with +191) rolls a colour
 * (0..2 - 1) and a free character (0..0x29 by 0x0882F024, shadowed 4 -> 0x12 / 6 -> 0x14 for colour
 * 0xFF), else both from the rows (0x08A0F2FA, 0x08A0F30E); a member after a 0x29 one also sets +192 of
 * 0x08E75910 (s0..s7, fp and ra kept at +36, 0x50 frame). */
SFA_FUNC(0882F354, team_pick_members) {
    c->r[29] -= 0x50;
    *W(c->r[29] + 36) = c->r[16];
    c->r[16] = c->r[5];
    c->r[5] = (uint32_t)S8(c->r[16] + 33);
    *W(c->r[29] + 40) = c->r[17];
    c->r[17] = ARG(0);
    ARG(0) = c->r[5] + 0x1C3;
    for (int k = 2; k < 8; k++) *W(c->r[29] + 36 + 4 * k) = c->r[16 + k];
    *W(c->r[29] + 68) = c->r[30];
    *W(c->r[29] + 72) = c->r[31];
    ARG(0) &= 0xFFFF;
    c->r[31] = 0x0882F398u; f_0882134C(c);
    ARG(0) = (uint32_t)S8(c->r[17] + 191);
    c->r[23] = ARG(0) != 0 ? 0xA : 0;
    c->r[6] = c->r[16];
    *W(c->r[29] + 32) = c->r[6];
    ARG(0) = (int32_t)S16(c->r[6] + 72) < 0;
    c->r[22] = 0;
    if (ARG(0) == 0) {
        ARG(0) = 0x08A0F2FAu;
        c->r[5] = 0x095179B0u;
        *W(c->r[29] + 28) = ARG(0);
        *W(c->r[29] + 24) = c->r[5];
        ARG(0) = 0x09517988u;
        c->r[5] = 0x08A0F30Eu;
        *W(c->r[29] + 20) = ARG(0);
        c->r[21] = 0x2A;
        *W(c->r[29] + 16) = c->r[5];
        c->r[20] = 0x08A0F322u;
        c->r[30] = 0x08E75910u;
        c->r[17] = 0x08B00000u;
        do {
            ARG(0) = *W(c->r[29] + 28);
            c->r[18] = *W(c->r[29] + 24);
            ARG(0) = c->r[23] + ARG(0);
            c->r[19] = *W(c->r[29] + 20);
            ARG(0) = (uint32_t)S8(ARG(0));
            c->r[18] = c->r[22] + c->r[18];
            c->r[5] = 0xFFFFFFFFu;
            c->r[19] = c->r[22] + c->r[19];
            if (ARG(0) == c->r[5]) {
                c->r[31] = 0x0882F434u; f_08821368(c);
                ARG(0) = 3;
                DIV(c, c->r[2], ARG(0));
                c->r[16] = c->r[22] & 0xFF;
                ARG(0) = c->hi - 1;
                *B(c->r[18]) = (uint8_t)ARG(0);
                do {
                    c->r[31] = 0x0882F454u; f_08821368(c);
                    DIV(c, c->r[2], c->r[21]);
                    c->r[5] = c->r[16];
                    c->r[6] = c->r[20];
                    ARG(0) = c->hi;
                    *B(c->r[17] + 7996) = (uint8_t)ARG(0);
                    ARG(0) = (uint32_t)S8(c->r[17] + 7996) & 0xFF;
                    c->r[31] = 0x0882F474u; f_0882F024(c);
                } while (c->r[2] == 0);
                ARG(0) = (uint32_t)S8(c->r[17] + 7996);
                c->r[5] = *B(c->r[18]);
                *B(c->r[19]) = (uint8_t)ARG(0);
                ARG(0) = 0xFF;
                if (c->r[5] == ARG(0)) {
                    ARG(0) = *B(c->r[19]);
                    c->r[5] = 4;
                    if (ARG(0) == c->r[5]) {
                        *B(c->r[19]) = 0x12;
                        ARG(0) = *B(c->r[19]);
                    }
                    c->r[5] = 6;
                    int six = ARG(0) == c->r[5];
                    ARG(0) = 0x14;
                    if (six) *B(c->r[19]) = 0x14;
                }
            } else {
                c->r[5] = *W(c->r[29] + 16);
                *B(c->r[19]) = (uint8_t)ARG(0);
                ARG(0) = (uint32_t)S8(c->r[23] + c->r[5]);
                *B(c->r[18]) = (uint8_t)ARG(0);
            }
            if ((int32_t)c->r[22] > 0) {
                ARG(0) = *B(c->r[19] - 1);
                c->r[5] = 0x29;
                if (ARG(0) == c->r[5]) {
                    ARG(0) = *B(c->r[19]);
                    *B(c->r[30] + 192) = (uint8_t)ARG(0);
                }
            }
            ARG(0) = *W(c->r[29] + 32);
            c->r[22] += 1;
            ARG(0) = (int32_t)S16(ARG(0) + 72) < (int32_t)c->r[22];
            c->r[23] += 1;
        } while (ARG(0) == 0);
    }
    c->r[16] = *W(c->r[29] + 36);
    for (int k = 1; k < 8; k++) c->r[16 + k] = *W(c->r[29] + 36 + 4 * k);
    c->r[30] = *W(c->r[29] + 68);
    c->r[31] = *W(c->r[29] + 72);
    c->r[29] += 0x50;
}

void f_088D5E44(Cpu *c); void f_088D5E7C(Cpu *c); void f_088E348C(Cpu *c); void f_08837690(Cpu *c);
void f_08887AFC(Cpu *c);

/* (mode, slot): the team of the slot (+20 by the team size at 0x08A0F33B): from a team's start, the
 * picks at 0x08B01F45 (one per member, the table 0x08A0F32E for slots under 51, else 0x08A0F336, at
 * 0x08B01F40): each member's colour from the 10-byte rows of 0x08A0ED68 (by +34) and a free character
 * (0..0x29 by 0x0882F024, shadowed 4 -> 0x12 / 6 -> 0x14 for colour 0xFF); then the side's (by +53)
 * +338 / +386 from the slot's member and 0x0883021C into +100 (s0..s7, fp and ra kept at +36, 0x50
 * frame). */
SFA_FUNC(0882F794, team_member_pick) {
    c->r[29] -= 0x50;
    c->r[6] = (uint32_t)S8(ARG(0) + 53);
    *W(c->r[29] + 48) = c->r[19];
    c->r[19] = (uint32_t)S16(c->r[5] + 20);
    ARG(0) = 0x095179B0u;
    c->r[8] = 0x09517988u;
    *W(c->r[29] + 16) = ARG(0);
    *W(c->r[29] + 28) = c->r[8];
    ARG(0) = *B(0x08A0F33Bu);
    c->r[7] = 2;
    *W(c->r[29] + 36) = c->r[16];
    *W(c->r[29] + 40) = c->r[17];
    *W(c->r[29] + 44) = c->r[18];
    for (int k = 4; k < 8; k++) *W(c->r[29] + 36 + 4 * k) = c->r[16 + k];
    *W(c->r[29] + 68) = c->r[30];
    *W(c->r[29] + 72) = c->r[31];
    *W(c->r[29] + 24) = c->r[5];
    c->r[5] = c->r[6] == c->r[7] ? 0x092E3EA0u : 0x092E4338u;
    *W(c->r[29] + 32) = c->r[5];
    DIV(c, c->r[19], ARG(0));
    c->r[5] = c->hi;
    int start = c->r[5] == 0;
    c->r[5] = (int32_t)c->r[19] < 51;
    if (start) {
        c->r[19] = 0x08B00000u;
        c->r[18] = 0x08B00000u;
        *W(0x08B01F40u) = c->r[5] != 0 ? 0x08A0F32Eu : 0x08A0F336u;
        c->r[5] = c->r[5] != 0 ? 0x08A0F32Eu : 0x08A0F336u;
        *B(c->r[18] + 8005) = 0;
        c->r[5] = *B(c->r[18] + 8005);
        c->r[6] = (int32_t)c->r[5] < (int32_t)ARG(0);
        if (c->r[6] != 0) {
            ARG(0) = 0x08A0ED68u;
            c->r[17] = 0x2A;
            c->r[30] = 0xFF;
            c->r[23] = 4;
            *W(c->r[29] + 20) = ARG(0);
            c->r[22] = 0x12;
            c->r[21] = 6;
            c->r[20] = 0x14;
            c->r[16] = 0x08B00000u;
            ARG(0) = *W(c->r[29] + 24);
            do {
                ARG(0) = (uint32_t)S8(ARG(0) + 34) & 0xF;
                ARG(0) = (ARG(0) * 10) & 0xFF;
                c->r[6] = *W(c->r[29] + 20);
                c->r[7] = *W(c->r[29] + 16);
                ARG(0) = *B(ARG(0) + c->r[5] + c->r[6]);
                c->r[5] += c->r[7];
                *B(c->r[5]) = (uint8_t)ARG(0);
                do {
                    c->r[31] = 0x0882F8C4u; f_08821368(c);
                    DIV(c, c->r[2], c->r[17]);
                    c->r[5] = *B(c->r[18] + 8005);
                    c->r[6] = *W(c->r[19] + 8000);
                    ARG(0) = c->hi;
                    *B(c->r[16] + 8004) = (uint8_t)ARG(0);
                    ARG(0) = *B(c->r[16] + 8004);
                    c->r[31] = 0x0882F8E0u; f_0882F024(c);
                } while (c->r[2] == 0);
                c->r[5] = *B(c->r[18] + 8005);
                c->r[6] = *W(c->r[29] + 28) + c->r[5];
                ARG(0) = *B(c->r[16] + 8004);
                c->r[7] = *W(c->r[29] + 16) + c->r[5];
                *B(c->r[6]) = (uint8_t)ARG(0);
                c->r[7] = *B(c->r[7]);
                ARG(0) = *B(0x08A0F33Bu);
                if (c->r[7] == c->r[30]) {
                    c->r[7] = *B(c->r[6]);
                    if (c->r[7] == c->r[23]) {
                        *B(c->r[6]) = (uint8_t)c->r[22];
                        c->r[7] = *B(c->r[6]);
                    }
                    if (c->r[7] == c->r[21]) *B(c->r[6]) = (uint8_t)c->r[20];
                }
                c->r[5] += 1;
                *B(c->r[18] + 8005) = (uint8_t)c->r[5];
                c->r[5] = *B(c->r[18] + 8005);
                c->r[6] = (int32_t)c->r[5] < (int32_t)ARG(0);
                if (c->r[6] != 0) ARG(0) = *W(c->r[29] + 24);
            } while (c->r[6] != 0);
        }
    }
    c->r[16] = *W(c->r[29] + 24);
    c->r[5] = (uint32_t)S16(c->r[16] + 20);
    DIV(c, c->r[5], ARG(0));
    ARG(0) = *W(c->r[29] + 28);
    c->r[5] = *W(c->r[29] + 32);
    c->r[7] = *W(c->r[29] + 16);
    c->r[8] = c->hi;
    ARG(0) = *B(c->r[8] + ARG(0));
    *B(c->r[5] + 338) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)S16(c->r[16] + 20);
    c->r[6] = *B(0x08A0F33Bu);
    DIV(c, ARG(0), c->r[6]);
    ARG(0) = (uint32_t)S8(c->r[5] + 338);
    c->r[6] = *B(c->hi + c->r[7]);
    *B(c->r[5] + 386) = (uint8_t)c->r[6];
    c->r[31] = 0x0882F99Cu; f_0883021C(c);
    *H(c->r[16] + 100) = (uint16_t)c->r[2];
    for (int k = 0; k < 8; k++) c->r[16 + k] = *W(c->r[29] + 36 + 4 * k);
    c->r[30] = *W(c->r[29] + 68);
    c->r[31] = *W(c->r[29] + 72);
    c->r[29] += 0x50;
}

/* The end of the versus-setup menu (a0 the mode's +114, s0 the mode, s2 7): its title (0x089FE0D0 for
 * mode 7, else 0x089FE174) and, unless 0x088D5E7C, the two choices 0x089FE0E0 / 0x089FE0F8 lit by +22;
 * then 0x08837690 and 0x08887AFC, s0..s4 and ra back from +32 and the 0x40 frame gone. */
static void versus_menu_end(Cpu *c) {
    int seven = ARG(0) == c->r[18];
    ARG(0) = seven ? 0x089FE0D0u : 0x089FE174u;
    c->r[5] = 2; c->r[6] = 0x58; c->r[7] = 5; c->r[8] = 0xB;
    c->r[31] = seven ? 0x08830F30u : 0x08830F50u; f_0880A6CC(c);
    c->r[31] = 0x08830F58u; f_088D5E7C(c);
    if (c->r[2] == 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 22);
        if (ARG(0) != 0) { c->r[16] = 3; ARG(0) = 9; }
        else { ARG(0) = 3; c->r[16] = 9; }
        c->r[8] = ARG(0);
        ARG(0) = 0x089FE0E0u; c->r[5] = 3; c->r[6] = 0x90; c->r[7] = 0xAD;
        c->r[31] = 0x08830F98u; f_0880A6CC(c);
        ARG(0) = 0x089FE0F8u; c->r[5] = 3; c->r[6] = 0x90; c->r[7] = 0xBD; c->r[8] = c->r[16];
        c->r[31] = 0x08830FB4u; f_0880A6CC(c);
    }
    c->r[31] = 0x08830FBCu; f_08837690(c);
    c->r[31] = 0x08830FC4u; f_08887AFC(c);
    for (int k = 0; k < 5; k++) c->r[16 + k] = *W(c->r[29] + 32 + 4 * k);
    c->r[31] = *W(c->r[29] + 52);
    c->r[29] += 0x40;
}

/* (tail, s4 the pad keys, s3 the side): a confirm (0x80) starts the match (+20 0, +4 3, sound 0x39):
 * the side's (0x092E3EA0 / 0x092E4338 by s3 bit 1) record reset (+338 / +386 from +448 / +450, +420
 * 0x90, +340 2), for +79 4 the other side's +400 / +404 clear and +340 1, then +53 / +41 / +57 from
 * 0x08B01F36 in mode 7 (else 3, with both sides' +424 / +412 / +336 clear) and 0x088E348C (1); then
 * the menu's end. */
SFA_FUNC(08830D9C, versus_menu_confirm) {
    ARG(0) = c->r[20] & 0x80;
    if (ARG(0) != 0) {
        ARG(0) = 3;
        *H(c->r[16] + 20) = 0;
        *H(c->r[16] + 4) = 3;
        ARG(0) = 0; c->r[5] = 0x39; c->r[6] = 0xC0;
        c->r[31] = 0x08830DC0u; f_0887C4CC(c);
        ARG(0) = (c->r[19] & 1) != 0 ? 0x092E3EA0u : 0x092E4338u;
        *B(ARG(0) + 432) = 0;
        *B(ARG(0) + 431) = 0;
        *B(ARG(0) + 428) = 0;
        *B(ARG(0) + 385) = 0;
        *B(ARG(0) + 430) = 0;
        *B(ARG(0) + 356) = 0;
        *B(ARG(0) + 451) = 0;
        *H(ARG(0) + 426) = 0;
        *B(ARG(0) + 376) = 0;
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
        ARG(0) = (uint32_t)S8(c->r[17] + 79);
        c->r[5] = 4;
        if (ARG(0) == c->r[5]) {
            ARG(0) = (S8(c->r[16] + 53) & 1) != 0 ? 0x092E4338u : 0x092E3EA0u;
            c->r[5] = 0;
            *H(ARG(0) + 404) = 0;
            c->r[6] = 1;
            *W(ARG(0) + 400) = 0;
            *B(ARG(0) + 340) = 1;
        }
        ARG(0) = (uint32_t)S8(c->r[16] + 114);
        if (ARG(0) == c->r[18]) {
            ARG(0) = (uint32_t)S8(0x08B01F36u);
            *B(c->r[16] + 53) = (uint8_t)ARG(0);
            *B(c->r[16] + 41) = (uint8_t)ARG(0);
            *B(c->r[16] + 57) = (uint8_t)ARG(0);
        } else {
            ARG(0) = 3;
            *B(c->r[16] + 53) = 3;
            *B(c->r[16] + 41) = 3;
            *B(c->r[16] + 57) = 3;
            for (int k = 0; k < 2; k++) {
                ARG(0) = k == 0 ? 0x092E3EA0u : 0x092E4338u;
                *H(ARG(0) + 424) = 0;
                *B(ARG(0) + 412) = 0;
                *B(ARG(0) + 336) = 0;
            }
        }
        ARG(0) = c->r[16]; c->r[5] = 1;
        c->r[31] = 0x08830F08u; f_088E348C(c);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 114);
    versus_menu_end(c);
}

/* (mode, round): the versus-setup menu: the keys (s4) from the pad words of 0x08E75BA0 (+12 / +56 by
 * 0x08B01F36 bit 1 in mode 7, else both unless 0x088D5E44, with s3 the side +53); with no +23 and
 * 0x088D5E44 the +20 wait runs down to the start (+22 1, +4 3, 0x088E348C (1)); then, unless
 * 0x088D5E7C, up / down (0xC) flips +22 with sound 0x38, or the confirm (0x08830D9C); then the menu's
 * end (s0..s4 and ra kept at +32, 0x40 frame). */
SFA_FUNC(08830C78, versus_menu_step) {
    c->r[29] -= 0x40;
    *W(c->r[29] + 48) = c->r[20];
    c->r[6] = (uint32_t)S8(ARG(0) + 114);
    c->r[20] = 0x08E75BA0u;
    *W(c->r[29] + 32) = c->r[16];
    *W(c->r[29] + 40) = c->r[18];
    c->r[18] = 7;
    c->r[16] = ARG(0);
    *W(c->r[29] + 36) = c->r[17];
    *W(c->r[29] + 44) = c->r[19];
    *W(c->r[29] + 52) = c->r[31];
    c->r[17] = c->r[5];
    if (c->r[6] == c->r[18]) {
        ARG(0) = 0x08B00000u;
        c->r[19] = (uint32_t)S8(0x08B01F36u);
        ARG(0) = c->r[19] & 1;
        c->r[5] = (uint32_t)S8(c->r[17] + 23);
        c->r[20] = *W(c->r[20] + (ARG(0) != 0 ? 12 : 56)) & 0xFFFF;
    } else {
        c->r[31] = 0x08830CE8u; f_088D5E44(c);
        ARG(0) = *W(c->r[20] + 12);
        c->r[5] = (uint32_t)S8(c->r[17] + 23);
        if (c->r[2] != 0) {
            c->r[19] = 0;
            c->r[20] = ARG(0) & 0xFFFF;
        } else {
            c->r[19] = (uint32_t)S8(c->r[16] + 53);
            c->r[6] = *W(c->r[20] + 56);
            c->r[20] = (ARG(0) | c->r[6]) & 0xFFFF;
        }
    }
    if (c->r[5] == 0) {
        c->r[31] = 0x08830D20u; f_088D5E44(c);
        if (c->r[2] != 0) {
            ARG(0) = (uint32_t)S16(c->r[16] + 20) - 1;
            c->r[5] = ARG(0) << 16;
            *H(c->r[16] + 20) = (uint16_t)ARG(0);
            int run_out = (int32_t)c->r[5] >> 16 == 0;
            ARG(0) = 1;
            if (run_out) {
                *H(c->r[16] + 20) = 0;
                c->r[5] = 3;
                *H(c->r[16] + 22) = 1;
                *H(c->r[16] + 4) = 3;
                ARG(0) = c->r[16]; c->r[5] = 1;
                c->r[31] = 0x08830D60u; f_088E348C(c);
            }
        }
    }
    c->r[31] = 0x08830D68u; f_088D5E7C(c);
    ARG(0) = c->r[20] & 0xC;
    if (c->r[2] != 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 114);
        versus_menu_end(c);
        return;
    }
    if (ARG(0) == 0) {
        f_08830D9C(c);
        return;
    }
    c->r[5] = (uint32_t)S16(c->r[16] + 22) ^ 1;
    ARG(0) = 0;
    *H(c->r[16] + 22) = (uint16_t)c->r[5];
    c->r[5] = 0x38; c->r[6] = 0xC0;
    c->r[31] = 0x08830D94u; f_0887C4CC(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 114);
    versus_menu_end(c);
}

void f_08822EE4(Cpu *c); void f_0882E0D0(Cpu *c);

/* (by_mode): the select screen's pieces: the team slots by +775 of the four fighters at 0x08A17F88 (s2
 * for kind 0, r8 kind 1, r10 kind 2, those with +373 skipped), the cursor kind at 0x0950FF45 from +89
 * of 0x08E75910 (bits 1 / 2 / 4 -> 0 / 1 / 2) or, by mode, kept (mode 0xD); in mode 0xD the three 0x03 /
 * 0x04 pieces first; then three 3/3 + 1/2 rows and four 3/2 + 3/3 + 1/0 + 1/1 columns (+100 the index,
 * +102, +78 / +76 the slot); r2 1, or 0 when a piece is missing (s0..s2 and ra kept at +16). */
SFA_FUNC(08835BA0, select_screen_pieces) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)(int32_t)(int8_t)ARG(0);
    ARG(0) = 0x08E75910u;
    c->r[7] = 0x08A17F88u;
    *W(c->r[29] + 20) = c->r[17];
    c->r[11] = 0;
    c->r[17] = 1;
    c->r[9] = 2;
    c->r[5] = 0xD;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[31];
    do {
        c->r[2] = *W(c->r[7]);
        c->r[3] = (uint32_t)S8(c->r[2] + 373);
        if ((int32_t)c->r[3] <= 0) {
            c->r[2] = (uint32_t)S8(c->r[2] + 775);
            uint32_t slot = (uint32_t)(int32_t)(int8_t)c->r[11];
            if (c->r[2] == 0) c->r[18] = slot;
            if (c->r[2] == c->r[17]) c->r[8] = slot;
            if (c->r[2] == c->r[9]) c->r[10] = slot;
        }
        c->r[11] += 1;
        c->r[2] = (int32_t)c->r[11] < 4;
        c->r[7] += 4;
    } while (c->r[2] != 0);
    if (c->r[6] == 0) {
        c->r[6] = (uint32_t)S8(ARG(0) + 89);
        c->r[7] = c->r[6] & 1;
        if (c->r[7] != 0) {
            c->r[7] = c->r[6] & 2;
            c->r[6] = 0x0950FF40u;
            *B(c->r[6] + 5) = 0;
        } else if ((c->r[6] & 2) != 0) {
            c->r[7] = 0x0950FF40u;
            c->r[6] = 1;
            c->r[18] = c->r[8];
            *B(c->r[7] + 5) = 1;
        } else {
            c->r[6] &= 4;
            c->r[7] = 0x09510000u;
            if (c->r[6] != 0) {
                c->r[6] = 2;
                c->r[7] = 0x0950FF40u;
                c->r[18] = c->r[10];
                *B(c->r[7] + 5) = 2;
            }
        }
    } else {
        c->r[6] = (uint32_t)S8(ARG(0) + 114);
        int keep = c->r[6] == c->r[5];
        c->r[6] = 0x09510000u;
        if (keep) {
            c->r[6] = *B(0x0950FF45u);
            if (c->r[6] == c->r[17]) c->r[18] = c->r[8];
            else if (c->r[6] == c->r[9]) c->r[18] = c->r[10];
        }
    }
    ARG(0) = (uint32_t)S8(ARG(0) + 114);
    int ok = 1;
    c->r[16] = 0;
    if (ARG(0) == c->r[5]) {
        ARG(0) = 1; c->r[5] = 3;
        c->r[31] = 0x08835CE8u; f_08822EE4(c);
        ARG(0) = 1;
        if (c->r[2] == 0) { ok = 0; goto out; }
        c->r[5] = 4;
        c->r[31] = 0x08835CF8u; f_08822EE4(c);
        ARG(0) = c->r[2];
        if (ARG(0) == 0) { ok = 0; goto out; }
        *B(ARG(0) + 76) = 0;
        ARG(0) = 1; c->r[5] = 4;
        c->r[31] = 0x08835D14u; f_08822EE4(c);
        ARG(0) = c->r[2];
        if (ARG(0) == 0) { ok = 0; goto out; }
        *B(ARG(0) + 76) = (uint8_t)c->r[17];
        c->r[16] = 0;
    }
    do {
        ARG(0) = 3; c->r[5] = 3;
        c->r[31] = 0x08835D34u; f_08823338(c);
        ARG(0) = c->r[2];
        if (ARG(0) == 0) { ok = 0; goto out; }
        *H(ARG(0) + 100) = (uint16_t)c->r[16];
        *H(ARG(0) + 102) = (uint16_t)c->r[17];
        ARG(0) = 1; c->r[5] = 2;
        c->r[31] = 0x08835D54u; f_08822EE4(c);
        ARG(0) = c->r[2];
        if (ARG(0) == 0) { ok = 0; goto out; }
        *B(ARG(0) + 78) = (uint8_t)c->r[16];
        c->r[16] += 1;
        ARG(0) = (int32_t)c->r[16] < 3;
    } while (ARG(0) != 0);
    c->r[16] = 0;
    do {
        ARG(0) = 3; c->r[5] = 2;
        c->r[31] = 0x08835D84u; f_08823338(c);
        ARG(0) = c->r[2];
        if (ARG(0) == 0) { ok = 0; goto out; }
        *H(ARG(0) + 100) = (uint16_t)c->r[16];
        ARG(0) = 3; c->r[5] = 3;
        c->r[31] = 0x08835DA0u; f_08823338(c);
        ARG(0) = c->r[2];
        if (ARG(0) == 0) { ok = 0; goto out; }
        *H(ARG(0) + 100) = (uint16_t)c->r[16];
        *H(ARG(0) + 102) = 0;
        ARG(0) = 1; c->r[5] = 0;
        c->r[31] = 0x08835DC0u; f_08822EE4(c);
        ARG(0) = c->r[2];
        if (ARG(0) == 0) { ok = 0; goto out; }
        *B(ARG(0) + 78) = (uint8_t)c->r[16];
        *B(ARG(0) + 76) = (uint8_t)c->r[18];
        ARG(0) = 1; c->r[5] = 1;
        c->r[31] = 0x08835DE0u; f_08822EE4(c);
        ARG(0) = c->r[2];
        if (ARG(0) == 0) { ok = 0; goto out; }
        *B(ARG(0) + 78) = (uint8_t)c->r[16];
        c->r[16] += 1;
        *B(ARG(0) + 76) = (uint8_t)c->r[18];
        ARG(0) = (int32_t)c->r[16] < 4;
    } while (ARG(0) != 0);
    ARG(0) = 3;
out:
    c->r[2] = ok ? c->r[17] : 0;
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* One rolled stat of 0x088395BC: the half at off, over max cut to max, under 1 raised to 1. */
static uint32_t stat_clamp(Cpu *c, gaddr obj, uint32_t off, uint32_t max, uint32_t v) {
    if ((int32_t)max < (int32_t)v) {
        *H(obj + off) = (uint16_t)max;
        v = (uint32_t)S16(obj + off);
    }
    if ((int32_t)v < 1) *H(obj + off) = 1;
    return v;
}

/* (fighter, slot): the five stats (+38..+46) each moved by a rolled row (0, 0xF or 0x1E by the roll's
 * low 5 bits: under 28, 28..29, 30..31) of the slot's 5 bytes in the level's table (0x08A121A2 under
 * level 9 by +5 of the slot, 0x08A121CF under 19, else 0x08A121FC), each kept within 1 .. its
 * maximum (+48..+56) (s0, s1 and ra kept at the 0x10 frame). */
SFA_FUNC(088395BC, roll_stats) {
    c->r[29] -= 0x10;
    *W(c->r[29] + 4) = c->r[17];
    c->r[17] = c->r[5];
    *W(c->r[29]) = c->r[16];
    *W(c->r[29] + 8) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x088395D8u; f_08821368(c);
    c->r[6] = *B(c->r[17] + c->r[16] + 5);
    ARG(0) = c->r[2] & 0x1F;
    c->r[5] = 0;
    if (!((int32_t)ARG(0) < 28)) c->r[5] = (int32_t)ARG(0) < 30 ? 0xF : 0x1E;
    c->r[5] += c->r[17] * 5;
    if ((int32_t)c->r[6] < 9) c->r[5] += 0x08A121A2u;
    else if ((int32_t)c->r[6] < 19) c->r[5] += 0x08A121CFu;
    else c->r[5] += 0x08A121FCu;
    uint32_t v[5];
    for (int k = 0; k < 5; k++) {
        v[k] = (uint32_t)S16(c->r[16] + 38 + 2 * k);
        *H(c->r[16] + 38 + 2 * k) = (uint16_t)(v[k] + (uint32_t)S8(c->r[5] + (uint32_t)k));
    }
    c->r[3] = (uint32_t)S16(c->r[16] + 48);
    for (int k = 0; k < 5; k++) v[k] = (uint32_t)S16(c->r[16] + 38 + 2 * k);
    for (int k = 0; k < 5; k++) {
        uint32_t max = (uint32_t)S16(c->r[16] + 48 + 2 * k);
        if (k == 0) max = c->r[3];
        v[k] = stat_clamp(c, c->r[16], 38 + 2 * k, max, v[k]);
    }
    c->r[8] = v[0]; c->r[9] = v[1]; c->r[10] = v[2]; c->r[11] = v[3]; c->r[2] = v[4];
    ARG(0) = 1;
    c->r[16] = *W(c->r[29]);
    c->r[17] = *W(c->r[29] + 4);
    c->r[31] = *W(c->r[29] + 8);
    c->r[29] += 0x10;
}

/* A select-screen key of the pad copy at +28 of the frame: confirm (0x8000 / 0x80) or cancel (0x100),
 * each only while the 0x08B01F84 piece's +129 is set; 1 confirm, 2 cancel, 0 none. */
static int pad_choice(Cpu *c) {
    ARG(0) = *W(c->r[29] + 28);
    if ((ARG(0) & 0x8000) != 0 || (ARG(0) & 0x80) != 0) {
        if (*B(*W(0x08B01F84u) + 129) != 0) return 1;
    }
    ARG(0) &= 0x100;
    if (ARG(0) == 0) return 0;
    return *B(*W(0x08B01F84u) + 129) != 0 ? 2 : 0;
}

/* (menu): the pad (0x08E75BA0, or +0x2C for side 2 by +53) copied to the frame; by +10: 0 the choice
 * (confirm: sound 0x39 and for +16 4 the 0x09524AE8 prompt (+2 2, +1 1, +10 2), else +8 / +6 on;
 * cancel: sound 0x2F, +10 on and the three pieces at 0x08B01F84.. +128 2), 1 waits for +93 then
 * 0x0882E0D0, 2 the prompt (confirm: sound 0x39 and the 0x09524AE8 answer (+1 set: +2 5, +1 4, +16
 * of 0x08E75910 4) or +8 4; cancel: sound 0x2F and the same 5 / 4 / 4) (s0, s1 and ra kept at +60). */
SFA_FUNC(0883BF38, select_prompt_step) {
    c->r[29] -= 0x50;
    *W(c->r[29] + 64) = c->r[17];
    c->r[17] = 0x08E75910u;
    *W(c->r[29] + 60) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S8(c->r[17] + 53);
    c->r[5] = 0x08E75BA0u;
    c->r[6] = ARG(0) & 1;
    *W(c->r[29] + 68) = c->r[31];
    ARG(0) = *H(c->r[16] + 10);
    if (c->r[6] == 0) c->r[5] += 0x2C;
    for (int k = 0; k < 11; k++) *W(c->r[29] + 16 + 4 * k) = *W(c->r[5] + 4 * (uint32_t)k);
    if (ARG(0) == 0) {
        int ch = pad_choice(c);
        if (ch == 1) {
            ARG(0) = 0; c->r[5] = 0x39; c->r[6] = 0xC0;
            c->r[31] = 0x0883C010u; f_0887C4CC(c);
            ARG(0) = (uint32_t)S16(c->r[16] + 16);
            c->r[5] = 4;
            if (ARG(0) == c->r[5]) {
                ARG(0) = 2;
                *H(c->r[16] + 10) = 2;
                c->r[5] = 0x09524AE8u;
                c->r[6] = 1;
                *B(c->r[5] + 2) = 2;
                *B(c->r[5] + 1) = 1;
            } else {
                c->r[5] = *H(c->r[16] + 6);
                *H(c->r[16] + 8) = (uint16_t)ARG(0);
                ARG(0) = c->r[5] + 1;
                *H(c->r[16] + 6) = (uint16_t)ARG(0);
                *H(c->r[16] + 10) = 0;
            }
        } else {
            c->r[17] = 0x08B00000u;
            if (ch == 2) {
                ARG(0) = 0; c->r[5] = 0x2F; c->r[6] = 0xC0;
                c->r[31] = 0x0883C078u; f_0887C4CC(c);
                ARG(0) = *H(c->r[16] + 10) + 1;
                c->r[5] = 2;
                *H(c->r[16] + 10) = (uint16_t)ARG(0);
                c->r[6] = 0x08B00000u;
                for (int k = 0; k < 3; k++) {
                    ARG(0) = *W(0x08B01F84u + 4 * (uint32_t)k);
                    *B(ARG(0) + 128) = 2;
                }
            }
        }
    } else if (ARG(0) == 1) {
        c->r[5] = 2;
        ARG(0) = (uint32_t)S8(c->r[16] + 93);
        if (ARG(0) == 0) {
            *H(c->r[16] + 8) = 0;
            *H(c->r[16] + 10) = 0;
            c->r[31] = 0x0883C0D0u; f_0882E0D0(c);
        }
    } else if (ARG(0) == 2) {
        int ch = pad_choice(c);
        int answer = 0;
        if (ch == 1) {
            ARG(0) = 0; c->r[5] = 0x39; c->r[6] = 0xC0;
            c->r[31] = 0x0883C120u; f_0887C4CC(c);
            c->r[5] = *B(0x09524AE8u + 1);
            ARG(0) = 4;
            if (c->r[5] != 0) {
                answer = 1;
            } else {
                c->r[5] = *H(c->r[16] + 6);
                *H(c->r[16] + 8) = (uint16_t)ARG(0);
                ARG(0) = c->r[5] + 1;
                *H(c->r[16] + 6) = (uint16_t)ARG(0);
                *H(c->r[16] + 10) = 0;
            }
        } else if (ch == 2) {
            ARG(0) = 0; c->r[5] = 0x2F; c->r[6] = 0xC0;
            c->r[31] = 0x0883C170u; f_0887C4CC(c);
            ARG(0) = 4;
            answer = 1;
        }
        if (answer) {
            c->r[6] = 0x09524AE8u;
            *H(c->r[16] + 10) = 0;
            c->r[5] = 5;
            *B(c->r[6] + 2) = 5;
            c->r[5] = 4;
            *B(c->r[6] + 1) = (uint8_t)ARG(0);
            *H(c->r[17] + 16) = 4;
        }
    }
    c->r[16] = *W(c->r[29] + 60);
    c->r[17] = *W(c->r[29] + 64);
    c->r[31] = *W(c->r[29] + 68);
    c->r[29] += 0x50;
}

/* The pad keys (low half) of the side by +53 of 0x08E75910: +12 of 0x08E75BA0 for bit 1, else +56. */
static uint32_t side_pad_keys(void) {
    return *W(0x08E75BA0u + ((S8(0x08E75910u + 53) & 1) != 0 ? 12 : 56)) & 0xFFFF;
}

/* The menu (s0) on by one step (+2), or two when +28 is clear. */
static void menu_step_on(Cpu *c) {
    ARG(0) = (uint32_t)S8(c->r[16] + 28);
    c->r[17] = *H(c->r[16] + 2);
    ARG(0) = c->r[17] + (ARG(0) != 0 ? 1 : 2);
    *H(c->r[16] + 2) = (uint16_t)ARG(0);
}

/* (menu): without +118 of 0x08E75910 the menu just steps on; otherwise the two-way choice +25 (left /
 * right 2 / 1 clamped 0..1, sound 0x38), cancel 0x100 (sound 0x2F, +2 back), or confirm 0x8080 (sound
 * 0x39: +124 the choice and +22 of 0x092E1228 from the bytes 0, 6, 8, 0 by +118 + the choice, then on)
 * (s0, s1 and ra kept at +20). */
SFA_FUNC(0883CBBC, two_way_choice_step) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[16];
    c->r[16] = ARG(0);
    *B(c->r[29] + 16) = 0;
    *B(c->r[29] + 17) = 6;
    *W(c->r[29] + 24) = c->r[17];
    *B(c->r[29] + 18) = 8;
    c->r[17] = 0x08E75910u;
    *B(c->r[29] + 19) = 0;
    *W(c->r[29] + 28) = c->r[31];
    ARG(0) = side_pad_keys();
    c->r[5] = (uint32_t)S8(c->r[17] + 118);
    uint32_t keys = ARG(0);
    if (c->r[5] == 0) {
        menu_step_on(c);
    } else if (keys & 2) {
        ARG(0) = 0; c->r[5] = 0x38; c->r[6] = 0xC0;
        c->r[31] = 0x0883CC60u; f_0887C4CC(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 25) - 1;
        *B(c->r[16] + 25) = (uint8_t)ARG(0);
        if ((int8_t)ARG(0) < 0) *B(c->r[16] + 25) = 0;
    } else if (keys & 1) {
        ARG(0) = 0; c->r[5] = 0x38; c->r[6] = 0xC0;
        c->r[31] = 0x0883CC9Cu; f_0887C4CC(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 25) + 1;
        *B(c->r[16] + 25) = (uint8_t)ARG(0);
        int over = !((int8_t)ARG(0) < 2);
        ARG(0) = 1;
        if (over) *B(c->r[16] + 25) = 1;
    } else if (keys & 0x100) {
        ARG(0) = 0; c->r[5] = 0x2F; c->r[6] = 0xC0;
        c->r[31] = 0x0883CCDCu; f_0887C4CC(c);
        ARG(0) = *H(c->r[16] + 2) - 1;
        *H(c->r[16] + 2) = (uint16_t)ARG(0);
    } else if (keys & 0x8080) {
        ARG(0) = 0; c->r[5] = 0x39; c->r[6] = 0xC0;
        c->r[31] = 0x0883CD00u; f_0887C4CC(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 25);
        c->r[5] = (uint32_t)S8(c->r[17] + 118);
        *B(c->r[17] + 124) = (uint8_t)ARG(0);
        ARG(0) = (uint32_t)S8(c->r[16] + 25);
        c->r[6] = 0x092E0000u;
        ARG(0) = *B(c->r[5] + ARG(0) + c->r[29] + 15);
        c->r[5] = 0x092E1228u;
        *B(c->r[5] + 22) = (uint8_t)ARG(0);
        menu_step_on(c);
    } else {
        ARG(0) = 0;
    }
    c->r[16] = *W(c->r[29] + 20);
    c->r[17] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (): the record screen's pieces: 0x7E kinds 0..0xA, 0xB with +118 of 0x08E75910, 0xC, 0xE, 0xF and,
 * for +29 1 of 0x0951CE28, 0x10 / 0x11; the 0x13 frames (kind 0, and without +29 kind 1 at +98 0, 1 (with
 * +118) and 2), six kind-2 rows each with a 0x0D line (+98 / +82 the row) and three kind-4 pieces. */
SFA_FUNC(0883CF0C, record_screen_pieces) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    for (uint32_t k = 0; k <= 0xA; k++) {
        ARG(0) = 0x7E; c->r[5] = k;
        c->r[31] = 0x0883CF28u + 12 * k; f_08822EAC(c);
    }
    c->r[17] = 0x08E75910u;
    ARG(0) = (uint32_t)S8(c->r[17] + 118);
    c->r[16] = 0x0951CE28u;
    if (ARG(0) != 0) { ARG(0) = 0x7E; c->r[5] = 0xB; c->r[31] = 0x0883CFC4u; f_08822EAC(c); }
    ARG(0) = 0x7E; c->r[5] = 0xC; c->r[31] = 0x0883CFD0u; f_08822EAC(c);
    ARG(0) = 0x7E; c->r[5] = 0xE; c->r[31] = 0x0883CFDCu; f_08822EAC(c);
    ARG(0) = 0x7E; c->r[5] = 0xF; c->r[31] = 0x0883CFE8u; f_08822EAC(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 29);
    c->r[5] = 1;
    if (ARG(0) == c->r[5]) {
        ARG(0) = 0x7E; c->r[5] = 0x10; c->r[31] = 0x0883D004u; f_08822EAC(c);
        ARG(0) = 0x7E; c->r[5] = 0x11; c->r[31] = 0x0883D010u; f_08822EAC(c);
    }
    ARG(0) = 0x13; c->r[5] = 0;
    c->r[31] = 0x0883D01Cu; f_08823338(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 29);
    c->r[16] = 0;
    if (ARG(0) == 0) {
        ARG(0) = 0x13; c->r[5] = 1;
        c->r[31] = 0x0883D034u; f_08823338(c);
        *H(c->r[2] + 98) = 0;
        ARG(0) = (uint32_t)S8(c->r[17] + 118);
        if (ARG(0) != 0) {
            ARG(0) = 0x13; c->r[5] = 1;
            c->r[31] = 0x0883D050u; f_08823338(c);
            ARG(0) = 1;
            *H(c->r[2] + 98) = 1;
        }
        ARG(0) = 0x13; c->r[5] = 1;
        c->r[31] = 0x0883D064u; f_08823338(c);
        ARG(0) = 2;
        *H(c->r[2] + 98) = 2;
        c->r[16] = 0;
    }
    do {
        ARG(0) = 0x13; c->r[5] = 2;
        c->r[31] = 0x0883D07Cu; f_08823338(c);
        *H(c->r[2] + 98) = (uint16_t)c->r[16];
        ARG(0) = 0x7E; c->r[5] = 0xD;
        c->r[31] = 0x0883D08Cu; f_08822EAC(c);
        *H(c->r[2] + 82) = (uint16_t)c->r[16];
        c->r[16] += 1;
        ARG(0) = (int32_t)c->r[16] < 6;
    } while (ARG(0) != 0);
    c->r[16] = 0;
    do {
        ARG(0) = 0x13; c->r[5] = 4;
        c->r[31] = 0x0883D0B0u; f_08823338(c);
        *H(c->r[2] + 98) = (uint16_t)c->r[16];
        c->r[16] += 1;
        ARG(0) = (int32_t)c->r[16] < 3;
    } while (ARG(0) != 0);
    ARG(0) = 0x13;
    tail_s0_s1(c);
}

/* (grid menu, +26 the column, +27 the row, +28 the count): up / down (8 / 4) move the row within the
 * three-wide grid's rows (the last row only as far as the count reaches), left / right (2 / 1) the
 * column (kept within the grid and the count), each with sound 0x38 when it moved;
 * cancel (0x100) with +29 confirms, else backs out (sound 0x2F, +2 back one or two by +118 of
 * 0x08E75910); confirm (0x8080) moves +2 on (sound 0x39) (s0, s1 and ra kept at +16). */
SFA_FUNC(0883D0D8, grid_menu_step) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 0x08E75910u;
    c->r[5] = (uint32_t)S8(c->r[17] + 53);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 26);
    c->r[6] = c->r[5] & 1;
    *W(c->r[29] + 24) = c->r[31];
    c->r[5] = (uint32_t)S8(c->r[16] + 27);
    c->r[8] = *W(0x08E75BA0u + (c->r[6] != 0 ? 12 : 56)) & 0xFFFF;
    c->r[6] = ARG(0);
    c->r[7] = c->r[5];
    int moved = 0;
    if (c->r[8] & 8) {
        c->r[9] = c->r[8] & 8;
        ARG(0) = c->r[5] - 1;
        *B(c->r[16] + 27) = (uint8_t)ARG(0);
        c->r[5] = (uint32_t)S8(c->r[16] + 27);
        if ((int32_t)c->r[5] < 0) {
            *B(c->r[16] + 27) = 0;
            c->r[5] = (uint32_t)S8(c->r[16] + 27);
        }
        moved = c->r[7] != c->r[5] ? 1 : 0;
        ARG(0) = 0;
    } else if (c->r[8] & 4) {
        c->r[9] = c->r[8] & 2;
        c->r[8] = ARG(0);
        c->r[6] = (uint32_t)S8(c->r[16] + 28);
        ARG(0) = 3;
        DIV(c, c->r[6], ARG(0));
        c->r[5] += 1;
        *B(c->r[16] + 27) = (uint8_t)c->r[5];
        c->r[9] = c->lo;
        c->r[8] = (int32_t)c->r[8] < (int32_t)c->r[9];
        c->r[5] = (uint32_t)S8(c->r[16] + 27);
        if (c->r[8] != 0) {
            ARG(0) = (int32_t)c->r[5] < 3;
            int over = ARG(0) == 0;
            ARG(0) = 2;
            if (over) *B(c->r[16] + 27) = 2;
            ARG(0) = (uint32_t)S8(c->r[16] + 27);
        } else {
            DIV(c, c->r[6], ARG(0));
            c->r[8] = c->hi - 1;
            c->r[5] = (int32_t)c->r[8] < (int32_t)c->r[5];
            if (c->r[5] != 0) {
                DIV(c, c->r[6], ARG(0));
                ARG(0) = c->hi - 1;
                *B(c->r[16] + 27) = (uint8_t)ARG(0);
            }
            ARG(0) = (uint32_t)S8(c->r[16] + 27);
        }
        moved = c->r[7] != ARG(0) ? 2 : 0;
        ARG(0) = 0;
    } else if (c->r[8] & 2) {
        c->r[9] = c->r[8] & 1;
        ARG(0) -= 1;
        *B(c->r[16] + 26) = (uint8_t)ARG(0);
        ARG(0) = (uint32_t)S8(c->r[16] + 26);
        if ((int32_t)ARG(0) < 0) {
            *B(c->r[16] + 26) = 0;
            ARG(0) = (uint32_t)S8(c->r[16] + 26);
        }
        moved = c->r[6] != ARG(0) ? 3 : 0;
        ARG(0) = 0;
    } else if (c->r[8] & 1) {
        c->r[8] = (uint32_t)S8(c->r[16] + 28);
        c->r[9] = 3;
        c->r[10] = c->r[8] - 1;
        DIV(c, c->r[10], c->r[9]);
        ARG(0) += 1;
        *B(c->r[16] + 26) = (uint8_t)ARG(0);
        ARG(0) = (uint32_t)S8(c->r[16] + 26);
        c->r[11] = (int32_t)c->lo < (int32_t)ARG(0);
        int wrap = c->r[11] != 0;
        c->r[11] = ARG(0) + ARG(0);
        if (wrap) {
            DIV(c, c->r[10], c->r[9]);
            ARG(0) = c->lo;
            *B(c->r[16] + 26) = (uint8_t)ARG(0);
            ARG(0) = (uint32_t)S8(c->r[16] + 26);
            c->r[11] = ARG(0) + ARG(0);
        }
        c->r[11] = ARG(0) + c->r[11];
        c->r[5] = c->r[11] + c->r[5];
        c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[8];
        if (c->r[5] == 0) {
            DIV(c, c->r[10], c->r[9]);
            c->r[5] = c->hi;
            *B(c->r[16] + 27) = (uint8_t)c->r[5];
        }
        if (c->r[6] != ARG(0)) {
            moved = 4;
        } else {
            ARG(0) = (uint32_t)S8(c->r[16] + 27);
            moved = c->r[7] != ARG(0) ? 4 : 0;
        }
        ARG(0) = 0;
    } else if (c->r[8] & 0x100) {
        ARG(0) = (uint32_t)S8(c->r[16] + 29);
        if (ARG(0) != 0) {
            ARG(0) = 0; c->r[5] = 0x39; c->r[6] = 0xC0;
            c->r[31] = 0x0883D324u; f_0887C4CC(c);
            ARG(0) = *H(c->r[16] + 2) + 1;
            *H(c->r[16] + 2) = (uint16_t)ARG(0);
        } else {
            ARG(0) = 0; c->r[5] = 0x2F; c->r[6] = 0xC0;
            c->r[31] = 0x0883D2F4u; f_0887C4CC(c);
            ARG(0) = (uint32_t)S8(c->r[17] + 118);
            c->r[17] = *H(c->r[16] + 2);
            ARG(0) = c->r[17] + (ARG(0) != 0 ? 0xFFFFFFFFu : 0xFFFFFFFEu);
            *H(c->r[16] + 2) = (uint16_t)ARG(0);
        }
    } else if (c->r[8] & 0x8080) {
        ARG(0) = 0; c->r[5] = 0x39; c->r[6] = 0xC0;
        c->r[31] = 0x0883D348u; f_0887C4CC(c);
        ARG(0) = *H(c->r[16] + 2) + 1;
        *H(c->r[16] + 2) = (uint16_t)ARG(0);
    } else {
        ARG(0) = 0;
    }
    if (moved) {
        static const uint32_t ra[4] = { 0x0883D164u, 0x0883D1F4u, 0x0883D234u, 0x0883D2C8u };
        ARG(0) = 0; c->r[5] = 0x38; c->r[6] = 0xC0;
        c->r[31] = ra[moved - 1]; f_0887C4CC(c);
    }
    tail_s0_s1(c);
}

void f_08822F54(Cpu *c); void f_08822F1C(Cpu *c);

/* (pad, index, last): r2 the index moved by the pad (copied to the frame): a press up (8) / down (4)
 * one back / on (sound 0x38, the repeat timer +6 of timer 20), a hold (+4 word) the same each time the
 * timer runs out (then 6), wrapping 0..last (s0..s2 and ra kept at +104, 0x80 frame); ra the four
 * sound calls' returns (press back / on, hold back / on). */
static void index_by_pad_repeat(Cpu *c, gaddr timer, const uint32_t ra[4]) {
    c->r[29] -= 0x80;
    *W(c->r[29] + 108) = c->r[17];
    c->r[17] = c->r[6] << 24;
    for (int k = 0; k < 11; k++) *W(c->r[29] + 60 + 4 * k) = *W(ARG(0) + 4 * (uint32_t)k);
    ARG(0) = *W(c->r[29] + 72);
    c->r[17] = (uint32_t)((int32_t)c->r[17] >> 24);
    c->r[6] = ARG(0) & 8;
    *W(c->r[29] + 104) = c->r[16];
    *W(c->r[29] + 112) = c->r[18];
    *W(c->r[29] + 116) = c->r[31];
    c->r[16] = c->r[5];
    if (c->r[6] != 0) {
        ARG(0) = 0; c->r[5] = 0x38; c->r[6] = 0xC0;
        c->r[31] = ra[0]; f_0887C4CC(c);
        c->r[5] = timer;
        ARG(0) = 0x14;
        c->r[16] -= 1;
        *B(c->r[5] + 6) = 0x14;
        if ((int32_t)c->r[16] < 0) c->r[16] = c->r[17];
    } else if ((ARG(0) & 4) != 0) {
        ARG(0) = 0; c->r[5] = 0x38; c->r[6] = 0xC0;
        c->r[31] = ra[1]; f_0887C4CC(c);
        c->r[5] = timer;
        ARG(0) = 0x14;
        c->r[16] += 1;
        *B(c->r[5] + 6) = 0x14;
        ARG(0) = (int32_t)c->r[17] < (int32_t)c->r[16];
        if (ARG(0) != 0) c->r[16] = 0;
    } else {
        ARG(0) = *W(c->r[29] + 64);
        c->r[5] = ARG(0) & 8;
        int back = c->r[5] != 0;
        ARG(0) &= 4;
        c->r[18] = timer & 0xFFFF0000u;
        if (back || ARG(0) != 0) {
            c->r[18] = timer;
            ARG(0) = (uint32_t)S8(c->r[18] + 6) - 1;
            c->r[5] = ARG(0) << 24;
            *B(c->r[18] + 6) = (uint8_t)ARG(0);
            ARG(0) = (uint32_t)((int32_t)c->r[5] >> 24);
            int due = (int32_t)ARG(0) < 0;
            ARG(0) = 0;
            if (due) {
                c->r[5] = 0x38; c->r[6] = 0xC0;
                c->r[31] = back ? ra[2] : ra[3]; f_0887C4CC(c);
                ARG(0) = 6;
                if (back) {
                    c->r[16] -= 1;
                    *B(c->r[18] + 6) = 6;
                    if ((int32_t)c->r[16] < 0) c->r[16] = c->r[17];
                } else {
                    c->r[16] += 1;
                    *B(c->r[18] + 6) = 6;
                    ARG(0) = (int32_t)c->r[17] < (int32_t)c->r[16];
                    if (ARG(0) != 0) c->r[16] = 0;
                }
            }
        }
    }
    c->r[2] = c->r[16];
    c->r[16] = *W(c->r[29] + 104);
    c->r[17] = *W(c->r[29] + 108);
    c->r[18] = *W(c->r[29] + 112);
    c->r[31] = *W(c->r[29] + 116);
    c->r[29] += 0x80;
}

SFA_FUNC(0883DB08, index_by_pad_repeat_1f90) {
    static const uint32_t ra[4] = { 0x0883DB9Cu, 0x0883DBD4u, 0x0883DC3Cu, 0x0883DC88u };
    index_by_pad_repeat(c, 0x08B01F90u, ra);
}

/* The same for the repeat timer at 0x08B01FA3. */
SFA_FUNC(0883E7F4, index_by_pad_repeat_1fa3) {
    static const uint32_t ra[4] = { 0x0883E888u, 0x0883E8C0u, 0x0883E928u, 0x0883E974u };
    index_by_pad_repeat(c, 0x08B01FA3u, ra);
}

/* (screen): +1 on, the 0x092E88A0 camera at (-0xA1, -0x3C), the 6 / 0x10 and 0x17 pieces (1, four 2s
 * with +102, 6) and the 0x8C one; then for each of the four sides its 0x354-byte record (by the 4-byte
 * row +5 of 0x08A12388) copied from 0x09517E38 into 0x09524AF0.. and, with a 0x8C kind-1 frame at (0x20,
 * 0x90 - 32 per side) (+88 0x08B01F90), its kind-2 name (+0xF0, +8, +32 the record's +1), a 0x17 cursor
 * (+124, +6 / +10 / +94), a 0x2B marker (+40, +0x2C, -0x18) and a 0x7D kind-2 shadow (s0..s7, fp and ra
 * kept at +24, 0x40 frame). */
SFA_FUNC(0883DCC0, versus_records_screen) {
    c->r[29] -= 0x40;
    c->r[5] = (uint32_t)S8(ARG(0) + 1);
    *W(c->r[29] + 20) = ARG(0);
    c->r[5] += 1;
    *B(ARG(0) + 1) = (uint8_t)c->r[5];
    c->r[5] = 0x092E88A0u;
    ARG(0) = 0xFFFFFF5Fu;
    c->r[6] = 0xFFFFFFC4u;
    *H(c->r[5] + 18) = (uint16_t)ARG(0);
    *H(c->r[5] + 22) = (uint16_t)c->r[6];
    for (int k = 0; k < 8; k++) *W(c->r[29] + 24 + 4 * k) = c->r[16 + k];
    *W(c->r[29] + 56) = c->r[30];
    *W(c->r[29] + 60) = c->r[31];
    ARG(0) = 6; c->r[5] = 0x10;
    c->r[31] = 0x0883DD20u; f_08823338(c);
    ARG(0) = 0x17; c->r[5] = 1;
    c->r[31] = 0x0883DD2Cu; f_08823338(c);
    c->r[18] = 0x09524AF0u;
    c->r[16] = 0;
    do {
        ARG(0) = 0x17; c->r[5] = 2;
        c->r[31] = 0x0883DD44u; f_08823338(c);
        *H(c->r[2] + 102) = (uint16_t)c->r[16];
        c->r[16] += 1;
        ARG(0) = (int32_t)c->r[16] < 4;
    } while (ARG(0) != 0);
    ARG(0) = 0x8C; c->r[5] = 0;
    c->r[31] = 0x0883DD64u; f_08822EAC(c);
    ARG(0) = 0x17; c->r[5] = 6;
    c->r[31] = 0x0883DD70u; f_08823338(c);
    ARG(0) = 0x08A12388u;
    *W(c->r[29] + 16) = ARG(0);
    ARG(0) = 0;
    c->r[30] = 0x09517E38u;
    c->r[21] = 0x08B01F90u;
    c->r[19] = 0;
    c->r[23] = 0x20;
    c->r[22] = 0x90;
    do {
        ARG(0) = *W(c->r[29] + 20);
        c->r[5] = *W(c->r[29] + 16);
        ARG(0) = ((uint32_t)S8(ARG(0) + 5) << 2) + c->r[19] + c->r[5];
        ARG(0) = (uint32_t)S8(ARG(0));
        c->r[5] = 0x354;
        { int64_t m = (int64_t)(int32_t)ARG(0) * (int32_t)c->r[5]; c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32); }
        c->r[6] = 0;
        c->r[7] = 0x6A;
        ARG(0) = c->r[18];
        c->r[5] = c->lo + c->r[30];
        c->r[8] = c->r[5];
        c->r[20] = *W(c->r[8]);
        do {
            c->r[8] = *W(c->r[8] + 4);
            *W(ARG(0)) = c->r[20];
            c->r[6] += 8;
            *W(ARG(0) + 4) = c->r[8];
            c->r[8] = c->r[5] + c->r[6];
            c->r[7] -= 1;
            c->r[20] = *W(c->r[8]);
            ARG(0) = c->r[18] + c->r[6];
        } while (c->r[7] != 0);
        *W(ARG(0)) = c->r[20];
        c->r[20] = c->r[18];
        ARG(0) = 0x8C; c->r[5] = 1;
        c->r[31] = 0x0883DE18u; f_08822EAC(c);
        c->r[17] = c->r[2];
        ARG(0) = c->r[19] << 5;
        if (c->r[17] != 0) {
            *H(c->r[17] + 18) = (uint16_t)c->r[23];
            ARG(0) = c->r[22] - ARG(0);
            *H(c->r[17] + 22) = (uint16_t)ARG(0);
            *W(c->r[17] + 88) = c->r[21];
            *B(c->r[17] + 78) = (uint8_t)c->r[19];
            ARG(0) = 0x8C; c->r[5] = 2;
            c->r[31] = 0x0883DE44u; f_08822EAC(c);
            ARG(0) = (uint32_t)S16(c->r[17] + 18);
            c->r[16] = c->r[2];
            *H(c->r[16] + 18) = (uint16_t)(ARG(0) + 0xF0);
            ARG(0) = (uint32_t)S16(c->r[17] + 22);
            *W(c->r[16] + 88) = c->r[17];
            *H(c->r[16] + 22) = (uint16_t)(ARG(0) + 8);
            *B(c->r[16] + 78) = (uint8_t)c->r[19];
            c->r[5] = (uint32_t)S8(c->r[20] + 1);
            ARG(0) = 0x17;
            *H(c->r[16] + 32) = (uint16_t)c->r[5];
            c->r[5] = 0;
            c->r[31] = 0x0883DE84u; f_08823338(c);
            *W(c->r[2] + 124) = c->r[16];
            ARG(0) = (uint32_t)S16(c->r[16] + 18);
            c->r[5] = 0;
            *H(c->r[2] + 6) = (uint16_t)(ARG(0) - 0x198);
            ARG(0) = (uint32_t)S16(c->r[16] + 22);
            *H(c->r[2] + 94) = (uint16_t)c->r[19];
            *H(c->r[2] + 10) = (uint16_t)(ARG(0) + 1);
            ARG(0) = 0x2B;
            c->r[31] = 0x0883DEB0u; f_08822F54(c);
            ARG(0) = c->r[2];
            if (ARG(0) != 0) {
                *W(ARG(0) + 88) = c->r[16];
                c->r[5] = (uint32_t)S16(c->r[16] + 18);
                *W(c->r[16] + 40) = ARG(0);
                *H(ARG(0) + 18) = (uint16_t)(c->r[5] + 0x2C);
                c->r[5] = (uint32_t)S16(c->r[16] + 22) - 0x18;
                *H(ARG(0) + 22) = (uint16_t)c->r[5];
                c->r[5] = (uint32_t)S8(c->r[20] + 1);
                *H(ARG(0) + 32) = (uint16_t)c->r[5];
            }
            ARG(0) = 0x7D; c->r[5] = 2;
            c->r[31] = 0x0883DEF8u; f_08822F1C(c);
            ARG(0) = (uint32_t)S16(c->r[17] + 18);
            *H(c->r[2] + 18) = (uint16_t)ARG(0);
            ARG(0) = (uint32_t)S16(c->r[17] + 22);
            *W(c->r[2] + 88) = c->r[17];
            *H(c->r[2] + 22) = (uint16_t)ARG(0);
            *B(c->r[2] + 78) = (uint8_t)c->r[19];
        }
        c->r[19] += 1;
        ARG(0) = (int32_t)c->r[19] < 4;
        c->r[18] += 0x354;
    } while (ARG(0) != 0);
    for (int k = 0; k < 8; k++) c->r[16 + k] = *W(c->r[29] + 24 + 4 * k);
    c->r[30] = *W(c->r[29] + 56);
    c->r[31] = *W(c->r[29] + 60);
    c->r[29] += 0x40;
}

/* (pad, value, max): r2 the value moved by the pad (copied to the frame), kept within 0..max: a press
 * up (8) / down (4) one down / up (sound 0x38, the repeat timer +6 of 0x08B01FB8 10, or 20 without the
 * held 0x80 fast key), a hold (+4 word) the same each time the timer runs out (then 3, or 6) (s0..s3
 * and ra kept at +104, 0x80 frame). */
SFA_FUNC(0883F318, value_by_pad_repeat) {
    c->r[29] -= 0x80;
    *W(c->r[29] + 104) = c->r[16];
    c->r[16] = c->r[5];
    *W(c->r[29] + 112) = c->r[18];
    c->r[18] = c->r[6] << 24;
    for (int k = 0; k < 11; k++) *W(c->r[29] + 60 + 4 * k) = *W(ARG(0) + 4 * (uint32_t)k);
    c->r[5] = *W(c->r[29] + 64);
    c->r[18] = (uint32_t)((int32_t)c->r[18] >> 24);
    c->r[6] = c->r[5] & 0x80;
    *W(c->r[29] + 108) = c->r[17];
    *W(c->r[29] + 116) = c->r[19];
    *W(c->r[29] + 120) = c->r[31];
    ARG(0) = *W(c->r[29] + 72);
    if (c->r[6] != 0) { c->r[19] = 0xA; c->r[17] = 3; }
    else { c->r[19] = 0x14; c->r[17] = 6; }
    c->r[6] = ARG(0) & 8;
    if (c->r[6] != 0) {
        ARG(0) = 0; c->r[5] = 0x38; c->r[6] = 0xC0;
        c->r[31] = 0x0883F3D4u; f_0887C4CC(c);
        ARG(0) = 0x08B01FB8u;
        c->r[16] -= 1;
        *B(ARG(0) + 6) = (uint8_t)c->r[19];
        if ((int32_t)c->r[16] < 0) c->r[16] = 0;
    } else if ((ARG(0) & 4) != 0) {
        ARG(0) = 0; c->r[5] = 0x38; c->r[6] = 0xC0;
        c->r[31] = 0x0883F408u; f_0887C4CC(c);
        ARG(0) = 0x08B01FB8u;
        c->r[16] += 1;
        *B(ARG(0) + 6) = (uint8_t)c->r[19];
        ARG(0) = (int32_t)c->r[18] < (int32_t)c->r[16];
        if (ARG(0) != 0) c->r[16] = c->r[18];
    } else {
        int down = (c->r[5] & 8) != 0;
        ARG(0) = c->r[5] & 4;
        if (down || ARG(0) != 0) {
            c->r[19] = 0x08B01FB8u;
            ARG(0) = (uint32_t)S8(c->r[19] + 6) - 1;
            c->r[5] = ARG(0) << 24;
            *B(c->r[19] + 6) = (uint8_t)ARG(0);
            int due = (int32_t)c->r[5] >> 24 < 0;
            ARG(0) = 0;
            if (due) {
                c->r[5] = 0x38; c->r[6] = 0xC0;
                c->r[31] = down ? 0x0883F464u : 0x0883F4ACu; f_0887C4CC(c);
                if (down) {
                    c->r[16] -= 1;
                    *B(c->r[19] + 6) = (uint8_t)c->r[17];
                    if ((int32_t)c->r[16] < 0) c->r[16] = 0;
                } else {
                    c->r[16] += 1;
                    ARG(0) = (int32_t)c->r[18] < (int32_t)c->r[16];
                    *B(c->r[19] + 6) = (uint8_t)c->r[17];
                    if (ARG(0) != 0) c->r[16] = c->r[18];
                }
            }
        } else {
            c->r[19] = 0x08B00000u;
        }
    }
    c->r[2] = c->r[16];
    c->r[16] = *W(c->r[29] + 104);
    c->r[17] = *W(c->r[29] + 108);
    c->r[18] = *W(c->r[29] + 112);
    c->r[19] = *W(c->r[29] + 116);
    c->r[31] = *W(c->r[29] + 120);
    c->r[29] += 0x80;
}

/* A count (cut to 99) written as two characters at at: the tens (a space for none) and the units. */
static void two_digits_at(Cpu *c, gaddr at, uint32_t n) {
    c->r[6] = 0xA;
    c->r[7] = (uint32_t)(int32_t)(int8_t)n;
    c->r[8] = (int32_t)c->r[7] < 99;
    if (c->r[8] == 0) c->r[7] = 0x63;
    DIV(c, c->r[7], c->r[6]);
    c->r[8] = c->lo;
    if (c->r[8] == 0) {
        c->r[8] = 0x20;
        *B(at) = 0x20;
    } else {
        c->r[8] = c->lo + 0x30;
        *B(at) = (uint8_t)c->r[8];
    }
    c->r[7] = c->hi + 0x30;
    *B(at + 1) = (uint8_t)c->r[7];
}

/* (screen): the side's (by +53 of 0x08E75910) record (+784 of 0x092E3EA0 / 0x092E4338): on the first
 * step (+5) its wins (+4 + 1) into the text 0x08A12470 and its current character's (+2) count (+6 + it,
 * + 1) into 0x08A12473; then both drawn (at 0x90 and 0x138) with the character's name 0x08A12478 + 2
 * * it at 0xE0 (s0, s1 and ra kept at +32, 0x30 frame). */
SFA_FUNC(0883F6C0, side_record_counts) {
    c->r[29] -= 0x30;
    c->r[5] = (uint32_t)S8(0x08E75910u + 53);
    c->r[6] = c->r[5] & 1;
    c->r[5] = 0x08A12470u;
    c->r[7] = *B(ARG(0) + 5);
    *W(c->r[29] + 32) = c->r[16];
    *W(c->r[29] + 36) = c->r[17];
    *W(c->r[29] + 40) = c->r[31];
    c->r[16] = c->r[5] + 3;
    c->r[17] = c->r[6] != 0 ? 0x092E3EA0u : 0x092E4338u;
    c->r[17] = *W(c->r[17] + 784);
    if (c->r[7] == 0) {
        c->r[6] = c->r[7] + 1;
        *B(ARG(0) + 5) = (uint8_t)c->r[6];
        ARG(0) = *B(c->r[17] + 4) + 1;
        two_digits_at(c, c->r[5], ARG(0));
        ARG(0) = (uint32_t)S8(c->r[17] + 2);
        ARG(0) = *B(c->r[17] + ARG(0) + 6) + 1;
        two_digits_at(c, c->r[16], ARG(0));
    }
    ARG(0) = c->r[5]; c->r[5] = 2; c->r[6] = 0x90; c->r[7] = 0x17; c->r[8] = 0xB;
    c->r[31] = 0x0883F7ECu; f_0880A6CC(c);
    ARG(0) = (uint32_t)S8(c->r[17] + 2);
    c->r[6] = 0x08A12478u;
    ARG(0) = ARG(0) + ARG(0) + c->r[6];
    c->r[5] = 2; c->r[6] = 0xE0; c->r[7] = 0x18; c->r[8] = 0xB;
    c->r[31] = 0x0883F818u; f_0880A6CC(c);
    ARG(0) = c->r[16]; c->r[5] = 2; c->r[6] = 0x138; c->r[7] = 0x17; c->r[8] = 0xB;
    c->r[31] = 0x0883F830u; f_0880A6CC(c);
    c->r[16] = *W(c->r[29] + 32);
    c->r[17] = *W(c->r[29] + 36);
    c->r[31] = *W(c->r[29] + 40);
    c->r[29] += 0x30;
}

/* A number written right-aligned in the 8-character text at base: its digits from +7 down ('0' alone
 * for none), the rest spaces (r7 / r8 the place, r9 / r10 scratch as the original). */
static void decimal_right_in8(Cpu *c, gaddr base, uint32_t n) {
    uint32_t at = 7;
    if (n != 0) {
        c->r[10] = 0xA;
        do {
            DIVU(c, n, c->r[10]);
            c->r[11] = at + base;
            c->r[2] = c->hi;
            *B(c->r[11]) = (uint8_t)(c->r[2] + 0x30);
            n = c->lo;
            at -= 1;
        } while (n != 0);
    }
    c->r[9] = 0x30;
    if (at == 7) {
        *B(at + base) = 0x30;
        at -= 1;
    }
    c->r[9] = 0x20;
    while ((int32_t)at >= 0) {
        *B(at + base) = 0x20;
        at -= 1;
    }
}

/* (screen): on the first step (+5) the side's (by +53 of 0x08E75910) record (+784) shown: the
 * character's (+2) label byte (0x08A124DD + it) at 0x08A12508, its score (+16 + 4 * it) into the text
 * 0x08A124E0 and, unless the wins (+4 + 1) reach 0x20, its rank's score (the +6 + it entry of the
 * character's 0x08A12518 list) into 0x08A124EA (+6 0), else +6 1 or 2 by that entry; then the three
 * texts drawn (the third the +6 one of the 10-byte texts at 0x08A124EA) (s0..s2 and ra kept at +32). */
SFA_FUNC(0883FAE0, side_record_scores) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 32) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 36) = c->r[17];
    *W(c->r[29] + 40) = c->r[18];
    c->r[6] = *B(c->r[16] + 5);
    c->r[17] = 0x08A124E0u;
    c->r[18] = 0x08A124EAu;
    *W(c->r[29] + 44) = c->r[31];
    ARG(0) = 0x08A10000u;
    if (c->r[6] == 0) {
        c->r[5] = c->r[6] + 1;
        *B(c->r[16] + 5) = (uint8_t)c->r[5];
        c->r[6] = 7;
        c->r[7] = 0x20;
        c->r[5] = (S8(0x08E75910u + 53) & 1) != 0 ? 0x092E3EA0u : 0x092E4338u;
        c->r[5] = *W(c->r[5] + 784);
        c->r[9] = (uint32_t)S8(c->r[5] + 2);
        c->r[8] = *B(c->r[9] + 0x08A124DCu + 1);
        *B(ARG(0) + 9480) = (uint8_t)c->r[8];
        c->r[8] = ((uint32_t)S8(c->r[5] + 2) << 2) + c->r[5];
        c->r[9] = *W(c->r[8] + 16);
        decimal_right_in8(c, c->r[17], c->r[9]);
        c->r[8] = c->r[5];
        c->r[9] = *B(c->r[8] + 4) + 1;
        c->r[5] = (uint32_t)S8(c->r[8] + 2);
        c->r[8] = *B(c->r[8] + c->r[5] + 6);
        if (c->r[9] == c->r[7]) {
            c->r[5] = c->r[8] + 1;
            *B(c->r[16] + 6) = c->r[5] == c->r[7] ? 1 : 2;
            c->r[5] = c->r[5] == c->r[7] ? 1 : 2;
        } else {
            c->r[5] = *W((c->r[5] << 2) + 0x08A12514u + 4);
            c->r[7] = c->r[8] << 2;
            c->r[5] = *W(c->r[5] + c->r[7]);
            decimal_right_in8(c, c->r[18], c->r[5]);
            *B(c->r[16] + 6) = 0;
        }
    }
    ARG(0) += 0x2508; c->r[5] = 1; c->r[6] = 0x10; c->r[7] = 0x30; c->r[8] = 9;
    c->r[31] = 0x0883FCB8u; f_0880A6CC(c);
    ARG(0) = c->r[17]; c->r[5] = 1; c->r[6] = 0x18; c->r[7] = 0x40; c->r[8] = 3;
    c->r[31] = 0x0883FCD0u; f_0880A6CC(c);
    ARG(0) = *B(c->r[16] + 6);
    ARG(0) = ARG(0) * 10 + c->r[18];
    c->r[5] = 1; c->r[6] = 0x60; c->r[7] = 0x40; c->r[8] = 3;
    c->r[31] = 0x0883FCF8u; f_0880A6CC(c);
    c->r[16] = *W(c->r[29] + 32);
    c->r[17] = *W(c->r[29] + 36);
    c->r[18] = *W(c->r[29] + 40);
    c->r[31] = *W(c->r[29] + 44);
    c->r[29] += 0x30;
}

/* (sprite): the cursor's frame list (+156) from the halves at 0x09524AA0 (to a negative one): every
 * 4 frames (+82) +112 moves on through 4 shades; each entry a 2x2 tile pair from the +856 table of
 * 0x09517A78 (0x08A126B0) with the shade (0x08A12A70 + +112, + 0xCF) built at 0x08B02510, then copied
 * back to front into the list (the last marked 0x8000); 0x088215C4 draws it. */
SFA_FUNC(08840ACC, cursor_frames_by_shade) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S16(ARG(0) + 82);
    c->r[5] = 0x09524AA0u;
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[6] == 0) {
        c->r[6] = (uint32_t)S16(ARG(0) + 112) + 1;
        c->r[7] = 3;
        *H(ARG(0) + 112) = (uint16_t)c->r[6];
        *H(ARG(0) + 82) = 3;
        c->r[6] = (int32_t)S16(ARG(0) + 112) < 4;
        if (c->r[6] == 0) *H(ARG(0) + 112) = 0;
    } else {
        *H(ARG(0) + 82) = (uint16_t)(c->r[6] - 1);
    }
    c->r[6] = *W(ARG(0) + 156);
    c->r[2] = c->r[5];
    c->r[5] = 0x4000;
    c->r[7] = 0xC000;
    *H(c->r[6] + 4) = 0x4000;
    *H(c->r[6] + 10) = 0xC000;
    c->r[6] = 0x08B02510u;
    c->r[10] = 0x09517A78u;
    c->r[9] = 0x08A126B0u;
    c->r[7] = 0x08A12A70u;
    c->r[5] = 0;
    c->r[8] = 0xD5;
    c->r[11] = (uint32_t)S16(c->r[2]);
    while ((int32_t)c->r[11] >= 0) {
        c->r[3] = *W(((uint32_t)S8(c->r[10] + 856) << 2) + c->r[9]);
        c->r[11] = c->r[3] + (c->r[11] << 2);
        c->r[3] = (uint32_t)S16(c->r[11] + 2);
        c->r[11] = (uint32_t)S16(c->r[11]);
        *H(c->r[6]) = (uint16_t)c->r[11];
        *H(c->r[6] + 2) = (uint16_t)c->r[3];
        c->r[11] += 1;
        *H(c->r[6] + 4) = (uint16_t)c->r[8];
        c->r[3] += 2;
        *H(c->r[6] + 6) = (uint16_t)c->r[11];
        *H(c->r[6] + 8) = (uint16_t)c->r[3];
        c->r[11] = (uint32_t)S16(ARG(0) + 112);
        c->r[2] += 2;
        c->r[11] = (uint32_t)S8(c->r[11] + c->r[7]);
        c->r[5] += 1;
        c->r[11] += 0xCF;
        *H(c->r[6] + 10) = (uint16_t)c->r[11];
        c->r[6] += 0xC;
        c->r[11] = (uint32_t)S16(c->r[2]);
    }
    c->r[7] = 0;
    if (c->r[5] != 0) {
        c->r[5] <<= 1;
        c->r[8] = *W(ARG(0) + 156);
        c->r[6] -= 6;
        do {
            c->r[9] = (uint32_t)S16(c->r[6]);
            c->r[7] += 1;
            *H(c->r[8]) = (uint16_t)c->r[9];
            c->r[9] = (uint32_t)S16(c->r[6] + 2);
            *H(c->r[8] + 2) = (uint16_t)c->r[9];
            c->r[9] = *H(c->r[6] + 4);
            c->r[6] -= 6;
            *H(c->r[8] + 4) = (uint16_t)c->r[9];
            c->r[9] = (int32_t)c->r[7] < (int32_t)c->r[5];
            c->r[8] += 6;
        } while (c->r[9] != 0);
        c->r[5] = *H(c->r[8] - 2) | 0x8000;
        *H(c->r[8] - 2) = (uint16_t)c->r[5];
    }
    c->r[31] = 0x08840C2Cu; f_088215C4(c);
    frame_out(c);
}

/* (): the selected record's line (the +907 entry, 24 bytes, of the +860 list of 0x09517A78): its
 * title (0x089FE97C when it is the +908 one, else 0x089FE988), the 0x089FE994 label, then by its kind
 * (+13): 9 three names (+15, +18, +21 of 0x08A126D0), 8 / 0xC / 0x15 two (+15, +18), others one (+15),
 * and the kind's text (0x08A12934) after them (s0..s4 and ra kept at +32, 0x40 frame). */
SFA_FUNC(08840D30, record_line_texts) {
    c->r[29] -= 0x40;
    ARG(0) = 0x09517A78u;
    c->r[5] = *W(ARG(0) + 860);
    c->r[6] = (uint32_t)S8(ARG(0) + 907);
    *W(c->r[29] + 48) = c->r[20];
    c->r[20] = *W(c->r[5]);
    c->r[5] = c->r[6] << 3;
    c->r[7] = c->r[5] + c->r[5];
    *W(c->r[29] + 36) = c->r[17];
    c->r[5] += c->r[7];
    ARG(0) = (uint32_t)S8(ARG(0) + 908);
    *W(c->r[29] + 32) = c->r[16];
    c->r[20] += c->r[5];
    c->r[17] = 0x08A126D0u;
    *W(c->r[29] + 40) = c->r[18];
    *W(c->r[29] + 44) = c->r[19];
    *W(c->r[29] + 52) = c->r[31];
    c->r[16] = 0x08A12934u;
    int sel = c->r[6] == ARG(0);
    ARG(0) = sel ? 0x089FE97Cu : 0x089FE988u;
    c->r[5] = 1; c->r[6] = 0x10; c->r[7] = 0xA6; c->r[8] = 1;
    c->r[31] = sel ? 0x08840DA4u : 0x08840DCCu; f_0880A6CC(c);
    c->r[19] = sel ? 0x70 : 0x68;
    c->r[18] = sel ? 0x88 : 0x80;
    ARG(0) = 0x089FE994u; c->r[5] = 1; c->r[6] = c->r[19]; c->r[7] = 0xA6; c->r[8] = 3;
    c->r[31] = 0x08840DF0u; f_0880A6CC(c);
    ARG(0) = ((uint32_t)S8(c->r[20] + 15) << 2) + c->r[17];
    c->r[5] = (uint32_t)S8(c->r[20] + 13);
    c->r[19] = c->r[18];
    c->r[6] = 9;
    ARG(0) = *W(ARG(0));
    if (c->r[5] == c->r[6]) {
        c->r[5] = 0; c->r[6] = c->r[19]; c->r[7] = 0xA7; c->r[8] = 3;
        c->r[31] = 0x08840E24u; f_0880A6CC(c);
        ARG(0) = *W(((uint32_t)S8(c->r[20] + 18) << 2) + c->r[17]);
        c->r[5] = 0; c->r[6] = c->r[19]; c->r[7] = 0xAF; c->r[8] = 3;
        c->r[31] = 0x08840E48u; f_0880A6CC(c);
        ARG(0) = (uint32_t)S8(c->r[20] + 21) << 2;
        c->r[18] = (uint32_t)(int32_t)(int16_t)(c->r[18] + 0x28);
        ARG(0) = *W(ARG(0) + c->r[17]);
        c->r[5] = 0; c->r[6] = c->r[18]; c->r[7] = 0xA7; c->r[8] = 3;
        c->r[31] = 0x08840E78u; f_0880A6CC(c);
        ARG(0) = c->r[18] + 0x40;
        c->r[5] = (uint32_t)S8(c->r[20] + 13);
        c->r[19] = (uint32_t)(int32_t)(int16_t)ARG(0);
        ARG(0) = c->r[5] << 2;
        c->r[20] = *W(ARG(0) + c->r[16]);
    } else {
        int two = c->r[5] == 8 || c->r[5] == 0xC || c->r[5] == 0x15;
        if (two) {
            c->r[5] = 0; c->r[6] = c->r[19]; c->r[7] = 0xA7; c->r[8] = 3;
            c->r[31] = 0x08840EC8u; f_0880A6CC(c);
            ARG(0) = *W(((uint32_t)S8(c->r[20] + 18) << 2) + c->r[17]);
            c->r[5] = 0; c->r[6] = c->r[19]; c->r[7] = 0xAF; c->r[8] = 3;
            c->r[31] = 0x08840EECu; f_0880A6CC(c);
        } else {
            c->r[5] = 1; c->r[6] = c->r[19]; c->r[7] = 0xA6; c->r[8] = 3;
            c->r[31] = 0x08840F10u; f_0880A6CC(c);
        }
        ARG(0) = (uint32_t)S8(c->r[20] + 13) << 2;
        c->r[20] = *W(ARG(0) + c->r[16]);
        ARG(0) = c->r[18] + 0x48;
        c->r[19] = (uint32_t)(int32_t)(int16_t)ARG(0);
    }
    ARG(0) = c->r[20]; c->r[5] = 1; c->r[6] = c->r[19]; c->r[7] = 0xA6; c->r[8] = 2;
    c->r[31] = 0x08840F44u; f_0880A6CC(c);
    for (int k = 0; k < 5; k++) c->r[16 + k] = *W(c->r[29] + 32 + 4 * k);
    c->r[31] = *W(c->r[29] + 52);
    c->r[29] += 0x40;
}

void f_08821424(Cpu *c); void f_089FB928(Cpu *c); void f_089FB6A8(Cpu *c); void f_089FBA04(Cpu *c);

/* (window): on the first step (+5) either (with +857 of 0x09517A78) +82 1, or the shown record's three
 * bytes (from the +894 / +856 entry of 0x08A12778) into the 0x08A12A74 text and a rolled +84; later
 * (until mode +8 of 0x08E75910 reaches 9, then 0x088231C8) the record text and 0x089FE998 (moved by
 * the +9 byte) and the +84 rolled line (0x08A12990 at the 0x08A12A9C column), or with +857 the
 * flashing pair (+82 1..7, held at 2 by +6 of the mode) of the +856 entry (0x08A129B0, the 0x08A12A80
 * columns) (s0..s3 and ra kept at +32, 0x40 frame). */
SFA_FUNC(08840F64, record_window_step) {
    c->r[29] -= 0x40;
    *W(c->r[29] + 32) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 5);
    *W(c->r[29] + 36) = c->r[17];
    *W(c->r[29] + 40) = c->r[18];
    *W(c->r[29] + 44) = c->r[19];
    *W(c->r[29] + 48) = c->r[31];
    int first = ARG(0) == 0;
    ARG(0) += 1;
    if (first) {
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
        ARG(0) = 0x09517A78u;
        c->r[5] = (uint32_t)S8(ARG(0) + 857);
        if (c->r[5] != 0) {
            ARG(0) = 1;
            *H(c->r[16] + 82) = 1;
        } else {
            c->r[5] = (uint32_t)S8(ARG(0) + 856);
            c->r[6] = 0x08A12AACu;
            ARG(0) = (uint32_t)S16(ARG(0) + 894);
            c->r[5] = *H(c->r[5] + c->r[5] + c->r[6]);
            ARG(0) = *W(((ARG(0) + c->r[5]) << 2) + 0x08A12778u);
            c->r[5] = 0x08A12A74u;
            c->r[6] = (uint32_t)S8(ARG(0));
            *B(c->r[5] + 6) = (uint8_t)c->r[6];
            c->r[6] = (uint32_t)S8(ARG(0) + 2);
            *B(c->r[5] + 8) = (uint8_t)c->r[6];
            ARG(0) = (uint32_t)S8(ARG(0) + 3);
            *B(c->r[5] + 9) = (uint8_t)ARG(0);
            c->r[31] = 0x08840FFCu; f_08821368(c);
            ARG(0) = c->r[2] & 7;
            *H(c->r[16] + 84) = (uint16_t)ARG(0);
        }
    } else {
        ARG(0) = 0x08E75910u;
        c->r[5] = (int32_t)*H(ARG(0) + 8) < 9;
        if (c->r[5] == 0) {
            ARG(0) = c->r[16]; c->r[31] = 0x0884104Cu; f_088231C8(c);
            goto out;
        }
        c->r[18] = 0x09517A78u;
        c->r[5] = (uint32_t)S8(c->r[18] + 857);
        c->r[17] = 0x089FE998u;
        if (c->r[5] == 0) {
            ARG(0) = 0x08A12A74u;
            c->r[5] = (uint32_t)S8(ARG(0) + 9);
            c->r[18] = 0x08A12990u;
            c->r[19] = 0x08A12A9Cu;
            int moved = c->r[5] != 0;
            c->r[5] = 2; c->r[6] = moved ? 0x18 : 0x20; c->r[7] = 0xB5; c->r[8] = 2;
            c->r[31] = moved ? 0x0884109Cu : 0x088410E8u; f_0880A6CC(c);
            ARG(0) = c->r[17]; c->r[5] = 2; c->r[6] = moved ? 0xC8 : 0xC0; c->r[7] = 0xB5; c->r[8] = 2;
            c->r[31] = moved ? 0x088410B4u : 0x08841100u; f_0880A6CC(c);
            ARG(0) = *H(c->r[16] + 84);
            c->r[5] = ARG(0) << 2;
            c->r[16] = *W(c->r[5] + c->r[18]);
            ARG(0) = (uint32_t)S16(ARG(0) + ARG(0) + c->r[19]);
            c->r[6] = ARG(0);
            ARG(0) = c->r[16]; c->r[5] = 2; c->r[7] = 0xC5; c->r[8] = 2;
            c->r[31] = 0x08841134u; f_0880A6CC(c);
        } else {
            c->r[5] = *H(ARG(0) + 6);
            ARG(0) = 2;
            if (c->r[5] == ARG(0)) {
                *H(c->r[16] + 82) = 2;
            } else {
                ARG(0) = (uint32_t)S16(c->r[16] + 82) + 1;
                c->r[5] = 8;
                c->r[6] = ARG(0) << 16;
                *H(c->r[16] + 82) = (uint16_t)ARG(0);
                int wrap = (uint32_t)((int32_t)c->r[6] >> 16) == c->r[5];
                ARG(0) = 1;
                if (wrap) *H(c->r[16] + 82) = 1;
            }
            ARG(0) = (uint32_t)S8(c->r[18] + 856);
            c->r[5] = *W((ARG(0) << 2) + 0x08A129B0u);
            c->r[19] = 0x08A12A80u;
            c->r[6] = (uint32_t)S16(c->r[16] + 82);
            ARG(0) = ARG(0) + ARG(0) + c->r[19];
            c->r[8] = c->r[6] & 0xFF;
            c->r[6] = (uint32_t)S16(ARG(0));
            ARG(0) = c->r[5]; c->r[5] = 2; c->r[7] = 0xBD;
            c->r[31] = 0x088411B4u; f_0880A6CC(c);
            ARG(0) = (uint32_t)S8(c->r[18] + 856);
            c->r[8] = (uint32_t)S16(c->r[16] + 82);
            ARG(0) = ARG(0) + ARG(0) + c->r[19];
            c->r[6] = (uint32_t)S16(ARG(0) + 14);
            c->r[8] &= 0xFF;
            ARG(0) = c->r[17]; c->r[5] = 2; c->r[7] = 0xBD;
            c->r[31] = 0x088411DCu; f_0880A6CC(c);
        }
    }
out:
    for (int k = 0; k < 4; k++) c->r[16 + k] = *W(c->r[29] + 32 + 4 * k);
    c->r[31] = *W(c->r[29] + 48);
    c->r[29] += 0x40;
}

/* The grid cell's look for 0x08841E4C: the (row * 6 + col)-th set bit of the +20 mask of 0x0951CE28
 * (32 at most) picks the half of 0x08A11F80 for +84, shown by 0x08821424; the registers as the two
 * copies in the original (idx, count, tries, mask, one, base). */
static void grid_cell_look(Cpu *c, int ri, int rc, int rt, int rm, int r1, int rb, uint32_t back) {
    c->r[ri] = 0; c->r[rc] = 0; c->r[rt] = 0;
    c->r[rm] = *W(c->r[17] + 20);
    c->r[r1] = 1;
    c->r[rb] = 0x08A11F80u;
    for (;;) {
        c->r[11] = c->r[r1] << (c->r[ri] & 31);
        c->r[11] = c->r[rm] & c->r[11];
        if (c->r[11] != 0) {
            DIV(c, c->r[18], c->r[19]);
            c->r[11] = c->lo;
            c->r[2] = c->r[11] + c->r[11];
            c->r[11] = (c->r[11] + c->r[2]) * 2 + ARG(0);
            int hit = c->r[rc] == c->r[11];
            c->r[rc] += 1;
            if (hit) break;
        }
        c->r[rt] += 1;
        c->r[11] = (int32_t)c->r[rt] < 32;
        c->r[ri] += 1;
        if (c->r[11] == 0) break;
    }
    ARG(0) = c->r[ri] + c->r[ri] + c->r[rb];
    c->r[5] = *H(ARG(0));
    ARG(0) = c->r[16];
    *H(c->r[16] + 84) = (uint16_t)c->r[5];
    c->r[31] = back; f_08821424(c);
}

/* (cell, +82 its index): in the six-wide grid of 0x0951CE28 (+26 / +27 the cursor, +28 the count) a
 * cell before the cursor's row, or in its row up to the count's remainder, gets its look (above); all
 * are lit (0xFF) except on the +2 step 2 page where only the cursor's column is (others 0x80) (s0..s3
 * and ra kept at +16, 0x30 frame). */
SFA_FUNC(08841E4C, grid_cell_step) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 0x0951CE28u;
    c->r[5] = (uint32_t)S8(c->r[17] + 28);
    *W(c->r[29] + 28) = c->r[19];
    c->r[19] = 6;
    DIV(c, c->r[5], c->r[19]);
    c->r[6] = (uint32_t)S8(c->r[17] + 26);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[6] * 3;
    *W(c->r[29] + 24) = c->r[18];
    c->r[18] = (uint32_t)S8(c->r[17] + 27);
    c->r[18] = ARG(0) + c->r[18];
    *W(c->r[29] + 32) = c->r[31];
    c->r[6] = c->lo * 6;
    c->r[6] = (int32_t)c->r[18] < (int32_t)c->r[6];
    ARG(0) = (uint32_t)S16(c->r[16] + 82);
    if (c->r[6] != 0) {
        c->r[10] = 0x08A10000u;
        grid_cell_look(c, 5, 6, 7, 8, 9, 10, 0x08841FACu);
    } else {
        DIV(c, c->r[5], c->r[19]);
        c->r[5] = c->hi;
        c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
        int in_row = c->r[5] != 0;
        c->r[5] = 0x08A10000u;
        if (in_row) grid_cell_look(c, 10, 9, 8, 7, 6, 5, 0x08841F30u);
    }
    ARG(0) = *H(c->r[17] + 2);
    c->r[5] = 2;
    int page2 = ARG(0) == c->r[5];
    ARG(0) = 0xFF;
    if (page2) {
        DIV(c, c->r[18], c->r[19]);
        ARG(0) = (uint32_t)S16(c->r[16] + 82);
        c->r[5] = c->hi;
        ARG(0) = c->r[5] != ARG(0) ? 0x80 : 0xFF;
    }
    *B(c->r[16] + 163) = (uint8_t)ARG(0);
    *B(c->r[16] + 162) = (uint8_t)ARG(0);
    *B(c->r[16] + 161) = (uint8_t)ARG(0);
    for (int k = 0; k < 4; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

/* One radar point: the stat (at least 8) as a float in f14 (f12 for the last). */
static void radar_stat(Cpu *c, int f, gaddr at) {
    c->r[19] = (uint32_t)S16(at);
    if ((int32_t)c->r[19] < 8) c->r[19] = 8;
    c->f[f] = c->r[19];
    FSET(c, f, (float)(int32_t)c->f[f]);
}

/* (chart): the five-point stat chart of the +16 fighter of 0x0951CE28: each stat (+38..+46, at least 8)
 * along its spoke (x +12..+20 by 0 / 0.473 / 0.293 / -0.293 / -0.473, y +24..+32 by -0.5 / -0.154 /
 * 0.4 / 0.4 / -0.154), +93 set, then each x scaled through the double pair at 0x08A12CD8 (s0..s3 and
 * ra kept at the 0x20 frame). */
SFA_FUNC(08842A1C, stat_chart_points) {
    c->r[29] -= 0x20;
    c->r[5] = *W(0x0951CE28u + 16);
    c->r[6] = 0xBE1D036Au;
    c->f[13] = c->r[6];
    *W(c->r[29] + 12) = c->r[19];
    c->r[6] = 0x3ECCCCCDu;
    c->f[12] = c->r[6];
    *W(c->r[29]) = c->r[16];
    *W(c->r[29] + 4) = c->r[17];
    *W(c->r[29] + 8) = c->r[18];
    *W(c->r[29] + 16) = c->r[31];
    radar_stat(c, 14, c->r[5] + 38);
    c->r[6] = 0xBF000000u;
    c->f[15] = c->r[6];
    *H(ARG(0) + 12) = 0;
    FSET(c, 14, FS(c, 14) * FS(c, 15));
    c->f[14] = (uint32_t)CVT_TRUNC(c, FS(c, 14));
    c->r[6] = c->f[14];
    *H(ARG(0) + 24) = (uint16_t)c->r[6];
    static const uint32_t kx[3] = { 0x3EF258BFu, 0x3E962FC9u, 0xBE962FC9u };
    static const int fy[3] = { 13, 12, 12 };
    for (int k = 0; k < 3; k++) {
        radar_stat(c, 14, c->r[5] + 40 + 2 * (uint32_t)k);
        c->r[6] = kx[k];
        c->f[15] = c->r[6];
        FSET(c, 15, FS(c, 14) * FS(c, 15));
        int out = k == 2 ? 12 : 14;
        FSET(c, out, FS(c, 14) * FS(c, fy[k]));
        c->f[15] = (uint32_t)CVT_TRUNC(c, FS(c, 15));
        c->f[out] = (uint32_t)CVT_TRUNC(c, FS(c, out));
        c->r[6] = c->f[15];
        *H(ARG(0) + 14 + 2 * (uint32_t)k) = (uint16_t)c->r[6];
        c->r[6] = c->f[out];
        *H(ARG(0) + 26 + 2 * (uint32_t)k) = (uint16_t)c->r[6];
    }
    radar_stat(c, 12, c->r[5] + 46);
    c->r[5] = 0xBEF258BFu;
    c->f[14] = c->r[5];
    c->r[6] = 1;
    FSET(c, 14, FS(c, 12) * FS(c, 14));
    *B(ARG(0) + 93) = 1;
    c->r[17] = *W(0x08A12CDCu);
    c->r[16] = *W(0x08A12CD8u);
    FSET(c, 12, FS(c, 12) * FS(c, 13));
    c->f[14] = (uint32_t)CVT_TRUNC(c, FS(c, 14));
    c->r[19] = 0;
    c->r[18] = ARG(0);
    c->f[12] = (uint32_t)CVT_TRUNC(c, FS(c, 12));
    c->r[5] = c->f[14];
    *H(ARG(0) + 20) = (uint16_t)c->r[5];
    c->r[5] = c->f[12];
    *H(ARG(0) + 32) = (uint16_t)c->r[5];
    do {
        ARG(0) = (uint32_t)S16(c->r[18] + 12);
        c->r[31] = 0x08842BC0u; f_089FB928(c);
        c->r[5] = c->r[3]; c->r[7] = c->r[17]; ARG(0) = c->r[2]; c->r[6] = c->r[16];
        c->r[31] = 0x08842BD4u; f_089FB6A8(c);
        c->r[5] = c->r[3]; ARG(0) = c->r[2];
        c->r[31] = 0x08842BE0u; f_089FBA04(c);
        *H(c->r[18] + 12) = (uint16_t)c->r[2];
        c->r[19] += 1;
        ARG(0) = (int32_t)c->r[19] < 5;
        c->r[18] += 2;
    } while (ARG(0) != 0);
    c->r[16] = *W(c->r[29]);
    c->r[17] = *W(c->r[29] + 4);
    c->r[18] = *W(c->r[29] + 8);
    c->r[19] = *W(c->r[29] + 12);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

void f_088233BC(Cpu *c); void f_08822B88(Cpu *c); void f_08848654(Cpu *c);

/* (prompt window): in mode 7 only: on its first step (+128) the yes/no window set up (layer 7, frame
 * 9, at (0x7C, 0x94), 0x88 x 0x18, the 0x80 / 0x40 / 0xF0 colours); later placed by the choice (+10 of
 * 0x08E75910: 0x7C / 0x94), its +48 glow pulsing between 0x80 and 0xF0 by 2 (+130 the way), and the
 * two answers 0x089FE9E0 / 0x089FE9E8 drawn lit by the choice (0x08A12E1C) on layer 2 (s0..s2 and ra
 * kept at +32, 0x30 frame). */
SFA_FUNC(0884392C, yes_no_window_step) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 32) = c->r[16];
    c->r[16] = 0x08E75910u;
    c->r[6] = *H(c->r[16] + 8);
    c->r[5] = 7;
    *W(c->r[29] + 36) = c->r[17];
    *W(c->r[29] + 40) = c->r[18];
    *W(c->r[29] + 44) = c->r[31];
    if (c->r[6] == c->r[5]) {
        c->r[5] = *B(ARG(0) + 128);
        int first = c->r[5] == 0;
        c->r[5] += 1;
        if (first) {
            c->r[6] = 1;
            *B(ARG(0) + 128) = (uint8_t)c->r[5];
            *B(ARG(0) + 93) = 1;
            *B(ARG(0) + 2) = 0;
            *B(ARG(0) + 55) = 7;
            *B(ARG(0) + 56) = 9;
            *B(ARG(0) + 136) = 0x80;
            *B(ARG(0) + 3) = 0;
            *H(ARG(0) + 6) = 0x7C;
            *H(ARG(0) + 10) = 0x94;
            for (int k = 3; k >= 0; k--) *B(ARG(0) + 36 + (uint32_t)k) = 0x80;
            for (int k = 3; k >= 0; k--) *B(ARG(0) + 42 + (uint32_t)k) = 0x40;
            for (int k = 3; k >= 0; k--) *B(ARG(0) + 48 + (uint32_t)k) = 0xF0;
            *H(ARG(0) + 12) = 0;
            *H(ARG(0) + 24) = 0;
            *H(ARG(0) + 14) = 0x88;
            *H(ARG(0) + 26) = 0x18;
            *B(ARG(0) + 130) = 0;
            c->r[5] = 0x88; c->r[6] = 0x18; c->r[7] = 0x94;
        } else {
            c->r[7] = *H(c->r[16] + 10);
            c->r[5] = *B(ARG(0) + 48);
            c->r[6] = *B(ARG(0) + 130);
            c->r[17] = 0x08A12E1Cu;
            c->r[7] = c->r[7] != 0 ? 0x7C : 0x94;
            *H(ARG(0) + 10) = (uint16_t)c->r[7];
            *B(ARG(0) + 136) = (uint8_t)c->r[5];
            if (c->r[6] == 0) {
                c->r[5] = (uint32_t)(int32_t)(int16_t)(c->r[5] - 2);
                c->r[7] = (int32_t)c->r[5] < 128;
                if (c->r[7] != 0) {
                    c->r[5] = c->r[6] ^ 1;
                    c->r[6] = 0x80;
                    *B(ARG(0) + 130) = (uint8_t)c->r[5];
                    for (int k = 3; k >= 0; k--) *B(ARG(0) + 48 + (uint32_t)k) = 0x80;
                } else {
                    for (int k = 3; k >= 0; k--) *B(ARG(0) + 48 + (uint32_t)k) = (uint8_t)c->r[5];
                }
            } else {
                c->r[5] = (uint32_t)(int32_t)(int16_t)(c->r[5] + 2);
                c->r[7] = (int32_t)c->r[5] < 241;
                if (c->r[7] != 0) {
                    for (int k = 3; k >= 0; k--) *B(ARG(0) + 48 + (uint32_t)k) = (uint8_t)c->r[5];
                } else {
                    c->r[5] = c->r[6] ^ 1;
                    c->r[6] = 0xF0;
                    *B(ARG(0) + 130) = (uint8_t)c->r[5];
                    for (int k = 3; k >= 0; k--) *B(ARG(0) + 48 + (uint32_t)k) = 0xF0;
                }
            }
            ARG(0) = *H(c->r[16] + 10);
            c->r[8] = *B(ARG(0) + c->r[17]);
            c->r[18] = 2;
            ARG(0) = 0x089FE9E0u; c->r[5] = 2; c->r[6] = 0x88; c->r[7] = 0x60;
            c->r[31] = 0x08843B08u; f_0880A6CC(c);
            *B(c->r[2] + 12) = (uint8_t)c->r[18];
            ARG(0) = (*H(c->r[16] + 10) ^ 1) + c->r[17];
            c->r[5] = 2;
            c->r[8] = *B(ARG(0));
            ARG(0) = 0x089FE9E8u; c->r[6] = 0x90; c->r[7] = 0x78;
            c->r[31] = 0x08843B34u; f_0880A6CC(c);
            *B(c->r[2] + 12) = (uint8_t)c->r[18];
        }
    }
    c->r[16] = *W(c->r[29] + 32);
    c->r[17] = *W(c->r[29] + 36);
    c->r[18] = *W(c->r[29] + 40);
    c->r[31] = *W(c->r[29] + 44);
    c->r[29] += 0x30;
}

/* 1 when the menu mode (+8 of 0x08E75910) is one of the three (or, with 0x088D5E44, the two) given. */
static int mode_in(uint32_t mode, const uint16_t *set, int n) {
    for (int k = 0; k < n; k++) if (mode == set[k]) return 1;
    return 0;
}

/* (panel): step 0 opens it (modes 9 / 0xC / 0x11, or 4 / 7 with 0x088D5E44: layer 7, frame 9 at
 * (0xE8, 0x36 / 0x3B by 0x088D5E44), 0x60 / 0 / 0xC0 colours), step 1 grows it (+14 by 8, +26 by 2 to
 * 0x80 x 0x20, then 0x16 piece 6 and the mode on), step 2 shrinks it back in modes 0xB / 0xE / 0x10 (or
 * 6 / 9 / 0xB with 0x088D5E44) and, once shut, the mode moves on (for mode 0xB with 0x088D5E44 first
 * 0x088233BC and +14 / +10 of the menu) (s0, s1 and ra kept at +16). */
SFA_FUNC(08843B50, panel_open_grow_shrink) {
    static const uint16_t open_a[3] = { 9, 0xC, 0x11 }, open_b[2] = { 4, 7 };
    static const uint16_t shut_a[3] = { 0xB, 0xE, 0x10 }, shut_b[3] = { 6, 9, 0xB };
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 128);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 0x08E75910u;
    *W(c->r[29] + 24) = c->r[31];
    if (ARG(0) == 0) {
        c->r[31] = 0x08843B7Cu; f_088D5E44(c);
        int open = c->r[2] == 0 && mode_in(*H(c->r[17] + 8), open_a, 3);
        if (!open) {
            c->r[31] = 0x08843BACu; f_088D5E44(c);
            open = c->r[2] != 0 && mode_in(*H(c->r[17] + 8), open_b, 2);
        }
        if (open) {
            ARG(0) = *B(c->r[16] + 128) + 1;
            c->r[5] = 1;
            *B(c->r[16] + 128) = (uint8_t)ARG(0);
            *B(c->r[16] + 93) = 1;
            *B(c->r[16] + 2) = 0;
            *B(c->r[16] + 55) = 7;
            *B(c->r[16] + 56) = 9;
            *B(c->r[16] + 136) = 0x80;
            *B(c->r[16] + 3) = 0;
            ARG(0) = 0xE8;
            *H(c->r[16] + 6) = 0xE8;
            c->r[31] = 0x08843C0Cu; f_088D5E44(c);
            ARG(0) = c->r[2] != 0 ? 0x36 : 0x3B;
            *H(c->r[16] + 10) = (uint16_t)ARG(0);
            *H(c->r[16] + 12) = 0;
            *H(c->r[16] + 24) = 0;
            *H(c->r[16] + 14) = 0;
            *H(c->r[16] + 26) = 0;
            for (int k = 3; k >= 0; k--) *B(c->r[16] + 36 + (uint32_t)k) = 0x60;
            for (int k = 3; k >= 0; k--) *B(c->r[16] + 42 + (uint32_t)k) = 0;
            ARG(0) = 0xC0;
            for (int k = 3; k >= 0; k--) *B(c->r[16] + 48 + (uint32_t)k) = 0xC0;
        }
    } else if (ARG(0) == 1) {
        c->r[5] = (uint32_t)S16(c->r[16] + 14);
        c->r[6] = (uint32_t)S16(c->r[16] + 26);
        *H(c->r[16] + 14) = (uint16_t)(c->r[5] + 8);
        c->r[5] = c->r[6] + 2;
        c->r[6] = (uint32_t)S16(c->r[16] + 14);
        *H(c->r[16] + 26) = (uint16_t)c->r[5];
        c->r[5] = (int32_t)c->r[6] < 128;
        ARG(0) += 1;
        if (c->r[5] == 0) {
            c->r[5] = 0x80;
            *B(c->r[16] + 128) = (uint8_t)ARG(0);
            *H(c->r[16] + 14) = 0x80;
            *H(c->r[16] + 26) = 0x20;
            ARG(0) = 0x16; c->r[5] = 6;
            c->r[31] = 0x08843CC4u; f_08823338(c);
            ARG(0) = *H(c->r[17] + 8) + 1;
            *H(c->r[17] + 8) = (uint16_t)ARG(0);
        }
    } else if (ARG(0) == 2) {
        c->r[31] = 0x08843CE4u; f_088D5E44(c);
        int shut = c->r[2] == 0 && mode_in(*H(c->r[17] + 8), shut_a, 3);
        if (!shut) {
            c->r[31] = 0x08843D14u; f_088D5E44(c);
            shut = c->r[2] != 0 && mode_in(*H(c->r[17] + 8), shut_b, 3);
        }
        if (shut) {
            ARG(0) = (uint32_t)S16(c->r[16] + 14);
            c->r[5] = (uint32_t)S16(c->r[16] + 26);
            *H(c->r[16] + 14) = (uint16_t)(ARG(0) - 8);
            ARG(0) = c->r[5] - 2;
            c->r[5] = (uint32_t)S16(c->r[16] + 14);
            *H(c->r[16] + 26) = (uint16_t)ARG(0);
            if (c->r[5] == 0) {
                *B(c->r[16] + 93) = 0;
                *B(c->r[16] + 128) = 0;
                c->r[31] = 0x08843D68u; f_088D5E44(c);
                ARG(0) = *H(c->r[17] + 8);
                if (c->r[2] != 0 && ARG(0) == 0xB) {
                    ARG(0) = c->r[16]; c->r[31] = 0x08843D84u; f_088233BC(c);
                    *H(c->r[17] + 14) = 0;
                    *H(c->r[17] + 10) = 1;
                    ARG(0) = *H(c->r[17] + 8);
                }
                c->r[5] = 0xB;
                ARG(0) += 1;
                *H(c->r[17] + 8) = (uint16_t)ARG(0);
            }
        }
    }
    tail_s0_s1(c);
}

/* (tail, r5 the chosen item, a0 the menu's own item, s0 the menu): the item's page (+1, +2 / +3
 * clear): 5 -> 7 and 8 -> 8 (both after 0x08822B88, +10 of 0x0950FF40 set), 4 -> 2 (+22 clear, +27
 * from +48 of 0x08E75910), 1 -> 5 (+23 set), its own -> 3, 7 -> 6 (+3 1), 3 -> 9 (+22 clear), each with
 * sound 0x39; then 0x08848654 (0x08A134E8, 9) (s0, s1 and ra kept at +16). */
SFA_FUNC(08848A2C, menu_item_page_tail) {
    c->r[6] = 5;
    uint32_t back = 0;
    if (c->r[5] == c->r[6]) {
        c->r[6] = 8;
        c->r[31] = 0x08848A40u; f_08822B88(c);
        *B(0x0950FF40u + 10) = 1;
        *B(c->r[16] + 1) = 7; *B(c->r[16] + 2) = 0; *B(c->r[16] + 3) = 0;
        back = 0x08848A70u;
    } else if (c->r[5] == 8) {
        c->r[6] = 4;
        c->r[31] = 0x08848A8Cu; f_08822B88(c);
        *B(0x0950FF40u + 10) = 1;
        *B(c->r[16] + 1) = 8; *B(c->r[16] + 2) = 0; *B(c->r[16] + 3) = 0;
        back = 0x08848ABCu;
    } else if (c->r[5] == 4) {
        *B(c->r[16] + 1) = 2; *B(c->r[16] + 2) = 0; *B(c->r[16] + 3) = 0;
        *B(c->r[16] + 22) = 0;
        c->r[5] = (uint32_t)S8(0x08E75910u + 48);
        *B(c->r[16] + 27) = (uint8_t)c->r[5];
        back = 0x08848B04u;
    } else if (c->r[5] == 1) {
        *B(c->r[16] + 23) = 1;
        *B(c->r[16] + 1) = 5; *B(c->r[16] + 2) = 0; *B(c->r[16] + 3) = 0;
        back = 0x08848B40u;
    } else if (c->r[5] == ARG(0)) {
        *B(c->r[16] + 1) = 3; *B(c->r[16] + 2) = 0; *B(c->r[16] + 3) = 0;
        back = 0x08848B70u;
    } else if (c->r[5] == 7) {
        *B(c->r[16] + 1) = 6; *B(c->r[16] + 2) = 0; *B(c->r[16] + 3) = 1;
        back = 0x08848BA8u;
    } else if (c->r[5] == 3) {
        *B(c->r[16] + 1) = 9; *B(c->r[16] + 2) = 0; *B(c->r[16] + 3) = 0;
        *B(c->r[16] + 22) = 0;
        back = 0x08848BE0u;
    }
    if (back != 0) {
        ARG(0) = 6; c->r[5] = 0x39; c->r[6] = 0xC0;
        c->r[31] = back; f_0887C4CC(c);
    }
    ARG(0) = 0x08A134E8u; c->r[5] = 9;
    c->r[31] = 0x08848BF0u; f_08848654(c);
    tail_s0_s1(c);
}

/* The arrow sprite's places, 0x08A13378 (looks) and 0x08A1338A (positions). */
#define ARROW_LOOKS 0x08A13378u
#define ARROW_POS   0x08A1338Au

/* (arrow, +88 its menu): hidden (+1 0) unless the menu's page (+1) and line (+2, +12) give it a look
 * (+84) and place (+18 / +22): page 3 lines 0 / 1 (by the side's record, 0x08A133AE + 3 * +5) / 2, page
 * 4 by its +12 (-2 / -1 / 0 / 1); with +76 the page 3 / 4 return arrow; a set +12 then places it from
 * 0x08A1338A (8 lower for line 1). */
SFA_FUNC(08846D50, menu_arrow_place) {
    c->r[6] = *W(ARG(0) + 88);
    *B(ARG(0) + 1) = 0;
    c->r[9] = (uint32_t)S8(ARG(0) + 76);
    c->r[5] = 0;
    c->r[7] = (uint32_t)S8(c->r[6] + 1);
    c->r[8] = 3;
    if (c->r[9] == 0) {
        if (c->r[7] == c->r[8]) {
            *B(ARG(0) + 1) = 1;
            c->r[7] = (uint32_t)S8(c->r[6] + 2);
            if (!((int32_t)c->r[7] < 2)) {
                if (c->r[7] == c->r[8]) *H(ARG(0) + 84) = (uint16_t)S16(ARROW_LOOKS + 14);
                c->r[7] = 0x08A10000u;
            } else if ((int32_t)c->r[7] >= 0) {
                c->r[8] = c->r[7];
                c->r[7] = 0x08A10000u;
                if ((int32_t)c->r[8] > 0) {
                    c->r[8] = (uint32_t)S8(c->r[6] + 5);
                    c->r[8] = (uint32_t)S8(c->r[8] * 3 + 0x08A133AEu);
                    c->r[9] = 0x354;
                    { int64_t m = (int64_t)(int32_t)c->r[8] * (int32_t)c->r[9]; c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32); }
                    c->r[9] = c->lo;
                    c->r[8] = (uint32_t)S8(c->r[9] + 0x09517E38u);
                    c->r[7] = ARROW_LOOKS;
                    if (c->r[8] != 0) {
                        c->r[7] = (uint32_t)S16(ARROW_LOOKS + 4);
                        *H(ARG(0) + 84) = (uint16_t)c->r[7];
                    } else {
                        c->r[7] = (uint32_t)S16(ARROW_LOOKS + 2);
                        c->r[8] = 0x30;
                        *H(ARG(0) + 84) = (uint16_t)c->r[7];
                        *H(ARG(0) + 22) = 0x30;
                    }
                } else {
                    c->r[7] = (uint32_t)S16(ARROW_LOOKS);
                    *H(ARG(0) + 84) = (uint16_t)c->r[7];
                }
            } else {
                c->r[8] = c->r[7];
            }
        } else {
            c->r[8] = 4;
            int page4 = c->r[7] == c->r[8];
            c->r[7] = 1;
            if (page4) {
                *B(ARG(0) + 1) = 1;
                c->r[7] = (uint32_t)S8(c->r[6] + 12);
                c->r[8] = (int32_t)c->r[7] < -2;
                if ((int32_t)c->r[7] < 0) {
                    int far = c->r[8] != 0;
                    c->r[8] = (int32_t)c->r[7] < -1;
                    if (!far) {
                        c->r[7] = ARROW_LOOKS;
                        c->r[7] = (uint32_t)S16(ARROW_LOOKS + (c->r[8] != 0 ? 16 : 10));
                        *H(ARG(0) + 84) = (uint16_t)c->r[7];
                    }
                } else {
                    int zero = (int32_t)c->r[7] <= 0;
                    c->r[7] = (int32_t)c->r[7] < 2;
                    if (zero) {
                        c->r[7] = (uint32_t)S16(ARROW_LOOKS + 12);
                        c->r[8] = 0x08A10000u;
                        *H(ARG(0) + 84) = (uint16_t)c->r[7];
                        c->r[7] = ARROW_POS;
                        c->r[8] = (uint32_t)S16(ARROW_POS + 24);
                        *H(ARG(0) + 18) = (uint16_t)c->r[8];
                        c->r[7] = (uint32_t)S16(ARROW_POS + 26);
                        *H(ARG(0) + 22) = (uint16_t)c->r[7];
                    } else if (c->r[7] != 0) {
                        c->r[7] = (uint32_t)S16(ARROW_LOOKS + 8);
                        c->r[5] = 8;
                        *H(ARG(0) + 84) = (uint16_t)c->r[7];
                    }
                }
            }
        }
        c->r[6] = (uint32_t)S8(c->r[6] + 12);
        if (c->r[6] != 0) {
            c->r[7] = (uint32_t)S16(ARROW_POS);
            *H(ARG(0) + 18) = (uint16_t)c->r[7];
            c->r[6] = (uint32_t)S16(ARROW_POS + 2);
            c->r[5] = c->r[6] + c->r[5];
            *H(ARG(0) + 22) = (uint16_t)c->r[5];
        } else {
            c->r[6] = 0x08A10000u;
        }
        return;
    }
    c->r[5] = 4;
    if (c->r[7] == c->r[8]) {
        c->r[5] = (uint32_t)S8(c->r[6] + 2);
        int on = (int32_t)c->r[5] > 0;
        c->r[5] = 4;
        if (on) {
            *B(ARG(0) + 1) = 1;
            c->r[5] = (uint32_t)S16(ARROW_LOOKS + 6);
            *H(ARG(0) + 84) = (uint16_t)c->r[5];
            c->r[7] = (uint32_t)S16(ARROW_POS + 12);
            *H(ARG(0) + 18) = (uint16_t)c->r[7];
            c->r[5] = (uint32_t)S16(ARROW_POS + 14) + 0x50;
            *H(ARG(0) + 22) = (uint16_t)c->r[5];
            c->r[7] = (uint32_t)S8(c->r[6] + 1);
            c->r[5] = 4;
        }
    }
    if (c->r[7] != c->r[5]) return;
    c->r[5] = (uint32_t)S8(c->r[6] + 2);
    c->r[7] = 1;
    if (c->r[5] != c->r[7]) return;
    c->r[5] = (uint32_t)S8(c->r[6] + 12);
    c->r[6] = 0xFFFFFFFFu;
    int back = c->r[5] == c->r[6];
    c->r[5] = 1;
    if (!back) return;
    *B(ARG(0) + 1) = 1;
    c->r[5] = (uint32_t)S16(ARROW_LOOKS + 6);
    *H(ARG(0) + 84) = (uint16_t)c->r[5];
    c->r[6] = (uint32_t)S16(ARROW_POS + 12);
    *H(ARG(0) + 18) = (uint16_t)c->r[6];
    c->r[5] = (uint32_t)S16(ARROW_POS + 14) + 0x50;
    *H(ARG(0) + 22) = (uint16_t)c->r[5];
}

/* (tail, s1 the pad keys, s0 the menu): confirm (0x80 / 0x8000) by the menu's +21 mode: 0 page 5, 2
 * page 1 (+22 / +40 / +41 clear), others the item pages (0x08848A2C with 6); each with sound 0x39 and
 * 0x08848654 (0x08A134E8, 9) after (s0, s1 and ra back from +16). */
SFA_FUNC(088489A4, menu_confirm_tail) {
    if ((c->r[17] & 0x80) == 0 && (c->r[17] & 0x8000) == 0) {
        ARG(0) = 0x08A10000u;
    } else {
        c->r[5] = *B(c->r[16] + 21);
        ARG(0) = 6;
        if (c->r[5] == 0) {
            *B(c->r[16] + 1) = 5; *B(c->r[16] + 2) = 0; *B(c->r[16] + 3) = 0;
            ARG(0) = 6; c->r[5] = 0x39; c->r[6] = 0xC0;
            c->r[31] = 0x088489E4u; f_0887C4CC(c);
        } else if (c->r[5] == 2) {
            *B(c->r[16] + 1) = 1; *B(c->r[16] + 2) = 0; *B(c->r[16] + 3) = 0;
            *B(c->r[16] + 22) = 0; *B(c->r[16] + 40) = 0; *B(c->r[16] + 41) = 0;
            ARG(0) = 6; c->r[5] = 0x39; c->r[6] = 0xC0;
            c->r[31] = 0x08848A24u; f_0887C4CC(c);
        } else {
            f_08848A2C(c);
            return;
        }
    }
    ARG(0) = 0x08A134E8u; c->r[5] = 9;
    c->r[31] = 0x08848BF0u; f_08848654(c);
    tail_s0_s1(c);
}

/* The options menu's end: 0x08848654 (0x08A13690, 7) and the four values drawn (0x08A137CC /
 * 0x08A137D4 / 0x08A137F4 / 0x08A13804 by +20 of s0, +45 / +46 of s1 and +27 of s0); then s0..s2 and ra
 * back from +32 and the 0x30 frame gone. */
static void options_menu_draw(Cpu *c) {
    ARG(0) = 0x08A13690u; c->r[5] = 7;
    c->r[31] = 0x08849688u; f_08848654(c);
    ARG(0) = *W(((*B(c->r[16] + 20) & 1) << 2) + 0x08A137CCu);
    c->r[5] = 3; c->r[6] = 0xB0; c->r[7] = 0x40; c->r[8] = 3;
    c->r[31] = 0x088496B8u; f_0880A6CC(c);
    ARG(0) = *W(((uint32_t)S8(c->r[17] + 45) << 2) + 0x08A137D4u);
    c->r[5] = 3; c->r[6] = 0xB0; c->r[7] = 0x60; c->r[8] = 3;
    c->r[31] = 0x088496E4u; f_0880A6CC(c);
    ARG(0) = *W(((uint32_t)S8(c->r[17] + 46) << 2) + 0x08A137F4u);
    c->r[5] = 3; c->r[6] = 0xB0; c->r[7] = 0x70; c->r[8] = 3;
    c->r[31] = 0x08849710u; f_0880A6CC(c);
    ARG(0) = *W(((uint32_t)S8(c->r[16] + 27) << 2) + 0x08A13804u);
    c->r[5] = 3; c->r[6] = 0xB0; c->r[7] = 0x80; c->r[8] = 3;
    c->r[31] = 0x0884973Cu; f_0880A6CC(c);
    c->r[16] = *W(c->r[29] + 32);
    c->r[17] = *W(c->r[29] + 36);
    c->r[18] = *W(c->r[29] + 40);
    c->r[31] = *W(c->r[29] + 44);
    c->r[29] += 0x30;
}

/* (tail, s0 the options menu, s1 0x08E75910, s2 the line, a0 the step +1 / -1): line 3 the CPU level
 * (+27, wrapping 0..7, +48 / +118 of the mode, +22 of 0x092E1228 from 0x08A13824), line 0 the +20
 * flag, line 1 the +45 setting (wrapping by 8), each with sound 0x38; then 0x08848654 (0x08A13690, 7)
 * and the four values drawn (0x08A137CC / 0x08A137D4 / 0x08A137F4 / 0x08A13804 by +20, +45, +46, +27)
 * (s0..s2 and ra back from +32, 0x30 frame). */
SFA_FUNC(08849564, options_line_change_tail) {
    c->r[5] = 3;
    if (c->r[18] == c->r[5]) {
        c->r[5] = (uint32_t)S8(c->r[16] + 27);
        c->r[6] = 0xFFFFFFFFu;
        ARG(0) = c->r[5] + ARG(0);
        *B(c->r[16] + 27) = (uint8_t)ARG(0);
        ARG(0) = (uint32_t)S8(c->r[16] + 27);
        c->r[5] = 8;
        if (ARG(0) == c->r[6]) {
            *B(c->r[16] + 27) = 7;
            ARG(0) = (uint32_t)S8(c->r[16] + 27);
        }
        if (ARG(0) == c->r[5]) {
            *B(c->r[16] + 27) = 0;
            ARG(0) = (uint32_t)S8(c->r[16] + 27);
        }
        *B(c->r[17] + 118) = 0;
        if (ARG(0) != 0) {
            ARG(0) = (uint32_t)S8(c->r[16] + 27);
            *B(c->r[17] + 48) = (uint8_t)ARG(0);
        } else {
            *B(c->r[17] + 48) = 0;
        }
        ARG(0) = 6; c->r[5] = 0x38; c->r[6] = 0xC0;
        c->r[31] = 0x088495D4u; f_0887C4CC(c);
        ARG(0) = (uint32_t)S8(c->r[17] + 48);
        c->r[5] = 0x08A13824u;
        ARG(0) = *B(ARG(0) + c->r[5]);
        c->r[5] = 0x092E1228u;
        *B(c->r[5] + 22) = (uint8_t)ARG(0);
    } else if (c->r[18] == 0) {
        c->r[5] = *B(c->r[16] + 20) ^ 1;
        *B(c->r[16] + 20) = (uint8_t)c->r[5];
        ARG(0) = 6; c->r[5] = 0x38; c->r[6] = 0xC0;
        c->r[31] = 0x0884961Cu; f_0887C4CC(c);
    } else if (c->r[18] == 1) {
        c->r[5] = (uint32_t)S8(c->r[17] + 45);
        ARG(0) = c->r[5] + ARG(0);
        *B(c->r[17] + 45) = (uint8_t)ARG(0);
        ARG(0) = (uint32_t)S8(c->r[17] + 45) + 8;
        *B(c->r[17] + 45) = (uint8_t)ARG(0);
        ARG(0) = (uint32_t)S8(c->r[17] + 45);
        ARG(0) = (int32_t)ARG(0) >= 0 ? ARG(0) & 7 : 0 - ((0 - ARG(0)) & 7);
        *B(c->r[17] + 45) = (uint8_t)ARG(0);
        ARG(0) = 6; c->r[5] = 0x38; c->r[6] = 0xC0;
        c->r[31] = 0x08849678u; f_0887C4CC(c);
    } else {
        c->r[5] = 1;
    }
    options_menu_draw(c);
}

/* (menu, keys): the main menu's cursor (+21, wrapping 0..7 by up 8 / down 4, sound 0x38), cancel
 * (0x100: page 5, sound 0x2F) or the confirm tail (0x088489A4); then 0x08848654 (0x08A134E8, 9) (s0,
 * s1 and ra kept at +16). */
SFA_FUNC(088488DC, main_menu_keys) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = c->r[5] & 0xFFFF;
    c->r[5] = c->r[17] & 8;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = *B(c->r[16] + 21) - 1;
        c->r[5] = 0xFF;
        *B(c->r[16] + 21) = (uint8_t)ARG(0);
        if ((ARG(0) & 0xFF) == c->r[5]) *B(c->r[16] + 21) = 7;
        ARG(0) = 6; c->r[5] = 0x38; c->r[6] = 0xC0;
        c->r[31] = 0x08848930u; f_0887C4CC(c);
    } else if ((c->r[17] & 4) != 0) {
        ARG(0) = *B(c->r[16] + 21) + 1;
        c->r[5] = 8;
        *B(c->r[16] + 21) = (uint8_t)ARG(0);
        if ((ARG(0) & 0xFF) == c->r[5]) *B(c->r[16] + 21) = 0;
        ARG(0) = 6; c->r[5] = 0x38; c->r[6] = 0xC0;
        c->r[31] = 0x08848970u; f_0887C4CC(c);
    }
    if ((c->r[17] & 0x100) == 0) {
        f_088489A4(c);
        return;
    }
    *B(c->r[16] + 1) = 5; *B(c->r[16] + 2) = 0; *B(c->r[16] + 3) = 0;
    ARG(0) = 6; c->r[5] = 0x2F; c->r[6] = 0xC0;
    c->r[31] = 0x0884899Cu; f_0887C4CC(c);
    ARG(0) = 0x08A134E8u; c->r[5] = 9;
    c->r[31] = 0x08848BF0u; f_08848654(c);
    tail_s0_s1(c);
}

/* (tail, s2 the pad keys, s0 the options menu, s1 0x08E75910): confirm on line 5 leaves (page 0, sound
 * 0x39), on line 4 resets the options (+20 bit 1, +45 3, +116 / +46 1, the CPU level +48 / +27 from
 * +28, +22 of 0x092E1228 from 0x08A13824); left / right (2 / 1) step the line's value (line 2 the
 * +46 / +116 pair by 4, sound 0x38; others 0x08849564); then the menu's end. */
SFA_FUNC(08849440, options_menu_keys_tail) {
    if ((c->r[18] & 0x80) != 0 || (c->r[18] & 0x8000) != 0) {
        c->r[18] = *B(c->r[16] + 22);
        ARG(0) = 5;
        if (c->r[18] == ARG(0)) {
            *B(c->r[16] + 1) = 0; *B(c->r[16] + 2) = 0; *B(c->r[16] + 3) = 0;
            ARG(0) = 6; c->r[5] = 0x39; c->r[6] = 0xC0;
            c->r[31] = 0x08849480u; f_0887C4CC(c);
        } else if (c->r[18] == 4) {
            ARG(0) = *B(c->r[16] + 20) & 0xFFFFFFFEu;
            c->r[5] = 0xFFFFFFFEu;
            *B(c->r[16] + 20) = (uint8_t)ARG(0);
            *B(c->r[17] + 45) = 3;
            *B(c->r[17] + 116) = 1;
            *B(c->r[17] + 46) = 1;
            *B(c->r[17] + 48) = 0;
            *B(c->r[17] + 118) = 0;
            *B(c->r[16] + 27) = 0;
            ARG(0) = 6; c->r[5] = 0x39; c->r[6] = 0xC0;
            c->r[31] = 0x088494D4u; f_0887C4CC(c);
            ARG(0) = (uint32_t)S8(c->r[16] + 28);
            *B(c->r[17] + 48) = (uint8_t)ARG(0);
            *B(c->r[16] + 27) = (uint8_t)ARG(0);
            ARG(0) = (uint32_t)S8(c->r[17] + 48);
            c->r[5] = 0x08A13824u;
            ARG(0) = *B(ARG(0) + c->r[5]);
            c->r[5] = 0x092E1228u;
            *B(c->r[5] + 22) = (uint8_t)ARG(0);
        } else {
            ARG(0) = 4;
        }
    } else if ((c->r[18] & 3) != 0) {
        c->r[5] = c->r[18] & 2;
        c->r[18] = *B(c->r[16] + 22);
        ARG(0) = c->r[5] != 0 ? 0xFFFFFFFFu : 1;
        c->r[5] = 2;
        if (c->r[18] != c->r[5]) {
            f_08849564(c);
            return;
        }
        c->r[5] = ((uint32_t)S8(c->r[17] + 46) + ARG(0)) & 3;
        c->r[6] = (uint32_t)S8(c->r[17] + 116);
        ARG(0) = (c->r[6] + ARG(0)) & 3;
        *B(c->r[17] + 46) = (uint8_t)c->r[5];
        *B(c->r[17] + 116) = (uint8_t)ARG(0);
        ARG(0) = 6; c->r[5] = 0x38; c->r[6] = 0xC0;
        c->r[31] = 0x0884955Cu; f_0887C4CC(c);
    }
    options_menu_draw(c);
}

void f_088D3A64(Cpu *c); void f_088D3180(Cpu *c);

/* s1 the move, then on an even roll 0x088D2E04 (s0, anim). */
static void move_with_roll_anim(Cpu *c, uint32_t move, uint32_t ra_roll, uint32_t anim, uint32_t ra_anim) {
    c->r[17] = move;
    c->r[31] = ra_roll; f_08821368(c);
    ARG(0) = c->r[2] & 1;
    int odd = ARG(0) != 0;
    ARG(0) = c->r[16];
    if (!odd) {
        c->r[5] = anim;
        c->r[31] = ra_anim; f_088D2E04(c);
        ARG(0) = c->r[16];
    }
}

/* Whether the fighter s0 chooses by its +290 bit 1 (no +373 and +386 the side s1) rather than by its
 * +508 distance. */
static int by_flag_not_distance(Cpu *c) {
    return S8(c->r[16] + 373) == 0 && (uint32_t)S8(c->r[16] + 386) == c->r[17];
}

/* (tail, a0 the step, s0 the fighter, s1 the side): steps 0 / 1 the move (0x20 and +7 3 for +290 bit
 * 2, else 2 / 3 by the flag or +508 under 44, with an even roll's 0x1B), step 2 (+7 2) the move 4 / 5
 * (by the flag or +508 under 58) with an even roll's 0x1B / 9; by 0x088D3A64 (s0, s1 and ra back from
 * +16). */
SFA_FUNC(089CA2D4, pick_move_by_distance_a) {
    if ((int32_t)ARG(0) < 2) {
        ARG(0) = *H(c->r[16] + 290);
        if ((ARG(0) & 2) != 0) {
            c->r[5] = 0x20;
            ARG(0) = c->r[16]; c->r[31] = 0x089CA398u; f_088D3A64(c);
            *B(c->r[16] + 7) = 3;
        } else {
            int near = by_flag_not_distance(c) ? (ARG(0) & 1) != 0 : S16(c->r[16] + 508) < 44;
            c->r[5] = near ? 2 : 3;
            ARG(0) = c->r[16]; c->r[31] = 0x089CA3F4u; f_088D3A64(c);
            c->r[31] = 0x089CA3FCu; f_08821368(c);
            ARG(0) = c->r[2] & 1;
            int odd = ARG(0) != 0;
            ARG(0) = c->r[16];
            if (!odd) { c->r[5] = 0x1B; c->r[31] = 0x089CA410u; f_088D2E04(c); }
        }
    } else if ((int32_t)ARG(0) < 3) {
        ARG(0) = 2;
        *B(c->r[16] + 7) = 2;
        if (by_flag_not_distance(c)) {
            if ((*H(c->r[16] + 290) & 1) != 0) move_with_roll_anim(c, 4, 0x089CA448u, 0x1B, 0x089CA460u);
            else move_with_roll_anim(c, 5, 0x089CA470u, 9, 0x089CA488u);
        } else {
            if (S16(c->r[16] + 508) < 58) move_with_roll_anim(c, 4, 0x089CA4A8u, 0x1B, 0x089CA4C0u);
            else move_with_roll_anim(c, 5, 0x089CA4D0u, 9, 0x089CA4E8u);
        }
        ARG(0) = c->r[16]; c->r[5] = c->r[17];
        c->r[31] = 0x089CA4F4u; f_088D3A64(c);
    }
    tail_s0_s1(c);
}

/* (tail, a0 the step, s0 the fighter, s1 the side): steps 0 / 1 the move: for +290 bit 2 a jump
 * (+7 2, +96..+108 the speeds, 0x088D3180) and 0x1E, else 8 / 9 by the flag or +508 under 48 with an
 * even roll's 0x1B / 0xA; step 2 the move 0xA / 0xB (by the flag or +508 under 56) with an even roll's
 * 9; by 0x088D3A64 (s0, s1 and ra back from +16). */
SFA_FUNC(089CA568, pick_move_by_distance_b) {
    if ((int32_t)ARG(0) < 2) {
        ARG(0) = *H(c->r[16] + 290);
        if ((ARG(0) & 2) != 0) {
            *B(c->r[16] + 7) = 2;
            *W(c->r[16] + 96) = 0x36000;
            *W(c->r[16] + 100) = 0x40000;
            *W(c->r[16] + 104) = 0;
            *W(c->r[16] + 108) = 0xFFFFA000u;
            ARG(0) = c->r[16]; c->r[31] = 0x089CA63Cu; f_088D3180(c);
            c->r[17] = 0x1E;
            ARG(0) = c->r[16];
        } else if (by_flag_not_distance(c)) {
            if ((ARG(0) & 1) != 0) move_with_roll_anim(c, 8, 0x089CA668u, 0x1B, 0x089CA680u);
            else move_with_roll_anim(c, 9, 0x089CA690u, 0xA, 0x089CA6A8u);
        } else {
            if (S16(c->r[16] + 508) < 48) move_with_roll_anim(c, 8, 0x089CA6C8u, 0x1B, 0x089CA6E0u);
            else move_with_roll_anim(c, 9, 0x089CA6F0u, 0xA, 0x089CA708u);
        }
        ARG(0) = c->r[16]; c->r[5] = c->r[17];
        c->r[31] = 0x089CA714u; f_088D3A64(c);
    } else if ((int32_t)ARG(0) < 3) {
        int near = by_flag_not_distance(c) ? (*H(c->r[16] + 290) & 1) != 0 : S16(c->r[16] + 508) < 56;
        c->r[5] = near ? 0xA : 0xB;
        ARG(0) = c->r[16]; c->r[31] = 0x089CA76Cu; f_088D3A64(c);
        c->r[31] = 0x089CA774u; f_08821368(c);
        ARG(0) = c->r[2] & 1;
        int odd = ARG(0) != 0;
        ARG(0) = c->r[16];
        if (!odd) { c->r[5] = 9; c->r[31] = 0x089CA788u; f_088D2E04(c); }
    }
    tail_s0_s1(c);
}
