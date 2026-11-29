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
void f_08809BE4(Cpu *c); void f_0880A6CC(Cpu *c); void f_0880A7B0(Cpu *c); void f_0880AA74(Cpu *c);
void f_0880AEA8(Cpu *c); void f_0880B6CC(Cpu *c); void f_08816B74(Cpu *c); void f_088179FC(Cpu *c);
void f_08818BA4(Cpu *c); void f_08821424(Cpu *c); void f_0882196C(Cpu *c); void f_088219B0(Cpu *c);
void f_08837098(Cpu *c); void f_08837690(Cpu *c); void f_0883E1EC(Cpu *c); void f_08848654(Cpu *c);
void f_088486CC(Cpu *c); void f_08861674(Cpu *c); void f_088616EC(Cpu *c); void f_08861724(Cpu *c);
void f_08861848(Cpu *c); void f_08862004(Cpu *c); void f_08863114(Cpu *c); void f_0886B100(Cpu *c);
void f_0886B68C(Cpu *c); void f_0886B880(Cpu *c); void f_0886B954(Cpu *c); void f_0886CA2C(Cpu *c);
void f_0886DDCC(Cpu *c); void f_0886DEC8(Cpu *c); void f_0886E3CC(Cpu *c); void f_088768F0(Cpu *c);
void f_088769D8(Cpu *c); void f_0887C4CC(Cpu *c); void f_0887C614(Cpu *c); void f_0887DD30(Cpu *c);
void f_08887AFC(Cpu *c); void f_088C0B70(Cpu *c); void f_088D31EC(Cpu *c); void f_088D3EC0(Cpu *c);
void f_088D5680(Cpu *c); void f_088D68C8(Cpu *c); void f_088DCD40(Cpu *c); void f_088DEB60(Cpu *c);
void f_088DFEF4(Cpu *c); void f_088E02C0(Cpu *c); void f_088E3ED8(Cpu *c); void f_08919F84(Cpu *c);
void f_0891B9E0(Cpu *c); void f_08948328(Cpu *c); void f_0894C1E4(Cpu *c); void f_0894CAB4(Cpu *c);
void f_08956840(Cpu *c); void f_08956880(Cpu *c); void f_08956FF4(Cpu *c); void f_0896947C(Cpu *c);
void f_0896BFF8(Cpu *c); void f_0897536C(Cpu *c); void f_089A0454(Cpu *c); void f_089A04A4(Cpu *c);
void f_089A04D8(Cpu *c); void f_089A080C(Cpu *c); void f_089A1F44(Cpu *c); void f_089BDA08(Cpu *c);
void f_089CA098(Cpu *c); void f_089CA26C(Cpu *c); void f_089DB2CC(Cpu *c); void f_089DB558(Cpu *c);
void f_089DC0A8(Cpu *c); void f_089DD5C8(Cpu *c);

/* (obj, parent): the state (+4) 1, +72 set, +127 from the parent's character, look / colours /
 * layer / box / facing / position / character / +164 / +148 copied, 0x08948328 (y) and the +3 handler
 * from 0x08A76728. */
SFA_FUNC(089481B8, copy_parent_by_3_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 1;
    c->r[6] = 1;
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    *B(c->r[16] + 72) = (uint8_t)c->r[6];
    ARG(0) = (uint32_t)S8(c->r[5] + 338); *B(c->r[16] + 127) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)S8(c->r[5] + 12); *B(c->r[16] + 12) = (uint8_t)ARG(0);
    ARG(0) = *B(c->r[5] + 13); *B(c->r[16] + 13) = (uint8_t)ARG(0);
    ARG(0) = *B(c->r[5] + 14); *B(c->r[16] + 14) = (uint8_t)ARG(0);
    ARG(0) = *B(c->r[5] + 11); *B(c->r[16] + 11) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)S16(c->r[5] + 38); *H(c->r[16] + 38) = (uint16_t)ARG(0);
    ARG(0) = *H(c->r[5] + 24); *H(c->r[16] + 24) = (uint16_t)ARG(0);
    ARG(0) = *B(c->r[5] + 9); *B(c->r[16] + 9) = (uint8_t)ARG(0);
    ARG(0) = *H(c->r[5] + 86); *H(c->r[16] + 86) = (uint16_t)ARG(0);
    ARG(0) = *W(c->r[5] + 164); *W(c->r[16] + 164) = ARG(0);
    ARG(0) = *W(c->r[5] + 148); *W(c->r[16] + 148) = ARG(0);
    c->r[6] = (uint32_t)S16(c->r[5] + 18); *H(c->r[16] + 18) = (uint16_t)c->r[6];
    ARG(0) = c->r[16];
    c->r[5] = (uint32_t)S16(c->r[5] + 22);
    *W(c->r[29] + 20) = c->r[31];
    *H(c->r[16] + 22) = (uint16_t)c->r[5];
    c->r[31] = 0x08948248u; f_08948328(c);
    ARG(0) = *B(c->r[16] + 3);
    c->r[5] = 0x08A76728u;
    ARG(0) <<= 2;
    ARG(0) += c->r[5];
    c->r[5] = *W(ARG(0));
    ARG(0) = c->r[16]; c->r[31] = 0x08948268u; rt_call_indirect(c, c->r[5]);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x0894CAB4 set and at the floor: grounded, 0x0887C614, state 8 with +262 cleared and
 * move 0x46; else within 72 above the floor against the +238 wall bit for its back the state (+7) on,
 * stopped vertically, 0x0887C614 and move 0x34; otherwise 0x08861848. */
