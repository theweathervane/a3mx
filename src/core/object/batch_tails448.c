/* Further character and object steps no scenario reaches, each written by hand from its translation,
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

void f_0891B9E0(Cpu *c); void f_08822EAC(Cpu *c); void f_0892B188(Cpu *c); void f_0887D144(Cpu *c);
void f_0886D468(Cpu *c); void f_088370D8(Cpu *c); void f_08837098(Cpu *c); void f_0887FD2C(Cpu *c);

/* (obj): +5 one up, +100 = -0x4C000, +108 = 0x3000, +96 / +104 = -0x8000 / 0x2000 when its +139 is set
 * (else 0x8000 / -0x2000), +82 = 0x7F22. */
SFA_FUNC(089006F8, next_toss_by_139) {
    c->r[5] = *B(ARG(0) + 5) + 1u;
    c->r[6] = 0xFFFB0000u;
    *B(ARG(0) + 5) = (uint8_t)c->r[5];
    c->r[5] = c->r[6] + 0x4000;
    *W(ARG(0) + 100) = c->r[5];
    c->r[6] = 0x3000;
    c->r[5] = (uint32_t)S8(ARG(0) + 139);
    *W(ARG(0) + 108) = 0x3000;
    if (c->r[5] != 0) { c->r[5] = 0xFFFF8000u; c->r[6] = 0x2000; }
    else { c->r[5] = 0x8000; c->r[6] = 0xFFFFE000u; }
    *W(ARG(0) + 96) = c->r[5];
    *W(ARG(0) + 104) = c->r[6];
    c->r[5] = 0x7F22;
    *H(ARG(0) + 82) = 0x7F22;
}

/* (fighter): its count at +82 one down, x (+18) shaken about +108 by the byte for the count's low two
 * bits at 0x08A53868; at zero, x back to +108, +7 one up and pushed (+96 -0x20000, +104 0x5C00). */
SFA_FUNC(08905890, shake_82_then_push) {
    c->r[5] = (uint32_t)S16(ARG(0) + 82) - 1;
    c->r[6] = 0x08A50000u;
    c->r[7] = c->r[5] & 3;
    c->r[6] = 0x08A53868u;
    *H(ARG(0) + 82) = (uint16_t)c->r[5];
    c->r[5] = c->r[7] + c->r[6];
    c->r[6] = (uint32_t)S8(c->r[5]);
    c->r[5] = *W(ARG(0) + 108);
    c->r[7] = (uint32_t)S16(ARG(0) + 82);
    c->r[6] += c->r[5];
    *H(ARG(0) + 18) = (uint16_t)c->r[6];
    if (c->r[7] != 0) return;
    c->r[6] = *B(ARG(0) + 7);
    *H(ARG(0) + 18) = (uint16_t)c->r[5];
    c->r[5] = c->r[6] + 1;
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    c->r[5] = 0xFFFE0000u;
    c->r[6] = 0x5C00;
    *W(ARG(0) + 96) = 0xFFFE0000u;
    *W(ARG(0) + 104) = 0x5C00;
}

/* (fighter): v0 = 1 when it is at steps 1, 1, 1, 1 with +73 and +702 clear and +112 not below zero,
 * else 0. */
SFA_FUNC(0890A01C, at_steps_1111_free) {
    c->r[5] = *B(ARG(0) + 6);
    c->r[6] = *B(ARG(0) + 7);
    c->r[5] <<= 8;
    c->r[7] = *B(ARG(0) + 4);
    c->r[8] = *B(ARG(0) + 5);
    c->r[5] |= c->r[6];
    c->r[6] = c->r[7] << 24;
    c->r[7] = c->r[8] << 16;
    c->r[6] |= c->r[7];
    c->r[5] |= c->r[6];
    c->r[6] = 0x01010101u;
    c->r[2] = 0;
    if (c->r[5] != 0x01010101u) return;
    c->r[5] = (uint32_t)S8(ARG(0) + 73);
    if (c->r[5] != 0) return;
    c->r[5] = (uint32_t)S8(ARG(0) + 702);
    if (c->r[5] != 0) return;
    ARG(0) = (uint32_t)S16(ARG(0) + 112);
    if ((int32_t)ARG(0) < 0) return;
    c->r[2] = 1;
}

/* (fighter): 0x0891B9E0; once y (+22) is above its floor (+132), +73 cleared, +7 one up, y the floor and
 * 0x088616EC (fighter, 3); else 0x08861848 (0x20 frame). */
SFA_FUNC(0891BF38, b9e0_land_16ec_3) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0891BF4Cu; f_0891B9E0(c);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (int32_t)c->r[5] < (int32_t)ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x0891BF90u; f_08861848(c);
    } else {
        c->r[5] = *B(c->r[16] + 7);
        *B(c->r[16] + 73) = 0;
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        ARG(0) = c->r[16]; c->r[5] = 3; c->r[31] = 0x0891BF80u; f_088616EC(c);
    }
    frame_s0_out(c);
}

/* (fighter): when its +77 is set, +77 cleared, +7 one up and a new object 0x08822EAC (0x74, 0) owned by
 * it with +100 = 3, +108 = 0x7B; then 0x08861848 (0x20 frame). */
SFA_FUNC(0892518C, if_77_spawn_74) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 77) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = 0x74;
        c->r[5] = 0; c->r[31] = 0x089251C0u; f_08822EAC(c);
        ARG(0) = c->r[2];
        c->r[5] = 3;
        if (ARG(0) != 0) {
            *W(ARG(0) + 88) = c->r[16];
            c->r[6] = 0x7B;
            *W(ARG(0) + 100) = 3;
            *W(ARG(0) + 108) = 0x7B;
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089251E4u; f_08861848(c);
    frame_s0_out(c);
}

/* (fighter): +7 = 1, 0x0892B188, +73 and +262 = 1, +696 cleared, +96 = 0x40000 (-0x40000 when +11 is
 * clear), 0x088616EC (fighter, 0x12) and 0x08837098 (0x20 frame). */
SFA_FUNC(0892C074, b188_jump_16ec_12) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 1;
    *B(c->r[16] + 7) = 1;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x0892C094u; f_0892B188(c);
    ARG(0) = 1;
    *B(c->r[16] + 73) = 1;
    *B(c->r[16] + 262) = 1;
    *B(c->r[16] + 696) = 0;
    c->r[5] = *B(c->r[16] + 11);
    ARG(0) = c->r[5] == 0 ? 0xFFFC0000u : 0x40000u;
    *W(c->r[16] + 96) = ARG(0);
    ARG(0) = c->r[16]; c->r[5] = 0x12; c->r[31] = 0x0892C0C4u; f_088616EC(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0892C0CCu; f_08837098(c);
    frame_s0_out(c);
}

/* (fighter): +196 = 1, 0x0887D144, 0x0886D468, 0x088370D8, +0x334, +123 and +824 cleared, +82 = 1200,
 * then 0x088616EC (fighter, 0x1A) (0x20 frame). */
SFA_FUNC(0892DD30, start_196_count_82_1200) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 1;
    *B(c->r[16] + 196) = 1;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x0892DD50u; f_0887D144(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0892DD58u; f_0886D468(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0892DD60u; f_088370D8(c);
    ARG(0) = c->r[16] + 0x334;
    *W(ARG(0)) = 0;
    ARG(0) = 0;
    *B(c->r[16] + 123) = 0;
    c->r[5] = 0x4B0;
    *W(c->r[16] + 824) = 0;
    *H(c->r[16] + 82) = 0x4B0;
    ARG(0) = c->r[16]; c->r[5] = 0x1A; c->r[31] = 0x0892DD8Cu; f_088616EC(c);
    frame_s0_out(c);
}

/* (fighter): when its +76 is set, +196 = 2, +237 = 1 when +81 is set (else -1), +622 = 60 and
 * 0x0887FD2C (fighter, 0x1F, 0x4B); then 0x08861848 (0x20 frame). */
SFA_FUNC(0892DD9C, if_76_196_2_fd2c_4b) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 76);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = 2;
        *B(c->r[16] + 196) = 2;
        c->r[5] = (uint32_t)S8(c->r[16] + 81);
        ARG(0) = c->r[5] != 0 ? 1 : 0xFFFFFFFFu;
        c->r[5] = 0x3C;
        *B(c->r[16] + 237) = (uint8_t)ARG(0);
        *B(c->r[16] + 622) = 0x3C;
        ARG(0) = c->r[16];
        c->r[5] = 0x1F;
        c->r[6] = 0x4B; c->r[31] = 0x0892DDE8u; f_0887FD2C(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0892DDF0u; f_08861848(c);
    frame_s0_out(c);
}

void f_0886A2D8(Cpu *c); void f_08828C04(Cpu *c); void f_088768F0(Cpu *c); void f_0882196C(Cpu *c);
void f_08821044(Cpu *c); void f_0886CA2C(Cpu *c); void f_0886AE04(Cpu *c);

/* (fighter): when 0x0886A2D8 says so and it stands (+7 and +73 clear) with +196 not yet 7: +7 cleared,
 * +196 = 7, +197 cleared, facing (+11) from +697 and 0x08828C04 (0x20 frame). */
SFA_FUNC(0892E3FC, a2d8_196_7_8c04) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0892E410u; f_0886A2D8(c);
    if (c->r[2] == 0) { frame_s0_out(c); return; }
    ARG(0) = *B(c->r[16] + 7);
    if (ARG(0) != 0) { frame_s0_out(c); return; }
    ARG(0) = (uint32_t)S8(c->r[16] + 73);
    if (ARG(0) != 0) { frame_s0_out(c); return; }
    c->r[5] = (uint32_t)S8(c->r[16] + 196);
    ARG(0) = 7;
    if (c->r[5] == 7) { frame_s0_out(c); return; }
    *B(c->r[16] + 7) = 0;
    c->r[5] = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 196) = 7;
    *B(c->r[16] + 197) = 0;
    *B(c->r[16] + 11) = (uint8_t)c->r[5];
    ARG(0) = c->r[16]; c->r[31] = 0x0892E45Cu; f_08828C04(c);
    frame_s0_out(c);
}

/* (fighter): 0x08862004; when it says so, +7 one up, it lands (y +22 its floor +132; +20, +73 and +235
 * cleared) and 0x088616EC (fighter, 2); else 0x08861848 (0x20 frame). */
SFA_FUNC(08938E78, f2004_up_land_16ec_2) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08938E8Cu; f_08862004(c);
    if (c->r[2] == 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x08938ED0u; f_08861848(c);
    } else {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S16(c->r[16] + 132);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *H(c->r[16] + 22) = (uint16_t)c->r[5];
        *H(c->r[16] + 20) = 0;
        *B(c->r[16] + 73) = 0;
        *B(c->r[16] + 235) = 0;
        ARG(0) = c->r[16]; c->r[5] = 2; c->r[31] = 0x08938EC0u; f_088616EC(c);
    }
    frame_s0_out(c);
}

/* (fighter): y (+20) by +100, +100 sped by +108; once y (+22) is below 40, steps 3, 0, 0, 0 and +20
 * cleared; then 0x088768F0 (0x20 frame). */
