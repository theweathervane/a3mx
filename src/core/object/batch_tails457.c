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


void f_0886C6EC(Cpu *c); void f_0886D3E0(Cpu *c); void f_0886D2EC(Cpu *c); void f_08863A50(Cpu *c);
void f_0886CA2C(Cpu *c); void f_08861674(Cpu *c); void f_08822EAC(Cpu *c); void f_0886BF84(Cpu *c);
void f_0886DB94(Cpu *c);

/* (fighter): v0 = 1 when its +386 is not above zero and 0x0886C6EC says so; then steps 1, 0, 8, 0,
 * +236 = 6, +235 = 1, facing (+11) from +697 and 0x0886D3E0 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(0894F978, unless_386_pos_if_c6ec_steps_d3e0) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 386);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 0;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] <= 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x0894F9A0u; f_0886C6EC(c);
        int yes = c->r[2] != 0;
        ARG(0) = 1;
        if (yes) {
            *B(c->r[16] + 4) = 1;
            ARG(0) = 8;
            *B(c->r[16] + 5) = 0;
            *B(c->r[16] + 6) = 8;
            ARG(0) = 6;
            *B(c->r[16] + 7) = 0;
            *B(c->r[16] + 236) = 6;
            c->r[5] = 1;
            ARG(0) = (uint32_t)S8(c->r[16] + 697);
            *B(c->r[16] + 235) = 1;
            *B(c->r[16] + 11) = (uint8_t)ARG(0);
            c->r[17] = 1;
            ARG(0) = c->r[16]; c->r[31] = 0x0894F9E0u; f_0886D3E0(c);
        }
    }
    c->r[2] = c->r[17];
    tail_s0_s1(c);
}

/* (fighter): v0 = 1 when its +386 is clear and 0x0886C6EC says so; then steps 1, 0, 8, 0, +236 = 8,
 * +235 = 1, facing (+11) from +697 and 0x0886D2EC (s0, s1 kept, 0x20 frame). */
SFA_FUNC(0894FA84, unless_386_if_c6ec_steps_d2ec) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 386);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 0;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x0894FAACu; f_0886C6EC(c);
        int yes = c->r[2] != 0;
        ARG(0) = 1;
        if (yes) {
            *B(c->r[16] + 4) = 1;
            ARG(0) = 8;
            *B(c->r[16] + 5) = 0;
            *B(c->r[16] + 6) = 8;
            ARG(0) = 8;
            *B(c->r[16] + 7) = 0;
            *B(c->r[16] + 236) = 8;
            c->r[5] = 1;
            ARG(0) = (uint32_t)S8(c->r[16] + 697);
            *B(c->r[16] + 235) = 1;
            *B(c->r[16] + 11) = (uint8_t)ARG(0);
            c->r[17] = 1;
            ARG(0) = c->r[16]; c->r[31] = 0x0894FAECu; f_0886D2EC(c);
        }
    }
    c->r[2] = c->r[17];
    tail_s0_s1(c);
}

/* (fighter): step 3, +192 = 2, +235 = 1, 0x08863A50, 0x0886CA2C (fighter, +194) and 0x08861674
 * (fighter, +194 + 0x18 when its +78 is set or 0x12, 3 more when its +193 is set) (0x20 frame). */
SFA_FUNC(08953204, step_3_192_3a50_ca2c_1674) {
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
    ARG(0) = c->r[16]; c->r[31] = 0x08953234u; f_08863A50(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; c->r[31] = 0x08953240u; f_0886CA2C(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 78);
    ARG(0) = 0x12;
    if (c->r[5] != 0) ARG(0) = 0x18;
    c->r[6] = (uint32_t)S8(c->r[16] + 193);
    c->r[5] = ARG(0);
    if (c->r[6] != 0) c->r[5] = ARG(0) + 3;
    c->r[6] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16];
    c->r[5] = (c->r[5] + c->r[6]) & 0xFFFF; c->r[31] = 0x08953274u; f_08861674(c);
    frame_s0_out(c);
}

/* (fighter): its side's bit (1 << +337) set in the byte at 0x092E1233 when bit 7 of its +75 is set;
 * when its +77 is set, +77 cleared and a new hidden object 0x08822EAC (0x73, k) it owns; then
 * 0x08861848 (0x20 frame). Two copies. */
static void mark_side_spawn_73_at(Cpu *c, uint32_t k, const uint32_t *b) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 337);
        c->r[5] = 1;
        ARG(0) = c->r[5] << (ARG(0) & 31);
        c->r[5] = 0x092E1228u;
        c->r[6] = (uint32_t)S8(c->r[5] + 11);
        ARG(0) = c->r[6] | ARG(0);
        *B(c->r[5] + 11) = (uint8_t)ARG(0);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        *B(c->r[16] + 77) = 0;
        ARG(0) = 0x73;
        c->r[5] = k; c->r[31] = b[0]; f_08822EAC(c);
        ARG(0) = c->r[2];
        if (ARG(0) != 0) {
            *B(ARG(0) + 1) = 0;
            *W(ARG(0) + 88) = c->r[16];
        }
    }
    ARG(0) = c->r[16]; c->r[31] = b[1]; f_08861848(c);
    frame_s0_out(c);
}
SFA_FUNC(08956A60, mark_side_spawn_73_6) {
    static const uint32_t b[2] = { 0x08956AB4u, 0x08956AD0u };
    mark_side_spawn_73_at(c, 6, b);
}
SFA_FUNC(08956CA8, mark_side_spawn_73_8) {
    static const uint32_t b[2] = { 0x08956CFCu, 0x08956D18u };
    mark_side_spawn_73_at(c, 8, b);
}

/* (fighter): v0 = whether 0x0886BF84 says so; when it does, steps 1, 0, 7, 0, +236 = n, +235 = 1,
 * facing (+11) from +697 and fn (s0, s1 kept, 0x20 frame). Two copies. */
static void if_bf84_steps_v0_at(Cpu *c, uint32_t n, void (*fn)(Cpu *), uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = b1; f_0886BF84(c);
    int yes = c->r[2] != 0;
    ARG(0) = 1;
    if (!yes) { c->r[2] = 0; tail_s0_s1(c); return; }
    *B(c->r[16] + 4) = 1;
    ARG(0) = 7;
    *B(c->r[16] + 5) = 0;
    *B(c->r[16] + 6) = 7;
    *B(c->r[16] + 7) = 0;
    *B(c->r[16] + 236) = (uint8_t)n;
    c->r[17] = 1;
    ARG(0) = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 235) = 1;
    *B(c->r[16] + 11) = (uint8_t)ARG(0);
    ARG(0) = c->r[16]; c->r[31] = b2; fn(c);
    c->r[2] = c->r[17];
    tail_s0_s1(c);
}

void f_0886DBE8(Cpu *c); void f_0882196C(Cpu *c); void f_0887FD2C(Cpu *c); void f_08961448(Cpu *c);
void f_08821368(Cpu *c);

SFA_FUNC(089588A0, if_bf84_steps_db94_v0) { if_bf84_steps_v0_at(c, 0, f_0886DB94, 0x089588B8u, 0x089588F0u); }
SFA_FUNC(08958920, if_bf84_steps_dbe8_v0) { if_bf84_steps_v0_at(c, 1, f_0886DBE8, 0x08958938u, 0x08958970u); }

/* (obj): step (+4) one up, its picture and place from its owner's (+88) (+14, +24, facing +11, x +18,
 * y +22), +12 cleared, +86 the owner's +337, +164 the owner's, then 0x0882196C (obj, the +16 word of
 * the owner's +988 record) (0x20 frame). */
SFA_FUNC(0895B6C0, copy_owner_picture_196c) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 4);
    c->r[6] = *W(ARG(0) + 88);
    c->r[5] += 1;
    *B(ARG(0) + 4) = (uint8_t)c->r[5];
    c->r[5] = *B(c->r[6] + 14);
    *B(ARG(0) + 14) = (uint8_t)c->r[5];
    c->r[5] = *H(c->r[6] + 24);
    *B(ARG(0) + 12) = 0;
    *H(ARG(0) + 24) = (uint16_t)c->r[5];
    c->r[5] = *B(c->r[6] + 11);
    *B(ARG(0) + 11) = (uint8_t)c->r[5];
    c->r[5] = (uint32_t)S16(c->r[6] + 18);
    *H(ARG(0) + 18) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)S16(c->r[6] + 22);
    *H(ARG(0) + 22) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)S8(c->r[6] + 337);
    *H(ARG(0) + 86) = (uint16_t)c->r[5];
    c->r[5] = *W(c->r[6] + 164);
    c->r[6] += 0x3D8;
    *W(ARG(0) + 164) = c->r[5];
    c->r[5] = *W(c->r[6] + 4);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = *W(c->r[5] + 16); c->r[31] = 0x0895B72Cu; f_0882196C(c);
    frame_out(c);
}

/* (obj): step (+4) one up, +24 from its owner's (+88), +3 the owner's +338, +12 = 1, +13 = 0x15 + its
 * +78, +14 cleared, x (+18) the half-word for the owner's +337 in a table (0x10 more when its +78 is
 * set) and y (+22) 0xD2. Two copies. */
static void picture_by_owner_side_at(Cpu *c, uint32_t table) {
    c->r[5] = *B(ARG(0) + 4);
    c->r[6] = *W(ARG(0) + 88);
    c->r[5] += 1;
    *B(ARG(0) + 4) = (uint8_t)c->r[5];
    c->r[5] = *H(c->r[6] + 24);
    c->r[7] = (uint32_t)S8(ARG(0) + 78);
    *H(ARG(0) + 24) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)S8(c->r[6] + 338);
    c->r[8] = 1;
    *B(ARG(0) + 3) = (uint8_t)c->r[5];
    *B(ARG(0) + 12) = 1;
    c->r[5] = c->r[7] + 0x15;
    *B(ARG(0) + 13) = (uint8_t)c->r[5];
    *B(ARG(0) + 14) = 0;
    c->r[5] = (uint32_t)S8(c->r[6] + 337);
    c->r[6] = table;
    c->r[5] += c->r[5];
    c->r[5] += c->r[6];
    c->r[5] = (uint32_t)S16(c->r[5]);
    if (c->r[7] != 0) c->r[5] += 0x10;
    *H(ARG(0) + 18) = (uint16_t)c->r[5];
    c->r[5] = 0xD2;
    *H(ARG(0) + 22) = 0xD2;
}

/* (fighter): 0x08861848; then when bit 7 of its +77 is set, +7 one up, +237 = 1 when +81 is set (else
 * -1), 0x0887FD2C (fighter, 9, 0x4C), the byte +82 = 0x38 and 0x088616EC (fighter, 0x5B) (0x20
 * frame). */
