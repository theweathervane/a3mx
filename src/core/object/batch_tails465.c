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

void f_0886469C(Cpu *c); void f_0887C614(Cpu *c); void f_08821424(Cpu *c); void f_08861848(Cpu *c);
void f_088616EC(Cpu *c); void f_0886163C(Cpu *c);

/* (fighter): when its +77 is set, a new object 0x08822EAC (0x75, 0xC) owned by it (+88) with its +337
 * (+86) and +164, +100 = 7 and +108 = 0x52, and +77 cleared (left set with none); then +622 one down,
 * and below zero 0x0886469C, else 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(0892DE88, by_77_spawn_75_c_count_622) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = 0x75;
        c->r[5] = 0xC; c->r[31] = 0x0892DEACu; f_08822EAC(c);
        ARG(0) = c->r[2];
        if (ARG(0) != 0) {
            c->r[5] = (uint32_t)S8(c->r[16] + 337);
            c->r[6] = 7;
            *H(ARG(0) + 86) = (uint16_t)c->r[5];
            c->r[5] = *W(c->r[16] + 164);
            *W(ARG(0) + 164) = c->r[5];
            *W(ARG(0) + 88) = c->r[16];
            c->r[5] = 0x52;
            *W(ARG(0) + 100) = 7;
            *W(ARG(0) + 108) = 0x52;
            *B(c->r[16] + 77) = 0;
        }
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 622) - 1;
    c->r[5] = ARG(0) << 24;
    *B(c->r[16] + 622) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[5] >> 24);
    if ((int32_t)ARG(0) < 0) { ARG(0) = c->r[16]; c->r[31] = 0x0892DF0Cu; f_0886469C(c); }
    else { ARG(0) = c->r[16]; c->r[31] = 0x0892DF1Cu; f_08861848(c); }
    frame_s0_out(c);
}

/* (fighter): y (+20) by +100, x (+16) by +96 and +100 by +108; once y (+22) is down to its floor (+132)
 * it stands on it, +7 one up, +262 and +73 cleared, 0x0887C614 and 0x088616EC (fighter, 0x18); until
 * then 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(089321C0, arc_land_c614_16ec_18) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *W(c->r[16] + 20);
    c->r[5] = *W(c->r[16] + 16);
    c->r[6] = *W(c->r[16] + 100);
    c->r[7] = *W(c->r[16] + 96);
    ARG(0) += c->r[6];
    c->r[5] += c->r[7];
    *W(c->r[16] + 20) = ARG(0);
    *W(c->r[16] + 16) = c->r[5];
    c->r[5] = *W(c->r[16] + 108);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = c->r[6] + c->r[5];
    c->r[6] = (uint32_t)S16(c->r[16] + 22);
    *W(c->r[16] + 100) = c->r[5];
    c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[6];
    *W(c->r[29] + 20) = c->r[31];
    if (c->r[5] != 0) { ARG(0) = c->r[16]; c->r[31] = 0x08932218u; f_08861848(c); frame_s0_out(c); return; }
    c->r[5] = *B(c->r[16] + 7);
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    ARG(0) = c->r[5] + 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 262) = 0;
    *B(c->r[16] + 73) = 0;
    ARG(0) = 0;
    *H(c->r[16] + 20) = 0;
    ARG(0) = c->r[16]; c->r[31] = 0x08932248u; f_0887C614(c);
    ARG(0) = c->r[16];
    c->r[5] = 0x18; c->r[31] = 0x08932254u; f_088616EC(c);
    frame_s0_out(c);
}

/* (fighter): once bit 7 of its +75 is set, +7 one up, in the air (+73 = 1), +100 = 0x50000, +108 =
 * -0x5000 and with bit 7 of +78 set +96 0x40000 and +104 -0x500 (else -0x38000 and 0x500), turned the
 * other way when it faces right (+11), and 0x088616EC (fighter, 4 or 3); until then 0x08861848 (0x20
 * frame). */
SFA_FUNC(08936644, by_75_leap_by_78_16ec) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)c->r[5] >= 0) { c->r[31] = 0x089366DCu; f_08861848(c); frame_out(c); return; }
    c->r[5] = *B(ARG(0) + 7) + 1u;
    c->r[6] = 1;
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    *B(ARG(0) + 73) = 1;
    *W(ARG(0) + 100) = 0x50000;
    c->r[6] = 0xFFFFB000u;
    c->r[5] = (uint32_t)S8(ARG(0) + 78);
    *W(ARG(0) + 108) = 0xFFFFB000u;
    if ((int32_t)c->r[5] < 0) {
        c->r[7] = 4;
        c->r[5] = 0xFFFFFB00u;
        c->r[6] = 0x40000;
    } else {
        c->r[7] = 3;
        c->r[5] = 0x500;
        c->r[6] = 0xFFFC8000u;
    }
    c->r[8] = *B(ARG(0) + 11);
    if (c->r[8] != 0) {
        c->r[6] = 0 - c->r[6];
        c->r[5] = 0 - c->r[5];
    }
    *W(ARG(0) + 96) = c->r[6];
    *W(ARG(0) + 104) = c->r[5];
    c->r[5] = c->r[7]; c->r[31] = 0x089366C8u; f_088616EC(c);
    frame_out(c);
}

/* (obj): while the object at its +96 is at step 3 (+5) it sits on that one's spot (+18, +22); then with
 * the bytes +37 and +78 at 0x092E1228 clear, step 2, 2, 0, 0, 0 (+0, +4..+7) once bit 7 of its +75 is
 * set, else 0x088768F0 and 0x08821424; with either set only 0x08821424 (s0 kept, 0x20 frame). */
SFA_FUNC(0893A968, follow_96_at_3_or_end) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *W(c->r[16] + 96);
    c->r[6] = *B(ARG(0) + 5);
    c->r[5] = 3;
    *W(c->r[29] + 20) = c->r[31];
    if (c->r[6] != c->r[5]) { frame_s0_out(c); return; }
    c->r[5] = (uint32_t)S16(ARG(0) + 18);
    *H(c->r[16] + 18) = (uint16_t)c->r[5];
    ARG(0) = (uint32_t)S16(ARG(0) + 22);
    c->r[5] = 0x092E0000u;
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    ARG(0) = 0x092E1228u;
    c->r[5] = (uint32_t)S8(ARG(0) + 37);
    ARG(0) = (uint32_t)S8(ARG(0) + 78);
    ARG(0) = c->r[5] | ARG(0);
    if (ARG(0) == 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 75);
        int set = (int32_t)ARG(0) < 0;
        ARG(0) = 2;
        if (set) {
            *B(c->r[16]) = 2;
            *B(c->r[16] + 4) = 2;
            *B(c->r[16] + 5) = 0;
            *B(c->r[16] + 6) = 0;
            *B(c->r[16] + 7) = 0;
            frame_s0_out(c);
            return;
        }
        ARG(0) = c->r[16]; c->r[31] = 0x0893A9CCu; f_088768F0(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0893AA00u; f_08821424(c);
    frame_s0_out(c);
}

/* (obj): it faces as its owner's (+88) opponent (+92) does and sits at that one's spot (+18, +22) moved
 * by the point pair for the opponent's +338 and the owner's (+296) +8 in the owner's block's (+416) +36
 * lists (x the obj's way), plus the high halves of its +96 and +100. */
SFA_FUNC(0893B1A4, place_by_opponent_point) {
    c->r[5] = *W(ARG(0) + 88);
    c->r[7] = *W(c->r[5] + 92);
    c->r[6] = *W(c->r[5] + 416);
    c->r[8] = (uint32_t)S8(c->r[7] + 338);
    c->r[6] = *W(c->r[6] + 36);
    c->r[5] = *W(c->r[5] + 296);
    c->r[8] <<= 2;
    c->r[6] += c->r[8];
    c->r[5] = *B(c->r[5] + 8);
    c->r[6] = *W(c->r[6]);
    c->r[5] <<= 2;
    c->r[8] = *B(c->r[7] + 11);
    c->r[5] += c->r[5];
    c->r[6] += c->r[5];
    *B(ARG(0) + 11) = (uint8_t)c->r[8];
    c->r[5] = *W(ARG(0) + 96);
    c->r[8] = (uint32_t)S16(c->r[6]);
    c->r[9] = *B(ARG(0) + 11);
    c->r[5] = (uint32_t)((int32_t)c->r[5] >> 16);
    c->r[5] = c->r[8] + c->r[5];
    if (c->r[9] != 0) c->r[5] = 0 - c->r[5];
    c->r[5] = (uint32_t)((int32_t)(c->r[5] << 16) >> 16);
    c->r[8] = (uint32_t)S16(c->r[7] + 18);
    c->r[9] = *W(ARG(0) + 100);
    c->r[5] = c->r[8] + c->r[5];
    *H(ARG(0) + 18) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)S16(c->r[6] + 2);
    c->r[6] = (uint32_t)((int32_t)c->r[9] >> 16);
    c->r[7] = (uint32_t)S16(c->r[7] + 22);
    c->r[5] = c->r[5] + c->r[6] + c->r[7];
    *H(ARG(0) + 22) = (uint16_t)c->r[5];
}

/* (fighter): y (+20) by +100 and x (+16) by +96; once y (+22) is down to its floor (+132, as unsigned
 * halves) it stands on it, +7 one up, 0x0887C614, +73 and +235 cleared, +82 = 8 and 0x0886163C (fighter,
 * 0x10); until then 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(0893CD78, drift_land_c614_163c_10) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *W(c->r[16] + 20);
    c->r[5] = *W(c->r[16] + 100);
    c->r[6] = *W(c->r[16] + 16);
    c->r[7] = *W(c->r[16] + 96);
    ARG(0) += c->r[5];
    c->r[5] = c->r[6] + c->r[7];
    *W(c->r[16] + 20) = ARG(0);
    *W(c->r[16] + 16) = c->r[5];
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    c->r[6] = ARG(0) & 0xFFFF;
    c->r[5] &= 0xFFFF;
    c->r[5] = (int32_t)c->r[6] < (int32_t)c->r[5];
    *W(c->r[29] + 20) = c->r[31];
    if (c->r[5] != 0) { ARG(0) = c->r[16]; c->r[31] = 0x0893CE0Cu; f_08861848(c); frame_s0_out(c); return; }
    c->r[5] = *B(c->r[16] + 7);
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    ARG(0) = c->r[5] + 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = c->r[16]; c->r[31] = 0x0893CDDCu; f_0887C614(c);
    *B(c->r[16] + 73) = 0;
    *B(c->r[16] + 235) = 0;
    ARG(0) = 8;
    c->r[5] = c->r[16] + 0x52;
    *B(c->r[5]) = 8;
    ARG(0) = c->r[16];
    c->r[5] = 0x10; c->r[31] = 0x0893CDFCu; f_0886163C(c);
    frame_s0_out(c);
}

void f_0894CAF4(Cpu *c); void f_0886DDCC(Cpu *c); void f_08861674(Cpu *c); void f_0896F62C(Cpu *c);

/* (fighter): with its +76 clear and 0x0894CAF4 answering, +108 = -0x3800 and once y (+22) is down to its
 * floor (+132) + 8, +7 one up, y (+20) that floor, it turns round (+11) and 0x088616EC (fighter, +194 * 2
 * + 0x57); else 0x08861848; then 0x0886DDCC (s0 kept, 0x20 frame). */
SFA_FUNC(0894B518, by_caf4_land_turn_16ec_57) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 76);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    int go = 0;
    if (c->r[5] == 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x0894B538u; f_0894CAF4(c);
        go = c->r[2] != 0;
    }
    if (!go) {
        ARG(0) = c->r[16]; c->r[31] = 0x0894B548u; f_08861848(c);
    } else {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = 0xFFFFC800u;
        *W(c->r[16] + 108) = 0xFFFFC800u;
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        ARG(0) += 8;
        c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
        if (c->r[5] != 0) {
            ARG(0) = c->r[16]; c->r[31] = 0x0894B574u; f_08861848(c);
        } else {
            c->r[5] = *B(c->r[16] + 7);
            c->r[6] = *B(c->r[16] + 11);
            c->r[5] += 1;
            *B(c->r[16] + 7) = (uint8_t)c->r[5];
            ARG(0) <<= 16;
            c->r[5] = (uint32_t)S8(c->r[16] + 194);
            *W(c->r[16] + 20) = ARG(0);
            ARG(0) = c->r[6] ^ 1;
            c->r[5] <<= 1;
            *B(c->r[16] + 11) = (uint8_t)ARG(0);
            c->r[5] = (c->r[5] + 0x57) & 0xFFFF;
            ARG(0) = c->r[16]; c->r[31] = 0x0894B5B0u; f_088616EC(c);
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0894B5B8u; f_0886DDCC(c);
    frame_s0_out(c);
}

/* (the tail of a fighter step, s0 the fighter, s2 its +192 before): with bit 9 of its +760 set
 * 0x08861674 (fighter, 0x1F, or 0x1E with +78 clear), else 0x08861848; then when its +192 has not
 * changed and its +76 is set, +76 cleared and x (+18) moved by +76 its way (+11); then the caller's s0..s2
 * and ra back and its 0x20 frame gone. */
SFA_FUNC(0894D644, step_tail_by_760_nudge_76) {
    ARG(0) = *H(c->r[16] + 760) & 0x200;
    if (ARG(0) != 0) {
        c->r[5] = (uint32_t)S8(c->r[16] + 78);
        ARG(0) = c->r[5] == 0 ? 0x1E : 0x1F;
        c->r[5] = ARG(0) & 0xFFFF;
        ARG(0) = c->r[16]; c->r[31] = 0x0894D670u; f_08861674(c);
    } else {
        ARG(0) = c->r[16]; c->r[31] = 0x0894D680u; f_08861848(c);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 192);
    if (ARG(0) != c->r[18]) {
        ARG(0) = (uint32_t)S8(c->r[16] + 76);
        c->r[5] = (uint32_t)((int32_t)(ARG(0) << 16) >> 16);
        if (c->r[5] != 0) {
            c->r[5] = *B(c->r[16] + 11);
            if (c->r[5] == 0) ARG(0) = (uint32_t)((int32_t)((0 - ARG(0)) << 16) >> 16);
            c->r[5] = (uint32_t)S16(c->r[16] + 18);
            *B(c->r[16] + 76) = 0;
            ARG(0) = c->r[5] + ARG(0);
            *H(c->r[16] + 18) = (uint16_t)ARG(0);
        }
    }
    for (int k = 0; k < 3; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (fighter): with its +823 set it counts down (0x0887FD2C (fighter, -0x26, 0x62) at 0x31) and at zero
 * +237 cleared, 0x0886E294 and +573 cleared; with +823 clear, once its +77 is set +7 one up and +823 =
 * 0xA, until then 0x08861848 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(08953E14, count_337_fd2c_e294) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = c->r[16] + 0x334;
    ARG(0) = (uint32_t)S8(c->r[17] + 3);
    *W(c->r[29] + 24) = c->r[31];
    c->r[5] = 0x31;
    if (ARG(0) == 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 77);
        if (ARG(0) != 0) {
            ARG(0) = *B(c->r[16] + 7);
            c->r[5] = 0xA;
            ARG(0) += 1;
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            *B(c->r[17] + 3) = 0xA;
        } else {
            ARG(0) = c->r[16]; c->r[31] = 0x08953E94u; f_08861848(c);
        }
        tail_s0_s1(c);
        return;
    }
    int at31 = ARG(0) == c->r[5];
    ARG(0) -= 1;
    if (at31) {
        ARG(0) = c->r[16];
        c->r[5] = 0xFFFFFFDAu;
        c->r[6] = 0x62; c->r[31] = 0x08953E50u; f_0887FD2C(c);
        ARG(0) = (uint32_t)S8(c->r[17] + 3) - 1;
    }
    c->r[5] = ARG(0) << 24;
    *B(c->r[17] + 3) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[5] >> 24);
    if (ARG(0) == 0) {
        *B(c->r[16] + 237) = 0;
        ARG(0) = c->r[16]; c->r[31] = 0x08953E78u; f_0886E294(c);
        *B(c->r[16] + 573) = 0;
    }
    tail_s0_s1(c);
}

