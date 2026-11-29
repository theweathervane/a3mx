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
void f_0880B6CC(Cpu *c); void f_08821044(Cpu *c); void f_08821330(Cpu *c); void f_08821368(Cpu *c);
void f_08821424(Cpu *c); void f_088215C4(Cpu *c); void f_0882196C(Cpu *c); void f_088219B0(Cpu *c);
void f_08821AA8(Cpu *c); void f_08822D2C(Cpu *c); void f_08822EAC(Cpu *c); void f_08823338(Cpu *c);
void f_08837098(Cpu *c); void f_088389A0(Cpu *c); void f_08839308(Cpu *c); void f_0883E530(Cpu *c);
void f_0883E7F4(Cpu *c); void f_088616EC(Cpu *c); void f_08861848(Cpu *c); void f_08861A14(Cpu *c);
void f_08861BCC(Cpu *c); void f_08862004(Cpu *c); void f_0886469C(Cpu *c); void f_0886B144(Cpu *c);
void f_0886B68C(Cpu *c); void f_0886B880(Cpu *c); void f_0886B954(Cpu *c); void f_0886CA2C(Cpu *c);
void f_0886DDCC(Cpu *c); void f_0886E3CC(Cpu *c); void f_0887684C(Cpu *c); void f_08876998(Cpu *c);
void f_088769D8(Cpu *c); void f_08879C00(Cpu *c); void f_08879C8C(Cpu *c); void f_0887A10C(Cpu *c);
void f_0887C408(Cpu *c); void f_0887C4CC(Cpu *c); void f_0887C614(Cpu *c); void f_0887DD30(Cpu *c);
void f_0887DF88(Cpu *c); void f_0888288C(Cpu *c); void f_08887AFC(Cpu *c); void f_088BFCE8(Cpu *c);
void f_088D2E54(Cpu *c); void f_088D38C4(Cpu *c); void f_088D3968(Cpu *c); void f_08903360(Cpu *c);
void f_089033D4(Cpu *c); void f_089049E4(Cpu *c); void f_08919F84(Cpu *c); void f_0892EACC(Cpu *c);
void f_0892F2EC(Cpu *c); void f_0893432C(Cpu *c); void f_08937DA4(Cpu *c); void f_08939BF4(Cpu *c);
void f_0893A968(Cpu *c); void f_089438C8(Cpu *c); void f_089439DC(Cpu *c); void f_08948058(Cpu *c);
void f_0894C1E4(Cpu *c); void f_0894CAB4(Cpu *c); void f_0894CAF4(Cpu *c); void f_08950E50(Cpu *c);
void f_08950EC4(Cpu *c); void f_08951110(Cpu *c); void f_089524C4(Cpu *c); void f_08956840(Cpu *c);
void f_08956880(Cpu *c); void f_0895768C(Cpu *c); void f_08978890(Cpu *c); void f_08978A3C(Cpu *c);
void f_0897A8B4(Cpu *c); void f_0897B9AC(Cpu *c); void f_0897E3CC(Cpu *c); void f_0898A77C(Cpu *c);
void f_0898C690(Cpu *c); void f_0898F10C(Cpu *c); void f_08994A1C(Cpu *c); void f_0899E750(Cpu *c);
void f_089ADF4C(Cpu *c); void f_089D2454(Cpu *c); void f_089D2478(Cpu *c); void f_089D2D18(Cpu *c);
void f_089DBF94(Cpu *c); void f_089FB6A8(Cpu *c); void f_089FB928(Cpu *c); void f_089FBA04(Cpu *c);

/* (fighter, counter): +492 from the counter; when the owner (+92) has +536 and a live target (+228,
 * +4 set), 0x08879C00 (its +296) decides between 0x08879C8C and 0x0887A10C (fighter, counter + 2);
 * otherwise miss. */