SFA_FUNC(0893A330, rise_until_40_68f0) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 20);
    c->r[6] = *W(ARG(0) + 100);
    c->r[7] = *W(ARG(0) + 108);
    c->r[5] += c->r[6];
    *W(ARG(0) + 20) = c->r[5];
    c->r[5] = *H(ARG(0) + 22);
    c->r[6] += c->r[7];
    c->r[5] = (int32_t)c->r[5] < 40;
    *W(c->r[29] + 16) = c->r[31];
    *W(ARG(0) + 100) = c->r[6];
    if (c->r[5] != 0) {
        c->r[5] = 3;
        *B(ARG(0) + 4) = 3;
        *B(ARG(0) + 5) = 0;
        *B(ARG(0) + 6) = 0;
        *B(ARG(0) + 7) = 0;
        *H(ARG(0) + 20) = 0;
    }
    c->r[31] = 0x0893A384u; f_088768F0(c);
    frame_out(c);
}

/* (obj): +14 from its owner (+88), thrown toward the owner's partner (+96 = the x gap (+16) >> sh,
 * +104 0, +100 0x30000, +108 -0xA000), then 0x0882196C (obj, the word at 0x08A6F198) (0x20 frame).
 * Two copies. */
static void throw_to_partner_at(Cpu *c, int sh, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 88);
    c->r[6] = *B(c->r[5] + 14);
    c->r[7] = *W(c->r[5] + 92);
    *B(ARG(0) + 14) = (uint8_t)c->r[6];
    c->r[6] = *W(c->r[7] + 16);
    c->r[5] = *W(c->r[5] + 16);
    c->r[5] = c->r[6] - c->r[5];
    *W(ARG(0) + 104) = 0;
    c->r[5] = (uint32_t)((int32_t)c->r[5] >> sh);
    *W(ARG(0) + 96) = c->r[5];
    c->r[5] = 0x30000;
    *W(ARG(0) + 100) = 0x30000;
    c->r[5] = 0xFFFF6000u;
    *W(ARG(0) + 108) = 0xFFFF6000u;
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = *W(0x08A6F198u);
    c->r[31] = back; f_0882196C(c);
    frame_out(c);
}
SFA_FUNC(0893AAF4, throw_to_partner_6) { throw_to_partner_at(c, 6, 0x0893AB48u); }
SFA_FUNC(0893AB88, throw_to_partner_7) { throw_to_partner_at(c, 7, 0x0893ABDCu); }

/* (obj): its count at +83 one down; once it is below zero its step (+4) one up, else 0x08821044 and
 * 0x088219B0 (0x20 frame). */
SFA_FUNC(0893B140, count_83_or_1044_19b0) {
    c->r[29] -= 0x20;
    c->r[5] = ARG(0) + 0x53;
    c->r[6] = (uint32_t)S8(c->r[5]);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[6] - 1;
    c->r[6] = ARG(0) << 24;
    *B(c->r[5]) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[6] >> 24);
    *W(c->r[29] + 20) = c->r[31];
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = *B(c->r[16] + 4) + 1u;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
    } else {
        ARG(0) = c->r[16]; c->r[31] = 0x0893B17Cu; f_08821044(c);
        ARG(0) = c->r[16]; c->r[31] = 0x0893B184u; f_088219B0(c);
    }
    frame_s0_out(c);
}

/* (fighter): +7 one up, +83 = 50, +596 and +1146 = 1, 0x0887D144, 0x0886D468, 0x088370D8, then
 * 0x088616EC (fighter, 0x19) (0x20 frame). */
SFA_FUNC(0893EC8C, up_83_596_four_calls_19) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7) + 1u;
    c->r[5] = c->r[16] + 0x52;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = 0x32;
    c->r[5] += 1;
    *B(c->r[5]) = 0x32;
    ARG(0) = 1;
    *B(c->r[16] + 596) = 1;
    *B(c->r[16] + 1146) = 1;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x0893ECCCu; f_0887D144(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0893ECD4u; f_0886D468(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0893ECDCu; f_088370D8(c);
    ARG(0) = c->r[16]; c->r[5] = 0x19; c->r[31] = 0x0893ECE8u; f_088616EC(c);
    frame_s0_out(c);
}

/* (fighter): +7 one up, 0x0886CA2C (fighter, 3); when 0x0886AE04 (fighter, 0x5E) says so, +7 = 2 and
 * 0x088616EC (fighter, 6), else 0x088616EC (fighter, 3) (0x20 frame). */
SFA_FUNC(089402FC, up_ca2c_ae04_5e_6_or_3) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *B(c->r[16] + 7) + 1u;
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 3; c->r[31] = 0x08940320u; f_0886CA2C(c);
    ARG(0) = c->r[16]; c->r[5] = 0x5E; c->r[31] = 0x0894032Cu; f_0886AE04(c);
    int no = c->r[2] == 0;
    ARG(0) = c->r[16];
    if (no) { c->r[5] = 3; c->r[31] = 0x08940358u; f_088616EC(c); }
    else {
        ARG(0) = 2;
        *B(c->r[16] + 7) = 2;
        ARG(0) = c->r[16]; c->r[5] = 6; c->r[31] = 0x08940348u; f_088616EC(c);
    }
    frame_s0_out(c);
}

void f_08821424(Cpu *c); void f_0886DDCC(Cpu *c); void f_0886E294(Cpu *c); void f_08961448(Cpu *c);

/* (fighter): v0 = 1 when it is at steps 1, 1, 1, 1 with +73 and +702 clear and +112 not below zero,
 * else 0. */
SFA_FUNC(08953C58, at_steps_1111_free_b) {
    c->r[5] = *B(ARG(0) + 6);
    c->r[6] = *B(ARG(0) + 7);
    c->r[5] <<= 8;
    c->r[7] = *B(ARG(0) + 4);
    c->r[8] = *B(ARG(0) + 5);
    c->r[5] |= c->r[6];
    c->r[6] = c->r[7] << 24;
    c->r[7] = c->r[8] << 16;
    c->r[6] |= c->r[7];
    c->r[5] |= c->r[6];
    c->r[6] = 0x01010101u;
    c->r[2] = 0;
    if (c->r[5] != 0x01010101u) return;
    c->r[5] = (uint32_t)S8(ARG(0) + 73);
    if (c->r[5] != 0) return;
    c->r[5] = (uint32_t)S8(ARG(0) + 702);
    if (c->r[5] != 0) return;
    ARG(0) = (uint32_t)S16(ARG(0) + 112);
    if ((int32_t)ARG(0) < 0) return;
    c->r[2] = 1;
}


/* (obj): at its owner's (+88) place (+16, +20), then moved by (-0x4B, 0) when its +3 is set, else
 * (-0x6C, 0x40); the x mirrored when it faces right (+11 set). */
SFA_FUNC(089419F0, on_owner_moved_by_3) {
    c->r[5] = *W(ARG(0) + 88);
    c->r[6] = *W(c->r[5] + 16);
    c->r[7] = *B(ARG(0) + 3);
    *W(ARG(0) + 16) = c->r[6];
    c->r[5] = *W(c->r[5] + 20);
    *W(ARG(0) + 20) = c->r[5];
    c->r[5] = (uint32_t)S16(ARG(0) + 22);
    if (c->r[7] != 0) c->r[6] = 0xFFFFFFB5u;
    else { c->r[6] = 0xFFFFFF94u; c->r[5] += 0x40; }
    c->r[7] = *B(ARG(0) + 11);
    if (c->r[7] != 0) c->r[6] = (uint32_t)((int32_t)((0 - c->r[6]) << 16) >> 16);
    c->r[7] = (uint32_t)S16(ARG(0) + 18);
    *H(ARG(0) + 22) = (uint16_t)c->r[5];
    c->r[5] = c->r[7] + c->r[6];
    *H(ARG(0) + 18) = (uint16_t)c->r[5];
}

/* (fighter): 0x08862004; once +100 is below zero, step 4, +104 = 0 and +108 the word for its +194 at
 * 0x08A76314; then 0x08861848 and 0x0886DDCC (0x20 frame). */
SFA_FUNC(0894461C, f2004_falling_step_4_6314) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08944630u; f_08862004(c);
    ARG(0) = *W(c->r[16] + 100);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 194);
        c->r[5] = 4;
        *B(c->r[16] + 7) = 4;
        c->r[5] = 0x08A76314u;
        ARG(0) = *W((ARG(0) << 2) + c->r[5]);
        *W(c->r[16] + 104) = 0;
        *W(c->r[16] + 108) = ARG(0);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0894466Cu; f_08861848(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08944674u; f_0886DDCC(c);
    frame_s0_out(c);
}

/* (fighter): when its +76 is set, +7 = 2, +237 = 1 when +81 is set (else -1) and 0x0887FD2C (fighter,
 * -36, 0x2B); then 0x08861848 (0x20 frame). */
SFA_FUNC(08945404, if_76_fd2c_2b) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 76);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = 2;
        c->r[5] = (uint32_t)S8(c->r[16] + 81);
        *B(c->r[16] + 7) = 2;
        ARG(0) = c->r[5] != 0 ? 1 : 0xFFFFFFFFu;
        *B(c->r[16] + 237) = (uint8_t)ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = 0xFFFFFFDCu;
        c->r[6] = 0x2B; c->r[31] = 0x08945450u; f_0887FD2C(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08945458u; f_08861848(c);
    frame_s0_out(c);
}

/* (fighter): 0x08861848; unless its +76 is set, step 3, +237 cleared, and +573 = 4 (0 when its +194, or
 * 0x0886E294's answer when its +81 is set, is 3) (0x20 frame). */
SFA_FUNC(08945468, f61848_step_3_573_by_kind) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0894547Cu; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 76);
    int set = ARG(0) != 0;
    ARG(0) = 3;
    if (!set) {
        *B(c->r[16] + 7) = 3;
        *B(c->r[16] + 237) = 0;
        ARG(0) = c->r[16]; c->r[31] = 0x08945498u; f_0886E294(c);
        c->r[5] = (uint32_t)S8(c->r[16] + 81);
        ARG(0) = c->r[2];
        if (c->r[5] == 0) ARG(0) = (uint32_t)S8(c->r[16] + 194);
        c->r[5] = 4;
        *B(c->r[16] + 573) = 4;
        c->r[5] = 3;
        if (ARG(0) == 3) *B(c->r[16] + 573) = 0;
    }
    frame_s0_out(c);
}

/* (obj): one step of its flight: y (+20) by +100 sped by +108; x (+16) by +96 its way (+11), +96 slowed
 * by +104 and both cleared below zero. */
SFA_FUNC(089455BC, fly_step_slowing_b) {
    c->r[5] = *W(ARG(0) + 20);
    c->r[6] = *W(ARG(0) + 100);
    c->r[7] = *W(ARG(0) + 108);
    c->r[5] += c->r[6];
    *W(ARG(0) + 20) = c->r[5];
    c->r[5] = c->r[6] + c->r[7];
    c->r[6] = *W(ARG(0) + 96);
    *W(ARG(0) + 100) = c->r[5];
    c->r[7] = *B(ARG(0) + 11);
    c->r[5] = c->r[7] == 0 ? 0 - c->r[6] : c->r[6];
    c->r[7] = *W(ARG(0) + 16);
    c->r[8] = *W(ARG(0) + 104);
    c->r[5] = c->r[7] + c->r[5];
    *W(ARG(0) + 16) = c->r[5];
    c->r[5] = c->r[6] + c->r[8];
    *W(ARG(0) + 96) = c->r[5];
    if ((int32_t)c->r[5] < 0) { *W(ARG(0) + 104) = 0; *W(ARG(0) + 96) = 0; }
}

