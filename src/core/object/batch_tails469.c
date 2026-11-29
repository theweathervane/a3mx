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

void f_0887A10C(Cpu *c); void f_08879C8C(Cpu *c); void f_089D8C40(Cpu *c); void f_08861848(Cpu *c);
void f_0886B144(Cpu *c); void f_0886DDCC(Cpu *c);

/* (effect): +4 one up, +1 = 1, +148 = 3, +86 = 0x1D, +164, +9, +14 and +11 cleared, +24 = 5, +12 = 1, +13 =
 * 7, placed 0xB0 left of and 9 below its owner (+88), +84 the byte for its +32 at 0x08ACCBB8 + 0x77 and
 * 0x0880AEA8 (2, the 0x20 bytes for +32 at 0x08ACC480, 0, its +78 + 4, 1) (0x30 frame). */
SFA_FUNC(088469F0, effect_palette_by_owner_32) {
    c->r[29] -= 0x30;
    c->r[5] = *B(ARG(0) + 4);
    c->r[6] = *W(ARG(0) + 88);
    c->r[5] += 1;
    c->r[7] = 1;
    *B(ARG(0) + 4) = (uint8_t)c->r[5];
    c->r[5] = 3;
    *B(ARG(0) + 1) = 1;
    c->r[7] = 0x1D;
    *W(ARG(0) + 148) = 3;
    *H(ARG(0) + 86) = 0x1D;
    c->r[5] = 5;
    *W(ARG(0) + 164) = 0;
    *H(ARG(0) + 24) = 5;
    *B(ARG(0) + 9) = 0;
    *B(ARG(0) + 14) = 0;
    c->r[5] = 1;
    *B(ARG(0) + 11) = 0;
    c->r[7] = 7;
    *B(ARG(0) + 12) = 1;
    *B(ARG(0) + 13) = 7;
    c->r[5] = (uint32_t)S16(c->r[6] + 18);
    c->r[7] = (uint32_t)S16(ARG(0) + 32);
    c->r[5] -= 0xB0;
    *H(ARG(0) + 18) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)S16(c->r[6] + 22) + 9;
    c->r[6] = 0x08AD0000u;
    *H(ARG(0) + 22) = (uint16_t)c->r[5];
    c->r[5] = 0x08ACCBB8u;
    c->r[5] = *B(c->r[7] + c->r[5]) + 0x77u;
    *H(ARG(0) + 84) = (uint16_t)c->r[5];
    c->r[6] = c->r[7] << 5;
    c->r[5] = 0x08ACC480u;
    c->r[7] = (uint32_t)S8(ARG(0) + 78);
    c->r[5] = c->r[6] + c->r[5];
    c->r[7] += 4;
    ARG(0) = 2;
    c->r[6] = 0;
    *W(c->r[29] + 32) = c->r[31];
    c->r[8] = 1; c->r[31] = 0x08846AA4u; f_0880AEA8(c);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

/* (effect): +14 = 2 for kind (+3) 0, then +4 one up, +1 = 1, +14, +9 and +11 cleared, +24 = 5, +12 = 1,
 * +13 = 3, +86 = 0x1D, +148 = 3, +84 the byte for its +32 at 0x08ACCB8E + 0x9D, and placed from its owner
 * (+88) 0xD8 right and 4 above (kind 0), else 0x30 right and 0x14 above (leaf). */
SFA_FUNC(08847B38, effect_by_kind_cb8e_at_owner) {
    c->r[5] = *B(ARG(0) + 3);
    c->r[6] = *W(ARG(0) + 88);
    if (c->r[5] == 0) {
        c->r[7] = 2;
        *B(ARG(0) + 14) = 2;
    } else {
        *B(ARG(0) + 14) = 0;
    }
    c->r[7] = *B(ARG(0) + 4) + 1u;
    c->r[8] = 1;
    *B(ARG(0) + 4) = (uint8_t)c->r[7];
    *B(ARG(0) + 1) = 1;
    c->r[7] = c->r[5];
    *B(ARG(0) + 14) = 0;
    c->r[5] = 5;
    *B(ARG(0) + 9) = 0;
    *H(ARG(0) + 24) = 5;
    c->r[5] = 1;
    *B(ARG(0) + 11) = 0;
    c->r[8] = 3;
    *B(ARG(0) + 12) = 1;
    c->r[5] = 0x1D;
    *B(ARG(0) + 13) = 3;
    *H(ARG(0) + 86) = 0x1D;
    c->r[8] = 3;
    c->r[5] = (uint32_t)S16(ARG(0) + 32);
    *W(ARG(0) + 148) = 3;
    c->r[8] = 0x08ACCB8Eu;
    c->r[5] = *B(c->r[5] + c->r[8]) + 0x9Du;
    *H(ARG(0) + 84) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)S16(c->r[6] + 18);
    if (c->r[7] != 0) {
        c->r[5] += 0x30;
        *H(ARG(0) + 18) = (uint16_t)c->r[5];
        c->r[5] = (uint32_t)S16(c->r[6] + 22) - 0x14;
        *H(ARG(0) + 22) = (uint16_t)c->r[5];
    } else {
        c->r[5] += 0xD8;
        *H(ARG(0) + 18) = (uint16_t)c->r[5];
        c->r[5] = (uint32_t)S16(c->r[6] + 22) - 4;
        *H(ARG(0) + 22) = (uint16_t)c->r[5];
    }
}

/* (fighter, arg): 0x0887A10C (fighter, arg) unless its opponent's (+92) +536 is set and its held one
 * (+228) has a byte other than 0 or 4 for its +2 and +346 at 0x08A22198 (16 per row), then 0x08879C8C
 * (fighter, arg) (0x20 frame). */
SFA_FUNC(08879508, by_held_2198_0_4_a10c_or_9c8c) {
    c->r[29] -= 0x20;
    c->r[6] = *W(ARG(0) + 92);
    c->r[7] = c->r[5];
    c->r[6] = *B(c->r[6] + 536);
    c->r[5] = ARG(0);
    *W(c->r[29] + 16) = c->r[31];
    ARG(0) = c->r[7];
    uint32_t ra;
    if (c->r[6] == 0) {
        ra = 0x088795C4u;
        c->r[6] = ARG(0);
    } else {
        c->r[6] = *W(c->r[5] + 228);
        if (c->r[6] == 0) {
            c->r[6] = ARG(0);
            ra = 0x088795A8u;
        } else {
            c->r[7] = *B(c->r[6] + 2);
            c->r[6] = (uint32_t)S8(c->r[6] + 346);
            c->r[7] <<= 4;
            c->r[6] = c->r[7] + c->r[6];
            c->r[7] = 0x08A22198u;
            c->r[6] = *B(c->r[6] + c->r[7]);
            int zero = c->r[6] == 0;
            c->r[7] = 4;
            if (zero) {
                c->r[6] = ARG(0);
                ra = 0x08879590u;
            } else {
                int other = c->r[6] != c->r[7];
                c->r[6] = ARG(0);
                if (other) {
                    ARG(0) = c->r[5];
                    c->r[5] = c->r[6]; c->r[31] = 0x088795DCu; f_08879C8C(c);
                    frame_out(c);
                    return;
                }
                ra = 0x08879574u;
            }
        }
    }
    ARG(0) = c->r[5];
    c->r[5] = c->r[6]; c->r[31] = ra; f_0887A10C(c);
    frame_out(c);
}

/* (fighter): 0x08861848; once bit 7 of its +75 is set +7 one up, +262 cleared, its opponent's (+92)
 * +698 = 1 and 0x0886B144 (fighter, 0x5E); with +77 set 0x0886E3CC (opponent, 9, 8) and (fighter, 9, 8),
 * +77 cleared, 0x0887DD30 (fighter, 0x61), the round's +28..+30 = 0xA, 2, 2 when +28 is clear and its +35
 * = +194 * 2 + 0x14; then 0x0886DDCC (s0 kept, 0x20 frame). */
SFA_FUNC(089AE118, after_1848_b144_5e_by_77_dd30_61) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); c->r[31] = 0x089AE12Cu; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = *W(c->r[16] + 92);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 262) = 0;
        ARG(0) = 1;
        *B(c->r[5] + 698) = 1;
        ARG(0) = c->r[16];
        c->r[5] = 0x5E; c->r[31] = 0x089AE160u; f_0886B144(c);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = *W(c->r[16] + 92);
        c->r[5] = 9;
        c->r[6] = 8; c->r[31] = 0x089AE17Cu; f_0886E3CC(c);
        ARG(0) = c->r[16];
        c->r[5] = 9;
        c->r[6] = 8; c->r[31] = 0x089AE18Cu; f_0886E3CC(c);
        *B(c->r[16] + 77) = 0;
        ARG(0) = c->r[16];
        c->r[5] = 0x61; c->r[31] = 0x089AE19Cu; f_0887DD30(c);
        ARG(0) = 0x092E1228u;
        c->r[5] = (uint32_t)S8(ARG(0) + 28);
        int set = c->r[5] != 0;
        c->r[5] = 0xA;
        if (!set) {
            c->r[6] = 2;
            *B(ARG(0) + 28) = 0xA;
            *B(ARG(0) + 29) = 2;
            *B(ARG(0) + 30) = 2;
        }
        c->r[5] = ((uint32_t)S8(c->r[16] + 194) << 1) + 0x14;
        *B(ARG(0) + 35) = (uint8_t)c->r[5];
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089AE1D8u; f_0886DDCC(c);
    frame_s0_out(c);
}

/* (obj): 0x08821AA8; with bit 1 of its +77 set the bit cleared and +74 = 4; with bit 2 set x (+18) moved
 * by its +76 its way (+11); then with +123 set +5 two up, +96 = 0xC0000, +100 = -0x8000 and 0x089D8C40
 * (obj, 0), else with bit 3 of +77 set +5 one up (s0 kept, 0x20 frame). */
SFA_FUNC(089D2230, by_77_bits_nudge_8c40) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); c->r[31] = 0x089D2244u; f_08821AA8(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    c->r[5] = ARG(0) & 2;
    int b1 = c->r[5] != 0;
    c->r[5] = ARG(0) & 4;
    if (b1) {
        ARG(0) &= 0xFD;
        *B(c->r[16] + 77) = (uint8_t)ARG(0);
        ARG(0) = 4;
        *B(c->r[16] + 74) = 4;
        ARG(0) = (uint32_t)S8(c->r[16] + 77);
        c->r[5] = ARG(0) & 4;
    }
    if (c->r[5] != 0) {
        c->r[7] = *B(c->r[16] + 11);
        c->r[6] = (uint32_t)S16(c->r[16] + 18);
        c->r[5] = (uint32_t)S8(c->r[16] + 76);
        c->r[5] = c->r[7] != 0 ? c->r[6] + c->r[5] : c->r[6] - c->r[5];
        *H(c->r[16] + 18) = (uint16_t)c->r[5];
    }
    c->r[5] = (uint32_t)S8(c->r[16] + 123);
    ARG(0) &= 8;
    if (c->r[5] != 0) {
        ARG(0) = *B(c->r[16] + 5);
        c->r[5] = 0xC0000;
        ARG(0) += 2;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
        ARG(0) = 0xFFFF8000u;
        *W(c->r[16] + 96) = 0xC0000;
        *W(c->r[16] + 100) = 0xFFFF8000u;
        ARG(0) = c->r[16];
        c->r[5] = 0; c->r[31] = 0x089D22E4u; f_089D8C40(c);
    } else if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 5) + 1u;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
    }
    frame_s0_out(c);
}

/* (obj, target): +4 one up once the target's count (+2) reaches its +119; else +82 counts down and below
 * zero +82 = its +73 less one and +83 steps (2 at a time, wrapping below 12): the target's +107 = 1, its
 * +144 and +148 its +112 and +116, and its +146 the pair for the step at 0x08B0431C as (first << 4) |
 * second (leaf). */
SFA_FUNC(089DA99C, cycle_83_target_431c) {
    c->r[6] = *B(ARG(0) + 119);
    c->r[7] = (uint32_t)S16(c->r[5] + 2);
    c->r[6] &= 0xFF;
    c->r[6] = (uint32_t)((int32_t)(c->r[6] << 16) >> 16);
    c->r[6] = (int32_t)c->r[7] < (int32_t)c->r[6];
    int before = c->r[6] != 0;
    c->r[6] = ARG(0) + 0x52;
    if (!before) {
        c->r[5] = *B(ARG(0) + 4) + 1u;
        *B(ARG(0) + 4) = (uint8_t)c->r[5];
        return;
    }
    c->r[7] = (uint32_t)S8(c->r[6]) - 1;
    c->r[8] = c->r[7] << 24;
    *B(c->r[6]) = (uint8_t)c->r[7];
    c->r[7] = (uint32_t)((int32_t)c->r[8] >> 24);
    if ((int32_t)c->r[7] >= 0) return;
    ARG(0) = (uint32_t)S8(ARG(0) + 73);
    c->r[7] = (uint32_t)S8(c->r[6] + 1);
    ARG(0) -= 1;
    c->r[7] += 2;
    *B(c->r[6]) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)(c->r[7] << 16) >> 16);
    c->r[7] = (int32_t)ARG(0) < 12;
    if (c->r[7] == 0) ARG(0) = 0;
    *B(c->r[6] + 1) = (uint8_t)ARG(0);
    c->r[6] = 1;
    c->r[7] = (uint32_t)S16(c->r[5] + 112);
    *B(c->r[5] + 107) = 1;
    c->r[6] = (uint32_t)S16(c->r[5] + 116);
    *H(c->r[5] + 144) = (uint16_t)c->r[7];
    *H(c->r[5] + 148) = (uint16_t)c->r[6];
    c->r[6] = 0x08B0431Cu;
    ARG(0) = ARG(0) + ARG(0) + c->r[6];
    c->r[6] = (uint32_t)S16(ARG(0));
    ARG(0) = (uint32_t)S16(ARG(0) + 2);
    c->r[6] <<= 4;
    ARG(0) = c->r[6] | ARG(0);
    *H(c->r[5] + 146) = (uint16_t)ARG(0);
}

void f_088DD114(Cpu *c); void f_0890CC44(Cpu *c); void f_0890CC04(Cpu *c); void f_088219B0(Cpu *c);

/* (obj): step 2 (+4) while bit 8 of either side's settings word (0x08E75BAC, 0x08E75BD8) is set; else by
 * the menu half at the word slot + 8 (0 or 1), +84 the byte for it in the table (for kind +3 = 1 at
 * entry 1 or 3, else at 2 or 4 with x (+18) 0x138) (leaf). Two copies. */
static void menu_pick_by_slot_at(Cpu *c, uint32_t slot, uint32_t table) {
    c->r[6] = *W(0x08E75BACu);
    c->r[5] = *W(0x08E75BD8u);
    c->r[5] = c->r[6] | c->r[5];
    c->r[5] &= 0x100;
    int busy = c->r[5] != 0;
    c->r[5] = 0x08B00000u;
    if (busy) { c->r[5] = 2; *B(ARG(0) + 4) = 2; return; }
    c->r[5] = (uint32_t)S16(slot + 8);
    int32_t n = (int32_t)c->r[5];
    uint32_t base;
    if (n > 0) {
        c->r[5] = n < 2;
        if (c->r[5] == 0) return;
        base = 3;
    } else {
        if (n < 0) return;
        base = 1;
    }
    c->r[6] = *B(ARG(0) + 3);
    c->r[7] = 1;
    c->r[5] = table;
    if (c->r[6] == c->r[7]) {
        c->r[5] = *B(c->r[5] + base) & 0xFF;
        *H(ARG(0) + 84) = (uint16_t)c->r[5];
    } else {
        c->r[5] = *B(c->r[5] + base + 1);
        c->r[6] = 0x138;
        c->r[5] &= 0xFF;
        *H(ARG(0) + 84) = (uint16_t)c->r[5];
        *H(ARG(0) + 18) = 0x138;
    }
}
SFA_FUNC(088C04FC, menu_pick_by_slot_2e2c) { menu_pick_by_slot_at(c, 0x08B02E2Cu, 0x08A3B47Eu); }
SFA_FUNC(088C1910, menu_pick_by_slot_2e3c) { menu_pick_by_slot_at(c, 0x08B02E3Cu, 0x08A3B862u); }

/* (menu, settings): the nine bytes at 0x09523C00 copied out (the menu's +45; the settings' +73 and +45,
 * +47, +77 and +76, +46 and +116, +48, +118, +119, +156), then with the menu's +42 at 2 or 3 and
 * 0x088DD114 answering 2 or more +265 = 1 and +266 = 0x18, else both cleared (s0 kept, 0x10 frame). */
