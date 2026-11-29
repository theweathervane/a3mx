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


void f_08821368(Cpu *c); void f_08863A50(Cpu *c); void f_0886CA2C(Cpu *c); void f_08861674(Cpu *c);
void f_089291C0(Cpu *c); void f_08821044(Cpu *c);

/* (fighter): +6 one up, +82 = 60; unless its +692 is set, it becomes one more than the byte at
 * 0x08A6A2D0 for the low nibble of 0x08821368's answer; then 0x0886163C (fighter, the half-word for
 * +692 at 0x08A6A2E0) (0x20 frame). */
SFA_FUNC(089249AC, pick_692_by_a2d0_163c) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 6) + 1u;
    *B(ARG(0) + 6) = (uint8_t)c->r[5];
    c->r[6] = 0x3C;
    c->r[5] = (uint32_t)S8(ARG(0) + 692);
    *H(ARG(0) + 82) = 0x3C;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        c->r[31] = 0x089249E0u; f_08821368(c);
        c->r[5] = 0x08A6A2D0u;
        ARG(0) = c->r[2] & 0xF;
        ARG(0) += c->r[5];
        ARG(0) = *B(ARG(0)) + 1u;
        *B(c->r[16] + 692) = (uint8_t)ARG(0);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 692);
    c->r[5] = 0x08A6A2E0u;
    ARG(0) = ARG(0) + ARG(0) + c->r[5];
    c->r[5] = *H(ARG(0));
    ARG(0) = c->r[16]; c->r[31] = 0x08924A1Cu; f_0886163C(c);
    frame_s0_out(c);
}

/* (fighter): step 3, +235 = 1, +192 = 2, 0x08863A50, 0x0886CA2C (fighter, +194) and 0x08861674
 * (fighter, +194 + 0x18 when its +78 is set or 0x12, 3 more when its +193 is set) (0x20 frame). Two
 * copies. */
static void step_3_192_3a50_ca2c_1674_at(Cpu *c, const uint32_t *b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 3;
    c->r[5] = 1;
    *B(c->r[16] + 7) = 3;
    ARG(0) = 2;
    *B(c->r[16] + 235) = 1;
    *B(c->r[16] + 192) = 2;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = b[0]; f_08863A50(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; c->r[31] = b[1]; f_0886CA2C(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 78);
    ARG(0) = 0x18;
    if (c->r[5] == 0) ARG(0) = 0x12;
    c->r[6] = (uint32_t)S8(c->r[16] + 193);
    c->r[5] = ARG(0);
    if (c->r[6] != 0) c->r[5] = (ARG(0) + 3) & 0xFFFF;
    c->r[6] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16];
    c->r[5] = (c->r[5] + c->r[6]) & 0xFFFF; c->r[31] = b[2]; f_08861674(c);
    frame_s0_out(c);
}

/* (fighter): once +96 is below zero, +7 one up and +104, +96 cleared; else 0x089291C0, x (+16) by +96
 * its way (+11) and +96 by +104; then 0x08861848 (0x20 frame). */
SFA_FUNC(08926A7C, slow_slide_91c0_until_back) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 96);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) {
        ARG(0) = *B(c->r[16] + 7);
        *W(c->r[16] + 104) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *W(c->r[16] + 96) = 0;
    } else {
        ARG(0) = c->r[16]; c->r[31] = 0x08926AB4u; f_089291C0(c);
        c->r[6] = *B(c->r[16] + 11);
        c->r[5] = *W(c->r[16] + 96);
        ARG(0) = *W(c->r[16] + 16);
        ARG(0) = c->r[6] != 0 ? ARG(0) + c->r[5] : ARG(0) - c->r[5];
        *W(c->r[16] + 16) = ARG(0);
        ARG(0) = *W(c->r[16] + 104);
        ARG(0) = c->r[5] + ARG(0);
        *W(c->r[16] + 96) = ARG(0);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08926AECu; f_08861848(c);
    frame_s0_out(c);
}

/* (fighter): x (+16) by +96 and 0x089291C0; once y (+22) is not past its floor (+132), it lands there
 * (+20, +73, +262 cleared), +7 one up, 0x0887C614 and 0x088616EC (fighter, 0x12); else 0x08861848
 * (0x20 frame). */
SFA_FUNC(08926AFC, slide_91c0_land_16ec_12) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *W(c->r[16] + 16);
    c->r[6] = *W(c->r[16] + 96);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] += c->r[6];
    *W(c->r[16] + 16) = c->r[5]; c->r[31] = 0x08926B20u; f_089291C0(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (c->r[5] != 0) { ARG(0) = c->r[16]; c->r[31] = 0x08926B74u; f_08861848(c); frame_s0_out(c); return; }
    c->r[5] = *B(c->r[16] + 7);
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    ARG(0) = c->r[5] + 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 73) = 0;
    *H(c->r[16] + 20) = 0;
    *B(c->r[16] + 262) = 0;
    ARG(0) = c->r[16]; c->r[31] = 0x08926B58u; f_0887C614(c);
    ARG(0) = c->r[16]; c->r[5] = 0x12; c->r[31] = 0x08926B64u; f_088616EC(c);
    frame_s0_out(c);
}

/* (obj): 0x08821044; once y (+22) is above its owner's (+88) floor (+132), +5 one up, y set there (+20
 * cleared) and it leaps toward the owner's +92 (+96 the gap in x +16 >> sh, +100 up, +108 grav); then
 * 0x088219B0 (0x20 frame). Two copies. */
static void leap_toward_owner_92_at(Cpu *c, int sh, uint32_t up, uint32_t grav, uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = b1; f_08821044(c);
    c->r[5] = *W(c->r[16] + 88);
    c->r[6] = (uint32_t)S16(c->r[16] + 22);
    c->r[7] = (uint32_t)S16(c->r[5] + 132);
    c->r[6] = (int32_t)c->r[6] < (int32_t)c->r[7];
    ARG(0) = *W(c->r[5] + 92);
    if (c->r[6] != 0) {
        c->r[6] = *B(c->r[16] + 5) + 1u;
        *B(c->r[16] + 5) = (uint8_t)c->r[6];
        c->r[6] = (uint32_t)S16(c->r[5] + 132);
        *H(c->r[16] + 20) = 0;
        *H(c->r[16] + 22) = (uint16_t)c->r[6];
        ARG(0) = *W(ARG(0) + 16);
        c->r[5] = *W(c->r[5] + 16);
        c->r[6] = up;
        ARG(0) -= c->r[5];
        ARG(0) = (uint32_t)((int32_t)ARG(0) >> sh);
        *W(c->r[16] + 96) = ARG(0);
        ARG(0) = grav;
        *W(c->r[16] + 100) = up;
        *W(c->r[16] + 108) = grav;
    }
    ARG(0) = c->r[16]; c->r[31] = b2; f_088219B0(c);
    frame_s0_out(c);
}
SFA_FUNC(0893AD88, leap_toward_owner_92) { leap_toward_owner_92_at(c, 6, 0x40000, 0xFFFF8000u, 0x0893AD9Cu, 0x0893ADF8u); }
SFA_FUNC(0893AE08, leap_toward_owner_92_b) { leap_toward_owner_92_at(c, 7, 0x20000, 0xFFFFC000u, 0x0893AE1Cu, 0x0893AE78u); }

void f_0887FD2C(Cpu *c); void f_089439DC(Cpu *c); void f_0886C6EC(Cpu *c); void f_0886D2EC(Cpu *c);

/* (fighter): its count at +83 one down; when its +77 is set, +7 one up, +237 = 1 when +81 is set (else
 * -1) and 0x0887FD2C (fighter, p, q); then 0x08861848 (0x20 frame). Two copies. */
static void count_83_if_77_fd2c_at(Cpu *c, uint32_t p, uint32_t q, uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    c->r[5] = ARG(0) + 0x53;
    c->r[6] = (uint32_t)S8(c->r[5]);
    *W(c->r[29] + 16) = c->r[16];
    c->r[6] -= 1;
    c->r[16] = ARG(0);
    *B(c->r[5]) = (uint8_t)c->r[6];
    ARG(0) = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S8(c->r[16] + 81);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[5] != 0 ? 1 : 0xFFFFFFFFu;
        *B(c->r[16] + 237) = (uint8_t)ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = p;
        c->r[6] = q; c->r[31] = b1; f_0887FD2C(c);
    }
    ARG(0) = c->r[16]; c->r[31] = b2; f_08861848(c);
    frame_s0_out(c);
}
SFA_FUNC(0893ECF8, count_83_if_77_fd2c_60) { count_83_if_77_fd2c_at(c, 0xFFFFFFF2u, 0x60, 0x0893ED60u, 0x0893ED68u); }
SFA_FUNC(0893F970, count_83_if_77_fd2c_4a) { count_83_if_77_fd2c_at(c, 8, 0x4A, 0x0893F9D8u, 0x0893F9E0u); }

/* (fighter): steps 1, 0, 7, 0, +194 = 2, +127 and +696 cleared, +262 = 1, +573 = 0x1A, +777 = 1,
 * 0x089439DC (fighter, 3), its owner's (+92) +127 = 0x16 and 0x088616EC (fighter, 0x2E) (0x20 frame). */
SFA_FUNC(089438C8, steps_1_0_7_0_39dc_owner_16) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 1;
    *B(c->r[16] + 4) = 1;
    ARG(0) = 7;
    *B(c->r[16] + 5) = 0;
    *B(c->r[16] + 6) = 7;
    ARG(0) = 2;
    *B(c->r[16] + 7) = 0;
    *B(c->r[16] + 194) = 2;
    *B(c->r[16] + 127) = 0;
    ARG(0) = 1;
    *B(c->r[16] + 696) = 0;
    c->r[5] = 0x1A;
    *B(c->r[16] + 262) = 1;
    *B(c->r[16] + 573) = 0x1A;
    *B(c->r[16] + 777) = 1;
    ARG(0) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 3; c->r[31] = 0x08943920u; f_089439DC(c);
    ARG(0) = *W(c->r[16] + 92);
    c->r[5] = 0x16;
    *B(ARG(0) + 127) = 0x16;
    ARG(0) = c->r[16]; c->r[5] = 0x2E; c->r[31] = 0x08943938u; f_088616EC(c);
    frame_s0_out(c);
}

/* (fighter): v0 = 1 when its +386 is clear, its +366 is at least 48 and 0x0886C6EC says so; then steps
 * 1, 0, 8, 0, +236 = 3, facing (+11) from +697 and 0x0886D2EC (s0, s1 kept, 0x20 frame). */
SFA_FUNC(089535D8, by_386_366_if_c6ec_steps_d2ec) {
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
            ARG(0) = c->r[16]; c->r[31] = 0x08953610u; f_0886C6EC(c);
            int yes = c->r[2] != 0;
            ARG(0) = 1;
            if (yes) {
                *B(c->r[16] + 4) = 1;
                ARG(0) = 8;
                *B(c->r[16] + 5) = 0;
                *B(c->r[16] + 6) = 8;
                *B(c->r[16] + 7) = 0;
                ARG(0) = 3;
                c->r[5] = (uint32_t)S8(c->r[16] + 697);
                *B(c->r[16] + 236) = 3;
                c->r[17] = 1;
                *B(c->r[16] + 11) = (uint8_t)c->r[5];
                ARG(0) = c->r[16]; c->r[31] = 0x08953648u; f_0886D2EC(c);
            }
        }
    }
    c->r[2] = c->r[17];
    tail_s0_s1(c);
}

/* (fighter): while its +82 is clear and it is falling (+100 below zero), +82 = 1, +127 = 10, +100 = 0,
 * +108 = -0x6000 and, when its owner's (+92) steps are 1, 1, the owner's +100 0x30000 more, then
 * 0x08861848; while +82 is set, 0x08861848 alone; while rising, nothing (0x20 frame). */
