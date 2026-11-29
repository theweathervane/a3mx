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

void f_08863114(Cpu *c); void f_0886CA2C(Cpu *c); void f_08861674(Cpu *c); void f_08837098(Cpu *c);
void f_0882196C(Cpu *c); void f_08821424(Cpu *c); void f_08821368(Cpu *c); void f_0896F498(Cpu *c);
void f_0886163C(Cpu *c); void f_0897B4FC(Cpu *c); void f_088219B0(Cpu *c); void f_088215C4(Cpu *c);

/* (fighter): +7 one up, +11 = +697, +235 = 1, 0x08863114 and 0x0886CA2C (fighter, +194); then the move
 * +194 * 2 by 0x08861674, one more when +373 is set or +386 is not 1 and the side's half at 0x08A7070C
 * is below +508, else when bit 0 of +290 is clear (s0, s1 kept, 0x20 frame). */
SFA_FUNC(089347E4, start_move_by_070c_290) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 1;
    *B(c->r[16] + 11) = (uint8_t)c->r[5];
    *B(c->r[16] + 235) = 1;
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x0893481Cu; f_08863114(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; c->r[31] = 0x08934828u; f_0886CA2C(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    c->r[6] = (uint32_t)S8(c->r[16] + 373);
    uint32_t move = (c->r[5] << 1) & 0xFFFF, ra;
    if (c->r[6] != 0 || (uint32_t)S8(c->r[16] + 386) != c->r[17]) {
        c->r[5] = (uint32_t)S16(c->r[5] * 2 + 0x08A7070Cu) & 0xFFFF;
        c->r[6] = (uint32_t)S16(c->r[16] + 508) & 0xFFFF;
        int strong = (int32_t)c->r[5] < (int32_t)c->r[6];
        if (strong) { move = (move + 1) & 0xFFFF; ra = 0x089348BCu; } else ra = 0x089348CCu;
    } else {
        c->r[6] = 0x08A70000u;
        if ((*H(c->r[16] + 290) & 1) == 0) { move = (move + 1) & 0xFFFF; ra = 0x08934868u; }
        else ra = 0x08934878u;
    }
    c->r[5] = move;
    ARG(0) = c->r[16]; c->r[31] = ra; f_08861674(c);
    tail_s0_s1(c);
}

/* (fighter): +7 one up, 0x0886CA2C (fighter, 9) and 0x08837098; +262 = 1, the up speed half +100 the
 * side's half at 0x08A84270 and +108 = 0x40, +96 = 0x80000 (no drag), +0x53 = -1 and +696 cleared; then
 * the move for +236 from the halves at 0x08A84276 (0x08A8427E with +386 negative) plus the side (s0
 * kept, 0x20 frame). */
SFA_FUNC(08958EF0, start_by_236_4276) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 9; c->r[31] = 0x08958F14u; f_0886CA2C(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08958F1Cu; f_08837098(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    *B(c->r[16] + 262) = 1;
    ARG(0) = (uint32_t)S16(ARG(0) * 2 + 0x08A84270u);
    c->r[5] = c->r[16] + 0x64;
    *H(c->r[5]) = (uint16_t)ARG(0);
    ARG(0) = 0x40;
    c->r[5] = c->r[16] + 0x6C;
    *H(c->r[5]) = 0x40;
    *W(c->r[16] + 96) = 0x80000;
    *W(c->r[16] + 104) = 0;
    c->r[5] = 0xFFFFFFFFu;
    *B(c->r[16] + 0x53) = 0xFF;
    c->r[6] = (uint32_t)S8(c->r[16] + 386);
    *B(c->r[16] + 696) = 0;
    ARG(0) = (uint32_t)S8(c->r[16] + 236) * 2;
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    uint32_t list = (int32_t)c->r[6] < 0 ? 0x08A8427Eu : 0x08A84276u;
    c->r[6] = *H(ARG(0) + list);
    c->r[5] = (c->r[6] + c->r[5]) & 0xFFFF;
    ARG(0) = c->r[16]; c->r[31] = list == 0x08A8427Eu ? 0x08958FA4u : 0x08958FCCu; f_088616EC(c);
    frame_s0_out(c);
}

/* Two copies: the object (a0): one step on (+4) with +9 = 1 and its owner's (+88) +14, +24, floor +132, +12, +13 and +11, at
 * its x dx ahead and 0x57 below, speed (vx, 0) with up 0x10000 and -0x4000 pull, +337 (+86) and
 * +164; then 0x0882196C (obj, the word) and 0x08821424 (s0 kept, 0x20 frame). */
static void place_by_owner_46_57_at(Cpu *c, uint32_t dx, uint32_t vx, uint32_t word, const uint32_t *b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *W(c->r[16] + 88);
    *B(c->r[16] + 4) = (uint8_t)(*B(c->r[16] + 4) + 1);
    *B(c->r[16] + 9) = 1;
    *B(c->r[16] + 14) = *B(c->r[5] + 14);
    *H(c->r[16] + 24) = *H(c->r[5] + 24);
    *H(c->r[16] + 132) = *H(c->r[5] + 132);
    *B(c->r[16] + 12) = *B(c->r[5] + 12);
    *B(c->r[16] + 13) = *B(c->r[5] + 13);
    *B(c->r[16] + 11) = *B(c->r[5] + 11);
    c->r[6] = *B(c->r[16] + 11);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = (uint32_t)S16(c->r[5] + 18);
    *H(c->r[16] + 18) = (uint16_t)(c->r[6] != 0 ? ARG(0) + dx : ARG(0) - dx);
    *H(c->r[16] + 22) = (uint16_t)((uint32_t)S16(c->r[5] + 22) + 0x57);
    *W(c->r[16] + 96) = vx;
    *W(c->r[16] + 104) = 0;
    c->r[6] = 0xFFFFC000u;
    *W(c->r[16] + 100) = 0x10000;
    *W(c->r[16] + 108) = 0xFFFFC000u;
    *H(c->r[16] + 86) = (uint16_t)S8(c->r[5] + 337);
    ARG(0) = *W(c->r[5] + 164);
    *W(c->r[16] + 164) = ARG(0);
    c->r[5] = *W(word);
    ARG(0) = c->r[16]; c->r[31] = b[0]; f_0882196C(c);
    ARG(0) = c->r[16]; c->r[31] = b[1]; f_08821424(c);
    frame_s0_out(c);
}

/* (fighter): +7 = 7, +73 = 1, +656 = 0x1E, the start x kept in +104; x moved by a pick from the words at
 * 0x08A8DD58 by the low bits of 0x08821368, y 0xD8 below the floor +132, +0x53 = 0x28, 0x0896F498, the
 * shake (+35 of 0x092E1228 = 0x20), +1 = 1 and 0x0886163C (fighter, 0x41 when it moved its way, else
 * 0x42) (s0, s1 kept, 0x20 frame). */
SFA_FUNC(0896B20C, warp_by_dd58_41_42) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *B(c->r[16] + 7) = 7;
    c->r[5] = 1;
    *B(c->r[16] + 73) = 1;
    ARG(0) = 0x1E;
    c->r[5] = *W(c->r[16] + 16);
    *B(c->r[16] + 656) = 0x1E;
    *W(c->r[16] + 104) = c->r[5];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = (uint32_t)S16(c->r[16] + 18); c->r[31] = 0x0896B248u; f_08821368(c);
    ARG(0) = *W(((c->r[2] & 0xF) << 2) + 0x08A8DD58u);
    c->r[5] = (uint32_t)S16(c->r[16] + 132);
    *H(c->r[16] + 18) = (uint16_t)(c->r[17] + ARG(0));
    *H(c->r[16] + 22) = (uint16_t)(c->r[5] + 0xD8);
    c->r[5] = 0x28;
    *B(c->r[16] + 0x53) = 0x28;
    ARG(0) = c->r[16]; c->r[31] = 0x0896B28Cu; f_0896F498(c);
    *B(0x092E1228u + 35) = 0x20;
    c->r[6] = *B(c->r[16] + 11);
    c->r[5] = *W(c->r[16] + 16);
    ARG(0) = *W(c->r[16] + 104);
    c->r[5] = c->r[6] != 0 ? ARG(0) - c->r[5] : c->r[5] - ARG(0);
    ARG(0) = 1;
    *B(c->r[16] + 1) = 1;
    int fwd = (int32_t)c->r[5] >= 0;
    ARG(0) = c->r[16];
    c->r[5] = fwd ? 0x41 : 0x42; c->r[31] = fwd ? 0x0896B2E4u : 0x0896B2D0u; f_0886163C(c);
    tail_s0_s1(c);
}

/* (fighter): +7 one up, +11 = +697, +235 = 1, 0x08863114, 0x0886CA2C (fighter, +194) and +696 cleared;
 * on the ground the triple (3, 0x57, 0) into 0x08B03FA8 and to 0x0897B4FC with the move base 0x23, in the
 * air (+696 = 1) (0xC, 0x3D, 0) and 0x26; then the move base + side by 0x08861674 (s0..s2 kept, 0x20
 * frame). */
SFA_FUNC(0897B3F4, start_triple_3fa8_by_192) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
    *W(c->r[29] + 24) = c->r[18];
    c->r[18] = 1;
    *B(c->r[16] + 11) = (uint8_t)c->r[5];
    *B(c->r[16] + 235) = 1;
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 28) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x0897B430u; f_08863114(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; c->r[31] = 0x0897B43Cu; f_0886CA2C(c);
    *B(c->r[16] + 696) = 0;
    c->r[7] = (uint32_t)S8(c->r[16] + 192);
    c->r[17] = 0x23;
    if (c->r[7] != 0) {
        *B(c->r[16] + 696) = 1;
        c->r[17] = 0x26;
        c->r[7] = 0xC;
        c->r[8] = 0x3D;
    } else {
        c->r[7] = 3;
        c->r[8] = 0x57;
    }
    *W(0x08B03FA8u) = c->r[7];
    *W(0x08B03FACu) = c->r[8];
    *W(0x08B03FB0u) = 0;
    c->r[5] = c->r[7];
    c->r[6] = c->r[8];
    c->r[7] = 0;
    ARG(0) = c->r[16]; c->r[31] = 0x0897B4B4u; f_0897B4FC(c);
    c->r[5] = (c->r[17] + (uint32_t)S8(c->r[16] + 194)) & 0xFFFF;
    ARG(0) = c->r[16]; c->r[31] = 0x0897B4C8u; f_08861674(c);
    for (int k = 0; k < 3; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* Two copies: the object (a0): at step 0 0x088219B0 and on +77 the next step with +13 one down; at step 1 once bit 7 of +75 is
 * set step 2 with +82 = 1 and +78 cleared, and 0x088219B0; at step 2 every +82 frames its +78 (mod 32)
 * moves y by the word for it in the table, and 0x088219B0; then 0x088215C4 (s0 kept, 0x20 frame). */
static void bob_by_table_at(Cpu *c, uint32_t table, const uint32_t *b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 5);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 1;
    if (ARG(0) == 0) {
        ARG(0) = c->r[16]; c->r[31] = b[0]; f_088219B0(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 77);
        if (ARG(0) != 0) {
            c->r[5] = *B(c->r[16] + 13);
            *B(c->r[16] + 5) = (uint8_t)(*B(c->r[16] + 5) + 1);
            ARG(0) = c->r[5] - 1;
            *B(c->r[16] + 13) = (uint8_t)ARG(0);
        }
    } else if (ARG(0) == c->r[5]) {
        c->r[6] = (uint32_t)S8(c->r[16] + 75);
        ARG(0) += 1;
        if ((int32_t)c->r[6] < 0) {
            *B(c->r[16] + 5) = (uint8_t)ARG(0);
            *H(c->r[16] + 82) = 1;
            *B(c->r[16] + 78) = 0;
        }
        ARG(0) = c->r[16]; c->r[31] = b[1]; f_088219B0(c);
    } else {
        c->r[6] = 2;
        if (ARG(0) == c->r[6]) {
            ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
            c->r[6] = ARG(0) << 16;
            *H(c->r[16] + 82) = (uint16_t)ARG(0);
            ARG(0) = (uint32_t)((int32_t)c->r[6] >> 16);
            if ((int32_t)ARG(0) < 0) {
                ARG(0) = (uint32_t)S8(c->r[16] + 78);
                *H(c->r[16] + 82) = 1;
                ARG(0) = (ARG(0) + 1) & 0x1F;
                *B(c->r[16] + 78) = (uint8_t)ARG(0);
                c->r[6] = table;
                c->r[5] = *W(c->r[16] + 20);
                ARG(0) = *W(((uint32_t)S8(c->r[16] + 78) << 2) + c->r[6]);
                ARG(0) = c->r[5] + ARG(0);
                *W(c->r[16] + 20) = ARG(0);
            }
            ARG(0) = c->r[16]; c->r[31] = b[2]; f_088219B0(c);
        }
    }
    ARG(0) = c->r[16]; c->r[31] = b[3]; f_088215C4(c);
    frame_s0_out(c);
}

void f_088D3EB8(Cpu *c); void f_088D3DD8(Cpu *c); void f_088D3BEC(Cpu *c); void f_0886A6D4(Cpu *c);
void f_08821330(Cpu *c);

/* (obj): the bob with the words at 0x08A96990. */
SFA_FUNC(08993518, bob_by_6990) {
    static const uint32_t b[4] = { 0x0899353Cu, 0x0899358Cu, 0x089935F8u, 0x08993600u };
    bob_by_table_at(c, 0x08A96990u, b);
}

/* (obj): the bob with the words at 0x08A98BB0. */
SFA_FUNC(089998C4, bob_by_8bb0) {
    static const uint32_t b[4] = { 0x089998E8u, 0x08999938u, 0x089999A4u, 0x089999ACu };
    bob_by_table_at(c, 0x08A98BB0u, b);
}

/* (obj): placed by its owner with the word at 0x08A8353C. */
SFA_FUNC(0895A9C4, place_by_owner_46_57) {
    static const uint32_t b[2] = { 0x0895AA90u, 0x0895AA98u };
    place_by_owner_46_57_at(c, 0x46, 0x10000, 0x08A8353Cu, b);
}

/* (obj): placed by its owner with the word at 0x08AA2F24. */
SFA_FUNC(089B2D0C, place_by_owner_46_57_2f24) {
    static const uint32_t b[2] = { 0x089B2DD8u, 0x089B2DE0u };
    place_by_owner_46_57_at(c, 0x46, 0x10000, 0x08AA2F24u, b);
}

/* Two copies: the fighter (a0): with +75 positive (or bit 7 clear) 0x08861848; else with 0x0886A6D4
 * (fighter, n0, or n1 with +193 set) failing +7 one up and the fail move; else +7 = 3, it faces away from the 0x08821330 object when beyond its
 * x + 0xC0 (with +373 set) or by bits 0..1 of +362 (bit 1 set faces left), and the move m0 (m1 with +193
 * set) (s0 kept, 0x20 frame). */
static void special_face_two_moves_at(Cpu *c, int bit7, uint32_t n0, uint32_t n1, uint32_t fail,
                                        uint32_t m0, uint32_t m1, const uint32_t *b) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (bit7 ? (c->r[5] & 0x80) == 0 : (int32_t)c->r[5] > 0) {
        ARG(0) = c->r[16]; c->r[31] = b[0]; f_08861848(c);
        frame_s0_out(c);
        return;
    }
    c->r[5] = S8(c->r[16] + 193) != 0 ? n1 : n0;
    ARG(0) = c->r[16]; c->r[31] = b[1]; f_0886A6D4(c);
    if (c->r[2] == 0) {
        c->r[5] = *B(c->r[16] + 7) + 1;
        ARG(0) = c->r[16];
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = fail; c->r[31] = b[2]; f_088616EC(c);
        frame_s0_out(c);
        return;
    }
    c->r[5] = (uint32_t)S8(c->r[16] + 373);
    *B(c->r[16] + 7) = 3;
    if (c->r[5] != 0) {
        ARG(0) = c->r[16]; c->r[31] = b[3]; f_08821330(c);
        c->r[5] = (uint32_t)S16(c->r[16] + 18);
        ARG(0) = (int32_t)((uint32_t)S16(c->r[2] + 18) + 0xC0) < (int32_t)c->r[5];
        c->r[5] = (uint32_t)S8(c->r[16] + 193);
        if (ARG(0) != 0) { ARG(0) = 1; *B(c->r[16] + 11) = 1; }
        else *B(c->r[16] + 11) = 0;
    } else {
        ARG(0) = *H(c->r[16] + 362);
        c->r[6] = ARG(0) & 3;
        c->r[5] = (uint32_t)S8(c->r[16] + 193);
        if (c->r[6] != 0) {
            int left = (ARG(0) & 2) != 0;
            ARG(0) = 1;
            *B(c->r[16] + 11) = left ? 1 : 0;
        }
    }
    int air = c->r[5] != 0;
    ARG(0) = c->r[16];
    c->r[5] = air ? m1 : m0; c->r[31] = air ? b[4] : b[5]; f_088616EC(c);
    frame_s0_out(c);
}

/* (fighter): the same as 0x088F6F9C: +192 = 2, +7 = 3, +235 = 1, 0x08863A50 and 0x0886CA2C (fighter,
 * +194); over 0x50 above the floor, rising (+78 positive), +193 set, side 1 and bit 2 of +290 restart at
 * step 1.0.5.0 with the move 0x21; else the move side + 0x12 (0x18 with +78 set), 3 more with +193 set,
 * by 0x08861674 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(089AA3A0, start_air_12_18_or_21_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 2;
    c->r[5] = 3;
    *B(c->r[16] + 192) = 2;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 1;
    *B(c->r[16] + 7) = 3;
    *B(c->r[16] + 235) = 1;
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x089AA3D4u; f_08863A50(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; c->r[31] = 0x089AA3E0u; f_0886CA2C(c);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    ARG(0) = (uint32_t)S16(c->r[16] + 132) + 0x50;
    c->r[7] = (int32_t)ARG(0) < (int32_t)c->r[5];
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    c->r[6] = (uint32_t)S8(c->r[16] + 78);
    ARG(0) = (uint32_t)S8(c->r[16] + 193);
    int special = c->r[7] != 0 && (int32_t)c->r[6] > 0 && ARG(0) != 0 && c->r[5] == c->r[17];
    if (special) { c->r[7] = *H(c->r[16] + 290) & 4; special = c->r[7] != 0; }
    if (special) {
        *B(c->r[16] + 4) = 1;
        *B(c->r[16] + 5) = 0;
        *B(c->r[16] + 6) = 5;
        *B(c->r[16] + 7) = 0;
        ARG(0) = c->r[16];
        c->r[5] = 0x21; c->r[31] = 0x089AA44Cu; f_08861674(c);
        tail_s0_s1(c);
        return;
    }
    c->r[7] = c->r[6];
    c->r[6] = c->r[7] != 0 ? 0x18 : 0x12;
    c->r[7] = ARG(0);
    ARG(0) = c->r[7] != 0 ? c->r[6] + 3 : c->r[6];
    c->r[5] = (ARG(0) + c->r[5]) & 0xFFFF;
    ARG(0) = c->r[16]; c->r[31] = 0x089AA484u; f_08861674(c);
    tail_s0_s1(c);
}

/* (fighter): until bit 7 of +75 is set 0x08861848; then with 0x0886A6D4 (fighter, 0x34, or 0x35 with
 * +193 set) failing +7 = 3 and the move 0x2E; else +7 one up, it faces away from the 0x08821330 object
 * when beyond its x + 0xC0 (with +373 set) or by bits 0..1 of +362 (bit 1 clear faces right), and the
 * move 0x1A (0x1B with +193 set) (s0 kept, 0x20 frame). */
