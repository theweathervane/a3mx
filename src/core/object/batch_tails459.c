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


void f_0893F1D0(Cpu *c); void f_0887C408(Cpu *c); void f_0882196C(Cpu *c); void f_0887E560(Cpu *c);
void f_0886B6A8(Cpu *c); void f_0886B68C(Cpu *c); void f_0887DD30(Cpu *c); void f_0886E3CC(Cpu *c);
void f_08822EAC(Cpu *c); void f_08837098(Cpu *c);

/* (fighter): 0x0893F1D0; once y (+22) is down to its floor (+132, as unsigned halves), +73 cleared, +7
 * one up, it stands on the floor, 0x0887C614, +82 its +194 and 0x088616EC (fighter, 0x21); before that
 * 0x08861848 and 0x0886DDCC (s0 kept, 0x20 frame). */
SFA_FUNC(0893F2FC, f1d0_land_c614_16ec_21) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0893F310u; f_0893F1D0(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    c->r[6] = ARG(0) & 0xFFFF;
    c->r[5] &= 0xFFFF;
    c->r[5] = (int32_t)c->r[6] < (int32_t)c->r[5];
    if (c->r[5] != 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x0893F374u; f_08861848(c);
        ARG(0) = c->r[16]; c->r[31] = 0x0893F37Cu; f_0886DDCC(c);
        frame_s0_out(c);
        return;
    }
    c->r[5] = *B(c->r[16] + 7);
    *B(c->r[16] + 73) = 0;
    c->r[5] += 1;
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    *H(c->r[16] + 20) = 0;
    ARG(0) = c->r[16]; c->r[31] = 0x0893F34Cu; f_0887C614(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[5] = c->r[16] + 0x52;
    *B(c->r[5]) = (uint8_t)ARG(0);
    ARG(0) = c->r[16];
    c->r[5] = 0x21; c->r[31] = 0x0893F364u; f_088616EC(c);
    frame_s0_out(c);
}

/* (obj): unless the byte at 0x092E1244 is set, +6 one up and 0x0882196C (obj, a script from 0x08A739BC):
 * its +16 after 0x0887C408 (owner, owner's +337, 0x212) when the owner (+88) is the word at 0x092E1298,
 * else its +20; then 0x088219B0 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(089424B8, script_by_owner_196c_19b0) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 0x092E1228u;
    c->r[5] = (uint32_t)S8(c->r[17] + 28);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = *B(c->r[16] + 6);
        c->r[5] = *W(c->r[16] + 88);
        ARG(0) += 1;
        *B(c->r[16] + 6) = (uint8_t)ARG(0);
        c->r[6] = *W(c->r[17] + 112);
        c->r[17] = 0x08A739BCu;
        ARG(0) = c->r[5];
        if (c->r[6] == ARG(0)) {
            c->r[5] = (uint32_t)S8(ARG(0) + 337);
            c->r[6] = 0x212; c->r[31] = 0x0894250Cu; f_0887C408(c);
            c->r[5] = *W(c->r[17] + 16);
            ARG(0) = c->r[16]; c->r[31] = 0x08942518u; f_0882196C(c);
        } else {
            c->r[5] = *W(c->r[17] + 20);
            ARG(0) = c->r[16]; c->r[31] = 0x0894252Cu; f_0882196C(c);
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08942534u; f_088219B0(c);
    tail_s0_s1(c);
}

/* (fighter): 0x08862004; when it says so, step 0x10, it lands (y +20 its floor +132, +73 cleared), the
 * byte at 0x092E124B = 0x3C + 8 * its +194, then 0x0887E560, 0x088616EC (fighter, 0x20), 0x0886B6A8
 * (fighter, 0x5C) and 0x0886B68C (fighter, 0x60); otherwise 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(08945ACC, f2004_land_e560_16ec_20) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08945AE0u; f_08862004(c);
    if (c->r[2] == 0) { ARG(0) = c->r[16]; c->r[31] = 0x08945AF0u; f_08861848(c); frame_s0_out(c); return; }
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = 0x10;
    *B(c->r[16] + 7) = 0x10;
    ARG(0) <<= 16;
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    *W(c->r[16] + 20) = ARG(0);
    ARG(0) = c->r[5] << 3;
    c->r[5] = 0x092E1228u;
    *B(c->r[16] + 73) = 0;
    ARG(0) += 0x3C;
    *B(c->r[5] + 35) = (uint8_t)ARG(0);
    ARG(0) = c->r[16]; c->r[31] = 0x08945B2Cu; f_0887E560(c);
    ARG(0) = c->r[16]; c->r[5] = 0x20; c->r[31] = 0x08945B38u; f_088616EC(c);
    ARG(0) = c->r[16]; c->r[5] = 0x5C; c->r[31] = 0x08945B44u; f_0886B6A8(c);
    ARG(0) = c->r[16]; c->r[5] = 0x60; c->r[31] = 0x08945B50u; f_0886B68C(c);
    frame_s0_out(c);
}

/* (fighter): 0x08861848 unless bit 7 of its +77 is set; then its +96 one up, every eighth time
 * 0x0887DD30 (fighter, 0xCF) and 0x0886E3CC (owner +92, 8, 4); its count at +82 one down and once it
 * runs below zero +7 one up (s0 kept, 0x20 frame). */
SFA_FUNC(08948B60, f1848_tick_96_dd30_count_82) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] >= 0) { ARG(0) = c->r[16]; c->r[31] = 0x08948B80u; f_08861848(c); }
    ARG(0) = *W(c->r[16] + 96) + 1;
    *W(c->r[16] + 96) = ARG(0);
    ARG(0) &= 7;
    int skip = ARG(0) != 0;
    ARG(0) = c->r[16];
    if (!skip) {
        c->r[5] = 0xCF; c->r[31] = 0x08948BA0u; f_0887DD30(c);
        ARG(0) = *W(c->r[16] + 92);
        c->r[5] = 8;
        c->r[6] = 4; c->r[31] = 0x08948BB0u; f_0886E3CC(c);
    }
    ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
    c->r[5] = ARG(0) << 16;
    *H(c->r[16] + 82) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = *B(c->r[16] + 7) + 1u;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
    }
    frame_s0_out(c);
}

/* (fighter): when bit 7 of its +75 is set, steps 1, 0, 0, 0, +1 = 1 and 0x0886163C (fighter, 0); else
 * when its +77 is set, +77 cleared and a new object 0x08822EAC (0x73, 4) with +1 cleared and the
 * fighter as its owner (+88), then 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(08952C68, by_75_reset_or_spawn_73) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) {
        ARG(0) = 1;
        *B(c->r[16] + 4) = 1;
        *B(c->r[16] + 5) = 0;
        *B(c->r[16] + 6) = 0;
        *B(c->r[16] + 7) = 0;
        *B(c->r[16] + 1) = 1;
        ARG(0) = c->r[16];
        c->r[5] = 0; c->r[31] = 0x08952CA4u; f_0886163C(c);
        frame_s0_out(c);
        return;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        *B(c->r[16] + 77) = 0;
        ARG(0) = 0x73;
        c->r[5] = 4; c->r[31] = 0x08952CC8u; f_08822EAC(c);
        ARG(0) = c->r[2];
        if (ARG(0) != 0) {
            *B(ARG(0) + 1) = 0;
            *W(ARG(0) + 88) = c->r[16];
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08952CE4u; f_08861848(c);
    frame_s0_out(c);
}

/* (fighter): +7 one up, +262 = 1, 0x0886CA2C (fighter, 8), 0x08837098, its speeds set (+96 0x40000,
 * +100 0x28000, +104 0, +108 -0xA000), +235 and +73 = 1 and 0x088616EC (fighter, 0x11) (s0, s1 kept,
 * 0x20 frame). */
SFA_FUNC(0895550C, start_ca2c_8_7098_leap_16ec_11) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[17];
    ARG(0) += 1;
    c->r[17] = 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 262) = 1;
    ARG(0) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[5] = 8; c->r[31] = 0x08955540u; f_0886CA2C(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08955548u; f_08837098(c);
    *W(c->r[16] + 96) = 0x40000;
    *W(c->r[16] + 100) = 0x28000;
    *W(c->r[16] + 104) = 0;
    ARG(0) = 0xFFFF6000u;
    *W(c->r[16] + 108) = 0xFFFF6000u;
    *B(c->r[16] + 235) = 1;
    *B(c->r[16] + 73) = 1;
    ARG(0) = c->r[16];
    c->r[5] = 0x11; c->r[31] = 0x08955580u; f_088616EC(c);
    tail_s0_s1(c);
}

void f_0887D144(Cpu *c); void f_0886D468(Cpu *c); void f_088370D8(Cpu *c); void f_0887684C(Cpu *c);
void f_08961448(Cpu *c); void f_08971D6C(Cpu *c); void f_08971DA8(Cpu *c);

/* (fighter): +7 one up, +696 and +260 cleared, +543 = 2, +83 = 12, 0x0887D144, 0x0886D468, 0x088370D8,
 * +100 (half) = (1 + +194) << 8 and 0x088616EC (fighter, 0x25 + +194) (s0 kept, 0x20 frame). */
SFA_FUNC(08959A90, start_d144_d468_70d8_16ec_25) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7) + 1u;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    c->r[5] = 2;
    *B(c->r[16] + 696) = 0;
    *B(c->r[16] + 543) = 2;
    ARG(0) = c->r[16] + 0x52;
    *B(c->r[16] + 260) = 0;
    c->r[5] = 0xC;
    ARG(0) += 1;
    *B(ARG(0)) = 0xC;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x08959AD4u; f_0887D144(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08959ADCu; f_0886D468(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08959AE4u; f_088370D8(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194) + 1;
    c->r[5] = c->r[16] + 0x64;
    ARG(0) <<= 8;
    *H(c->r[5]) = (uint16_t)ARG(0);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16];
    c->r[5] = (c->r[5] + 0x25) & 0xFFFF; c->r[31] = 0x08959B0Cu; f_088616EC(c);
    frame_s0_out(c);
}

/* (obj): while its owner (+88) is at step 8 (+6), it sits on the owner (x +18, y +22), +0 = 1 (2 when
 * the byte at the owner's script +296 +10 is clear) and 0x0887684C (obj, that byte); else +4 one up
 * (0x20 frame). */
SFA_FUNC(0895A8C8, follow_owner_684c_by_script) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 88);
    c->r[7] = *B(c->r[5] + 6);
    c->r[6] = 8;
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[7] != c->r[6]) {
        c->r[5] = *B(ARG(0) + 4) + 1u;
        *B(ARG(0) + 4) = (uint8_t)c->r[5];
        frame_out(c);
        return;
    }
    c->r[6] = (uint32_t)S16(c->r[5] + 18);
    *H(ARG(0) + 18) = (uint16_t)c->r[6];
    c->r[6] = (uint32_t)S16(c->r[5] + 22);
    *H(ARG(0) + 22) = (uint16_t)c->r[6];
    c->r[6] = *W(c->r[5] + 296);
    c->r[6] = *B(c->r[6] + 10);
    c->r[6] = c->r[6] != 0 ? 1 : 2;
    *B(ARG(0)) = (uint8_t)c->r[6];
    c->r[5] = *W(c->r[5] + 296);
    c->r[5] = *B(c->r[5] + 10);
    c->r[31] = 0x0895A92Cu; f_0887684C(c);
    frame_out(c);
}

/* (fighter): once it is falling (+100 below zero) down to its floor (+132), it stands on it, +196 one
 * up, +74 = 1, then 0x08861848 and 0x0886DDCC; before that 0x08961448, 0x08861848 while its +77 is
 * clear, and 0x0886DDCC (s0 kept, 0x20 frame). */
SFA_FUNC(0895E208, fall_land_196_or_1448) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 100);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
        if (c->r[5] == 0) {
            c->r[5] = (uint32_t)S8(c->r[16] + 196);
            *H(c->r[16] + 22) = (uint16_t)ARG(0);
            ARG(0) = c->r[5] + 1;
            *B(c->r[16] + 196) = (uint8_t)ARG(0);
            *H(c->r[16] + 20) = 0;
            *B(c->r[16] + 74) = 1;
            ARG(0) = c->r[16]; c->r[31] = 0x0895E258u; f_08861848(c);
            ARG(0) = c->r[16]; c->r[31] = 0x0895E260u; f_0886DDCC(c);
            frame_s0_out(c);
            return;
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0895E270u; f_08961448(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = 0x0895E284u; f_08861848(c); }
    ARG(0) = c->r[16]; c->r[31] = 0x0895E28Cu; f_0886DDCC(c);
    frame_s0_out(c);
}

