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
void f_0880B6CC(Cpu *c); void f_08813770(Cpu *c); void f_08814384(Cpu *c); void f_08816B74(Cpu *c);
void f_088179FC(Cpu *c); void f_08818BA4(Cpu *c); void f_0881A614(Cpu *c); void f_08821044(Cpu *c);
void f_08821384(Cpu *c); void f_08821424(Cpu *c); void f_088215C4(Cpu *c); void f_088219B0(Cpu *c);
void f_08821F58(Cpu *c); void f_08822EAC(Cpu *c); void f_08837690(Cpu *c); void f_08861674(Cpu *c);
void f_088616EC(Cpu *c); void f_08861848(Cpu *c); void f_08862004(Cpu *c); void f_08862210(Cpu *c);
void f_088629CC(Cpu *c); void f_088632C4(Cpu *c); void f_08863504(Cpu *c); void f_08863A50(Cpu *c);
void f_08866824(Cpu *c); void f_0886B68C(Cpu *c); void f_0886BF84(Cpu *c); void f_0886C8BC(Cpu *c);
void f_0886CA2C(Cpu *c); void f_0886DBE8(Cpu *c); void f_0886DDCC(Cpu *c); void f_0886E3CC(Cpu *c);
void f_0887C408(Cpu *c); void f_0887C4CC(Cpu *c); void f_0887C614(Cpu *c); void f_0887E560(Cpu *c);
void f_08887AFC(Cpu *c); void f_088C02F8(Cpu *c); void f_088C170C(Cpu *c); void f_088C34E0(Cpu *c);
void f_088F29A0(Cpu *c); void f_0892E30C(Cpu *c); void f_0892F294(Cpu *c); void f_089339BC(Cpu *c);
void f_08935C5C(Cpu *c); void f_08935DC0(Cpu *c); void f_08947BD0(Cpu *c); void f_0894C1E4(Cpu *c);
void f_0894CAB4(Cpu *c); void f_0894FDDC(Cpu *c); void f_089529CC(Cpu *c); void f_08957730(Cpu *c);
void f_08962950(Cpu *c); void f_089806C4(Cpu *c); void f_089CF024(Cpu *c); void f_089CF0A4(Cpu *c);
void f_089D8094(Cpu *c); void f_089D8C40(Cpu *c); void f_089DC488(Cpu *c); void f_089DC544(Cpu *c);
void f_089DC6EC(Cpu *c); void f_089DD3E0(Cpu *c); void f_089DD414(Cpu *c); void f_089DD4E0(Cpu *c);
void f_089DD690(Cpu *c); void f_089DD778(Cpu *c); void f_089DD860(Cpu *c);

/* (obj, counter): until the +119 count, step 0 goes to 1 (+82 cleared); at step 1 the +83 frame
 * count runs to n, then fn and the +82 step on (mod 8); at the count the state (+4) 2. */