SFA_FUNC(089B6FE0, special_34_35_face_1a_1b) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] >= 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x089B7000u; f_08861848(c);
        frame_s0_out(c);
        return;
    }
    c->r[5] = S8(c->r[16] + 193) != 0 ? 0x35 : 0x34;
    ARG(0) = c->r[16]; c->r[31] = 0x089B7024u; f_0886A6D4(c);
    if (c->r[2] == 0) {
        *B(c->r[16] + 7) = 3;
        ARG(0) = c->r[16];
        c->r[5] = 0x2E; c->r[31] = 0x089B703Cu; f_088616EC(c);
        frame_s0_out(c);
        return;
    }
    ARG(0) = *B(c->r[16] + 7) + 1;
    c->r[5] = (uint32_t)S8(c->r[16] + 373);
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x089B7060u; f_08821330(c);
        c->r[5] = (uint32_t)S16(c->r[16] + 18);
        ARG(0) = (int32_t)((uint32_t)S16(c->r[2] + 18) + 0xC0) < (int32_t)c->r[5];
        c->r[5] = (uint32_t)S8(c->r[16] + 193);
        if (ARG(0) != 0) { ARG(0) = 1; *B(c->r[16] + 11) = 1; }
        else *B(c->r[16] + 11) = 0;
    } else {
        ARG(0) = *H(c->r[16] + 362);
        c->r[6] = ARG(0) & 3;
        c->r[5] = (uint32_t)S8(c->r[16] + 193);
        if (c->r[6] != 0) {
            int right = (ARG(0) & 2) == 0;
            ARG(0) = 1;
            *B(c->r[16] + 11) = right ? 1 : 0;
        }
    }
    int air = c->r[5] != 0;
    ARG(0) = c->r[16];
    c->r[5] = air ? 0x1B : 0x1A; c->r[31] = air ? 0x089B70D8u : 0x089B70C8u; f_088616EC(c);
    frame_s0_out(c);
}

/* (obj): with no shake (+37 and +78 of 0x092E1228 clear) and 0x088D3EB8 not ending it, 0x088D3DD8, a move
 * by its speed while +77 is clear and 0x088D3BEC; when that fails +1 cleared and +4 one up, else its
 * count +141 one down and, once spent or below its owner's (+88) floor +132, +4 one up; then 0x08821424
 * (s0, s1 kept, 0x20 frame). */
SFA_FUNC(089B8064, count_141_or_floor) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 0x092E1228u;
    c->r[5] = (uint32_t)S8(ARG(0) + 37);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 88);
    int shake = c->r[5] != 0;
    if (!shake) { ARG(0) = (uint32_t)S8(ARG(0) + 78); shake = ARG(0) != 0; }
    if (!shake) {
        ARG(0) = c->r[16]; c->r[31] = 0x089B80A0u; f_088D3EB8(c);
        if (c->r[2] != 0) { tail_s0_s1(c); return; }
        ARG(0) = c->r[16]; c->r[31] = 0x089B80B0u; f_088D3DD8(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 77);
        if (ARG(0) == 0) {
            ARG(0) = *W(c->r[16] + 16);
            c->r[5] = *W(c->r[16] + 96);
            c->r[6] = *W(c->r[16] + 20);
            ARG(0) += c->r[5];
            c->r[5] = *W(c->r[16] + 100);
            *W(c->r[16] + 16) = ARG(0);
            ARG(0) = c->r[6] + c->r[5];
            *W(c->r[16] + 20) = ARG(0);
        }
        ARG(0) = c->r[16]; c->r[31] = 0x089B80E4u; f_088D3BEC(c);
        ARG(0) = c->r[16] + 2;
        if (c->r[2] == 0) {
            *B(c->r[16] + 1) = 0;
            ARG(0) = *B(c->r[16] + 4) + 1;
            *B(c->r[16] + 4) = (uint8_t)ARG(0);
        } else {
            c->r[5] = (uint32_t)S8(ARG(0) + 139);
            c->r[6] = c->r[5] - 1;
            c->r[5] &= 0xFF;
            *B(ARG(0) + 139) = (uint8_t)c->r[6];
            int up = (int32_t)c->r[5] <= 0;
            if (!up) {
                ARG(0) = (uint32_t)S16(c->r[16] + 22);
                c->r[5] = (uint32_t)S16(c->r[17] + 132);
                ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
                up = ARG(0) != 0;
            }
            if (up) {
                ARG(0) = *B(c->r[16] + 4) + 1;
                *B(c->r[16] + 4) = (uint8_t)ARG(0);
            }
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089B814Cu; f_08821424(c);
    tail_s0_s1(c);
}

void f_08822EAC(Cpu *c); void f_0881D8A8(Cpu *c); void f_0881E058(Cpu *c); void f_0881E148(Cpu *c);
void f_08855D80(Cpu *c); void f_08823338(Cpu *c); void f_0881CE4C(Cpu *c); void f_088D2B54(Cpu *c);

/* Three copies: a new object 0x08822EAC (0x50, n) with the object's (a0) +11, +116, +24, +9, +13, +118,
 * +136, +86 and +148 and +12 = -1, at the position pair for its +0x52 in the table plus a random 0..31
 * each way by 0x08821368 (s0..s2 kept, 0x20 frame). */
static void spawn_50_jitter_at(Cpu *c, uint32_t n, uint32_t table, const uint32_t *b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 0x50;
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[31];
    c->r[5] = n; c->r[31] = b[0]; f_08822EAC(c);
    c->r[17] = c->r[2];
    if (c->r[17] != 0) {
        *B(c->r[17] + 11) = *B(c->r[16] + 11);
        *B(c->r[17] + 116) = *B(c->r[16] + 116);
        c->r[5] = c->r[16] + 0x52;
        *H(c->r[17] + 24) = *H(c->r[16] + 24);
        *B(c->r[17] + 9) = *B(c->r[16] + 9);
        *B(c->r[17] + 13) = *B(c->r[16] + 13);
        ARG(0) = (uint32_t)S8(c->r[5]) << 2;
        c->r[5] = table;
        c->r[18] = ARG(0) + c->r[5]; c->r[31] = b[1]; f_08821368(c);
        c->r[5] = c->r[2] & 0x1F;
        ARG(0) = c->r[5] + (uint32_t)S16(c->r[18]);
        c->r[18] += 2;
        *H(c->r[17] + 18) = (uint16_t)ARG(0); c->r[31] = b[2]; f_08821368(c);
        c->r[5] = c->r[2] & 0x1F;
        ARG(0) = c->r[5] + (uint32_t)S16(c->r[18]);
        *H(c->r[17] + 22) = (uint16_t)ARG(0);
        *B(c->r[17] + 118) = *B(c->r[16] + 118);
        c->r[5] = 0xFFFFFFFFu;
        ARG(0) = (uint32_t)S8(c->r[16] + 136);
        *B(c->r[17] + 12) = 0xFF;
        *B(c->r[17] + 136) = (uint8_t)ARG(0);
        *H(c->r[17] + 86) = *H(c->r[16] + 86);
        ARG(0) = *W(c->r[16] + 148);
        *W(c->r[17] + 148) = ARG(0);
    }
    for (int k = 0; k < 3; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (obj): a jittered 0x50 object of kind 7 from 0x08AB6CA0. */
SFA_FUNC(089DD4E0, spawn_50_jitter_7) {
    static const uint32_t b[3] = { 0x089DD504u, 0x089DD560u, 0x089DD578u };
    spawn_50_jitter_at(c, 7, 0x08AB6CA0u, b);
}

/* (obj): a jittered 0x50 object of kind 0xB from 0x08AB6CC0. */
SFA_FUNC(089DD690, spawn_50_jitter_b) {
    static const uint32_t b[3] = { 0x089DD6B4u, 0x089DD710u, 0x089DD728u };
    spawn_50_jitter_at(c, 0xB, 0x08AB6CC0u, b);
}

/* (obj): a jittered 0x50 object of kind 0x15 from 0x08AB6D00. */
SFA_FUNC(089DD778, spawn_50_jitter_15) {
    static const uint32_t b[3] = { 0x089DD79Cu, 0x089DD7F8u, 0x089DD810u };
    spawn_50_jitter_at(c, 0x15, 0x08AB6D00u, b);
}

/* (tail, s0 the stage, s1 the round, s2 and s3 inputs, a0 the state): at state 0x1D 0x0881D8A8; at 0x20
 * with no shake the scroll +80 moves on 3 (wrapping at 0x200); then as the tail 0x0881DE34: 0x0881E058
 * (stage, s3), 0x0881E148 (stage, s2), the position and saved copy from +32 / +36 and the layer
 * 0x092E8940; then the caller's s0..s3 and ra back and its 0x30 frame gone. */
SFA_FUNC(0881DE18, stage_scroll_tail_1d) {
    c->r[5] = 0x1D;
    int st1d = ARG(0) == c->r[5];
    c->r[5] = 0x20;
    if (st1d) {
        ARG(0) = c->r[16]; c->r[31] = 0x0881DE2Cu; f_0881D8A8(c);
        ARG(0) = c->r[16];
    } else {
        int st = ARG(0) == c->r[5];
        ARG(0) = c->r[16];
        if (st) {
            ARG(0) = (uint32_t)S8(c->r[17] + 37);
            c->r[5] = (uint32_t)S8(c->r[17] + 52);
            ARG(0) |= c->r[5];
            int shake = ARG(0) != 0;
            ARG(0) = c->r[16];
            if (!shake) {
                ARG(0) = *W(c->r[16] + 80) + 0x30000;
                *W(c->r[16] + 80) = ARG(0);
                c->r[5] = 0x1FF0000;
                ARG(0) &= c->r[5];
                *W(c->r[16] + 80) = ARG(0);
                ARG(0) = c->r[16];
            }
        }
    }
    c->r[5] = c->r[19]; c->r[31] = 0x0881DE7Cu; f_0881E058(c);
    ARG(0) = c->r[16];
    c->r[5] = c->r[18]; c->r[31] = 0x0881DE88u; f_0881E148(c);
    ARG(0) = *W(c->r[16] + 32);
    c->r[5] = *W(c->r[16] + 36);
    c->r[6] = (uint32_t)S16(c->r[16] + 34);
    c->r[7] = (uint32_t)S16(c->r[16] + 88);
    *W(c->r[16] + 16) = ARG(0);
    *W(c->r[16] + 20) = c->r[5];
    c->r[5] = 0x092E8940u;
    *W(c->r[5] + 16) = (c->r[6] + c->r[7]) << 16;
    *H(c->r[16] + 16) = *H(c->r[16] + 32);
    c->r[6] = (uint32_t)S16(c->r[16] + 38);
    ARG(0) = (uint32_t)S16(c->r[17] + 74);
    c->r[7] = (uint32_t)S16(c->r[16] + 90);
    ARG(0) = (0 - (c->r[6] - ARG(0) + c->r[7])) << 16;
    *W(c->r[5] + 96) = ARG(0);
    ARG(0) = *H(c->r[16] + 36);
    c->r[6] = *W(c->r[16] + 32);
    *H(c->r[16] + 20) = (uint16_t)ARG(0);
    c->r[5] = *W(c->r[16] + 36);
    *W(c->r[16] + 40) = c->r[6];
    *W(c->r[16] + 44) = c->r[5];
    for (int k = 0; k < 4; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

/* (obj): 0x08855D80 (obj, 5, -0x90, 0x78), one step on (+4) with +148 and +164 = 1, +86 = 6 and +73 =
 * 4; the window halves at 0x08A1674E (from 0x08A16EF8 by the low bits of +3 of 0x095179D8) and four more
 * six bytes apart from 0x08A16EF0; then 0x0882196C (obj, the word +16 of 0x08A16B0C) (s0, s1 kept, 0x20
 * frame). */
SFA_FUNC(08856820, window_rows_6ef0) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    c->r[16] = ARG(0);
    c->r[17] = 0;
    c->r[5] = 5;
    c->r[6] = 0xFFFFFF70u;
    *W(c->r[29] + 24) = c->r[31];
    c->r[7] = 0x78; c->r[31] = 0x08856848u; f_08855D80(c);
    *B(c->r[16] + 4) = (uint8_t)(*B(c->r[16] + 4) + 1);
    c->r[5] = 1;
    *W(c->r[16] + 148) = 1;
    *H(c->r[16] + 86) = 6;
    *W(c->r[16] + 164) = 1;
    ARG(0) = 4;
    *B(c->r[16] + 73) = 4;
    ARG(0) = (*B(0x095179D8u + 3) & 0xF) * 2 + 0x08A16EF8u;
    c->r[5] = 0x08A166D8u;
    ARG(0) = (uint32_t)S16(ARG(0));
    c->r[6] = c->r[5] + 0x72;
    *H(c->r[6] + 4) = (uint16_t)ARG(0);
    c->r[5] = c->r[6] + 6;
    c->r[6] = c->r[5];
    ARG(0) = 0x08A16EF0u;
    do {
        c->r[7] = (uint32_t)S16(c->r[17] * 2 + ARG(0));
        c->r[17] += 1;
        *H(c->r[5] + 4) = (uint16_t)c->r[7];
        c->r[5] = c->r[6] + 6;
        c->r[17] &= 0xFFFF;
        c->r[7] = (int32_t)c->r[17] < 4;
        c->r[6] = c->r[5];
    } while (c->r[7] != 0);
    c->r[5] = *W(0x08A16B0Cu + 16);
    ARG(0) = c->r[16]; c->r[31] = 0x088568F4u; f_0882196C(c);
    tail_s0_s1(c);
}

/* (no arguments): the 27 bytes from 0x08E75912 and two at 0x08B02E2A cleared, the first set to 1; the
 * object 0xF for each of the four slots while +0x76F9 of 0x09510000 is at least 4 (0x08823338 (0xF, n)),
 * then the objects 6.0x10..0x14 and 6.0x19, and with all of them 0x0881CE4C (0, 1) and 0x088D2B54 (s0, s1
 * kept, 0x20 frame). */
SFA_FUNC(088BEFE4, reset_menu_spawn_3338) {
    c->r[29] -= 0x20;
    ARG(0) = 0x08E75912u;
    *W(c->r[29] + 16) = c->r[16];
    c->r[5] = ARG(0);
    c->r[16] = 0;
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    do {
        *B(c->r[5]) = 0;
        c->r[16] += 1;
        c->r[6] = c->r[16] < 0x1Bu;
        c->r[5] += 1;
    } while (c->r[6] != 0);
    c->r[5] = 0x08B02E2Au;
    c->r[16] = 0;
    do {
        *B(c->r[5]) = 0;
        c->r[16] += 1;
        c->r[6] = c->r[16] < 2u;
        c->r[5] += 1;
    } while (c->r[6] != 0);
    c->r[5] = (uint32_t)S8(ARG(0)) + 1;
    c->r[16] = 0;
    *B(ARG(0)) = (uint8_t)c->r[5];
    c->r[17] = 0x09510000u;
    do {
        ARG(0) = (uint32_t)S8(c->r[17] + 30457);
        ARG(0) = (int32_t)ARG(0) < 4;
        c->r[5] = c->r[16] & 0xFF;
        if (ARG(0) == 0) { ARG(0) = 0xF; c->r[31] = 0x088BF068u; f_08823338(c); }
        c->r[16] += 1;
        ARG(0) = (int32_t)c->r[16] < 4;
        int more = ARG(0) != 0;
        ARG(0) = 6;
        if (!more) break;
    } while (1);
    static const uint32_t kinds[6] = { 0x10, 0x11, 0x12, 0x13, 0x14, 0x19 };
    static const uint32_t ras[6] = { 0x088BF080u, 0x088BF090u, 0x088BF0A0u, 0x088BF0B0u, 0x088BF0C0u, 0x088BF0D0u };
    for (int k = 0; k < 6; k++) {
        c->r[5] = kinds[k]; c->r[31] = ras[k]; f_08823338(c);
        int none = c->r[2] == 0;
        ARG(0) = k < 5 ? 6 : 0;
        if (none) { tail_s0_s1(c); return; }
    }
    c->r[5] = 1; c->r[31] = 0x088BF0E0u; f_0881CE4C(c);
    c->r[31] = 0x088BF0E8u; f_088D2B54(c);
    tail_s0_s1(c);
}

void f_0880AEA8(Cpu *c); void f_088231C8(Cpu *c); void f_0880A6CC(Cpu *c); void f_088EB790(Cpu *c);
void f_089049E4(Cpu *c);

/* (panel): +1 cleared; at screen state 2 (+6 of 0x08E75910, with +4 set) and its slot's (the 0x354-byte
 * slots at 0x09524AF0 by +78) +0 set +1 = 1, the box 0x78 left of and 9 below its owner (+88), +84 = 0x2B
 * plus the slot's +1 byte of 0x08ACCC0C, and the slot's 32-byte name at 0x08ACC480 by 0x0880AEA8 (2, it,
 * 0, +78 + 4, 1); with +4 of 0x08E75910 clear 0x088231C8 (s0, s1 kept, 0x30 frame). */
SFA_FUNC(088CE710, panel_slot_name_4af0) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 32) = c->r[16];
    c->r[16] = ARG(0);
    c->r[6] = (uint32_t)S8(c->r[16] + 78);
    ARG(0) = 0x354;
    { int64_t m = (int64_t)(int32_t)c->r[6] * (int32_t)ARG(0); c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32); }
    *W(c->r[29] + 36) = c->r[17];
    c->r[7] = *W(c->r[16] + 88);
    c->r[17] = 0x08E75910u;
    c->r[5] = 0x09524AF0u;
    *B(c->r[16] + 1) = 0;
    ARG(0) = c->lo;
    c->r[8] = *H(c->r[17] + 6);
    c->r[5] = ARG(0) + c->r[5];
    c->r[9] = 2;
    *W(c->r[29] + 40) = c->r[31];
    ARG(0) = *H(c->r[17] + 4);
    if (c->r[8] == c->r[9] && ARG(0) != 0) {
        c->r[8] = (uint32_t)S8(c->r[5]);
        if (c->r[8] != 0) {
            *B(c->r[16] + 1) = 1;
            *H(c->r[16] + 18) = (uint16_t)((uint32_t)S16(c->r[7] + 18) - 0x78);
            ARG(0) = (uint32_t)S16(c->r[7] + 22) + 9;
            c->r[7] = 0x08ACCC0Cu;
            *H(c->r[16] + 22) = (uint16_t)ARG(0);
            ARG(0) = *B((uint32_t)S8(c->r[5] + 1) + c->r[7]) + 0x2B;
            *H(c->r[16] + 84) = (uint16_t)ARG(0);
            ARG(0) = (uint32_t)S8(c->r[5] + 1);
            c->r[7] = c->r[6] + 4;
            c->r[5] = (ARG(0) << 5) + 0x08ACC480u;
            ARG(0) = 2;
            c->r[6] = 0;
            c->r[8] = 1; c->r[31] = 0x088CE7D8u; f_0880AEA8(c);
            ARG(0) = *H(c->r[17] + 4);
        }
    }
    if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = 0x088CE7ECu; f_088231C8(c); }
    c->r[16] = *W(c->r[29] + 32);
    c->r[17] = *W(c->r[29] + 36);
    c->r[31] = *W(c->r[29] + 40);
    c->r[29] += 0x30;
}

/* (menu, texts, x, n): the n texts of the list drawn from the last up at x, 20 apart down from
 * (0xE8 - n * 20) / 2 - 8 (at least 20), the one at the menu's cursor +46 lit (layer 0xB), by 0x0880A6CC
 * (s0..s4 kept, 0x40 frame). */
SFA_FUNC(088DD4EC, draw_text_column_by_46) {
    c->r[29] -= 0x40;
    c->r[8] = (c->r[7] << 4) + (c->r[7] << 2);
    c->r[8] = 0xE8 - c->r[8];
    c->r[9] = (uint32_t)((int32_t)c->r[8] >> 1) >> 31;
    c->r[8] += c->r[9];
    *W(c->r[29] + 36) = c->r[17];
    c->r[17] = (uint32_t)((int32_t)c->r[8] >> 1) - 8;
    *W(c->r[29] + 32) = c->r[16];
    c->r[8] = (int32_t)c->r[17] < 20;
    c->r[16] = ARG(0);
    *W(c->r[29] + 40) = c->r[18];
    *W(c->r[29] + 44) = c->r[19];
    *W(c->r[29] + 48) = c->r[20];
    *W(c->r[29] + 52) = c->r[31];
    if (c->r[8] != 0) c->r[17] = 0x14;
    c->r[20] = c->r[7] - 1;
    c->r[18] = c->r[6] << 16;
    if ((int32_t)c->r[20] >= 0) {
        ARG(0) = c->r[20] << 4;
        c->r[6] = c->r[20] << 2;
        c->r[19] = c->r[20] << 2;
        ARG(0) += c->r[6];
        c->r[18] = (uint32_t)((int32_t)c->r[18] >> 16);
        c->r[19] = c->r[5] + c->r[19];
        c->r[17] += ARG(0);
        do {
            c->r[5] = *W(c->r[19]);
            if (c->r[5] != 0) {
                c->r[6] = (uint32_t)S8(c->r[16] + 46);
                ARG(0) = c->r[6] == c->r[20] ? 0xB : 0xA;
                c->r[8] = ARG(0);
                c->r[7] = (uint32_t)(int32_t)(int16_t)c->r[17];
                ARG(0) = c->r[5];
                c->r[5] = 2;
                c->r[6] = c->r[18]; c->r[31] = 0x088DD5A0u; f_0880A6CC(c);
            }
            c->r[20] -= 1;
            c->r[19] -= 4;
            c->r[17] -= 0x14;
        } while ((int32_t)c->r[20] >= 0);
    }
    for (int k = 0; k < 5; k++) c->r[16 + k] = *W(c->r[29] + 32 + 4 * k);
    c->r[31] = *W(c->r[29] + 52);
    c->r[29] += 0x40;
}

