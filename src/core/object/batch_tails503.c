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
void f_088054F0(Cpu *c); void f_088075F8(Cpu *c); void f_08809BE4(Cpu *c); void f_0880AA74(Cpu *c);
void f_08813770(Cpu *c); void f_08814134(Cpu *c); void f_08814320(Cpu *c); void f_08814574(Cpu *c);
void f_08814ED8(Cpu *c); void f_0881A614(Cpu *c); void f_08821044(Cpu *c); void f_08821330(Cpu *c);
void f_08821384(Cpu *c); void f_08821424(Cpu *c); void f_088215C4(Cpu *c); void f_0882196C(Cpu *c);
void f_088219B0(Cpu *c); void f_088222C4(Cpu *c); void f_0882235C(Cpu *c); void f_08822EAC(Cpu *c);
void f_08823338(Cpu *c); void f_08824AA0(Cpu *c); void f_08826EC4(Cpu *c); void f_0883B800(Cpu *c);
void f_088432FC(Cpu *c); void f_0886163C(Cpu *c); void f_088616EC(Cpu *c); void f_08861848(Cpu *c);
void f_0886B144(Cpu *c); void f_0886B68C(Cpu *c); void f_0886B880(Cpu *c); void f_0886B954(Cpu *c);
void f_0886E3CC(Cpu *c); void f_088768F0(Cpu *c); void f_0887C408(Cpu *c); void f_0887C6E4(Cpu *c);
void f_0887DD30(Cpu *c); void f_0887DEE4(Cpu *c); void f_0887E5E4(Cpu *c); void f_088969BC(Cpu *c);
void f_088D7EA0(Cpu *c); void f_088DC0E0(Cpu *c); void f_088DF754(Cpu *c); void f_088E0C48(Cpu *c);
void f_088E35B8(Cpu *c); void f_088F55B4(Cpu *c); void f_08978AD8(Cpu *c); void f_0898DB18(Cpu *c);
void f_0898DBF4(Cpu *c); void f_08999D18(Cpu *c); void f_08999D54(Cpu *c); void f_089CF024(Cpu *c);
void f_089CF0A4(Cpu *c); void f_089E11C8(Cpu *c);

/* (): 0x088D7EA0 (1); the current 0x08E76088 entry (216 bytes each, by 0x08E76084) cleared at
 * +202..+208, the three +132 words copied from 0x08A0562C/0x08A056D4/0x08A0577C, 0x088075F8
 * (0x08A03184 word, 0, 0); then 0x088054F0 (1) until 0x08E7606C is set, and 0x088D7EA0 (0). */
