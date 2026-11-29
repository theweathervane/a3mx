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
void f_08809BE4(Cpu *c); void f_0880ABD4(Cpu *c); void f_0880AEA8(Cpu *c); void f_08814260(Cpu *c);
void f_08816F5C(Cpu *c); void f_0881A614(Cpu *c); void f_0881CE4C(Cpu *c); void f_08820EB4(Cpu *c);
void f_08821424(Cpu *c); void f_088214E8(Cpu *c); void f_0882196C(Cpu *c); void f_08821AA8(Cpu *c);
void f_08821F9C(Cpu *c); void f_0882222C(Cpu *c); void f_08822934(Cpu *c); void f_08822EAC(Cpu *c);
void f_08823304(Cpu *c); void f_08824AA0(Cpu *c); void f_08825588(Cpu *c); void f_0882581C(Cpu *c);
void f_0882781C(Cpu *c); void f_08827910(Cpu *c); void f_088300B0(Cpu *c); void f_0883DA0C(Cpu *c);
void f_0883E04C(Cpu *c); void f_0884F708(Cpu *c); void f_0884F738(Cpu *c); void f_0884F764(Cpu *c);
void f_08861674(Cpu *c); void f_088616EC(Cpu *c); void f_08861848(Cpu *c); void f_08861A14(Cpu *c);
void f_08862004(Cpu *c); void f_08863114(Cpu *c); void f_088632C4(Cpu *c); void f_0886B68C(Cpu *c);
void f_0886B880(Cpu *c); void f_0886B954(Cpu *c); void f_0886CA2C(Cpu *c); void f_0886DDCC(Cpu *c);
void f_0886DFC4(Cpu *c); void f_0886E3CC(Cpu *c); void f_088768F0(Cpu *c); void f_088769D8(Cpu *c);
void f_0887C408(Cpu *c); void f_0887C614(Cpu *c); void f_0887C6E4(Cpu *c); void f_0887C708(Cpu *c);
void f_0887CF24(Cpu *c); void f_0888288C(Cpu *c); void f_088F65B4(Cpu *c); void f_08903360(Cpu *c);
void f_08932ED4(Cpu *c); void f_0893C624(Cpu *c); void f_0894C1E4(Cpu *c); void f_0894CAB4(Cpu *c);
void f_08950E50(Cpu *c); void f_0899102C(Cpu *c); void f_08997584(Cpu *c); void f_0899FF14(Cpu *c);
void f_089A84DC(Cpu *c); void f_089D2D18(Cpu *c); void f_089D8C40(Cpu *c); void f_089E0B64(Cpu *c);

/* (fighter): with +75 negative the state (+7) on, airborne, its +828 block set from the table entry
 * by +194 (+829 cleared), thrown (x 3.5 by facing, +100 4, y -0x6000) and fn; else 0x08861848. */