SFA_FUNC(088D64A4, settings_from_3c00_by_42) {
    c->r[29] -= 0x10;
    *W(c->r[29]) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 0x09523C00u;
    *B(c->r[16] + 45) = *B(ARG(0));
    c->r[6] = (uint32_t)S8(ARG(0) + 1);
    *B(c->r[5] + 73) = (uint8_t)c->r[6];
    *B(c->r[5] + 45) = (uint8_t)c->r[6];
    *B(c->r[5] + 47) = *B(ARG(0) + 2);
    c->r[6] = (uint32_t)S8(ARG(0) + 3);
    *B(c->r[5] + 77) = (uint8_t)c->r[6];
    *B(c->r[5] + 76) = (uint8_t)c->r[6];
    c->r[6] = (uint32_t)S8(ARG(0) + 4);
    *B(c->r[5] + 46) = (uint8_t)c->r[6];
    *B(c->r[5] + 116) = (uint8_t)c->r[6];
    *B(c->r[5] + 48) = *B(ARG(0) + 5);
    *B(c->r[5] + 118) = *B(ARG(0) + 6);
    c->r[6] = (uint32_t)S8(ARG(0) + 7);
    *B(c->r[5] + 119) = (uint8_t)c->r[6];
    ARG(0) = (uint32_t)S8(ARG(0) + 8);
    *B(c->r[5] + 156) = (uint8_t)ARG(0);
    ARG(0) = *B(c->r[16] + 42);
    c->r[6] = 3;
    *W(c->r[29] + 4) = c->r[31];
    int ask = ARG(0) == c->r[6];
    c->r[5] = 2;
    if (!ask) ask = ARG(0) == c->r[5];
    int on = 0;
    if (ask) {
        c->r[31] = 0x088D6530u; f_088DD114(c);
        ARG(0) = (int32_t)c->r[2] < 2;
        on = ARG(0) == 0;
        ARG(0) = 1;
    }
    if (on) {
        c->r[5] = 0x18;
        *B(c->r[16] + 265) = 1;
        *B(c->r[16] + 266) = 0x18;
    } else {
        *B(c->r[16] + 265) = 0;
        *B(c->r[16] + 266) = 0;
    }
    c->r[16] = *W(c->r[29]);
    c->r[31] = *W(c->r[29] + 4);
    c->r[29] += 0x10;
}

/* (the tail of an object step; a0 its owner, s0 the obj): x (+16) by +96, y (+20) by +100, +96 by +104
 * and +100 by +108, and falling below its floor (+132) it lands on it (+20 cleared): the first time
 * (+134 clear) it bounces at half speed and +134 = 1, the next +4 one up and the owner's +656 cleared;
 * then +82 one down, 0x088219B0 and on even counts 0x08821424; then the caller's s0 and ra back and its
 * 0x20 frame gone. Two copies. */
static void step_tail_bounce_once_1424_at(Cpu *c, const uint32_t *b) {
    c->r[5] = *W(c->r[16] + 16);
    c->r[6] = *W(c->r[16] + 96);
    c->r[7] = *W(c->r[16] + 20);
    c->r[5] += c->r[6];
    c->r[8] = *W(c->r[16] + 100);
    *W(c->r[16] + 16) = c->r[5];
    c->r[5] = *W(c->r[16] + 104);
    c->r[7] += c->r[8];
    c->r[9] = *W(c->r[16] + 108);
    *W(c->r[16] + 20) = c->r[7];
    c->r[5] = c->r[6] + c->r[5];
    *W(c->r[16] + 96) = c->r[5];
    c->r[6] = c->r[8] + c->r[9];
    *W(c->r[16] + 100) = c->r[6];
    if ((int32_t)c->r[6] < 0) {
        c->r[5] = (uint32_t)S16(c->r[16] + 132);
        c->r[7] = (uint32_t)S16(c->r[16] + 22);
        c->r[7] = (int32_t)c->r[5] < (int32_t)c->r[7];
        if (c->r[7] == 0) {
            *H(c->r[16] + 22) = (uint16_t)c->r[5];
            c->r[5] = (uint32_t)S8(c->r[16] + 134);
            *H(c->r[16] + 20) = 0;
            if (c->r[5] != 0) {
                c->r[5] = *B(c->r[16] + 4) + 1u;
                *B(c->r[16] + 4) = (uint8_t)c->r[5];
                *B(ARG(0) + 656) = 0;
            } else {
                ARG(0) = (uint32_t)((int32_t)(0 - c->r[6]) >> 1);
                c->r[5] += 1;
                *W(c->r[16] + 100) = ARG(0);
                *B(c->r[16] + 134) = (uint8_t)c->r[5];
            }
        }
    }
    c->r[5] = (uint32_t)S16(c->r[16] + 82);
    ARG(0) = c->r[16];
    c->r[5] -= 1;
    *H(c->r[16] + 82) = (uint16_t)c->r[5]; c->r[31] = b[0]; f_088219B0(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 82) & 1;
    if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = b[1]; f_08821424(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}
SFA_FUNC(08905540, step_tail_bounce_once_1424) {
    static const uint32_t b[2] = { 0x089055DCu, 0x089055F4u };
    step_tail_bounce_once_1424_at(c, b);
}
SFA_FUNC(08952AD4, step_tail_bounce_once_1424_b) {
    static const uint32_t b[2] = { 0x08952B70u, 0x08952B88u };
    step_tail_bounce_once_1424_at(c, b);
}

/* (fighter): 0x0890CC44; above its floor (+132) 0x0890CC04; down on it +7 one up, 0x0887DD30 (fighter,
 * 0x46), 0x0886E3CC (fighter, the byte for +194 at 0x08A58184, 4) and (its opponent (+92), the byte after
 * it, 4), +73 cleared, on the floor, the round's byte at 0x092E124B and its +822 = 0xA and 0x088616EC
 * (fighter, 8) (s0, s1 kept, 0x20 frame). */
SFA_FUNC(0890AE94, cc44_land_dd30_46_e3cc_pair) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0); c->r[31] = 0x0890AEACu; f_0890CC44(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (ARG(0) != 0) { ARG(0) = c->r[16]; c->r[31] = 0x0890AEC8u; f_0890CC04(c); tail_s0_s1(c); return; }
    c->r[5] = *B(c->r[16] + 7);
    ARG(0) = c->r[16];
    c->r[5] += 1;
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    c->r[5] = 0x46; c->r[31] = 0x0890AEE4u; f_0887DD30(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[5] = 0x08A60000u;
    c->r[17] = 0x08A58184u;
    ARG(0) += c->r[17];
    c->r[5] = *B(ARG(0));
    ARG(0) = c->r[16];
    c->r[6] = 4; c->r[31] = 0x0890AF04u; f_0886E3CC(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[5] = *W(c->r[16] + 92);
    ARG(0) += c->r[17];
    c->r[6] = *B(ARG(0) + 1);
    ARG(0) = c->r[5];
    c->r[5] = c->r[6];
    c->r[6] = 4; c->r[31] = 0x0890AF24u; f_0886E3CC(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    *B(c->r[16] + 73) = 0;
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    c->r[5] = 0x092E1228u;
    ARG(0) = 0xA;
    c->r[6] = c->r[16] + 0x334;
    *B(c->r[5] + 35) = 0xA;
    *B(c->r[6] + 2) = 0xA;
    ARG(0) = c->r[16];
    c->r[5] = 8; c->r[31] = 0x0890AF54u; f_088616EC(c);
    tail_s0_s1(c);
}

/* (obj): +4 one up, +9 = 1, it takes its owner's (+88) +11, +14, +38, +12, +13, +24 and floor (+132, also
 * as its y +22), x (+18) 0x5E past 0x08821330's answer's for the owner (0x122 with the owner's +337 set),
 * +82 = 0x52 and 0x0882196C (obj, the script at 0x08A586AC) (s0, s1 kept, 0x20 frame). */
SFA_FUNC(08913D68, copy_owner_place_by_1330_86ac) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 4);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(c->r[16] + 88);
    ARG(0) += 1;
    c->r[5] = 1;
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    *B(c->r[16] + 9) = 1;
    *B(c->r[16] + 11) = *B(c->r[17] + 11);
    *B(c->r[16] + 14) = *B(c->r[17] + 14);
    *H(c->r[16] + 38) = *H(c->r[17] + 38);
    *B(c->r[16] + 12) = *B(c->r[17] + 12);
    *B(c->r[16] + 13) = *B(c->r[17] + 13);
    *H(c->r[16] + 24) = *H(c->r[17] + 24);
    c->r[5] = (uint32_t)S16(c->r[17] + 132);
    *H(c->r[16] + 132) = (uint16_t)c->r[5];
    ARG(0) = c->r[17];
    c->r[5] = (uint32_t)S16(c->r[16] + 132);
    *W(c->r[29] + 24) = c->r[31];
    *H(c->r[16] + 22) = (uint16_t)c->r[5]; c->r[31] = 0x08913DDCu; f_08821330(c);
    c->r[6] = (uint32_t)S8(c->r[17] + 337);
    c->r[5] = c->r[2];
    ARG(0) = c->r[6] != 0 ? 0x122u : 0x5Eu;
    c->r[5] = (uint32_t)S16(c->r[5] + 18);
    c->r[6] = 0x52;
    ARG(0) = c->r[5] + ARG(0);
    *H(c->r[16] + 18) = (uint16_t)ARG(0);
    ARG(0) = 0x08A60000u;
    *H(c->r[16] + 82) = 0x52;
    ARG(0) = 0x08A58688u;
    c->r[5] = *W(ARG(0) + 36);
    ARG(0) = c->r[16]; c->r[31] = 0x08913E18u; f_0882196C(c);
    tail_s0_s1(c);
}

void f_0886AC80(Cpu *c); void f_0891B994(Cpu *c); void f_0891DD70(Cpu *c);

/* (fighter): with bit 7 of its +75 set +82 counts down, 0x088616EC (fighter, 0x20) until zero and then
 * +7 one up and (fighter, 0x22); else when its +77 is set +77 cleared, the round's byte at 0x092E124B =
 * 0x18, 0x0886B68C (fighter, +194 + 0x57) and 0x0886E3CC (fighter, 9, 8) and (its opponent (+92), 9, 8),
 * then 0x08861848 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(08917040, by_75_count_82_or_77_hits) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(ARG(0) + 92);
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    c->r[5] &= 0x80;
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
        c->r[5] = ARG(0) << 16;
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
        ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
        int left = ARG(0) != 0;
        ARG(0) = c->r[16];
        if (left) {
            c->r[5] = 0x20; c->r[31] = 0x089170A8u; f_088616EC(c);
        } else {
            c->r[5] = *B(c->r[16] + 7);
            c->r[5] += 1;
            *B(c->r[16] + 7) = (uint8_t)c->r[5];
            c->r[5] = 0x22; c->r[31] = 0x08917098u; f_088616EC(c);
        }
        tail_s0_s1(c);
        return;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    c->r[5] = 0x092E0000u;
    if (ARG(0) != 0) {
        *B(c->r[16] + 77) = 0;
        ARG(0) = 0x18;
        c->r[5] = 0x092E1228u;
        *B(c->r[5] + 35) = 0x18;
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        ARG(0) = c->r[16];
        c->r[5] += 0x57; c->r[31] = 0x089170DCu; f_0886B68C(c);
        ARG(0) = c->r[16];
        c->r[5] = 9;
        c->r[6] = 8; c->r[31] = 0x089170ECu; f_0886E3CC(c);
        ARG(0) = c->r[17];
        c->r[5] = 9;
        c->r[6] = 8; c->r[31] = 0x089170FCu; f_0886E3CC(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08917104u; f_08861848(c);
    tail_s0_s1(c);
}

/* (fighter): 0x0891B994 and 0x0891DD70; once falling (+100 negative) +7 = 7, +104 and +96 cleared and
 * 0x088616EC (fighter, 0xB); while rising, with its opponent (+92) in the air (+73) and its +702 clear,
 * when 0x0886AC80 (fighter, 0x3B) answers +7 one up, +828 = -1, +82 = 4, +96 0x80000 its way and
 * 0x088616EC (fighter, 9); otherwise 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(0891A4A8, b994_dd70_fall_or_catch_ac80) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); c->r[31] = 0x0891A4BCu; f_0891B994(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0891A4C4u; f_0891DD70(c);
    ARG(0) = *W(c->r[16] + 100);
    c->r[5] = *W(c->r[16] + 92);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = 7;
        *B(c->r[16] + 7) = 7;
        *W(c->r[16] + 104) = 0;
        *W(c->r[16] + 96) = 0;
        ARG(0) = c->r[16];
        c->r[5] = 0xB; c->r[31] = 0x0891A4ECu; f_088616EC(c);
        frame_s0_out(c);
        return;
    }
    int got = 0;
    if (ARG(0) != 0) {
        ARG(0) = (uint32_t)S8(c->r[5] + 702);
        if (ARG(0) == 0) {
            ARG(0) = (uint32_t)S8(c->r[5] + 73);
            int air = ARG(0) != 0;
            ARG(0) = c->r[16];
            if (air) {
                c->r[5] = 0x3B; c->r[31] = 0x0891A51Cu; f_0886AC80(c);
                got = c->r[2] != 0;
            }
        }
    }
    if (!got) { ARG(0) = c->r[16]; c->r[31] = 0x0891A52Cu; f_08861848(c); frame_s0_out(c); return; }
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = 0xFF;
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = c->r[16] + 0x334;
    *B(ARG(0) + 8) = 0xFF;
    ARG(0) = 4;
    c->r[5] = *W(c->r[16] + 96);
    *H(c->r[16] + 82) = 4;
    ARG(0) = (int32_t)c->r[5] >= 0 ? 0x80000u : 0xFFF80000u;
    *W(c->r[16] + 96) = ARG(0);
    ARG(0) = c->r[16];
    c->r[5] = 9; c->r[31] = 0x0891A578u; f_088616EC(c);
    frame_s0_out(c);
}

/* (fighter): 0x08861848 until bit 7 of its +75 is set; then when 0x0886A6D4 (fighter, 0x4B) answers, +7
 * = 3, it faces right (+11) when (with +373 set) it is past 0xC0 right of 0x08821330's answer (as
 * unsigned halves), or (with +373 clear and bits 0..1 of +362 set) bit 1 is set, and 0x088616EC
 * (fighter, 0); else +7 one up and 0x088616EC (fighter, 0x34) (s0 kept, 0x20 frame). */
SFA_FUNC(08923448, by_75_a6d4_4b_face_16ec_0) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] >= 0) { ARG(0) = c->r[16]; c->r[31] = 0x08923518u; f_08861848(c); frame_s0_out(c); return; }
    ARG(0) = c->r[16];
    c->r[5] = 0x4B; c->r[31] = 0x0892346Cu; f_0886A6D4(c);
    int got = c->r[2] != 0;
    ARG(0) = 3;
    if (!got) {
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 0x34; c->r[31] = 0x08923508u; f_088616EC(c);
        frame_s0_out(c);
        return;
    }
    c->r[5] = (uint32_t)S8(c->r[16] + 373);
    *B(c->r[16] + 7) = 3;
    if (c->r[5] != 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x08923488u; f_08821330(c);
        ARG(0) = (uint32_t)S16(c->r[2] + 18);
        c->r[5] = (uint32_t)S16(c->r[16] + 18);
        ARG(0) = (ARG(0) + 0xC0) & 0xFFFF;
        c->r[5] &= 0xFFFF;
        ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
        int past = ARG(0) != 0;
        ARG(0) = 1;
        *B(c->r[16] + 11) = past ? 1 : 0;
    } else {
        ARG(0) = *H(c->r[16] + 362);
        c->r[5] = ARG(0) & 3;
        ARG(0) &= 2;
        if (c->r[5] != 0) {
            int clear = ARG(0) == 0;
            ARG(0) = 1;
            *B(c->r[16] + 11) = clear ? 0 : 1;
        }
    }
    ARG(0) = c->r[16];
    c->r[5] = 0; c->r[31] = 0x089234E8u; f_088616EC(c);
    frame_s0_out(c);
}

/* (fighter): 0x08861848 until bit 7 of its +75 is set; then when 0x0886A6D4 (fighter, 5) answers, +7
 * one up, it faces left (+11 cleared), turning right when (with +373 set) it is short of 0xC0 right of
 * 0x08821330's answer, or (with +373 clear and bits 0..1 of +364 set) bit 1 is clear, and 0x088616EC
 * (fighter, 6); else +7 = 5 and 0x088616EC (fighter, 1) (s0 kept, 0x20 frame). */
SFA_FUNC(089327AC, by_75_a6d4_5_face_364_16ec_6) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] >= 0) { ARG(0) = c->r[16]; c->r[31] = 0x089327CCu; f_08861848(c); frame_s0_out(c); return; }
    ARG(0) = c->r[16];
    c->r[5] = 5; c->r[31] = 0x089327E0u; f_0886A6D4(c);
    int got = c->r[2] != 0;
    ARG(0) = 5;
    if (!got) {
        *B(c->r[16] + 7) = 5;
        ARG(0) = c->r[16];
        c->r[5] = 1; c->r[31] = 0x08932878u; f_088616EC(c);
        frame_s0_out(c);
        return;
    }
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = (uint32_t)S8(c->r[16] + 373);
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 11) = 0;
    if (c->r[5] != 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x08932808u; f_08821330(c);
        ARG(0) = (uint32_t)S16(c->r[2] + 18);
        c->r[5] = (uint32_t)S16(c->r[16] + 18);
        ARG(0) += 0xC0;
        ARG(0) = (int32_t)c->r[5] < (int32_t)ARG(0);
        int turn = ARG(0) != 0;
        ARG(0) = c->r[16];
        if (turn) {
            ARG(0) = *B(c->r[16] + 11) ^ 1;
            *B(c->r[16] + 11) = (uint8_t)ARG(0);
            ARG(0) = c->r[16];
        }
    } else {
        ARG(0) = *H(c->r[16] + 364);
        c->r[5] = ARG(0) & 3;
        ARG(0) &= 2;
        if (c->r[5] != 0) {
            int set = ARG(0) != 0;
            ARG(0) = c->r[16];
            if (!set) {
                ARG(0) = *B(c->r[16] + 11) ^ 1;
                *B(c->r[16] + 11) = (uint8_t)ARG(0);
            }
        }
        ARG(0) = c->r[16];
    }
    c->r[5] = 6; c->r[31] = 0x08932860u; f_088616EC(c);
    frame_s0_out(c);
}