SFA_FUNC(08815074, wait_load_entry) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = 1; c->r[31] = 0x08815088u; f_088D7EA0(c);
    ARG(0) = *B(0x08E76084u);
    c->r[5] = ARG(0) << 5;
    ARG(0) = c->r[5] - ARG(0);
    ARG(0) <<= 3;
    ARG(0) -= c->r[5];
    c->r[5] = 0x08E76088u;
    ARG(0) += c->r[5];
    *B(ARG(0) + 202) = 0;
    *B(ARG(0) + 203) = 0;
    *H(ARG(0) + 208) = 0;
    c->r[5] = 0x08A03140u;
    *B(ARG(0) + 204) = 0;
    ARG(0) = *W(c->r[5] + 68);
    c->r[5] = *W(0x08A0562Cu + 132);
    c->r[6] = 0x08E75AD8u;
    *W(c->r[6] + 132) = c->r[5];
    c->r[5] = *W(0x08A056D4u + 132);
    c->r[6] = 0x092D9D40u;
    *W(c->r[6] + 132) = c->r[5];
    c->r[5] = *W(0x08A0577Cu + 132);
    c->r[6] = 0x092D9E00u;
    *W(c->r[6] + 132) = c->r[5];
    c->r[5] = 0;
    c->r[6] = 0; c->r[31] = 0x0881511Cu; f_088075F8(c);
    c->r[16] = 0x08E76068u;
    ARG(0) = *B(c->r[16] + 4);
    while (ARG(0) == 0) {
        ARG(0) = 1; c->r[31] = 0x08815138u; f_088054F0(c);
        ARG(0) = *B(c->r[16] + 4);
    }
    ARG(0) = 0; c->r[31] = 0x0881514Cu; f_088D7EA0(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (a, b): a's +8 step on and flags cleared; the side picked by a's +57 bit 0 already flagged
 * (+411 bit 5) goes to 0x08824AA0; else it is flagged, +338 0x1E/0x1F, +386 cleared and +415 -1 for
 * it and the two 0x092E47D0/0x092E4C68 slots, b's +66 from the 0x08A0F508 table by +338 and
 * 0x0887C6E4 (0x10A), or 0x08824AA0 when that is -1. */
SFA_FUNC(08824C2C, side_flag_select) {
    c->r[29] -= 0x20;
    c->r[6] = *H(ARG(0) + 8);
    *B(ARG(0) + 72) = 0;
    c->r[6] += 1;
    *H(ARG(0) + 8) = (uint16_t)c->r[6];
    *B(c->r[5] + 15) = 0;
    c->r[6] = (uint32_t)S8(ARG(0) + 57);
    *B(ARG(0) + 43) = 0;
    c->r[10] = 0x092E47D0u;
    c->r[6] &= 1;
    *W(c->r[29] + 16) = c->r[31];
    c->r[9] = 0x092E4C68u;
    c->r[8] = c->r[6] != 0 ? 0x092E3EA0u : 0x092E4338u;
    c->r[7] = (uint32_t)S8(c->r[8] + 411);
    c->r[6] = c->r[7] & 0x20;
    {
        int set = c->r[6] != 0;
        c->r[6] = c->r[7] | 0x20;
        if (set) { c->r[31] = 0x08824C9Cu; f_08824AA0(c); goto done; }
    }
    *B(c->r[8] + 411) = (uint8_t)c->r[6];
    c->r[6] = 0x1E;
    *B(c->r[10] + 338) = (uint8_t)c->r[6];
    c->r[6] = 0x1F;
    *B(c->r[9] + 338) = (uint8_t)c->r[6];
    *B(c->r[10] + 386) = 0;
    *B(c->r[9] + 386) = 0;
    c->r[6] = 0xFFFFFFFFu;
    *B(c->r[8] + 415) = (uint8_t)c->r[6];
    *B(c->r[10] + 415) = (uint8_t)c->r[6];
    *B(c->r[9] + 415) = (uint8_t)c->r[6];
    c->r[7] = (uint32_t)S8(c->r[8] + 338);
    c->r[8] = 0x08A0F508u;
    c->r[7] += c->r[8];
    c->r[7] = (uint32_t)S8(c->r[7]);
    *B(c->r[5] + 66) = (uint8_t)c->r[7];
    if (c->r[7] == c->r[6]) { c->r[31] = 0x08824D0Cu; f_08824AA0(c); }
    else { ARG(0) = 0x10A; c->r[31] = 0x08824CF8u; f_0887C6E4(c); }
done:
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (a, b): the side picked by a's +57 bit 1 already flagged (+411 bit 4, or bit 2 for b's +59 4)
 * goes to 0x08826EC4; else it is flagged, a's +8 step on, flags cleared, b's +66 from the 0x08A0F508
 * table by b's +59 (42 each) and the side's +338: set gives 0x0887C6E4 (0x10A), 0x088222C4 and
 * 0x0882235C; -1 gives 0x08826EC4 with b's +59 cleared. */
SFA_FUNC(08826F88, side_flag_select_b) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S8(c->r[5] + 59);
    c->r[7] = (uint32_t)S8(ARG(0) + 57);
    c->r[7] &= 2;
    *W(c->r[29] + 20) = c->r[31];
    c->r[8] = c->r[7] != 0 ? 0x092E4338u : 0x092E3EA0u;
    c->r[9] = c->r[6];
    c->r[7] = 0x10;
    c->r[10] = 4;
    c->r[6] = (uint32_t)S8(c->r[8] + 411);
    if (c->r[9] == c->r[10]) c->r[7] = 4;
    c->r[9] = c->r[6] & c->r[7];
    {
        int set = c->r[9] != 0;
        c->r[6] |= c->r[7];
        if (set) { c->r[31] = 0x08826FDCu; f_08826EC4(c); goto done; }
    }
    *B(c->r[8] + 411) = (uint8_t)c->r[6];
    c->r[6] = *H(ARG(0) + 8) + 1;
    *H(ARG(0) + 8) = (uint16_t)c->r[6];
    *B(c->r[5] + 15) = 0;
    *B(ARG(0) + 43) = 0;
    *B(ARG(0) + 72) = 0;
    c->r[6] = (uint32_t)S8(c->r[5] + 59);
    c->r[7] = (uint32_t)S8(c->r[8] + 338);
    c->r[8] = c->r[6] + c->r[6];
    c->r[6] += c->r[8];
    c->r[6] += c->r[6];
    c->r[8] = c->r[6] << 3;
    c->r[6] = c->r[8] - c->r[6];
    c->r[6] += c->r[7];
    c->r[7] = 0x08A0F5B0u;
    c->r[6] += c->r[7];
    c->r[6] = (uint32_t)S8(c->r[6] - 168);
    c->r[7] = 0xFFFFFFFFu;
    *B(c->r[5] + 66) = (uint8_t)c->r[6];
    if (c->r[6] != c->r[7]) {
        ARG(0) = 0x10A; c->r[31] = 0x08827048u; f_0887C6E4(c);
        c->r[31] = 0x08827050u; f_088222C4(c);
        c->r[31] = 0x08827058u; f_0882235C(c);
    } else {
        *W(c->r[29] + 16) = c->r[5]; c->r[31] = 0x0882706Cu; f_08826EC4(c);
        ARG(0) = *W(c->r[29] + 16);
        *B(ARG(0) + 59) = 0;
    }
done:
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (a, b): 0x08813770, 0x08814ED8, 0x0887C6E4 (0x132), b's +102 cleared, 0x089E11C8 (0x092DF980,
 * 0x092D9E20 word, 0x200), 0x088969BC (0x68D, 0, 4); +340/+341 cleared on the side by a's +53 (1 or
 * 2); the six 0x08823338 (6, ..) slots, two 0x08822EAC (0x98) children and a's +4 step on. */