static void step_cycle(Cpu *c, uint32_t n, void (*fn)(Cpu *), uint32_t bf) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 119) & 0xFF;
    c->r[5] = (uint32_t)S16(c->r[5] + 2);
    c->r[6] = (uint32_t)((int32_t)(c->r[6] << 16) >> 16);
    c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    int run = c->r[5] != 0;
    c->r[5] = 2;
    if (!run) *B(ARG(0) + 4) = (uint8_t)c->r[5];
    else {
        c->r[5] = *B(ARG(0) + 5);
        c->r[6] = 1;
        if (c->r[5] == 0) {
            c->r[5] += 1;
            *H(ARG(0) + 82) = 0;
            *B(ARG(0) + 5) = (uint8_t)c->r[5];
        } else {
            int one = c->r[5] == c->r[6];
            c->r[17] = ARG(0) + 0x52;
            if (one) {
                c->r[16] = c->r[17] + 1;
                c->r[5] = (uint32_t)S8(c->r[16]) + 1;
                c->r[6] = n;
                c->r[7] = c->r[5] << 24;
                *B(c->r[16]) = (uint8_t)c->r[5];
                c->r[5] = (uint32_t)((int32_t)c->r[7] >> 24);
                if (c->r[5] == c->r[6]) {
                    c->r[31] = bf; fn(c);
                    ARG(0) = ((uint32_t)S8(c->r[17]) + 1) & 7;
                    *B(c->r[17]) = (uint8_t)ARG(0);
                    *B(c->r[16]) = 0;
                }
            }
        }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (tail, s0 the cursor, s1 the menu, s2 the presses): with the bit set the page (+8 of the menu) val
 * and sound 0x38; the cursor's +40 from the 0x08A3E810 table at +45 * 3 + +46 when its 0x08A3E850
 * bit is in +16 (else -1); 0x08837690, 0x08887AFC and the end of frame; s0..s2 and ra restored. */
static void menu_bit_tail(Cpu *c, uint32_t mask, uint32_t val, uint32_t bs) {
    ARG(0) = c->r[18] & mask;
    int set = ARG(0) != 0;
    ARG(0) = val;
    if (set) {
        *H(c->r[17] + 8) = (uint16_t)ARG(0);
        ARG(0) = 0; c->r[5] = 0x38;
        c->r[6] = 0xC0; c->r[31] = bs; f_0887C4CC(c);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 45);
    c->r[5] = (uint32_t)S8(c->r[16] + 46);
    c->r[6] = ARG(0) + ARG(0);
    ARG(0) += c->r[6];
    ARG(0) += c->r[5];
    c->r[5] = 0x08A3E850u;
    c->r[6] = *W(c->r[16] + 16);
    c->r[5] = ARG(0) + c->r[5];
    c->r[5] = *B(c->r[5]);
    c->r[7] = 1;
    c->r[5] = c->r[7] << (c->r[5] & 31);
    c->r[5] = c->r[6] & c->r[5];
    int on = c->r[5] != 0;
    c->r[5] = 0x08A40000u;
    if (on) {
        ARG(0) += ARG(0);
        c->r[5] += 0xFFFFE810u;
        ARG(0) += c->r[5];
        ARG(0) = (uint32_t)S16(ARG(0));
        *H(c->r[16] + 40) = (uint16_t)ARG(0);
    } else {
        ARG(0) = 0xFFFFFFFFu;
        *H(c->r[16] + 40) = (uint16_t)ARG(0);
    }
    c->r[31] = 0x088D52E8u; f_08837690(c);
    c->r[31] = 0x088D52F0u; f_08887AFC(c);
    c->r[31] = 0x088D52F8u; f_0880B6CC(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (obj): 0x089D8094; its rise held at least 1/8 (with y step -1/128), and once falling the step (+5)
 * on, the parent's state (+4) 2, stopped with y step -0x700 and 0x089D8C40 (+136); while rising the
 * parent follows its position. */
SFA_FUNC(089D8220, rise_carry_parent) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 88);
    c->r[31] = 0x089D823Cu; f_089D8094(c);
    ARG(0) = *W(c->r[16] + 100);
    ARG(0) = (int32_t)ARG(0) < 8193;
    int low = ARG(0) != 0;
    ARG(0) = 0x2000;
    if (low) {
        c->r[5] = 0xFFFFFE00u;
        *W(c->r[16] + 100) = ARG(0);
        *W(c->r[16] + 108) = c->r[5];
    }
    ARG(0) = *W(c->r[16] + 100);
    if ((int32_t)ARG(0) >= 0) {
        ARG(0) = *W(c->r[16] + 16);
        *W(c->r[17] + 16) = ARG(0);
        ARG(0) = *W(c->r[16] + 20);
        *W(c->r[17] + 20) = ARG(0);
    } else {
        ARG(0) = *B(c->r[16] + 5);
        c->r[5] = 2;
        ARG(0) += 1;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
        *B(c->r[17] + 4) = (uint8_t)c->r[5];
        ARG(0) = (uint32_t)S8(c->r[16] + 136);
        *W(c->r[16] + 96) = 0;
        c->r[5] = 0xFFFFF900u;
        *W(c->r[16] + 100) = 0;
        ARG(0) <<= 24;
        *W(c->r[16] + 104) = c->r[5];
        c->r[5] = (uint32_t)((int32_t)ARG(0) >> 24) & 0xFFFF;
        ARG(0) = c->r[16]; c->r[31] = 0x089D82A0u; f_089D8C40(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj, counter): until the count, step 0 0x089DC544, step 1 0x089DC6EC (obj, counter); later, unless
 * +3 is 5, the state (+4) 2 once +75 is negative; 0x088219B0 and 0x088215C4; at the count state 2. */
SFA_FUNC(089DC634, until_step_c6ec) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 119) & 0xFF;
    c->r[7] = (uint32_t)S16(c->r[5] + 2);
    c->r[6] = (uint32_t)((int32_t)(c->r[6] << 16) >> 16);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[6] = (int32_t)c->r[7] < (int32_t)c->r[6];
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[5];
    if (c->r[6] != 0) {
        c->r[5] = *B(c->r[16] + 5);
        c->r[6] = 1;
        if (c->r[5] == 0) { c->r[5] = ARG(0); ARG(0) = c->r[16]; c->r[31] = 0x089DC67Cu; f_089DC544(c); }
        else {
            int one = c->r[5] == c->r[6];
            c->r[5] = ARG(0);
            if (one) { ARG(0) = c->r[16]; c->r[31] = 0x089DC694u; f_089DC6EC(c); }
            else {
                ARG(0) = *B(c->r[16] + 3);
                c->r[5] = 5;
                if (ARG(0) != c->r[5]) {
                    ARG(0) = (uint32_t)S8(c->r[16] + 75);
                    int pos = (int32_t)ARG(0) >= 0;
                    ARG(0) = 2;
                    if (!pos) *B(c->r[16] + 4) = (uint8_t)ARG(0);
                }
            }
        }
        ARG(0) = c->r[16]; c->r[31] = 0x089DC6C4u; f_088219B0(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089DC6CCu; f_088215C4(c);
    } else {
        ARG(0) = 2;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

SFA_FUNC(089DC9C8, step_cycle_d4e0) { step_cycle(c, 0xC, f_089DD4E0, 0x089DCA48u); }
SFA_FUNC(089DCA78, step_cycle_d690_14) { step_cycle(c, 0x14, f_089DD690, 0x089DCAF8u); }

/* (menu): at page step 1 (+8) the step cleared, the page (+6) on, the nine 0x81 effects
 * (0..4, 7..10) and from page 4 step 1 again; then 0x08837690, 0x08887AFC, 0x0881A614 and the end of
 * frame. */
SFA_FUNC(0883BCC0, page_effects_81) {
    c->r[29] -= 0x20;
    c->r[5] = *H(ARG(0) + 8);
    c->r[6] = 1;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == c->r[6]) {
        ARG(0) = *H(c->r[16] + 6);
        *H(c->r[16] + 8) = 0;
        ARG(0) += 1;
        *H(c->r[16] + 6) = (uint16_t)ARG(0);
        static const uint32_t ids[9] = { 0, 1, 2, 3, 4, 7, 8, 9, 10 };
        static const uint32_t rets[9] = { 0x0883BCF8u, 0x0883BD04u, 0x0883BD10u, 0x0883BD1Cu, 0x0883BD28u,
                                          0x0883BD34u, 0x0883BD40u, 0x0883BD4Cu, 0x0883BD58u };
        for (int i = 0; i < 9; i++) { ARG(0) = 0x81; c->r[5] = ids[i]; c->r[31] = rets[i]; f_08822EAC(c); }
        ARG(0) = *H(c->r[16] + 6);
        ARG(0) = (int32_t)ARG(0) < 4;
        int low = ARG(0) != 0;
        ARG(0) = 1;
        if (!low) *H(c->r[16] + 8) = (uint16_t)ARG(0);
    }
    c->r[31] = 0x0883BD74u; f_08837690(c);
    c->r[31] = 0x0883BD7Cu; f_08887AFC(c);
    c->r[31] = 0x0883BD84u; f_0881A614(c);
    c->r[31] = 0x0883BD8Cu; f_0880B6CC(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (side, slot): unless +93 is set, 0x08821F58, 0x08813770, 0x08814384, the round time (0x08E75B9C)
 * cleared, 0x08E75B9A and the side's +43 set, the slot readied (+4 2, +37 set) and the side's
 * fields cleared (+2 4). */
SFA_FUNC(088D1E78, side_ready_round) {
    c->r[29] -= 0x10;
    c->r[6] = (uint32_t)S8(ARG(0) + 93);
    *W(c->r[29] + 4) = c->r[17];
    c->r[17] = ARG(0);
    *W(c->r[29]) = c->r[16];
    *W(c->r[29] + 8) = c->r[31];
    c->r[16] = c->r[5];
    if (c->r[6] == 0) {
        c->r[31] = 0x088D1EA0u; f_08821F58(c);
        c->r[31] = 0x088D1EA8u; f_08813770(c);
        c->r[31] = 0x088D1EB0u; f_08814384(c);
        c->f[12] = 0;
        ARG(0) = 0x08E70000u;
        *W(ARG(0) + 23452) = c->f[12];
        ARG(0) = 1;
        c->r[5] = 0x08E70000u;
        *H(c->r[5] + 23450) = (uint16_t)ARG(0);
        *B(c->r[17] + 43) = (uint8_t)ARG(0);
        *B(c->r[16] + 6) = 0;
        c->r[5] = 2;
        *B(c->r[16] + 4) = (uint8_t)c->r[5];
        *B(c->r[17] + 72) = 0;
        *B(c->r[17] + 69) = 0;
        *B(c->r[17] + 125) = 0;
        *B(c->r[16] + 15) = 0;
        *B(c->r[16] + 81) = 0;
        *B(c->r[16] + 37) = (uint8_t)ARG(0);
        ARG(0) = 4;
        *H(c->r[17] + 2) = (uint16_t)ARG(0);
        *H(c->r[17] + 4) = 0;
        *H(c->r[17] + 6) = 0;
        *H(c->r[17] + 8) = 0;
        *H(c->r[17] + 22) = 0;
        *H(c->r[17] + 20) = 0;
        *H(c->r[17] + 18) = 0;
        *H(c->r[17] + 16) = 0;
    }
    c->r[16] = *W(c->r[29]);
    c->r[17] = *W(c->r[29] + 4);
    c->r[31] = *W(c->r[29] + 8);
    c->r[29] += 0x10;
}

SFA_FUNC(088D5080, menu_bit_tail_4) { menu_bit_tail(c, 4, 2, 0x088D50A0u); }
SFA_FUNC(088D50FC, menu_bit_tail_8a) { menu_bit_tail(c, 8, 1, 0x088D511Cu); }
SFA_FUNC(088D5178, menu_bit_tail_8b) { menu_bit_tail(c, 8, 2, 0x088D5198u); }
SFA_FUNC(088D51CC, menu_bit_tail_8c) { menu_bit_tail(c, 8, 2, 0x088D51ECu); }

/* (fighter): 1 when the round can go on (0x092E1235, 0x08E75936 and +824 clear) and a button
 * (+760 0x3F0) is held: facing from +697, the move from 0x0892E30C into +194 / +193, +192 from +752's
 * bit 2, +551 set; else 0 with +551 cleared. */
SFA_FUNC(0892DBC4, pick_by_press) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(0x092E1235u);
    c->r[6] = (uint32_t)S8(0x08E75936u);
    c->r[7] = *W(ARG(0) + 824);
    c->r[5] |= c->r[6];
    c->r[5] |= c->r[7];
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = *H(c->r[16] + 760) & 0x3F0;
        if (ARG(0) != 0) {
            c->r[5] = (uint32_t)S8(c->r[16] + 697);
            ARG(0) = c->r[16];
            *B(c->r[16] + 11) = (uint8_t)c->r[5];
            c->r[31] = 0x0892DC1Cu; f_0892E30C(c);
            ARG(0) = c->r[2] & 0xFF;
            *B(c->r[16] + 194) = (uint8_t)ARG(0);
            c->r[5] = (uint32_t)((int32_t)c->r[2] >> 8);
            ARG(0) = *H(c->r[16] + 752);
            *B(c->r[16] + 193) = (uint8_t)c->r[5];
            *B(c->r[16] + 192) = 0;
            ARG(0) &= 4;
            c->r[2] = 1;
            if (ARG(0) != 0) *B(c->r[16] + 192) = (uint8_t)c->r[2];
            *B(c->r[16] + 551) = (uint8_t)c->r[2];
            goto done;
        }
    }
    *B(c->r[16] + 551) = 0;
    c->r[2] = 0;
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): with 0x092E1252 set freed (state 2); step 0: once 0x0892F294 is set, step 1 at the floor
 * with +82 8, +74 set and 0x088219B0; step 1: the +82 timer then state 2; then 0x08821424. */
SFA_FUNC(0892F1D8, wait_land_free_b) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(0x092E1252u);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = 2;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
        goto done;
    }
    ARG(0) = *B(c->r[16] + 5);
    c->r[5] = 1;
    if (ARG(0) == 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x0892F218u; f_0892F294(c);
        if (c->r[2] != 0) {
            ARG(0) = *B(c->r[16] + 5);
            c->r[5] = (uint32_t)S16(c->r[16] + 132);
            ARG(0) += 1;
            *B(c->r[16] + 5) = (uint8_t)ARG(0);
            ARG(0) = 8;
            *H(c->r[16] + 22) = (uint16_t)c->r[5];
            c->r[5] = 1;
            *H(c->r[16] + 82) = (uint16_t)ARG(0);
            *B(c->r[16] + 74) = (uint8_t)c->r[5];
            ARG(0) = c->r[16]; c->r[31] = 0x0892F24Cu; f_088219B0(c);
        }
    } else if (ARG(0) == c->r[5]) {
        ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
        c->r[5] = ARG(0) << 16;
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
        ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
        int wait = (int32_t)ARG(0) >= 0;
        ARG(0) = 2;
        if (!wait) *B(c->r[16] + 4) = (uint8_t)ARG(0);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0892F284u; f_08821424(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): by +76: 1 airborne (y step -1/8), 2 down 48 and stopped, 3 0x08935C5C (0x08935DC0 after
 * the first state) until state 2; +76 cleared; then 0x089339BC. */
SFA_FUNC(08933AE8, by_76_39bc) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 76);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = (int32_t)ARG(0) < 2;
    if (ARG(0) == 0) goto call;
    {
        int low = c->r[5] != 0;
        c->r[5] = (int32_t)ARG(0) < 3;
        if (low) {
            int neg = (int32_t)ARG(0) <= 0;
            ARG(0) = 1;
            if (!neg) {
                *B(c->r[16] + 73) = (uint8_t)ARG(0);
                ARG(0) = 0xFFFFE000u;
                *W(c->r[16] + 100) = 0;
                *W(c->r[16] + 108) = ARG(0);
            }
            goto clear;
        }
        int two = c->r[5] != 0;
        ARG(0) = (int32_t)ARG(0) < 4;
        if (two) {
            ARG(0) = (uint32_t)S16(c->r[16] + 22);
            *W(c->r[16] + 108) = 0;
            ARG(0) += 0xFFFFFFD0u;
            *H(c->r[16] + 22) = (uint16_t)ARG(0);
            *W(c->r[16] + 100) = 0;
            goto clear;
        }
        if (ARG(0) == 0) { *B(c->r[16] + 76) = 0; goto call; }
        ARG(0) = *B(c->r[16] + 7);
        if (ARG(0) != 0) { ARG(0) = c->r[16]; c->r[31] = 0x08933B78u; f_08935DC0(c); }
        else { ARG(0) = c->r[16]; c->r[31] = 0x08933B68u; f_08935C5C(c); }
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 2;
        if (ARG(0) != c->r[5]) goto done;
    }
clear:
    *B(c->r[16] + 76) = 0;
call:
    ARG(0) = c->r[16]; c->r[31] = 0x08933B94u; f_089339BC(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): landed (0x08862004 set): state 6 at the floor, 0x092E124B +194 * 8 + 60, 0x0887E560,
 * 0x0886E3CC (8, 16) for itself and the owner, the 0x08A749FE sound, move 0xF, 0x0886B68C (+194 +
 * 0x59) and 0x0886DDCC; else 0x08947BD0. */
SFA_FUNC(08945084, land_e3cc_f) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08945098u; f_08862004(c);
    if (c->r[2] == 0) { ARG(0) = c->r[16]; c->r[31] = 0x089450A8u; f_08947BD0(c); }
    else {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = 6;
        c->r[6] = (uint32_t)S8(c->r[16] + 194);
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        ARG(0) <<= 16;
        *W(c->r[16] + 20) = ARG(0);
        ARG(0) = c->r[6] << 3;
        c->r[5] = 0x092E0000u;
        ARG(0) += 0x3C;
        c->r[5] += 0x1228;
        *B(c->r[5] + 35) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; c->r[31] = 0x089450E0u; f_0887E560(c);
        ARG(0) = c->r[16];
        c->r[5] = 8; c->r[6] = 0x10; c->r[31] = 0x089450F0u; f_0886E3CC(c);
        ARG(0) = *W(c->r[16] + 92);
        c->r[5] = 8; c->r[6] = 0x10; c->r[31] = 0x08945100u; f_0886E3CC(c);
        ARG(0) = 0x08A70000u;
        c->r[5] = (uint32_t)S8(c->r[16] + 337);
        ARG(0) += 0x49E4;
        c->r[6] = *H(ARG(0) + 26);
        ARG(0) = c->r[16]; c->r[31] = 0x08945118u; f_0887C408(c);
        ARG(0) = c->r[16];
        c->r[5] = 0xF; c->r[31] = 0x08945124u; f_088616EC(c);
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        ARG(0) = c->r[16];
        c->r[5] += 0x59; c->r[31] = 0x08945134u; f_0886B68C(c);
        ARG(0) = c->r[16]; c->r[31] = 0x0894513Cu; f_0886DDCC(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x0894C1E4, 0x0894CAB4; at the floor grounded, 0x0887C614, the state (+7) on and move
 * 0x82 (0x5F unless the round is stopped or 0x088632C4 is set); else 0x08861848. */
SFA_FUNC(0894B970, land_82_5f) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0894B984u; f_0894C1E4(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0894B98Cu; f_0894CAB4(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
    int above = c->r[5] != 0;
    ARG(0) <<= 16;
    if (above) { ARG(0) = c->r[16]; c->r[31] = 0x0894B9A8u; f_08861848(c); }
    else {
        *W(c->r[16] + 20) = ARG(0);
        *B(c->r[16] + 73) = 0;
        ARG(0) = c->r[16]; c->r[31] = 0x0894B9C0u; f_0887C614(c);
        ARG(0) = *B(c->r[16] + 7);
        c->r[6] = 0x08E70000u;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        c->r[5] = (uint32_t)S8(0x092E1235u);
        ARG(0) = (uint32_t)S8(0x092E1236u);
        c->r[6] += 0x5910;
        ARG(0) = c->r[5] | ARG(0);
        c->r[5] = (uint32_t)S8(c->r[6] + 38);
        ARG(0) |= c->r[5];
        int stop = ARG(0) != 0;
        ARG(0) = c->r[16];
        int big = 1;
        if (!stop) {
            c->r[31] = 0x0894BA00u; f_088632C4(c);
            big = c->r[2] != 0;
            ARG(0) = c->r[16];
        }
        if (big) { c->r[5] = 0x82; c->r[31] = 0x0894BA14u; f_088616EC(c); }
        else { c->r[5] = 0x5F; c->r[31] = 0x0894BA24u; f_088616EC(c); }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): unless +373 is set with +491 bit 3 (0x08962950), state 3 with +235 set, 0x08863A50,
 * 0x0886CA2C (+194) and 0x08861674 with 0x18 (0x12 airborne), +3 with +193, plus +194. */
SFA_FUNC(08962898, move_by_194_1674) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 373);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 491) & 8;
        if (ARG(0) != 0) { ARG(0) = c->r[16]; c->r[31] = 0x08962900u; f_08962950(c); goto done; }
    }
    ARG(0) = 3;
    c->r[5] = 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 235) = (uint8_t)c->r[5];
    ARG(0) = c->r[16]; c->r[31] = 0x089628D8u; f_08863A50(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; c->r[31] = 0x089628E4u; f_0886CA2C(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 78);
    c->r[5] = 0x18;
    if (ARG(0) == 0) c->r[5] = 0x12;
    c->r[6] = (uint32_t)S8(c->r[16] + 193);
    ARG(0) = c->r[5];
    if (c->r[6] != 0) ARG(0) = (c->r[5] + 3) & 0xFFFF;
    c->r[6] = (uint32_t)S8(c->r[16] + 194);
    c->r[5] = ARG(0) + c->r[6];
    ARG(0) = c->r[16];
    c->r[5] &= 0xFFFF; c->r[31] = 0x08962940u; f_08861674(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): unless the round is stopped (0x092E124D / 0x092E1276), it ends (state on, +0 2) when its
 * parent's +539 is set or, with +75's top bit, once its +78 count wraps; else 0x089806C4; then
 * 0x08821424. */
SFA_FUNC(08980608, end_or_06c4) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S8(0x092E124Du);
    c->r[5] = (uint32_t)S8(0x092E1276u);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = c->r[6] | c->r[5];
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = *W(c->r[16] + 88);
    if (c->r[5] == 0) {
        ARG(0) = (uint32_t)S8(ARG(0) + 539);
        int end = ARG(0) != 0;
        if (!end) {
            ARG(0) = (uint32_t)S8(c->r[16] + 75) & 0x80;
            if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = 0x089806ACu; f_089806C4(c); goto free; }
            ARG(0) = (uint32_t)S8(c->r[16] + 78) - 1;
            *B(c->r[16] + 78) = (uint8_t)ARG(0);
            ARG(0) &= 0x80;
            if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = 0x0898069Cu; f_089806C4(c); goto free; }
        }
        ARG(0) = *B(c->r[16] + 4);
        c->r[5] = 2;
        ARG(0) += 1;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
        *B(c->r[16]) = (uint8_t)c->r[5];
    }
free:
    ARG(0) = c->r[16]; c->r[31] = 0x089806B4u; f_08821424(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj, arg): the state (+4) on, +38 / +14 cleared, 0x089DD3E0, 0x089DD414 (+116); with +3 14 and
 * +137 set the character (+86) from the side matching +73 and +164 1; then 0x089DC488 (obj, arg). */
SFA_FUNC(089DC244, setup_char_c488) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = ARG(0);
    ARG(0) = *B(c->r[17] + 4) + 1;
    *B(c->r[17] + 4) = (uint8_t)ARG(0);
    *H(c->r[17] + 38) = 0;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = c->r[5];
    *B(c->r[17] + 14) = 0;
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[17]; c->r[31] = 0x089DC278u; f_089DD3E0(c);
    c->r[5] = *B(c->r[17] + 116);
    ARG(0) = c->r[17]; c->r[31] = 0x089DC284u; f_089DD414(c);
    ARG(0) = *B(c->r[17] + 3);
    c->r[5] = 0xE;
    int fourteen = ARG(0) == c->r[5];
    ARG(0) = c->r[17];
    if (fourteen) {
        ARG(0) = (uint32_t)S8(c->r[17] + 137);
        int set = ARG(0) != 0;
        ARG(0) = c->r[17];
        if (set) {
            c->r[5] = (uint32_t)S8(c->r[17] + 73);
            ARG(0) = 0x092E3EA0u;
            c->r[6] = (uint32_t)S8(ARG(0) + 338);
            if (c->r[5] != c->r[6]) ARG(0) = 0x092E4338u;
            ARG(0) = *H(ARG(0) + 86);
            *H(c->r[17] + 86) = (uint16_t)ARG(0);
            ARG(0) = 1;
            *W(c->r[17] + 164) = ARG(0);
            ARG(0) = c->r[17];
        }
    }
    c->r[5] = c->r[16]; c->r[31] = 0x089DC2E4u; f_089DC488(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj): 0x08821044, +78 3, 0x089CF024, 0x089CF0A4; landed the step (+5) on; airborne it shakes by 8
 * (both axes with +3 set) by 0x08E75930's low bit. */
SFA_FUNC(089DC578, shake_or_land) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089DC58Cu; f_08821044(c);
    ARG(0) = 3;
    *B(c->r[16] + 78) = (uint8_t)ARG(0);
    ARG(0) = c->r[16]; c->r[31] = 0x089DC59Cu; f_089CF024(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089DC5A4u; f_089CF0A4(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 78);
    int land = ARG(0) == 0;
    ARG(0) = 0x08E70000u;
    if (land) {
        ARG(0) = *B(c->r[16] + 5) + 1;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
    } else {
        c->r[6] = *B(c->r[16] + 3);
        ARG(0) += 0x5910;
        c->r[5] = *B(ARG(0) + 32);
        ARG(0) = (uint32_t)S16(c->r[16] + 22);
        int both = c->r[6] != 0;
        c->r[5] &= 1;
        if (both) {
            c->r[6] = c->r[5];
            c->r[5] = (uint32_t)S16(c->r[16] + 18);
            if (c->r[6] != 0) { c->r[5] += 0xFFFFFFF8u; ARG(0) += 0xFFFFFFF8u; }
            else { c->r[5] += 8; ARG(0) += 8; }
            *H(c->r[16] + 18) = (uint16_t)c->r[5];
            *H(c->r[16] + 22) = (uint16_t)ARG(0);
        } else {
            if (c->r[5] == 0) ARG(0) += 8;
            else ARG(0) += 0xFFFFFFF8u;
            *H(c->r[16] + 22) = (uint16_t)ARG(0);
        }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

SFA_FUNC(089DCB28, step_cycle_d690_c) { step_cycle(c, 0xC, f_089DD690, 0x089DCBA8u); }
SFA_FUNC(089DCE4C, step_cycle_d778) { step_cycle(c, 0x10, f_089DD778, 0x089DCECCu); }
SFA_FUNC(089DCEFC, step_cycle_d860) { step_cycle(c, 0x1E, f_089DD860, 0x089DCF7Cu); }

/* (dst, src): each character of the src text mapped through fn into the table (a space where it
 * has none). */
static void text_map(Cpu *c, void (*fn)(Cpu *), uint32_t bf, uint32_t table) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = ARG(0);
    ARG(0) = (uint32_t)S8(c->r[5]);
    *W(c->r[29] + 32) = c->r[20];
    c->r[20] = 0;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[19];
    *W(c->r[29] + 36) = c->r[31];
    c->r[16] = c->r[5];
    if (ARG(0) != 0) {
        c->r[19] = table;
        c->r[18] = 0x20;
        do {
            ARG(0) &= 0xFF; c->r[31] = bf; fn(c);
            c->r[5] = (uint32_t)((int32_t)(c->r[2] << 16) >> 16);
            int none = (int32_t)c->r[5] < 0;
            ARG(0) = c->r[17] + 1;
            if (!none) {
                c->r[5] += c->r[19];
                c->r[5] = *B(c->r[5]);
                *B(c->r[17]) = (uint8_t)c->r[5];
            } else *B(c->r[17]) = (uint8_t)c->r[18];
            c->r[17] = ARG(0);
            ARG(0) = c->r[20] + 1;
            c->r[20] = (uint32_t)((int32_t)(ARG(0) << 16) >> 16);
            ARG(0) = c->r[16] + c->r[20];
            ARG(0) = (uint32_t)S8(ARG(0));
        } while (ARG(0) != 0);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[19] = *W(c->r[29] + 28);
    c->r[20] = *W(c->r[29] + 32);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}

/* (task): by 0x08818BA4: -1 step 0; 1 with +9 not negative: without 0x088179FC (0) step 1 with +4
 * 0x13, else without 0x08816B74 (0, 2) step 1 with +4 0x35; negative +9 step 0. */
SFA_FUNC(08818A94, io_check_step) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08818AACu; f_08818BA4(c);
    ARG(0) = c->r[2];
    c->r[5] = 0xFFFFFFFFu;
    int fail = ARG(0) == c->r[5];
    c->r[17] = 1;
    if (fail) { *B(c->r[16] + 2) = 0; goto done; }
    if (ARG(0) != c->r[17]) goto done;
    ARG(0) = (uint32_t)S8(c->r[16] + 9);
    if ((int32_t)ARG(0) < 0) { *B(c->r[16] + 2) = 0; goto done; }
    ARG(0) = 0; c->r[31] = 0x08818AFCu; f_088179FC(c);
    {
        int none = c->r[2] == 0;
        ARG(0) = 0x13;
        if (none) { *B(c->r[16] + 2) = (uint8_t)c->r[17]; *B(c->r[16] + 4) = (uint8_t)ARG(0); goto done; }
    }
    ARG(0) = 0;
    c->r[5] = 2; c->r[31] = 0x08818B10u; f_08816B74(c);
    {
        int none = c->r[2] == 0;
        ARG(0) = 0x35;
        if (none) { *B(c->r[16] + 2) = (uint8_t)c->r[17]; *B(c->r[16] + 4) = (uint8_t)ARG(0); }
    }
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): +16 0xFD000000; when its partner (+1168) has +112 negative it takes the partner's
 * facing (+11 & 1), the partner's +373 set, its own cleared and +6 on; else 0x08866824 (1) set goes
 * to 0x08862210, otherwise +1 cleared and 0x088629CC (round stopped) or 0x08863504 (0x088632C4 set)
 * with +772 9. */
SFA_FUNC(08861300, partner_or_2210) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *W(c->r[16] + 1168);
    c->r[5] = 0xFD000000u;
    *W(c->r[16] + 16) = c->r[5];
    c->r[5] = (uint32_t)S16(ARG(0) + 112);
    *W(c->r[29] + 20) = c->r[31];
    if ((int32_t)c->r[5] < 0) {
        c->r[5] = *B(ARG(0) + 11) & 1;
        c->r[6] = 1;
        *B(c->r[16] + 11) = (uint8_t)c->r[5];
        *B(ARG(0) + 373) = (uint8_t)c->r[6];
        ARG(0) = *B(c->r[16] + 6);
        *B(c->r[16] + 373) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 6) = (uint8_t)ARG(0);
        goto done;
    }
    ARG(0) = c->r[16];
    c->r[5] = 1; c->r[31] = 0x08861358u; f_08866824(c);
    {
        int set = c->r[2] != 0;
        ARG(0) = 0x092E0000u;
        if (set) { ARG(0) = c->r[16]; c->r[31] = 0x08861368u; f_08862210(c); goto done; }
    }
    *B(c->r[16] + 1) = 0;
    ARG(0) = (uint32_t)S8(ARG(0) + 0x1228 + 13);
    if (ARG(0) != 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x0886138Cu; f_088629CC(c);
        ARG(0) = 9;
        *B(c->r[16] + 772) = (uint8_t)ARG(0);
    } else {
        ARG(0) = c->r[16]; c->r[31] = 0x088613A0u; f_088632C4(c);
        if (c->r[2] != 0) {
            ARG(0) = c->r[16]; c->r[31] = 0x088613B0u; f_08863504(c);
            ARG(0) = 9;
            *B(c->r[16] + 772) = (uint8_t)ARG(0);
        }
    }
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

SFA_FUNC(088C033C, text_map_b39c) { text_map(c, f_088C02F8, 0x088C0380u, 0x08A3B39Cu); }
SFA_FUNC(088C1750, text_map_b64c) { text_map(c, f_088C170C, 0x088C1794u, 0x08A3B64Cu); }
SFA_FUNC(088C3524, text_map_c0a4) { text_map(c, f_088C34E0, 0x088C3568u, 0x08A3C0A4u); }

/* (fighter): unless +373 is set with +491 bit 3 (0x088F29A0), state 3 with +235 set and +192 2,
 * 0x08863A50, 0x0886CA2C (+194) and 0x08861674 with 0x12 (0x18 airborne), +3 with +193, plus +194. */
SFA_FUNC(088F28E4, move_by_194_1674_b) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 373);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 491) & 8;
        if (ARG(0) != 0) { ARG(0) = c->r[16]; c->r[31] = 0x088F2954u; f_088F29A0(c); goto done; }
    }
    ARG(0) = 3;
    c->r[5] = 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = 2;
    *B(c->r[16] + 235) = (uint8_t)c->r[5];
    *B(c->r[16] + 192) = (uint8_t)ARG(0);
    ARG(0) = c->r[16]; c->r[31] = 0x088F292Cu; f_08863A50(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; c->r[31] = 0x088F2938u; f_0886CA2C(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 78);
    c->r[5] = 0x12;
    if (ARG(0) != 0) c->r[5] = 0x18;
    c->r[6] = (uint32_t)S8(c->r[16] + 193);
    ARG(0) = c->r[5];
    if (c->r[6] != 0) ARG(0) = c->r[5] + 3;
    c->r[6] = (uint32_t)S8(c->r[16] + 194);
    c->r[5] = ARG(0) + c->r[6];
    ARG(0) = c->r[16];
    c->r[5] &= 0xFFFF; c->r[31] = 0x088F2990u; f_08861674(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): landing (0x0894CAB4 set, at the floor) state 8 grounded with +262 cleared, 0x0887C614
 * and move 0x46 (+78 not negative: +78 & 0x7F + 0x47); else with +123 set it is cleared, +78 marked
 * (0x80) and move +78 + 0x44; otherwise 0x08861848. */
SFA_FUNC(0894AA10, land_or_mark_78) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0894AA24u; f_0894CAB4(c);
    if (c->r[2] != 0) {
        c->r[5] = (uint32_t)S16(c->r[16] + 132);
        ARG(0) = (uint32_t)S16(c->r[16] + 22);
        ARG(0) = (int32_t)c->r[5] < (int32_t)ARG(0);
        int above = ARG(0) != 0;
        ARG(0) = c->r[5] << 16;
        if (!above) {
            *W(c->r[16] + 20) = ARG(0);
            *B(c->r[16] + 73) = 0;
            ARG(0) = c->r[16]; c->r[31] = 0x0894AA90u; f_0887C614(c);
            ARG(0) = 8;
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            *B(c->r[16] + 262) = 0;
            c->r[5] = (uint32_t)S8(c->r[16] + 78);
            ARG(0) = 0x46;
            if ((int32_t)c->r[5] >= 0) ARG(0) = ((c->r[5] & 0x7F) + 0x47) & 0xFFFF;
            c->r[5] = ARG(0);
            ARG(0) = c->r[16]; c->r[31] = 0x0894AAC0u; f_088616EC(c);
            goto done;
        }
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 123);
    if (ARG(0) != 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 78);
        *B(c->r[16] + 123) = 0;
        c->r[5] = ARG(0) + 0x44;
        ARG(0) |= 0x80;
        *B(c->r[16] + 78) = (uint8_t)ARG(0);
        c->r[5] &= 0xFFFF;
        ARG(0) = c->r[16]; c->r[31] = 0x0894AA78u; f_088616EC(c);
    } else { ARG(0) = c->r[16]; c->r[31] = 0x0894AA54u; f_08861848(c); }
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 1 when 0x0886C8BC (+386 negative) or 0x0886BF84 is set: 0x0894FDDC, reset to state
 * 1/0/7/0 (+236 5, +235 set, facing from +697) and 0x0886DBE8; else 0. */