/* (fighter): 0x08861848; once bit 7 of its +75 is set +7 one up, +77 and +237 cleared, 0x0886E294, +573
 * the half's low byte at 0x08A7081C for its answer (for +194 with +81 clear) and 0x088616EC (fighter,
 * 0x3F); else unless its +77 is 2, +77 = 2, +237 = 1 with +81 set (else -1) and 0x0887FD2C (fighter,
 * -0x57, 0x31) (s0 kept, 0x20 frame). */
SFA_FUNC(08936970, after_1848_e294_573_or_fd2c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); c->r[31] = 0x08936984u; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 77) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 237) = 0;
        ARG(0) = c->r[16]; c->r[31] = 0x089369ACu; f_0886E294(c);
        ARG(0) = c->r[2] << 16;
        c->r[5] = (uint32_t)S8(c->r[16] + 81);
        ARG(0) = (uint32_t)((int32_t)ARG(0) >> 16);
        if (c->r[5] == 0) ARG(0) = (uint32_t)S8(c->r[16] + 194);
        c->r[5] = 0x08A7081Cu;
        ARG(0) = ARG(0) + ARG(0) + c->r[5];
        c->r[5] = *H(ARG(0));
        ARG(0) = c->r[16];
        *B(c->r[16] + 573) = (uint8_t)c->r[5];
        c->r[5] = 0x3F; c->r[31] = 0x089369ECu; f_088616EC(c);
        frame_s0_out(c);
        return;
    }
    c->r[5] = (uint32_t)S8(c->r[16] + 77);
    ARG(0) = 2;
    if (c->r[5] == ARG(0)) { frame_s0_out(c); return; }
    c->r[5] = (uint32_t)S8(c->r[16] + 81);
    *B(c->r[16] + 77) = 2;
    ARG(0) = c->r[5] != 0 ? 1u : 0xFFFFFFFFu;
    *B(c->r[16] + 237) = (uint8_t)ARG(0);
    ARG(0) = c->r[16];
    c->r[5] = 0xFFFFFFA9u;
    c->r[6] = 0x31; c->r[31] = 0x08936A30u; f_0887FD2C(c);
    frame_s0_out(c);
}

/* (): 0 when any of the four fighters (0x092E3EA0 + 0x498 * k) is at step 1, 7 (+4, +5), else 1 (leaf). */
SFA_FUNC(08948058, none_at_step_1_7) {
    static const uint32_t f[3] = { 0x092E3EA0u, 0x092E4338u, 0x092E47D0u };
    ARG(0) = 1;
    for (int k = 0; k < 3; k++) {
        c->r[5] = f[k];
        c->r[6] = *B(c->r[5] + 4);
        if (c->r[6] == ARG(0)) {
            c->r[5] = *B(c->r[5] + 5);
            c->r[6] = 7;
            if (c->r[5] == c->r[6]) { c->r[2] = 0; return; }
        }
        c->r[5] = k < 2 ? 0x092E0000u : ARG(0);
    }
    ARG(0) = 0x092E4C68u;
    c->r[6] = *B(ARG(0) + 4);
    c->r[2] = 0;
    if (c->r[6] != c->r[5]) { c->r[2] = 1; return; }
    ARG(0) = *B(ARG(0) + 5);
    c->r[5] = 7;
    if (ARG(0) == c->r[5]) return;
    c->r[2] = 1;
}

void f_0886D678(Cpu *c); void f_08978890(Cpu *c); void f_089885CC(Cpu *c); void f_08863114(Cpu *c);
void f_0886CA2C(Cpu *c); void f_08861674(Cpu *c);

/* (fighter): at step 0 (+7) +7 = 1, it faces its +697 (+11), +235 = 1, 0x08863114, 0x0886CA2C (fighter,
 * +194) and 0x08861674 (fighter, +194 * 2 + 6, one more when (with +373 set or +386 not above zero) the
 * half for +194 at 0x08A83044 is below its +508, or (+373 clear, +386 above zero) bit 0 of +290 is
 * clear); at step 1 0x0886D678 (s0 kept, 0x20 frame). */
SFA_FUNC(08952E4C, first_ca2c_1674_6_by_508_290) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = 1;
    if (c->r[5] != 0) {
        if (c->r[5] == ARG(0)) { ARG(0) = c->r[16]; c->r[31] = 0x08952F10u; f_0886D678(c); }
        frame_s0_out(c);
        return;
    }
    c->r[5] += 1;
    c->r[6] = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    *B(c->r[16] + 11) = (uint8_t)c->r[6];
    *B(c->r[16] + 235) = 1;
    ARG(0) = c->r[16]; c->r[31] = 0x08952E84u; f_08863114(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; c->r[31] = 0x08952E90u; f_0886CA2C(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[6] = (uint32_t)S8(c->r[16] + 373);
    c->r[5] = (ARG(0) << 1) + 6;
    int by290 = 0;
    if (c->r[6] == 0) {
        c->r[6] = (uint32_t)S8(c->r[16] + 386);
        by290 = (int32_t)c->r[6] > 0;
    }
    int more;
    if (by290) {
        ARG(0) = *H(c->r[16] + 290) & 1;
        more = ARG(0) == 0;
    } else {
        c->r[6] = 0x08A83044u;
        ARG(0) = *H(ARG(0) + ARG(0) + c->r[6]);
        c->r[6] = (uint32_t)S16(c->r[16] + 508);
        ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[6];
        more = ARG(0) != 0;
    }
    if (more) c->r[5] += 1;
    c->r[5] &= 0xFFFF;
    ARG(0) = c->r[16]; c->r[31] = 0x08952EF8u; f_08861674(c);
    frame_s0_out(c);
}

/* (fighter): x (+16) by +96; with its +77 clear 0x08978890; else +7 one up, +77 cleared, in the air (+73
 * = 1), +108 = -0x8000, +74 the byte for +194 at 0x08A902B2, +96 and +100 the pair for +194 at
 * 0x08A902B8 (+96 turned round facing right), 0x08861848 and 0x0886DDCC (s0 kept, 0x20 frame). */
SFA_FUNC(08977A0C, slide_by_77_leap_02b8) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 16);
    c->r[6] = *W(ARG(0) + 96);
    c->r[7] = (uint32_t)S8(ARG(0) + 77);
    c->r[5] += c->r[6];
    *W(ARG(0) + 16) = c->r[5];
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[7] == 0) { ARG(0) = c->r[16]; c->r[31] = 0x08977A3Cu; f_08978890(c); frame_s0_out(c); return; }
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = 1;
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 77) = 0;
    *B(c->r[16] + 73) = 1;
    ARG(0) = 0xFFFF8000u;
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    *W(c->r[16] + 108) = 0xFFFF8000u;
    ARG(0) = 0x08A902B2u;
    ARG(0) = (uint32_t)S8(c->r[5] + ARG(0));
    c->r[5] <<= 1;
    *B(c->r[16] + 74) = (uint8_t)ARG(0);
    ARG(0) = c->r[5] << 2;
    c->r[5] = 0x08A902B8u;
    ARG(0) += c->r[5];
    c->r[5] = *W(ARG(0));
    c->r[6] = *B(c->r[16] + 11);
    *W(c->r[16] + 96) = c->r[5];
    ARG(0) = *W(ARG(0) + 4);
    *W(c->r[16] + 100) = ARG(0);
    if (c->r[6] != 0) {
        ARG(0) = 0 - *W(c->r[16] + 96);
        *W(c->r[16] + 96) = ARG(0);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08977ABCu; f_08861848(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08977AC4u; f_0886DDCC(c);
    frame_s0_out(c);
}

/* (obj): when it is within 0x18 either side of its owner (+88) and the owner, on the ground with +696
 * clear, is at step 1, 0 (+4, +5) with +6 at 0 or 2, +4 one up, the owner's +828 = 1, 0x0887C408 (owner,
 * its +337, 0x226) and 0x089885CC; then 0x088219B0 and 0x08821424 (s0 kept, 0x20 frame). */
SFA_FUNC(08988850, catch_owner_c408_226_85cc) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *W(c->r[16] + 88);
    c->r[5] = (uint32_t)S16(c->r[16] + 18);
    c->r[6] = (uint32_t)S16(ARG(0) + 18);
    c->r[5] = c->r[6] - c->r[5] + 0x18;
    c->r[5] = c->r[5] < 0x31u;
    *W(c->r[29] + 20) = c->r[31];
    int go = c->r[5] != 0;
    if (go) { c->r[5] = (uint32_t)S8(ARG(0) + 696); go = c->r[5] == 0; }
    if (go) { c->r[5] = (uint32_t)S8(ARG(0) + 73); go = c->r[5] == 0; }
    if (go) {
        c->r[5] = *B(ARG(0) + 4);
        c->r[6] = *B(ARG(0) + 5);
        c->r[5] <<= 8;
        c->r[5] |= c->r[6];
        c->r[6] = 0x100;
        go = c->r[5] == c->r[6];
    }
    if (go) {
        c->r[5] = *B(ARG(0) + 6);
        int zero = c->r[5] == 0;
        c->r[6] = 2;
        if (!zero && c->r[5] != c->r[6]) {
            ARG(0) = c->r[16]; c->r[31] = 0x0898891Cu; f_088219B0(c);
            ARG(0) = c->r[16]; c->r[31] = 0x08988924u; f_08821424(c);
            frame_s0_out(c);
            return;
        }
        c->r[5] = *B(c->r[16] + 4) + 1u;
        c->r[6] = 1;
        *B(c->r[16] + 4) = (uint8_t)c->r[5];
        c->r[5] = ARG(0) + 0x33C;
        *B(c->r[5]) = 1;
        c->r[5] = (uint32_t)S8(ARG(0) + 337);
        c->r[6] = 0x226; c->r[31] = 0x089888ECu; f_0887C408(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089888F4u; f_089885CC(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089888FCu; f_088219B0(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08988904u; f_08821424(c);
    frame_s0_out(c);
}

/* (fighter): +7 one up, it faces its +697 (+11), +235 = 1, 0x08863114, 0x0886CA2C (fighter, +194) and
 * 0x08861674 (fighter, +194 * 2, one more when (with +373 set or +386 not 1) the half for +194 at
 * 0x08A9BEB0 is below its +508, or (+373 clear, +386 at 1) bit 0 of +290 is clear) (s0, s1 kept, 0x20
 * frame). */
SFA_FUNC(0899E478, face_ca2c_1674_by_beb0_290) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = (uint32_t)S8(c->r[16] + 697);
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 1;
    *B(c->r[16] + 11) = (uint8_t)c->r[5];
    *B(c->r[16] + 235) = 1;
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x0899E4B0u; f_08863114(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; c->r[31] = 0x0899E4BCu; f_0886CA2C(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    c->r[6] = (uint32_t)S8(c->r[16] + 373);
    ARG(0) = (c->r[5] << 1) & 0xFFFF;
    int by290 = 0;
    if (c->r[6] == 0) {
        c->r[6] = (uint32_t)S8(c->r[16] + 386);
        by290 = c->r[6] == c->r[17];
    }
    c->r[6] = 0x08AA0000u;
    int more;
    if (by290) {
        c->r[5] = *H(c->r[16] + 290) & 1;
        more = c->r[5] == 0;
    } else {
        c->r[6] = 0x08A9BEB0u;
        c->r[5] = (uint32_t)S16(c->r[5] + c->r[5] + c->r[6]);
        c->r[6] = (uint32_t)S16(c->r[16] + 508);
        c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
        more = c->r[5] != 0;
    }
    c->r[5] = ARG(0);
    if (more) {
        ARG(0) = (ARG(0) + 1) & 0xFFFF;
        c->r[5] = ARG(0);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0899E530u; f_08861674(c);
    tail_s0_s1(c);
}

/* (obj, fighter): +1 cleared; with its kind (+3) the fighter's +338 it rides the fighter by its script's
 * (+296) +10: zero clears its +78; else at the fighter's spot (+18, +22; 5 left when the fighter faces
 * right), facing 0, +1 = 1, and 0x088219B0 while +78 matches, else +78 takes it and 0x0882196C (obj, the
 * script for it at 0x08A9EA88); with another kind +4 one up (0x20 frame). */
SFA_FUNC(089AF94C, ride_fighter_by_script_10_ea88) {
    c->r[29] -= 0x20;
    *B(ARG(0) + 1) = 0;
    c->r[6] = (uint32_t)S8(c->r[5] + 338);
    c->r[7] = *B(ARG(0) + 3);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[6] != c->r[7]) {
        c->r[5] = *B(ARG(0) + 4) + 1u;
        *B(ARG(0) + 4) = (uint8_t)c->r[5];
        frame_out(c);
        return;
    }
    c->r[7] = *W(c->r[5] + 296);
    c->r[7] = *B(c->r[7] + 10);
    c->r[6] = (uint32_t)((int32_t)(c->r[7] << 24) >> 24);
    if (c->r[6] == 0) { *B(ARG(0) + 78) = 0; frame_out(c); return; }
    c->r[8] = (uint32_t)S16(c->r[5] + 18);
    *H(ARG(0) + 18) = (uint16_t)c->r[8];
    c->r[8] = (uint32_t)S16(c->r[5] + 22);
    *B(ARG(0) + 11) = 0;
    *H(ARG(0) + 22) = (uint16_t)c->r[8];
    c->r[5] = *B(c->r[5] + 11);
    int right = c->r[5] != 0;
    c->r[5] = 1;
    if (right) {
        c->r[5] = (uint32_t)S16(ARG(0) + 18) - 5;
        *H(ARG(0) + 18) = (uint16_t)c->r[5];
        c->r[5] = 1;
    }
    c->r[8] = (uint32_t)S8(ARG(0) + 78);
    *B(ARG(0) + 1) = 1;
    if (c->r[6] == c->r[8]) { c->r[31] = 0x089AF9C4u; f_088219B0(c); frame_out(c); return; }
    c->r[5] = c->r[6] << 2;
    c->r[6] = 0x08A9EA88u;
    *B(ARG(0) + 78) = (uint8_t)c->r[7];
    c->r[5] += c->r[6];
    c->r[5] = *W(c->r[5]); c->r[31] = 0x089AF9ECu; f_0882196C(c);
    frame_out(c);
}

void f_089B7590(Cpu *c); void f_089B7598(Cpu *c); void f_088D2DBC(Cpu *c); void f_088D3960(Cpu *c);
void f_088D4144(Cpu *c); void f_0886AAE8(Cpu *c); void f_089C47B0(Cpu *c); void f_088D3EC0(Cpu *c);
void f_08862004(Cpu *c); void f_0881AB28(Cpu *c); void f_0881A8E0(Cpu *c);

/* (the second entry of the round tail 0x08819F4C; a0 a count, s0 a half, s1 the round, s3 a fighter):
 * the round's +3 = the half's low byte + 0x70 and +7 the count + 1, then s3 as in that tail (its +3
 * from the half + 0xD0 at its step 0, else by its look 0x0881AB28 or 0x0881A8E0 with the slots near
 * 0x092E8A00 while bit 2 of the round's +123 is set); then the caller's s0..s4 and ra back and its 0x30
 * frame gone. */
SFA_FUNC(08819F60, round_tail_b_look_ab28) {
    c->r[5] = (uint32_t)S16(c->r[16]);
    ARG(0) += 1;
    c->r[5] = (c->r[5] & 0xFF) + 0x70;
    *B(c->r[17] + 3) = (uint8_t)c->r[5];
    *B(c->r[17] + 7) = (uint8_t)ARG(0);
    ARG(0) = *B(c->r[19] + 7);
    if (ARG(0) == 0) {
        c->r[5] = (uint32_t)S16(c->r[16]);
        ARG(0) += 1;
        c->r[5] = (c->r[5] & 0xFF) + 0xD0;
        *B(c->r[19] + 3) = (uint8_t)c->r[5];
        *B(c->r[19] + 7) = (uint8_t)ARG(0);
    } else {
        ARG(0) = *B(c->r[18] + 123) & 4;
        if (ARG(0) != 0) {
            c->r[5] = *B(c->r[19] + 3);
            ARG(0) = 0x092E8A00u;
            c->r[6] = 0xE5;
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
                    int none = c->r[5] == 0;
                    ARG(0) += 0x4000;
                    c->r[5] = ARG(0);
                    ARG(0) = c->r[19];
                    if (none) { c->r[31] = 0x0881A004u; f_0881AB28(c); }
                    else { c->r[31] = 0x08819FF0u; f_0881A8E0(c); }
                }
            }
        }
    }
    for (int k = 0; k < 5; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}

/* (fighter): 0x089B7590 at its first step (+7 clear); then +696 = 1 with its +192 set (else cleared) and
 * the handler for +7 from the list at 0x08AA7050 / 0x08AA7058 (+192 set, by +193) or 0x08AA7040 /
 * 0x08AA7048, then 0x089B7598 (s0 kept, 0x20 frame). */
SFA_FUNC(089B4B88, handler_by_192_193_7040) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) == 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x089B4BACu; f_089B7590(c);
        ARG(0) = *B(c->r[16] + 7);
    }
    c->r[6] = (uint32_t)S8(c->r[16] + 192);
    c->r[5] = (uint32_t)S8(c->r[16] + 193);
    ARG(0) <<= 2;
    uint32_t list, ra;
    if (c->r[6] != 0) {
        c->r[6] = 1;
        *B(c->r[16] + 696) = 1;
        if (c->r[5] != 0) { list = 0x08AA7058u; ra = 0x089B4C4Cu; }
        else { list = 0x08AA7050u; ra = 0x089B4C2Cu; }
    } else {
        *B(c->r[16] + 696) = 0;
        if (c->r[5] != 0) { list = 0x08AA7048u; ra = 0x089B4C00u; }
        else { list = 0x08AA7040u; ra = 0x089B4BE0u; }
    }
    c->r[5] = *W(ARG(0) + list);
    ARG(0) = c->r[16]; c->r[31] = ra; rt_call_indirect(c, c->r[5]);
    ARG(0) = c->r[16]; c->r[31] = 0x089B4C54u; f_089B7598(c);
    frame_s0_out(c);
}

/* (fighter, source): a new object 0x08822D2C (fighter, 0x2B, 0) set to 1 (+0), owned by the fighter (+88)
 * with its +139, +194 (+3 and +194), +121, +251, the source's y (+22), its +24, +14, +337 (+86), +164,
 * +122 and +194 again (+346), the fighter's +536 one up; the fighter holds it (+228) (s0, s1 kept, 0x20
 * frame). */
SFA_FUNC(089B7E18, spawn_held_2b_from_source) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = c->r[5];
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = ARG(0);
    c->r[5] = 0x2B;
    *W(c->r[29] + 24) = c->r[31];
    c->r[6] = 0; c->r[31] = 0x089B7E3Cu; f_08822D2C(c);
    ARG(0) = 1;
    if (c->r[2] != 0) {
        *B(c->r[2]) = 1;
        *W(c->r[2] + 88) = c->r[17];
        *B(c->r[2] + 139) = *B(c->r[17] + 139);
        *B(c->r[2] + 3) = *B(c->r[17] + 194);
        *B(c->r[2] + 194) = *B(c->r[17] + 194);
        *B(c->r[2] + 121) = *B(c->r[17] + 121);
        *B(c->r[2] + 251) = *B(c->r[17] + 251);
        *H(c->r[2] + 22) = *H(c->r[16] + 22);
        *H(c->r[2] + 24) = *H(c->r[17] + 24);
        ARG(0) = *B(c->r[17] + 536);
        c->r[5] = *B(c->r[17] + 14);
        ARG(0) += 1;
        *B(c->r[17] + 536) = (uint8_t)ARG(0);
        *B(c->r[2] + 14) = (uint8_t)c->r[5];
        ARG(0) = (uint32_t)S8(c->r[17] + 337);
        *H(c->r[2] + 86) = (uint16_t)ARG(0);
        ARG(0) = *W(c->r[17] + 164);
        *W(c->r[2] + 164) = ARG(0);
        ARG(0) = (uint32_t)S8(c->r[17] + 122);
        *B(c->r[2] + 122) = (uint8_t)ARG(0);
        ARG(0) = (uint32_t)S8(c->r[17] + 194);
        *B(c->r[2] + 346) = (uint8_t)ARG(0);
    }
    *W(c->r[17] + 228) = c->r[2];
    tail_s0_s1(c);
}

