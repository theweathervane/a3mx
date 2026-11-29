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
void f_088047B4(Cpu *c); void f_088D56C4(Cpu *c); void f_088DD124(Cpu *c); void f_088DF6B0(Cpu *c);
void f_088DF754(Cpu *c); void f_088DF828(Cpu *c); void f_088E135C(Cpu *c); void f_088E3ED8(Cpu *c);
void f_088E475C(Cpu *c); void f_088E4780(Cpu *c); void f_088E48EC(Cpu *c); void f_088E49A4(Cpu *c);
void f_088E5FF4(Cpu *c); void f_089E8EE8(Cpu *c); void f_089E9340(Cpu *c); void f_089E94E4(Cpu *c);
void f_089EBC5C(Cpu *c); void f_089EBE24(Cpu *c);

/* (m): an ending scene's steps by +2 (at, the compare register, keeps the last step tested):
 * 0 clears +39 / +40 and with +37 runs 0x088E475C / 0x088E4780 and moves the scene on (+0 + 1,
 * step 0), else 0x088E3ED8 (1); 1 waits on 0x088DF6B0 for the 0x088DD124 handle to reach 2
 * (skipping step 2), else releases it (0x088DF754); 2 asks 0x088DF828: negative 0x088E48EC,
 * positive steps on; 3 runs 0x088E49A4, 0x088E5FF4 and 0x088E135C; 4 moves the scene on; 0x64
 * releases the handle and ends (0x088D56C4). A 0x20 frame keeping s0 / s1. */
SFA_FUNC(088E61D4, ending_scene_steps_c) {
    c->r[29] -= 0x20;
    uint32_t sp = c->r[29];
    *W(sp + 16) = c->r[16];
    uint32_t m = ARG(0);
    c->r[16] = m;
    uint32_t s = *H(m + 2);
    ARG(0) = s;
    *W(sp + 20) = c->r[17];
    *W(sp + 24) = c->r[31];
    c->r[5] = 0x64;
    if (s >= 5) {
        if (s == 0x64) {
            c->r[31] = 0x088E635Cu; f_088DD124(c);
            ARG(0) = c->r[2]; c->r[31] = 0x088E6364u; f_088DF754(c);
            ARG(0) = m; c->r[31] = 0x088E636Cu; f_088D56C4(c);
        }
        goto out;
    }
    c->r[1] = s + 1 < 4 ? s + 1 : 4;
    switch (s) {
    case 0:
        *B(m + 39) = 0;
        ARG(0) = *B(m + 37);
        *B(m + 40) = 0;
        if (ARG(0) != 0) {
            c->r[31] = 0x088E6250u; f_088E475C(c);
            c->r[31] = 0x088E6258u; f_088E4780(c);
            ARG(0) = *H(m);
            *H(m + 2) = 0;
            *H(m) = (uint16_t)(ARG(0) + 1);
        } else {
            ARG(0) = 1; c->r[31] = 0x088E6274u; f_088E3ED8(c);
            *H(m + 2) = (uint16_t)(*H(m + 2) + 1);
        }
        break;
    case 1: {
        c->r[31] = 0x088E628Cu; f_088DD124(c);
        c->r[17] = c->r[2];
        ARG(0) = c->r[17]; c->r[31] = 0x088E6298u; f_088DF6B0(c);
        if (c->r[2] == 2) {
            ARG(0) = 2;
            *H(m + 2) = (uint16_t)(*H(m + 2) + 1);
        } else {
            ARG(0) = c->r[17]; c->r[31] = 0x088E62C4u; f_088DF754(c);
        }
        c->r[17] = (uint32_t)*H(m + 2) + 1;
        *H(m + 2) = (uint16_t)c->r[17];
        break;
    }
    case 2:
        c->r[31] = 0x088E62DCu; f_088DD124(c);
        ARG(0) = c->r[2]; c->r[31] = 0x088E62E4u; f_088DF828(c);
        ARG(0) = c->r[2];
        c->r[5] = c->r[2];
        if ((int32_t)c->r[2] < 0) { ARG(0) = m; c->r[31] = 0x088E62F8u; f_088E48EC(c); }
        else if ((int32_t)c->r[2] > 0) *H(m + 2) = (uint16_t)(*H(m + 2) + 1);
        break;
    case 3:
        ARG(0) = m; c->r[31] = 0x088E6320u; f_088E49A4(c);
        ARG(0) = m; c->r[31] = 0x088E6328u; f_088E5FF4(c);
        c->r[31] = 0x088E6330u; f_088E135C(c);
        *H(m + 2) = (uint16_t)(*H(m + 2) + 1);
        break;
    case 4:
        ARG(0) = *H(m);
        *H(m + 2) = 0;
        *H(m) = (uint16_t)(ARG(0) + 1);
        break;
    }
out:
    c->r[16] = *W(sp + 16);
    c->r[17] = *W(sp + 20);
    c->r[31] = *W(sp + 24);
    c->r[29] += 0x20;
}