SFA_FUNC(0895F4F4, f61848_by_77_neg_fd2c_16ec_5b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0895F508u; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S8(c->r[16] + 81);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[5] != 0 ? 1 : 0xFFFFFFFFu;
        *B(c->r[16] + 237) = (uint8_t)ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = 9;
        c->r[6] = 0x4C; c->r[31] = 0x0895F54Cu; f_0887FD2C(c);
        ARG(0) = 0x38;
        c->r[5] = c->r[16] + 0x52;
        *B(c->r[5]) = 0x38;
        ARG(0) = c->r[16]; c->r[5] = 0x5B; c->r[31] = 0x0895F564u; f_088616EC(c);
    }
    frame_s0_out(c);
}

/* (fighter): unless its +77 is set, +74 = 1 and 0x08861848; then 0x08961448, and when that answers
 * below zero and y (+22) is not past its floor (+132), it lands there (+20, +73 cleared), +7 one up,
 * +74 = 1 and 0x08861848 (0x20 frame). */
SFA_FUNC(08960B24, unless_77_74_1448_land) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = 1;
        *B(c->r[16] + 74) = 1;
        ARG(0) = c->r[16]; c->r[31] = 0x08960B4Cu; f_08861848(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08960B54u; f_08961448(c);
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
            ARG(0) = c->r[16]; c->r[31] = 0x08960B98u; f_08861848(c);
        }
    }
    frame_s0_out(c);
}

/* (fighter): +6 one up, +82 = 60; unless its +692 is set, it becomes the byte at 0x08A8A7BC for the low
 * nibble of 0x08821368's answer; then 0x0886163C (fighter, the half-word for +692 at 0x08A8A7CC) (0x20
 * frame). */
SFA_FUNC(08961BF0, pick_692_by_a7bc_163c) {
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
        c->r[31] = 0x08961C24u; f_08821368(c);
        c->r[5] = 0x08A8A7BCu;
        ARG(0) = c->r[2] & 0xF;
        ARG(0) += c->r[5];
        ARG(0) = *B(ARG(0));
        *B(c->r[16] + 692) = (uint8_t)ARG(0);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 692);
    c->r[5] = 0x08A8A7CCu;
    ARG(0) = ARG(0) + ARG(0) + c->r[5];
    c->r[5] = *H(ARG(0));
    ARG(0) = c->r[16]; c->r[31] = 0x08961C5Cu; f_0886163C(c);
    frame_s0_out(c);
}

void f_0887D144(Cpu *c); void f_0886D468(Cpu *c); void f_088370D8(Cpu *c); void f_089687E8(Cpu *c);
void f_0896F62C(Cpu *c); void f_0887DD30(Cpu *c); void f_0886B144(Cpu *c); void f_0886E3CC(Cpu *c);
void f_08971DA8(Cpu *c);

/* (fighter): +7 one up, 0x0887D144, 0x0886D468, 0x088370D8, +20 and +123 cleared, +100, +104, +108
 * cleared, +96 the word for its +194 at 0x08A8B81C, 0x088616EC (fighter, 0x21 + +194) and 0x089687E8
 * (0x20 frame). */
SFA_FUNC(08967BDC, up_three_calls_slide_16ec_21) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] += 1;
    *B(c->r[16] + 7) = (uint8_t)c->r[5]; c->r[31] = 0x08967BFCu; f_0887D144(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08967C04u; f_0886D468(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08967C0Cu; f_088370D8(c);
    *H(c->r[16] + 20) = 0;
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    *B(c->r[16] + 123) = 0;
    *W(c->r[16] + 100) = 0;
    c->r[6] = 0x08A8B81Cu;
    *W(c->r[16] + 104) = 0;
    c->r[5] = ARG(0) << 2;
    *W(c->r[16] + 108) = 0;
    c->r[5] += c->r[6];
    c->r[5] = *W(c->r[5]);
    ARG(0) += 0x21;
    *W(c->r[16] + 96) = c->r[5];
    c->r[5] = ARG(0) & 0xFFFF;
    ARG(0) = c->r[16]; c->r[31] = 0x08967C4Cu; f_088616EC(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08967C54u; f_089687E8(c);
    frame_s0_out(c);
}

/* (fighter): its count at +82 one down while above zero, else 0x08861848; then, when bit 7 of its
 * +28's +1 is set and its +74 is not above zero, +7 one up and 0x0886163C (fighter, 0x50) (0x20
 * frame). */
SFA_FUNC(0896BDA8, count_82_or_1848_then_163c_50) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S16(c->r[16] + 82);
    *W(c->r[29] + 20) = c->r[31];
    int out = (int32_t)ARG(0) <= 0;
    ARG(0) -= 1;
    if (!out) {
        c->r[5] = *W(c->r[16] + 28);
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
        ARG(0) = (uint32_t)S8(c->r[5] + 1) & 0x80;
    } else {
        ARG(0) = c->r[16]; c->r[31] = 0x0896BDE0u; f_08861848(c);
        ARG(0) = *W(c->r[16] + 28);
        ARG(0) = (uint32_t)S8(ARG(0) + 1) & 0x80;
    }
    if (ARG(0) != 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 74);
        if ((int32_t)ARG(0) <= 0) {
            c->r[5] = *B(c->r[16] + 7) + 1u;
            ARG(0) = c->r[16];
            *B(c->r[16] + 7) = (uint8_t)c->r[5];
            c->r[5] = 0x50; c->r[31] = 0x0896BE18u; f_0886163C(c);
        }
    }
    frame_s0_out(c);
}

/* (fighter): 0x08861848 unless its +76 is set; then 0x0896F62C, and once y (+22) is not past its floor
 * (+132) (as half-words), it lands there (+20, +73, +262 cleared), +7 one up, +74 = 1 and 0x08861848
 * (0x20 frame). */
SFA_FUNC(0896CF84, unless_76_f62c_land_74) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 76);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) { ARG(0) = c->r[16]; c->r[31] = 0x0896CFA4u; f_08861848(c); }
    ARG(0) = c->r[16]; c->r[31] = 0x0896CFACu; f_0896F62C(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    c->r[6] = ARG(0) & 0xFFFF;
    c->r[5] &= 0xFFFF;
    c->r[5] = (int32_t)c->r[6] < (int32_t)c->r[5];
    if (c->r[5] == 0) {
        c->r[5] = *B(c->r[16] + 7);
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        ARG(0) = c->r[5] + 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *H(c->r[16] + 20) = 0;
        *B(c->r[16] + 73) = 0;
        ARG(0) = 1;
        *B(c->r[16] + 262) = 0;
        *B(c->r[16] + 74) = 1;
        ARG(0) = c->r[16]; c->r[31] = 0x0896CFF4u; f_08861848(c);
    }
    frame_s0_out(c);
}

/* (fighter): 0x0896F62C; once it is falling (+100 below zero) and y (+22) is not past its floor (+132)
 * (as half-words), it lands there (+20, +73 cleared), +7 one up and 0x088616EC (fighter, 0x30); else
 * 0x08861848 (0x20 frame). */
SFA_FUNC(0896EBD8, f62c_falling_land_16ec_30) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0896EBECu; f_0896F62C(c);
    ARG(0) = *W(c->r[16] + 100);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        c->r[6] = ARG(0) & 0xFFFF;
        c->r[5] &= 0xFFFF;
        c->r[5] = (int32_t)c->r[6] < (int32_t)c->r[5];
        if (c->r[5] == 0) {
            c->r[5] = *B(c->r[16] + 7);
            *H(c->r[16] + 22) = (uint16_t)ARG(0);
            ARG(0) = c->r[5] + 1;
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            *H(c->r[16] + 20) = 0;
            *B(c->r[16] + 73) = 0;
            ARG(0) = c->r[16]; c->r[5] = 0x30; c->r[31] = 0x0896EC38u; f_088616EC(c);
            frame_s0_out(c);
            return;
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0896EC50u; f_08861848(c);
    frame_s0_out(c);
}

/* (fighter): when its +77 is above zero, +7 one up, +96 = -0x20000, +104 = 0, +100 = 0x60000,
 * 0x0887DD30 (fighter, 0x56), 0x0886B144 (fighter, 0x3B), 0x0886E3CC (fighter, 8, 8) and (its owner
 * (+92), 8, 8); then 0x08861848 (0x20 frame). */
SFA_FUNC(0896F338, if_77_pos_hop_dd30_b144_two_e3cc) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] > 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 0xFFFE0000u;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *W(c->r[16] + 96) = 0xFFFE0000u;
        *W(c->r[16] + 104) = 0;
        ARG(0) = 0x60000;
        *W(c->r[16] + 100) = 0x60000;
        ARG(0) = c->r[16]; c->r[5] = 0x56; c->r[31] = 0x0896F37Cu; f_0887DD30(c);
        ARG(0) = c->r[16]; c->r[5] = 0x3B; c->r[31] = 0x0896F388u; f_0886B144(c);
        ARG(0) = c->r[16]; c->r[5] = 8; c->r[6] = 8; c->r[31] = 0x0896F398u; f_0886E3CC(c);
        ARG(0) = *W(c->r[16] + 92); c->r[5] = 8; c->r[6] = 8; c->r[31] = 0x0896F3A8u; f_0886E3CC(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0896F3B0u; f_08861848(c);
    frame_s0_out(c);
}

/* (obj): step (+4) one up, 0x08971DA8, +9 = 3, y (+22) its owner's (+88), +86 its +78, +164 the
 * owner's, then 0x0882196C (obj, the word at 0x08A8C944) (s0, s1 kept, 0x20 frame). */
SFA_FUNC(0897080C, up_1da8_owner_y_196c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 4);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(c->r[16] + 88);
    ARG(0) += 1;
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x08970838u; f_08971DA8(c);
    ARG(0) = 3;
    *B(c->r[16] + 9) = 3;
    ARG(0) = (uint32_t)S8(c->r[16] + 78);
    c->r[5] = (uint32_t)S16(c->r[17] + 22);
    *H(c->r[16] + 22) = (uint16_t)c->r[5];
    *H(c->r[16] + 86) = (uint16_t)ARG(0);
    ARG(0) = *W(c->r[17] + 164);
    c->r[5] = 0x08A90000u;
    *W(c->r[16] + 164) = ARG(0);
    ARG(0) = c->r[5] - 0x36F4;
    c->r[5] = *W(ARG(0) + 56);
    ARG(0) = c->r[16]; c->r[31] = 0x08970874u; f_0882196C(c);
    tail_s0_s1(c);
}

void f_08864740(Cpu *c); void f_08978890(Cpu *c); void f_0886A6D4(Cpu *c);

/* (fighter): 0x08861848 while its +77 is set; else x (+16) by +96 its way (+11) and +96 by +104, and
 * once +96 is below zero +7 one up, else 0x08861848 (0x20 frame). Two copies. */