/* (fighter): 0x088D3EC0, 0x08862004 and 0x088D35D0; at 1 +7 = 0xD, +73 cleared, 0x088D36D0, 0x088D2DBC,
 * 0x088D3960 (fighter, 0, 0) and 0x088616EC (fighter, 0xF); then at +123 = 1 a target from 0x088D4144
 * with its +135 clear becomes its opponent (+92) and +7 = 9, 0x088616EC (fighter, 0x10), 0x0886AAE8
 * (fighter, it, +224 + 0x520) and 0x0886DEC8; else +123 cleared (s0, s1 kept, 0x20 frame). */
SFA_FUNC(089BA41C, d3ec0_2004_35d0_target_4144) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0); c->r[31] = 0x089BA434u; f_088D3EC0(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089BA43Cu; f_08862004(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089BA444u; f_088D35D0(c);
    c->r[17] = 1;
    int one = c->r[2] == c->r[17];
    ARG(0) = 0xD;
    if (one) {
        *B(c->r[16] + 7) = 0xD;
        *B(c->r[16] + 73) = 0;
        ARG(0) = c->r[16]; c->r[31] = 0x089BA460u; f_088D36D0(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089BA468u; f_088D2DBC(c);
        ARG(0) = c->r[16];
        c->r[5] = 0;
        c->r[6] = 0; c->r[31] = 0x089BA478u; f_088D3960(c);
        ARG(0) = c->r[16];
        c->r[5] = 0xF; c->r[31] = 0x089BA484u; f_088616EC(c);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 123);
    if (ARG(0) != c->r[17]) { tail_s0_s1(c); return; }
    ARG(0) = c->r[16]; c->r[31] = 0x089BA498u; f_088D4144(c);
    ARG(0) = c->r[2];
    if (ARG(0) != 0) {
        c->r[5] = (uint32_t)S8(ARG(0) + 135);
        int busy = c->r[5] != 0;
        c->r[5] = 9;
        if (!busy) {
            *W(c->r[16] + 92) = ARG(0);
            *B(c->r[16] + 7) = 9;
            ARG(0) = c->r[16];
            c->r[5] = 0x10; c->r[31] = 0x089BA4C4u; f_088616EC(c);
            c->r[5] = *W(c->r[16] + 92);
            c->r[6] = *W(c->r[16] + 224);
            ARG(0) = c->r[16];
            c->r[6] += 0x520; c->r[31] = 0x089BA4D8u; f_0886AAE8(c);
            ARG(0) = c->r[16]; c->r[31] = 0x089BA4E0u; f_0886DEC8(c);
            tail_s0_s1(c);
            return;
        }
    }
    *B(c->r[16] + 123) = 0;
    tail_s0_s1(c);
}

/* (fighter): +82 one down; at zero +7 = 6, +104 = -0x4000 (0x4000 facing left) and 0x088616EC (fighter,
 * 0x41); until then 0x088D3EC0 and 0x088D31AC, and with bits 7..9 of its +760 set +7 one up, +82 = 0x18,
 * +96 0x80000 its way and 0x088616EC (fighter, +194 + 0x2B) (s0 kept, 0x20 frame). */
SFA_FUNC(089BC888, count_82_or_d3ec0_31ac_by_760) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S16(ARG(0) + 82) - 1;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[6] = c->r[5] << 16;
    *H(ARG(0) + 82) = (uint16_t)c->r[5];
    ARG(0) = (uint32_t)((int32_t)c->r[6] >> 16);
    *W(c->r[29] + 20) = c->r[31];
    int left = ARG(0) != 0;
    ARG(0) = 6;
    if (!left) {
        *B(c->r[16] + 7) = 6;
        c->r[5] = 0xFFFFC000u;
        ARG(0) = *B(c->r[16] + 11);
        *W(c->r[16] + 104) = 0xFFFFC000u;
        if (ARG(0) == 0) {
            ARG(0) = 0 - *W(c->r[16] + 104);
            *W(c->r[16] + 104) = ARG(0);
        }
        ARG(0) = c->r[16];
        c->r[5] = 0x41; c->r[31] = 0x089BC8E0u; f_088616EC(c);
        frame_s0_out(c);
        return;
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089BC8F0u; f_088D3EC0(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089BC8F8u; f_088D31AC(c);
    ARG(0) = *H(c->r[16] + 760) & 0x380;
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 0x18;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *H(c->r[16] + 82) = 0x18;
        ARG(0) = 0x80000;
        c->r[5] = *B(c->r[16] + 11);
        *W(c->r[16] + 96) = 0x80000;
        if (c->r[5] == 0) {
            ARG(0) = 0 - *W(c->r[16] + 96);
            *W(c->r[16] + 96) = ARG(0);
        }
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        ARG(0) = c->r[16];
        c->r[5] += 0x2B; c->r[31] = 0x089BC948u; f_088616EC(c);
    }
    frame_s0_out(c);
}

/* (obj): +4 one up, +5 and +78 cleared, +1 = 1, 0x089C47B0 (obj, 5), and it takes its owner's (+88) +24,
 * +140 + 1, +13, +12, +11, position (+16, +20), +337 (+86) and +164, and +171 = 1 (s0, s1 kept, 0x20
 * frame). */
SFA_FUNC(089C3C8C, start_47b0_5_copy_owner) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 4);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(c->r[16] + 88);
    ARG(0) += 1;
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    ARG(0) = 1;
    *B(c->r[16] + 5) = 0;
    *B(c->r[16] + 1) = 1;
    *B(c->r[16] + 78) = 0;
    ARG(0) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[5] = 5; c->r[31] = 0x089C3CCCu; f_089C47B0(c);
    *H(c->r[16] + 24) = *H(c->r[17] + 24);
    ARG(0) = (uint32_t)S8(c->r[17] + 140) + 1;
    *B(c->r[16] + 140) = (uint8_t)ARG(0);
    *B(c->r[16] + 13) = *B(c->r[17] + 13);
    *B(c->r[16] + 12) = *B(c->r[17] + 12);
    ARG(0) = *B(c->r[17] + 11);
    c->r[5] = c->r[17] + 0x10;
    *B(c->r[16] + 11) = (uint8_t)ARG(0);
    ARG(0) = *W(c->r[5]);
    c->r[6] = c->r[16] + 0x10;
    c->r[5] = c->r[17] + 0x14;
    *W(c->r[6]) = ARG(0);
    c->r[5] = *W(c->r[5]);
    ARG(0) = c->r[16] + 0x14;
    *W(ARG(0)) = c->r[5];
    ARG(0) = (uint32_t)S8(c->r[17] + 337);
    *H(c->r[16] + 86) = (uint16_t)ARG(0);
    ARG(0) = *W(c->r[17] + 164);
    c->r[5] = 1;
    *W(c->r[16] + 164) = ARG(0);
    *B(c->r[16] + 171) = 1;
    tail_s0_s1(c);
}

void f_0889DB48(Cpu *c); void f_08864740(Cpu *c); void f_08861848(Cpu *c); void f_0880A6CC(Cpu *c);
void f_088215C4(Cpu *c);

/* (no arguments): the three layers at 0x092E8800, 0x092E88A0 and 0x092E8940 follow their scroll: x is
 * +18 plus its +88 and y the negative of +22 less the camera's y (+74 of 0x092E1228) plus its +90, as
 * halves on the first (+18, +98) and as 16.16 words on the other two (+16, +96); the second's y also goes
 * to +124 of 0x092E5F78. */
SFA_FUNC(0881E260, layers_follow_scroll_3) {
    uint32_t a = 0x092E8800u, b = 0x092E88A0u, l = 0x092E8940u;
    c->r[8] = (uint32_t)S16(0x092E1228u + 74);
    *H(a + 18) = (uint16_t)((uint32_t)S16(a + 18) + (uint32_t)S16(a + 88));
    *H(a + 98) = (uint16_t)(0 - ((uint32_t)S16(a + 22) - c->r[8] + (uint32_t)S16(a + 90)));
    c->r[9] = (uint32_t)S16(b + 90);
    *W(b + 16) = ((uint32_t)S16(b + 18) + (uint32_t)S16(b + 88)) << 16;
    *W(b + 96) = (0 - ((uint32_t)S16(b + 22) - c->r[8] + c->r[9])) << 16;
    *W(0x092E5F78u + 124) = *W(b + 96);
    ARG(0) = l;
    c->r[7] = (uint32_t)S16(l + 22) - c->r[8];
    c->r[6] = c->r[7] + (uint32_t)S16(l + 90);
    *W(l + 16) = ((uint32_t)S16(l + 18) + (uint32_t)S16(l + 88)) << 16;
    c->r[5] = (0 - c->r[6]) << 16;
    *W(l + 96) = c->r[5];
}

/* (obj): 0x0889DB48 with +338 and +376 of the side picked by bit 0 of +53 of 0x08E75910 (0x092E3EA0
 * when set, else 0x092E4338); then the object starts at (0, -0xC2) / 0x67 with look 7, +9, +72 and +164
 * = 1, +96 = 0x320000, +148 = 3, +86 = 0xD, +11, +12, +14, +15, +38, +84 and +169 cleared and +4 one up
 * (s0 kept, 0x20 frame). */
SFA_FUNC(0883F548, start_by_side_db48) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S8(0x08E75910u + 53) & 1;
    *W(c->r[29] + 20) = c->r[31];
    uint32_t side = ARG(0) != 0 ? 0x092E3EA0u : 0x092E4338u;
    c->r[5] = (uint32_t)S8(side + 376);
    ARG(0) = (uint32_t)S8(side + 338); c->r[31] = 0x0883F58Cu; f_0889DB48(c);
    *H(c->r[16] + 24) = 7;
    *B(c->r[16] + 11) = 0;
    ARG(0) = 1;
    *B(c->r[16] + 14) = 0;
    *B(c->r[16] + 9) = 1;
    *H(c->r[16] + 38) = 0;
    *B(c->r[16] + 12) = 0;
    *H(c->r[16] + 18) = 0xFF3E;
    *H(c->r[16] + 16) = 0;
    *H(c->r[16] + 22) = 0x67;
    *B(c->r[16] + 15) = 0;
    *B(c->r[16] + 169) = 0;
    *B(c->r[16] + 72) = 1;
    *W(c->r[16] + 96) = 0x320000;
    *W(c->r[16] + 148) = 3;
    c->r[6] = *B(c->r[16] + 4);
    c->r[5] = 0xD;
    *H(c->r[16] + 86) = 0xD;
    *W(c->r[16] + 164) = 1;
    *H(c->r[16] + 84) = 0;
    ARG(0) = c->r[6] + 1;
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    frame_s0_out(c);
}

/* Two copies: the object's (a0) +6, +10, +14 and +26 from row +98 of four halves at the table, with
 * +12 and +24 cleared. */
static void quad_from_table_98_at(Cpu *c, uint32_t table) {
    uint32_t i = (uint32_t)*H(ARG(0) + 98) << 2;
    c->r[7] = table;
    c->r[8] = (i + 1) * 2;
    *H(ARG(0) + 6) = *H(table + i * 2);
    *H(ARG(0) + 10) = *H(table + c->r[8]);
    *H(ARG(0) + 12) = 0;
    *H(ARG(0) + 24) = 0;
    *H(ARG(0) + 14) = *H(table + (i + 2) * 2);
    *H(ARG(0) + 26) = *H(table + (i + 3) * 2);
}

/* (obj): +55 = 7, its four halves from row +98 of 0x08A12CE0, +56 = 1, +136 = 0x80, +36..+39, +42..+45
 * and +48..+51 cleared, +112 = 0x10 and +116 = 8. */
SFA_FUNC(088427C8, quad_2ce0_clear_fades) {
    *B(ARG(0) + 55) = 7;
    quad_from_table_98_at(c, 0x08A12CE0u);
    *B(ARG(0) + 56) = 1;
    *B(ARG(0) + 136) = 0x80;
    for (int k = 0; k < 4; k++) {
        *B(ARG(0) + 36 + k) = 0;
        *B(ARG(0) + 42 + k) = 0;
        *B(ARG(0) + 48 + k) = 0;
    }
    c->r[5] = 0x10;
    c->r[6] = 8;
    *W(ARG(0) + 112) = 0x10;
    *W(ARG(0) + 116) = 8;
}

/* (obj): +55 = 5, its four halves from row +98 of 0x08A12CF8, +56 = 1, +136 = 0xC0, +42..+45 = 0xFF,
 * 0x80, 0x40, 0x60 with +36..+39 and +48..+51 cleared. */
SFA_FUNC(08842888, quad_2cf8_set_fades) {
    static const uint8_t fade[4] = { 0xFF, 0x80, 0x40, 0x60 };
    *B(ARG(0) + 55) = 5;
    quad_from_table_98_at(c, 0x08A12CF8u);
    *B(ARG(0) + 56) = 1;
    *B(ARG(0) + 136) = 0xC0;
    for (int k = 0; k < 4; k++) {
        *B(ARG(0) + 36 + k) = 0;
        *B(ARG(0) + 42 + k) = fade[k];
        *B(ARG(0) + 48 + k) = 0;
    }
    c->r[5] = 0x60;
    c->r[6] = 1;
}

/* (fighter): while bit 7 of +75 is set and +74 is 1, the low byte of +82 counts down and its high byte
 * one down; once that is zero +698 is cleared, +541 and +239 too, +11 = +697 and 0x08864740 runs.
 * Otherwise (or before that) with look 2 of +752 x moves by +96, else the low byte of +82 set back to
 * 0x100 once it is zero and x moves too; then 0x08861848 (0x20 frame). */