/* (fighter): 0x08862004; once y (+22) is more than 0xB8 above its floor (+132), +7 one up, +543 = 2, y
 * set to the floor + 0x84, 0x0887D144, 0x0886D468, 0x088370D8 and 0x088616EC (fighter, 0x3D + 4 *
 * +194); before that 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(0895F460, f2004_high_d144_16ec_3d) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0895F474u; f_08862004(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    ARG(0) += 0xB8;
    c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (c->r[5] == 0) { ARG(0) = c->r[16]; c->r[31] = 0x0895F494u; f_08861848(c); frame_s0_out(c); return; }
    c->r[5] = *B(c->r[16] + 7);
    c->r[6] = 2;
    c->r[5] += 1;
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    ARG(0) -= 0x34;
    *B(c->r[16] + 543) = 2;
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    ARG(0) = c->r[16]; c->r[31] = 0x0895F4BCu; f_0887D144(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0895F4C4u; f_0886D468(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0895F4CCu; f_088370D8(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16];
    c->r[5] = ((c->r[5] << 2) + 0x3D) & 0xFFFF; c->r[31] = 0x0895F4E4u; f_088616EC(c);
    frame_s0_out(c);
}

/* (obj): while its +5 is clear, 0x08971D6C and, once y (+22) is down to its floor (+132, as unsigned
 * halves), it stands on it, +5 one up and 0x0882196C (obj, one of four scripts at 0x08A8CA04 by
 * 0x08821368 & 3); then 0x088219B0; always 0x088215C4 (s0 kept, 0x20 frame). */
SFA_FUNC(08970E68, d6c_land_196c_by_1368) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 5);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x08970E88u; f_08971D6C(c);
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        c->r[6] = ARG(0) & 0xFFFF;
        c->r[5] &= 0xFFFF;
        c->r[5] = (int32_t)c->r[6] < (int32_t)c->r[5];
        if (c->r[5] == 0) {
            c->r[5] = *B(c->r[16] + 5);
            *H(c->r[16] + 22) = (uint16_t)ARG(0);
            ARG(0) = c->r[5] + 1;
            *B(c->r[16] + 5) = (uint8_t)ARG(0);
            c->r[31] = 0x08970EB8u; f_08821368(c);
            ARG(0) = (c->r[2] & 3) << 2;
            c->r[5] = 0x08A8C90Cu;
            ARG(0) += c->r[5];
            c->r[5] = *W(ARG(0) + 248);
            ARG(0) = c->r[16]; c->r[31] = 0x08970ED8u; f_0882196C(c);
        }
        ARG(0) = c->r[16]; c->r[31] = 0x08970EE0u; f_088219B0(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08970EE8u; f_088215C4(c);
    frame_s0_out(c);
}

/* (obj): +4 one up, 0x08971DA8, +9 = 2, it sits on its owner (+88: x +18, y +22), +86 the owner's +337,
 * +164 the owner's, then 0x0882196C (obj, the script word at 0x08A8CB2C) (s0, s1 kept, 0x20 frame). */
SFA_FUNC(08971368, start_on_owner_196c_cb2c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 4);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(c->r[16] + 88);
    ARG(0) += 1;
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x08971394u; f_08971DA8(c);
    *B(c->r[16] + 9) = 2;
    ARG(0) = (uint32_t)S16(c->r[17] + 18);
    *H(c->r[16] + 18) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)S16(c->r[17] + 22);
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)S8(c->r[17] + 337);
    *H(c->r[16] + 86) = (uint16_t)ARG(0);
    ARG(0) = *W(c->r[17] + 164);
    c->r[5] = 0x08A90000u;
    *W(c->r[16] + 164) = ARG(0);
    ARG(0) = c->r[5] - 0x36F4;
    c->r[5] = *W(ARG(0) + 544);
    ARG(0) = c->r[16]; c->r[31] = 0x089713D8u; f_0882196C(c);
    tail_s0_s1(c);
}

void f_08987440(Cpu *c); void f_088231C8(Cpu *c);

/* (obj): two new objects 0x08822EAC (0x27, 1) and (0x27, 2), each owned by obj (+88) with its +78, +86
 * and +164; the second only when the first was made (s0 kept, 0x20 frame). */
SFA_FUNC(08971BE8, spawn_27_pair_from_owner) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 0x27;
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 1; c->r[31] = 0x08971C04u; f_08822EAC(c);
    ARG(0) = c->r[2];
    c->r[6] = ARG(0);
    if (ARG(0) != 0) {
        *W(c->r[6] + 88) = c->r[16];
        ARG(0) = (uint32_t)S8(c->r[16] + 78);
        *B(c->r[6] + 78) = (uint8_t)ARG(0);
        c->r[5] = *H(c->r[16] + 86);
        ARG(0) = 0x27;
        *H(c->r[6] + 86) = (uint16_t)c->r[5];
        c->r[7] = *W(c->r[16] + 164);
        c->r[5] = 2;
        *W(c->r[6] + 164) = c->r[7]; c->r[31] = 0x08971C38u; f_08822EAC(c);
        ARG(0) = c->r[2];
        if (ARG(0) != 0) {
            *W(ARG(0) + 88) = c->r[16];
            c->r[5] = (uint32_t)S8(c->r[16] + 78);
            *B(ARG(0) + 78) = (uint8_t)c->r[5];
            c->r[5] = *H(c->r[16] + 86);
            *H(ARG(0) + 86) = (uint16_t)c->r[5];
            c->r[5] = *W(c->r[16] + 164);
            *W(ARG(0) + 164) = c->r[5];
        }
    }
    frame_s0_out(c);
}

/* (fighter): x (+16) by +96 unless its +77 is set; when its +123 is set, step 5, it stands on its floor
 * (+132), +73 cleared and 0x08861674 (fighter, 0x1F); else 0x08864740 when bit 7 of its +75 is set,
 * otherwise 0x08861848 (0x20 frame). */
SFA_FUNC(08973034, slide_unless_77_by_123_1674_1f) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] == 0) {
        c->r[5] = *W(ARG(0) + 16);
        c->r[6] = *W(ARG(0) + 96);
        c->r[5] += c->r[6];
        *W(ARG(0) + 16) = c->r[5];
    }
    c->r[5] = (uint32_t)S8(ARG(0) + 123);
    int clear = c->r[5] == 0;
    c->r[5] = 5;
    if (!clear) {
        c->r[6] = (uint32_t)S16(ARG(0) + 132);
        *B(ARG(0) + 7) = 5;
        *B(ARG(0) + 73) = 0;
        *H(ARG(0) + 22) = (uint16_t)c->r[6];
        *H(ARG(0) + 20) = 0;
        c->r[5] = 0x1F; c->r[31] = 0x08973080u; f_08861674(c);
        frame_out(c);
        return;
    }
    c->r[5] = (uint32_t)S8(ARG(0) + 75) & 0x80;
    if (c->r[5] == 0) { c->r[31] = 0x089730A4u; f_08861848(c); }
    else { c->r[31] = 0x089730B8u; f_08864740(c); }
    frame_out(c);
}

/* (fighter): y (+20) down by 0x2F000 and 0x08862004; when it says so it stands on its floor (+132), +73
 * cleared, 0x0887C614 and 0x0886469C; otherwise 0x08861848 and, when its +77 is set, +77 cleared and
 * turned round (+11) (s0 kept, 0x20 frame). */
SFA_FUNC(08975040, sink_2004_land_469c_or_turn) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *W(c->r[16] + 20);
    c->r[5] = 0x2F000;
    ARG(0) -= c->r[5];
    *W(c->r[16] + 20) = ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x0897506Cu; f_08862004(c);
    if (c->r[2] != 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        *B(c->r[16] + 73) = 0;
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        *H(c->r[16] + 20) = 0;
        ARG(0) = c->r[16]; c->r[31] = 0x0897508Cu; f_0887C614(c);
        ARG(0) = c->r[16]; c->r[31] = 0x08975094u; f_0886469C(c);
        frame_s0_out(c);
        return;
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089750A4u; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 11);
        *B(c->r[16] + 77) = 0;
        ARG(0) ^= 1;
        *B(c->r[16] + 11) = (uint8_t)ARG(0);
    }
    frame_s0_out(c);
}

/* (obj): while its +127 matches its owner's (+88) +338, its count at +82 one down; once bit 7 of the
 * count shows (it ran out), +82 cleared and +4 one up when bit 7 of its +75 is set, else 0x088219B0 and
 * 0x08821424; when they differ +4 one up (s0 kept, 0x20 frame). */
SFA_FUNC(08981970, count_82_by_owner_338) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 88);
    c->r[6] = (uint32_t)S8(ARG(0) + 127);
    c->r[5] = (uint32_t)S8(c->r[5] + 338);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[6] != c->r[5]) {
        ARG(0) = *B(c->r[16] + 4) + 1u;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
        frame_s0_out(c);
        return;
    }
    ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
    *H(c->r[16] + 82) = (uint16_t)ARG(0);
    ARG(0) &= 0x80;
    if (ARG(0) != 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 75) & 0x80;
        *H(c->r[16] + 82) = 0;
        if (ARG(0) != 0) {
            ARG(0) = *B(c->r[16] + 4) + 1u;
            *B(c->r[16] + 4) = (uint8_t)ARG(0);
        } else {
            ARG(0) = c->r[16]; c->r[31] = 0x089819D0u; f_088219B0(c);
            ARG(0) = c->r[16]; c->r[31] = 0x089819D8u; f_08821424(c);
        }
    }
    frame_s0_out(c);
}

/* (fighter): 0x08987440; once it is falling (+100 below zero) down to its floor (+132), +7 one up, it
 * stands on it, +262 and +73 cleared, 0x0887C614 and 0x088616EC (fighter, 0x34 + +194); before that
 * 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(089868A8, f7440_land_c614_16ec_34) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089868BCu; f_08987440(c);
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
            *B(c->r[16] + 262) = 0;
            *B(c->r[16] + 73) = 0;
            ARG(0) = 0;
            *H(c->r[16] + 20) = 0;
            ARG(0) = c->r[16]; c->r[31] = 0x08986908u; f_0887C614(c);
            c->r[5] = (uint32_t)S8(c->r[16] + 194);
            ARG(0) = c->r[16];
            c->r[5] += 0x34; c->r[31] = 0x08986918u; f_088616EC(c);
            frame_s0_out(c);
            return;
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08986928u; f_08861848(c);
    frame_s0_out(c);
}

/* (fighter): for its two linked objects (+40, +44), +0x66 = 8 and 0x20, each one's word 0 passed to
 * 0x088231C8 unless the matching flag at +0x33D, +0x33C is set; then both flags = 1 (s0, s1 kept, 0x20
 * frame). */
SFA_FUNC(08988CCC, links_40_44_31c8_once) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *W(c->r[16] + 40);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = c->r[16] + 0x33C;
    if (ARG(0) != 0) {
        c->r[5] = 8;
        ARG(0) += 0x60;
        *B(ARG(0) + 6) = 8;
        c->r[5] = (uint32_t)S8(c->r[17] + 1);
        if (c->r[5] == 0) {
            ARG(0) = *W(ARG(0)); c->r[31] = 0x08988D0Cu; f_088231C8(c);
        }
        ARG(0) = *W(c->r[16] + 44);
        int none = ARG(0) == 0;
        c->r[5] = 0x20;
        if (!none) {
            ARG(0) += 0x60;
            *B(ARG(0) + 6) = 0x20;
            c->r[5] = (uint32_t)S8(c->r[17]);
            if (c->r[5] == 0) {
                ARG(0) = *W(ARG(0)); c->r[31] = 0x08988D34u; f_088231C8(c);
            }
        }
    }
    ARG(0) = 1;
    *B(c->r[17]) = 1;
    *B(c->r[17] + 1) = 1;
    tail_s0_s1(c);
}

void f_0899B32C(Cpu *c); void f_0886E294(Cpu *c); void f_0887FD2C(Cpu *c);

/* (fighter): +82 the byte for its +194 at 0x08A9673C, +96 and +104 the pair of words for it at
 * 0x08A96740 (its way, +11), then 0x088616EC (fighter, 0x58) (0x20 frame). */