/* (ctx, x, y, z, w, h, xw, yh; u, v, flip u, flip v, kind on the stack): a two-vertex sprite put
 * inline in the display list (behind a base / jump pair): vertex 0 (u, v, x, y, z), vertex 1
 * (u + w, v + h, x + xw, y + yh, z), the u and v pairs swapped by the flips. Kind 1, 2 and 3
 * rotate it by swapping y, x and y, or x between the vertices before the draw tail 0x089E9340;
 * kind 0 or less draws it here as sprites (prim 6, 2 vertices, vtype 0x12800102, by
 * 0x089E8EE8). A 0x10 frame keeping ra. */
SFA_FUNC(089E925C, list_sprite_inline) {
    c->r[29] -= 0x10;
    uint32_t sp = c->r[29];
    *W(sp) = c->r[31];
    uint32_t ctx = ARG(0), x = c->r[5], y = c->r[6], z = c->r[7];
    c->r[24] = ctx;
    uint32_t p = *W(ctx + 8);
    uint32_t u0 = *W(sp + 16), v0 = *W(sp + 20);
    uint32_t end = p + 0x1C;
    c->r[12] = end;
    c->r[14] = v0;
    c->r[13] = u0;
    c->r[3] = 0x10000000u | (((end >> 24) & 0xF) << 16);
    c->r[4] = 0x08000000u | (end & 0xFFFFFF);
    c->r[25] = *W(sp + 32);
    *W(p) = c->r[3];
    *W(p + 4) = c->r[4];
    uint32_t v = p + 8;
    c->r[15] = v;
    uint32_t u1 = u0 + c->r[8];
    c->r[3] = u1;
    c->r[8] = x + c->r[10];
    *H(v + 4) = (uint16_t)x;
    c->r[4] = v0 + c->r[9];
    c->r[2] = y + c->r[11];
    c->r[5] = *W(sp + 24);
    *H(v + 12) = (uint16_t)c->r[4];
    *H(v + 14) = (uint16_t)c->r[8];
    *H(v + 16) = (uint16_t)c->r[2];
    *H(v + 18) = (uint16_t)z;
    *W(ctx + 8) = end;
    *H(v) = (uint16_t)u0;
    *H(v + 2) = (uint16_t)v0;
    *H(v + 6) = (uint16_t)y;
    *H(v + 8) = (uint16_t)z;
    *H(v + 10) = (uint16_t)u1;
    if (c->r[5] != 0) { *H(v) = (uint16_t)u1; *H(v + 10) = (uint16_t)u0; }
    c->r[3] = *W(sp + 28);
    c->r[7] = 1;
    if (c->r[3] != 0) {
        c->r[6] = (uint32_t)S16(v + 2);
        c->r[5] = *H(v + 12);
        *H(v + 12) = (uint16_t)c->r[6];
        *H(v + 2) = (uint16_t)c->r[5];
    }
    int32_t kind = (int32_t)c->r[25];
    c->r[9] = kind < 2;
    if (kind == 1) {
        c->r[13] = (uint32_t)S16(v + 6);
        c->r[12] = *H(v + 16);
        *H(v + 16) = (uint16_t)c->r[13];
        *H(v + 6) = (uint16_t)c->r[12];
        f_089E9340(c);
        return;
    }
    if (c->r[9] != 0) {
        ARG(0) = ctx; c->r[5] = 6; c->r[6] = 0x12800102u; c->r[7] = 2; c->r[8] = 0; c->r[9] = v;
        c->r[31] = 0x089E9360u; f_089E8EE8(c);
        c->r[31] = *W(c->r[29]);
        c->r[29] += 0x10;
        return;
    }
    c->r[10] = 2;
    c->r[11] = 3;
    if (kind == 2) {
        c->r[2] = (uint32_t)S16(v + 4);
        c->r[8] = (uint32_t)S16(v + 6);
        c->r[14] = *H(v + 14);
        c->r[25] = *H(v + 16);
        *H(v + 14) = (uint16_t)c->r[2];
        *H(v + 4) = (uint16_t)c->r[14];
        *H(v + 6) = (uint16_t)c->r[25];
        *H(v + 16) = (uint16_t)c->r[8];
    } else if (kind == 3) {
        c->r[3] = (uint32_t)S16(v + 4);
        ARG(0) = *H(v + 14);
        *H(v + 14) = (uint16_t)c->r[3];
        *H(v + 4) = (uint16_t)ARG(0);
    }
    f_089E9340(c);
}