static void slow_slide_until_back_at(Cpu *c, const uint32_t *b) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] != 0) { c->r[31] = b[0]; f_08861848(c); frame_out(c); return; }
    c->r[7] = *B(ARG(0) + 11);
    c->r[5] = *W(ARG(0) + 16);
    c->r[6] = *W(ARG(0) + 96);
    if (c->r[7] != 0) c->r[5] += c->r[6];
    else { c->r[7] = 0 - c->r[6]; c->r[5] += c->r[7]; }
    c->r[7] = *W(ARG(0) + 104);
    *W(ARG(0) + 16) = c->r[5];
    c->r[5] = c->r[6] + c->r[7];
    *W(ARG(0) + 96) = c->r[5];
    if ((int32_t)c->r[5] >= 0) { c->r[31] = b[1]; f_08861848(c); frame_out(c); return; }
    c->r[5] = *B(ARG(0) + 7) + 1u;
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    frame_out(c);
}
SFA_FUNC(08973178, slow_slide_until_back) {
    static const uint32_t b[2] = { 0x08973194u, 0x089731D8u };
    slow_slide_until_back_at(c, b);
}
SFA_FUNC(08974184, slow_slide_until_back_b) {
    static const uint32_t b[2] = { 0x089741A0u, 0x089741E4u };
    slow_slide_until_back_at(c, b);
}

/* (fighter): at step 0, +7 and +262 = 1, +254 one down unless its +80 is set, +696 and +235 cleared
 * and 0x088616EC (fighter, 0x1F); later 0x0886469C when bit 7 of its +75 is set, else 0x08861848 (0x20
 * frame). */
SFA_FUNC(0897402C, start_262_254_235_16ec_1f) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 7);
    *W(c->r[29] + 16) = c->r[31];
    int later = c->r[5] != 0;
    c->r[5] += 1;
    if (later) {
        c->r[5] = (uint32_t)S8(ARG(0) + 75) & 0x80;
        if (c->r[5] != 0) { c->r[31] = 0x08974094u; f_0886469C(c); }
        else { c->r[31] = 0x089740A8u; f_08861848(c); }
        frame_out(c);
        return;
    }
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    c->r[6] = 1;
    c->r[5] = (uint32_t)S8(ARG(0) + 80);
    *B(ARG(0) + 262) = 1;
    if (c->r[5] == 0) {
        c->r[5] = (uint32_t)S8(ARG(0) + 254) - 1;
        *B(ARG(0) + 254) = (uint8_t)c->r[5];
    }
    *B(ARG(0) + 696) = 0;
    *B(ARG(0) + 235) = 0;
    c->r[5] = 0x1F; c->r[31] = 0x08974070u; f_088616EC(c);
    frame_out(c);
}

/* (fighter): step 6, +281 cleared, +96 set to close in on its owner (+92) less 0x50 its way (the gap in
 * x +18, << 11), +260 the byte for its +194 at 0x08A90103, then 0x088616EC (fighter, 0x24) (0x20
 * frame). */
SFA_FUNC(08974CA0, step_6_close_on_owner_16ec_24) {
    c->r[29] -= 0x20;
    c->r[6] = *W(ARG(0) + 92);
    c->r[7] = 6;
    *B(ARG(0) + 7) = 6;
    c->r[7] = *B(ARG(0) + 11);
    c->r[5] = 0x50;
    *B(ARG(0) + 281) = 0;
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[7] == 0) c->r[5] = 0xFFFFFFB0u;
    c->r[7] = ARG(0);
    ARG(0) = (uint32_t)S16(c->r[7] + 18);
    c->r[6] = (uint32_t)S16(c->r[6] + 18);
    ARG(0) -= c->r[5];
    ARG(0) = c->r[6] - ARG(0);
    ARG(0) <<= 16;
    ARG(0) = (uint32_t)((int32_t)ARG(0) >> 5);
    c->r[5] = (uint32_t)S8(c->r[7] + 194);
    *W(c->r[7] + 96) = ARG(0);
    ARG(0) = 0x08A90103u;
    ARG(0) = c->r[5] + ARG(0);
    c->r[5] = (uint32_t)S8(ARG(0));
    ARG(0) = c->r[7];
    *B(c->r[7] + 260) = (uint8_t)c->r[5];
    c->r[5] = 0x24; c->r[31] = 0x08974D0Cu; f_088616EC(c);
    frame_out(c);
}

/* (fighter): 0x08864740 when bit 7 of its +75 is set; else, when its +77 is set, +77 cleared, +260 the
 * byte for its +194 at 0x08A90165, 0x0886B144 (fighter, 0x30), 0x08861848 and 0x0886DDCC; otherwise
 * 0x08978890 (0x20 frame). */
SFA_FUNC(08975DAC, by_75_4740_or_77_b144_30) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[5] & 0x80;
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) != 0) { ARG(0) = c->r[16]; c->r[31] = 0x08975DD4u; f_08864740(c); frame_s0_out(c); return; }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = 0x08975DECu; f_08978890(c); frame_s0_out(c); return; }
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[5] = 0x08A90165u;
    *B(c->r[16] + 77) = 0;
    ARG(0) += c->r[5];
    c->r[5] = (uint32_t)S8(ARG(0));
    ARG(0) = c->r[16];
    *B(c->r[16] + 260) = (uint8_t)c->r[5];
    c->r[5] = 0x30; c->r[31] = 0x08975E18u; f_0886B144(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08975E20u; f_08861848(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08975E28u; f_0886DDCC(c);
    frame_s0_out(c);
}

/* (fighter): 0x08861848 unless bit 7 of its +75 is set; then when 0x0886A6D4 (fighter, k) says so,
 * step 3, +82 = 3 and 0x088616EC (fighter, k3), else +7 one up and 0x088616EC (fighter, 1) (0x20
 * frame). Two copies. */
static void by_75_a6d4_16ec_at(Cpu *c, uint32_t k, uint32_t k3, const uint32_t *b) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[5] & 0x80;
    *W(c->r[29] + 20) = c->r[31];
    int set = ARG(0) != 0;
    ARG(0) = c->r[16];
    if (!set) { c->r[31] = b[0]; f_08861848(c); frame_s0_out(c); return; }
    c->r[5] = k; c->r[31] = b[1]; f_0886A6D4(c);
    int yes = c->r[2] != 0;
    ARG(0) = 3;
    if (yes) {
        c->r[5] = 3;
        *B(c->r[16] + 7) = 3;
        *H(c->r[16] + 82) = 3;
        ARG(0) = c->r[16]; c->r[5] = k3; c->r[31] = b[2]; f_088616EC(c);
    } else {
        c->r[5] = *B(c->r[16] + 7) + 1u;
        ARG(0) = c->r[16];
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 1; c->r[31] = b[3]; f_088616EC(c);
    }
    frame_s0_out(c);
}

void f_08981AE4(Cpu *c); void f_08987440(Cpu *c); void f_08987474(Cpu *c);

SFA_FUNC(08977E00, by_75_a6d4_16ec_1c_or_1) {
    static const uint32_t b[4] = { 0x08977E28u, 0x08977E38u, 0x08977E78u, 0x08977E58u };
    by_75_a6d4_16ec_at(c, 0x24, 0x1C, b);
}
SFA_FUNC(08977FC0, by_75_a6d4_16ec_1b_or_1) {
    static const uint32_t b[4] = { 0x08977FE8u, 0x08977FF8u, 0x08978038u, 0x08978018u };
    by_75_a6d4_16ec_at(c, 0x25, 0x1B, b);
}

/* (obj): 0x08981AE4; once y (+22) is above its owner's (+92) floor (+132), +5 cleared, y +20 the floor,
 * 0x0882196C (obj, the word at 0x08A90F6C) and 0x088215C4; else 0x088219B0 and 0x088215C4 (s0, s1
 * kept, 0x20 frame). */
SFA_FUNC(08981840, f1ae4_to_owner_floor_196c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 92); c->r[31] = 0x0898185Cu; f_08981AE4(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 22);
    c->r[5] = (uint32_t)S16(c->r[17] + 132);
    ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (ARG(0) != 0) {
        *B(c->r[16] + 5) = 0;
        ARG(0) = (uint32_t)S16(c->r[17] + 132);
        c->r[5] = 0x08A90000u;
        ARG(0) <<= 16;
        *W(c->r[16] + 20) = ARG(0);
        ARG(0) = c->r[5] + 0xCF0;
        c->r[5] = *W(ARG(0) + 636);
        ARG(0) = c->r[16]; c->r[31] = 0x08981894u; f_0882196C(c);
        ARG(0) = c->r[16]; c->r[31] = 0x0898189Cu; f_088215C4(c);
    } else {
        ARG(0) = c->r[16]; c->r[31] = 0x089818ACu; f_088219B0(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089818B4u; f_088215C4(c);
    }
    tail_s0_s1(c);
}

/* (fighter): 0x08987440 and, unless its +77 is set, 0x08861848; then once y (+22) is not past its floor
 * (+132), +7 one up, it lands there (+20, +73 cleared), 0x0887C614, +74 = 1 and 0x08861848 (0x20
 * frame). */
SFA_FUNC(089839B4, f7440_land_c614_74) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089839C8u; f_08987440(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = 0x089839DCu; f_08861848(c); }
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (c->r[5] == 0) {
        c->r[5] = *B(c->r[16] + 7);
        c->r[6] = 0;
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        *B(c->r[16] + 73) = 0;
        ARG(0) = 0;
        *H(c->r[16] + 20) = 0;
        ARG(0) = c->r[16]; c->r[31] = 0x08983A18u; f_0887C614(c);
        ARG(0) = 1;
        *B(c->r[16] + 74) = 1;
        ARG(0) = c->r[16]; c->r[31] = 0x08983A28u; f_08861848(c);
    }
    frame_s0_out(c);
}

/* (fighter): 0x08987474; when its +77 is set, +7 one up and its speeds (+96, +104, +100, +108) from the
 * 16 bytes for its +194 at 0x08A946C8; then 0x08861848 (0x20 frame). */
SFA_FUNC(0898682C, f7474_if_77_speeds_by_194) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08986840u; f_08987474(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        ARG(0) += 1;
        c->r[5] <<= 2;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[5] << 2;
        c->r[5] = 0x08A946C8u;
        ARG(0) += c->r[5];
        c->r[5] = *W(ARG(0));
        *W(c->r[16] + 96) = c->r[5];
        c->r[5] = *W(ARG(0) + 4);
        *W(c->r[16] + 104) = c->r[5];
        c->r[5] = *W(ARG(0) + 8);
        *W(c->r[16] + 100) = c->r[5];
        ARG(0) = *W(ARG(0) + 12);
        *W(c->r[16] + 108) = ARG(0);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08986898u; f_08861848(c);
    frame_s0_out(c);
}

/* (fighter): the handler a table holds for its +7, called; then, while its +197 is clear, the one a
 * second table holds for its +196, called with (fighter, its +600 as it was) (s0, s1 kept, 0x20
 * frame). Two copies. */