SFA_FUNC(0894F8BC, try_reset_5) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 386);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 0;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x0894F8E4u; f_0886C8BC(c);
        if (c->r[2] == 0) { c->r[2] = 0; goto done; }
        c->r[17] = 1;
    } else {
        ARG(0) = c->r[16]; c->r[31] = 0x0894F958u; f_0886BF84(c);
        if (c->r[2] == 0) { c->r[2] = c->r[17]; goto done; }
        c->r[17] = 1;
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0894F8F8u; f_0894FDDC(c);
    ARG(0) = 1;
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    ARG(0) = 7;
    *B(c->r[16] + 5) = 0;
    *B(c->r[16] + 6) = (uint8_t)ARG(0);
    ARG(0) = 5;
    *B(c->r[16] + 7) = 0;
    *B(c->r[16] + 236) = (uint8_t)ARG(0);
    c->r[5] = 1;
    ARG(0) = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 235) = (uint8_t)c->r[5];
    *B(c->r[16] + 11) = (uint8_t)ARG(0);
    ARG(0) = c->r[16]; c->r[31] = 0x0894F930u; f_0886DBE8(c);
    c->r[2] = c->r[17];
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj): at +3 2 0x089529CC; else unless the round is stopped it moves (x by its speed) and steps
 * on (+4) once 32 or more past its +112 mark; then 0x088219B0, 0x08821384 and 0x08821424. */