SFA_FUNC(08954694, first_fall_owner_boost) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S16(ARG(0) + 82);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] == 0) {
        c->r[6] = *W(ARG(0) + 100);
        int rising = (int32_t)c->r[6] >= 0;
        c->r[5] += 1;
        if (rising) { frame_out(c); return; }
        c->r[6] = 0xA;
        *H(ARG(0) + 82) = (uint16_t)c->r[5];
        *B(ARG(0) + 127) = 0xA;
        *W(ARG(0) + 100) = 0;
        c->r[5] = 0xFFFFA000u;
        c->r[6] = *W(ARG(0) + 92);
        *W(ARG(0) + 108) = 0xFFFFA000u;
        c->r[5] = c->r[6];
        c->r[6] = *B(c->r[5] + 4);
        c->r[7] = *B(c->r[5] + 5);
        c->r[6] <<= 8;
        c->r[6] |= c->r[7];
        c->r[7] = 0x101;
        if (c->r[6] == 0x101) {
            c->r[6] = *W(c->r[5] + 100);
            c->r[7] = 0x30000;
            c->r[6] += 0x30000;
            *W(c->r[5] + 100) = c->r[6];
        }
    }
    c->r[31] = 0x08954708u; f_08861848(c);
    frame_out(c);
}

/* (fighter): its count at +822 one down (once below zero, +7 one up and it restarts at 0x28); x (+16)
 * 0x4000 on its way (+11), y (+20) 0x10000 more, then 0x08861848 (0x20 frame). (A copy of
 * 0x0890B0F8.) */
SFA_FUNC(08954D34, count_822_drift_b) {
    c->r[29] -= 0x20;
    c->r[5] = ARG(0) + 0x334;
    c->r[6] = (uint32_t)S8(c->r[5] + 2) - 1;
    c->r[7] = c->r[6] << 24;
    *B(c->r[5] + 2) = (uint8_t)c->r[6];
    c->r[6] = (uint32_t)((int32_t)c->r[7] >> 24);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)c->r[6] < 0) {
        c->r[6] = *B(ARG(0) + 7) + 1u;
        c->r[7] = 0x28;
        *B(ARG(0) + 7) = (uint8_t)c->r[6];
        *B(c->r[5] + 2) = 0x28;
    }
    c->r[6] = *B(ARG(0) + 11);
    c->r[5] = *W(ARG(0) + 16);
    c->r[5] += c->r[6] != 0 ? 0x4000 : 0xFFFFC000u;
    *W(ARG(0) + 16) = c->r[5];
    c->r[5] = *W(ARG(0) + 20);
    c->r[6] = 0x10000;
    c->r[5] += 0x10000;
    *W(ARG(0) + 20) = c->r[5]; c->r[31] = 0x08954DA4u; f_08861848(c);
    frame_out(c);
}

void f_08837098(Cpu *c); void f_0886E3CC(Cpu *c); void f_0886B68C(Cpu *c); void f_0886B144(Cpu *c);
void f_0886A6D4(Cpu *c); void f_08862004(Cpu *c); void f_08864D40(Cpu *c); void f_08987440(Cpu *c);
void f_08864888(Cpu *c);

/* (fighter): at step 0, +7 = 1, +262 = 1, facing (+11) from +697, 0x0886CA2C (fighter, 1), 0x08837098
 * and 0x088616EC (fighter, 0x36); at step 1, 0x0886469C when bit 7 of its +75 is set, else 0x08861848
 * (0x20 frame). */
SFA_FUNC(089561DC, start_ca2c_7098_16ec_36_or_by_75) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[31];
    int later = c->r[5] != 0;
    ARG(0) = 1;
    if (later) {
        if (c->r[5] == 1) {
            ARG(0) = (uint32_t)S8(c->r[16] + 75);
            if ((int32_t)ARG(0) < 0) { ARG(0) = c->r[16]; c->r[31] = 0x08956260u; f_0886469C(c); }
            else { ARG(0) = c->r[16]; c->r[31] = 0x08956250u; f_08861848(c); }
        }
        frame_s0_out(c);
        return;
    }
    c->r[5] += 1;
    c->r[6] = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    *B(c->r[16] + 262) = 1;
    *B(c->r[16] + 11) = (uint8_t)c->r[6];
    ARG(0) = c->r[16]; c->r[5] = 1; c->r[31] = 0x08956218u; f_0886CA2C(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08956220u; f_08837098(c);
    ARG(0) = c->r[16]; c->r[5] = 0x36; c->r[31] = 0x0895622Cu; f_088616EC(c);
    frame_s0_out(c);
}

/* (fighter): when its +77 is set, +7 one up, the byte at 0x092E124B = 0x30, 0x0886E3CC (fighter, 9,
 * 0x18) and (its owner (+92), 9, 0x18) and 0x0886B68C (fighter, 0x5C); then 0x08861848 and 0x0886DDCC
 * (s0, s1 kept, 0x20 frame). */
SFA_FUNC(089607FC, if_77_two_e3cc_b68c_5c_ddcc) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(ARG(0) + 92);
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = *B(c->r[16] + 7) + 1u;
        c->r[5] = 0x30;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = 0x092E1228u;
        *B(ARG(0) + 35) = 0x30;
        ARG(0) = c->r[16]; c->r[5] = 9; c->r[6] = 0x18; c->r[31] = 0x08960848u; f_0886E3CC(c);
        ARG(0) = c->r[17]; c->r[5] = 9; c->r[6] = 0x18; c->r[31] = 0x08960858u; f_0886E3CC(c);
        ARG(0) = c->r[16]; c->r[5] = 0x5C; c->r[31] = 0x08960864u; f_0886B68C(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0896086Cu; f_08861848(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08960874u; f_0886DDCC(c);
    tail_s0_s1(c);
}

/* (fighter): 0x08861848; then when bit 7 of its +77 is set, +77 cleared, +7 one up, its speeds set (+96
 * 0x13000, +100 0x80000, +104 0, +108 -0xB000), 0x0886DDCC and 0x0886B144 (fighter, 0x56); else
 * 0x0886DDCC (0x20 frame). */
SFA_FUNC(08960A9C, f61848_by_77_neg_leap_b144_56) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08960AB0u; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if ((int32_t)ARG(0) >= 0) { ARG(0) = c->r[16]; c->r[31] = 0x08960B14u; f_0886DDCC(c); frame_s0_out(c); return; }
    ARG(0) = *B(c->r[16] + 7);
    *B(c->r[16] + 77) = 0;
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = 0x13000;
    *W(c->r[16] + 96) = 0x13000;
    ARG(0) = 0x80000;
    *W(c->r[16] + 100) = 0x80000;
    ARG(0) = 0xFFFF0000u;
    *W(c->r[16] + 104) = 0;
    ARG(0) = 0xFFFF5000u;
    *W(c->r[16] + 108) = 0xFFFF5000u;
    ARG(0) = c->r[16]; c->r[31] = 0x08960AF8u; f_0886DDCC(c);
    ARG(0) = c->r[16]; c->r[5] = 0x56; c->r[31] = 0x08960B04u; f_0886B144(c);
    frame_s0_out(c);
}

/* (fighter): 0x08861848 unless bit 7 of its +75 is set; then when 0x0886A6D4 (fighter, 0x26) says so,
 * step 3, +240 = 0x78, +82 cleared and 0x088616EC (fighter, 0x16), else +7 one up and 0x088616EC
 * (fighter, 1) (0x20 frame). */
SFA_FUNC(0897816C, by_75_a6d4_16ec_16_or_1) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[5] & 0x80;
    *W(c->r[29] + 20) = c->r[31];
    int set = ARG(0) != 0;
    ARG(0) = c->r[16];
    if (!set) { c->r[31] = 0x08978194u; f_08861848(c); frame_s0_out(c); return; }
    c->r[5] = 0x26; c->r[31] = 0x089781A4u; f_0886A6D4(c);
    int yes = c->r[2] != 0;
    ARG(0) = 3;
    if (yes) {
        c->r[5] = 0x78;
        *B(c->r[16] + 7) = 3;
        *H(c->r[16] + 240) = 0x78;
        *H(c->r[16] + 82) = 0;
        ARG(0) = c->r[16]; c->r[5] = 0x16; c->r[31] = 0x089781E8u; f_088616EC(c);
    } else {
        c->r[5] = *B(c->r[16] + 7) + 1u;
        ARG(0) = c->r[16];
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 1; c->r[31] = 0x089781C4u; f_088616EC(c);
    }
    frame_s0_out(c);
}

/* (fighter): 0x08862004; when it says so, +7 one up, 0x08864D40, +126, +125, +778, +73, +560..+562 and
 * +656 cleared, y (+22) its floor (+132), the byte at 0x092E124B cleared and 0x0887C614; else
 * 0x08861848 (0x20 frame). */
SFA_FUNC(0897CC8C, f2004_up_4d40_land_reset) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0897CCA0u; f_08862004(c);
    if (c->r[2] == 0) { ARG(0) = c->r[16]; c->r[31] = 0x0897CCB0u; f_08861848(c); frame_s0_out(c); return; }
    c->r[5] = *B(c->r[16] + 7);
    ARG(0) = c->r[16];
    c->r[5] += 1;
    *B(c->r[16] + 7) = (uint8_t)c->r[5]; c->r[31] = 0x0897CCC8u; f_08864D40(c);
    *B(c->r[16] + 126) = 0;
    *B(c->r[16] + 125) = 0;
    *H(c->r[16] + 778) = 0;
    *B(c->r[16] + 73) = 0;
    *B(c->r[16] + 561) = 0;
    *B(c->r[16] + 560) = 0;
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    *B(c->r[16] + 562) = 0;
    *B(c->r[16] + 656) = 0;
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    ARG(0) = 0x092E1228u;
    *B(ARG(0) + 35) = 0;
    ARG(0) = c->r[16]; c->r[31] = 0x0897CD04u; f_0887C614(c);
    frame_s0_out(c);
}

/* (fighter): 0x08987440; once it is falling (+100 below zero) and y (+22) is not past its floor
 * (+132), it lands there (+20, +262, +73 cleared), +7 one up, 0x088616EC (fighter, 0x1E) and
 * 0x08864888; else 0x08861848 (0x20 frame). */
SFA_FUNC(08985450, f7440_falling_land_16ec_1e_4888) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08985464u; f_08987440(c);
    ARG(0) = *W(c->r[16] + 100);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
        if (c->r[5] == 0) {
            c->r[5] = *B(c->r[16] + 7);
            *H(c->r[16] + 22) = (uint16_t)ARG(0);
            ARG(0) = c->r[5] + 1;
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            ARG(0) = 0;
            *B(c->r[16] + 262) = 0;
            *B(c->r[16] + 73) = 0;
            *H(c->r[16] + 20) = 0;
            ARG(0) = c->r[16]; c->r[5] = 0x1E; c->r[31] = 0x089854C0u; f_088616EC(c);
            ARG(0) = c->r[16]; c->r[31] = 0x089854C8u; f_08864888(c);
            frame_s0_out(c);
            return;
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0898548Cu; f_08861848(c);
    frame_s0_out(c);
}

void f_08861BE8(Cpu *c); void f_08861A38(Cpu *c); void f_08999370(Cpu *c);

SFA_FUNC(08925B18, step_3_192_3a50_ca2c_1674_b) {
    static const uint32_t b[3] = { 0x08925B48u, 0x08925B54u, 0x08925B8Cu };
    step_3_192_3a50_ca2c_1674_at(c, b);
}
SFA_FUNC(0898E748, step_3_192_3a50_ca2c_1674_c) {
    static const uint32_t b[3] = { 0x0898E778u, 0x0898E784u, 0x0898E7BCu };
    step_3_192_3a50_ca2c_1674_at(c, b);
}

/* (fighter): +7 one up, it stands on its floor (y +22 the floor, +20 cleared), faces its owner (+92)
 * (+11 cleared when the owner is to its left), its speeds set (+96 -0x30000, +100 0x80000, +104 0, +108
 * -0x20000), in the air (+73 = 1) and 0x088616EC (fighter, 0x18) (0x20 frame). */
