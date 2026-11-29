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
void f_088370D8(Cpu *c); void f_0886163C(Cpu *c); void f_088616EC(Cpu *c); void f_08861848(Cpu *c);
void f_0886D440(Cpu *c); void f_0886DC78(Cpu *c); void f_0886E3CC(Cpu *c); void f_088823E0(Cpu *c);
void f_08892020(Cpu *c); void f_0889268C(Cpu *c); void f_08892A14(Cpu *c); void f_088935D8(Cpu *c);
void f_088D56C4(Cpu *c); void f_088DD124(Cpu *c); void f_088DF754(Cpu *c); void f_088E1444(Cpu *c);
void f_088E448C(Cpu *c); void f_088E4770(Cpu *c); void f_088E48EC(Cpu *c); void f_0890D230(Cpu *c);
void f_0891C570(Cpu *c); void f_08937C84(Cpu *c); void f_08937D14(Cpu *c); void f_08937DA4(Cpu *c);
void f_08937DF0(Cpu *c); void f_08956E6C(Cpu *c); void f_08987838(Cpu *c); void f_089E8EE8(Cpu *c);

/* x kept in s0 in a fresh 0x20 frame (s0 +16, ra +20). */
static uint32_t frame_x_in(Cpu *c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    return c->r[16];
}
static void frame_x_out(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}
static void call_x(Cpu *c, uint32_t x, void (*fn)(Cpu *), uint32_t back) { ARG(0) = x; c->r[31] = back; fn(c); }

/* (m, d): a versus round's result: the round count +8 on; when the 2P side's +337 bit is in m's
 * +53 the 2P fighter's +469..+472 and +478 are copied to the 1P fighter; both fighters'
 * 0x0889268C and 0x088935D8 (1P, 2P); a negative 1P +474 runs 0x08892A14 (m, d), else each side's
 * +474 picks 0x08892020 (it, 1) or +341 2. A 0x30 frame. */
