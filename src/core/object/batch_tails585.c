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
void f_08863D24(Cpu *c); void f_0886CE24(Cpu *c); void f_08877258(Cpu *c); void f_088D31AC(Cpu *c);
void f_088D3EC0(Cpu *c); void f_089BD2B4(Cpu *c); void f_089BD30C(Cpu *c); void f_089BD364(Cpu *c);

/* A move check's last part in its parent's 0x20 frame (s0 the fighter, s1 the crouch, a0 the
 * input bits): with bit 4 the +338 motion must match the 0x08A17F74 (crouching) or 0x08A17F6E
 * table by 0x08863D24 (+192 1); without, a crouch takes it at once (+192 0) and a stand needs
 * the 0x08A17F68 table. Taken: +193 the crouch, +192, 1; else 0. */
SFA_FUNC(08863C90, move_check_motion) {
    uint32_t x = c->r[16];
    int ok;
    ARG(0) &= 4;
    if (ARG(0) != 0) {
        c->r[18] = 1;
        ARG(0) = (uint32_t)S8(x + 338) & 0xFF;
        c->r[5] = c->r[17] != 0 ? 0x08A17F74u : 0x08A17F6Eu;
        c->r[31] = c->r[17] != 0 ? 0x08863CD4u : 0x08863CB8u; f_08863D24(c);
        ok = c->r[2] != 0;
    } else {
        c->r[18] = 0;
        if (c->r[17] == 0) ok = 1;
        else {
            ARG(0) = (uint32_t)S8(x + 338) & 0xFF;
            c->r[5] = 0x08A17F68u;
            c->r[31] = 0x08863D00u; f_08863D24(c);
            ok = c->r[2] != 0;
        }
    }
    if (ok) {
        *B(x + 193) = (uint8_t)c->r[17];
        *B(x + 192) = (uint8_t)c->r[18];
        c->r[2] = 1;
    } else c->r[2] = 0;
    uint32_t sp = c->r[29];
    c->r[16] = *W(sp + 16);
    c->r[17] = *W(sp + 20);
    c->r[18] = *W(sp + 24);
    c->r[31] = *W(sp + 28);
    c->r[29] += 0x20;
}

/* A throw check's last part in its parent's 0x20 frame (s0 the fighter, a0 the partner): no
 * throw while any hold is up (+586, +773, the partner's +38, the round's 0x092E1228 +13 / +14,
 * +702, +587, +592), unless 0x08877258 finds the 0x08A22AA0 range, or within 48 of the floor;
 * else 1. */