SFA_FUNC(08990690, dash_by_194_16ec_58) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 194);
    c->r[6] = c->r[5] + 0x08A9673Cu;
    c->r[6] = (uint32_t)S8(c->r[6]);
    c->r[5] <<= 1;
    *H(ARG(0) + 82) = (uint16_t)c->r[6];
    c->r[6] = c->r[5] << 2;
    c->r[5] = 0x08A96740u;
    c->r[7] = *B(ARG(0) + 11);
    c->r[6] += c->r[5];
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = *W(c->r[6]);
    if (c->r[7] != 0) {
        *W(ARG(0) + 96) = c->r[5];
        c->r[5] = *W(c->r[6] + 4);
        *W(ARG(0) + 104) = c->r[5];
    } else {
        c->r[5] = 0 - c->r[5];
        *W(ARG(0) + 96) = c->r[5];
        c->r[5] = 0 - *W(c->r[6] + 4);
        *W(ARG(0) + 104) = c->r[5];
    }
    c->r[5] = 0x58; c->r[31] = 0x08990704u; f_088616EC(c);
    frame_out(c);
}

/* (fighter): 0x08861848; then when bit 7 of its +77 is set, +77 cleared, +7 one up, its speeds set
 * (+96 0x13000, +100 0x80000, +104 0, +108 -0xB000), 0x0886DDCC and 0x0886B144 (fighter, 0x4B); else
 * 0x0886DDCC (s0 kept, 0x20 frame). Two copies. */
static void f1848_by_77_hop_ddcc_b144_4b_at(Cpu *c, const uint32_t *b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = b[0]; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77) & 0x80;
    if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = b[3]; f_0886DDCC(c); frame_s0_out(c); return; }
    ARG(0) = *B(c->r[16] + 7);
    *B(c->r[16] + 77) = 0;
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *W(c->r[16] + 96) = 0x13000;
    *W(c->r[16] + 100) = 0x80000;
    *W(c->r[16] + 104) = 0;
    ARG(0) = 0xFFFF5000u;
    *W(c->r[16] + 108) = 0xFFFF5000u;
    ARG(0) = c->r[16]; c->r[31] = b[1]; f_0886DDCC(c);
    ARG(0) = c->r[16]; c->r[5] = 0x4B; c->r[31] = b[2]; f_0886B144(c);
    frame_s0_out(c);
}
SFA_FUNC(08992360, f1848_by_77_hop_ddcc_b144_4b_a) {
    static const uint32_t b[4] = { 0x08992374u, 0x089923C0u, 0x089923CCu, 0x089923DCu };
    f1848_by_77_hop_ddcc_b144_4b_at(c, b);
}
SFA_FUNC(089986B0, f1848_by_77_hop_ddcc_b144_4b_b) {
    static const uint32_t b[4] = { 0x089986C4u, 0x08998710u, 0x0899871Cu, 0x0899872Cu };
    f1848_by_77_hop_ddcc_b144_4b_at(c, b);
}

/* (fighter): 0x0899B32C (fighter, 1) while its +386 is set; else steps 1, 0, 7, 0, +236 = 2, facing
 * (+11) from +697, +235 = 1, +696 and +127 cleared, +573 = 0x1C, +777 = 1, its owner's (+92) +127 =
 * 0x18 and 0x088616EC (fighter, 5) (0x20 frame). */
SFA_FUNC(0899B2A4, by_386_b32c_or_start_16ec_5) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 386);
    *W(c->r[29] + 16) = c->r[31];
    int clear = c->r[5] == 0;
    c->r[5] = 1;
    if (!clear) { c->r[31] = 0x0899B2C0u; f_0899B32C(c); frame_out(c); return; }
    c->r[6] = 7;
    *B(ARG(0) + 4) = 1;
    *B(ARG(0) + 6) = 7;
    *B(ARG(0) + 7) = 0;
    *B(ARG(0) + 5) = 0;
    c->r[5] = 2;
    c->r[6] = (uint32_t)S8(ARG(0) + 697);
    *B(ARG(0) + 236) = 2;
    c->r[5] = 1;
    *B(ARG(0) + 11) = (uint8_t)c->r[6];
    *B(ARG(0) + 235) = 1;
    *B(ARG(0) + 696) = 0;
    c->r[6] = 0x1C;
    *B(ARG(0) + 127) = 0;
    *B(ARG(0) + 573) = 0x1C;
    *B(ARG(0) + 777) = 1;
    c->r[5] = *W(ARG(0) + 92);
    c->r[6] = 0x18;
    *B(c->r[5] + 127) = 0x18;
    c->r[5] = 5; c->r[31] = 0x0899B320u; f_088616EC(c);
    frame_out(c);
}

/* (fighter): 0x08861848; then when its +77 is set, +7 one up, its speeds set (+96 0xC0000 and +104 0
 * its way, +11; +100 0x60000, +108 -0x4000) and in the air (+73 = 1) (s0 kept, 0x20 frame). */
SFA_FUNC(0899E11C, f1848_if_77_leap_c0000) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0899E130u; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 0xC0000;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *W(c->r[16] + 96) = 0xC0000;
        *W(c->r[16] + 104) = 0;
        ARG(0) = 0x60000;
        *W(c->r[16] + 100) = 0x60000;
        c->r[5] = 0xFFFFC000u;
        ARG(0) = *B(c->r[16] + 11);
        *W(c->r[16] + 108) = 0xFFFFC000u;
        if (ARG(0) == 0) {
            ARG(0) = *W(c->r[16] + 96);
            c->r[5] = *W(c->r[16] + 104);
            ARG(0) = 0 - ARG(0);
            *W(c->r[16] + 96) = ARG(0);
            ARG(0) = 0 - c->r[5];
            *W(c->r[16] + 104) = ARG(0);
        }
        ARG(0) = 1;
        *B(c->r[16] + 73) = 1;
    }
    frame_s0_out(c);
}

/* (fighter): when its +76 is 2, +76 and +237 cleared and +573 the byte at 0x08A9C0E4 for its +194 (for
 * 0x0886E294's answer when its +81 is set); then when +76 is 1, +76 cleared and 0x0887FD2C (fighter,
 * -0x14, 0x10) (s0 kept, 0x20 frame). */
SFA_FUNC(089A105C, by_76_573_by_c0e4_or_fd2c) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 76);
    c->r[6] = 2;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == c->r[6]) {
        *B(c->r[16] + 76) = 0;
        *B(c->r[16] + 237) = 0;
        ARG(0) = c->r[16]; c->r[31] = 0x089A1088u; f_0886E294(c);
        c->r[5] = (uint32_t)S8(c->r[16] + 81);
        ARG(0) = c->r[2];
        if (c->r[5] == 0) ARG(0) = (uint32_t)S8(c->r[16] + 194);
        c->r[5] = 0x08A9C0E4u;
        ARG(0) += c->r[5];
        ARG(0) = (uint32_t)S8(ARG(0));
        *B(c->r[16] + 573) = (uint8_t)ARG(0);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 76);
    c->r[5] = 1;
    if (ARG(0) == c->r[5]) {
        *B(c->r[16] + 76) = 0;
        ARG(0) = c->r[16];
        c->r[5] = 0xFFFFFFECu;
        c->r[6] = 0x10; c->r[31] = 0x089A10D0u; f_0887FD2C(c);
    }
    frame_s0_out(c);
}

void f_088D35D0(Cpu *c); void f_088D36D0(Cpu *c);

/* (fighter): y (+20) by +100 and +100 by +108; once it is down to its floor (+132), 0x0887C614, +73,
 * +262, +235 cleared, y (+22) the floor and 0x0886469C; before that 0x08861848 while its +77 is clear
 * (s0 kept, 0x20 frame). */
SFA_FUNC(089AB670, fall_land_c614_469c) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 20);
    c->r[6] = *W(ARG(0) + 100);
    c->r[7] = *W(ARG(0) + 108);
    c->r[5] += c->r[6];
    *W(ARG(0) + 20) = c->r[5];
    c->r[5] = c->r[6] + c->r[7];
    c->r[6] = (uint32_t)S16(ARG(0) + 132);
    c->r[7] = (uint32_t)S16(ARG(0) + 22);
    *W(ARG(0) + 100) = c->r[5];
    c->r[5] = (int32_t)c->r[6] < (int32_t)c->r[7];
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 77);
        if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = 0x089AB6C0u; f_08861848(c); }
        frame_s0_out(c);
        return;
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089AB6D0u; f_0887C614(c);
    *B(c->r[16] + 73) = 0;
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    *B(c->r[16] + 262) = 0;
    *B(c->r[16] + 235) = 0;
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    ARG(0) = c->r[16]; c->r[31] = 0x089AB6ECu; f_0886469C(c);
    frame_s0_out(c);
}

/* (owner, obj): the obj takes the owner's +122, +121, +80, +14, +11, +12, +13, +38, x (+16) and y
 * (+20), +346 its +194, +347, +255 and +112 cleared and the owner as its own (+88); the owner's +228 the
 * obj and its +536 one up (leaf). */
SFA_FUNC(089AB8F4, link_obj_to_owner_228) {
    c->r[6] = (uint32_t)S8(ARG(0) + 122);
    *B(c->r[5] + 122) = (uint8_t)c->r[6];
    c->r[6] = (uint32_t)S8(ARG(0) + 121);
    *B(c->r[5] + 121) = (uint8_t)c->r[6];
    c->r[6] = (uint32_t)S8(ARG(0) + 194);
    *B(c->r[5] + 346) = (uint8_t)c->r[6];
    c->r[6] = (uint32_t)S8(ARG(0) + 80);
    *B(c->r[5] + 347) = 0;
    *B(c->r[5] + 80) = (uint8_t)c->r[6];
    *B(c->r[5] + 255) = 0;
    c->r[6] = *B(ARG(0) + 14);
    *B(c->r[5] + 14) = (uint8_t)c->r[6];
    c->r[6] = *B(ARG(0) + 11);
    *B(c->r[5] + 11) = (uint8_t)c->r[6];
    c->r[6] = (uint32_t)S8(ARG(0) + 12);
    *B(c->r[5] + 12) = (uint8_t)c->r[6];
    c->r[6] = *B(ARG(0) + 13);
    *B(c->r[5] + 13) = (uint8_t)c->r[6];
    c->r[6] = (uint32_t)S16(ARG(0) + 38);
    *H(c->r[5] + 38) = (uint16_t)c->r[6];
    c->r[6] = *W(ARG(0) + 16);
    *W(c->r[5] + 16) = c->r[6];
    c->r[6] = *W(ARG(0) + 20);
    *H(c->r[5] + 112) = 0;
    *W(c->r[5] + 20) = c->r[6];
    *W(c->r[5] + 88) = ARG(0);
    c->r[6] = *B(ARG(0) + 536);
    *W(ARG(0) + 228) = c->r[5];
    c->r[5] = c->r[6] + 1;
    *B(ARG(0) + 536) = (uint8_t)c->r[5];
}

/* (fighter): y (+20) by +100 and +100 by +108; once it is down to its floor (+132), step 6, y (+22) the
 * floor, +235 and +73 cleared, 0x0887C614 and 0x08861848; before that 0x08861848 only while its +77 is
 * clear (s0 kept, 0x20 frame). The same as 0x088F4670. */
SFA_FUNC(089AC8E4, fall_land_c614_c) {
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
        if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = 0x089AC938u; f_08861848(c); }
        frame_s0_out(c);
        return;
    }
    *B(c->r[16] + 7) = 6;
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    *B(c->r[16] + 235) = 0;
    *B(c->r[16] + 73) = 0;
    ARG(0) = c->r[16]; c->r[31] = 0x089AC958u; f_0887C614(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089AC960u; f_08861848(c);
    frame_s0_out(c);
}

/* (fighter): 0x08861848; then when its +77 is set, +7 one up, its owner's (+92) +698 = 1, 0x0886B144
 * (fighter, 0x5F), its speeds set (+96 0x28000, +104 0, +100 0x70000, +108 -0x5400) and in the air
 * (+73 = 1); then 0x0886DDCC (s0, s1 kept, 0x20 frame). The same as 0x088FB264. */
SFA_FUNC(089AE5EC, f1848_if_77_b144_5f_leap_ddcc_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089AE604u; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = *W(c->r[16] + 92);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        c->r[17] = 1;
        *B(c->r[5] + 698) = 1;
        ARG(0) = c->r[16];
        c->r[5] = 0x5F; c->r[31] = 0x089AE634u; f_0886B144(c);
        ARG(0) = 0x28000;
        *W(c->r[16] + 96) = 0x28000;
        *W(c->r[16] + 104) = 0;
        ARG(0) = 0x70000;
        c->r[5] = 0xFFFFAC00u;
        *W(c->r[16] + 100) = 0x70000;
        *W(c->r[16] + 108) = 0xFFFFAC00u;
        *B(c->r[16] + 73) = (uint8_t)c->r[17];
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089AE660u; f_0886DDCC(c);
    tail_s0_s1(c);
}