SFA_FUNC(0882CD84, round_screen_setup) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = c->r[5];
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0); c->r[31] = 0x0882CDA0u; f_08813770(c);
    c->r[31] = 0x0882CDA8u; f_08814ED8(c);
    ARG(0) = 0x132; c->r[31] = 0x0882CDB0u; f_0887C6E4(c);
    *H(c->r[17] + 102) = 0;
    ARG(0) = 0x092D9E00u;
    c->r[5] = *W(ARG(0) + 32);
    c->r[6] = 0x200;
    ARG(0) = 0x092DF980u; c->r[31] = 0x0882CDD0u; f_089E11C8(c);
    ARG(0) = 0x68D;
    c->r[5] = 0;
    c->r[6] = 4; c->r[31] = 0x0882CDE0u; f_088969BC(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 53);
    c->r[5] = 1;
    {
        int one = ARG(0) == c->r[5];
        c->r[5] = 2;
        if (one) ARG(0) = 0x092E3EA0u;
        else if (ARG(0) == c->r[5]) ARG(0) = 0x092E4338u;
    }
    *B(ARG(0) + 341) = 0;
    *B(ARG(0) + 340) = 0;
    static const uint8_t slots[6] = { 0x10, 0x11, 0x12, 0x13, 0x14, 0x19 };
    for (int i = 0; i < 6; i++) {
        ARG(0) = 6;
        c->r[5] = slots[i]; c->r[31] = 0x0882CE20u + 12u * (uint32_t)i; f_08823338(c);
    }
    ARG(0) = 0x98;
    c->r[5] = 7; c->r[31] = 0x0882CE68u; f_08822EAC(c);
    ARG(0) = 0x98;
    c->r[5] = 1; c->r[31] = 0x0882CE74u; f_08822EAC(c);
    ARG(0) = *H(c->r[16] + 4) + 1;
    *H(c->r[16] + 4) = (uint16_t)ARG(0);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj): +93 set, 0x088432FC; the +48..+51 colour pulse by 2 each way, its direction (+130)
 * flipped at 0x10 (going down) or 0x90 (going up). */
SFA_FUNC(088431C8, colour_pulse) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 1;
    *B(c->r[16] + 93) = (uint8_t)ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x088431E8u; f_088432FC(c);
    c->r[5] = *B(c->r[16] + 130);
    ARG(0) = *B(c->r[16] + 48);
    int up = c->r[5] != 0;
    uint32_t d = up ? 2 : 0xFFFFFFFEu;
    ARG(0) += d;
    c->r[6] = up ? (int32_t)ARG(0) < 145 : (int32_t)ARG(0) < 16;
    if (up ? c->r[6] == 0 : c->r[6] != 0) {
        uint32_t edge = up ? 0x90 : 0x10;
        ARG(0) = c->r[5] ^ 1;
        c->r[5] = edge;
        *B(c->r[16] + 130) = (uint8_t)ARG(0);
        *B(c->r[16] + 48) = (uint8_t)edge;
        *B(c->r[16] + 49) = (uint8_t)edge;
        *B(c->r[16] + 50) = (uint8_t)edge;
        *B(c->r[16] + 51) = (uint8_t)edge;
    } else {
        c->r[5] = *B(c->r[16] + 49);
        c->r[6] = *B(c->r[16] + 50);
        *B(c->r[16] + 48) = (uint8_t)ARG(0);
        ARG(0) = c->r[5] + d;
        c->r[5] = *B(c->r[16] + 51);
        *B(c->r[16] + 49) = (uint8_t)ARG(0);
        ARG(0) = c->r[6] + d;
        *B(c->r[16] + 50) = (uint8_t)ARG(0);
        ARG(0) = c->r[5] + d;
        *B(c->r[16] + 51) = (uint8_t)ARG(0);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): the 0x08A24408 offset pair by +338 (x mirrored when facing 0); an 0x0887E5E4 (0, 2,
 * 0x12) effect moved by it, 0x0887DEE4 (x, y), 0x0887C408 (+337, 0x36) and 0x0886E3CC (9, owner's
 * +127) for its owner. */