static void step_7_then_196_by_197_at(Cpu *c, uint32_t t7, uint32_t t196, uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = t7;
    ARG(0) <<= 2;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(c->r[16] + 600);
    ARG(0) += c->r[5];
    c->r[5] = *W(ARG(0));
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = b1; rt_call_indirect(c, c->r[5]);
    ARG(0) = (uint32_t)S8(c->r[16] + 197);
    if (ARG(0) == 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 196);
        c->r[5] = t196;
        ARG(0) = (ARG(0) << 2) + c->r[5];
        c->r[6] = *W(ARG(0));
        ARG(0) = c->r[16]; c->r[5] = c->r[17]; c->r[31] = b2; rt_call_indirect(c, c->r[6]);
    }
    tail_s0_s1(c);
}
SFA_FUNC(08991734, step_7_then_196_by_197) { step_7_then_196_by_197_at(c, 0x08A96808u, 0x08A96828u, 0x0899176Cu, 0x0899179Cu); }
SFA_FUNC(089978B8, step_7_then_196_by_197_b) { step_7_then_196_by_197_at(c, 0x08A989F4u, 0x08A98A14u, 0x089978F0u, 0x08997920u); }

void f_08837098(Cpu *c); void f_089A0454(Cpu *c); void f_089A04A4(Cpu *c);

SFA_FUNC(0895B8E4, picture_by_owner_side) { picture_by_owner_side_at(c, 0x08A84470u); }
SFA_FUNC(089B3C28, picture_by_owner_side_b) { picture_by_owner_side_at(c, 0x08AA3E5Cu); }

/* (fighter): +7 one up, +262 = 1, +825 and +820 cleared, +82 = 0x20 when its +826 is 3 (else 1),
 * 0x0886CA2C (fighter, 3), 0x08837098, 0x089A0454, 0x089A04A4, then 0x088616EC (fighter, 15) (0x20
 * frame). */
SFA_FUNC(089A05C0, up_262_82_by_826_four_calls) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *B(c->r[16] + 7) + 1u;
    ARG(0) = 1;
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    *B(c->r[16] + 262) = 1;
    c->r[5] = c->r[16] + 0x334;
    *B(c->r[5] + 5) = 0;
    c->r[6] = (uint32_t)S8(c->r[5] + 6);
    *H(c->r[5]) = 0;
    c->r[5] = 3;
    *W(c->r[29] + 20) = c->r[31];
    if (c->r[6] != 3) *H(c->r[16] + 82) = 1;
    else { ARG(0) = 0x20; *H(c->r[16] + 82) = 0x20; }
    ARG(0) = c->r[16]; c->r[5] = 3; c->r[31] = 0x089A0618u; f_0886CA2C(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089A0620u; f_08837098(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089A0628u; f_089A0454(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089A0630u; f_089A04A4(c);
    ARG(0) = c->r[16]; c->r[5] = 0xF; c->r[31] = 0x089A063Cu; f_088616EC(c);
    frame_s0_out(c);
}

/* (fighter): +262 and +7 = 1, 0x0886CA2C (fighter, 4), 0x08837098, its speeds set (+100 -0x30000, +108
 * -0x800, +104 0, +96 0xB0000 its way), +123 cleared and 0x088616EC (fighter, 0x10) (0x20 frame). */
SFA_FUNC(089A6A5C, start_ca2c_7098_dash_16ec_10) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 1;
    *B(c->r[16] + 262) = 1;
    *B(c->r[16] + 7) = 1;
    ARG(0) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 4; c->r[31] = 0x089A6A84u; f_0886CA2C(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089A6A8Cu; f_08837098(c);
    ARG(0) = 0xFFFD0000u;
    c->r[5] = 0xFFFFF800u;
    *W(c->r[16] + 100) = 0xFFFD0000u;
    *W(c->r[16] + 108) = 0xFFFFF800u;
    ARG(0) = *B(c->r[16] + 11);
    *W(c->r[16] + 104) = 0;
    ARG(0) = ARG(0) != 0 ? 0xB0000u : 0xFFF50000u;
    *W(c->r[16] + 96) = ARG(0);
    *B(c->r[16] + 123) = 0;
    ARG(0) = c->r[16]; c->r[5] = 0x10; c->r[31] = 0x089A6ACCu; f_088616EC(c);
    frame_s0_out(c);
}

/* (obj): it moves (x +16 by +96, +96 by +104, y +20 by +100, +100 by +108), its count at +82 one down
 * and at zero +5 one up; then 0x08821424 (0x20 frame). */
SFA_FUNC(089A92D8, move_count_82_up_1424) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 16);
    c->r[6] = *W(ARG(0) + 96);
    c->r[7] = *W(ARG(0) + 104);
    c->r[5] += c->r[6];
    c->r[8] = *W(ARG(0) + 20);
    *W(ARG(0) + 16) = c->r[5];
    c->r[5] = c->r[6] + c->r[7];
    c->r[6] = *W(ARG(0) + 100);
    *W(ARG(0) + 96) = c->r[5];
    c->r[5] = *W(ARG(0) + 108);
    c->r[7] = c->r[8] + c->r[6];
    c->r[8] = (uint32_t)S16(ARG(0) + 82);
    *W(ARG(0) + 20) = c->r[7];
    c->r[5] = c->r[6] + c->r[5];
    c->r[6] = c->r[8] - 1;
    *W(ARG(0) + 100) = c->r[5];
    c->r[5] = (uint32_t)(int32_t)(int16_t)c->r[6];
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = (uint16_t)c->r[6];
    if (c->r[5] == 0) {
        c->r[5] = *B(ARG(0) + 5) + 1u;
        *B(ARG(0) + 5) = (uint8_t)c->r[5];
    }
    c->r[31] = 0x089A9344u; f_08821424(c);
    frame_out(c);
}

/* (fighter): its count at +82 one down; once below zero, step 3, +237 cleared, +573 the byte at
 * 0x08AA2B48 for 3 (when +81 is set) or for its +194 and 0x088616EC (fighter, 0x46 + +194); else
 * 0x08861848 (0x20 frame). */
SFA_FUNC(089AC3EC, count_82_573_16ec_46) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S16(ARG(0) + 82) - 1;
    c->r[7] = c->r[6] << 16;
    c->r[5] = (uint32_t)((int32_t)c->r[7] >> 16);
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = (uint16_t)c->r[6];
    if ((int32_t)c->r[5] >= 0) { c->r[31] = 0x089AC460u; f_08861848(c); frame_out(c); return; }
    c->r[5] = 3;
    *B(ARG(0) + 7) = 3;
    *B(ARG(0) + 237) = 0;
    c->r[7] = (uint32_t)S8(ARG(0) + 81);
    c->r[6] = 3;
    c->r[5] = (uint32_t)S8(ARG(0) + 194);
    if (c->r[7] == 0) c->r[6] = c->r[5];
    c->r[7] = 0x08AA2B48u;
    c->r[6] += c->r[7];
    c->r[6] = (uint32_t)S8(c->r[6]);
    c->r[5] += 0x46;
    *B(ARG(0) + 573) = (uint8_t)c->r[6];
    c->r[5] &= 0xFFFF; c->r[31] = 0x089AC44Cu; f_088616EC(c);
    frame_out(c);
}

/* (fighter): 0x08861848; when its +77 is set, +7 one up, +77 cleared, it turns round (+11 flipped), y
 * (+22) 0x27 less and x (+18) 0x11 forward its new way; then 0x0886DDCC (0x20 frame). (A copy of
 * 0x088FB060.) */
SFA_FUNC(089AE3E8, f61848_if_77_turn_step_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089AE3FCu; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = *B(c->r[16] + 11);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = (uint32_t)S16(c->r[16] + 22);
        c->r[5] ^= 1;
        *B(c->r[16] + 77) = 0;
        *B(c->r[16] + 11) = (uint8_t)c->r[5];
        ARG(0) -= 0x27;
        c->r[5] = *B(c->r[16] + 11);
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        ARG(0) = (uint32_t)S16(c->r[16] + 18);
        ARG(0) += c->r[5] != 0 ? 0xFFFFFFEFu : 0x11u;
        *H(c->r[16] + 18) = (uint16_t)ARG(0);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089AE458u; f_0886DDCC(c);
    frame_s0_out(c);
}

void f_088D3EC0(Cpu *c); void f_08862004(Cpu *c); void f_088D35D0(Cpu *c); void f_088D36D0(Cpu *c);
void f_088D2DBC(Cpu *c); void f_088D3960(Cpu *c); void f_088D31CC(Cpu *c); void f_089CA064(Cpu *c);
void f_088D3A64(Cpu *c); void f_08821368(Cpu *c); void f_088D2E04(Cpu *c); void f_0882324C(Cpu *c);

/* (fighter): 0x088D3EC0 when its +77 is set; then 0x08862004 and 0x088D35D0, and when that answers 1,
 * +73 cleared, +7 one up, 0x088D36D0, 0x088D2DBC, 0x088D3960 (fighter, 0, 0) and all four speeds
 * cleared (0x20 frame). */
SFA_FUNC(089C2A48, if_77_3ec0_land_stop) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) { ARG(0) = c->r[16]; c->r[31] = 0x089C2A68u; f_088D3EC0(c); }
    ARG(0) = c->r[16]; c->r[31] = 0x089C2A70u; f_08862004(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089C2A78u; f_088D35D0(c);
    ARG(0) = 1;
    if (c->r[2] == 1) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 73) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; c->r[31] = 0x089C2A9Cu; f_088D36D0(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089C2AA4u; f_088D2DBC(c);
        ARG(0) = c->r[16]; c->r[5] = 0; c->r[6] = 0; c->r[31] = 0x089C2AB4u; f_088D3960(c);
        *W(c->r[16] + 108) = 0;
        *W(c->r[16] + 100) = 0;
        *W(c->r[16] + 104) = 0;
        *W(c->r[16] + 96) = 0;
    }
    frame_s0_out(c);
}

/* (fighter): 0x088D3EC0; then unless its +77 is set, 0x088D31CC, 0x089CA064 and 0x088D35D0, and when
 * that answers 1, +73 cleared, +7 one up, 0x088D36D0, 0x088D2DBC, 0x088D3960 (fighter, 0, 0),
 * 0x088616EC (fighter, 0x18 + +194) and +262 cleared (0x20 frame). */
SFA_FUNC(089C8378, f3ec0_unless_77_land_16ec_18) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089C838Cu; f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x089C83A0u; f_088D31CC(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089C83A8u; f_089CA064(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089C83B0u; f_088D35D0(c);
        ARG(0) = 1;
        if (c->r[2] == 1) {
            ARG(0) = *B(c->r[16] + 7);
            *B(c->r[16] + 73) = 0;
            ARG(0) += 1;
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            ARG(0) = c->r[16]; c->r[31] = 0x089C83D4u; f_088D36D0(c);
            ARG(0) = c->r[16]; c->r[31] = 0x089C83DCu; f_088D2DBC(c);
            ARG(0) = c->r[16]; c->r[5] = 0; c->r[6] = 0; c->r[31] = 0x089C83ECu; f_088D3960(c);
            c->r[5] = (uint32_t)S8(c->r[16] + 194);
            ARG(0) = c->r[16];
            c->r[5] += 0x18; c->r[31] = 0x089C83FCu; f_088616EC(c);
            *B(c->r[16] + 262) = 0;
        }
    }
    frame_s0_out(c);
}

/* The end of a routine with s0, s1 kept in a 0x20 frame (s0 a fighter, s1 a kind): 0x088D3A64 (s0, 6
 * or 7: by bit 0 of +290 when its +373 is clear and its +386 is s1, else by +508 below 48), +310 = s1,
 * then 0x088D2E04 (s0, 0x18) one time in four (by 0x08821368). */
