/* And more character and object steps no scenario reaches, each written by hand from its translation,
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

void f_08837098(Cpu *c); void f_0887D144(Cpu *c); void f_0882196C(Cpu *c); void f_0887C614(Cpu *c);
void f_0886D468(Cpu *c); void f_088370D8(Cpu *c); void f_0898B0F0(Cpu *c);

/* (fighter): +7 one up, +262 = 1, its count at +254 one down unless +80 is set, +235 = 1, +696
 * cleared, +82 = 8, then 0x088616EC (fighter, 0xB) (0x20 frame). */
SFA_FUNC(0898B8E0, up_count_254_235_1) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 7) + 1u;
    *B(ARG(0) + 7) = (uint8_t)c->r[6];
    c->r[6] = (uint32_t)S8(ARG(0) + 80);
    c->r[5] = 1;
    *W(c->r[29] + 16) = c->r[31];
    *B(ARG(0) + 262) = 1;
    if (c->r[6] == 0) {
        c->r[6] = (uint32_t)S8(ARG(0) + 254) - 1;
        *B(ARG(0) + 254) = (uint8_t)c->r[6];
    }
    *B(ARG(0) + 235) = 1;
    c->r[5] = 8;
    *B(ARG(0) + 696) = 0;
    *H(ARG(0) + 82) = 8;
    c->r[5] = 0xB;
    c->r[31] = 0x0898B928u; f_088616EC(c);
    frame_out(c);
}

/* (fighter): when bit 7 of its +75 is set, +7 one up and 0x088616EC (fighter, kB when its flag is set,
 * else kA); else 0x08861848 (0x20 frame). The flag is the byte +193 or the word +820. */
static void up_16ec_by_flag(Cpu *c, int word_820, uint32_t kA, uint32_t kB, uint32_t b_else, uint32_t bA, uint32_t bB) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] &= 0x80;
    if (c->r[5] == 0) { c->r[31] = b_else; f_08861848(c); frame_out(c); return; }
    c->r[5] = *B(ARG(0) + 7);
    c->r[6] = word_820 ? *W(ARG(0) + 820) : (uint32_t)S8(ARG(0) + 193);
    c->r[5] += 1;
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    if (c->r[6] != 0) { c->r[5] = kB; c->r[31] = bB; }
    else { c->r[5] = kA; c->r[31] = bA; }
    f_088616EC(c);
    frame_out(c);
}
SFA_FUNC(0898BA78, up_16ec_d_e) { up_16ec_by_flag(c, 0, 0xD, 0xE, 0x0898BA98u, 0x0898BABCu, 0x0898BAD0u); }
SFA_FUNC(0898C924, up_16ec_5_8_by_820) { up_16ec_by_flag(c, 1, 5, 8, 0x0898C944u, 0x0898C968u, 0x0898C97Cu); }
SFA_FUNC(0898CF48, up_16ec_5_8) { up_16ec_by_flag(c, 0, 5, 8, 0x0898CF68u, 0x0898CF8Cu, 0x0898CFA0u); }
SFA_FUNC(0898CFAC, up_16ec_6_9) { up_16ec_by_flag(c, 0, 6, 9, 0x0898CFCCu, 0x0898CFF0u, 0x0898D004u); }

/* (fighter): +7 one up, +543 = 8, 0x0887D144, 0x0886D468, 0x088370D8, then 0x088616EC (fighter,
 * 0x36 + +194) (0x20 frame). */
SFA_FUNC(0898BD4C, up_543_8_four_calls_36) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7) + 1u;
    c->r[5] = 8;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 543) = 8;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x0898BD78u; f_0887D144(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0898BD80u; f_0886D468(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0898BD88u; f_088370D8(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16];
    c->r[5] = (c->r[5] + 0x36) & 0xFFFF;
    c->r[31] = 0x0898BD9Cu; f_088616EC(c);
    frame_s0_out(c);
}

/* (fighter): +262 cleared when its +77 is set; 0x0898B0F0; then 0x0886469C when bit 7 of its +75 is
 * set, else 0x08861848 (0x20 frame). */
SFA_FUNC(0898C158, b0f0_then_by_75_high) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    if (c->r[5] != 0) *B(c->r[16] + 262) = 0;
    ARG(0) = c->r[16]; c->r[31] = 0x0898C17Cu; f_0898B0F0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75) & 0x80;
    if (ARG(0) != 0) { ARG(0) = c->r[16]; c->r[31] = 0x0898C194u; f_0886469C(c); }
    else { ARG(0) = c->r[16]; c->r[31] = 0x0898C1A4u; f_08861848(c); }
    frame_s0_out(c);
}

/* (fighter): 0x08861848; unless its +77 is set, +7 one up, y (+22) 8 above its floor (+132), +20
 * cleared and 0x0886B144 (fighter, 0x4C) (0x20 frame). */
static void f61848_unless_77_b144_4c_at(Cpu *c, uint32_t b0, uint32_t b1) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = b0; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 7) + 1u;
        c->r[5] = (uint32_t)S16(c->r[16] + 132);
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[5] - 8;
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        *H(c->r[16] + 20) = 0;
        ARG(0) = c->r[16]; c->r[5] = 0x4C; c->r[31] = b1; f_0886B144(c);
    }
    frame_s0_out(c);
}
SFA_FUNC(089927C8, f61848_unless_77_b144_4c) { f61848_unless_77_b144_4c_at(c, 0x089927DCu, 0x08992810u); }

void f_0899FC90(Cpu *c); void f_089A25A0(Cpu *c); void f_089A26D8(Cpu *c); void f_08822EAC(Cpu *c);

/* (fighter): +197 = -1; unless its partner (+600) is at steps 1, 0, 7, +573 cleared; then +579 cleared
 * and 0x0886469C (0x20 frame). */
SFA_FUNC(089966D4, unless_partner_1_0_7_469c) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 600);
    c->r[6] = 0xFFFFFFFFu;
    *B(ARG(0) + 197) = 0xFF;
    c->r[6] = *B(c->r[5] + 4);
    c->r[7] = 1;
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[6] == c->r[7]) {
        c->r[6] = *B(c->r[5] + 5);
        if (c->r[6] == 0) {
            c->r[5] = *B(c->r[5] + 6);
            c->r[6] = 7;
            if (c->r[5] == c->r[6]) { frame_out(c); return; }
        }
    }
    *B(ARG(0) + 573) = 0;
    *B(ARG(0) + 579) = 0;
    c->r[31] = 0x08996720u; f_0886469C(c);
    frame_out(c);
}

/* (fighter): +7 one up, +543 = 2, +696 cleared, +656 = 0x22, 0x0886D468, 0x088370D8, then 0x088616EC
 * (fighter, 0x30) (0x20 frame). */
SFA_FUNC(08997FF8, up_543_2_656_22) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7) + 1u;
    c->r[5] = 2;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 543) = 2;
    ARG(0) = 0x22;
    *B(c->r[16] + 696) = 0;
    *B(c->r[16] + 656) = 0x22;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x08998030u; f_0886D468(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08998038u; f_088370D8(c);
    ARG(0) = c->r[16]; c->r[5] = 0x30; c->r[31] = 0x08998044u; f_088616EC(c);
    frame_s0_out(c);
}

SFA_FUNC(08998B18, f61848_unless_77_b144_4c_b) { f61848_unless_77_b144_4c_at(c, 0x08998B2Cu, 0x08998B60u); }

/* (obj, src): +9 = 2, +13 four up, y (+22), +86 and +164 from src, +100 cleared, then 0x0882196C (obj,
 * the word at 0x08A96FD4) (0x20 frame). */
SFA_FUNC(089997F8, from_src_picture_6fd4) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 13);
    c->r[7] = 2;
    *B(ARG(0) + 9) = 2;
    c->r[6] += 4;
    *B(ARG(0) + 13) = (uint8_t)c->r[6];
    c->r[6] = (uint32_t)S16(ARG(1) + 22); *H(ARG(0) + 22) = (uint16_t)c->r[6];
    c->r[6] = *H(ARG(1) + 86);            *H(ARG(0) + 86) = (uint16_t)c->r[6];
    c->r[5] = *W(ARG(1) + 164);
    *W(ARG(0) + 100) = 0;
    *W(ARG(0) + 164) = c->r[5];
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = *W(0x08A96FD4u);
    c->r[31] = 0x08999840u; f_0882196C(c);
    frame_out(c);
}

/* (fighter): step 4, pushed by bit 1 of +290 (+96 0x30000 / +104 -0x1800, or -0x30000 / 0x1000), then
 * 0x08861674 (fighter, 0x20) (0x20 frame). */
SFA_FUNC(0899AB88, step_4_push_by_290) {
    c->r[29] -= 0x20;
    c->r[5] = 4;
    c->r[6] = *H(ARG(0) + 290);
    *B(ARG(0) + 7) = 4;
    c->r[5] = c->r[6] & 2;
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] == 0) { c->r[5] = 0xFFFD0000u; c->r[6] = 0x1000; }
    else { c->r[5] = 0x30000; c->r[6] = 0xFFFFE800u; }
    *W(ARG(0) + 96) = c->r[5];
    *W(ARG(0) + 104) = c->r[6];
    c->r[5] = 0x20;
    c->r[31] = 0x0899ABD0u; f_08861674(c);
    frame_out(c);
}

/* (fighter): 0x0899FC90; when its +77 is set, +7 one up, +77 cleared, +73 = 1, 0x089A25A0 and
 * 0x089A26D8; then 0x08861848 (0x20 frame). */
SFA_FUNC(0899F6F0, fc90_if_77_two_then_61848) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0899F704u; f_0899FC90(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7) + 1u;
        c->r[5] = 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 77) = 0;
        *B(c->r[16] + 73) = 1;
        ARG(0) = c->r[16]; c->r[31] = 0x0899F730u; f_089A25A0(c);
        ARG(0) = c->r[16]; c->r[31] = 0x0899F738u; f_089A26D8(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0899F740u; f_08861848(c);
    frame_s0_out(c);
}

/* (obj): one step of its flight, x (+16) by +96 its way (+11), y (+20) by +100, the speeds sped by
 * +104 and +108. */
SFA_FUNC(0899FF14, obj_fly_step_way) {
    c->r[7] = *B(ARG(0) + 11);
    c->r[6] = *W(ARG(0) + 16);
    c->r[5] = *W(ARG(0) + 96);
    c->r[6] = c->r[7] != 0 ? c->r[6] + c->r[5] : c->r[6] - c->r[5];
    *W(ARG(0) + 16) = c->r[6];
    c->r[6] = *W(ARG(0) + 104);
    c->r[7] = *W(ARG(0) + 20);
    c->r[5] += c->r[6];
    c->r[6] = *W(ARG(0) + 100);
    *W(ARG(0) + 96) = c->r[5];
    c->r[5] = *W(ARG(0) + 108);
    c->r[7] += c->r[6];
    *W(ARG(0) + 20) = c->r[7];
    c->r[5] = c->r[6] + c->r[5];
    *W(ARG(0) + 100) = c->r[5];
}

/* (obj): a new object 0x08822EAC (0x43, 0) placed on it (facing +11, x +18, y +22) and owned by it (+88) (0x20 frame). */
SFA_FUNC(089A254C, spawn_43_on_it) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 0x43;
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 0;
    c->r[31] = 0x089A2568u; f_08822EAC(c);
    ARG(0) = c->r[2];
    if (ARG(0) != 0) {
        c->r[5] = *B(c->r[16] + 11);             *B(ARG(0) + 11) = (uint8_t)c->r[5];
        c->r[5] = (uint32_t)S16(c->r[16] + 18); *H(ARG(0) + 18) = (uint16_t)c->r[5];
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        *W(ARG(0) + 88) = c->r[16];
        *H(ARG(0) + 22) = (uint16_t)c->r[5];
    }
    frame_s0_out(c);
}

void f_089A5AEC(Cpu *c); void f_0886BF84(Cpu *c); void f_08828C04(Cpu *c); void f_089B7590(Cpu *c);
void f_088D2E04(Cpu *c);

/* (fighter): 0x08861674 (fighter, what 0x089A5AEC (fighter, 6 + twice +194, the half-word for +194
 * at 0x08A9E6F6) answers) (0x20 frame). */
SFA_FUNC(089A5A94, f5aec_then_1674) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[6] = ARG(0) << 1;
    ARG(0) += ARG(0);
    c->r[5] = 0x08A9E6F6u;
    c->r[6] += 6;
    ARG(0) += c->r[5];
    c->r[5] = c->r[6] & 0xFFFF;
    c->r[6] = (uint32_t)S16(ARG(0));
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x089A5AD0u; f_089A5AEC(c);
    c->r[5] = c->r[2] & 0xFFFF;
    ARG(0) = c->r[16]; c->r[31] = 0x089A5ADCu; f_08861674(c);
    frame_s0_out(c);
}

/* (fighter): when 0x0886BF84 says so, steps 1, 0, 7, 0 with +236 = 16, facing (+11) from +697 and
 * 0x08828C04 (0x20 frame). */
SFA_FUNC(089AB1FC, bf84_then_steps_8c04) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089AB210u; f_0886BF84(c);
    int no = c->r[2] == 0;
    ARG(0) = 1;
    if (!no) {
        *B(c->r[16] + 4) = 1;
        ARG(0) = 7;
        *B(c->r[16] + 5) = 0;
        *B(c->r[16] + 6) = 7;
        *B(c->r[16] + 7) = 0;
        ARG(0) = 0x10;
        c->r[5] = (uint32_t)S8(c->r[16] + 697);
        *B(c->r[16] + 236) = 0x10;
        *B(c->r[16] + 11) = (uint8_t)c->r[5];
        ARG(0) = c->r[16]; c->r[31] = 0x089AB244u; f_08828C04(c);
    }
    frame_s0_out(c);
}

/* (fighter): as 0x088FBD40 (+6 one up, facing from its owner, +82 = 120, 0x0886163C by the round's +76). */
SFA_FUNC(089AF15C, face_owner_163c_by_76_b) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 6) + 1u;
    c->r[6] = *W(ARG(0) + 92);
    *B(ARG(0) + 6) = (uint8_t)c->r[5];
    c->r[5] = *B(c->r[6] + 11);
    c->r[6] = 0x78;
    *B(ARG(0) + 11) = (uint8_t)c->r[5];
    *H(ARG(0) + 82) = 0x78;
    c->r[6] = (uint32_t)S8(0x092E1228u + 76);
    c->r[5] = 0x28;
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[6] != 0) c->r[5] = 0x29;
    c->r[5] &= 0xFFFF;
    c->r[31] = 0x089AF1A4u; f_0886163C(c);
    frame_out(c);
}

/* (fighter): as 0x089594DC (unless +77 is set, +7 one up and pushed), then 0x08861848. */
SFA_FUNC(089B1830, unless_77_push_b) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] == 0) {
        c->r[5] = *B(ARG(0) + 7) + 1u;
        c->r[6] = (uint32_t)S8(ARG(0) + 194) << 16;
        *B(ARG(0) + 7) = (uint8_t)c->r[5];
        c->r[5] = c->r[6] + 0x70000;
        c->r[6] = 0xFFFFA000u;
        *W(ARG(0) + 96) = c->r[5];
        *W(ARG(0) + 104) = 0xFFFFA000u;
    }
    c->r[31] = 0x089B1878u; f_08861848(c);
    frame_out(c);
}

/* (fighter): +7 one up, +828 = 3 + +194, 0x089B7590, 0x0886D468, 0x088370D8, then 0x088616EC (fighter,
 * 0x1C + +194) (0x20 frame). */
SFA_FUNC(089B654C, up_828_by_kind_four_calls) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = c->r[5] + 3;
    *W(c->r[16] + 828) = ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x089B657Cu; f_089B7590(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089B6584u; f_0886D468(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089B658Cu; f_088370D8(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16];
    c->r[5] += 0x1C;
    c->r[31] = 0x089B659Cu; f_088616EC(c);
    frame_s0_out(c);
}

/* The end of a routine with the fighter in s0 (s0, s1 kept, 0x20 frame): 0x088D2E04 (s0, 0x15) and
 * (s0, 0x1E), +77 cleared; then when +73 is set and 0x08862004 says so, it lands (+73 cleared, y
 * +20 its floor +132). */
SFA_FUNC(089B748C, tail_2e04_twice_land) {
    ARG(0) = c->r[16]; c->r[5] = 0x15; c->r[31] = 0x089B7498u; f_088D2E04(c);
    ARG(0) = c->r[16]; c->r[5] = 0x1E; c->r[31] = 0x089B74A4u; f_088D2E04(c);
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
    tail_s0_s1(c);
}

/* (fighter): 0x08862004; while its +100 is below zero, +7 one up and 0x088616EC (fighter, 9 + +194);
 * else 0x088D3EC0 (0x20 frame). */
SFA_FUNC(089C1870, f2004_up_by_kind_or_d3ec0) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089C1884u; f_08862004(c);
    ARG(0) = *W(c->r[16] + 100);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        c->r[5] += 9;
        ARG(0) = c->r[16];
        c->r[31] = 0x089C18ACu; f_088616EC(c);
    } else {
        ARG(0) = c->r[16]; c->r[31] = 0x089C18BCu; f_088D3EC0(c);
    }
    frame_s0_out(c);
}

/* (fighter): when its +77 is set, +7 one up and 0x0886B144 (fighter, 0x30 when +193 is set, else
 * 0x31); else 0x088D3EC0 (0x20 frame). */
SFA_FUNC(089C3184, if_77_up_b144_by_193) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] == 0) { c->r[31] = 0x089C31DCu; f_088D3EC0(c); frame_out(c); return; }
    c->r[5] = *B(ARG(0) + 7);
    c->r[6] = (uint32_t)S8(ARG(0) + 193);
    c->r[5] += 1;
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    if (c->r[6] != 0) { c->r[5] = 0x30; c->r[31] = 0x089C31C8u; }
    else { c->r[5] = 0x31; c->r[31] = 0x089C31B4u; }
    f_0886B144(c);
    frame_out(c);
}

void f_08822F54(Cpu *c); void f_088D3180(Cpu *c); void f_08821044(Cpu *c); void f_089D8C40(Cpu *c);
void f_08821AA8(Cpu *c);

/* (obj): a new object of kind k (0x08822F54 (k, 0)), in use, owned by it (+88), its +139 and +14, kept
 * at the obj's +o (0x20 frame). Two copies. */