/* Two copies: the menu's (a0) two choices from the words at 0x08A3F698 (+w0 at (x0, 0x60) for choice 0,
 * +w1 at (x1, 0x70) for 1), the one at +46 of 0x09523980 lit (layer 0xB), drawn by 0x0880A6CC for its
 * choice +92 (0 or 1); then with 0x088EB790 (n) clear +129 = 1 and +93 cleared (s0 kept, 0x30 frame). */
static void draw_choice_f698_at(Cpu *c, uint32_t w0, uint32_t x0, uint32_t w1, uint32_t x1, uint32_t n,
                                const uint32_t *b) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 32) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *B(c->r[16] + 92);
    *W(c->r[29] + 36) = c->r[31];
    ARG(0) = 0x09523980u;
    if (c->r[5] == 0) {
        c->r[5] = (uint32_t)S8(ARG(0) + 46);
        int lit = c->r[5] == 0;
        ARG(0) = *W(0x08A3F698u + w0);
        c->r[5] = 2;
        c->r[6] = x0;
        c->r[7] = 0x60;
        c->r[8] = lit ? 0xB : 0xA; c->r[31] = lit ? b[0] : b[1]; f_0880A6CC(c);
    } else {
        c->r[6] = 1;
        if (c->r[5] == c->r[6]) {
            c->r[5] = (uint32_t)S8(ARG(0) + 46);
            int lit = c->r[5] == c->r[6];
            ARG(0) = *W(0x08A3F698u + w1);
            c->r[5] = 2;
            c->r[6] = x1;
            c->r[7] = 0x70;
            c->r[8] = lit ? 0xB : 0xA; c->r[31] = lit ? b[2] : b[3]; f_0880A6CC(c);
        }
    }
    ARG(0) = n; c->r[31] = b[4]; f_088EB790(c);
    int keep = c->r[2] != 0;
    ARG(0) = 1;
    if (!keep) {
        *B(c->r[16] + 129) = 1;
        *B(c->r[16] + 93) = 0;
    }
    c->r[16] = *W(c->r[29] + 32);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}

/* (menu): the choices +12 at (0xA0, 0x60) and +16 at (0x98, 0x70), with 0x088EB790 (4). */
SFA_FUNC(088EBA64, draw_choice_f698_4) {
    static const uint32_t b[5] = { 0x088EBAE4u, 0x088EBB00u, 0x088EBB30u, 0x088EBB4Cu, 0x088EBB54u };
    draw_choice_f698_at(c, 12, 0xA0, 16, 0x98, 4, b);
}

/* (menu): the choices +20 at (0x68, 0x60) and +24 at (0x68, 0x70), with 0x088EB790 (5). */
SFA_FUNC(088EBB74, draw_choice_f698_5) {
    static const uint32_t b[5] = { 0x088EBBF4u, 0x088EBC10u, 0x088EBC40u, 0x088EBC5Cu, 0x088EBC64u };
    draw_choice_f698_at(c, 20, 0x68, 24, 0x68, 5, b);
}

/* (fighter): until bit 7 of +75 is set 0x08861848; then +7 = 2 and with 0x0886A6D4 (fighter, 0x6A)
 * failing +7 = 4 and the move 0x2A; else it turns (+11) when +373 is set and it is left of the layer
 * 0x092E88A0's x + 0xC0 (from facing right), or by bit 1 of +752, the hop (0x48000 its way, up 0x20000
 * with -0x2000 pull) and the move 1 (s0 kept, 0x20 frame). */
SFA_FUNC(088F5160, special_6a_turn_hop_1) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] >= 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x088F524Cu; f_08861848(c);
        frame_s0_out(c);
        return;
    }
    *B(c->r[16] + 7) = 2;
    ARG(0) = c->r[16];
    c->r[5] = 0x6A; c->r[31] = 0x088F518Cu; f_0886A6D4(c);
    if (c->r[2] == 0) {
        *B(c->r[16] + 7) = 4;
        ARG(0) = c->r[16];
        c->r[5] = 0x2A; c->r[31] = 0x088F51A4u; f_088616EC(c);
        frame_s0_out(c);
        return;
    }
    int turn;
    if (S8(c->r[16] + 373) != 0) {
        *B(c->r[16] + 11) = 0;
        c->r[6] = (uint32_t)S16(0x092E88A0u + 18) + 0xC0;
        c->r[5] = (int32_t)S16(c->r[16] + 18) < (int32_t)c->r[6];
        turn = c->r[5] != 0;
    } else {
        c->r[5] = *H(c->r[16] + 752) & 2;
        turn = c->r[5] != 0;
    }
    if (turn) *B(c->r[16] + 11) = (uint8_t)(*B(c->r[16] + 11) ^ 1);
    ARG(0) = *B(c->r[16] + 11);
    c->r[5] = ARG(0);
    ARG(0) = c->r[5] != 0 ? 0xFFFB8000u : 0x48000;
    *W(c->r[16] + 96) = ARG(0);
    *W(c->r[16] + 100) = 0x20000;
    c->r[5] = 0xFFFFE000u;
    *W(c->r[16] + 108) = 0xFFFFE000u;
    ARG(0) = c->r[16];
    c->r[5] = 1; c->r[31] = 0x088F523Cu; f_088616EC(c);
    frame_s0_out(c);
}

/* (fighter): once bit 7 of +75 is set +7 one up, +0x334 the side's byte at 0x08A51572 and the slide
 * (0x38000 on in its run's way, or 0x18000 its facing when standing) with the move +194 * 2 + 0x26;
 * before that, with 0x089049E4 negative and on the floor +132 the same standing slide, else 0x08861848
 * (s0 kept, 0x20 frame). */
SFA_FUNC(089030B0, slide_26_by_96) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] >= 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x08903168u; f_089049E4(c);
        int floor_ = 0;
        if ((int32_t)c->r[2] < 0) {
            ARG(0) = (uint32_t)S16(c->r[16] + 132);
            c->r[5] = (uint32_t)S16(c->r[16] + 22);
            ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
            floor_ = ARG(0) == 0;
        }
        if (!floor_) {
            ARG(0) = c->r[16]; c->r[31] = 0x0890318Cu; f_08861848(c);
            frame_s0_out(c);
            return;
        }
    } else {
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
        ARG(0) = (uint32_t)S8(c->r[5] + 0x08A51572u);
        c->r[5] = c->r[16] + 0x334;
        *B(c->r[5]) = (uint8_t)ARG(0);
        ARG(0) = *W(c->r[16] + 96);
        c->r[5] = 0x38000;
        if (ARG(0) != 0) {
            c->r[6] = (uint32_t)S8(c->r[16] + 194);
            c->r[7] = ARG(0);
            ARG(0) = ((c->r[6] << 1) + 0x26) & 0xFFFF;
            if ((int32_t)c->r[7] <= 0) c->r[5] = 0 - c->r[5];
            *W(c->r[16] + 96) = c->r[5];
            c->r[5] = ARG(0);
            *W(c->r[16] + 104) = 0;
            ARG(0) = c->r[16]; c->r[31] = 0x08903158u; f_088616EC(c);
            frame_s0_out(c);
            return;
        }
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[6] = *B(c->r[16] + 11);
    ARG(0) = ((ARG(0) << 1) + 0x26) & 0xFFFF;
    c->r[5] = 0x18000;
    if (c->r[6] == 0) c->r[5] = 0 - c->r[5];
    *W(c->r[16] + 96) = c->r[5];
    c->r[5] = ARG(0);
    *W(c->r[16] + 104) = 0;
    ARG(0) = c->r[16]; c->r[31] = 0x08903158u; f_088616EC(c);
    frame_s0_out(c);
}

void f_0887C4CC(Cpu *c); void f_08834FF0(Cpu *c); void f_0886AE04(Cpu *c); void f_08862004(Cpu *c);
void f_0886469C(Cpu *c); void f_0886B144(Cpu *c); void f_088D31AC(Cpu *c); void f_088D3A64(Cpu *c);
void f_088D2E04(Cpu *c); void f_088D3D94(Cpu *c); void f_088D31EC(Cpu *c); void f_088D3EC0(Cpu *c);
void f_088D3DD8(Cpu *c);

/* (fighter): the special 0x26 / 0x27 with the moves 3 / 4. */
SFA_FUNC(089A5018, special_26_27_face_3_4) {
    static const uint32_t b[6] = { 0x089A5038u, 0x089A505Cu, 0x089A507Cu, 0x089A5098u, 0x089A5110u, 0x089A5100u };
    special_face_two_moves_at(c, 0, 0x26, 0x27, 1, 3, 4, b);
}

/* (fighter): the special 0x4D / 0x4E (once bit 7 of +75 is set) with the fail move 3 and the moves 0 / 1. */
SFA_FUNC(08965874, special_4d_4e_face_0_1) {
    static const uint32_t b[6] = { 0x0896589Cu, 0x089658BCu, 0x089658DCu, 0x089658F8u, 0x08965970u, 0x08965960u };
    special_face_two_moves_at(c, 1, 0x4D, 0x4E, 3, 0, 1, b);
}

/* (tail, s0 the menu, s1 and s2 for its draw, a0 the buttons): 0x80 confirms (+0 one up, +1 cleared, +9
 * the choice +8, +8 then 1 when it was 2, else 0) with the sound 0x39 and returns; 8 moves +8 down and 4
 * up (wrapping in 0..2) with the sound 0x38; then 0x08834FF0 (s2, s1, menu, 0); then the caller's s0..s2
 * and ra back and its 0x50 frame gone. */
SFA_FUNC(08834C00, menu_three_choices_tail) {
    uint32_t keys = ARG(0);
    c->r[5] = keys & 0x80;
    int ok = c->r[5] != 0;
    c->r[5] = keys & 8;
    if (ok) {
        *B(c->r[16]) = (uint8_t)(*B(c->r[16]) + 1);
        c->r[5] = *B(c->r[16] + 8);
        *B(c->r[16] + 1) = 0;
        ARG(0) = 2;
        *B(c->r[16] + 9) = (uint8_t)c->r[5];
        if (c->r[5] == ARG(0)) { ARG(0) = 1; *B(c->r[16] + 8) = 1; }
        else *B(c->r[16] + 8) = 0;
        ARG(0) = 6;
        c->r[5] = 0x39;
        c->r[6] = 0xC0; c->r[31] = 0x08834C4Cu; f_0887C4CC(c);
    } else {
        int up = c->r[5] != 0;
        ARG(0) = keys & 4;
        if (up) {
            ARG(0) = 6;
            c->r[5] = 0x38;
            c->r[6] = 0xC0; c->r[31] = 0x08834C7Cu; f_0887C4CC(c);
            ARG(0) = *B(c->r[16] + 8);
            if (ARG(0) != 0) { ARG(0) -= 1; *B(c->r[16] + 8) = (uint8_t)ARG(0); }
            else { ARG(0) = 2; *B(c->r[16] + 8) = 2; }
        } else if (ARG(0) != 0) {
            ARG(0) = 6;
            c->r[5] = 0x38;
            c->r[6] = 0xC0; c->r[31] = 0x08834CB4u; f_0887C4CC(c);
            ARG(0) = *B(c->r[16] + 8) + 1;
            c->r[5] = 3;
            *B(c->r[16] + 8) = (uint8_t)ARG(0);
            ARG(0) &= 0xFF;
            if (ARG(0) == c->r[5]) *B(c->r[16] + 8) = 0;
        }
        ARG(0) = c->r[18];
        c->r[5] = c->r[17];
        c->r[6] = c->r[16];
        c->r[7] = 0; c->r[31] = 0x08834CE8u; f_08834FF0(c);
    }
    c->r[16] = *W(c->r[29] + 60);
    c->r[17] = *W(c->r[29] + 64);
    c->r[18] = *W(c->r[29] + 68);
    c->r[31] = *W(c->r[29] + 72);
    c->r[29] += 0x50;
}

/* (fighter): at step 0 +7 = 1 and the special 0x0886AE04 (fighter, 0x2F, or 0x40 with +193 set), with
 * +7 = 2 and the move 6 (5 with +193 set) when it holds, else the move 3; at steps 1 and 3 0x0886469C when
 * 0x08862004 holds, else 0x08861848; at step 2 with +77 set +7 = 3 and 0x0886B144 (fighter, 0x2F or 0x40),
 * then 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(08987728, special_2f_40_steps) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 1;
    if (ARG(0) == 0) {
        *B(c->r[16] + 7) = 1;
        c->r[5] = S8(c->r[16] + 193) != 0 ? 0x40 : 0x2F;
        ARG(0) = c->r[16]; c->r[31] = 0x08987768u; f_0886AE04(c);
        int ok = c->r[2] != 0;
        ARG(0) = c->r[16];
        if (ok) {
            *B(c->r[16] + 7) = 2;
            c->r[5] = S8(c->r[16] + 193) != 0 ? 5 : 6;
            ARG(0) = c->r[16]; c->r[31] = 0x08987794u; f_088616EC(c);
        } else {
            c->r[5] = 3; c->r[31] = 0x089877A4u; f_088616EC(c);
        }
        frame_s0_out(c);
        return;
    }
    int one = ARG(0) == c->r[5];
    c->r[5] = 3;
    int three = !one && ARG(0) == c->r[5];
    if (!one && !three) c->r[5] = 2;
    else if (three) c->r[5] = 2;
    if (one || three) {
        ARG(0) = c->r[16]; c->r[31] = 0x089877C4u; f_08862004(c);
        if (c->r[2] != 0) { ARG(0) = c->r[16]; c->r[31] = 0x089877E4u; f_0886469C(c); }
        else { ARG(0) = c->r[16]; c->r[31] = 0x089877D4u; f_08861848(c); }
        frame_s0_out(c);
        return;
    }
    if (ARG(0) != c->r[5]) { frame_s0_out(c); return; }
    c->r[5] = (uint32_t)S8(c->r[16] + 77);
    ARG(0) += 1;
    if (c->r[5] != 0) {
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        c->r[5] = S8(c->r[16] + 193) != 0 ? 0x40 : 0x2F;
        ARG(0) = c->r[16]; c->r[31] = 0x08987820u; f_0886B144(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08987828u; f_08861848(c);
    frame_s0_out(c);
}

/* (fighter): 0x088D3EC0; with +77 clear +7 one up, +73 = 1, the dash 0x200000 its way, 0x088D31AC, -0x6000
 * pull and the side's (+194) arc: (0, 0x50000), (0x10000, 0x70000) or (0x20000, 0x90000) for sides 0..2,
 * turned when facing left (s0 kept, 0x20 frame). */
SFA_FUNC(089C177C, dash_then_arc_by_side) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); c->r[31] = 0x089C1790u; f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) { frame_s0_out(c); return; }
    *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
    c->r[5] = 1;
    *B(c->r[16] + 73) = 1;
    *W(c->r[16] + 96) = 0x200000;
    ARG(0) = *B(c->r[16] + 11);
    *W(c->r[16] + 104) = 0;
    if (ARG(0) == 0) *W(c->r[16] + 96) = 0 - *W(c->r[16] + 96);
    ARG(0) = c->r[16]; c->r[31] = 0x089C17D8u; f_088D31AC(c);
    c->r[5] = 0xFFFFA000u;
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    *W(c->r[16] + 108) = 0xFFFFA000u;
    int32_t side = (int32_t)ARG(0);
    if (side > 0) {
        c->r[5] = side < 2;
        ARG(0) = side < 3;
        if (side == 1) {
            *W(c->r[16] + 96) = 0x10000;
            ARG(0) = 0x70000;
            *W(c->r[16] + 100) = 0x70000;
        } else if (side == 2) {
            ARG(0) = 0x20000;
            *W(c->r[16] + 96) = 0x20000;
            ARG(0) = 0x90000;
            *W(c->r[16] + 100) = 0x90000;
        }
    } else if (side == 0) {
        *W(c->r[16] + 96) = 0;
        ARG(0) = 0x50000;
        *W(c->r[16] + 100) = 0x50000;
    }
    ARG(0) = *B(c->r[16] + 11);
    if (ARG(0) == 0) {
        c->r[5] = *W(c->r[16] + 104);
        *W(c->r[16] + 96) = 0 - *W(c->r[16] + 96);
        ARG(0) = 0 - c->r[5];
        *W(c->r[16] + 104) = ARG(0);
    }
    frame_s0_out(c);
}

/* One of three: 0x088D3A64 (fighter s0, n), then 0x088D2E04 (fighter, m) when 0x08821368 comes out
 * even. */
static void pose_maybe_2e04_at(Cpu *c, uint32_t n, uint32_t m, const uint32_t *b) {
    ARG(0) = c->r[16];
    c->r[5] = n; c->r[31] = b[0]; f_088D3A64(c);
    c->r[31] = b[1]; f_08821368(c);
    int odd = (c->r[2] & 1) != 0;
    ARG(0) = c->r[16];
    if (!odd) { c->r[5] = m; c->r[31] = b[2]; f_088D2E04(c); }
}

/* (fighter): +7 one up, +235 = 1, +11 = +697, 0x08863114 and 0x0886CA2C (fighter, +194); then by its
 * side +194 the pose 0xF, 0x10 or 0x11 and, half the time, 0x088D2E04 with 0x18, 0xA or 0x1A; side 1 with
 * bit 1 of +290 instead +7 = 2 and the pose 0x21 (s0 kept, 0x20 frame). */