SFA_FUNC(089CA584, tail_3a64_by_508_or_290) {
    ARG(0) = (uint32_t)S8(c->r[16] + 373);
    int by508 = ARG(0) != 0;
    if (!by508) {
        ARG(0) = (uint32_t)S8(c->r[16] + 386);
        by508 = ARG(0) != c->r[17];
    }
    if (by508) {
        c->r[5] = (uint32_t)S16(c->r[16] + 508);
        ARG(0) = 7;
        c->r[5] = (int32_t)c->r[5] < 48;
        if (c->r[5] != 0) ARG(0) = 6;
    } else {
        c->r[5] = *H(c->r[16] + 290) & 1;
        ARG(0) = 7;
        if (c->r[5] != 0) ARG(0) = 6;
    }
    c->r[5] = ARG(0);
    ARG(0) = c->r[16]; c->r[31] = 0x089CA5D8u; f_088D3A64(c);
    *B(c->r[16] + 310) = (uint8_t)c->r[17]; c->r[31] = 0x089CA5E0u; f_08821368(c);
    ARG(0) = c->r[2] & 3;
    int skip = ARG(0) != 0;
    ARG(0) = c->r[16];
    if (!skip) { c->r[5] = 0x18; c->r[31] = 0x089CA5F4u; f_088D2E04(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj): 0x0882324C when its +139 is not its owner's (+88) owner's +139; else +24 from its owner and,
 * unless the byte at 0x092E124D is set, the handler the table at 0x08AB5FBC holds for its step (+4),
 * called (0x20 frame). */
SFA_FUNC(089CAE50, by_owner_139_step_4_5fbc) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 88);
    c->r[6] = (uint32_t)S8(ARG(0) + 139);
    c->r[7] = *W(c->r[5] + 88);
    c->r[7] = (uint32_t)S8(c->r[7] + 139);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[6] != c->r[7]) { c->r[31] = 0x089CAE9Cu; f_0882324C(c); frame_out(c); return; }
    c->r[5] = *H(c->r[5] + 24);
    c->r[6] = 0x092E0000u;
    *H(ARG(0) + 24) = (uint16_t)c->r[5];
    c->r[5] = c->r[6] + 0x1228;
    c->r[5] = (uint32_t)S8(c->r[5] + 37);
    if (c->r[5] == 0) {
        c->r[5] = *B(ARG(0) + 4);
        c->r[6] = 0x08AB5FBCu;
        c->r[5] = (c->r[5] << 2) + c->r[6];
        c->r[5] = *W(c->r[5]);
        c->r[31] = 0x089CAEC4u; rt_call_indirect(c, c->r[5]);
    }
    frame_out(c);
}

/* (obj, rec): once the rec's +2 reaches its +119, the byte at 0x092E124D cleared and its step (+4) =
 * 2; before that, at +5 = 0 the byte set and +5 one up once the rec's +2 reaches its +120; later, the
 * word at 0x092E88DC 0x4000 less while the rec's +308 is clear. */
SFA_FUNC(089CED88, wait_119_120_flags_124d) {
    c->r[6] = (uint32_t)S16(c->r[5] + 2);
    c->r[7] = *B(ARG(0) + 119);
    c->r[7] = (int32_t)c->r[6] < (int32_t)c->r[7];
    if (c->r[7] == 0) {
        c->r[5] = 0x092E1228u;
        *B(c->r[5] + 37) = 0;
        c->r[5] = 2;
        *B(ARG(0) + 4) = 2;
        return;
    }
    c->r[7] = *B(ARG(0) + 5);
    if (c->r[7] != 0) {
        ARG(0) = *W(c->r[5] + 308);
        int set = ARG(0) != 0;
        ARG(0) = 0x092F0000u;
        if (set) return;
        ARG(0) -= 0x7760;
        c->r[5] = *W(ARG(0) + 60) - 0x4000;
        *W(ARG(0) + 60) = c->r[5];
        return;
    }
    c->r[5] = *B(ARG(0) + 120);
    c->r[5] = (int32_t)c->r[6] < (int32_t)c->r[5];
    int early = c->r[5] != 0;
    c->r[6] = 0x092E0000u;
    if (early) return;
    c->r[5] = 1;
    c->r[6] += 0x1228;
    *B(c->r[6] + 37) = 1;
    c->r[5] = *B(ARG(0) + 5) + 1u;
    *B(ARG(0) + 5) = (uint8_t)c->r[5];
}

/* (obj, rec): once the rec's +2 reaches its +119, its step (+4) one up; until then the handler a table
 * holds for its +5, called with (obj, rec), then fn (0x20 frame). Three copies. */
static void until_119_step_5_then_at(Cpu *c, uint32_t table, void (*fn)(Cpu *), uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 119);
    c->r[7] = (uint32_t)S16(c->r[5] + 2);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[6] = (int32_t)c->r[7] < (int32_t)c->r[6];
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[5];
    if (c->r[6] == 0) {
        ARG(0) = *B(c->r[16] + 4) + 1u;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
        frame_s0_out(c);
        return;
    }
    c->r[5] = ARG(0);
    ARG(0) = *B(c->r[16] + 5);
    c->r[6] = table;
    ARG(0) = (ARG(0) << 2) + c->r[6];
    c->r[6] = *W(ARG(0));
    ARG(0) = c->r[16]; c->r[31] = b1; rt_call_indirect(c, c->r[6]);
    ARG(0) = c->r[16]; c->r[31] = b2; fn(c);
    frame_s0_out(c);
}

void f_089CEFC8(Cpu *c); void f_08821AA8(Cpu *c); void f_089CF0A4(Cpu *c); void f_089D8C40(Cpu *c);
void f_08821044(Cpu *c);

/* (obj, rec): 0x089CEFC8; once the rec's +2 reaches its +120, +5 one up, +100 = +112 << 8 and +108 =
 * +114 << 8; then 0x08821AA8 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(089D04AC, efc8_at_120_speeds_from_112) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = c->r[5]; c->r[31] = 0x089D04C8u; f_089CEFC8(c);
    ARG(0) = *B(c->r[16] + 120);
    c->r[5] = (uint32_t)S16(c->r[17] + 2);
    ARG(0) = (int32_t)c->r[5] < (int32_t)ARG(0);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 5);
        c->r[5] = (uint32_t)S16(c->r[16] + 112);
        ARG(0) += 1;
        c->r[6] = (uint32_t)S16(c->r[16] + 114);
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
        ARG(0) = c->r[5] << 8;
        *W(c->r[16] + 100) = ARG(0);
        ARG(0) = c->r[6] << 8;
        *W(c->r[16] + 108) = ARG(0);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089D0514u; f_08821AA8(c);
    tail_s0_s1(c);
}

/* (obj): y (+20) by +100 and 0x089CF0A4; unless its +78 is set, +5 one up and its speeds swap round
 * (+100 from +96, +108 from +104, +96 and +104 cleared, +88 the negated new +100); then 0x08821AA8
 * (0x20 frame). */
SFA_FUNC(089D0628, rise_f0a4_swap_speeds) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *W(c->r[16] + 20);
    c->r[6] = *W(c->r[16] + 100);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] += c->r[6];
    *W(c->r[16] + 20) = c->r[5]; c->r[31] = 0x089D064Cu; f_089CF0A4(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 78);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 5);
        c->r[5] = *W(c->r[16] + 96);
        ARG(0) += 1;
        *W(c->r[16] + 100) = c->r[5];
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
        ARG(0) = *W(c->r[16] + 104);
        c->r[5] = *W(c->r[16] + 100);
        *W(c->r[16] + 108) = ARG(0);
        *W(c->r[16] + 104) = 0;
        ARG(0) = 0 - c->r[5];
        *W(c->r[16] + 96) = 0;
        c->r[5] = c->r[16] + 0x58;
        *W(c->r[5]) = ARG(0);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089D0694u; f_08821AA8(c);
    frame_s0_out(c);
}

/* (obj): x (+16) by +96; once x (+18) reaches its bound (+114 facing right, +112 facing left), it is
 * set there, +5 one up, it turns round (+11 flipped) and 0x089D8C40 (obj, k); else 0x08821AA8 (0x20
 * frame). Two copies. */
static void pace_to_bound_8c40_at(Cpu *c, uint32_t k, uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 16);
    c->r[7] = *W(ARG(0) + 96);
    c->r[6] = *B(ARG(0) + 11);
    c->r[5] += c->r[7];
    *W(ARG(0) + 16) = c->r[5];
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = (uint32_t)S16(ARG(0) + 18);
    if (c->r[6] != 0) {
        c->r[7] = (uint32_t)S16(ARG(0) + 114);
        c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[7];
    } else {
        c->r[7] = (uint32_t)S16(ARG(0) + 112);
        c->r[5] = (int32_t)c->r[7] < (int32_t)c->r[5];
    }
    if (c->r[5] != 0) { c->r[31] = b2; f_08821AA8(c); frame_out(c); return; }
    c->r[5] = *B(ARG(0) + 5);
    c->r[6] ^= 1;
    c->r[5] += 1;
    *B(ARG(0) + 5) = (uint8_t)c->r[5];
    *H(ARG(0) + 18) = (uint16_t)c->r[7];
    *B(ARG(0) + 11) = (uint8_t)c->r[6];
    c->r[5] = k; c->r[31] = b1; f_089D8C40(c);
    frame_out(c);
}
SFA_FUNC(089D2EA0, pace_to_bound_8c40_1f) { pace_to_bound_8c40_at(c, 0x1F, 0x089D2F00u, 0x089D2F14u); }
SFA_FUNC(089D2FF8, pace_to_bound_8c40_1c) { pace_to_bound_8c40_at(c, 0x1C, 0x089D3058u, 0x089D306Cu); }

/* (obj): its count at +83 one down; once below zero it restarts at 4, +82 one up and 0x089D8C40 (obj,
 * 0); else 0x08821AA8 (0x20 frame). */
SFA_FUNC(089D4878, count_83_flip_82_8c40) {
    c->r[29] -= 0x20;
    c->r[6] = ARG(0) + 0x52;
    c->r[5] = c->r[6] + 1;
    c->r[7] = (uint32_t)S8(c->r[5]) - 1;
    c->r[8] = c->r[7] << 24;
    *B(c->r[5]) = (uint8_t)c->r[7];
    c->r[7] = (uint32_t)((int32_t)c->r[8] >> 24);
    *W(c->r[29] + 16) = c->r[31];
    int run = (int32_t)c->r[7] >= 0;
    c->r[7] = 4;
    if (run) { c->r[31] = 0x089D48F4u; f_08821AA8(c); frame_out(c); return; }
    *B(c->r[5]) = 4;
    c->r[5] = (uint32_t)S8(c->r[6]) + 1;
    *B(c->r[6]) = (uint8_t)c->r[5];
    c->r[5] = *B(c->r[6]) & 1;
    if (c->r[5] != 0) { c->r[5] = 0; c->r[31] = 0x089D48E0u; f_089D8C40(c); }
    else { c->r[5] = 0; c->r[31] = 0x089D48CCu; f_089D8C40(c); }
    frame_out(c);
}

