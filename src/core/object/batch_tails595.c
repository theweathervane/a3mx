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
void f_0880A6CC(Cpu *c); void f_0880A7B0(Cpu *c); void f_0880B6CC(Cpu *c); void f_08814384(Cpu *c);
void f_08819A20(Cpu *c); void f_0881DF10(Cpu *c); void f_0881F684(Cpu *c); void f_08821F9C(Cpu *c);
void f_08822F8C(Cpu *c); void f_0882744C(Cpu *c); void f_08827910(Cpu *c); void f_08827A94(Cpu *c);
void f_0882A874(Cpu *c); void f_0882AE20(Cpu *c); void f_088331E4(Cpu *c); void f_08837690(Cpu *c);
void f_088384B4(Cpu *c); void f_0884AE40(Cpu *c); void f_0887C4CC(Cpu *c); void f_08887AFC(Cpu *c);
void f_0888D5B0(Cpu *c); void f_088D5E44(Cpu *c); void f_089EAD70(Cpu *c); void f_089EADBC(Cpu *c);
void f_089EB0C4(Cpu *c);

/* (ch, data, length, mode): a channel set-up: ch 0..7 (0x80440005), length up to 0x1800000
 * (0x80440007), the channel free (0x089EB0C4, 0x80440009). A mode with bit 0x400 goes on at
 * 0x089EADBC; else the data and length must be set (0x80440006 / 0x80440007) and the
 * 0x08E72AE4 entry starts (+0 data, +4 length, +24 mode, +12 0x1000, +60 0x70, +64 0), on
 * at 0x089EAD70. A 0x20 frame keeping s0..s3. */
SFA_FUNC(089EACB4, channel_setup) {
    c->r[29] -= 0x20;
    uint32_t sp = c->r[29];
    c->r[2] = 0x80440000u;
    uint32_t ch = ARG(0);
    c->r[8] = ch < 8;
    *W(sp + 12) = c->r[19];
    c->r[3] = 0x80440005u;
    c->r[19] = c->r[7];
    *W(sp + 8) = c->r[18];
    c->r[18] = c->r[5];
    *W(sp + 4) = c->r[17];
    c->r[17] = ch;
    *W(sp) = c->r[16];
    c->r[16] = c->r[6];
    *W(sp + 16) = c->r[31];
    if (c->r[8] == 0) goto fail;
    c->r[3] = 0x01800000u;
    c->r[5] = c->r[3] < c->r[6];
    c->r[6] = 0x80440000u;
    c->r[3] = 0x80440007u;
    if (c->r[5] != 0) goto fail;
    c->r[31] = 0x089EAD08u; f_089EB0C4(c);
    ARG(0) = 0x80440000u;
    c->r[3] = 0x80440009u;
    if (c->r[2] != 0) goto fail;
    c->r[7] = c->r[19] & 0x400;
    c->r[15] = 0x80440000u;
    if (c->r[7] != 0) { f_089EADBC(c); return; }
    c->r[8] = 0x80440000u;
    c->r[3] = 0x80440006u;
    if (c->r[18] == 0) goto fail;
    c->r[9] = 0x80440000u;
    c->r[3] = 0x80440007u;
    if (c->r[16] == 0) goto fail;
    {
        c->r[14] = 0x4C;
        int64_t m = (int64_t)(int32_t)c->r[17] * 0x4C;
        c->lo = (uint32_t)m; c->hi = (uint32_t)((uint64_t)m >> 32);
        c->r[13] = 0x08E70000u;
        c->r[12] = 0x08E72AE4u;
        ARG(0) = 0x1000;
        c->r[10] = 0x70;
        c->r[11] = c->lo;
        uint32_t e = c->r[11] + c->r[12];
        c->r[3] = e;
        *W(e) = c->r[18];
        *W(e + 4) = c->r[16];
        *W(e + 24) = c->r[19];
        *W(e + 12) = 0x1000;
        *W(e + 60) = 0x70;
        *W(e + 64) = 0;
        f_089EAD70(c);
        return;
    }
fail:
    c->r[31] = *W(sp + 16);
    c->r[19] = *W(sp + 12);
    c->r[18] = *W(sp + 8);
    c->r[17] = *W(sp + 4);
    c->r[16] = *W(sp);
    c->r[2] = c->r[3];
    c->r[29] += 0x20;
}