/* (fighter): 0x08961448; when it answers below zero and y (+22) is not past its floor (+132), step 3, it
 * lands there (+20, +73 cleared) and 0x088616EC (fighter, 0x2C); else 0x08861848 (0x20 frame). */
SFA_FUNC(0895D740, f1448_land_16ec_2c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0895D754u; f_08961448(c);
    if ((int32_t)c->r[2] < 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
        int past = c->r[5] != 0;
        c->r[5] = 3;
        if (!past) {
            *B(c->r[16] + 7) = 3;
            *H(c->r[16] + 22) = (uint16_t)ARG(0);
            *H(c->r[16] + 20) = 0;
            *B(c->r[16] + 73) = 0;
            ARG(0) = c->r[16]; c->r[5] = 0x2C; c->r[31] = 0x0895D78Cu; f_088616EC(c);
            frame_s0_out(c);
            return;
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0895D79Cu; f_08861848(c);
    frame_s0_out(c);
}

void f_0896A34C(Cpu *c);

/* (fighter): 0x08961448; once y (+22) is not past its floor (+132), step 4, it lands there (+20, +73
 * and +262 cleared) and 0x088616EC (fighter, 0x2C); else 0x08861848 (0x20 frame). */
SFA_FUNC(0895F1E4, f1448_land_step_4_2c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0895F1F8u; f_08961448(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
    int past = c->r[5] != 0;
    c->r[5] = 4;
    if (past) {
        ARG(0) = c->r[16]; c->r[31] = 0x0895F214u; f_08861848(c);
    } else {
        *B(c->r[16] + 7) = 4;
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        *H(c->r[16] + 20) = 0;
        *B(c->r[16] + 73) = 0;
        *B(c->r[16] + 262) = 0;
        ARG(0) = c->r[16]; c->r[5] = 0x2C; c->r[31] = 0x0895F23Cu; f_088616EC(c);
    }
    frame_s0_out(c);
}

/* (fighter): y (+22) to its floor (+132) unless past it (+20 cleared), step 3, its speeds set (+96
 * -0x8000, +104 0, +100 0x80000, +108 -0x8000), then 0x088616EC (fighter, 9 + +194) (0x20 frame). */
SFA_FUNC(0895F288, land_step_3_jump_16ec_9) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S16(ARG(0) + 132);
    c->r[6] = (uint32_t)S16(ARG(0) + 22);
    *W(c->r[29] + 16) = c->r[31];
    c->r[6] = (int32_t)c->r[5] < (int32_t)c->r[6];
    if (c->r[6] == 0) {
        *H(ARG(0) + 22) = (uint16_t)c->r[5];
        *H(ARG(0) + 20) = 0;
    }
    c->r[5] = 3;
    c->r[6] = 0xFFFF8000u;
    *B(ARG(0) + 7) = 3;
    *W(ARG(0) + 96) = 0xFFFF8000u;
    c->r[5] = (uint32_t)S8(ARG(0) + 194);
    *W(ARG(0) + 104) = 0;
    c->r[7] = 0x80000;
    *W(ARG(0) + 100) = 0x80000;
    c->r[5] += 9;
    *W(ARG(0) + 108) = 0xFFFF8000u;
    c->r[5] &= 0xFFFF;
    c->r[31] = 0x0895F2DCu; f_088616EC(c);
    frame_out(c);
}

/* (fighter): 0x0886469C when bit 7 of its +75 is set; else, when its +77 is set, x (+16) 0x38000 its way
 * (+11), then 0x08861848 (0x20 frame). */
SFA_FUNC(08962518, by_75_469c_or_step_x_38000_b) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)c->r[5] < 0) { c->r[31] = 0x08962534u; f_0886469C(c); frame_out(c); return; }
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    if (c->r[5] != 0) {
        c->r[7] = *B(ARG(0) + 11);
        c->r[6] = *W(ARG(0) + 16);
        c->r[5] = 0x38000;
        c->r[5] = c->r[7] != 0 ? c->r[6] + c->r[5] : c->r[6] - c->r[5];
        *W(ARG(0) + 16) = c->r[5];
    }
    c->r[31] = 0x08962578u; f_08861848(c);
    frame_out(c);
}


/* (fighter): 0x0896A34C; once y (+22) is not past its floor (+132), it lands there (+7 one up; +20, +73
 * cleared); then 0x08861848 unless its +77 is set (0x20 frame). */
SFA_FUNC(0896858C, a34c_land_unless_77) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089685A0u; f_0896A34C(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (c->r[5] == 0) {
        c->r[5] = *B(c->r[16] + 7);
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        ARG(0) = c->r[5] + 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *H(c->r[16] + 20) = 0;
        *B(c->r[16] + 73) = 0;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = 0x089685E0u; f_08861848(c); }
    frame_s0_out(c);
}

/* (fighter): when bit 7 of its +75 is set, +7 one up, +82 = 2 and 0x0886163C (fighter, 0x38 + +376);
 * else 0x08861848 (0x20 frame). */
SFA_FUNC(0896B138, by_75_163c_by_376) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)c->r[5] >= 0) { c->r[31] = 0x0896B194u; f_08861848(c); frame_out(c); return; }
    c->r[5] = *B(ARG(0) + 7);
    c->r[6] = 2;
    c->r[5] += 1;
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    c->r[5] = ARG(0) + 0x52;
    *B(c->r[5]) = 2;
    c->r[5] = (uint32_t)S8(ARG(0) + 376) & 0xFFFF;
    c->r[5] = (c->r[5] + 0x38) & 0xFFFF;
    c->r[31] = 0x0896B180u; f_0886163C(c);
    frame_out(c);
}

/* (fighter): when bit 7 of its +75 is set, its count at +82 one down, and once it is below zero steps
 * 1, 0, 0, 0, +656 cleared and 0x0886163C (fighter, 0); otherwise 0x08861848 (0x20 frame). */
SFA_FUNC(0896B1A0, by_75_count_82_steps_1) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    int high = (int32_t)c->r[5] < 0;
    c->r[5] = ARG(0) + 0x52;
    if (high) {
        c->r[6] = (uint32_t)S8(c->r[5]) - 1;
        c->r[7] = c->r[6] << 24;
        *B(c->r[5]) = (uint8_t)c->r[6];
        c->r[5] = (uint32_t)((int32_t)c->r[7] >> 24);
        int left = (int32_t)c->r[5] >= 0;
        c->r[5] = 1;
        if (!left) {
            *B(ARG(0) + 4) = 1;
            *B(ARG(0) + 5) = 0;
            *B(ARG(0) + 6) = 0;
            *B(ARG(0) + 7) = 0;
            *B(ARG(0) + 656) = 0;
            c->r[5] = 0; c->r[31] = 0x0896B1ECu; f_0886163C(c);
            frame_out(c);
            return;
        }
    }
    c->r[31] = 0x0896B200u; f_08861848(c);
    frame_out(c);
}

/* (fighter): 0x08861848; then, once the object its owner (+92) keeps at +228 is at +5 2 or more and
 * falling (+100 below zero), +7 one up and 0x0886163C (fighter, 0x4F) (s0, s1 kept, 0x20 frame). */
SFA_FUNC(0896BBDC, f61848_when_228_falls_163c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *W(c->r[16] + 92);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[5] + 228);
    c->r[31] = 0x0896BBFCu; f_08861848(c);
    ARG(0) = *B(c->r[17] + 5);
    ARG(0) = (int32_t)ARG(0) < 2;
    if (ARG(0) == 0) {
        ARG(0) = *W(c->r[17] + 100);
        if ((int32_t)ARG(0) < 0) {
            c->r[5] = *B(c->r[16] + 7);
            ARG(0) = c->r[16];
            c->r[5] += 1;
            *B(c->r[16] + 7) = (uint8_t)c->r[5];
            c->r[5] = 0x4F; c->r[31] = 0x0896BC30u; f_0886163C(c);
        }
    }
    tail_s0_s1(c);
}

void f_0896F62C(Cpu *c); void f_08971D6C(Cpu *c); void f_08864740(Cpu *c); void f_08978890(Cpu *c);
void f_0887C614(Cpu *c);

/* (fighter): +7 one up, +262 = 1, its count at +254 one down unless +80 is set, +235 and +696
 * cleared, then 0x088616EC (fighter, kA, or kB when bit 1 of +290 is set) (0x20 frame). Two copies. */
static void up_count_254_16ec_by_290_at(Cpu *c, uint32_t kA, uint32_t kB, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 7) + 1u;
    *B(ARG(0) + 7) = (uint8_t)c->r[6];
    c->r[6] = (uint32_t)S8(ARG(0) + 80);
    c->r[7] = 1;
    c->r[5] = kA;
    *W(c->r[29] + 16) = c->r[31];
    *B(ARG(0) + 262) = 1;
    if (c->r[6] == 0) {
        c->r[6] = (uint32_t)S8(ARG(0) + 254) - 1;
        *B(ARG(0) + 254) = (uint8_t)c->r[6];
    }
    c->r[6] = *H(ARG(0) + 290);
    *B(ARG(0) + 235) = 0;
    *B(ARG(0) + 696) = 0;
    c->r[6] &= 2;
    if (c->r[6] != 0) c->r[5] = kB;
    c->r[31] = back; f_088616EC(c);
    frame_out(c);
}
SFA_FUNC(08964920, up_count_254_16ec_by_290_b) { up_count_254_16ec_by_290_at(c, 0x24, 0x25, 0x08964974u); }
SFA_FUNC(0897D4EC, up_count_254_16ec_1a_1b) { up_count_254_16ec_by_290_at(c, 0x1A, 0x1B, 0x0897D540u); }

/* (obj): unless the round's +37 or +78 is set, the handler the table given holds for its byte +o,
 * called; then 0x08821424 (0x20 frame). Two copies. */
static void step_unless_round_at(Cpu *c, int o, uint32_t table, uint32_t b_call, uint32_t b_1424) {
    c->r[29] -= 0x20;
    c->r[5] = 0x092E1228u;
    c->r[6] = (uint32_t)S8(c->r[5] + 37);
    c->r[5] = (uint32_t)S8(c->r[5] + 78);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[6] | c->r[5];
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + o);
        c->r[5] = table;
        c->r[5] = *W((ARG(0) << 2) + c->r[5]);
        ARG(0) = c->r[16]; c->r[31] = b_call; rt_call_indirect(c, c->r[5]);
    }
    ARG(0) = c->r[16]; c->r[31] = b_1424; f_08821424(c);
    frame_s0_out(c);
}
SFA_FUNC(08941270, step_5_467c_unless_round) { step_unless_round_at(c, 5, 0x08A7467Cu, 0x089412BCu, 0x089412C4u); }
SFA_FUNC(089806F0, step_6_2858_unless_round) { step_unless_round_at(c, 6, 0x08A92858u, 0x0898073Cu, 0x08980744u); }