/* (fighter): +7 = 3 and 0x088616EC (fighter, 0x37) when any of the bytes +7, +13, +14 at 0x092E1228 is
 * set, or bit 7 of its +75 is set with its +373 set or bit 15 of +362 clear; with +75 and +362's bit 15
 * set (+373 clear), +7 one up, +110 = 1 and 0x088616EC (fighter, 0x33); until bit 7 of +75 is set
 * 0x08861848 (0x20 frame). Two copies. */
static void by_round_flags_75_16ec_at(Cpu *c, const uint32_t *b) {
    c->r[29] -= 0x20;
    c->r[5] = 0x092E1228u;
    c->r[6] = (uint32_t)S8(c->r[5] + 13);
    c->r[7] = (uint32_t)S8(c->r[5] + 7);
    c->r[5] = (uint32_t)S8(c->r[5] + 14);
    c->r[6] |= c->r[7];
    c->r[5] = c->r[6] | c->r[5];
    c->r[5] = (uint32_t)((int32_t)(c->r[5] << 24) >> 24);
    *W(c->r[29] + 16) = c->r[31];
    int end = c->r[5] != 0;
    c->r[5] = 3;
    if (!end) {
        c->r[5] = (uint32_t)S8(ARG(0) + 75);
        if ((int32_t)c->r[5] >= 0) { c->r[31] = b[1]; f_08861848(c); frame_out(c); return; }
        c->r[5] = (uint32_t)S8(ARG(0) + 373);
        end = c->r[5] != 0;
        c->r[5] = 3;
        if (!end) {
            c->r[5] = *H(ARG(0) + 362) & 0x8000;
            end = c->r[5] == 0;
            c->r[5] = 3;
        }
        if (!end) {
            c->r[5] = *B(ARG(0) + 7) + 1u;
            c->r[6] = 1;
            *B(ARG(0) + 7) = (uint8_t)c->r[5];
            c->r[5] = ARG(0) + 0x6C;
            *H(c->r[5] + 2) = 1;
            c->r[5] = 0x33; c->r[31] = b[0]; f_088616EC(c);
            frame_out(c);
            return;
        }
    }
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    c->r[5] = 0x37; c->r[31] = b[2]; f_088616EC(c);
    frame_out(c);
}
SFA_FUNC(0895967C, by_round_flags_75_16ec_37_33) {
    static const uint32_t b[3] = { 0x089596F8u, 0x0895970Cu, 0x08959724u };
    by_round_flags_75_16ec_at(c, b);
}
SFA_FUNC(089B19D0, by_round_flags_75_16ec_37_33_b) {
    static const uint32_t b[3] = { 0x089B1A4Cu, 0x089B1A60u, 0x089B1A78u };
    by_round_flags_75_16ec_at(c, b);
}

/* (obj, timer): from a count (+2) of 32 on, +1 = 1 and 0x0882196C (obj, the script for the count's
 * level (0 below 121, then 241, 481, 961, 1441, 1921, 2401, 2881, 3361, else 9) in its owner's (+88)
 * +0x3D8 list) (0x20 frame). Two copies. */
static void by_count_level_196c_at(Cpu *c, uint32_t ra) {
    static const uint16_t lim[9] = { 121, 241, 481, 961, 1441, 1921, 2401, 2881, 3361 };
    c->r[29] -= 0x20;
    c->r[5] += 2;
    c->r[6] = *H(c->r[5]);
    *W(c->r[29] + 16) = c->r[31];
    c->r[6] = (int32_t)c->r[6] < 32;
    int early = c->r[6] != 0;
    c->r[6] = 1;
    if (!early) {
        *B(ARG(0) + 1) = 1;
        c->r[6] = *H(c->r[5]);
        uint32_t lvl = 9;
        for (uint32_t k = 0; k < 9; k++) {
            c->r[7] = (int32_t)c->r[6] < lim[k];
            if (c->r[7] != 0) { lvl = k; break; }
        }
        c->r[5] = lvl << 2;
        c->r[6] = *W(*W(ARG(0) + 88) + 0x3D8);
        c->r[5] = c->r[6] + c->r[5];
        c->r[5] = *W(c->r[5]); c->r[31] = ra; f_0882196C(c);
    }
    frame_out(c);
}
SFA_FUNC(0895B9B8, by_count_level_196c) { by_count_level_196c_at(c, 0x0895BA68u); }
SFA_FUNC(089B3CFC, by_count_level_196c_b) { by_count_level_196c_at(c, 0x089B3DACu); }

/* (fighter): 0x0896F62C; once y (+22) is down to its floor (+132, as unsigned halves), +7 = 4, it stands
 * on it, +16 and +73 cleared, it turns round (+11), x (+18) the x of 0x08821330's answer + the half for
 * its +337 at 0x08A8DD98 and 0x0886163C (fighter, 0x37); before that 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(0896B9E0, f62c_land_turn_by_1330_163c_37) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); c->r[31] = 0x0896B9F4u; f_0896F62C(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    c->r[6] = ARG(0) & 0xFFFF;
    c->r[5] &= 0xFFFF;
    c->r[5] = (int32_t)c->r[6] < (int32_t)c->r[5];
    int above = c->r[5] != 0;
    c->r[5] = 4;
    if (above) { ARG(0) = c->r[16]; c->r[31] = 0x0896BA78u; f_08861848(c); frame_s0_out(c); return; }
    *B(c->r[16] + 7) = 4;
    c->r[5] = *B(c->r[16] + 11);
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    *H(c->r[16] + 20) = 0;
    *H(c->r[16] + 16) = 0;
    *B(c->r[16] + 73) = 0;
    ARG(0) = c->r[5] ^ 1;
    *B(c->r[16] + 11) = (uint8_t)ARG(0);
    ARG(0) = c->r[16]; c->r[31] = 0x0896BA38u; f_08821330(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 337);
    c->r[6] = 0x08A8DD98u;
    ARG(0) += ARG(0);
    c->r[5] = (uint32_t)S16(c->r[2] + 18);
    ARG(0) += c->r[6];
    c->r[6] = (uint32_t)S16(ARG(0));
    ARG(0) = c->r[16];
    c->r[5] += c->r[6];
    *H(c->r[16] + 18) = (uint16_t)c->r[5];
    c->r[5] = 0x37; c->r[31] = 0x0896BA68u; f_0886163C(c);
    frame_s0_out(c);
}

void f_0898C640(Cpu *c); void f_0898B0C8(Cpu *c); void f_08864740(Cpu *c); void f_0886CA2C(Cpu *c);
void f_08821368(Cpu *c);

/* (fighter): +591 = 1 and a new object 0x08822EAC (0x16, 0) kept at its +88 and owned by it (+88), with
 * its +338 (+3), +73 = 5, +72 = 1, its +12, +13, +14, +24, +38, +15 and its floor (+132) as y (+22) (s0,
 * s1 kept, 0x20 frame). */
SFA_FUNC(08978A3C, spawn_16_shadow_at_88) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    c->r[16] = ARG(0);
    c->r[17] = 1;
    *B(c->r[16] + 591) = 1;
    ARG(0) = 0x16;
    *W(c->r[29] + 24) = c->r[31];
    c->r[5] = 0; c->r[31] = 0x08978A64u; f_08822EAC(c);
    ARG(0) = c->r[2];
    if (ARG(0) != 0) {
        c->r[5] = (uint32_t)S8(c->r[16] + 338);
        c->r[6] = 5;
        *B(ARG(0) + 3) = (uint8_t)c->r[5];
        *B(ARG(0) + 73) = 5;
        *W(ARG(0) + 88) = c->r[16];
        *B(ARG(0) + 12) = *B(c->r[16] + 12);
        *B(ARG(0) + 13) = *B(c->r[16] + 13);
        *B(ARG(0) + 14) = *B(c->r[16] + 14);
        c->r[5] = *H(c->r[16] + 24);
        *B(ARG(0) + 72) = 1;
        *H(ARG(0) + 24) = (uint16_t)c->r[5];
        *H(ARG(0) + 38) = *H(c->r[16] + 38);
        *B(ARG(0) + 15) = *B(c->r[16] + 15);
        c->r[5] = (uint32_t)S16(c->r[16] + 132);
        *H(ARG(0) + 22) = (uint16_t)c->r[5];
        *W(c->r[16] + 88) = ARG(0);
    }
    tail_s0_s1(c);
}

/* (fighter): x (+16) by +96 and +96 by +104; once it has gone past 0xC0 from 0x08821330's answer's x
 * the way it is heading, +7 one up, it turns round (+11) and 0x0886163C (fighter, 0xA); until then
 * 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(0897A724, slide_past_c0_turn_163c_a) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *W(c->r[16] + 16);
    c->r[5] = *W(c->r[16] + 96);
    c->r[6] = *W(c->r[16] + 104);
    ARG(0) += c->r[5];
    *W(c->r[16] + 16) = ARG(0);
    ARG(0) = c->r[5] + c->r[6];
    *W(c->r[16] + 96) = ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x0897A758u; f_08821330(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 18);
    c->r[6] = (uint32_t)S16(c->r[2] + 18);
    ARG(0) = 0xC0 - ARG(0);
    c->r[5] = *W(c->r[16] + 96);
    ARG(0) = c->r[6] + ARG(0);
    ARG(0) ^= c->r[5];
    c->r[5] = 0x80000000u;
    ARG(0) &= c->r[5];
    if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = 0x0897A7B8u; f_08861848(c); frame_s0_out(c); return; }
    ARG(0) = *B(c->r[16] + 7) + 1u;
    c->r[5] = *B(c->r[16] + 11);
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = c->r[5] ^ 1;
    *B(c->r[16] + 11) = (uint8_t)ARG(0);
    ARG(0) = c->r[16];
    c->r[5] = 0xA; c->r[31] = 0x0897A7A8u; f_0886163C(c);
    frame_s0_out(c);
}

/* (fighter): when its script's (+296) +1 differs from the low byte of its +82, that byte is kept at
 * 0x08B03FA4 and in +82; when nonzero, +10 one up and with an opponent (+92, kept at +832) 0x0887DD30
 * (fighter, that byte) with +92 pointing at itself for the call (s0, s1 kept, 0x20 frame). */
SFA_FUNC(0897AF00, by_script_1_dd30_self) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *W(c->r[16] + 296);
    c->r[5] = (uint32_t)S16(c->r[16] + 82);
    ARG(0) = *B(ARG(0) + 1);
    c->r[5] &= 0xFF;
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    int same = ARG(0) == c->r[5];
    c->r[5] = ARG(0);
    if (same) { tail_s0_s1(c); return; }
    ARG(0) = 0x08B00000u;
    *B(0x08B03FA4u) = (uint8_t)c->r[5];
    c->r[5] = *B(*W(c->r[16] + 296) + 1) & 0xFF;
    *H(c->r[16] + 82) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)S16(c->r[16] + 82);
    if (c->r[5] == 0) { tail_s0_s1(c); return; }
    c->r[5] = *B(0x08B03FA4u);
    c->r[6] = *B(c->r[16] + 10);
    *H(c->r[16] + 82) = (uint16_t)c->r[5];
    c->r[5] = c->r[6] + 1;
    c->r[6] = *W(c->r[16] + 92);
    *B(c->r[16] + 10) = (uint8_t)c->r[5];
    c->r[17] = c->r[16] + 0x334;
    *W(c->r[17] + 12) = c->r[6];
    if (c->r[6] == 0) { tail_s0_s1(c); return; }
    *W(c->r[16] + 92) = c->r[16];
    c->r[5] = *B(0x08B03FA4u);
    ARG(0) = c->r[16]; c->r[31] = 0x0897AF88u; f_0887DD30(c);
    ARG(0) = *W(c->r[17] + 12);
    *W(c->r[16] + 92) = ARG(0);
    tail_s0_s1(c);
}

/* (fighter): +6 one up, +82 = 0x3C, +196 and +692 = +692 less one (or, when that is below zero, the byte
 * for 0x08821368 & 0xF at 0x08A94480), and 0x0886163C (fighter, the byte for that at 0x08A94496, or at
 * 0x08A94490 with its +828 set) (s0 kept, 0x20 frame). */
SFA_FUNC(089830F4, step_by_692_4480_163c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 6) + 1u;
    *B(c->r[16] + 6) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 692) - 1;
    c->r[5] = 0x3C;
    *W(c->r[29] + 20) = c->r[31];
    *H(c->r[16] + 82) = 0x3C;
    if ((int32_t)ARG(0) < 0) {
        c->r[31] = 0x0898312Cu; f_08821368(c);
        c->r[5] = 0x08A94480u;
        ARG(0) = (c->r[2] & 0xF) + c->r[5];
        ARG(0) = (uint32_t)S8(ARG(0));
    }
    *B(c->r[16] + 196) = (uint8_t)ARG(0);
    *B(c->r[16] + 692) = (uint8_t)ARG(0);
    c->r[5] = (uint32_t)S8(c->r[16] + 0x33C);
    int set = c->r[5] != 0;
    c->r[5] = 0x08A90000u;
    c->r[5] += set ? 0x4490 : 0x4496;
    ARG(0) = (uint32_t)S8(ARG(0) + c->r[5]);
    c->r[5] = ARG(0);
    ARG(0) = c->r[16]; c->r[31] = 0x08983184u; f_0886163C(c);
    frame_s0_out(c);
}

/* (fighter): +82 one down; once below zero +7 one up, +1 = 1, placed 0x198 (-0x18 with its +337 clear)
 * past the x of 0x08821330's answer and 0x58 above its floor (+132), +96 and +100 = 0x30000, +108 =
 * -0x4445 and in the air (+73 = 1) (s0 kept, 0x20 frame). */
SFA_FUNC(089898F0, count_82_place_by_1330_hop) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S16(ARG(0) + 82) - 1;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *H(ARG(0) + 82) = (uint16_t)c->r[5];
    ARG(0) = c->r[5] & 0x8000;
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7) + 1u;
        c->r[5] = 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 1) = 1;
        ARG(0) = c->r[16]; c->r[31] = 0x08989934u; f_08821330(c);
        c->r[5] = (uint32_t)S8(c->r[16] + 337);
        ARG(0) = (uint32_t)S16(c->r[2] + 18);
        ARG(0) += c->r[5] != 0 ? 0x198u : 0xFFFFFFE8u;
        *H(c->r[16] + 18) = (uint16_t)ARG(0);
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = 0x30000;
        ARG(0) += 0x58;
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        *W(c->r[16] + 96) = 0x30000;
        ARG(0) = 0xFFFFBBBBu;
        *W(c->r[16] + 100) = 0x30000;
        c->r[5] = 1;
        *W(c->r[16] + 108) = 0xFFFFBBBBu;
        *B(c->r[16] + 73) = 1;
    }
    frame_s0_out(c);
}

/* (fighter): at its first step (+7 clear) 0x0898C640, +7 one up, +262 and +696 = 1, 0x0886CA2C
 * (fighter, 1), 0x08837098, +840 cleared and 0x088616EC (fighter, +194 + 0x3C); after that +262 cleared
 * when its +77 is set, 0x0898B0C8 and 0x08864740 once bit 7 of its +75 is set, else 0x08861848 (s0 kept,
 * 0x20 frame). */