/* (round, fighter): a round's start. The round's halfwords and the fighter's flags are set
 * (+15 / +43 / +125 1; +14 / +11 / +78 0, the four side blocks' +1 0, +9 the time
 * 0x09517A78 +906, +10 59 frames), the sides placed (0x0882744C in mode 2, else 0x08827A94 for
 * both front blocks), 0x088384B4. Then: +70 runs the order screen 0x0882AE20; with +5 set the
 * training mode (+114 3) runs 0x0882A874, others wait for 0x088D5E44 and step on; else +63
 * runs 0x08827910, or the round begins (0x08821F9C, +2 on, 0x0881F684, 0x0881DF10 with +15
 * 0, 0x08822F8C (2, 0), 0x0888D5B0, 0x08819A20, 0x0884AE40, 0x0880B6CC). 0x08838364 enters
 * at the side placing. A 0x30 frame keeping s0..s2. */
static void round_start_run(Cpu *c, int entry) {
    uint32_t sp, round, f;
    if (entry) goto e_08838364;
    c->r[29] -= 0x30;
    sp = c->r[29];
    *W(sp + 24) = c->r[17];
    round = ARG(0);
    c->r[17] = round;
    *H(round + 22) = 0; *H(round + 20) = 0; *H(round + 18) = 0; *H(round + 10) = 0; *H(round + 8) = 0;
    *W(sp + 20) = c->r[16];
    *W(sp + 28) = c->r[18];
    f = c->r[5];
    c->r[16] = f;
    *H(round + 6) = 0;
    c->r[18] = 1;
    *B(f + 15) = 1;
    *B(round + 125) = 1;
    *B(round + 43) = 1;
    *B(f + 14) = 0;
    *B(f + 11) = 0;
    *B(f + 78) = 0;
    c->r[5] = 0x092E3EA0u;
    *B(0x092E3EA0u + 1) = 0;
    ARG(0) = 0x092E4338u;
    *B(0x092E4338u + 1) = 0;
    *B(0x092E47D0u + 1) = 0;
    *B(0x092E4C68u + 1) = 0;
    {
        const uint32_t T = 0x09517A78u;
        c->r[7] = (uint32_t)S8(T + 906);
        c->r[8] = 0x3B;
        *B(f + 9) = (uint8_t)c->r[7];
        *B(f + 10) = 0x3B;
        c->r[6] = (uint32_t)S8(T + 904);
        c->r[7] = 2;
        *W(sp + 32) = c->r[31];
        int two = c->r[6] == c->r[7];
        c->r[6] = c->r[5];
        if (two) {
            ARG(0) = round; c->r[5] = f;
            c->r[31] = 0x0883835Cu; f_0882744C(c);
            goto placed;
        }
        goto e_08838368;
    }
e_08838364:
    c->r[6] = c->r[5];
e_08838368:
    sp = c->r[29];
    round = c->r[17];
    f = c->r[16];
    *W(sp + 16) = ARG(0);
    ARG(0) = round; c->r[5] = f;
    c->r[31] = 0x08838378u; f_08827A94(c);
    c->r[6] = *W(sp + 16);
    ARG(0) = round; c->r[5] = f;
    c->r[31] = 0x08838388u; f_08827A94(c);
placed:
    sp = c->r[29];
    round = c->r[17];
    f = c->r[16];
    ARG(0) = round; c->r[5] = f;
    c->r[31] = 0x08838394u; f_088384B4(c);
    ARG(0) = (uint32_t)S8(f + 70);
    int order = ARG(0) != 0;
    ARG(0) = round;
    if (order) { c->r[5] = f; c->r[31] = 0x088383A8u; f_0882AE20(c); goto out; }
    ARG(0) = (uint32_t)S8(f + 5);
    if (ARG(0) != 0) {
        ARG(0) = (uint32_t)S8(round + 114);
        c->r[5] = 3;
        if (ARG(0) == 3) {
            c->r[31] = 0x088383D4u; f_08814384(c);
            ARG(0) = round; c->r[5] = f;
            c->r[31] = 0x088383E0u; f_0882A874(c);
            goto out;
        }
        c->r[31] = 0x088383F0u; f_088D5E44(c);
        if (c->r[2] == 0) goto out;
        c->r[31] = 0x08838400u; f_08814384(c);
        ARG(0) = (uint32_t)*H(round + 4) + 1;
        *H(round + 22) = 0;
        *H(round + 4) = (uint16_t)ARG(0);
        for (uint32_t o = 20; o >= 6; o -= 2) *H(round + o) = 0;
        goto out;
    }
    ARG(0) = (uint32_t)S8(f + 63);
    {
        int skip = ARG(0) != 0;
        ARG(0) = round;
        if (skip) { c->r[5] = f; c->r[31] = 0x08838444u; f_08827910(c); goto out; }
    }
    c->r[31] = 0x08838454u; f_08821F9C(c);
    ARG(0) = (uint32_t)S16(f + 2) + 1;
    *H(f + 2) = (uint16_t)ARG(0);
    c->r[31] = 0x08838464u; f_0881F684(c);
    *B(f + 15) = 0;
    c->r[31] = 0x0883846Cu; f_0881DF10(c);
    *B(f + 15) = (uint8_t)c->r[18];
    ARG(0) = 2; c->r[5] = 0; c->r[31] = 0x0883847Cu; f_08822F8C(c);
    c->r[31] = 0x08838484u; f_0888D5B0(c);
    c->r[31] = 0x0883848Cu; f_08819A20(c);
    c->r[31] = 0x08838494u; f_0884AE40(c);
    c->r[31] = 0x0883849Cu; f_0880B6CC(c);
out:
    sp = c->r[29];
    c->r[16] = *W(sp + 20);
    c->r[17] = *W(sp + 24);
    c->r[18] = *W(sp + 28);
    c->r[31] = *W(sp + 32);
    c->r[29] += 0x30;
}
SFA_FUNC(088382A8, round_start) { round_start_run(c, 0); }
SFA_FUNC(08838364, round_start_sides) { round_start_run(c, 1); }