SFA_FUNC(089C6A98, start_pose_by_side_f_10_11) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
    c->r[5] = 1;
    ARG(0) = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 235) = 1;
    *B(c->r[16] + 11) = (uint8_t)ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x089C6ACCu; f_08863114(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; c->r[31] = 0x089C6AD8u; f_0886CA2C(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    int32_t side = (int32_t)ARG(0);
    c->r[5] = side < 2;
    if (side == 0) {
        static const uint32_t b[3] = { 0x089C6B1Cu, 0x089C6B24u, 0x089C6B38u };
        pose_maybe_2e04_at(c, 0xF, 0x18, b);
    } else if (side > 0) {
        ARG(0) = side < 3;
        if (side == 1) {
            ARG(0) = *H(c->r[16] + 290) & 2;
            int dash = ARG(0) != 0;
            ARG(0) = c->r[16];
            if (dash) {
                *B(c->r[16] + 7) = 2;
                ARG(0) = c->r[16];
                c->r[5] = 0x21; c->r[31] = 0x089C6B64u; f_088D3A64(c);
            } else {
                static const uint32_t b[3] = { 0x089C6B74u, 0x089C6B7Cu, 0x089C6B90u };
                pose_maybe_2e04_at(c, 0x10, 0xA, b);
            }
        } else {
            ARG(0) = c->r[16];
            if (side == 2) {
                static const uint32_t b[3] = { 0x089C6BA0u, 0x089C6BA8u, 0x089C6BBCu };
                pose_maybe_2e04_at(c, 0x11, 0x1A, b);
            }
        }
    }
    frame_s0_out(c);
}

/* (obj): it ends (+5 one up, 0x088D3D94 (obj, 0x08AB2FDC, 0x10)) unless its owner (+88) is at +236 = 9
 * in step 8 below 8 with +539 clear and the object's +123 not -1; else it waits out +140 (with 0x088D31EC)
 * and then follows its owner's target (+92) position; then 0x088D3DD8 (s0 kept, 0x20 frame). */
SFA_FUNC(089CC394, follow_target_or_end_2fdc) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[6] = *W(c->r[16] + 88);
    ARG(0) = *W(c->r[6] + 92);
    c->r[8] = (uint32_t)S8(c->r[6] + 236);
    c->r[7] = 0;
    c->r[9] = 9;
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 0x08AB2FDCu;
    if (c->r[8] != c->r[9]) c->r[7] = 1;
    else {
        c->r[8] = *B(c->r[6] + 6);
        c->r[9] = 8;
        if (c->r[8] != c->r[9]) c->r[7] = 1;
        else {
            c->r[8] = *B(c->r[6] + 7);
            c->r[8] = (int32_t)c->r[8] < 8;
            if (c->r[8] == 0) c->r[7] = 1;
            else {
                c->r[6] = (uint32_t)S8(c->r[6] + 539);
                if (c->r[6] != 0) c->r[7] = 1;
                else {
                    c->r[6] = (uint32_t)S8(c->r[16] + 123);
                    c->r[8] = 0xFFFFFFFFu;
                    if (c->r[6] == c->r[8]) c->r[7] = 1;
                }
            }
        }
    }
    if (c->r[7] != 0) {
        c->r[6] = *B(c->r[16] + 5) + 1;
        *B(c->r[16] + 5) = (uint8_t)c->r[6];
        ARG(0) = c->r[16];
        c->r[6] = 0x10; c->r[31] = 0x089CC438u; f_088D3D94(c);
    } else {
        c->r[5] = (uint32_t)S8(c->r[16] + 140);
        if (c->r[5] != 0) {
            ARG(0) = c->r[5] - 1;
            *B(c->r[16] + 140) = (uint8_t)ARG(0);
            ARG(0) = c->r[16]; c->r[31] = 0x089CC458u; f_088D31EC(c);
        } else {
            c->r[5] = *W(ARG(0) + 0x10);
            c->r[6] = c->r[16] + 0x10;
            ARG(0) += 0x14;
            *W(c->r[6]) = c->r[5];
            ARG(0) = *W(ARG(0));
            c->r[5] = c->r[16] + 0x14;
            *W(c->r[5]) = ARG(0);
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089CC484u; f_088D3DD8(c);
    frame_s0_out(c);
}

void f_08863B40(Cpu *c); void f_08863D4C(Cpu *c); void f_088639C0(Cpu *c); void f_088639CC(Cpu *c);
void f_08861E94(Cpu *c); void f_08861EDC(Cpu *c); void f_08862484(Cpu *c); void f_08861D5C(Cpu *c);
void f_08861D78(Cpu *c); void f_088739CC(Cpu *c); void f_0887CA88(Cpu *c); void f_0887CAF4(Cpu *c);
void f_088231C8(Cpu *c);

/* Two copies: (buffer, value, width): the value in decimal right-aligned in width characters (spaces
 * before it, "0" for zero, and a 0 byte after it then). */
static void number_to_text_at(Cpu *c) {
    c->r[7] = (uint32_t)(int32_t)(int8_t)c->r[6];
    c->r[6] = 0;
    c->r[9] = (int32_t)c->r[6] < (int32_t)c->r[7];
    c->r[8] = ARG(0);
    if (c->r[9] != 0) {
        c->r[9] = 0x20;
        do {
            *B(c->r[8]) = 0x20;
            c->r[6] += 1;
            c->r[10] = (int32_t)c->r[6] < (int32_t)c->r[7];
            c->r[8] += 1;
        } while (c->r[10] != 0);
    }
    int zero = c->r[5] == 0;
    c->r[6] = 0;
    if (zero) {
        c->r[5] = 0x30;
        ARG(0) += c->r[7];
        *B(ARG(0) - 1) = 0x30;
        *B(ARG(0)) = 0;
        return;
    }
    c->r[9] = c->r[7] - 1;
    c->r[10] = (int32_t)c->r[6] < (int32_t)c->r[9];
    c->r[8] = 1;
    if (c->r[10] != 0) {
        c->r[10] = c->r[8] << 3;
        do {
            c->r[10] = c->r[8] + c->r[10];
            c->r[6] += 1;
            c->r[8] += c->r[10];
            c->r[10] = (int32_t)c->r[6] < (int32_t)c->r[9];
            int more = c->r[10] != 0;
            c->r[10] = c->r[8] << 3;
            if (!more) break;
        } while (1);
    }
    c->r[6] = 0;
    c->r[9] = (int32_t)c->r[6] < (int32_t)c->r[7];
    c->r[10] = 0;
    if (c->r[9] == 0) return;
    c->r[11] = 0x30;
    c->r[9] = 0xA;
    c->r[2] = c->r[5] < c->r[8];
    do {
        if (c->r[2] == 0) {
            DIVU(c, c->r[5], c->r[8]);
            c->r[2] = c->r[6] + ARG(0);
            c->r[10] = 1;
            c->r[3] = c->lo + 0x30;
            *B(c->r[2]) = (uint8_t)c->r[3];
        } else {
            c->r[2] = c->r[6] + ARG(0);
            if (c->r[10] != 0) *B(c->r[2]) = (uint8_t)c->r[11];
        }
        DIVU(c, c->r[5], c->r[8]);
        c->r[6] += 1;
        c->r[2] = (int32_t)c->r[6] < (int32_t)c->r[7];
        c->r[5] = c->hi;
        DIV(c, c->r[8], c->r[9]);
        c->r[8] = c->lo;
        int more = c->r[2] != 0;
        c->r[2] = c->r[5] < c->r[8];
        if (!more) break;
    } while (1);
}

/* (buffer, value, width): the value in decimal right-aligned. */
SFA_FUNC(08842014, number_to_text) {
    number_to_text_at(c);
}

/* (buffer, value, width): the same as 0x08842014. */
SFA_FUNC(08885234, number_to_text_b) {
    number_to_text_at(c);
}

/* (fighter): with +373 set 0x0886469C once bit 7 of +75 is set, else +11 = +697 and 0x08861848;
 * otherwise the first of these checks that holds runs its action: 0x08863B40 → 0x08863D4C, 0x088639C0 →
 * 0x088639CC, 0x08861E94 → 0x08861EDC, 0x08862484 → +7, +696 cleared, +11 = +697 and 0x0886163C (fighter,
 * 0x16), 0x08861D5C → 0x08861D78; failing all the same as with +373 set (s0 kept, 0x20 frame). */
SFA_FUNC(0885BA48, idle_checks_3b40_1d5c) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 373);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    uint32_t ra1, ra2;
    if (c->r[5] != 0) {
        ra1 = 0x0885BB5Cu; ra2 = 0x0885BB70u;
    } else {
        ARG(0) = c->r[16]; c->r[31] = 0x0885BA68u; f_08863B40(c);
        if (c->r[2] != 0) { ARG(0) = c->r[16]; c->r[31] = 0x0885BA78u; f_08863D4C(c); frame_s0_out(c); return; }
        ARG(0) = c->r[16]; c->r[31] = 0x0885BA88u; f_088639C0(c);
        if (c->r[2] != 0) { ARG(0) = c->r[16]; c->r[31] = 0x0885BA98u; f_088639CC(c); frame_s0_out(c); return; }
        ARG(0) = c->r[16]; c->r[31] = 0x0885BAA8u; f_08861E94(c);
        if (c->r[2] != 0) { ARG(0) = c->r[16]; c->r[31] = 0x0885BAB8u; f_08861EDC(c); frame_s0_out(c); return; }
        ARG(0) = c->r[16]; c->r[31] = 0x0885BAC8u; f_08862484(c);
        if (c->r[2] != 0) {
            ARG(0) = (uint32_t)S8(c->r[16] + 697);
            *B(c->r[16] + 7) = 0;
            *B(c->r[16] + 696) = 0;
            *B(c->r[16] + 11) = (uint8_t)ARG(0);
            ARG(0) = c->r[16];
            c->r[5] = 0x16; c->r[31] = 0x0885BAECu; f_0886163C(c);
            frame_s0_out(c);
            return;
        }
        ARG(0) = c->r[16]; c->r[31] = 0x0885BAFCu; f_08861D5C(c);
        if (c->r[2] != 0) { ARG(0) = c->r[16]; c->r[31] = 0x0885BB0Cu; f_08861D78(c); frame_s0_out(c); return; }
        ra1 = 0x0885BB28u; ra2 = 0x0885BB3Cu;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 75) & 0x80;
    if (ARG(0) != 0) {
        ARG(0) = c->r[16]; c->r[31] = ra1; f_0886469C(c);
    } else {
        c->r[5] = (uint32_t)S8(c->r[16] + 697);
        ARG(0) = c->r[16];
        *B(c->r[16] + 11) = (uint8_t)c->r[5];
        c->r[31] = ra2; f_08861848(c);
    }
    frame_s0_out(c);
}

/* (fighter, list end): r2 = 1 when one of twelve fighters from the end back (0x168 bytes apart), in play
 * (+0), of the other team (+121), with a hit box (+256 entry's first byte) and not at step 0x22 (+2), is
 * caught by 0x088739CC (fighter, it, the fighter's +224 row for its +296 entry's +1, its +208 box) (s0..s4
 * kept, 0x30 frame). */
SFA_FUNC(08874798, hit_any_of_twelve_39cc) {
    c->r[29] -= 0x30;
    c->r[6] = *W(ARG(0) + 296);
    *W(c->r[29] + 32) = c->r[20];
    c->r[20] = *W(ARG(0) + 224);
    c->r[6] = (uint32_t)*B(c->r[6] + 1) << 5;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[19];
    c->r[19] = 0xB;
    c->r[20] += c->r[6];
    c->r[18] = 0x22;
    c->r[17] = ARG(0);
    c->r[16] = c->r[5];
    *W(c->r[29] + 36) = c->r[31];
    c->r[2] = 0;
    for (;;) {
        int skip = 1;
        ARG(0) = *B(c->r[16]);
        if (ARG(0) != 0) {
            ARG(0) = (uint32_t)S8(c->r[17] + 121);
            c->r[5] = (uint32_t)S8(c->r[16] + 121);
            if (ARG(0) != c->r[5]) {
                ARG(0) = *W(c->r[16] + 256);
                if (ARG(0) != 0) {
                    ARG(0) = *B(ARG(0));
                    if (ARG(0) != 0) {
                        c->r[5] = *B(c->r[16] + 2);
                        if (c->r[5] != c->r[18]) skip = 0;
                    }
                }
            }
        }
        if (!skip) {
            c->r[7] = *W(c->r[16] + 208) + (ARG(0) << 3);
            ARG(0) = c->r[17];
            c->r[5] = c->r[16];
            c->r[6] = c->r[20]; c->r[31] = 0x08874838u; f_088739CC(c);
            if (c->r[2] != 0) { c->r[2] = 1; break; }
        }
        c->r[19] -= 1;
        int more = (int32_t)c->r[19] >= 0;
        c->r[16] -= 0x168;
        if (!more) { c->r[2] = 0; break; }
    }
    for (int k = 0; k < 5; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}

/* (obj): 0x088219B0 and +9 = +77 / 2; with bit 7 of +76 set +5 one up and it takes its owner's (+88)
 * facing and position plus the offset pair at 0x08A245E8 for the owner's look +338 (0x2A or 0x2B at look
 * 0x1C by its +296 entry's +8); then 0x088215C4 (s0..s2 kept, 0x20 frame). */
SFA_FUNC(0887F91C, follow_owner_45e8) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(c->r[16] + 88);
    c->r[5] = (uint32_t)S8(c->r[17] + 338);
    *W(c->r[29] + 24) = c->r[18];
    c->r[18] = c->r[5] & 0xFFFF;
    *W(c->r[29] + 28) = c->r[31];
    c->r[31] = 0x0887F94Cu; f_088219B0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    c->r[5] = (uint32_t)S8(c->r[16] + 76);
    ARG(0) = (uint32_t)((int32_t)ARG(0) >> 1);
    *B(c->r[16] + 9) = (uint8_t)ARG(0);
    ARG(0) = c->r[5] & 0x80;
    if (ARG(0) != 0) {
        *B(c->r[16] + 5) = (uint8_t)(*B(c->r[16] + 5) + 1);
        c->r[5] = 0x1C;
        c->r[6] = (uint32_t)S8(c->r[17] + 338);
        ARG(0) = 0x08A245E8u;
        if (c->r[6] == c->r[5]) {
            c->r[5] = *B(*W(c->r[17] + 296) + 8);
            c->r[18] = c->r[5] != 0 ? 0x2B : 0x2A;
        }
        c->r[6] = *B(c->r[17] + 11);
        c->r[5] = c->r[18] << 1;
        *B(c->r[16] + 11) = (uint8_t)c->r[6];
        c->r[7] = c->r[5] + c->r[5];
        c->r[5] = (uint32_t)S16(c->r[17] + 18);
        ARG(0) = c->r[7] + ARG(0);
        c->r[18] = (uint32_t)S16(ARG(0));
        c->r[5] = c->r[6] != 0 ? c->r[5] - c->r[18] : c->r[5] + c->r[18];
        *H(c->r[16] + 18) = (uint16_t)c->r[5];
        c->r[17] = (uint32_t)S16(c->r[17] + 22);
        ARG(0) = (uint32_t)S16(ARG(0) + 2);
        c->r[17] += ARG(0);
        *H(c->r[16] + 22) = (uint16_t)c->r[17];
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0887F9F4u; f_088215C4(c);
    for (int k = 0; k < 3; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (obj): at step 0 one on with +9 = 2, its owner's (+88) +24 and +171 and 0x0887CAF4 (obj,
 * 0x0887CA88); at step 1 one on when the owner's +251 is clear, else while its +572 is clear the frame
 * +32 advances every +82 frames (wrapping back to +34 with 0x0887CAF4 again, which ends it when the
 * owner's +1 is clear) with 0x088215C4; later 0x088231C8 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(088820B4, anim_by_owner_caf4) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 4);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 88);
    if (ARG(0) == 0) {
        *B(c->r[16] + 4) = 1;
        c->r[5] = 2;
        *B(c->r[16] + 9) = 2;
        c->r[5] = *H(c->r[17] + 24);
        ARG(0) = c->r[16];
        *H(c->r[16] + 24) = (uint16_t)c->r[5];
        c->r[5] = (uint32_t)S8(c->r[17] + 171);
        *B(c->r[16] + 171) = (uint8_t)c->r[5];
        c->r[31] = 0x088820FCu; f_0887CA88(c);
        ARG(0) = c->r[16];
        c->r[5] = c->r[2]; c->r[31] = 0x08882108u; f_0887CAF4(c);
        tail_s0_s1(c);
        return;
    }
    c->r[5] = 1;
    if (ARG(0) != c->r[5]) {
        ARG(0) = c->r[16]; c->r[31] = 0x088821ACu; f_088231C8(c);
        tail_s0_s1(c);
        return;
    }
    c->r[5] = (uint32_t)S8(c->r[17] + 251);
    ARG(0) += 1;
    if (c->r[5] == 0) {
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
        tail_s0_s1(c);
        return;
    }
    ARG(0) = (uint32_t)S8(c->r[17] + 572);
    if (ARG(0) != 0) { tail_s0_s1(c); return; }
    ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
    c->r[5] = ARG(0) << 16;
    *H(c->r[16] + 82) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
    if ((int32_t)ARG(0) >= 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 32) + 1;
        *H(c->r[16] + 32) = (uint16_t)ARG(0);
    } else {
        ARG(0) = (uint32_t)S16(c->r[16] + 34);
        *H(c->r[16] + 82) = 0;
        *H(c->r[16] + 32) = (uint16_t)ARG(0);
        ARG(0) = c->r[16]; c->r[31] = 0x0888216Cu; f_0887CA88(c);
        ARG(0) = c->r[16];
        c->r[5] = c->r[2]; c->r[31] = 0x08882178u; f_0887CAF4(c);
        ARG(0) = *B(c->r[17] + 1);
        if (ARG(0) == 0) { tail_s0_s1(c); return; }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0888219Cu; f_088215C4(c);
    tail_s0_s1(c);
}

void f_0887C614(Cpu *c);

/* (obj): placed by its owner 0x46 behind, moving back (-0x10000), with the word +4 of 0x08A8353C. */
SFA_FUNC(0895ABC0, place_by_owner_46_57_back) {
    static const uint32_t b[2] = { 0x0895AC94u, 0x0895AC9Cu };
    place_by_owner_46_57_at(c, 0xFFFFFFBAu, 0xFFFF0000u, 0x08A8353Cu + 4, b);
}

/* (obj): every 0x20 frames (+82) a step on (+5) with +14 cleared, its position the pair for its owner's
 * (+88) side +337 at 0x08A5B2F0 and a new object 0x08822EAC (0x15, 0xD) at 1.0.0x15.0xD owned by the
 * owner with its +82, +337 (+86) and +164; then 0x088215C4 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(08913E60, spawn_15_d_every_20) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S16(ARG(0) + 82) - 1;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(ARG(0) + 88);
    c->r[6] = c->r[5] << 16;
    *H(ARG(0) + 82) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)((int32_t)c->r[6] >> 16);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) {
        *B(c->r[16] + 5) = (uint8_t)(*B(c->r[16] + 5) + 1);
        c->r[5] = 0x20;
        *H(c->r[16] + 82) = 0x20;
        *B(c->r[16] + 14) = 0;
        c->r[5] = 0x08A5B2F0u;
        ARG(0) = ((uint32_t)S8(c->r[17] + 337) << 2) + c->r[5];
        *H(c->r[16] + 18) = *H(ARG(0));
        ARG(0) = ((uint32_t)S8(c->r[17] + 337) << 2) + c->r[5];
        c->r[5] = *H(ARG(0) + 2);
        ARG(0) = 0x15;
        *H(c->r[16] + 22) = (uint16_t)c->r[5];
        c->r[5] = 0xD; c->r[31] = 0x08913EECu; f_08822EAC(c);
        ARG(0) = c->r[2];
        c->r[5] = 1;
        if (ARG(0) != 0) {
            *B(ARG(0)) = 1;
            c->r[5] = 0x15;
            *B(ARG(0) + 1) = 0;
            c->r[6] = 0xD;
            *B(ARG(0) + 2) = 0x15;
            *B(ARG(0) + 3) = 0xD;
            c->r[5] = (uint32_t)S16(c->r[16] + 82);
            *W(ARG(0) + 88) = c->r[17];
            *H(ARG(0) + 82) = (uint16_t)c->r[5];
            *H(ARG(0) + 86) = (uint16_t)S8(c->r[17] + 337);
            c->r[5] = *W(c->r[17] + 164);
            *W(ARG(0) + 164) = c->r[5];
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08913F3Cu; f_088215C4(c);
    tail_s0_s1(c);
}

/* (fighter): 0x0886469C when 0x08862004 holds; until bit 7 of +75 is set 0x08861848; then the special
 * 0x0886AE04 (fighter, 0x3F), failing with +7 one up and the move 0x28; else +7 = 3, it faces away from
 * the 0x08821330 object when beyond its x + 0xC0 (with +373 set) or by bits 0..1 of +362 (bit 1 set faces
 * left), +0x33A = 2, +0x52 cleared, +0x53 = 0xE, +240 = 0x3C and the move 0x29 (s0 kept, 0x20 frame). */
SFA_FUNC(0891C00C, special_3f_face_29) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); c->r[31] = 0x0891C020u; f_08862004(c);
    if (c->r[2] != 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x0891C030u; f_0886469C(c);
        frame_s0_out(c);
        return;
    }
    int go = S8(c->r[16] + 75) < 0;
    ARG(0) = c->r[16];
    if (!go) { c->r[31] = 0x0891C048u; f_08861848(c); frame_s0_out(c); return; }
    c->r[5] = 0x3F; c->r[31] = 0x0891C058u; f_0886AE04(c);
    if (c->r[2] == 0) {
        c->r[5] = *B(c->r[16] + 7) + 1;
        ARG(0) = c->r[16];
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 0x28; c->r[31] = 0x0891C078u; f_088616EC(c);
        frame_s0_out(c);
        return;
    }
    c->r[5] = (uint32_t)S8(c->r[16] + 373);
    *B(c->r[16] + 7) = 3;
    if (c->r[5] != 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x0891C094u; f_08821330(c);
        c->r[5] = (uint32_t)S16(c->r[16] + 18);
        ARG(0) = (int32_t)((uint32_t)S16(c->r[2] + 18) + 0xC0) < (int32_t)c->r[5];
        int beyond = ARG(0) != 0;
        ARG(0) = 1;
        *B(c->r[16] + 11) = beyond ? 1 : 0;
    } else {
        ARG(0) = *H(c->r[16] + 362);
        c->r[5] = ARG(0) & 3;
        ARG(0) &= 2;
        if (c->r[5] != 0) {
            int left = ARG(0) != 0;
            ARG(0) = 1;
            *B(c->r[16] + 11) = left ? 1 : 0;
        }
    }
    ARG(0) = 2;
    c->r[5] = c->r[16] + 0x334;
    *H(c->r[5] + 6) = 2;
    ARG(0) = c->r[16] + 0x52;
    c->r[5] = 0xE;
    *B(ARG(0)) = 0;
    *B(ARG(0) + 1) = 0xE;
    *H(c->r[16] + 240) = 0x3C;
    ARG(0) = c->r[16];
    c->r[5] = 0x29; c->r[31] = 0x0891C110u; f_088616EC(c);
    frame_s0_out(c);
}