SFA_FUNC(08985D1C, face_owner_leap_16ec_18) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 7);
    c->r[6] = (uint32_t)S16(ARG(0) + 132);
    c->r[5] += 1;
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    *H(ARG(0) + 22) = (uint16_t)c->r[6];
    c->r[5] = *W(ARG(0) + 92);
    *H(ARG(0) + 20) = 0;
    c->r[5] = (uint32_t)S16(c->r[5] + 18);
    c->r[6] = (uint32_t)S16(ARG(0) + 18);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
    int left = c->r[5] != 0;
    c->r[5] = 1;
    *B(ARG(0) + 11) = left ? 0 : 1;
    c->r[5] = 0xFFFD0000u;
    *W(ARG(0) + 96) = 0xFFFD0000u;
    c->r[5] = 0x80000;
    *W(ARG(0) + 100) = 0x80000;
    *W(ARG(0) + 104) = 0;
    c->r[5] = 0xFFFE0000u;
    c->r[6] = 1;
    *W(ARG(0) + 108) = 0xFFFE0000u;
    *B(ARG(0) + 73) = 1;
    c->r[5] = 0x18; c->r[31] = 0x08985D8Cu; f_088616EC(c);
    frame_out(c);
}

/* (fighter): 0x08861848 unless bit 7 of its +75 is set; then when 0x0886A6D4 (fighter, 0x65 + +194) says
 * so, step 3, +82 = 2 and 0x088616EC (fighter, 0x27), else +7 one up and 0x088616EC (fighter, 1) (0x20
 * frame). */
SFA_FUNC(0898C3F8, by_75_a6d4_by_194_16ec_27_or_1) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[5] & 0x80;
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = 0x0898C420u; f_08861848(c); frame_s0_out(c); return; }
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16];
    c->r[5] += 0x65; c->r[31] = 0x0898C434u; f_0886A6D4(c);
    int yes = c->r[2] != 0;
    ARG(0) = 3;
    if (yes) {
        c->r[5] = 2;
        *B(c->r[16] + 7) = 3;
        *H(c->r[16] + 82) = 2;
        ARG(0) = c->r[16]; c->r[5] = 0x27; c->r[31] = 0x0898C474u; f_088616EC(c);
    } else {
        c->r[5] = *B(c->r[16] + 7) + 1u;
        ARG(0) = c->r[16];
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 1; c->r[31] = 0x0898C454u; f_088616EC(c);
    }
    frame_s0_out(c);
}

/* (fighter): 0x08861848 unless bit 7 of its +75 is set; then when 0x0886A6D4 (fighter, 0x69) says so,
 * step 3, +240 = 0xB4, +82 cleared and 0x088616EC (fighter, 0x11), else +7 one up and 0x088616EC
 * (fighter, 1) (0x20 frame). */
SFA_FUNC(0898CB44, by_75_a6d4_69_16ec_11_or_1) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[5] & 0x80;
    *W(c->r[29] + 20) = c->r[31];
    int set = ARG(0) != 0;
    ARG(0) = c->r[16];
    if (!set) { c->r[31] = 0x0898CB6Cu; f_08861848(c); frame_s0_out(c); return; }
    c->r[5] = 0x69; c->r[31] = 0x0898CB7Cu; f_0886A6D4(c);
    int no = c->r[2] == 0;
    ARG(0) = 3;
    if (!no) {
        c->r[5] = 0xB4;
        *B(c->r[16] + 7) = 3;
        *H(c->r[16] + 240) = 0xB4;
        *H(c->r[16] + 82) = 0;
        ARG(0) = c->r[16]; c->r[5] = 0x11; c->r[31] = 0x0898CBA0u; f_088616EC(c);
    } else {
        c->r[5] = *B(c->r[16] + 7) + 1u;
        ARG(0) = c->r[16];
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 1; c->r[31] = 0x0898CBC0u; f_088616EC(c);
    }
    frame_s0_out(c);
}

/* (rec, fighter): 0x08861BE8 (fighter) unless bit 7 of the fighter's +75 is set; then the rec's +196
 * one up, the fighter's +573 = 0x1A and +579 cleared, the fighter placed 0x30 from the rec (x +18, the
 * rec's way when they face the same way, else back) on its floor, and 0x08861A38 (fighter, 0x59, 1)
 * (0x20 frame). */
SFA_FUNC(08990450, by_75_place_by_rec_1a38_59) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S8(c->r[5] + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)c->r[6] >= 0) { ARG(0) = c->r[5]; c->r[31] = 0x0899046Cu; f_08861BE8(c); frame_out(c); return; }
    c->r[6] = (uint32_t)S8(ARG(0) + 196);
    c->r[7] = 0x1A;
    c->r[6] += 1;
    *B(ARG(0) + 196) = (uint8_t)c->r[6];
    *B(c->r[5] + 573) = 0x1A;
    *B(c->r[5] + 579) = 0;
    c->r[6] = *B(ARG(0) + 11);
    c->r[7] = *B(c->r[5] + 11);
    int other = c->r[6] != c->r[7];
    ARG(0) = (uint32_t)S16(ARG(0) + 18);
    ARG(0) += other ? 0xFFFFFFD0u : 0x30u;
    *H(c->r[5] + 18) = (uint16_t)ARG(0);
    c->r[6] = (uint32_t)S16(c->r[5] + 132);
    ARG(0) = c->r[5];
    *H(c->r[5] + 22) = (uint16_t)c->r[6];
    c->r[5] = 0x59;
    c->r[6] = 1; c->r[31] = 0x089904C8u; f_08861A38(c);
    frame_out(c);
}

/* (fighter): 0x08999370; when it says so and y (+22) is not past its floor (+132), +7 one up, it lands
 * (y +20 the floor), its speeds set (+96 0x30000, +104 -0x7800, +100 and +108 0) and 0x088616EC
 * (fighter, 0x24); else 0x08861848 (0x20 frame). */
SFA_FUNC(08996164, f9370_land_slide_16ec_24) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08996178u; f_08999370(c);
    if (c->r[2] != 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
        if (c->r[5] == 0) {
            c->r[5] = *B(c->r[16] + 7);
            ARG(0) <<= 16;
            c->r[5] += 1;
            *B(c->r[16] + 7) = (uint8_t)c->r[5];
            *W(c->r[16] + 20) = ARG(0);
            ARG(0) = 0x30000;
            c->r[5] = 0xFFFF8800u;
            *W(c->r[16] + 96) = 0x30000;
            *W(c->r[16] + 104) = 0xFFFF8800u;
            *W(c->r[16] + 100) = 0;
            *W(c->r[16] + 108) = 0;
            ARG(0) = c->r[16]; c->r[5] = 0x24; c->r[31] = 0x089961D8u; f_088616EC(c);
            frame_s0_out(c);
            return;
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0899619Cu; f_08861848(c);
    frame_s0_out(c);
}

void f_089A8A18(Cpu *c); void f_08863114(Cpu *c); void f_0886D678(Cpu *c); void f_088D3EC0(Cpu *c);

/* (fighter): +543 = 2, 0x08861848; then unless bit 7 of its +77 is set, +7 one up, +82 = 0x5A, +237
 * cleared and +573 = 3 when its +81 is set, else the byte for its +194 at 0x08A98A70 (0x20 frame). */
SFA_FUNC(089980CC, f61848_82_5a_573_by_8a70) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 2;
    *B(c->r[16] + 543) = 2;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x089980ECu; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if ((int32_t)ARG(0) >= 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 0x5A;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *H(c->r[16] + 82) = 0x5A;
        ARG(0) = (uint32_t)S8(c->r[16] + 81);
        *B(c->r[16] + 237) = 0;
        if (ARG(0) != 0) { ARG(0) = 3; *B(c->r[16] + 573) = 3; }
        else {
            ARG(0) = (uint32_t)S8(c->r[16] + 194);
            c->r[5] = 0x08A98A70u;
            ARG(0) += c->r[5];
            ARG(0) = (uint32_t)S8(ARG(0));
            *B(c->r[16] + 573) = (uint8_t)ARG(0);
        }
    }
    frame_s0_out(c);
}

/* (fighter): 0x08862004; when it says so, it lands and stops (all four speeds and +73 cleared, y +20 its
 * floor +132); then when bit 7 of its +77 is set, +7 one up and 0x0886B144 (fighter, 2), else 0x08861848
 * and 0x0886DDCC (0x20 frame). */
SFA_FUNC(089A1E4C, f2004_land_stop_by_77_b144_2) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089A1E60u; f_08862004(c);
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
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if ((int32_t)ARG(0) < 0) {
        c->r[5] = *B(c->r[16] + 7) + 1u;
        ARG(0) = c->r[16];
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 2; c->r[31] = 0x089A1EACu; f_0886B144(c);
    } else {
        ARG(0) = c->r[16]; c->r[31] = 0x089A1EBCu; f_08861848(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089A1EC4u; f_0886DDCC(c);
    }
    frame_s0_out(c);
}

/* (fighter): its count at +820 one down; unless the byte at 0x092E124C or 0x092E1244 is set, once it
 * runs out +7 one up, 0x089A8A18 (fighter, k) and 0x0886163C (fighter, m); otherwise 0x08861848 (0x20
 * frame). Two copies. */
static void count_820_8a18_163c_at(Cpu *c, uint32_t k, uint32_t m, const uint32_t *b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *W(c->r[16] + 820) - 1;
    c->r[5] = 0x092E0000u;
    *W(c->r[16] + 820) = ARG(0);
    ARG(0) = c->r[5] + 0x1228;
    c->r[5] = (uint32_t)S8(ARG(0) + 36);
    *W(c->r[29] + 20) = c->r[31];
    int done = 0;
    if (c->r[5] == 0) {
        ARG(0) = (uint32_t)S8(ARG(0) + 28);
        if (ARG(0) == 0) {
            ARG(0) = *W(c->r[16] + 820);
            done = (int32_t)ARG(0) <= 0;
        }
    }
    if (!done) { ARG(0) = c->r[16]; c->r[31] = b[0]; f_08861848(c); frame_s0_out(c); return; }
    c->r[5] = *B(c->r[16] + 7);
    ARG(0) = c->r[16];
    c->r[5] += 1;
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    c->r[5] = k; c->r[31] = b[1]; f_089A8A18(c);
    ARG(0) = c->r[16]; c->r[5] = m; c->r[31] = b[2]; f_0886163C(c);
    frame_s0_out(c);
}
SFA_FUNC(089A86F4, count_820_8a18_2_163c_23) {
    static const uint32_t b[3] = { 0x089A8744u, 0x089A8760u, 0x089A876Cu };
    count_820_8a18_163c_at(c, 2, 0x23, b);
}
SFA_FUNC(089A8854, count_820_8a18_3_163c_25) {
    static const uint32_t b[3] = { 0x089A88A4u, 0x089A88C0u, 0x089A88CCu };
    count_820_8a18_163c_at(c, 3, 0x25, b);
}

/* (fighter): at step 0, +235 and +7 = 1, facing (+11) from +697, 0x08863114, 0x0886CA2C (fighter,
 * +194) and 0x08861674 (fighter, 0xC + +194, 3 more when its +193 is set); later 0x0886D678 (s0, s1
 * kept, 0x20 frame). */
SFA_FUNC(089AA2CC, start_3114_ca2c_1674_or_d678_b) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 7);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) { ARG(0) = c->r[16]; c->r[31] = 0x089AA340u; f_0886D678(c); tail_s0_s1(c); return; }
    ARG(0) = 1;
    c->r[5] = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 235) = 1;
    *B(c->r[16] + 7) = 1;
    *B(c->r[16] + 11) = (uint8_t)c->r[5];
    ARG(0) = c->r[16]; c->r[31] = 0x089AA304u; f_08863114(c);
    c->r[17] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16];
    c->r[5] = c->r[17]; c->r[31] = 0x089AA314u; f_0886CA2C(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 193);
    if (ARG(0) != 0) c->r[17] += 3;
    c->r[5] = (c->r[17] + 0xC) & 0xFFFF;
    ARG(0) = c->r[16]; c->r[31] = 0x089AA330u; f_08861674(c);
    tail_s0_s1(c);
}