static void spawn_kept(Cpu *c, uint32_t k, int o, uint32_t back) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = k;
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 0;
    c->r[31] = back; f_08822F54(c);
    if (c->r[2] != 0) {
        *W(c->r[2] + 88) = c->r[16];
        ARG(0) = (uint32_t)S8(c->r[16] + 139);
        c->r[5] = 1;
        *B(c->r[2] + 139) = (uint8_t)ARG(0);
        ARG(0) = *B(c->r[16] + 14);
        *W(c->r[16] + o) = c->r[2];
        *B(c->r[2] + 14) = (uint8_t)ARG(0);
        *B(c->r[2]) = 1;
    }
    frame_s0_out(c);
}
SFA_FUNC(089C4800, spawn_38_at_44) { spawn_kept(c, 0x38, 44, 0x089C481Cu); }
SFA_FUNC(089C4854, spawn_39_at_48) { spawn_kept(c, 0x39, 48, 0x089C4870u); }

/* (fighter): 0x088D3EC0; its count at +82 one down, and when it runs out +7 one up and 0x0886163C
 * (fighter, 0x34) (0x20 frame). */
SFA_FUNC(089C66F0, d3ec0_count_82_163c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089C6704u; f_088D3EC0(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
    c->r[5] = ARG(0) << 16;
    *H(c->r[16] + 82) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
    if (ARG(0) == 0) {
        c->r[5] = *B(c->r[16] + 7) + 1u;
        ARG(0) = c->r[16];
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 0x34;
        c->r[31] = 0x089C6738u; f_0886163C(c);
    }
    frame_s0_out(c);
}

/* (fighter): when its +77 is set, +7 one up, pushed (+96 0xD0000, +104 -0xD000) and 0x088D3180; then
 * 0x088D3EC0 (0x20 frame). */
SFA_FUNC(089C6BCC, if_77_push_d0000) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = *B(c->r[16] + 7) + 1u;
        c->r[5] = 0xD0000;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *W(c->r[16] + 96) = 0xD0000;
        ARG(0) = 0xFFFF3000u;
        *W(c->r[16] + 104) = 0xFFFF3000u;
        ARG(0) = c->r[16]; c->r[31] = 0x089C6C0Cu; f_088D3180(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089C6C14u; f_088D3EC0(c);
    frame_s0_out(c);
}

/* (fighter): while its +77 is set, its count at +828 one down, and +7 one up and +74 = 1 once it is
 * below zero (nothing called); else 0x088D3EC0 (0x20 frame). */
SFA_FUNC(089C7C40, count_828_by_77) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] == 0) { c->r[31] = 0x089C7C8Cu; f_088D3EC0(c); frame_out(c); return; }
    c->r[5] = *W(ARG(0) + 828) - 1;
    *W(ARG(0) + 828) = c->r[5];
    if ((int32_t)c->r[5] < 0) {
        c->r[5] = *B(ARG(0) + 7) + 1u;
        c->r[6] = 1;
        *B(ARG(0) + 7) = (uint8_t)c->r[5];
        *B(ARG(0) + 74) = 1;
    }
    frame_out(c);
}

/* (obj): 0x08821044; step 2 once it is off the 4:3 picture (x +18 past 416 or y +22 past 272), else
 * 0x088215C4 (0x20 frame). */
SFA_FUNC(089CDC50, f1044_until_off) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089CDC64u; f_08821044(c);
    ARG(0) = (int32_t)S16(c->r[16] + 18) < 417;
    int in = ARG(0) != 0;
    ARG(0) = 2;
    if (in) {
        ARG(0) = (int32_t)S16(c->r[16] + 22) < 273;
        in = ARG(0) != 0;
        ARG(0) = 2;
    }
    if (!in) *B(c->r[16] + 4) = 2;
    else { ARG(0) = c->r[16]; c->r[31] = 0x089CDC9Cu; f_088215C4(c); }
    frame_s0_out(c);
}

/* (obj): x (+16) moved by +96; once its x (+18) reaches +112 (from either side), it is set there and
 * +5 one up. */
SFA_FUNC(089CF330, move_x_to_112) {
    c->r[6] = *W(ARG(0) + 16);
    c->r[7] = *W(ARG(0) + 96);
    c->r[5] = (uint32_t)S16(ARG(0) + 112);
    c->r[6] += c->r[7];
    *W(ARG(0) + 16) = c->r[6];
    int left = (int32_t)c->r[7] < 0;
    c->r[6] = (uint32_t)S16(ARG(0) + 18);
    if (left) c->r[6] = (int32_t)c->r[5] < (int32_t)c->r[6];
    else c->r[6] = (int32_t)c->r[6] < (int32_t)c->r[5];
    if (c->r[6] != 0) return;
    c->r[6] = *B(ARG(0) + 5);
    *H(ARG(0) + 18) = (uint16_t)c->r[5];
    c->r[5] = c->r[6] + 1;
    *B(ARG(0) + 5) = (uint8_t)c->r[5];
}

/* (obj, rec): when the rec's +2 has reached the obj's +80, +5 one up, turned round (+11) and
 * 0x089D8C40 (obj, k); else 0x08821AA8 (0x20 frame). */
static void reached_80_turn_at(Cpu *c, uint32_t k, uint32_t b_call, uint32_t b_else) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S16(ARG(1) + 2);
    c->r[6] = (uint32_t)S8(ARG(0) + 80);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
    if (c->r[5] != 0) { c->r[31] = b_else; f_08821AA8(c); frame_out(c); return; }
    c->r[5] = *B(ARG(0) + 5) + 1u;
    c->r[6] = *B(ARG(0) + 11);
    *B(ARG(0) + 5) = (uint8_t)c->r[5];
    c->r[5] = c->r[6] ^ 1;
    *B(ARG(0) + 11) = (uint8_t)c->r[5];
    c->r[5] = k;
    c->r[31] = b_call; f_089D8C40(c);
    frame_out(c);
}
SFA_FUNC(089CFA18, reached_80_turn_8c40) { reached_80_turn_at(c, 0x1E, 0x089CFA54u, 0x089CFA68u); }
SFA_FUNC(089D0E7C, reached_80_turn_8c40_20) { reached_80_turn_at(c, 0x20, 0x089D0EB8u, 0x089D0ECCu); }

/* (obj): 0x08821044; step 2 once its x (+18) is off the stretch -64..448, else 0x08821AA8 (0x20 frame). */
SFA_FUNC(089CFD70, f1044_until_off_x) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089CFD84u; f_08821044(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 18) + 0x40;
    ARG(0) = ((uint32_t)((int32_t)(ARG(0) << 16) >> 16)) & 0xFFFF;
    ARG(0) = (int32_t)ARG(0) < 513;
    int in = ARG(0) != 0;
    ARG(0) = 2;
    if (!in) *B(c->r[16] + 4) = 2;
    else { ARG(0) = c->r[16]; c->r[31] = 0x089CFDACu; f_08821AA8(c); }
    frame_s0_out(c);
}

/* (obj, rec): when the rec's +2 has reached the obj's +136, +5 one up, placed at (+112, +114), +9 = 2
 * and 0x089D8C40 (obj, 0x19) (0x20 frame). */
SFA_FUNC(089CFF70, reached_136_place_8c40) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S16(ARG(1) + 2);
    c->r[6] = (uint32_t)S8(ARG(0) + 136);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
    if (c->r[5] == 0) {
        c->r[5] = *B(ARG(0) + 5) + 1u;
        c->r[6] = (uint32_t)S16(ARG(0) + 112);
        *B(ARG(0) + 5) = (uint8_t)c->r[5];
        c->r[5] = (uint32_t)S16(ARG(0) + 114);
        *H(ARG(0) + 18) = (uint16_t)c->r[6];
        c->r[6] = 2;
        *H(ARG(0) + 22) = (uint16_t)c->r[5];
        *B(ARG(0) + 9) = 2;
        c->r[5] = 0x19;
        c->r[31] = 0x089CFFB8u; f_089D8C40(c);
    }
    frame_out(c);
}

/* (obj): when its +76 is set, +5 one up, +74 = 4, +96 from +104, +112 from +114, +78 = 1; then
 * 0x08821AA8 (0x20 frame). */
SFA_FUNC(089D100C, if_76_speed_from_104) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 76);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] != 0) {
        c->r[5] = *B(ARG(0) + 5) + 1u;
        c->r[6] = 4;
        *B(ARG(0) + 5) = (uint8_t)c->r[5];
        c->r[5] = *W(ARG(0) + 104);
        *B(ARG(0) + 74) = 4;
        c->r[6] = (uint32_t)S16(ARG(0) + 114);
        *W(ARG(0) + 96) = c->r[5];
        c->r[5] = 1;
        *H(ARG(0) + 112) = (uint16_t)c->r[6];
        *B(ARG(0) + 78) = 1;
    }
    c->r[31] = 0x089D1054u; f_08821AA8(c);
    frame_out(c);
}

/* (obj): when bit 7 of its +75 is set, its +82 goes round 0..3 and 0x089D8C40 (obj, 0x1B + +82);
 * else 0x08821AA8 (0x20 frame). */
SFA_FUNC(089D1744, round_82_8c40) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)c->r[5] >= 0) { c->r[31] = 0x089D1794u; f_08821AA8(c); frame_out(c); return; }
    c->r[5] = (uint32_t)S16(ARG(0) + 82) + 1;
    *H(ARG(0) + 82) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)S16(ARG(0) + 82) & 3;
    *H(ARG(0) + 82) = (uint16_t)c->r[5];
    c->r[5] = ((uint32_t)S16(ARG(0) + 82) + 0x1B) & 0xFFFF;
    c->r[31] = 0x089D1780u; f_089D8C40(c);
    frame_out(c);
}


/* (obj): when its owner's (+88) +123 is set, +5 one up, +92 = -+96 and 0x089D8C40 (obj, 0x11); else
 * 0x08821AA8 (0x20 frame). */
SFA_FUNC(089D3C4C, by_owner_123_back_8c40) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 88);
    c->r[5] = (uint32_t)S8(c->r[5] + 123);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] == 0) { c->r[31] = 0x089D3C9Cu; f_08821AA8(c); frame_out(c); return; }
    c->r[5] = *B(ARG(0) + 5) + 1u;
    c->r[6] = *W(ARG(0) + 96);
    *B(ARG(0) + 5) = (uint8_t)c->r[5];
    c->r[5] = 0 - c->r[6];
    c->r[6] = ARG(0) + 0x58;
    *W(c->r[6] + 4) = c->r[5];
    c->r[5] = 0x11;
    c->r[31] = 0x089D3C88u; f_089D8C40(c);
    frame_out(c);
}

/* (obj): when its +77 is set, +5 one up, +132 from y (+22), +98 from +112, x (+18) 40 back; then
 * 0x08821AA8 (0x20 frame). */
SFA_FUNC(089D4164, if_77_keep_y_x_back_40) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] != 0) {
        c->r[5] = *B(ARG(0) + 5) + 1u;
        c->r[6] = (uint32_t)S16(ARG(0) + 22);
        *B(ARG(0) + 5) = (uint8_t)c->r[5];
        c->r[5] = (uint32_t)S16(ARG(0) + 112);
        *H(ARG(0) + 132) = (uint16_t)c->r[6];
        c->r[6] = ARG(0) + 0x60;
        *H(c->r[6] + 2) = (uint16_t)c->r[5];
        c->r[5] = (uint32_t)S16(ARG(0) + 18) - 40;
        *H(ARG(0) + 18) = (uint16_t)c->r[5];
    }
    c->r[31] = 0x089D41ACu; f_08821AA8(c);
    frame_out(c);
}

void f_089CF0A4(Cpu *c);

/* (obj, rec): when the rec's +2 has reached the obj's +120, +5 one up and 0x089D8C40 (obj, 0); else
 * 0x08821AA8 (0x20 frame). */
static void reached_120_8c40_0_at(Cpu *c, uint32_t b_call, uint32_t b_else) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 120);
    c->r[5] = (uint32_t)S16(ARG(1) + 2);
    c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] != 0) { c->r[31] = b_else; f_08821AA8(c); frame_out(c); return; }
    c->r[6] = *B(ARG(0) + 5) + 1u;
    c->r[5] = 0;
    *B(ARG(0) + 5) = (uint8_t)c->r[6];
    c->r[31] = b_call; f_089D8C40(c);
    frame_out(c);
}
SFA_FUNC(089D36E4, reached_120_8c40_0) { reached_120_8c40_0_at(c, 0x089D3720u, 0x089D3734u); }
SFA_FUNC(089D5F8C, reached_120_8c40_0_b) { reached_120_8c40_0_at(c, 0x089D5FC8u, 0x089D5FDCu); }

/* (obj): y (+20) by +100, +100 sped by +108; step 2 once y (+22) is 256 or more, else 0x08821AA8 (0x20
 * frame). */
SFA_FUNC(089D55C0, fall_until_256) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 20);
    c->r[6] = *W(ARG(0) + 100);
    c->r[7] = *W(ARG(0) + 108);
    c->r[5] += c->r[6];
    *W(ARG(0) + 20) = c->r[5];
    c->r[5] = c->r[6] + c->r[7];
    c->r[6] = (uint32_t)S16(ARG(0) + 22);
    *W(ARG(0) + 100) = c->r[5];
    c->r[5] = (int32_t)c->r[6] < 256;
    *W(c->r[29] + 16) = c->r[31];
    int above = c->r[5] != 0;
    c->r[5] = 2;
    if (above) { c->r[31] = 0x089D55FCu; f_08821AA8(c); }
    else *B(ARG(0) + 4) = 2;
    frame_out(c);
}

/* (obj): 0x08821044 and 0x089CF0A4; unless its +78 is set, +5 one up and 0x089D8C40 (obj, 0), else
 * 0x08821AA8 (0x20 frame). Three copies. */
static void f1044_f0a4_unless_78_at(Cpu *c, uint32_t b1, uint32_t b2, uint32_t b_call, uint32_t b_else) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = b1; f_08821044(c);
    ARG(0) = c->r[16]; c->r[31] = b2; f_089CF0A4(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 78);
    if (ARG(0) == 0) {
        c->r[5] = *B(c->r[16] + 5);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 5) = (uint8_t)c->r[5];
        c->r[5] = 0;
        c->r[31] = b_call; f_089D8C40(c);
    } else {
        ARG(0) = c->r[16]; c->r[31] = b_else; f_08821AA8(c);
    }
    frame_s0_out(c);
}
SFA_FUNC(089D586C, f1044_f0a4_unless_78) { f1044_f0a4_unless_78_at(c, 0x089D5880u, 0x089D5888u, 0x089D58ACu, 0x089D58BCu); }
SFA_FUNC(089D5C70, f1044_f0a4_unless_78_b) { f1044_f0a4_unless_78_at(c, 0x089D5C84u, 0x089D5C8Cu, 0x089D5CB0u, 0x089D5CC0u); }
SFA_FUNC(089D5E5C, f1044_f0a4_unless_78_c) { f1044_f0a4_unless_78_at(c, 0x089D5E70u, 0x089D5E78u, 0x089D5E9Cu, 0x089D5EACu); }

/* (obj, rec): when the rec's +2 has reached the obj's +80, +5 one up and 0x089D8C40 (obj, +138); else
 * 0x08821AA8 (0x20 frame). */
SFA_FUNC(089D5A2C, reached_80_8c40_by_138) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S16(ARG(1) + 2);
    c->r[6] = (uint32_t)S8(ARG(0) + 80);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
    if (c->r[5] != 0) { c->r[31] = 0x089D5A7Cu; f_08821AA8(c); frame_out(c); return; }
    c->r[5] = *B(ARG(0) + 5) + 1u;
    c->r[6] = (uint32_t)S8(ARG(0) + 138) << 24;
    *B(ARG(0) + 5) = (uint8_t)c->r[5];
    c->r[5] = (uint32_t)((int32_t)c->r[6] >> 24) & 0xFFFF;
    c->r[31] = 0x089D5A68u; f_089D8C40(c);
    frame_out(c);
}

/* (obj): its count at +82 one down; once it is below zero, +5 one up, +78 = 2 and 0x089D8C40 (obj, 0);
 * else 0x08821AA8 (0x20 frame). */
SFA_FUNC(089D5DBC, count_82_78_2_8c40) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S16(ARG(0) + 82) - 1;
    c->r[7] = c->r[6] << 16;
    c->r[5] = (uint32_t)((int32_t)c->r[7] >> 16);
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = (uint16_t)c->r[6];
    if ((int32_t)c->r[5] >= 0) { c->r[31] = 0x089D5E0Cu; f_08821AA8(c); frame_out(c); return; }
    c->r[5] = *B(ARG(0) + 5) + 1u;
    c->r[6] = 2;
    *B(ARG(0) + 5) = (uint8_t)c->r[5];
    *B(ARG(0) + 78) = 2;
    c->r[5] = 0;
    c->r[31] = 0x089D5DF8u; f_089D8C40(c);
    frame_out(c);
}

/* (obj): its +82 one down; when bit 7 of its +75 is set, +5 one up and 0x089D8C40 (obj, +137); else
 * 0x08821AA8 (0x20 frame). */
SFA_FUNC(089D64B8, down_82_by_75_8c40_137) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S16(ARG(0) + 82) - 1;
    c->r[6] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = (uint16_t)c->r[5];
    if ((int32_t)c->r[6] >= 0) { c->r[31] = 0x089D6508u; f_08821AA8(c); frame_out(c); return; }
    c->r[5] = *B(ARG(0) + 5) + 1u;
    c->r[6] = (uint32_t)S8(ARG(0) + 137) << 24;
    *B(ARG(0) + 5) = (uint8_t)c->r[5];
    c->r[5] = (uint32_t)((int32_t)c->r[6] >> 24) & 0xFFFF;
    c->r[31] = 0x089D64F4u; f_089D8C40(c);
    frame_out(c);
}

void f_0880A39C(Cpu *c); void f_08822934(Cpu *c); void f_08823304(Cpu *c); void f_088D2B54(Cpu *c);
void f_08823338(Cpu *c); void f_08823074(Cpu *c); void f_0881F1FC(Cpu *c); void f_088219B0(Cpu *c);
void f_08821424(Cpu *c);

/* A reset: 0x0880A39C, 0x08822934, 0x08823304, 0x088D2B54, then 0x08823338 (6, k) for k = 0x10..0x14
 * and 0x19 (0x20 frame). */