SFA_FUNC(0894A6EC, land_or_wall_46) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0894A700u; f_0894CAB4(c);
    c->r[5] = (uint32_t)S16(c->r[16] + 132);
    int set = c->r[2] != 0;
    ARG(0) = (uint32_t)S16(c->r[16] + 22);
    if (set) {
        c->r[6] = (int32_t)c->r[5] < (int32_t)ARG(0);
        if (c->r[6] == 0) {
            ARG(0) = c->r[5] << 16;
            *W(c->r[16] + 20) = ARG(0);
            *B(c->r[16] + 73) = 0;
            ARG(0) = c->r[16]; c->r[31] = 0x0894A72Cu; f_0887C614(c);
            ARG(0) = 8;
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            *B(c->r[16] + 262) = 0;
            ARG(0) = c->r[16];
            c->r[5] = 0x46; c->r[31] = 0x0894A744u; f_088616EC(c);
            goto done;
        }
    }
    c->r[5] += 0x48;
    ARG(0) = (int32_t)c->r[5] < (int32_t)ARG(0);
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 11) ^ 1;
        c->r[5] = (uint32_t)S8(c->r[16] + 238);
        c->r[6] = 1;
        ARG(0) = c->r[6] << (ARG(0) & 31);
        ARG(0) = c->r[5] & ARG(0);
        if (ARG(0) != 0) {
            ARG(0) = *B(c->r[16] + 7);
            *W(c->r[16] + 100) = 0;
            ARG(0) += 1;
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            *W(c->r[16] + 108) = 0;
            ARG(0) = c->r[16]; c->r[31] = 0x0894A7A4u; f_0887C614(c);
            ARG(0) = c->r[16];
            c->r[5] = 0x34; c->r[31] = 0x0894A7B0u; f_088616EC(c);
            goto done;
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0894A784u; f_08861848(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x0894C1E4; 0x0894CAB4 set and at the floor: state 10 grounded, 0x0887C614 and move
 * 0x82; else within 72 above the floor against the +238 wall bit for its back the state (+7) on,
 * stopped vertically, 0x0887C614 and move 0x61; otherwise 0x08861848. */
SFA_FUNC(0894BBA8, land_or_wall_82) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0894BBBCu; f_0894C1E4(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0894BBC4u; f_0894CAB4(c);
    c->r[5] = (uint32_t)S16(c->r[16] + 132);
    int set = c->r[2] != 0;
    ARG(0) = (uint32_t)S16(c->r[16] + 22);
    if (set) {
        c->r[6] = (int32_t)c->r[5] < (int32_t)ARG(0);
        if (c->r[6] == 0) {
            ARG(0) = 0xA;
            c->r[5] <<= 16;
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            *W(c->r[16] + 20) = c->r[5];
            *B(c->r[16] + 73) = 0;
            ARG(0) = c->r[16]; c->r[31] = 0x0894BBF8u; f_0887C614(c);
            ARG(0) = c->r[16];
            c->r[5] = 0x82; c->r[31] = 0x0894BC04u; f_088616EC(c);
            goto done;
        }
    }
    c->r[5] += 0x48;
    ARG(0) = (int32_t)c->r[5] < (int32_t)ARG(0);
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 11) ^ 1;
        c->r[5] = (uint32_t)S8(c->r[16] + 238);
        c->r[6] = 1;
        ARG(0) = c->r[6] << (ARG(0) & 31);
        ARG(0) = c->r[5] & ARG(0);
        if (ARG(0) != 0) {
            ARG(0) = *B(c->r[16] + 7);
            *W(c->r[16] + 100) = 0;
            ARG(0) += 1;
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            *W(c->r[16] + 108) = 0;
            ARG(0) = c->r[16]; c->r[31] = 0x0894BC64u; f_0887C614(c);
            ARG(0) = c->r[16];
            c->r[5] = 0x61; c->r[31] = 0x0894BC70u; f_088616EC(c);
            goto done;
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0894BC44u; f_08861848(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): +1 cleared; for another character than its parent's 0x08956FF4; while the parent's move
 * (+296) shows piece +10 it sits on the parent (+1 set) and on a new piece 0x0882196C from the
 * 0x08A7EBC0 table (0x08A7EDCC with +386 negative), else 0x088219B0; without a piece +78 cleared. */
SFA_FUNC(08956F1C, follow_parent_piece) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 88);
    *B(ARG(0) + 1) = 0;
    c->r[6] = *B(ARG(0) + 3);
    c->r[7] = (uint32_t)S8(c->r[5] + 338);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[6] != c->r[7]) { c->r[31] = 0x08956F44u; f_08956FF4(c); goto done; }
    c->r[6] = *W(c->r[5] + 296);
    c->r[6] = *B(c->r[6] + 10);
    if (c->r[6] == 0) { *B(ARG(0) + 78) = 0; goto done; }
    c->r[7] = (uint32_t)S16(c->r[5] + 18);
    c->r[8] = 1;
    *H(ARG(0) + 18) = (uint16_t)c->r[7];
    c->r[7] = (uint32_t)S16(c->r[5] + 22);
    *H(ARG(0) + 22) = (uint16_t)c->r[7];
    c->r[7] = *B(c->r[5] + 11);
    c->r[9] = (uint32_t)S8(ARG(0) + 78);
    *B(ARG(0) + 11) = (uint8_t)c->r[7];
    *B(ARG(0) + 1) = (uint8_t)c->r[8];
    if (c->r[6] == c->r[9]) { c->r[31] = 0x08956FE8u; f_088219B0(c); goto done; }
    *B(ARG(0) + 78) = (uint8_t)c->r[6];
    c->r[7] = (uint32_t)S8(c->r[5] + 386);
    c->r[5] = c->r[6] << 2;
    if ((int32_t)c->r[7] >= 0) {
        c->r[6] = 0x08A7EBC0u;
        c->r[5] += c->r[6];
        c->r[5] = *W(c->r[5]);
        c->r[31] = 0x08956FB4u; f_0882196C(c);
    } else {
        c->r[6] = 0x08A7EDCCu;
        c->r[5] += c->r[6];
        c->r[5] = *W(c->r[5]);
        c->r[31] = 0x08956FD4u; f_0882196C(c);
    }
done:
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): without +77 0x0896947C; negative +77 (cleared) 0x0886B68C (0x58), 0x092E124B 0x18,
 * 0x0896947C and 0x0886E3CC (9, 8) for itself and the owner; positive the state (+7) on and thrown
 * (x 2, +100 8, y -1/2). */
SFA_FUNC(089693AC, hit_or_throw) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 92);
    if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = 0x089693D4u; f_0896947C(c); goto done; }
    if ((int32_t)ARG(0) >= 0) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 77) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = 0x20000;
        *W(c->r[16] + 96) = ARG(0);
        ARG(0) = 0x80000;
        *W(c->r[16] + 100) = ARG(0);
        ARG(0) = 0xFFFF8000u;
        *W(c->r[16] + 104) = 0;
        *W(c->r[16] + 108) = ARG(0);
    } else {
        *B(c->r[16] + 77) = 0;
        ARG(0) = c->r[16];
        c->r[5] = 0x58; c->r[31] = 0x08969400u; f_0886B68C(c);
        c->r[5] = 0x092E1228u;
        ARG(0) = 0x18;
        *B(c->r[5] + 35) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; c->r[31] = 0x08969418u; f_0896947C(c);
        ARG(0) = c->r[16];
        c->r[5] = 9; c->r[6] = 8; c->r[31] = 0x08969428u; f_0886E3CC(c);
        ARG(0) = c->r[17];
        c->r[5] = 9; c->r[6] = 8; c->r[31] = 0x08969438u; f_0886E3CC(c);
    }
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj): 0x08862004, it rises (+20 by 2.9375), 0x0897536C; the +82 timer: at its end the state (+7)
 * on, +123 cleared, placed 46 ahead of its parent and 94 lower and move 0x29; else 0x08861848. */