/* (fighter): with 0x08862004 holding it lands (y the floor +132, 0x0887C614, +73 and +20 cleared) and
 * 0x0886469C; until bit 7 of +75 is set 0x08861848; then the special 0x0886AE04 (fighter, 0x4C), failing
 * with +7 one up and the move 0x34; else +7 = 3, it faces away from the 0x08821330 object when beyond its
 * x + 0xC0 (as halves, with +373 set) or by bits 0..1 of +362, +100 cleared and the move 1 (s0, s1 kept,
 * 0x20 frame). */
SFA_FUNC(08923624, land_or_special_4c_face_1) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0); c->r[31] = 0x0892363Cu; f_08862004(c);
    if (c->r[2] != 0) {
        c->r[5] = (uint32_t)S16(c->r[16] + 132);
        ARG(0) = c->r[16];
        *H(c->r[16] + 22) = (uint16_t)c->r[5];
        c->r[31] = 0x0892371Cu; f_0887C614(c);
        *B(c->r[16] + 73) = 0;
        *H(c->r[16] + 20) = 0;
        ARG(0) = c->r[16]; c->r[31] = 0x0892372Cu; f_0886469C(c);
        tail_s0_s1(c);
        return;
    }
    int go = S8(c->r[16] + 75) < 0;
    ARG(0) = c->r[16];
    if (!go) { c->r[31] = 0x08923708u; f_08861848(c); tail_s0_s1(c); return; }
    c->r[5] = 0x4C; c->r[31] = 0x08923658u; f_0886AE04(c);
    if (c->r[2] == 0) {
        c->r[5] = *B(c->r[16] + 7) + 1;
        ARG(0) = c->r[16];
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 0x34; c->r[31] = 0x089236F8u; f_088616EC(c);
        tail_s0_s1(c);
        return;
    }
    c->r[5] = (uint32_t)S8(c->r[16] + 373);
    *B(c->r[16] + 7) = 3;
    c->r[17] = 1;
    if (c->r[5] != 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x08923678u; f_08821330(c);
        c->r[5] = (uint32_t)S16(c->r[16] + 18) & 0xFFFF;
        ARG(0) = ((uint32_t)S16(c->r[2] + 18) + 0xC0) & 0xFFFF;
        ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
        *B(c->r[16] + 11) = ARG(0) != 0 ? 1 : 0;
    } else {
        ARG(0) = *H(c->r[16] + 362);
        c->r[5] = ARG(0) & 3;
        ARG(0) &= 2;
        if (c->r[5] != 0) *B(c->r[16] + 11) = ARG(0) != 0 ? 0 : 1;
    }
    *W(c->r[16] + 100) = 0;
    ARG(0) = c->r[16];
    c->r[5] = 1; c->r[31] = 0x089236D8u; f_088616EC(c);
    tail_s0_s1(c);
}

/* (obj): with a shake (+37 or +78 of 0x092E1228) +9 = +77 / 2 and 0x088215C4; else while its owner (+88)
 * is at step 1.0.8 with +76 not negative it counts +0x52 down and follows (0x088219B0, the owner's
 * position, +9 = +77 / 2, 0x088215C4); otherwise +4 one up (s0, s1 kept, 0x20 frame). */
SFA_FUNC(0895B7B4, follow_owner_count_52) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S8(0x092E1228u + 37);
    c->r[5] = (uint32_t)S8(0x092E1228u + 78);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[6] | c->r[5];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    if (ARG(0) != 0) {
        c->r[5] = (uint32_t)((int32_t)S8(c->r[16] + 77) >> 1);
        ARG(0) = c->r[16];
        *B(c->r[16] + 9) = (uint8_t)c->r[5];
        c->r[31] = 0x0895B89Cu; f_088215C4(c);
        tail_s0_s1(c);
        return;
    }
    c->r[17] = *W(c->r[16] + 88);
    int follow = 0;
    ARG(0) = (uint32_t)S8(c->r[17] + 76);
    if ((int32_t)ARG(0) >= 0) {
        ARG(0) = *B(c->r[17] + 4);
        c->r[5] = 1;
        if (ARG(0) == c->r[5]) {
            ARG(0) = *B(c->r[17] + 5);
            if (ARG(0) == 0) {
                ARG(0) = *B(c->r[17] + 6);
                c->r[5] = 8;
                int at8 = ARG(0) == c->r[5];
                ARG(0) = c->r[16] + 0x52;
                if (at8) {
                    c->r[5] = (uint32_t)S8(ARG(0)) - 1;
                    c->r[6] = c->r[5] << 24;
                    *B(ARG(0)) = (uint8_t)c->r[5];
                    ARG(0) = (uint32_t)((int32_t)c->r[6] >> 24);
                    follow = (int32_t)ARG(0) >= 0;
                }
            }
        }
    }
    if (!follow) {
        ARG(0) = *B(c->r[16] + 4) + 1;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
        tail_s0_s1(c);
        return;
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0895B854u; f_088219B0(c);
    *H(c->r[16] + 18) = *H(c->r[17] + 18);
    c->r[5] = (uint32_t)S8(c->r[16] + 77);
    ARG(0) = (uint32_t)S16(c->r[17] + 22);
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    c->r[5] = (uint32_t)((int32_t)c->r[5] >> 1);
    *B(c->r[16] + 9) = (uint8_t)c->r[5];
    ARG(0) = c->r[16]; c->r[31] = 0x0895B878u; f_088215C4(c);
    tail_s0_s1(c);
}

/* (fighter): the mash counter: the high byte of +82 one down; while it lasts a fresh press (+760 low bits,
 * with +373 clear) counts the low byte on and sets +268 = ±1 by it, and the opponent's (+92) presses take
 * a further one off and set its +268; when it runs out +7 one up and the low byte copied to both halves;
 * then 0x0886DDCC (0x20 frame). */
SFA_FUNC(0897631C, mash_count_82_268) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 92);
    c->r[6] = (uint32_t)S16(ARG(0) + 82) - 0x100;
    *H(ARG(0) + 82) = (uint16_t)c->r[6];
    c->r[6] &= 0xFF00;
    *W(c->r[29] + 16) = c->r[31];
    int out = c->r[6] == 0;
    if (!out) {
        c->r[6] = (uint32_t)S8(ARG(0) + 373);
        if (c->r[6] == 0) {
            c->r[6] = *H(ARG(0) + 760) & 0xF;
            if (c->r[6] != 0) {
                c->r[6] = (uint32_t)S16(ARG(0) + 82);
                c->r[7] = (c->r[6] + 1) & 0xFF;
                c->r[6] = (c->r[6] & 0xFF00) | c->r[7];
                *H(ARG(0) + 82) = (uint16_t)c->r[6];
                c->r[7] = (uint32_t)S16(ARG(0) + 82) & 1;
                c->r[6] = c->r[7] != 0 ? 1 : 0xFFFFFFFFu;
                *H(ARG(0) + 268) = (uint16_t)c->r[6];
            }
        }
        c->r[6] = (uint32_t)S8(c->r[5] + 373);
        if (c->r[6] == 0) {
            c->r[6] = *H(c->r[5] + 760) & 0xF;
            if (c->r[6] != 0) {
                c->r[6] = (uint32_t)S16(ARG(0) + 82) - 0x100;
                *H(ARG(0) + 82) = (uint16_t)c->r[6];
                c->r[6] &= 0xFF00;
                if (c->r[6] == 0) {
                    out = 1;
                } else {
                    c->r[7] = (uint32_t)S16(ARG(0) + 82) & 1;
                    c->r[6] = c->r[7] != 0 ? 0xFFFFFFFFu : 1;
                    *H(c->r[5] + 268) = (uint16_t)c->r[6];
                }
            }
        }
        if (!out) {
            c->r[31] = 0x089763E0u; f_0886DDCC(c);
            frame_out(c);
            return;
        }
    }
    c->r[5] = *B(ARG(0) + 7);
    c->r[6] = (uint32_t)S16(ARG(0) + 82) & 0xFF;
    c->r[5] += 1;
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    c->r[5] = c->r[6] | (c->r[6] << 8);
    *H(ARG(0) + 82) = (uint16_t)c->r[5];
    c->r[31] = 0x0897640Cu; f_0886DDCC(c);
    frame_out(c);
}

void f_08863A50(Cpu *c); void f_0886DEC8(Cpu *c); void f_0882E1A0(Cpu *c); void f_0886B164(Cpu *c);
void f_088D3140(Cpu *c); void f_0886BB1C(Cpu *c); void f_0886E3CC(Cpu *c); void f_0886B68C(Cpu *c);

/* (obj): placed by its owner 0x46 behind, moving back (-0x10000), with the word +4 of 0x08AA2F24. */
SFA_FUNC(089B2F08, place_by_owner_46_57_back_2f24) {
    static const uint32_t b[2] = { 0x089B2FDCu, 0x089B2FE4u };
    place_by_owner_46_57_at(c, 0xFFFFFFBAu, 0xFFFF0000u, 0x08AA2F24u + 4, b);
}

/* (fighter): +7 = 3, +192 and +235 = 1, 0x08863A50 and 0x0886CA2C (fighter, +194); with +193 set the
 * move side + 0x15 (0x1B in the air, +78); else with bit 7 of +0x338 the triple (0, 0x5F, 8) into
 * 0x08B03FC0 and to 0x0897B4FC and the move side + 0x29 (0x2C in the air), or side + 0x12 (0x18) (s0
 * kept, 0x20 frame). */
SFA_FUNC(0897BA3C, start_triple_3fc0_by_338) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 3;
    c->r[5] = 1;
    *B(c->r[16] + 7) = 3;
    *B(c->r[16] + 192) = 1;
    *B(c->r[16] + 235) = 1;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x0897BA68u; f_08863A50(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; c->r[31] = 0x0897BA74u; f_0886CA2C(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 193);
    int b193 = ARG(0) != 0;
    ARG(0) = c->r[16] + 0x334;
    if (!b193) {
        ARG(0) = (uint32_t)S8(ARG(0) + 4) & 0x80;
        int trip = ARG(0) != 0;
        ARG(0) = 0x08B00000u;
        if (trip) {
            *W(0x08B03FC0u) = 0;
            c->r[5] = 0x5F;
            *W(0x08B03FC4u) = 0x5F;
            c->r[6] = 8;
            *W(0x08B03FC8u) = 8;
            c->r[6] = 0x5F;
            c->r[7] = 8;
            ARG(0) = c->r[16];
            c->r[5] = 0; c->r[31] = 0x0897BAC0u; f_0897B4FC(c);
            c->r[6] = (uint32_t)S8(c->r[16] + 78);
            ARG(0) = c->r[6] != 0 ? 0x2C : 0x29;
        } else {
            c->r[6] = (uint32_t)S8(c->r[16] + 78);
            ARG(0) = c->r[6] != 0 ? 0x18 : 0x12;
        }
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        c->r[5] = ARG(0) + c->r[5];
    } else {
        c->r[6] = (uint32_t)S8(c->r[16] + 78);
        ARG(0) = c->r[6] != 0 ? 0x18 : 0x12;
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        ARG(0) = (ARG(0) + 3) & 0xFFFF;
        c->r[5] = ARG(0) + c->r[5];
    }
    c->r[5] &= 0xFFFF;
    ARG(0) = c->r[16]; c->r[31] = 0x0897BB24u; f_08861674(c);
    frame_s0_out(c);
}

/* (fighter): while +77 is clear 0x08861848; then with 0x0886A6D4 (fighter, 0x4A, or 0x4B with +193 set)
 * failing +7 one up and 0x08861848; else it faces right unless beyond the 0x08821330 object's x + 0xC0
 * (with +373 set) or turns by bit 0 of +752, then +7 = 7, turned once more and the move 0x1D with +193
 * set, else +7 = 3 and the move 0x1E, and 0x0886DEC8 (s0 kept, 0x20 frame). */
SFA_FUNC(08991F50, special_4a_4b_turn_1d_1e) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x08991F70u; f_08861848(c);
        frame_s0_out(c);
        return;
    }
    c->r[5] = S8(c->r[16] + 193) != 0 ? 0x4B : 0x4A;
    ARG(0) = c->r[16]; c->r[31] = 0x08991F94u; f_0886A6D4(c);
    if (c->r[2] == 0) {
        c->r[5] = *B(c->r[16] + 7) + 1;
        ARG(0) = c->r[16];
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[31] = 0x08992048u; f_08861848(c);
        frame_s0_out(c);
        return;
    }
    if (S8(c->r[16] + 373) != 0) {
        *B(c->r[16] + 11) = 0;
        ARG(0) = c->r[16]; c->r[31] = 0x08991FB4u; f_08821330(c);
        c->r[5] = (uint32_t)S16(c->r[16] + 18);
        c->r[5] = (int32_t)((uint32_t)S16(c->r[2] + 18) + 0xC0) < (int32_t)c->r[5];
        ARG(0) = (uint32_t)S8(c->r[16] + 193);
        if (c->r[5] == 0) { c->r[5] = 1; *B(c->r[16] + 11) = 1; }
    } else {
        c->r[5] = *H(c->r[16] + 752) & 1;
        ARG(0) = (uint32_t)S8(c->r[16] + 193);
        if (c->r[5] != 0) {
            c->r[5] = *B(c->r[16] + 11) ^ 1;
            *B(c->r[16] + 11) = (uint8_t)c->r[5];
        }
    }
    int b193 = ARG(0) != 0;
    ARG(0) = 3;
    if (b193) {
        ARG(0) = *B(c->r[16] + 11);
        c->r[5] = 7;
        *B(c->r[16] + 7) = 7;
        ARG(0) ^= 1;
        *B(c->r[16] + 11) = (uint8_t)ARG(0);
        ARG(0) = 0x1D;
    } else {
        *B(c->r[16] + 7) = 3;
        ARG(0) = 0x1E;
    }
    c->r[5] = ARG(0);
    ARG(0) = c->r[16]; c->r[31] = 0x08992028u; f_088616EC(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08992030u; f_0886DEC8(c);
    frame_s0_out(c);
}

/* (fighter): the count +0x339 one down; on 0 0x0886E3CC (9, 4) for its opponent (+92) and itself, +7 one
 * up, 0x0886B68C (fighter, 0x66), 0x0882E1A0, 0x08861848, the opponent's +698 = 1 and 0x0886B164
 * (fighter, 0x5D); else every fourth frame (+82) 0x0886B68C (fighter, 0x69 or 0x6A by chance) and the same
 * 0x0886E3CC pair (s0, s1 kept, 0x20 frame). */
SFA_FUNC(089AD548, count_339_hits_66) {
    c->r[29] -= 0x20;
    c->r[5] = ARG(0) + 0x334;
    c->r[6] = (uint32_t)S8(c->r[5] + 5);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[6] - 1;
    c->r[6] = ARG(0) << 24;
    *B(c->r[5] + 5) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[6] >> 24);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    if (ARG(0) != 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 82) + 1;
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
        ARG(0) = (uint32_t)S16(c->r[16] + 82) & 3;
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
        ARG(0) = (uint32_t)S16(c->r[16] + 82);
        if (ARG(0) == 0) {
            c->r[17] = 0x6A; c->r[31] = 0x089AD60Cu; f_08821368(c);
            ARG(0) = c->r[2] & 1;
            if (ARG(0) != 0) c->r[17] = 0x69;
            ARG(0) = c->r[16];
            c->r[5] = c->r[17]; c->r[31] = 0x089AD624u; f_0886B68C(c);
            ARG(0) = *W(c->r[16] + 92);
            c->r[5] = 9;
            c->r[6] = 4; c->r[31] = 0x089AD634u; f_0886E3CC(c);
            ARG(0) = c->r[16];
            c->r[5] = 9;
            c->r[6] = 4; c->r[31] = 0x089AD644u; f_0886E3CC(c);
        }
        tail_s0_s1(c);
        return;
    }
    ARG(0) = *W(c->r[16] + 92);
    c->r[5] = 9;
    c->r[6] = 4; c->r[31] = 0x089AD58Cu; f_0886E3CC(c);
    ARG(0) = c->r[16];
    c->r[5] = 9;
    c->r[6] = 4; c->r[31] = 0x089AD59Cu; f_0886E3CC(c);
    c->r[5] = *B(c->r[16] + 7) + 1;
    ARG(0) = c->r[16];
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    c->r[5] = 0x66; c->r[31] = 0x089AD5B4u; f_0886B68C(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089AD5BCu; f_0882E1A0(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089AD5C4u; f_08861848(c);
    ARG(0) = *W(c->r[16] + 92);
    c->r[5] = 1;
    *B(ARG(0) + 698) = 1;
    ARG(0) = c->r[16];
    c->r[5] = 0x5D; c->r[31] = 0x089AD5DCu; f_0886B164(c);
    tail_s0_s1(c);
}

/* Two copies: the fighter (a0): +7 one up, +235 = 1, +11 = +697, 0x08863114 and 0x0886CA2C (fighter,
 * +194); then the pose by 0x088D3A64: with +373 clear and +386 = 1 side * 2 + base (one more with bit 0 of
 * +290 clear); else by side and +508 below its threshold (the lower pose) or not (one more): sides 0..2
 * from their pair, above 2 → 0, below 0 the side (s0, s1 kept, 0x20 frame). */
static void pose_by_side_508_at(Cpu *c, uint32_t base, uint32_t lo0, int32_t thr0, uint32_t lo1, int32_t thr1,
                               uint32_t lo2, int32_t thr2, const uint32_t *b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 1;
    ARG(0) = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 235) = 1;
    *B(c->r[16] + 11) = (uint8_t)ARG(0);
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = b[0]; f_08863114(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; c->r[31] = b[1]; f_0886CA2C(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 373);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    if (c->r[5] == 0 && (uint32_t)S8(c->r[16] + 386) == c->r[17]) {
        c->r[5] = *H(c->r[16] + 290) & 1;
        ARG(0) += ARG(0) + base;
        if (c->r[5] == 0) ARG(0) += 1;
        c->r[5] = ARG(0);
    } else {
        int32_t side = (int32_t)ARG(0);
        c->r[5] = side < 2;
        if (side > 0) {
            ARG(0) = side < 3;
            if (side == 1) {
                c->r[5] = (int32_t)S16(c->r[16] + 508) < thr1;
                ARG(0) = c->r[5] != 0 ? lo1 : lo1 + 1;
                c->r[5] = ARG(0);
            } else if (side == 2) {
                c->r[5] = (int32_t)S16(c->r[16] + 508) < thr2;
                ARG(0) = c->r[5] != 0 ? lo2 : lo2 + 1;
                c->r[5] = ARG(0);
            } else {
                c->r[5] = ARG(0);
            }
        } else if (side < 0) {
            c->r[5] = ARG(0);
        } else {
            c->r[5] = (int32_t)S16(c->r[16] + 508) < thr0;
            ARG(0) = c->r[5] != 0 ? lo0 : lo0 + 1;
            c->r[5] = ARG(0);
        }
    }
    ARG(0) = c->r[16]; c->r[31] = b[2]; f_088D3A64(c);
    tail_s0_s1(c);
}

/* (fighter): 0x088D3EC0; with bit 7 of +75 set 0x0886469C; else with +373 clear, at +123 with the press
 * bit 6 (from +832 when set (cleared) or +760) and the direction 1 in +752: +7 = 7, +123 cleared, +194 =
 * 2, +235 = 1, +11 = +697, 0x08863114, 0x0886CA2C (fighter, +194), +96 = 0x1C0000 (no drag), 0x088D3140
 * and the move 0x22; otherwise with 0x0886BB1C holding +7 cleared and +567 = -1 (s0 kept, 0x20 frame). */
SFA_FUNC(089BFC80, press_40_fwd_dash_22) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); c->r[31] = 0x089BFC94u; f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x089BFCA8u; f_0886469C(c);
        frame_s0_out(c);
        return;
    }
    int go = S8(c->r[16] + 373) == 0 && S8(c->r[16] + 123) != 0;
    if (go) {
        ARG(0) = *W(c->r[16] + 832);
        if (ARG(0) != 0) {
            *W(c->r[16] + 832) = 0;
            ARG(0) = (ARG(0) & 0xFFFF) & 0x40;
        } else {
            ARG(0) = *H(c->r[16] + 760) & 0x40;
        }
        go = ARG(0) != 0;
    }
    if (go) {
        c->r[5] = *H(c->r[16] + 752) & 0xF;
        ARG(0) = 1;
        go = c->r[5] == ARG(0);
        c->r[5] = 7;
    }
    if (!go) {
        ARG(0) = c->r[16]; c->r[31] = 0x089BFD08u; f_0886BB1C(c);
        ARG(0) = 0xFFFFFFFFu;
        if (c->r[2] != 0) {
            *B(c->r[16] + 7) = 0;
            *B(c->r[16] + 567) = 0xFF;
        }
        frame_s0_out(c);
        return;
    }
    *B(c->r[16] + 7) = 7;
    *B(c->r[16] + 123) = 0;
    c->r[5] = 2;
    c->r[6] = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 194) = 2;
    *B(c->r[16] + 235) = 1;
    *B(c->r[16] + 11) = (uint8_t)c->r[6];
    ARG(0) = c->r[16]; c->r[31] = 0x089BFD40u; f_08863114(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; c->r[31] = 0x089BFD4Cu; f_0886CA2C(c);
    *W(c->r[16] + 96) = 0x1C0000;
    *W(c->r[16] + 104) = 0;
    ARG(0) = c->r[16]; c->r[31] = 0x089BFD60u; f_088D3140(c);
    ARG(0) = c->r[16];
    c->r[5] = 0x22; c->r[31] = 0x089BFD6Cu; f_08861674(c);
    frame_s0_out(c);
}