/* (fighter): +6 one up, +82 = 0x3C, +692 picked from 0x08AA2CC0 by 0x08821368 & 0xF when it is clear,
 * then 0x0886163C (fighter, the byte for +692 at 0x08AA2CD0) (s0 kept, 0x20 frame). */
SFA_FUNC(089AEFF4, pick_692_by_2cc0_163c_by_2cd0) {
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
        c->r[31] = 0x089AF028u; f_08821368(c);
        c->r[5] = 0x08AA2CC0u;
        ARG(0) = (c->r[2] & 0xF) + c->r[5];
        ARG(0) = (uint32_t)S8(ARG(0));
        *B(c->r[16] + 692) = (uint8_t)ARG(0);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 692) + 0x08AA2CD0u;
    c->r[5] = (uint32_t)S8(ARG(0));
    ARG(0) = c->r[16];
    c->r[5] &= 0xFFFF; c->r[31] = 0x089AF068u; f_0886163C(c);
    frame_s0_out(c);
}

/* (fighter): 0x088D3EC0 and 0x08862004; when its +238 is clear, steps 1, 0, 3, 1; else when 0x088D35D0
 * answers 1, step 0xE, +73 cleared, 0x088D36D0 and 0x0886163C (fighter, 0x11) (s0 kept, 0x20 frame). */
SFA_FUNC(089BB654, f3ec0_2004_by_238_35d0_36d0) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089BB668u; f_088D3EC0(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089BB670u; f_08862004(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 238);
    int clear = ARG(0) == 0;
    ARG(0) = 1;
    if (clear) {
        *B(c->r[16] + 4) = 1;
        c->r[5] = 3;
        *B(c->r[16] + 5) = 0;
        *B(c->r[16] + 6) = 3;
        *B(c->r[16] + 7) = 1;
        frame_s0_out(c);
        return;
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089BB684u; f_088D35D0(c);
    int one = c->r[2] == 1;
    ARG(0) = 0xE;
    if (!one) { frame_s0_out(c); return; }
    *B(c->r[16] + 7) = 0xE;
    *B(c->r[16] + 73) = 0;
    ARG(0) = c->r[16]; c->r[31] = 0x089BB6D0u; f_088D36D0(c);
    ARG(0) = c->r[16]; c->r[5] = 0x11; c->r[31] = 0x089BB6DCu; f_0886163C(c);
    frame_s0_out(c);
}

void f_088D3A64(Cpu *c); void f_0886BB1C(Cpu *c);

/* (fighter): 0x088D3EC0; then unless its +77 is set, 0x088D31AC and its count at +82 one down; at zero
 * +7 one up, +104 = -0x4000 its way (+11) and 0x088616EC (fighter, 0x2E + +194) (s0 kept, 0x20
 * frame). */
SFA_FUNC(089BC958, f3ec0_31ac_count_82_16ec_2e) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089BC96Cu; f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x089BC980u; f_088D31AC(c);
        ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
        c->r[5] = ARG(0) << 16;
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
        ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
        if (ARG(0) == 0) {
            ARG(0) = *B(c->r[16] + 7);
            c->r[5] = 0xFFFFC000u;
            ARG(0) += 1;
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            ARG(0) = *B(c->r[16] + 11);
            *W(c->r[16] + 104) = 0xFFFFC000u;
            if (ARG(0) == 0) {
                ARG(0) = 0 - *W(c->r[16] + 104);
                *W(c->r[16] + 104) = ARG(0);
            }
            c->r[5] = (uint32_t)S8(c->r[16] + 194);
            ARG(0) = c->r[16];
            c->r[5] += 0x2E; c->r[31] = 0x089BC9D4u; f_088616EC(c);
        }
    }
    frame_s0_out(c);
}

/* The end of a routine with s0, s1 kept in a 0x20 frame (s0 a fighter, s1 a step): +77 = 3, +108 =
 * -0x10000, y (+20) up by 0x90000 and +100 = 0x80000; then x (+18) moved by s1 its way (+11), and when
 * bit 7 of its +75 is set 0x0886163C (fighter, 0x36) and +7 one up. */
SFA_FUNC(089BF5B0, tail_77_3_rise_step_163c_36) {
    ARG(0) = 3;
    c->r[5] = *W(c->r[16] + 20);
    *B(c->r[16] + 77) = 3;
    ARG(0) = 0xFFFF0000u;
    *W(c->r[16] + 108) = 0xFFFF0000u;
    ARG(0) = c->r[5] + 0x90000;
    *W(c->r[16] + 20) = ARG(0);
    ARG(0) = 0x80000;
    *W(c->r[16] + 100) = 0x80000;
    ARG(0) = *B(c->r[16] + 11);
    int way = ARG(0) != 0;
    ARG(0) = 0 - c->r[17];
    if (!way) {
        c->r[17] = ARG(0) << 16;
        c->r[17] = (uint32_t)((int32_t)c->r[17] >> 16);
    }
    ARG(0) = (uint32_t)S16(c->r[16] + 18) + c->r[17];
    *H(c->r[16] + 18) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    int clear = (int32_t)ARG(0) >= 0;
    ARG(0) = c->r[16];
    if (!clear) {
        c->r[5] = 0x36; c->r[31] = 0x089BF634u; f_0886163C(c);
        ARG(0) = *B(c->r[16] + 7) + 1u;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
    }
    tail_s0_s1(c);
}

/* (fighter): 0x088D3EC0; 0x0886469C when bit 7 of its +75 is set; else unless its +251 is set, a
 * pending +123 cleared with +643 = 6; then unless its +373 is set, when 0x0886BB1C says so +7 cleared
 * and +567 = -1 (s0 kept, 0x20 frame). */
SFA_FUNC(089C0024, f3ec0_by_75_123_643_bb1c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089C0038u; f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) { ARG(0) = c->r[16]; c->r[31] = 0x089C0060u; f_0886469C(c); frame_s0_out(c); return; }
    ARG(0) = (uint32_t)S8(c->r[16] + 251);
    if (ARG(0) == 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 123);
        int none = ARG(0) == 0;
        ARG(0) = 6;
        if (!none) {
            *B(c->r[16] + 123) = 0;
            *B(c->r[16] + 643) = 6;
        }
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 373);
    if (ARG(0) == 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x089C0094u; f_0886BB1C(c);
        int no = c->r[2] == 0;
        ARG(0) = 0xFFFFFFFFu;
        if (!no) {
            *B(c->r[16] + 7) = 0;
            *B(c->r[16] + 567) = 0xFF;
        }
    }
    frame_s0_out(c);
}

/* (fighter): 0x088D3EC0; then unless its +77 is set, +7 one up, in the air (+73 = 1) and its speeds set
 * (+96 0x10000 and +104 0 its way, +11; +100 0x38000, +108 -0x6000) (s0 kept, 0x20 frame). */
SFA_FUNC(089C01E8, f3ec0_unless_77_hop_10000) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089C01FCu; f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 1;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 73) = 1;
        *W(c->r[16] + 96) = 0x10000;
        *W(c->r[16] + 104) = 0;
        *W(c->r[16] + 100) = 0x38000;
        c->r[5] = 0xFFFFA000u;
        ARG(0) = *B(c->r[16] + 11);
        *W(c->r[16] + 108) = 0xFFFFA000u;
        if (ARG(0) == 0) {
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

/* The end of a routine with s0 kept in a 0x20 frame (s0 a fighter, a0 a kind): kinds 0, 1: with bit 1
 * of its +290, step 2 and 0x088D3A64 (s0, 0x21), else 0x088D3A64 (s0, 0x10) and one time in two
 * 0x088D2E04 (s0, 10); kind 2: 0x088D3A64 (s0, 0x11) and one time in two 0x088D2E04 (s0, 0x1A). */
SFA_FUNC(089C6AF4, tail_3a64_by_kind_290_2e04) {
    c->r[5] = (int32_t)ARG(0) < 2;
    int low = c->r[5] != 0;
    ARG(0) = (int32_t)ARG(0) < 3;
    if (low) {
        ARG(0) = *H(c->r[16] + 290) & 2;
        int set = ARG(0) != 0;
        ARG(0) = c->r[16];
        if (set) {
            *B(c->r[16] + 7) = 2;
            ARG(0) = c->r[16];
            c->r[5] = 0x21; c->r[31] = 0x089C6B64u; f_088D3A64(c);
            frame_s0_out(c);
            return;
        }
        c->r[5] = 0x10; c->r[31] = 0x089C6B74u; f_088D3A64(c);
        c->r[31] = 0x089C6B7Cu; f_08821368(c);
        ARG(0) = c->r[2] & 1;
        int skip = ARG(0) != 0;
        ARG(0) = c->r[16];
        if (!skip) { c->r[5] = 0xA; c->r[31] = 0x089C6B90u; f_088D2E04(c); }
        frame_s0_out(c);
        return;
    }
    int two = ARG(0) != 0;
    ARG(0) = c->r[16];
    if (two) {
        c->r[5] = 0x11; c->r[31] = 0x089C6BA0u; f_088D3A64(c);
        c->r[31] = 0x089C6BA8u; f_08821368(c);
        ARG(0) = c->r[2] & 1;
        int skip = ARG(0) != 0;
        ARG(0) = c->r[16];
        if (!skip) { c->r[5] = 0x1A; c->r[31] = 0x089C6BBCu; f_088D2E04(c); }
    }
    frame_s0_out(c);
}

/* (obj): while bit 0 of its +78 is set and it moves (+96 or +104 set), x (+18) steps toward +112 (by the
 * sign of +96); v0 = 0 until it gets there, then x = +112 and the bit cleared (also when it does not
 * move); v0 = 1 (leaf). */
SFA_FUNC(089CF024, move_x_to_112_bit78) {
    c->r[8] = (uint32_t)S8(ARG(0) + 78);
    c->r[5] = c->r[8] & 1;
    if (c->r[5] == 0) { c->r[2] = 1; return; }
    c->r[5] = *W(ARG(0) + 96);
    c->r[6] = *W(ARG(0) + 104);
    c->r[6] = c->r[5] | c->r[6];
    if (c->r[6] != 0) {
        c->r[7] = (uint32_t)S16(ARG(0) + 18);
        c->r[6] = (uint32_t)S16(ARG(0) + 112);
        c->r[9] = c->r[5];
        c->r[5] = c->r[6];
        if ((int32_t)c->r[9] < 0) {
            c->r[5] = 0 - c->r[7];
            c->r[7] = c->r[5] << 16;
            c->r[5] = 0 - c->r[6];
            c->r[5] <<= 16;
            c->r[7] = (uint32_t)((int32_t)c->r[7] >> 16);
            c->r[5] = (uint32_t)((int32_t)c->r[5] >> 16);
        }
        c->r[5] = (int32_t)c->r[7] < (int32_t)c->r[5];
        if (c->r[5] != 0) { c->r[2] = 0; return; }
        *H(ARG(0) + 18) = (uint16_t)c->r[6];
    }
    c->r[5] = 0xFFFFFFFEu;
    c->r[5] = c->r[8] & c->r[5];
    *B(ARG(0) + 78) = (uint8_t)c->r[5];
    c->r[2] = 1;
}

void f_088D5E7C(Cpu *c); void f_08823338(Cpu *c); void f_0880A6CC(Cpu *c); void f_08837690(Cpu *c);
void f_08887AFC(Cpu *c);

/* (obj): 0x08821044; once y (+22) is down to its floor (+132, as unsigned halves), +5 one up, +82 =
 * 0x40 and 0x089D8C40 (obj, 0x2B, or 0x26 when its +73 is 0x1E); before that 0x08821AA8; then
 * 0x088215C4 (s0 kept, 0x20 frame). */
SFA_FUNC(089D0C5C, f1044_land_8c40_2b_or_26) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089D0C70u; f_08821044(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132) & 0xFFFF;
    c->r[5] = (uint32_t)S16(c->r[16] + 22) & 0xFFFF;
    ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (ARG(0) != 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x089D0CD0u; f_08821AA8(c);
    } else {
        ARG(0) = *B(c->r[16] + 5);
        c->r[5] = 0x40;
        ARG(0) += 1;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
        *H(c->r[16] + 82) = 0x40;
        c->r[5] = (uint32_t)S8(c->r[16] + 73);
        ARG(0) = 0x2B;
        c->r[6] = 0x1E;
        if (c->r[5] == c->r[6]) ARG(0) = 0x26;
        c->r[5] = ARG(0);
        ARG(0) = c->r[16]; c->r[31] = 0x089D0CC0u; f_089D8C40(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089D0CD8u; f_088215C4(c);
    frame_s0_out(c);
}

/* (obj, rec): once the rec's +2 reaches the obj's +120, +5 one up, +82 its +137 and its +128 and +92
 * set to 0x08B0401C and 0x08B04018 (0x08B0419C and 0x08B04019 when its +138 is set) (leaf). */
SFA_FUNC(089D69A0, by_120_set_128_92) {
    c->r[6] = *B(ARG(0) + 120) & 0xFF;
    c->r[5] = (uint32_t)S16(c->r[5] + 2);
    c->r[6] <<= 16;
    c->r[6] = (uint32_t)((int32_t)c->r[6] >> 16);
    c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
    if (c->r[5] != 0) return;
    c->r[5] = *B(ARG(0) + 5);
    c->r[6] = (uint32_t)S8(ARG(0) + 137);
    c->r[5] += 1;
    c->r[6] <<= 24;
    *B(ARG(0) + 5) = (uint8_t)c->r[5];
    c->r[5] = (uint32_t)((int32_t)c->r[6] >> 24);
    c->r[6] = (uint32_t)S8(ARG(0) + 138);
    *H(ARG(0) + 82) = (uint16_t)c->r[5];
    if (c->r[6] != 0) {
        c->r[5] = 0x08B0419Cu;
        *W(ARG(0) + 128) = c->r[5];
        c->r[5] = 0x08B04019u;
        *W(ARG(0) + 92) = c->r[5];
    } else {
        c->r[5] = 0x08B0401Cu;
        *W(ARG(0) + 128) = c->r[5];
        c->r[5] = 0x08B04018u;
        *W(ARG(0) + 92) = c->r[5];
    }
}

/* (obj, rec): 0x08821AA8; once the rec's +2 reaches the obj's +120, +5 one up, its floor (+132) its y
 * (+22), +140 the rec's +2 and 0x089D8C40 (obj, +80) (s0, s1 kept, 0x20 frame). */
SFA_FUNC(089D85F0, aa8_by_120_floor_8c40_80) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = ARG(0);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = c->r[5];
    c->r[31] = 0x089D860Cu; f_08821AA8(c);
    ARG(0) = *B(c->r[17] + 120) & 0xFF;
    c->r[5] = (uint32_t)S16(c->r[16] + 2);
    ARG(0) <<= 16;
    ARG(0) = (uint32_t)((int32_t)ARG(0) >> 16);
    ARG(0) = (int32_t)c->r[5] < (int32_t)ARG(0);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[17] + 5);
        c->r[5] = (uint32_t)S16(c->r[17] + 22);
        ARG(0) += 1;
        *B(c->r[17] + 5) = (uint8_t)ARG(0);
        *H(c->r[17] + 132) = (uint16_t)c->r[5];
        ARG(0) = (uint32_t)S8(c->r[17] + 80);
        c->r[5] = (uint32_t)S16(c->r[16] + 2);
        ARG(0) <<= 24;
        *B(c->r[17] + 140) = (uint8_t)c->r[5];
        c->r[5] = (uint32_t)((int32_t)ARG(0) >> 24) & 0xFFFF;
        ARG(0) = c->r[17]; c->r[31] = 0x089D8660u; f_089D8C40(c);
    }
    tail_s0_s1(c);
}