/* (fighter): 0x088D3EC0; then while its +3 is clear and bit 7 of its +75 is set, +3 = 1, +82 = 2 and
 * 0x0886163C (fighter, 0); once +3 is set, its count at +82 one down and at zero steps 1, 0, 0, 0 and
 * +372 cleared (0x20 frame). */
SFA_FUNC(089B472C, f3ec0_by_3_163c_or_count_82) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089B4740u; f_088D3EC0(c);
    ARG(0) = *B(c->r[16] + 3);
    if (ARG(0) == 0) {
        c->r[5] = (uint32_t)S8(c->r[16] + 75);
        int clear = (int32_t)c->r[5] >= 0;
        ARG(0) += 1;
        if (!clear) {
            c->r[5] = 2;
            *B(c->r[16] + 3) = (uint8_t)ARG(0);
            *H(c->r[16] + 82) = 2;
            ARG(0) = c->r[16]; c->r[5] = 0; c->r[31] = 0x089B4770u; f_0886163C(c);
        }
    } else {
        ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
        c->r[5] = ARG(0) << 16;
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
        ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
        int run = ARG(0) != 0;
        ARG(0) = 1;
        if (!run) {
            *B(c->r[16] + 4) = 1;
            *B(c->r[16] + 5) = 0;
            *B(c->r[16] + 6) = 0;
            *B(c->r[16] + 7) = 0;
            *B(c->r[16] + 372) = 0;
        }
    }
    frame_s0_out(c);
}

void f_089BE80C(Cpu *c); void f_088D31AC(Cpu *c); void f_0886BB1C(Cpu *c); void f_088D3140(Cpu *c);
void f_088D4094(Cpu *c); void f_088D2E04(Cpu *c);

/* (fighter): +7 one up and +692 kept below 5 (when it is clear, 0x08821368's answer below 5 instead),
 * then 0x0886163C (fighter, 0x23 + +692) (s0, s1 kept, 0x20 frame). */
SFA_FUNC(089B82D8, pick_692_by_5_163c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *B(c->r[16] + 7);
    ARG(0) = (uint32_t)S8(c->r[16] + 692);
    c->r[5] += 1;
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    int none = ARG(0) == 0;
    c->r[17] = 5;
    if (!none) {
        DIV(c, ARG(0), c->r[17]);
    } else {
        c->r[31] = 0x089B8324u; f_08821368(c);
        DIV(c, c->r[2], c->r[17]);
    }
    ARG(0) = c->hi;
    *B(c->r[16] + 692) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 692) + 0x23;
    c->r[5] = ARG(0);
    ARG(0) = c->r[16]; c->r[31] = 0x089B8344u; f_0886163C(c);
    tail_s0_s1(c);
}

/* (fighter): 0x088D3EC0; then when its +77 is set, +77 cleared and its count at +82 one down (at zero +7
 * one up and 0x088616EC (fighter, 0x38)), and when its +824 is 1, 0x089BE80C (fighter, 1) and +824
 * cleared (s0, s1 kept, 0x20 frame). */
SFA_FUNC(089BCC04, f3ec0_if_77_count_82_be80c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089BCC1Cu; f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 82);
        *B(c->r[16] + 77) = 0;
        ARG(0) -= 1;
        c->r[5] = ARG(0) << 16;
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
        ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
        int run = ARG(0) != 0;
        c->r[17] = 1;
        if (!run) {
            c->r[5] = *B(c->r[16] + 7) + 1u;
            ARG(0) = c->r[16];
            *B(c->r[16] + 7) = (uint8_t)c->r[5];
            c->r[5] = 0x38; c->r[31] = 0x089BCC60u; f_088616EC(c);
        }
        ARG(0) = *W(c->r[16] + 824);
        int other = ARG(0) != c->r[17];
        ARG(0) = c->r[16];
        if (!other) {
            c->r[5] = 1; c->r[31] = 0x089BCC74u; f_089BE80C(c);
            *W(c->r[16] + 824) = 0;
        }
    }
    tail_s0_s1(c);
}

/* (fighter): 0x088D3EC0; 0x0886469C when bit 7 of its +75 is set; else, when its +76 is set, +96 =
 * 0x100000 its way (+11), +76 cleared and 0x088D31AC; then unless its +373 is set, when 0x0886BB1C
 * says so +7 cleared and +567 = -1 (0x20 frame). */
SFA_FUNC(089C0158, f3ec0_by_75_or_76_dash_bb1c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089C016Cu; f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) { ARG(0) = c->r[16]; c->r[31] = 0x089C0180u; f_0886469C(c); frame_s0_out(c); return; }
    ARG(0) = (uint32_t)S8(c->r[16] + 76);
    int set = ARG(0) != 0;
    ARG(0) = 0x100000;
    if (set) {
        *W(c->r[16] + 96) = 0x100000;
        ARG(0) = *B(c->r[16] + 11);
        *B(c->r[16] + 76) = 0;
        if (ARG(0) == 0) {
            ARG(0) = 0 - *W(c->r[16] + 96);
            *W(c->r[16] + 96) = ARG(0);
        }
        ARG(0) = c->r[16]; c->r[31] = 0x089C01B4u; f_088D31AC(c);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 373);
    if (ARG(0) == 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x089C01C8u; f_0886BB1C(c);
        int yes = c->r[2] != 0;
        ARG(0) = 0xFFFFFFFFu;
        if (yes) {
            *B(c->r[16] + 7) = 0;
            *B(c->r[16] + 567) = 0xFF;
        }
    }
    frame_s0_out(c);
}

/* (fighter): 0x088D3EC0; then unless its +77 is set, +7 one up, +96 = 0x200000 its way (+11), +104 = 0,
 * 0x088D31AC, in the air (+73 = 1), +96 cleared, +100 = 0x50000 and +108 = -0x8000 (0x20 frame). */
SFA_FUNC(089C1950, f3ec0_unless_77_31ac_leap) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089C1964u; f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 0x200000;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *W(c->r[16] + 96) = 0x200000;
        ARG(0) = *B(c->r[16] + 11);
        *W(c->r[16] + 104) = 0;
        if (ARG(0) == 0) {
            ARG(0) = 0 - *W(c->r[16] + 96);
            *W(c->r[16] + 96) = ARG(0);
        }
        ARG(0) = c->r[16]; c->r[31] = 0x089C19A4u; f_088D31AC(c);
        ARG(0) = 1;
        *B(c->r[16] + 73) = 1;
        *W(c->r[16] + 96) = 0;
        ARG(0) = 0x50000;
        c->r[5] = 0xFFFF8000u;
        *W(c->r[16] + 100) = 0x50000;
        *W(c->r[16] + 108) = 0xFFFF8000u;
    }
    frame_s0_out(c);
}

/* The end of a routine with s0, s1 kept in a 0x20 frame (s0 a fighter, a0 a kind): for kind 2, +76
 * cleared, +96 = -0x290000, +104 = 0 and 0x088D3140; then when its +77 is set, +7 one up, +73 = s1 and
 * its speeds set (+96 0x60000 its way, +104 0, +100 0x60000, +108 -0x4000). */
SFA_FUNC(089C2030, tail_by_2_3140_if_77_leap) {
    c->r[5] = 2;
    if (ARG(0) == 2) {
        *B(c->r[16] + 76) = 0;
        ARG(0) = 0xFFD70000u;
        *W(c->r[16] + 96) = 0xFFD70000u;
        *W(c->r[16] + 104) = 0;
        ARG(0) = c->r[16]; c->r[31] = 0x089C2054u; f_088D3140(c);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 73) = (uint8_t)c->r[17];
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = 0x60000;
        *W(c->r[16] + 96) = 0x60000;
        *W(c->r[16] + 104) = 0;
        *W(c->r[16] + 100) = 0x60000;
        c->r[5] = 0xFFFFC000u;
        ARG(0) = *B(c->r[16] + 11);
        *W(c->r[16] + 108) = 0xFFFFC000u;
        if (ARG(0) == 0) {
            ARG(0) = 0 - *W(c->r[16] + 96);
            *W(c->r[16] + 96) = ARG(0);
        }
    }
    tail_s0_s1(c);
}

/* (fighter): 0x088D3EC0; then unless its +77 is set, +237 cleared, +7 one up, 0x088D4094, its speeds
 * set (+104, +100 0, +108 -0x8000, +96 0x40000 its way), 0x088D2E04 (fighter, 0x26) and +594 cleared
 * (0x20 frame). */
SFA_FUNC(089C25DC, f3ec0_unless_77_4094_slide_2e04) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089C25F0u; f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 237) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; c->r[31] = 0x089C2614u; f_088D4094(c);
        *W(c->r[16] + 104) = 0;
        ARG(0) = 0xFFFF8000u;
        *W(c->r[16] + 100) = 0;
        *W(c->r[16] + 108) = 0xFFFF8000u;
        ARG(0) = 0x40000;
        c->r[5] = *B(c->r[16] + 11);
        *W(c->r[16] + 96) = 0x40000;
        if (c->r[5] == 0) {
            ARG(0) = 0 - *W(c->r[16] + 96);
            *W(c->r[16] + 96) = ARG(0);
        }
        ARG(0) = c->r[16]; c->r[5] = 0x26; c->r[31] = 0x089C264Cu; f_088D2E04(c);
        *B(c->r[16] + 594) = 0;
    }
    frame_s0_out(c);
}

void f_0880A39C(Cpu *c); void f_08822934(Cpu *c); void f_08823304(Cpu *c); void f_088D2B54(Cpu *c);
void f_08822EAC(Cpu *c); void f_08823338(Cpu *c); void f_088D3A64(Cpu *c); void f_08821F9C(Cpu *c);
void f_089E044C(Cpu *c); void f_089DEB18(Cpu *c); void f_089E0254(Cpu *c); void f_089E0324(Cpu *c);
void f_08821AA8(Cpu *c); void f_089D8C40(Cpu *c);

/* (rec): +2 = 1, +4 = 0x4F, +3 cleared, then 0x0880A39C, 0x08822934, 0x08823304, 0x088D2B54, new
 * objects 0x08822EAC (0x99, 12) and (0x99, 13), 0x08823338 (0x18, k) for k 0..2 and 0x08823338 (6,
 * 0x10) and (6, 0x19) (s0 kept, 0x20 frame). */
SFA_FUNC(0881817C, start_scene_objects) {
    c->r[29] -= 0x20;
    c->r[5] = 1;
    c->r[6] = 0x4F;
    *B(ARG(0) + 2) = 1;
    *B(ARG(0) + 4) = 0x4F;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    *B(ARG(0) + 3) = 0; c->r[31] = 0x088181A0u; f_0880A39C(c);
    c->r[31] = 0x088181A8u; f_08822934(c);
    c->r[31] = 0x088181B0u; f_08823304(c);
    c->r[31] = 0x088181B8u; f_088D2B54(c);
    ARG(0) = 0x99; c->r[5] = 0xC; c->r[31] = 0x088181C4u; f_08822EAC(c);
    ARG(0) = 0x99; c->r[5] = 0xD; c->r[31] = 0x088181D0u; f_08822EAC(c);
    c->r[16] = 0;
    ARG(0) = 0x18;
    int more;
    do {
        c->r[5] = c->r[16]; c->r[31] = 0x088181E0u; f_08823338(c);
        c->r[16] = (c->r[16] + 1) & 0xFF;
        more = (int32_t)c->r[16] < 3;
        ARG(0) = 0x18;
    } while (more);
    ARG(0) = 6; c->r[5] = 0x10; c->r[31] = 0x08818200u; f_08823338(c);
    ARG(0) = 6; c->r[5] = 0x19; c->r[31] = 0x0881820Cu; f_08823338(c);
    frame_s0_out(c);
}