/* A load prompt's answer in its parent's 0x30 frame (s0 the scene, s1 the input object):
 * 0x088331E4 takes it (sound 0x39, +6 the 0x09524A29 choice + 2), a 0x100 press backs out
 * (sound 0x2F, +6 4); then the prompt's texts (0x0880A6CC, 0x0880A7B0) and 0x08837690,
 * 0x08887AFC, 0x0880B6CC. */
SFA_FUNC(088337D8, load_prompt_answer) {
    uint32_t s = c->r[16], in = c->r[17];
    ARG(0) = in; c->r[5] = 0;
    c->r[31] = 0x088337E4u; f_088331E4(c);
    ARG(0) = 0;
    if (c->r[2] != 0) {
        c->r[5] = 0x39; c->r[6] = 0xC0;
        c->r[31] = 0x088337F8u; f_0887C4CC(c);
        ARG(0) = (uint32_t)*B(0x09524A28u + 1) + 2;
        *H(s + 6) = (uint16_t)ARG(0);
    } else {
        ARG(0) = *W(in + 12) & 0x100;
        int back = ARG(0) != 0;
        ARG(0) = 0x08A00000u;
        if (back) {
            ARG(0) = 0; c->r[5] = 0x2F; c->r[6] = 0xC0;
            c->r[31] = 0x08833830u; f_0887C4CC(c);
            *H(s + 6) = 4;
        }
    }
    ARG(0) = 0x089FE2BCu; c->r[5] = 2; c->r[6] = 0x88; c->r[7] = 5; c->r[8] = 0xB;
    c->r[31] = 0x08833758u; f_0880A6CC(c);
    ARG(0) = 0x089FE2D4u; c->r[5] = 1; c->r[6] = 0x68; c->r[7] = 0xCA; c->r[8] = 0xB;
    c->r[31] = 0x08833774u; f_0880A6CC(c);
    ARG(0) = 0; c->r[5] = 0x98; c->r[6] = 0xCA;
    c->r[31] = 0x08833784u; f_0880A7B0(c);
    c->r[31] = 0x0883378Cu; f_08837690(c);
    c->r[31] = 0x08833794u; f_08887AFC(c);
    c->r[31] = 0x0883379Cu; f_0880B6CC(c);
    uint32_t sp = c->r[29];
    c->r[16] = *W(sp + 32);
    c->r[17] = *W(sp + 36);
    c->r[31] = *W(sp + 40);
    c->r[29] += 0x30;
}