/* (obj, rec): once the rec's +2 reaches the obj's +119, +4 = 2; before that +5 one up at its first step,
 * +4 = 2 at its second when bit 7 of its +75 is set, and 0x088219B0 and 0x088215C4 (s0 kept, 0x20
 * frame). */
SFA_FUNC(089DC93C, by_119_step_or_4_2) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 119) & 0xFF;
    c->r[5] = (uint32_t)S16(c->r[5] + 2);
    c->r[6] <<= 16;
    c->r[6] = (uint32_t)((int32_t)c->r[6] >> 16);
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
    ARG(0) = *B(c->r[16] + 5);
    c->r[5] = 1;
    if (ARG(0) == 0) {
        ARG(0) += 1;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
    } else if (ARG(0) == c->r[5]) {
        ARG(0) = (uint32_t)S8(c->r[16] + 75);
        int clear = (int32_t)ARG(0) >= 0;
        ARG(0) = 2;
        if (!clear) *B(c->r[16] + 4) = 2;
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089DC9A0u; f_088219B0(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089DC9A8u; f_088215C4(c);
    frame_s0_out(c);
}

/* The end of a routine in a 0x20 frame (a0 a fighter, a1 a rec, a2 a kind): unless kind 4 or 5 with bit
 * 1 of +337 clear and the rec's +20 set, when its +0 is set and its +313 clear, +366 up by 2 to at most
 * 0x90; on reaching 0x90 exactly, 0x0887C408 (fighter, +337, 0x31). */
SFA_FUNC(0882594C, tail_366_up_to_90_c408_31) {
    c->r[7] = 4;
    int four = c->r[6] == c->r[7];
    c->r[7] = 5;
    int check = four || c->r[6] == c->r[7];
    if (check) {
        c->r[6] = (uint32_t)S8(ARG(0) + 337) & 2;
        if (c->r[6] == 0) {
            c->r[5] = (uint32_t)S16(c->r[5] + 20);
            if (c->r[5] != 0) { frame_out(c); return; }
        }
    }
    c->r[5] = *B(ARG(0));
    if (c->r[5] == 0) { frame_out(c); return; }
    c->r[5] = (uint32_t)S8(ARG(0) + 313);
    if (c->r[5] != 0) { frame_out(c); return; }
    c->r[5] = (uint32_t)S16(ARG(0) + 366) + 2;
    c->r[6] = c->r[5] << 16;
    *H(ARG(0) + 366) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)((int32_t)c->r[6] >> 16);
    c->r[5] = (int32_t)c->r[5] < 144;
    if (c->r[5] != 0) { frame_out(c); return; }
    c->r[6] = (uint32_t)S16(ARG(0) + 366);
    c->r[5] = 0x90;
    if (c->r[6] != c->r[5]) { *H(ARG(0) + 366) = 0x90; frame_out(c); return; }
    c->r[5] = (uint32_t)S8(ARG(0) + 337);
    c->r[6] = 0x31; c->r[31] = 0x088259D0u; f_0887C408(c);
    frame_out(c);
}

/* The end of a routine with s0..s2 kept in a 0x30 frame (s2 a rec): its +4 one up and +6 cleared; then
 * +4 one up more when s0's +472 is set, else unless 0x088D5E7C says so 0x08823338 (0x10, 0) and (0x10,
 * 1); then 0x0880A6CC (0x089FE0D0, 2, 0x58, 5, 0xB), 0x08837690 and 0x08887AFC. */
SFA_FUNC(08830BE0, tail_rec_4_5e7c_a6cc_7690_7afc) {
    ARG(0) = *H(c->r[18] + 4);
    *H(c->r[18] + 6) = 0;
    ARG(0) += 1;
    *H(c->r[18] + 4) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 472);
    if (ARG(0) != 0) {
        ARG(0) = *H(c->r[18] + 4) + 1u;
        *H(c->r[18] + 4) = (uint16_t)ARG(0);
    } else {
        c->r[31] = 0x08830C14u; f_088D5E7C(c);
        if (c->r[2] == 0) {
            ARG(0) = 0x10; c->r[5] = 0; c->r[31] = 0x08830C28u; f_08823338(c);
            ARG(0) = 0x10; c->r[5] = 1; c->r[31] = 0x08830C34u; f_08823338(c);
        }
    }
    c->r[5] = 2;
    c->r[6] = 0x58;
    c->r[7] = 5;
    c->r[8] = 0xB;
    ARG(0) = 0x089FE0D0u; c->r[31] = 0x08830C50u; f_0880A6CC(c);
    c->r[31] = 0x08830C58u; f_08837690(c);
    c->r[31] = 0x08830C60u; f_08887AFC(c);
    for (int k = 0; k < 3; k++) c->r[16 + k] = *W(c->r[29] + 32 + 4 * k);
    c->r[31] = *W(c->r[29] + 44);
    c->r[29] += 0x30;
}

void f_0884AB58(Cpu *c); void f_08849E9C(Cpu *c); void f_08849F44(Cpu *c); void f_088487E8(Cpu *c);
void f_088214E8(Cpu *c); void f_0884D750(Cpu *c); void f_08852550(Cpu *c); void f_08822F1C(Cpu *c);

/* The end of a routine with s0..s4 kept in a 0x40 frame (s0, s1 the two players, s2 the menu): s2's
 * count at +42 one down (below zero: +42 cleared and +40 = 1), s0's +362 cleared, then 0x0884AB58 (s2,
 * s0, s1, 1), 0x08849E9C (s2, s1) and (s2, s0), 0x08849F44 (s2, s0, s1) and 0x088487E8 (s2, s0, s1). */
SFA_FUNC(0884AAC4, tail_menu_count_42_calls) {
    ARG(0) = (uint32_t)S16(c->r[18] + 42) - 1;
    c->r[5] = ARG(0) << 16;
    *H(c->r[18] + 42) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
    int left = (int32_t)ARG(0) >= 0;
    ARG(0) = 1;
    if (!left) {
        *H(c->r[18] + 42) = 0;
        *B(c->r[18] + 40) = 1;
    }
    *H(c->r[16] + 362) = 0;
    ARG(0) = c->r[18]; c->r[5] = c->r[16]; c->r[6] = c->r[17];
    c->r[7] = 1; c->r[31] = 0x0884AB00u; f_0884AB58(c);
    ARG(0) = c->r[18]; c->r[5] = c->r[17]; c->r[31] = 0x0884AB0Cu; f_08849E9C(c);
    ARG(0) = c->r[18]; c->r[5] = c->r[16]; c->r[31] = 0x0884AB18u; f_08849E9C(c);
    ARG(0) = c->r[18]; c->r[5] = c->r[16]; c->r[6] = c->r[17]; c->r[31] = 0x0884AB28u; f_08849F44(c);
    ARG(0) = c->r[18]; c->r[5] = c->r[16]; c->r[6] = c->r[17]; c->r[31] = 0x0884AB38u; f_088487E8(c);
    for (int k = 0; k < 5; k++) c->r[16 + k] = *W(c->r[29] + 32 + 4 * k);
    c->r[31] = *W(c->r[29] + 52);
    c->r[29] += 0x40;
}

/* The end of a routine with s0, s1 kept in a 0x20 frame (s0 an obj): when bit 7 of its +75 is set,
 * 0x0882196C (obj, the script at table [+73, one more one time in sixteen by 0x08821368]); else unless
 * the bytes at 0x092E124D or 0x092E125C are set, 0x088219B0; then 0x088214E8 (obj, +96 as a half). Three
 * copies. */
static void tail_script_by_73_14e8_at(Cpu *c, uint32_t table, const uint32_t *b) {
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    int clear = (int32_t)ARG(0) >= 0;
    ARG(0) = 0x092E0000u;
    if (!clear) {
        c->r[17] = (uint32_t)S8(c->r[16] + 73); c->r[31] = b[0]; f_08821368(c);
        ARG(0) = c->r[2] & 0xF;
        if (ARG(0) == 0) c->r[17] += 1;
        c->r[5] = table;
        ARG(0) = c->r[17] << 2;
        ARG(0) += c->r[5];
        c->r[5] = *W(ARG(0));
        ARG(0) = c->r[16]; c->r[31] = b[1]; f_0882196C(c);
        c->r[5] = *W(c->r[16] + 96);
    } else {
        ARG(0) += 0x1228;
        c->r[5] = (uint32_t)S8(ARG(0) + 37);
        ARG(0) = (uint32_t)S8(ARG(0) + 52);
        ARG(0) = c->r[5] | ARG(0);
        if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = b[2]; f_088219B0(c); }
        c->r[5] = *W(c->r[16] + 96);
    }
    ARG(0) = c->r[16];
    c->r[5] <<= 16;
    c->r[5] = (uint32_t)((int32_t)c->r[5] >> 16); c->r[31] = b[3]; f_088214E8(c);
    tail_s0_s1(c);
}
SFA_FUNC(0884CC6C, tail_script_by_73_14e8_a) {
    static const uint32_t b[4] = { 0x0884CC80u, 0x0884CCA8u, 0x0884CCD4u, 0x0884CCE8u };
    tail_script_by_73_14e8_at(c, 0x08A14B30u, b);
}
SFA_FUNC(08851514, tail_script_by_73_14e8_b) {
    static const uint32_t b[4] = { 0x08851528u, 0x08851550u, 0x0885157Cu, 0x08851590u };
    tail_script_by_73_14e8_at(c, 0x08A159C0u, b);
}
SFA_FUNC(08851C94, tail_script_by_73_14e8_c) {
    static const uint32_t b[4] = { 0x08851CA8u, 0x08851CD0u, 0x08851CFCu, 0x08851D10u };
    tail_script_by_73_14e8_at(c, 0x08A15BB0u, b);
}