void f_0881C354(Cpu *c); void f_0881A8E0(Cpu *c); void f_0881AB28(Cpu *c); void f_089DA5DC(Cpu *c);
void f_089CCEC0(Cpu *c); void f_08821A64(Cpu *c);

/* (tail, a0 a look, s0 a half, s1 a fighter, s2 the round, s3 the other fighter): s1 takes its look by
 * 0x0881C354 (look 0x90) or 0x0881A8E0 / 0x0881AB28 (by its +155) with the slots at 0x092E8A00; then as
 * the round tail 0x08819F4C for s3 (at its step 0 its +3 from the half + 0xD0, else by its look with the
 * slots near 0x092E8A00 while bit 2 of the round's +123 is set); then the caller's s0..s4 and ra back and
 * its 0x30 frame gone. */
SFA_FUNC(08819F04, round_tail_look_c354) {
    c->r[5] = ARG(0);
    c->r[6] = 0x90;
    ARG(0) = 0x092E8A00u;
    if (c->r[5] == c->r[6]) {
        c->r[5] = ARG(0);
        ARG(0) = c->r[17]; c->r[31] = 0x08819F24u; f_0881C354(c);
    } else {
        c->r[5] = (uint32_t)S8(c->r[17] + 155);
        int none = c->r[5] == 0;
        c->r[5] = ARG(0);
        ARG(0) = c->r[17];
        if (none) { c->r[31] = 0x08819F58u; f_0881AB28(c); }
        else { c->r[31] = 0x08819F44u; f_0881A8E0(c); }
    }
    ARG(0) = *B(c->r[19] + 7);
    if (ARG(0) == 0) {
        c->r[5] = (uint32_t)S16(c->r[16]);
        ARG(0) += 1;
        c->r[5] = (c->r[5] & 0xFF) + 0xD0;
        *B(c->r[19] + 3) = (uint8_t)c->r[5];
        *B(c->r[19] + 7) = (uint8_t)ARG(0);
    } else {
        ARG(0) = *B(c->r[18] + 123) & 4;
        if (ARG(0) != 0) {
            c->r[5] = *B(c->r[19] + 3);
            ARG(0) = 0x092E8A00u;
            c->r[6] = 0xE5;
            if (c->r[5] == c->r[6]) {
                c->r[5] = ARG(0) + 0x4400;
                ARG(0) = c->r[19]; c->r[31] = 0x08819FB4u; f_0881AB28(c);
            } else {
                c->r[6] = 0xF0;
                int f0 = c->r[5] == c->r[6];
                c->r[5] = ARG(0) + 0x5400;
                if (f0) {
                    ARG(0) = c->r[19]; c->r[31] = 0x08819FD0u; f_0881AB28(c);
                } else {
                    c->r[5] = (uint32_t)S8(c->r[19] + 155);
                    int none = c->r[5] == 0;
                    ARG(0) += 0x4000;
                    c->r[5] = ARG(0);
                    ARG(0) = c->r[19];
                    if (none) { c->r[31] = 0x0881A004u; f_0881AB28(c); }
                    else { c->r[31] = 0x08819FF0u; f_0881A8E0(c); }
                }
            }
        }
    }
    for (int k = 0; k < 5; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}

/* (tail, a0 a cursor, a1 a count, s0 the slot, s1 the state, s2 the fighter, s3 a row, s4 a value):
 * the row moves on by the fighter's side (+337 bit 1) and state +79 (0x2A, 0x54, 0x7E or 0xA8 with
 * fewer than 3, 0x54 at 3); its byte at 0x08A0F434 (when the slot is the cursor only with +79 below 7)
 * goes to +371 when set; +430 = 1 when +371 is the value and the look +338 is 0xA, else cleared; then
 * the caller's s0..s4 (+0..+16) and ra (+20) back and its 0x20 frame gone. */
SFA_FUNC(08831670, row_371_430_tail) {
    c->r[6] = (int32_t)c->r[5] < 3;
    int three = (int32_t)c->r[5] < 4;
    c->r[5] = three;
    if (c->r[6] != 0) {
        c->r[5] = (uint32_t)S8(c->r[18] + 337) & 2;
        if (c->r[5] == 0) {
            c->r[19] += 0x2A;
        } else {
            c->r[5] = (uint32_t)S8(c->r[17] + 79);
            c->r[6] = 6;
            int six = c->r[5] == c->r[6];
            c->r[5] = 0x11;
            if (six) c->r[19] += 0xA8;
            else if (c->r[16] != c->r[5]) c->r[19] += 0x54;
            else c->r[19] += 0x7E;
        }
    } else if (three) {
        c->r[5] = (uint32_t)S8(c->r[18] + 337) & 2;
        if (c->r[5] != 0) c->r[19] += 0x54;
    }
    int cursor = c->r[16] == ARG(0);
    ARG(0) = 0x08A10000u;
    int look = 1;
    if (cursor) {
        ARG(0) = (int32_t)S8(c->r[17] + 79) < 7;
        look = ARG(0) != 0;
        ARG(0) = 0x08A10000u;
    }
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
    c->r[16] = *W(c->r[29]);
    c->r[17] = *W(c->r[29] + 4);
    c->r[18] = *W(c->r[29] + 8);
    c->r[19] = *W(c->r[29] + 12);
    c->r[20] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x088D3EC0; at +77 (cleared) +7 one up, +828 = 0x24 and 0x088D2E04 (fighter, 0x11 for the
 * lowest held button of bits 4..9 of +362 being the 2nd, 4th or 6th (or, with +373 set or none held, a
 * roll of 0x08821368 mod 6 at 1, 3 or 5), else 0x10) (s0 kept, 0x20 frame). */
SFA_FUNC(089C7B30, roll_button_2e04_10_11) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); c->r[31] = 0x089C7B44u; f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) { frame_s0_out(c); return; }
    *B(c->r[16] + 77) = 0;
    ARG(0) = *B(c->r[16] + 7) + 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    c->r[31] = 0x089C7B64u; f_08821368(c);
    ARG(0) = 6;
    DIV(c, c->r[2], ARG(0));
    c->r[5] = (uint32_t)S8(c->r[16] + 373);
    ARG(0) = 0x24;
    c->r[6] = (uint32_t)(int32_t)(int16_t)c->hi;
    if (c->r[5] == 0) {
        static const uint32_t bits[5] = { 0x10, 0x20, 0x40, 0x80, 0x100 };
        uint32_t v = *H(c->r[16] + 362) & 0x3F0;
        c->r[5] = v;
        c->r[7] = v & 0x10;
        int k;
        for (k = 0; k < 5; k++) {
            int hit = c->r[7] != 0;
            if (k < 4) c->r[7] = v & bits[k + 1];
            else c->r[5] = v & 0x200;
            if (hit) { c->r[6] = (uint32_t)k; break; }
        }
        if (k == 5 && c->r[5] != 0) c->r[6] = 5;
    }
    c->r[5] = 5;
    int odd = c->r[6] == 5 || c->r[6] == 3 || c->r[6] == 1;
    c->r[5] = c->r[6] == 5 ? 3 : 1;
    *W(c->r[16] + 828) = ARG(0);
    ARG(0) = c->r[16];
    c->r[5] = odd ? 0x11 : 0x10; c->r[31] = odd ? 0x089C7C30u : 0x089C7C18u; f_088D2E04(c);
    frame_s0_out(c);
}

/* (obj): one step on (+4), +0x52 = +73 - 1 and +0x53 cleared; its speed (+96, +100), position (+18,
 * +22) and target (+112, +114) split into high (& 0xFF00 >> 4) and low (& 0xFF) halves in the table at
 * 0x08B0431C (position first, then target, then speed); then 0x089DA5DC (0x20 frame). */
SFA_FUNC(089D9CA8, split_pos_431c_a5dc) {
    c->r[29] -= 0x20;
    c->r[7] = (uint32_t)S8(ARG(0) + 73);
    *B(ARG(0) + 4) = (uint8_t)(*B(ARG(0) + 4) + 1);
    c->r[6] = c->r[7] - 1;
    c->r[7] = ARG(0) + 0x52;
    *B(c->r[7]) = (uint8_t)c->r[6];
    *B(c->r[7] + 1) = 0;
    c->r[7] = 0x08B00000u;
    c->r[8] = c->r[7] + 0x431C;
    c->r[6] = *W(ARG(0) + 96);
    *H(c->r[8] + 16) = (uint16_t)((int32_t)(c->r[6] & 0xFF00) >> 4);
    *H(c->r[8] + 18) = (uint16_t)(*W(ARG(0) + 96) & 0xFF);
    c->r[6] = *W(ARG(0) + 100);
    *H(c->r[8] + 20) = (uint16_t)((int32_t)(c->r[6] & 0xFF00) >> 4);
    *H(c->r[8] + 22) = (uint16_t)(*W(ARG(0) + 100) & 0xFF);
    static const uint32_t src[4] = { 18, 22, 112, 114 };
    for (int k = 0; k < 4; k++) {
        c->r[6] = (uint32_t)S16(ARG(0) + src[k]);
        *H(c->r[8] + 4 * k) = (uint16_t)((int32_t)(c->r[6] & 0xFF00) >> 4);
        c->r[6] = (uint32_t)S16(ARG(0) + src[k]) & 0xFF;
        *H(c->r[8] + 4 * k + 2) = (uint16_t)c->r[6];
    }
    *W(c->r[29] + 16) = c->r[31];
    c->r[31] = 0x089D9D84u; f_089DA5DC(c);
    frame_out(c);
}

/* (obj, entry): the object takes +86 and +171 from the fighter slot (0x092E4338, else 0x092E3EA0) whose
 * look +338 matches its +73 (and 0x089CCEC0 when that look is 0x29; with neither matching its +86 from
 * 0x092E3EA0, or 0x092E4338 when that one's look is 0xA), +164 = 1 and 0x08821A64 (obj, the entry's word
 * in the +272 table of 0x09358BE0) (s0, s1 kept, 0x20 frame). */
SFA_FUNC(089DC0A8, take_slot_by_73_1a64) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = c->r[5];
    ARG(0) = 0x092E4338u;
    c->r[5] = (uint32_t)S8(c->r[16] + 73);
    c->r[6] = (uint32_t)S8(ARG(0) + 338);
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] &= 0xFFFF;
    if (c->r[5] == c->r[6]) {
        c->r[5] = *H(ARG(0) + 86);
        c->r[6] = 0x29;
        *H(c->r[16] + 86) = (uint16_t)c->r[5];
        c->r[5] = (uint32_t)S8(ARG(0) + 171);
        *B(c->r[16] + 171) = (uint8_t)c->r[5];
        ARG(0) = (uint32_t)S8(ARG(0) + 338);
        int same = ARG(0) == c->r[6];
        ARG(0) = 1;
        if (same) { ARG(0) = c->r[16]; c->r[31] = 0x089DC100u; f_089CCEC0(c); ARG(0) = 1; }
    } else {
        c->r[6] = 0x092E3EA0u;
        c->r[7] = c->r[5];
        c->r[5] = (uint32_t)S8(c->r[6] + 338);
        int same = c->r[7] == c->r[5];
        c->r[7] = 0xA;
        if (same) {
            ARG(0) = *H(c->r[6] + 86);
            c->r[5] = 0x29;
            *H(c->r[16] + 86) = (uint16_t)ARG(0);
            ARG(0) = (uint32_t)S8(c->r[6] + 171);
            *B(c->r[16] + 171) = (uint8_t)ARG(0);
            ARG(0) = (uint32_t)S8(c->r[6] + 338);
            int look29 = ARG(0) == c->r[5];
            ARG(0) = 1;
            if (look29) { ARG(0) = c->r[16]; c->r[31] = 0x089DC148u; f_089CCEC0(c); ARG(0) = 1; }
        } else {
            ARG(0) = c->r[5] != c->r[7] ? *H(c->r[6] + 86) : *H(ARG(0) + 86);
            *H(c->r[16] + 86) = (uint16_t)ARG(0);
            ARG(0) = 1;
        }
    }
    *W(c->r[16] + 164) = 1;
    c->r[6] = *W(0x09358BE0u + 272);
    c->r[5] = *W(c->r[6] + (c->r[17] << 2));
    ARG(0) = c->r[16]; c->r[31] = 0x089DC194u; f_08821A64(c);
    tail_s0_s1(c);
}

/* (tail, a0 a count, s0 the request, s4 a bank number): with a count below the header word (the
 * request's +4) and the header 'PPHD' (0x44485050) with a size (+8) below 4096, bank s4 of the 0x1204-byte
 * banks at 0x08ACCEE0 gets its entry count (+20 - +16 + 1 of its +24 header) in +4096 and the offset of
 * each entry (its +8 stride from +0x20) from +4100; then the request's callback (+12, not 0 or -1) with
 * its +16; r2 = 0 and the caller's s0..s5 and ra back and its 0x30 frame gone. */
SFA_FUNC(089E2D34, bank_index_pphd_then_callback) {
    c->r[5] = *W(c->r[16] + 4);
    c->r[6] = ARG(0);
    ARG(0) = *W(c->r[5]);
    c->r[5] = (int32_t)c->r[6] < (int32_t)ARG(0);
    int below = c->r[5] != 0;
    c->r[5] = 0x44480000u;
    if (below) {
        c->r[5] += 0x5050;
        if (ARG(0) == c->r[5]) {
            ARG(0) = (int32_t)*W(c->r[16] + 8) < 4096;
            int fits = ARG(0) != 0;
            ARG(0) = c->r[20] << 2;
            if (fits) {
                c->r[5] = ARG(0);
                ARG(0) <<= 7;
                c->r[20] = c->r[5] + ARG(0);
                ARG(0) <<= 3;
                c->r[20] += ARG(0);
                ARG(0) = 0x08ACCEE0u;
                c->r[8] = c->r[20] + ARG(0);
                c->r[5] = *W(c->r[8] + 24);
                c->r[5] = c->r[20] + c->r[5] + ARG(0);
                c->r[6] = *W(c->r[5] + 20);
                c->r[9] = *W(c->r[5] + 16);
                c->r[7] = 0;
                c->r[6] = c->r[6] - c->r[9] + 1;
                *W(c->r[8] + 4096) = c->r[6];
                c->r[8] = (int32_t)c->r[7] < (int32_t)c->r[6];
                int any = c->r[8] != 0;
                c->r[8] = ARG(0);
                if (any) {
                    ARG(0) = c->r[5] + 0x20;
                    c->r[20] += c->r[8];
                    do {
                        c->r[8] = *W(c->r[5] + 8);
                        { int64_t m = (int64_t)(int32_t)c->r[8] * (int32_t)c->r[7]; c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32); }
                        c->r[7] += 1;
                        c->r[8] = (int32_t)c->r[7] < (int32_t)c->r[6];
                        c->r[9] = ARG(0) + c->lo;
                        *W(c->r[20] + 4100) = c->r[9];
                        c->r[20] += 4;
                    } while (c->r[8] != 0);
                }
            }
        }
    }
    ARG(0) = *W(c->r[16] + 12);
    c->r[5] = 0xFFFFFFFFu;
    if (ARG(0) != 0) {
        int none = ARG(0) == c->r[5];
        c->r[5] = ARG(0);
        if (!none) {
            ARG(0) = *W(c->r[16] + 16);
            c->r[31] = 0x089E2E00u; rt_call_indirect(c, c->r[5]);
        }
    }
    c->r[2] = 0;
    for (int k = 0; k < 6; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 40);
    c->r[29] += 0x30;
}

void f_08864888(Cpu *c); void f_08864740(Cpu *c);

/* (obj): +128 one up, +93, +56, +1, +3, +12 and +24 cleared, +55 = 7, +136 = 0x80; with +94 clear the
 * box (0xA8, 0x8C)-(0x30, 0x10) and fades 0x76 / 0x76 / 0xBC, else (0x98, 0x98)-(0x50, 0x38) and 0x80 /
 * 0 / 0x80. */
SFA_FUNC(088460D4, panel_box_by_94) {
    *B(ARG(0) + 128) = (uint8_t)(*B(ARG(0) + 128) + 1);
    *B(ARG(0) + 93) = 0;
    *B(ARG(0) + 55) = 7;
    *B(ARG(0) + 56) = 0;
    *B(ARG(0) + 1) = 0;
    c->r[5] = 0x80;
    *B(ARG(0) + 3) = 0;
    *B(ARG(0) + 136) = 0x80;
    *H(ARG(0) + 12) = 0;
    c->r[6] = (uint32_t)S16(ARG(0) + 94);
    *H(ARG(0) + 24) = 0;
    if (c->r[6] == 0) {
        for (int k = 0; k < 4; k++) {
            *B(ARG(0) + 36 + k) = 0x76;
            *B(ARG(0) + 42 + k) = 0x76;
            *B(ARG(0) + 48 + k) = 0xBC;
        }
        *H(ARG(0) + 14) = 0x30;
        *H(ARG(0) + 26) = 0x10;
        *H(ARG(0) + 6) = 0xA8;
        *H(ARG(0) + 10) = 0x8C;
        c->r[5] = 0xA8;
        c->r[6] = 0x8C;
        return;
    }
    for (int k = 0; k < 4; k++) {
        *B(ARG(0) + 36 + k) = 0x80;
        *B(ARG(0) + 42 + k) = 0;
        *B(ARG(0) + 48 + k) = 0x80;
    }
    *H(ARG(0) + 14) = 0x50;
    *H(ARG(0) + 26) = 0x38;
    *H(ARG(0) + 6) = 0x98;
    *H(ARG(0) + 10) = 0x98;
    c->r[5] = 0x38;
    c->r[6] = 0x98;
}

/* (fighter): with +373 set 0x08864740 once bit 7 of +75 is set, else +11 = +697 and 0x08861848;
 * otherwise the first of these checks that holds runs its action: 0x08863B40 → 0x08863D4C, 0x088639C0 →
 * 0x088639CC, 0x08861E94 → 0x08861EDC, 0x08862484 → +7 = 2, +696 = 1, +11 = +697 and 0x0886163C (fighter,
 * 0x19), 0x08861D5C → 0x08861D78; failing all the same as with +373 set (s0 kept, 0x20 frame). */