SFA_FUNC(088610BC, count_82_move_x_1848) {
    c->r[29] -= 0x20;
    c->r[5] = ((uint32_t)S8(ARG(0) + 75) & 0x80) == 0;
    c->r[6] = ((uint32_t)S8(ARG(0) + 74) ^ 1) != 0;
    c->r[5] |= c->r[6];
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] == 0) {
        c->r[5] = (uint32_t)S16(ARG(0) + 82);
        if ((c->r[5] & 0xFF) != 0) {
            *H(ARG(0) + 82) = (uint16_t)(c->r[5] - 1);
            c->r[5] = (uint32_t)S16(ARG(0) + 82);
        }
        c->r[5] -= 0x100;
        *H(ARG(0) + 82) = (uint16_t)c->r[5];
        c->r[5] = (uint32_t)S16(ARG(0) + 82) & 0xFF00;
        if (c->r[5] == 0) {
            *B(ARG(0) + 698) = 0;
            c->r[5] = (uint32_t)S8(ARG(0) + 697);
            *B(ARG(0) + 541) = 0;
            *B(ARG(0) + 239) = 0;
            *B(ARG(0) + 11) = (uint8_t)c->r[5];
            c->r[31] = 0x08861150u; f_08864740(c);
            frame_out(c);
            return;
        }
    }
    c->r[5] = *H(ARG(0) + 752);
    c->r[6] = 2;
    c->r[5] &= 0xF;
    if (c->r[5] != c->r[6]) {
        c->r[5] = (uint32_t)S16(ARG(0) + 82) & 0xFF;
        if (c->r[5] == 0) *H(ARG(0) + 82) = 0x100;
        c->r[5] |= 0x100;
    }
    c->r[6] = *W(ARG(0) + 16);
    c->r[7] = *W(ARG(0) + 96);
    c->r[6] += c->r[7];
    *W(ARG(0) + 16) = c->r[6];
    c->r[31] = 0x08861180u; f_08861848(c);
    frame_out(c);
}

static void text_a6cc_at(Cpu *c, uint32_t s, uint32_t a1, uint32_t x, uint32_t y, uint32_t ra) {
    ARG(0) = s;
    c->r[5] = a1;
    c->r[6] = x;
    c->r[7] = y;
    c->r[8] = 0xA;
    c->r[31] = ra; f_0880A6CC(c);
}

/* (obj): five texts by 0x0880A6CC (layer 0xA): entry +116 of the five-byte list at 0x08A251B5 at
 * (+112, 0x58), entry +117 of the six-byte list at 0x08A251BF at (+114, 0x58), 0x089FEEF4 at (0xA8,
 * 0x90), 0x089FEEFC at (0x148, 0x90) and 0x08A251AB at (0x108, 0x88); then 0x088215C4 (s0 kept, 0x30
 * frame). */
SFA_FUNC(08884268, draw_five_texts_a6cc) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 32) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 36) = c->r[31];
    text_a6cc_at(c, 0x08A251B5u + *B(c->r[16] + 116) * 5, 1, (uint32_t)S16(c->r[16] + 112), 0x58, 0x088842A4u);
    text_a6cc_at(c, 0x08A251BFu + *B(c->r[16] + 117) * 6, 1, (uint32_t)S16(c->r[16] + 114), 0x58, 0x088842D4u);
    text_a6cc_at(c, 0x089FEEF4u, 0, 0xA8, 0x90, 0x088842F0u);
    text_a6cc_at(c, 0x089FEEFCu, 0, 0x148, 0x90, 0x0888430Cu);
    text_a6cc_at(c, 0x08A251ABu, 1, 0x108, 0x88, 0x08884328u);
    ARG(0) = c->r[16]; c->r[31] = 0x08884330u; f_088215C4(c);
    c->r[16] = *W(c->r[29] + 32);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}

/* Two copies: the trio key of the three fighters (a0..a2), four bytes on the stack that start at -1
 * with each fighter's +775 at its slot +337, looked up in twelve five-byte rows of the table; the
 * matching row's fifth byte, or -1. */
static void match_trio_key_at(Cpu *c, uint32_t table) {
    c->r[29] -= 0x10;
    uint32_t sp = c->r[29];
    c->r[2] = 0xFFFFFFFFu;
    for (int k = 0; k < 4; k++) *B(sp + k) = 0xFF;
    uint32_t f0 = ARG(0), f1 = c->r[5], f2 = c->r[6];
    c->r[8] = (uint32_t)S8(f1 + 337);
    c->r[5] = (uint32_t)S8(f1 + 775);
    *B(sp + (uint32_t)S8(f0 + 337)) = (uint8_t)S8(f0 + 775);
    c->r[7] = (uint32_t)S8(f2 + 337);
    c->r[6] = (uint32_t)S8(f2 + 775);
    *B(sp + c->r[8]) = (uint8_t)c->r[5];
    *B(sp + c->r[7]) = (uint8_t)c->r[6];
    c->r[9] = (uint32_t)S8(sp);
    c->r[8] = (uint32_t)S8(sp + 1);
    c->r[7] = (uint32_t)S8(sp + 2);
    c->r[6] = (uint32_t)S8(sp + 3);
    ARG(0) = table;
    c->r[5] = 0;
    c->r[10] = 0;
    for (;;) {
        c->r[10] = c->r[5] + c->r[10] + table;
        c->r[11] = (uint32_t)S8(c->r[10]);
        if (c->r[9] == c->r[11]) {
            c->r[11] = (uint32_t)S8(c->r[10] + 1);
            if (c->r[8] == c->r[11]) {
                c->r[11] = (uint32_t)S8(c->r[10] + 2);
                if (c->r[7] == c->r[11]) {
                    c->r[11] = (uint32_t)S8(c->r[10] + 3);
                    if (c->r[6] == c->r[11]) {
                        c->r[2] = (uint32_t)S8(c->r[10] + 4);
                        c->r[29] += 0x10;
                        return;
                    }
                }
            }
        }
        c->r[5] = (uint32_t)(int32_t)(int8_t)(c->r[5] + 1);
        c->r[10] = c->r[5] << 2;
        if ((int32_t)c->r[5] >= 12) break;
    }
    c->r[29] += 0x10;
}

/* (three fighters): their trio key's entry in the table at 0x08A2B6E8, or -1. */
SFA_FUNC(088A18A0, trio_key_b6e8) {
    match_trio_key_at(c, 0x08A2B6E8u);
}

/* (three fighters): their trio key's entry in the table at 0x08A2B760, or -1. */
SFA_FUNC(088A196C, trio_key_b760) {
    match_trio_key_at(c, 0x08A2B760u);
}

/* (obj): +128 one up, +93 and +56 = 1, +88 cleared, +55 = 7, +6 and +10 from row +96 of 0x08A37CC8
 * (two halves) and +12, +24, +14 and +26 from row +96 of 0x08A37CE8 (four halves), +136 = 0x80, +36..+39
 * and +42..+45 = 0xFF and +48..+51 cleared. */
SFA_FUNC(088BA538, quad_7cc8_7ce8_full_fade) {
    *B(ARG(0) + 128) = (uint8_t)(*B(ARG(0) + 128) + 1);
    c->r[6] = 1;
    c->r[5] = (uint32_t)S16(ARG(0) + 96);
    *B(ARG(0) + 93) = 1;
    *B(ARG(0) + 88) = 0;
    *B(ARG(0) + 55) = 7;
    uint32_t p = c->r[5] * 4 + 0x08A37CC8u;
    *H(ARG(0) + 6) = *H(p);
    *H(ARG(0) + 10) = *H(p + 2);
    uint32_t q = c->r[5] * 8 + 0x08A37CE8u;
    *H(ARG(0) + 12) = *H(q);
    *H(ARG(0) + 24) = *H(q + 2);
    c->r[7] = *H(q + 4);
    *H(ARG(0) + 14) = (uint16_t)c->r[7];
    *B(ARG(0) + 56) = 1;
    *H(ARG(0) + 26) = *H(q + 6);
    c->r[8] = 0x80;
    *B(ARG(0) + 136) = 0x80;
    for (int k = 0; k < 4; k++) {
        *B(ARG(0) + 36 + k) = 0xFF;
        *B(ARG(0) + 42 + k) = 0xFF;
        *B(ARG(0) + 48 + k) = 0;
    }
    c->r[5] = 0xFF;
}

/* (obj): the player picked (+92 against +3 of 0x08E75910) is lit: +56 cleared, +136 = 0xFF, the box
 * (-4, -4) to (0xC8, 0x48) and every fade byte 0xFF; the other +56 = 1, +136 = 0x80, (0, 0) to (0xC0,
 * 0x40) and fades 0x80. +93 = 1 while +6 of 0x08E75910 is clear. */
SFA_FUNC(088BFCE8, lit_by_pick_5913) {
    c->r[6] = 0x08E75912u;
    c->r[5] = *B(ARG(0) + 92);
    c->r[7] = (uint32_t)S8(c->r[6] + 1);
    if (c->r[7] == c->r[5]) {
        *B(ARG(0) + 56) = 0;
        *B(ARG(0) + 136) = 0xFF;
        *H(ARG(0) + 12) = 0xFFFC;
        *H(ARG(0) + 24) = 0xFFFC;
        *H(ARG(0) + 14) = 0xC8;
        *H(ARG(0) + 26) = 0x48;
        c->r[7] = 0xC8; c->r[8] = 0x48; c->r[5] = 0xFF;
    } else {
        *B(ARG(0) + 56) = 1;
        *B(ARG(0) + 136) = 0x80;
        *H(ARG(0) + 12) = 0;
        *H(ARG(0) + 24) = 0;
        *H(ARG(0) + 14) = 0xC0;
        *H(ARG(0) + 26) = 0x40;
        c->r[7] = 0xC0; c->r[8] = 0x40; c->r[5] = 0x80;
    }
    for (int k = 0; k < 4; k++) {
        *B(ARG(0) + 36 + k) = (uint8_t)c->r[5];
        *B(ARG(0) + 42 + k) = (uint8_t)c->r[5];
        *B(ARG(0) + 48 + k) = (uint8_t)c->r[5];
    }
    int lit = S8(c->r[6] + 4) != 0;
    c->r[5] = 1;
    *B(ARG(0) + 93) = lit ? 0 : 1;
}

static void text_a6cc_layer_at(Cpu *c, uint32_t s, uint32_t x, uint32_t y, uint32_t layer, uint32_t ra) {
    ARG(0) = s;
    c->r[5] = 3;
    c->r[6] = x;
    c->r[7] = y;
    c->r[8] = layer;
    c->r[31] = ra; f_0880A6CC(c);
}

/* (_, _, menu): the text 0x08A3E8E7 with its tenth byte 0x9C at (0x84, 0x68), then 0x08A01028 at (0xAE,
 * 0x78) and 0x08A0102C at (0xB4, 0x88), the first lit (layer 3) when +8 of the menu is 0 and the second
 * when it is not (else layer 9), all by 0x0880A6CC (s0, s1 kept, 0x30 frame). */
SFA_FUNC(088D4CC8, draw_two_choices_by_8) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 32) = c->r[16];
    c->r[16] = c->r[6];
    *B(0x08A3E8E7u + 9) = 0x9C;
    *W(c->r[29] + 36) = c->r[17];
    *W(c->r[29] + 40) = c->r[31];
    text_a6cc_layer_at(c, 0x08A3E8E7u, 0x84, 0x68, 9, 0x088D4D00u);
    c->r[5] = *B(c->r[16] + 8);
    c->r[17] = 0x08A0102Cu;
    if (c->r[5] != 0) text_a6cc_layer_at(c, 0x08A01028u, 0xAE, 0x78, 9, 0x088D4D48u);
    else text_a6cc_layer_at(c, 0x08A01028u, 0xAE, 0x78, 3, 0x088D4D2Cu);
    c->r[16] = *B(c->r[16] + 8);
    if (c->r[16] == 0) text_a6cc_layer_at(c, c->r[17], 0xB4, 0x88, 9, 0x088D4D88u);
    else text_a6cc_layer_at(c, c->r[17], 0xB4, 0x88, 3, 0x088D4D6Cu);
    c->r[16] = *W(c->r[29] + 32);
    c->r[17] = *W(c->r[29] + 36);
    c->r[31] = *W(c->r[29] + 40);
    c->r[29] += 0x30;
}

/* (obj): the same as 0x088427C8 with the table at 0x08A3F380. */
SFA_FUNC(088EA10C, quad_f380_clear_fades) {
    *B(ARG(0) + 55) = 7;
    quad_from_table_98_at(c, 0x08A3F380u);
    *B(ARG(0) + 56) = 1;
    *B(ARG(0) + 136) = 0x80;
    for (int k = 0; k < 4; k++) {
        *B(ARG(0) + 36 + k) = 0;
        *B(ARG(0) + 42 + k) = 0;
        *B(ARG(0) + 48 + k) = 0;
    }
    c->r[5] = 0x10;
    c->r[6] = 8;
    *W(ARG(0) + 112) = 0x10;
    *W(ARG(0) + 116) = 8;
}

void f_08867708(Cpu *c); void f_08868640(Cpu *c); void f_0886A264(Cpu *c); void f_0886A2D8(Cpu *c);
void f_088EF01C(Cpu *c); void f_088EEF64(Cpu *c); void f_088EEEE4(Cpu *c); void f_088EF288(Cpu *c);
void f_088EF0D8(Cpu *c); void f_088EED9C(Cpu *c); void f_088EED14(Cpu *c); void f_0886B144(Cpu *c);
void f_0886E3CC(Cpu *c); void f_0887DD30(Cpu *c); void f_0886DDCC(Cpu *c); void f_08822F54(Cpu *c);
void f_08863114(Cpu *c); void f_0886CA2C(Cpu *c); void f_08861674(Cpu *c); void f_0892B188(Cpu *c);
void f_08837098(Cpu *c); void f_08822EAC(Cpu *c);

/* Four copies: 0x08867708 (s0, the fighter's input at +off, n); when it holds, the move (s0) and its
 * result; a0 back to s0 and a1 to the next input either way. */
static int input_7708_then_at(Cpu *c, uint32_t off, uint32_t n, void (*move)(Cpu *), uint32_t next,
                              const uint32_t *b) {
    c->r[5] = c->r[16] + off;
    ARG(0) = c->r[16];
    c->r[6] = n; c->r[31] = b[0]; f_08867708(c);
    c->r[5] = c->r[16] + next;
    if (c->r[2] == 0) return 0;
    ARG(0) = c->r[16]; c->r[31] = b[1]; move(c);
    if (c->r[2] != 0) return 1;
    c->r[5] = c->r[16] + next;
    return 0;
}

/* (tail, s0 a fighter): the specials tried in turn, each by its input then its move, until one starts:
 * 0x088EF01C (input +0x380, 0x11), 0x088EEF64 (+0x350, 1), 0x088EEEE4 (+0x358, 5), 0x088EF288 (+0x360,
 * 4), 0x088EF0D8 (0x08868640, +0x378, 0x22), 0x088EED9C (0x0886A264) and 0x088EED14 (0x0886A2D8); then
 * the caller's s0 and ra back and its 0x20 frame gone. */
SFA_FUNC(088EEB50, specials_tail_ef01c) {
    static const uint32_t b0[2] = { 0x088EEB60u, 0x088EEB70u }, b1[2] = { 0x088EEB88u, 0x088EEB98u };
    static const uint32_t b2[2] = { 0x088EEBB0u, 0x088EEBC0u }, b3[2] = { 0x088EEBD8u, 0x088EEBE8u };
    if (input_7708_then_at(c, 0x380, 0x11, f_088EF01C, 0x350, b0)) goto out;
    if (input_7708_then_at(c, 0x350, 1, f_088EEF64, 0x358, b1)) goto out;
    if (input_7708_then_at(c, 0x358, 5, f_088EEEE4, 0x360, b2)) goto out;
    if (input_7708_then_at(c, 0x360, 4, f_088EF288, 0x378, b3)) goto out;
    ARG(0) = c->r[16];
    c->r[6] = 0x22; c->r[31] = 0x088EEC00u; f_08868640(c);
    if (c->r[2] != 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x088EEC10u; f_088EF0D8(c);
        if (c->r[2] != 0) goto out;
    }
    ARG(0) = c->r[16]; c->r[31] = 0x088EEC20u; f_0886A264(c);
    if (c->r[2] != 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x088EEC30u; f_088EED9C(c);
        if (c->r[2] != 0) goto out;
    }
    ARG(0) = c->r[16]; c->r[31] = 0x088EEC40u; f_0886A2D8(c);
    if (c->r[2] != 0) { ARG(0) = c->r[16]; c->r[31] = 0x088EEC50u; f_088EED14(c); }
out:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x08861848; with bit 7 of +75 set +7 one up, +262 cleared, the opponent's (+92) +698 = 1,
 * 0x0886B144 (fighter, 0x5E) and 0x088616EC (fighter, 0x36); then with +77 set 0x0886E3CC (9, 8) for
 * the opponent and the fighter, +77 cleared, 0x0887DD30 (fighter, 0x61), the shake of 0x092E1228 (+28 =
 * 0xA, +29 and +30 = 2) when none runs and its +35 = +194 * 2 + 0x14; then 0x0886DDCC (s0 kept, 0x20
 * frame). */
SFA_FUNC(088FAD84, grab_hit_e3cc_shake) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); c->r[31] = 0x088FAD98u; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) {
        c->r[5] = *W(c->r[16] + 92);
        *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
        *B(c->r[16] + 262) = 0;
        *B(c->r[5] + 698) = 1;
        ARG(0) = c->r[16];
        c->r[5] = 0x5E; c->r[31] = 0x088FADCCu; f_0886B144(c);
        ARG(0) = c->r[16];
        c->r[5] = 0x36; c->r[31] = 0x088FADD8u; f_088616EC(c);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = *W(c->r[16] + 92);
        c->r[5] = 9;
        c->r[6] = 8; c->r[31] = 0x088FADF4u; f_0886E3CC(c);
        ARG(0) = c->r[16];
        c->r[5] = 9;
        c->r[6] = 8; c->r[31] = 0x088FAE04u; f_0886E3CC(c);
        *B(c->r[16] + 77) = 0;
        ARG(0) = c->r[16];
        c->r[5] = 0x61; c->r[31] = 0x088FAE14u; f_0887DD30(c);
        ARG(0) = 0x092E1228u;
        int busy = S8(ARG(0) + 28) != 0;
        c->r[5] = 0xA;
        if (!busy) {
            c->r[6] = 2;
            *B(ARG(0) + 28) = 0xA;
            *B(ARG(0) + 29) = 2;
            *B(ARG(0) + 30) = 2;
        }
        c->r[5] = ((uint32_t)S8(c->r[16] + 194) << 1) + 0x14;
        *B(ARG(0) + 35) = (uint8_t)c->r[5];
    }
    ARG(0) = c->r[16]; c->r[31] = 0x088FAE50u; f_0886DDCC(c);
    frame_s0_out(c);
}