SFA_FUNC(08974AF0, rise_then_place) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 88);
    c->r[31] = 0x08974B0Cu; f_08862004(c);
    ARG(0) = *W(c->r[16] + 20);
    c->r[5] = 0x2F000;
    ARG(0) += c->r[5];
    *W(c->r[16] + 20) = ARG(0);
    ARG(0) = c->r[16]; c->r[31] = 0x08974B28u; f_0897536C(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
    c->r[5] = ARG(0) << 16;
    *H(c->r[16] + 82) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
    if (ARG(0) != 0) { ARG(0) = c->r[16]; c->r[31] = 0x08974B4Cu; f_08861848(c); }
    else {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 123) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = (uint32_t)S16(c->r[17] + 18);
        c->r[6] = *B(c->r[16] + 11);
        *H(c->r[16] + 18) = (uint16_t)ARG(0);
        c->r[5] = (uint32_t)S16(c->r[16] + 18);
        ARG(0) = 0x2E;
        if (c->r[6] != 0) ARG(0) = 0xFFFFFFD2u;
        ARG(0) = c->r[5] + ARG(0);
        *H(c->r[16] + 18) = (uint16_t)ARG(0);
        ARG(0) = (uint32_t)S16(c->r[17] + 22);
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        ARG(0) = c->r[16];
        c->r[5] += 0x5E;
        *H(c->r[16] + 22) = (uint16_t)c->r[5];
        c->r[5] = 0x29; c->r[31] = 0x08974BA4u; f_088616EC(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj): landed (0x08862004) it stops at the floor; 0x089A1F44 set puts the owner on its floor;
 * with +77 set the state (+7) on, nudged 32 back, 0x08861848 and 0x0886DDCC; else 0x08861848 and
 * 0x0886DEC8. */
SFA_FUNC(089A1D7C, land_hold_owner) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 92);
    c->r[31] = 0x089A1D98u; f_08862004(c);
    if (c->r[2] != 0) {
        *W(c->r[16] + 108) = 0;
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        *W(c->r[16] + 104) = 0;
        *W(c->r[16] + 100) = 0;
        *W(c->r[16] + 96) = 0;
        *B(c->r[16] + 73) = 0;
        ARG(0) <<= 16;
        *W(c->r[16] + 20) = ARG(0);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089A1DC8u; f_089A1F44(c);
    if (c->r[2] != 0) {
        ARG(0) = (uint32_t)S16(c->r[17] + 132) << 16;
        *W(c->r[17] + 20) = ARG(0);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x089A1DF0u; f_08861848(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089A1DF8u; f_0886DEC8(c);
    } else {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = *B(c->r[16] + 11);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = (uint32_t)S16(c->r[16] + 18);
        if (c->r[5] == 0) ARG(0) += 0xFFFFFFE0u;
        else ARG(0) += 0x20;
        *H(c->r[16] + 18) = (uint16_t)ARG(0);
        ARG(0) = c->r[16]; c->r[31] = 0x089A1E30u; f_08861848(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089A1E38u; f_0886DDCC(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj, arg): while inside its x / y bounds (+124..+130 against +112 / +114, by speed sign) it moves
 * by its speeds (+124 / +128 words), else the step (+5) on; then 0x089DB558 (obj, arg). */
SFA_FUNC(089DB494, move_in_bounds) {
    c->r[29] -= 0x20;
    c->r[9] = ARG(0) + 0x7C;
    c->r[8] = (uint32_t)S16(c->r[9] + 2);
    c->r[10] = (uint32_t)S16(ARG(0) + 112);
    c->r[11] = c->r[5];
    c->r[6] = *W(ARG(0) + 96);
    c->r[5] = ARG(0);
    c->r[7] = c->r[10];
    *W(c->r[29] + 16) = c->r[31];
    ARG(0) = c->r[11];
    if ((int32_t)c->r[6] < 0) { c->r[7] = c->r[8]; c->r[8] = c->r[10]; }
    c->r[7] = (int32_t)c->r[7] < (int32_t)c->r[8];
    int out = c->r[7] != 0;
    if (!out) {
        c->r[8] = (uint32_t)S16(c->r[9] + 6);
        c->r[10] = (uint32_t)S16(c->r[5] + 114);
        c->r[11] = *W(c->r[5] + 100);
        c->r[7] = c->r[10];
        if ((int32_t)c->r[11] < 0) { c->r[7] = c->r[8]; c->r[8] = c->r[10]; }
        c->r[7] = (int32_t)c->r[7] < (int32_t)c->r[8];
        out = c->r[7] != 0;
        c->r[7] = ARG(0);
        if (!out) {
            ARG(0) = *W(c->r[9]);
            c->r[8] = *W(c->r[9] + 4);
            ARG(0) += c->r[6];
            *W(c->r[9]) = ARG(0);
            c->r[6] = *W(c->r[5] + 100);
            ARG(0) = c->r[5];
            c->r[5] = c->r[8] + c->r[6];
            *W(c->r[9] + 4) = c->r[5];
            c->r[5] = c->r[7]; c->r[31] = 0x089DB524u; f_089DB558(c);
            goto done;
        }
    }
    c->r[7] = *B(c->r[5] + 5);
    c->r[6] = ARG(0);
    c->r[7] += 1;
    ARG(0) = c->r[5];
    *B(c->r[5] + 5) = (uint8_t)c->r[7];
    c->r[5] = c->r[6]; c->r[31] = 0x089DB54Cu; f_089DB558(c);
done:
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj, counter): until the +119 count, step 0 to 1 (+82 cleared); at step 1 the +83 count runs to
 * 8 (then step 2), on odd counts 0x089DD5C8 and the +82 step on (mod 8); at the count the state (+4)
 * 2. */
SFA_FUNC(089DCC70, step_blink_d5c8) {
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
                c->r[6] = 8;
                c->r[7] = c->r[5] << 24;
                *B(c->r[16]) = (uint8_t)c->r[5];
                c->r[5] = (uint32_t)((int32_t)c->r[7] >> 24);
                if (c->r[5] == c->r[6]) {
                    c->r[5] = *B(ARG(0) + 5) + 1;
                    *B(ARG(0) + 5) = (uint8_t)c->r[5];
                } else {
                    c->r[5] = *B(c->r[17] + 1) & 1;
                    if (c->r[5] != 0) {
                        c->r[31] = 0x089DCD00u; f_089DD5C8(c);
                        ARG(0) = ((uint32_t)S8(c->r[17]) + 1) & 7;
                        *B(c->r[17]) = (uint8_t)ARG(0);
                        *B(c->r[16]) = 0;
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

/* The cursor (s0) +40 from the 0x08A3E810 table at +45 * 3 + +46 when its 0x08A3E850 bit is in
 * +16 (else -1); then 0x08837690, 0x08887AFC and the end of frame; s0..s2 and ra restored. */
static void menu_cursor_end(Cpu *c) {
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

/* (tail, s0 the cursor, s1 the menu, s2 the presses): the first bit sets page v1 (+8 of the menu),
 * else the second page v2, each with sound 0x38; then the cursor's end. */
static void menu_two_bits(Cpu *c, uint32_t m1, uint32_t v1, uint32_t b1, uint32_t m2, uint32_t v2,
                          uint32_t b2) {
    ARG(0) = c->r[18] & m1;
    int first = ARG(0) != 0;
    ARG(0) = c->r[18] & m2;
    if (first) {
        ARG(0) = v1;
        *H(c->r[17] + 8) = (uint16_t)ARG(0);
        ARG(0) = 0; c->r[5] = 0x38;
        c->r[6] = 0xC0; c->r[31] = b1; f_0887C4CC(c);
    } else {
        int second = ARG(0) != 0;
        ARG(0) = v2;
        if (second) {
            *H(c->r[17] + 8) = (uint16_t)ARG(0);
            ARG(0) = 0; c->r[5] = 0x38;
            c->r[6] = 0xC0; c->r[31] = b2; f_0887C4CC(c);
        }
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 45);
    menu_cursor_end(c);
}

/* The 0x08A3EA04 menu text by +42 + +43 drawn at (2, 0x30, 4, 9). */
static void menu_box_text(Cpu *c, uint32_t b) {
    ARG(0) = *B(c->r[16] + 42);
    c->r[5] = *B(c->r[16] + 43);
    c->r[6] = 0x08A40000u;
    ARG(0) = (ARG(0) + c->r[5]) << 2;
    c->r[5] = c->r[6] + 0xFFFFEA04u;
    ARG(0) += c->r[5];
    ARG(0) = *W(ARG(0));
    c->r[5] = 2; c->r[6] = 0x30; c->r[7] = 4; c->r[8] = 9;
    c->r[31] = b; f_0880A6CC(c);
}

/* (task): the 0x089FE0B8 message and 0x0880A7B0 (0, 0x98, 0xB4) drawn; then by 0x08818BA4: -1 step
 * 0; 1 with +9 not negative: without 0x088179FC (0) step 1 with +4 0x13, else without 0x08816B74
 * (0, 2) step 1 with +4 0x35; negative +9 step 0. */
SFA_FUNC(08818918, io_check_step_msg) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 32) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 36) = c->r[17];
    ARG(0) = 0x08A00000u;
    c->r[17] = 1;
    c->r[5] = 1; c->r[6] = 0x68; c->r[7] = 0xCA; c->r[8] = 0xB;
    *W(c->r[29] + 40) = c->r[31];
    ARG(0) += 0xFFFFE0B8u; c->r[31] = 0x0881894Cu; f_0880A6CC(c);
    ARG(0) = 0; c->r[5] = 0x98;
    c->r[6] = 0xB4; c->r[31] = 0x0881895Cu; f_0880A7B0(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08818964u; f_08818BA4(c);
    ARG(0) = c->r[2];
    c->r[5] = 0xFFFFFFFFu;
    if (ARG(0) == c->r[5]) { *B(c->r[16] + 2) = 0; goto done; }
    if (ARG(0) != c->r[17]) goto done;
    ARG(0) = (uint32_t)S8(c->r[16] + 9);
    if ((int32_t)ARG(0) < 0) { *B(c->r[16] + 2) = 0; goto done; }
    ARG(0) = 0; c->r[31] = 0x088189A0u; f_088179FC(c);
    {
        int none = c->r[2] == 0;
        ARG(0) = 0x13;
        if (none) { *B(c->r[16] + 2) = (uint8_t)c->r[17]; *B(c->r[16] + 4) = (uint8_t)ARG(0); goto done; }
    }
    ARG(0) = 0;
    c->r[5] = 2; c->r[31] = 0x088189B4u; f_08816B74(c);
    {
        int none = c->r[2] == 0;
        ARG(0) = 0x35;
        if (none) { *B(c->r[16] + 2) = (uint8_t)c->r[17]; *B(c->r[16] + 4) = (uint8_t)ARG(0); }
    }
done:
    c->r[16] = *W(c->r[29] + 32);
    c->r[17] = *W(c->r[29] + 36);
    c->r[31] = *W(c->r[29] + 40);
    c->r[29] += 0x30;
}

/* (menu): the presses of the chosen pad (0x08E75BAC, or 0x08E75BD8 for an even 0x08E75945): left /
 * right flip the choice (+10) with sound 0x38; confirm (0x80) sound 0x39 after 0x08809BE4 (30) and
 * the choice's step (0x0880AA74 with +8 on, or 0x0883E1EC with +6 on and +18 30). */
SFA_FUNC(0883AFF4, yes_no_pick) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 53);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 0x08E70000u;
    c->r[5] &= 1;
    c->r[17] += 0x5BA0;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) c->r[17] = *W(c->r[17] + 12) & 0xFFFF;
    else c->r[17] = *W(c->r[17] + 56) & 0xFFFF;
    ARG(0) = c->r[17] & 3;
    int lr = ARG(0) != 0;
    ARG(0) = c->r[17] & 0x80;
    if (lr) {
        ARG(0) = 0; c->r[5] = 0x38;
        c->r[6] = 0xC0; c->r[31] = 0x0883B04Cu; f_0887C4CC(c);
        ARG(0) = *H(c->r[16] + 10) ^ 1;
        *H(c->r[16] + 10) = (uint16_t)ARG(0);
        ARG(0) = c->r[17] & 0x80;
    }
    if (ARG(0) != 0) {
        ARG(0) = 0x1E; c->r[31] = 0x0883B06Cu; f_08809BE4(c);
        ARG(0) = 0; c->r[5] = 0x39;
        c->r[6] = 0xC0; c->r[31] = 0x0883B07Cu; f_0887C4CC(c);
        ARG(0) = *H(c->r[16] + 10);
        if (ARG(0) == 0) {
            c->r[31] = 0x0883B090u; f_0880AA74(c);
            ARG(0) = *H(c->r[16] + 8) + 1;
            *H(c->r[16] + 8) = (uint16_t)ARG(0);
        } else {
            c->r[31] = 0x0883B0A8u; f_0883E1EC(c);
            ARG(0) = *H(c->r[16] + 6);
            c->r[5] = 0x1E;
            ARG(0) += 1;
            *H(c->r[16] + 6) = (uint16_t)ARG(0);
            *H(c->r[16] + 18) = (uint16_t)c->r[5];
        }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (tail, a1 the row, s0 the menu, s2 the row): the value (+6) 3 for rows below 3 (else 0); at 3 by
 * the page (+4): 1 value 2, 0 / 2 value 0; sound 0x38 and the menu's texts drawn; s0..s3 and ra
 * restored from the 0x30 frame. */
SFA_FUNC(08849C24, menu_row_tail_b) {
    ARG(0) = (int32_t)c->r[5] < 3;
    int low = ARG(0) != 0;
    ARG(0) = 3;
    if (low) *B(c->r[16] + 6) = (uint8_t)ARG(0);
    else *B(c->r[16] + 6) = 0;
    ARG(0) = *B(c->r[16] + 6);
    c->r[5] = 3;
    int three = ARG(0) == c->r[5];
    ARG(0) = 6;
    if (three) {
        ARG(0) = *B(c->r[16] + 4);
        c->r[5] = (int32_t)ARG(0) < 2;
        int clear = 0, set2 = 0;
        if (c->r[5] != 0) {
            int nonpos = (int32_t)ARG(0) <= 0;
            ARG(0) = 2;
            if (nonpos) clear = 1; else set2 = 1;
        } else {
            ARG(0) = (int32_t)ARG(0) < 3;
            int two = ARG(0) != 0;
            ARG(0) = 6;
            if (!two) clear = 1;
        }
        if (set2) *B(c->r[16] + 6) = (uint8_t)ARG(0);
        if (clear) *B(c->r[16] + 6) = 0;
        if (set2 || clear) ARG(0) = 6;
    }
    c->r[5] = 0x38;
    c->r[6] = 0xC0; c->r[31] = 0x08849C8Cu; f_0887C4CC(c);
    ARG(0) = 0x08A10000u;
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

/* (obj): the state (+4) on, layer 0 with look 7 and colours (-1, 0x11), 0x088C0B70, x 0x158 (0xA0
 * from +3 17), y from the 0x08A3B446 table by +3, +86 0x12, +148 3, +164 cleared and 0x0880AEA8 (0,
 * 0x092D9E48 + 0x200, 0, 0x11, 0x14). */
SFA_FUNC(088C0A58, setup_by_3_aea8_b) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 32) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 4);
    *H(c->r[16] + 38) = 0;
    ARG(0) += 1;
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    *B(c->r[16] + 15) = 0;
    *B(c->r[16] + 14) = 0;
    ARG(0) = 0xFFFFFFFFu;
    *B(c->r[16] + 9) = 0;
    c->r[5] = 0x11;
    *B(c->r[16] + 12) = (uint8_t)ARG(0);
    ARG(0) = 7;
    *B(c->r[16] + 13) = (uint8_t)c->r[5];
    *H(c->r[16] + 24) = (uint16_t)ARG(0);
    *W(c->r[29] + 36) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x088C0AA4u; f_088C0B70(c);
    c->r[5] = 0x158;
    ARG(0) = *B(c->r[16] + 3);
    *H(c->r[16] + 18) = (uint16_t)c->r[5];
    c->r[5] = (int32_t)ARG(0) < 17;
    int low = c->r[5] != 0;
    c->r[5] = 0x08A40000u;
    if (!low) {
        c->r[5] = 0xA0;
        *H(c->r[16] + 18) = (uint16_t)c->r[5];
        c->r[5] = 0x08A40000u;
    }
    ARG(0) += ARG(0);
    c->r[5] += 0xFFFFB460u;
    ARG(0) += c->r[5];
    ARG(0) = (uint32_t)S16(ARG(0) - 26);
    c->r[5] = 0x12;
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    ARG(0) = 3;
    *H(c->r[16] + 86) = (uint16_t)c->r[5];
    *W(c->r[16] + 148) = ARG(0);
    ARG(0) = 0x092E0000u;
    *W(c->r[16] + 164) = 0;
    ARG(0) += 0xFFFF9E00u;
    c->r[5] = *W(ARG(0) + 72);
    ARG(0) = 0;
    c->r[5] += 0x200;
    c->r[6] = 0; c->r[7] = 0x11;
    c->r[8] = 0x14; c->r[31] = 0x088C0B14u; f_0880AEA8(c);
    c->r[16] = *W(c->r[29] + 32);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}

SFA_FUNC(088D50D0, menu_bits_4_8) { menu_two_bits(c, 4, 3, 0x088D50F4u, 8, 1, 0x088D511Cu); }
SFA_FUNC(088D514C, menu_bits_1_8) { menu_two_bits(c, 1, 4, 0x088D5170u, 8, 2, 0x088D5198u); }

/* (tail, s0 the box): 0x08E75B98 set, 0x088E3ED8 (3), 0x088DCD40, +0 on twice, 0x088DEB60 with the
 * 0x08A3E93C / 0x08A3EB38 entries by +42..+44 (0x088D5680 when set), the box text and 0x088D68C8; s0
 * and ra restored from the 0x30 frame. */
SFA_FUNC(088D6FD0, menu_box_open_tail) {
    ARG(0) = 1;
    c->r[5] = 0x08E70000u;
    *B(c->r[5] + 23448) = (uint8_t)ARG(0);
    ARG(0) = 3; c->r[31] = 0x088D6FE4u; f_088E3ED8(c);
    c->r[31] = 0x088D6FECu; f_088DCD40(c);
    ARG(0) = *H(c->r[16]) + 1;
    *H(c->r[16]) = (uint16_t)ARG(0);
    c->r[5] = 0x08A3E93Cu;
    ARG(0) = 0x08A3EB38u;
    c->r[6] = *H(c->r[16]);
    c->r[7] = *B(c->r[16] + 42);
    c->r[8] = *B(c->r[16] + 43);
    c->r[6] += 1;
    *H(c->r[16]) = (uint16_t)c->r[6];
    c->r[6] = (c->r[7] + c->r[8]) << 2;
    c->r[7] = *B(c->r[16] + 44);
    c->r[5] = c->r[6] + c->r[5];
    c->r[6] = c->r[7] << 2;
    c->r[5] = *W(c->r[5]);
    ARG(0) = c->r[6] + ARG(0);
    c->r[6] = *W(ARG(0));
    ARG(0) = c->r[5];
    c->r[5] = c->r[6]; c->r[31] = 0x088D705Cu; f_088DEB60(c);
    c->r[5] = c->r[2];
    if (c->r[5] != 0) { ARG(0) = c->r[16]; c->r[31] = 0x088D7070u; f_088D5680(c); }
    menu_box_text(c, 0x088D7144u);
    ARG(0) = c->r[16]; c->r[31] = 0x088D714Cu; f_088D68C8(c);
    c->r[16] = *W(c->r[29] + 32);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}

/* (tail, a1 the flags, s0 the box): flag 1 checks 0x088DFEF4 (+12): negative 0x088D5680, positive
 * keeps only flag 2; flag 2 counts +4 down, then checks 0x088E02C0 (+16): negative 0x088D5680,
 * positive keeps only flag 1; then the box text; s0, s1 and ra restored from the 0x30 frame. */
SFA_FUNC(088DA7BC, box_wait_tail) {
    ARG(0) = c->r[5] & 1;
    int f1 = ARG(0) != 0;
    ARG(0) = c->r[5] & 2;
    if (f1) {
        ARG(0) = *W(c->r[16] + 12); c->r[31] = 0x088DA7D0u; f_088DFEF4(c);
        c->r[5] = c->r[2];
        ARG(0) = c->r[5];
        if ((int32_t)c->r[5] < 0) {
            ARG(0) = c->r[16]; c->r[31] = 0x088DA7E4u; f_088D5680(c);
            c->r[5] = *H(c->r[16] + 2);
        } else {
            int pos = (int32_t)ARG(0) > 0;
            c->r[5] = *H(c->r[16] + 2);
            if (pos) {
                ARG(0) = c->r[5] & 2;
                *H(c->r[16] + 2) = (uint16_t)ARG(0);
                c->r[5] = *H(c->r[16] + 2);
            }
        }
        ARG(0) = c->r[5] & 2;
    }
    if (ARG(0) != 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 4);
        int wait = ARG(0) != 0;
        ARG(0) -= 1;
        if (wait) *H(c->r[16] + 4) = (uint16_t)ARG(0);
        else {
            ARG(0) = *W(c->r[16] + 16); c->r[31] = 0x088DA828u; f_088E02C0(c);
            ARG(0) = c->r[2];
            c->r[5] = ARG(0);
            if ((int32_t)ARG(0) < 0) { ARG(0) = c->r[16]; c->r[31] = 0x088DA83Cu; f_088D5680(c); }
            else if ((int32_t)ARG(0) > 0) {
                ARG(0) = *H(c->r[16] + 2) & 1;
                *H(c->r[16] + 2) = (uint16_t)ARG(0);
            }
        }
    }
    menu_box_text(c, 0x088DA908u);
    c->r[16] = *W(c->r[29] + 32);
    c->r[17] = *W(c->r[29] + 36);
    c->r[31] = *W(c->r[29] + 40);
    c->r[29] += 0x30;
}

/* (obj): with +77 set cleared and 0x0886B68C (0x5A): set gives state 5 and move 4, else +82 up 0x100
 * and 0x0886E3CC for the owner (9, 8) and itself (9, 12); then 0x0886B880 and, with +82's high byte,
 * state 5 and move 4 when the owner's +698 is clear or 0x0886B954 is set; otherwise 0x08861848. */
SFA_FUNC(088FF990, hit_count_m4) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        *B(c->r[16] + 77) = 0;
        ARG(0) = c->r[16];
        c->r[5] = 0x5A; c->r[31] = 0x088FF9B8u; f_0886B68C(c);
        int set = c->r[2] != 0;
        ARG(0) = 5;
        if (set) goto step;
        ARG(0) = (uint32_t)S16(c->r[16] + 82);
        c->r[5] = *W(c->r[16] + 92);
        ARG(0) += 0x100;
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
        ARG(0) = c->r[5];
        c->r[5] = 9; c->r[6] = 8; c->r[31] = 0x088FF9E0u; f_0886E3CC(c);
        ARG(0) = c->r[16];
        c->r[5] = 9; c->r[6] = 0xC; c->r[31] = 0x088FF9F0u; f_0886E3CC(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x088FF9F8u; f_0886B880(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 82) & 0xFF00;
    if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = 0x088FFA54u; f_08861848(c); goto done; }
    ARG(0) = *W(c->r[16] + 92);
    ARG(0) = (uint32_t)S8(ARG(0) + 698);
    {
        int clear = ARG(0) == 0;
        ARG(0) = 5;
        if (clear) goto step;
    }
    ARG(0) = c->r[16]; c->r[31] = 0x088FFA20u; f_0886B954(c);
    if (c->r[2] == 0) { ARG(0) = c->r[16]; c->r[31] = 0x088FFA6Cu; f_08861848(c); goto done; }
    ARG(0) = 5;
step:
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = c->r[16];
    c->r[5] = 4; c->r[31] = 0x088FFA3Cu; f_088616EC(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): its +82 timer: at the end 0x08919F84; else the owner's +127 8 and with 0x0886B100
 * (0x3A) set the state (+7) on, airborne, a hop (x 2 mirrored when facing 0, +100 6, y -0x6000) and
 * move 0x18; otherwise 0x0891B9E0. */
SFA_FUNC(08919FB0, hop_or_b9e0) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S16(ARG(0) + 82);
    *W(c->r[29] + 16) = c->r[16];
    c->r[5] -= 1;
    c->r[16] = ARG(0);
    c->r[6] = c->r[5] << 16;
    *H(ARG(0) + 82) = (uint16_t)c->r[5];
    ARG(0) = (uint32_t)((int32_t)c->r[6] >> 16);
    *W(c->r[29] + 20) = c->r[31];
    if ((int32_t)ARG(0) < 0) { ARG(0) = c->r[16]; c->r[31] = 0x08919FE4u; f_08919F84(c); goto done; }
    ARG(0) = *W(c->r[16] + 92);
    c->r[5] = 8;
    *B(ARG(0) + 127) = (uint8_t)c->r[5];
    ARG(0) = c->r[16];
    c->r[5] = 0x3A; c->r[31] = 0x0891A000u; f_0886B100(c);
    if (c->r[2] == 0) { ARG(0) = c->r[16]; c->r[31] = 0x0891A074u; f_0891B9E0(c); goto done; }
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = 1;
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 73) = (uint8_t)c->r[5];
    ARG(0) = 0x20000;
    *W(c->r[16] + 96) = ARG(0);
    ARG(0) = 0x60000;
    *W(c->r[16] + 100) = ARG(0);
    *W(c->r[16] + 104) = 0;
    ARG(0) = 0xFFFFA000u;
    c->r[5] = *B(c->r[16] + 11);
    *W(c->r[16] + 108) = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = *W(c->r[16] + 96);
        c->r[5] = *W(c->r[16] + 104);
        ARG(0) = 0 - ARG(0);
        *W(c->r[16] + 96) = ARG(0);
        ARG(0) = 0 - c->r[5];
        *W(c->r[16] + 104) = ARG(0);
    }
    ARG(0) = c->r[16];
    c->r[5] = 0x18; c->r[31] = 0x0891A064u; f_088616EC(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): unless the round is stopped: first (+6 clear) turned round, 0x088769D8 and +82 2; then the
 * +82 timer and at its end reset to state 1/1/0/0/0 with its x speed reversed and +100 from the
 * 0x08A6A5D8 table by +346; then 0x088768F0 and 0x08821424. */