/* The end of a routine with s0..s3 kept in a 0x30 frame (s0 an obj, s1 0x092E1228): when the byte at
 * 0x0951786B is set, +5 cleared and fn (obj); then unless the bytes at s1 +37 or +52 are set, its count
 * at +112 one down, and at zero +112 = 8 + 0x08821368 & 0x1F and 0x08822F1C (kind, 0). Two copies. */
static void tail_count_112_2f1c_at(Cpu *c, void (*fn)(Cpu *), uint32_t kind, const uint32_t *b) {
    ARG(0) = 0x09517868u;
    ARG(0) = (uint32_t)S8(ARG(0) + 3);
    if (ARG(0) != 0) {
        *B(c->r[16] + 5) = 0;
        ARG(0) = c->r[16]; c->r[31] = b[0]; fn(c);
    }
    ARG(0) = (uint32_t)S8(c->r[17] + 37);
    c->r[5] = (uint32_t)S8(c->r[17] + 52);
    ARG(0) |= c->r[5];
    if (ARG(0) == 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 112) - 1;
        c->r[5] = ARG(0) << 16;
        *H(c->r[16] + 112) = (uint16_t)ARG(0);
        ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
        if (ARG(0) == 0) {
            c->r[31] = b[1]; f_08821368(c);
            ARG(0) = (c->r[2] & 0x1F) + 8;
            *H(c->r[16] + 112) = (uint16_t)ARG(0);
            ARG(0) = kind;
            c->r[5] = 0; c->r[31] = b[2]; f_08822F1C(c);
        }
    }
    for (int k = 0; k < 4; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}
SFA_FUNC(0884D55C, tail_count_112_2f1c_1a) {
    static const uint32_t b[3] = { 0x0884D57Cu, 0x0884D5B4u, 0x0884D5CCu };
    tail_count_112_2f1c_at(c, f_0884D750, 0x1A, b);
}
SFA_FUNC(0885235C, tail_count_112_2f1c_42) {
    static const uint32_t b[3] = { 0x0885237Cu, 0x088523B4u, 0x088523CCu };
    tail_count_112_2f1c_at(c, f_08852550, 0x42, b);
}

void f_08861724(Cpu *c); void f_0887C56C(Cpu *c); void f_08868208(Cpu *c); void f_088699D8(Cpu *c);
void f_088681F8(Cpu *c); void f_0880AEA8(Cpu *c);

/* (fighter): 0x08862004; when it says so, +116 = 1, step 3, it lands (y +20 its floor +132, +73
 * cleared), 0x08861724 (fighter, 0x2C), 0x0887C56C and, unless its +702 is set, 0x0886E3CC (fighter, 9,
 * 8); otherwise 0x08861848 while its +816 is set, else step 1 (s0 kept, 0x20 frame). */
SFA_FUNC(0885D890, f2004_land_1724_2c_c56c_e3cc) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0885D8A4u; f_08862004(c);
    int no = c->r[2] == 0;
    ARG(0) = 1;
    if (no) {
        ARG(0) = *W(c->r[16] + 816);
        int none = ARG(0) == 0;
        ARG(0) = 1;
        if (none) *B(c->r[16] + 7) = 1;
        else { ARG(0) = c->r[16]; c->r[31] = 0x0885D910u; f_08861848(c); }
        frame_s0_out(c);
        return;
    }
    c->r[6] = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = 3;
    *B(c->r[16] + 116) = 1;
    *B(c->r[16] + 7) = 3;
    *B(c->r[16] + 73) = 0;
    ARG(0) = c->r[6] << 16;
    *W(c->r[16] + 20) = ARG(0);
    ARG(0) = c->r[16];
    c->r[5] = 0x2C; c->r[31] = 0x0885D8D4u; f_08861724(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0885D8DCu; f_0887C56C(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 702);
    int set = ARG(0) != 0;
    ARG(0) = c->r[16];
    if (!set) { c->r[5] = 9; c->r[6] = 8; c->r[31] = 0x0885D8F4u; f_0886E3CC(c); }
    frame_s0_out(c);
}

/* (fighter): +7 one up, +1 = 1, 0x0886163C (fighter, 2), its speeds set (+96 0x2E000 its way, +11; the
 * rest cleared) and x (+18) 0x80 back from the way it faces (s0 kept, 0x20 frame). */
SFA_FUNC(08860AFC, start_163c_2_push_back) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7) + 1u;
    c->r[5] = 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 1) = 1;
    ARG(0) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 2; c->r[31] = 0x08860B2Cu; f_0886163C(c);
    ARG(0) = 0x2E000;
    *W(c->r[16] + 96) = 0x2E000;
    *W(c->r[16] + 108) = 0;
    *W(c->r[16] + 100) = 0;
    c->r[5] = *B(c->r[16] + 11);
    *W(c->r[16] + 104) = 0;
    ARG(0) = (uint32_t)S16(c->r[16] + 18);
    if (c->r[5] != 0) {
        ARG(0) -= 0x80;
        *H(c->r[16] + 18) = (uint16_t)ARG(0);
    } else {
        c->r[5] = 0 - *W(c->r[16] + 96);
        ARG(0) += 0x80;
        *W(c->r[16] + 96) = c->r[5];
        *H(c->r[16] + 18) = (uint16_t)ARG(0);
    }
    frame_s0_out(c);
}

/* (fighter, rec, mask): the rec's +4 one down; at zero 0x088681F8 (rec); else when the fighter's +752 &
 * 0xF is clear 0x088699D8 (fighter, rec), when it shares bits with mask 0x08868208 (rec, them), and
 * otherwise 0x088681F8 (rec) (0x20 frame). */
SFA_FUNC(088698B4, rec_count_4_by_752_mask) {
    c->r[29] -= 0x20;
    c->r[7] = c->r[5];
    c->r[5] = *B(c->r[7] + 4) - 1u;
    *B(c->r[7] + 4) = (uint8_t)c->r[5];
    c->r[8] = c->r[5] & 0xFF;
    c->r[6] &= 0xFFFF;
    c->r[5] = ARG(0);
    *W(c->r[29] + 16) = c->r[31];
    ARG(0) = c->r[7];
    if (c->r[8] == 0) { c->r[31] = 0x08869930u; f_088681F8(c); frame_out(c); return; }
    c->r[7] = *H(c->r[5] + 752) & 0xF;
    if (c->r[7] == 0) {
        c->r[6] = ARG(0);
        ARG(0) = c->r[5];
        c->r[5] = c->r[6]; c->r[31] = 0x0886991Cu; f_088699D8(c);
        frame_out(c);
        return;
    }
    c->r[5] = c->r[7] & c->r[6];
    if (c->r[5] == 0) { c->r[31] = 0x08869944u; f_088681F8(c); frame_out(c); return; }
    c->r[31] = 0x08869904u; f_08868208(c);
    frame_out(c);
}

/* (fighter): 0x0880AEA8 (0, the record for its +376 in the table for its +337 at 0x092D9E00, 0 apart
 * 0x100 when its +338 is 0x29 and 0xA0 otherwise, 0, its +13, 3) (0x30 frame). */