/* (obj): a new object 0x08822F54 (0x20, 0) owned by it (+88, and its +48 holds it) with its +14, +12,
 * +13 and +38, +78 = 0x31, speed (0xA0000, -0xA000) turned its way, +11 the other way, +337 (+86) and
 * +164 (s0 kept, 0x20 frame). */
SFA_FUNC(0891D8D8, spawn_20_speed_a0000) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 0x20;
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 0; c->r[31] = 0x0891D8F4u; f_08822F54(c);
    ARG(0) = c->r[2];
    if (ARG(0) != 0) {
        *B(ARG(0) + 14) = *B(c->r[16] + 14);
        *B(ARG(0) + 12) = *B(c->r[16] + 12);
        c->r[6] = 0x31;
        *B(ARG(0) + 13) = *B(c->r[16] + 13);
        *B(ARG(0) + 78) = 0x31;
        *H(ARG(0) + 38) = *H(c->r[16] + 38);
        *W(ARG(0) + 88) = c->r[16];
        *W(c->r[16] + 48) = ARG(0);
        *W(ARG(0) + 96) = 0xA0000;
        *W(ARG(0) + 104) = 0xFFFF6000u;
        if (*B(c->r[16] + 11) == 0) {
            c->r[6] = *W(ARG(0) + 104);
            *W(ARG(0) + 96) = 0 - *W(ARG(0) + 96);
            *W(ARG(0) + 104) = 0 - c->r[6];
        }
        *B(ARG(0) + 11) = (uint8_t)(*B(c->r[16] + 11) ^ 1);
        *H(ARG(0) + 86) = (uint16_t)S8(c->r[16] + 337);
        c->r[5] = *W(c->r[16] + 164);
        *W(ARG(0) + 164) = c->r[5];
    }
    frame_s0_out(c);
}

/* (fighter): +7 one up, +11 = +697, +235 = 1, 0x08863114 and 0x0886CA2C (fighter, +194); then the move
 * 6 + +194 * 2 by 0x08861674, one more (the strong one) when +373 is set or +386 is not 1 and the side's
 * half at 0x08A6A386 is below +508, else when bit 0 of +290 is clear (s0, s1 kept, 0x20 frame). */
SFA_FUNC(08925884, start_move_6_by_290_508) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 1;
    *B(c->r[16] + 11) = (uint8_t)c->r[5];
    *B(c->r[16] + 235) = 1;
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x089258BCu; f_08863114(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; c->r[31] = 0x089258C8u; f_0886CA2C(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    uint32_t move = ((c->r[5] << 1) + 6) & 0xFFFF;
    int strong;
    if (S8(c->r[16] + 373) != 0 || S8(c->r[16] + 386) != 1) {
        c->r[5] = (uint32_t)S16(c->r[5] * 2 + 0x08A6A386u);
        c->r[6] = (uint32_t)S16(c->r[16] + 508);
        strong = (int32_t)c->r[5] < (int32_t)c->r[6];
    } else {
        c->r[6] = 0x08A70000u;
        strong = (*H(c->r[16] + 290) & 1) == 0;
    }
    if (strong) move = (move + 1) & 0xFFFF;
    c->r[5] = move;
    ARG(0) = c->r[16]; c->r[31] = 0x08925940u; f_08861674(c);
    tail_s0_s1(c);
}

/* (fighter): +7 = 1, 0x0892B188, +262 = 1, 0x0886CA2C (fighter, 6) and 0x08837098; then speed +100 and
 * +108 from the side's (+194) row of 0x08A6BB44 and its first two words added to +96 and +104, both
 * turned when +78 is negative (with +96 halved first) and again when facing left; then 0x088616EC
 * (fighter, +194 + 0x27) (s0 kept, 0x20 frame). */
SFA_FUNC(0892CB6C, start_by_bb44_row_27) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *B(c->r[16] + 7) = 1;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x0892CB8Cu; f_0892B188(c);
    *B(c->r[16] + 262) = 1;
    ARG(0) = c->r[16];
    c->r[5] = 6; c->r[31] = 0x0892CBA0u; f_0886CA2C(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0892CBA8u; f_08837098(c);
    c->r[7] = (uint32_t)S8(c->r[16] + 194);
    uint32_t row = (c->r[7] << 4) + 0x08A6BB44u;
    *W(c->r[16] + 100) = *W(row + 8);
    c->r[5] = *W(row + 12);
    c->r[8] = (uint32_t)S8(c->r[16] + 78);
    *W(c->r[16] + 108) = c->r[5];
    c->r[6] = *W(row);
    c->r[5] = *W(row + 4);
    ARG(0) = *W(c->r[16] + 96);
    if ((int32_t)c->r[8] < 0) {
        ARG(0) = (uint32_t)((int32_t)ARG(0) >> 1);
        *W(c->r[16] + 96) = ARG(0);
        c->r[6] = 0 - c->r[6];
        c->r[5] = 0 - c->r[5];
    }
    if (*B(c->r[16] + 11) == 0) {
        c->r[6] = 0 - c->r[6];
        c->r[5] = 0 - c->r[5];
    }
    c->r[8] = *W(c->r[16] + 104);
    ARG(0) += c->r[6];
    *W(c->r[16] + 96) = ARG(0);
    ARG(0) = c->r[8] + c->r[5];
    c->r[5] = (c->r[7] + 0x27) & 0xFFFF;
    *W(c->r[16] + 104) = ARG(0);
    ARG(0) = c->r[16]; c->r[31] = 0x0892CC2Cu; f_088616EC(c);
    frame_s0_out(c);
}

/* (fighter): at +77 = 1 a new object 0x08822EAC (0x3B, 0) owned by it (+88) at y 0xF0 with +9 and +14
 * cleared, its x (+18), +78 and look (+3) from the entry for the low bits of +76 at 0x08A70694, +337
 * (+86) and +164, and +77 cleared; at +77 = 2 it is cleared and +656 = 0x16; then 0x08861848 (s0 kept,
 * 0x20 frame). */
SFA_FUNC(08933F10, spawn_3b_by_77_1848) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    c->r[6] = 1;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == c->r[6]) {
        ARG(0) = 0x3B;
        c->r[5] = 0; c->r[31] = 0x08933F38u; f_08822EAC(c);
        ARG(0) = c->r[2];
        if (ARG(0) != 0) {
            *B(ARG(0) + 9) = 0;
            *B(ARG(0) + 14) = 0;
            *H(ARG(0) + 22) = 0xF0;
            *W(ARG(0) + 88) = c->r[16];
            c->r[5] = (((uint32_t)S8(c->r[16] + 76) & 0xF) << 2) + 0x08A70694u;
            c->r[6] = *H(c->r[5] + 2);
            c->r[5] = *H(c->r[5]);
            c->r[7] = (uint32_t)((int32_t)c->r[6] >> 8);
            *H(ARG(0) + 18) = (uint16_t)c->r[5];
            c->r[5] = c->r[6] & 0xFF;
            *B(ARG(0) + 78) = (uint8_t)c->r[7];
            *B(ARG(0) + 3) = (uint8_t)c->r[5];
            c->r[5] = (uint32_t)S8(c->r[16] + 337);
            *H(ARG(0) + 86) = (uint16_t)c->r[5];
            c->r[5] = *W(c->r[16] + 164);
            *W(ARG(0) + 164) = c->r[5];
            *B(c->r[16] + 77) = 0;
        }
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    c->r[5] = 2;
    int two = ARG(0) == c->r[5];
    ARG(0) = 0x16;
    if (two) {
        *B(c->r[16] + 77) = 0;
        *B(c->r[16] + 656) = 0x16;
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08933FC8u; f_08861848(c);
    frame_s0_out(c);
}

void f_08821330(Cpu *c); void f_0882196C(Cpu *c); void f_08821368(Cpu *c); void f_0886163C(Cpu *c);
void f_0887C408(Cpu *c); void f_08993064(Cpu *c); void f_0886B68C(Cpu *c);

/* Two copies: the object (a0) one step on (+4) with +9 = 2 and its owner's (+88) +14, +24, +12, +13 and
 * +11, x the owner's 0x08821330 object's +18 plus the set or clear amount by +11, y the owner's +22,
 * +337 (+86) and +164; then 0x0882196C (obj, the word) (s0, s1 kept, 0x20 frame). */
static void place_by_owner_1330_at(Cpu *c, uint32_t dx_set, uint32_t dx_clear, uint32_t word,
                                   const uint32_t *b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(c->r[16] + 88);
    *B(c->r[16] + 4) = (uint8_t)(*B(c->r[16] + 4) + 1);
    *B(c->r[16] + 9) = 2;
    *B(c->r[16] + 14) = *B(c->r[17] + 14);
    *H(c->r[16] + 24) = *H(c->r[17] + 24);
    *B(c->r[16] + 12) = *B(c->r[17] + 12);
    ARG(0) = c->r[17];
    c->r[5] = *B(c->r[17] + 13);
    *W(c->r[29] + 24) = c->r[31];
    *B(c->r[16] + 13) = (uint8_t)c->r[5];
    c->r[31] = b[0]; f_08821330(c);
    *B(c->r[16] + 11) = *B(c->r[17] + 11);
    c->r[5] = *B(c->r[16] + 11);
    ARG(0) = (uint32_t)S16(c->r[2] + 18) + (c->r[5] != 0 ? dx_set : dx_clear);
    *H(c->r[16] + 18) = (uint16_t)ARG(0);
    *H(c->r[16] + 22) = *H(c->r[17] + 22);
    *H(c->r[16] + 86) = (uint16_t)S8(c->r[17] + 337);
    *W(c->r[16] + 164) = *W(c->r[17] + 164);
    c->r[5] = *W(word);
    ARG(0) = c->r[16]; c->r[31] = b[1]; f_0882196C(c);
    tail_s0_s1(c);
}

/* (obj): placed by its owner 0xC8 ahead (0xB8 facing left) with the word +8 of 0x08A8353C. */
SFA_FUNC(0895ACE0, place_by_owner_c8_b8) {
    static const uint32_t b[2] = { 0x0895AD34u, 0x0895AD94u };
    place_by_owner_1330_at(c, 0xC8, 0xB8, 0x08A8353Cu + 8, b);
}

/* (obj): placed by its owner 0x80 ahead (0x100 facing left) with the word +12 of 0x08A8353C. */
SFA_FUNC(0895AF18, place_by_owner_80_100) {
    static const uint32_t b[2] = { 0x0895AF6Cu, 0x0895AFCCu };
    place_by_owner_1330_at(c, 0x80, 0x100, 0x08A8353Cu + 12, b);
}

/* (fighter): until bit 7 of +75 is set 0x08861848; then +7 one up, a new object 0x08822F54 (0x19, 0)
 * owned by it (+88, its +44 holding it) with +0x53 = 2, +337 (+86) and +164; then +0x52 a count from
 * the byte list at 0x08A8DCB8 by the low bits of 0x08821368, +0x53 cleared and 0x0886163C (fighter,
 * that count + 0x31) (s0 kept, 0x20 frame). */
SFA_FUNC(0896ACA8, spawn_19_count_dcb8) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] >= 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x0896AD68u; f_08861848(c);
        frame_s0_out(c);
        return;
    }
    *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
    ARG(0) = 0x19;
    c->r[5] = 0; c->r[31] = 0x0896ACD8u; f_08822F54(c);
    ARG(0) = c->r[2];
    c->r[5] = ARG(0) + 0x52;
    if (ARG(0) != 0) {
        *W(ARG(0) + 88) = c->r[16];
        c->r[6] = 2;
        c->r[5] += 1;
        *B(c->r[5]) = 2;
        *W(c->r[16] + 44) = ARG(0);
        *H(ARG(0) + 86) = (uint16_t)S8(c->r[16] + 337);
        c->r[5] = *W(c->r[16] + 164);
        *W(ARG(0) + 164) = c->r[5];
    }
    c->r[31] = 0x0896AD18u; f_08821368(c);
    c->r[5] = c->r[16] + 0x52;
    *B(c->r[5]) = (uint8_t)S8((c->r[2] & 0xF) + 0x08A8DCB8u);
    ARG(0) = c->r[5] + 1;
    *B(ARG(0)) = 0;
    c->r[5] = (((uint32_t)S8(c->r[5]) + 0x31) & 0xFFFF);
    ARG(0) = c->r[16]; c->r[31] = 0x0896AD58u; f_0886163C(c);
    frame_s0_out(c);
}

/* (fighter): until +0x390 is set the count +0x53 one down and at zero 0x0887C408 (fighter, +337,
 * 0x210); after, +7 one up, x by 0x08821330's object's +18 (0x180 more facing left), speed (0x30000, 0)
 * with -0x2000 pulls, 0x0887C408 (fighter, +337, 0x211), +1 = 1 and 0x0886163C (fighter, 0x22) (s0
 * kept, 0x20 frame). */
SFA_FUNC(0896AFC0, count_53_or_launch_c408) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 0x390);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = c->r[16] + 0x53;
        c->r[5] = (uint32_t)S8(ARG(0)) - 1;
        c->r[6] = c->r[5] << 24;
        *B(ARG(0)) = (uint8_t)c->r[5];
        ARG(0) = (uint32_t)((int32_t)c->r[6] >> 24);
        if (ARG(0) == 0) {
            c->r[5] = (uint32_t)S8(c->r[16] + 337);
            ARG(0) = c->r[16];
            c->r[6] = 0x210; c->r[31] = 0x0896B010u; f_0887C408(c);
        }
        frame_s0_out(c);
        return;
    }
    *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
    ARG(0) = c->r[16]; c->r[31] = 0x0896B02Cu; f_08821330(c);
    c->r[5] = *B(c->r[16] + 11);
    ARG(0) = (uint32_t)S16(c->r[2] + 18);
    if (c->r[5] == 0) ARG(0) += 0x180;
    *H(c->r[16] + 18) = (uint16_t)ARG(0);
    *W(c->r[16] + 96) = 0x30000;
    *W(c->r[16] + 104) = 0;
    c->r[5] = (uint32_t)S8(c->r[16] + 337);
    *W(c->r[16] + 100) = 0xFFFFE000u;
    *W(c->r[16] + 108) = 0xFFFFE000u;
    ARG(0) = c->r[16];
    c->r[6] = 0x211; c->r[31] = 0x0896B070u; f_0887C408(c);
    *B(c->r[16] + 1) = 1;
    ARG(0) = c->r[16];
    c->r[5] = 0x22; c->r[31] = 0x0896B084u; f_0886163C(c);
    frame_s0_out(c);
}


void f_08999370(Cpu *c); void f_088D3A64(Cpu *c); void f_088D2E04(Cpu *c);

/* Two copies: the fighter (a0) +82 one down and 0x08861848; with +76 set it falls (the first time, +76
 * negative, 0x28 lower with up speed 0x40000 and -0x6000 pull) until y reaches the floor +132, then +7
 * one up, +73 = 1, the speed cleared, y the floor and 0x088616EC (fighter, +194 + 0x68) (s0 kept, 0x20
 * frame). */
static void fall_to_floor_132_at(Cpu *c, const uint32_t *b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = (uint32_t)S16(c->r[16] + 82) - 1;
    *W(c->r[29] + 20) = c->r[31];
    *H(c->r[16] + 82) = (uint16_t)c->r[5];
    c->r[31] = b[0]; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 76);
    c->r[5] = ARG(0);
    if (ARG(0) == 0) { frame_s0_out(c); return; }
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    if ((int32_t)c->r[5] < 0) {
        c->r[5] = (uint32_t)S16(c->r[16] + 22) + 0x28;
        *B(c->r[16] + 76) = 1;
        *H(c->r[16] + 22) = (uint16_t)c->r[5];
        *W(c->r[16] + 100) = 0x40000;
        *W(c->r[16] + 108) = 0xFFFFA000u;
    }
    c->r[6] = *W(c->r[16] + 100);
    c->r[7] = *W(c->r[16] + 108);
    *W(c->r[16] + 20) = *W(c->r[16] + 20) + c->r[6];
    c->r[5] = c->r[6] + c->r[7];
    c->r[6] = (uint32_t)S16(c->r[16] + 22);
    *W(c->r[16] + 100) = c->r[5];
    c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[6];
    if (c->r[5] != 0) { frame_s0_out(c); return; }
    *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
    c->r[6] = 1;
    *B(c->r[16] + 73) = 1;
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    *W(c->r[16] + 100) = 0;
    ARG(0) <<= 16;
    *W(c->r[16] + 108) = 0;
    *W(c->r[16] + 20) = ARG(0);
    c->r[5] = (c->r[5] + 0x68) & 0xFFFF;
    ARG(0) = c->r[16]; c->r[31] = b[1]; f_088616EC(c);
    frame_s0_out(c);
}