SFA_FUNC(089288A4, turn_then_reset_b) {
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
                ARG(0) = *B(c->r[16] + 11);
                c->r[5] = 1;
                *B(c->r[16] + 6) = (uint8_t)c->r[5];
                ARG(0) ^= 1;
                *B(c->r[16] + 11) = (uint8_t)ARG(0);
                ARG(0) = c->r[16]; c->r[31] = 0x089288FCu; f_088769D8(c);
                ARG(0) = 2;
                *H(c->r[16] + 82) = (uint16_t)ARG(0);
            } else {
                ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
                c->r[5] = ARG(0) << 16;
                *H(c->r[16] + 82) = (uint16_t)ARG(0);
                ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
                int wait = (int32_t)ARG(0) >= 0;
                ARG(0) = 1;
                if (!wait) {
                    *B(c->r[16]) = (uint8_t)ARG(0);
                    c->r[5] = *W(c->r[16] + 96);
                    *B(c->r[16] + 4) = (uint8_t)ARG(0);
                    *B(c->r[16] + 5) = 0;
                    *B(c->r[16] + 6) = 0;
                    ARG(0) = (uint32_t)S8(c->r[16] + 346);
                    *B(c->r[16] + 7) = 0;
                    c->r[5] = 0 - c->r[5];
                    *W(c->r[16] + 96) = c->r[5];
                    c->r[5] = 0x08A6A5D8u;
                    ARG(0) <<= 2;
                    ARG(0) += c->r[5];
                    ARG(0) = *W(ARG(0));
                    *W(c->r[16] + 100) = ARG(0);
                }
            }
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08928964u; f_088768F0(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0892896Cu; f_08821424(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x08956880; landing (at the floor) the state (+7) on, 0x0887DD30 (0x46), 0x0886E3CC
 * (…, 4) for itself and its owner from the 0x08A82F54 pair by +194, grounded, 0x092E124B and +830
 * 10 and move 8; else 0x08956840. */
SFA_FUNC(08954AD0, land_e3cc_8) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08954AE8u; f_08956880(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (ARG(0) != 0) { ARG(0) = c->r[16]; c->r[31] = 0x08954B04u; f_08956840(c); }
    else {
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 0x46; c->r[31] = 0x08954B20u; f_0887DD30(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 194);
        c->r[17] = 0x08A82F54u;
        ARG(0) += c->r[17];
        c->r[5] = *B(ARG(0));
        ARG(0) = c->r[16];
        c->r[6] = 4; c->r[31] = 0x08954B40u; f_0886E3CC(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 194);
        c->r[5] = *W(c->r[16] + 92);
        ARG(0) += c->r[17];
        c->r[6] = *B(ARG(0) + 1);
        ARG(0) = c->r[5];
        c->r[5] = c->r[6];
        c->r[6] = 4; c->r[31] = 0x08954B60u; f_0886E3CC(c);
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        *B(c->r[16] + 73) = 0;
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        c->r[5] = 0x092E1228u;
        ARG(0) = 0xA;
        c->r[6] = c->r[16] + 0x334;
        *B(c->r[5] + 35) = (uint8_t)ARG(0);
        *B(c->r[6] + 2) = (uint8_t)ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = 8; c->r[31] = 0x08954B90u; f_088616EC(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): the state (+7) on, facing from +697, +235 set, 0x08863114, 0x0886CA2C (+194); then
 * 0x0896BFF8 (with +373 or +386 not 1 when +508 is below 81, else with +290 bit 0), otherwise
 * 0x08861674 (+194 * 2 + 1). */
SFA_FUNC(0896BF14, pick_bff8) {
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
    *B(c->r[16] + 235) = (uint8_t)c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x0896BF4Cu; f_08863114(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; c->r[31] = 0x0896BF58u; f_0886CA2C(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 373);
    int far = ARG(0) != 0;
    if (!far) {
        ARG(0) = (uint32_t)S8(c->r[16] + 386);
        far = ARG(0) != c->r[17];
    }
    if (far) {
        ARG(0) = (uint32_t)S16(c->r[16] + 508) & 0xFFFF;
        ARG(0) = (int32_t)ARG(0) < 81;
        if (ARG(0) != 0) { ARG(0) = c->r[16]; c->r[31] = 0x0896BFC8u; f_0896BFF8(c); }
        else {
            c->r[5] = (uint32_t)S8(c->r[16] + 194);
            ARG(0) = c->r[16];
            c->r[5] = (c->r[5] + c->r[5] + 1) & 0xFFFF;
            c->r[31] = 0x0896BFE4u; f_08861674(c);
        }
    } else {
        ARG(0) = *H(c->r[16] + 290) & 1;
        if (ARG(0) != 0) { ARG(0) = c->r[16]; c->r[31] = 0x0896BFA8u; f_0896BFF8(c); }
        else {
            c->r[5] = (uint32_t)S8(c->r[16] + 194);
            ARG(0) = c->r[16];
            c->r[5] = (c->r[5] + c->r[5] + 1) & 0xFFFF;
            c->r[31] = 0x0896BF98u; f_08861674(c);
        }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): unless +77 is positive the +830 timer (out: 0x089A080C, else 1) and the +82 count: at
 * its end the state (+7) and +829 on, 0x0886CA2C (+194 + 7), 0x08837098, 0x089A0454, 0x089A04A4 and
 * move 0x15; then 0x08861848 and 0x089A04D8. */
SFA_FUNC(089A0704, timer_move15) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] <= 0) {
        ARG(0) = c->r[16] + 0x334;
        c->r[5] = (uint32_t)S8(ARG(0) + 6) - 1;
        c->r[6] = c->r[5] << 24;
        *B(ARG(0) + 6) = (uint8_t)c->r[5];
        c->r[5] = (uint32_t)((int32_t)c->r[6] >> 24);
        int wait = (int32_t)c->r[5] >= 0;
        c->r[5] = 1;
        if (!wait) { ARG(0) = c->r[16]; c->r[31] = 0x089A0744u; f_089A080C(c); goto done; }
        *B(ARG(0) + 6) = (uint8_t)c->r[5];
        c->r[5] = (uint32_t)S16(c->r[16] + 82) - 1;
        c->r[6] = c->r[5] << 16;
        *H(c->r[16] + 82) = (uint16_t)c->r[5];
        c->r[5] = (uint32_t)((int32_t)c->r[6] >> 16);
        if (c->r[5] == 0) {
            c->r[5] = *B(c->r[16] + 7) + 1;
            *B(c->r[16] + 7) = (uint8_t)c->r[5];
            c->r[5] = (uint32_t)S8(ARG(0) + 5) + 1;
            *B(ARG(0) + 5) = (uint8_t)c->r[5];
            c->r[5] = (uint32_t)S8(c->r[16] + 194);
            ARG(0) = c->r[16];
            c->r[5] += 7; c->r[31] = 0x089A0794u; f_0886CA2C(c);
            ARG(0) = c->r[16]; c->r[31] = 0x089A079Cu; f_08837098(c);
            ARG(0) = c->r[16]; c->r[31] = 0x089A07A4u; f_089A0454(c);
            ARG(0) = c->r[16]; c->r[31] = 0x089A07ACu; f_089A04A4(c);
            ARG(0) = c->r[16];
            c->r[5] = 0x15; c->r[31] = 0x089A07B8u; f_088616EC(c);
        }
        ARG(0) = c->r[16]; c->r[31] = 0x089A07C0u; f_08861848(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089A07C8u; f_089A04D8(c);
    } else {
        ARG(0) = c->r[16]; c->r[31] = 0x089A07D8u; f_08861848(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089A07E0u; f_089A04D8(c);
    }
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): 0x088D3EC0; with +77 set it is cleared and 0x0886B68C (0x45 the first time, with +82 on,
 * else 0x46); then with the owner's +112 not positive the state (+7) on and this again; afterwards
 * 0x0886B880 and, with +82 set, the state on and 0x089BDA08 when the owner's +698 is clear (+76
 * cleared) or 0x0886B954 is set. */
SFA_FUNC(089BD928, hit_owner_da08) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 92);
    c->r[31] = 0x089BD944u; f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 82);
        *B(c->r[16] + 77) = 0;
        if (ARG(0) == 0) {
            ARG(0) += 1;
            *H(c->r[16] + 82) = (uint16_t)ARG(0);
            ARG(0) = c->r[16];
            c->r[5] = 0x45; c->r[31] = 0x089BD970u; f_0886B68C(c);
        } else {
            ARG(0) = c->r[16];
            c->r[5] = 0x46; c->r[31] = 0x089BD984u; f_0886B68C(c);
        }
        ARG(0) = (uint32_t)S16(c->r[17] + 112);
        if ((int32_t)ARG(0) <= 0) {
            c->r[5] = *B(c->r[16] + 7);
            ARG(0) = c->r[16];
            c->r[5] += 1;
            *B(c->r[16] + 7) = (uint8_t)c->r[5];
            c->r[31] = 0x089BD9A4u; f_089BD928(c);
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089BD9ACu; f_0886B880(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 82);
    if (ARG(0) != 0) {
        ARG(0) = (uint32_t)S8(c->r[17] + 698);
        int clear = ARG(0) == 0;
        ARG(0) = c->r[16];
        int go = 1;
        if (clear) *B(c->r[16] + 76) = 0;
        else {
            c->r[5] = c->r[17]; c->r[31] = 0x089BD9CCu; f_0886B954(c);
            go = c->r[2] != 0;
        }
        if (go) {
            c->r[5] = *B(c->r[16] + 7);
            ARG(0) = c->r[16];
            c->r[5] += 1;
            *B(c->r[16] + 7) = (uint8_t)c->r[5];
            c->r[31] = 0x089BD9F4u; f_089BDA08(c);
        }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj): 0x088D3EC0, 0x089CA098; when its +828 wait runs out (reset to 30) the state (+7) on and its
 * owner thrown (y step -1/2, x stopped, +100 -2, 216 above its floor) with 0x08861724 (0x2A) and
 * move 0x33; else 0x088D31EC for the owner and every 13 frames (+832) 0x0886B68C (0x4F) and
 * 0x089CA26C (owner, 0, 0x30). */
SFA_FUNC(089C90A8, hold_then_throw) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 92);
    c->r[31] = 0x089C90C4u; f_088D3EC0(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089C90CCu; f_089CA098(c);
    ARG(0) = *W(c->r[16] + 828) - 1;
    *W(c->r[16] + 828) = ARG(0);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 0x1E;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *W(c->r[16] + 828) = c->r[5];
        *W(c->r[17] + 96) = 0;
        ARG(0) = 0xFFFE0000u;
        *W(c->r[17] + 100) = ARG(0);
        ARG(0) = 0xFFFF8000u;
        *W(c->r[17] + 104) = 0;
        *W(c->r[17] + 108) = ARG(0);
        c->r[5] = (uint32_t)S16(c->r[16] + 132);
        ARG(0) = c->r[17];
        c->r[5] += 0xD8;
        *H(c->r[17] + 22) = (uint16_t)c->r[5];
        c->r[5] = 0x2A; c->r[31] = 0x089C9120u; f_08861724(c);
        ARG(0) = c->r[16];
        c->r[5] = 0x33; c->r[31] = 0x089C912Cu; f_088616EC(c);
    } else {
        ARG(0) = c->r[17]; c->r[31] = 0x089C913Cu; f_088D31EC(c);
        ARG(0) = *W(c->r[16] + 832) - 1;
        *W(c->r[16] + 832) = ARG(0);
        if ((int32_t)ARG(0) < 0) {
            ARG(0) = 0xC;
            *W(c->r[16] + 832) = ARG(0);
            ARG(0) = c->r[16];
            c->r[5] = 0x4F; c->r[31] = 0x089C9160u; f_0886B68C(c);
            ARG(0) = c->r[17];
            c->r[5] = 0; c->r[6] = 0x30; c->r[31] = 0x089C9170u; f_089CA26C(c);
        }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj, arg): its +82 frame count (5 frames each): the +83 step on, below 9 0x089DC0A8 with the
 * 0x08AB6C60 frame + 0xB, else the step (+5) on; then 0x089DB2CC (obj, arg). */
SFA_FUNC(089DB200, frames_c0a8) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = ARG(0);
    ARG(0) = c->r[17] + 0x52;
    c->r[6] = (uint32_t)S8(ARG(0));
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = c->r[5];
    c->r[5] = c->r[6] - 1;
    c->r[6] = c->r[5] << 24;
    *B(ARG(0)) = (uint8_t)c->r[5];
    c->r[5] = (uint32_t)((int32_t)c->r[6] >> 24);
    *W(c->r[29] + 24) = c->r[31];
    int wait = (int32_t)c->r[5] >= 0;
    c->r[5] = ARG(0);
    if (!wait) {
        ARG(0) = (uint32_t)S8(c->r[5] + 1);
        c->r[6] = 5;
        c->r[7] = ARG(0) + 1;
        *B(c->r[5]) = (uint8_t)c->r[6];
        *B(c->r[5] + 1) = (uint8_t)c->r[7];
        c->r[5] = (uint32_t)S8(c->r[5] + 1);
        ARG(0) = (uint32_t)((int32_t)(ARG(0) << 24) >> 24);
        c->r[5] = (int32_t)c->r[5] < 9;
        if (c->r[5] == 0) {
            c->r[5] = *B(c->r[17] + 5) + 1;
            ARG(0) = c->r[17];
            *B(c->r[17] + 5) = (uint8_t)c->r[5];
            c->r[5] = c->r[16]; c->r[31] = 0x089DB2B8u; f_089DB2CC(c);
            goto done;
        }
        c->r[5] = 0x08AB6C60u;
        ARG(0) += c->r[5];
        c->r[5] = *B(ARG(0));
        ARG(0) = c->r[17];
        c->r[5] = (c->r[5] + 0xB) & 0xFFFF;
        c->r[31] = 0x089DB280u; f_089DC0A8(c);
    }
    ARG(0) = c->r[17];
    c->r[5] = c->r[16]; c->r[31] = 0x089DB28Cu; f_089DB2CC(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}