SFA_FUNC(0898C2A4, first_c640_ca2c_or_b0c8_4740) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 7);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x0898C2C4u; f_0898C640(c);
        ARG(0) = *B(c->r[16] + 7) + 1u;
        c->r[5] = 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 262) = 1;
        *B(c->r[16] + 696) = 1;
        ARG(0) = c->r[16];
        c->r[5] = 1; c->r[31] = 0x0898C2E8u; f_0886CA2C(c);
        ARG(0) = c->r[16]; c->r[31] = 0x0898C2F0u; f_08837098(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 194);
        *W(c->r[16] + 840) = 0;
        c->r[5] = (ARG(0) + 0x3C) & 0xFFFF;
        ARG(0) = c->r[16]; c->r[31] = 0x0898C308u; f_088616EC(c);
        frame_s0_out(c);
        return;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) *B(c->r[16] + 262) = 0;
    ARG(0) = c->r[16]; c->r[31] = 0x0898C324u; f_0898B0C8(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75) & 0x80;
    if (ARG(0) != 0) { ARG(0) = c->r[16]; c->r[31] = 0x0898C34Cu; f_08864740(c); }
    else { ARG(0) = c->r[16]; c->r[31] = 0x0898C33Cu; f_08861848(c); }
    frame_s0_out(c);
}

void f_088219B0(Cpu *c); void f_0886BF84(Cpu *c); void f_08828C04(Cpu *c);

/* (fighter): +7 one up, +262 = 1, +696 and +196..+199 cleared, +656 = 0x23, 0x0886CA2C (fighter, 6),
 * 0x08837098, +82 = 0x50, +820 = 5, +96 = 0, +100 = 1, a new object 0x08822EAC (0x44, 5) owned by it
 * (+88) and 0x088616EC (fighter, 0x51) (s0, s1 kept, 0x20 frame). */
SFA_FUNC(0899650C, start_ca2c_6_spawn_44_16ec_51) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[17];
    ARG(0) += 1;
    c->r[17] = 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 262) = 1;
    *B(c->r[16] + 696) = 0;
    *B(c->r[16] + 199) = 0;
    *B(c->r[16] + 198) = 0;
    *B(c->r[16] + 197) = 0;
    *B(c->r[16] + 196) = 0;
    *B(c->r[16] + 656) = 0x23;
    ARG(0) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[5] = 6; c->r[31] = 0x0899655Cu; f_0886CA2C(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08996564u; f_08837098(c);
    *H(c->r[16] + 82) = 0x50;
    *W(c->r[16] + 820) = 5;
    *W(c->r[16] + 96) = 0;
    *W(c->r[16] + 100) = 1;
    ARG(0) = 0x44;
    c->r[5] = 5; c->r[31] = 0x08996588u; f_08822EAC(c);
    ARG(0) = c->r[2];
    if (ARG(0) != 0) *W(ARG(0) + 88) = c->r[16];
    ARG(0) = c->r[16];
    c->r[5] = 0x51; c->r[31] = 0x089965A0u; f_088616EC(c);
    tail_s0_s1(c);
}

/* (fighter): until bit 7 of its +75 is set, +828 = its +77 when that and +123 are set, and 0x08861848;
 * then +7 one up, and with +123 above zero and its opponent (+92) on the ground (+73 clear) 0x088616EC
 * (fighter, 0x3D with +828 set, else 0x3E); otherwise +7 = 9 and 0x088616EC (fighter, 0x41) (0x20
 * frame). */
SFA_FUNC(089A13E0, by_75_123_16ec_3d_3e_41) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = *W(ARG(0) + 92);
    if ((int32_t)c->r[6] >= 0) {
        c->r[5] = (uint32_t)S8(ARG(0) + 77);
        if (c->r[5] != 0) {
            c->r[6] = (uint32_t)S8(ARG(0) + 123);
            int none = c->r[6] == 0;
            c->r[6] = ARG(0) + 0x334;
            if (!none) *B(c->r[6] + 8) = (uint8_t)c->r[5];
        }
        c->r[31] = 0x089A1418u; f_08861848(c);
        frame_out(c);
        return;
    }
    c->r[6] = *B(ARG(0) + 7) + 1u;
    c->r[7] = (uint32_t)S8(ARG(0) + 123);
    *B(ARG(0) + 7) = (uint8_t)c->r[6];
    int nine = (int32_t)c->r[7] <= 0;
    if (!nine) {
        c->r[5] = (uint32_t)S8(c->r[5] + 73);
        nine = c->r[5] != 0;
    }
    if (nine) {
        c->r[5] = 9;
        *B(ARG(0) + 7) = 9;
        c->r[5] = 0x41; c->r[31] = 0x089A148Cu; f_088616EC(c);
        frame_out(c);
        return;
    }
    c->r[5] = (uint32_t)S8(ARG(0) + 0x33C);
    if (c->r[5] != 0) { c->r[5] = 0x3D; c->r[31] = 0x089A1470u; f_088616EC(c); }
    else { c->r[5] = 0x3E; c->r[31] = 0x089A145Cu; f_088616EC(c); }
    frame_out(c);
}

/* (obj): waits out its +82; then x (+16) by +96, +96 by +104, y (+20) by +100 and +100 by +108, +112 one
 * down (and at zero +5 one up), 0x088219B0 and 0x08821424 (s0 kept, 0x20 frame). */
SFA_FUNC(089A8F60, wait_82_then_move_count_112) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S16(c->r[16] + 82);
    *W(c->r[29] + 20) = c->r[31];
    int zero = ARG(0) == 0;
    ARG(0) -= 1;
    if (!zero) { *H(c->r[16] + 82) = (uint16_t)ARG(0); frame_s0_out(c); return; }
    ARG(0) = *W(c->r[16] + 16);
    c->r[5] = *W(c->r[16] + 96);
    c->r[6] = *W(c->r[16] + 104);
    ARG(0) += c->r[5];
    c->r[7] = *W(c->r[16] + 20);
    *W(c->r[16] + 16) = ARG(0);
    ARG(0) = c->r[5] + c->r[6];
    c->r[5] = *W(c->r[16] + 100);
    *W(c->r[16] + 96) = ARG(0);
    ARG(0) = *W(c->r[16] + 108);
    c->r[6] = c->r[7] + c->r[5];
    c->r[7] = (uint32_t)S16(c->r[16] + 112);
    *W(c->r[16] + 20) = c->r[6];
    ARG(0) = c->r[5] + ARG(0);
    c->r[5] = c->r[7] - 1;
    *W(c->r[16] + 100) = ARG(0);
    ARG(0) = (uint32_t)((int32_t)(c->r[5] << 16) >> 16);
    *H(c->r[16] + 112) = (uint16_t)c->r[5];
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 5) + 1u;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089A8FE8u; f_088219B0(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089A8FF0u; f_08821424(c);
    frame_s0_out(c);
}

/* The same as 0x088F64C4 with its byte pairs at 0x08AA29B4 (0x20 frame). */
SFA_FUNC(089A98D4, shake_about_334_163c_a_29b4) {
    c->r[29] -= 0x20;
    c->r[6] = ARG(0);
    ARG(0) = (uint32_t)S16(c->r[6] + 82) - 2;
    *H(c->r[6] + 82) = (uint16_t)ARG(0);
    c->r[7] = (uint32_t)S16(c->r[6] + 82);
    c->r[8] = 0x08AA29B4u;
    c->r[5] = c->r[6] + 0x334;
    ARG(0) = (c->r[7] & 0xF) + c->r[8];
    c->r[9] = (uint32_t)S16(c->r[5] + 2);
    c->r[8] = c->r[9] + (uint32_t)S8(ARG(0) + 1);
    *H(c->r[6] + 22) = (uint16_t)c->r[8];
    c->r[8] = (uint32_t)S16(c->r[5]);
    c->r[9] = (uint32_t)S8(ARG(0));
    ARG(0) = c->r[6];
    c->r[8] += c->r[9];
    *W(c->r[29] + 16) = c->r[31];
    *H(c->r[6] + 18) = (uint16_t)c->r[8];
    if (c->r[7] != 0) { c->r[31] = 0x089A996Cu; f_08861848(c); frame_out(c); return; }
    *B(ARG(0) + 7) = 6;
    c->r[6] = (uint32_t)S16(c->r[5]);
    c->r[7] = *B(ARG(0) + 11);
    *H(ARG(0) + 18) = (uint16_t)c->r[6];
    c->r[5] = (uint32_t)S16(c->r[5] + 2);
    c->r[6] = c->r[7] ^ 1;
    *H(ARG(0) + 22) = (uint16_t)c->r[5];
    *B(ARG(0) + 11) = (uint8_t)c->r[6];
    c->r[5] = 0xA; c->r[31] = 0x089A9958u; f_0886163C(c);
    frame_out(c);
}

/* (fighter): with its +251 or +254 set and 0x0886BF84 answering, step 1, 0, 7, 0 (+4..+7), +236 = 0xC,
 * it faces its +697 (+11), 0x08828C04 and 1; otherwise 0 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(089AAA18, try_bf84_step_1_0_7_8c04) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 251);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 0;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 254);
        if (ARG(0) == 0) { c->r[2] = 0; tail_s0_s1(c); return; }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089AAA4Cu; f_0886BF84(c);
    int go = c->r[2] != 0;
    ARG(0) = 1;
    if (go) {
        *B(c->r[16] + 4) = 1;
        ARG(0) = 7;
        *B(c->r[16] + 5) = 0;
        *B(c->r[16] + 6) = 7;
        *B(c->r[16] + 7) = 0;
        ARG(0) = 0xC;
        c->r[5] = (uint32_t)S8(c->r[16] + 697);
        *B(c->r[16] + 236) = 0xC;
        c->r[17] = 1;
        *B(c->r[16] + 11) = (uint8_t)c->r[5];
        ARG(0) = c->r[16]; c->r[31] = 0x089AAAA4u; f_08828C04(c);
    }
    c->r[2] = c->r[17];
    tail_s0_s1(c);
}

void f_088D3EC0(Cpu *c); void f_088D3D94(Cpu *c); void f_088D3DD8(Cpu *c); void f_089CEFC8(Cpu *c);
void f_089D8C40(Cpu *c);

/* (fighter): 0x088D3EC0; while its +828 is above zero it counts down with 0x088D31AC; once bit 7 of its
 * +75 is set, +7 one up, x (+16) the x of the object at 0x092E88A0 + the word for its +337 at 0x08AA6FC8
 * + 0xC0 units, +591 cleared, +828 = 0x66, 0x088616EC (fighter, 0x18) and +3 cleared (s0 kept, 0x20
 * frame). */
SFA_FUNC(089B4688, d3ec0_count_828_place_16ec_18) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); c->r[31] = 0x089B469Cu; f_088D3EC0(c);
    ARG(0) = *W(c->r[16] + 828);
    int more = (int32_t)ARG(0) > 0;
    ARG(0) -= 1;
    if (more) {
        *W(c->r[16] + 828) = ARG(0);
        ARG(0) = c->r[16]; c->r[31] = 0x089B46B4u; f_088D31AC(c);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = *B(c->r[16] + 7) + 1u;
        c->r[5] = (uint32_t)S8(c->r[16] + 337);
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = (c->r[5] << 2) + 0x08AA6FC8u;
        ARG(0) = *W(ARG(0));
        c->r[5] = *W(0x092E88A0u + 16);
        c->r[6] = 0xC00000;
        ARG(0) = c->r[5] + ARG(0) + c->r[6];
        *W(c->r[16] + 16) = ARG(0);
        *B(c->r[16] + 591) = 0;
        ARG(0) = 0x66;
        *W(c->r[16] + 828) = 0x66;
        ARG(0) = c->r[16];
        c->r[5] = 0x18; c->r[31] = 0x089B4718u; f_088616EC(c);
        *B(c->r[16] + 3) = 0;
    }
    frame_s0_out(c);
}

/* (obj): with the bytes +37 and +78 at 0x092E1228 clear, at its first sub-step (+5) +5 = 1, its owner's
 * (+88) +536 one down (its +228 cleared when it is this obj) and 0x088D3D94 (obj, 0x08AA417C, 1); later
 * 0x088D3DD8 and once bit 7 of its +75 is set +5 cleared and +4 one up; then 0x08821424 (s0 kept, 0x20
 * frame). */
SFA_FUNC(089B8160, by_round_d3d94_or_d3dd8_1424) {
    c->r[29] -= 0x20;
    c->r[5] = 0x092E1228u;
    c->r[6] = (uint32_t)S8(c->r[5] + 37);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = *W(c->r[16] + 88);
    if (c->r[6] == 0) {
        c->r[5] = (uint32_t)S8(c->r[5] + 78);
        if (c->r[5] == 0) {
            c->r[5] = *B(c->r[16] + 5);
            int later = c->r[5] != 0;
            c->r[5] += 1;
            if (!later) {
                *B(c->r[16] + 5) = (uint8_t)c->r[5];
                c->r[5] = *B(ARG(0) + 536) - 1u;
                c->r[6] = *W(ARG(0) + 228);
                *B(ARG(0) + 536) = (uint8_t)c->r[5];
                if (c->r[6] == c->r[16]) *W(ARG(0) + 228) = 0;
                ARG(0) = c->r[16];
                c->r[6] = 1;
                c->r[5] = 0x08AA417Cu; c->r[31] = 0x089B81CCu; f_088D3D94(c);
            } else {
                ARG(0) = c->r[16]; c->r[31] = 0x089B81DCu; f_088D3DD8(c);
                ARG(0) = (uint32_t)S8(c->r[16] + 75);
                if ((int32_t)ARG(0) < 0) {
                    ARG(0) = *B(c->r[16] + 4);
                    *B(c->r[16] + 5) = 0;
                    ARG(0) += 1;
                    *B(c->r[16] + 4) = (uint8_t)ARG(0);
                }
            }
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089B8200u; f_08821424(c);
    frame_s0_out(c);
}

/* (fighter): 0x088D3EC0; when its +77 is clear, +7 one up, in the air (+73 = 1), +96 = 0x200000 its way
 * and +104 0 for 0x088D31AC, then its speeds set (+108 -0x6000, +96 0x10000, +100 0x70000, +96 and +104
 * turned the other way when it faces left (+11 clear)) (s0 kept, 0x20 frame). */
SFA_FUNC(089C2B70, d3ec0_by_77_leap_31ac) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); c->r[31] = 0x089C2B84u; f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 7) + 1u;
        c->r[5] = 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 73) = 1;
        *W(c->r[16] + 96) = 0x200000;
        ARG(0) = *B(c->r[16] + 11);
        *W(c->r[16] + 104) = 0;
        if (ARG(0) == 0) {
            ARG(0) = 0 - *W(c->r[16] + 96);
            *W(c->r[16] + 96) = ARG(0);
        }
        ARG(0) = c->r[16]; c->r[31] = 0x089C2BCCu; f_088D31AC(c);
        *W(c->r[16] + 108) = 0xFFFFA000u;
        *W(c->r[16] + 96) = 0x10000;
        ARG(0) = 0x70000;
        c->r[5] = *B(c->r[16] + 11);
        *W(c->r[16] + 100) = 0x70000;
        if (c->r[5] == 0) {
            ARG(0) = *W(c->r[16] + 96);
            c->r[5] = *W(c->r[16] + 104);
            ARG(0) = 0 - ARG(0);
            *W(c->r[16] + 96) = ARG(0);
            ARG(0) = 0 - c->r[5];
            *W(c->r[16] + 104) = ARG(0);
        }
    }
    frame_s0_out(c);
}

/* The original's empty count loop up to n (ends with a0 = n + 1, a2 = 0 when n is above zero). */
static void spin_to_a1(Cpu *c) {
    ARG(0) = 0;
    c->r[6] = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (c->r[6] == 0) return;
    ARG(0) += 1;
    do {
        c->r[6] = (int32_t)ARG(0) < (int32_t)c->r[5];
        ARG(0) += 1;
    } while (c->r[6] != 0);
}

/* (obj, timer): before the timer's count (+2) reaches its +120, +96 moves by +104 toward its +18 (not
 * past it: no lower than 0 going down, no higher than 0xFF going up); either way the original's empty
 * count loop to its +80 (leaf). */