SFA_FUNC(0885BD70, idle_air_checks_3b40_1d5c) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 373);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    uint32_t ra1, ra2;
    if (c->r[5] != 0) {
        ra1 = 0x0885BE88u; ra2 = 0x0885BE9Cu;
    } else {
        ARG(0) = c->r[16]; c->r[31] = 0x0885BD90u; f_08863B40(c);
        if (c->r[2] != 0) { ARG(0) = c->r[16]; c->r[31] = 0x0885BDA0u; f_08863D4C(c); frame_s0_out(c); return; }
        ARG(0) = c->r[16]; c->r[31] = 0x0885BDB0u; f_088639C0(c);
        if (c->r[2] != 0) { ARG(0) = c->r[16]; c->r[31] = 0x0885BDC0u; f_088639CC(c); frame_s0_out(c); return; }
        ARG(0) = c->r[16]; c->r[31] = 0x0885BDD0u; f_08861E94(c);
        if (c->r[2] != 0) { ARG(0) = c->r[16]; c->r[31] = 0x0885BDE0u; f_08861EDC(c); frame_s0_out(c); return; }
        ARG(0) = c->r[16]; c->r[31] = 0x0885BDF0u; f_08862484(c);
        int hit = c->r[2] != 0;
        ARG(0) = 2;
        if (hit) {
            *B(c->r[16] + 7) = 2;
            c->r[5] = 1;
            ARG(0) = (uint32_t)S8(c->r[16] + 697);
            *B(c->r[16] + 696) = 1;
            *B(c->r[16] + 11) = (uint8_t)ARG(0);
            ARG(0) = c->r[16];
            c->r[5] = 0x19; c->r[31] = 0x0885BE18u; f_0886163C(c);
            frame_s0_out(c);
            return;
        }
        ARG(0) = c->r[16]; c->r[31] = 0x0885BE28u; f_08861D5C(c);
        if (c->r[2] != 0) { ARG(0) = c->r[16]; c->r[31] = 0x0885BE38u; f_08861D78(c); frame_s0_out(c); return; }
        ra1 = 0x0885BE54u; ra2 = 0x0885BE68u;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 75) & 0x80;
    if (ARG(0) != 0) {
        ARG(0) = c->r[16]; c->r[31] = ra1; f_08864740(c);
    } else {
        c->r[5] = (uint32_t)S8(c->r[16] + 697);
        ARG(0) = c->r[16];
        *B(c->r[16] + 11) = (uint8_t)c->r[5];
        c->r[31] = ra2; f_08861848(c);
    }
    frame_s0_out(c);
}

/* (obj): for the looks +3 of 5..12 the jump table at 0x089FFE70 (0x089FFE90 with +8 of 0x08B02E3C set)
 * gives +13 and +84 = the half +4 (+6) of 0x08B02E3C + the look + 0xC1 or 0xBD; then +84 wraps down by
 * 0x26 from 236. */
SFA_FUNC(088C2928, label_by_look_2e3c) {
    c->r[6] = 0x08B02E3Cu;
    c->r[7] = (uint32_t)S16(c->r[6] + 8);
    c->r[5] = *B(ARG(0) + 3);
    int second = c->r[7] != 0;
    c->r[7] = c->r[5] - 5;
    c->r[8] = c->r[7] < 8u;
    if (c->r[8] == 0) {
        c->r[5] = *H(ARG(0) + 84);
    } else {
        c->r[7] <<= 2;
        c->r[1] = *W(0x08A00000u + c->r[7] + (second ? 0xFFFFFE90u : 0xFFFFFE70u));
        uint32_t half = second ? 6 : 4;
        uint32_t add;
        switch (c->r[1]) {
        case 0x088C2964u: if (second) goto bad; c->r[7] = 5; add = 0xC1; break;
        case 0x088C2980u: if (second) goto bad; c->r[7] = 1; add = 0xBD; break;
        case 0x088C29C4u: if (!second) goto bad; c->r[7] = 2; add = 0xC1; break;
        case 0x088C29E0u: if (!second) goto bad; c->r[7] = 7; add = 0xBD; break;
        default:
        bad:
            rt_bad_jump(c, c->r[1], second ? 0x088C29BCu : 0x088C295Cu);
            return;
        }
        *B(ARG(0) + 13) = (uint8_t)c->r[7];
        c->r[6] = (uint32_t)S16(c->r[6] + half);
        c->r[5] = c->r[6] + c->r[5] + add;
        *H(ARG(0) + 84) = (uint16_t)c->r[5];
        c->r[5] = *H(ARG(0) + 84);
    }
    c->r[6] = (int32_t)c->r[5] < 236;
    c->r[5] -= 0x26;
    if (c->r[6] == 0) *H(ARG(0) + 84) = (uint16_t)c->r[5];
}

/* (fighter): +7 = 1 and the special 0x0886AE04 (fighter, 0x92): holding, it turns (+11) when +373 is set
 * and it is left of the layer 0x092E88A0's x + 0xC0 (from facing right), or by bit 0 of +754, +82 = 0xC
 * and the move 4; else falling onto the floor +132 (0x089049E4 negative) 0x08864888, and otherwise +7 two
 * up and the move 2 (s0 kept, 0x20 frame). */
SFA_FUNC(08904744, special_92_turn_4) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *B(c->r[16] + 7) = 1;
    ARG(0) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 0x92; c->r[31] = 0x08904768u; f_0886AE04(c);
    if (c->r[2] != 0) {
        c->r[5] = (uint32_t)S8(c->r[16] + 373);
        ARG(0) = 0xC;
        int turn;
        if (c->r[5] != 0) {
            *B(c->r[16] + 11) = 0;
            c->r[6] = (uint32_t)S16(0x092E88A0u + 18) + 0xC0;
            c->r[5] = (int32_t)S16(c->r[16] + 18) < (int32_t)c->r[6];
            turn = c->r[5] != 0;
        } else {
            c->r[5] = *H(c->r[16] + 754) & 1;
            turn = c->r[5] != 0;
        }
        if (turn) {
            c->r[5] = *B(c->r[16] + 11) ^ 1;
            *B(c->r[16] + 11) = (uint8_t)c->r[5];
        }
        *H(c->r[16] + 82) = 0xC;
        ARG(0) = c->r[16];
        c->r[5] = 4; c->r[31] = 0x08904838u; f_088616EC(c);
        frame_s0_out(c);
        return;
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08904778u; f_089049E4(c);
    int land = 0;
    if ((int32_t)c->r[2] < 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
        land = ARG(0) == 0;
    }
    if (land) {
        ARG(0) = c->r[16]; c->r[31] = 0x089047BCu; f_08864888(c);
        frame_s0_out(c);
        return;
    }
    c->r[5] = *B(c->r[16] + 7) + 2;
    ARG(0) = c->r[16];
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    c->r[5] = 2; c->r[31] = 0x089047ACu; f_088616EC(c);
    frame_s0_out(c);
}

/* (fighter): 0x0886469C when 0x08862004 holds; until bit 7 of +75 is set 0x08861848; then the special
 * 0x0886AE04 (fighter, 0x29), failing with +7 one up and the move 0x3D; else +7 = 3, it faces right unless
 * beyond the 0x08821330 object's x + 0xC0 (as halves, with +373 set) or by bits 0..1 of +362 (bit 1 set
 * faces left), the move 0x40 and 0x0886DEC8 (s0 kept, 0x20 frame). */
SFA_FUNC(08939790, special_29_face_40) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); c->r[31] = 0x089397A4u; f_08862004(c);
    if (c->r[2] != 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x089398A0u; f_0886469C(c);
        frame_s0_out(c);
        return;
    }
    int go = S8(c->r[16] + 75) < 0;
    ARG(0) = c->r[16];
    if (!go) { c->r[31] = 0x08939890u; f_08861848(c); frame_s0_out(c); return; }
    c->r[5] = 0x29; c->r[31] = 0x089397C0u; f_0886AE04(c);
    if (c->r[2] == 0) {
        c->r[5] = *B(c->r[16] + 7) + 1;
        ARG(0) = c->r[16];
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 0x3D; c->r[31] = 0x08939880u; f_088616EC(c);
        frame_s0_out(c);
        return;
    }
    c->r[5] = (uint32_t)S8(c->r[16] + 373);
    *B(c->r[16] + 7) = 3;
    uint32_t b1, b2;
    if (c->r[5] != 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x089397DCu; f_08821330(c);
        *B(c->r[16] + 11) = 0;
        c->r[5] = (uint32_t)S16(c->r[16] + 18) & 0xFFFF;
        ARG(0) = ((uint32_t)S16(c->r[2] + 18) + 0xC0) & 0xFFFF;
        ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
        if (ARG(0) != 0) *B(c->r[16] + 11) = (uint8_t)(*B(c->r[16] + 11) + 1);
        b1 = 0x08939818u; b2 = 0x08939820u;
    } else {
        ARG(0) = *H(c->r[16] + 362);
        c->r[5] = ARG(0) & 3;
        ARG(0) &= 2;
        if (c->r[5] != 0) {
            *B(c->r[16] + 11) = 0;
            if (ARG(0) != 0) *B(c->r[16] + 11) = (uint8_t)(*B(c->r[16] + 11) + 1);
        }
        b1 = 0x08939858u; b2 = 0x08939860u;
    }
    ARG(0) = c->r[16];
    c->r[5] = 0x40; c->r[31] = b1; f_088616EC(c);
    ARG(0) = c->r[16]; c->r[31] = b2; f_0886DEC8(c);
    frame_s0_out(c);
}

/* (obj): at its opponent's (+92) position plus the pair for the opponent's look +338 at 0x08A90318
 * (0x08A90368 with the opponent's +696 set), x its way. */
SFA_FUNC(08978D00, place_at_opp_by_338) {
    c->r[7] = *W(ARG(0) + 92);
    *H(ARG(0) + 18) = *H(c->r[7] + 18);
    c->r[5] = (uint32_t)S16(c->r[7] + 22);
    c->r[6] = (uint32_t)S16(ARG(0) + 18);
    *H(ARG(0) + 22) = (uint16_t)c->r[5];
    c->r[10] = (uint32_t)S8(c->r[7] + 696);
    c->r[8] = (uint32_t)S8(c->r[7] + 338);
    c->r[5] = (uint32_t)S16(ARG(0) + 22);
    c->r[9] = *B(ARG(0) + 11);
    c->r[8] <<= 1;
    uint32_t table = c->r[10] != 0 ? 0x08A90368u : 0x08A90318u;
    c->r[10] = c->r[9];
    c->r[9] = table;
    c->r[8] = (uint32_t)S8(c->r[8] + c->r[9]);
    c->r[6] = c->r[10] != 0 ? c->r[6] + c->r[8] : c->r[6] - c->r[8];
    *H(ARG(0) + 18) = (uint16_t)c->r[6];
    c->r[6] = ((uint32_t)S8(c->r[7] + 338) << 1) + c->r[9];
    c->r[7] = (uint32_t)S8(c->r[6] + 1);
    c->r[7] = c->r[5] + c->r[7];
    *H(ARG(0) + 22) = (uint16_t)c->r[7];
}

void f_089F3430(Cpu *c); void f_0886A66C(Cpu *c); void f_089E0324(Cpu *c);

/* (fighter): the poses 0..5 by side (thresholds 32, 44, 66). */
SFA_FUNC(089B4C64, pose_by_side_508) {
    static const uint32_t b[3] = { 0x089B4C9Cu, 0x089B4CA8u, 0x089B4D64u };
    pose_by_side_508_at(c, 0, 0, 32, 2, 44, 4, 66, b);
}

/* (fighter): the poses 6..11 by side (thresholds 48, 48, 70). */
SFA_FUNC(089B4D94, pose_by_side_508_b) {
    static const uint32_t b[3] = { 0x089B4DCCu, 0x089B4DD8u, 0x089B4E98u };
    pose_by_side_508_at(c, 6, 6, 48, 8, 48, 10, 70, b);
}

/* (stage): its wait +62 one down; at zero the next of thirty rows from the 60-byte table 0x08A093BC
 * (copied to the stack by 0x089F3430): +132 its speed (row byte 0 << 16), +62 its byte 1 plus a roll (with
 * +32 of 0x08E75910) mod 8, and after the 30th row (+124) five rounds (+125) then +6 one up with a wait of
 * 0x28..0x37 and speed 0x10000; the scroll +80 moves by +132 (s0 kept, 0x60 frame). */
SFA_FUNC(0881D79C, scroll_rows_93bc) {
    c->r[29] -= 0x60;
    *W(c->r[29] + 76) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[29] + 0x10;
    c->r[6] = 0x3C;
    *W(c->r[29] + 80) = c->r[31];
    c->r[5] = 0x08A093BCu; c->r[31] = 0x0881D7C0u; f_089F3430(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 62);
    int wait = ARG(0) != 0;
    ARG(0) -= 1;
    if (wait) {
        *H(c->r[16] + 62) = (uint16_t)ARG(0);
    } else {
        c->r[31] = 0x0881D7D4u; f_08821368(c);
        ARG(0) = *B(0x08E75910u + 32);
        c->r[5] = (uint32_t)S8(c->r[16] + 124);
        ARG(0) = c->r[2] + ARG(0);
        c->r[6] = c->r[29] + c->r[5] * 2;
        c->r[7] = (uint32_t)S8(c->r[6] + 16);
        c->r[6] = (uint32_t)S8(c->r[6] + 17);
        ARG(0) &= 7;
        c->r[7] <<= 16;
        *W(c->r[16] + 132) = c->r[7];
        ARG(0) = c->r[6] + ARG(0);
        c->r[5] += 1;
        *H(c->r[16] + 62) = (uint16_t)ARG(0);
        ARG(0) = (int32_t)(int8_t)c->r[5] < 30;
        *B(c->r[16] + 124) = (uint8_t)c->r[5];
        if (ARG(0) == 0) {
            ARG(0) = (uint32_t)S8(c->r[16] + 125);
            *B(c->r[16] + 124) = 0;
            ARG(0) += 1;
            c->r[5] = ARG(0) << 24;
            *B(c->r[16] + 125) = (uint8_t)ARG(0);
            ARG(0) = (uint32_t)((int32_t)c->r[5] >> 24);
            ARG(0) = (int32_t)ARG(0) < 5;
            if (ARG(0) == 0) {
                ARG(0) = *B(c->r[16] + 6) + 1;
                *B(c->r[16] + 6) = (uint8_t)ARG(0);
                c->r[31] = 0x0881D858u; f_08821368(c);
                ARG(0) = (c->r[2] & 0xF) + 0x28;
                *H(c->r[16] + 62) = (uint16_t)ARG(0);
                *W(c->r[16] + 132) = 0x10000;
            }
        }
        ARG(0) = *W(c->r[16] + 80);
        c->r[5] = *W(c->r[16] + 132);
        ARG(0) += c->r[5];
        *W(c->r[16] + 80) = ARG(0);
    }
    c->r[16] = *W(c->r[29] + 76);
    c->r[31] = *W(c->r[29] + 80);
    c->r[29] += 0x60;
}

/* (fighter): with a pause (+0x345, +7 or +13 of 0x092E1228, or +38 of 0x08E75910) +11 = +697 and
 * 0x0886469C (0x08864740 in the air, +192); else the step handler for +197 from 0x08A927B8 with +696
 * cleared (0x08A927C0 with +696 = 1 in the air) (0x20 frame). */
SFA_FUNC(0897F594, step_by_197_27b8) {
    c->r[29] -= 0x20;
    c->r[9] = (uint32_t)S8(ARG(0) + 192);
    c->r[6] = 0x092E1228u;
    c->r[8] = (uint32_t)S8(c->r[6] + 13);
    c->r[7] = 0x08E75910u;
    c->r[6] = (uint32_t)S8(c->r[6] + 7);
    c->r[5] = ARG(0) + 0x334;
    c->r[7] = (uint32_t)S8(c->r[7] + 38);
    c->r[8] &= 0xFF;
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = (uint32_t)S8(c->r[5] + 17);
    int air = c->r[9] != 0;
    c->r[7] = (c->r[7] | c->r[8]) & 0xFF;
    c->r[6] = (c->r[6] | c->r[7]) & 0xFF;
    c->r[5] = (c->r[5] | c->r[6]) & 0xFF;
    if (c->r[5] != 0) {
        c->r[6] = (uint32_t)S8(ARG(0) + 697);
        *B(ARG(0) + 11) = (uint8_t)c->r[6];
        if (air) { c->r[31] = 0x0897F65Cu; f_08864740(c); }
        else { c->r[31] = 0x0897F5F8u; f_0886469C(c); }
        frame_out(c);
        return;
    }
    c->r[5] = (uint32_t)S8(ARG(0) + 197);
    if (air) { c->r[6] = 1; *B(ARG(0) + 696) = 1; c->r[6] = 0x08A927C0u; }
    else { c->r[6] = 0x08A927B8u; *B(ARG(0) + 696) = 0; }
    c->r[5] = *W((c->r[5] << 2) + c->r[6]);
    c->r[31] = air ? 0x0897F68Cu : 0x0897F624u; rt_call_indirect(c, c->r[5]);
    frame_out(c);
}

/* (fighter): the count +0x339 one down; on 0, or on the beat bit +78 of +238, +7 = 8, +82 = 8 and
 * 0x0886163C (fighter, 0); else x by +96 and with 0x0886A66C or 0x0886A6D4 (fighter, 0x5D) holding +7 one
 * up, +0x339 = 0x10 and the move 0x2A, otherwise 0x08861848 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(089AD3DC, count_339_special_5d) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = ARG(0) + 0x334;
    c->r[5] = (uint32_t)S8(c->r[17] + 5);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[5] - 1;
    c->r[5] = ARG(0) << 24;
    *B(c->r[17] + 5) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[5] >> 24);
    *W(c->r[29] + 24) = c->r[31];
    uint32_t ra = 0;
    if (ARG(0) == 0) {
        ra = 0x089AD428u;
    } else {
        ARG(0) = *W(c->r[16] + 16);
        c->r[5] = *W(c->r[16] + 96);
        c->r[6] = (uint32_t)S8(c->r[16] + 78);
        ARG(0) += c->r[5];
        c->r[5] = (uint32_t)S8(c->r[16] + 238);
        *W(c->r[16] + 16) = ARG(0);
        ARG(0) = 1u << (c->r[6] & 31);
        ARG(0) = c->r[5] & ARG(0);
        int beat = ARG(0) != 0;
        ARG(0) = c->r[16];
        if (beat) ra = 0x089AD478u;
    }
    if (ra) {
        *B(c->r[16] + 7) = 8;
        *H(c->r[16] + 82) = 8;
        ARG(0) = c->r[16];
        c->r[5] = 0; c->r[31] = ra; f_0886163C(c);
        tail_s0_s1(c);
        return;
    }
    c->r[5] = 0x5D; c->r[31] = 0x089AD488u; f_0886A66C(c);
    int ok = c->r[2] != 0;
    ARG(0) = c->r[16];
    if (!ok) {
        c->r[5] = 0x5D; c->r[31] = 0x089AD498u; f_0886A6D4(c);
        ok = c->r[2] != 0;
    }
    if (!ok) {
        ARG(0) = c->r[16]; c->r[31] = 0x089AD4D0u; f_08861848(c);
        tail_s0_s1(c);
        return;
    }
    *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
    *B(c->r[17] + 5) = 0x10;
    ARG(0) = c->r[16];
    c->r[5] = 0x2A; c->r[31] = 0x089AD4C0u; f_088616EC(c);
    tail_s0_s1(c);
}

/* (fighter): until bit 7 of +75 is set 0x08861848; then with 0x0886A6D4 (fighter, 0x31, or 0x30 with
 * +193 set) failing +7 = 3 and the move 0x2A; else +7 one up, it faces away from the 0x08821330 object
 * when beyond its x + 0xC0 (with +373 set) or by bits 0..1 of +362 (bit 1 clear faces right), and the
 * move 2, or turned again and the move 1 with +193 set (s0 kept, 0x20 frame). */
SFA_FUNC(089C3070, special_30_31_face_1_2) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] >= 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x089C3090u; f_08861848(c);
        frame_s0_out(c);
        return;
    }
    c->r[5] = S8(c->r[16] + 193) == 0 ? 0x31 : 0x30;
    ARG(0) = c->r[16]; c->r[31] = 0x089C30B4u; f_0886A6D4(c);
    if (c->r[2] == 0) {
        *B(c->r[16] + 7) = 3;
        ARG(0) = c->r[16];
        c->r[5] = 0x2A; c->r[31] = 0x089C30CCu; f_088616EC(c);
        frame_s0_out(c);
        return;
    }
    ARG(0) = *B(c->r[16] + 7) + 1;
    c->r[5] = (uint32_t)S8(c->r[16] + 373);
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x089C30F0u; f_08821330(c);
        c->r[5] = (uint32_t)S16(c->r[16] + 18);
        ARG(0) = (int32_t)((uint32_t)S16(c->r[2] + 18) + 0xC0) < (int32_t)c->r[5];
        c->r[5] = (uint32_t)S8(c->r[16] + 193);
        if (ARG(0) != 0) { ARG(0) = 1; *B(c->r[16] + 11) = 1; }
        else *B(c->r[16] + 11) = 0;
    } else {
        ARG(0) = *H(c->r[16] + 362);
        c->r[6] = ARG(0) & 3;
        c->r[5] = (uint32_t)S8(c->r[16] + 193);
        if (c->r[6] != 0) {
            int right = (ARG(0) & 2) == 0;
            ARG(0) = 1;
            *B(c->r[16] + 11) = right ? 1 : 0;
        }
    }
    int b193 = c->r[5] != 0;
    ARG(0) = c->r[16];
    if (b193) {
        c->r[5] = *B(c->r[16] + 11) ^ 1;
        *B(c->r[16] + 11) = (uint8_t)c->r[5];
        c->r[5] = 1; c->r[31] = 0x089C3174u; f_088616EC(c);
    } else {
        c->r[5] = 2; c->r[31] = 0x089C3154u; f_088616EC(c);
    }
    frame_s0_out(c);
}