/* (fighter): 0x088D3EC0; when its +75 is 1, +75 cleared and 0x0886B144 (fighter, 0x4B); then when its
 * +77 is 1, +7 one up, +96 = -0x30000 (its way, +11) and +104 = 0 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(089C2904, f3ec0_75_b144_77_back) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089C291Cu; f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    c->r[17] = 1;
    if (ARG(0) == 1) {
        *B(c->r[16] + 75) = 0;
        ARG(0) = c->r[16]; c->r[5] = 0x4B; c->r[31] = 0x089C293Cu; f_0886B144(c);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == c->r[17]) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 0xFFFD0000u;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *W(c->r[16] + 96) = 0xFFFD0000u;
        ARG(0) = *B(c->r[16] + 11);
        *W(c->r[16] + 104) = 0;
        if (ARG(0) == 0) {
            ARG(0) = 0 - *W(c->r[16] + 96);
            *W(c->r[16] + 96) = ARG(0);
        }
    }
    tail_s0_s1(c);
}

/* The end of a routine with s0, s1 kept in a 0x20 frame (s0 a fighter, s1 a kind): 0x088D2E04 (s0, 10)
 * one time in four (by 0x08821368), then 0x088D3A64 (s0, 0 or 1: by bit 0 of +290 when its +373 is
 * clear and its +386 is s1, else by +508 below 32). */
SFA_FUNC(089CA2F0, tail_2e04_3a64_by_508_or_290) {
    ARG(0) = (uint32_t)S8(c->r[16] + 373);
    int by508 = ARG(0) != 0;
    if (!by508) {
        ARG(0) = (uint32_t)S8(c->r[16] + 386);
        by508 = ARG(0) != c->r[17];
    }
    if (by508) {
        ARG(0) = (uint32_t)S16(c->r[16] + 508);
        c->r[17] = 1;
        ARG(0) = (int32_t)ARG(0) < 32;
        if (ARG(0) != 0) c->r[17] = 0;
    } else {
        ARG(0) = *H(c->r[16] + 290);
        c->r[17] = 1;
        ARG(0) &= 1;
        if (ARG(0) != 0) c->r[17] = 0;
    }
    c->r[31] = 0x089CA33Cu; f_08821368(c);
    ARG(0) = c->r[2] & 3;
    int skip = ARG(0) != 0;
    ARG(0) = c->r[16];
    if (!skip) {
        c->r[5] = 0xA; c->r[31] = 0x089CA354u; f_088D2E04(c);
        ARG(0) = c->r[16];
    }
    c->r[5] = c->r[17]; c->r[31] = 0x089CA360u; f_088D3A64(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj): once +96 is below zero, +5 one up; until then y (+20) by +100, +100 by +108, x (+16) by +96 its
 * way (+11) and +96 by +104; then 0x08821AA8 (0x20 frame). */
SFA_FUNC(089D2774, drift_until_96_back) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 96);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)c->r[5] < 0) {
        c->r[5] = *B(ARG(0) + 5) + 1u;
        *B(ARG(0) + 5) = (uint8_t)c->r[5];
    } else {
        c->r[6] = *W(ARG(0) + 20);
        c->r[7] = *W(ARG(0) + 100);
        c->r[8] = *W(ARG(0) + 108);
        c->r[6] += c->r[7];
        *W(ARG(0) + 20) = c->r[6];
        c->r[6] = c->r[7] + c->r[8];
        c->r[7] = *B(ARG(0) + 11);
        *W(ARG(0) + 100) = c->r[6];
        c->r[6] = *W(ARG(0) + 16);
        c->r[6] = c->r[7] != 0 ? c->r[6] + c->r[5] : c->r[6] - c->r[5];
        *W(ARG(0) + 16) = c->r[6];
        c->r[6] = *W(ARG(0) + 104);
        c->r[5] += c->r[6];
        *W(ARG(0) + 96) = c->r[5];
    }
    c->r[31] = 0x089D27E4u; f_08821AA8(c);
    frame_out(c);
}

/* (obj): 0x08821AA8; then when bit 7 of its +75 is set, +5 one up, its floor (+132) its y (+22), +139,
 * +121, +127 cleared, 0x089D8C40 (obj, 2 + +80) and its speeds set (+96 0, +100 0x78000, +104 0, +108
 * -0x5000) (0x20 frame). */
SFA_FUNC(089D86D8, aa8_by_75_8c40_leap) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089D86ECu; f_08821AA8(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = *B(c->r[16] + 5);
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        ARG(0) += 1;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
        ARG(0) = (uint32_t)S8(c->r[16] + 80);
        *H(c->r[16] + 132) = (uint16_t)c->r[5];
        *B(c->r[16] + 139) = 0;
        *B(c->r[16] + 121) = 0;
        c->r[5] = ARG(0) + 2;
        *B(c->r[16] + 127) = 0;
        c->r[5] &= 0xFFFF;
        ARG(0) = c->r[16]; c->r[31] = 0x089D872Cu; f_089D8C40(c);
        ARG(0) = 0x80000;
        *W(c->r[16] + 96) = 0;
        ARG(0) = 0x78000;
        *W(c->r[16] + 100) = 0x78000;
        ARG(0) = 0xFFFFB000u;
        *W(c->r[16] + 104) = 0;
        *W(c->r[16] + 108) = 0xFFFFB000u;
    }
    frame_s0_out(c);
}

/* The end of a routine with s0 kept in a 0x20 frame (a0 a kind): for kind 4, 0x08821F9C and 0x089E044C
 * (s0); +106 cleared; then each pending request answered and cleared: +107 by 0x089DEB18, +100 by
 * 0x089E0254 (+150), +98 by 0x089E0324 (+110), and +109 cleared. */
SFA_FUNC(089DF790, tail_requests_106_109) {
    c->r[5] = 4;
    if (ARG(0) == 4) {
        c->r[31] = 0x089DF7BCu; f_08821F9C(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089DF7C4u; f_089E044C(c);
    }
    *B(c->r[16] + 106) = 0;
    ARG(0) = (uint32_t)S8(c->r[16] + 107);
    if (ARG(0) != 0) {
        *B(c->r[16] + 107) = 0;
        ARG(0) = c->r[16]; c->r[31] = 0x089DF7E0u; f_089DEB18(c);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 100);
    if (ARG(0) != 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 150);
        *B(c->r[16] + 100) = 0; c->r[31] = 0x089DF7F8u; f_089E0254(c);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 98);
    if (ARG(0) != 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 110); c->r[31] = 0x089DF80Cu; f_089E0324(c);
        *B(c->r[16] + 98) = 0;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 109);
    if (ARG(0) != 0) *B(c->r[16] + 109) = 0;
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

void f_0884AB58(Cpu *c); void f_08849E54(Cpu *c); void f_08849E9C(Cpu *c); void f_08849F44(Cpu *c);
void f_088487E8(Cpu *c);

/* (): for each of the six 0x354-byte records from 0x09519588 whose number is the word at 0x08A05894,
 * the 0x6A pairs of words from 0x0951CAD0 copied in, with one word more. */
SFA_FUNC(0883E9AC, copy_records_by_5894) {
    ARG(0) = 0x09519588u;
    c->r[10] = 0;
    c->r[7] = 0x09520000u;
    c->r[2] = 0;
    c->r[10] += ARG(0);
    c->r[7] -= 0x3530;
    c->r[11] = 0x08A00000u;
    int more;
    do {
        ARG(0) = *W(c->r[11] + 22676);
        c->r[6] = c->r[7];
        if (ARG(0) == c->r[2]) {
            c->r[9] = 0;
            c->r[8] = 0x6A;
            c->r[5] = *W(c->r[6]);
            ARG(0) = c->r[10];
            int go;
            do {
                c->r[6] = *W(c->r[6] + 4);
                *W(ARG(0)) = c->r[5];
                c->r[9] += 8;
                *W(ARG(0) + 4) = c->r[6];
                c->r[6] = c->r[9] + c->r[7];
                c->r[8] -= 1;
                c->r[5] = *W(c->r[6]);
                go = c->r[8] != 0;
                ARG(0) = c->r[10] + c->r[9];
            } while (go);
            *W(ARG(0)) = c->r[5];
        }
        c->r[2] += 1;
        ARG(0) = (int32_t)c->r[2] < 6;
        more = ARG(0) != 0;
        c->r[10] += 0x354;
    } while (more);
}

/* The end of a routine with s0..s4 kept in a 0x40 frame (s0, s1 the two players, s2 the menu): s2's
 * +17 and +11 cleared, 0x0884AB58 (s2, s0, s1, 1), 0x08849E54 (s2, s0), 0x08849E9C (s2, s1) and (s2,
 * s0), s0's +764 and +752 its +362 & 0x83FF, then 0x08849F44 (s2, s0, s1) and 0x088487E8 (s2, s0,
 * s1). */
SFA_FUNC(0884A5F8, tail_menu_players_calls) {
    *B(c->r[18] + 17) = 0;
    *B(c->r[18] + 11) = 0;
    ARG(0) = c->r[18]; c->r[5] = c->r[16]; c->r[6] = c->r[17];
    c->r[7] = 1; c->r[31] = 0x0884A614u; f_0884AB58(c);
    ARG(0) = c->r[18]; c->r[5] = c->r[16]; c->r[31] = 0x0884A620u; f_08849E54(c);
    ARG(0) = c->r[18]; c->r[5] = c->r[17]; c->r[31] = 0x0884A62Cu; f_08849E9C(c);
    ARG(0) = c->r[18]; c->r[5] = c->r[16]; c->r[31] = 0x0884A638u; f_08849E9C(c);
    ARG(0) = *H(c->r[16] + 362) & 0x83FF;
    *H(c->r[16] + 764) = (uint16_t)ARG(0);
    *H(c->r[16] + 752) = (uint16_t)ARG(0);
    ARG(0) = c->r[18]; c->r[5] = c->r[16]; c->r[6] = c->r[17]; c->r[31] = 0x0884AB28u; f_08849F44(c);
    ARG(0) = c->r[18]; c->r[5] = c->r[16]; c->r[6] = c->r[17]; c->r[31] = 0x0884AB38u; f_088487E8(c);
    for (int k = 0; k < 5; k++) c->r[16 + k] = *W(c->r[29] + 32 + 4 * k);
    c->r[31] = *W(c->r[29] + 52);
    c->r[29] += 0x40;
}

/* (fighter): x (+16) by +96; once it is within 0x60 of the edge it faces (x +18 against 0x280), +372
 * cleared, +7 one up and 0x0886163C (fighter, 0); else 0x08861848 (0x20 frame). */
SFA_FUNC(08860B80, slide_to_edge_163c_0) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 16);
    c->r[6] = *W(ARG(0) + 96);
    c->r[7] = *B(ARG(0) + 11);
    c->r[5] += c->r[6];
    *W(ARG(0) + 16) = c->r[5];
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = (uint32_t)S16(ARG(0) + 18);
    if (c->r[7] != 0) {
        c->r[6] = 0x280;
        c->r[5] = (uint32_t)(int32_t)(int16_t)(c->r[6] - c->r[5]);
    } else {
        c->r[5] = (uint32_t)(int32_t)(int16_t)(c->r[5] - 0x280);
    }
    c->r[5] = (int32_t)c->r[5] < 97;
    if (c->r[5] == 0) { c->r[31] = 0x08860BFCu; f_08861848(c); frame_out(c); return; }
    c->r[5] = *B(ARG(0) + 7);
    *B(ARG(0) + 372) = 0;
    c->r[5] += 1;
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    c->r[5] = 0; c->r[31] = 0x08860BE8u; f_0886163C(c);
    frame_out(c);
}