/* (obj, rec): its step (+4) = 2 once the rec's +2 reaches its +119; until then 0x088215C4, the handler
 * the table at 0x08AB68BC holds for its +5, 0x08821044 and 0x08821AA8 (0x20 frame). */
SFA_FUNC(089D75F0, until_119_15c4_step_5_68bc) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 119);
    c->r[5] = (uint32_t)S16(c->r[5] + 2);
    c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) { ARG(0) = 2; *B(c->r[16] + 4) = 2; frame_s0_out(c); return; }
    ARG(0) = c->r[16]; c->r[31] = 0x089D7624u; f_088215C4(c);
    ARG(0) = *B(c->r[16] + 5);
    c->r[5] = 0x08AB68BCu;
    ARG(0) = (ARG(0) << 2) + c->r[5];
    c->r[5] = *W(ARG(0));
    ARG(0) = c->r[16]; c->r[31] = 0x089D7644u; rt_call_indirect(c, c->r[5]);
    ARG(0) = c->r[16]; c->r[31] = 0x089D764Cu; f_08821044(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089D7654u; f_08821AA8(c);
    frame_s0_out(c);
}

void f_0882DE00(Cpu *c);

SFA_FUNC(089CF450, until_119_step_5_633c_15c4) { until_119_step_5_then_at(c, 0x08AB633Cu, f_088215C4, 0x089CF4B4u, 0x089CF4BCu); }
SFA_FUNC(089DB904, until_119_step_5_6c8c_1424) { until_119_step_5_then_at(c, 0x08AB6C8Cu, f_08821424, 0x089DB968u, 0x089DB970u); }
SFA_FUNC(089DBCE0, until_119_step_5_6c94_1424) { until_119_step_5_then_at(c, 0x08AB6C94u, f_08821424, 0x089DBD44u, 0x089DBD4Cu); }

/* (obj): 0x08821044; +100 = 0x2000 and +108 = -0x200 while +100 is no more than 0x2000; then once +100
 * is below zero, +5 one up, +96 cleared, +108 = -0x2000 and 0x089D8C40 (obj, its +137) (0x20 frame). */
SFA_FUNC(089D7F24, f1044_rise_then_8c40_137) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089D7F38u; f_08821044(c);
    ARG(0) = *W(c->r[16] + 100);
    ARG(0) = (int32_t)ARG(0) < 8193;
    int high = ARG(0) == 0;
    ARG(0) = 0x2000;
    if (!high) {
        c->r[5] = 0xFFFFFE00u;
        *W(c->r[16] + 100) = 0x2000;
        *W(c->r[16] + 108) = 0xFFFFFE00u;
    }
    ARG(0) = *W(c->r[16] + 100);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = *B(c->r[16] + 5);
        c->r[5] = (uint32_t)S8(c->r[16] + 137);
        ARG(0) += 1;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
        ARG(0) = 0xFFFFE000u;
        *W(c->r[16] + 96) = 0;
        *W(c->r[16] + 108) = 0xFFFFE000u;
        c->r[5] &= 0xFFFF;
        ARG(0) = c->r[16]; c->r[31] = 0x089D7F90u; f_089D8C40(c);
    }
    frame_s0_out(c);
}

/* (obj): when bit 7 of its +75 is set and its +135 is clear, 0x089D8C40 (obj, its +120), +135 = -1 and
 * x (+18) its owner's (+88) +112; then once the owner's +135 is clear, its +135 cleared and +5 one up
 * (s0, s1 kept, 0x20 frame). */
SFA_FUNC(089D8AD0, by_75_8c40_120_follow_owner_135) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(ARG(0) + 88);
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 135);
        if (ARG(0) == 0) {
            c->r[5] = *B(c->r[16] + 120);
            ARG(0) = c->r[16]; c->r[31] = 0x089D8B08u; f_089D8C40(c);
            ARG(0) = 0xFFFFFFFFu;
            *B(c->r[16] + 135) = 0xFF;
            ARG(0) = (uint32_t)S16(c->r[17] + 112);
            *H(c->r[16] + 18) = (uint16_t)ARG(0);
        }
    }
    ARG(0) = (uint32_t)S8(c->r[17] + 135);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 5);
        *B(c->r[16] + 135) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
    }
    tail_s0_s1(c);
}

/* (x): 0x0882DE00 (0x40, 8, x) and (0x48, 8, x) when neither player record's (0x092E47D0, 0x092E4C68)
 * +237 is set; else 0x0882DE00 (0, 8, x) unless the record at rec has its +237 set (0x20 frame). Two
 * copies. */
static void de00_by_records_237_at(Cpu *c, uint32_t rec, const uint32_t *b) {
    c->r[29] -= 0x20;
    c->r[5] = 0x092E47D0u;
    c->r[6] = 0x092E0000u;
    c->r[5] = (uint32_t)S8(c->r[5] + 237);
    c->r[6] += 0x4C68;
    c->r[6] = (uint32_t)S8(c->r[6] + 237);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[5] | c->r[6];
    *W(c->r[29] + 20) = c->r[31];
    int some = ARG(0) != 0;
    ARG(0) = 0x092E0000u;
    if (!some) {
        ARG(0) = 0x40; c->r[5] = 8; c->r[6] = c->r[16]; c->r[31] = b[0]; f_0882DE00(c);
        ARG(0) = 0x48; c->r[5] = 8; c->r[6] = c->r[16]; c->r[31] = b[1]; f_0882DE00(c);
        frame_s0_out(c);
        return;
    }
    ARG(0) = rec;
    ARG(0) = (uint32_t)S8(ARG(0) + 237);
    int set = ARG(0) != 0;
    ARG(0) = 0;
    if (!set) { c->r[5] = 8; c->r[6] = c->r[16]; c->r[31] = b[2]; f_0882DE00(c); }
    frame_s0_out(c);
}
SFA_FUNC(0882DF38, de00_by_records_237) {
    static const uint32_t b[3] = { 0x0882DF7Cu, 0x0882DF8Cu, 0x0882DFB0u };
    de00_by_records_237_at(c, 0x092E3EA0u, b);
}
SFA_FUNC(0882DFC0, de00_by_records_237_b) {
    static const uint32_t b[3] = { 0x0882E004u, 0x0882E014u, 0x0882E038u };
    de00_by_records_237_at(c, 0x092E4338u, b);
}

void f_0887C4CC(Cpu *c); void f_08848654(Cpu *c); void f_08823220(Cpu *c); void f_088214E8(Cpu *c);

/* (x): 0x0882DE00 (0x48, 8, x) while the player record at 0x092E47D0 has its +237 clear; else, when
 * neither record at 0x092E3EA0 or 0x092E4338 has its +237 set, 0x0882DE00 (0, 8, x) and (0x40, 8, x)
 * (0x20 frame). */
SFA_FUNC(0882E048, de00_by_records_237_c) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(0x092E47D0u + 237);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = 0x48; c->r[5] = 8; c->r[6] = c->r[16]; c->r[31] = 0x0882E078u; f_0882DE00(c);
        frame_s0_out(c);
        return;
    }
    ARG(0) = 0x092E3EA0u;
    c->r[5] = 0x092E0000u;
    ARG(0) = (uint32_t)S8(ARG(0) + 237);
    c->r[5] += 0x4338;
    c->r[5] = (uint32_t)S8(c->r[5] + 237);
    ARG(0) |= c->r[5];
    int some = ARG(0) != 0;
    ARG(0) = 0;
    if (!some) {
        c->r[5] = 8; c->r[6] = c->r[16]; c->r[31] = 0x0882E0B0u; f_0882DE00(c);
        ARG(0) = 0x40; c->r[5] = 8; c->r[6] = c->r[16]; c->r[31] = 0x0882E0C0u; f_0882DE00(c);
    }
    frame_s0_out(c);
}

/* (): the byte at 0x092E123E from the table at 0x08A123D0: by the byte at 0x08E75940 while the one at
 * 0x08E75986 is clear, else entry 1 for 1 and entry 2 for 2 (nothing for other values). */
SFA_FUNC(0883DA0C, set_123e_by_5986) {
    c->r[5] = 0x08E75910u;
    ARG(0) = (uint32_t)S8(c->r[5] + 118);
    if (ARG(0) == 0) {
        ARG(0) = (uint32_t)S8(c->r[5] + 48);
        c->r[5] = 0x08A123D0u;
        ARG(0) += c->r[5];
        ARG(0) = *B(ARG(0));
        c->r[5] = 0x092E1228u;
        *B(c->r[5] + 22) = (uint8_t)ARG(0);
        return;
    }
    c->r[5] = 1;
    int one = ARG(0) == 1;
    c->r[5] = 2;
    if (one) {
        ARG(0) = *B(0x08A123D0u + 1);
        c->r[5] = 0x092E1228u;
        *B(c->r[5] + 22) = (uint8_t)ARG(0);
        return;
    }
    int two = ARG(0) == 2;
    ARG(0) = 0x08A10000u;
    if (!two) return;
    ARG(0) = *B(0x08A123D0u + 2);
    c->r[5] = 0x092E1228u;
    *B(c->r[5] + 22) = (uint8_t)ARG(0);
}

/* (obj): its picture set (+148 = 3, +86 = 8, +84 = 0x127 + the byte at 0x08ACCAE6 for the +338 of the
 * player record 0x092E3EA0 (bit 0 of the byte at 0x08E75945 set) or 0x092E4338), at (0xA0, 0xE0),
 * +12 = 1 and +13 = 16. */
SFA_FUNC(08840538, set_picture_by_side_record_338) {
    c->r[5] = 0x08E75910u;
    c->r[5] = (uint32_t)S8(c->r[5] + 53) & 1;
    int odd = c->r[5] != 0;
    c->r[5] = 0x092E0000u;
    c->r[5] += odd ? 0x3EA0 : 0x4338;
    c->r[6] = 3;
    c->r[7] = 8;
    *W(ARG(0) + 148) = 3;
    *H(ARG(0) + 86) = 8;
    c->r[5] = (uint32_t)S8(c->r[5] + 338);
    c->r[6] = 0x08ACCAE6u;
    c->r[5] += c->r[6];
    c->r[5] = *B(c->r[5]);
    c->r[6] = 0xA0;
    c->r[5] += 0x127;
    *H(ARG(0) + 84) = (uint16_t)c->r[5];
    c->r[5] = 0xE0;
    *H(ARG(0) + 18) = 0xA0;
    c->r[6] = 1;
    *H(ARG(0) + 22) = 0xE0;
    c->r[5] = 0x10;
    *B(ARG(0) + 12) = 1;
    *B(ARG(0) + 13) = 0x10;
}