SFA_FUNC(0886F108, aea8_by_337_376) {
    c->r[29] -= 0x30;
    c->r[5] = (uint32_t)S8(ARG(0) + 337);
    c->r[6] = 0x092D9E00u;
    c->r[5] <<= 2;
    c->r[7] = (uint32_t)S8(ARG(0) + 338);
    c->r[6] = c->r[5] + c->r[6];
    c->r[6] = *W(c->r[6]);
    c->r[5] = (uint32_t)S8(ARG(0) + 376);
    c->r[8] = 0x29;
    *W(c->r[29] + 32) = c->r[31];
    int other = c->r[7] != c->r[8];
    ARG(0) = *B(ARG(0) + 13);
    c->r[7] = ARG(0);
    if (!other) {
        c->r[5] <<= 8;
        c->r[5] = c->r[6] + c->r[5];
    } else {
        ARG(0) = c->r[5] << 7;
        c->r[5] <<= 5;
        c->r[5] = ARG(0) + c->r[5];
        c->r[5] = c->r[6] + c->r[5];
    }
    ARG(0) = 0;
    c->r[6] = 0;
    c->r[8] = 3; c->r[31] = other ? 0x0886F188u : 0x0886F158u; f_0880AEA8(c);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

/* (): when at least three of the four bytes at 0x08A2B594 have bit 7 set, bit 7 set on each of them that
 * is 2 (leaf). */
SFA_FUNC(088A1248, mark_2s_when_three_marked) {
    ARG(0) = 0x08A2B594u;
    c->r[6] = 0;
    c->r[5] = 0;
    c->r[7] = c->r[5] + ARG(0);
    int more;
    do {
        c->r[7] = (uint32_t)S8(c->r[7]) & 0x80;
        if (c->r[7] != 0) c->r[6] = (c->r[6] + 1) & 0xFF;
        c->r[5] = (c->r[5] + 1) & 0xFF;
        more = c->r[5] < 4u;
        c->r[7] = c->r[5] + ARG(0);
    } while (more);
    c->r[5] = (int32_t)c->r[6] < 3;
    int few = c->r[5] != 0;
    c->r[5] = 0;
    if (few) return;
    c->r[6] = 2;
    c->r[8] = c->r[5] + ARG(0);
    do {
        c->r[7] = (uint32_t)S8(c->r[8]);
        int other = c->r[7] != c->r[6];
        c->r[7] |= 0x80;
        if (!other) *B(c->r[8]) = (uint8_t)c->r[7];
        c->r[5] = (c->r[5] + 1) & 0xFF;
        more = c->r[5] < 4u;
        c->r[8] = c->r[5] + ARG(0);
    } while (more);
}

/* The end of a routine with s0..s7 kept in a 0x50 frame: 0x0880A6CC (s0, 1, 0x80, 0x98, 10), (0x089FF938,
 * 2, 0x78, 5, 0xB) and (the word for s7's +79 at 0x08A37AAC, 1, 0xE0, 0x80, 0xB). */
SFA_FUNC(088B7C7C, tail_three_a6cc) {
    ARG(0) = c->r[16];
    c->r[5] = 1;
    c->r[6] = 0x80;
    c->r[7] = 0x98;
    c->r[8] = 0xA; c->r[31] = 0x088B7C94u; f_0880A6CC(c);
    c->r[5] = 2;
    c->r[6] = 0x78;
    c->r[7] = 5;
    c->r[8] = 0xB;
    ARG(0) = 0x089FF938u; c->r[31] = 0x088B7CB0u; f_0880A6CC(c);
    ARG(0) = (uint32_t)S8(c->r[23] + 79);
    c->r[5] = 0x08A37AACu;
    ARG(0) <<= 2;
    ARG(0) += c->r[5];
    ARG(0) = *W(ARG(0));
    c->r[5] = 1;
    c->r[6] = 0xE0;
    c->r[7] = 0x80;
    c->r[8] = 0xB; c->r[31] = 0x088B7CDCu; f_0880A6CC(c);
    for (int k = 0; k < 8; k++) c->r[16 + k] = *W(c->r[29] + 32 + 4 * k);
    c->r[31] = *W(c->r[29] + 64);
    c->r[29] += 0x50;
}

void f_088DD124(Cpu *c); void f_088FABB8(Cpu *c);

/* (entry): once only (the byte at 0x095239A6), when the entry's +8 is the count at 0x095239A5 less one,
 * its eight bytes (+7 down to +0) copied into the column for it at 0x08B03F49 (seven apart), or into
 * 0x08B03F50 when that is below zero; then the byte = 1 (leaf). */
SFA_FUNC(088E50E4, copy_entry_column_once) {
    c->r[10] = 0x09523980u;
    c->r[5] = *B(c->r[10] + 38);
    if (c->r[5] != 0) return;
    if (ARG(0) == 0) return;
    c->r[5] = *B(c->r[10] + 37);
    c->r[6] = (uint32_t)S8(ARG(0) + 8);
    c->r[5] -= 1;
    c->r[9] = c->r[5] << 24;
    c->r[9] = (uint32_t)((int32_t)c->r[9] >> 24);
    int other = c->r[6] != c->r[9];
    c->r[5] = 0x08B00000u;
    if (other) return;
    c->r[6] = c->r[9] + 0x31;
    c->r[5] += 0x3F18;
    c->r[6] += c->r[5];
    c->r[5] = 0x08B03F50u;
    c->r[8] = 7;
    int more;
    do {
        c->r[7] = c->r[8] + ARG(0);
        int neg = (int32_t)c->r[9] < 0;
        c->r[7] = (uint32_t)S8(c->r[7]);
        if (neg) {
            c->r[11] = c->r[8] + c->r[5];
            *B(c->r[11]) = (uint8_t)c->r[7];
        } else {
            *B(c->r[6]) = (uint8_t)c->r[7];
        }
        c->r[8] -= 1;
        more = (int32_t)c->r[8] >= 0;
        c->r[6] -= 7;
    } while (more);
    ARG(0) = 1;
    *B(c->r[10] + 38) = 1;
}

/* (entry, rec): v0 = the bits of the row for 0x088DD124's answer at 0x08B03F18 (seven bytes a row), one
 * per column up to the rec's +37 less one, set where the byte is above zero (s0, s1 kept, 0x10 frame). */
SFA_FUNC(088E60CC, row_bits_by_dd124) {
    c->r[29] -= 0x10;
    *W(c->r[29] + 4) = c->r[17];
    c->r[17] = ARG(0);
    *W(c->r[29]) = c->r[16];
    *W(c->r[29] + 8) = c->r[31];
    c->r[16] = 0; c->r[31] = 0x088E60E8u; f_088DD124(c);
    ARG(0) = c->r[2] << 3;
    c->r[6] = ARG(0) - c->r[2];
    ARG(0) = 0x08B03F18u;
    c->r[5] = *B(c->r[17] + 37);
    c->r[6] += ARG(0);
    c->r[5] -= 1;
    ARG(0) = 0;
    c->r[7] = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (c->r[7] != 0) {
        c->r[7] = ARG(0) + c->r[6];
        int more;
        do {
            c->r[7] = (uint32_t)S8(c->r[7]);
            c->r[16] <<= 1;
            c->r[7] = 0 < (int32_t)c->r[7];
            ARG(0) += 1;
            c->r[16] += c->r[7];
            c->r[7] = (int32_t)ARG(0) < (int32_t)c->r[5];
            more = c->r[7] != 0;
            c->r[7] = ARG(0) + c->r[6];
        } while (more);
    }
    c->r[2] = c->r[16];
    c->r[16] = *W(c->r[29]);
    c->r[17] = *W(c->r[29] + 4);
    c->r[31] = *W(c->r[29] + 8);
    c->r[29] += 0x10;
}

/* (): the two digits of the number at 0x09523A8A written as text at 0x08A3F7A4 and the line drawn,
 * 0x0880A6CC (0x08A3F7A4, 1, 0xC0, the byte at +10 of the 11-byte record for 0x095239AF at 0x08A3EA34,
 * 0xB) (0x30 frame). */
SFA_FUNC(088ED144, draw_two_digits_a6cc) {
    c->r[29] -= 0x30;
    ARG(0) = 0x09520000u;
    c->r[10] = ARG(0) + 0x3980;
    ARG(0) = (uint32_t)S8(c->r[10] + 266);
    c->r[9] = 0xA;
    DIV(c, ARG(0), c->r[9]);
    ARG(0) = (uint32_t)S8(c->r[10] + 47);
    c->r[5] = ARG(0) << 3;
    c->r[5] = ARG(0) + c->r[5];
    c->r[5] = ARG(0) + c->r[5];
    ARG(0) += c->r[5];
    c->r[5] = 0x08A3EA34u;
    ARG(0) += c->r[5];
    c->r[11] = 0x08A40000u;
    c->r[7] = *B(ARG(0) + 10);
    c->r[2] = c->lo + 0x30;
    *B(c->r[11] - 2140) = (uint8_t)c->r[2];
    c->r[10] = (uint32_t)S8(c->r[10] + 266);
    DIV(c, c->r[10], c->r[9]);
    ARG(0) = c->r[11] - 0x85C;
    c->r[5] = 1;
    c->r[6] = 0xC0;
    c->r[8] = 0xB;
    *W(c->r[29] + 32) = c->r[31];
    c->r[9] = c->hi + 0x30;
    *B(ARG(0) + 1) = (uint8_t)c->r[9]; c->r[31] = 0x088ED1BCu; f_0880A6CC(c);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

/* (fighter): its count at +82 one down; once it runs below zero +6 one up, +82 = 0xB, +832 = 3, its
 * owner's (+92) +127 = 0xC, 0x0887DD30 (fighter, 0x5B), 0x0886E3CC (fighter, 9, 4) and 0x0886163C
 * (fighter, 0x15) (s0 kept, 0x20 frame). */
SFA_FUNC(088EE13C, count_82_dd30_5b_e3cc_163c_15) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S16(ARG(0) + 82);
    *W(c->r[29] + 16) = c->r[16];
    c->r[5] -= 1;
    c->r[16] = ARG(0);
    c->r[6] = c->r[5] << 16;
    *H(ARG(0) + 82) = (uint16_t)c->r[5];
    ARG(0) = (uint32_t)((int32_t)c->r[6] >> 16);
    *W(c->r[29] + 20) = c->r[31];
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = *B(c->r[16] + 6) + 1u;
        c->r[5] = 0xB;
        *B(c->r[16] + 6) = (uint8_t)ARG(0);
        *H(c->r[16] + 82) = 0xB;
        ARG(0) = 3;
        c->r[5] = *W(c->r[16] + 92);
        *W(c->r[16] + 832) = 3;
        ARG(0) = 0xC;
        *B(c->r[5] + 127) = 0xC;
        ARG(0) = c->r[16];
        c->r[5] = 0x5B; c->r[31] = 0x088EE19Cu; f_0887DD30(c);
        ARG(0) = c->r[16]; c->r[5] = 9; c->r[6] = 4; c->r[31] = 0x088EE1ACu; f_0886E3CC(c);
        ARG(0) = c->r[16]; c->r[5] = 0x15; c->r[31] = 0x088EE1B8u; f_0886163C(c);
    }
    frame_s0_out(c);
}

/* (fighter): y (+20) by +100 and +100 by +108; once it is down to its floor (+132), +235 cleared, +7
 * one up, +73 cleared, y (+22) the floor, 0x0887C614 and 0x08861848; before that 0x08861848 while its
 * +77 is clear (s0 kept, 0x20 frame). */
SFA_FUNC(088F42A4, fall_land_7_c614_1848) {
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
    if (c->r[5] != 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 77);
        if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = 0x088F4324u; f_08861848(c); }
        frame_s0_out(c);
        return;
    }
    c->r[5] = *B(c->r[16] + 7);
    *B(c->r[16] + 235) = 0;
    c->r[5] += 1;
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    *B(c->r[16] + 73) = 0;
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    ARG(0) = c->r[16]; c->r[31] = 0x088F4304u; f_0887C614(c);
    ARG(0) = c->r[16]; c->r[31] = 0x088F430Cu; f_08861848(c);
    frame_s0_out(c);
}

/* (fighter): x (+16) by +96 its way (+11) and +96 by +104; once +96 runs below zero, +7 one up,
 * 0x088616EC (fighter, 0x3B) and 0x0886DB2C; before that 0x0886DB2C, 0x08861848 and 0x088FABB8 (s0
 * kept, 0x20 frame). */
SFA_FUNC(088FAF7C, slide_slow_16ec_3b_or_abb8) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[6] = *B(c->r[16] + 11);
    c->r[5] = *W(c->r[16] + 16);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = *W(c->r[16] + 96);
    c->r[5] = c->r[6] != 0 ? c->r[5] + ARG(0) : c->r[5] - ARG(0);
    *W(c->r[16] + 16) = c->r[5];
    c->r[5] = *W(c->r[16] + 104);
    ARG(0) += c->r[5];
    *W(c->r[16] + 96) = ARG(0);
    if ((int32_t)ARG(0) < 0) {
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 0x3B; c->r[31] = 0x088FAFD8u; f_088616EC(c);
        ARG(0) = c->r[16]; c->r[31] = 0x088FAFE0u; f_0886DB2C(c);
    } else {
        ARG(0) = c->r[16]; c->r[31] = 0x088FAFF0u; f_0886DB2C(c);
        ARG(0) = c->r[16]; c->r[31] = 0x088FAFF8u; f_08861848(c);
        ARG(0) = c->r[16]; c->r[31] = 0x088FB000u; f_088FABB8(c);
    }
    frame_s0_out(c);
}

void f_089049E4(Cpu *c); void f_0891E914(Cpu *c); void f_08923864(Cpu *c);

/* (fighter): step 0xB and 0x088616EC (fighter, 0x19) when bit 7 of its +75 is set or (with +76 and +77
 * clear) its +194 is clear; with +76 or +77 set 0x08861848; else by bits 4..6 of +760, +7 one up and
 * 0x088616EC (fighter, 0x16), or 0x08861848 (0x20 frame). */
SFA_FUNC(088FEA38, by_75_76_77_194_760_16ec) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    int go_b = (int32_t)c->r[5] < 0;
    c->r[5] = 0xB;
    if (!go_b) {
        c->r[5] = (uint32_t)S8(ARG(0) + 76);
        c->r[6] = (uint32_t)S8(ARG(0) + 77);
        c->r[5] |= c->r[6];
        if (c->r[5] != 0) { c->r[31] = 0x088FEAB0u; f_08861848(c); frame_out(c); return; }
        c->r[5] = (uint32_t)S8(ARG(0) + 194);
        go_b = c->r[5] == 0;
        c->r[5] = 0xB;
        if (!go_b) {
            c->r[5] = *H(ARG(0) + 760) & 0x70;
            if (c->r[5] == 0) { c->r[31] = 0x088FEA84u; f_08861848(c); frame_out(c); return; }
            c->r[6] = *B(ARG(0) + 7);
            c->r[5] = 0x16;
            c->r[6] += 1;
            *B(ARG(0) + 7) = (uint8_t)c->r[6]; c->r[31] = 0x088FEACCu; f_088616EC(c);
            frame_out(c);
            return;
        }
    }
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    c->r[5] = 0x19; c->r[31] = 0x088FEA9Cu; f_088616EC(c);
    frame_out(c);
}

/* (fighter): 0x089049E4; when it answers below zero and the fighter is down to its floor (+132), +7 one
 * up, 0x0887C614, turned round (+11), it stands on the floor, +73 cleared and 0x088616EC (fighter,
 * 0x2D); otherwise 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(08903284, f49e4_land_turn_16ec_2d) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08903298u; f_089049E4(c);
    if ((int32_t)c->r[2] < 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
        if (ARG(0) == 0) {
            c->r[5] = *B(c->r[16] + 7);
            ARG(0) = c->r[16];
            c->r[5] += 1;
            *B(c->r[16] + 7) = (uint8_t)c->r[5]; c->r[31] = 0x089032C8u; f_0887C614(c);
            ARG(0) = *B(c->r[16] + 11);
            c->r[5] = (uint32_t)S16(c->r[16] + 132);
            ARG(0) ^= 1;
            *B(c->r[16] + 11) = (uint8_t)ARG(0);
            ARG(0) = 0;
            *H(c->r[16] + 22) = (uint16_t)c->r[5];
            *B(c->r[16] + 73) = 0;
            *H(c->r[16] + 20) = 0;
            ARG(0) = c->r[16];
            c->r[5] = 0x2D; c->r[31] = 0x089032F8u; f_088616EC(c);
            frame_s0_out(c);
            return;
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08903308u; f_08861848(c);
    frame_s0_out(c);
}

/* (fighter): step 1, +82 = 4, 0x0886D468, 0x088370D8, 0x0887D144, its four speeds (+96, +104, +100,
 * +108) from the 16-byte record for its +194 at 0x08A515E0 and 0x088616EC (fighter, 0x19 + +194) (s0
 * kept, 0x20 frame). */