SFA_FUNC(088177A0, reset_and_six_3338) {
    static const uint8_t ks[6] = { 0x10, 0x11, 0x12, 0x13, 0x14, 0x19 };
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[31];
    c->r[31] = 0x088177B0u; f_0880A39C(c);
    c->r[31] = 0x088177B8u; f_08822934(c);
    c->r[31] = 0x088177C0u; f_08823304(c);
    c->r[31] = 0x088177C8u; f_088D2B54(c);
    for (int i = 0; i < 6; i++) {
        ARG(0) = 6; c->r[5] = ks[i];
        c->r[31] = 0x088177D4u + 12u * (uint32_t)i; f_08823338(c);
    }
    frame_out(c);
}

/* (obj): when any of the buttons 0x8180 in the word at 0x08B014D8 is held, +2 = 8, +9 = -1 and step
 * 0x50 (5 and 0x49 when its +5 is not 4). */
SFA_FUNC(0881830C, by_buttons_8180_step) {
    c->r[6] = (uint32_t)S8(ARG(0) + 5);
    c->r[5] = *W(0x08B014D8u);
    c->r[7] = 4;
    c->r[5] &= 0x8180;
    int four = c->r[6] == 4;
    int none = c->r[5] == 0;
    c->r[5] = four ? 8 : 5;
    if (none) return;
    c->r[6] = 0xFFFFFFFFu;
    *B(ARG(0) + 2) = (uint8_t)c->r[5];
    c->r[5] = four ? 0x50 : 0x49;
    *B(ARG(0) + 9) = 0xFF;
    *B(ARG(0) + 4) = (uint8_t)c->r[5];
}

/* A new object from 0x08823074, when there is one: +8 the word at 0x08A0D888, +12 = 0x08A0D894, +16
 * = 0x092EEA00, +20 = 0x0881EEF4, then 0x0881F1FC on it (0x20 frame). */
SFA_FUNC(088207C4, new_obj_f1fc) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[31];
    c->r[31] = 0x088207D4u; f_08823074(c);
    ARG(0) = c->r[2];
    c->r[5] = 0x08A10000u;
    if (ARG(0) != 0) {
        c->r[5] = *W(0x08A0D888u);
        c->r[6] = 0x08A10000u;
        *W(ARG(0) + 8) = c->r[5];
        c->r[5] = 0x08A0D894u;
        c->r[6] = 0x092E8A00u;
        *W(ARG(0) + 12) = c->r[5];
        c->r[5] = 0x092EEA00u;
        *W(ARG(0) + 16) = c->r[5];
        c->r[5] = 0x0881EEF4u;
        *W(ARG(0) + 20) = c->r[5];
        c->r[31] = 0x08820814u; f_0881F1FC(c);
    }
    frame_out(c);
}

/* (obj): its +1 one up, then the seven 0x354-byte records at 0x09517E38 cleared. */
SFA_FUNC(0883E258, up_1_clear_7e38) {
    c->r[6] = (uint32_t)S8(ARG(0) + 1) + 1;
    *B(ARG(0) + 1) = (uint8_t)c->r[6];
    ARG(0) = 0x09517E38u;
    for (c->r[5] = 0; (int32_t)c->r[5] < 7; c->r[5]++, ARG(0) += 0x354) {
        c->r[7] = ARG(0);
        for (c->r[6] = 0; c->r[6] < 0x354; c->r[6]++, c->r[7]++) *B(c->r[7]) = 0;
    }
    c->r[6] = 0;
    c->r[8] = 0;
}

/* (obj): +9 and +14 cleared, step (+4) one up, +38 = 0, +24 = 7, then the handler the table at
 * 0x08AB69E0 holds for its +3, called (0x20 frame). */
SFA_FUNC(089D95C8, next_step_by_3_69e0) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 4);
    *B(ARG(0) + 9) = 0;
    c->r[5] += 1;
    *B(ARG(0) + 4) = (uint8_t)c->r[5];
    c->r[5] = *B(ARG(0) + 3);
    *H(ARG(0) + 38) = 0;
    c->r[6] = 7;
    *B(ARG(0) + 14) = 0;
    *H(ARG(0) + 24) = 7;
    c->r[6] = 0x08AB69E0u;
    c->r[5] = *W((c->r[5] << 2) + c->r[6]);
    *W(c->r[29] + 16) = c->r[31];
    c->r[31] = 0x089D9610u; rt_call_indirect(c, c->r[5]);
    frame_out(c);
}

/* (obj, rec): step 2 once the rec's +2 has reached the obj's +119, else 0x088219B0 and 0x08821424
 * (0x20 frame). */
SFA_FUNC(089DBE68, reached_119_or_19b0_1424) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 119);
    c->r[5] = (uint32_t)S16(ARG(1) + 2);
    c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) { ARG(0) = 2; *B(c->r[16] + 4) = 2; }
    else {
        ARG(0) = c->r[16]; c->r[31] = 0x089DBEA8u; f_088219B0(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089DBEB0u; f_08821424(c);
    }
    frame_s0_out(c);
}

/* (obj): its speed +104 sped by +108; once it passes the limit +92 (either way), it is set there, the
 * pull +108 turned round and the limit turned round. */
SFA_FUNC(089DBF10, speed_104_bounce_92) {
    c->r[8] = *W(ARG(0) + 104);
    c->r[9] = *W(ARG(0) + 108);
    c->r[7] = ARG(0) + 0x58;
    c->r[8] += c->r[9];
    *W(ARG(0) + 104) = c->r[8];
    c->r[6] = *W(c->r[7] + 4);
    c->r[5] = c->r[6];
    if ((int32_t)c->r[9] < 0) { c->r[8] = 0 - c->r[8]; c->r[5] = 0 - c->r[6]; }
    c->r[5] = (int32_t)c->r[8] < (int32_t)c->r[5];
    int below = c->r[5] != 0;
    c->r[5] = 0 - c->r[9];
    if (below) return;
    *W(ARG(0) + 104) = c->r[6];
    *W(ARG(0) + 108) = c->r[5];
    ARG(0) = 0 - *W(c->r[7] + 4);
    *W(c->r[7] + 4) = ARG(0);
}

/* The end of a lookup (s0..s4 kept, 0x30 frame): when a0 is below 2 and s0 is below the limit of
 * entry s3 of the table of pairs at 0x08ACCEB0, the answer (v0) is that entry's value. */
SFA_FUNC(089E2FFC, tail_pair_ceb0) {
    ARG(0) = (int32_t)ARG(0) < 2;
    int low = ARG(0) != 0;
    ARG(0) = 0x08AD0000u;
    if (low) {
        c->r[19] <<= 3;
        ARG(0) = 0x08ACCEB0u;
        c->r[19] += ARG(0);
        ARG(0) = *W(c->r[19] + 4);
        ARG(0) = (int32_t)c->r[16] < (int32_t)ARG(0);
        if (ARG(0) != 0) c->r[2] = *W(c->r[19]);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[19] = *W(c->r[29] + 28);
    c->r[20] = *W(c->r[29] + 32);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}

void f_0884EBB4(Cpu *c); void f_0886AFB0(Cpu *c); void f_088214E8(Cpu *c);


/* (obj): +128 one up, +129, +0, +1, +3 cleared, +2 = 0x80, then the handler the table at 0x08A12D58
 * holds for its +92, called (0x20 frame). */
SFA_FUNC(08842E78, restart_by_92_2d58) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 128);
    *B(ARG(0) + 129) = 0;
    c->r[5] += 1;
    *B(ARG(0) + 128) = (uint8_t)c->r[5];
    *B(ARG(0)) = 0;
    c->r[6] = *B(ARG(0) + 92);
    c->r[5] = 0x80;
    *B(ARG(0) + 1) = 0;
    *B(ARG(0) + 2) = 0x80;
    c->r[5] = c->r[6] << 2;
    c->r[6] = 0x08A12D58u;
    *B(ARG(0) + 3) = 0;
    c->r[5] = *W(c->r[5] + c->r[6]);
    *W(c->r[29] + 16) = c->r[31];
    c->r[31] = 0x08842EC4u; rt_call_indirect(c, c->r[5]);
    frame_out(c);
}

/* (obj): shown (+1) only while the +58 of the 0x354-byte record for its +78 at 0x09524AF0 is set, then
 * at its owner's (+88) place moved by (0xF6, 0x15). */
SFA_FUNC(08846CFC, shown_by_record_78) {
    c->r[5] = (uint32_t)S8(ARG(0) + 78);
    c->r[6] = 0x354;
    { int64_t m = (int64_t)(int32_t)c->r[5] * (int32_t)c->r[6]; c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32); }
    c->r[6] = 0x09524AF0u;
    c->r[5] = *W(ARG(0) + 88);
    *B(ARG(0) + 1) = 0;
    c->r[7] = c->lo;
    c->r[6] = c->r[7] + c->r[6];
    c->r[6] = (uint32_t)S8(c->r[6] + 58);
    int off = c->r[6] == 0;
    c->r[6] = 1;
    if (off) return;
    *B(ARG(0) + 1) = 1;
    c->r[6] = (uint32_t)S16(c->r[5] + 18) + 0xF6;
    *H(ARG(0) + 18) = (uint16_t)c->r[6];
    c->r[5] = (uint32_t)S16(c->r[5] + 22) + 0x15;
    *H(ARG(0) + 22) = (uint16_t)c->r[5];
}

/* The end of a routine with the object in s0 (0x20 frame): when bit 7 of its +75 is set, +5 cleared
 * and 0x0884EBB4; else 0x088219B0 unless the round's +37 or +52 is set, then 0x088214E8 (it, 0x20). */
SFA_FUNC(0884EB48, tail_by_75_ebb4_or_214e8) {
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    int high = (int32_t)ARG(0) < 0;
    ARG(0) = 0x092E0000u;
    if (high) {
        *B(c->r[16] + 5) = 0;
        ARG(0) = c->r[16]; c->r[31] = 0x0884EB60u; f_0884EBB4(c);
    } else {
        ARG(0) = 0x092E1228u;
        c->r[5] = (uint32_t)S8(ARG(0) + 37);
        ARG(0) = (uint32_t)S8(ARG(0) + 52);
        ARG(0) = c->r[5] | ARG(0);
        int busy = ARG(0) != 0;
        ARG(0) = c->r[16];
        if (!busy) { c->r[31] = 0x0884EB88u; f_088219B0(c); ARG(0) = c->r[16]; }
        c->r[5] = 0x20; c->r[31] = 0x0884EB94u; f_088214E8(c);
    }
    frame_s0_out(c);
}

/* (fighter): when the half-word at 0x08E75916 is 6, +7 one up, facing (+11) from +697, the half-word
 * at 0x08E75924 = 60 and 0x0886163C (fighter, 2); else 0x08861848 (0x20 frame). */
SFA_FUNC(0885F270, if_5916_6_face_163c_2) {
    c->r[29] -= 0x20;
    c->r[5] = 0x08E75910u;
    c->r[7] = *H(c->r[5] + 6);
    c->r[6] = 6;
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[7] != 6) { c->r[31] = 0x0885F298u; f_08861848(c); frame_out(c); return; }
    c->r[6] = *B(ARG(0) + 7);
    c->r[7] = (uint32_t)S8(ARG(0) + 697);
    c->r[6] += 1;
    *B(ARG(0) + 7) = (uint8_t)c->r[6];
    *B(ARG(0) + 11) = (uint8_t)c->r[7];
    c->r[6] = 0x3C;
    *H(c->r[5] + 20) = 0x3C;
    c->r[5] = 2;
    c->r[31] = 0x0885F2C4u; f_0886163C(c);
    frame_out(c);
}

/* (fighter): v0 = whether two or more of the three buttons a, b, d are held (or pressed) in +760 | +762. */
static void two_of_three(Cpu *c, uint32_t a, uint32_t b, uint32_t d) {
    c->r[6] = *H(ARG(0) + 760);
    ARG(0) = *H(ARG(0) + 762);
    c->r[5] = 0;
    ARG(0) = (c->r[6] | ARG(0)) & 0xFFFF;
    c->r[6] = ARG(0) & a;
    if (c->r[6] != 0) c->r[5] = 1;
    c->r[6] = ARG(0) & b;
    if (c->r[6] != 0) c->r[5] = (c->r[5] + 1) & 0xFFFF;
    ARG(0) &= d;
    if (ARG(0) != 0) c->r[5] = (c->r[5] + 1) & 0xFFFF;
    c->r[2] = ((int32_t)c->r[5] < 2) ^ 1;
}
SFA_FUNC(08869BE0, two_of_punches) { two_of_three(c, 0x10, 0x20, 0x40); }
SFA_FUNC(08869C34, two_of_kicks) { two_of_three(c, 0x80, 0x100, 0x200); }

/* (fighter, x): v0 cleared; unless its owner (+92) is in the air (+73 clear), or its +573 or +702 is
 * set, 0x0886AFB0 (fighter, owner, x) (0x20 frame). */
SFA_FUNC(0886AD10, afb0_if_owner_free) {
    c->r[29] -= 0x20;
    c->r[6] = *W(ARG(0) + 92);
    c->r[7] = c->r[5];
    c->r[5] = (uint32_t)S8(c->r[6] + 73);
    c->r[8] = (uint32_t)S8(c->r[6] + 573);
    c->r[5] = c->r[5] < 1u;
    c->r[9] = (uint32_t)S8(c->r[6] + 702);
    c->r[5] = c->r[8] | c->r[5];
    c->r[8] = c->r[5] | c->r[9];
    c->r[5] = ARG(0);
    c->r[2] = 0;
    *W(c->r[29] + 16) = c->r[31];
    ARG(0) = c->r[7];
    if (c->r[8] == 0) {
        c->r[7] = ARG(0);
        ARG(0) = c->r[5];
        c->r[5] = c->r[6];
        c->r[6] = c->r[7];
        c->r[31] = 0x0886AD5Cu; f_0886AFB0(c);
    }
    frame_out(c);
}

void f_0887A10C(Cpu *c); void f_08879C8C(Cpu *c); void f_0887DF88(Cpu *c); void f_08821330(Cpu *c);
void f_088728B0(Cpu *c);

/* (obj): +9, +12, +13 cleared, +24 = 5, +148 = 3, placed (x +18, y +22) at the pair for its +82 in
 * the table given. Three copies. */
static void place_by_82_at(Cpu *c, uint32_t table) {
    c->r[5] = (uint32_t)S16(ARG(0) + 82);
    c->r[6] = 5;
    *B(ARG(0) + 9) = 0;
    *H(ARG(0) + 24) = 5;
    *B(ARG(0) + 12) = 0;
    c->r[6] = 3;
    *B(ARG(0) + 13) = 0;
    c->r[5] += c->r[5];
    *W(ARG(0) + 148) = 3;
    c->r[7] = table;
    c->r[6] = c->r[5] + c->r[5] + c->r[7];
    c->r[5] += 1;
    c->r[6] = *H(c->r[6]);
    c->r[5] += c->r[5];
    *H(ARG(0) + 18) = (uint16_t)c->r[6];
    c->r[5] = *H(c->r[5] + c->r[7]);
    *H(ARG(0) + 22) = (uint16_t)c->r[5];
}
SFA_FUNC(08841A78, place_by_82_2b64) { place_by_82_at(c, 0x08A12B64u); }
SFA_FUNC(08884AD8, place_by_82_52e8) { place_by_82_at(c, 0x08A252E8u); }
SFA_FUNC(08884B6C, place_by_82_5300) { place_by_82_at(c, 0x08A25300u); }

/* The end of a routine with the fighter in s0 and its buttons in s1 (s0, s1 kept, 0x20 frame): the
 * buttons get 0x40 when the rec (a1) is at 0x90 (+112); 0x088728B0 (rec, buttons); then the fighter's
 * +68 = half the byte for the low four buttons in the table at 0x08A21F4E. */
SFA_FUNC(088727B0, tail_buttons_28b0_68) {
    ARG(0) = (uint32_t)S16(c->r[5] + 112);
    c->r[6] = 0x90;
    int at90 = ARG(0) == 0x90;
    ARG(0) = c->r[5];
    if (at90) { c->r[17] = (c->r[17] | 0x40) & 0xFF; ARG(0) = c->r[5]; }
    c->r[5] = c->r[17];
    c->r[31] = 0x08872880u; f_088728B0(c);
    c->r[5] = 0x08A21F4Eu;
    ARG(0) = *B((c->r[17] & 0xF) + c->r[5]);
    ARG(0) = (uint32_t)((int32_t)ARG(0) >> 1);
    *B(c->r[16] + 68) = (uint8_t)ARG(0);
    tail_s0_s1(c);
}

/* (obj, x): unless its owner (+92) has +73 = 1, 0x0887A10C (obj, x); else +482 cleared, +483 = 3 and
 * steps 1, 0, 0, 0 (v0 = x) (0x20 frame). */
SFA_FUNC(088776E0, a10c_unless_owner_73) {
    c->r[29] -= 0x20;
    c->r[6] = *W(ARG(0) + 92);
    c->r[6] = (uint32_t)S8(c->r[6] + 73);
    c->r[7] = 1;
    *W(c->r[29] + 16) = c->r[31];
    c->r[2] = c->r[5];
    if (c->r[6] != 1) { c->r[5] = c->r[2]; c->r[31] = 0x08877704u; f_0887A10C(c); frame_out(c); return; }
    c->r[5] = 3;
    *B(ARG(0) + 482) = 0;
    c->r[6] = 1;
    *B(ARG(0) + 483) = 3;
    *B(ARG(0) + 4) = 1;
    *B(ARG(0) + 7) = 0;
    *B(ARG(0) + 6) = 0;
    *B(ARG(0) + 5) = 0;
    frame_out(c);
}

/* (obj, rec): 0x0887A10C (obj, rec + 2) while its +112 is below the rec's half-word, else 0x08879C8C
 * (obj, rec + 2) (0x20 frame). */
SFA_FUNC(088796A8, a10c_or_9c8c_by_112) {
    c->r[29] -= 0x20;
    c->r[6] = *H(c->r[5]);
    c->r[7] = c->r[5] + 2;
    c->r[5] = (uint32_t)S16(ARG(0) + 112);
    c->r[6] = (int32_t)c->r[5] < (int32_t)c->r[6];
    c->r[5] = ARG(0);
    *W(c->r[29] + 16) = c->r[31];
    int below = c->r[6] != 0;
    ARG(0) = c->r[7];
    c->r[6] = ARG(0);
    ARG(0) = c->r[5];
    c->r[5] = c->r[6];
    if (below) { c->r[31] = 0x088796E0u; f_0887A10C(c); }
    else { c->r[31] = 0x088796FCu; f_08879C8C(c); }
    frame_out(c);
}

/* (obj): 0x088219B0; when bit 7 of its +75 is set, +5 one up and 0x0887DF88 (obj, +78); then
 * 0x088215C4 (0x20 frame). */