/* The end of a routine with s0, s1 kept in a 0x20 frame (s0 a menu record, s1 the buttons): on 0x80 or
 * 0x8000, +1..+3 set (4, 0, 0 when its +3 is clear, else cleared) and 0x0887C4CC (6, 0x39, 0xC0); then
 * 0x08848654 (0x08A13570, 3) and the byte at 0x08A1356D = 0x9C. */
SFA_FUNC(08848578, tail_menu_back_8654) {
    ARG(0) = c->r[17] & 0x80;
    int hit = ARG(0) != 0;
    ARG(0) = c->r[17] & 0x8000;
    if (!hit) hit = ARG(0) != 0;
    if (hit) {
        ARG(0) = *B(c->r[16] + 3);
        int clear = ARG(0) == 0;
        ARG(0) = 4;
        *B(c->r[16] + 1) = clear ? 4 : 0;
        *B(c->r[16] + 2) = 0;
        *B(c->r[16] + 3) = 0;
        ARG(0) = 6;
        c->r[5] = 0x39;
        c->r[6] = 0xC0; c->r[31] = 0x088485C4u; f_0887C4CC(c);
    }
    ARG(0) = 0x08A10000u;
    c->r[5] = 3;
    ARG(0) += 0x3570; c->r[31] = 0x088485D4u; f_08848654(c);
    c->r[5] = 0x08A13560u;
    ARG(0) = 0x9C;
    *B(c->r[5] + 13) = 0x9C;
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* The end of a routine with s0, s1 kept in a 0x20 frame (s0 a menu record, a1 the choice): choice 7
 * sets +1..+3 to 6, 0, 1 and choice 3 sets them to 9, 0, 0 (+22 cleared), each with 0x0887C4CC (6,
 * 0x39, 0xC0); then 0x08848654 (0x08A134E8, 9). */
SFA_FUNC(08848B78, tail_menu_choice_8654) {
    ARG(0) = 7;
    int seven = c->r[5] == 7;
    ARG(0) = 3;
    if (seven) {
        ARG(0) = 6;
        *B(c->r[16] + 1) = 6;
        ARG(0) = 1;
        *B(c->r[16] + 2) = 0;
        *B(c->r[16] + 3) = 1;
        ARG(0) = 6;
        c->r[5] = 0x39;
        c->r[6] = 0xC0; c->r[31] = 0x08848BA8u; f_0887C4CC(c);
    } else {
        int three = c->r[5] == 3;
        ARG(0) = 0x08A10000u;
        if (three) {
            ARG(0) = 9;
            *B(c->r[16] + 1) = 9;
            *B(c->r[16] + 2) = 0;
            *B(c->r[16] + 3) = 0;
            *B(c->r[16] + 22) = 0;
            ARG(0) = 6;
            c->r[5] = 0x39;
            c->r[6] = 0xC0; c->r[31] = 0x08848BE0u; f_0887C4CC(c);
        }
    }
    ARG(0) = 0x08A10000u;
    c->r[5] = 9;
    ARG(0) += 0x34E8; c->r[31] = 0x08848BF0u; f_08848654(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj): 0x08823220 from step 2 on; at step 0, +15 and step (+4) 1, +12 = 0xFF, +13 = 0x29 and
 * 0x0882196C (obj, the word at 0x08A14C84); then 0x088214E8 (obj, 16) (0x20 frame). */
SFA_FUNC(0884D250, start_picture_29_14e8) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 4);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = (int32_t)ARG(0) < 2;
    if (c->r[5] == 0) { ARG(0) = c->r[16]; c->r[31] = 0x0884D278u; f_08823220(c); frame_s0_out(c); return; }
    int later = ARG(0) != 0;
    ARG(0) = c->r[16];
    if (!later) {
        ARG(0) = 1;
        *B(c->r[16] + 15) = 1;
        c->r[5] = 0xFFFFFFFFu;
        *B(c->r[16] + 4) = 1;
        ARG(0) = 0x29;
        *B(c->r[16] + 12) = 0xFF;
        *B(c->r[16] + 13) = 0x29;
        ARG(0) = 0x08A14C70u;
        c->r[5] = *W(ARG(0) + 20);
        ARG(0) = c->r[16]; c->r[31] = 0x0884D2B8u; f_0882196C(c);
        ARG(0) = c->r[16];
    }
    c->r[5] = 0x10; c->r[31] = 0x0884D2C4u; f_088214E8(c);
    frame_s0_out(c);
}

void f_088888B4(Cpu *c); void f_0882B8EC(Cpu *c); void f_08896068(Cpu *c); void f_088B53F4(Cpu *c);
void f_088B544C(Cpu *c); void f_0880A6CC(Cpu *c); void f_0880AA74(Cpu *c);

/* The end of a routine with s0..s2 kept in a 0x10 frame (s0 a fighter, s1 a pair of tables, s2 a
 * choice): pair 0 or 1 by bit 0 of s2 (kept at +511), then a random entry (0x08821368, low 5 bits) of
 * its first table picks a list from the second: +516 the list past its first half-word, +486 that
 * half-word; +565 and +501 cleared. */
SFA_FUNC(0887C2F0, tail_pick_list_by_random) {
    ARG(0) = 0;
    c->r[5] = c->r[18] & 1;
    if (c->r[5] != 0) ARG(0) = 1;
    c->r[5] = ARG(0) << 3;
    c->r[17] += c->r[5];
    *B(c->r[16] + 511) = (uint8_t)ARG(0);
    c->r[18] = *W(c->r[17]);
    c->r[17] = *W(c->r[17] + 4); c->r[31] = 0x0887C35Cu; f_08821368(c);
    ARG(0) = c->r[2] & 0x1F;
    ARG(0) = c->r[18] + ARG(0);
    ARG(0) = (uint32_t)S8(ARG(0)) << 2;
    ARG(0) = c->r[17] + ARG(0);
    ARG(0) = *W(ARG(0));
    c->r[2] = ARG(0) + 2;
    ARG(0) = (uint32_t)S16(ARG(0));
    *W(c->r[16] + 516) = c->r[2];
    *H(c->r[16] + 486) = (uint16_t)ARG(0);
    *B(c->r[16] + 565) = 0;
    *B(c->r[16] + 501) = 0;
    c->r[16] = *W(c->r[29]);
    c->r[17] = *W(c->r[29] + 4);
    c->r[18] = *W(c->r[29] + 8);
    c->r[31] = *W(c->r[29] + 12);
    c->r[29] += 0x10;
}

/* (rec): +55 = 7, +56 = 10, +2 cleared, +136 = 0xA0, +12, +24, +14 cleared, +26 = 12, +36..+39 and
 * +48..+51 cleared, +42..+45 = 0xFF, then 0x088888B4 (0x20 frame). */
SFA_FUNC(088887AC, reset_rec_88b4) {
    c->r[29] -= 0x20;
    c->r[5] = 7;
    c->r[6] = 0xA;
    *B(ARG(0) + 55) = 7;
    *B(ARG(0) + 56) = 0xA;
    c->r[5] = 0xA0;
    *B(ARG(0) + 2) = 0;
    *B(ARG(0) + 136) = 0xA0;
    *H(ARG(0) + 12) = 0;
    *H(ARG(0) + 24) = 0;
    c->r[5] = 0xC;
    *H(ARG(0) + 14) = 0;
    *H(ARG(0) + 26) = 0xC;
    for (int k = 39; k >= 36; k--) *B(ARG(0) + k) = 0;
    c->r[5] = 0xFF;
    for (int k = 45; k >= 42; k--) *B(ARG(0) + k) = 0xFF;
    for (int k = 51; k >= 49; k--) *B(ARG(0) + k) = 0;
    *W(c->r[29] + 16) = c->r[31];
    *B(ARG(0) + 48) = 0; c->r[31] = 0x0888881Cu; f_088888B4(c);
    frame_out(c);
}

/* (obj): 0x08896068 when 0x0882B8EC (obj, 0x092E1228) says so; else the word at 0x092E8814 by the one
 * at 0x092E8888, which is sped by the one at 0x092E8890, and once that is no longer above zero
 * 0x08896068 and the byte at 0x092E1279 cleared (s0..s2 kept, 0x20 frame). */
SFA_FUNC(08895FE0, b8ec_or_count_8814) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 0x092E1228u;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[18];
    c->r[18] = 0x092F0000u;
    c->r[16] = ARG(0);
    c->r[5] = c->r[17];
    *W(c->r[29] + 28) = c->r[31];
    c->r[18] -= 0x7800; c->r[31] = 0x08896010u; f_0882B8EC(c);
    if (c->r[2] != 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x08896020u; f_08896068(c);
    } else {
        ARG(0) = *W(c->r[18] + 20);
        c->r[5] = *W(c->r[18] + 136);
        c->r[6] = *W(c->r[18] + 144);
        ARG(0) += c->r[5];
        *W(c->r[18] + 20) = ARG(0);
        c->r[5] += c->r[6];
        *W(c->r[18] + 136) = c->r[5];
        if ((int32_t)ARG(0) <= 0) {
            ARG(0) = c->r[16]; c->r[31] = 0x0889604Cu; f_08896068(c);
            *B(c->r[17] + 81) = 0;
        }
    }
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (obj): step (+4) one up and its picture set (+148 cleared, +86 = 10, +9 = 3, +38 and +11..+15
 * cleared, +24 = 7), 0x088B53F4 and 0x088B544C, then +82, +34 and +32 cleared (0x20 frame). */
SFA_FUNC(088B4948, set_picture_a_53f4_544c_clear) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 4) + 1u;
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    ARG(0) = 0xA;
    *W(c->r[16] + 148) = 0;
    c->r[6] = 3;
    *H(c->r[16] + 86) = 0xA;
    c->r[5] = 0;
    *B(c->r[16] + 9) = 3;
    *H(c->r[16] + 38) = 0;
    for (int k = 15; k >= 12; k--) *B(c->r[16] + k) = 0;
    ARG(0) = 7;
    *B(c->r[16] + 11) = 0;
    *H(c->r[16] + 24) = 7;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x088B49A4u; f_088B53F4(c);
    ARG(0) = c->r[16]; c->r[31] = 0x088B49ACu; f_088B544C(c);
    *H(c->r[16] + 82) = 0;
    *H(c->r[16] + 34) = 0;
    *H(c->r[16] + 32) = 0;
    frame_s0_out(c);
}

/* (rec, k): entry k (20 bytes) filled with the eight half-words at 0x08A37C30, bit k set in its +72
 * and in the byte at 0x08B02E27, and the entry's +16, +17 = 1 and +18 cleared. */
