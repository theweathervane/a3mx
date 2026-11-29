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
void f_08822EAC(Cpu *c); void f_088389A0(Cpu *c); void f_08839014(Cpu *c); void f_08839E40(Cpu *c);
void f_088616EC(Cpu *c); void f_08861848(Cpu *c); void f_0886469C(Cpu *c); void f_08869D18(Cpu *c);
void f_0886CA2C(Cpu *c); void f_0887C408(Cpu *c); void f_089E11E4(Cpu *c); void f_089E81F0(Cpu *c);
void f_089E8324(Cpu *c); void f_089E832C(Cpu *c); void f_089E925C(Cpu *c); void f_089E94A8(Cpu *c);
void f_089EA70C(Cpu *c); void f_089F3E94(Cpu *c);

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

/* (h): flushes nothing: the buffered write of handle h's +14 with no bytes (mode 2). */
SFA_FUNC(089F3E6C, buffered_write_none) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[31];
    ARG(0) = (uint32_t)S16(ARG(0) + 14);
    c->r[5] = 0; c->r[6] = 0; c->r[7] = 2;
    c->r[31] = 0x089F3E88u; f_089F3E94(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (flags): the current sprite (0x08E69348) drawn with the flip bits 1 / 2 / 4: with 0x10 as a
 * strip by kind (0x089E94A8, its +24 kind, +72 colour, +76 bits, +80), else by the sprite draw
 * tail 0x089E832C, in a 0x20 frame popped by 0x089E8324. */
SFA_FUNC(089E82CC, sprite_draw_flags) {
    uint32_t f = ARG(0);
    c->r[6] = f;
    c->r[5] = f >> 1;
    c->r[3] = f >> 2;
    c->r[8] = f & 0x10;
    uint32_t o = *W(0x08E69348u);
    c->r[7] = o;
    c->r[29] -= 0x20;
    c->r[14] = c->r[5] & 1;
    c->r[13] = c->r[3] & 1;
    c->r[12] = f & 1;
    *W(c->r[29] + 16) = c->r[31];
    c->r[10] = c->r[14];
    ARG(0) = o;
    c->r[11] = c->r[13];
    c->r[9] = c->r[12];
    if (c->r[8] == 0) { f_089E832C(c); return; }
    c->r[5] = *W(o + 24);
    c->r[6] = *W(o + 72);
    c->r[8] = *W(o + 80);
    c->r[7] = *W(o + 76);
    c->r[31] = 0x089E8320u; f_089E94A8(c);
    c->r[31] = *W(c->r[29] + 16);
    f_089E8324(c);
}

/* (x, y, z, u, v, flips, kind): the current sprite (0x08E69348) as an inline two-vertex sprite
 * (0x089E925C, the sprite's +56..+68 as the extents, flip u / v from bits 1 / 2), then 0x089EA70C,
 * in a 0x30 frame popped by 0x089E81F0. */
SFA_FUNC(089E818C, sprite_draw_rect) {
    uint32_t flips = c->r[9];
    c->r[15] = flips >> 1;
    c->r[29] -= 0x30;
    uint32_t sp = c->r[29];
    c->r[12] = flips & 1;
    c->r[13] = c->r[15] & 1;
    c->r[11] = 0x08E70000u;
    *W(sp + 32) = c->r[31];
    c->r[3] = c->r[5];
    c->r[2] = ARG(0);
    uint32_t o = *W(0x08E69348u);
    c->r[14] = o;
    *W(sp) = c->r[7];
    c->r[5] = c->r[2];
    c->r[7] = c->r[6];
    *W(sp + 8) = c->r[12];
    ARG(0) = o;
    c->r[6] = c->r[3];
    *W(sp + 12) = c->r[13];
    *W(sp + 4) = c->r[8];
    *W(sp + 16) = c->r[10];
    c->r[8] = *W(o + 56);
    c->r[9] = *W(o + 60);
    c->r[10] = *W(o + 64);
    c->r[11] = *W(o + 68);
    c->r[31] = 0x089E81E8u; f_089E925C(c);
    c->r[31] = 0x089E81F0u; f_089EA70C(c);
    f_089E81F0(c);
}

/* (list): releases the finished entries of a 12-byte entry list (+0 the entries, +4 the count):
 * an entry's object (+8, word aligned) in state 2 (+16) with +64 1 and both +8 / +12 set is
 * handed to 0x089E11E4 (the entry taking the object's +0) and, when that takes, cleared (+0 / +4
 * -1, the rest 0) with the live count 0x092E0984 one less. -1 for an empty list, else 0. A 0x40
 * frame keeping s0..s7 and fp. */
SFA_FUNC(0880AF14, entry_list_release) {
    c->r[29] -= 0x40;
    uint32_t sp = c->r[29];
    static const int keep[] = { 16, 17, 18, 19, 20, 21, 22, 23, 30, 31 };
    for (int k = 0; k < 10; k++) *W(sp + 16 + 4 * k) = c->r[keep[k]];
    uint32_t list = ARG(0);
    int32_t n = (int32_t)*W(list + 4);
    c->r[17] = (uint32_t)n;
    c->r[16] = list;
    if (n == 0) { c->r[2] = 0xFFFFFFFFu; goto out; }
    c->r[18] = 0;
    ARG(0) = 0 < n;
    c->r[21] = 2;
    if (n > 0) {
        c->r[22] = 1;
        c->r[30] = 0xFFFFFFFFu;
        c->r[19] = 0;
        c->r[23] = 0x092E0000u;
        do {
            uint32_t e = *W(list) + c->r[19];
            ARG(0) = e;
            uint32_t ob = *W(e + 8);
            c->r[20] = ob;
            int take = 0;
            if ((c->r[5] = ob & 3) == 0 && (c->r[5] = *W(ob + 16)) == 2 && (c->r[5] = *H(ob + 64)) == 1
                && (c->r[5] = *W(ob + 8)) != 0 && (c->r[5] = *W(ob + 12)) != 0) {
                c->r[6] = *W(ob);
                c->r[5] = e;
                ARG(0) = ob;
                *W(e + 8) = c->r[6];
                c->r[31] = 0x0880B004u; f_089E11E4(c);
                take = (int32_t)c->r[2] >= 0;
            }
            if (take) {
                *W(0x092E0984u) -= 1;
                *W(ob) = 0xFFFFFFFFu;
                *W(ob + 4) = 0xFFFFFFFFu;
                for (uint32_t k = 8; k <= 52; k += 4) if (k != 16) *W(ob + k) = 0;
                *W(ob + 16) = 0;
                *H(ob + 64) = 0;
            }
            c->r[18]++;
            ARG(0) = (int32_t)c->r[18] < n;
            c->r[19] += 0xC;
        } while ((int32_t)c->r[18] < n);
    }
    c->r[2] = 0;
out:
    for (int k = 0; k < 10; k++) c->r[keep[k]] = *W(sp + 16 + 4 * k);
    c->r[29] += 0x40;
}

/* (round, fighter): a fighter's turn set-up in the round block 0x09517A78: the turn's entry
 * (+852 by the turn +892, kept at +860, the turn copied to +894) and the round flag (+868 by
 * +856 against the turn's bit) give +899; +920 / +900 / +898 cleared. With the round's +53 bit
 * the two side blocks 0x092E3EA0 / 0x092E4338 swap. Then 0x088389A0, 0x08839E40 and 0x08839014,
 * the fighter's +17 cleared, and +864 rebuilt from the entry's three slot numbers (+8 / +12 /
 * +16, each set bit when not negative). A 0x40 frame keeping s0..s6. */
SFA_FUNC(08838830, turn_setup) {
    c->r[29] -= 0x40;
    uint32_t sp = c->r[29];
    *W(sp + 48) = c->r[20];
    const uint32_t T = 0x09517A78u;
    c->r[20] = T;
    int32_t turn = S16(T + 892);
    c->r[8] = (uint32_t)S8(T + 856);
    *W(sp + 52) = c->r[21];
    uint32_t ent = *W(*W(T + 852) + ((uint32_t)turn << 2));
    c->r[21] = ent;
    *W(T + 860) = ent;
    *W(sp + 32) = c->r[16];
    uint32_t r = ARG(0);
    c->r[16] = r;
    *H(T + 894) = (uint16_t)turn;
    *W(sp + 56) = c->r[22];
    c->r[7] = *W(T + (c->r[8] << 2) + 868);
    c->r[22] = 1;
    *W(sp + 44) = c->r[19];
    ARG(0) = 0x092E3EA0u;
    c->r[6] = c->r[7] & (1u << ((uint32_t)turn & 31));
    *W(sp + 40) = c->r[18];
    c->r[18] = 0x092E3EA0u;
    c->r[19] = 0x092E4338u;
    *W(sp + 36) = c->r[17];
    *W(sp + 60) = c->r[31];
    c->r[17] = c->r[5];
    *B(T + 899) = c->r[6] != 0 ? 1 : 0;
    *W(T + 920) = 0;
    *B(T + 900) = 0;
    *B(T + 898) = 0;
    c->r[5] = (uint32_t)S8(r + 53) & 1;
    if (c->r[5] == 0) { c->r[18] = 0x092E4338u; c->r[19] = 0x092E3EA0u; }
    ARG(0) = T; c->r[5] = c->r[18]; c->r[6] = 0;
    c->r[31] = 0x088388F4u; f_088389A0(c);
    ARG(0) = r; c->r[5] = c->r[17]; c->r[6] = T; c->r[7] = c->r[18]; c->r[8] = c->r[19];
    c->r[31] = 0x0883890Cu; f_08839E40(c);
    ARG(0) = r; c->r[5] = c->r[17]; c->r[6] = T;
    c->r[31] = 0x0883891Cu; f_08839014(c);
    *B(c->r[17] + 17) = 0;
    *W(T + 864) = 0;
    c->r[16] = *W(ent + 8);
    if ((int32_t)c->r[16] >= 0) { c->r[5] = 1u << (c->r[16] & 31); *W(T + 864) |= c->r[5]; }
    ARG(0) = *W(ent + 12);
    if ((int32_t)ARG(0) >= 0) { c->r[5] = *W(T + 864); ARG(0) = c->r[5] | (1u << (ARG(0) & 31)); *W(T + 864) = ARG(0); }
    c->r[21] = *W(ent + 16);
    if ((int32_t)c->r[21] >= 0) { c->r[5] = 1u << (c->r[21] & 31); ARG(0) = *W(T + 864) | c->r[5]; *W(T + 864) = ARG(0); }
    c->r[16] = *W(sp + 32);
    c->r[17] = *W(sp + 36);
    c->r[18] = *W(sp + 40);
    c->r[19] = *W(sp + 44);
    c->r[20] = *W(sp + 48);
    c->r[21] = *W(sp + 52);
    c->r[22] = *W(sp + 56);
    c->r[31] = *W(sp + 60);
    c->r[29] += 0x40;
}

/* (x): a timed effect. Step 0 starts it (step 1, +96 / +100 the 2-frame cycle over the frames
 * 0x24..0x26, +82 0x7F, +820 2, +262 1, +696 0, two 0x39 effects (2, 3) tied to x by +88,
 * action 0). Then while +77 is clear: unless +80, every third frame (+820) 0x0886CA2C (1); the
 * +96 cycle puts the frame +100 into +656; +82 counts down, at -1 the effect 0x223 (by +337) and
 * the end (0x0886469C). Under 95 left +262 clears and, on the 1P side, the end comes once
 * 0x08869D18 lets go; otherwise 0x08861848. */
SFA_FUNC(0898F368, timed_effect_cycle) {
    uint32_t x = frame_x_in(c);
    uint32_t s = *B(x + 7);
    if (s == 0) {
        *B(x + 7) = 1;
        c->r[5] = 2;
        *W(x + 96) = 2;
        *W(x + 100) = 0x24;
        c->r[6] = 0x7F;
        *H(x + 82) = 0x7F;
        *W(x + 820) = 2;
        *B(x + 262) = 1;
        *B(x + 696) = 0;
        ARG(0) = 0x39; c->r[5] = 2; c->r[31] = 0x0898F3BCu; f_08822EAC(c);
        if (c->r[2] != 0) {
            *W(c->r[2] + 88) = x;
            ARG(0) = 0x39; c->r[5] = 3; c->r[31] = 0x0898F3D8u; f_08822EAC(c);
            if (c->r[2] != 0) *W(c->r[2] + 88) = x;
        }
        c->r[5] = 0;
        call_x(c, x, f_088616EC, 0x0898F3F4u);
        goto out;
    }
    if (S8(x + 77) != 0) { call_x(c, x, f_08861848, 0x0898F410u); goto out; }
    if (S8(x + 80) == 0) {
        int32_t t = (int32_t)*W(x + 820) - 1;
        *W(x + 820) = (uint32_t)t;
        if (t < 0) {
            *W(x + 820) = 2;
            c->r[5] = 1;
            call_x(c, x, f_0886CA2C, 0x0898F444u);
        }
    }
    int32_t t = (int32_t)*W(x + 96) - 1;
    *W(x + 96) = (uint32_t)t;
    if (t < 0) {
        uint32_t f = *W(x + 100);
        *W(x + 96) = 2;
        c->r[5] = f + 1;
        *B(x + 656) = (uint8_t)f;
        *W(x + 100) = c->r[5];
        if (!((int32_t)c->r[5] < 39)) *W(x + 100) = 0x24;
    }
    int32_t left = S16(x + 82) - 1;
    c->r[5] = (uint32_t)left << 16;
    *H(x + 82) = (uint16_t)left;
    if ((int16_t)left < 0) {
        c->r[5] = (uint32_t)S8(x + 337);
        c->r[6] = 0x223;
        call_x(c, x, f_0887C408, 0x0898F4A8u);
        call_x(c, x, f_0886469C, 0x0898F4B0u);
        goto out;
    }
    if (S16(x + 82) < 95) {
        int side = S8(x + 373);
        *B(x + 262) = 0;
        if (side == 0) {
            call_x(c, x, f_08869D18, 0x0898F4D8u);
            if (c->r[2] == 0) { call_x(c, x, f_0886469C, 0x0898F4E8u); goto out; }
        }
        call_x(c, x, f_08861848, 0x0898F4F8u);
    } else call_x(c, x, f_08861848, 0x0898F508u);
out:
    frame_x_out(c);
}