SFA_FUNC(089CE8B8, fade_96_toward_18_spin_80) {
    c->r[6] = (uint32_t)S16(c->r[5] + 2);
    c->r[7] = *B(ARG(0) + 120);
    c->r[6] = (int32_t)c->r[6] < (int32_t)c->r[7];
    c->r[5] = (uint32_t)S8(ARG(0) + 80);
    if (c->r[6] != 0) {
        c->r[8] = *W(ARG(0) + 104);
        c->r[7] = (uint32_t)S16(ARG(0) + 18);
        c->r[6] = *W(ARG(0) + 96);
        if ((int32_t)c->r[8] < 0) {
            c->r[7] = (int32_t)c->r[7] < (int32_t)c->r[6];
            c->r[6] += c->r[8];
            if (c->r[7] != 0) {
                *W(ARG(0) + 96) = c->r[6];
                if ((int32_t)c->r[6] < 0) *W(ARG(0) + 96) = 0;
            }
        } else {
            c->r[7] = (int32_t)c->r[6] < (int32_t)c->r[7];
            c->r[6] += c->r[8];
            if (c->r[7] != 0) {
                *W(ARG(0) + 96) = c->r[6];
                int under = (int32_t)c->r[6] < 256;
                c->r[6] = 0xFF;
                if (!under) *W(ARG(0) + 96) = 0xFF;
            }
        }
    }
    spin_to_a1(c);
}

/* (obj, timer): 0x089CEFC8; once the timer's count (+2) reaches its +120, +5 one up, +100 its +96, +108
 * its +104, +92 the negated +96, +73 its +13, +83 cleared, +82 = 4 and 0x089D8C40 (obj, 0) (s0, s1 kept,
 * 0x20 frame). */
SFA_FUNC(089D60D4, efc8_by_count_120_8c40) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = c->r[5]; c->r[31] = 0x089D60F0u; f_089CEFC8(c);
    ARG(0) = (uint32_t)((int32_t)((*B(c->r[16] + 120) & 0xFF) << 16) >> 16);
    c->r[5] = (uint32_t)S16(c->r[17] + 2);
    ARG(0) = (int32_t)c->r[5] < (int32_t)ARG(0);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 5) + 1u;
        c->r[5] = *W(c->r[16] + 96);
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
        ARG(0) = *W(c->r[16] + 104);
        *W(c->r[16] + 100) = c->r[5];
        *W(c->r[16] + 108) = ARG(0);
        ARG(0) = 0 - c->r[5];
        c->r[5] = c->r[16] + 0x58;
        *W(c->r[5] + 4) = ARG(0);
        ARG(0) = *B(c->r[16] + 13);
        c->r[5] = c->r[16] + 0x52;
        *B(c->r[16] + 73) = (uint8_t)ARG(0);
        ARG(0) = c->r[5] + 1;
        *B(ARG(0)) = 0;
        ARG(0) = 4;
        *B(c->r[5]) = 4;
        ARG(0) = c->r[16];
        c->r[5] = 0; c->r[31] = 0x089D6160u; f_089D8C40(c);
    }
    tail_s0_s1(c);
}

void f_08821044(Cpu *c); void f_088215C4(Cpu *c); void f_0889693C(Cpu *c);

/* (obj, timer): step 2 (+4) once the timer's count (+2) reaches the obj's +119; else at +5 clear, before
 * its +120 0x08821AA8 and 0x088215C4, from there +5 = 1; with +5 set, 0x08821044, 0x08821AA8 and
 * 0x088215C4 (s0 kept, 0x20 frame). */
SFA_FUNC(089D7408, by_count_119_120_1aa8_15c4) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[6] = *B(c->r[16] + 119);
    ARG(0) = (uint32_t)S16(c->r[5] + 2);
    c->r[5] = (uint32_t)((int32_t)((c->r[6] & 0xFF) << 16) >> 16);
    c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
    *W(c->r[29] + 20) = c->r[31];
    if (c->r[5] == 0) {
        ARG(0) = 2;
        *B(c->r[16] + 4) = 2;
        frame_s0_out(c);
        return;
    }
    c->r[5] = *B(c->r[16] + 5);
    if (c->r[5] == 0) {
        c->r[6] = (uint32_t)((int32_t)((*B(c->r[16] + 120) & 0xFF) << 16) >> 16);
        int before = (int32_t)ARG(0) < (int32_t)c->r[6];
        ARG(0) = c->r[5] + 1;
        if (before) {
            ARG(0) = c->r[16]; c->r[31] = 0x089D748Cu; f_08821AA8(c);
            ARG(0) = c->r[16]; c->r[31] = 0x089D7494u; f_088215C4(c);
            frame_s0_out(c);
            return;
        }
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089D746Cu; f_08821044(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089D7474u; f_08821AA8(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089D747Cu; f_088215C4(c);
    frame_s0_out(c);
}

/* (fighter, obj): when the settings at 0x09517A78 have +857 set and bits 0..4 of +858 all set: with
 * +856 at 5 (or below 5 with the word +8 of the side block for the fighter's +53 bit 0 (0x0935887C clear,
 * 0x09358528 set) under 0x2DC6C0) the obj's +150 cleared (set to 1 at 5), its +70 = 1 and the side
 * block's +58 = 1 (leaf). */
SFA_FUNC(088384B4, by_settings_flag_150_70) {
    c->r[7] = 0x09517A78u;
    c->r[6] = (uint32_t)S8(c->r[7] + 857);
    c->r[9] = 0;
    if (c->r[6] == 0) return;
    c->r[8] = (uint32_t)S8(c->r[7] + 858);
    c->r[6] = 1;
    c->r[10] = 1;
    for (;;) {
        c->r[10] = c->r[8] & c->r[10];
        c->r[9] += 1;
        if (c->r[10] == 0) return;
        c->r[10] = (int32_t)c->r[9] < 5;
        int more = c->r[10] != 0;
        c->r[10] = c->r[6] << (c->r[9] & 31);
        if (!more) break;
    }
    ARG(0) = (uint32_t)S8(ARG(0) + 53);
    c->r[8] = 0x09360000u;
    c->r[9] = ARG(0) & 1;
    ARG(0) = c->r[9] == 0 ? 0x0935887Cu : 0x09358528u;
    c->r[8] = (uint32_t)S8(c->r[7] + 856);
    c->r[8] = (int32_t)c->r[8] < 5;
    if (c->r[8] == 0) {
        *B(c->r[5] + 150) = 0;
    } else {
        c->r[8] = *W(ARG(0) + 8);
        c->r[9] = 0x2DC6C0;
        c->r[8] = c->r[8] < c->r[9];
        if (c->r[8] == 0) return;
        *B(c->r[5] + 150) = 0;
    }
    c->r[7] = (uint32_t)S8(c->r[7] + 856);
    c->r[8] = 5;
    if (c->r[7] == c->r[8]) *B(c->r[5] + 150) = 1;
    *B(c->r[5] + 70) = 1;
    *B(ARG(0) + 58) = 1;
}

/* (effect): +148 = 3, +86 = 0x1D, +84 = 3, +112 = 6, +114 cleared, +82 = 3, at the point pair for the
 * half at 0x09524A98 for the byte at 0x09524A90 (doubled, low 7 bits) in the list at 0x08A126B0 for the
 * settings' +856 (x +18, y +22 negated), +14 = 2 (leaf). */
SFA_FUNC(088408AC, effect_at_by_settings_26b0) {
    c->r[5] = 3;
    *W(ARG(0) + 148) = 3;
    c->r[7] = 3;
    *H(ARG(0) + 86) = 0x1D;
    *H(ARG(0) + 84) = 3;
    *H(ARG(0) + 112) = 6;
    *H(ARG(0) + 114) = 0;
    *H(ARG(0) + 82) = 3;
    c->r[5] = *B(0x09524A90u);
    c->r[5] = (uint32_t)S16(c->r[5] + c->r[5] + 0x09524A98u);
    c->r[6] = (uint32_t)S8(0x09517DD0u);
    c->r[7] = 0x08A126B0u;
    c->r[5] = (c->r[5] << 1) & 0x7F;
    c->r[6] = *W((c->r[6] << 2) + c->r[7]);
    c->r[5] <<= 1;
    c->r[5] += c->r[5];
    c->r[5] = c->r[6] + c->r[5];
    c->r[6] = (uint32_t)S16(c->r[5]);
    c->r[5] += 2;
    *H(ARG(0) + 18) = (uint16_t)c->r[6];
    c->r[5] = 0 - (uint32_t)S16(c->r[5]);
    c->r[6] = 2;
    *H(ARG(0) + 22) = (uint16_t)c->r[5];
    *B(ARG(0) + 14) = 2;
}

/* The same as 0x088848C4 with the stage word at 0x0951CE38 and the spot (0x45, 0xBD) (0x20 frame). */
SFA_FUNC(0884169C, setup_by_stage_c9c0_693c_b) {
    c->r[29] -= 0x20;
    c->r[6] = *W(0x0951CE38u);
    *B(ARG(0) + 9) = 0;
    *H(ARG(0) + 24) = 7;
    *B(ARG(0) + 12) = 0xFF;
    *B(ARG(0) + 13) = 0x18;
    c->r[7] = 3;
    *W(ARG(0) + 148) = 3;
    c->r[7] = 0xBD;
    *H(ARG(0) + 18) = 0x45;
    *H(ARG(0) + 22) = 0xBD;
    c->r[5] = (uint32_t)S8(c->r[6] + 1);
    c->r[7] = 0x25;
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] == c->r[7]) c->r[5] = 0x15;
    c->r[7] = ARG(0);
    c->r[8] = 0x08ACC9C0u;
    ARG(0) = c->r[5] + c->r[5] + c->r[8];
    c->r[8] = *H(ARG(0));
    ARG(0) = c->r[5] & 0xFFFF;
    *H(c->r[7] + 84) = (uint16_t)c->r[8];
    c->r[6] = (uint32_t)S8(c->r[6] + 3) & 0xFFFF;
    c->r[5] = 0;
    c->r[7] = 0x18; c->r[31] = 0x08841730u; f_0889693C(c);
    frame_out(c);
}

/* (obj): +84 = 0x64 when the block at 0x0951CE28 has +28 clear; else +84 the half at 0x08A11FC0 for the
 * bit of its +20 word that is set bit number +26 * 3 + +27 (counting set bits, stopping at 32 checked),
 * then 0x08821424 (0x20 frame). */
SFA_FUNC(08841DAC, by_nth_set_bit_1fc0_1424) {
    c->r[29] -= 0x20;
    c->r[5] = 0x0951CE28u;
    c->r[6] = (uint32_t)S8(c->r[5] + 28);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[6] == 0) {
        c->r[5] = 0x64;
        *H(ARG(0) + 84) = 0x64;
    } else {
        c->r[6] = (uint32_t)S8(c->r[5] + 26);
        c->r[10] = (uint32_t)S8(c->r[5] + 27);
        c->r[7] = c->r[6] + c->r[6];
        c->r[6] += c->r[7];
        c->r[10] = c->r[6] + c->r[10];
        c->r[6] = *W(c->r[5] + 20);
        c->r[9] = 0;
        c->r[8] = 0;
        c->r[7] = 0;
        c->r[5] = 1;
        for (;;) {
            c->r[11] = c->r[5] << (c->r[9] & 31);
            c->r[11] = c->r[6] & c->r[11];
            if (c->r[11] != 0) {
                int hit = c->r[10] == c->r[8];
                c->r[8] += 1;
                if (hit) break;
            }
            c->r[7] += 1;
            c->r[11] = (int32_t)c->r[7] < 32;
            c->r[9] += 1;
            if (c->r[11] == 0) break;
        }
        c->r[6] = 0x08A11FC0u;
        c->r[5] = *H(c->r[9] + c->r[9] + c->r[6]);
        *H(ARG(0) + 84) = (uint16_t)c->r[5];
    }
    c->r[31] = 0x08841E40u; f_08821424(c);
    frame_out(c);
}

/* (fighter): +439 = 1 and +386 cleared when the round's half at 0x092E1260 names it (0: unless the
 * byte at 0x08E75982 is 3 or 0xE; 1: the first fighter at 0x092E3EA0; 2: 0x092E4338; 3: 0x092E47D0)
 * (leaf). */
SFA_FUNC(088A2CCC, mark_439_by_round_56) {
    c->r[5] = (uint32_t)S16(0x092E1260u);
    int32_t v = (int32_t)c->r[5];
    c->r[6] = v < 2;
    int lo = c->r[6] != 0;
    c->r[6] = v < 3;
    uint32_t want;
    if (lo) {
        if (v < 0) return;
        c->r[5] = 0x08E70000u;
        if (v == 0) {
            c->r[5] = (uint32_t)S8(0x08E75982u);
            c->r[6] = 3;
            int three = c->r[5] == c->r[6];
            c->r[6] = 0xE;
            if (three) return;
            int e = c->r[5] == c->r[6];
            c->r[5] = 1;
            if (e) return;
            *B(ARG(0) + 439) = 1;
            *B(ARG(0) + 386) = 0;
            return;
        }
        want = 0x092E3EA0u;
    } else if (c->r[6] != 0) {
        c->r[5] = v < 4;
        want = 0x092E4338u;
    } else {
        c->r[5] = v < 4;
        int four = c->r[5] != 0;
        c->r[5] = 0x092E0000u;
        if (!four) return;
        want = 0x092E47D0u;
    }
    c->r[5] = want;
    int other = ARG(0) != c->r[5];
    c->r[5] = 1;
    if (other) return;
    *B(ARG(0) + 439) = 1;
    *B(ARG(0) + 386) = 0;
}

void f_088BAC18(Cpu *c); void f_0886A530(Cpu *c); void f_0886DEC8(Cpu *c); void f_0891B9E0(Cpu *c);

/* (obj): +4 one up, +1 = 1, +148 and +164 cleared, +86 = 0x12, +12 = 1, +13 = 0xE, +24 = 6, +9, +14 and
 * +11 cleared, 0x0882196C (obj, the script at 0x08A3C8B8) and placed 0x138 right of and 0x1F above its
 * owner (+88) (s0, s1 kept, 0x20 frame). */
SFA_FUNC(088CEB60, setup_c8b8_by_owner) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 4) + 1u;
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    c->r[5] = 1;
    c->r[17] = *W(c->r[16] + 88);
    *B(c->r[16] + 1) = 1;
    *W(c->r[16] + 148) = 0;
    *H(c->r[16] + 86) = 0x12;
    *W(c->r[16] + 164) = 0;
    *B(c->r[16] + 12) = 1;
    *B(c->r[16] + 13) = 0xE;
    *H(c->r[16] + 24) = 6;
    *B(c->r[16] + 9) = 0;
    *B(c->r[16] + 14) = 0;
    *B(c->r[16] + 11) = 0;
    c->r[5] = *W(0x08A3C8B8u);
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x088CEBD4u; f_0882196C(c);
    ARG(0) = (uint32_t)S16(c->r[17] + 18) + 0x138;
    *H(c->r[16] + 18) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)S16(c->r[17] + 22) - 0x1F;
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    tail_s0_s1(c);
}

/* (effect): 0x088BAC18; at the halves for its owner's (+124) +7 and +8 at 0x08A3CACA and 0x08A3CACE (+6,
 * +10); +93 cleared at the owner's +13 = 2, and at +13 0 or 1 set to whether the owner's +12 is set
 * (s0, s1 kept, 0x20 frame). */