SFA_FUNC(088B96B0, fill_entry_k_7c30) {
    c->r[9] = c->r[5] & 0xFF;
    c->r[8] = c->r[9] << 4;
    c->r[5] = c->r[9] << 2;
    c->r[8] += c->r[5];
    c->r[6] = 0x08A37C30u;
    c->r[5] = ARG(0) + c->r[8];
    c->r[7] = 0;
    do {
        c->r[10] = *H(c->r[6]);
        c->r[7] += 1;
        *H(c->r[5]) = (uint16_t)c->r[10];
        c->r[6] += 2;
        c->r[10] = (int32_t)c->r[7] < 8;
        c->r[5] += 2;
    } while (c->r[10] != 0);
    c->r[5] = (uint32_t)S8(ARG(0) + 72);
    c->r[6] = 1;
    c->r[7] = c->r[6] << (c->r[9] & 31);
    c->r[5] |= c->r[7];
    *B(ARG(0) + 72) = (uint8_t)c->r[5];
    c->r[5] = 0x08B02E24u;
    c->r[9] = (uint32_t)S8(c->r[5] + 3);
    ARG(0) += c->r[8];
    c->r[7] = c->r[9] | c->r[7];
    *B(c->r[5] + 3) = (uint8_t)c->r[7];
    *B(ARG(0) + 16) = 1;
    *B(ARG(0) + 17) = 1;
    *B(ARG(0) + 18) = 0;
}

/* The end of a routine with s0..s2 kept in a 0x30 frame (s0 a record, s1 a counter record, s2 a
 * picture): 0x0880A6CC (0x08A00194, 2, 0x60, 0xA0, 3) and (s2, 2, 0x88, 0xB0, 3); then s1's count at
 * +18 one down, and once below zero s1's +6 one up, +18 = 30, s0's +36 cleared and 0x0880AA74. */
SFA_FUNC(088D18DC, tail_two_a6cc_count_18) {
    ARG(0) = 0x08A00000u;
    c->r[5] = 2;
    c->r[6] = 0x60;
    c->r[7] = 0xA0;
    c->r[8] = 3;
    ARG(0) += 0x194; c->r[31] = 0x088D18F8u; f_0880A6CC(c);
    ARG(0) = c->r[18];
    c->r[5] = 2;
    c->r[6] = 0x88;
    c->r[7] = 0xB0;
    c->r[8] = 3; c->r[31] = 0x088D1910u; f_0880A6CC(c);
    ARG(0) = (uint32_t)S16(c->r[17] + 18) - 1;
    c->r[5] = ARG(0) << 16;
    *H(c->r[17] + 18) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = *H(c->r[17] + 6) + 1u;
        c->r[5] = 0x1E;
        *H(c->r[17] + 6) = (uint16_t)ARG(0);
        *H(c->r[17] + 18) = 0x1E;
        *B(c->r[16] + 36) = 0; c->r[31] = 0x088D1948u; f_0880AA74(c);
    }
    for (int k = 0; k < 3; k++) c->r[16 + k] = *W(c->r[29] + 32 + 4 * k);
    c->r[31] = *W(c->r[29] + 44);
    c->r[29] += 0x30;
}

void f_0880ABD4(Cpu *c);

/* (obj): while its +93 is clear, +4 one up, +6 and +8 cleared and 0x0880ABD4; else its frame (+20) one
 * up, wrapping 8 to 1, and 0x0880A6CC (0x08A001A4, 2, 0x18, 0x70, the frame) (0x30 frame). */
SFA_FUNC(088D1D48, frame_20_a6cc_1a4_or_abd4) {
    c->r[29] -= 0x30;
    c->r[5] = (uint32_t)S8(ARG(0) + 93);
    *W(c->r[29] + 32) = c->r[31];
    if (c->r[5] == 0) {
        c->r[5] = *H(ARG(0) + 4);
        *H(ARG(0) + 6) = 0;
        c->r[5] += 1;
        *H(ARG(0) + 4) = (uint16_t)c->r[5];
        *H(ARG(0) + 8) = 0; c->r[31] = 0x088D1D74u; f_0880ABD4(c);
    } else {
        c->r[5] = (uint32_t)S16(ARG(0) + 20);
        c->r[6] = 8;
        c->r[5] += 1;
        c->r[7] = c->r[5] << 16;
        *H(ARG(0) + 20) = (uint16_t)c->r[5];
        c->r[5] = (uint32_t)((int32_t)c->r[7] >> 16);
        int eight = c->r[5] == 8;
        c->r[5] = 1;
        if (eight) *H(ARG(0) + 20) = 1;
        c->r[8] = (uint32_t)S16(ARG(0) + 20) & 0xFF;
        ARG(0) = 0x08A001A4u;
        c->r[5] = 2;
        c->r[6] = 0x18;
        c->r[7] = 0x70; c->r[31] = 0x088D1DC0u; f_0880A6CC(c);
    }
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

/* (fighter): when bit 7 of its +75 is set, step 11 and 0x088616EC (fighter, 0x18); else, when its +76
 * and +77 are clear, its +290 one down and, while bit 7 of that is set, +7 one up and 0x088616EC
 * (fighter, 0x15), once it clears step 11 and 0x088616EC (fighter, 0x18); otherwise 0x08861848 (0x20
 * frame). */
SFA_FUNC(088FEBF4, by_75_or_count_290_16ec) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    int to_b = (int32_t)c->r[5] < 0;
    c->r[5] = 0xB;
    if (!to_b) {
        c->r[5] = (uint32_t)S8(ARG(0) + 76);
        c->r[6] = (uint32_t)S8(ARG(0) + 77);
        c->r[5] |= c->r[6];
        if (c->r[5] != 0) { c->r[31] = 0x088FEC60u; f_08861848(c); frame_out(c); return; }
        c->r[5] = *H(ARG(0) + 290) - 1u;
        *H(ARG(0) + 290) = (uint16_t)c->r[5];
        c->r[5] = *H(ARG(0) + 290) & 0x80;
        to_b = c->r[5] == 0;
        c->r[5] = 0xB;
        if (!to_b) {
            c->r[6] = *B(ARG(0) + 7);
            c->r[5] = 0x15;
            c->r[6] += 1;
            *B(ARG(0) + 7) = (uint8_t)c->r[6]; c->r[31] = 0x088FEC4Cu; f_088616EC(c);
            frame_out(c);
            return;
        }
    }
    *B(ARG(0) + 7) = 0xB;
    c->r[5] = 0x18; c->r[31] = 0x088FEC78u; f_088616EC(c);
    frame_out(c);
}

/* (fighter): +7 one up, then from the 16 bytes for its +194 at 0x08A538AC: +100 and +108 set, and +96
 * and +104 changed by the first two (negated facing left); then 0x08861848 (0x20 frame). */
SFA_FUNC(0890600C, up_add_speeds_by_194) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 7);
    c->r[6] = (uint32_t)S8(ARG(0) + 194);
    c->r[5] += 1;
    c->r[6] <<= 2;
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    c->r[5] = c->r[6] << 2;
    c->r[6] = 0x08A538ACu;
    c->r[7] = c->r[5] + c->r[6];
    c->r[6] = *W(c->r[7]);
    c->r[5] = *W(c->r[7] + 4);
    c->r[8] = *W(c->r[7] + 8);
    *W(ARG(0) + 100) = c->r[8];
    c->r[7] = *W(c->r[7] + 12);
    c->r[8] = *B(ARG(0) + 11);
    *W(c->r[29] + 16) = c->r[31];
    *W(ARG(0) + 108) = c->r[7];
    if (c->r[8] == 0) {
        c->r[6] = 0 - c->r[6];
        c->r[5] = 0 - c->r[5];
    }
    c->r[7] = *W(ARG(0) + 96);
    c->r[8] = *W(ARG(0) + 104);
    c->r[6] = c->r[7] + c->r[6];
    *W(ARG(0) + 96) = c->r[6];
    c->r[5] = c->r[8] + c->r[5];
    *W(ARG(0) + 104) = c->r[5]; c->r[31] = 0x0890607Cu; f_08861848(c);
    frame_out(c);
}

/* (fighter): its count at +822 one down (once below zero, +7 one up and it restarts at 0x28); x (+16)
 * 0x4000 on its way (+11), y (+20) 0x10000 more, then 0x08861848 (0x20 frame). */
SFA_FUNC(0890B0F8, count_822_drift) {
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
    *W(ARG(0) + 20) = c->r[5]; c->r[31] = 0x0890B168u; f_08861848(c);
    frame_out(c);
}

/* (obj): y (+20) by +100 and +100 by +108; once y (+22) is above its floor (+132), set there, +5 one
 * up, the byte at 0x092E124B 8 more and 0x0886E3CC (its owner (+88), 6, 4) (0x20 frame). */
SFA_FUNC(08913848, fall_to_floor_e3cc_6) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 20);
    c->r[7] = *W(ARG(0) + 100);
    c->r[6] = *W(ARG(0) + 88);
    c->r[5] += c->r[7];
    *W(ARG(0) + 20) = c->r[5];
    c->r[5] = *W(ARG(0) + 108);
    c->r[8] = (uint32_t)S16(ARG(0) + 22);
    c->r[7] += c->r[5];
    c->r[5] = (uint32_t)S16(ARG(0) + 132);
    *W(ARG(0) + 100) = c->r[7];
    c->r[7] = (int32_t)c->r[8] < (int32_t)c->r[5];
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[7] != 0) {
        c->r[7] = *B(ARG(0) + 5);
        *H(ARG(0) + 22) = (uint16_t)c->r[5];
        c->r[5] = c->r[7] + 1;
        *B(ARG(0) + 5) = (uint8_t)c->r[5];
        ARG(0) = 0x092E0000u;
        c->r[5] = ARG(0) + 0x1228;
        c->r[7] = (uint32_t)S8(c->r[5] + 35);
        ARG(0) = c->r[6];
        c->r[6] = c->r[7] + 8;
        *B(c->r[5] + 35) = (uint8_t)c->r[6];
        c->r[5] = 6;
        c->r[6] = 4; c->r[31] = 0x089138B8u; f_0886E3CC(c);
    }
    frame_out(c);
}

/* (fighter): its count at +828 one down (+262 cleared at zero); x (+16) by +96 its way (+11) and +96 by
 * +104, +7 one up once that is below zero; then 0x08861848 (0x20 frame). */
SFA_FUNC(089159C4, count_828_slow_slide) {
    c->r[29] -= 0x20;
    c->r[6] = ARG(0) + 0x334;
    c->r[7] = (uint32_t)S8(c->r[6] + 8) - 1;
    *B(c->r[6] + 8) = (uint8_t)c->r[7];
    c->r[6] = c->r[7] << 24;
    c->r[7] = (uint32_t)((int32_t)c->r[6] >> 24);
    c->r[6] = *W(ARG(0) + 16);
    c->r[5] = *W(ARG(0) + 96);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[7] == 0) *B(ARG(0) + 262) = 0;
    c->r[7] = *B(ARG(0) + 11);
    int right = c->r[7] != 0;
    c->r[7] = 0 - c->r[5];
    c->r[6] += right ? c->r[5] : c->r[7];
    c->r[7] = *W(ARG(0) + 104);
    *W(ARG(0) + 16) = c->r[6];
    c->r[5] += c->r[7];
    *W(ARG(0) + 96) = c->r[5];
    if ((int32_t)c->r[5] < 0) {
        c->r[5] = *B(ARG(0) + 7) + 1u;
        *B(ARG(0) + 7) = (uint8_t)c->r[5];
    }
    c->r[31] = 0x08915A34u; f_08861848(c);
    frame_out(c);
}