SFA_FUNC(0887FA88, f19b0_by_75_df88_end) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0887FA9Cu; f_088219B0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75) & 0x80;
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 5);
        c->r[5] = (uint32_t)S8(c->r[16] + 78) << 24;
        ARG(0) += 1;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
        c->r[5] = (uint32_t)((int32_t)c->r[5] >> 24) & 0xFFFF;
        ARG(0) = c->r[16]; c->r[31] = 0x0887FAD0u; f_0887DF88(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0887FAD8u; f_088215C4(c);
    frame_s0_out(c);
}

/* (obj, dx): placed dx in front of (mirrored on 384 when facing left, +11 clear) the x of what
 * 0x08821330 answers, y (+22) its floor +132 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(08883910, place_by_1330) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = ARG(0);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = c->r[5];
    c->r[31] = 0x0888392Cu; f_08821330(c);
    c->r[5] = *B(c->r[17] + 11);
    ARG(0) = c->r[2];
    if (c->r[5] == 0) { c->r[5] = 0x180; c->r[16] = 0x180 - c->r[16]; }
    ARG(0) = (uint32_t)S16(ARG(0) + 18);
    c->r[5] = (uint32_t)S16(c->r[17] + 132);
    ARG(0) = c->r[16] + ARG(0);
    *H(c->r[17] + 18) = (uint16_t)ARG(0);
    *H(c->r[17] + 22) = (uint16_t)c->r[5];
    tail_s0_s1(c);
}

/* (fighter, k): +448 and +338 = k, +376 and +449 = 2, +429, +81, +438 and the steps cleared; when bit 1
 * of its +337 is set, +112 = 0x12 and +424 gets 0x12. */
SFA_FUNC(088A0E18, reset_steps_by_k) {
    *B(ARG(0) + 448) = (uint8_t)c->r[5];
    c->r[6] = 2;
    *B(ARG(0) + 338) = (uint8_t)c->r[5];
    *B(ARG(0) + 376) = 2;
    *B(ARG(0) + 449) = 2;
    *B(ARG(0) + 429) = 0;
    *B(ARG(0) + 81) = 0;
    *B(ARG(0) + 438) = 0;
    *B(ARG(0) + 6) = 0;
    c->r[5] = (uint32_t)S8(ARG(0) + 337);
    *B(ARG(0) + 5) = 0;
    c->r[5] &= 2;
    *B(ARG(0) + 4) = 0;
    if (c->r[5] == 0) return;
    c->r[5] = (uint32_t)S16(ARG(0) + 424);
    c->r[6] = 0x12;
    *H(ARG(0) + 112) = 0x12;
    c->r[5] |= 0x12;
    *H(ARG(0) + 424) = (uint16_t)c->r[5];
}

void f_088D36D0(Cpu *c); void f_0886AE04(Cpu *c);

/* (fighter): steps 1, 0, 3, 2, +696 cleared, 0x088D36D0, +73 and +235 cleared, then 0x0886163C
 * (fighter, 0x11) (0x20 frame). */
SFA_FUNC(088D3ABC, steps_1_0_3_2_36d0_163c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 1;
    *B(c->r[16] + 4) = 1;
    ARG(0) = 3;
    *B(c->r[16] + 5) = 0;
    c->r[5] = 2;
    *B(c->r[16] + 6) = 3;
    *B(c->r[16] + 7) = 2;
    *B(c->r[16] + 696) = 0;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x088D3AF4u; f_088D36D0(c);
    *B(c->r[16] + 73) = 0;
    *B(c->r[16] + 235) = 0;
    ARG(0) = c->r[16]; c->r[5] = 0x11; c->r[31] = 0x088D3B08u; f_0886163C(c);
    frame_s0_out(c);
}

/* The end of a set-up with the record in s0 (s0 kept at 0, 0x10 frame): +20 = 0x08A3EABC when a0 is
 * below 2, else 0x08A3EB14; +24, +2, +0 and +47 cleared. */
SFA_FUNC(088D6EA0, tail_set_eabc_or_eb14) {
    ARG(0) = (int32_t)ARG(0) < 2;
    ARG(0) = ARG(0) != 0 ? 0x08A3EABCu : 0x08A3EB14u;
    *W(c->r[16] + 20) = ARG(0);
    *H(c->r[16] + 24) = 0;
    *H(c->r[16] + 2) = 0;
    *H(c->r[16]) = 0;
    *B(c->r[16] + 47) = 0;
    c->r[16] = *W(c->r[29]);
    c->r[31] = *W(c->r[29] + 4);
    c->r[29] += 0x10;
}

/* (obj, n, lim): +93 = 1 when lim is below n rounded down to sixes, or when +98 is below n's
 * remainder by 6; else +93 cleared. */
SFA_FUNC(088EA688, flag_93_by_sixes) {
    c->r[7] = c->r[6];
    c->r[6] = 6;
    DIV(c, c->r[5], c->r[6]);
    c->r[8] = c->lo;
    c->r[9] = c->r[8] + c->r[8];
    c->r[8] = c->r[8] + c->r[9];
    c->r[8] = c->r[8] + c->r[8];
    c->r[7] = (int32_t)c->r[7] < (int32_t)c->r[8];
    if (c->r[7] != 0) { c->r[5] = 1; *B(ARG(0) + 93) = 1; return; }
    DIV(c, c->r[5], c->r[6]);
    c->r[5] = *H(ARG(0) + 98);
    c->r[6] = c->hi;
    c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
    int set = c->r[5] != 0;
    c->r[5] = 1;
    *B(ARG(0) + 93) = set ? 1 : 0;
}

/* (fighter): its +82 one down; when its +77 is 1, +6 one up, +77 cleared and +74 = 4; else 0x08861848
 * (0x20 frame). */
SFA_FUNC(088EDFF8, down_82_if_77_next) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S16(ARG(0) + 82);
    c->r[6] = (uint32_t)S8(ARG(0) + 77);
    c->r[5] -= 1;
    *H(ARG(0) + 82) = (uint16_t)c->r[5];
    c->r[5] = 1;
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[6] != 1) { c->r[31] = 0x088EE048u; f_08861848(c); frame_out(c); return; }
    c->r[5] = *B(ARG(0) + 6) + 1u;
    c->r[6] = 4;
    *B(ARG(0) + 6) = (uint8_t)c->r[5];
    *B(ARG(0) + 77) = 0;
    *B(ARG(0) + 74) = 4;
    frame_out(c);
}




/* (fighter): +7 = 1, pushed (+96 0x80000, +104 -0x8000), 0x0887D144, 0x0886D468, 0x088370D8, then
 * 0x088616EC (fighter, 0x10 + +194) (0x20 frame). */
SFA_FUNC(088F43B0, push_80000_four_calls_10) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 1;
    *B(c->r[16] + 7) = 1;
    ARG(0) = 0x80000;
    c->r[5] = 0xFFFF8000u;
    *W(c->r[16] + 96) = 0x80000;
    *W(c->r[16] + 104) = 0xFFFF8000u;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x088F43E0u; f_0887D144(c);
    ARG(0) = c->r[16]; c->r[31] = 0x088F43E8u; f_0886D468(c);
    ARG(0) = c->r[16]; c->r[31] = 0x088F43F0u; f_088370D8(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16];
    c->r[5] = (c->r[5] + 0x10) & 0xFFFF;
    c->r[31] = 0x088F4404u; f_088616EC(c);
    frame_s0_out(c);
}

void f_0887FD2C(Cpu *c); void f_0886E3CC(Cpu *c); void f_088FF65C(Cpu *c); void f_0887DD30(Cpu *c);
void f_0886A530(Cpu *c);

/* (fighter): +7 one up, landed (y +22 its floor +132, +20, +235 and +73 cleared), 0x0887C614, then
 * 0x0886163C (fighter, 0x11) (0x20 frame). Two copies. */
static void up_land_c614_163c_at(Cpu *c, uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = (uint32_t)S16(c->r[16] + 132);
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *H(c->r[16] + 22) = (uint16_t)c->r[5];
    ARG(0) = 0;
    *B(c->r[16] + 235) = 0;
    *B(c->r[16] + 73) = 0;
    *H(c->r[16] + 20) = 0;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = b1; f_0887C614(c);
    ARG(0) = c->r[16]; c->r[5] = 0x11; c->r[31] = b2; f_0886163C(c);
    frame_s0_out(c);
}
SFA_FUNC(088F3F48, up_land_c614_163c) { up_land_c614_163c_at(c, 0x088F3F88u, 0x088F3F94u); }
SFA_FUNC(088F8A9C, up_land_c614_163c_b) { up_land_c614_163c_at(c, 0x088F8ADCu, 0x088F8AE8u); }


/* (fighter): 0x0886E3CC (owner +92, 9, 8) and (fighter, 9, 0xC), +7 one up, 0x0886B144 (fighter, 0x6D)
 * and 0x088616EC (fighter, 0x17) (0x20 frame). */
SFA_FUNC(088F55B4, two_e3cc_up_b144_16ec) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *W(c->r[16] + 92);
    c->r[5] = 9;
    *W(c->r[29] + 20) = c->r[31];
    c->r[6] = 8; c->r[31] = 0x088F55D4u; f_0886E3CC(c);
    ARG(0) = c->r[16]; c->r[5] = 9; c->r[6] = 0xC; c->r[31] = 0x088F55E4u; f_0886E3CC(c);
    c->r[5] = *B(c->r[16] + 7) + 1u;
    ARG(0) = c->r[16];
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    c->r[5] = 0x6D; c->r[31] = 0x088F55FCu; f_0886B144(c);
    ARG(0) = c->r[16]; c->r[5] = 0x17; c->r[31] = 0x088F5608u; f_088616EC(c);
    frame_s0_out(c);
}

/* (fighter): 0x0886469C when bit 7 of its +75 is set; else, unless its +77 is set, x (+16) by +96 and
 * +96 sped by +104, then 0x08861848 (0x20 frame). */
SFA_FUNC(088FCF1C, by_75_469c_or_slide) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)c->r[5] < 0) { c->r[31] = 0x088FCF38u; f_0886469C(c); frame_out(c); return; }
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    if (c->r[5] == 0) {
        c->r[5] = *W(ARG(0) + 16);
        c->r[6] = *W(ARG(0) + 96);
        c->r[7] = *W(ARG(0) + 104);
        c->r[5] += c->r[6];
        *W(ARG(0) + 16) = c->r[5];
        c->r[5] = c->r[6] + c->r[7];
        *W(ARG(0) + 96) = c->r[5];
    }
    c->r[31] = 0x088FCF70u; f_08861848(c);
    frame_out(c);
}

/* (fighter): when 0x088FF65C answers zero or more, +7 one up, +73 cleared, y (+22) its floor (+132),
 * 0x0887C614 and 0x088616EC (fighter, 0x31); else 0x08861848 (0x20 frame). */
SFA_FUNC(088FD048, f65c_land_16ec_31) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x088FD05Cu; f_088FF65C(c);
    if ((int32_t)c->r[2] < 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x088FD06Cu; f_08861848(c);
    } else {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S16(c->r[16] + 132);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 73) = 0;
        *H(c->r[16] + 22) = (uint16_t)c->r[5];
        ARG(0) = c->r[16]; c->r[31] = 0x088FD090u; f_0887C614(c);
        ARG(0) = c->r[16]; c->r[5] = 0x31; c->r[31] = 0x088FD09Cu; f_088616EC(c);
    }
    frame_s0_out(c);
}

/* (fighter): 0x0886469C when bit 7 of its +75 is set; else, when its +77 is set, 0x0887DD30 (fighter,
 * 0x5B), +77 cleared and 0x0886B144 (fighter, 0x59), then 0x08861848 (0x20 frame). */
SFA_FUNC(088FFA7C, by_75_469c_or_dd30_b144) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x088FFA9Cu; f_0886469C(c);
    } else {
        ARG(0) = (uint32_t)S8(c->r[16] + 77);
        int set = ARG(0) != 0;
        ARG(0) = c->r[16];
        if (set) {
            c->r[5] = 0x5B; c->r[31] = 0x088FFAB8u; f_0887DD30(c);
            *B(c->r[16] + 77) = 0;
            ARG(0) = c->r[16]; c->r[5] = 0x59; c->r[31] = 0x088FFAC8u; f_0886B144(c);
        }
        ARG(0) = c->r[16]; c->r[31] = 0x088FFAD0u; f_08861848(c);
    }
    frame_s0_out(c);
}


/* (fighter): 0x08862004; when it says so, it lands (+73 cleared, y +20 its floor +132) and 0x0886469C;
 * else +108 = -0x4000 once +100 is below zero, and 0x08861848 (0x20 frame). */
SFA_FUNC(089148EC, f2004_land_469c_or_fall) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08914900u; f_08862004(c);
    if (c->r[2] != 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        *B(c->r[16] + 73) = 0;
        ARG(0) <<= 16;
        *W(c->r[16] + 20) = ARG(0);
        ARG(0) = c->r[16]; c->r[31] = 0x0891493Cu; f_0886469C(c);
    } else {
        ARG(0) = *W(c->r[16] + 100);
        int up = (int32_t)ARG(0) >= 0;
        ARG(0) = 0xFFFFC000u;
        if (!up) *W(c->r[16] + 108) = ARG(0);
        ARG(0) = c->r[16]; c->r[31] = 0x08914920u; f_08861848(c);
    }
    frame_s0_out(c);
}

void f_0891B994(Cpu *c);

/* (fighter): +7 one up, the byte at +0x33C = 0xFF, +82 = 4, +96 = 0x80000 its sign kept (-0x80000 when
 * below zero), then 0x088616EC (fighter, 9) (0x20 frame). */
SFA_FUNC(0891A804, up_96_80000_by_sign) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 7) + 1u;
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    c->r[6] = 0xFF;
    c->r[5] = ARG(0) + 0x334;
    *B(c->r[5] + 8) = 0xFF;
    c->r[6] = *W(ARG(0) + 96);
    c->r[5] = 4;
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = 4;
    c->r[5] = (int32_t)c->r[6] >= 0 ? 0x80000u : 0xFFF80000u;
    *W(ARG(0) + 96) = c->r[5];
    c->r[5] = 9;
    c->r[31] = 0x0891A850u; f_088616EC(c);
    frame_out(c);
}

/* (fighter): 0x0891B994; once its +100 is below zero, +7 one up, turned round (+11) and 0x088616EC
 * (fighter, 0xB); else 0x08861848 (0x20 frame). */
SFA_FUNC(0891C510, b994_turn_when_falling) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0891C524u; f_0891B994(c);
    ARG(0) = *W(c->r[16] + 100);
    if ((int32_t)ARG(0) >= 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x0891C538u; f_08861848(c);
    } else {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = *B(c->r[16] + 11);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[5] ^ 1;
        *B(c->r[16] + 11) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; c->r[5] = 0xB; c->r[31] = 0x0891C560u; f_088616EC(c);
    }
    frame_s0_out(c);
}

/* (fighter): +77 and +656 cleared when +77 is set; then, when bit 7 of its +75 is set, steps 1, 0, 0,
 * 0 and 0x0886163C (fighter, 0), else 0x08861848 (0x20 frame). */
SFA_FUNC(0891FCB4, clear_77_by_75_steps_1) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] != 0) { *B(ARG(0) + 77) = 0; *B(ARG(0) + 656) = 0; }
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    int high = (int32_t)c->r[5] < 0;
    c->r[5] = 1;
    if (!high) { c->r[31] = 0x0891FD08u; f_08861848(c); frame_out(c); return; }
    *B(ARG(0) + 4) = 1;
    *B(ARG(0) + 5) = 0;
    *B(ARG(0) + 6) = 0;
    *B(ARG(0) + 7) = 0;
    c->r[5] = 0;
    c->r[31] = 0x0891FCF4u; f_0886163C(c);
    frame_out(c);
}

/* (obj): +9 = 2, +78 = 1, +12 and +13 cleared, +86 and +164 from its owner (+88: its +337, +164), then
 * 0x0882196C (obj, the word at 0x08A657C0) (0x20 frame). */
SFA_FUNC(089243E4, from_owner_picture_57c0) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 88);
    c->r[6] = 2;
    c->r[7] = 1;
    *B(ARG(0) + 9) = 2;
    *B(ARG(0) + 78) = 1;
    *B(ARG(0) + 12) = 0;
    *B(ARG(0) + 13) = 0;
    c->r[6] = (uint32_t)S8(c->r[5] + 337);
    *H(ARG(0) + 86) = (uint16_t)c->r[6];
    c->r[5] = *W(c->r[5] + 164);
    c->r[6] = 0x08A60000u;
    *W(ARG(0) + 164) = c->r[5];
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = *W(0x08A657C0u);
    c->r[31] = 0x08924430u; f_0882196C(c);
    frame_out(c);
}

/* (obj): step 2 when bit 7 of its +75 is set; else +13 = +78 + 1, +123 = 1 and 0x088219B0 (0x20 frame). */
SFA_FUNC(08924540, by_75_end_or_13_19b0) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    int high = (int32_t)c->r[5] < 0;
    c->r[5] = 2;
    if (high) { *B(ARG(0) + 4) = 2; frame_out(c); return; }
    c->r[5] = ARG(0);
    ARG(0) = (uint32_t)S8(c->r[5] + 78);
    c->r[6] = 1;
    *B(c->r[5] + 13) = (uint8_t)ARG(0);
    *B(c->r[5] + 123) = 1;
    c->r[6] = *B(c->r[5] + 13);
    c->r[7] = (uint32_t)S8(c->r[5] + 123);
    ARG(0) = c->r[5];
    c->r[6] += c->r[7];
    *B(c->r[5] + 13) = (uint8_t)c->r[6];
    c->r[31] = 0x08924580u; f_088219B0(c);
    frame_out(c);
}

/* (fighter): when its +77 is above zero, +7 one up, +82 = n, +108 = x (+18) and 0x0886E3CC (fighter,
 * a, b); then 0x08861848 (0x20 frame). Three copies. */