/* (fighter): 0x08862004; when it says so and the fighter is falling (+100 below zero), it lands (y +20
 * its floor +132; +73, +235, +768, +773, +591, +573 cleared), 0x0886163C (fighter, 0x11), steps 1, 0,
 * 1, 0 and +502 cleared; otherwise 0x08861848 (0x20 frame). */
SFA_FUNC(08861548, f2004_land_163c_11_steps) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0886155Cu; f_08862004(c);
    if (c->r[2] != 0) {
        ARG(0) = *W(c->r[16] + 100);
        if ((int32_t)ARG(0) < 0) {
            ARG(0) = (uint32_t)S16(c->r[16] + 132);
            *B(c->r[16] + 73) = 0;
            ARG(0) <<= 16;
            *W(c->r[16] + 20) = ARG(0);
            *B(c->r[16] + 235) = 0;
            *B(c->r[16] + 768) = 0;
            *B(c->r[16] + 773) = 0;
            *B(c->r[16] + 591) = 0;
            *B(c->r[16] + 573) = 0;
            ARG(0) = c->r[16]; c->r[5] = 0x11; c->r[31] = 0x088615A0u; f_0886163C(c);
            ARG(0) = 1;
            *B(c->r[16] + 4) = 1;
            *B(c->r[16] + 5) = 0;
            *B(c->r[16] + 6) = 1;
            *B(c->r[16] + 7) = 0;
            *B(c->r[16] + 502) = 0;
            frame_s0_out(c);
            return;
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x088615C4u; f_08861848(c);
    frame_s0_out(c);
}

/* (other, fighter, rec): v0 = 1 when the fighter's +386 is 1, the rec's +21 has none of mask, its +14 is
 * 1, the other is in the air or its +8 is set, and the fighter's +606 is below 3; then the byte at
 * 0x0935843D = 1, the fighter's +696 = v696, steps 1, 0, 6, 5 and +607 the rec's +9; else v0 = 0. Two
 * copies. */
static void throw_check_at(Cpu *c, uint32_t mask, int v696) {
    c->r[7] = (uint32_t)S8(c->r[5] + 386);
    c->r[2] = 1;
    if (c->r[7] != 1) { c->r[2] = 0; return; }
    c->r[7] = *B(c->r[6] + 21) & mask;
    if (c->r[7] != 0) { c->r[2] = 0; return; }
    c->r[7] = *B(c->r[6] + 14);
    if (c->r[7] != 1) { c->r[2] = 0; return; }
    c->r[7] = *B(ARG(0) + 8);
    if (c->r[7] == 0) {
        ARG(0) = (uint32_t)S8(ARG(0) + 73);
        if (ARG(0) != 0) { c->r[2] = 0; return; }
    }
    ARG(0) = (uint32_t)S8(c->r[5] + 606);
    ARG(0) = (int32_t)ARG(0) < 3;
    int low = ARG(0) != 0;
    c->r[7] = 0x09360000u;
    if (!low) { c->r[2] = 0; return; }
    ARG(0) = 1;
    c->r[7] -= 0x7BF0;
    *B(c->r[7] + 45) = 1;
    *B(c->r[5] + 696) = v696 ? (uint8_t)c->r[2] : 0;
    c->r[6] = *B(c->r[6] + 9);
    *B(c->r[5] + 4) = 1;
    *B(c->r[5] + 607) = (uint8_t)c->r[6];
    ARG(0) = 6;
    *B(c->r[5] + 5) = 0;
    c->r[6] = 5;
    *B(c->r[5] + 6) = 6;
    *B(c->r[5] + 7) = 5;
}
SFA_FUNC(08870C54, throw_check_mask_1) { throw_check_at(c, 1, 0); }
SFA_FUNC(08870CE4, throw_check_mask_3) { throw_check_at(c, 3, 1); }

void f_08822EAC(Cpu *c); void f_088B0A50(Cpu *c); void f_088B0AA8(Cpu *c);

/* (other, fighter, rec): v0 = 1 when the other is on the ground (+8 clear), faces away from the fighter
 * (+11), has bit 0 of +195, the rec's +19 is clear and its +21 has bit 1; then the byte at 0x0935843D =
 * 1 and the fighter's handler (+416, +140) called with it; else v0 = 0 (0x20 frame). */
SFA_FUNC(08870E7C, back_throw_check_handler) {
    c->r[29] -= 0x20;
    c->r[7] = *B(ARG(0) + 8);
    *W(c->r[29] + 16) = c->r[31];
    int ok = 0;
    if (c->r[7] == 0) {
        c->r[7] = *B(ARG(0) + 11);
        c->r[8] = *B(c->r[5] + 11);
        if (c->r[7] != c->r[8]) {
            ARG(0) = *B(ARG(0) + 195) & 1;
            if (ARG(0) != 0) {
                ARG(0) = *B(c->r[6] + 19);
                if (ARG(0) == 0) {
                    ARG(0) = *B(c->r[6] + 21) & 2;
                    c->r[6] = 0x09360000u;
                    ok = ARG(0) != 0;
                }
            }
        }
    }
    if (!ok) { c->r[2] = 0; frame_out(c); return; }
    ARG(0) = 1;
    c->r[6] -= 0x7BF0;
    *B(c->r[6] + 45) = 1;
    c->r[6] = *W(c->r[5] + 416);
    ARG(0) = c->r[5];
    c->r[5] = *W(c->r[6] + 140);
    c->r[5] = *W(c->r[5]);
    c->r[31] = 0x08870EF0u; rt_call_indirect(c, c->r[5]);
    c->r[2] = 1;
    frame_out(c);
}

/* (other, fighter, rec): v0 = 1 when the fighter faces its +697, the other has +195 set and is on the
 * ground (+8 clear), bit 0 of the rec's +21 is clear (clear_bit) or set, and the other's +1146 is clear;
 * then the byte at 0x0935843D = 1 and the fighter's handler (+416, +140) called with (fighter, other);
 * else v0 = 0 (0x20 frame). Two copies. */
static void face_697_throw_check_at(Cpu *c, int want_set, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[7] = c->r[5];
    c->r[8] = *B(c->r[7] + 11);
    c->r[9] = (uint32_t)S8(c->r[7] + 697);
    c->r[5] = ARG(0);
    *W(c->r[29] + 16) = c->r[31];
    ARG(0) = c->r[7];
    int ok = 0;
    if (c->r[8] == c->r[9]) {
        c->r[7] = *B(c->r[5] + 195);
        if (c->r[7] != 0) {
            c->r[7] = *B(c->r[5] + 8);
            if (c->r[7] == 0) {
                c->r[6] = *B(c->r[6] + 21) & 1;
                if ((c->r[6] != 0) == (want_set != 0)) {
                    c->r[6] = (uint32_t)S8(c->r[5] + 1146);
                    c->r[7] = 0x09360000u;
                    ok = c->r[6] == 0;
                }
            }
        }
    }
    if (!ok) { c->r[2] = 0; frame_out(c); return; }
    c->r[6] = 1;
    c->r[7] -= 0x7BF0;
    *B(c->r[7] + 45) = 1;
    c->r[6] = *W(ARG(0) + 416);
    c->r[6] = *W(c->r[6] + 140);
    c->r[6] = *W(c->r[6]);
    c->r[31] = back; rt_call_indirect(c, c->r[6]);
    c->r[2] = 1;
    frame_out(c);
}
SFA_FUNC(088710C8, face_697_throw_check_bit0_clear) { face_697_throw_check_at(c, 0, 0x0887113Cu); }
SFA_FUNC(0887115C, face_697_throw_check_bit0_set) { face_697_throw_check_at(c, 1, 0x088711D0u); }

/* (owner, _, kind, b78): a new object 0x08822EAC (5) of the kind (+9) with the owner's +14, +18, +22,
 * +11 and +24, +78 = b78 and +12 cleared (s0..s2 kept, 0x20 frame). */
SFA_FUNC(0887E5E4, spawn_5_from_owner) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[18];
    c->r[16] = ARG(0);
    c->r[5] &= 0xFF;
    c->r[18] = c->r[6] & 0xFF;
    c->r[17] = c->r[7] & 0xFF;
    *W(c->r[29] + 28) = c->r[31];
    ARG(0) = 5; c->r[31] = 0x0887E610u; f_08822EAC(c);
    if (c->r[2] != 0) {
        ARG(0) = *B(c->r[16] + 14);
        *B(c->r[2] + 9) = (uint8_t)c->r[18];
        *B(c->r[2] + 14) = (uint8_t)ARG(0);
        *B(c->r[2] + 78) = (uint8_t)c->r[17];
        ARG(0) = (uint32_t)S16(c->r[16] + 18);
        *H(c->r[2] + 18) = (uint16_t)ARG(0);
        ARG(0) = (uint32_t)S16(c->r[16] + 22);
        *H(c->r[2] + 22) = (uint16_t)ARG(0);
        ARG(0) = *B(c->r[16] + 11);
        *B(c->r[2] + 11) = (uint8_t)ARG(0);
        ARG(0) = *H(c->r[16] + 24);
        *B(c->r[2] + 12) = 0;
        *H(c->r[2] + 24) = (uint16_t)ARG(0);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (id): the one of the four fighters (0x092E3EA0 on, 0x498 apart) whose +775 is id, else the first
 * (leaf, the four kept in a 0x10 frame). */
SFA_FUNC(088A1A38, fighter_by_775) {
    c->r[29] -= 0x10;
    c->r[5] = ARG(0) << 24;
    *W(c->r[29]) = 0x092E3EA0u;
    *W(c->r[29] + 4) = 0x092E4338u;
    *W(c->r[29] + 8) = 0x092E47D0u;
    ARG(0) = 0x092E4C68u;
    *W(c->r[29] + 12) = ARG(0);
    c->r[5] = (uint32_t)((int32_t)c->r[5] >> 24);
    ARG(0) = 0;
    c->r[6] = 0;
    int more;
    do {
        c->r[2] = *W(c->r[29] + c->r[6]);
        c->r[6] = (uint32_t)S8(c->r[2] + 775);
        int found = c->r[6] == c->r[5];
        ARG(0) += 1;
        if (found) { c->r[29] += 0x10; return; }
        ARG(0) = (uint32_t)(int32_t)(int8_t)ARG(0);
        more = (int32_t)ARG(0) < 4;
        c->r[6] = ARG(0) << 2;
    } while (more);
    c->r[2] = *W(c->r[29]);
    c->r[29] += 0x10;
}

/* (obj): +4 one up, +148 and +164 cleared, +86 = 12, +9 = 3, +38, +15..+11 cleared, +24 = 5, then
 * 0x088B0A50 and 0x088B0AA8, and +82, +34, +32 cleared (s0 kept, 0x20 frame). */
SFA_FUNC(088B06B8, reset_obj_a50_aa8) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 4) + 1u;
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    *W(c->r[16] + 148) = 0;
    *H(c->r[16] + 86) = 0xC;
    *W(c->r[16] + 164) = 0;
    c->r[5] = 0;
    *B(c->r[16] + 9) = 3;
    *H(c->r[16] + 38) = 0;
    *B(c->r[16] + 15) = 0;
    *B(c->r[16] + 14) = 0;
    *B(c->r[16] + 13) = 0;
    *B(c->r[16] + 12) = 0;
    *B(c->r[16] + 11) = 0;
    *H(c->r[16] + 24) = 5;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x088B0718u; f_088B0A50(c);
    ARG(0) = c->r[16]; c->r[31] = 0x088B0720u; f_088B0AA8(c);
    *H(c->r[16] + 82) = 0;
    *H(c->r[16] + 34) = 0;
    *H(c->r[16] + 32) = 0;
    frame_s0_out(c);
}

/* (fighter): unless bit 7 of its +77 is set: when +77 is clear, +7 one up, in the air (+73 = 1) and its
 * speeds set (+96 0x40000, +104 -0x8000, +100 0xA0000, +108 -0x6000); else x (+16) 0x30000 its way
 * (+11); then 0x08861848 (0x20 frame). */