static void target_range(Cpu *c, int above, void (*miss)(Cpu *), uint32_t bmiss, void (*hit)(Cpu *),
                         uint32_t bhit, uint32_t bc) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = ARG(0);
    ARG(0) = (uint32_t)S16(c->r[5]);
    c->r[6] = *W(c->r[17] + 92);
    *H(c->r[17] + 492) = (uint16_t)ARG(0);
    ARG(0) = c->r[6];
    c->r[6] = *B(ARG(0) + 536);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = c->r[5] + 2;
    int pick_hit = 0;
    if (c->r[6] != 0) {
        ARG(0) = *W(ARG(0) + 228);
        if (ARG(0) != 0) {
            c->r[5] = *B(ARG(0) + 4);
            int live = c->r[5] != 0;
            c->r[5] = ARG(0);
            if (live) {
                c->r[6] = *W(c->r[5] + 296);
                ARG(0) = c->r[17]; c->r[31] = bc; f_08879C00(c);
                ARG(0) = (uint32_t)S16(c->r[17] + 492);
                if (above) { ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[2]; pick_hit = ARG(0) == 0; }
                else { ARG(0) = (int32_t)c->r[2] < (int32_t)ARG(0); pick_hit = ARG(0) != 0; }
            }
        }
    }
    ARG(0) = c->r[17];
    c->r[5] = c->r[16];
    if (pick_hit) { c->r[31] = bhit; hit(c); }
    else { c->r[31] = bmiss; miss(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): with +386 set fn; else reset to state 1/0/7/3 (+236 8, +235 / +777 set, +194 2, facing
 * from +697, the owner's +127 0x14, +573 0x18) and move 0x28. */
static void reset_7_3_m28(Cpu *c, void (*fn)(Cpu *), uint32_t bf, uint32_t bm) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S8(ARG(0) + 386);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = *W(ARG(0) + 92);
    if (c->r[6] != 0) { c->r[31] = bf; fn(c); }
    else {
        c->r[6] = 1;
        *B(ARG(0) + 4) = (uint8_t)c->r[6];
        c->r[6] = 7;
        *B(ARG(0) + 5) = 0;
        c->r[7] = 3;
        *B(ARG(0) + 6) = (uint8_t)c->r[6];
        c->r[6] = 8;
        *B(ARG(0) + 7) = (uint8_t)c->r[7];
        *B(ARG(0) + 236) = (uint8_t)c->r[6];
        c->r[6] = 1;
        *B(ARG(0) + 696) = 0;
        *B(ARG(0) + 235) = (uint8_t)c->r[6];
        c->r[7] = 2;
        c->r[8] = (uint32_t)S8(ARG(0) + 697);
        *B(ARG(0) + 194) = (uint8_t)c->r[7];
        *B(ARG(0) + 127) = 0;
        *B(ARG(0) + 11) = (uint8_t)c->r[8];
        c->r[7] = 0x14;
        *B(c->r[5] + 127) = (uint8_t)c->r[7];
        c->r[5] = 0x18;
        *B(ARG(0) + 573) = (uint8_t)c->r[5];
        *B(ARG(0) + 777) = (uint8_t)c->r[6];
        c->r[5] = 0x28; c->r[31] = bm; f_088616EC(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (tail, s0 the menu, s1 the side, s2 the cursor, s3 / s4 / s5 values): at side +856 5 the timer (+20)
 * from s4, cursor step 4 and 0x08823338 (0x11, 4); else the page (+8) from the cursor's +1 + s3,
 * step 3 and 0x08823338 (0x11, 2); then 0x088389A0 (side, s5, 1), the cursor's +4 / +6 0x20,
 * 0x08887AFC and the end of frame; s0..s5 and ra restored from the 0x60 frame. */
SFA_FUNC(0883994C, cursor_pick_tail) {
    ARG(0) = (uint32_t)S8(c->r[17] + 856);
    c->r[5] = 5;
    if (ARG(0) == c->r[5]) {
        *H(c->r[16] + 20) = (uint16_t)c->r[20];
        ARG(0) = 4;
        *B(c->r[18] + 2) = (uint8_t)ARG(0);
        ARG(0) = 0x11;
        c->r[5] = 4; c->r[31] = 0x08839974u; f_08823338(c);
    } else {
        ARG(0) = *B(c->r[18] + 1);
        c->r[5] = 3;
        ARG(0) += c->r[19];
        *H(c->r[16] + 8) = (uint16_t)ARG(0);
        *B(c->r[18] + 2) = (uint8_t)c->r[5];
        ARG(0) = 0x11;
        c->r[5] = 2; c->r[31] = 0x0883999Cu; f_08823338(c);
    }
    ARG(0) = c->r[17];
    c->r[5] = c->r[21];
    c->r[6] = 1; c->r[31] = 0x088399ACu; f_088389A0(c);
    ARG(0) = 0x20;
    *H(c->r[18] + 4) = (uint16_t)ARG(0);
    *H(c->r[18] + 6) = (uint16_t)ARG(0);
    c->r[31] = 0x08839BB8u; f_08887AFC(c);
    c->r[31] = 0x08839BC0u; f_0880B6CC(c);
    c->r[16] = *W(c->r[29] + 60);
    c->r[17] = *W(c->r[29] + 64);
    c->r[18] = *W(c->r[29] + 68);
    c->r[19] = *W(c->r[29] + 72);
    c->r[20] = *W(c->r[29] + 76);
    c->r[21] = *W(c->r[29] + 80);
    c->r[31] = *W(c->r[29] + 84);
    c->r[29] += 0x60;
}

/* (tail, a0 the step, s0 the dialog): below 3 the step (+1) on with +2 cleared and 0x0883E530; at 3
 * the choice (+9) from 0x0883E7F4 (stack record, choice, 1): confirm (0x80) on 0 sound 0x2F and step
 * 5, else +2 cleared; back (0x100) clears +2; s0, s1 and ra restored from the 0x50 frame. */
SFA_FUNC(0883EF20, dialog_step_tail) {
    c->r[5] = (int32_t)ARG(0) < 3;
    int low = c->r[5] != 0;
    ARG(0) = (int32_t)ARG(0) < 4;
    if (low) {
        ARG(0) = (uint32_t)S8(c->r[16] + 1);
        *B(c->r[16] + 2) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 1) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; c->r[31] = 0x0883F0A8u; f_0883E530(c);
    } else if (ARG(0) != 0) {
        c->r[5] = (uint32_t)S8(c->r[16] + 9);
        ARG(0) = c->r[29] + 0x10;
        c->r[6] = 1; c->r[31] = 0x0883F0BCu; f_0883E7F4(c);
        ARG(0) = *W(c->r[29] + 28);
        c->r[5] = ARG(0) & 0x80;
        *B(c->r[16] + 9) = (uint8_t)c->r[2];
        if (c->r[5] != 0) {
            ARG(0) = (uint32_t)S8(c->r[16] + 9);
            int other = ARG(0) != 0;
            ARG(0) = 0;
            if (other) *B(c->r[16] + 2) = 0;
            else {
                c->r[5] = 0x2F;
                c->r[6] = 0xC0; c->r[31] = 0x0883F0E4u; f_0887C4CC(c);
                ARG(0) = 5;
                *B(c->r[16] + 1) = (uint8_t)ARG(0);
            }
        } else {
            ARG(0) &= 0x100;
            if (ARG(0) != 0) *B(c->r[16] + 2) = 0;
        }
    }
    c->r[16] = *W(c->r[29] + 60);
    c->r[17] = *W(c->r[29] + 64);
    c->r[31] = *W(c->r[29] + 68);
    c->r[29] += 0x50;
}

SFA_FUNC(08878DA4, target_range_above) { target_range(c, 1, f_08879C8C, 0x08878E34u, f_0887A10C, 0x08878E14u, 0x08878DF8u); }
SFA_FUNC(08878E48, target_range_below) { target_range(c, 0, f_0887A10C, 0x08878ED8u, f_08879C8C, 0x08878EB8u, 0x08878E9Cu); }

/* (menu, slot): the chosen side's record (0x092E3EA0, or 0x092E4338 with +53 odd) copies its
 * character, colour and +386 into its +784 entry and goes to 0x08839308; the slot's +17 cleared and
 * page 5 (+4) with +6 cleared. */
SFA_FUNC(088A2134, side_pick_page5) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S8(ARG(0) + 53);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = ARG(0);
    ARG(0) = c->r[6] & 1;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = c->r[5];
    c->r[6] = ARG(0) != 0 ? 0x092E3EA0u : 0x092E4338u;
    c->r[5] = *W(c->r[6] + 784);
    ARG(0) = (uint32_t)S8(c->r[6] + 338);
    c->r[7] = c->r[5];
    *B(c->r[7] + 1) = (uint8_t)ARG(0);
    c->r[5] = (uint32_t)S8(c->r[6] + 376);
    ARG(0) = c->r[6];
    *B(c->r[7] + 3) = (uint8_t)c->r[5];
    c->r[6] = (uint32_t)S8(c->r[6] + 386);
    c->r[5] = c->r[7];
    *B(c->r[7] + 2) = (uint8_t)c->r[6];
    c->r[31] = 0x088A21A0u; f_08839308(c);
    *B(c->r[16] + 17) = 0;
    ARG(0) = 5;
    *H(c->r[17] + 4) = (uint16_t)ARG(0);
    *H(c->r[17] + 6) = 0;
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): 0x089033D4, 0x089049E4; the +828 timer (at 0 the state (+7) on, +82 12); the +820 frame
 * count: at 0 the +821 step on (mod 8) and 0x08903360. */
SFA_FUNC(08902EA4, timer_step_3360) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08902EB8u; f_089033D4(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08902EC0u; f_089049E4(c);
    ARG(0) = c->r[16] + 0x334;
    c->r[5] = (uint32_t)S16(ARG(0) + 8) - 1;
    c->r[6] = c->r[5] << 16;
    *H(ARG(0) + 8) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)((int32_t)c->r[6] >> 16);
    if (c->r[5] == 0) {
        c->r[5] = *B(c->r[16] + 7);
        c->r[6] = 0xC;
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        *H(c->r[16] + 82) = (uint16_t)c->r[6];
    }
    c->r[5] = *B(ARG(0)) - 1;
    *B(ARG(0)) = (uint8_t)c->r[5];
    c->r[5] &= 0xFF;
    int left = c->r[5] != 0;
    c->r[5] = ARG(0);
    if (!left) {
        ARG(0) = *B(c->r[5] + 1) + 1;
        *B(c->r[5] + 1) = (uint8_t)ARG(0);
        c->r[6] = *B(c->r[5] + 1);
        ARG(0) = c->r[16];
        c->r[6] &= 7;
        *B(c->r[5] + 1) = (uint8_t)c->r[6];
        c->r[31] = 0x08902F2Cu; f_08903360(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): 0x0893432C; while its owner (+92) is above the floor the state (+7) on, +656 cleared on both,
 * the owner landed, +82 byte 4 and 0x08861A14 (obj, 0x14, 2); else 0x08861BCC. */
SFA_FUNC(08934198, owner_land_1a14_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 92);
    c->r[31] = 0x089341B4u; f_0893432C(c);
    ARG(0) = (uint32_t)S16(c->r[17] + 22);
    c->r[5] = (uint32_t)S16(c->r[17] + 132);
    ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 656) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = (uint32_t)S16(c->r[17] + 132);
        *B(c->r[17] + 73) = 0;
        *H(c->r[17] + 20) = 0;
        *H(c->r[17] + 22) = (uint16_t)ARG(0);
        *B(c->r[17] + 656) = 0;
        ARG(0) = 4;
        c->r[5] = c->r[16] + 0x52;
        *B(c->r[5]) = (uint8_t)ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = 0x14; c->r[6] = 2; c->r[31] = 0x08934208u; f_08861A14(c);
    } else { ARG(0) = c->r[16]; c->r[31] = 0x08934218u; f_08861BCC(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): landing check by 0x0894CAB4 (or 0x0894CAF4 airborne, +78 set): with it and y at the
 * floor the state (+7) on, grounded at the floor, 0x0887C614 and move 0x55; else 0x08861848. */
SFA_FUNC(0894B6B4, land_move55) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 78);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) { ARG(0) = c->r[16]; c->r[31] = 0x0894B710u; f_0894CAF4(c); }
    else { ARG(0) = c->r[16]; c->r[31] = 0x0894B6D4u; f_0894CAB4(c); }
    int land = 0;
    if (c->r[2] != 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
        land = c->r[5] == 0;
    }
    if (land) {
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) <<= 16;
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        *W(c->r[16] + 20) = ARG(0);
        *B(c->r[16] + 73) = 0;
        ARG(0) = c->r[16]; c->r[31] = 0x0894B740u; f_0887C614(c);
        ARG(0) = c->r[16];
        c->r[5] = 0x55; c->r[31] = 0x0894B74Cu; f_088616EC(c);
    } else { ARG(0) = c->r[16]; c->r[31] = 0x0894B6F8u; f_08861848(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x0894C1E4, 0x0894CAB4; at the floor state 4, grounded and move 0x5F; within 138 above
 * it the state (+7) on, 0x0887C614 and move 0x63; else 0x08861848. */
SFA_FUNC(0894BE28, land_5f_63) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0894BE3Cu; f_0894C1E4(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0894BE44u; f_0894CAB4(c);
    c->r[5] = (uint32_t)S16(c->r[16] + 132);
    ARG(0) = (uint32_t)S16(c->r[16] + 22);
    c->r[6] = (int32_t)c->r[5] < (int32_t)ARG(0);
    if (c->r[6] == 0) {
        ARG(0) = 4;
        c->r[5] <<= 16;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *W(c->r[16] + 20) = c->r[5];
        *B(c->r[16] + 73) = 0;
        ARG(0) = c->r[16]; c->r[31] = 0x0894BE74u; f_0887C614(c);
        ARG(0) = c->r[16];
        c->r[5] = 0x5F; c->r[31] = 0x0894BE80u; f_088616EC(c);
    } else {
        c->r[5] += 0x8A;
        ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
        if (ARG(0) != 0) { ARG(0) = c->r[16]; c->r[31] = 0x0894BE9Cu; f_08861848(c); }
        else {
            c->r[5] = *B(c->r[16] + 7);
            ARG(0) = c->r[16];
            c->r[5] += 1;
            *B(c->r[16] + 7) = (uint8_t)c->r[5];
            c->r[31] = 0x0894BEB4u; f_0887C614(c);
            ARG(0) = c->r[16];
            c->r[5] = 0x63; c->r[31] = 0x0894BEC0u; f_088616EC(c);
        }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): landing (0x089524C4 negative, y at the floor) state 4, 0x0887C614, grounded and move 5;
 * else with +77 set state 3 and 0x0886B144 (0x92), then 0x08861848. */
SFA_FUNC(08952350, land_m5_b144) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08952364u; f_089524C4(c);
    if ((int32_t)c->r[2] < 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
        int above = ARG(0) != 0;
        ARG(0) = 4;
        if (!above) {
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            ARG(0) = c->r[16]; c->r[31] = 0x0895238Cu; f_0887C614(c);
            ARG(0) = (uint32_t)S16(c->r[16] + 132);
            c->r[5] = 0;
            *H(c->r[16] + 22) = (uint16_t)ARG(0);
            *B(c->r[16] + 73) = 0;
            ARG(0) = 0;
            *H(c->r[16] + 20) = 0;
            ARG(0) = c->r[16];
            c->r[5] = 5; c->r[31] = 0x089523B0u; f_088616EC(c);
            goto done;
        }
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    {
        int go = ARG(0) != 0;
        ARG(0) = 3;
        if (go) {
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            ARG(0) = c->r[16];
            c->r[5] = 0x92; c->r[31] = 0x089523D4u; f_0886B144(c);
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089523DCu; f_08861848(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): step 0: once 0x0895768C is set, step 1 at the floor with +82 8, +74 set and 0x088219B0;
 * step 1: the +82 timer, at its end the state (+4) 2; then 0x08821424. */
SFA_FUNC(08957588, wait_land_free) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 5);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 1;
    if (ARG(0) == 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x089575ACu; f_0895768C(c);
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
            ARG(0) = c->r[16]; c->r[31] = 0x089575E0u; f_088219B0(c);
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
    ARG(0) = c->r[16]; c->r[31] = 0x08957618u; f_08821424(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): its +82 timer: while it lasts it rises (+20 by 2) with 0x08862004; at the end the state (+7)
 * on, +82 0x3C00, facing flipped, 0x08978A3C and move 0x2E; then 0x0886DDCC. */
SFA_FUNC(08976280, rise_then_turn) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S16(ARG(0) + 82);
    *W(c->r[29] + 16) = c->r[16];
    c->r[5] -= 1;
    c->r[16] = ARG(0);
    c->r[6] = c->r[5] << 16;
    *H(ARG(0) + 82) = (uint16_t)c->r[5];
    ARG(0) = (uint32_t)((int32_t)c->r[6] >> 16);
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = *B(c->r[16] + 11);
        ARG(0) += 1;
        c->r[6] = 0x3C00;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *H(c->r[16] + 82) = (uint16_t)c->r[6];
        ARG(0) = c->r[5] ^ 1;
        *B(c->r[16] + 11) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; c->r[31] = 0x089762D4u; f_08978A3C(c);
        ARG(0) = c->r[16];
        c->r[5] = 0x2E; c->r[31] = 0x089762E0u; f_088616EC(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089762E8u; f_0886DDCC(c);
    } else {
        ARG(0) = *W(c->r[16] + 20);
        c->r[5] = 0x20000;
        ARG(0) += c->r[5];
        *W(c->r[16] + 20) = ARG(0);
        ARG(0) = c->r[16]; c->r[31] = 0x08976304u; f_08862004(c);
        ARG(0) = c->r[16]; c->r[31] = 0x0897630Cu; f_0886DDCC(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): 0x0886B880; with +77 set cleared, 0x0886B68C (0x58) and 0x0886E3CC (8, 6) for it and its
 * owner; then with 0x0886B954 set the state (+7) on, move 0x19 and 0x0886DDCC, else 0x08978890. */
SFA_FUNC(089778F4, hit_then_move19) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 92);
    c->r[31] = 0x08977910u; f_0886B880(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        *B(c->r[16] + 77) = 0;
        ARG(0) = c->r[16];
        c->r[5] = 0x58; c->r[31] = 0x0897792Cu; f_0886B68C(c);
        ARG(0) = c->r[16];
        c->r[5] = 8; c->r[6] = 6; c->r[31] = 0x0897793Cu; f_0886E3CC(c);
        ARG(0) = c->r[17];
        c->r[5] = 8; c->r[6] = 6; c->r[31] = 0x0897794Cu; f_0886E3CC(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08977954u; f_0886B954(c);
    if (c->r[2] == 0) { ARG(0) = c->r[16]; c->r[31] = 0x08977964u; f_08978890(c); }
    else {
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 0x19; c->r[31] = 0x08977980u; f_088616EC(c);
        ARG(0) = c->r[16]; c->r[31] = 0x08977988u; f_0886DDCC(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): its owner (+92) kept at +832; when its move (+296) has +1 set and +10 is clear, +10 0xFF
 * and 0x0887DD30 with itself as owner (restored after); then 0x0897A8B4. */
SFA_FUNC(0897A818, self_owner_dd30) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *W(c->r[16] + 296);
    c->r[5] = *W(c->r[16] + 92);
    *W(c->r[29] + 20) = c->r[17];
    ARG(0) = *B(ARG(0) + 1);
    c->r[17] = c->r[16] + 0x334;
    *W(c->r[17] + 12) = c->r[5];
    c->r[5] = *W(c->r[16] + 296);
    c->r[5] = *B(c->r[5] + 1);
    *W(c->r[29] + 24) = c->r[31];
    int has = c->r[5] != 0;
    ARG(0) &= 0xFF;
    if (!has) { ARG(0) = c->r[16]; c->r[31] = 0x0897A858u; f_0897A8B4(c); }
    else {
        c->r[5] = *B(c->r[16] + 10);
        int clear = c->r[5] == 0;
        c->r[5] = ARG(0);
        if (!clear) { ARG(0) = c->r[16]; c->r[31] = 0x0897A874u; f_0897A8B4(c); }
        else {
            ARG(0) = 0xFF;
            *B(c->r[16] + 10) = (uint8_t)ARG(0);
            *W(c->r[16] + 92) = c->r[16];
            ARG(0) = c->r[16]; c->r[31] = 0x0897A890u; f_0887DD30(c);
            c->r[5] = *W(c->r[17] + 12);
            ARG(0) = c->r[16];
            *W(c->r[16] + 92) = c->r[5];
            c->r[31] = 0x0897A8A0u; f_0897A8B4(c);
        }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): with +824's top bit: 0x0897B9AC unless +373 is clear and a punch (+760 0x70) is held, then
 * state 0 with +192 2 and 0x08861848; without it, +75's top bit gives 0x08861848, else facing from
 * +697 and 0x0886469C. */
SFA_FUNC(0897B7C0, punch_or_b9ac) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 0x334 + 4);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] &= 0x80;
    if (c->r[5] != 0) {
        c->r[5] = (uint32_t)S8(ARG(0) + 373);
        if (c->r[5] != 0) { c->r[31] = 0x0897B82Cu; f_0897B9AC(c); }
        else {
            c->r[5] = *H(ARG(0) + 760) & 0x70;
            int none = c->r[5] == 0;
            c->r[5] = 2;
            if (none) { c->r[31] = 0x0897B818u; f_0897B9AC(c); }
            else {
                *B(ARG(0) + 7) = 0;
                *B(ARG(0) + 192) = (uint8_t)c->r[5];
                c->r[31] = 0x0897B804u; f_08861848(c);
            }
        }
    } else {
        c->r[5] = (uint32_t)S8(ARG(0) + 75) & 0x80;
        if (c->r[5] != 0) { c->r[31] = 0x0897B84Cu; f_08861848(c); }
        else {
            c->r[6] = (uint32_t)S8(ARG(0) + 697);
            *B(ARG(0) + 11) = (uint8_t)c->r[6];
            c->r[31] = 0x0897B860u; f_0886469C(c);
        }
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): with +386 clear reset to state 1/0/7/0 (+236 7, +235 / +777 set, +194 2, +193 cleared,
 * facing from +697, the owner's +127 0x18, +573 0x1C) and move 0xC; else 0x0898A77C. */
SFA_FUNC(0898A6E8, reset_mc_a77c) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S8(ARG(0) + 386);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = *W(ARG(0) + 92);
    if (c->r[6] != 0) { c->r[31] = 0x0898A704u; f_0898A77C(c); }
    else {
        c->r[6] = 1;
        *B(ARG(0) + 4) = (uint8_t)c->r[6];
        c->r[6] = 7;
        *B(ARG(0) + 5) = 0;
        *B(ARG(0) + 6) = (uint8_t)c->r[6];
        c->r[6] = 7;
        *B(ARG(0) + 7) = 0;
        *B(ARG(0) + 236) = (uint8_t)c->r[6];
        c->r[6] = 1;
        *B(ARG(0) + 696) = 0;
        *B(ARG(0) + 235) = (uint8_t)c->r[6];
        c->r[7] = 2;
        c->r[8] = (uint32_t)S8(ARG(0) + 697);
        *B(ARG(0) + 194) = (uint8_t)c->r[7];
        *B(ARG(0) + 127) = 0;
        *B(ARG(0) + 11) = (uint8_t)c->r[8];
        c->r[7] = 0x18;
        *B(c->r[5] + 127) = (uint8_t)c->r[7];
        c->r[5] = 0x1C;
        *B(ARG(0) + 573) = (uint8_t)c->r[5];
        *B(ARG(0) + 193) = 0;
        *B(ARG(0) + 777) = (uint8_t)c->r[6];
        c->r[5] = 0xC; c->r[31] = 0x0898A770u; f_088616EC(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(0898F078, reset_m28_f10c) { reset_7_3_m28(c, f_0898F10C, 0x0898F100u, 0x0898F0ECu); }
SFA_FUNC(08994988, reset_m28_4a1c) { reset_7_3_m28(c, f_08994A1C, 0x08994A10u, 0x089949FCu); }

/* (fighter): unless +386 is -1, state 3 and 0x0899E750; else with +77 set state 4, airborne, +77
 * cleared and thrown (+100 3, y -0x3800, x 2 back with step 1/64 by facing); then 0x08861848. */
SFA_FUNC(0899E6B8, throw_back_e750) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 386);
    c->r[6] = 0xFFFFFFFFu;
    *W(c->r[29] + 16) = c->r[31];
    int off = c->r[5] == c->r[6];
    c->r[5] = 3;
    if (!off) {
        *B(ARG(0) + 7) = (uint8_t)c->r[5];
        c->r[31] = 0x0899E6D8u; f_0899E750(c);
    } else {
        c->r[5] = (uint32_t)S8(ARG(0) + 77);
        int go = c->r[5] != 0;
        c->r[5] = 4;
        if (go) {
            c->r[6] = 1;
            *B(ARG(0) + 7) = (uint8_t)c->r[5];
            *B(ARG(0) + 73) = (uint8_t)c->r[6];
            *B(ARG(0) + 77) = 0;
            c->r[5] = 0x30000;
            *W(ARG(0) + 100) = c->r[5];
            c->r[6] = 0xFFFFC800u;
            c->r[5] = *B(ARG(0) + 11);
            *W(ARG(0) + 108) = c->r[6];
            if (c->r[5] == 0) {
                c->r[5] = 0xFFFE0000u;
                c->r[6] = 0x400;
            } else {
                c->r[5] = 0x20000;
                c->r[6] = 0xFFFFFC00u;
            }
            *W(ARG(0) + 96) = c->r[5];
            *W(ARG(0) + 104) = c->r[6];
        }
        c->r[31] = 0x0899E744u; f_08861848(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): x moved by its speed (backwards when facing 0), the speed by +104; once it turns negative
 * the state (+7) on, +262 cleared, +74 set and move 0x35; else 0x089ADF4C with +77 set, or
 * 0x08861848. */
SFA_FUNC(089ADEB0, slide_stop_35) {
    c->r[29] -= 0x20;
    c->r[7] = *B(ARG(0) + 11);
    c->r[6] = *W(ARG(0) + 16);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = *W(ARG(0) + 96);
    if (c->r[7] == 0) c->r[6] -= c->r[5];
    else c->r[6] += c->r[5];
    *W(ARG(0) + 16) = c->r[6];
    c->r[6] = *W(ARG(0) + 104);
    c->r[5] += c->r[6];
    *W(ARG(0) + 96) = c->r[5];
    if ((int32_t)c->r[5] < 0) {
        c->r[5] = *B(ARG(0) + 7);
        c->r[6] = 1;
        c->r[5] += 1;
        *B(ARG(0) + 7) = (uint8_t)c->r[5];
        *B(ARG(0) + 262) = 0;
        *B(ARG(0) + 74) = (uint8_t)c->r[6];
        c->r[5] = 0x35; c->r[31] = 0x089ADF0Cu; f_088616EC(c);
    } else {
        c->r[5] = (uint32_t)S8(ARG(0) + 77);
        if (c->r[5] != 0) { c->r[31] = 0x089ADF40u; f_089ADF4C(c); }
        else { c->r[31] = 0x089ADF2Cu; f_08861848(c); }
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): below +92 4, 0x088BFCE8 and both +12 and +14 scaled by the double at 0x08A3B170. */
SFA_FUNC(088BFC3C, scale_12_14) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 92);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (int32_t)c->r[5] < 4;
    *W(c->r[29] + 20) = c->r[18];
    *W(c->r[29] + 24) = c->r[19];
    *W(c->r[29] + 28) = c->r[31];
    if (ARG(0) != 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x088BFC6Cu; f_088BFCE8(c);
        ARG(0) = (uint32_t)S16(c->r[16] + 12); c->r[31] = 0x088BFC74u; f_089FB928(c);
        c->r[19] = *W(0x08A3B174u);
        c->r[18] = *W(0x08A3B170u);
        c->r[5] = c->r[3]; c->r[7] = c->r[19]; c->r[6] = c->r[18];
        ARG(0) = c->r[2]; c->r[31] = 0x088BFC94u; f_089FB6A8(c);
        c->r[5] = c->r[3];
        ARG(0) = c->r[2]; c->r[31] = 0x088BFCA0u; f_089FBA04(c);
        ARG(0) = (uint32_t)S16(c->r[16] + 14);
        *H(c->r[16] + 12) = (uint16_t)c->r[2];
        c->r[31] = 0x088BFCACu; f_089FB928(c);
        c->r[5] = c->r[3]; c->r[7] = c->r[19]; c->r[6] = c->r[18];
        ARG(0) = c->r[2]; c->r[31] = 0x088BFCC0u; f_089FB6A8(c);
        c->r[5] = c->r[3];
        ARG(0) = c->r[2]; c->r[31] = 0x088BFCCCu; f_089FBA04(c);
        *H(c->r[16] + 14) = (uint16_t)c->r[2];
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[18] = *W(c->r[29] + 20);
    c->r[19] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (fighter): 0x08861848; with +77 set: +537 set goes to 0x08919F84, else the state (+7) on, +82 8, a
 * dash (x 9.5, others stopped) mirrored when facing 0, +77 cleared. */
SFA_FUNC(08919EE4, dash_or_9f84) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08919EF8u; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 537);
        if (ARG(0) != 0) { ARG(0) = c->r[16]; c->r[31] = 0x08919F18u; f_08919F84(c); }
        else {
            ARG(0) = *B(c->r[16] + 7);
            c->r[5] = 8;
            ARG(0) += 1;
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            *H(c->r[16] + 82) = (uint16_t)c->r[5];
            ARG(0) = 0x98000;
            c->r[5] = 0;
            *W(c->r[16] + 96) = ARG(0);
            *B(c->r[16] + 77) = 0;
            ARG(0) = 0;
            *W(c->r[16] + 108) = 0;
            *W(c->r[16] + 104) = 0;
            c->r[5] = *B(c->r[16] + 11);
            *W(c->r[16] + 100) = 0;
            if (c->r[5] == 0) {
                ARG(0) = *W(c->r[16] + 96);
                c->r[5] = *W(c->r[16] + 104);
                ARG(0) = 0 - ARG(0);
                *W(c->r[16] + 96) = ARG(0);
                ARG(0) = 0 - c->r[5];
                *W(c->r[16] + 104) = ARG(0);
            }
        }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x0892EACC; landing (y at the floor) state 7, grounded, x set 0x60 (0x120 for the
 * second character) past 0x08821330's, move 3; else 0x08861848. */
SFA_FUNC(08929F08, land_beside_m3) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08929F20u; f_0892EACC(c);
    c->r[17] = (uint32_t)S16(c->r[16] + 132);
    ARG(0) = (uint32_t)S16(c->r[16] + 22);
    ARG(0) = (int32_t)c->r[17] < (int32_t)ARG(0);
    int above = ARG(0) != 0;
    ARG(0) = 7;
    if (above) { ARG(0) = c->r[16]; c->r[31] = 0x08929F3Cu; f_08861848(c); }
    else {
        c->r[5] = c->r[17] << 16;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = 0;
        *W(c->r[16] + 20) = c->r[5];
        c->r[5] = 0;
        *B(c->r[16] + 73) = 0;
        *H(c->r[16] + 16) = 0;
        ARG(0) = (uint32_t)S8(c->r[16] + 337);
        c->r[17] = 0x60;
        if (ARG(0) != 0) c->r[17] = 0x120;
        ARG(0) = c->r[16]; c->r[31] = 0x08929F78u; f_08821330(c);
        c->r[5] = (uint32_t)S16(c->r[2] + 18);
        ARG(0) = c->r[16];
        c->r[5] = c->r[17] + c->r[5];
        *H(c->r[16] + 18) = (uint16_t)c->r[5];
        c->r[5] = 3; c->r[31] = 0x08929F90u; f_088616EC(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj): started from its parent (+88): the state (+4) on, layer 3 (+9), colours / position / look /
 * facing / floor copied, 0x0892F2EC and 0x0882196C (the 0x08A6A798 entry). */
SFA_FUNC(0892F144, copy_parent_l3) {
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
    c->r[6] = *B(c->r[5] + 11); *B(c->r[16] + 11) = (uint8_t)c->r[6];
    ARG(0) = c->r[16];
    c->r[5] = (uint32_t)S16(c->r[5] + 132);
    *W(c->r[29] + 20) = c->r[31];
    *H(c->r[16] + 132) = (uint16_t)c->r[5];
    c->r[31] = 0x0892F1B4u; f_0892F2EC(c);
    ARG(0) = 0x08A6A780u;
    c->r[5] = *W(ARG(0) + 24);
    ARG(0) = c->r[16]; c->r[31] = 0x0892F1C8u; f_0882196C(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): the state (+7) on, +82 / +83 60, +262 set, its +912..+919 and +960 cleared,
 * 0x0886CA2C (4), 0x08837098, 0x08939BF4, 0x08937DA4 and move 0x13. */
SFA_FUNC(08937960, setup_move13) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7) + 1;
    c->r[5] = c->r[16] + 0x52;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = 0x3C;
    c->r[6] = c->r[5] + 1;
    *B(c->r[6]) = (uint8_t)ARG(0);
    *B(c->r[5]) = (uint8_t)ARG(0);
    ARG(0) = 1;
    *B(c->r[16] + 262) = (uint8_t)ARG(0);
    ARG(0) = c->r[16] + 0x3A0;
    *B(ARG(0) + 32) = 0;
    for (int i = 919; i >= 912; i--) *B(c->r[16] + (uint32_t)i) = 0;
    ARG(0) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 4; c->r[31] = 0x089379CCu; f_0886CA2C(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089379D4u; f_08837098(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089379DCu; f_08939BF4(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089379E4u; f_08937DA4(c);
    ARG(0) = c->r[16];
    c->r[5] = 0x13; c->r[31] = 0x089379F0u; f_088616EC(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): +6 on, facing flipped, +82 2, +123 cleared, 0x088769D8 and 0x0887684C with its entry from
 * the 0x08A70B04 table by +346 (the +3 one with +347 set). */
SFA_FUNC(08939F50, flip_684c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 6);
    c->r[5] = *B(c->r[16] + 11);
    ARG(0) += 1;
    *B(c->r[16] + 6) = (uint8_t)ARG(0);
    ARG(0) = c->r[5] ^ 1;
    c->r[5] = 2;
    *B(c->r[16] + 11) = (uint8_t)ARG(0);
    *H(c->r[16] + 82) = (uint16_t)c->r[5];
    *B(c->r[16] + 123) = 0;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x08939F8Cu; f_088769D8(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 346);
    c->r[6] = 0x08A70B04u;
    c->r[5] = (uint32_t)S8(c->r[16] + 347);
    int alt = c->r[5] != 0;
    ARG(0) += c->r[6];
    if (alt) {
        c->r[5] = (uint32_t)S8(ARG(0) + 3) & 0xFFFF;
        ARG(0) = c->r[16]; c->r[31] = 0x08939FBCu; f_0887684C(c);
    } else {
        c->r[5] = (uint32_t)S8(ARG(0)) & 0xFFFF;
        ARG(0) = c->r[16]; c->r[31] = 0x08939FDCu; f_0887684C(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): the state (+4) on, +344 -1, look from its parent, its handlers (0x08A6E404 / 0x08A6E478 /
 * 0x08A6E088 / 0x08A6E030), 0x08876998, grounded on layer 0, +112 0xFFF, 0x0887684C (0x10) and
 * 0x0893A968. */
SFA_FUNC(0893A8CC, setup_handlers) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 4) + 1;
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    c->r[5] = 0xFFFFFFFFu;
    ARG(0) = *W(c->r[16] + 88);
    *B(c->r[16] + 344) = (uint8_t)c->r[5];
    ARG(0) = *H(ARG(0) + 24);
    c->r[5] = 0x08A70000u;
    *H(c->r[16] + 24) = (uint16_t)ARG(0);
    ARG(0) = 0x08A6E404u; *W(c->r[16] + 352) = ARG(0);
    ARG(0) = 0x08A6E478u; *W(c->r[16] + 356) = ARG(0);
    ARG(0) = 0x08A6E088u; *W(c->r[16] + 128) = ARG(0);
    ARG(0) = 0x08A6E030u; *W(c->r[16] + 200) = ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x0893A934u; f_08876998(c);
    *B(c->r[16] + 73) = 0;
    ARG(0) = 0xFFF;
    *B(c->r[16] + 9) = 0;
    *H(c->r[16] + 112) = (uint16_t)ARG(0);
    ARG(0) = c->r[16];
    c->r[5] = 0x10; c->r[31] = 0x0893A950u; f_0887684C(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0893A958u; f_0893A968(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): with +386 clear 0x089438C8; else reset to state 1/0/7/0 (+194 2, +262 / +777 set, +573
 * 0x24), 0x089439DC (2), the owner's +127 0x20 and move 8. */
SFA_FUNC(08943830, reset_m8_39dc) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 386);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) { ARG(0) = c->r[16]; c->r[31] = 0x089438B8u; f_089438C8(c); }
    else {
        ARG(0) = 1;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
        ARG(0) = 7;
        *B(c->r[16] + 5) = 0;
        *B(c->r[16] + 6) = (uint8_t)ARG(0);
        ARG(0) = 2;
        *B(c->r[16] + 7) = 0;
        *B(c->r[16] + 194) = (uint8_t)ARG(0);
        *B(c->r[16] + 127) = 0;
        ARG(0) = 1;
        *B(c->r[16] + 696) = 0;
        c->r[5] = 0x24;
        *B(c->r[16] + 262) = (uint8_t)ARG(0);
        *B(c->r[16] + 573) = (uint8_t)c->r[5];
        *B(c->r[16] + 777) = (uint8_t)ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = 2; c->r[31] = 0x08943890u; f_089439DC(c);
        ARG(0) = *W(c->r[16] + 92);
        c->r[5] = 0x20;
        *B(ARG(0) + 127) = (uint8_t)c->r[5];
        ARG(0) = c->r[16];
        c->r[5] = 8; c->r[31] = 0x089438A8u; f_088616EC(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): without +3, freed (state 2) when 0x08948058 is set, else 0x088219B0 and 0x08821424; with it
 * the +96 wait counts down and at the end, with +75 negative, the same check (or 0x0887DF88 with
 * the +100 look), else 0x088219B0 and 0x08821424. */
SFA_FUNC(08947F84, wait_free_8058) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 3);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        c->r[31] = 0x08947FA4u; f_08948058(c);
        int set = c->r[2] != 0;
        ARG(0) = 2;
        if (set) *B(c->r[16] + 4) = (uint8_t)ARG(0);
        else {
            ARG(0) = c->r[16]; c->r[31] = 0x08947FBCu; f_088219B0(c);
            ARG(0) = c->r[16]; c->r[31] = 0x08947FC4u; f_08821424(c);
        }
    } else {
        ARG(0) = *W(c->r[16] + 96) - 1;
        *W(c->r[16] + 96) = ARG(0);
        if ((int32_t)ARG(0) < 0) {
            ARG(0) = (uint32_t)S8(c->r[16] + 75);
            if ((int32_t)ARG(0) < 0) {
                c->r[31] = 0x08948008u; f_08948058(c);
                int set = c->r[2] != 0;
                ARG(0) = 2;
                if (set) *B(c->r[16] + 4) = (uint8_t)ARG(0);
                else {
                    ARG(0) = *W(c->r[16] + 100);
                    c->r[5] = (uint32_t)S8(c->r[16] + 73);
                    *W(c->r[16] + 96) = ARG(0);
                    ARG(0) = c->r[16]; c->r[31] = 0x0894802Cu; f_0887DF88(c);
                }
            } else {
                ARG(0) = c->r[16]; c->r[31] = 0x08947FF0u; f_088219B0(c);
                ARG(0) = c->r[16]; c->r[31] = 0x08947FF8u; f_08821424(c);
            }
        }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x08950EC4, 0x089524C4; the +828 timer (at 0 the state (+7) on, +82 12); the +820 frame
 * count: at 0 the +821 step on (mod 8) and 0x08950E50. */
SFA_FUNC(0895096C, timer_step_0e50) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08950980u; f_08950EC4(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08950988u; f_089524C4(c);
    ARG(0) = c->r[16] + 0x334;
    c->r[5] = (uint32_t)S16(ARG(0) + 8) - 1;
    c->r[6] = c->r[5] << 16;
    *H(ARG(0) + 8) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)((int32_t)c->r[6] >> 16);
    if (c->r[5] == 0) {
        c->r[5] = *B(c->r[16] + 7);
        c->r[6] = 0xC;
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        *H(c->r[16] + 82) = (uint16_t)c->r[6];
    }
    c->r[5] = *B(ARG(0)) - 1;
    *B(ARG(0)) = (uint8_t)c->r[5];
    c->r[5] &= 0xFF;
    int left = c->r[5] != 0;
    c->r[5] = ARG(0);
    if (!left) {
        ARG(0) = *B(c->r[5] + 1) + 1;
        *B(c->r[5] + 1) = (uint8_t)ARG(0);
        c->r[6] = *B(c->r[5] + 1);
        ARG(0) = c->r[16];
        c->r[6] &= 7;
        *B(c->r[5] + 1) = (uint8_t)c->r[6];
        c->r[31] = 0x089509F4u; f_08950E50(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x08861848; with +77 set state 2 and +82 5, a 0x08822D2C (4, 0) piece set up by
 * 0x08951110, and with +251 set and +286 not below +662 a second one with +280 from +662. */
SFA_FUNC(08951060, pieces_1110) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08951078u; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    int go = ARG(0) != 0;
    ARG(0) = 2;
    if (go) {
        c->r[5] = 5;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *H(c->r[16] + 82) = (uint16_t)c->r[5];
        ARG(0) = c->r[16];
        c->r[5] = 4; c->r[6] = 0; c->r[31] = 0x089510A0u; f_08822D2C(c);
        c->r[17] = c->r[2];
        ARG(0) = c->r[16];
        if (c->r[17] != 0) {
            c->r[5] = c->r[17]; c->r[31] = 0x089510B4u; f_08951110(c);
            ARG(0) = (uint32_t)S8(c->r[16] + 251);
            if (ARG(0) != 0) {
                ARG(0) = (uint32_t)S16(c->r[16] + 286);
                c->r[5] = (uint32_t)S16(c->r[16] + 662);
                ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
                int low = ARG(0) != 0;
                ARG(0) = c->r[16];
                if (!low) {
                    c->r[5] = 4; c->r[6] = 0; c->r[31] = 0x089510E0u; f_08822D2C(c);
                    c->r[17] = c->r[2];
                    ARG(0) = c->r[16];
                    if (c->r[17] != 0) {
                        c->r[5] = c->r[17]; c->r[31] = 0x089510F4u; f_08951110(c);
                        ARG(0) = (uint32_t)S16(c->r[16] + 662);
                        *B(c->r[17] + 280) = (uint8_t)ARG(0);
                    }
                }
            }
        }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): 0x08956880; above the floor 0x08956840 and 0x0886E3CC (…, 4) for itself and its owner
 * from the 0x08A82F54 pair by +194; at the floor grounded, 0x0887C614 and 0x0886469C. */
SFA_FUNC(0895511C, air_e3cc_or_land) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08955134u; f_08956880(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (c->r[5] == 0) {
        *B(c->r[16] + 73) = 0;
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        ARG(0) = c->r[16]; c->r[31] = 0x089551A4u; f_0887C614(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089551ACu; f_0886469C(c);
    } else {
        ARG(0) = c->r[16]; c->r[31] = 0x08955150u; f_08956840(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 194);
        c->r[17] = 0x08A82F54u;
        ARG(0) += c->r[17];
        c->r[5] = *B(ARG(0));
        ARG(0) = c->r[16];
        c->r[6] = 4; c->r[31] = 0x08955170u; f_0886E3CC(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 194);
        c->r[5] = *W(c->r[16] + 92);
        ARG(0) += c->r[17];
        c->r[6] = *B(ARG(0) + 1);
        ARG(0) = c->r[5];
        c->r[5] = c->r[6];
        c->r[6] = 4; c->r[31] = 0x08955190u; f_0886E3CC(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj): with +77 set cleared, the state (+7) on and 0x0886B68C (0x27); then state 2 and 0x0886B144
 * (0x26) unless both that and the owner's +698 are clear; else 0x0886B880 and 0x0886B954; then
 * 0x08861848. */
SFA_FUNC(089781F8, hit_b144_26) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(ARG(0) + 92);
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    int other = 1;
    if (c->r[5] != 0) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 77) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = 0x27; c->r[31] = 0x08978234u; f_0886B68C(c);
        int set = c->r[2] != 0;
        ARG(0) = 2;
        if (!set) {
            ARG(0) = (uint32_t)S8(c->r[17] + 698);
            set = ARG(0) == 0;
            ARG(0) = 2;
            if (!set) ARG(0) = (uint32_t)S8(c->r[17] + 698);
        }
        if (set) {
            other = 0;
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            ARG(0) = c->r[16];
            c->r[5] = 0x26; c->r[31] = 0x0897825Cu; f_0886B144(c);
            ARG(0) = c->r[16]; c->r[31] = 0x08978264u; f_08861848(c);
        }
    }
    if (other) {
        ARG(0) = c->r[16]; c->r[31] = 0x08978280u; f_0886B880(c);
        ARG(0) = c->r[16]; c->r[31] = 0x08978288u; f_0886B954(c);
        ARG(0) = c->r[16]; c->r[31] = 0x08978290u; f_08861848(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): 0x0897E3CC once 0x08862004 is set; else with +77 set it is cleared: negative with the
 * +82 timer out sound 0x20F, positive counting +82 down. */
SFA_FUNC(0897E274, wait_or_e3cc) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0897E288u; f_08862004(c);
    if (c->r[2] != 0) { ARG(0) = c->r[16]; c->r[31] = 0x0897E310u; f_0897E3CC(c); }
    else {
        ARG(0) = (uint32_t)S8(c->r[16] + 77);
        c->r[5] = ARG(0);
        if (ARG(0) != 0) {
            ARG(0) = (uint32_t)S16(c->r[16] + 82);
            if ((int32_t)c->r[5] < 0) {
                *B(c->r[16] + 77) = 0;
                if (ARG(0) == 0) {
                    c->r[5] = (uint32_t)S8(c->r[16] + 337);
                    ARG(0) = c->r[16];
                    c->r[6] = 0x20F; c->r[31] = 0x0897E2BCu; f_0887C408(c);
                }
            } else {
                ARG(0) -= 1;
                c->r[5] = ARG(0) << 16;
                *B(c->r[16] + 77) = 0;
                c->r[5] = (uint32_t)((int32_t)c->r[5] >> 16);
                *H(c->r[16] + 82) = (uint16_t)ARG(0);
                ARG(0) = c->r[5] < 1u;
                ARG(0) &= 0x80;
                if (ARG(0) != 0) {
                    c->r[5] = (uint32_t)S8(c->r[16] + 196);
                    ARG(0) = c->r[16];
                    c->r[5] += 1;
                    *B(c->r[16] + 196) = (uint8_t)c->r[5];
                    c->r[5] = 0x2B; c->r[31] = 0x0897E300u; f_088616EC(c);
                }
            }
        }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): the state's (+7) handler (0x08A95854 at +192 2; else 0x08A95820, or 0x08A9583C with +193
 * 1), then 0x0898C690. */
SFA_FUNC(0898C778, by_state_c690) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = (uint32_t)S8(c->r[16] + 192);
    ARG(0) = *B(c->r[16] + 7);
    c->r[6] = 2;
    *W(c->r[29] + 20) = c->r[31];
    int two = c->r[5] == c->r[6];
    ARG(0) <<= 2;
    if (two) {
        c->r[5] = 0x08A95854u;
        ARG(0) += c->r[5];
        c->r[5] = *W(ARG(0));
        ARG(0) = c->r[16]; c->r[31] = 0x0898C7B4u; rt_call_indirect(c, c->r[5]);
    } else {
        c->r[5] = (uint32_t)S8(c->r[16] + 193);
        c->r[6] = 1;
        int one = c->r[5] == c->r[6];
        c->r[5] = 0x08A90000u;
        if (!one) {
            c->r[5] = 0x08A95820u;
            ARG(0) += c->r[5];
            c->r[5] = *W(ARG(0));
            ARG(0) = c->r[16]; c->r[31] = 0x0898C7E4u; rt_call_indirect(c, c->r[5]);
        } else {
            c->r[5] += 0x583C;
            ARG(0) += c->r[5];
            c->r[5] = *W(ARG(0));
            ARG(0) = c->r[16]; c->r[31] = 0x0898C800u; rt_call_indirect(c, c->r[5]);
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0898C808u; f_0898C690(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): layer 2, +82 cleared, x speed 4 by facing with x nudged 1 back, the 0x08822EAC (0x3E, 5)
 * effect tied to its parent, 0x0882196C (the 0x08A94BC8 entry) and 0x0888288C. */
SFA_FUNC(0898DF0C, shot_effect_3e) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 2;
    *B(c->r[16] + 9) = (uint8_t)ARG(0);
    c->r[5] = *B(c->r[16] + 11);
    *H(c->r[16] + 82) = 0;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = (uint32_t)S16(c->r[16] + 18);
    if (c->r[5] != 0) {
        c->r[5] = 0x40000;
        ARG(0) += 0xFFFFFF00u;
        *W(c->r[16] + 96) = c->r[5];
        *H(c->r[16] + 18) = (uint16_t)ARG(0);
    } else {
        c->r[5] = 0xFFFC0000u;
        ARG(0) += 0x100;
        *W(c->r[16] + 96) = c->r[5];
        *H(c->r[16] + 18) = (uint16_t)ARG(0);
    }
    ARG(0) = 0x3E;
    c->r[5] = 5; c->r[31] = 0x0898DF64u; f_08822EAC(c);
    ARG(0) = c->r[2];
    if (ARG(0) != 0) {
        c->r[5] = *W(c->r[16] + 88);
        *W(ARG(0) + 88) = c->r[5];
    }
    ARG(0) = 0x08A94BB0u;
    c->r[5] = *W(ARG(0) + 24);
    ARG(0) = c->r[16]; c->r[31] = 0x0898DF8Cu; f_0882196C(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0898DF94u; f_0888288C(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (tail, a0 the frame, s0 the obj): below 19 0x088D2E54 (6), 0x088D38C4 (-32, 16), 0x0886B68C (0x52)
 * and 0x088D3968 (-32, 0); at 19 0x088D38C4 (-16, 0x40); +77 cleared; then airborne objects land
 * once 0x08862004 is set; s0, s1 and ra restored from the 0x20 frame. */
SFA_FUNC(089B7470, frame_fx_tail) {
    c->r[5] = (int32_t)ARG(0) < 19;
    int low = c->r[5] != 0;
    ARG(0) = (int32_t)ARG(0) < 20;
    if (low) {
        ARG(0) = c->r[16];
        c->r[5] = 6; c->r[31] = 0x089B74B8u; f_088D2E54(c);
        ARG(0) = c->r[16];
        c->r[5] = 0xFFFFFFE0u; c->r[6] = 0x10; c->r[31] = 0x089B74C8u; f_088D38C4(c);
        ARG(0) = c->r[16];
        c->r[5] = 0x52; c->r[31] = 0x089B74D4u; f_0886B68C(c);
        ARG(0) = c->r[16];
        c->r[5] = 0xFFFFFFE0u; c->r[6] = 0; c->r[31] = 0x089B74E4u; f_088D3968(c);
    } else {
        int at19 = ARG(0) != 0;
        ARG(0) = c->r[16];
        if (at19) { c->r[5] = 0xFFFFFFF0u; c->r[6] = 0x40; c->r[31] = 0x089B74FCu; f_088D38C4(c); }
    }
    *B(c->r[16] + 77) = 0;
    ARG(0) = (uint32_t)S8(c->r[16] + 73);
    if (ARG(0) != 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x089B7514u; f_08862004(c);
        if (c->r[2] != 0) {
            ARG(0) = (uint32_t)S16(c->r[16] + 132);
            *B(c->r[16] + 73) = 0;
            ARG(0) <<= 16;
            *W(c->r[16] + 20) = ARG(0);
        }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj, counter): until the count, step 0 0x089D2454, steps 1 and 2 0x089D2478 (obj, counter); then
 * 0x088215C4; at the count the state (+4) 2. */
SFA_FUNC(089D23B0, until_step3_2454) {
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
        if (c->r[5] == 0) { c->r[5] = ARG(0); ARG(0) = c->r[16]; c->r[31] = 0x089D23F8u; f_089D2454(c); }
        else {
            int one = c->r[5] == c->r[6];
            c->r[6] = 2;
            if (one) { c->r[5] = ARG(0); ARG(0) = c->r[16]; c->r[31] = 0x089D2414u; f_089D2478(c); }
            else {
                int two = c->r[5] == c->r[6];
                c->r[5] = ARG(0);
                if (two) { ARG(0) = c->r[16]; c->r[31] = 0x089D242Cu; f_089D2478(c); }
            }
        }
        ARG(0) = c->r[16]; c->r[31] = 0x089D2434u; f_088215C4(c);
    } else {
        ARG(0) = 2;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): 0x08821044; falling (+100 negative) steps it on (+5); else its parent's animation frame
 * entry (0x09358BE0 +276 table) picks a new +121, with 0x089D2D18 on change; then 0x08821AA8. */
SFA_FUNC(089D2B0C, frame_pick_2d18) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089D2B20u; f_08821044(c);
    ARG(0) = *W(c->r[16] + 100);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = *B(c->r[16] + 5) + 1;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
    } else {
        ARG(0) = *W(c->r[16] + 88);
        c->r[5] = 0x09358BE0u;
        ARG(0) = *W(ARG(0) + 28);
        ARG(0) = *H(ARG(0) + 8);
        c->r[5] = *W(c->r[5] + 276);
        c->r[6] = ARG(0) + ARG(0);
        ARG(0) += c->r[6];
        ARG(0) <<= 2;
        ARG(0) = c->r[5] + ARG(0);
        ARG(0) = *B(ARG(0) + 1);
        if (ARG(0) != 0) {
            c->r[5] = (uint32_t)S8(c->r[16] + 121) & 0xFF;
            if (ARG(0) != c->r[5]) {
                *B(c->r[16] + 121) = (uint8_t)ARG(0);
                ARG(0) = c->r[16]; c->r[31] = 0x089D2B7Cu; f_089D2D18(c);
                goto done;
            }
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089D2B9Cu; f_08821AA8(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): its +83 timer: at the end the state (+4) on; else the +82 step on (mod 4), and on 0
 * 0x089DBF94 with 0 or 1 by 0x08821368's low bit. */
SFA_FUNC(089DA610, timer_flip_bf94) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[16] + 0x52;
    c->r[5] = (uint32_t)S8(ARG(0) + 1) - 1;
    c->r[6] = c->r[5] << 24;
    *B(ARG(0) + 1) = (uint8_t)c->r[5];
    c->r[5] = (uint32_t)((int32_t)c->r[6] >> 24);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    if ((int32_t)c->r[5] < 0) {
        ARG(0) = *B(c->r[16] + 4) + 1;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
    } else {
        c->r[5] = (uint32_t)S8(ARG(0)) + 1;
        *B(ARG(0)) = (uint8_t)c->r[5];
        c->r[5] = (uint32_t)S8(ARG(0)) & 3;
        *B(ARG(0)) = (uint8_t)c->r[5];
        ARG(0) = (uint32_t)S8(ARG(0));
        if (ARG(0) == 0) {
            c->r[17] = 1;
            c->r[31] = 0x089DA67Cu; f_08821368(c);
            ARG(0) = c->r[2] & 1;
            if (ARG(0) != 0) c->r[17] = 0;
            c->r[5] = c->r[17] & 0xFFFF;
            ARG(0) = c->r[16]; c->r[31] = 0x089DA694u; f_089DBF94(c);
        }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}