/* (fighter): 0x0896F62C; once +100 is below zero, +7 one up, +96 = -0x10000, +104 = 0x1000 and
 * 0x088616EC (fighter, 5); else 0x08861848 (0x20 frame). */
SFA_FUNC(0896CF1C, f62c_falling_16ec_5) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0896CF30u; f_0896F62C(c);
    ARG(0) = *W(c->r[16] + 100);
    if ((int32_t)ARG(0) >= 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x0896CF74u; f_08861848(c);
    } else {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 0xFFFF0000u;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = 0x1000;
        *W(c->r[16] + 96) = 0xFFFF0000u;
        *W(c->r[16] + 104) = 0x1000;
        ARG(0) = c->r[16]; c->r[5] = 5; c->r[31] = 0x0896CF64u; f_088616EC(c);
    }
    frame_s0_out(c);
}

/* (obj): 0x08971D6C; step 2 when bit 7 of its +75 is set; else 0x088219B0 and 0x088215C4 when bit 0 of
 * the sum of the bytes at 0x08E7594B and 0x08E75952 is set (0x20 frame). */
SFA_FUNC(08971598, d6c_by_75_end_or_19b0) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089715ACu; f_08971D6C(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    int high = (int32_t)ARG(0) < 0;
    ARG(0) = 2;
    if (high) *B(c->r[16] + 4) = 2;
    else {
        ARG(0) = 0x08E75910u;
        c->r[5] = (uint32_t)S8(ARG(0) + 59);
        ARG(0) = (uint32_t)S8(ARG(0) + 66);
        ARG(0) = (c->r[5] + ARG(0)) & 1;
        if (ARG(0) != 0) {
            ARG(0) = c->r[16]; c->r[31] = 0x089715E0u; f_088219B0(c);
            ARG(0) = c->r[16]; c->r[31] = 0x089715E8u; f_088215C4(c);
        }
    }
    frame_s0_out(c);
}

/* (fighter): 0x08864740 when bit 7 of its +75 is set; else, when its +77 is set, +77 cleared,
 * 0x0886B144 (fighter, 0x56), 0x08861848 and 0x0886DDCC; else 0x08978890 (0x20 frame). */
SFA_FUNC(089776C8, by_75_4740_or_77_b144_56) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[5] & 0x80;
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) != 0) { ARG(0) = c->r[16]; c->r[31] = 0x089776F0u; f_08864740(c); frame_s0_out(c); return; }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = 0x08977708u; f_08978890(c); frame_s0_out(c); return; }
    *B(c->r[16] + 77) = 0;
    ARG(0) = c->r[16]; c->r[5] = 0x56; c->r[31] = 0x0897771Cu; f_0886B144(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08977724u; f_08861848(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0897772Cu; f_0886DDCC(c);
    frame_s0_out(c);
}

/* (fighter): the handler for its +692 from the table at 0x08A92400 (0x08A9241C when the round's +5 is
 * set), called (0x20 frame). */
SFA_FUNC(0897A230, step_692_by_round_5) {
    c->r[29] -= 0x20;
    c->r[6] = 0x092E0000u;
    c->r[5] = (uint32_t)S8(ARG(0) + 692);
    c->r[6] = 0x092E1228u;
    c->r[6] = (uint32_t)S8(c->r[6] + 5);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] <<= 2;
    if (c->r[6] != 0) { c->r[6] = 0x08A9241Cu; c->r[31] = 0x0897A28Cu; }
    else { c->r[6] = 0x08A92400u; c->r[31] = 0x0897A268u; }
    c->r[5] = *W(c->r[5] + c->r[6]);
    rt_call_indirect(c, c->r[5]);
    frame_out(c);
}

/* (fighter): 0x08862004; when it says so, +7 one up, +74 = 1, it lands (y +20 its floor +132, +73
 * cleared) and 0x0887C614; then 0x08861848 (0x20 frame). */
SFA_FUNC(0897B344, f2004_up_74_land_c614) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0897B358u; f_08862004(c);
    if (c->r[2] == 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x0897B368u; f_08861848(c);
    } else {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S16(c->r[16] + 132);
        ARG(0) += 1;
        c->r[6] = 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 74) = 1;
        ARG(0) = c->r[5] << 16;
        *W(c->r[16] + 20) = ARG(0);
        *B(c->r[16] + 73) = 0;
        ARG(0) = c->r[16]; c->r[31] = 0x0897B398u; f_0887C614(c);
        ARG(0) = c->r[16]; c->r[31] = 0x0897B3A0u; f_08861848(c);
    }
    frame_s0_out(c);
}

/* (fighter): when its +77 is set, +7 one up, +77 cleared, in the air (+73 = 1) and its speeds set (+96
 * 0x20000, +104 0, +100 0x60000, +108 -0xA800); then 0x08861848 (0x20 frame). */
SFA_FUNC(08983818, if_77_jump_60000) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] != 0) {
        c->r[5] = *B(ARG(0) + 7) + 1u;
        c->r[6] = 1;
        *B(ARG(0) + 7) = (uint8_t)c->r[5];
        *B(ARG(0) + 77) = 0;
        *B(ARG(0) + 73) = 1;
        c->r[5] = 0x20000;
        *W(ARG(0) + 96) = 0x20000;
        *W(ARG(0) + 104) = 0;
        c->r[5] = 0x60000;
        *W(ARG(0) + 100) = 0x60000;
        c->r[5] = 0xFFFF5800u;
        *W(ARG(0) + 108) = 0xFFFF5800u;
    }
    c->r[31] = 0x0898386Cu; f_08861848(c);
    frame_out(c);
}

void f_08987404(Cpu *c); void f_089885CC(Cpu *c); void f_0899311C(Cpu *c); void f_0898EFC4(Cpu *c);

/* (fighter): v0 = 0 when its +386 is 1 or its +366 is below 48; else v0 = 1, and while +375 is below 16
 * and the half-word at 0x092E1228 is 0x1C, the byte at +0x341 = -1 and +236 = 15. */
SFA_FUNC(08984638, check_366_set_341) {
    c->r[5] = (uint32_t)S8(ARG(0) + 386);
    c->r[2] = 1;
    if (c->r[5] == 1) { c->r[2] = 0; return; }
    c->r[5] = (uint32_t)S16(ARG(0) + 366);
    c->r[5] = (int32_t)c->r[5] < 48;
    if (c->r[5] != 0) { c->r[2] = 0; return; }
    c->r[5] = (uint32_t)S8(ARG(0) + 375);
    c->r[5] = (int32_t)c->r[5] < 16;
    c->r[6] = 0x092E0000u;
    if (c->r[5] == 0) return;
    c->r[6] = (uint32_t)S16(0x092E1228u);
    c->r[5] = 0x1C;
    int match = c->r[6] == 0x1C;
    c->r[5] = 0xFFFFFFFFu;
    if (!match) return;
    c->r[6] = ARG(0) + 0x33C;
    *B(c->r[6] + 5) = 0xFF;
    c->r[5] = 0xF;
    *B(ARG(0) + 236) = 0xF;
}

/* (fighter): when bit 7 of its +75 is set, +7 one up, +38 = 7, +82 = 60 and 0x088616EC (fighter, 0xD);
 * else 0x08987404 and 0x08861848 (0x20 frame). */
SFA_FUNC(08986C78, by_75_16ec_d_or_7404) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 7;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = 0x3C;
        *H(c->r[16] + 38) = 7;
        *H(c->r[16] + 82) = 0x3C;
        ARG(0) = c->r[16]; c->r[5] = 0xD; c->r[31] = 0x08986CB8u; f_088616EC(c);
    } else {
        ARG(0) = c->r[16]; c->r[31] = 0x08986CC8u; f_08987404(c);
        ARG(0) = c->r[16]; c->r[31] = 0x08986CD0u; f_08861848(c);
    }
    frame_s0_out(c);
}

/* (obj): steps 2, 0, 0, 0 while the round's +42 is set; else the handler the table at 0x08A94838 holds
 * for its +5, called (0x20 frame). */
SFA_FUNC(089886D8, by_round_42_end_or_step_5) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(0x092E1228u + 42);
    *W(c->r[29] + 16) = c->r[31];
    int set = c->r[5] != 0;
    c->r[5] = 2;
    if (set) {
        *B(ARG(0) + 4) = 2;
        *B(ARG(0) + 5) = 0;
        *B(ARG(0) + 6) = 0;
        *B(ARG(0) + 7) = 0;
        frame_out(c);
        return;
    }
    c->r[5] = *B(ARG(0) + 5);
    c->r[6] = 0x08A94838u;
    c->r[5] = *W((c->r[5] << 2) + c->r[6]);
    c->r[31] = 0x08988730u; rt_call_indirect(c, c->r[5]);
    frame_out(c);
}

/* (obj): while its +3 is its owner's (+88) +338, the handler the table at 0x08A94850 holds for its
 * step (+4), called, then 0x08821424; else 0x089885CC (0x20 frame). */
SFA_FUNC(08988B30, step_4850_if_owner_338) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 88);
    c->r[6] = *B(ARG(0) + 3);
    c->r[5] = (uint32_t)S8(c->r[5] + 338);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[6] != c->r[5]) {
        ARG(0) = c->r[16]; c->r[31] = 0x08988B58u; f_089885CC(c);
    } else {
        ARG(0) = *B(c->r[16] + 4);
        c->r[5] = 0x08A94850u;
        c->r[5] = *W((ARG(0) << 2) + c->r[5]);
        ARG(0) = c->r[16]; c->r[31] = 0x08988B80u; rt_call_indirect(c, c->r[5]);
        ARG(0) = c->r[16]; c->r[31] = 0x08988B88u; f_08821424(c);
    }
    frame_s0_out(c);
}

/* The end of a routine with ra kept at 16 (0x20 frame) (obj, step, other): x (+16) by +96; once its x
 * (+18) is within 0x50 of the other's, +5 = step + 1, +82 = 8 and 0x0882196C (obj, the word at
 * 0x08A94BB0 + o). Two copies. */
static void tail_near_other_picture_at(Cpu *c, int o, uint32_t back) {
    c->r[7] = *W(ARG(0) + 16);
    c->r[8] = *W(ARG(0) + 96);
    c->r[7] += c->r[8];
    *W(ARG(0) + 16) = c->r[7];
    c->r[7] = (uint32_t)S16(ARG(0) + 18);
    c->r[6] = (uint32_t)S16(c->r[6] + 18);
    c->r[6] = ((c->r[7] - c->r[6]) + 0x50) & 0xFFFF;
    c->r[6] = (int32_t)c->r[6] < 161;
    c->r[5] += 1;
    if (c->r[6] != 0) {
        *B(ARG(0) + 5) = (uint8_t)c->r[5];
        c->r[6] = 8;
        *H(ARG(0) + 82) = 8;
        c->r[5] = *W(0x08A94BB0u + o);
        c->r[31] = back; f_0882196C(c);
    }
    frame_out(c);
}
SFA_FUNC(0898E3EC, tail_near_other_picture_4bb4) { tail_near_other_picture_at(c, 4, 0x0898E438u); }
SFA_FUNC(0898E4B8, tail_near_other_picture_4bc0) { tail_near_other_picture_at(c, 16, 0x0898E504u); }