SFA_FUNC(088CF96C, place_by_owner_caca_93) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 124); c->r[31] = 0x088CF988u; f_088BAC18(c);
    ARG(0) = (uint32_t)S8(c->r[17] + 7);
    c->r[5] = 0x08A3CACAu;
    ARG(0) = *H(ARG(0) + ARG(0) + c->r[5]);
    *H(c->r[16] + 6) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)S8(c->r[17] + 8);
    c->r[5] = 0x08A3CACEu;
    ARG(0) = *H(ARG(0) + ARG(0) + c->r[5]);
    *H(c->r[16] + 10) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)S8(c->r[17] + 13);
    c->r[5] = (int32_t)ARG(0) < 2;
    if (c->r[5] == 0) {
        ARG(0) = (int32_t)ARG(0) < 3;
        if (ARG(0) != 0) *B(c->r[16] + 93) = 0;
    } else if ((int32_t)ARG(0) >= 0) {
        ARG(0) = (uint32_t)S8(c->r[17] + 12);
        int none = ARG(0) == 0;
        ARG(0) = 1;
        *B(c->r[16] + 93) = none ? 0 : 1;
    }
    tail_s0_s1(c);
}

/* (effect): +4 one up, +1 = 1, +148 = 0xA, +164, +13, +12, +38, +14, +11, +9 and +82 cleared, +24 = 7, +72
 * and +168 = 1, and by its +76: 0 at (0x40, 0x80) with +84 = 6, 1 at (0x140, 0x80) with +84 = 0xC
 * (leaf). */
SFA_FUNC(088D13C8, effect_setup_by_76) {
    c->r[5] = *B(ARG(0) + 4) + 1u;
    c->r[7] = 1;
    *B(ARG(0) + 4) = (uint8_t)c->r[5];
    c->r[5] = 0xA;
    *B(ARG(0) + 1) = 1;
    *W(ARG(0) + 148) = 0xA;
    c->r[6] = 0;
    *W(ARG(0) + 164) = 0;
    *B(ARG(0) + 13) = 0;
    c->r[5] = 0;
    *B(ARG(0) + 12) = 0;
    *H(ARG(0) + 38) = 0;
    *B(ARG(0) + 14) = 0;
    *B(ARG(0) + 11) = 0;
    c->r[7] = 7;
    *B(ARG(0) + 9) = 0;
    c->r[6] = 1;
    *H(ARG(0) + 24) = 7;
    *B(ARG(0) + 72) = 1;
    c->r[5] = (uint32_t)S8(ARG(0) + 76);
    *B(ARG(0) + 168) = 1;
    if (c->r[5] == 0) {
        c->r[5] = 6;
        c->r[6] = 0x40;
        *H(ARG(0) + 84) = 6;
        c->r[5] = 0x80;
        *H(ARG(0) + 18) = 0x40;
        *H(ARG(0) + 22) = 0x80;
    } else {
        int one = c->r[5] == c->r[6];
        c->r[5] = 0xC;
        if (one) {
            c->r[6] = 0x140;
            *H(ARG(0) + 84) = 0xC;
            c->r[5] = 0x80;
            *H(ARG(0) + 18) = 0x140;
            *H(ARG(0) + 22) = 0x80;
        }
    }
    *H(ARG(0) + 82) = 0;
}

/* (fighter): while +96 is set x (+16) by it its way (+11) and +96 down by +104 to no lower than 0; when
 * its +77 is set, +77 cleared, +96 its +100 and +104 its +108; then once bit 7 of +75 is set 0x0886A530
 * and 0x0886469C, else 0x08861848 (s0 kept, 0x20 frame). Two copies. */
static void slide_slow_reload_a530_469c_at(Cpu *c, const uint32_t *b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *W(c->r[16] + 96);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[5];
    if (ARG(0) != 0) {
        c->r[6] = *B(c->r[16] + 11);
        if (c->r[6] == 0) ARG(0) = 0 - c->r[5];
        c->r[6] = *W(c->r[16] + 16);
        c->r[7] = *W(c->r[16] + 104);
        ARG(0) = c->r[6] + ARG(0);
        *W(c->r[16] + 16) = ARG(0);
        ARG(0) = c->r[5] - c->r[7];
        *W(c->r[16] + 96) = ARG(0);
        if ((int32_t)ARG(0) < 0) *W(c->r[16] + 96) = 0;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = *W(c->r[16] + 100);
        *B(c->r[16] + 77) = 0;
        c->r[5] = *W(c->r[16] + 108);
        *W(c->r[16] + 96) = ARG(0);
        *W(c->r[16] + 104) = c->r[5];
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = c->r[16]; c->r[31] = b[0]; f_0886A530(c);
        ARG(0) = c->r[16]; c->r[31] = b[1]; f_0886469C(c);
    } else {
        ARG(0) = c->r[16]; c->r[31] = b[2]; f_08861848(c);
    }
    frame_s0_out(c);
}
SFA_FUNC(08903B20, slide_slow_reload_a530_469c) {
    static const uint32_t b[3] = { 0x08903BA0u, 0x08903BA8u, 0x08903BB8u };
    slide_slow_reload_a530_469c_at(c, b);
}
SFA_FUNC(08951610, slide_slow_reload_a530_469c_b) {
    static const uint32_t b[3] = { 0x08951690u, 0x08951698u, 0x089516A8u };
    slide_slow_reload_a530_469c_at(c, b);
}

/* (fighter): 0x08861848; when its +77 is set, +7 one up, in the air (+73 = 1), its speeds set (+96
 * -0x20000, +104 0, +100 0x60000, +108 -0x6000), 0x0886DDCC, 0x0886B144 (fighter, 0x62) and 0x0886E3CC
 * (fighter, the byte at 0x08A53755, 4) and (its opponent (+92), the byte at 0x08A53757, 4); else
 * 0x0886DEC8 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(08908624, after_1848_by_77_leap_e3cc_pair) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0); c->r[31] = 0x0890863Cu; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = 0x089086C4u; f_0886DEC8(c); tail_s0_s1(c); return; }
    ARG(0) = *B(c->r[16] + 7) + 1u;
    c->r[5] = 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 73) = 1;
    *W(c->r[16] + 96) = 0xFFFE0000u;
    *W(c->r[16] + 104) = 0;
    ARG(0) = 0x60000;
    c->r[5] = 0xFFFFA000u;
    *W(c->r[16] + 100) = 0x60000;
    *W(c->r[16] + 108) = 0xFFFFA000u;
    ARG(0) = c->r[16]; c->r[31] = 0x08908680u; f_0886DDCC(c);
    ARG(0) = c->r[16];
    c->r[5] = 0x62; c->r[31] = 0x0890868Cu; f_0886B144(c);
    c->r[17] = 0x08A53754u;
    c->r[5] = *B(c->r[17] + 1);
    ARG(0) = c->r[16];
    c->r[6] = 4; c->r[31] = 0x089086A4u; f_0886E3CC(c);
    ARG(0) = *W(c->r[16] + 92);
    c->r[5] = *B(c->r[17] + 3);
    c->r[6] = 4; c->r[31] = 0x089086B4u; f_0886E3CC(c);
    tail_s0_s1(c);
}

/* (fighter): when its +828 is set and its opponent (+92) is on the ground (+73 clear), +828 cleared and
 * the round's byte at 0x092E124B = 0x18; then 0x0891B9E0, and once y (+22) is below its floor (+132)
 * +7 one up, it stands on it, +73 cleared, 0x0887C614 and 0x088616EC (fighter, 0xC); until then
 * 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(0891AD70, by_828_b9e0_land_c614_16ec_c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[16] + 0x334;
    c->r[5] = *B(ARG(0) + 8);
    *W(c->r[29] + 20) = c->r[31];
    if (c->r[5] != 0) {
        c->r[5] = (uint32_t)S8(*W(c->r[16] + 92) + 73);
        if (c->r[5] == 0) {
            *B(ARG(0) + 8) = 0;
            c->r[5] = 0x092E1228u;
            ARG(0) = 0x18;
            *B(c->r[5] + 35) = 0x18;
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0891ADBCu; f_0891B9E0(c);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (int32_t)c->r[5] < (int32_t)ARG(0);
    if (c->r[5] == 0) { ARG(0) = c->r[16]; c->r[31] = 0x0891ADD8u; f_08861848(c); frame_s0_out(c); return; }
    c->r[5] = *B(c->r[16] + 7);
    c->r[6] = 0;
    c->r[5] += 1;
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    *B(c->r[16] + 73) = 0;
    ARG(0) = 0;
    *H(c->r[16] + 20) = 0;
    ARG(0) = c->r[16]; c->r[31] = 0x0891AE04u; f_0887C614(c);
    ARG(0) = c->r[16];
    c->r[5] = 0xC; c->r[31] = 0x0891AE10u; f_088616EC(c);
    frame_s0_out(c);
}

void f_0891B994(Cpu *c); void f_08862004(Cpu *c); void f_08864888(Cpu *c);

/* (fighter): 0x0891B994; once bit 7 of its +75 is set, +7 one up, 0x0886B144 (fighter, 0x40 when its
 * opponent's (+92) +698 is set, else 0x3F) and its speeds set (+96 0x20000, +100 0x40000, +104 0, +108
 * -0x4000, +96 and +104 turned the other way when it faces left (+11 clear)); until then 0x08861848 (s0
 * kept, 0x20 frame). */
SFA_FUNC(0891C460, b994_by_75_b144_leap) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); c->r[31] = 0x0891C474u; f_0891B994(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) >= 0) { ARG(0) = c->r[16]; c->r[31] = 0x0891C488u; f_08861848(c); frame_s0_out(c); return; }
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = *W(c->r[16] + 92);
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)S8(c->r[5] + 698);
    int none = ARG(0) == 0;
    ARG(0) = c->r[16];
    if (!none) { c->r[5] = 0x40; c->r[31] = 0x0891C4B4u; f_0886B144(c); }
    else { c->r[5] = 0x3F; c->r[31] = 0x0891C4C4u; f_0886B144(c); }
    ARG(0) = *B(c->r[16] + 11);
    *W(c->r[16] + 96) = 0x20000;
    *W(c->r[16] + 100) = 0x40000;
    c->r[5] = 0xFFFFC000u;
    *W(c->r[16] + 104) = 0;
    *W(c->r[16] + 108) = 0xFFFFC000u;
    if (ARG(0) == 0) {
        ARG(0) = *W(c->r[16] + 96);
        c->r[5] = *W(c->r[16] + 104);
        ARG(0) = 0 - ARG(0);
        *W(c->r[16] + 96) = ARG(0);
        ARG(0) = 0 - c->r[5];
        *W(c->r[16] + 104) = ARG(0);
    }
    frame_s0_out(c);
}

/* (fighter): +7 = 3, +192 = 2, +235 = 1, 0x08863A50, 0x0886CA2C (fighter, +194), then 0x08861674
 * (fighter, +194 + 0x12 (0x18 with +78 set), + 3 more with +193 set, + 0x1E more with +430 set) (s0
 * kept, 0x20 frame). */
SFA_FUNC(08920584, step_3_ca2c_1674_by_78_193_430) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 3;
    c->r[5] = 2;
    *B(c->r[16] + 7) = 3;
    ARG(0) = 1;
    *B(c->r[16] + 192) = 2;
    *B(c->r[16] + 235) = 1;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x089205B4u; f_08863A50(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; c->r[31] = 0x089205C0u; f_0886CA2C(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[6] = (uint32_t)S8(c->r[16] + 78);
    ARG(0) = (uint32_t)((int32_t)(ARG(0) << 24) >> 24) & 0xFFFF;
    c->r[5] = c->r[6] != 0 ? 0x18 : 0x12;
    c->r[6] = (uint32_t)S8(c->r[16] + 193);
    if (c->r[6] != 0) {
        ARG(0) += c->r[5];
        ARG(0) = (ARG(0) + 3) & 0xFFFF;
    } else {
        ARG(0) = (c->r[5] + ARG(0)) & 0xFFFF;
    }
    c->r[6] = (uint32_t)S8(c->r[16] + 430);
    c->r[5] = ARG(0);
    if (c->r[6] != 0) c->r[5] = (ARG(0) + 0x1E) & 0xFFFF;
    ARG(0) = c->r[16]; c->r[31] = 0x0892061Cu; f_08861674(c);
    frame_s0_out(c);
}

/* The same as 0x08936644 with +696 also cleared (0x20 frame). */
SFA_FUNC(08938EE0, by_75_leap_by_78_16ec_696) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)c->r[5] >= 0) { c->r[31] = 0x08938F7Cu; f_08861848(c); frame_out(c); return; }
    c->r[5] = *B(ARG(0) + 7) + 1u;
    c->r[6] = 1;
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    *B(ARG(0) + 73) = 1;
    *B(ARG(0) + 696) = 0;
    *W(ARG(0) + 100) = 0x50000;
    c->r[6] = 0xFFFFB000u;
    c->r[5] = (uint32_t)S8(ARG(0) + 78);
    *W(ARG(0) + 108) = 0xFFFFB000u;
    if ((int32_t)c->r[5] < 0) {
        c->r[7] = 4;
        c->r[5] = 0xFFFFFB00u;
        c->r[6] = 0x40000;
    } else {
        c->r[7] = 3;
        c->r[5] = 0x500;
        c->r[6] = 0xFFFC8000u;
    }
    c->r[8] = *B(ARG(0) + 11);
    if (c->r[8] != 0) {
        c->r[6] = 0 - c->r[6];
        c->r[5] = 0 - c->r[5];
    }
    *W(ARG(0) + 96) = c->r[6];
    *W(ARG(0) + 104) = c->r[5];
    c->r[5] = c->r[7]; c->r[31] = 0x08938F68u; f_088616EC(c);
    frame_out(c);
}

/* (obj): +82 one down; until it is below zero 0x088768F0; then step 1, 1, 0, 0, 0 (+0, +4..+7), +96 the
 * word for its +346 at 0x08A74630 (negated while +96 was not below zero), +100 the word three after it
 * and 0x0887684C (obj, +344) (0x20 frame). */
SFA_FUNC(08940D48, count_82_relaunch_by_346_684c) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S16(ARG(0) + 82) - 1;
    c->r[7] = c->r[6] << 16;
    c->r[5] = (uint32_t)((int32_t)c->r[7] >> 16);
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = (uint16_t)c->r[6];
    if ((int32_t)c->r[5] >= 0) { c->r[31] = 0x08940DE4u; f_088768F0(c); frame_out(c); return; }
    c->r[5] = 1;
    *B(ARG(0)) = 1;
    *B(ARG(0) + 4) = 1;
    c->r[5] = (uint32_t)S8(ARG(0) + 346);
    *B(ARG(0) + 5) = 0;
    c->r[6] = c->r[5] << 2;
    *B(ARG(0) + 6) = 0;
    *B(ARG(0) + 7) = 0;
    c->r[5] = 0x08A74630u;
    c->r[7] = *W(ARG(0) + 96);
    c->r[6] += c->r[5];
    c->r[5] = *W(c->r[6]);
    if ((int32_t)c->r[7] >= 0) c->r[5] = 0 - c->r[5];
    *W(ARG(0) + 96) = c->r[5];
    c->r[5] = *W(c->r[6] + 12);
    c->r[6] = (uint32_t)S8(ARG(0) + 344);
    *W(ARG(0) + 100) = c->r[5];
    c->r[5] = (uint32_t)((int32_t)(c->r[6] << 24) >> 24) & 0xFFFF;
    c->r[31] = 0x08940DD0u; f_0887684C(c);
    frame_out(c);
}