/* (obj): its wait +82 one down; when out 0x089E0324 (6) and a new object 0x08822EAC (0x49, 1) set up at
 * (0xC0, 0x68) heading for (0xC0, 0xF8) with up speed 0x4000, look 3, +116 = 0x68, +13 its +80, +118 and
 * +119, +86 = 0x19, +12 = -1 and the rest cleared; and +5 one up (s0 kept, 0x20 frame). */
SFA_FUNC(089D7AC0, spawn_49_drop) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S16(ARG(0) + 82) - 1;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[6] = c->r[5] << 16;
    *H(ARG(0) + 82) = (uint16_t)c->r[5];
    ARG(0) = (uint32_t)((int32_t)c->r[6] >> 16);
    *W(c->r[29] + 20) = c->r[31];
    if ((int32_t)ARG(0) > 0) { frame_s0_out(c); return; }
    ARG(0) = 6; c->r[31] = 0x089D7AF4u; f_089E0324(c);
    ARG(0) = 0x49;
    c->r[5] = 1; c->r[31] = 0x089D7B00u; f_08822EAC(c);
    uint32_t o = c->r[2];
    *B(o + 11) = 0;
    *B(o + 116) = 0x68;
    *H(o + 24) = 3;
    *B(o + 9) = 3;
    *B(o + 13) = *B(c->r[16] + 80);
    *B(o + 117) = 0;
    *H(o + 18) = 0xC0;
    *H(o + 22) = 0x68;
    *H(o + 112) = 0xC0;
    *H(o + 114) = 0xF8;
    *W(o + 96) = 0;
    *W(o + 100) = 0x4000;
    *W(o + 104) = 0;
    *W(o + 108) = 0;
    *B(o + 118) = *B(c->r[16] + 118);
    *B(o + 120) = 0;
    *B(o + 119) = *B(c->r[16] + 119);
    *B(o + 80) = 0;
    *B(o + 136) = 0;
    *B(o + 137) = 0;
    *B(o + 138) = 0;
    *B(o + 73) = 0;
    *B(o + 12) = 0xFF;
    *H(o + 86) = 0x19;
    *W(o + 148) = 0;
    *W(o + 88) = 0;
    c->r[5] = 0x19;
    ARG(0) = *B(c->r[16] + 5) + 1;
    *B(c->r[16] + 5) = (uint8_t)ARG(0);
    frame_s0_out(c);
}

void f_088D5E44(Cpu *c); void f_08828C04(Cpu *c); void f_08849F44(Cpu *c); void f_088487E8(Cpu *c);
void f_08868208(Cpu *c); void f_088681F8(Cpu *c); void f_08868214(Cpu *c); void f_08868184(Cpu *c);

/* (tail, a0 a kind, s0 the fighter, s1 its value, s2 the slot, s3 the setup): the fighter's +375 is the
 * round's +46 (kind 0x12, or when 0x088D5E44 holds), the half for the setup's +45 at 0x08A0FB48 (kind 2),
 * else by the round's mode +56 and the slot's +314: half of +46 in modes 1 / 2 with the setup's +114 not
 * 3 and the round's +79 below 4, 8 or +46 in mode 3 by its side and +137, otherwise s1 or +46; then the
 * caller's s0..s4 (+0..+16) and ra (+20) back and its 0x20 frame gone. */
SFA_FUNC(08836D48, value_375_by_mode) {
    c->r[5] = 0x12;
    c->r[20] = 2;
    uint32_t round = 0x092E1228u;
    if (ARG(0) == c->r[5]) {
        ARG(0) = round;
        c->r[17] = (uint32_t)S16(round + 46);
    } else if (ARG(0) == c->r[20]) {
        ARG(0) = (uint32_t)S8(c->r[19] + 45) * 2;
        c->r[5] = 0x08A0FB48u;
        ARG(0) += c->r[5];
        c->r[17] = (uint32_t)S16(ARG(0));
    } else {
        c->r[31] = 0x08836D90u; f_088D5E44(c);
        ARG(0) = round;
        if (c->r[2] != 0) {
            c->r[17] = (uint32_t)S16(round + 46);
        } else {
            c->r[5] = (uint32_t)S8(c->r[18] + 314);
            c->r[18] = (uint32_t)S16(round + 56);
            c->r[6] = 3;
            if (c->r[5] == 0 && c->r[18] != c->r[6]) {
                c->r[5] = 1;
                int one = c->r[18] == c->r[5];
                c->r[17] = (uint32_t)S16(round + 46);
                if (one || c->r[18] == c->r[20]) {
                    c->r[5] = (uint32_t)S8(c->r[19] + 114);
                    if (c->r[5] != c->r[6]) {
                        ARG(0) = (int32_t)S8(round + 79) < 4;
                        if (ARG(0) != 0) c->r[17] = (uint32_t)((int32_t)c->r[17] >> 1);
                    }
                }
            } else if (c->r[18] == c->r[6]) {
                c->r[6] = (uint32_t)S8(c->r[16] + 337);
                c->r[7] = (uint32_t)S8(c->r[19] + 137);
                c->r[19] = c->r[6] & 2;
                if (c->r[7] != 0) {
                    if (c->r[19] == 0) c->r[17] = 8;
                    else if (c->r[5] == 0) c->r[17] = (uint32_t)S16(round + 46);
                } else {
                    c->r[17] = c->r[19] != 0 ? (uint32_t)S16(round + 46) : 8;
                }
            }
        }
    }
    *B(c->r[16] + 375) = (uint8_t)c->r[17];
    c->r[16] = *W(c->r[29]);
    c->r[17] = *W(c->r[29] + 4);
    c->r[18] = *W(c->r[29] + 8);
    c->r[19] = *W(c->r[29] + 12);
    c->r[20] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (panel): the first time (+128 = 0) +128 and +93 = 1, +2 and +3 cleared, +55 = 7, +56 = 9, +136 = 0x80,
 * the box (0x78, 0x98) empty, fades 0xC0 / 0 / 0xC0; at +128 = 1 it grows (+14 by 9, +26 by 3) to (0x90,
 * 0x38), then +128 = 2 and +8 of 0x08E75910 one up. */
SFA_FUNC(08843838, panel_grow_90_38) {
    c->r[5] = *B(ARG(0) + 128);
    c->r[6] = 1;
    if (c->r[5] == 0) {
        *B(ARG(0) + 128) = 1;
        *B(ARG(0) + 93) = 1;
        *B(ARG(0) + 2) = 0;
        *B(ARG(0) + 55) = 7;
        *B(ARG(0) + 56) = 9;
        *B(ARG(0) + 136) = 0x80;
        *B(ARG(0) + 3) = 0;
        *H(ARG(0) + 6) = 0x78;
        *H(ARG(0) + 10) = 0x98;
        *H(ARG(0) + 12) = 0;
        *H(ARG(0) + 24) = 0;
        *H(ARG(0) + 14) = 0;
        *H(ARG(0) + 26) = 0;
        for (int k = 0; k < 4; k++) {
            *B(ARG(0) + 36 + k) = 0xC0;
            *B(ARG(0) + 42 + k) = 0;
            *B(ARG(0) + 48 + k) = 0xC0;
        }
        c->r[5] = 0xC0;
        c->r[6] = 0x98;
        return;
    }
    if (c->r[5] != c->r[6]) return;
    c->r[6] = (uint32_t)S16(ARG(0) + 14) + 9;
    c->r[7] = (uint32_t)S16(ARG(0) + 26);
    *H(ARG(0) + 14) = (uint16_t)c->r[6];
    c->r[6] = c->r[7] + 3;
    c->r[7] = (uint32_t)S16(ARG(0) + 14);
    *H(ARG(0) + 26) = (uint16_t)c->r[6];
    c->r[6] = (int32_t)c->r[7] < 144;
    c->r[5] += 1;
    if (c->r[6] != 0) return;
    c->r[6] = 0x90;
    *B(ARG(0) + 128) = (uint8_t)c->r[5];
    c->r[5] = 0x38;
    *H(ARG(0) + 14) = 0x90;
    *H(ARG(0) + 26) = 0x38;
    ARG(0) = 0x08E75910u;
    c->r[5] = *H(ARG(0) + 8) + 1;
    *H(ARG(0) + 8) = (uint16_t)c->r[5];
}

/* (tail, s0 a, s1 the fighter, s2 the state): at round step +44 = 6 the fighter's inputs (+362, +752,
 * +764) cleared, the state's +40 one up with +42 = 0x258, +44 = 0 and +46 = 1, and the three bytes of
 * the side (bit 0 of +53 of 0x08E75910: +16, else +36 of 0x08A058A0) into 0x09525D98; with +40 below 2
 * 0x08828C04 (fighter); then 0x08849F44 and 0x088487E8 (state, s0, fighter) and the caller's s0..s4 and
 * ra back and its 0x40 frame gone. */
SFA_FUNC(0884A690, state_44_6_tail) {
    c->r[5] = (uint32_t)S8(0x092E1228u + 44);
    ARG(0) = 6;
    if (c->r[5] == ARG(0)) {
        *H(c->r[17] + 362) = 0;
        *H(c->r[17] + 752) = 0;
        *H(c->r[17] + 764) = 0;
        ARG(0) = (uint32_t)S8(c->r[18] + 40) + 1;
        c->r[5] = 0x258;
        *B(c->r[18] + 40) = (uint8_t)ARG(0);
        *H(c->r[18] + 42) = 0x258;
        ARG(0) = 1;
        *H(c->r[18] + 44) = 0;
        *H(c->r[18] + 46) = 1;
        c->r[8] = (uint32_t)S8(0x08E75910u + 53) & 1;
        ARG(0) = 0x08A058A0u;
        c->r[5] = 0x09520000u;
        c->r[6] = 0x09520000u;
        c->r[7] = 0x09520000u;
        uint32_t off = c->r[8] != 0 ? 16 : 36;
        c->r[8] = (uint32_t)S8(ARG(0) + off);
        c->r[9] = (uint32_t)S8(ARG(0) + off + 1);
        *B(c->r[5] + 23960) = (uint8_t)c->r[8];
        ARG(0) = (uint32_t)S8(ARG(0) + off + 2);
        *B(c->r[6] + 23961) = (uint8_t)c->r[9];
        *B(c->r[7] + 23962) = (uint8_t)ARG(0);
    }
    ARG(0) = (uint32_t)S8(c->r[18] + 40);
    ARG(0) = (int32_t)ARG(0) < 2;
    int few = ARG(0) != 0;
    ARG(0) = c->r[18];
    if (few) {
        ARG(0) = c->r[17]; c->r[31] = 0x0884A964u; f_08828C04(c);
        ARG(0) = c->r[18];
    }
    c->r[5] = c->r[16];
    c->r[6] = c->r[17]; c->r[31] = 0x0884AB28u; f_08849F44(c);
    ARG(0) = c->r[18];
    c->r[5] = c->r[16];
    c->r[6] = c->r[17]; c->r[31] = 0x0884AB38u; f_088487E8(c);
    for (int k = 0; k < 5; k++) c->r[16 + k] = *W(c->r[29] + 32 + 4 * k);
    c->r[31] = *W(c->r[29] + 52);
    c->r[29] += 0x40;
}

/* (fighter, script, table): the script's count +4 one down, at 0 0x088681F8 (script); else its step +1's
 * half of the table checked against the held buttons +760: none held 0x08868208, a 0x2000 step needs any
 * of its buttons (0x08868208 when not), else the new buttons +752 must be exactly its buttons
 * (0x088681F8 when not); a met step with 0x400 runs 0x08868214, else 0x08868184 (fighter, script) (0x20
 * frame). */
SFA_FUNC(08868368, script_input_step) {
    c->r[29] -= 0x20;
    c->r[7] = c->r[5];
    c->r[8] = *B(c->r[7] + 4);
    c->r[5] = ARG(0);
    ARG(0) = c->r[8] - 1;
    *B(c->r[7] + 4) = (uint8_t)ARG(0);
    c->r[8] = ARG(0) & 0xFF;
    *W(c->r[29] + 16) = c->r[31];
    ARG(0) = c->r[7];
    if (c->r[8] == 0) { c->r[31] = 0x088683E8u; f_088681F8(c); frame_out(c); return; }
    c->r[7] = (uint32_t)*B(ARG(0) + 1) * 2;
    c->r[9] = *H(c->r[5] + 760);
    c->r[8] = *H(c->r[6] + c->r[7]);
    c->r[6] = c->r[9] & 0x3FF;
    c->r[9] = c->r[6] & 0xFFFF;
    c->r[7] = c->r[8] & 0x3FF;
    if (c->r[9] == 0) { c->r[31] = 0x088683D4u; f_08868208(c); frame_out(c); return; }
    c->r[6] &= c->r[7];
    c->r[9] = c->r[8] & 0x2000;
    c->r[6] &= 0xFFFF;
    if (c->r[9] != 0) {
        if (c->r[6] == 0) { c->r[31] = 0x08868424u; f_08868208(c); frame_out(c); return; }
        c->r[6] = c->r[8] & 0x400;
    } else {
        if (c->r[6] == 0) { c->r[31] = 0x08868464u; f_088681F8(c); frame_out(c); return; }
        c->r[6] = *H(c->r[5] + 752) & 0x3FF;
        int exact = c->r[7] == c->r[6];
        c->r[6] = c->r[8] & 0x400;
        if (!exact) { c->r[31] = 0x08868450u; f_088681F8(c); frame_out(c); return; }
    }
    int plain = c->r[6] == 0;
    c->r[6] = ARG(0);
    if (plain) {
        ARG(0) = c->r[5];
        c->r[5] = c->r[6]; c->r[31] = 0x0886847Cu; f_08868184(c);
    } else {
        c->r[31] = 0x08868410u; f_08868214(c);
    }
    frame_out(c);
}

/* (fighter): while the wait +82 runs it shakes (x ±2 by bit 1 of +82, with 0x0887DD30 (fighter, 0x5B)
 * and 0x0886E3CC (9, 4) every fourth frame by +832) with 0x08861848; after, x by its slowing speed and
 * on passing the mark +100 it stops there with +6 = 1, +234 cleared and 0x0886163C (fighter, 0x17), else
 * 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(088EE1C8, shake_then_slide_to_100) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S16(ARG(0) + 82);
    *W(c->r[29] + 16) = c->r[16];
    c->r[5] -= 1;
    c->r[16] = ARG(0);
    c->r[6] = c->r[5] << 16;
    *H(ARG(0) + 82) = (uint16_t)c->r[5];
    ARG(0) = (uint32_t)((int32_t)c->r[6] >> 16);
    *W(c->r[29] + 20) = c->r[31];
    if ((int32_t)ARG(0) >= 0) {
        ARG(0) = *W(c->r[16] + 832) - 1;
        *W(c->r[16] + 832) = ARG(0);
        if ((int32_t)ARG(0) < 0) {
            *W(c->r[16] + 832) = 3;
            ARG(0) = c->r[16];
            c->r[5] = 0x5B; c->r[31] = 0x088EE218u; f_0887DD30(c);
            ARG(0) = c->r[16];
            c->r[5] = 9;
            c->r[6] = 4; c->r[31] = 0x088EE228u; f_0886E3CC(c);
        }
        c->r[6] = (uint32_t)S16(c->r[16] + 82) & 2;
        c->r[5] = (uint32_t)S16(c->r[16] + 18);
        ARG(0) = c->r[6] != 0 ? 0xFFFFFFFEu : 2;
        *H(c->r[16] + 18) = (uint16_t)(c->r[5] + ARG(0));
        ARG(0) = c->r[16]; c->r[31] = 0x088EE250u; f_08861848(c);
        frame_s0_out(c);
        return;
    }
    ARG(0) = *W(c->r[16] + 16);
    c->r[5] = *W(c->r[16] + 96);
    c->r[6] = *W(c->r[16] + 104);
    ARG(0) += c->r[5];
    *W(c->r[16] + 16) = ARG(0);
    c->r[6] = c->r[5] + c->r[6];
    *W(c->r[16] + 96) = c->r[6];
    c->r[5] = (int32_t)c->r[6] < 0 ? 0xFFFFFFFFu : 1;
    ARG(0) = *W(c->r[16] + 100);
    c->r[6] = ARG(0) - *W(c->r[16] + 16);
    c->r[5] ^= c->r[6];
    int before = (int32_t)c->r[5] >= 0;
    c->r[5] = 1;
    if (before) {
        ARG(0) = c->r[16]; c->r[31] = 0x088EE2BCu; f_08861848(c);
        frame_s0_out(c);
        return;
    }
    *B(c->r[16] + 6) = 1;
    *B(c->r[16] + 234) = 0;
    *W(c->r[16] + 16) = ARG(0);
    ARG(0) = c->r[16];
    c->r[5] = 0x17; c->r[31] = 0x088EE2ACu; f_0886163C(c);
    frame_s0_out(c);
}

/* (fighter): until bit 7 of +75 is set 0x08861848; then with 0x0886A6D4 (fighter, 0x87, or 0x83 with
 * +193 set) failing +7 one up and the move 0x1C; else it faces away from the 0x08821330 object when beyond
 * its x + 0xC0 (with +373 set) or by bits 0..1 of +362 (bit 1 clear faces right), +240 = 0x64, +824
 * cleared, and +7 = 3 with the move 0 (+193 set), else +7 = 6 with the move 0x32 (s0 kept, 0x20 frame). */
SFA_FUNC(08928224, special_83_87_face_0_32) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[5] & 0x80;
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) == 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x0892824Cu; f_08861848(c);
        frame_s0_out(c);
        return;
    }
    c->r[5] = S8(c->r[16] + 193) == 0 ? 0x87 : 0x83;
    ARG(0) = c->r[16]; c->r[31] = 0x0892826Cu; f_0886A6D4(c);
    if (c->r[2] == 0) {
        c->r[5] = *B(c->r[16] + 7) + 1;
        ARG(0) = c->r[16];
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 0x1C; c->r[31] = 0x0892828Cu; f_088616EC(c);
        frame_s0_out(c);
        return;
    }
    if (S8(c->r[16] + 373) != 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x089282A4u; f_08821330(c);
        c->r[5] = (uint32_t)S16(c->r[16] + 18);
        ARG(0) = (int32_t)((uint32_t)S16(c->r[2] + 18) + 0xC0) < (int32_t)c->r[5];
        c->r[5] = (uint32_t)S8(c->r[16] + 193);
        if (ARG(0) != 0) { ARG(0) = 1; *B(c->r[16] + 11) = 1; }
        else *B(c->r[16] + 11) = 0;
    } else {
        ARG(0) = *H(c->r[16] + 362);
        c->r[6] = ARG(0) & 3;
        c->r[5] = (uint32_t)S8(c->r[16] + 193);
        if (c->r[6] != 0) {
            ARG(0) = (ARG(0) & 2) < 1u;
            *B(c->r[16] + 11) = (uint8_t)ARG(0);
        }
    }
    *H(c->r[16] + 240) = 0x64;
    *W(c->r[16] + 824) = 0;
    int b193 = c->r[5] != 0;
    ARG(0) = c->r[16];
    if (b193) {
        *B(c->r[16] + 7) = 3;
        c->r[5] = 0; c->r[31] = 0x08928328u; f_088616EC(c);
    } else {
        *B(c->r[16] + 7) = 6;
        c->r[5] = 0x32; c->r[31] = 0x0892830Cu; f_088616EC(c);
    }
    frame_s0_out(c);
}