/* (fighter): falls to the floor +132, then the landing move +194 + 0x68. */
SFA_FUNC(08991898, fall_to_floor_132_68) {
    static const uint32_t b[2] = { 0x089918B8u, 0x08991954u };
    fall_to_floor_132_at(c, b);
}

/* (fighter): the same fall as 0x08991898. */
SFA_FUNC(08997A1C, fall_to_floor_132_68_b) {
    static const uint32_t b[2] = { 0x08997A3Cu, 0x08997AD8u };
    fall_to_floor_132_at(c, b);
}

/* Two copies: the fighter (a0): 0x08861848 while +77 is clear, then its step; above the floor +132
 * 0x0886DDCC only; on it y set to the floor and, with +77 set, the bounce: +7 one up, speed (0x20000, 0)
 * with up 0x80000 and -0x6000 pull, the shake +35 of 0x092E1228 = 0x30, 0x0886B68C (fighter, 0x53),
 * 0x0886DDCC and 0x0886E3CC (9, 8) for it and its opponent (+92); else 0x0886DDCC (s0 kept, 0x20
 * frame). */
static void land_bounce_at(Cpu *c, void (*step)(Cpu *), const uint32_t *b) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) { ARG(0) = c->r[16]; c->r[31] = b[0]; f_08861848(c); }
    ARG(0) = c->r[16]; c->r[31] = b[1]; step(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
    ARG(0) <<= 16;
    if (c->r[5] != 0) {
        ARG(0) = c->r[16]; c->r[31] = b[2]; f_0886DDCC(c);
        frame_s0_out(c);
        return;
    }
    c->r[5] = (uint32_t)S8(c->r[16] + 77);
    *W(c->r[16] + 20) = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = c->r[16]; c->r[31] = b[3]; f_0886DDCC(c);
        frame_s0_out(c);
        return;
    }
    *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
    *W(c->r[16] + 96) = 0x20000;
    *W(c->r[16] + 100) = 0x80000;
    *W(c->r[16] + 104) = 0;
    *W(c->r[16] + 108) = 0xFFFFA000u;
    *B(0x092E1228u + 35) = 0x30;
    ARG(0) = c->r[16];
    c->r[5] = 0x53; c->r[31] = b[4]; f_0886B68C(c);
    ARG(0) = c->r[16]; c->r[31] = b[5]; f_0886DDCC(c);
    ARG(0) = c->r[16];
    c->r[5] = 9;
    c->r[6] = 8; c->r[31] = b[6]; f_0886E3CC(c);
    ARG(0) = *W(c->r[16] + 92);
    c->r[5] = 9;
    c->r[6] = 8; c->r[31] = b[7]; f_0886E3CC(c);
    frame_s0_out(c);
}

/* (fighter): the landing bounce with the step 0x08993064. */
SFA_FUNC(089928B8, land_bounce_3064) {
    static const uint32_t b[8] = { 0x089928D8u, 0x089928E0u, 0x089928FCu, 0x08992918u,
                                   0x08992964u, 0x0899296Cu, 0x0899297Cu, 0x0899298Cu };
    land_bounce_at(c, f_08993064, b);
}

/* (fighter): the landing bounce with the step 0x08999370. */
SFA_FUNC(08998C08, land_bounce_9370) {
    static const uint32_t b[8] = { 0x08998C28u, 0x08998C30u, 0x08998C4Cu, 0x08998C68u,
                                   0x08998CB4u, 0x08998CBCu, 0x08998CCCu, 0x08998CDCu };
    land_bounce_at(c, f_08999370, b);
}

/* (obj): placed by its owner 0xC8 ahead (0xB8 facing left) with the word +8 of 0x08AA2F24. */
SFA_FUNC(089B3028, place_by_owner_c8_b8_2f24) {
    static const uint32_t b[2] = { 0x089B307Cu, 0x089B30DCu };
    place_by_owner_1330_at(c, 0xC8, 0xB8, 0x08AA2F24u + 8, b);
}

/* (obj): placed by its owner 0x80 ahead (0x100 facing left) with the word +12 of 0x08AA2F24. */
SFA_FUNC(089B3260, place_by_owner_80_100_2f24) {
    static const uint32_t b[2] = { 0x089B32B4u, 0x089B3314u };
    place_by_owner_1330_at(c, 0x80, 0x100, 0x08AA2F24u + 12, b);
}

/* (fighter): at +77 = 1 (cleared) with +123 = 1 a target from 0x088D4144 with its +135 clear becomes the
 * opponent (+92, its +125 cleared), +7 one up, 0x0886AAE8 (fighter, it, +224 + 0x6C0), 0x088616EC
 * (fighter, 0x22), 0x0886DDCC and 0x088D2E04 (fighter, 9); with none +123 cleared, and else +7 = 6. At
 * +77 = 2 +77, +123 and +594 are cleared. Then 0x088D3EC0 (s0 kept, 0x20 frame). */
SFA_FUNC(089B66D8, grab_target_4144_or_6) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    c->r[5] = 1;
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) == c->r[5]) {
        ARG(0) = (uint32_t)S8(c->r[16] + 123);
        *B(c->r[16] + 77) = 0;
        int got = 0;
        if (ARG(0) == c->r[5]) {
            ARG(0) = c->r[16]; c->r[31] = 0x089B670Cu; f_088D4144(c);
            ARG(0) = c->r[2];
            if (ARG(0) != 0) c->r[5] = (uint32_t)S8(ARG(0) + 135);
            if (ARG(0) != 0 && c->r[5] == 0) {
                got = 1;
                c->r[5] = *B(c->r[16] + 7);
                *W(c->r[16] + 92) = ARG(0);
                *B(c->r[16] + 7) = (uint8_t)(c->r[5] + 1);
                *B(ARG(0) + 125) = 0;
                c->r[5] = *W(c->r[16] + 92);
                c->r[6] = *W(c->r[16] + 224) + 0x6C0;
                ARG(0) = c->r[16]; c->r[31] = 0x089B6750u; f_0886AAE8(c);
                ARG(0) = c->r[16];
                c->r[5] = 0x22; c->r[31] = 0x089B675Cu; f_088616EC(c);
                ARG(0) = c->r[16]; c->r[31] = 0x089B6764u; f_0886DDCC(c);
                ARG(0) = c->r[16];
                c->r[5] = 9; c->r[31] = 0x089B6770u; f_088D2E04(c);
            } else {
                *B(c->r[16] + 123) = 0;
            }
        }
        if (!got) *B(c->r[16] + 7) = 6;
        ARG(0) = (uint32_t)S8(c->r[16] + 77);
    }
    c->r[5] = 2;
    if (ARG(0) == c->r[5]) {
        *B(c->r[16] + 77) = 0;
        *B(c->r[16] + 123) = 0;
        *B(c->r[16] + 594) = 0;
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089B67A4u; f_088D3EC0(c);
    frame_s0_out(c);
}

/* One of three: 0x088D3A64 (fighter, n), then 0x088D2E04 (fighter, m) when 0x08821368 has the masked
 * bits clear. */
static void pose_then_maybe_2e04_at(Cpu *c, uint32_t n, uint32_t mask, uint32_t m, const uint32_t *b) {
    ARG(0) = c->r[16];
    c->r[5] = n; c->r[31] = b[0]; f_088D3A64(c);
    c->r[31] = b[1]; f_08821368(c);
    int set = (c->r[2] & mask) != 0;
    ARG(0) = c->r[16];
    if (!set) { c->r[5] = m; c->r[31] = b[2]; f_088D2E04(c); }
}

/* (fighter): +7 one up, +235 = 1, +11 = +697, 0x08863114 and 0x0886CA2C (fighter, +194); then by its
 * side +194 the pose 0xC, 0xD or 0xE and, by chance (one in four for side 0, else one in two), the call
 * 0x088D2E04 with 0xA, 0x18 or 9 (s0 kept, 0x20 frame). */
SFA_FUNC(089C698C, start_pose_by_side_chance) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
    c->r[5] = 1;
    ARG(0) = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 235) = 1;
    *B(c->r[16] + 11) = (uint8_t)ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x089C69C0u; f_08863114(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; c->r[31] = 0x089C69CCu; f_0886CA2C(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    int32_t side = (int32_t)ARG(0);
    c->r[5] = side < 2;
    if (side == 0) {
        static const uint32_t b[3] = { 0x089C6A10u, 0x089C6A18u, 0x089C6A2Cu };
        pose_then_maybe_2e04_at(c, 0xC, 3, 0xA, b);
    } else if (side > 0) {
        ARG(0) = side < 3;
        if (side == 1) {
            static const uint32_t b[3] = { 0x089C6A40u, 0x089C6A48u, 0x089C6A5Cu };
            pose_then_maybe_2e04_at(c, 0xD, 1, 0x18, b);
        } else {
            ARG(0) = c->r[16];
            if (side == 2) {
                static const uint32_t b[3] = { 0x089C6A6Cu, 0x089C6A74u, 0x089C6A88u };
                pose_then_maybe_2e04_at(c, 0xE, 1, 9, b);
            }
        }
    }
    frame_s0_out(c);
}

void f_089ED490(Cpu *c); void f_089EDAC0(Cpu *c); void f_0886A6D4(Cpu *c);

/* (tail, s0 a request, s4 a bank number): bank s4 of the 0xA414-byte banks at 0x08D52380, with both its
 * data (+0) and size (+4) set, opened by 0x089ED490 (bank + 0xC, data, size) into +8 and each of its 128
 * 0x148-byte entries with a name (+20 of the entry) found in it by 0x089EDAC0 (entry + 0x1C, name, +8)
 * into the entry's +24; then the request's callback (+12, not 0 or -1) with its +16; r2 = 0 and the
 * caller's s0..s5 and ra back and its 0x30 frame gone. */
SFA_FUNC(089E2CA4, open_bank_a414_then_callback) {
    ARG(0) = 0xA414;
    { int64_t m = (int64_t)(int32_t)c->r[20] * (int32_t)ARG(0); c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32); }
    c->r[18] = 0x08D52380u;
    c->r[17] = c->lo;
    c->r[19] = c->r[17] + c->r[18];
    c->r[20] = *W(c->r[19] + 4);
    if (c->r[20] != 0) {
        ARG(0) = *W(c->r[19]);
        c->r[5] = ARG(0);
        if (ARG(0) != 0) {
            c->r[21] = c->r[17];
            ARG(0) = c->r[21] + c->r[18] + 0xC;
            c->r[6] = c->r[20]; c->r[31] = 0x089E2CE8u; f_089ED490(c);
            c->r[20] = c->r[18] + 0x1C;
            *W(c->r[19] + 8) = c->r[2];
            c->r[17] = 0;
            c->r[18] = c->r[21] + c->r[18];
            c->r[20] = c->r[21] + c->r[20];
            do {
                ARG(0) = *W(c->r[18] + 20);
                c->r[5] = ARG(0);
                if (ARG(0) != 0) {
                    c->r[6] = *W(c->r[19] + 8);
                    ARG(0) = c->r[20]; c->r[31] = 0x089E2D14u; f_089EDAC0(c);
                    *W(c->r[18] + 24) = c->r[2];
                }
                c->r[17] += 1;
                c->r[18] += 0x148;
                ARG(0) = (int32_t)c->r[17] < 128;
                c->r[20] += 0x148;
            } while (ARG(0) != 0);
        }
    }
    ARG(0) = *W(c->r[16] + 12);
    c->r[5] = 0xFFFFFFFFu;
    if (ARG(0) != 0) {
        int none = ARG(0) == c->r[5];
        c->r[5] = ARG(0);
        if (!none) {
            ARG(0) = *W(c->r[16] + 16);
            c->r[31] = 0x089E2E00u; rt_call_indirect(c, c->r[5]);
        }
    }
    c->r[2] = 0;
    for (int k = 0; k < 6; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 40);
    c->r[29] += 0x30;
}

/* (obj, other): +4 one up; its +47 cleared while +904 of 0x09517A78 is 0, 3 with the other's +79 set,
 * else at +904 = 2 it is 2 and the pad for the side picked by bit 0 of +53 (0x09517A28 from 0x092E3EA0,
 * else 0x09517A50 from 0x092E4338) takes its +338 (+3), +386 (+6) and +376 (+9) with +0 cleared, and else
 * 0; then 3 unless +906 is set (not -1). */
SFA_FUNC(08837E78, pick_47_by_904_pad) {
    *H(ARG(0) + 4) = (uint16_t)(*H(ARG(0) + 4) + 1);
    c->r[7] = 0x09517A78u;
    c->r[8] = (uint32_t)S8(c->r[7] + 904);
    c->r[6] = 3;
    if (c->r[8] == 0) {
        *B(ARG(0) + 47) = 0;
    } else {
        c->r[5] = (uint32_t)S8(c->r[5] + 79);
        if (c->r[5] != 0) {
            *B(ARG(0) + 47) = 3;
        } else {
            c->r[5] = 2;
            if (c->r[8] != c->r[5]) {
                *B(ARG(0) + 47) = 0;
            } else {
                c->r[8] = (uint32_t)S8(ARG(0) + 53);
                *B(ARG(0) + 47) = 2;
                c->r[5] = c->r[8] & 1;
                if (c->r[5] != 0) { c->r[9] = 0x092E3EA0u; c->r[8] = 0x09517A28u; }
                else { c->r[9] = 0x092E4338u; c->r[8] = 0x09517A50u; }
                *B(c->r[8] + 3) = (uint8_t)S8(c->r[9] + 338);
                *B(c->r[8] + 6) = (uint8_t)S8(c->r[9] + 386);
                c->r[5] = (uint32_t)S8(c->r[9] + 376);
                *B(c->r[8]) = 0;
                *B(c->r[8] + 9) = (uint8_t)c->r[5];
            }
        }
    }
    c->r[9] = (uint32_t)S8(ARG(0) + 47);
    if (c->r[9] == c->r[6]) return;
    c->r[5] = (uint32_t)S8(c->r[7] + 906);
    c->r[7] = 0xFFFFFFFFu;
    if (c->r[5] != c->r[7]) return;
    *B(ARG(0) + 47) = 3;
}

/* (_, list): r2 = how many steps the list's level (+5 + its row +2 + 1) moves on while the value of
 * row's word (+12) is at least the threshold for the level (the table 0x08A11E0C, 0x08A11E88 or
 * 0x08A11F04 for row 0, 1 or else), stopping at level 0x1F or when the count +4 would reach 0x1F;
 * 0 when that count is already 0x1F. */
SFA_FUNC(088394E8, level_up_by_threshold) {
    c->r[9] = (uint32_t)S8(c->r[5] + 2);
    c->r[7] = *B(c->r[5] + 4);
    c->r[2] = 0;
    c->r[8] = 0x1F;
    c->r[9] += 1;
    if (c->r[7] == c->r[8]) { c->r[2] = 0; return; }
    ARG(0) = c->r[5];
    c->r[6] = c->r[9] + ARG(0);
    c->r[5] = *B(c->r[6] + 5);
    c->r[10] = c->r[9] << 2;
    ARG(0) = *W(ARG(0) + c->r[10] + 12);
    c->r[5] <<= 2;
    if (c->r[9] == 0) c->r[9] = 0x08A11E0Cu;
    else {
        int one = c->r[9] == 1;
        c->r[10] = 1;
        c->r[9] = one ? 0x08A11E88u : 0x08A11F04u;
    }
    c->r[9] += c->r[5];
    c->r[5] = ARG(0) < *W(c->r[9]);
    if (c->r[5] != 0) return;
    c->r[5] = *B(c->r[6] + 5);
    for (;;) {
        c->r[2] += 1;
        c->r[5] += 1;
        *B(c->r[6] + 5) = (uint8_t)c->r[5];
        c->r[5] &= 0xFF;
        c->r[9] += 4;
        if (c->r[5] == c->r[8]) return;
        c->r[7] += 1;
        if (c->r[7] == c->r[8]) return;
        c->r[5] = ARG(0) < *W(c->r[9]);
        if (c->r[5] != 0) return;
        c->r[5] = *B(c->r[6] + 5);
    }
}

/* (fighter, script): +482 and +483 = 2, step 1.0.3.7 (+4..+7), +490, +492 and +494 the script's three
 * halves; with +251 clear, +366 at least 72 and +386 = 1 the move +492 (+496, +497 its +493) runs from
 * the list at 0x08A2256C by half of it (fighter, the script's rest) with +693 = 1; else +492 and +693
 * cleared (0x20 frame). */