static void if_77_keep_x_e3cc_at(Cpu *c, uint32_t n, uint32_t a, uint32_t b, uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] > 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = n;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = (uint32_t)S16(c->r[16] + 18);
        *H(c->r[16] + 82) = (uint16_t)n;
        *W(c->r[16] + 108) = ARG(0);
        ARG(0) = c->r[16]; c->r[5] = a; c->r[6] = b; c->r[31] = b1; f_0886E3CC(c);
    }
    ARG(0) = c->r[16]; c->r[31] = b2; f_08861848(c);
    frame_s0_out(c);
}
SFA_FUNC(08924E94, if_77_keep_x_e3cc_8) { if_77_keep_x_e3cc_at(c, 8, 9, 4, 0x08924ED8u, 0x08924EE0u); }
SFA_FUNC(08924FA0, if_77_keep_x_e3cc_10) { if_77_keep_x_e3cc_at(c, 0x10, 9, 4, 0x08924FE4u, 0x08924FECu); }
SFA_FUNC(08924FFC, if_77_keep_x_e3cc_18) { if_77_keep_x_e3cc_at(c, 0x18, 0xA, 8, 0x08925040u, 0x08925048u); }

/* (fighter): when 0x0886AE04 (fighter, k) says so, +7 = 2 and 0x088616EC (fighter, kB); else +7 one
 * up and 0x088616EC (fighter, kA) (0x20 frame). */
static void ae04_step_2_or_up_at(Cpu *c, uint32_t k, uint32_t kA, uint32_t kB, uint32_t b1, uint32_t bA, uint32_t bB) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = k; c->r[31] = b1; f_0886AE04(c);
    int yes = c->r[2] != 0;
    ARG(0) = 2;
    if (yes) {
        *B(c->r[16] + 7) = 2;
        ARG(0) = c->r[16]; c->r[5] = kB; c->r[31] = bB; f_088616EC(c);
    } else {
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = kA; c->r[31] = bA; f_088616EC(c);
    }
    frame_s0_out(c);
}
SFA_FUNC(088F11EC, ae04_50_step_2_or_up) { ae04_step_2_or_up_at(c, 0x50, 0x1A, 0, 0x088F1204u, 0x088F1224u, 0x088F123Cu); }
SFA_FUNC(08928540, ae04_88_step_2_or_up) { ae04_step_2_or_up_at(c, 0x88, 0x1E, 0x33, 0x08928558u, 0x08928578u, 0x08928590u); }

/* (fighter): when its flag byte is set, +7 = 2, +237 = 1 when +81 is set (else -1) and 0x0887FD2C
 * (fighter, a, b); then 0x08861848 (0x20 frame). */
static void flag_fd2c_by_81_at(Cpu *c, int flag, uint32_t a, uint32_t b, uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + flag);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = 2;
        *B(c->r[16] + 7) = 2;
        c->r[5] = (uint32_t)S8(c->r[16] + 81);
        ARG(0) = c->r[5] != 0 ? 1 : 0xFFFFFFFFu;
        *B(c->r[16] + 237) = (uint8_t)ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = a;
        c->r[6] = b;
        c->r[31] = b1; f_0887FD2C(c);
    }
    ARG(0) = c->r[16]; c->r[31] = b2; f_08861848(c);
    frame_s0_out(c);
}
SFA_FUNC(088F4414, if_77_fd2c_by_81) { flag_fd2c_by_81_at(c, 77, 0xFFFFFFE8u, 0x1C, 0x088F4458u, 0x088F4460u); }
SFA_FUNC(0892B734, if_76_fd2c_by_81) { flag_fd2c_by_81_at(c, 76, 0x1E, 0x57, 0x0892B778u, 0x0892B780u); }

/* (fighter): x (+16) by +96; +77 cleared when it is 4, +7 one up when it is 0x16; then 0x08861848
 * (0x20 frame). */
SFA_FUNC(089272D0, slide_by_77) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 16);
    c->r[6] = *W(ARG(0) + 96);
    c->r[7] = (uint32_t)S8(ARG(0) + 77);
    c->r[5] += c->r[6];
    *W(ARG(0) + 16) = c->r[5];
    c->r[5] = 4;
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[7] == 4) *B(ARG(0) + 77) = 0;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    c->r[6] = 0x16;
    if (c->r[5] == 0x16) {
        c->r[5] = *B(ARG(0) + 7) + 1u;
        *B(ARG(0) + 7) = (uint8_t)c->r[5];
    }
    c->r[31] = 0x0892731Cu; f_08861848(c);
    frame_out(c);
}

/* (fighter): 0x08861848; its count at +82 one down, and when it runs out +7 one up, +82 = 1 and +237
 * cleared (0x20 frame). */
SFA_FUNC(0892C68C, f61848_count_82_237) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0892C6A0u; f_08861848(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
    c->r[5] = ARG(0) << 16;
    *H(c->r[16] + 82) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 1;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *H(c->r[16] + 82) = 1;
        *B(c->r[16] + 237) = 0;
    }
    frame_s0_out(c);
}

/* (fighter): the high byte of its +82 one down; 0x0886469C when it reaches zero, else 0x08861848 (0x20
 * frame). */
SFA_FUNC(0892CAA0, count_82_high_469c) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S16(ARG(0) + 82);
    c->r[6] = (uint32_t)((int32_t)c->r[5] >> 8);
    c->r[6] = (uint32_t)(int16_t)(uint16_t)c->r[6];
    c->r[6] -= 1;
    c->r[6] = (uint32_t)(int16_t)(uint16_t)c->r[6];
    c->r[7] = c->r[6] << 8;
    c->r[5] &= 0xFF;
    c->r[5] = c->r[7] | c->r[5];
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = (uint16_t)c->r[5];
    if (c->r[6] == 0) { c->r[31] = 0x0892CAF4u; f_0886469C(c); }
    else { c->r[31] = 0x0892CAE0u; f_08861848(c); }
    frame_out(c);
}

/* (fighter): 0x0886469C when bit 7 of its +75 is set; else, when its +77 is set, x (+18) 2 its way
 * (+11), then 0x08861848 (0x20 frame). */
SFA_FUNC(0892FB00, by_75_469c_or_step_x_2) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)c->r[5] < 0) { c->r[31] = 0x0892FB1Cu; f_0886469C(c); frame_out(c); return; }
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    if (c->r[5] != 0) {
        c->r[6] = (uint32_t)S16(ARG(0) + 18);
        c->r[7] = *B(ARG(0) + 11);
        c->r[5] = c->r[7] != 0 ? 2 : 0xFFFFFFFEu;
        c->r[5] = c->r[6] + c->r[5];
        *H(ARG(0) + 18) = (uint16_t)c->r[5];
    }
    c->r[31] = 0x0892FB54u; f_08861848(c);
    frame_out(c);
}

/* (fighter): +7 one up; when 0x0886AE04 (fighter, 0x1F) says so, +7 = 2 and 0x088616EC (fighter, 6),
 * else 0x088616EC (fighter, 0x2E) (0x20 frame). */
SFA_FUNC(089329F4, up_ae04_1f_6_or_2e) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *B(c->r[16] + 7) + 1u;
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 0x1F; c->r[31] = 0x08932A18u; f_0886AE04(c);
    int no = c->r[2] == 0;
    ARG(0) = c->r[16];
    if (no) { c->r[5] = 0x2E; c->r[31] = 0x08932A44u; f_088616EC(c); }
    else {
        ARG(0) = 2;
        *B(c->r[16] + 7) = 2;
        ARG(0) = c->r[16]; c->r[5] = 6; c->r[31] = 0x08932A34u; f_088616EC(c);
    }
    frame_s0_out(c);
}

/* (fighter): while the round's +36 and +28 are clear, +7 one up and 0x0886163C (fighter, 0x22 +
 * +692); else 0x08861848 (0x20 frame). */
SFA_FUNC(08932E48, quiet_round_163c_by_692) {
    c->r[29] -= 0x20;
    c->r[5] = 0x092E1228u;
    c->r[6] = (uint32_t)S8(c->r[5] + 36);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[6] == 0) {
        c->r[5] = (uint32_t)S8(c->r[5] + 28);
        if (c->r[5] == 0) {
            c->r[5] = *B(ARG(0) + 7);
            c->r[6] = (uint32_t)S8(ARG(0) + 692);
            c->r[5] += 1;
            *B(ARG(0) + 7) = (uint8_t)c->r[5];
            c->r[5] = (c->r[6] + 0x22) & 0xFFFF;
            c->r[31] = 0x08932E9Cu; f_0886163C(c);
            frame_out(c);
            return;
        }
    }
    c->r[31] = 0x08932E78u; f_08861848(c);
    frame_out(c);
}

void f_089376A8(Cpu *c); void f_08861724(Cpu *c); void f_0886DDCC(Cpu *c); void f_08861EDC(Cpu *c);

/* (fighter): +6 one up, +83 = 120, then 0x0886163C (fighter, 0x28, or 0x29 when the round's +76 is
 * set) (0x20 frame). */
SFA_FUNC(089343C4, up_83_120_163c_by_76) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 6) + 1u;
    c->r[6] = ARG(0) + 0x52;
    *B(ARG(0) + 6) = (uint8_t)c->r[5];
    c->r[5] = 0x78;
    c->r[6] += 1;
    *B(c->r[6]) = 0x78;
    c->r[5] = (uint32_t)S8(0x092E1228u + 76);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] != 0) { c->r[5] = 0x29; c->r[31] = 0x08934418u; }
    else { c->r[5] = 0x28; c->r[31] = 0x08934404u; }
    f_0886163C(c);
    frame_out(c);
}

/* (fighter): 0x089376A8; once y (+22) is above its floor (+132), it lands (+73, +20 cleared, y the
 * floor), +7 one up and 0x08861724 (fighter, 0x16) (0x20 frame). */
SFA_FUNC(089346CC, f76a8_land_1724) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089346E0u; f_089376A8(c);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (int32_t)c->r[5] < (int32_t)ARG(0);
    if (c->r[5] != 0) {
        c->r[5] = *B(c->r[16] + 7);
        *B(c->r[16] + 73) = 0;
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        *H(c->r[16] + 20) = 0;
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        ARG(0) = c->r[16]; c->r[5] = 0x16; c->r[31] = 0x08934718u; f_08861724(c);
    }
    frame_s0_out(c);
}

/* (fighter): its count at +0x3BC one down; once it is below zero and +508 is 88 or more, +0x3BE = 1,
 * 2 or 3 by +508 (below 144, below 192, else) and v0 = 1; else v0 = 0. */
SFA_FUNC(08939B0C, count_3bc_band_by_508) {
    c->r[5] = ARG(0) + 0x3A0;
    c->r[6] = (uint32_t)S16(c->r[5] + 28) - 1;
    c->r[7] = c->r[6] << 16;
    *H(c->r[5] + 28) = (uint16_t)c->r[6];
    c->r[6] = (uint32_t)((int32_t)c->r[7] >> 16);
    if ((int32_t)c->r[6] >= 0) { c->r[2] = 0; return; }
    ARG(0) = *H(ARG(0) + 508);
    c->r[6] = (int32_t)ARG(0) < 88;
    c->r[7] = (int32_t)ARG(0) < 144;
    if (c->r[6] != 0) { c->r[2] = 0; return; }
    if (c->r[7] != 0) c->r[6] = 1;
    else {
        ARG(0) = (int32_t)ARG(0) < 192;
        c->r[6] = ARG(0) != 0 ? 2 : 3;
    }
    *B(c->r[5] + 30) = (uint8_t)c->r[6];
    c->r[2] = 1;
}

/* (fighter): v0 = 1 when it stands free: +386 not below zero, steps 1, 1, 1, 1, +73 and +702 clear and
 * +112 not below zero; else v0 = 0. */
SFA_FUNC(0893DD30, stands_free) {
    c->r[5] = (uint32_t)S8(ARG(0) + 386);
    if ((int32_t)c->r[5] < 0) { c->r[2] = 0; return; }
    c->r[2] = 1;
    static const uint8_t steps[4] = { 4, 5, 6, 7 };
    for (int i = 0; i < 4; i++) {
        c->r[5] = *B(ARG(0) + steps[i]);
        if (c->r[5] != 1) { c->r[2] = 0; return; }
    }
    c->r[5] = (uint32_t)S8(ARG(0) + 73);
    if (c->r[5] != 0) { c->r[2] = 0; return; }
    c->r[5] = (uint32_t)S8(ARG(0) + 702);
    if (c->r[5] != 0) { c->r[2] = 0; return; }
    ARG(0) = (uint32_t)S16(ARG(0) + 112);
    if ((int32_t)ARG(0) < 0) c->r[2] = 0;
}

/* (fighter): when bit 7 of its +75 is set, +7 one up and its speeds set (+96 0, +100 -0x10000, +104 0,
 * +108 -0x6000); then 0x08861848 and 0x0886DDCC (0x20 frame). */
SFA_FUNC(0893F2A0, by_75_up_speeds_ddcc) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) {
        ARG(0) = *B(c->r[16] + 7);
        *W(c->r[16] + 96) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *W(c->r[16] + 100) = 0xFFFF0000u;
        ARG(0) = 0xFFFFA000u;
        *W(c->r[16] + 104) = 0;
        *W(c->r[16] + 108) = ARG(0);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0893F2E4u; f_08861848(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0893F2ECu; f_0886DDCC(c);
    frame_s0_out(c);
}

/* (fighter): when its +228 is clear, +7 one up and 0x088616EC (fighter, k), else 0x08861848; then
 * 0x0886E3CC (fighter, 8, 4) (0x20 frame). Two copies. */
static void by_228_up_e3cc_at(Cpu *c, uint32_t k, uint32_t b_up, uint32_t b_else, uint32_t b3) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 228);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = k; c->r[31] = b_up; f_088616EC(c);
    } else {
        ARG(0) = c->r[16]; c->r[31] = b_else; f_08861848(c);
    }
    ARG(0) = c->r[16]; c->r[5] = 8; c->r[6] = 4; c->r[31] = b3; f_0886E3CC(c);
    frame_s0_out(c);
}
SFA_FUNC(0893FB18, by_228_up_24_e3cc) { by_228_up_e3cc_at(c, 0x24, 0x0893FB48u, 0x0893FB58u, 0x0893FB68u); }
SFA_FUNC(0893FD28, by_228_up_26_e3cc) { by_228_up_e3cc_at(c, 0x26, 0x0893FD58u, 0x0893FD68u, 0x0893FD78u); }

/* (fighter): 0x08861848; when its +77 is set, +7 one up, and 0x08861EDC when its owner's (+92) +112 is
 * below zero and bit 3 of +752 is set (0x20 frame). */
SFA_FUNC(08940158, f61848_if_77_up_1edc) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0894016Cu; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = *W(c->r[16] + 92);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = (uint32_t)S16(c->r[5] + 112);
        if ((int32_t)ARG(0) < 0) {
            ARG(0) = *H(c->r[16] + 752) & 8;
            if (ARG(0) != 0) { ARG(0) = c->r[16]; c->r[31] = 0x089401ACu; f_08861EDC(c); }
        }
    }
    frame_s0_out(c);
}

/* (fighter, buttons, pick): v0 = 1 when bit 0 of its +752 is set and the button the pick names is held
 * in the half-word at buttons: bit (pick's low byte + 6 when bit 2 of +752 is set + 3 when pick's
 * second byte is set). The pick is kept at the caller's 0(sp). */
SFA_FUNC(08940910, button_by_pick_752) {
    *W(c->r[29]) = c->r[6];
    ARG(0) = *H(ARG(0) + 752);
    c->r[7] = ARG(0) & 1;
    c->r[6] = 0;
    if (c->r[7] == 0) { c->r[2] = 0; return; }
    ARG(0) &= 4;
    c->r[2] = 1;
    if (ARG(0) != 0) c->r[6] = 6;
    ARG(0) = *B(c->r[29] + 1);
    if (ARG(0) != 0) c->r[6] += 3;
    ARG(0) = *B(c->r[29]);
    c->r[5] = *H(c->r[5]);
    ARG(0) += c->r[6];
    ARG(0) = c->r[2] << (ARG(0) & 31);
    ARG(0) = c->r[5] & ARG(0);
    if (ARG(0) == 0) c->r[2] = 0;
}

/* (obj): its count at +82 one down; once it is below zero, +11 cleared, +6 one up and 0x0882196C (obj,
 * the word at 0x08A739BC + o); else 0x088219B0 (0x20 frame). Two copies. */
static void count_82_picture_at(Cpu *c, int o, uint32_t b_pic, uint32_t b_else) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S16(ARG(0) + 82) - 1;
    c->r[7] = c->r[6] << 16;
    c->r[5] = (uint32_t)((int32_t)c->r[7] >> 16);
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = (uint16_t)c->r[6];
    if ((int32_t)c->r[5] >= 0) { c->r[31] = b_else; f_088219B0(c); frame_out(c); return; }
    c->r[5] = *B(ARG(0) + 6);
    *B(ARG(0) + 11) = 0;
    c->r[5] += 1;
    *B(ARG(0) + 6) = (uint8_t)c->r[5];
    c->r[5] = *W(0x08A739BCu + o);
    c->r[31] = b_pic; f_0882196C(c);
    frame_out(c);
}
SFA_FUNC(089421C4, count_82_picture_39c4) { count_82_picture_at(c, 8, 0x08942204u, 0x08942218u); }
SFA_FUNC(08942340, count_82_picture_39c8) { count_82_picture_at(c, 12, 0x08942380u, 0x08942394u); }

/* (fighter): 0x08862004; when it says so, step s, it lands (y +20 its floor +132, +73 cleared),
 * 0x0887C614 and 0x088616EC (fighter, k); else 0x08861848 (0x20 frame). Four copies. */
static void land_step_16ec_at(Cpu *c, uint32_t s, uint32_t k, uint32_t b1, uint32_t b_else, uint32_t b2, uint32_t b3) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = b1; f_08862004(c);
    if (c->r[2] == 0) {
        ARG(0) = c->r[16]; c->r[31] = b_else; f_08861848(c);
    } else {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = s;
        *B(c->r[16] + 7) = (uint8_t)s;
        ARG(0) <<= 16;
        *W(c->r[16] + 20) = ARG(0);
        *B(c->r[16] + 73) = 0;
        ARG(0) = c->r[16]; c->r[31] = b2; f_0887C614(c);
        ARG(0) = c->r[16]; c->r[5] = k; c->r[31] = b3; f_088616EC(c);
    }
    frame_s0_out(c);
}
SFA_FUNC(0894480C, land_step_7_16ec_7) { land_step_16ec_at(c, 7, 7, 0x08944820u, 0x08944830u, 0x08944854u, 0x08944860u); }
SFA_FUNC(08944D30, land_step_8_16ec_d) { land_step_16ec_at(c, 8, 0xD, 0x08944D44u, 0x08944D54u, 0x08944D78u, 0x08944D84u); }
SFA_FUNC(08945200, land_step_8_16ec_10) { land_step_16ec_at(c, 8, 0x10, 0x08945214u, 0x08945224u, 0x08945248u, 0x08945254u); }
SFA_FUNC(08945868, land_step_b_16ec_1d) { land_step_16ec_at(c, 0xB, 0x1D, 0x0894587Cu, 0x0894588Cu, 0x089458B0u, 0x089458BCu); }