/* The end of a set-up with the fighter in s0 (s0, s1 kept, 0x20 frame): its partner (+600) is the
 * record at 0x092E47D0 (0x092E4C68 when bit 0 of its +337 is clear) when that one's +338 is 0x1F, else
 * none; none when its +337 is clear. */
SFA_FUNC(08993960, tail_partner_by_337) {
    ARG(0) = (uint32_t)S8(c->r[16] + 337);
    c->r[5] = ARG(0) & 1;
    if (ARG(0) == 0) { *W(c->r[16] + 600) = 0; tail_s0_s1(c); return; }
    ARG(0) = 0x1F;
    c->r[6] = c->r[5] == 0 ? 0x092E4C68u : 0x092E47D0u;
    c->r[5] = (uint32_t)S8(c->r[6] + 338);
    *W(c->r[16] + 600) = c->r[5] == 0x1F ? c->r[6] : 0;
    tail_s0_s1(c);
}

void f_08999428(Cpu *c); void f_08994834(Cpu *c); void f_0899CF6C(Cpu *c); void f_0886B68C(Cpu *c);
void f_0886E3CC(Cpu *c);

/* (fighter): v0 = 1 after act when it has a partner (+600), its +386 is clear, its +366 is 144 or more
 * and chk says so; else v0 = 0 (0x20 frame). Two copies. */
static void act_if_partner_ready_at(Cpu *c, void (*chk)(Cpu *), void (*act)(Cpu *), uint32_t b_chk, uint32_t b_act) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 600);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 386);
        if (ARG(0) == 0) {
            ARG(0) = (uint32_t)S16(c->r[16] + 366);
            ARG(0) = (int32_t)ARG(0) < 144;
            if (ARG(0) == 0) {
                ARG(0) = c->r[16]; c->r[31] = b_chk; chk(c);
                if (c->r[2] != 0) {
                    ARG(0) = c->r[16]; c->r[31] = b_act; act(c);
                    c->r[2] = 1;
                    frame_s0_out(c);
                    return;
                }
            }
        }
    }
    c->r[2] = 0;
    frame_s0_out(c);
}
SFA_FUNC(0898F2AC, efc4_if_partner_ready) { act_if_partner_ready_at(c, f_0899311C, f_0898EFC4, 0x0898F2E8u, 0x0898F2F8u); }
SFA_FUNC(08994B88, f4834_if_partner_ready) { act_if_partner_ready_at(c, f_08999428, f_08994834, 0x08994BC4u, 0x08994BD4u); }

/* (fighter): x (+16) by +96; once it reaches the target x (the word at +t), it is set there, the step
 * byte +s = 2, +82 = 15 and 0x088616EC (fighter, 0x2A) (0x20 frame). Two copies. */
static void slide_to_target_at(Cpu *c, int t, int s, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 16);
    c->r[7] = *W(ARG(0) + 96);
    c->r[5] += c->r[7];
    *W(ARG(0) + 16) = c->r[5];
    c->r[6] = 0;
    c->r[5] = *W(ARG(0) + t);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)c->r[7] < 0) c->r[6] = 0xFFFFFFFFu;
    c->r[7] = *W(ARG(0) + 16);
    c->r[7] = c->r[5] - c->r[7];
    c->r[6] ^= c->r[7];
    int before = (int32_t)c->r[6] >= 0;
    c->r[6] = 2;
    if (!before) {
        *B(ARG(0) + s) = 2;
        c->r[6] = 0xF;
        *W(ARG(0) + 16) = c->r[5];
        *H(ARG(0) + 82) = 0xF;
        c->r[5] = 0x2A; c->r[31] = back; f_088616EC(c);
    }
    frame_out(c);
}
SFA_FUNC(089A96D8, slide_to_104_step_7_b) { slide_to_target_at(c, 104, 7, 0x089A972Cu); }
SFA_FUNC(089A9AC4, slide_to_108_step_6_b) { slide_to_target_at(c, 108, 6, 0x089A9B18u); }

/* (fighter): 0x08862004; when it says so, +7 one up, it lands (y +20 its floor +132; +73, +262, +282
 * cleared) and 0x088616EC (fighter, 0x57); else 0x08861848 (0x20 frame). */
SFA_FUNC(08996F8C, f2004_up_land_16ec_57) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08996FA0u; f_08862004(c);
    if (c->r[2] == 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x08996FB0u; f_08861848(c);
    } else {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S16(c->r[16] + 132);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[5] << 16;
        *W(c->r[16] + 20) = ARG(0);
        *B(c->r[16] + 73) = 0;
        *B(c->r[16] + 262) = 0;
        *B(c->r[16] + 282) = 0;
        ARG(0) = c->r[16]; c->r[5] = 0x57; c->r[31] = 0x08996FE4u; f_088616EC(c);
    }
    frame_s0_out(c);
}

/* (fighter): 0x0899CF6C; when it answers below zero and y (+22) is not past its floor (+132), it lands
 * (y the floor, +7 one up, +20 and +73 cleared, +74 = 1) and 0x08861848 (0x20 frame). */
SFA_FUNC(0899AC64, cf6c_land_74_61848) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0899AC78u; f_0899CF6C(c);
    if ((int32_t)c->r[2] < 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
        if (c->r[5] == 0) {
            c->r[5] = *B(c->r[16] + 7);
            *H(c->r[16] + 22) = (uint16_t)ARG(0);
            ARG(0) = c->r[5] + 1;
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            *H(c->r[16] + 20) = 0;
            ARG(0) = 1;
            *B(c->r[16] + 73) = 0;
            *B(c->r[16] + 74) = 1;
            ARG(0) = c->r[16]; c->r[31] = 0x0899ACBCu; f_08861848(c);
        }
    }
    frame_s0_out(c);
}

/* (fighter): the high byte of its +82 one down; once that goes below zero, +7 one up and the round's +11
 * gets the fighter's bit (1 << +337); then 0x08861848 (0x20 frame). */
SFA_FUNC(0899CDE8, down_82_high_mark_round_11) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S16(ARG(0) + 82) - 0x100;
    *H(ARG(0) + 82) = (uint16_t)c->r[6];
    c->r[5] = (uint32_t)S16(ARG(0) + 82);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)c->r[5] < 0) {
        c->r[5] = *B(ARG(0) + 7) + 1u;
        c->r[6] = 0x092E0000u;
        *B(ARG(0) + 7) = (uint8_t)c->r[5];
        c->r[5] = 0x092E1228u;
        c->r[6] = (uint32_t)S8(ARG(0) + 337);
        c->r[7] = (uint32_t)S8(c->r[5] + 11);
        c->r[8] = 1;
        c->r[6] = c->r[8] << (c->r[6] & 31);
        c->r[6] = c->r[7] | c->r[6];
        *B(c->r[5] + 11) = (uint8_t)c->r[6];
    }
    c->r[31] = 0x0899CE3Cu; f_08861848(c);
    frame_out(c);
}

/* (fighter): when its +77 is set, +77 cleared, +7 one up, 0x0886B68C (fighter, 0x54) and 0x0886E3CC
 * (its owner +92, 9, 4) and (fighter, 9, 4); then 0x08861848 (0x20 frame). */
SFA_FUNC(089A18FC, if_77_b68c_54_two_e3cc) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 77) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; c->r[5] = 0x54; c->r[31] = 0x089A1930u; f_0886B68C(c);
        ARG(0) = *W(c->r[16] + 92); c->r[5] = 9; c->r[6] = 4; c->r[31] = 0x089A1940u; f_0886E3CC(c);
        ARG(0) = c->r[16]; c->r[5] = 9; c->r[6] = 4; c->r[31] = 0x089A1950u; f_0886E3CC(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089A1958u; f_08861848(c);
    frame_s0_out(c);
}

/* (fighter): when bit 7 of its +75 is set, steps 1, 0, 0, 0 and 0x0886163C (fighter, 0); else the
 * round's +35 = 24 once its +77 is set (+77 cleared), then 0x08861848 (0x20 frame). */
SFA_FUNC(089A9574, by_75_steps_1_or_round_35) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    int high = (int32_t)c->r[5] < 0;
    c->r[5] = 1;
    if (high) {
        *B(ARG(0) + 4) = 1;
        *B(ARG(0) + 5) = 0;
        *B(ARG(0) + 6) = 0;
        *B(ARG(0) + 7) = 0;
        c->r[5] = 0; c->r[31] = 0x089A95A0u; f_0886163C(c);
        frame_out(c);
        return;
    }
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    c->r[6] = 0x092E0000u;
    if (c->r[5] != 0) {
        *B(ARG(0) + 77) = 0;
        c->r[5] = 0x18;
        c->r[6] = 0x092E1228u;
        *B(c->r[6] + 35) = 0x18;
    }
    c->r[31] = 0x089A95D0u; f_08861848(c);
    frame_out(c);
}

void f_0882E138(Cpu *c); void f_088D3180(Cpu *c); void f_088D3B50(Cpu *c); void f_08863114(Cpu *c);
void f_088D3140(Cpu *c); void f_08861674(Cpu *c); void f_088D3A64(Cpu *c);

/* (fighter): +7 = 1, +543 = 2, pushed (+96 0x80000, +104 -0x8000), 0x0887D144, 0x0886D468, 0x088370D8,
 * then 0x088616EC (fighter, 0x26 + +194) (0x20 frame). */