/* (fighter, step): when 0x08862004 answers, +235, +20 and +73 cleared, 0x08864888 and at step 1, 0, 3, 2
 * (+4..+7) 0x088616EC (fighter, step); else 0x08861848 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(0894311C, by_2004_land_4888_16ec_at_1032) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = c->r[5] << 16;
    c->r[16] = ARG(0);
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = (uint32_t)((int32_t)c->r[17] >> 16); c->r[31] = 0x0894313Cu; f_08862004(c);
    if (c->r[2] == 0) { ARG(0) = c->r[16]; c->r[31] = 0x08943180u; f_08861848(c); tail_s0_s1(c); return; }
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    *B(c->r[16] + 235) = 0;
    ARG(0) <<= 16;
    *H(c->r[16] + 20) = (uint16_t)ARG(0);
    *B(c->r[16] + 73) = 0;
    ARG(0) = c->r[16]; c->r[31] = 0x08943160u; f_08864888(c);
    ARG(0) = *B(c->r[16] + 4);
    c->r[5] = 1;
    if (ARG(0) == c->r[5]) {
        ARG(0) = *B(c->r[16] + 5);
        if (ARG(0) == 0) {
            ARG(0) = *B(c->r[16] + 6);
            c->r[5] = 3;
            if (ARG(0) == c->r[5]) {
                ARG(0) = *B(c->r[16] + 7);
                c->r[5] = 2;
                int two = ARG(0) == c->r[5];
                c->r[5] = c->r[17] & 0xFFFF;
                if (two) { ARG(0) = c->r[16]; c->r[31] = 0x089431C4u; f_088616EC(c); }
            }
        }
    }
    tail_s0_s1(c);
}

/* (fighter): +6 = 3, +82 = 0x3C, +692 = +692 less one (or, when that is below zero, the byte for
 * 0x08821368 & 0xF at 0x08A76378; 0 when its opponent's (+92) +338 is 0x19) and 0x0886163C (fighter,
 * the byte for that at 0x08A763B8) (s0, s1 kept, 0x20 frame). */
SFA_FUNC(0894731C, step_3_by_692_6378_163c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 3;
    c->r[5] = (uint32_t)S8(c->r[16] + 692);
    *B(c->r[16] + 6) = 3;
    ARG(0) = c->r[5] - 1;
    ARG(0) <<= 24;
    *W(c->r[29] + 20) = c->r[17];
    c->r[6] = 0x3C;
    c->r[17] = *W(c->r[16] + 92);
    ARG(0) = (uint32_t)((int32_t)ARG(0) >> 24);
    *W(c->r[29] + 24) = c->r[31];
    *H(c->r[16] + 82) = 0x3C;
    if ((int32_t)ARG(0) < 0) {
        c->r[31] = 0x08947360u; f_08821368(c);
        c->r[5] = 0x08A76378u;
        ARG(0) = (c->r[2] & 0xF) + c->r[5];
        ARG(0) = (uint32_t)S8(ARG(0));
    }
    c->r[5] = (uint32_t)S8(c->r[17] + 338);
    c->r[6] = 0x19;
    if (c->r[5] == c->r[6]) ARG(0) = 0;
    c->r[5] = 0x08A763B8u;
    *B(c->r[16] + 692) = (uint8_t)ARG(0);
    ARG(0) += c->r[5];
    c->r[5] = (uint32_t)S8(ARG(0));
    ARG(0) = c->r[16];
    c->r[5] = (uint32_t)((int32_t)(c->r[5] << 24) >> 24) & 0xFFFF;
    c->r[31] = 0x089473ACu; f_0886163C(c);
    tail_s0_s1(c);
}

void f_0886DB94(Cpu *c); void f_08971D6C(Cpu *c); void f_0886BF84(Cpu *c); void f_088219B0(Cpu *c);

/* (fighter): unless bit 7 of its +386 is set, when (with +251 set) +536 is below 2 or (with +251 clear)
 * +536 is clear and 0x0886BF84 answers, step 1, 0, 7, 0 (+4..+7), +236 = 4, +235 = 1, it faces its +697
 * (+11), 0x0886DB94 and 1; otherwise 0 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(0894F80C, try_bf84_step_1_0_7_db94) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 386);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    int go = 0;
    if ((int32_t)c->r[5] >= 0) {
        c->r[5] = (uint32_t)S8(c->r[16] + 251);
        ARG(0) = *B(c->r[16] + 536);
        if (c->r[5] != 0) {
            ARG(0) = (int32_t)ARG(0) < 2;
            go = ARG(0) != 0;
        } else {
            go = ARG(0) == 0;
        }
    }
    if (go) {
        ARG(0) = c->r[16]; c->r[31] = 0x0894F844u; f_0886BF84(c);
        int none = c->r[2] == 0;
        ARG(0) = 1;
        if (!none) {
            *B(c->r[16] + 4) = 1;
            ARG(0) = 7;
            *B(c->r[16] + 5) = 0;
            *B(c->r[16] + 6) = 7;
            ARG(0) = 4;
            *B(c->r[16] + 7) = 0;
            *B(c->r[16] + 236) = 4;
            c->r[17] = 1;
            ARG(0) = (uint32_t)S8(c->r[16] + 697);
            *B(c->r[16] + 235) = 1;
            *B(c->r[16] + 11) = (uint8_t)ARG(0);
            ARG(0) = c->r[16]; c->r[31] = 0x0894F880u; f_0886DB94(c);
            c->r[2] = c->r[17];
            tail_s0_s1(c);
            return;
        }
    }
    c->r[2] = 0;
    tail_s0_s1(c);
}

/* (fighter): 0x08861848; when its +77 is clear, +7 one up, in the air (+73 = 1) and, by bits 0..1 of
 * its +362, +96 a 32nd of the way from its x (+16) to the x of 0x08821330's answer (+0xC0 units more
 * with bit 0 set) or 0, +104 0, +100 0xB0000 and +108 -0x5800 (s0 kept, 0x20 frame). */
SFA_FUNC(0895F370, after_1848_leap_to_1330) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); c->r[31] = 0x0895F384u; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 7) + 1u;
        c->r[5] = 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 73) = 1;
        ARG(0) = c->r[16]; c->r[31] = 0x0895F3ACu; f_08821330(c);
        ARG(0) = *H(c->r[16] + 362);
        c->r[6] = ARG(0) & 3;
        c->r[5] = c->r[2];
        if (c->r[6] == 0) {
            *W(c->r[16] + 96) = 0;
        } else {
            c->r[5] = *W(c->r[5] + 16);
            c->r[6] = ARG(0) & 1;
            ARG(0) = *W(c->r[16] + 16);
            ARG(0) = c->r[5] - ARG(0);
            if (c->r[6] != 0) {
                c->r[5] = 0x1800000;
                ARG(0) += c->r[5];
            }
            ARG(0) = (uint32_t)((int32_t)ARG(0) >> 5);
            *W(c->r[16] + 96) = ARG(0);
        }
        *W(c->r[16] + 104) = 0;
        ARG(0) = 0xB0000;
        c->r[5] = 0xFFFFA800u;
        *W(c->r[16] + 100) = 0xB0000;
        *W(c->r[16] + 108) = 0xFFFFA800u;
    }
    frame_s0_out(c);
}

/* (obj): 0x08971D6C; once y (+22) is down to its floor (+132, as unsigned halves) it stands on it and
 * +83 one down: below zero step 2 (+4), else it bounces (+100 halved and turned round); then 0x088219B0
 * and 0x088215C4 on odd frames (the round's bytes +59 + +66 at 0x08E75910) (s0 kept, 0x20 frame). */
SFA_FUNC(08971288, d6c_bounce_by_83_19b0) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); c->r[31] = 0x0897129Cu; f_08971D6C(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    c->r[6] = ARG(0) & 0xFFFF;
    c->r[5] &= 0xFFFF;
    c->r[5] = (int32_t)c->r[6] < (int32_t)c->r[5];
    int above = c->r[5] != 0;
    c->r[5] = c->r[16] + 0x52;
    if (!above) {
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        ARG(0) = c->r[5] + 1;
        c->r[5] = (uint32_t)S8(ARG(0)) - 1;
        c->r[6] = c->r[5] << 24;
        *B(ARG(0)) = (uint8_t)c->r[5];
        ARG(0) = (uint32_t)((int32_t)c->r[6] >> 24);
        int done = (int32_t)ARG(0) < 0;
        ARG(0) = 2;
        if (done) {
            *B(c->r[16] + 4) = 2;
        } else {
            ARG(0) = 0 - (uint32_t)((int32_t)*W(c->r[16] + 100) >> 1);
            *W(c->r[16] + 100) = ARG(0);
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089712FCu; f_088219B0(c);
    ARG(0) = 0x08E75910u;
    c->r[5] = (uint32_t)S8(ARG(0) + 59);
    ARG(0) = (uint32_t)S8(ARG(0) + 66);
    ARG(0) = (c->r[5] + ARG(0)) & 1;
    if (ARG(0) != 0) { ARG(0) = c->r[16]; c->r[31] = 0x08971324u; f_088215C4(c); }
    frame_s0_out(c);
}

/* (fighter): +820 = 1 when it should turn round: with +373 set when it faces away from 0x08821330's
 * answer (past it by 0xC0 or not); with +373 clear when bits 0..1 of its +362 are clear, or bit 0 of
 * +290 is set; else +820 cleared (s0 kept, 0x20 frame). */
SFA_FUNC(0898C6CC, set_820_by_facing) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 373);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x0898C6ECu; f_08821330(c);
        c->r[5] = *B(c->r[16] + 11);
        c->r[6] = (uint32_t)S16(c->r[2] + 18);
        c->r[7] = (uint32_t)S16(c->r[16] + 18);
        c->r[6] += 0xC0;
        c->r[6] = (int32_t)c->r[6] < (int32_t)c->r[7];
        ARG(0) = c->r[5];
        if (c->r[6] == 0) ARG(0) = (c->r[5] ^ 1) & 0xFF;
    } else {
        ARG(0) = *H(c->r[16] + 362) & 3;
        int none = ARG(0) == 0;
        ARG(0) = 1;
        if (none) { *W(c->r[16] + 820) = 1; frame_s0_out(c); return; }
        c->r[5] = *B(c->r[16] + 11);
        c->r[6] = *H(c->r[16] + 290) & 1;
        ARG(0) = c->r[5];
        if (c->r[6] != 0) ARG(0) = (c->r[5] ^ 1) & 0xFF;
    }
    int differ = c->r[5] != ARG(0);
    ARG(0) = 1;
    *W(c->r[16] + 820) = differ ? 1 : 0;
    frame_s0_out(c);
}

/* (obj, owner): +4 one up, +72 = 1, it takes the owner's +24, +12, +13, +11, +14, +38, x (+18), floor
 * (+132, as its y +22), +86 (its +337) and +164, then the handler for its +3 at 0x08A98B38 called with
 * (obj, owner) (0x20 frame). */
SFA_FUNC(089994B0, copy_owner_72_handler_by_3) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 4) + 1u;
    c->r[7] = 1;
    *B(ARG(0) + 4) = (uint8_t)c->r[6];
    *B(ARG(0) + 72) = 1;
    c->r[6] = *H(c->r[5] + 24);
    *H(ARG(0) + 24) = (uint16_t)c->r[6];
    c->r[6] = (uint32_t)S8(c->r[5] + 12);
    *B(ARG(0) + 12) = (uint8_t)c->r[6];
    c->r[6] = *B(c->r[5] + 13);
    *B(ARG(0) + 13) = (uint8_t)c->r[6];
    c->r[6] = *B(c->r[5] + 11);
    *B(ARG(0) + 11) = (uint8_t)c->r[6];
    c->r[6] = *B(c->r[5] + 14);
    *B(ARG(0) + 14) = (uint8_t)c->r[6];
    c->r[6] = (uint32_t)S16(c->r[5] + 38);
    *H(ARG(0) + 38) = (uint16_t)c->r[6];
    c->r[6] = (uint32_t)S16(c->r[5] + 18);
    *H(ARG(0) + 18) = (uint16_t)c->r[6];
    c->r[6] = (uint32_t)S16(c->r[5] + 132);
    *H(ARG(0) + 22) = (uint16_t)c->r[6];
    c->r[6] = (uint32_t)S8(c->r[5] + 337);
    c->r[7] = *B(ARG(0) + 3);
    *H(ARG(0) + 86) = (uint16_t)c->r[6];
    c->r[6] = *W(c->r[5] + 164);
    *W(ARG(0) + 164) = c->r[6];
    c->r[6] = 0x08A98B38u;
    c->r[7] <<= 2;
    c->r[6] = c->r[7] + c->r[6];
    c->r[6] = *W(c->r[6]);
    *W(c->r[29] + 16) = c->r[31];
    c->r[31] = 0x08999544u; rt_call_indirect(c, c->r[6]);
    frame_out(c);
}

void f_0886C8F4(Cpu *c); void f_088D2C8C(Cpu *c);

/* (fighter): with its +386 clear, +366 at least 48, +536 clear, in the air (+73) and 0x0886C8F4
 * answering, +81 its +564, step 1, 0, 8, 0 (+4..+7), +236 = 9, it faces its +697 (+11), +235 = 1,
 * 0x0886D2EC and 1; otherwise 0 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(089AABFC, try_c8f4_step_1_0_8_d2ec) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 386);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 0;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 366);
        ARG(0) = (int32_t)ARG(0) < 48;
        if (ARG(0) == 0) {
            ARG(0) = *B(c->r[16] + 536);
            if (ARG(0) == 0) {
                ARG(0) = (uint32_t)S8(c->r[16] + 73);
                if (ARG(0) != 0) {
                    ARG(0) = c->r[16]; c->r[31] = 0x089AAC4Cu; f_0886C8F4(c);
                    if (c->r[2] != 0) {
                        ARG(0) = (uint32_t)S8(c->r[16] + 564);
                        c->r[5] = 1;
                        *B(c->r[16] + 81) = (uint8_t)ARG(0);
                        *B(c->r[16] + 4) = 1;
                        ARG(0) = 8;
                        *B(c->r[16] + 5) = 0;
                        *B(c->r[16] + 6) = 8;
                        *B(c->r[16] + 7) = 0;
                        ARG(0) = 9;
                        c->r[5] = (uint32_t)S8(c->r[16] + 697);
                        *B(c->r[16] + 236) = 9;
                        ARG(0) = 1;
                        *B(c->r[16] + 11) = (uint8_t)c->r[5];
                        *B(c->r[16] + 235) = 1;
                        c->r[17] = 1;
                        ARG(0) = c->r[16]; c->r[31] = 0x089AAC98u; f_0886D2EC(c);
                    }
                }
            }
        }
    }
    c->r[2] = c->r[17];
    tail_s0_s1(c);
}

/* (fighter): x (+16) by +96 (the other way with +78 clear), +96 by +104, it faces its +697 (+11); with
 * the bit for its +78 set in +238, +653 = -1 and 0x0886469C; else 0x08861848 while +96 is above 0x24000
 * (0x30000 with +193 set), then 0x0886469C (0x20 frame). */
SFA_FUNC(089ACAE0, glide_by_96_until_slow_469c) {
    c->r[29] -= 0x20;
    c->r[7] = (uint32_t)S8(ARG(0) + 78);
    c->r[6] = *W(ARG(0) + 16);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = *W(ARG(0) + 96);
    c->r[6] = c->r[7] != 0 ? c->r[6] + c->r[5] : c->r[6] - c->r[5];
    *W(ARG(0) + 16) = c->r[6];
    c->r[6] = *W(ARG(0) + 104);
    c->r[8] = (uint32_t)S8(ARG(0) + 697);
    c->r[5] += c->r[6];
    *W(ARG(0) + 96) = c->r[5];
    c->r[5] = (uint32_t)S8(ARG(0) + 238);
    c->r[6] = 1u << (c->r[7] & 31);
    c->r[5] &= c->r[6];
    *B(ARG(0) + 11) = (uint8_t)c->r[8];
    if (c->r[5] != 0) {
        c->r[5] = 0xFFFFFFFFu;
        *B(ARG(0) + 653) = 0xFF;
    } else {
        c->r[7] = (uint32_t)S8(ARG(0) + 193);
        c->r[6] = 0x24000;
        c->r[5] = *W(ARG(0) + 96);
        if (c->r[7] != 0) c->r[6] = 0x30000;
        c->r[5] = (int32_t)c->r[6] < (int32_t)c->r[5];
        if (c->r[5] != 0) { c->r[31] = 0x089ACB6Cu; f_08861848(c); frame_out(c); return; }
    }
    c->r[31] = 0x089ACB80u; f_0886469C(c);
    frame_out(c);
}