SFA_FUNC(089039C0, start_d468_speeds_by_194_16ec_19) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 1;
    c->r[5] = 4;
    *B(c->r[16] + 7) = 1;
    *H(c->r[16] + 82) = 4;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x089039E8u; f_0886D468(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089039F0u; f_088370D8(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089039F8u; f_0887D144(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[6] = ARG(0) << 4;
    c->r[5] = c->r[6] + 0x08A515E0u;
    c->r[6] = *W(c->r[5]);
    *W(c->r[16] + 96) = c->r[6];
    c->r[6] = *W(c->r[5] + 4);
    *W(c->r[16] + 104) = c->r[6];
    c->r[6] = *W(c->r[5] + 8);
    *W(c->r[16] + 100) = c->r[6];
    c->r[6] = *W(c->r[5] + 12);
    ARG(0) += 0x19;
    c->r[5] = ARG(0) & 0xFFFF;
    *W(c->r[16] + 108) = c->r[6];
    ARG(0) = c->r[16]; c->r[31] = 0x08903A40u; f_088616EC(c);
    frame_s0_out(c);
}

/* (fighter): x (+16) by +96; once it passes its mark (+0x334 +12 against x +18, by the sign of its +98,
 * kept at 0x08B03F96), steps 1, 0, 0, 0, +112 = 0x90 and 0x0886163C (fighter, 0); else 0x08861848 (0x20
 * frame). */
SFA_FUNC(0890EB28, slide_to_mark_163c_0) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 16);
    c->r[6] = *W(ARG(0) + 96);
    c->r[5] += c->r[6];
    c->r[7] = ARG(0) + 0x334;
    *W(ARG(0) + 16) = c->r[5];
    c->r[5] = (uint32_t)S16(c->r[7] + 12);
    c->r[6] = (uint32_t)S16(ARG(0) + 18);
    c->r[7] = ARG(0) + 0x60;
    c->r[5] -= c->r[6];
    c->r[6] = (uint32_t)S16(c->r[7] + 2);
    c->r[7] = 0x08B00000u;
    c->r[5] ^= c->r[6];
    *H(c->r[7] + 16278) = (uint16_t)c->r[5];
    c->r[5] = *H(c->r[7] + 16278);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] &= 0x8000;
    int past = c->r[5] != 0;
    c->r[5] = 1;
    if (!past) { c->r[31] = 0x0890EB7Cu; f_08861848(c); frame_out(c); return; }
    *B(ARG(0) + 4) = 1;
    *B(ARG(0) + 5) = 0;
    *B(ARG(0) + 6) = 0;
    c->r[5] = 0x90;
    *B(ARG(0) + 7) = 0;
    *H(ARG(0) + 112) = 0x90;
    c->r[5] = 0; c->r[31] = 0x0890EBA8u; f_0886163C(c);
    frame_out(c);
}

/* (obj): +9 = 1, its speeds set (+96 -0x10000 and +104 0 its way, +11; +100 0x20000, +108 -0x2000),
 * x (+18) 0x38 forward and y (+22) up by 0x49, then 0x0891E914 (obj, 9) (0x20 frame). */
SFA_FUNC(0891E248, start_hop_e914_9) {
    c->r[29] -= 0x20;
    c->r[5] = 1;
    *B(ARG(0) + 9) = 1;
    c->r[5] = 0xFFFF0000u;
    *W(ARG(0) + 96) = 0xFFFF0000u;
    *W(ARG(0) + 104) = 0;
    c->r[5] = 0x20000;
    *W(ARG(0) + 100) = 0x20000;
    c->r[6] = 0xFFFFE000u;
    c->r[7] = *B(ARG(0) + 11);
    *W(ARG(0) + 108) = 0xFFFFE000u;
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = (uint32_t)S16(ARG(0) + 18);
    if (c->r[7] != 0) {
        c->r[6] = *W(ARG(0) + 96);
        c->r[5] -= 0x38;
        c->r[7] = *W(ARG(0) + 104);
        *H(ARG(0) + 18) = (uint16_t)c->r[5];
        c->r[5] = 0 - c->r[6];
        *W(ARG(0) + 96) = c->r[5];
        c->r[5] = 0 - c->r[7];
        *W(ARG(0) + 104) = c->r[5];
    } else {
        c->r[5] += 0x38;
        *H(ARG(0) + 18) = (uint16_t)c->r[5];
    }
    c->r[6] = (uint32_t)S16(ARG(0) + 22) + 0x49;
    c->r[5] = 9;
    *H(ARG(0) + 22) = (uint16_t)c->r[6]; c->r[31] = 0x0891E2C0u; f_0891E914(c);
    frame_out(c);
}

/* (fighter): 0x08923864; once y (+22) is down to its floor (+132, as unsigned halves), step 5, it stands
 * on it, +73 cleared, 0x0887C614 and 0x088616EC (fighter, 0x24 for +194 0, 0x23 with step 3 for 2, else
 * 0x25); before that 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(08922618, f3864_land_c614_16ec_by_194) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0892262Cu; f_08923864(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    c->r[6] = ARG(0) & 0xFFFF;
    c->r[5] &= 0xFFFF;
    c->r[5] = (int32_t)c->r[6] < (int32_t)c->r[5];
    int above = c->r[5] != 0;
    c->r[5] = 5;
    if (above) { ARG(0) = c->r[16]; c->r[31] = 0x0892269Cu; f_08861848(c); frame_s0_out(c); return; }
    *B(c->r[16] + 7) = 5;
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    *H(c->r[16] + 20) = 0;
    *B(c->r[16] + 73) = 0;
    ARG(0) = c->r[16]; c->r[31] = 0x08922660u; f_0887C614(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[5] = 0x24;
    if (ARG(0) != 0) {
        c->r[6] = 2;
        c->r[5] = 0x25;
        if (ARG(0) == c->r[6]) {
            *B(c->r[16] + 7) = 3;
            c->r[5] = 0x23;
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0892268Cu; f_088616EC(c);
    frame_s0_out(c);
}

void f_0892B188(Cpu *c); void f_08864888(Cpu *c); void f_0886A6D4(Cpu *c);

/* (fighter): +656 cleared and 0x08861848; then when bit 7 of its +77 is set, +7 one up, in the air
 * (+73 = 1), +123 cleared, +104, +100, +108 cleared and +96 the word for its +194 at 0x08A66E54 its way
 * (+11) (s0 kept, 0x20 frame). */
SFA_FUNC(08923204, f1848_by_77_air_dash_by_194) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    *B(c->r[16] + 656) = 0; c->r[31] = 0x0892321Cu; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 1;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 73) = 1;
        *B(c->r[16] + 123) = 0;
        ARG(0) = (uint32_t)S8(c->r[16] + 194);
        *W(c->r[16] + 104) = 0;
        *W(c->r[16] + 100) = 0;
        c->r[6] = 0x08A66E54u;
        *W(c->r[16] + 108) = 0;
        ARG(0) <<= 2;
        c->r[5] = *B(c->r[16] + 11);
        ARG(0) += c->r[6];
        ARG(0) = *W(ARG(0));
        if (c->r[5] == 0) ARG(0) = 0 - ARG(0);
        *W(c->r[16] + 96) = ARG(0);
    }
    frame_s0_out(c);
}

/* (fighter): once +96 is below zero, +104 and +96 cleared and +7 one up; until then y (+20) by +100,
 * +100 by +108, x (+16) by +96 its way (+11) and +96 by +104; then 0x08861848 (0x20 frame). */
SFA_FUNC(08927C80, drift_until_96_1848) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 96);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)c->r[5] >= 0) {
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
    } else {
        c->r[5] = *B(ARG(0) + 7);
        *W(ARG(0) + 104) = 0;
        c->r[5] += 1;
        *B(ARG(0) + 7) = (uint8_t)c->r[5];
        *W(ARG(0) + 96) = 0;
    }
    c->r[31] = 0x08927CF8u; f_08861848(c);
    frame_out(c);
}

/* (fighter): at step 0, step 1, +235 cleared, 0x0892B188, +262 = 1, 0x088616EC (fighter, 0x1D, or 0x25
 * with +235 = 1 when its +386 is -1) and 0x08837098; later 0x08861848; then 0x08864888 when 0x08862004
 * says so (s0 kept, 0x20 frame). */
SFA_FUNC(0892BFA8, start_b188_16ec_1d_or_25_4888) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 7);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x0892BFC8u; f_08861848(c);
    } else {
        ARG(0) = 1;
        *B(c->r[16] + 7) = 1;
        *B(c->r[16] + 235) = 0;
        ARG(0) = c->r[16]; c->r[31] = 0x0892BFE4u; f_0892B188(c);
        c->r[5] = 1;
        *B(c->r[16] + 262) = 1;
        c->r[6] = (uint32_t)S8(c->r[16] + 386);
        c->r[7] = 0xFFFFFFFFu;
        ARG(0) = 0x1D;
        if (c->r[6] == c->r[7]) {
            *B(c->r[16] + 235) = 1;
            ARG(0) = 0x25;
        }
        c->r[5] = ARG(0) & 0xFFFF;
        ARG(0) = c->r[16]; c->r[31] = 0x0892C010u; f_088616EC(c);
        ARG(0) = c->r[16]; c->r[31] = 0x0892C018u; f_08837098(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0892C020u; f_08862004(c);
    if (c->r[2] != 0) { ARG(0) = c->r[16]; c->r[31] = 0x0892C030u; f_08864888(c); }
    frame_s0_out(c);
}

/* (fighter): 0x08861848 and its count at +622 one down; at zero +237, +199..+196 and +7 cleared, +502
 * cleared and +573 the byte at 0x08A6BB8C for its +194 (for 0x0886E294's answer when its +81 is set)
 * (s0 kept, 0x20 frame). */
SFA_FUNC(0892DE00, f1848_count_622_573_by_bb8c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0892DE14u; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 622) - 1;
    c->r[5] = ARG(0) << 24;
    *B(c->r[16] + 622) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[5] >> 24);
    if (ARG(0) == 0) {
        *B(c->r[16] + 237) = 0;
        *B(c->r[16] + 199) = 0;
        *B(c->r[16] + 198) = 0;
        *B(c->r[16] + 197) = 0;
        *B(c->r[16] + 196) = 0;
        *B(c->r[16] + 7) = 0;
        ARG(0) = c->r[16]; c->r[31] = 0x0892DE50u; f_0886E294(c);
        c->r[5] = (uint32_t)S8(c->r[16] + 81);
        ARG(0) = c->r[2];
        if (c->r[5] == 0) ARG(0) = (uint32_t)S8(c->r[16] + 194);
        c->r[5] = 0x08A6BB8Cu;
        ARG(0) += c->r[5];
        ARG(0) = (uint32_t)S8(ARG(0));
        *B(c->r[16] + 502) = 0;
        *B(c->r[16] + 573) = (uint8_t)ARG(0);
    }
    frame_s0_out(c);
}

/* (fighter): 0x08861848 unless bit 7 of its +75 is set; then when 0x0886A6D4 (fighter, 1) says so, step
 * 2, +240 = 0xB4, +0x336 and +82 cleared and 0x088616EC (fighter, 2), else step 8 and 0x088616EC
 * (fighter, 1) (s0 kept, 0x20 frame). */
SFA_FUNC(08932348, by_75_a6d4_1_16ec_2_or_1) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] >= 0) { ARG(0) = c->r[16]; c->r[31] = 0x089323CCu; f_08861848(c); frame_s0_out(c); return; }
    ARG(0) = c->r[16];
    c->r[5] = 1; c->r[31] = 0x0893236Cu; f_0886A6D4(c);
    int no = c->r[2] == 0;
    ARG(0) = 8;
    if (no) {
        *B(c->r[16] + 7) = 8;
        ARG(0) = c->r[16];
        c->r[5] = 1; c->r[31] = 0x089323BCu; f_088616EC(c);
        frame_s0_out(c);
        return;
    }
    ARG(0) = 2;
    c->r[5] = 0xB4;
    *B(c->r[16] + 7) = 2;
    *H(c->r[16] + 240) = 0xB4;
    ARG(0) = c->r[16] + 0x334;
    c->r[5] = 0;
    *B(ARG(0) + 2) = 0;
    ARG(0) = 0;
    *H(c->r[16] + 82) = 0;
    ARG(0) = c->r[16];
    c->r[5] = 2; c->r[31] = 0x089323A4u; f_088616EC(c);
    frame_s0_out(c);
}

/* (fighter): 0x08861848; then when its +77 is set, +7 one up, +77 cleared, in the air (+73 = 1),
 * 0x0887DD30 (fighter, 6), +100 = 0x40000, +108 = -0x6000, +96 = 0x36000 (-0x36000 when its +11 is
 * set) and 0x0886B144 (fighter, 5) (s0 kept, 0x20 frame). */
SFA_FUNC(08932888, f1848_if_77_dd30_6_leap_b144_5) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0893289Cu; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 1;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 77) = 0;
        *B(c->r[16] + 73) = 1;
        ARG(0) = c->r[16];
        c->r[5] = 6; c->r[31] = 0x089328CCu; f_0887DD30(c);
        ARG(0) = 0x40000;
        c->r[5] = 0xFFFFA000u;
        *W(c->r[16] + 100) = 0x40000;
        *W(c->r[16] + 108) = 0xFFFFA000u;
        c->r[5] = *B(c->r[16] + 11);
        ARG(0) = c->r[5] == 0 ? 0x36000u : 0xFFFCA000u;
        *W(c->r[16] + 96) = ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = 5; c->r[31] = 0x08932904u; f_0886B144(c);
    }
    frame_s0_out(c);
}