SFA_FUNC(089AC614, push_80000_543_four_calls_26_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 1;
    c->r[5] = 2;
    *B(c->r[16] + 7) = 1;
    *B(c->r[16] + 543) = 2;
    ARG(0) = 0x80000;
    c->r[5] = 0xFFFF8000u;
    *W(c->r[16] + 96) = 0x80000;
    *W(c->r[16] + 104) = 0xFFFF8000u;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x089AC64Cu; f_0887D144(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089AC654u; f_0886D468(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089AC65Cu; f_088370D8(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16];
    c->r[5] = (c->r[5] + 0x26) & 0xFFFF;
    c->r[31] = 0x089AC670u; f_088616EC(c);
    frame_s0_out(c);
}

/* (fighter): +543 = 2; when its +77 is set, +7 = 2, +237 = 1 when +81 is set (else -1) and 0x0887FD2C
 * (fighter, -18, 0x30); then 0x08861848 (0x20 frame). */
SFA_FUNC(089AC680, set_543_if_77_fd2c_30_b) {
    c->r[29] -= 0x20;
    c->r[5] = 2;
    c->r[6] = (uint32_t)S8(ARG(0) + 77);
    *B(ARG(0) + 543) = 2;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[6] != 0) {
        ARG(0) = 2;
        *B(c->r[16] + 7) = 2;
        c->r[5] = (uint32_t)S8(c->r[16] + 81);
        ARG(0) = c->r[5] != 0 ? 1 : 0xFFFFFFFFu;
        *B(c->r[16] + 237) = (uint8_t)ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = 0xFFFFFFEEu;
        c->r[6] = 0x30; c->r[31] = 0x089AC6CCu; f_0887FD2C(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089AC6D4u; f_08861848(c);
    frame_s0_out(c);
}

/* (fighter): its count at +0x339 one down; when it runs out, +7 one up, the count back to 60,
 * 0x0882E138 and 0x08861848 (0x20 frame). */
SFA_FUNC(089AD4E4, count_339_e138_61848) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[16] + 0x334;
    c->r[5] = (uint32_t)S8(ARG(0) + 5) - 1;
    c->r[6] = c->r[5] << 24;
    *B(ARG(0) + 5) = (uint8_t)c->r[5];
    c->r[5] = (uint32_t)((int32_t)c->r[6] >> 24);
    *W(c->r[29] + 20) = c->r[31];
    if (c->r[5] == 0) {
        c->r[5] = *B(c->r[16] + 7) + 1u;
        c->r[6] = 0x3C;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        *B(ARG(0) + 5) = 0x3C;
        ARG(0) = c->r[16]; c->r[31] = 0x089AD530u; f_0882E138(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089AD538u; f_08861848(c);
    }
    frame_s0_out(c);
}

/* (obj): from its +3 of 3 on, +349 flipped and +13 = +349 + +350; then the handler the table at
 * 0x08AA2CF8 holds for its +5, called (0x20 frame). */
SFA_FUNC(089AF40C, blink_349_step_5_2cf8) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 3);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = (int32_t)c->r[5] < 3;
    if (c->r[5] == 0) {
        c->r[5] = (uint32_t)S8(ARG(0) + 349);
        c->r[6] = (uint32_t)S8(ARG(0) + 350);
        c->r[5] ^= 1;
        *B(ARG(0) + 349) = (uint8_t)c->r[5];
        c->r[5] = (uint32_t)S8(ARG(0) + 349) + c->r[6];
        *B(ARG(0) + 13) = (uint8_t)c->r[5];
    }
    c->r[5] = *B(ARG(0) + 5);
    c->r[6] = 0x08AA2CF8u;
    c->r[5] = *W((c->r[5] << 2) + c->r[6]);
    c->r[31] = 0x089AF460u; rt_call_indirect(c, c->r[5]);
    frame_out(c);
}

/* (fighter): +7 one up, +591 = 1, pushed (+96 0x18000, +104 0), +828 = 22, +832 = 0, 0x088D3180, then
 * 0x088616EC (fighter, 0) (0x20 frame). */
SFA_FUNC(089B44F4, up_push_18000_d3180) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7) + 1u;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    c->r[5] = 1;
    *B(c->r[16] + 591) = 1;
    ARG(0) = 0x18000;
    *W(c->r[16] + 96) = 0x18000;
    ARG(0) = 0x16;
    *W(c->r[16] + 104) = 0;
    *W(c->r[16] + 828) = 0x16;
    *W(c->r[16] + 832) = 0;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x089B453Cu; f_088D3180(c);
    ARG(0) = c->r[16]; c->r[5] = 0; c->r[31] = 0x089B4548u; f_088616EC(c);
    frame_s0_out(c);
}


/* The end of a routine with the fighter in s0 (0x20 frame): +7 one up, +123 cleared, +194 = 2, +235 =
 * 1, facing (+11) from +697, 0x08863114, 0x0886CA2C (fighter, +194), pushed (+96 0x100000, +104 0),
 * 0x088D3140, then 0x08861674 (fighter, 0x20). */
SFA_FUNC(089B8AB0, tail_up_push_100000_20) {
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = 2;
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 123) = 0;
    *B(c->r[16] + 194) = 2;
    ARG(0) = 1;
    c->r[5] = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 235) = 1;
    *B(c->r[16] + 11) = (uint8_t)c->r[5];
    ARG(0) = c->r[16]; c->r[31] = 0x089B8AE0u; f_08863114(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; c->r[31] = 0x089B8AECu; f_0886CA2C(c);
    ARG(0) = 0x100000;
    *W(c->r[16] + 96) = 0x100000;
    *W(c->r[16] + 104) = 0;
    ARG(0) = c->r[16]; c->r[31] = 0x089B8B00u; f_088D3140(c);
    ARG(0) = c->r[16]; c->r[5] = 0x20; c->r[31] = 0x089B8B0Cu; f_08861674(c);
    frame_s0_out(c);
}

/* The end of a routine with the fighter in s0 (s0, s1 kept, 0x20 frame): 0x088D3A64 (fighter, 0xA)
 * while its +508 is below 42; else step 2, +96 = 0x80000 its way (+11), +104 = 0 and 0x088D3A64
 * (fighter, 0xB). */
SFA_FUNC(089B8EA0, tail_by_508_3a64) {
    ARG(0) = (uint32_t)S16(c->r[16] + 508);
    ARG(0) = (int32_t)ARG(0) < 42;
    int low = ARG(0) != 0;
    ARG(0) = 2;
    if (low) ARG(0) = 0xA;
    else {
        *B(c->r[16] + 7) = 2;
        ARG(0) = 0x80000;
        *W(c->r[16] + 96) = 0x80000;
        ARG(0) = *B(c->r[16] + 11);
        *W(c->r[16] + 104) = 0;
        if (ARG(0) == 0) {
            ARG(0) = 0 - *W(c->r[16] + 96);
            *W(c->r[16] + 96) = ARG(0);
        }
        ARG(0) = 0xB;
    }
    c->r[5] = ARG(0);
    ARG(0) = c->r[16]; c->r[31] = 0x089B8EECu; f_088D3A64(c);
    tail_s0_s1(c);
}

void f_088D3EC0(Cpu *c); void f_088D31AC(Cpu *c); void f_0886469C(Cpu *c); void f_0886BB1C(Cpu *c);
void f_08862004(Cpu *c); void f_088D35D0(Cpu *c); void f_088D2DBC(Cpu *c); void f_088D3960(Cpu *c);
void f_088D3D94(Cpu *c); void f_08821368(Cpu *c); void f_088D2E04(Cpu *c); void f_089CB650(Cpu *c);

/* (obj): +24 from its owner (+88), +140 = the owner's +140 plus d; 0x088D3B50 (that) and, when it
 * answers no, the handler the table given holds for its step (+4), called (0x20 frame). Three copies. */
static void from_owner_3b50_step_at(Cpu *c, uint32_t d, uint32_t table, uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *W(c->r[16] + 88);
    c->r[5] = *H(ARG(0) + 24);
    *H(c->r[16] + 24) = (uint16_t)c->r[5];
    ARG(0) = (uint32_t)S8(ARG(0) + 140);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) += d;
    *B(c->r[16] + 140) = (uint8_t)ARG(0);
    c->r[31] = b1; f_088D3B50(c);
    if (c->r[2] == 0) {
        ARG(0) = *B(c->r[16] + 4);
        c->r[5] = table;
        c->r[5] = *W((ARG(0) << 2) + c->r[5]);
        ARG(0) = c->r[16]; c->r[31] = b2; rt_call_indirect(c, c->r[5]);
    }
    frame_s0_out(c);
}
SFA_FUNC(089B7C18, from_owner_3b50_step_7260) { from_owner_3b50_step_at(c, 0xFFFFFFFFu, 0x08AA7260u, 0x089B7C44u, 0x089B7C6Cu); }
SFA_FUNC(089C48A8, from_owner_3b50_step_1808) { from_owner_3b50_step_at(c, 0xFFFFFFFFu, 0x08AB1808u, 0x089C48D4u, 0x089C48FCu); }
SFA_FUNC(089C490C, from_owner_3b50_step_1818) { from_owner_3b50_step_at(c, 1, 0x08AB1818u, 0x089C4938u, 0x089C4960u); }

/* (fighter): 0x088D3EC0; 0x088D31AC once when its +76 is set (+76 cleared); then 0x0886469C when bit 7
 * of its +75 is set, else +7 cleared and +567 = -1 when 0x0886BB1C says so (0x20 frame). */
SFA_FUNC(089B8F1C, d3ec0_31ac_469c_or_bb1c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089B8F30u; f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 76);
    if (ARG(0) != 0) {
        *B(c->r[16] + 76) = 0;
        ARG(0) = c->r[16]; c->r[31] = 0x089B8F48u; f_088D31AC(c);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x089B8F5Cu; f_0886469C(c);
    } else {
        ARG(0) = c->r[16]; c->r[31] = 0x089B8F6Cu; f_0886BB1C(c);
        int yes = c->r[2] != 0;
        ARG(0) = 0xFFFFFFFFu;
        if (yes) { *B(c->r[16] + 7) = 0; *B(c->r[16] + 567) = 0xFF; }
    }
    frame_s0_out(c);
}

/* (fighter): 0x088D3EC0, 0x08862004 and 0x088D35D0; when that answers 1, +73 cleared, +7 one up,
 * 0x088616EC (fighter, 0x39), 0x088D2DBC and 0x088D3960 (fighter, 0, 0) (0x20 frame). */
SFA_FUNC(089BCCFC, d35d0_1_up_landing_39) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089BCD10u; f_088D3EC0(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089BCD18u; f_08862004(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089BCD20u; f_088D35D0(c);
    ARG(0) = 1;
    if (c->r[2] == 1) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 73) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; c->r[5] = 0x39; c->r[31] = 0x089BCD48u; f_088616EC(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089BCD50u; f_088D2DBC(c);
        ARG(0) = c->r[16]; c->r[5] = 0; c->r[6] = 0; c->r[31] = 0x089BCD60u; f_088D3960(c);
    }
    frame_s0_out(c);
}

/* (obj): unless the round's +37 or +78 is set, the handler the table at 0x08AB185C holds for its +5,
 * called; then 0x08821424 (0x20 frame). */
SFA_FUNC(089C52B8, step_5_185c_unless_round) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 0x092E1228u;
    c->r[5] = (uint32_t)S8(ARG(0) + 37);
    *W(c->r[29] + 20) = c->r[31];
    if (c->r[5] == 0) {
        ARG(0) = (uint32_t)S8(ARG(0) + 78);
        if (ARG(0) == 0) {
            ARG(0) = *B(c->r[16] + 5);
            c->r[5] = 0x08AB185Cu;
            c->r[5] = *W((ARG(0) << 2) + c->r[5]);
            ARG(0) = c->r[16]; c->r[31] = 0x089C5308u; rt_call_indirect(c, c->r[5]);
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089C5310u; f_08821424(c);
    frame_s0_out(c);
}

/* (obj): its +78 follows its owner's (+88) +76: cleared while that is clear, else 0x088D3D94 (obj,
 * 0x08AAE05C, the owner's +76) whenever it changes (s0, s1 kept, 0x20 frame). */
SFA_FUNC(089C5B90, follow_owner_76_3d94) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(c->r[16] + 88);
    ARG(0) = 0x08AB0000u;
    c->r[5] = 0x08AADFA8u;
    ARG(0) = (uint32_t)S8(c->r[17] + 76);
    *W(c->r[29] + 24) = c->r[31];
    c->r[5] += 0xB4;
    if (ARG(0) == 0) { *B(c->r[16] + 78) = 0; tail_s0_s1(c); return; }
    c->r[6] = (uint32_t)S8(c->r[16] + 78);
    int same = c->r[6] == ARG(0);
    c->r[6] = ARG(0);
    if (!same) {
        ARG(0) = c->r[16]; c->r[31] = 0x089C5BD0u; f_088D3D94(c);
        ARG(0) = (uint32_t)S8(c->r[17] + 76);
        *B(c->r[16] + 78) = (uint8_t)ARG(0);
    }
    tail_s0_s1(c);
}