SFA_FUNC(088926F4, versus_round_result) {
    c->r[29] -= 0x30;
    uint32_t m = ARG(0);
    *H(m + 8) = (uint16_t)(*H(m + 8) + 1);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = 0x092E4338u;
    c->r[6] = (uint32_t)S8(m + 53);
    c->r[7] = 1u << ((uint32_t)S8(c->r[16] + 337) & 31);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 0x092E3EA0u;
    *W(c->r[29] + 28) = c->r[19];
    c->r[19] = m;
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 32) = c->r[31];
    c->r[18] = c->r[5];
    uint32_t p1 = c->r[17], p2 = c->r[16];
    if (c->r[6] & c->r[7]) {
        for (int k = 469; k <= 472; k++) *B(p1 + k) = (uint8_t)S8(p2 + k);
        *H(p1 + 478) = *H(p2 + 478);
    }
    ARG(0) = p1; c->r[31] = 0x08892778u; f_0889268C(c);
    ARG(0) = p2; c->r[31] = 0x08892780u; f_0889268C(c);
    ARG(0) = p1; c->r[5] = p2; c->r[31] = 0x0889278Cu; f_088935D8(c);
    int32_t r1 = S8(p1 + 474);
    if (r1 < 0) {
        ARG(0) = c->r[19]; c->r[5] = c->r[18];
        c->r[31] = 0x088927A4u; f_08892A14(c);
    } else {
        if (r1 != 0) { ARG(0) = p1; c->r[5] = 1; c->r[31] = 0x088927C0u; f_08892020(c); }
        else { ARG(0) = 2; *B(p1 + 341) = 2; }
        c->r[17] = (uint32_t)S8(p2 + 474);
        if (c->r[17] != 0) { ARG(0) = p2; c->r[5] = 1; c->r[31] = 0x088927E4u; f_08892020(c); }
        else { ARG(0) = 2; *B(p2 + 341) = 2; }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[19] = *W(c->r[29] + 28);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

/* (ctx, type, count, indices, vertices): an object's start: the vertex type 0x12 (when set), the
 * index / vertex addresses (0x10 base + 0x02 / 0x01) when set, the bounding box 0x07 count, then
 * a bounding jump (0x10, 0x09) whose place is pushed on the context's stack (+116 depth, +120..
 * entries) for the end to patch. */
SFA_FUNC(089E8DF0, list_object_begin) {
    c->r[15] = 0xFF0000u;
    c->r[13] = 0xFFFFFFu;
    c->r[11] = 0x12000000u;
    c->r[10] = c->r[7] >> 24;
    c->r[2] = c->r[5] & 0xFFFFFF;
    c->r[24] = 0xFFFFFFu;
    c->r[15] = 0xFFFFFFu;
    c->r[25] = c->r[8] >> 24;
    c->r[13] = c->r[2] | 0x12000000u;
    c->r[11] = ARG(0);
    ARG(0) = c->r[10] & 0xF;
    c->r[3] = c->r[7] & 0xFFFFFF;
    c->r[10] = 0x10000000u;
    c->r[9] = ARG(0) << 16;
    c->r[14] = 0x2000000u;
    c->r[12] = c->r[25] & 0xF;
    ARG(0) = c->r[9] | 0x10000000u;
    c->r[24] = c->r[12] << 16;
    c->r[9] = c->r[3] | 0x2000000u;
    c->r[3] = c->r[8] & 0xFFFFFF;
    c->r[14] = 0x1000000u;
    c->r[12] = c->r[24] | 0x10000000u;
    c->r[10] = c->r[3] | 0x1000000u;
    c->r[3] = 0x7000000u;
    c->r[6] |= 0x7000000u;
    uint32_t ctx = c->r[11];
    if (c->r[5] != 0) {
        c->r[25] = *W(ctx + 8);
        c->r[5] = c->r[25] + 4;
        *W(c->r[25]) = c->r[13];
        *W(ctx + 8) = c->r[5];
    }
    if (c->r[7] != 0) {
        c->r[14] = *W(ctx + 8);
        c->r[3] = c->r[14] + 4;
        c->r[7] = c->r[3] + 4;
        *W(c->r[14]) = ARG(0);
        *W(ctx + 8) = c->r[7];
        *W(c->r[3]) = c->r[9];
    }
    if (c->r[8] != 0) {
        c->r[24] = *W(ctx + 8);
        *W(c->r[24]) = c->r[12];
        c->r[12] = c->r[24] + 4;
        c->r[8] = c->r[12] + 4;
        *W(c->r[12]) = c->r[10];
        *W(ctx + 8) = c->r[8];
    }
    c->r[5] = *W(ctx + 8);
    c->r[10] = 0x10000000u;
    c->r[9] = 0x9000000u;
    *W(c->r[5]) = c->r[6];
    c->r[6] = c->r[5] + 4;
    c->r[7] = c->r[6] + 8;
    c->r[25] = *W(ctx + 116);
    *W(ctx + 8) = c->r[7];
    c->r[2] = c->r[25] << 2;
    c->r[13] = c->r[2] + ctx;
    c->r[15] = c->r[25] + 1;
    *W(ctx + 116) = c->r[15];
    *W(c->r[13] + 120) = c->r[6];
    *W(c->r[6]) = 0x10000000u;
    *W(c->r[6] + 4) = 0x9000000u;
}

/* (ctx, prim, type, count, n, indices, vertices): the vertex type 0x12 (when set), the index /
 * vertex addresses when set, then n primitive commands 0x04 ((prim & 7) << 16 | count). */
SFA_FUNC(089E8FBC, list_draw_array_n) {
    c->r[11] = ARG(0);
    uint32_t ctx = c->r[11];
    c->r[12] = c->r[5];
    if (c->r[6] != 0) {
        c->r[5] = *W(ctx + 8);
        c->r[14] = 0xFF0000u;
        c->r[3] = 0xFFFFFFu;
        c->r[13] = c->r[6] & 0xFFFFFF;
        c->r[6] = 0x12000000u;
        ARG(0) = c->r[13] | 0x12000000u;
        c->r[2] = c->r[5] + 4;
        *W(c->r[5]) = ARG(0);
        *W(ctx + 8) = c->r[2];
    }
    c->r[24] = c->r[9] >> 24;
    if (c->r[9] != 0) {
        c->r[13] = *W(ctx + 8);
        c->r[14] = 0xFF0000u;
        ARG(0) = c->r[24] & 0xF;
        c->r[5] = 0xFFFFFFu;
        c->r[15] = 0x10000000u;
        c->r[24] = c->r[9] & 0xFFFFFF;
        c->r[3] = ARG(0) << 16;
        c->r[9] = c->r[13] + 4;
        c->r[25] = 0x2000000u;
        c->r[6] = c->r[3] | 0x10000000u;
        c->r[2] = c->r[9] + 4;
        c->r[15] = c->r[24] | 0x2000000u;
        *W(c->r[13]) = c->r[6];
        *W(ctx + 8) = c->r[2];
        *W(c->r[9]) = c->r[15];
    }
    c->r[25] = c->r[10] >> 24;
    if (c->r[10] != 0) {
        c->r[14] = *W(ctx + 8);
        ARG(0) = c->r[25] & 0xF;
        c->r[24] = 0xFF0000u;
        c->r[9] = 0x10000000u;
        c->r[3] = ARG(0) << 16;
        c->r[5] = 0xFFFFFFu;
        c->r[15] = c->r[3] | 0x10000000u;
        c->r[13] = c->r[10] & 0xFFFFFF;
        c->r[9] = c->r[14] + 4;
        c->r[6] = 0x1000000u;
        c->r[25] = c->r[13] | 0x1000000u;
        c->r[10] = c->r[9] + 4;
        *W(c->r[14]) = c->r[15];
        *W(ctx + 8) = c->r[10];
        *W(c->r[9]) = c->r[25];
    }
    c->r[13] = c->r[12] & 7;
    if ((int32_t)c->r[8] > 0) {
        c->r[10] = c->r[13] << 16;
        ARG(0) = *W(ctx + 8);
        c->r[12] = c->r[10] | c->r[7];
        c->r[7] = 0x4000000u;
        c->r[2] = c->r[12] | 0x4000000u;
        do {
            c->r[8] -= 1;
            *W(ARG(0)) = c->r[2];
            ARG(0) += 4;
        } while (c->r[8] != 0);
        *W(ctx + 8) = ARG(0);
    }
}

/* (ctx, psm, sx, sy, width, height, srcw, src, dx, dy, destw, dest): an image copy: the source
 * 0xB2 / 0xB3 and its position 0xEB, the destination 0xB4 / 0xB5 and its position 0xEC, the size
 * 0xEE and the transfer 0xEA (1 for the 32-bit format 3). Stack arguments at sp + 16..28. */
SFA_FUNC(089E93B4, list_copy_image) {
    c->r[29] -= 0x10;
    *W(c->r[29] + 4) = c->r[17];
    c->r[14] = 0xFF0000u;
    c->r[15] = c->r[11] >> 24;
    c->r[17] = *W(c->r[29] + 28);
    c->r[13] = *W(ARG(0) + 8);
    *W(c->r[29]) = c->r[16];
    c->r[2] = c->r[17] >> 24;
    c->r[16] = 0xFFFFFFu;
    c->r[24] = c->r[11] & 0xFFFFFF;
    c->r[12] = c->r[2] & 0xF;
    c->r[2] = 0xB2000000u;
    c->r[25] = c->r[24] | 0xB2000000u;
    c->r[3] = c->r[15] & 0xF;
    c->r[24] = c->r[3] << 16;
    c->r[3] = c->r[12] << 16;
    c->r[12] = *W(c->r[29] + 20);
    *W(c->r[13]) = c->r[25];
    c->r[25] = c->r[24] | c->r[10];
    c->r[2] = c->r[7] << 10;
    c->r[10] = *W(c->r[29] + 24);
    c->r[24] = c->r[2] | c->r[6];
    c->r[9] -= 1;
    c->r[6] = *W(c->r[29] + 16);
    c->r[11] = c->r[3] | c->r[10];
    c->r[8] -= 1;
    c->r[3] = 0xB3000000u;
    c->r[2] = 0xEB000000u;
    c->r[9] <<= 10;
    c->r[14] = c->r[25] | 0xB3000000u;
    c->r[9] |= c->r[8];
    c->r[25] = c->r[24] | 0xEB000000u;
    c->r[8] = c->r[17] & 0xFFFFFF;
    c->r[12] <<= 10;
    c->r[16] = 0xB4000000u;
    c->r[2] = 0xB5000000u;
    c->r[10] = c->r[12] | c->r[6];
    c->r[24] = c->r[8] | 0xB4000000u;
    c->r[6] = c->r[13] + 4;
    c->r[16] = c->r[11] | 0xB5000000u;
    c->r[3] = 0xEC000000u;
    *W(c->r[6] + 12) = c->r[16];
    c->r[5] ^= 3;
    c->r[11] = c->r[10] | 0xEC000000u;
    c->r[17] = *W(c->r[29] + 4);
    c->r[16] = *W(c->r[29]);
    c->r[5] = c->r[5] < 1;
    c->r[8] = 0xEE000000u;
    c->r[3] = 0xEA000000u;
    c->r[10] = c->r[9] | 0xEE000000u;
    c->r[2] = c->r[6] + 0x1C;
    c->r[8] = c->r[5] | 0xEA000000u;
    *W(ARG(0) + 8) = c->r[2];
    *W(c->r[6]) = c->r[14];
    *W(c->r[6] + 4) = c->r[25];
    *W(c->r[6] + 8) = c->r[24];
    *W(c->r[6] + 16) = c->r[11];
    *W(c->r[6] + 20) = c->r[10];
    *W(c->r[6] + 24) = c->r[8];
    c->r[29] += 0x10;
}

/* Tail of a sprite draw (s2 the context, s0..s4 / the frame's +36..+44 its fields): the 0xD3
 * state word, a jump over the five-word vertex block it writes (texture coordinates and
 * positions from the frame), 0x089E8EE8 (ctx, 6, 0x1280011C, 2, 0, the block), the closing
 * 0xD3000000; s0..s4 and ra restored, the 0x20 frame popped. */
SFA_FUNC(089E96EC, sprite_draw_tail) {
    c->r[10] = *W(c->r[18] + 8);
    c->r[12] = 0xD3000000u;
    c->r[15] = 0xD3000001u;
    c->r[12] = c->r[10] + 0x20;
    c->r[6] = *W(c->r[29] + 44);
    c->r[9] = *W(c->r[29] + 40);
    c->r[2] = c->r[12] >> 24;
    c->r[16] = *W(c->r[29] + 36);
    c->r[3] = c->r[2] & 0xF;
    c->r[17] = 0xFF0000u;
    c->r[2] = c->r[3] << 16;
    c->r[3] = 0x10000000u;
    c->r[13] = c->r[9] << 9;
    c->r[2] |= 0x10000000u;
    c->r[11] = c->r[6] << 10;
    c->r[9] = 0xFFFFFFu;
    *W(c->r[10]) = c->r[2];
    c->r[11] |= c->r[13];
    c->r[9] = c->r[12] & 0xFFFFFF;
    c->r[14] = c->r[16] << 8;
    c->r[2] = 0x8000000u;
    c->r[13] = c->r[9] | 0x8000000u;
    c->r[3] = c->r[10] + 4;
    c->r[2] = c->r[11] | c->r[14];
    *W(c->r[3]) = c->r[13];
    c->r[16] = c->r[25] + c->r[8];
    c->r[13] = c->r[3] + 4;
    c->r[14] = c->r[2] | c->r[15];
    c->r[17] = c->r[19] + ARG(0);
    c->r[15] = c->r[12] + 4;
    *W(c->r[13] + 12) = c->r[24];
    c->r[7] = 0x12800000u;
    ARG(0) = c->r[18];
    *H(c->r[13] + 16) = (uint16_t)c->r[16];
    c->r[6] = 0x1280011Cu;
    c->r[5] = 6;
    *H(c->r[13] + 18) = (uint16_t)c->r[17];
    c->r[7] = 2;
    c->r[8] = 0;
    *H(c->r[13] + 20) = (uint16_t)c->r[20];
    c->r[9] = c->r[13];
    *W(c->r[18] + 8) = c->r[15];
    *W(c->r[13]) = c->r[24];
    *H(c->r[13] + 6) = (uint16_t)c->r[19];
    *H(c->r[13] + 8) = (uint16_t)c->r[20];
    *W(c->r[12]) = c->r[14];
    *H(c->r[13] + 4) = (uint16_t)c->r[25];
    c->r[31] = 0x089E97ACu; f_089E8EE8(c);
    c->r[5] = *W(c->r[18] + 8);
    c->r[31] = *W(c->r[29] + 20);
    c->r[20] = *W(c->r[29] + 16);
    ARG(0) = c->r[5] + 4;
    *W(c->r[18] + 8) = ARG(0);
    c->r[2] = 0xD3000000u;
    c->r[19] = *W(c->r[29] + 12);
    c->r[18] = *W(c->r[29] + 8);
    c->r[17] = *W(c->r[29] + 4);
    c->r[16] = *W(c->r[29]);
    *W(c->r[5]) = 0xD3000000u;
    c->r[29] += 0x20;
}

/* (m): an ending scene's steps by +2: 0 starts a 0xB4 wait at +4 with 0x088E448C (2); 1 counts
 * it down; 2 runs 0x088E4770 and 0x088E1444; 3 0x088DF754 (0x088DD124) and clears +12 / +16 /
 * +37; 4 0x088E48EC (m, 0x81001003); 0x64 0x088D56C4. */
SFA_FUNC(088E683C, ending_scene_steps_b) {
    uint32_t m = frame_x_in(c);
    uint32_t s = *H(m + 2);
    ARG(0) = s;
    c->r[5] = 0x64;
    if (!((int32_t)s < 5)) {
        if (s == 0x64) call_x(c, m, f_088D56C4, 0x088E695Cu);
    } else if (s == 0 || s == 1) {
        int32_t t;
        if (s == 0) {
            *H(m + 4) = 0xB4;
            ARG(0) = 2; c->r[31] = 0x088E68ACu; f_088E448C(c);
            uint32_t st = *H(m + 2);
            c->r[5] = (uint32_t)S16(m + 4);
            *H(m + 2) = (uint16_t)(st + 1);
            t = (int32_t)c->r[5] - 1;
        } else t = S16(m + 4) - 1;
        c->r[5] = (uint32_t)t << 16;
        *H(m + 4) = (uint16_t)t;
        if ((int16_t)t == 0) *H(m + 2) = (uint16_t)(*H(m + 2) + 1);
    } else if (s == 2) {
        c->r[31] = 0x088E68F8u; f_088E4770(c);
        c->r[31] = 0x088E6900u; f_088E1444(c);
        *H(m + 2) = (uint16_t)(*H(m + 2) + 1);
    } else if (s == 3) {
        c->r[31] = 0x088E6918u; f_088DD124(c);
        ARG(0) = c->r[2]; c->r[31] = 0x088E6920u; f_088DF754(c);
        uint32_t st = *H(m + 2);
        *W(m + 12) = 0;
        *W(m + 16) = 0;
        *B(m + 37) = 0;
        *H(m + 2) = (uint16_t)(st + 1);
    } else if (s == 4) {
        ARG(0) = m; c->r[5] = 0x81001003u;
        c->r[31] = 0x088E694Cu; f_088E48EC(c);
    }
    frame_x_out(c);
}

/* (x): a jump attack's steps: 0 starts (step 1, 0x0886D440, 0x088370D8, action 0x2F in the air
 * +73 else 0x2B); 1 waits for a +76 hit to step on (+237 -1, +82 0x1E, the 0x088823E0 push (dx,
 * dy) by the air state, then `after`), with 0x08861848; 2 the +82 timer, at 0 the landing (+73)
 * and 0x0886DC78, else 0x08861848. */
static void jump_attack_steps(Cpu *c, uint32_t dx_air, uint32_t dy_air, uint32_t dx_gnd, uint32_t dy_gnd,
                              void (*after)(Cpu *), uint32_t base, uint32_t adj) {
    uint32_t x = frame_x_in(c);
    uint32_t s = *B(x + 7);
    c->r[5] = 1;
    if (s == 0) {
        *B(x + 7) = 1;
        call_x(c, x, f_0886D440, base + 0x2C);
        call_x(c, x, f_088370D8, base + 0x34);
        if (S8(x + 73) != 0) { c->r[5] = 0x2F; call_x(c, x, f_0886163C, base + 0x4C); }
        else { c->r[5] = 0x2B; call_x(c, x, f_0886163C, base + 0x5C); }
    } else if (s == 1) {
        c->r[5] = (uint32_t)S8(x + 76);
        if (c->r[5] != 0) {
            *B(x + 7) = 2;
            *B(x + 237) = 0xFF;
            *H(x + 82) = 0x1E;
            int air = S8(x + 73) != 0;
            c->r[5] = air ? dx_air : dx_gnd;
            c->r[6] = air ? dy_air : dy_gnd;
            call_x(c, x, f_088823E0, base + 0xB4 - adj);
            call_x(c, x, after, base + 0xBC - adj);
        }
        call_x(c, x, f_08861848, base + 0xC4 - adj);
    } else if (s == 2) {
        int32_t t = S16(x + 82) - 1;
        c->r[5] = (uint32_t)t << 16;
        *H(x + 82) = (uint16_t)t;
        if ((int16_t)t != 0) call_x(c, x, f_08861848, base + 0xF8 - adj);
        else {
            if (S8(x + 73) != 0) {
                *B(x + 4) = 1;
                c->r[5] = 3;
                *B(x + 5) = 0;
                *B(x + 6) = 3;
                *B(x + 7) = 1;
            }
            call_x(c, x, f_0886DC78, base + 0x124 - adj);
        }
    }
    frame_x_out(c);
}
SFA_FUNC(0890C0CC, jump_attack_steps_a) {
    jump_attack_steps(c, 0xFFFFFFF6u, 0x6A, 0xFFFFFFF8u, 0x51, f_0890D230, 0x0890C0CCu, 0);
}
SFA_FUNC(0891B5C4, jump_attack_steps_b) {
    jump_attack_steps(c, 0xFFFFFFF9u, 0x50, 0xA, 0x50, f_0891C570, 0x0891B5C4u, 4);
}

SFA_FUNC(08955D08, jump_attack_steps_c) {
    jump_attack_steps(c, 0xFFFFFFF6u, 0x6A, 0xFFFFFFF8u, 0x51, f_08956E6C, 0x08955D08u, 0);
}

/* (x): a jump attack's steps as above with one action call (0x2B, 0x2F in the air), the push
 * (-3, 0x41) in the air or (0x13, 0x33) and 0x08987838. */
SFA_FUNC(08985800, jump_attack_steps_d) {
    uint32_t x = frame_x_in(c);
    uint32_t s = *B(x + 7);
    c->r[5] = 1;
    if (s == 0) {
        *B(x + 7) = 1;
        call_x(c, x, f_0886D440, 0x0898582Cu);
        call_x(c, x, f_088370D8, 0x08985834u);
        c->r[5] = S8(x + 73) != 0 ? 0x2F : 0x2B;
        call_x(c, x, f_0886163C, 0x08985850u);
    } else if (s == 1) {
        c->r[5] = (uint32_t)S8(x + 76);
        if (c->r[5] != 0) {
            *B(x + 7) = 2;
            *B(x + 237) = 0xFF;
            *H(x + 82) = 0x1E;
            int air = S8(x + 73) != 0;
            c->r[5] = air ? 0xFFFFFFFDu : 0x13;
            c->r[6] = air ? 0x41 : 0x33;
            call_x(c, x, f_088823E0, 0x089858A8u);
            call_x(c, x, f_08987838, 0x089858B0u);
        }
        call_x(c, x, f_08861848, 0x089858B8u);
    } else if (s == 2) {
        int32_t t = S16(x + 82) - 1;
        c->r[5] = (uint32_t)t << 16;
        *H(x + 82) = (uint16_t)t;
        if ((int16_t)t != 0) call_x(c, x, f_08861848, 0x089858ECu);
        else {
            if (S8(x + 73) != 0) {
                *B(x + 4) = 1;
                c->r[5] = 3;
                *B(x + 5) = 0;
                *B(x + 6) = 3;
                *B(x + 7) = 1;
            }
            call_x(c, x, f_0886DC78, 0x08985918u);
        }
    }
    frame_x_out(c);
}

/* (x): the +83 timer: past 0 0x08937C84 (0) and 0x0886E3CC (8, 4); a +76 hit with the +928 flag
 * steps on (+83 / +82 0x3C, the flag and +912..+918 cleared, +919 1, 0x08937DA4, action 0x14);
 * else the +82 countdown (0x08937D14 while it lasts), 0x08861848, 0x08937DF0 and 0x0886E3CC
 * (8, 4). */
SFA_FUNC(08937A00, timer83_hit_14) {
    uint32_t x = frame_x_in(c);
    c->r[5] = x + 0x52;
    uint32_t t83 = c->r[5] + 1;
    int32_t t = S8(t83) - 1;
    *B(t83) = (uint8_t)t;
    if ((int8_t)t < 0) {
        c->r[5] = 0;
        call_x(c, x, f_08937C84, 0x08937B00u);
    } else {
        c->r[6] = x + 0x3A0;
        if ((S8(x + 76) & 1) && S8(c->r[6] + 32) != 0) {
            *B(x + 7) = (uint8_t)(*B(x + 7) + 1);
            *B(t83) = 0x3C;
            *B(c->r[5]) = 0x3C;
            *B(c->r[6] + 32) = 0;
            for (int k = 918; k >= 913; k--) *B(x + k) = 0;
            *B(x + 912) = 0;
            *B(x + 919) = 1;
            call_x(c, x, f_08937DA4, 0x08937AB8u);
            c->r[5] = 0x14;
            call_x(c, x, f_088616EC, 0x08937AC4u);
            frame_x_out(c);
            return;
        }
        int32_t u = S8(c->r[5]) - 1;
        *B(c->r[5]) = (uint8_t)u;
        if ((int8_t)u >= 0) call_x(c, x, f_08937D14, 0x08937ADCu);
        call_x(c, x, f_08861848, 0x08937AE4u);
        call_x(c, x, f_08937DF0, 0x08937AECu);
    }
    ARG(0) = x; c->r[5] = 8; c->r[6] = 4;
    c->r[31] = 0x08937B10u; f_0886E3CC(c);
    frame_x_out(c);
}