SFA_FUNC(088F0CA0, by_77_leap_or_step_1848) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)c->r[5] >= 0) {
        if (c->r[5] != 0) {
            c->r[7] = *B(ARG(0) + 11);
            c->r[6] = *W(ARG(0) + 16);
            c->r[5] = 0x30000;
            c->r[5] = c->r[7] != 0 ? c->r[6] + c->r[5] : c->r[6] - c->r[5];
            *W(ARG(0) + 16) = c->r[5];
        } else {
            c->r[5] = *B(ARG(0) + 7) + 1u;
            c->r[6] = 1;
            *B(ARG(0) + 7) = (uint8_t)c->r[5];
            *B(ARG(0) + 73) = 1;
            c->r[5] = 0x40000;
            c->r[6] = 0xFFFF8000u;
            *W(ARG(0) + 96) = 0x40000;
            *W(ARG(0) + 104) = 0xFFFF8000u;
            c->r[5] = 0xA0000;
            c->r[6] = 0xFFFFA000u;
            *W(ARG(0) + 100) = 0xA0000;
            *W(ARG(0) + 108) = 0xFFFFA000u;
        }
    }
    c->r[31] = 0x088F0D1Cu; f_08861848(c);
    frame_out(c);
}

/* (fighter): y (+20) by +100 and +100 by +108; once it is down to its floor (+132), step 6, y (+22) the
 * floor, +235 and +73 cleared, 0x0887C614 and 0x08861848; before that 0x08861848 only while its
 * +77 is clear (s0 kept, 0x20 frame). Two copies. */
static void fall_land_c614_at(Cpu *c, const uint32_t *b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *W(c->r[16] + 20);
    c->r[5] = *W(c->r[16] + 100);
    c->r[6] = *W(c->r[16] + 108);
    ARG(0) += c->r[5];
    *W(c->r[16] + 20) = ARG(0);
    c->r[5] += c->r[6];
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[6] = (uint32_t)S16(c->r[16] + 22);
    *W(c->r[16] + 100) = c->r[5];
    c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[6];
    *W(c->r[29] + 20) = c->r[31];
    int above = c->r[5] != 0;
    c->r[5] = 6;
    if (above) {
        ARG(0) = (uint32_t)S8(c->r[16] + 77);
        if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = b[0]; f_08861848(c); }
        frame_s0_out(c);
        return;
    }
    *B(c->r[16] + 7) = 6;
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    *B(c->r[16] + 235) = 0;
    *B(c->r[16] + 73) = 0;
    ARG(0) = c->r[16]; c->r[31] = b[1]; f_0887C614(c);
    ARG(0) = c->r[16]; c->r[31] = b[2]; f_08861848(c);
    frame_s0_out(c);
}
SFA_FUNC(088F4670, fall_land_c614_a) {
    static const uint32_t b[3] = { 0x088F46C4u, 0x088F46E4u, 0x088F46ECu };
    fall_land_c614_at(c, b);
}
SFA_FUNC(088F9460, fall_land_c614_b) {
    static const uint32_t b[3] = { 0x088F94B4u, 0x088F94D4u, 0x088F94DCu };
    fall_land_c614_at(c, b);
}

/* (fighter): x (+16) by +96, y (+20) by +100 and +100 by +108; once it is down to its floor (+132),
 * step 4, y (+22) the floor and +20 cleared, +73 cleared and 0x0886163C (fighter, 0x11); before that
 * 0x08861848 (0x20 frame). */
SFA_FUNC(088F4C10, arc_land_step_4_163c_11) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 100);
    c->r[6] = *W(ARG(0) + 108);
    c->r[7] = *W(ARG(0) + 16);
    c->r[8] = *W(ARG(0) + 96);
    c->r[5] += c->r[6];
    c->r[6] = *W(ARG(0) + 20);
    c->r[7] += c->r[8];
    *W(ARG(0) + 16) = c->r[7];
    c->r[6] += c->r[5];
    *W(ARG(0) + 20) = c->r[6];
    *W(ARG(0) + 100) = c->r[5];
    c->r[5] = (uint32_t)S16(ARG(0) + 132);
    c->r[6] = (uint32_t)S16(ARG(0) + 22);
    *W(c->r[29] + 16) = c->r[31];
    c->r[6] = (int32_t)c->r[5] < (int32_t)c->r[6];
    int above = c->r[6] != 0;
    c->r[6] = 4;
    if (above) { c->r[31] = 0x088F4C8Cu; f_08861848(c); frame_out(c); return; }
    *B(ARG(0) + 7) = 4;
    c->r[6] = 0;
    *H(ARG(0) + 22) = (uint16_t)c->r[5];
    *B(ARG(0) + 73) = 0;
    c->r[5] = 0;
    *H(ARG(0) + 20) = 0;
    c->r[5] = 0x11; c->r[31] = 0x088F4C78u; f_0886163C(c);
    frame_out(c);
}

/* (fighter): 0x08861848; then when its +77 is set, +7 one up, its owner's (+92) +698 = 1, 0x0886B144
 * (fighter, 0x5F), its speeds set (+96 0x28000, +104 0, +100 0x70000, +108 -0x5400) and in the air
 * (+73 = 1); then 0x0886DDCC (s0, s1 kept, 0x20 frame). */
SFA_FUNC(088FB264, f1848_if_77_b144_5f_leap_ddcc) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x088FB27Cu; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = *W(c->r[16] + 92);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        c->r[17] = 1;
        *B(c->r[5] + 698) = 1;
        ARG(0) = c->r[16];
        c->r[5] = 0x5F; c->r[31] = 0x088FB2ACu; f_0886B144(c);
        ARG(0) = 0x28000;
        *W(c->r[16] + 96) = 0x28000;
        *W(c->r[16] + 104) = 0;
        ARG(0) = 0x70000;
        c->r[5] = 0xFFFFAC00u;
        *W(c->r[16] + 100) = 0x70000;
        *W(c->r[16] + 108) = 0xFFFFAC00u;
        *B(c->r[16] + 73) = (uint8_t)c->r[17];
    }
    ARG(0) = c->r[16]; c->r[31] = 0x088FB2D8u; f_0886DDCC(c);
    tail_s0_s1(c);
}

/* (fighter): +6 one up, +82 = 0x3C, +692 picked from 0x08A498E4 by 0x08821368 & 0xF when it is clear,
 * then 0x0886163C (fighter, the byte for +692 at 0x08A498F4) (s0 kept, 0x20 frame). */
SFA_FUNC(088FBBD8, pick_692_by_98e4_163c_by_98f4) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 6) + 1u;
    *B(ARG(0) + 6) = (uint8_t)c->r[5];
    c->r[6] = 0x3C;
    c->r[5] = (uint32_t)S8(ARG(0) + 692);
    *H(ARG(0) + 82) = 0x3C;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        c->r[31] = 0x088FBC0Cu; f_08821368(c);
        c->r[5] = 0x08A498E4u;
        ARG(0) = (c->r[2] & 0xF) + c->r[5];
        ARG(0) = (uint32_t)S8(ARG(0));
        *B(c->r[16] + 692) = (uint8_t)ARG(0);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 692) + 0x08A498F4u;
    c->r[5] = (uint32_t)S8(ARG(0));
    ARG(0) = c->r[16];
    c->r[5] &= 0xFFFF; c->r[31] = 0x088FBC4Cu; f_0886163C(c);
    frame_s0_out(c);
}

void f_088FDA00(Cpu *c); void f_089049E4(Cpu *c); void f_0887DD30(Cpu *c); void f_0886B68C(Cpu *c);
void f_0886E3CC(Cpu *c);

/* (fighter): 0x088FDA00 (fighter, 1) while its +386 is set; else steps 1, 0, 7, 0, +236 = 5, facing
 * (+11) from +697, +235 = 1, +696 and +127 cleared, +573 = 0x1D, +777 = 1, its owner's (+92) +127 =
 * 0x19 and 0x088616EC (fighter, 5) (0x20 frame). */
SFA_FUNC(088FD8F0, by_386_da00_or_start_16ec_5) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 386);
    *W(c->r[29] + 16) = c->r[31];
    int clear = c->r[5] == 0;
    c->r[5] = 1;
    if (!clear) { c->r[31] = 0x088FD90Cu; f_088FDA00(c); frame_out(c); return; }
    c->r[6] = 7;
    *B(ARG(0) + 4) = 1;
    *B(ARG(0) + 6) = 7;
    *B(ARG(0) + 7) = 0;
    *B(ARG(0) + 5) = 0;
    c->r[5] = 5;
    c->r[6] = (uint32_t)S8(ARG(0) + 697);
    *B(ARG(0) + 236) = 5;
    c->r[5] = 1;
    *B(ARG(0) + 11) = (uint8_t)c->r[6];
    *B(ARG(0) + 235) = 1;
    *B(ARG(0) + 696) = 0;
    c->r[6] = 0x1D;
    *B(ARG(0) + 127) = 0;
    *B(ARG(0) + 573) = 0x1D;
    *B(ARG(0) + 777) = 1;
    c->r[5] = *W(ARG(0) + 92);
    c->r[6] = 0x19;
    *B(c->r[5] + 127) = 0x19;
    c->r[5] = 5; c->r[31] = 0x088FD96Cu; f_088616EC(c);
    frame_out(c);
}

/* (fighter): +696 cleared, 0x089049E4; when it answers below zero and the fighter is down to its floor
 * (+132), step 4, y (+22) the floor and +20 cleared, +73 cleared, turned round when its +194 is 2,
 * 0x0887C614 and 0x08861674 (fighter, 0x22); otherwise 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(089015B0, f49e4_land_c614_1674_22) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    *B(c->r[16] + 696) = 0; c->r[31] = 0x089015C8u; f_089049E4(c);
    if ((int32_t)c->r[2] < 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
        int above = c->r[5] != 0;
        c->r[5] = 4;
        if (!above) {
            *B(c->r[16] + 7) = 4;
            *H(c->r[16] + 22) = (uint16_t)ARG(0);
            *H(c->r[16] + 20) = 0;
            ARG(0) = (uint32_t)S8(c->r[16] + 194);
            c->r[5] = 2;
            *B(c->r[16] + 73) = 0;
            if (ARG(0) == 2) {
                ARG(0) = *B(c->r[16] + 11) ^ 1;
                *B(c->r[16] + 11) = (uint8_t)ARG(0);
            }
            ARG(0) = c->r[16]; c->r[31] = 0x08901614u; f_0887C614(c);
            ARG(0) = c->r[16]; c->r[5] = 0x22; c->r[31] = 0x08901620u; f_08861674(c);
            frame_s0_out(c);
            return;
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08901630u; f_08861848(c);
    frame_s0_out(c);
}

/* (fighter): when the byte at its script (+296) +1 is set and differs from its +82, +82 takes it, +10 one
 * up, +112 down by 0x10, and when it has an owner (+92, kept at +0x334 +16) 0x0887DD30 (fighter, the
 * value) runs with the fighter as its own owner, the owner put back after (s0, s1 kept, 0x20 frame). */
SFA_FUNC(0890EBB4, script_82_dd30_as_own_owner) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *W(c->r[16] + 296);
    c->r[5] = *B(c->r[5] + 1);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[5] & 0xFF;
    if (c->r[5] != 0) {
        c->r[6] = (uint32_t)S16(c->r[16] + 82);
        if (c->r[5] != c->r[6]) {
            c->r[5] = *B(c->r[16] + 10);
            c->r[6] = (uint32_t)S16(c->r[16] + 112);
            *H(c->r[16] + 82) = (uint16_t)ARG(0);
            c->r[5] += 1;
            *B(c->r[16] + 10) = (uint8_t)c->r[5];
            c->r[5] = c->r[6] - 0x10;
            c->r[6] = *W(c->r[16] + 92);
            *H(c->r[16] + 112) = (uint16_t)c->r[5];
            c->r[17] = c->r[16] + 0x334;
            *W(c->r[17] + 16) = c->r[6];
            if (c->r[6] != 0) {
                c->r[5] = ARG(0);
                *W(c->r[16] + 92) = c->r[16];
                ARG(0) = c->r[16]; c->r[31] = 0x0890EC20u; f_0887DD30(c);
                ARG(0) = *W(c->r[17] + 16);
                *W(c->r[16] + 92) = ARG(0);
            }
        }
    }
    tail_s0_s1(c);
}