SFA_FUNC(0887E14C, effect_offset_e5e4) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 338);
    c->r[5] = 0x08A24408u;
    ARG(0) <<= 1;
    ARG(0) += c->r[5];
    c->r[5] = (uint32_t)S8(ARG(0));
    ARG(0) = (uint32_t)S8(ARG(0) + 1);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[18];
    c->r[18] = (uint32_t)((int32_t)(c->r[5] << 24) >> 24);
    c->r[17] = (uint32_t)((int32_t)(ARG(0) << 24) >> 24);
    ARG(0) = c->r[16];
    c->r[5] = 0;
    c->r[6] = 2;
    *W(c->r[29] + 28) = c->r[31];
    c->r[7] = 0x12; c->r[31] = 0x0887E1A4u; f_0887E5E4(c);
    ARG(0) = c->r[2];
    if (ARG(0) != 0) {
        c->r[5] = (uint32_t)S16(ARG(0) + 22) + c->r[17];
        *H(ARG(0) + 22) = (uint16_t)c->r[5];
        c->r[5] = *B(c->r[16] + 11);
        int face = c->r[5] != 0;
        c->r[5] = 0 - c->r[18];
        if (!face) c->r[18] = (uint32_t)((int32_t)(c->r[5] << 16) >> 16);
        c->r[5] = (uint32_t)S16(ARG(0) + 18) + c->r[18];
        *H(ARG(0) + 18) = (uint16_t)c->r[5];
    }
    ARG(0) = c->r[16];
    c->r[5] = c->r[18];
    c->r[6] = c->r[17]; c->r[31] = 0x0887E1ECu; f_0887DEE4(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 337);
    ARG(0) = c->r[16];
    c->r[6] = 0x36; c->r[31] = 0x0887E1FCu; f_0887C408(c);
    ARG(0) = *W(c->r[16] + 92);
    c->r[5] = (uint32_t)S8(ARG(0) + 127) << 24;
    c->r[6] = (uint32_t)((int32_t)c->r[5] >> 24) & 0xFFFF;
    c->r[5] = 9; c->r[31] = 0x0887E218u; f_0886E3CC(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* The 088CC09C confirm: the step (+4) on, 0x0880AA74, 0x08809BE4 (0x3C), +12 0xFF, +14 0xCC and on
 * 0x0883B800 (a, b) the step 6 with +6/+8 cleared. */
static void confirm_b800(Cpu *c, uint32_t ra) {
    ARG(0) = *H(c->r[17] + 4) + 1;
    *H(c->r[17] + 4) = (uint16_t)ARG(0); c->r[31] = ra; f_0880AA74(c);
    ARG(0) = 0x3C; c->r[31] = ra + 8; f_08809BE4(c);
    ARG(0) = 0xFF;
    c->r[5] = 0xCC;
    *H(c->r[17] + 12) = (uint16_t)ARG(0);
    *H(c->r[17] + 14) = (uint16_t)c->r[5];
    ARG(0) = c->r[17];
    c->r[5] = c->r[16]; c->r[31] = ra + 0x24; f_0883B800(c);
    int ok = c->r[2] != 0;
    ARG(0) = 6;
    if (ok) {
        *H(c->r[17] + 4) = (uint16_t)ARG(0);
        *H(c->r[17] + 6) = 0;
        *H(c->r[17] + 8) = 0;
    }
}

/* (a, b): a's +18 wait, or once it runs out a button press (0x08E75BAC/0x08E75BD8 bits 0x8080),
 * confirms; always 0x0881A614. */
SFA_FUNC(088CC09C, wait_or_press_b800) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S16(ARG(0) + 18) - 1;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = ARG(0);
    c->r[7] = c->r[6] << 16;
    *H(ARG(0) + 18) = (uint16_t)c->r[6];
    ARG(0) = (uint32_t)((int32_t)c->r[7] >> 16);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = c->r[5];
    if ((int32_t)ARG(0) < 0) confirm_b800(c, 0x088CC0DCu);
    else {
        ARG(0) = 0x08E75BA0u;
        c->r[5] = *W(ARG(0) + 12);
        ARG(0) = *W(ARG(0) + 56);
        ARG(0) = (c->r[5] | ARG(0)) & 0x8080;
        if (ARG(0) != 0) confirm_b800(c, 0x088CC148u);
    }
    c->r[31] = 0x088CC188u; f_0881A614(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (screen): its step (+0): 0 0x088E35B8; 1 (with +36 clear 0x088E0C48 and the +12/+16
 * 0x088DF754s) then on as 2; 2 the five draw calls (0x08814134, 0x08814574, 0x08814320, 0x08813770,
 * 0x088DC0E0) and on as 3; 3 the page (+24) on and the steps cleared; else back to the first page
 * (+20 0x08A3EB14). */
SFA_FUNC(088D77B4, screen_page_steps) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *H(c->r[16]);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = (int32_t)ARG(0) < 2;
    {
        int low = c->r[5] != 0;
        c->r[5] = (int32_t)ARG(0) < 3;
        if (!low) {
            int two = c->r[5] != 0;
            ARG(0) = (int32_t)ARG(0) < 4;
            if (two) goto draw;
            if (ARG(0) != 0) { ARG(0) = *H(c->r[16] + 24); goto page; }
            ARG(0) = 0x08A40000u;
            goto first;
        }
    }
    if ((int32_t)ARG(0) < 0) { ARG(0) = 0x08A40000u; goto first; }
    if ((int32_t)ARG(0) == 0) {
        c->r[31] = 0x088D77ECu; f_088E35B8(c);
        ARG(0) = *H(c->r[16]) + 1;
        *H(c->r[16]) = (uint16_t)ARG(0);
        goto done;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 36);
    if (ARG(0) != 0) ARG(0) = *H(c->r[16]);
    else {
        c->r[31] = 0x088D7828u; f_088E0C48(c);
        ARG(0) = *W(c->r[16] + 12); c->r[31] = 0x088D7830u; f_088DF754(c);
        ARG(0) = *W(c->r[16] + 16); c->r[31] = 0x088D7838u; f_088DF754(c);
        ARG(0) = *H(c->r[16]);
    }
    ARG(0) += 1;
    *H(c->r[16]) = (uint16_t)ARG(0);
draw:
    c->r[31] = 0x088D784Cu; f_08814134(c);
    c->r[31] = 0x088D7854u; f_08814574(c);
    c->r[31] = 0x088D785Cu; f_08814320(c);
    c->r[31] = 0x088D7864u; f_08813770(c);
    c->r[31] = 0x088D786Cu; f_088DC0E0(c);
    ARG(0) = *H(c->r[16]) + 1;
    *H(c->r[16]) = (uint16_t)ARG(0);
    ARG(0) = *H(c->r[16] + 24);
page:
    *H(c->r[16] + 2) = 0;
    ARG(0) += 1;
    *H(c->r[16] + 24) = (uint16_t)ARG(0);
    *H(c->r[16]) = 0;
    *B(c->r[16] + 47) = 0;
    goto done;
first:
    ARG(0) = 0x08A3EB14u;
    *W(c->r[16] + 20) = ARG(0);
    *H(c->r[16] + 24) = 0;
    *H(c->r[16] + 2) = 0;
    *H(c->r[16]) = 0;
    *B(c->r[16] + 47) = 0;
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): with +77 set it is cleared and 0x0886B68C (0x80): set gives 0x088F55B4, else +82 on and
 * 0x0886E3CC (9, 8) for the owner and (9, 12) for itself; then 0x0886B880 and with +82 set
 * 0x088F55B4 when the owner's +698 is clear, or on 0x0886B954 after 0x0887DD30 (0x81); otherwise
 * 0x08861848. */
SFA_FUNC(088F54A8, hit_or_f55b4) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(ARG(0) + 92);
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        *B(c->r[16] + 77) = 0;
        ARG(0) = c->r[16];
        c->r[5] = 0x80; c->r[31] = 0x088F54D8u; f_0886B68C(c);
        if (c->r[2] != 0) { ARG(0) = c->r[16]; c->r[31] = 0x088F5520u; f_088F55B4(c); goto done; }
        ARG(0) = (uint32_t)S16(c->r[16] + 82) + 1;
        c->r[5] = *W(c->r[16] + 92);
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
        ARG(0) = c->r[5];
        c->r[5] = 9; c->r[6] = 8; c->r[31] = 0x088F5500u; f_0886E3CC(c);
        ARG(0) = c->r[16];
        c->r[5] = 9; c->r[6] = 0xC; c->r[31] = 0x088F5510u; f_0886E3CC(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x088F553Cu; f_0886B880(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 82);
    if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = 0x088F55A0u; f_08861848(c); goto done; }
    ARG(0) = (uint32_t)S8(c->r[17] + 698);
    if (ARG(0) != 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x088F555Cu; f_0886B954(c);
        int no = c->r[2] == 0;
        ARG(0) = c->r[16];
        if (no) { c->r[31] = 0x088F5584u; f_08861848(c); goto done; }
        c->r[5] = 0x81; c->r[31] = 0x088F556Cu; f_0887DD30(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x088F5574u; f_088F55B4(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj): with +77 set it is cleared (+827 -1 when clear) and on 0x0886B68C (0x42) the 0x41 ending,
 * else +82 on and 0x0886E3CC (9, 4) for both; then 0x0886B880 and with +82 set the ending (0x0886B144
 * (0x41), state 2, move 2) when the owner's +698 is clear or 0x0886B954 is set; else 0x08861848. */
SFA_FUNC(089173D0, hit_or_b144_41) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(ARG(0) + 92);
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        *B(c->r[16] + 77) = 0;
        ARG(0) = c->r[16] + 0x334;
        c->r[5] = (uint32_t)S8(ARG(0) + 7);
        int set = c->r[5] != 0;
        c->r[5] = 0xFFFFFFFFu;
        if (!set) *B(ARG(0) + 7) = (uint8_t)c->r[5];
        ARG(0) = c->r[16];
        c->r[5] = 0x42; c->r[31] = 0x08917414u; f_0886B68C(c);
        int hit = c->r[2] != 0;
        ARG(0) = c->r[16];
        if (hit) goto ending;
        c->r[5] = (uint32_t)S16(c->r[16] + 82);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *H(c->r[16] + 82) = (uint16_t)c->r[5];
        c->r[5] = 9; c->r[6] = 4; c->r[31] = 0x08917438u; f_0886E3CC(c);
        ARG(0) = c->r[17];
        c->r[5] = 9; c->r[6] = 4; c->r[31] = 0x08917448u; f_0886E3CC(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08917450u; f_0886B880(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 82);
    if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = 0x08917464u; f_08861848(c); goto done; }
    ARG(0) = (uint32_t)S8(c->r[17] + 698);
    {
        int clear = ARG(0) == 0;
        ARG(0) = c->r[16];
        if (clear) goto ending;
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08917488u; f_0886B954(c);
    if (c->r[2] == 0) { ARG(0) = c->r[16]; c->r[31] = 0x089174C0u; f_08861848(c); goto done; }
    ARG(0) = c->r[16];
ending:
    c->r[5] = 0x41; c->r[31] = 0x0891749Cu; f_0886B144(c);
    ARG(0) = 2;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = c->r[16];
    c->r[5] = 2; c->r[31] = 0x089174B0u; f_088616EC(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): state 0: on, +82 60, facing from +697, 0x0886163C (0); state 1: once the round is
 * running and not over (0x092E124C/0x092E1244 clear) state 2, 0x08978AD8 (0) and 0x0886163C (0x25);
 * later the +82 count, at its end its bit (+337) set in 0x092E1233; else 0x08861848. */
SFA_FUNC(08972218, wait_round_flag) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 1;
    if (ARG(0) == 0) {
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        c->r[5] = 0x3C;
        ARG(0) = (uint32_t)S8(c->r[16] + 697);
        *H(c->r[16] + 82) = (uint16_t)c->r[5];
        *B(c->r[16] + 11) = (uint8_t)ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = 0; c->r[31] = 0x08972258u; f_0886163C(c);
        goto done;
    }
    if (ARG(0) == c->r[5]) {
        c->r[5] = 0x092E1228u;
        c->r[6] = (uint32_t)S8(c->r[5] + 36);
        if (c->r[6] != 0) { ARG(0) = c->r[16]; c->r[31] = 0x08972284u; f_08861848(c); goto done; }
        c->r[5] = (uint32_t)S8(c->r[5] + 28);
        int over = c->r[5] != 0;
        ARG(0) += 1;
        if (over) { ARG(0) = c->r[16]; c->r[31] = 0x0897229Cu; f_08861848(c); goto done; }
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = 0; c->r[31] = 0x089722B4u; f_08978AD8(c);
        ARG(0) = c->r[16];
        c->r[5] = 0x25; c->r[31] = 0x089722C0u; f_0886163C(c);
        goto done;
    }
    ARG(0) = (uint32_t)S16(c->r[16] + 82);
    {
        int zero = ARG(0) == 0;
        ARG(0) -= 1;
        if (!zero) {
            c->r[6] = ARG(0) << 16;
            *H(c->r[16] + 82) = (uint16_t)ARG(0);
            ARG(0) = (uint32_t)((int32_t)c->r[6] >> 16);
            int left = ARG(0) != 0;
            c->r[6] = 0x092E0000u;
            if (!left) {
                ARG(0) = (uint32_t)S8(c->r[16] + 337);
                c->r[6] = 0x092E1228u;
                c->r[7] = (uint32_t)S8(c->r[6] + 11);
                ARG(0) = c->r[5] << (ARG(0) & 31);
                ARG(0) = c->r[7] | ARG(0);
                *B(c->r[6] + 11) = (uint8_t)ARG(0);
            }
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08972304u; f_08861848(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): the step (+4) on, 0x0898DBF4, +9 2; placed at its parent's (+88) 0x08821330 side +0x30
 * (+0x150 for the parent's +337 set) on the parent's floor, 8 above it, y -0x4000 falling 0x400,
 * +82 4 / +83 0x24, 0x0898DB18, 0x0887C408 (+337, 0x220), 0x0882196C (0x08A94BF4 word) and
 * 0x088215C4. */
SFA_FUNC(0898D228, place_on_parent_floor) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(c->r[16] + 88);
    ARG(0) = *B(c->r[16] + 4) + 1;
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x0898D254u; f_0898DBF4(c);
    ARG(0) = 2;
    *B(c->r[16] + 9) = (uint8_t)ARG(0);
    ARG(0) = c->r[16]; c->r[31] = 0x0898D264u; f_08821330(c);
    ARG(0) = (uint32_t)S16(c->r[2] + 18);
    *H(c->r[16] + 18) = (uint16_t)ARG(0);
    c->r[5] = (uint32_t)S8(c->r[17] + 337);
    ARG(0) = (uint32_t)S16(c->r[16] + 18);
    ARG(0) += c->r[5] != 0 ? 0x150 : 0x30;
    *H(c->r[16] + 18) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)S16(c->r[17] + 132);
    *H(c->r[16] + 132) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)S16(c->r[17] + 132);
    *W(c->r[16] + 96) = 0;
    ARG(0) += 8;
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    ARG(0) = 0xFFFFC000u;
    *W(c->r[16] + 104) = 0;
    c->r[5] = 0x400;
    *W(c->r[16] + 100) = ARG(0);
    *W(c->r[16] + 108) = c->r[5];
    ARG(0) = 0x24;
    c->r[5] = c->r[16] + 0x52;
    c->r[6] = 4;
    *B(c->r[5] + 1) = (uint8_t)ARG(0);
    *B(c->r[5]) = (uint8_t)c->r[6];
    ARG(0) = c->r[16]; c->r[31] = 0x0898D2D8u; f_0898DB18(c);
    c->r[5] = (uint32_t)S8(c->r[17] + 337);
    ARG(0) = c->r[16];
    c->r[6] = 0x220; c->r[31] = 0x0898D2E8u; f_0887C408(c);
    ARG(0) = 0x08A94BB0u;
    c->r[5] = *W(ARG(0) + 68);
    ARG(0) = c->r[16]; c->r[31] = 0x0898D2FCu; f_0882196C(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0898D304u; f_088215C4(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj, ref): step 0: the +82 wait, then 0x08999D18 and once at or below ref's floor the step on
 * with +20 at it, and 0x088215C4; step 1: with ref's +77 1 the step on and +74 set, then 0x088219B0
 * and 0x088215C4; step 2: with +75 negative the +4 step on, else 0x088219B0 and 0x088215C4. */
SFA_FUNC(08999B34, fall_to_ref_floor) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = ARG(0);
    ARG(0) = *B(c->r[17] + 5);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = c->r[5];
    if (ARG(0) == 0) {
        ARG(0) = (uint32_t)S16(c->r[17] + 82) - 1;
        c->r[5] = ARG(0) << 16;
        *H(c->r[17] + 82) = (uint16_t)ARG(0);
        ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
        if ((int32_t)ARG(0) >= 0) goto done;
        ARG(0) = c->r[17]; c->r[31] = 0x08999B78u; f_08999D18(c);
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = (uint32_t)S16(c->r[17] + 22);
        ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
        if (ARG(0) == 0) {
            ARG(0) = *B(c->r[17] + 5) + 1;
            *B(c->r[17] + 5) = (uint8_t)ARG(0);
            ARG(0) = (uint32_t)S16(c->r[16] + 132) << 16;
            *W(c->r[17] + 20) = ARG(0);
        }
        ARG(0) = c->r[17]; c->r[31] = 0x08999BACu; f_088215C4(c);
        goto done;
    }
    c->r[5] = 1;
    if (ARG(0) == c->r[5]) {
        c->r[6] = (uint32_t)S8(c->r[16] + 77);
        int one = c->r[6] == c->r[5];
        ARG(0) += 1;
        if (one) {
            *B(c->r[17] + 5) = (uint8_t)ARG(0);
            *B(c->r[17] + 74) = (uint8_t)c->r[5];
        }
        ARG(0) = c->r[17]; c->r[31] = 0x08999BDCu; f_088219B0(c);
        ARG(0) = c->r[17]; c->r[31] = 0x08999BE4u; f_088215C4(c);
        goto done;
    }
    c->r[5] = 2;
    if (ARG(0) != c->r[5]) goto done;
    ARG(0) = (uint32_t)S8(c->r[17] + 75);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = *B(c->r[17] + 4) + 1;
        *B(c->r[17] + 4) = (uint8_t)ARG(0);
        goto done;
    }
    ARG(0) = c->r[17]; c->r[31] = 0x08999C18u; f_088219B0(c);
    ARG(0) = c->r[17]; c->r[31] = 0x08999C20u; f_088215C4(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj): reset to state 2/2/0/0/0 unless its parent (+88) is in step 1 with +5 clear and +6 8;
 * then unless 0x08999D54 (obj, parent): with +77 not negative moved on x and the first time (+139)
 * the parent's 0x0887C408 (+337, 0x226 and 0x227); 0x088768F0, +13 the parent's plus +76 and
 * 0x08821384; always 0x08821424. */
SFA_FUNC(0899A09C, follow_parent_d54) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(ARG(0) + 88);
    c->r[6] = *B(c->r[17] + 4);
    c->r[5] = 1;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    int reset = 1;
    if (c->r[6] == c->r[5]) {
        ARG(0) = *B(c->r[17] + 5);
        if (ARG(0) == 0) {
            ARG(0) = *B(c->r[17] + 6);
            c->r[5] = 8;
            reset = ARG(0) != c->r[5];
            ARG(0) = c->r[16];
        }
    }
    if (reset) {
        ARG(0) = 2;
        *B(c->r[16]) = (uint8_t)ARG(0);
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
        *B(c->r[16] + 5) = 0;
        *B(c->r[16] + 6) = 0;
        *B(c->r[16] + 7) = 0;
        ARG(0) = c->r[16];
    }
    c->r[5] = c->r[17]; c->r[31] = 0x0899A100u; f_08999D54(c);
    if (c->r[2] == 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 77);
        if ((int32_t)ARG(0) >= 0) {
            c->r[5] = *W(c->r[16] + 16);
            c->r[6] = *W(c->r[16] + 96);
            ARG(0) = (uint32_t)S8(c->r[16] + 139);
            c->r[5] += c->r[6];
            *W(c->r[16] + 16) = c->r[5];
            if (ARG(0) == 0) {
                ARG(0) += 1;
                *B(c->r[16] + 139) = (uint8_t)ARG(0);
                c->r[5] = (uint32_t)S8(c->r[17] + 337);
                ARG(0) = c->r[17];
                c->r[6] = 0x226; c->r[31] = 0x0899A144u; f_0887C408(c);
                c->r[5] = (uint32_t)S8(c->r[17] + 337);
                ARG(0) = c->r[17];
                c->r[6] = 0x227; c->r[31] = 0x0899A154u; f_0887C408(c);
            }
        }
        ARG(0) = c->r[16]; c->r[31] = 0x0899A15Cu; f_088768F0(c);
        c->r[5] = *B(c->r[17] + 13);
        c->r[6] = (uint32_t)S8(c->r[16] + 76);
        ARG(0) = c->r[16];
        c->r[5] += c->r[6];
        *B(c->r[16] + 13) = (uint8_t)c->r[5]; c->r[31] = 0x0899A174u; f_08821384(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0899A17Cu; f_08821424(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj, ref): step 0: once ref's +2 reaches +120 step 1 with +78 3, then 0x088219B0; step 1:
 * 0x08821044, 0x089CF024, 0x089CF0A4 and with +78 run out the step on, else after the +137 wait the
 * +78 bits add +80 to y speed (bit 0) and +136 to y step (bit 1); then 0x088219B0; always
 * 0x088215C4. */
SFA_FUNC(089CEE08, wait_then_accel) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 5);
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) == 0) {
        c->r[6] = *B(c->r[16] + 120) & 0xFF;
        c->r[5] = (uint32_t)S16(c->r[5] + 2);
        c->r[6] = (uint32_t)((int32_t)(c->r[6] << 16) >> 16);
        c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
        ARG(0) += 1;
        if (c->r[5] == 0) {
            c->r[5] = 3;
            *B(c->r[16] + 5) = (uint8_t)ARG(0);
            *B(c->r[16] + 78) = (uint8_t)c->r[5];
        }
        ARG(0) = c->r[16]; c->r[31] = 0x089CEE58u; f_088219B0(c);
        goto tail;
    }
    c->r[5] = 1;
    if (ARG(0) == c->r[5]) {
        ARG(0) = c->r[16]; c->r[31] = 0x089CEE70u; f_08821044(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089CEE78u; f_089CF024(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089CEE80u; f_089CF0A4(c);
        c->r[5] = (uint32_t)S8(c->r[16] + 78);
        if (c->r[5] == 0) {
            ARG(0) = *B(c->r[16] + 5) + 1;
            *B(c->r[16] + 5) = (uint8_t)ARG(0);
        } else {
            ARG(0) = (uint32_t)S8(c->r[16] + 137);
            int ready = (int32_t)ARG(0) <= 0;
            ARG(0) -= 1;
            if (!ready) *B(c->r[16] + 137) = (uint8_t)ARG(0);
            else {
                ARG(0) = c->r[5] & 1;
                int b0 = ARG(0) != 0;
                ARG(0) = c->r[5] & 2;
                if (b0) {
                    ARG(0) = *W(c->r[16] + 104);
                    c->r[6] = (uint32_t)S8(c->r[16] + 80);
                    ARG(0) += c->r[6];
                    *W(c->r[16] + 104) = ARG(0);
                    ARG(0) = c->r[5] & 2;
                }
                if (ARG(0) != 0) {
                    ARG(0) = *W(c->r[16] + 108);
                    c->r[5] = (uint32_t)S8(c->r[16] + 136);
                    ARG(0) += c->r[5];
                    *W(c->r[16] + 108) = ARG(0);
                }
            }
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089CEEECu; f_088219B0(c);
tail:
    ARG(0) = c->r[16]; c->r[31] = 0x089CEEF4u; f_088215C4(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}