/* (fighter): +7 one up, 0x088D3EC0, then by its +692 (below 6) 0x088D2C8C (fighter, 3 for 0 and 2, 4
 * for 1 and 5, 5 for 3, 6 for 4) and +82 = 0x4E (0x3C for 3) (s0 kept, 0x20 frame). */
SFA_FUNC(089B8358, d3ec0_d2c8c_by_692) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *B(c->r[16] + 7) + 1u;
    *W(c->r[29] + 20) = c->r[31];
    *B(c->r[16] + 7) = (uint8_t)c->r[5]; c->r[31] = 0x089B8378u; f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 692);
    c->r[5] = ARG(0) < 6u;
    if (c->r[5] != 0) {
        uint32_t k = ARG(0), arg, n = 0x4E, at, ra;
        if (k == 1) { at = 3; arg = 4; ra = 0x089B83E8u; }
        else if (k == 3) { at = 4; arg = 5; n = 0x3C; ra = 0x089B8400u; }
        else if (k == 4) { at = 5; arg = 6; ra = 0x089B83D0u; }
        else if (k == 5) { at = 5; arg = 4; ra = 0x089B83E8u; }
        else { at = 5; arg = 3; ra = 0x089B83B8u; }
        c->r[1] = at;
        ARG(0) = c->r[16];
        c->r[5] = arg; c->r[31] = ra; f_088D2C8C(c);
        ARG(0) = n;
        *H(c->r[16] + 82) = (uint16_t)n;
    }
    frame_s0_out(c);
}

/* (obj): at its first sub-step (+5) +5 = 1 and +82, +83 cleared; then +82 one down, and below zero +82
 * = 3, +83 one up (back to 0 at 6) and the halves at 0x0951F9F2 and 0x0951F9F6 the point pair for +83
 * at 0x08AB62F8 (leaf). */
SFA_FUNC(089CDBB4, cycle_83_points_62f8) {
    c->r[6] = *B(ARG(0) + 5);
    c->r[5] = ARG(0) + 0x52;
    if (c->r[6] == 0) {
        c->r[6] += 1;
        *B(ARG(0) + 5) = (uint8_t)c->r[6];
        *B(c->r[5]) = 0;
        *B(c->r[5] + 1) = 0;
    }
    ARG(0) = (uint32_t)S8(c->r[5]) - 1;
    c->r[6] = ARG(0) << 24;
    *B(c->r[5]) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[6] >> 24);
    if ((int32_t)ARG(0) >= 0) return;
    ARG(0) = (uint32_t)S8(c->r[5] + 1) + 1;
    c->r[6] = 3;
    ARG(0) <<= 16;
    *B(c->r[5]) = 3;
    ARG(0) = (uint32_t)((int32_t)ARG(0) >> 16);
    c->r[6] = (int32_t)ARG(0) < 6;
    if (c->r[6] == 0) ARG(0) = 0;
    c->r[6] = (ARG(0) << 1) << 16;
    *B(c->r[5] + 1) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[6] >> 16);
    c->r[5] = 0x08AB62F8u;
    ARG(0) = ARG(0) + ARG(0) + c->r[5];
    c->r[5] = (uint32_t)S16(ARG(0));
    c->r[6] = 0x0951F950u;
    ARG(0) = (uint32_t)S16(ARG(0) + 2);
    *H(c->r[6] + 162) = (uint16_t)c->r[5];
    *H(c->r[6] + 166) = (uint16_t)ARG(0);
}

/* (obj, owner): +4 one up, +82 = 6, +96 shifted up 8 bits and 0x0882196C (obj, the script for its +116:
 * from the owner's +280 list with bit 7 set, else (with +86 = 0xB, +148 = 0, +164 = 1) from the 8-byte
 * entries at the word at 0x08A27A50) (0x20 frame). */
SFA_FUNC(089CF178, start_by_116_script) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 4);
    c->r[7] = c->r[5];
    c->r[5] = c->r[6] + 1;
    c->r[6] = *W(ARG(0) + 96);
    c->r[8] = 6;
    *B(ARG(0) + 4) = (uint8_t)c->r[5];
    *H(ARG(0) + 82) = 6;
    c->r[5] = c->r[6] << 8;
    c->r[6] = *B(ARG(0) + 116);
    *W(ARG(0) + 96) = c->r[5];
    c->r[5] = ARG(0);
    c->r[8] = c->r[6] & 0x80;
    *W(c->r[29] + 16) = c->r[31];
    ARG(0) = c->r[7];
    if (c->r[8] != 0) {
        ARG(0) = *W(ARG(0) + 280);
        c->r[6] <<= 2;
        ARG(0) += c->r[6];
        c->r[6] = *W(ARG(0));
        ARG(0) = c->r[5];
        c->r[5] = c->r[6]; c->r[31] = 0x089CF214u; f_0882196C(c);
        frame_out(c);
        return;
    }
    *H(c->r[5] + 86) = 0xB;
    ARG(0) = 1;
    *W(c->r[5] + 148) = 0;
    *W(c->r[5] + 164) = 1;
    ARG(0) = *W(0x08A27A50u);
    c->r[6] <<= 3;
    c->r[6] = ARG(0) + c->r[6];
    ARG(0) = c->r[5];
    c->r[5] = c->r[6]; c->r[31] = 0x089CF1ECu; f_0882196C(c);
    frame_out(c);
}

/* (obj, timer): step 2 (+4) once the timer's count (+2) reaches its +119; before that x (+16) by +96,
 * and once x (+18) goes outside its +112..+114 it is put back at that edge, turns round (+11) and +96
 * turns round; then 0x08821AA8 and 0x088215C4 (s0 kept, 0x20 frame). */