SFA_FUNC(088785F4, start_script_256c) {
    c->r[29] -= 0x20;
    *B(ARG(0) + 483) = 2;
    *B(ARG(0) + 482) = 2;
    *B(ARG(0) + 4) = 1;
    *B(ARG(0) + 5) = 0;
    *B(ARG(0) + 6) = 3;
    *B(ARG(0) + 7) = 7;
    *H(ARG(0) + 490) = *H(c->r[5]);
    *H(ARG(0) + 492) = *H(c->r[5] + 2);
    c->r[6] = (uint32_t)S16(c->r[5] + 4);
    c->r[5] += 4;
    c->r[7] = (uint32_t)S8(ARG(0) + 251);
    c->r[2] = c->r[5] + 2;
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 494) = (uint16_t)c->r[6];
    int go = 0;
    if (c->r[7] == 0) {
        c->r[5] = (int32_t)S16(ARG(0) + 366) < 72;
        if (c->r[5] == 0) {
            c->r[6] = (uint32_t)S8(ARG(0) + 386);
            c->r[5] = 1;
            go = c->r[6] == c->r[5];
        }
    }
    if (!go) {
        *B(ARG(0) + 492) = 0;
        *B(ARG(0) + 693) = 0;
        frame_out(c);
        return;
    }
    c->r[6] = (uint32_t)S8(ARG(0) + 492);
    c->r[7] = (uint32_t)S8(ARG(0) + 493);
    *B(ARG(0) + 693) = 1;
    *B(ARG(0) + 497) = (uint8_t)c->r[7];
    c->r[5] = (uint32_t)((int32_t)c->r[6] >> 1);
    *B(ARG(0) + 496) = (uint8_t)c->r[6];
    c->r[6] = *W((c->r[5] << 2) + 0x08A2256Cu);
    c->r[5] = c->r[2];
    c->r[31] = 0x088786A4u; rt_call_indirect(c, c->r[6]);
    frame_out(c);
}

/* Two copies: the object's (a0) +98 one up and, until it reaches the limit, +136 down by the step
 * (cleared below zero, left alone at exactly zero); with +136 at zero +128 one up. */
static void fade_136_by_98_at(Cpu *c, uint32_t limit, uint32_t step) {
    c->r[5] = *H(ARG(0) + 98);
    if ((int32_t)c->r[5] < (int32_t)limit) {
        c->r[5] = *B(ARG(0) + 136) - step;
        if ((int32_t)c->r[5] > 0) *B(ARG(0) + 136) = (uint8_t)c->r[5];
        if ((int32_t)c->r[5] < 0) *B(ARG(0) + 136) = 0;
    }
    c->r[5] = *B(ARG(0) + 136);
    if (c->r[5] != 0) return;
    *B(ARG(0) + 128) = (uint8_t)(*B(ARG(0) + 128) + 1);
}

/* (obj, n): below 17 +55 = 7 and the fade by 18 until +98 reaches 21; at 17 +55 and +56 = 7 and the
 * fade by 3 until +98 reaches 256; +98 one up first either way. */
SFA_FUNC(088B2CC0, fade_136_by_n) {
    c->r[6] = (int32_t)c->r[5] < 17;
    int n17 = (int32_t)c->r[5] < 18;
    c->r[5] = n17;
    if (c->r[6] != 0) {
        *H(ARG(0) + 98) = (uint16_t)(*H(ARG(0) + 98) + 1);
        c->r[6] = 7;
        *B(ARG(0) + 55) = 7;
        fade_136_by_98_at(c, 21, 18);
    } else if (n17) {
        c->r[6] = 7;
        *H(ARG(0) + 98) = (uint16_t)(*H(ARG(0) + 98) + 1);
        *B(ARG(0) + 56) = 7;
        *B(ARG(0) + 55) = 7;
        fade_136_by_98_at(c, 256, 3);
    }
}

/* (fighter): until bit 7 of +75 is set 0x08861848; then +7 = 2 and with 0x0886A6D4 (fighter, 0x6B)
 * failing +7 = 3 and 0x088616EC (fighter, 0x2A); else it turns (+11) when +373 is set and it is left of
 * the layer 0x092E88A0's x + 0xC0 (from facing right), or by bit 0 of +752, +240 = 0xB4, +82 cleared and
 * 0x088616EC (fighter, 0) (s0 kept, 0x20 frame). */
SFA_FUNC(088F53CC, turn_by_373_or_752) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] >= 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x088F5498u; f_08861848(c);
        frame_s0_out(c);
        return;
    }
    *B(c->r[16] + 7) = 2;
    ARG(0) = c->r[16];
    c->r[5] = 0x6B; c->r[31] = 0x088F53F8u; f_0886A6D4(c);
    if (c->r[2] == 0) {
        *B(c->r[16] + 7) = 3;
        ARG(0) = c->r[16];
        c->r[5] = 0x2A; c->r[31] = 0x088F5410u; f_088616EC(c);
        frame_s0_out(c);
        return;
    }
    int turn;
    if (S8(c->r[16] + 373) != 0) {
        *B(c->r[16] + 11) = 0;
        c->r[5] = (uint32_t)S16(0x092E88A0u + 18) + 0xC0;
        turn = (int32_t)S16(c->r[16] + 18) < (int32_t)c->r[5];
    } else {
        turn = (*H(c->r[16] + 752) & 1) != 0;
    }
    if (turn) *B(c->r[16] + 11) = (uint8_t)(*B(c->r[16] + 11) ^ 1);
    *H(c->r[16] + 240) = 0xB4;
    *H(c->r[16] + 82) = 0;
    ARG(0) = c->r[16];
    c->r[5] = 0; c->r[31] = 0x088F5488u; f_088616EC(c);
    frame_s0_out(c);
}

void f_0887C65C(Cpu *c); void f_0887FC70(Cpu *c); void f_089049E4(Cpu *c); void f_0887C614(Cpu *c);
void f_0886469C(Cpu *c); void f_0886AE04(Cpu *c);

/* (fighter): 0x08861848; a negative +77 gives +7 = 2, +237 cleared and +573 from the byte list at
 * 0x08A497D4 by its side (+194, or 3 with +81 set); a positive one, after +237 is set to 1 or -1 by +81
 * the first time (with 0x0887C65C), the offset pair for +77 - 1 at 0x08A497D8 by 0x0887FC70 and +77
 * cleared (s0 kept, 0x20 frame). */
SFA_FUNC(088F982C, step_77_offset_97d8) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); c->r[31] = 0x088F9840u; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if ((int32_t)ARG(0) < 0) {
        *B(c->r[16] + 7) = 2;
        *B(c->r[16] + 237) = 0;
        c->r[5] = (uint32_t)S8(c->r[16] + 81);
        ARG(0) = c->r[5] == 0 ? (uint32_t)S8(c->r[16] + 194) : 3;
        c->r[5] = 0x08A497D4u;
        *B(c->r[16] + 573) = (uint8_t)S8(ARG(0) + c->r[5]);
        frame_s0_out(c);
        return;
    }
    if ((int32_t)ARG(0) <= 0) { frame_s0_out(c); return; }
    c->r[5] = (uint32_t)S8(c->r[16] + 237);
    ARG(0) -= 1;
    if (c->r[5] == 0) {
        c->r[5] = (uint32_t)S8(c->r[16] + 81);
        *B(c->r[16] + 237) = c->r[5] != 0 ? 1 : 0xFF;
        ARG(0) = c->r[16]; c->r[31] = 0x088F98B0u; f_0887C65C(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 77) - 1;
    }
    uint32_t p = (ARG(0) << 2) + 0x08A497D8u;
    c->r[5] = (uint32_t)S16(p);
    c->r[6] = (uint32_t)S16(p + 2);
    *B(c->r[16] + 77) = 0;
    ARG(0) = c->r[16]; c->r[31] = 0x088F98F0u; f_0887FC70(c);
    frame_s0_out(c);
}

/* (fighter): with 0x089049E4 negative and y at the floor +132 it lands: +7 = 9, turned (+11), y the
 * floor with +20 and +73 cleared, 0x0887C614 and 0x088616EC (fighter, 0x2C); else until bit 7 of +75 is
 * set 0x08861848, then the count +0x334 one down and at zero +7 one up and the move 0x2B, else the move
 * +194 * 2 + 0x26 (s0 kept, 0x20 frame). */
SFA_FUNC(0890319C, land_or_count_334) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); c->r[31] = 0x089031B0u; f_089049E4(c);
    if ((int32_t)c->r[2] < 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        if ((int32_t)ARG(0) >= (int32_t)c->r[5]) {
            c->r[5] = *B(c->r[16] + 11) ^ 1;
            c->r[6] = 9;
            *B(c->r[16] + 7) = 9;
            *B(c->r[16] + 11) = (uint8_t)c->r[5];
            c->r[5] = 0;
            *H(c->r[16] + 22) = (uint16_t)ARG(0);
            *B(c->r[16] + 73) = 0;
            *H(c->r[16] + 20) = 0;
            ARG(0) = c->r[16]; c->r[31] = 0x089031FCu; f_0887C614(c);
            ARG(0) = c->r[16];
            c->r[5] = 0x2C; c->r[31] = 0x08903208u; f_088616EC(c);
            frame_s0_out(c);
            return;
        }
    }
    int done = S8(c->r[16] + 75) >= 0;
    ARG(0) = c->r[16] + 0x334;
    if (done) {
        ARG(0) = c->r[16]; c->r[31] = 0x08903274u; f_08861848(c);
        frame_s0_out(c);
        return;
    }
    c->r[5] = *B(ARG(0)) - 1;
    *B(ARG(0)) = (uint8_t)c->r[5];
    ARG(0) = c->r[5] & 0xFF;
    if (ARG(0) != 0) {
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        ARG(0) = c->r[16];
        c->r[5] = ((c->r[5] << 1) + 0x26) & 0xFFFF; c->r[31] = 0x08903264u; f_088616EC(c);
    } else {
        ARG(0) = c->r[16];
        *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
        c->r[5] = 0x2B; c->r[31] = 0x08903248u; f_088616EC(c);
    }
    frame_s0_out(c);
}

/* Two copies: the fighter (a0): 0x0886469C when 0x08862004 holds; until bit 7 of +75 is set
 * 0x08861848; then the special 0x0886AE04 (fighter, n), failing with +7 one up (and +82 cleared when
 * asked) and the fail move; else it faces (+11) away from the 0x08821330 object when beyond its x + 0xC0
 * (with +373 set), or by bits 0..1 of +362 (bit 1 clear faces right), +7 = 3 and the move (s0 kept, 0x20
 * frame). */
static void special_ae04_face_at(Cpu *c, uint32_t n, uint32_t fail, int clear82, uint32_t move,
                                 const uint32_t *b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); c->r[31] = b[0]; f_08862004(c);
    if (c->r[2] != 0) {
        ARG(0) = c->r[16]; c->r[31] = b[1]; f_0886469C(c);
        frame_s0_out(c);
        return;
    }
    int go = S8(c->r[16] + 75) < 0;
    ARG(0) = c->r[16];
    if (!go) { c->r[31] = b[2]; f_08861848(c); frame_s0_out(c); return; }
    c->r[5] = n; c->r[31] = b[3]; f_0886AE04(c);
    if (c->r[2] == 0) {
        if (clear82) *H(c->r[16] + 82) = 0;
        c->r[5] = *B(c->r[16] + 7) + 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        ARG(0) = c->r[16];
        c->r[5] = fail; c->r[31] = b[4]; f_088616EC(c);
        frame_s0_out(c);
        return;
    }
    if (S8(c->r[16] + 373) != 0) {
        ARG(0) = c->r[16]; c->r[31] = b[5]; f_08821330(c);
        if (!clear82) *B(c->r[16] + 11) = 0;
        c->r[5] = (uint32_t)S16(c->r[16] + 18);
        int beyond = (int32_t)((uint32_t)S16(c->r[2] + 18) + 0xC0) < (int32_t)c->r[5];
        *B(c->r[16] + 11) = beyond ? 1 : 0;
    } else {
        ARG(0) = *H(c->r[16] + 362);
        c->r[5] = ARG(0) & 3;
        if (c->r[5] != 0) *B(c->r[16] + 11) = (ARG(0) & 2) == 0 ? 1 : 0;
    }
    *B(c->r[16] + 7) = 3;
    ARG(0) = c->r[16];
    c->r[5] = move; c->r[31] = b[6]; f_088616EC(c);
    frame_s0_out(c);
}

/* (fighter): the special 0x52 (fail 0x32 with +82 cleared, else 0x33). */
SFA_FUNC(0890C8B8, special_52_face_33) {
    static const uint32_t b[7] = { 0x0890C8CCu, 0x0890C8DCu, 0x0890C8F4u, 0x0890C904u,
                                   0x0890C928u, 0x0890C940u, 0x0890C99Cu };
    special_ae04_face_at(c, 0x52, 0x32, 1, 0x33, b);
}

/* (fighter): the special 0x5A (fail 0x46, else 0x47). */
SFA_FUNC(0891753C, special_5a_face_47) {
    static const uint32_t b[7] = { 0x08917550u, 0x08917560u, 0x08917578u, 0x08917588u,
                                   0x089175A8u, 0x089175C0u, 0x0891761Cu };
    special_ae04_face_at(c, 0x5A, 0x46, 0, 0x47, b);
}

/* (fighter): until bit 7 of +75 is set (or with no object) 0x08861848; then a new object 0x08822EAC
 * (0x29, 6) owned by it (+88, its +0x334 holding it) with its +14, +12, +13, +24, +38, +86 and +164; +82
 * cleared, +7 one up, +240 = 0x3C, 0x0887C408 (fighter, the opponent's +337, 0x2B) and 0x088616EC
 * (fighter, 1) (s0 kept, 0x20 frame). */
SFA_FUNC(0891BBD4, spawn_29_hold_334) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] >= 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x0891BBF4u; f_08861848(c);
        frame_s0_out(c);
        return;
    }
    ARG(0) = 0x29;
    c->r[5] = 6; c->r[31] = 0x0891BC08u; f_08822EAC(c);
    ARG(0) = c->r[2];
    if (ARG(0) == 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x0891BCA0u; f_08861848(c);
        frame_s0_out(c);
        return;
    }
    *B(ARG(0) + 14) = *B(c->r[16] + 14);
    *B(ARG(0) + 12) = *B(c->r[16] + 12);
    *B(ARG(0) + 13) = *B(c->r[16] + 13);
    *H(ARG(0) + 24) = *H(c->r[16] + 24);
    *W(ARG(0) + 88) = c->r[16];
    *H(ARG(0) + 38) = *H(c->r[16] + 38);
    *W(c->r[16] + 0x334) = ARG(0);
    *H(ARG(0) + 86) = *H(c->r[16] + 86);
    c->r[5] = *W(c->r[16] + 164);
    *W(ARG(0) + 164) = c->r[5];
    *H(c->r[16] + 82) = 0;
    *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
    *H(c->r[16] + 240) = 0x3C;
    c->r[5] = (uint32_t)S8(*W(c->r[16] + 92) + 337);
    ARG(0) = c->r[16];
    c->r[6] = 0x2B; c->r[31] = 0x0891BC84u; f_0887C408(c);
    ARG(0) = c->r[16];
    c->r[5] = 1; c->r[31] = 0x0891BC90u; f_088616EC(c);
    frame_s0_out(c);
}

/* (fighter): until bit 7 of +75 is set 0x08861848; then with 0x0886A6D4 (fighter, 0x48) failing +7 = 2
 * and the move 0x3F; else +7 = 3, 0x0886CA2C (fighter, 3), +240 = 0x64, +824 cleared and it faces
 * (+11) away from the 0x08821330 object when beyond its x + 0xC0 (with +373 set) or by bit 1 of +362
 * clear, then the move 2 (s0 kept, 0x20 frame). */
SFA_FUNC(08946A04, special_48_face_2) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] >= 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x08946AD8u; f_08861848(c);
        frame_s0_out(c);
        return;
    }
    ARG(0) = c->r[16];
    c->r[5] = 0x48; c->r[31] = 0x08946A28u; f_0886A6D4(c);
    if (c->r[2] == 0) {
        *B(c->r[16] + 7) = 2;
        ARG(0) = c->r[16];
        c->r[5] = 0x3F; c->r[31] = 0x08946A44u; f_088616EC(c);
        frame_s0_out(c);
        return;
    }
    *B(c->r[16] + 7) = 3;
    ARG(0) = c->r[16];
    c->r[5] = 3; c->r[31] = 0x08946A5Cu; f_0886CA2C(c);
    *H(c->r[16] + 240) = 0x64;
    *B(c->r[16] + 11) = 0;
    c->r[5] = (uint32_t)S8(c->r[16] + 373);
    *W(c->r[16] + 824) = 0;
    int face;
    if (c->r[5] != 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x08946A80u; f_08821330(c);
        c->r[5] = (uint32_t)S16(c->r[16] + 18);
        face = (int32_t)((uint32_t)S16(c->r[2] + 18) + 0xC0) < (int32_t)c->r[5];
    } else {
        face = (*H(c->r[16] + 362) & 2) == 0;
    }
    if (face) *B(c->r[16] + 11) = 1;
    ARG(0) = c->r[16];
    c->r[5] = 2; c->r[31] = 0x08946AC8u; f_088616EC(c);
    frame_s0_out(c);
}