/* (ctx, kind, colour, bits, ..., t1): the strip draw's colour word by kind (bits << 24 for 3,
 * << 31 for 1, << 28 for 2, ORed into the colour), then the strip 0x089E94E4. A 0x10 frame
 * keeping s0 (the context) and ra. */
SFA_FUNC(089E94A8, list_strip_by_kind) {
    c->r[29] -= 0x10;
    c->r[3] = 3;
    *W(c->r[29]) = c->r[16];
    c->r[13] = c->r[9];
    c->r[16] = ARG(0);
    *W(c->r[29] + 4) = c->r[31];
    c->r[12] = c->r[6];
    c->r[2] = c->r[7] << 24;
    if (c->r[5] == 3) { c->r[12] |= c->r[2]; f_089E94E4(c); return; }
    c->r[3] = 1;
    c->r[2] = c->r[7] << 31;
    if (c->r[5] == 1) { c->r[12] |= c->r[2]; f_089E94E4(c); return; }
    ARG(0) = 2;
    c->r[2] = c->r[7] << 28;
    if (c->r[5] == 2) c->r[12] |= c->r[2];
    f_089E94E4(c);
}

/* Fragment of a voice's decode in its parent's frame (a3 the voice, a1 0x30, t2 the output, t3
 * the voice block): the next ADPCM block is decoded (0x089EBC5C) into the voice's history pair
 * at 0x08E72B14; then by its flag the read position (+32 of the voice's 0x08E72AE4 entry) moves
 * on 16 bytes, or 6 marks the loop start (+16 the old position) and 3 jumps back to it (+20 the
 * end). The parent goes on at 0x089EBE24. */