/* (fighter): 0x08862004; once +100 is below zero, step 5 and +108 = -0x18000 (-0x12000 when +194 is
 * clear); then 0x08861848 and 0x0886DDCC (0x20 frame). */
SFA_FUNC(08945024, f2004_falling_step_5) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08945038u; f_08862004(c);
    ARG(0) = *W(c->r[16] + 100);
    int up = (int32_t)ARG(0) >= 0;
    ARG(0) = 5;
    if (!up) {
        *B(c->r[16] + 7) = 5;
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        ARG(0) = c->r[5] != 0 ? 0xFFFE8000u : 0xFFFEE000u;
        *W(c->r[16] + 108) = ARG(0);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0894506Cu; f_08861848(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08945074u; f_0886DDCC(c);
    frame_s0_out(c);
}

void f_08961428(Cpu *c);

SFA_FUNC(089459B8, land_step_d_16ec_1e) { land_step_16ec_at(c, 0xD, 0x1E, 0x089459CCu, 0x089459DCu, 0x08945A00u, 0x08945A0Cu); }

/* (fighter): when its +77 is set, +77 and +73 cleared and 0x0887C614; then 0x0886A530 and 0x0886469C
 * when bit 7 of its +75 is set, else 0x08861848 (0x20 frame). Two copies. */
static void if_77_c614_by_75_a530_at(Cpu *c, uint32_t b1, uint32_t b2, uint32_t b3, uint32_t b_else) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        *B(c->r[16] + 77) = 0;
        *B(c->r[16] + 73) = 0;
        ARG(0) = c->r[16]; c->r[31] = b1; f_0887C614(c);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = c->r[16]; c->r[31] = b2; f_0886A530(c);
        ARG(0) = c->r[16]; c->r[31] = b3; f_0886469C(c);
    } else {
        ARG(0) = c->r[16]; c->r[31] = b_else; f_08861848(c);
    }
    frame_s0_out(c);
}
SFA_FUNC(0890304C, if_77_c614_by_75_a530) { if_77_c614_by_75_a530_at(c, 0x08903074u, 0x08903088u, 0x08903090u, 0x089030A0u); }
SFA_FUNC(08950B14, if_77_c614_by_75_a530_b) { if_77_c614_by_75_a530_at(c, 0x08950B3Cu, 0x08950B50u, 0x08950B58u, 0x08950B68u); }

/* (fighter): 0x08862004; when it says so, step 6, it lands (y +20 its floor +132, +235 and +73
 * cleared) and 0x088616EC (fighter, 6); else 0x08861848 (0x20 frame). */
SFA_FUNC(08946DB8, f2004_land_step_6) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08946DCCu; f_08862004(c);
    if (c->r[2] == 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x08946DDCu; f_08861848(c);
    } else {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = 6;
        *B(c->r[16] + 7) = 6;
        ARG(0) <<= 16;
        *W(c->r[16] + 20) = ARG(0);
        *B(c->r[16] + 235) = 0;
        *B(c->r[16] + 73) = 0;
        ARG(0) = c->r[16]; c->r[5] = 6; c->r[31] = 0x08946E08u; f_088616EC(c);
    }
    frame_s0_out(c);
}

/* (fighter): its count at +82 one down; once it is below zero, +7 one up, +82 = 0x80 and its place
 * (+18, +22) kept at +104, +108; then 0x08861848 (0x20 frame). */
SFA_FUNC(0894894C, count_82_keep_place) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S16(ARG(0) + 82) - 1;
    c->r[7] = c->r[6] << 16;
    c->r[5] = (uint32_t)((int32_t)c->r[7] >> 16);
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = (uint16_t)c->r[6];
    if ((int32_t)c->r[5] < 0) {
        c->r[5] = *B(ARG(0) + 7) + 1u;
        c->r[6] = 0x80;
        *B(ARG(0) + 7) = (uint8_t)c->r[5];
        c->r[5] = (uint32_t)S16(ARG(0) + 18);
        *H(ARG(0) + 82) = 0x80;
        c->r[6] = (uint32_t)S16(ARG(0) + 22);
        *W(ARG(0) + 104) = c->r[5];
        *W(ARG(0) + 108) = c->r[6];
    }
    c->r[31] = 0x08948998u; f_08861848(c);
    frame_out(c);
}

/* (fighter): 0x08861848; unless its +77 is set, +7 one up, and its speeds +96 and +104 turned round
 * when it faces left (+11 clear) (0x20 frame). */
SFA_FUNC(0895F10C, f61848_up_turn_speeds) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0895F120u; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = *B(c->r[16] + 11);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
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

/* (fighter): 0x08861848; y (+22) moved by +76 once (+76 cleared); +7 one up when its +77 is set (0x20
 * frame). */
SFA_FUNC(0895F5EC, f61848_y_by_76_up_77) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0895F600u; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 76);
    if (ARG(0) != 0) {
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        *B(c->r[16] + 76) = 0;
        ARG(0) = c->r[5] + ARG(0);
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7) + 1u;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
    }
    frame_s0_out(c);
}

/* (fighter): when its +77 is below zero, +7 one up, 0x08861848, 0x0886DDCC and 0x0886B144 (fighter,
 * 0x55); else 0x08861848 and 0x0886DDCC (0x20 frame). */
SFA_FUNC(08960888, by_77_neg_up_b144_55) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) {
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[31] = 0x089608B4u; f_08861848(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089608BCu; f_0886DDCC(c);
        ARG(0) = c->r[16]; c->r[5] = 0x55; c->r[31] = 0x089608C8u; f_0886B144(c);
    } else {
        ARG(0) = c->r[16]; c->r[31] = 0x089608D8u; f_08861848(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089608E0u; f_0886DDCC(c);
    }
    frame_s0_out(c);
}

/* (fighter): 0x08961428; when it answers below zero and y (+22) is not past its floor (+132), it
 * lands there (+20, +73 cleared) and 0x0886469C; else 0x08861848 (0x20 frame). */
SFA_FUNC(08960E04, f1428_land_469c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08960E18u; f_08961428(c);
    if ((int32_t)c->r[2] < 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
        if (c->r[5] == 0) {
            *H(c->r[16] + 22) = (uint16_t)ARG(0);
            *H(c->r[16] + 20) = 0;
            *B(c->r[16] + 73) = 0;
            ARG(0) = c->r[16]; c->r[31] = 0x08960E48u; f_0886469C(c);
            frame_s0_out(c);
            return;
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08960E58u; f_08861848(c);
    frame_s0_out(c);
}

void f_0886E294(Cpu *c);

/* (fighter): when its +77 is set, +7 one up and 0x0886B144 (fighter, kB when +193 is set, else kA);
 * then 0x08861848 (0x20 frame). Two copies. */
static void if_77_b144_by_193_at(Cpu *c, uint32_t kA, uint32_t kB, uint32_t bA, uint32_t bB, uint32_t b2) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S8(c->r[16] + 193);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        if (c->r[5] != 0) { ARG(0) = c->r[16]; c->r[5] = kB; c->r[31] = bB; }
        else { ARG(0) = c->r[16]; c->r[5] = kA; c->r[31] = bA; }
        f_0886B144(c);
    }
    ARG(0) = c->r[16]; c->r[31] = b2; f_08861848(c);
    frame_s0_out(c);
}
SFA_FUNC(088F1144, if_77_b144_4d_4e_61848) { if_77_b144_by_193_at(c, 0x4D, 0x4E, 0x088F117Cu, 0x088F1190u, 0x088F1198u); }
SFA_FUNC(089659C0, if_77_b144_4d_4e_61848_b) { if_77_b144_by_193_at(c, 0x4D, 0x4E, 0x089659F8u, 0x08965A0Cu, 0x08965A14u); }

SFA_FUNC(08965A6C, ae04_50_step_2_or_up_b) { ae04_step_2_or_up_at(c, 0x50, 0x1A, 0, 0x08965A84u, 0x08965AA4u, 0x08965ABCu); }
SFA_FUNC(0896A224, ae04_60_step_2_or_up) { ae04_step_2_or_up_at(c, 0x60, 6, 0x2C, 0x0896A23Cu, 0x0896A274u, 0x0896A254u); }

/* (fighter): when bit 7 of its +75 is set, its count at +82 one down, and once it is below zero +6 one
 * up and 0x088616EC (fighter, 0x26); otherwise 0x08861848 (0x20 frame). */
SFA_FUNC(089621E4, by_75_count_82_16ec_26) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)c->r[5] < 0) {
        c->r[5] = (uint32_t)S16(ARG(0) + 82) - 1;
        c->r[6] = c->r[5] << 16;
        *H(ARG(0) + 82) = (uint16_t)c->r[5];
        c->r[5] = (uint32_t)((int32_t)c->r[6] >> 16);
        if ((int32_t)c->r[5] < 0) {
            c->r[6] = *B(ARG(0) + 6) + 1u;
            c->r[5] = 0x26;
            *B(ARG(0) + 6) = (uint8_t)c->r[6];
            c->r[31] = 0x08962228u; f_088616EC(c);
            frame_out(c);
            return;
        }
    }
    c->r[31] = 0x0896223Cu; f_08861848(c);
    frame_out(c);
}

/* (fighter): +7 one up, its speeds set (+100 0x40000, +108 -0x6000, +96 0), 0x0886D468, 0x088370D8,
 * 0x0887D144, then 0x088616EC (fighter, 0x1C) (0x20 frame). */
SFA_FUNC(089645D4, up_jump_40000_16ec_1c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7) + 1u;
    c->r[5] = 0x40000;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = 0xFFFFA000u;
    *W(c->r[16] + 100) = 0x40000;
    *W(c->r[16] + 108) = 0xFFFFA000u;
    *W(c->r[16] + 96) = 0;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x0896460Cu; f_0886D468(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08964614u; f_088370D8(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0896461Cu; f_0887D144(c);
    ARG(0) = c->r[16]; c->r[5] = 0x1C; c->r[31] = 0x08964628u; f_088616EC(c);
    frame_s0_out(c);
}


/* (obj): the handler for its +5 from the table at 0x08A8AB04 (0x08A8AB0C when its +3 is set), called
 * (0x20 frame). */
SFA_FUNC(0896644C, step_5_by_3_ab04) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 5);
    c->r[6] = *B(ARG(0) + 3);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] <<= 2;
    if (c->r[6] != 0) { c->r[6] = 0x08A8AB0Cu; c->r[31] = 0x089664A0u; }
    else { c->r[6] = 0x08A8AB04u; c->r[31] = 0x0896647Cu; }
    c->r[5] = *W(c->r[5] + c->r[6]);
    rt_call_indirect(c, c->r[5]);
    frame_out(c);
}

/* (obj): while its owner (+88) is at step +6 = 8, in use (+0 = 1, one more unless the owner's +76 is
 * set) at the owner's place; else +4 one up. */
SFA_FUNC(0896A640, follow_owner_at_8) {
    c->r[5] = *W(ARG(0) + 88);
    c->r[6] = 8;
    c->r[7] = *B(c->r[5] + 6);
    c->r[6] = 1;
    if (c->r[7] != 8) {
        c->r[5] = *B(ARG(0) + 4) + 1u;
        *B(ARG(0) + 4) = (uint8_t)c->r[5];
        return;
    }
    *B(ARG(0)) = 1;
    c->r[6] = (uint32_t)S8(c->r[5] + 76);
    if (c->r[6] == 0) {
        c->r[6] = *B(ARG(0)) + 1u;
        *B(ARG(0)) = (uint8_t)c->r[6];
    }
    c->r[6] = (uint32_t)S16(c->r[5] + 18);
    *H(ARG(0) + 18) = (uint16_t)c->r[6];
    c->r[5] = (uint32_t)S16(c->r[5] + 22);
    *H(ARG(0) + 22) = (uint16_t)c->r[5];
}

void f_0882324C(Cpu *c);

/* (fighter): 0x08861848; unless its +77 is set, +237 cleared, +7 one up and +573 the byte in the table
 * given for what 0x0886E294 answers (signed or not) (0x20 frame). Two copies. */
static void f61848_up_573_at(Cpu *c, uint32_t table, int sign, uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = b1; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 237) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; c->r[31] = b2; f_0886E294(c);
        ARG(0) = table;
        ARG(0) = c->r[2] + ARG(0);
        ARG(0) = sign ? (uint32_t)S8(ARG(0)) : *B(ARG(0));
        *B(c->r[16] + 573) = (uint8_t)ARG(0);
    }
    frame_s0_out(c);
}
SFA_FUNC(089646A8, f61848_up_573_by_e294) { f61848_up_573_at(c, 0x08A8A974u, 1, 0x089646BCu, 0x089646E0u); }
SFA_FUNC(08976DF0, f61848_up_573_by_e294_b) { f61848_up_573_at(c, 0x08A90224u, 0, 0x08976E04u, 0x08976E28u); }

/* (fighter): on its first time (+6 clear) +6 = 0xFF and +692 = 7 when the round's +13 is set; then
 * the handler the table at 0x08A8DC28 holds for its +692, called (0x20 frame). */
SFA_FUNC(0896AA2C, first_692_7_by_round_13) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 6);
    *W(c->r[29] + 16) = c->r[31];
    int again = c->r[5] != 0;
    c->r[5] = 0xFF;
    if (!again) {
        *B(ARG(0) + 6) = 0xFF;
        c->r[5] = (uint32_t)S8(0x092E1228u + 13);
        int set = c->r[5] != 0;
        c->r[5] = 7;
        if (set) *B(ARG(0) + 692) = 7;
    }
    c->r[5] = (uint32_t)S8(ARG(0) + 692);
    c->r[6] = 0x08A8DC28u;
    c->r[5] = *W((c->r[5] << 2) + c->r[6]);
    c->r[31] = 0x0896AA7Cu; rt_call_indirect(c, c->r[5]);
    frame_out(c);
}

/* (obj): at its owner (+88: facing +11, x +18, y +22); step 2 when the owner's +77 is below zero, else
 * 0x088215C4 (0x20 frame). */
SFA_FUNC(0897144C, on_owner_until_77_neg) {
    c->r[29] -= 0x20;
    c->r[5] = ARG(0);
    c->r[6] = *W(c->r[5] + 88);
    ARG(0) = *B(c->r[6] + 11);             *B(c->r[5] + 11) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)S16(c->r[6] + 18); *H(c->r[5] + 18) = (uint16_t)ARG(0);
    c->r[7] = (uint32_t)S16(c->r[6] + 22);
    ARG(0) = c->r[5];
    *H(c->r[5] + 22) = (uint16_t)c->r[7];
    c->r[5] = (uint32_t)S8(c->r[6] + 77);
    *W(c->r[29] + 16) = c->r[31];
    int neg = (int32_t)c->r[5] < 0;
    c->r[5] = 2;
    if (neg) *B(ARG(0) + 4) = 2;
    else { c->r[31] = 0x0897148Cu; f_088215C4(c); }
    frame_out(c);
}

/* (obj): its owner's (+88) +40 (or +44 when its +83 is set) cleared when it is this obj, then
 * 0x0882324C (0x20 frame). */
SFA_FUNC(08971F84, unlink_from_owner_324c) {
    c->r[29] -= 0x20;
    c->r[5] = ARG(0) + 0x52;
    c->r[7] = *B(c->r[5] + 1);
    c->r[6] = (uint32_t)((int32_t)(c->r[7] << 24) >> 24);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = *W(ARG(0) + 88);
    int o = c->r[6] != 0 ? 44 : 40;
    c->r[6] = *W(c->r[5] + o);
    if (ARG(0) == c->r[6]) *W(c->r[5] + o) = 0;
    c->r[31] = o == 44 ? 0x08971FD8u : 0x08971FB8u; f_0882324C(c);
    frame_out(c);
}

/* (fighter): 0x08862004; when it says so, +7 one up, it lands (y +22 its floor +132, +20 and +73
 * cleared) and 0x088616EC (fighter, k); else 0x08861848 (0x20 frame). Two copies. */
static void f2004_up_land_16ec_at(Cpu *c, uint32_t k, uint32_t b1, uint32_t b_else, uint32_t b2) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = b1; f_08862004(c);
    if (c->r[2] == 0) {
        ARG(0) = c->r[16]; c->r[31] = b_else; f_08861848(c);
    } else {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S16(c->r[16] + 132);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *H(c->r[16] + 22) = (uint16_t)c->r[5];
        *H(c->r[16] + 20) = 0;
        *B(c->r[16] + 73) = 0;
        ARG(0) = c->r[16]; c->r[5] = k; c->r[31] = b2; f_088616EC(c);
    }
    frame_s0_out(c);
}
SFA_FUNC(089756E4, f2004_up_land_16ec_8) { f2004_up_land_16ec_at(c, 8, 0x089756F8u, 0x08975708u, 0x08975734u); }
SFA_FUNC(089769F0, f2004_up_land_16ec_37) { f2004_up_land_16ec_at(c, 0x37, 0x08976A04u, 0x08976A14u, 0x08976A40u); }

/* (fighter): when its +76 is set, +7 one up and its speeds set (+100 -0x10000, +108 -0x8000, +104 and
 * +96 0); then 0x08861848 and 0x0886DDCC (0x20 frame). */
SFA_FUNC(08975F2C, if_76_up_speeds_ddcc) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 76);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 0xFFFF0000u;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = 0xFFFF8000u;
        *W(c->r[16] + 100) = 0xFFFF0000u;
        *W(c->r[16] + 108) = 0xFFFF8000u;
        *W(c->r[16] + 104) = 0;
        *W(c->r[16] + 96) = 0;
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08975F70u; f_08861848(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08975F78u; f_0886DDCC(c);
    frame_s0_out(c);
}

/* (fighter): 0x08862004; when it says so, +7 one up, it lands (y +22 its floor +132, +20 and +73
 * cleared) and 0x08861848; then 0x0886DDCC (0x20 frame). */
SFA_FUNC(08975F88, f2004_up_land_ddcc) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08975F9Cu; f_08862004(c);
    if (c->r[2] == 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x08975FACu; f_0886DDCC(c);
    } else {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S16(c->r[16] + 132);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *H(c->r[16] + 22) = (uint16_t)c->r[5];
        *H(c->r[16] + 20) = 0;
        *B(c->r[16] + 73) = 0;
        ARG(0) = c->r[16]; c->r[31] = 0x08975FD4u; f_08861848(c);
        ARG(0) = c->r[16]; c->r[31] = 0x08975FDCu; f_0886DDCC(c);
    }
    frame_s0_out(c);
}