/* The end of a routine with the fighter in s0 (0x20 frame): for a0 below 2, 0x088D3A64 (fighter, 0xD)
 * and, on an even 0x08821368, 0x088D2E04 (fighter, 0x18); for a0 = 2, 0x088D3A64 (fighter, 0xE) and on
 * an even 0x08821368 0x088D2E04 (fighter, 9). */
SFA_FUNC(089C69E8, tail_3a64_random_2e04) {
    c->r[5] = (int32_t)ARG(0) < 2;
    int low = c->r[5] != 0;
    ARG(0) = (int32_t)ARG(0) < 3;
    if (low) {
        ARG(0) = c->r[16];
        c->r[5] = 0xD; c->r[31] = 0x089C6A40u; f_088D3A64(c);
        c->r[31] = 0x089C6A48u; f_08821368(c);
        ARG(0) = c->r[2] & 1;
        int odd = ARG(0) != 0;
        ARG(0) = c->r[16];
        if (!odd) { c->r[5] = 0x18; c->r[31] = 0x089C6A5Cu; f_088D2E04(c); }
    } else {
        int two = ARG(0) != 0;
        ARG(0) = c->r[16];
        if (two) {
            c->r[5] = 0xE; c->r[31] = 0x089C6A6Cu; f_088D3A64(c);
            c->r[31] = 0x089C6A74u; f_08821368(c);
            ARG(0) = c->r[2] & 1;
            int odd = ARG(0) != 0;
            ARG(0) = c->r[16];
            if (!odd) { c->r[5] = 9; c->r[31] = 0x089C6A88u; f_088D2E04(c); }
        }
    }
    frame_s0_out(c);
}

/* (fighter): 0x088D3EC0; 0x0886469C when bit 7 of its +75 is set; else, at +75 clear with +77 set, +77
 * cleared, 0x089CB650 (fighter, 1) and +536 one up (0x20 frame). */
SFA_FUNC(089C8574, d3ec0_469c_or_b650) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089C8588u; f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) { ARG(0) = c->r[16]; c->r[31] = 0x089C859Cu; f_0886469C(c); frame_s0_out(c); return; }
    if (ARG(0) == 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 77);
        if (ARG(0) != 0) {
            *B(c->r[16] + 77) = 0;
            ARG(0) = c->r[16]; c->r[5] = 1; c->r[31] = 0x089C85C8u; f_089CB650(c);
            ARG(0) = *B(c->r[16] + 536) + 1u;
            *B(c->r[16] + 536) = (uint8_t)ARG(0);
        }
    }
    frame_s0_out(c);
}

void f_08821AA8(Cpu *c); void f_089D8C40(Cpu *c); void f_088215C4(Cpu *c); void f_088219B0(Cpu *c);

/* The end of a routine with the fighter in s0 (0x20 frame): for a1 below 2, 0x088D3A64 (fighter,
 * 0x1C) and, on an even 0x08821368, 0x088D2E04 (fighter, 0xA); for a1 = 2, 0x088D3A64 (fighter, 0x1D)
 * and on an even 0x08821368 0x088D2E04 (fighter, 0x1B). */
SFA_FUNC(089CAA48, tail_3a64_random_2e04_by_a1) {
    ARG(0) = (int32_t)c->r[5] < 2;
    int low = ARG(0) != 0;
    ARG(0) = c->r[16];
    uint32_t k1, k2, b1, b2, b3;
    if (low) { k1 = 0x1C; k2 = 0xA; b1 = 0x089CAAA0u; b2 = 0x089CAAA8u; b3 = 0x089CAABCu; }
    else {
        ARG(0) = (int32_t)c->r[5] < 3;
        int two = ARG(0) != 0;
        ARG(0) = c->r[16];
        if (!two) { frame_s0_out(c); return; }
        k1 = 0x1D; k2 = 0x1B; b1 = 0x089CAACCu; b2 = 0x089CAAD4u; b3 = 0x089CAAE8u;
    }
    c->r[5] = k1; c->r[31] = b1; f_088D3A64(c);
    c->r[31] = b2; f_08821368(c);
    ARG(0) = c->r[2] & 1;
    int odd = ARG(0) != 0;
    ARG(0) = c->r[16];
    if (!odd) { c->r[5] = k2; c->r[31] = b3; f_088D2E04(c); }
    frame_s0_out(c);
}

/* (obj, rec): at +5 = 0, once the rec's +2 has reached its +120, +5 = 1 and y (+22) from +114; then
 * 0x088219B0 and 0x088215C4 (0x20 frame). */
SFA_FUNC(089CD9BC, reached_120_y_114_then_two) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 5);
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) == 0) {
        c->r[6] = *B(c->r[16] + 120);
        c->r[5] = (uint32_t)S16(c->r[5] + 2);
        c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
        ARG(0) += 1;
        if (c->r[5] == 0) {
            c->r[5] = (uint32_t)S16(c->r[16] + 114);
            *B(c->r[16] + 5) = (uint8_t)ARG(0);
            *H(c->r[16] + 22) = (uint16_t)c->r[5];
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089CDA0Cu; f_088219B0(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089CDA14u; f_088215C4(c);
    frame_s0_out(c);
}

/* (obj): x (+16) by +96, +96 sped by +104; once +96 passes the limit +92 (either way), it is set there,
 * the pull +104 turned round and the limit turned round. */
SFA_FUNC(089CEF6C, slide_bounce_92) {
    c->r[5] = *W(ARG(0) + 16);
    c->r[8] = *W(ARG(0) + 96);
    c->r[9] = *W(ARG(0) + 104);
    c->r[5] += c->r[8];
    *W(ARG(0) + 16) = c->r[5];
    c->r[8] += c->r[9];
    *W(ARG(0) + 96) = c->r[8];
    c->r[7] = ARG(0) + 0x58;
    c->r[6] = *W(c->r[7] + 4);
    c->r[5] = c->r[6];
    if ((int32_t)c->r[9] < 0) { c->r[8] = 0 - c->r[8]; c->r[5] = 0 - c->r[6]; }
    c->r[5] = (int32_t)c->r[8] < (int32_t)c->r[5];
    int below = c->r[5] != 0;
    c->r[5] = 0 - c->r[9];
    if (below) return;
    *W(ARG(0) + 96) = c->r[6];
    *W(ARG(0) + 104) = c->r[5];
    ARG(0) = 0 - *W(c->r[7] + 4);
    *W(c->r[7] + 4) = ARG(0);
}

/* (obj, rec): when the rec's +2 has reached the obj's +120, +5 one up, +96 and +104 scaled up by 256,
 * +108 and +100 cleared and +78 = 1. */
SFA_FUNC(089CF4CC, reached_120_scale_speeds) {
    c->r[6] = *B(ARG(0) + 120);
    c->r[5] = (uint32_t)S16(c->r[5] + 2);
    c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
    if (c->r[5] != 0) return;
    c->r[5] = *B(ARG(0) + 5);
    c->r[6] = *W(ARG(0) + 96);
    c->r[5] += 1;
    c->r[7] = *W(ARG(0) + 104);
    *B(ARG(0) + 5) = (uint8_t)c->r[5];
    c->r[5] = c->r[6] << 8;
    *W(ARG(0) + 96) = c->r[5];
    c->r[5] = c->r[7] << 8;
    *W(ARG(0) + 104) = c->r[5];
    *W(ARG(0) + 108) = 0;
    c->r[5] = 1;
    *W(ARG(0) + 100) = 0;
    *B(ARG(0) + 78) = 1;
}

/* (obj, rec): when the rec's +2 has reached the obj's +120, +5 one up, turned round (+11) and
 * 0x089D8C40 (obj, k); else 0x08821AA8 (0x20 frame). Two copies. */
static void reached_120_turn_8c40_at(Cpu *c, uint32_t k, uint32_t b_call, uint32_t b_else) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 120);
    c->r[5] = (uint32_t)S16(c->r[5] + 2);
    c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] != 0) { c->r[31] = b_else; f_08821AA8(c); frame_out(c); return; }
    c->r[5] = *B(ARG(0) + 5);
    c->r[6] = *B(ARG(0) + 11);
    c->r[5] += 1;
    *B(ARG(0) + 5) = (uint8_t)c->r[5];
    c->r[5] = c->r[6] ^ 1;
    *B(ARG(0) + 11) = (uint8_t)c->r[5];
    c->r[5] = k; c->r[31] = b_call; f_089D8C40(c);
    frame_out(c);
}
SFA_FUNC(089CF968, reached_120_turn_8c40_1f) { reached_120_turn_8c40_at(c, 0x1F, 0x089CF9B0u, 0x089CF9C4u); }
SFA_FUNC(089D0DCC, reached_120_turn_8c40_21) { reached_120_turn_8c40_at(c, 0x21, 0x089D0E14u, 0x089D0E28u); }

/* (obj): its count at +82 one down; step 2 once it is below zero, else on even counts 0x08821AA8 and
 * 0x088215C4 (0x20 frame). */
SFA_FUNC(089D0CE8, count_82_blink_1aa8) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S16(ARG(0) + 82) - 1;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[6] = c->r[5] << 16;
    *H(ARG(0) + 82) = (uint16_t)c->r[5];
    ARG(0) = (uint32_t)((int32_t)c->r[6] >> 16);
    *W(c->r[29] + 20) = c->r[31];
    int neg = (int32_t)ARG(0) < 0;
    ARG(0) = 2;
    if (neg) { *B(c->r[16] + 4) = 2; frame_s0_out(c); return; }
    ARG(0) = (uint32_t)S16(c->r[16] + 82) & 1;
    if (ARG(0) == 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x089D0D2Cu; f_08821AA8(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089D0D34u; f_088215C4(c);
    }
    frame_s0_out(c);
}

/* (obj, rec): when the rec's +2 has reached the obj's +120, +5 one up, +88 from +100, +132 from y (+22)
 * and 0x089D8C40 (obj, 0x1A) (0x20 frame). */
SFA_FUNC(089D33B8, reached_120_keep_8c40_1a) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 120);
    c->r[5] = (uint32_t)S16(c->r[5] + 2);
    c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
    *W(c->r[29] + 16) = c->r[31];
    int below = c->r[5] != 0;
    c->r[5] = ARG(0);
    if (!below) {
        ARG(0) = *B(c->r[5] + 5);
        c->r[6] = *W(c->r[5] + 100);
        ARG(0) += 1;
        *B(c->r[5] + 5) = (uint8_t)ARG(0);
        ARG(0) = c->r[5] + 0x58;
        *W(ARG(0)) = c->r[6];
        c->r[6] = (uint32_t)S16(c->r[5] + 22);
        ARG(0) = c->r[5];
        *H(c->r[5] + 132) = (uint16_t)c->r[6];
        c->r[5] = 0x1A; c->r[31] = 0x089D340Cu; f_089D8C40(c);
    }
    frame_out(c);
}

SFA_FUNC(089D4A80, reached_120_turn_8c40_0) { reached_120_turn_8c40_at(c, 0, 0x089D4AC8u, 0x089D4ADCu); }

/* (obj): while its count at +127 is set, one down (and nothing more while it stays set); then +5 one up
 * and 0x089D8C40 (obj, 0) when bit 7 of its +75 is set, else 0x08821AA8 (0x20 frame). */