SFA_FUNC(089D30D0, pace_112_114_by_count_119) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 119);
    c->r[6] &= 0xFF;
    c->r[5] = (uint32_t)S16(c->r[5] + 2);
    c->r[6] = (uint32_t)((int32_t)(c->r[6] << 16) >> 16);
    c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = 2;
        *B(c->r[16] + 4) = 2;
        frame_s0_out(c);
        return;
    }
    ARG(0) = *W(c->r[16] + 16);
    c->r[7] = *W(c->r[16] + 96);
    c->r[6] = *B(c->r[16] + 11);
    ARG(0) += c->r[7];
    *W(c->r[16] + 16) = ARG(0);
    ARG(0) = (uint32_t)S16(c->r[16] + 18);
    if (c->r[6] != 0) {
        c->r[5] = (uint32_t)S16(c->r[16] + 114);
        ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
    } else {
        c->r[5] = (uint32_t)S16(c->r[16] + 112);
        ARG(0) = (int32_t)c->r[5] < (int32_t)ARG(0);
    }
    int inside = ARG(0) != 0;
    ARG(0) = c->r[6] ^ 1;
    if (!inside) {
        *H(c->r[16] + 18) = (uint16_t)c->r[5];
        c->r[5] = 0 - c->r[7];
        *B(c->r[16] + 11) = (uint8_t)ARG(0);
        *W(c->r[16] + 96) = c->r[5];
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089D314Cu; f_08821AA8(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089D3154u; f_088215C4(c);
    frame_s0_out(c);
}

/* (the tail of an ADPCM encode step; the caller's a0 the sign, a1 the code byte, a2 the state, a3 the
 * high-nibble flag, t0 the step index, t1 the code bits, t2 the predictor, t3 and v0 the delta parts):
 * the predictor moved by the delta and clamped to a half, the step index moved by the word for the code
 * at 0x08A02F98 and kept in 0..0x58, the code put in the low or high nibble of the byte and the predictor
 * and index kept in the state (leaf). */
SFA_FUNC(088071E4, adpcm_step_tail) {
    c->r[9] |= 1;
    c->r[2] = c->r[11] + c->r[2];
    if (ARG(0) == 0) c->r[10] += c->r[2];
    else c->r[10] -= c->r[2];
    c->r[11] = c->r[10];
    c->r[2] = 0x7FFF;
    c->r[2] = (int32_t)c->r[2] < (int32_t)c->r[11];
    c->r[10] = (int32_t)c->r[10] < -32768;
    if (c->r[2] != 0) c->r[11] = 0x7FFF;
    else if (c->r[10] != 0) c->r[11] = 0xFFFF8000u;
    ARG(0) = c->r[9] | ARG(0);
    c->r[10] = 0x08A02F98u;
    c->r[9] = (ARG(0) << 2) + c->r[10];
    c->r[9] = *W(c->r[9]);
    c->r[8] += c->r[9];
    if ((int32_t)c->r[8] < 0) c->r[8] = 0;
    c->r[9] = (int32_t)c->r[8] < 89;
    if (c->r[9] == 0) c->r[8] = 0x58;
    if (c->r[7] != 0) {
        c->r[7] = (uint32_t)S8(c->r[5]);
        ARG(0) &= 0xF;
        ARG(0) = c->r[7] | ARG(0);
    } else {
        ARG(0) = (ARG(0) << 4) & 0xF0;
    }
    *B(c->r[5]) = (uint8_t)ARG(0);
    *W(c->r[6]) = c->r[11];
    *B(c->r[6] + 4) = (uint8_t)c->r[8];
}

/* (the tail of a fighter setup; s0 and a0 two picks, s1 the settings, s2 the fighter, s3 an index, s4 a
 * kind): s3 moved by 0x2A (0x54 for a settings +79 of 1..6), the fighter's +371 the byte at 0x08A0F434
 * for it when that is set (when the picks match, only with +79 below 7), then +430 = 1 when its +371 is
 * the kind and its +338 is 0xA, else cleared; then the caller's s0..s4 and ra back and its 0x20 frame
 * gone. */
SFA_FUNC(0883168C, setup_tail_371_430) {
    c->r[5] = (uint32_t)S8(c->r[17] + 79);
    c->r[19] += 0x2A;
    if ((int32_t)c->r[5] > 0) {
        c->r[5] = (int32_t)c->r[5] < 7;
        if (c->r[5] != 0) c->r[19] += 0x2A;
    }
    int look = 1;
    if (c->r[16] == ARG(0)) {
        ARG(0) = (uint32_t)S8(c->r[17] + 79);
        ARG(0) = (int32_t)ARG(0) < 7;
        look = ARG(0) != 0;
    }
    ARG(0) = 0x08A10000u;
    if (look) {
        ARG(0) = 0x08A0F434u;
        c->r[19] = (uint32_t)S8(c->r[19] + ARG(0));
        if (c->r[19] != 0) *B(c->r[18] + 371) = (uint8_t)c->r[19];
    }
    ARG(0) = (uint32_t)S8(c->r[18] + 371);
    if (ARG(0) != c->r[20]) {
        *B(c->r[18] + 430) = 0;
    } else {
        ARG(0) = (uint32_t)S8(c->r[18] + 338);
        c->r[5] = 0xA;
        int ten = ARG(0) == c->r[5];
        ARG(0) = 1;
        *B(c->r[18] + 430) = ten ? 1 : 0;
    }
    for (int k = 0; k < 5; k++) c->r[16 + k] = *W(c->r[29] + 4 * k);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (effect): +4 one up, +1 = 1, +148 = 3, +86 = 0x21, +164 and +9 and +11 cleared, +24 = 6, +14 = 2, +12 =
 * 1, +13 its +78 + 4, +84 the byte for its +32 at 0x08ACCBE2 + 2, and 0x0880AEA8 (2, the 0x20 bytes for
 * +32 at 0x08ACC480, 0, +13, 1) (0x30 frame). */
SFA_FUNC(08844D18, effect_palette_by_32_aea8) {
    c->r[29] -= 0x30;
    c->r[5] = *B(ARG(0) + 4) + 1u;
    c->r[6] = 1;
    *B(ARG(0) + 4) = (uint8_t)c->r[5];
    c->r[5] = 3;
    *B(ARG(0) + 1) = 1;
    c->r[6] = 0x21;
    *W(ARG(0) + 148) = 3;
    *H(ARG(0) + 86) = 0x21;
    c->r[5] = 6;
    *W(ARG(0) + 164) = 0;
    *H(ARG(0) + 24) = 6;
    *B(ARG(0) + 9) = 0;
    c->r[5] = 2;
    c->r[7] = (uint32_t)S8(ARG(0) + 78);
    *B(ARG(0) + 14) = 2;
    c->r[5] = 1;
    *B(ARG(0) + 11) = 0;
    *B(ARG(0) + 12) = 1;
    c->r[5] = (uint32_t)S16(ARG(0) + 32);
    c->r[7] += 4;
    c->r[6] = 0x08ACCBE2u;
    *B(ARG(0) + 13) = (uint8_t)c->r[7];
    c->r[6] = c->r[5] + c->r[6];
    c->r[6] = *B(c->r[6]) + 2u;
    *H(ARG(0) + 84) = (uint16_t)c->r[6];
    c->r[5] = (c->r[5] << 5) + 0x08ACC480u;
    ARG(0) = 2;
    c->r[6] = 0;
    *W(c->r[29] + 32) = c->r[31];
    c->r[8] = 1; c->r[31] = 0x08844DB0u; f_0880AEA8(c);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

/* (effect): +1 cleared; when the side block for its +78 (0x354 bytes each at 0x09524AF0) has its first
 * byte set, +1 = 1, placed 0x52 right of and 9 below its owner (+88), +84 the byte for the block's
 * second byte at 0x08ACCBE2 + 2 and 0x0880AEA8 (2, the 0x20 bytes for it at 0x08ACC480, 0, +78 + 4, 1)
 * (0x30 frame). */
SFA_FUNC(08844DBC, effect_by_side_block_aea8) {
    c->r[29] -= 0x30;
    c->r[6] = (uint32_t)S8(ARG(0) + 78);
    c->r[5] = 0x354;
    { int64_t m = (int64_t)(int32_t)c->r[6] * (int32_t)c->r[5]; c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32); }
    c->r[5] = 0x09524AF0u;
    c->r[7] = *W(ARG(0) + 88);
    c->r[8] = c->lo;
    *B(ARG(0) + 1) = 0;
    c->r[5] = c->r[8] + c->r[5];
    c->r[8] = (uint32_t)S8(c->r[5]);
    *W(c->r[29] + 32) = c->r[31];
    int none = c->r[8] == 0;
    c->r[8] = 1;
    if (!none) {
        *B(ARG(0) + 1) = 1;
        c->r[8] = (uint32_t)S16(c->r[7] + 18) + 0x52;
        *H(ARG(0) + 18) = (uint16_t)c->r[8];
        c->r[7] = (uint32_t)S16(c->r[7] + 22) + 9;
        c->r[8] = 0x08AD0000u;
        *H(ARG(0) + 22) = (uint16_t)c->r[7];
        c->r[7] = (uint32_t)S8(c->r[5] + 1);
        c->r[8] = 0x08ACCBE2u;
        c->r[7] = *B(c->r[7] + c->r[8]) + 2u;
        c->r[8] = 0x08AD0000u;
        *H(ARG(0) + 84) = (uint16_t)c->r[7];
        ARG(0) = (uint32_t)S8(c->r[5] + 1);
        c->r[5] = 0x08ACC480u;
        ARG(0) <<= 5;
        c->r[5] = ARG(0) + c->r[5];
        c->r[7] = c->r[6] + 4;
        ARG(0) = 2;
        c->r[6] = 0;
        c->r[8] = 1; c->r[31] = 0x08844E54u; f_0880AEA8(c);
    }
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

/* (effect): +4 one up, +1 = 1, +14, +9 and +11 cleared, +24 = 6, +12 = 1, +13 = 3, +86 = 0x21, +148 = 3,
 * +84 the byte at 0x08ACCB64 for the second byte of its owner's (+88) side block (+78, 0x354 bytes each
 * at 0x09524AF0) + 0x28, and placed 0xD8 right of and 0x28 below the owner (leaf). */
SFA_FUNC(08845734, effect_by_owner_side_cb64) {
    c->r[5] = *W(ARG(0) + 88);
    c->r[6] = 0x354;
    c->r[7] = (uint32_t)S8(c->r[5] + 78);
    c->r[8] = *B(ARG(0) + 4);
    { int64_t m = (int64_t)(int32_t)c->r[7] * (int32_t)c->r[6]; c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32); }
    c->r[6] = c->r[8] + 1;
    *B(ARG(0) + 4) = (uint8_t)c->r[6];
    *B(ARG(0) + 1) = 1;
    *B(ARG(0) + 14) = 0;
    *B(ARG(0) + 9) = 0;
    *H(ARG(0) + 24) = 6;
    *B(ARG(0) + 11) = 0;
    *B(ARG(0) + 12) = 1;
    *B(ARG(0) + 13) = 3;
    *H(ARG(0) + 86) = 0x21;
    c->r[7] = 3;
    *W(ARG(0) + 148) = 3;
    c->r[6] = 0x09524AF0u;
    c->r[7] = c->lo;
    c->r[6] = c->r[7] + c->r[6];
    c->r[6] = (uint32_t)S8(c->r[6] + 1);
    c->r[7] = 0x08ACCB64u;
    c->r[6] = *B(c->r[6] + c->r[7]) + 0x28u;
    *H(ARG(0) + 84) = (uint16_t)c->r[6];
    c->r[6] = (uint32_t)S16(c->r[5] + 18) + 0xD8;
    *H(ARG(0) + 18) = (uint16_t)c->r[6];
    c->r[5] = (uint32_t)S16(c->r[5] + 22) + 0x28;
    *H(ARG(0) + 22) = (uint16_t)c->r[5];
}

/* (effect): with +94 clear y (+10) the half for its owner's (+124) +9 at 0x08A13124; +93 = 1 when the
 * owner's +1 and +2 are (3, 1), (3, 3), or (4, 1) with its +12 at -1, else cleared (leaf). */
SFA_FUNC(088461C0, effect_93_by_owner_state) {
    c->r[7] = *W(ARG(0) + 124);
    c->r[6] = (uint32_t)S16(ARG(0) + 94);
    c->r[5] = 3;
    if (c->r[6] == 0) {
        c->r[6] = (uint32_t)S8(c->r[7] + 9);
        c->r[8] = 0x08A13124u;
        c->r[6] = (uint32_t)S16(c->r[6] + c->r[6] + c->r[8]);
        *H(ARG(0) + 10) = (uint16_t)c->r[6];
    }
    *B(ARG(0) + 93) = 0;
    c->r[6] = (uint32_t)S8(c->r[7] + 1);
    if (c->r[6] == c->r[5]) {
        c->r[8] = (uint32_t)S8(c->r[7] + 2);
        c->r[9] = 1;
        if (c->r[8] == c->r[9]) {
            c->r[6] = 1;
            *B(ARG(0) + 93) = 1;
            c->r[6] = (uint32_t)S8(c->r[7] + 1);
        }
    }
    if (c->r[6] != c->r[5]) {
        c->r[5] = 4;
    } else {
        c->r[8] = (uint32_t)S8(c->r[7] + 2);
        int other = c->r[8] != c->r[5];
        c->r[5] = 4;
        if (!other) {
            c->r[5] = 1;
            *B(ARG(0) + 93) = 1;
            c->r[6] = (uint32_t)S8(c->r[7] + 1);
            c->r[5] = 4;
        }
    }
    if (c->r[6] != c->r[5]) return;
    c->r[5] = (uint32_t)S8(c->r[7] + 2);
    c->r[6] = 1;
    if (c->r[5] != c->r[6]) return;
    c->r[5] = (uint32_t)S8(c->r[7] + 12);
    c->r[6] = 0xFFFFFFFFu;
    int other = c->r[5] != c->r[6];
    c->r[5] = 1;
    if (other) return;
    *B(ARG(0) + 93) = 1;
}

void f_088888B4(Cpu *c);

/* The same as 0x08844D18 with +86 = 0x1D, +24 = 5 and +84 from 0x08ACCBB8 + 0x77 (0x30 frame). */
SFA_FUNC(088467B8, effect_palette_by_32_aea8_b) {
    c->r[29] -= 0x30;
    c->r[5] = *B(ARG(0) + 4) + 1u;
    c->r[6] = 1;
    *B(ARG(0) + 4) = (uint8_t)c->r[5];
    c->r[5] = 3;
    *B(ARG(0) + 1) = 1;
    c->r[6] = 0x1D;
    *W(ARG(0) + 148) = 3;
    *H(ARG(0) + 86) = 0x1D;
    c->r[5] = 5;
    *W(ARG(0) + 164) = 0;
    *H(ARG(0) + 24) = 5;
    *B(ARG(0) + 9) = 0;
    c->r[5] = 2;
    c->r[7] = (uint32_t)S8(ARG(0) + 78);
    *B(ARG(0) + 14) = 2;
    c->r[5] = 1;
    *B(ARG(0) + 11) = 0;
    *B(ARG(0) + 12) = 1;
    c->r[5] = (uint32_t)S16(ARG(0) + 32);
    c->r[7] += 4;
    c->r[6] = 0x08ACCBB8u;
    *B(ARG(0) + 13) = (uint8_t)c->r[7];
    c->r[6] = c->r[5] + c->r[6];
    c->r[6] = *B(c->r[6]) + 0x77u;
    *H(ARG(0) + 84) = (uint16_t)c->r[6];
    c->r[5] = (c->r[5] << 5) + 0x08ACC480u;
    ARG(0) = 2;
    c->r[6] = 0;
    *W(c->r[29] + 32) = c->r[31];
    c->r[8] = 1; c->r[31] = 0x08846850u; f_0880AEA8(c);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

/* The same as 0x08844DBC with x 0x53 from the owner and +84 from 0x08ACCBB8 + 0x77 (0x30 frame). */
SFA_FUNC(0884685C, effect_by_side_block_aea8_b) {
    c->r[29] -= 0x30;
    c->r[6] = (uint32_t)S8(ARG(0) + 78);
    c->r[5] = 0x354;
    { int64_t m = (int64_t)(int32_t)c->r[6] * (int32_t)c->r[5]; c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32); }
    c->r[5] = 0x09524AF0u;
    c->r[7] = *W(ARG(0) + 88);
    c->r[8] = c->lo;
    *B(ARG(0) + 1) = 0;
    c->r[5] = c->r[8] + c->r[5];
    c->r[8] = (uint32_t)S8(c->r[5]);
    *W(c->r[29] + 32) = c->r[31];
    int none = c->r[8] == 0;
    c->r[8] = 1;
    if (!none) {
        *B(ARG(0) + 1) = 1;
        c->r[8] = (uint32_t)S16(c->r[7] + 18) + 0x53;
        *H(ARG(0) + 18) = (uint16_t)c->r[8];
        c->r[7] = (uint32_t)S16(c->r[7] + 22) + 9;
        c->r[8] = 0x08AD0000u;
        *H(ARG(0) + 22) = (uint16_t)c->r[7];
        c->r[7] = (uint32_t)S8(c->r[5] + 1);
        c->r[8] = 0x08ACCBB8u;
        c->r[7] = *B(c->r[7] + c->r[8]) + 0x77u;
        c->r[8] = 0x08AD0000u;
        *H(ARG(0) + 84) = (uint16_t)c->r[7];
        ARG(0) = (uint32_t)S8(c->r[5] + 1);
        c->r[5] = 0x08ACC480u;
        ARG(0) <<= 5;
        c->r[5] = ARG(0) + c->r[5];
        c->r[7] = c->r[6] + 4;
        ARG(0) = 2;
        c->r[6] = 0;
        c->r[8] = 1; c->r[31] = 0x088468F4u; f_0880AEA8(c);
    }
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

/* (fighter, move data): +482 = 2, +483 cleared, step 1, 0, 3, 7 (+4..+7), +688 = 1, the data's three
 * halves kept at +490..+495 (their bytes also as +192, +193, +496, +497), then the handler for +496 / 2
 * at 0x08A2257C called with (fighter, the data + 6) (0x20 frame). */
SFA_FUNC(088786DC, start_move_by_data_257c) {
    c->r[29] -= 0x20;
    c->r[6] = 2;
    *B(ARG(0) + 482) = 2;
    c->r[6] = 1;
    *B(ARG(0) + 483) = 0;
    *B(ARG(0) + 4) = 1;
    c->r[6] = 3;
    *B(ARG(0) + 5) = 0;
    c->r[7] = 7;
    *B(ARG(0) + 6) = 3;
    c->r[6] = 1;
    *B(ARG(0) + 7) = 7;
    *B(ARG(0) + 688) = 1;
    c->r[6] = (uint32_t)S16(c->r[5]);
    c->r[5] += 2;
    *H(ARG(0) + 490) = (uint16_t)c->r[6];
    c->r[6] = (uint32_t)S16(c->r[5]);
    c->r[5] += 2;
    *H(ARG(0) + 492) = (uint16_t)c->r[6];
    c->r[6] = (uint32_t)S16(c->r[5]);
    c->r[7] = (uint32_t)S8(ARG(0) + 491);
    *H(ARG(0) + 494) = (uint16_t)c->r[6];
    c->r[6] = (uint32_t)S8(ARG(0) + 490);
    c->r[8] = (uint32_t)S8(ARG(0) + 492);
    *B(ARG(0) + 193) = (uint8_t)c->r[7];
    c->r[7] = (uint32_t)S8(ARG(0) + 493);
    *B(ARG(0) + 192) = (uint8_t)c->r[6];
    *B(ARG(0) + 497) = (uint8_t)c->r[7];
    c->r[6] = (uint32_t)((int32_t)c->r[8] >> 1) << 2;
    c->r[7] = 0x08A2257Cu;
    *B(ARG(0) + 496) = (uint8_t)c->r[8];
    c->r[6] = *W(c->r[6] + c->r[7]);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] += 2; c->r[31] = 0x08878774u; rt_call_indirect(c, c->r[6]);
    frame_out(c);
}

/* (obj, dx, dy): a new object 0x08822EAC (4, 0x10) owned by it (+88) with +119 = 0xFF, its +121, +135 =
 * -1, +139 and +82 cleared, its facing (+11), placed (dx, dy) from it and +86 = 5 (s0..s2 kept, 0x20
 * frame). */
SFA_FUNC(0887DEE4, spawn_4_10_at_offset) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[18];
    c->r[16] = ARG(0);
    c->r[18] = (uint32_t)((int32_t)(c->r[5] << 16) >> 16);
    c->r[17] = (uint32_t)((int32_t)(c->r[6] << 16) >> 16);
    ARG(0) = 4;
    *W(c->r[29] + 28) = c->r[31];
    c->r[5] = 0x10; c->r[31] = 0x0887DF18u; f_08822EAC(c);
    ARG(0) = 0xFF;
    if (c->r[2] != 0) {
        *W(c->r[2] + 88) = c->r[16];
        *B(c->r[2] + 119) = 0xFF;
        ARG(0) = (uint32_t)S8(c->r[16] + 121);
        c->r[5] = 0xFFFFFFFFu;
        *B(c->r[2] + 121) = (uint8_t)ARG(0);
        *B(c->r[2] + 135) = 0xFF;
        *B(c->r[2] + 139) = 0;
        ARG(0) = 0;
        *H(c->r[2] + 82) = 0;
        ARG(0) = *B(c->r[16] + 11);
        *B(c->r[2] + 11) = (uint8_t)ARG(0);
        ARG(0) = (uint32_t)S16(c->r[16] + 18) + c->r[18];
        c->r[5] = 5;
        *H(c->r[2] + 18) = (uint16_t)ARG(0);
        ARG(0) = (uint32_t)S16(c->r[16] + 22) + c->r[17];
        *H(c->r[2] + 22) = (uint16_t)ARG(0);
        *H(c->r[2] + 86) = 5;
    }
    for (int k = 0; k < 3; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (obj): +84 the half at 0x08A11FC0 for the bit of 0x5FFF9FFF that is set bit number +45 * 3 + +46 of
 * the block at 0x09525DA0 (counting set bits, stopping at 32 checked), then 0x08821424 when that bit is
 * set in the block's +16 word (0x20 frame). */
SFA_FUNC(08884D98, by_nth_mask_bit_1fc0_1424) {
    c->r[29] -= 0x20;
    c->r[2] = 0x09525DA0u;
    c->r[5] = (uint32_t)S8(c->r[2] + 45);
    c->r[11] = (uint32_t)S8(c->r[2] + 46);
    c->r[6] = c->r[5] + c->r[5];
    c->r[5] += c->r[6];
    c->r[11] = c->r[5] + c->r[11];
    c->r[7] = 1;
    c->r[5] = 0x5FFF9FFFu;
    c->r[10] = 0;
    c->r[9] = 0;
    c->r[8] = 0;
    c->r[6] = 1;
    *W(c->r[29] + 16) = c->r[31];
    for (;;) {
        c->r[3] = c->r[6] & c->r[5];
        if (c->r[3] != 0) {
            int hit = c->r[11] == c->r[9];
            c->r[9] += 1;
            if (hit) break;
        }
        c->r[10] += 1;
        c->r[8] += 1;
        c->r[3] = (int32_t)c->r[8] < 32;
        c->r[6] = c->r[7] << (c->r[10] & 31);
        if (c->r[3] == 0) break;
    }
    c->r[7] = 0x08A11FC0u;
    c->r[5] = *H(c->r[10] + c->r[10] + c->r[7]);
    *H(ARG(0) + 84) = (uint16_t)c->r[5];
    c->r[5] = *W(c->r[2] + 16) & c->r[6];
    if (c->r[5] != 0) { c->r[31] = 0x08884E30u; f_08821424(c); }
    frame_out(c);
}

/* (effect): kind 7 (+55), +56 = 5, +2 cleared, +136 = 0xC0, at x 0x70 (+6) and y (+10) the half for its
 * +100 at 0x08A26184, +24 and +12 cleared, +14 = 0xA0, +26 = 0x10, the bytes +36..+39, +42..+45 and
 * +48..+51 = 0x40, then 0x088888B4 (0x20 frame). */
SFA_FUNC(08888654, effect_7_by_100_6184) {
    c->r[29] -= 0x20;
    *B(ARG(0) + 55) = 7;
    c->r[5] = 7;
    c->r[6] = 5;
    *B(ARG(0) + 56) = 5;
    *B(ARG(0) + 2) = 0;
    c->r[6] = (uint32_t)S16(ARG(0) + 100);
    *B(ARG(0) + 136) = 0xC0;
    c->r[5] = c->r[6] + c->r[6];
    c->r[6] = 0x08A26184u;
    c->r[7] = 0x70;
    *H(ARG(0) + 6) = 0x70;
    c->r[5] = (uint32_t)S16(c->r[5] + c->r[6]);
    *H(ARG(0) + 24) = 0;
    *H(ARG(0) + 10) = (uint16_t)c->r[5];
    *H(ARG(0) + 12) = 0;
    c->r[6] = 0x10;
    *H(ARG(0) + 14) = 0xA0;
    c->r[5] = 0x40;
    *H(ARG(0) + 26) = 0x10;
    for (int k = 3; k >= 0; k--) *B(ARG(0) + 36 + k) = 0x40;
    for (int k = 3; k >= 0; k--) *B(ARG(0) + 42 + k) = 0x40;
    for (int k = 3; k >= 0; k--) *B(ARG(0) + 48 + k) = 0x40;
    *W(c->r[29] + 16) = c->r[31];
    c->r[31] = 0x088886ECu; f_088888B4(c);
    frame_out(c);
}