void f_0886CA2C(Cpu *c);

SFA_FUNC(08976FAC, f2004_up_land_16ec_3f) { f2004_up_land_16ec_at(c, 0x3F, 0x08976FC0u, 0x08976FD0u, 0x08976FFCu); }

/* (fighter): 0x08861848; its count at +82 one down, and when it runs out steps 1, 0, 0, 0 and
 * 0x0886163C (fighter, 0) (0x20 frame). */
SFA_FUNC(0897AE94, f61848_count_82_steps_1) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0897AEA8u; f_08861848(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
    c->r[5] = ARG(0) << 16;
    *H(c->r[16] + 82) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
    int left = ARG(0) != 0;
    ARG(0) = 1;
    if (!left) {
        *B(c->r[16] + 4) = 1;
        *B(c->r[16] + 5) = 0;
        *B(c->r[16] + 6) = 0;
        *B(c->r[16] + 7) = 0;
        ARG(0) = c->r[16]; c->r[5] = 0; c->r[31] = 0x0897AEE0u; f_0886163C(c);
    }
    frame_s0_out(c);
}

/* (fighter): +7 one up, +262 = 1, 0x0886CA2C (fighter, 4 + +194), 0x08837098, then 0x088616EC (fighter,
 * 0xE + +194) (0x20 frame). */
SFA_FUNC(0897CD14, up_262_ca2c_7098_16ec_e) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7) + 1u;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    c->r[5] = 1;
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    *B(c->r[16] + 262) = 1;
    c->r[5] = ARG(0) + 4;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x0897CD48u; f_0886CA2C(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0897CD50u; f_08837098(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16];
    c->r[5] = (c->r[5] + 0xE) & 0xFFFF;
    c->r[31] = 0x0897CD64u; f_088616EC(c);
    frame_s0_out(c);
}

/* (fighter): +7 one up, +78 its facing (from +697, or +11), +123 cleared, 0x0887D144, 0x0886D468,
 * 0x088370D8, then 0x088616EC (fighter, k + +194) (0x20 frame). Two copies. */
static void up_78_face_four_calls_at(Cpu *c, int from_697, uint32_t k, uint32_t b1, uint32_t b2, uint32_t b3, uint32_t b4) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = from_697 ? (uint32_t)S8(c->r[16] + 697) : *B(c->r[16] + 11);
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 78) = (uint8_t)c->r[5];
    *B(c->r[16] + 123) = 0;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = b1; f_0887D144(c);
    ARG(0) = c->r[16]; c->r[31] = b2; f_0886D468(c);
    ARG(0) = c->r[16]; c->r[31] = b3; f_088370D8(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16];
    c->r[5] = (c->r[5] + k) & 0xFFFF;
    c->r[31] = b4; f_088616EC(c);
    frame_s0_out(c);
}
SFA_FUNC(0897DA70, up_78_from_697_16ec_1f) { up_78_face_four_calls_at(c, 1, 0x1F, 0x0897DAA0u, 0x0897DAA8u, 0x0897DAB0u, 0x0897DAC4u); }
SFA_FUNC(0897DE1C, up_78_from_11_16ec_28) { up_78_face_four_calls_at(c, 0, 0x28, 0x0897DE4Cu, 0x0897DE54u, 0x0897DE5Cu, 0x0897DE70u); }

/* (fighter): its count at +82 one down, and when it runs out the byte at +0x345 = -1; then the handler
 * the table at 0x08A927C8 holds for its +196, called (0x20 frame). */
SFA_FUNC(0897F9DC, count_82_345_step_by_196) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S16(ARG(0) + 82) - 1;
    c->r[7] = c->r[6] << 16;
    c->r[5] = (uint32_t)((int32_t)c->r[7] >> 16);
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = (uint16_t)c->r[6];
    if (c->r[5] == 0) {
        c->r[5] = 0xFFFFFFFFu;
        c->r[6] = ARG(0) + 0x334;
        *B(c->r[6] + 17) = 0xFF;
    }
    c->r[5] = (uint32_t)S8(ARG(0) + 196);
    c->r[6] = 0x08A927C8u;
    c->r[5] = *W((c->r[5] << 2) + c->r[6]);
    c->r[31] = 0x0897FA28u; rt_call_indirect(c, c->r[5]);
    frame_out(c);
}

/* (obj): step (+4) one up while the round's +42 is set; else the handler the table given holds for its
 * +5, called (0x20 frame). Two copies. */
static void by_round_42_step_5_at(Cpu *c, uint32_t table, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(0x092E1228u + 42);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] != 0) {
        c->r[5] = *B(ARG(0) + 4) + 1u;
        *B(ARG(0) + 4) = (uint8_t)c->r[5];
        frame_out(c);
        return;
    }
    c->r[5] = *B(ARG(0) + 5);
    c->r[6] = table;
    c->r[5] = *W((c->r[5] << 2) + c->r[6]);
    c->r[31] = back; rt_call_indirect(c, c->r[5]);
    frame_out(c);
}
SFA_FUNC(08981EDC, by_round_42_step_5_2934) { by_round_42_step_5_at(c, 0x08A92934u, 0x08981F18u); }
SFA_FUNC(08982214, by_round_42_step_5_2954) { by_round_42_step_5_at(c, 0x08A92954u, 0x08982250u); }

void f_0887C408(Cpu *c); void f_0898C640(Cpu *c);

SFA_FUNC(0898D0E0, if_77_b144_1d_1f_61848) { if_77_b144_by_193_at(c, 0x1D, 0x1F, 0x0898D118u, 0x0898D12Cu, 0x0898D134u); }

/* (fighter): 0x08861848; speeds +96, +100, +104 cleared and +108 = -0x8000; when its +77 is set, +7 one
 * up and y (+22) 0x48 lower (0x20 frame). */
SFA_FUNC(089850B4, f61848_stop_drop_48) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089850C8u; f_08861848(c);
    *W(c->r[16] + 100) = 0;
    *W(c->r[16] + 104) = 0;
    *W(c->r[16] + 96) = 0;
    c->r[5] = (uint32_t)S8(c->r[16] + 77);
    ARG(0) = 0xFFFF8000u;
    *W(c->r[16] + 108) = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[5] + 0x48;
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
    }
    frame_s0_out(c);
}

/* (fighter): facing (+11) from +697, 0x0887C408 (fighter, +337, 0x20A), +236 = 3, step 4, +38 = 0,
 * 0x0886CA2C (fighter, 3) and 0x08837098 (0x20 frame). */
SFA_FUNC(08987004, face_c408_20a_ca2c_3) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 697);
    c->r[5] = (uint32_t)S8(c->r[16] + 337);
    *B(c->r[16] + 11) = (uint8_t)ARG(0);
    ARG(0) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[6] = 0x20A; c->r[31] = 0x0898702Cu; f_0887C408(c);
    ARG(0) = 3;
    c->r[5] = 4;
    *B(c->r[16] + 236) = 3;
    *B(c->r[16] + 7) = 4;
    *H(c->r[16] + 38) = 0;
    ARG(0) = c->r[16]; c->r[5] = 3; c->r[31] = 0x0898704Cu; f_0886CA2C(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08987054u; f_08837098(c);
    frame_s0_out(c);
}

/* (fighter): +836 = 1, 0x0898C640, steps 1, 0, 7, 0, +236 = 3 and +235 = 1 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(0898AF18, c640_steps_1_0_7_0) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    c->r[16] = ARG(0);
    c->r[17] = 1;
    *W(c->r[29] + 24) = c->r[31];
    *W(c->r[16] + 836) = 1;
    c->r[31] = 0x0898AF38u; f_0898C640(c);
    ARG(0) = 1;
    *B(c->r[16] + 4) = 1;
    ARG(0) = 7;
    *B(c->r[16] + 5) = 0;
    *B(c->r[16] + 6) = 7;
    ARG(0) = 3;
    *B(c->r[16] + 7) = 0;
    *B(c->r[16] + 236) = 3;
    *B(c->r[16] + 235) = (uint8_t)c->r[17];
    tail_s0_s1(c);
}

/* (fighter): unless its +77 is set, +237 cleared, +7 one up and +573 the byte at 0x08A95794 for what
 * 0x0886E294 answers; then 0x08861848 (0x20 frame). */
SFA_FUNC(0898BC20, up_573_by_e294_61848) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 237) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; c->r[31] = 0x0898BC50u; f_0886E294(c);
        ARG(0) = 0x08A95794u;
        ARG(0) = *B(c->r[2] + ARG(0));
        *B(c->r[16] + 573) = (uint8_t)ARG(0);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0898BC6Cu; f_08861848(c);
    frame_s0_out(c);
}



/* (fighter): +7 one up, +696 cleared, +543 = 2, 0x0887D144, 0x0886D468, 0x088370D8, then 0x088616EC
 * (fighter, 0x21 + +194) (0x20 frame). */
SFA_FUNC(08995FD0, up_543_2_four_calls_21) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7) + 1u;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    c->r[5] = 2;
    *B(c->r[16] + 696) = 0;
    *B(c->r[16] + 543) = 2;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x08996000u; f_0887D144(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08996008u; f_0886D468(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08996010u; f_088370D8(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16];
    c->r[5] = (c->r[5] + 0x21) & 0xFFFF;
    c->r[31] = 0x08996024u; f_088616EC(c);
    frame_s0_out(c);
}

/* (fighter): +696, +78 and +123 cleared, +7 one up, +543 = 2, 0x0887D144, 0x0886D468, 0x088370D8,
 * then 0x088616EC (fighter, 0x61) (0x20 frame). Two copies. */
static void up_543_2_four_calls_61_at(Cpu *c, uint32_t b1, uint32_t b2, uint32_t b3, uint32_t b4) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    *B(c->r[16] + 696) = 0;
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 78) = 0;
    ARG(0) = 2;
    *B(c->r[16] + 123) = 0;
    *B(c->r[16] + 543) = 2;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = b1; f_0887D144(c);
    ARG(0) = c->r[16]; c->r[31] = b2; f_0886D468(c);
    ARG(0) = c->r[16]; c->r[31] = b3; f_088370D8(c);
    ARG(0) = c->r[16]; c->r[5] = 0x61; c->r[31] = b4; f_088616EC(c);
    frame_s0_out(c);
}
SFA_FUNC(08990AD0, up_543_2_four_calls_61) { up_543_2_four_calls_61_at(c, 0x08990B08u, 0x08990B10u, 0x08990B18u, 0x08990B24u); }
SFA_FUNC(08997028, up_543_2_four_calls_61_b) { up_543_2_four_calls_61_at(c, 0x08997060u, 0x08997068u, 0x08997070u, 0x0899707Cu); }

/* (fighter): 0x08861848; when bit 7 of its +77 is set, +77 cleared, +7 one up and 0x0886B144 (fighter,
 * 0x4D); else 0x0886DDCC (0x20 frame). Two copies. */
static void f61848_by_77_neg_b144_4d_at(Cpu *c, uint32_t b1, uint32_t b2, uint32_t b3) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = b1; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77) & 0x80;
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 77) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; c->r[5] = 0x4D; c->r[31] = b2; f_0886B144(c);
    } else {
        ARG(0) = c->r[16]; c->r[31] = b3; f_0886DDCC(c);
    }
    frame_s0_out(c);
}
SFA_FUNC(0899299C, f61848_by_77_neg_b144_4d) { f61848_by_77_neg_b144_4d_at(c, 0x089929B0u, 0x089929DCu, 0x089929ECu); }
SFA_FUNC(08998CEC, f61848_by_77_neg_b144_4d_b) { f61848_by_77_neg_b144_4d_at(c, 0x08998D00u, 0x08998D2Cu, 0x08998D3Cu); }

SFA_FUNC(089A1CCC, ae04_3_step_2_or_up) { ae04_step_2_or_up_at(c, 3, 0x32, 0x35, 0x089A1CE4u, 0x089A1D1Cu, 0x089A1CFCu); }
SFA_FUNC(089A5204, ae04_28_step_2_or_up) { ae04_step_2_or_up_at(c, 0x28, 2, 5, 0x089A521Cu, 0x089A523Cu, 0x089A5254u); }
SFA_FUNC(089A515C, if_77_b144_26_27_61848) { if_77_b144_by_193_at(c, 0x26, 0x27, 0x089A5194u, 0x089A51A8u, 0x089A51B0u); }

/* (fighter): its count at +96 one down; +6 one up once it is below zero (+196 cleared) or while its
 * partner's (+600) +112 is below zero; then 0x08861848 (0x20 frame). */
SFA_FUNC(08998F40, count_96_or_partner_112) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 600);
    c->r[6] = *W(ARG(0) + 96);
    *W(c->r[29] + 16) = c->r[31];
    c->r[6] -= 1;
    *W(ARG(0) + 96) = c->r[6];
    if ((int32_t)c->r[6] < 0) {
        c->r[5] = *B(ARG(0) + 6);
        *B(ARG(0) + 196) = 0;
        c->r[5] += 1;
        *B(ARG(0) + 6) = (uint8_t)c->r[5];
    } else {
        c->r[5] = (uint32_t)S16(c->r[5] + 112);
        if ((int32_t)c->r[5] < 0) {
            c->r[5] = *B(ARG(0) + 6) + 1u;
            *B(ARG(0) + 6) = (uint8_t)c->r[5];
        }
    }
    c->r[31] = 0x08998F90u; f_08861848(c);
    frame_out(c);
}

/* (fighter): when bit 7 of its +75 is set, +7 one up and 0x088616EC (fighter, 6 when its +236 is 2,
 * else 7); else 0x08861848 (0x20 frame). */
SFA_FUNC(0899BA18, by_75_up_16ec_by_236) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)c->r[5] >= 0) { c->r[31] = 0x0899BA34u; f_08861848(c); frame_out(c); return; }
    c->r[5] = *B(ARG(0) + 7);
    c->r[6] = (uint32_t)S8(ARG(0) + 236);
    c->r[5] += 1;
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    c->r[5] = 2;
    if (c->r[6] == 2) { c->r[5] = 6; c->r[31] = 0x0899BA60u; }
    else { c->r[5] = 7; c->r[31] = 0x0899BA74u; }
    f_088616EC(c);
    frame_out(c);
}

/* (fighter): when its +77 is set, +7 one up, in the air (+73 = 1), +77 cleared and its speeds set (+96
 * and +104 0, +100 0x30000, +108 -0x3800); then 0x08861848 (0x20 frame). */
SFA_FUNC(0899E750, if_77_jump_30000) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] != 0) {
        c->r[5] = *B(ARG(0) + 7) + 1u;
        c->r[6] = 1;
        *B(ARG(0) + 7) = (uint8_t)c->r[5];
        *B(ARG(0) + 73) = 1;
        *B(ARG(0) + 77) = 0;
        *W(ARG(0) + 96) = 0;
        *W(ARG(0) + 104) = 0;
        c->r[5] = 0x30000;
        c->r[6] = 0xFFFFC800u;
        *W(ARG(0) + 100) = 0x30000;
        *W(ARG(0) + 108) = 0xFFFFC800u;
    }
    c->r[31] = 0x0899E79Cu; f_08861848(c);
    frame_out(c);
}

void f_0886A6D4(Cpu *c); void f_0887CD7C(Cpu *c); void f_088D3140(Cpu *c); void f_088D3558(Cpu *c);

/* (fighter): when 0x0886AE04 (fighter, k) says so, +7 one up and 0x088616EC (fighter, kUp); else +7 = 2
 * and 0x088616EC (fighter, k2) (0x20 frame). */
static void ae04_up_or_step_2_at(Cpu *c, uint32_t k, uint32_t kUp, uint32_t k2, uint32_t b1, uint32_t bUp, uint32_t b2) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = k; c->r[31] = b1; f_0886AE04(c);
    int yes = c->r[2] != 0;
    ARG(0) = 2;
    if (yes) {
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = kUp; c->r[31] = bUp; f_088616EC(c);
    } else {
        *B(c->r[16] + 7) = 2;
        ARG(0) = c->r[16]; c->r[5] = k2; c->r[31] = b2; f_088616EC(c);
    }
    frame_s0_out(c);
}
SFA_FUNC(089C3224, ae04_5b_up_or_step_2) { ae04_up_or_step_2_at(c, 0x5B, 0x80, 0x2B, 0x089C323Cu, 0x089C3274u, 0x089C3254u); }
SFA_FUNC(089C9F18, ae04_55_up_or_step_2) { ae04_up_or_step_2_at(c, 0x55, 0x43, 0x3E, 0x089C9F30u, 0x089C9F68u, 0x089C9F48u); }

/* (fighter): when 0x0886A6D4 (fighter, 0x46) says so, step 5, 0x0887CD7C and 0x0886DDCC; else +7 one
 * up and 0x088616EC (fighter, 1) (0x20 frame). */
SFA_FUNC(089A73F0, a6d4_46_step_5_or_up) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 0x46; c->r[31] = 0x089A7408u; f_0886A6D4(c);
    int yes = c->r[2] != 0;
    ARG(0) = 5;
    if (yes) {
        *B(c->r[16] + 7) = 5;
        ARG(0) = c->r[16]; c->r[31] = 0x089A741Cu; f_0887CD7C(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089A7424u; f_0886DDCC(c);
    } else {
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 1; c->r[31] = 0x089A7444u; f_088616EC(c);
    }
    frame_s0_out(c);
}

/* (fighter): 0x088D3EC0; its +82 one down while above zero; at zero, when bit 7 of its +75 is set, +7
 * one up and 0x088616EC (fighter, 0x3A) (0x20 frame). */
SFA_FUNC(089BCAF8, d3ec0_down_82_by_75_3a) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089BCB0Cu; f_088D3EC0(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 82);
    int left = (int32_t)ARG(0) > 0;
    ARG(0) -= 1;
    if (left) *H(c->r[16] + 82) = (uint16_t)ARG(0);
    else {
        ARG(0) = (uint32_t)S8(c->r[16] + 75);
        if ((int32_t)ARG(0) < 0) {
            c->r[5] = *B(c->r[16] + 7);
            ARG(0) = c->r[16];
            c->r[5] += 1;
            *B(c->r[16] + 7) = (uint8_t)c->r[5];
            c->r[5] = 0x3A; c->r[31] = 0x089BCB3Cu; f_088616EC(c);
        }
    }
    frame_s0_out(c);
}