SFA_FUNC(089D3810, count_127_by_75_8c40) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 127);
    *W(c->r[29] + 16) = c->r[31];
    int zero = c->r[5] == 0;
    c->r[5] -= 1;
    if (!zero) {
        c->r[6] = c->r[5] << 24;
        *B(ARG(0) + 127) = (uint8_t)c->r[5];
        c->r[5] = (uint32_t)((int32_t)c->r[6] >> 24);
        if (c->r[5] != 0) { frame_out(c); return; }
    }
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    if ((int32_t)c->r[5] >= 0) { c->r[31] = 0x089D386Cu; f_08821AA8(c); frame_out(c); return; }
    c->r[6] = *B(ARG(0) + 5) + 1u;
    c->r[5] = 0;
    *B(ARG(0) + 5) = (uint8_t)c->r[6];
    c->r[31] = 0x089D3858u; f_089D8C40(c);
    frame_out(c);
}

/* (obj, rec): when the rec's +2 has reached the obj's +120, +5 one up and 0x089D8C40 (obj, +138); else
 * 0x08821AA8 (0x20 frame). */
SFA_FUNC(089D44D4, reached_120_8c40_by_138) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 120);
    c->r[5] = (uint32_t)S16(c->r[5] + 2);
    c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] != 0) { c->r[31] = 0x089D4530u; f_08821AA8(c); frame_out(c); return; }
    c->r[5] = *B(ARG(0) + 5) + 1u;
    c->r[6] = (uint32_t)S8(ARG(0) + 138) << 24;
    *B(ARG(0) + 5) = (uint8_t)c->r[5];
    c->r[5] = (uint32_t)((int32_t)c->r[6] >> 24) & 0xFFFF;
    c->r[31] = 0x089D451Cu; f_089D8C40(c);
    frame_out(c);
}

/* (obj): its target x (+112) the half-word for its +126 at 0x08AB67BC; v0 = 1 when there is none (below
 * zero); else heading there (+96 = +104 its way, +11 = 1 when the target is behind it) and v0 = 0. */
SFA_FUNC(089D5618, head_to_target_126) {
    c->r[5] = (uint32_t)S8(ARG(0) + 126);
    c->r[6] = 0x08AB0000u;
    c->r[5] += c->r[5];
    c->r[6] = 0x08AB67BCu;
    c->r[5] += c->r[6];
    c->r[5] = (uint32_t)S16(c->r[5]);
    if ((int32_t)c->r[5] < 0) { c->r[2] = 1; return; }
    c->r[6] = (uint32_t)S16(ARG(0) + 18);
    *H(ARG(0) + 112) = (uint16_t)c->r[5];
    c->r[6] = c->r[5] - c->r[6];
    c->r[5] = *W(ARG(0) + 104);
    if ((int32_t)c->r[6] < 0) {
        c->r[5] = 0 - c->r[5];
        c->r[6] = 1;
        *W(ARG(0) + 96) = c->r[5];
        *B(ARG(0) + 11) = 1;
    } else {
        *W(ARG(0) + 96) = c->r[5];
        *B(ARG(0) + 11) = 0;
    }
    c->r[2] = 0;
}

/* (obj): its count at +82 one down; once it is below zero, +5 one up, +96 from +104, +104 cleared, +78
 * = 2 and 0x089D8C40 (obj, 0); else 0x08821AA8 (0x20 frame). */
SFA_FUNC(089D5BC4, count_82_96_from_104_8c40) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S16(ARG(0) + 82) - 1;
    c->r[7] = c->r[6] << 16;
    c->r[5] = (uint32_t)((int32_t)c->r[7] >> 16);
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = (uint16_t)c->r[6];
    if ((int32_t)c->r[5] >= 0) { c->r[31] = 0x089D5C20u; f_08821AA8(c); frame_out(c); return; }
    c->r[5] = *B(ARG(0) + 5);
    c->r[6] = *W(ARG(0) + 104);
    c->r[5] += 1;
    *B(ARG(0) + 5) = (uint8_t)c->r[5];
    *W(ARG(0) + 96) = c->r[6];
    c->r[5] = 2;
    *W(ARG(0) + 104) = 0;
    *B(ARG(0) + 78) = 2;
    c->r[5] = 0; c->r[31] = 0x089D5C0Cu; f_089D8C40(c);
    frame_out(c);
}

/* (obj): 0x08821AA8; bit 1 of its +77 taken (+74 = 4 when it was set), then +5 one up when bit 3 of +77
 * is set (0x20 frame). */
SFA_FUNC(089D678C, f1aa8_by_77_bits) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089D67A0u; f_08821AA8(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    c->r[5] = ARG(0) & 2;
    if (c->r[5] != 0) {
        ARG(0) &= 0xFD;
        *B(c->r[16] + 77) = (uint8_t)ARG(0);
        ARG(0) = 4;
        *B(c->r[16] + 74) = 4;
        ARG(0) = (uint32_t)S8(c->r[16] + 77);
    }
    ARG(0) &= 8;
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 5) + 1u;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
    }
    frame_s0_out(c);
}

/* (obj): one step of its flight: x (+16) by +96 its way (+11), +96 slowed by +104 and both cleared
 * below zero; y (+20) by +100, +100 sped by +108. */
SFA_FUNC(089D8094, fly_step_slowing_c) {
    c->r[7] = *B(ARG(0) + 11);
    c->r[6] = *W(ARG(0) + 16);
    c->r[5] = *W(ARG(0) + 96);
    c->r[6] = c->r[7] != 0 ? c->r[6] + c->r[5] : c->r[6] - c->r[5];
    *W(ARG(0) + 16) = c->r[6];
    c->r[6] = *W(ARG(0) + 104);
    c->r[5] += c->r[6];
    *W(ARG(0) + 96) = c->r[5];
    if ((int32_t)c->r[5] < 0) { *W(ARG(0) + 96) = 0; *W(ARG(0) + 104) = 0; }
    c->r[5] = *W(ARG(0) + 20);
    c->r[6] = *W(ARG(0) + 100);
    c->r[7] = *W(ARG(0) + 108);
    c->r[5] += c->r[6];
    *W(ARG(0) + 20) = c->r[5];
    c->r[5] = c->r[6] + c->r[7];
    *W(ARG(0) + 100) = c->r[5];
}

/* (obj, t): one fine step of its flight (x +16 and y +20 by +96 and +100 >> 6); every 64th t (t & 0x3F
 * zero) the speeds sped by +104 and +108 and v0 = 1, else v0 = 0. */
SFA_FUNC(089D84D8, fine_fly_step) {
    c->r[6] = *W(ARG(0) + 96);
    c->r[7] = *W(ARG(0) + 16);
    c->r[8] = c->r[5] & 0xFFFF;
    c->r[9] = (uint32_t)((int32_t)c->r[6] >> 6);
    c->r[5] = *W(ARG(0) + 100);
    c->r[10] = *W(ARG(0) + 20);
    c->r[7] += c->r[9];
    *W(ARG(0) + 16) = c->r[7];
    c->r[7] = (uint32_t)((int32_t)c->r[5] >> 6);
    c->r[7] = c->r[10] + c->r[7];
    *W(ARG(0) + 20) = c->r[7];
    c->r[7] = c->r[8] & 0x3F;
    if (c->r[7] != 0) { c->r[2] = 0; return; }
    c->r[7] = *W(ARG(0) + 104);
    c->r[8] = *W(ARG(0) + 108);
    c->r[6] += c->r[7];
    *W(ARG(0) + 96) = c->r[6];
    c->r[5] += c->r[8];
    *W(ARG(0) + 100) = c->r[5];
    c->r[2] = 1;
}

void f_089DBF60(Cpu *c); void f_089DC074(Cpu *c); void f_089DA5DC(Cpu *c); void f_08821044(Cpu *c);

/* (obj, rec): 0x08821AA8; once its +140 is below the rec's +2, +5 one up and 0x089D8C40 (obj, +80 + 1)
 * (s0, s1 kept, 0x20 frame). */
SFA_FUNC(089D8674, f1aa8_past_140_8c40) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = c->r[5];
    c->r[31] = 0x089D8690u; f_08821AA8(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 140);
    c->r[5] = (uint32_t)S16(c->r[17] + 2);
    ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 5);
        c->r[5] = (uint32_t)S8(c->r[16] + 80);
        ARG(0) += 1;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
        c->r[5] = (c->r[5] + 1) & 0xFFFF;
        ARG(0) = c->r[16]; c->r[31] = 0x089D86C4u; f_089D8C40(c);
    }
    tail_s0_s1(c);
}

/* (obj, k): step (+4) one up, 0x089DBF60, +92 = -+104, 0x089DC074 (obj, +116), then 0x089DA5DC (obj,
 * k) (s0, s1 kept, 0x20 frame). */
SFA_FUNC(089D9DE8, up_bf60_c074_a5dc) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 4);
    *W(c->r[29] + 20) = c->r[17];
    ARG(0) += 1;
    c->r[17] = c->r[5];
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x089D9E14u; f_089DBF60(c);
    ARG(0) = *W(c->r[16] + 104);
    c->r[5] = c->r[16] + 0x58;
    ARG(0) = 0 - ARG(0);
    *W(c->r[5] + 4) = ARG(0);
    c->r[5] = *B(c->r[16] + 116);
    ARG(0) = c->r[16]; c->r[31] = 0x089D9E30u; f_089DC074(c);
    ARG(0) = c->r[16]; c->r[5] = c->r[17]; c->r[31] = 0x089D9E3Cu; f_089DA5DC(c);
    tail_s0_s1(c);
}

/* (obj): 0x08821044; once y (+22) reaches +114 (going the way of +100), it is set there, +100 and +108
 * cleared and +5 one up (0x20 frame). */
SFA_FUNC(089DCDB8, f1044_until_y_114) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089DCDCCu; f_08821044(c);
    c->r[6] = *W(c->r[16] + 100);
    c->r[5] = (uint32_t)S16(c->r[16] + 114);
    ARG(0) = (uint32_t)S16(c->r[16] + 22);
    if ((int32_t)c->r[6] >= 0) ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
    else ARG(0) = (int32_t)c->r[5] < (int32_t)ARG(0);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 5);
        *H(c->r[16] + 22) = (uint16_t)c->r[5];
        *W(c->r[16] + 100) = 0;
        *W(c->r[16] + 108) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
    }
    frame_s0_out(c);
}

/* (obj, out): out +0 = 1, +1 = the top four bits of the obj's +66, and the eight half-words +68..+82
 * copied to out +2..+16. */
SFA_FUNC(089DFDF0, copy_66_to_82) {
    c->r[6] = 1;
    *B(c->r[5]) = 1;
    c->r[6] = (uint32_t)S16(ARG(0) + 66) & 0xF000;
    c->r[6] = (uint32_t)((int32_t)c->r[6] >> 12);
    *B(c->r[5] + 1) = (uint8_t)c->r[6];
    for (int i = 0; i < 7; i++) {
        c->r[6] = (uint32_t)S16(ARG(0) + 68 + 2 * i);
        *H(c->r[5] + 2 + 2 * i) = (uint16_t)c->r[6];
    }
    ARG(0) = (uint32_t)S16(ARG(0) + 82);
    *H(c->r[5] + 16) = (uint16_t)ARG(0);
}