SFA_FUNC(089EBE88, voice_decode_next_block) {
    int64_t m = (int64_t)(int32_t)c->r[7] * (int32_t)c->r[5];
    c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
    c->r[17] = 0x08E72B14u;
    c->r[5] = *W(c->r[11] + 12208);
    c->r[2] = c->r[17] + 4;
    c->r[16] = c->lo;
    ARG(0) = c->r[10];
    c->r[7] = c->r[16] + c->r[2];
    c->r[6] = c->r[16] + c->r[17];
    c->r[31] = 0x089EBEB0u; f_089EBC5C(c);
    c->r[10] = 3;
    c->r[14] = 6;
    if (c->r[2] == 3) {
        c->r[3] = c->r[17] - 0x30;
        c->r[25] = c->r[16] + c->r[3];
        c->r[8] = *W(c->r[25] + 32);
        c->r[9] = *W(c->r[25] + 16);
        *W(c->r[25] + 20) = c->r[8];
        *W(c->r[25] + 32) = c->r[9];
    } else if (c->r[2] == 6) {
        c->r[12] = c->r[17] - 0x30;
        c->r[24] = c->r[17] - 0x30;
        c->r[15] = c->r[16] + c->r[24];
        c->r[16] = *W(c->r[15] + 32);
        c->r[17] = c->r[16] + 0x10;
        *W(c->r[15] + 32) = c->r[17];
        *W(c->r[15] + 16) = c->r[16];
    } else {
        c->r[12] = c->r[17] - 0x30;
        ARG(0) = c->r[16] + c->r[12];
        c->r[6] = *W(ARG(0) + 32);
        c->r[11] = c->r[6] + 0x10;
        *W(ARG(0) + 32) = c->r[11];
    }
    f_089EBE24(c);
}

/* (fd, src, n, flush): a buffered write. With flush 1 the 128-byte buffer at 0x08E757D8 goes
 * out by 0x088047B4 (its count 0x08AD8530) and starts over; else the n bytes are copied in, the
 * buffer going out whenever it fills, and the count copied (0 when a write fails) is returned.
 * A 0x30 frame keeping s0..s6. */
SFA_FUNC(089F3E94, buffered_write) {
    c->r[29] -= 0x30;
    uint32_t sp = c->r[29];
    *W(sp + 20) = c->r[17];
    *W(sp + 24) = c->r[18];
    c->r[8] = 1;
    uint32_t fd = ARG(0), src = c->r[5], n = c->r[6];
    c->r[18] = fd; c->r[17] = src;
    *W(sp + 16) = c->r[16];
    *W(sp + 28) = c->r[19];
    *W(sp + 32) = c->r[20];
    *W(sp + 36) = c->r[21];
    *W(sp + 40) = c->r[22];
    *W(sp + 44) = c->r[31];
    c->r[16] = n;
    const uint32_t buf = 0x08E757D8u, count = 0x08AD8530u, pos = 0x08AD8534u;
    if (c->r[7] == 1) {
        c->r[16] = 0x08AE0000u;
        c->r[17] = buf;
        ARG(0) = fd; c->r[5] = buf; c->r[6] = *W(count);
        c->r[31] = 0x089F3F08u; f_088047B4(c);
        *W(count) = 0;
        ARG(0) = 0x08AE0000u;
        *W(pos) = buf;
    } else {
        c->r[19] = 0;
        c->r[22] = 0x08E70000u;
        if (n != 0) {
            c->r[22] = buf;
            c->r[20] = c->r[21] = 0x08AE0000u;
            do {
                *B(*W(pos)) = (uint8_t)S8(src + c->r[19]);
                *W(pos) += 1;
                uint32_t k = *W(count) + 1;
                ARG(0) = k;
                c->r[5] = (int32_t)k < 128;
                *W(count) = k;
                if (c->r[5] == 0) {
                    ARG(0) = fd; c->r[5] = buf; c->r[6] = k;
                    c->r[31] = 0x089F3F7Cu; f_088047B4(c);
                    *W(pos) = buf;
                    *W(count) = 0;
                    if (c->r[2] == 0) { c->r[2] = 0; goto out; }
                }
                c->r[19]++;
                ARG(0) = src + c->r[19];
            } while (c->r[19] < n);
        } else ARG(0) = 0;
        c->r[2] = c->r[19];
    }
out:
    c->r[16] = *W(sp + 16);
    c->r[17] = *W(sp + 20);
    c->r[18] = *W(sp + 24);
    c->r[19] = *W(sp + 28);
    c->r[20] = *W(sp + 32);
    c->r[21] = *W(sp + 36);
    c->r[22] = *W(sp + 40);
    c->r[31] = *W(sp + 44);
    c->r[29] += 0x30;
}