/* The end of a routine with the fighter in s0 (0x20 frame): step 7, +123 cleared, +194 = 2, +235 = a0,
 * facing (+11) from +697, 0x08863114, 0x0886CA2C (fighter, +194), pushed (+96 0x1C0000, +104 0),
 * 0x088D3140, then 0x08861674 (fighter, 0x22). */
SFA_FUNC(089BFD18, tail_step_7_push_1c0000) {
    c->r[5] = 7;
    *B(c->r[16] + 7) = 7;
    *B(c->r[16] + 123) = 0;
    c->r[5] = 2;
    c->r[6] = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 194) = 2;
    *B(c->r[16] + 235) = (uint8_t)ARG(0);
    *B(c->r[16] + 11) = (uint8_t)c->r[6];
    ARG(0) = c->r[16]; c->r[31] = 0x089BFD40u; f_08863114(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; c->r[31] = 0x089BFD4Cu; f_0886CA2C(c);
    ARG(0) = 0x1C0000;
    *W(c->r[16] + 96) = 0x1C0000;
    *W(c->r[16] + 104) = 0;
    ARG(0) = c->r[16]; c->r[31] = 0x089BFD60u; f_088D3140(c);
    ARG(0) = c->r[16]; c->r[5] = 0x22; c->r[31] = 0x089BFD6Cu; f_08861674(c);
    frame_s0_out(c);
}

/* (fighter): when its +77 is set, +7 one up, +237 = -1, 0x088D3558 (fighter, 0x20, 0x60) and 0x088D2E04
 * (fighter, 0x10); then 0x088D3EC0 (0x20 frame). */
SFA_FUNC(089C2430, if_77_3558_2e04_d3ec0) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 0xFFFFFFFFu;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 237) = 0xFF;
        ARG(0) = c->r[16]; c->r[5] = 0x20; c->r[6] = 0x60; c->r[31] = 0x089C246Cu; f_088D3558(c);
        ARG(0) = c->r[16]; c->r[5] = 0x10; c->r[31] = 0x089C2478u; f_088D2E04(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089C2480u; f_088D3EC0(c);
    frame_s0_out(c);
}

/* (obj, rec): when the rec's +2 has reached the obj's +80, +5 one up, +112 from +114, +78 = 1 and
 * 0x089D8C40 (obj, 0x1B); else 0x08821AA8 (0x20 frame). */
SFA_FUNC(089CFBE8, reached_80_8c40_1b) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S16(ARG(1) + 2);
    c->r[6] = (uint32_t)S8(ARG(0) + 80);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
    if (c->r[5] != 0) { c->r[31] = 0x089CFC3Cu; f_08821AA8(c); frame_out(c); return; }
    c->r[5] = *B(ARG(0) + 5) + 1u;
    c->r[6] = (uint32_t)S16(ARG(0) + 114);
    *B(ARG(0) + 5) = (uint8_t)c->r[5];
    c->r[5] = 1;
    *H(ARG(0) + 112) = (uint16_t)c->r[6];
    *B(ARG(0) + 78) = 1;
    c->r[5] = 0x1B;
    c->r[31] = 0x089CFC28u; f_089D8C40(c);
    frame_out(c);
}

/* (obj, rec): when the rec's +2 has reached the obj's +120, +5 one up, +82 = 0x40 and +13 from +138;
 * then 0x08821AA8 (0x20 frame). */
SFA_FUNC(089D1208, reached_120_82_40) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 120);
    c->r[5] = (uint32_t)S16(ARG(1) + 2);
    c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] == 0) {
        c->r[5] = *B(ARG(0) + 5) + 1u;
        c->r[6] = 0x40;
        *B(ARG(0) + 5) = (uint8_t)c->r[5];
        c->r[5] = (uint32_t)S8(ARG(0) + 138);
        *H(ARG(0) + 82) = 0x40;
        *B(ARG(0) + 13) = (uint8_t)c->r[5];
    }
    c->r[31] = 0x089D1254u; f_08821AA8(c);
    frame_out(c);
}

/* (obj, rec): when the rec's +2 has reached the obj's +120, +123 cleared, +5 one up and 0x089D8C40
 * (obj, k); else 0x08821AA8 (0x20 frame). Two copies. */
static void reached_120_clear_123_at(Cpu *c, uint32_t k, uint32_t b_call, uint32_t b_else) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 120);
    c->r[5] = (uint32_t)S16(ARG(1) + 2);
    c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] != 0) { c->r[31] = b_else; f_08821AA8(c); frame_out(c); return; }
    c->r[5] = *B(ARG(0) + 5);
    *B(ARG(0) + 123) = 0;
    c->r[5] += 1;
    *B(ARG(0) + 5) = (uint8_t)c->r[5];
    c->r[5] = k;
    c->r[31] = b_call; f_089D8C40(c);
    frame_out(c);
}
SFA_FUNC(089D21D0, reached_120_clear_123_8c40_0) { reached_120_clear_123_at(c, 0, 0x089D2210u, 0x089D2224u); }
SFA_FUNC(089D672C, reached_120_clear_123_8c40_1b) { reached_120_clear_123_at(c, 0x1B, 0x089D676Cu, 0x089D6780u); }

/* (obj): x (+16) by +96 its way (+11), +96 slowed by +104 and both cleared once it is below zero; then
 * 0x08821AA8 (0x20 frame). */
SFA_FUNC(089D2358, slide_slowing_1aa8) {
    c->r[29] -= 0x20;
    c->r[7] = *B(ARG(0) + 11);
    c->r[6] = *W(ARG(0) + 16);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = *W(ARG(0) + 96);
    c->r[6] = c->r[7] != 0 ? c->r[6] + c->r[5] : c->r[6] - c->r[5];
    *W(ARG(0) + 16) = c->r[6];
    c->r[6] = *W(ARG(0) + 104);
    c->r[5] += c->r[6];
    *W(ARG(0) + 96) = c->r[5];
    if ((int32_t)c->r[5] < 0) { *W(ARG(0) + 104) = 0; *W(ARG(0) + 96) = 0; }
    c->r[31] = 0x089D23A4u; f_08821AA8(c);
    frame_out(c);
}

/* (obj): when its +77 is set, +5 one up, +77, +82 and +123 cleared, +96 from +104, +112 from +114 and
 * +78 = 1; then 0x08821AA8 (0x20 frame). */
SFA_FUNC(089D3F24, if_77_next_96_from_104) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] != 0) {
        c->r[5] = *B(ARG(0) + 5) + 1u;
        c->r[6] = *W(ARG(0) + 104);
        *B(ARG(0) + 5) = (uint8_t)c->r[5];
        *B(ARG(0) + 77) = 0;
        *W(ARG(0) + 96) = c->r[6];
        c->r[5] = (uint32_t)S16(ARG(0) + 114);
        *H(ARG(0) + 82) = 0;
        *B(ARG(0) + 123) = 0;
        c->r[6] = 1;
        *H(ARG(0) + 112) = (uint16_t)c->r[5];
        *B(ARG(0) + 78) = 1;
    }
    c->r[31] = 0x089D3F70u; f_08821AA8(c);
    frame_out(c);
}

/* (obj, rec): x (+16) by +96; when the rec's +2 has reached the obj's +80, +5 one up and 0x089D8C40
 * (obj, 0); else 0x08821AA8 (0x20 frame). */
SFA_FUNC(089D4104, slide_reached_80_8c40_0) {
    c->r[29] -= 0x20;
    c->r[6] = *W(ARG(0) + 16);
    c->r[7] = *W(ARG(0) + 96);
    c->r[8] = (uint32_t)S8(ARG(0) + 80);
    c->r[6] += c->r[7];
    *W(ARG(0) + 16) = c->r[6];
    c->r[5] = (uint32_t)S16(ARG(1) + 2);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[8];
    if (c->r[5] != 0) { c->r[31] = 0x089D4158u; f_08821AA8(c); frame_out(c); return; }
    c->r[6] = *B(ARG(0) + 5) + 1u;
    c->r[5] = 0;
    *B(ARG(0) + 5) = (uint8_t)c->r[6];
    c->r[31] = 0x089D4144u; f_089D8C40(c);
    frame_out(c);
}

/* (obj, rec): when the rec's +2 has reached the obj's +120, +5 one up and +82 = 0x60; else 0x08821AA8
 * (0x20 frame). */
SFA_FUNC(089D4348, reached_120_82_60) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 120);
    c->r[5] = (uint32_t)S16(ARG(1) + 2);
    c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] != 0) { c->r[31] = 0x089D4398u; f_08821AA8(c); frame_out(c); return; }
    c->r[5] = *B(ARG(0) + 5) + 1u;
    c->r[6] = 0x60;
    *B(ARG(0) + 5) = (uint8_t)c->r[5];
    *H(ARG(0) + 82) = 0x60;
    frame_out(c);
}

/* (obj): y (+20) by +100; once y (+22) is 256 or more, +5 one up and +82 = 0x08821368's answer & 0x1F
 * (s0 kept at 0, 0x10 frame; the new +5 is left in a0). */
SFA_FUNC(089D4980, fall_to_256_random_82) {
    c->r[29] -= 0x10;
    c->r[5] = *W(ARG(0) + 20);
    c->r[6] = *W(ARG(0) + 100);
    c->r[5] += c->r[6];
    *W(ARG(0) + 20) = c->r[5];
    c->r[5] = (uint32_t)S16(ARG(0) + 22);
    *W(c->r[29]) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (int32_t)c->r[5] < 256;
    *W(c->r[29] + 4) = c->r[31];
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 5) + 1u;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
        c->r[31] = 0x089D49C0u; f_08821368(c);
        ARG(0) = c->r[2] & 0x1F;
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
    }
    c->r[16] = *W(c->r[29]);
    c->r[31] = *W(c->r[29] + 4);
    c->r[29] += 0x10;
}

/* (obj): once y (+22) is above +34, +5 one up, y set to +34, +100 = +32 << 7 and 0x089D8C40 (obj,
 * +138) (0x20 frame). */
SFA_FUNC(089D7698, up_to_34_8c40_by_138) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S16(ARG(0) + 22);
    c->r[5] = (uint32_t)S16(ARG(0) + 34);
    *W(c->r[29] + 16) = c->r[31];
    c->r[6] = (int32_t)c->r[6] < (int32_t)c->r[5];
    if (c->r[6] != 0) {
        c->r[6] = *B(ARG(0) + 5);
        c->r[7] = (uint32_t)S16(ARG(0) + 32);
        c->r[6] += 1;
        c->r[8] = (uint32_t)S8(ARG(0) + 138);
        *B(ARG(0) + 5) = (uint8_t)c->r[6];
        *H(ARG(0) + 22) = (uint16_t)c->r[5];
        c->r[5] = c->r[7] << 7;
        c->r[6] = c->r[8] << 24;
        *W(ARG(0) + 100) = c->r[5];
        c->r[5] = (uint32_t)((int32_t)c->r[6] >> 24) & 0xFFFF;
        c->r[31] = 0x089D76E4u; f_089D8C40(c);
    }
    frame_out(c);
}

void f_08816FBC(Cpu *c); void f_08821A64(Cpu *c); void f_089DC074(Cpu *c); void f_089DA5DC(Cpu *c);

/* (rec): for its entries 6 and 7 (the pointers at +0x78 + 4 i), a live one's (word +0 set) float at +72
 * loses 0.1, and the entry is ended (+0 cleared) once that is 0 or below. */
SFA_FUNC(08805E70, fade_entries_6_7) {
    c->f[12] = 0;
    c->r[6] = 0x3DCCCCCDu;
    c->r[5] = 6;
    c->f[13] = c->r[6];
    ARG(0) += 0x18;
    do {
        c->r[6] = *W(ARG(0) + 96);
        c->r[7] = *W(c->r[6]);
        if (c->r[7] != 0) {
            c->f[14] = *W(c->r[6] + 72);
            FSET(c, 14, FS(c, 14) - FS(c, 13));
            c->fcc = FCMP(FS(c, 14), FS(c, 12), 14);
            *W(c->r[6] + 72) = c->f[14];
            if (c->fcc) *W(c->r[6]) = 0;
        }
        c->r[5] += 1;
        c->r[6] = (int32_t)c->r[5] < 8;
        ARG(0) += 4;
    } while (c->r[6] != 0);
}

/* (a, b, c): kept at 0x09523C78..0x09523C80; 0x08816FBC (0, a) when b is 1; the byte at 0x0951F94B
 * cleared when b is 0xC; v0 = 0 (0x20 frame). */
SFA_FUNC(0881686C, keep_args_3c60) {
    c->r[29] -= 0x20;
    c->r[7] = 0x09523C60u;
    *W(c->r[7] + 24) = ARG(0);
    *W(c->r[7] + 28) = c->r[5];
    *W(c->r[7] + 32) = c->r[6];
    c->r[6] = 1;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = c->r[5];
    if (c->r[5] == 1) { c->r[5] = ARG(0); ARG(0) = 0; c->r[31] = 0x088168A4u; f_08816FBC(c); }
    ARG(0) = 0xC;
    int twelve = c->r[16] == 0xC;
    ARG(0) = 0x09520000u;
    if (twelve) *B(0x0951F94Bu) = 0;
    c->r[2] = 0;
    frame_s0_out(c);
}

/* (obj): +2 = 1 while its +7 is set; else, when any of the buttons 0x8180 in the word at 0x08B014D8 is
 * held, +2 = 5, +9 = -1 and step 0x49 (0x4A when its +8 is clear). */
SFA_FUNC(08818368, by_7_or_buttons_8180) {
    c->r[5] = (uint32_t)S8(ARG(0) + 7);
    int set = c->r[5] != 0;
    c->r[5] = 1;
    if (set) { *B(ARG(0) + 2) = 1; return; }
    c->r[5] = *W(0x08B014D8u) & 0x8180;
    int held = c->r[5] != 0;
    c->r[5] = 5;
    if (!held) return;
    *B(ARG(0) + 2) = 5;
    c->r[6] = 0xFFFFFFFFu;
    c->r[5] = (uint32_t)S8(ARG(0) + 8);
    *B(ARG(0) + 9) = 0xFF;
    c->r[5] = c->r[5] == 0 ? 0x4A : 0x49;
    *B(ARG(0) + 4) = (uint8_t)c->r[5];
}

/* (obj): its step (+8, a half-word) one up once the +372 of all four records at 0x092E3EA0, 0x092E4338,
 * 0x092E47D0 and 0x092E4C68 are clear. */
SFA_FUNC(08824E74, next_when_four_372_clear) {
    c->r[5] = *B(0x092E3EA0u + 372);
    c->r[7] = *B(0x092E47D0u + 372);
    c->r[8] = *B(0x092E4C68u + 372);
    c->r[6] = *B(0x092E4338u + 372);
    c->r[7] |= c->r[8];
    c->r[5] |= c->r[6];
    c->r[5] = c->r[7] | c->r[5];
    if (c->r[5] != 0) return;
    c->r[5] = *H(ARG(0) + 8) + 1u;
    *H(ARG(0) + 8) = (uint16_t)c->r[5];
}

/* (rec): v0 = -1 unless the byte at 0x09517DFC is set and the current entry (the word at 0x09517DD4)
 * has a kind (+6) other than 0x80 whose bit is not yet in the rec's (+784) mask at +24; then that bit
 * goes into its +24 and +28 and v0 = the kind. */
SFA_FUNC(088397B0, mark_entry_kind) {
    c->r[5] = 0x09510000u;
    c->r[6] = 0x09517A78u;
    c->r[5] = *W(c->r[6] + 860);
    ARG(0) = *W(ARG(0) + 784);
    c->r[6] = (uint32_t)S8(c->r[6] + 900);
    c->r[2] = 0xFFFFFFFFu;
    if (c->r[6] == 0) return;
    c->r[6] = (uint32_t)S8(c->r[5] + 6);
    c->r[7] = 0x80;
    c->r[8] = c->r[6] & 0xFF;
    int none = c->r[8] == 0x80;
    c->r[7] = 1;
    if (none) return;
    c->r[2] = *W(ARG(0) + 24);
    c->r[6] = c->r[7] << (c->r[6] & 31);
    c->r[7] = c->r[2] & c->r[6];
    c->r[6] = c->r[2] | c->r[6];
    if (c->r[7] != 0) { c->r[2] = 0xFFFFFFFFu; return; }
    *W(ARG(0) + 24) = c->r[6];
    *W(ARG(0) + 28) = c->r[6];
    c->r[2] = (uint32_t)S8(c->r[5] + 6);
}

/* The end of a set-up with the obj in s0 and an index in s1 (s0, s1 kept, 0x20 frame): +86 from a0's
 * +86 when a1 is 0xA, else from a2's; +164 = 1; then 0x08821A64 (obj, entry s1 of the list the word at
 * 0x09358CF0 points to). Two copies. */
static void tail_86_164_1a64_at(Cpu *c, uint32_t back) {
    c->r[7] = 0xA;
    ARG(0) = c->r[5] != 0xA ? *H(c->r[6] + 86) : *H(ARG(0) + 86);
    *H(c->r[16] + 86) = (uint16_t)ARG(0);
    ARG(0) = 1;
    *W(c->r[16] + 164) = 1;
    ARG(0) = 0x09358BE0u;
    c->r[6] = *W(ARG(0) + 272);
    c->r[5] = c->r[17] << 2;
    c->r[5] = c->r[6] + c->r[5];
    ARG(0) = c->r[16];
    c->r[5] = *W(c->r[5]);
    c->r[31] = back; f_08821A64(c);
    tail_s0_s1(c);
}
SFA_FUNC(089D8CE8, tail_86_164_1a64) { tail_86_164_1a64_at(c, 0x089D8D2Cu); }
SFA_FUNC(089DC150, tail_86_164_1a64_b) { tail_86_164_1a64_at(c, 0x089DC194u); }

/* (obj, k): step (+4) one up, +86 = 5, 0x089DC074 (obj, +116), then 0x089DA5DC (obj, k) (s0, s1 kept,
 * 0x20 frame). */
SFA_FUNC(089DA580, up_86_5_c074_a5dc) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 4);
    *W(c->r[29] + 20) = c->r[17];
    ARG(0) += 1;
    c->r[17] = c->r[5];
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    c->r[5] = 5;
    c->r[6] = *B(c->r[16] + 116);
    *H(c->r[16] + 86) = 5;
    ARG(0) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[5] = c->r[6]; c->r[31] = 0x089DA5BCu; f_089DC074(c);
    ARG(0) = c->r[16]; c->r[5] = c->r[17]; c->r[31] = 0x089DA5C8u; f_089DA5DC(c);
    tail_s0_s1(c);
}