static void hit_throw_table(Cpu *c, uint32_t table, void (*fn)(Cpu *), uint32_t bf, uint32_t b18) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)c->r[5] >= 0) { c->r[31] = b18; f_08861848(c); }
    else {
        c->r[5] = *B(ARG(0) + 7);
        c->r[6] = 1;
        c->r[5] += 1;
        *B(ARG(0) + 7) = (uint8_t)c->r[5];
        *B(ARG(0) + 73) = (uint8_t)c->r[6];
        c->r[5] = ARG(0) + 0x334;
        *B(c->r[5] + 1) = 0;
        c->r[6] = (uint32_t)S8(ARG(0) + 194);
        c->r[7] = table;
        c->r[8] = c->r[6] + c->r[6];
        c->r[6] += c->r[8];
        c->r[6] += c->r[6];
        c->r[6] += c->r[7];
        c->r[7] = (uint32_t)S16(c->r[6] + 2);
        *H(c->r[5] + 4) = (uint16_t)c->r[7];
        c->r[7] = (uint32_t)S16(c->r[6] + 4);
        *H(c->r[5] + 8) = (uint16_t)c->r[7];
        c->r[6] = (uint32_t)S16(c->r[6]);
        c->r[7] = 0x40000;
        *H(c->r[5] + 2) = (uint16_t)c->r[6];
        *H(c->r[5] + 6) = (uint16_t)c->r[6];
        c->r[5] = c->r[7] + 0xFFFF8000u;
        c->r[6] = *B(ARG(0) + 11);
        *W(ARG(0) + 96) = c->r[5];
        if (c->r[6] == 0) {
            c->r[5] = 0 - *W(ARG(0) + 96);
            *W(ARG(0) + 96) = c->r[5];
        }
        *W(ARG(0) + 104) = 0;
        c->r[5] = 0x40000;
        c->r[6] = 0xFFFFA000u;
        *W(ARG(0) + 100) = c->r[5];
        *W(ARG(0) + 108) = c->r[6];
        c->r[31] = bf; fn(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (menu, side): the page (+8) on, the side unready (+15 / +72 / +43); the chosen side's record
 * (0x092E3EA0, or 0x092E4338 with +57 odd) takes character 0x15 on the other with +386 cleared and
 * both +415 -1 unless it already has +411 bit 5 (0x08824AA0); the side's +66 from the 0x08A0F508
 * table by its character, sound 0x10A unless that is -1 (0x08824AA0). */
SFA_FUNC(08824DA8, side_pick_char) {
    c->r[29] -= 0x20;
    c->r[6] = *H(ARG(0) + 8) + 1;
    *H(ARG(0) + 8) = (uint16_t)c->r[6];
    *B(c->r[5] + 15) = 0;
    *B(ARG(0) + 72) = 0;
    c->r[8] = 0x092E3EA0u;
    c->r[9] = (uint32_t)S8(ARG(0) + 57);
    c->r[6] = 0x092E0000u;
    c->r[7] = c->r[8];
    *B(ARG(0) + 43) = 0;
    c->r[9] &= 1;
    *W(c->r[29] + 16) = c->r[31];
    c->r[6] += 0x4338;
    if (c->r[9] == 0) { c->r[7] = c->r[6]; c->r[6] = c->r[8]; }
    c->r[8] = (uint32_t)S8(c->r[7] + 411);
    c->r[9] = c->r[8] & 0x20;
    c->r[8] |= 0x20;
    if (c->r[9] != 0) { c->r[31] = 0x08824E08u; f_08824AA0(c); }
    else {
        *B(c->r[7] + 411) = (uint8_t)c->r[8];
        c->r[8] = 0x15;
        *B(c->r[6] + 338) = (uint8_t)c->r[8];
        c->r[8] = 0xFFFFFFFFu;
        *B(c->r[6] + 386) = 0;
        *B(c->r[6] + 415) = (uint8_t)c->r[8];
        c->r[6] = (uint32_t)S8(c->r[7] + 338);
        *B(c->r[7] + 415) = (uint8_t)c->r[8];
        c->r[7] = 0x08A0F508u;
        c->r[6] += c->r[7];
        c->r[6] = (uint32_t)S8(c->r[6]);
        *B(c->r[5] + 66) = (uint8_t)c->r[6];
        if (c->r[6] == c->r[8]) { c->r[31] = 0x08824E68u; f_08824AA0(c); }
        else { ARG(0) = 0x10A; c->r[31] = 0x08824E54u; f_0887C6E4(c); }
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (tail, s0 the side, s1 the game, s2 the pick): 0x0887C708 with +155 set and +63 clear; by the mode
 * (+114): 15, 7 with +79 5 or 16 with +159 3 0x08825588 and 0x092E1282 from the pick (7 for the even
 * side); 19 0x08825588 / 0x08820EB4 into it; then 0x0882581C (game, side); s0..s2 and ra restored. */
SFA_FUNC(08825740, mode_pick_tail) {
    ARG(0) = (uint32_t)S8(c->r[16] + 155);
    if (ARG(0) != 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 63);
        if (ARG(0) == 0) { c->r[31] = 0x08825760u; f_0887C708(c); }
    }
    ARG(0) = (uint32_t)S8(c->r[17] + 114);
    c->r[5] = 0xF;
    int pick = ARG(0) == c->r[5];
    c->r[5] = 7;
    if (!pick) {
        int seven = ARG(0) == c->r[5];
        c->r[5] = 0x10;
        if (seven) {
            c->r[5] = (uint32_t)S8(c->r[16] + 79);
            c->r[6] = 5;
            pick = c->r[5] == c->r[6];
            c->r[5] = 0x10;
        }
        if (!pick) {
            int sixteen = ARG(0) == c->r[5];
            c->r[5] = 0x13;
            if (sixteen) {
                c->r[5] = (uint32_t)S8(c->r[16] + 159);
                c->r[6] = 3;
                pick = c->r[5] == c->r[6];
                c->r[5] = 0x13;
            }
        }
    }
    if (pick) {
        c->r[31] = 0x088257ACu; f_08825588(c);
        ARG(0) = (uint32_t)S8(c->r[17] + 53);
        c->r[5] = 0x092E0000u;
        c->r[6] = ARG(0) & 1;
        ARG(0) = c->r[5] + 0x1228;
        if (c->r[6] != 0) *B(ARG(0) + 154) = (uint8_t)c->r[18];
        else { c->r[5] = 7; *B(ARG(0) + 154) = (uint8_t)c->r[5]; }
        ARG(0) = c->r[17];
    } else {
        int nineteen = ARG(0) == c->r[5];
        ARG(0) = c->r[17];
        if (nineteen) {
            c->r[31] = 0x088257E4u; f_08825588(c);
            c->r[31] = 0x088257ECu; f_08820EB4(c);
            ARG(0) = 0x092E1228u;
            *B(ARG(0) + 154) = (uint8_t)c->r[2];
            ARG(0) = c->r[17];
        }
    }
    c->r[5] = c->r[16]; c->r[31] = 0x08825804u; f_0882581C(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (game, side): for the second character (bit 1 of its +112's +337) 0x0882781C, or 0x08827910 with
 * +79 set; else unless the game's +137 is set: with +146 or 0x08E759CA the page (+4) cleared,
 * 0x0881CE4C (+102, 0) and sound 0x132; then 0x088300B0 (game, side, +112, +116). */
SFA_FUNC(088279C0, side_char_step) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 28) = c->r[19];
    c->r[19] = *W(c->r[5] + 112);
    *W(c->r[29] + 24) = c->r[18];
    c->r[18] = *W(c->r[5] + 116);
    c->r[6] = (uint32_t)S8(c->r[19] + 337);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = ARG(0);
    c->r[6] &= 2;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 32) = c->r[31];
    c->r[16] = c->r[5];
    if (c->r[6] != 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 79);
        int set = ARG(0) != 0;
        ARG(0) = c->r[17];
        if (set) { c->r[5] = c->r[16]; c->r[31] = 0x08827A1Cu; f_08827910(c); }
        else { c->r[5] = c->r[16]; c->r[31] = 0x08827A0Cu; f_0882781C(c); }
        goto done;
    }
    ARG(0) = (uint32_t)S8(c->r[17] + 137);
    if (ARG(0) != 0) goto done;
    ARG(0) = (uint32_t)S8(c->r[17] + 146);
    {
        int show = ARG(0) != 0;
        ARG(0) = 0x08E70000u;
        if (!show) {
            ARG(0) = (uint32_t)S8(ARG(0) + 0x5910 + 186);
            show = ARG(0) != 0;
            ARG(0) = c->r[17];
        }
        if (show) {
            *H(c->r[17] + 4) = 0;
            ARG(0) = (uint32_t)S16(c->r[16] + 102);
            c->r[5] = 0; c->r[31] = 0x08827A5Cu; f_0881CE4C(c);
            ARG(0) = 0x132; c->r[31] = 0x08827A64u; f_0887C6E4(c);
            ARG(0) = c->r[17];
        }
    }
    c->r[5] = c->r[16];
    c->r[6] = c->r[19];
    c->r[7] = c->r[18]; c->r[31] = 0x08827A78u; f_088300B0(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[19] = *W(c->r[29] + 28);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

/* (screen): the game's return step (0x08E75910, without +93): mode 14 0x08822934 / 0x08823304 /
 * 0x0882222C with page 1 (+6), 0x0883E04C and 0x08816F5C; page 3 (+2) a cleared 0x089E0B64; else the
 * same three with +6 / +10 / +18 cleared, 0x0883E04C and 0x08816F5C. */
SFA_FUNC(0883E70C, game_return_step) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 0x08E75910u;
    c->r[5] = (uint32_t)S8(c->r[17] + 93);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = (uint32_t)S8(c->r[17] + 114);
        c->r[5] = 0xE;
        if (ARG(0) == c->r[5]) {
            c->r[31] = 0x0883E748u; f_08822934(c);
            c->r[31] = 0x0883E750u; f_08823304(c);
            c->r[31] = 0x0883E758u; f_0882222C(c);
            ARG(0) = 1;
            *H(c->r[17] + 4) = 0;
            *H(c->r[17] + 6) = (uint16_t)ARG(0);
            *H(c->r[17] + 10) = 0;
            *H(c->r[17] + 18) = 0;
            ARG(0) = c->r[16]; c->r[31] = 0x0883E774u; f_0883E04C(c);
            c->r[31] = 0x0883E77Cu; f_08816F5C(c);
        } else {
            ARG(0) = *H(c->r[17] + 2);
            c->r[5] = 3;
            if (ARG(0) == c->r[5]) {
                *H(c->r[17] + 4) = 0;
                ARG(0) = 0; c->r[5] = 0;
                c->r[6] = 0; c->r[31] = 0x0883E7A4u; f_089E0B64(c);
            } else {
                c->r[31] = 0x0883E7B4u; f_08822934(c);
                c->r[31] = 0x0883E7BCu; f_08823304(c);
                c->r[31] = 0x0883E7C4u; f_0882222C(c);
                *H(c->r[17] + 6) = 0;
                *H(c->r[17] + 10) = 0;
                *H(c->r[17] + 18) = 0;
                ARG(0) = c->r[16]; c->r[31] = 0x0883E7D8u; f_0883E04C(c);
                c->r[31] = 0x0883E7E0u; f_08816F5C(c);
            }
        }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

SFA_FUNC(08902D3C, hit_throw_3360) { hit_throw_table(c, 0x08A51560u, f_08903360, 0x08902DDCu, 0x08902DF0u); }
SFA_FUNC(08950804, hit_throw_0e50) { hit_throw_table(c, 0x08A7E838u, f_08950E50, 0x089508A4u, 0x089508B8u); }

/* (fighter): 0x0894C1E4, 0x0894CAB4; at the floor grounded and the state (+7) on with move 0x82, or
 * with +198 below +199 (and the round going, 0x088632C4 clear) state 4 and move 0x5F; else
 * 0x08861848. */
SFA_FUNC(0894C0D0, land_82_or_5f) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0894C0E4u; f_0894C1E4(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0894C0ECu; f_0894CAB4(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
    int above = c->r[5] != 0;
    ARG(0) <<= 16;
    if (above) { ARG(0) = c->r[16]; c->r[31] = 0x0894C108u; f_08861848(c); goto done; }
    c->r[5] = (uint32_t)S8(c->r[16] + 198);
    *W(c->r[16] + 20) = ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 199);
    ARG(0) = (int32_t)c->r[5] < (int32_t)ARG(0);
    *B(c->r[16] + 73) = 0;
    if (ARG(0) != 0) {
        c->r[5] = (uint32_t)S8(0x092E1235u);
        ARG(0) = (uint32_t)S8(0x092E1236u);
        c->r[6] = 0x08E75910u;
        ARG(0) = c->r[5] | ARG(0);
        c->r[5] = (uint32_t)S8(c->r[6] + 38);
        ARG(0) |= c->r[5];
        if (ARG(0) == 0) {
            ARG(0) = c->r[16]; c->r[31] = 0x0894C15Cu; f_088632C4(c);
            int set = c->r[2] != 0;
            ARG(0) = 4;
            if (!set) {
                *B(c->r[16] + 7) = (uint8_t)ARG(0);
                ARG(0) = c->r[16];
                c->r[5] = 0x5F; c->r[31] = 0x0894C174u; f_088616EC(c);
                goto done;
            }
        }
    }
    c->r[5] = *B(c->r[16] + 7);
    ARG(0) = c->r[16];
    c->r[5] += 1;
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    c->r[5] = 0x82; c->r[31] = 0x0894C194u; f_088616EC(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): with +77 set 0x0886E3CC (8, 8) for itself and its owner, +77 cleared and 0x0886B68C (0x2A):
 * set gives the state (+7) on and move 5; else with the owner's +698 clear, or 0x0886B954 after
 * 0x0886B880, the same; otherwise 0x08861848. */
SFA_FUNC(0895A2EC, hit_move5) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = c->r[16];
        c->r[5] = 8; c->r[6] = 8; c->r[31] = 0x0895A314u; f_0886E3CC(c);
        ARG(0) = *W(c->r[16] + 92);
        c->r[5] = 8; c->r[6] = 8; c->r[31] = 0x0895A324u; f_0886E3CC(c);
        *B(c->r[16] + 77) = 0;
        ARG(0) = c->r[16];
        c->r[5] = 0x2A; c->r[31] = 0x0895A334u; f_0886B68C(c);
        if (c->r[2] != 0) {
            c->r[5] = *B(c->r[16] + 7);
            ARG(0) = c->r[16];
            c->r[5] += 1;
            *B(c->r[16] + 7) = (uint8_t)c->r[5];
            c->r[5] = 5; c->r[31] = 0x0895A3A0u; f_088616EC(c);
            goto done;
        }
    }
    ARG(0) = *W(c->r[16] + 92);
    ARG(0) = (uint32_t)S8(ARG(0) + 698);
    if (ARG(0) != 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x0895A354u; f_0886B880(c);
        ARG(0) = c->r[16]; c->r[31] = 0x0895A35Cu; f_0886B954(c);
        if (c->r[2] == 0) { ARG(0) = c->r[16]; c->r[31] = 0x0895A3B8u; f_08861848(c); goto done; }
    }
    c->r[5] = *B(c->r[16] + 7);
    ARG(0) = c->r[16];
    c->r[5] += 1;
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    c->r[5] = 5; c->r[31] = 0x0895A37Cu; f_088616EC(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): with +77 set 0x0886E3CC (8, 8) for itself and its owner, +77 cleared and 0x0886B68C (snd):
 * set gives the state (+7) on and the move; else with the owner's +698 clear, or 0x0886B954 after
 * 0x0886B880, the same; otherwise 0x08861848. */
static void hit_step_move(Cpu *c, uint32_t snd, uint32_t mv, const uint32_t *r) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = c->r[16];
        c->r[5] = 8; c->r[6] = 8; c->r[31] = r[0]; f_0886E3CC(c);
        ARG(0) = *W(c->r[16] + 92);
        c->r[5] = 8; c->r[6] = 8; c->r[31] = r[1]; f_0886E3CC(c);
        *B(c->r[16] + 77) = 0;
        ARG(0) = c->r[16];
        c->r[5] = snd; c->r[31] = r[2]; f_0886B68C(c);
        if (c->r[2] != 0) {
            c->r[5] = *B(c->r[16] + 7);
            ARG(0) = c->r[16];
            c->r[5] += 1;
            *B(c->r[16] + 7) = (uint8_t)c->r[5];
            c->r[5] = mv; c->r[31] = r[3]; f_088616EC(c);
            goto done;
        }
    }
    ARG(0) = *W(c->r[16] + 92);
    ARG(0) = (uint32_t)S8(ARG(0) + 698);
    if (ARG(0) != 0) {
        ARG(0) = c->r[16]; c->r[31] = r[4]; f_0886B880(c);
        ARG(0) = c->r[16]; c->r[31] = r[5]; f_0886B954(c);
        if (c->r[2] == 0) { ARG(0) = c->r[16]; c->r[31] = r[6]; f_08861848(c); goto done; }
    }
    c->r[5] = *B(c->r[16] + 7);
    ARG(0) = c->r[16];
    c->r[5] += 1;
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    c->r[5] = mv; c->r[31] = r[7]; f_088616EC(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): with +75 negative and +78 reaching 3 the state (+7) on, airborne, +78 -1, thrown back
 * (x ±7 with step ∓1/16 by facing, +100 4, y -0x6000) and move 0x64; else 0x08861848; then fn. */
static void hit_throw_64(Cpu *c, uint32_t bm, uint32_t b18, void (*fn)(Cpu *), uint32_t bf) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    int go = 0;
    if ((int32_t)c->r[5] < 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 78);
        c->r[5] = 3;
        ARG(0) |= 1;
        c->r[6] = ARG(0) << 24;
        *B(c->r[16] + 78) = (uint8_t)ARG(0);
        ARG(0) = (uint32_t)((int32_t)c->r[6] >> 24);
        go = ARG(0) == c->r[5];
    }
    if (go) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 1;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 73) = (uint8_t)c->r[5];
        ARG(0) = 0xFFFFFFFFu;
        c->r[5] = *B(c->r[16] + 11);
        *B(c->r[16] + 78) = (uint8_t)ARG(0);
        if (c->r[5] == 0) {
            ARG(0) = 0xFFF90000u;
            c->r[5] = 0xFFFFF000u;
        } else {
            ARG(0) = 0x70000;
            c->r[5] = 0x1000;
        }
        *W(c->r[16] + 96) = ARG(0);
        *W(c->r[16] + 104) = c->r[5];
        ARG(0) = 0x40000;
        c->r[5] = 0xFFFFA000u;
        *W(c->r[16] + 100) = ARG(0);
        *W(c->r[16] + 108) = c->r[5];
        ARG(0) = c->r[16];
        c->r[5] = 0x64; c->r[31] = bm; f_088616EC(c);
    } else { ARG(0) = c->r[16]; c->r[31] = b18; f_08861848(c); }
    ARG(0) = c->r[16]; c->r[31] = bf; fn(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static const uint32_t r_0896EFA0[8] = { 0x0896EFC8u, 0x0896EFD8u, 0x0896EFE8u, 0x0896F054u,
                                        0x0896F008u, 0x0896F010u, 0x0896F06Cu, 0x0896F030u };
static const uint32_t r_089B2634[8] = { 0x089B265Cu, 0x089B266Cu, 0x089B267Cu, 0x089B26E8u,
                                        0x089B269Cu, 0x089B26A4u, 0x089B2700u, 0x089B26C4u };

SFA_FUNC(0896EFA0, hit_step_m1) { hit_step_move(c, 0x53, 1, r_0896EFA0); }

/* (obj): started from its parent (+88): the state (+4) on, layer 2, +72 set, look / colours / box
 * copied, x 0x180 ahead of it by facing at its floor, x speed 4, 0x0882196C (the 0x08A90F7C entry)
 * and 0x0888288C. */
SFA_FUNC(08981E20, spawn_ahead) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *W(c->r[16] + 88);
    ARG(0) = *B(c->r[16] + 4) + 1;
    c->r[6] = 2;
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    ARG(0) = 1;
    *B(c->r[16] + 9) = (uint8_t)c->r[6];
    *B(c->r[16] + 72) = (uint8_t)ARG(0);
    ARG(0) = *H(c->r[5] + 24); *H(c->r[16] + 24) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)S8(c->r[5] + 12); *B(c->r[16] + 12) = (uint8_t)ARG(0);
    ARG(0) = *B(c->r[5] + 13); *B(c->r[16] + 13) = (uint8_t)ARG(0);
    ARG(0) = *B(c->r[5] + 14);
    c->r[6] = *B(c->r[16] + 11);
    *B(c->r[16] + 14) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)S16(c->r[5] + 38);
    *W(c->r[29] + 20) = c->r[31];
    *H(c->r[16] + 38) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)S16(c->r[5] + 18);
    if (c->r[6] == 0) ARG(0) += 0x180;
    else ARG(0) += 0xFFFFFE80u;
    *H(c->r[16] + 18) = (uint16_t)ARG(0);
    c->r[5] = (uint32_t)S16(c->r[5] + 132);
    *H(c->r[16] + 22) = (uint16_t)c->r[5];
    ARG(0) = 0x40000;
    *W(c->r[16] + 96) = ARG(0);
    ARG(0) = 0x08A90000u;
    *W(c->r[16] + 104) = 0;
    ARG(0) += 0xCF0;
    c->r[5] = *W(ARG(0) + 652);
    ARG(0) = c->r[16]; c->r[31] = 0x08981EC4u; f_0882196C(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08981ECCu; f_0888288C(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

SFA_FUNC(08990DD8, hit_throw_64_102c) { hit_throw_64(c, 0x08990E74u, 0x08990E84u, f_0899102C, 0x08990E8Cu); }

/* (fighter): unless +77 is set, landed (0x08862004 set): the state (+7) on, +82 24, 0x092E124B 0x30,
 * grounded at the floor, 0x0886B68C (+194 * 2 + 0x80), move 0x56, 0x0886DFC4, 0x08861A14 (0x2E, 2)
 * and 0x0886E3CC (9, 5) for itself and the owner; else 0x08861848 and 0x0886DDCC. */
SFA_FUNC(08996DF8, land_e3cc_56) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    int land = 0;
    if (c->r[5] == 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x08996E18u; f_08862004(c);
        land = c->r[2] != 0;
    }
    if (land) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 0x18;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *H(c->r[16] + 82) = (uint16_t)c->r[5];
        c->r[5] = 0x092E1228u;
        ARG(0) = 0x30;
        *B(c->r[5] + 35) = (uint8_t)ARG(0);
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        ARG(0) <<= 16;
        *W(c->r[16] + 20) = ARG(0);
        c->r[5] <<= 1;
        *B(c->r[16] + 73) = 0;
        c->r[5] += 0x80;
        ARG(0) = c->r[16]; c->r[31] = 0x08996E7Cu; f_0886B68C(c);
        ARG(0) = c->r[16];
        c->r[5] = 0x56; c->r[31] = 0x08996E88u; f_088616EC(c);
        ARG(0) = c->r[16]; c->r[31] = 0x08996E90u; f_0886DFC4(c);
        ARG(0) = c->r[16];
        c->r[5] = 0x2E; c->r[6] = 2; c->r[31] = 0x08996EA0u; f_08861A14(c);
        ARG(0) = c->r[16];
        c->r[5] = 9; c->r[6] = 5; c->r[31] = 0x08996EB0u; f_0886E3CC(c);
        ARG(0) = *W(c->r[16] + 92);
        c->r[5] = 9; c->r[6] = 5; c->r[31] = 0x08996EC0u; f_0886E3CC(c);
    } else {
        ARG(0) = c->r[16]; c->r[31] = 0x08996E28u; f_08861848(c);
        ARG(0) = c->r[16]; c->r[31] = 0x08996E30u; f_0886DDCC(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

SFA_FUNC(08997330, hit_throw_64_7584) { hit_throw_64(c, 0x089973CCu, 0x089973DCu, f_08997584, 0x089973E4u); }

/* (fighter): 0x08861848, 0x0899FF14; with +77 set (cleared) nudged 32 back; landing at the floor the
 * state (+7) on, grounded with +235 / +262 cleared, 0x0887C614, nudged 16 forward and move
 * +194 + 0xC. */
SFA_FUNC(0899FDFC, nudge_land) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0899FE10u; f_08861848(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0899FE18u; f_0899FF14(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 77);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    if (c->r[5] != 0) {
        c->r[6] = *B(c->r[16] + 11);
        *B(c->r[16] + 77) = 0;
        c->r[5] = (uint32_t)S16(c->r[16] + 18);
        if (c->r[6] == 0) c->r[5] += 0xFFFFFFE0u;
        else c->r[5] += 0x20;
        *H(c->r[16] + 18) = (uint16_t)c->r[5];
    }
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    c->r[5] = (int32_t)c->r[5] < (int32_t)ARG(0);
    if (c->r[5] != 0) {
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) <<= 16;
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        *B(c->r[16] + 73) = 0;
        *W(c->r[16] + 20) = ARG(0);
        *B(c->r[16] + 235) = 0;
        *B(c->r[16] + 262) = 0;
        ARG(0) = c->r[16]; c->r[31] = 0x0899FE80u; f_0887C614(c);
        ARG(0) = *B(c->r[16] + 11);
        c->r[5] = (uint32_t)S16(c->r[16] + 18);
        if (ARG(0) == 0) ARG(0) = c->r[5] + 0xFFFFFFF0u;
        else ARG(0) = c->r[5] + 0x10;
        *H(c->r[16] + 18) = (uint16_t)ARG(0);
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        ARG(0) = c->r[16];
        c->r[5] = (c->r[5] + 0xC) & 0xFFFF;
        c->r[31] = 0x0899FEB4u; f_088616EC(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): landed (0x08862004 set): the state (+7) on, grounded at the floor, 0x092E124B 30,
 * 0x0886E3CC (9, 8) for the owner and itself, 0x0886B68C (+194 + 0x4A), move 0x17 (state 14 and
 * 0x15 for +194 2) and 0x0886DDCC; else 0x089A84DC. */
SFA_FUNC(089A7740, land_e3cc_17_15) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089A7754u; f_08862004(c);
    if (c->r[2] == 0) { ARG(0) = c->r[16]; c->r[31] = 0x089A7804u; f_089A84DC(c); }
    else {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S16(c->r[16] + 132);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *H(c->r[16] + 20) = 0;
        *B(c->r[16] + 73) = 0;
        *H(c->r[16] + 22) = (uint16_t)c->r[5];
        c->r[5] = 0x092E1228u;
        ARG(0) = 0x1E;
        *B(c->r[5] + 35) = (uint8_t)ARG(0);
        ARG(0) = *W(c->r[16] + 92);
        c->r[5] = 9; c->r[6] = 8; c->r[31] = 0x089A7798u; f_0886E3CC(c);
        ARG(0) = c->r[16];
        c->r[5] = 9; c->r[6] = 8; c->r[31] = 0x089A77A8u; f_0886E3CC(c);
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        ARG(0) = c->r[16];
        c->r[5] += 0x4A; c->r[31] = 0x089A77B8u; f_0886B68C(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 194);
        c->r[5] = 2;
        int two = ARG(0) == c->r[5];
        ARG(0) = c->r[16];
        if (two) {
            ARG(0) = 0xE;
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            ARG(0) = c->r[16];
            c->r[5] = 0x15; c->r[31] = 0x089A77DCu; f_088616EC(c);
        } else { c->r[5] = 0x17; c->r[31] = 0x089A77ECu; f_088616EC(c); }
        ARG(0) = c->r[16]; c->r[31] = 0x089A77F4u; f_0886DDCC(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

SFA_FUNC(089B2634, hit_step_m5) { hit_step_move(c, 0x5D, 5, r_089B2634); }

/* (obj): its parent's animation frame entry (0x09358BE0 +276 table) giving a new non-zero +121: with
 * the +300 table's +13 at 13 the step (+5) on and 0x089D2D18, else 0x089D8C40 (0x11, or 0xE with
 * bit 1); otherwise 0x08821AA8. */
SFA_FUNC(089D2A38, parent_frame_pick) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 88);
    c->r[5] = *W(c->r[5] + 28);
    c->r[5] = *H(c->r[5] + 8);
    c->r[6] = 0x09358BE0u;
    c->r[8] = c->r[5] + c->r[5];
    c->r[7] = *W(c->r[6] + 276);
    c->r[5] += c->r[8];
    c->r[5] <<= 2;
    c->r[5] = c->r[7] + c->r[5];
    c->r[5] = *B(c->r[5] + 1);
    *W(c->r[29] + 16) = c->r[31];
    int skip = c->r[5] == 0;
    if (!skip) {
        c->r[7] = (uint32_t)S8(ARG(0) + 121) & 0xFF;
        skip = c->r[5] == c->r[7];
    }
    if (skip) { c->r[31] = 0x089D2B00u; f_08821AA8(c); }
    else {
        *B(ARG(0) + 121) = (uint8_t)c->r[5];
        c->r[5] = *W(c->r[6] + 300);
        c->r[6] = (uint32_t)S8(ARG(0) + 121);
        c->r[7] = (c->r[6] << 5) + 0xFFFFF880u;
        c->r[5] += c->r[7];
        c->r[5] = *B(c->r[5] + 13);
        c->r[7] = 0xD;
        int thirteen = c->r[5] == c->r[7];
        c->r[5] = c->r[6] & 2;
        if (thirteen) {
            c->r[6] = *B(ARG(0) + 5) + 1;
            *B(ARG(0) + 5) = (uint8_t)c->r[6];
            c->r[31] = 0x089D2ABCu; f_089D2D18(c);
        } else if (c->r[5] == 0) { c->r[5] = 0x11; c->r[31] = 0x089D2AD8u; f_089D8C40(c); }
        else { c->r[5] = 0xE; c->r[31] = 0x089D2AECu; f_089D8C40(c); }
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (screen): its fade (+12, +14) stepped down (by 16 / 13, held at 0) and applied through 0x089E0B64;
 * returns whether a fade was running (0 to start with). */
static void fade_down(Cpu *c, uint32_t s, uint32_t bf) {
    ARG(0) = (uint32_t)S16(s + 12);
    if (ARG(0) == 0) return;
    ARG(0) += 0xFFFFFFF0u;
    c->r[5] = (uint32_t)S16(s + 14);
    *H(s + 12) = (uint16_t)ARG(0);
    c->r[5] += 0xFFFFFFF3u;
    ARG(0) = (uint32_t)S16(s + 12);
    *H(s + 14) = (uint16_t)c->r[5];
    if ((int32_t)ARG(0) < 0) {
        *H(s + 12) = 0;
        *H(s + 14) = 0;
        ARG(0) = (uint32_t)S16(s + 12);
    }
    c->r[5] = (uint32_t)S16(s + 14);
    c->r[6] = 0x01000000u;
    c->r[7] = c->r[5] << 16;
    c->r[8] = c->r[5] << 8;
    c->r[7] += c->r[8];
    ARG(0) -= c->r[6];
    c->r[5] = c->r[7] + c->r[5];
    c->r[6] = c->r[5] - c->r[6];
    c->r[5] = ARG(0); c->r[31] = bf; f_089E0B64(c);
}

/* The new game's side records reset: the active one (0x09358528, or 0x0935887C for an odd
 * 0x08E75945) cleared for 0x354 bytes; unless +93 is set the screen cleared (0x089E0B64), the camera
 * (0x08E75C48..) -1, 0x08814260, 0x08821F9C, 0x0883DA0C, page 3 (+4) with its fields cleared and
 * 0x08816F5C. */
SFA_FUNC(0883D93C, new_game_reset) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = 0x08E75910u;
    ARG(0) = (uint32_t)S8(c->r[16] + 53);
    c->r[6] = 0x09360000u;
    c->r[7] = ARG(0) & 1;
    c->r[5] = 1;
    ARG(0) = c->r[6] + 0xFFFF8410u;
    *W(c->r[29] + 20) = c->r[31];
    if (c->r[7] != 0) c->r[5] = 0;
    if (c->r[5] != 0) ARG(0) += 0x118;
    else ARG(0) += 0x46C;
    c->r[5] = 0;
    do {
        *B(ARG(0)) = 0;
        c->r[5] += 1;
        c->r[6] = c->r[5] < 0x354u;
        ARG(0) += 1;
    } while (c->r[6] != 0);
    ARG(0) = (uint32_t)S8(c->r[16] + 93);
    int skip = ARG(0) != 0;
    ARG(0) = 0;
    if (!skip) {
        c->r[5] = 0;
        c->r[6] = 0; c->r[31] = 0x0883D9ACu; f_089E0B64(c);
        c->r[5] = 0x08E70000u;
        ARG(0) = 0xFFFFFFFFu;
        c->r[6] = c->r[5] + 0x5C48;
        *H(c->r[6] + 4) = (uint16_t)ARG(0);
        *H(c->r[6] + 2) = (uint16_t)ARG(0);
        *H(c->r[5] + 23624) = (uint16_t)ARG(0);
        c->r[31] = 0x0883D9C8u; f_08814260(c);
        c->r[31] = 0x0883D9D0u; f_08821F9C(c);
        c->r[31] = 0x0883D9D8u; f_0883DA0C(c);
        ARG(0) = 3;
        *H(c->r[16] + 4) = (uint16_t)ARG(0);
        *H(c->r[16] + 22) = 0;
        *H(c->r[16] + 20) = 0;
        *H(c->r[16] + 18) = 0;
        *H(c->r[16] + 16) = 0;
        *H(c->r[16] + 8) = 0;
        *H(c->r[16] + 6) = 0;
        c->r[31] = 0x0883D9FCu; f_08816F5C(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): unless the round is stopped (0x092E124D / 0x092E125C): first its +82 wait (at the end step
 * 1 and 0x0884F708), then the +73 timer (at the end 3 again with 0x0884F738) and 0x0884F764; in step
 * 1 once +82 runs out step 0 with 0x0884F708 and 0x0884F738; then 0x088214E8 (0). */
SFA_FUNC(0884F630, blink_timers) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S8(0x092E124Du);
    c->r[5] = (uint32_t)S8(0x092E125Cu);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[6] | c->r[5];
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) == 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 82);
        c->r[5] = *B(c->r[16] + 5);
        int on = c->r[5] != 0;
        ARG(0) -= 1;
        if (!on) {
            c->r[5] = ARG(0) << 16;
            *H(c->r[16] + 82) = (uint16_t)ARG(0);
            ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
            int wait = (int32_t)ARG(0) >= 0;
            ARG(0) = 1;
            if (!wait) {
                *B(c->r[16] + 5) = (uint8_t)ARG(0);
                ARG(0) = c->r[16]; c->r[31] = 0x0884F68Cu; f_0884F708(c);
            }
            ARG(0) = (uint32_t)S8(c->r[16] + 73) - 1;
            c->r[5] = ARG(0) << 24;
            *B(c->r[16] + 73) = (uint8_t)ARG(0);
            ARG(0) = (uint32_t)((int32_t)c->r[5] >> 24);
            wait = (int32_t)ARG(0) >= 0;
            ARG(0) = 3;
            if (!wait) {
                *B(c->r[16] + 73) = (uint8_t)ARG(0);
                ARG(0) = c->r[16]; c->r[31] = 0x0884F6B4u; f_0884F738(c);
            }
            ARG(0) = c->r[16]; c->r[31] = 0x0884F6BCu; f_0884F764(c);
        } else {
            c->r[5] = ARG(0) << 16;
            *H(c->r[16] + 82) = (uint16_t)ARG(0);
            ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
            if ((int32_t)ARG(0) < 0) {
                *B(c->r[16] + 5) = 0;
                ARG(0) = c->r[16]; c->r[31] = 0x0884F6E4u; f_0884F708(c);
                ARG(0) = c->r[16]; c->r[31] = 0x0884F6ECu; f_0884F738(c);
            }
        }
    }
    ARG(0) = c->r[16];
    c->r[5] = 0; c->r[31] = 0x0884F6F8u; f_088214E8(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): unless the round is stopped: first (+6 clear) turned round, 0x088769D8 and +82 2; then the
 * +82 timer, and at its end reset to state 1/1/0/0/0 with its speeds reversed and +100 cleared;
 * 0x088768F0; then 0x08821424. */
SFA_FUNC(08876678, turn_then_reset) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 0x092E1228u;
    c->r[5] = (uint32_t)S8(ARG(0) + 37);
    *W(c->r[29] + 20) = c->r[31];
    if (c->r[5] == 0) {
        ARG(0) = (uint32_t)S8(ARG(0) + 78);
        if (ARG(0) == 0) {
            ARG(0) = *B(c->r[16] + 6);
            if (ARG(0) == 0) {
                c->r[5] = *B(c->r[16] + 11);
                ARG(0) += 1;
                *B(c->r[16] + 6) = (uint8_t)ARG(0);
                ARG(0) = c->r[5] ^ 1;
                *B(c->r[16] + 11) = (uint8_t)ARG(0);
                ARG(0) = c->r[16]; c->r[31] = 0x088766D0u; f_088769D8(c);
                ARG(0) = 2;
                *H(c->r[16] + 82) = (uint16_t)ARG(0);
            } else {
                ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
                c->r[5] = ARG(0) << 16;
                *H(c->r[16] + 82) = (uint16_t)ARG(0);
                ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
                int left = ARG(0) != 0;
                ARG(0) = 1;
                if (!left) {
                    *B(c->r[16]) = (uint8_t)ARG(0);
                    c->r[5] = *W(c->r[16] + 96);
                    *B(c->r[16] + 4) = (uint8_t)ARG(0);
                    *B(c->r[16] + 5) = 0;
                    *B(c->r[16] + 6) = 0;
                    ARG(0) = *W(c->r[16] + 104);
                    *B(c->r[16] + 7) = 0;
                    c->r[5] = 0 - c->r[5];
                    *W(c->r[16] + 96) = c->r[5];
                    ARG(0) = 0 - ARG(0);
                    *W(c->r[16] + 104) = ARG(0);
                    *W(c->r[16] + 100) = 0;
                }
            }
            ARG(0) = c->r[16]; c->r[31] = 0x0887672Cu; f_088768F0(c);
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08876734u; f_08821424(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (screen): the fade stepped; unless +93 is set 0x0880ABD4, the page (+4) on with the fade cleared,
 * 0x08823304, 0x08822934 and 0x0880AEA8 (1, 0x092D9E74, 0, 0, 0x1D); then 0x0881A614. */
SFA_FUNC(088CC19C, fade_then_page) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 32) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 36) = c->r[31];
    fade_down(c, c->r[16], 0x088CC204u);
    ARG(0) = (uint32_t)S8(c->r[16] + 93);
    if (ARG(0) == 0) {
        c->r[31] = 0x088CC218u; f_0880ABD4(c);
        ARG(0) = *H(c->r[16] + 4);
        *H(c->r[16] + 12) = 0;
        ARG(0) += 1;
        *H(c->r[16] + 4) = (uint16_t)ARG(0);
        *H(c->r[16] + 14) = 0;
        c->r[31] = 0x088CC230u; f_08823304(c);
        c->r[31] = 0x088CC238u; f_08822934(c);
        ARG(0) = 0x092D9E00u;
        c->r[5] = *W(ARG(0) + 116);
        ARG(0) = 1; c->r[6] = 0; c->r[7] = 0;
        c->r[8] = 0x1D; c->r[31] = 0x088CC258u; f_0880AEA8(c);
    }
    c->r[31] = 0x088CC260u; f_0881A614(c);
    c->r[16] = *W(c->r[29] + 32);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}

/* (screen, slot): the fade stepped; unless +93 is set 0x08809BE4 (60), the slot's +84 cleared, the
 * page (+4) on with +18 180, 0x08821F9C, a full 0x089E0B64 fade and 0x0880ABD4. */
SFA_FUNC(088CC354, fade_then_page_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = ARG(0);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = c->r[5];
    fade_down(c, c->r[17], 0x088CC3C4u);
    ARG(0) = (uint32_t)S8(c->r[17] + 93);
    if (ARG(0) == 0) {
        ARG(0) = 0x3C; c->r[31] = 0x088CC3D8u; f_08809BE4(c);
        *B(c->r[16] + 84) = 0;
        ARG(0) = *H(c->r[17] + 4);
        c->r[5] = 0xB4;
        ARG(0) += 1;
        *H(c->r[17] + 4) = (uint16_t)ARG(0);
        *H(c->r[17] + 18) = (uint16_t)c->r[5];
        c->r[31] = 0x088CC3F4u; f_08821F9C(c);
        ARG(0) = 0xFF000000u;
        c->r[5] = ARG(0);
        c->r[6] = ARG(0); c->r[31] = 0x088CC404u; f_089E0B64(c);
        c->r[31] = 0x088CC40Cu; f_0880ABD4(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter, other): with the same +373 state 7, +1 set and 0x088F65B4; else state 1, +1 set, +104
 * from x, facing from +337, a dash in from the screen edge (0x092E88B2 - 48 or + 0x1B0, x ±7), +10
 * cleared, 0x0887CF24 (+10), sound 0x221 and move 0x29. */
SFA_FUNC(088F61FC, dash_in_29) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[6] = (uint32_t)S8(c->r[16] + 373);
    c->r[7] = (uint32_t)S8(c->r[5] + 373);
    *W(c->r[29] + 20) = c->r[31];
    c->r[6] ^= c->r[7];
    int differ = c->r[6] != 0;
    ARG(0) = 1;
    if (!differ) {
        c->r[6] = 7;
        *B(c->r[16] + 7) = (uint8_t)c->r[6];
        *B(c->r[16] + 1) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; c->r[31] = 0x088F6234u; f_088F65B4(c);
    } else {
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        c->r[5] = *W(c->r[16] + 16);
        *B(c->r[16] + 1) = (uint8_t)ARG(0);
        ARG(0) = (uint32_t)S8(c->r[16] + 337);
        *W(c->r[16] + 104) = c->r[5];
        *B(c->r[16] + 11) = (uint8_t)ARG(0);
        c->r[5] = ARG(0) & 0xFF;
        ARG(0) = 0x092E88A0u;
        if (c->r[5] != 0) {
            c->r[5] = 0x70000;
            *W(c->r[16] + 96) = c->r[5];
            ARG(0) = (uint32_t)S16(ARG(0) + 18) + 0xFFFFFFD0u;
        } else {
            c->r[5] = 0xFFF90000u;
            *W(c->r[16] + 96) = c->r[5];
            ARG(0) = (uint32_t)S16(ARG(0) + 18) + 0x1B0;
        }
        *H(c->r[16] + 18) = (uint16_t)ARG(0);
        *B(c->r[16] + 10) = 0;
        c->r[5] = c->r[16] + 0xA;
        ARG(0) = c->r[16]; c->r[31] = 0x088F629Cu; f_0887CF24(c);
        c->r[5] = (uint32_t)S8(c->r[16] + 337);
        ARG(0) = c->r[16];
        c->r[6] = 0x221; c->r[31] = 0x088F62ACu; f_0887C408(c);
        ARG(0) = c->r[16];
        c->r[5] = 0x29; c->r[31] = 0x088F62B8u; f_088616EC(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x08861848; with +77 set it is cleared and a 0x08822EAC (0x77, 0) effect tied to it
 * copies its look, position (y 99 lower, x 59 ahead by facing); then 0x08932ED4. */
SFA_FUNC(08932CB8, effect_77_ahead) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08932CCCu; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        *B(c->r[16] + 77) = 0;
        ARG(0) = 0x77;
        c->r[5] = 0; c->r[31] = 0x08932CE8u; f_08822EAC(c);
        c->r[5] = c->r[2];
        if (c->r[5] != 0) {
            *W(c->r[5] + 88) = c->r[16];
            ARG(0) = (uint32_t)S8(c->r[16] + 12); *B(c->r[5] + 12) = (uint8_t)ARG(0);
            ARG(0) = *B(c->r[16] + 13); *B(c->r[5] + 13) = (uint8_t)ARG(0);
            ARG(0) = *B(c->r[16] + 14); *B(c->r[5] + 14) = (uint8_t)ARG(0);
            ARG(0) = *B(c->r[16] + 11); *B(c->r[5] + 11) = (uint8_t)ARG(0);
            ARG(0) = *H(c->r[16] + 24); *H(c->r[5] + 24) = (uint16_t)ARG(0);
            ARG(0) = *H(c->r[16] + 86); *H(c->r[5] + 86) = (uint16_t)ARG(0);
            ARG(0) = *W(c->r[16] + 164); *W(c->r[5] + 164) = ARG(0);
            ARG(0) = *W(c->r[16] + 16); *W(c->r[5] + 16) = ARG(0);
            ARG(0) = *W(c->r[16] + 20); *W(c->r[5] + 20) = ARG(0);
            c->r[6] = (uint32_t)S16(c->r[5] + 22);
            ARG(0) = (uint32_t)S16(c->r[5] + 18);
            c->r[6] += 0x63;
            *H(c->r[5] + 22) = (uint16_t)c->r[6];
            c->r[6] = *B(c->r[16] + 11);
            if (c->r[6] == 0) ARG(0) += 0xFFFFFFC5u;
            else ARG(0) += 0x3B;
            *H(c->r[5] + 18) = (uint16_t)ARG(0);
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08932D74u; f_08932ED4(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): facing from +697, +235 set, 0x08863114; unless +373 is set or +386 is -1 (0x0893C624) the
 * state (+7) on, +955 cleared, 0x0886CA2C (+194) and 0x08861674 (+194 + 0x49 with +290 bit 0, else
 * +194 + 9 with state 2 and +955 -1). */
SFA_FUNC(0893C550, move_by_194_290) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 697);
    c->r[5] = 1;
    *B(c->r[16] + 11) = (uint8_t)ARG(0);
    *B(c->r[16] + 235) = (uint8_t)c->r[5];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x0893C580u; f_08863114(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 373);
    int other = ARG(0) != 0;
    if (!other) {
        ARG(0) = (uint32_t)S8(c->r[16] + 386);
        c->r[18] = 0xFFFFFFFFu;
        other = ARG(0) == c->r[18];
    }
    if (other) { ARG(0) = c->r[16]; c->r[31] = 0x0893C60Cu; f_0893C624(c); }
    else {
        ARG(0) = *B(c->r[16] + 7);
        c->r[17] = c->r[16] + 0x3B8;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[17] + 3) = 0;
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        ARG(0) = c->r[16]; c->r[31] = 0x0893C5BCu; f_0886CA2C(c);
        c->r[5] = *H(c->r[16] + 290) & 1;
        ARG(0) = (uint32_t)S8(c->r[16] + 194);
        if (c->r[5] != 0) {
            c->r[5] = (ARG(0) + 0x49) & 0xFFFF;
            ARG(0) = c->r[16]; c->r[31] = 0x0893C5DCu; f_08861674(c);
        } else {
            c->r[5] = (ARG(0) + 9) & 0xFFFF;
            ARG(0) = c->r[16]; c->r[31] = 0x0893C5F4u; f_08861674(c);
            ARG(0) = 2;
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            *B(c->r[17] + 3) = (uint8_t)c->r[18];
        }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}