SFA_FUNC(08866CBC, throw_check_last) {
    uint32_t x = c->r[16];
    const uint32_t R = 0x092E1228u;
    c->r[5] = (uint32_t)S8(x + 586);
    c->r[6] = (uint32_t)S8(x + 773);
    ARG(0) = (uint32_t)S8(ARG(0) + 38);
    c->r[5] |= c->r[6];
    c->r[7] = (uint32_t)S8(R + 14);
    c->r[6] = (uint32_t)S8(R + 13);
    c->r[8] = (uint32_t)S8(x + 702);
    c->r[6] |= c->r[7];
    c->r[5] |= c->r[6];
    c->r[6] = (uint32_t)S8(x + 587);
    ARG(0) |= c->r[8];
    ARG(0) |= c->r[6];
    ARG(0) |= c->r[5];
    int ok = ARG(0) == 0;
    if (ok) {
        ARG(0) = (uint32_t)S8(x + 592);
        c->r[5] = 0x08A20000u;
        ok = ARG(0) == 0;
    }
    if (ok) {
        ARG(0) = x; c->r[5] = 0x08A22AA0u;
        c->r[31] = 0x08866D18u; f_08877258(c);
        ok = c->r[2] != 0;
    }
    if (ok) {
        c->r[5] = (uint32_t)S16(x + 132);
        ARG(0) = (S16(x + 22) - (int32_t)c->r[5]) < 48;
        ok = ARG(0) == 0;
    }
    c->r[2] = ok ? 1 : 0;
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* The hit-box walk of a fighter's frame list (s0 the fighter, s1 the list going down, s2 the
 * count; in its parent's 0x20 frame). Each entry's parts (10 bytes: +0 the box count, +1 the
 * flags, bit 7 the last, +8 the shape index into the 12-byte shapes of +416 / +16) run on
 * until one has a box (+1), which 0x0886CE24 (s0, the shape, s2, the boxes so far) checks. */
SFA_FUNC(0886CDD0, hitbox_walk) {
    goto e_0886CDD0;
next_entry:
    c->r[7] = *W(c->r[17]);
    c->r[5] = *W(*W(c->r[16] + 416) + 16);
    ARG(0) = *H(c->r[7] + 8);
    c->r[8] = ARG(0) << 1;
    ARG(0) = c->r[5] + ((ARG(0) + c->r[8]) << 2);
    c->r[6] = 0;
shape:
    c->r[8] = *B(ARG(0) + 1);
    if (c->r[8] != 0) {
        c->r[7] = c->r[6];
        c->r[5] = ARG(0);
        ARG(0) = c->r[16];
        c->r[6] = c->r[18];
        c->r[31] = 0x0886CDC8u; f_0886CE24(c);
        c->r[18]--;
        goto step;
    }
    ARG(0) = *B(c->r[7]);
    goto part;
e_0886CDD0:
    ARG(0) = *B(c->r[7]);
part:
    c->r[8] = (uint32_t)S8(c->r[7] + 1);
    c->r[6] += ARG(0);
    ARG(0) = c->r[8] & 0x80;
    c->r[7] += 0xA;
    if (ARG(0) == 0) {
        ARG(0) = *H(c->r[7] + 8);
        c->r[8] = ARG(0) << 1;
        ARG(0) = c->r[5] + ((ARG(0) + c->r[8]) << 2);
        goto shape;
    }
    c->r[18]--;
step:
    c->r[17] -= 4;
    if ((int32_t)c->r[18] >= 0) goto next_entry;
    uint32_t sp = c->r[29];
    c->r[16] = *W(sp + 16);
    c->r[17] = *W(sp + 20);
    c->r[18] = *W(sp + 24);
    c->r[31] = *W(sp + 28);
    c->r[29] += 0x20;
}

/* A recovery's timer by step a0 in its parent's 0x20 frame (s0 the fighter): steps 0 / 1 and 2
 * end early under 20 left (0x089BD30C / 0x089BD364); else the +82 timer counts down: at 0
 * 0x089BD2B4, while it runs 0x088D3EC0 and, with +77 clear, 0x088D31AC. */
SFA_FUNC(089BCF14, recovery_timer) {
    uint32_t x = c->r[16];
    int32_t step = (int32_t)ARG(0);
    c->r[5] = step < 2;
    ARG(0) = step < 3;
    if (step < 3) {
        ARG(0) = S16(x + 82) < 20;
        if (ARG(0) != 0) {
            ARG(0) = x;
            c->r[31] = step < 2 ? 0x089BCF70u : 0x089BCF94u;
            if (step < 2) f_089BD30C(c); else f_089BD364(c);
            goto out;
        }
    }
    {
        int32_t t = S16(x + 82) - 1;
        c->r[5] = (uint32_t)t << 16;
        *H(x + 82) = (uint16_t)t;
        ARG(0) = (uint32_t)(int32_t)(int16_t)t;
        if ((int16_t)t == 0) { ARG(0) = x; c->r[31] = 0x089BCEA4u; f_089BD2B4(c); goto out; }
        ARG(0) = x; c->r[31] = 0x089BCFACu; f_088D3EC0(c);
        ARG(0) = (uint32_t)S8(x + 77);
        if (ARG(0) == 0) { ARG(0) = x; c->r[31] = 0x089BCFC0u; f_088D31AC(c); }
    }
out:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}