SFA_FUNC(08952910, move_past_mark) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 3);
    c->r[6] = 2;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == c->r[6]) { ARG(0) = c->r[16]; c->r[31] = 0x089529BCu; f_089529CC(c); }
    else {
        ARG(0) = (uint32_t)S8(0x092E124Du);
        if (ARG(0) == 0) {
            ARG(0) = *W(c->r[16] + 16);
            c->r[5] = *W(c->r[16] + 96);
            c->r[6] = (uint32_t)S16(c->r[16] + 112);
            ARG(0) += c->r[5];
            *W(c->r[16] + 16) = ARG(0);
            ARG(0) = (uint32_t)S16(c->r[16] + 18);
            c->r[5] = *B(c->r[16] + 11);
            ARG(0) = (ARG(0) - c->r[6]) << 16;
            ARG(0) = (uint32_t)((int32_t)ARG(0) >> 16);
            if (c->r[5] == 0) ARG(0) = (uint32_t)((int32_t)((0 - ARG(0)) << 16) >> 16);
            ARG(0) += 0x20;
            ARG(0) = (int32_t)ARG(0) < 64;
            if (ARG(0) == 0) {
                ARG(0) = *B(c->r[16] + 4) + 1;
                *B(c->r[16] + 4) = (uint8_t)ARG(0);
            }
        }
        ARG(0) = c->r[16]; c->r[31] = 0x0895299Cu; f_088219B0(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089529A4u; f_08821384(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089529ACu; f_08821424(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): started from its parent (+88): the state (+4) on, layer 3, colours / position / look /
 * facing / floor / character / +164 copied, 0x08957730 and the +3 handler from 0x08A832A0. */
SFA_FUNC(089571B8, copy_parent_by_3) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 4);
    c->r[5] = *W(c->r[16] + 88);
    ARG(0) += 1;
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)S8(c->r[5] + 12); *B(c->r[16] + 12) = (uint8_t)ARG(0);
    ARG(0) = *B(c->r[5] + 13); *B(c->r[16] + 13) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)S16(c->r[5] + 18); *H(c->r[16] + 18) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)S16(c->r[5] + 22); *H(c->r[16] + 22) = (uint16_t)ARG(0);
    c->r[6] = 3;
    ARG(0) = *B(c->r[5] + 14);
    *B(c->r[16] + 9) = (uint8_t)c->r[6];
    *B(c->r[16] + 14) = (uint8_t)ARG(0);
    ARG(0) = *H(c->r[5] + 24); *H(c->r[16] + 24) = (uint16_t)ARG(0);
    ARG(0) = *B(c->r[5] + 11); *B(c->r[16] + 11) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)S16(c->r[5] + 132); *H(c->r[16] + 132) = (uint16_t)ARG(0);
    c->r[6] = *H(c->r[5] + 86); *H(c->r[16] + 86) = (uint16_t)c->r[6];
    ARG(0) = c->r[16];
    c->r[5] = *W(c->r[5] + 164);
    *W(c->r[29] + 20) = c->r[31];
    *W(c->r[16] + 164) = c->r[5];
    c->r[31] = 0x08957238u; f_08957730(c);
    ARG(0) = *B(c->r[16] + 3);
    c->r[5] = 0x08A832A0u;
    ARG(0) <<= 2;
    ARG(0) += c->r[5];
    c->r[5] = *W(ARG(0));
    ARG(0) = c->r[16]; c->r[31] = 0x08957258u; rt_call_indirect(c, c->r[5]);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}