/* (fighter): 0x08861848; then when bit 7 of its +75 is set, its +0x334 cleared and 0x0886469C; else when
 * its +77 is set, x (+18) moved by it (its way, +11: back by one more the other way) and +77 cleared
 * (s0 kept, 0x20 frame). */
SFA_FUNC(0890F378, f1848_by_75_469c_or_nudge_77) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0890F38Cu; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75) & 0x80;
    int set = ARG(0) != 0;
    ARG(0) = c->r[16] + 0x334;
    if (set) {
        *B(ARG(0)) = 0;
        ARG(0) = c->r[16]; c->r[31] = 0x0890F3A8u; f_0886469C(c);
        frame_s0_out(c);
        return;
    }
    c->r[6] = (uint32_t)S8(c->r[16] + 77);
    ARG(0) = c->r[6] << 24;
    c->r[5] = (uint32_t)((int32_t)ARG(0) >> 24) & 0xFFFF;
    if (c->r[6] != 0) {
        c->r[7] = *B(c->r[16] + 11);
        ARG(0) = (uint32_t)S16(c->r[16] + 18);
        if (c->r[7] != 0) {
            ARG(0) += c->r[6];
        } else {
            c->r[5] = ~c->r[5] & 0xFFFF;
            ARG(0) += c->r[5];
        }
        *H(c->r[16] + 18) = (uint16_t)ARG(0);
        *B(c->r[16] + 77) = 0;
    }
    frame_s0_out(c);
}

/* (fighter): when its +77 is set, +77 cleared, +7 one up, the byte at 0x092E124B = 0x18, 0x0886B68C
 * (fighter, 0x47 + +194) and 0x0886E3CC (9, 8) for the fighter and its owner (+92); then 0x08861848 (s0,
 * s1 kept, 0x20 frame). */
SFA_FUNC(08915C04, if_77_b68c_e3cc_both_1848) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(ARG(0) + 92);
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 77) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        c->r[5] = 0x092E1228u;
        ARG(0) = 0x18;
        *B(c->r[5] + 35) = 0x18;
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        ARG(0) = c->r[16];
        c->r[5] += 0x47; c->r[31] = 0x08915C54u; f_0886B68C(c);
        ARG(0) = c->r[16]; c->r[5] = 9; c->r[6] = 8; c->r[31] = 0x08915C64u; f_0886E3CC(c);
        ARG(0) = c->r[17]; c->r[5] = 9; c->r[6] = 8; c->r[31] = 0x08915C74u; f_0886E3CC(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08915C7Cu; f_08861848(c);
    tail_s0_s1(c);
}

/* (fighter): +7 one up, +696 cleared, +235 and +262 = 1, +254 one down unless its +80 is set, then
 * 0x088616EC (fighter, 0x17, or 0x18 by bit 1 of +290, 2 more by bit 0), +235 cleared by either bit
 * (0x20 frame). */
SFA_FUNC(08916CD4, start_16ec_17_by_290) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 7) + 1u;
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    c->r[6] = 1;
    *B(ARG(0) + 696) = 0;
    *B(ARG(0) + 235) = 1;
    *B(ARG(0) + 262) = 1;
    c->r[7] = (uint32_t)S8(ARG(0) + 80);
    c->r[6] = 0x17;
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = *H(ARG(0) + 290);
    if (c->r[7] == 0) {
        c->r[7] = (uint32_t)S8(ARG(0) + 254) - 1;
        *B(ARG(0) + 254) = (uint8_t)c->r[7];
    }
    c->r[7] = c->r[5] & 2;
    if (c->r[7] != 0) {
        c->r[6] = 0x18;
        *B(ARG(0) + 235) = 0;
    }
    c->r[5] &= 1;
    if (c->r[5] != 0) {
        c->r[6] = (c->r[6] + 2) & 0xFFFF;
        *B(ARG(0) + 235) = 0;
    }
    c->r[5] = c->r[6]; c->r[31] = 0x08916D48u; f_088616EC(c);
    frame_out(c);
}

void f_0891DD70(Cpu *c); void f_08929118(Cpu *c); void f_08821330(Cpu *c); void f_08821044(Cpu *c);
void f_08822D2C(Cpu *c); void f_089426E4(Cpu *c);

/* (fighter): 0x0891DD70 and its count at +82 one down; once it runs below zero all four speeds halved,
 * +7 one up and 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(08919AF4, dd70_count_82_halve_speeds) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08919B08u; f_0891DD70(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
    c->r[5] = ARG(0) << 16;
    *H(c->r[16] + 82) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = *W(c->r[16] + 96);
        c->r[5] = *W(c->r[16] + 104);
        ARG(0) = (uint32_t)((int32_t)ARG(0) >> 1);
        c->r[6] = *W(c->r[16] + 100);
        *W(c->r[16] + 96) = ARG(0);
        ARG(0) = (uint32_t)((int32_t)c->r[5] >> 1);
        c->r[5] = *W(c->r[16] + 108);
        *W(c->r[16] + 104) = ARG(0);
        ARG(0) = (uint32_t)((int32_t)c->r[6] >> 1);
        c->r[6] = *B(c->r[16] + 7);
        *W(c->r[16] + 100) = ARG(0);
        ARG(0) = (uint32_t)((int32_t)c->r[5] >> 1);
        *W(c->r[16] + 108) = ARG(0);
        ARG(0) = c->r[6] + 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; c->r[31] = 0x08919B68u; f_08861848(c);
    }
    frame_s0_out(c);
}

/* (fighter): 0x08861848 while 0x08929118 says so; else +7 one up, it lands (y +20 its floor +132, +73
 * cleared), x (+18) 0x60 past the x of 0x08821330's answer (0x120 when its +337 is set), 0x0887C614 and
 * 0x0886163C (fighter, 0x11) (s0 kept, 0x20 frame). */
SFA_FUNC(08924D78, f9118_land_by_1330_c614_163c_11) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08924D8Cu; f_08929118(c);
    if (c->r[2] != 0) { ARG(0) = c->r[16]; c->r[31] = 0x08924D9Cu; f_08861848(c); frame_s0_out(c); return; }
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = (uint32_t)S16(c->r[16] + 132);
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = c->r[5] << 16;
    *W(c->r[16] + 20) = ARG(0);
    *B(c->r[16] + 73) = 0;
    ARG(0) = c->r[16]; c->r[31] = 0x08924DC4u; f_08821330(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 337);
    ARG(0) = (uint32_t)S16(c->r[2] + 18);
    ARG(0) += c->r[5] != 0 ? 0x120 : 0x60;
    *H(c->r[16] + 18) = (uint16_t)ARG(0);
    ARG(0) = c->r[16]; c->r[31] = 0x08924DECu; f_0887C614(c);
    ARG(0) = c->r[16]; c->r[5] = 0x11; c->r[31] = 0x08924DF8u; f_0886163C(c);
    frame_s0_out(c);
}

/* (fighter): 0x08861848; then when bit 7 of its +75 is set, +7 one up, in the air (+73 = 1), +77
 * cleared and its speeds set (+100 0x40000, +108 -0x8000, +96 0xD0000 with +104 -0x2000 its way, +11)
 * (s0 kept, 0x20 frame). */
SFA_FUNC(089381BC, f1848_by_75_leap_d0000) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089381D0u; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 1;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 73) = 1;
        *B(c->r[16] + 77) = 0;
        ARG(0) = 0x40000;
        *W(c->r[16] + 100) = 0x40000;
        c->r[5] = 0xFFFF8000u;
        ARG(0) = *B(c->r[16] + 11);
        *W(c->r[16] + 108) = 0xFFFF8000u;
        if (ARG(0) != 0) {
            ARG(0) = 0xD0000;
            c->r[5] = 0xFFFFE000u;
        } else {
            ARG(0) = 0xFFF30000u;
            c->r[5] = 0x2000;
        }
        *W(c->r[16] + 96) = ARG(0);
        *W(c->r[16] + 104) = c->r[5];
    }
    frame_s0_out(c);
}

/* (obj): 0x08821044; then when it is above its owner's (+88) floor (+132), +5 one up, it stands on that
 * floor, +96 the x distance from the owner to the owner's owner (+92) >> shift and +100, +108 set; then
 * 0x088219B0 (s0 kept, 0x20 frame). Two copies. */
static void hop_to_owner_owner_at(Cpu *c, uint32_t v100, int shift, uint32_t v108, const uint32_t *b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = b[0]; f_08821044(c);
    ARG(0) = *W(c->r[16] + 88);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    c->r[6] = (uint32_t)S16(ARG(0) + 132);
    c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
    if (c->r[5] != 0) {
        c->r[5] = *B(c->r[16] + 5) + 1u;
        *B(c->r[16] + 5) = (uint8_t)c->r[5];
        c->r[5] = (uint32_t)S16(ARG(0) + 132);
        *H(c->r[16] + 20) = 0;
        *H(c->r[16] + 22) = (uint16_t)c->r[5];
        c->r[5] = *W(ARG(0) + 92);
        ARG(0) = *W(ARG(0) + 16);
        c->r[5] = *W(c->r[5] + 16);
        c->r[6] = v100;
        ARG(0) = c->r[5] - ARG(0);
        ARG(0) = (uint32_t)((int32_t)ARG(0) >> shift);
        *W(c->r[16] + 96) = ARG(0);
        ARG(0) = v108;
        *W(c->r[16] + 100) = c->r[6];
        *W(c->r[16] + 108) = ARG(0);
    }
    ARG(0) = c->r[16]; c->r[31] = b[1]; f_088219B0(c);
    frame_s0_out(c);
}
SFA_FUNC(0893B2C0, hop_to_owner_owner_a) {
    static const uint32_t b[2] = { 0x0893B2D4u, 0x0893B334u };
    hop_to_owner_owner_at(c, 0x40000, 7, 0xFFFF8000u, b);
}
SFA_FUNC(0893B344, hop_to_owner_owner_b) {
    static const uint32_t b[2] = { 0x0893B358u, 0x0893B3B8u };
    hop_to_owner_owner_at(c, 0x20000, 8, 0xFFFFC000u, b);
}

/* (fighter): 0x08861848; then when its +77 is set, +7 one up and a new object 0x08822D2C (fighter,
 * 0x1B, 0); when there is one, 0x089426E4 (obj, fighter), its +81 the fighter's, +255 = 5, +347
 * cleared, +112 = 0xFF and +78 = 0x16 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(0893EE24, f1848_if_77_spawn_1b_26e4) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0893EE3Cu; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 0x1B;
        c->r[6] = 0; c->r[31] = 0x0893EE64u; f_08822D2C(c);
        c->r[17] = c->r[2];
        ARG(0) = c->r[17];
        if (c->r[17] != 0) {
            c->r[5] = c->r[16]; c->r[31] = 0x0893EE78u; f_089426E4(c);
            ARG(0) = (uint32_t)S8(c->r[16] + 81);
            c->r[5] = 5;
            *B(c->r[17] + 81) = (uint8_t)ARG(0);
            *B(c->r[17] + 255) = 5;
            ARG(0) = 0xFF;
            *B(c->r[17] + 347) = 0;
            c->r[5] = 0x16;
            *H(c->r[17] + 112) = 0xFF;
            *B(c->r[17] + 78) = 0x16;
        }
    }
    tail_s0_s1(c);
}
