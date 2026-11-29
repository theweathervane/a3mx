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
void f_08861674(Cpu *c); void f_08863A50(Cpu *c); void f_0886CA2C(Cpu *c); void f_08948E94(Cpu *c);
void f_08949EB4(Cpu *c); void f_0894CC44(Cpu *c);

void rt_call_indirect(Cpu *c, uint32_t addr);

/* An ADPCM block encoder (src, dst, count, state; the step table 0x08A02FD8 and the index
 * table 0x08A02F98) in a 0x10 frame keeping s0 / s1. Each sample: the difference of the next
 * 16-bit sample from the prediction (t1, the state's +0) quantised against the step v0 into
 * the code bits (8 sign, 4, 2, 1, the accumulated step t8); the prediction moves and is
 * clamped (t5 = 0x7FFF); the index t0 (+4) moves by the table (0..88) and the next step comes
 * from the step table; codes go in pairs into dst (a0 the half). At the end the last half
 * byte and the state are stored. 0x088070A8 enters where a sample's code takes its 1 bit. */
static void adpcm_block_run(Cpu *c, int entry) {
    if (entry) goto bit1;
    c->r[29] -= 0x10;
    {
        uint32_t st = c->r[7];
        c->r[8] = *B(st + 4);
        c->r[11] = c->r[5];
        c->r[5] = 0x08A02FD8u;
        c->r[2] = c->r[8] << 2;
        c->r[10] = ARG(0);
        c->r[9] = *W(st);
        ARG(0) = c->r[2] + c->r[5];
        c->r[2] = *W(ARG(0));
        *W(c->r[29]) = c->r[16];
        *W(c->r[29] + 4) = c->r[17];
        ARG(0) = 1;
        if ((int32_t)c->r[6] <= 0) goto done;
        c->r[12] = 0x08A02F98u;
        c->r[13] = 0x7FFF;
    }
    for (;;) {
        c->r[16] = (uint32_t)S16(c->r[10]);
        c->r[10] += 2;
        c->r[16] -= c->r[9];
        c->r[15] = 0;
        if ((int32_t)c->r[16] < 0) { c->r[15] = 8; c->r[16] = 0 - c->r[16]; }
        c->r[14] = 0;
        c->r[25] = (int32_t)c->r[16] < (int32_t)c->r[2];
        c->r[24] = (uint32_t)((int32_t)c->r[2] >> 3);
        if (c->r[25] == 0) { c->r[14] = 4; c->r[16] -= c->r[2]; c->r[24] += c->r[2]; }
        c->r[2] = (uint32_t)((int32_t)c->r[2] >> 1);
        c->r[17] = (int32_t)c->r[16] < (int32_t)c->r[2];
        c->r[25] = (uint32_t)((int32_t)c->r[2] >> 1);
        if (c->r[17] == 0) { c->r[14] |= 2; c->r[16] -= c->r[2]; c->r[24] += c->r[2]; }
        c->r[2] = (int32_t)c->r[16] < (int32_t)c->r[25];
        if (c->r[2] == 0) {
bit1:
            c->r[14] |= 1;
            c->r[24] += c->r[25];
        }
        c->r[2] = c->r[15] == 0 ? c->r[9] + c->r[24] : c->r[9] - c->r[24];
        c->r[9] = c->r[2];
        c->r[24] = (int32_t)c->r[13] < (int32_t)c->r[9];
        c->r[2] = (int32_t)c->r[2] < -32768;
        if (c->r[24] != 0) c->r[9] = c->r[13];
        else if (c->r[2] != 0) c->r[9] = 0xFFFF8000u;
        c->r[15] = c->r[14] | c->r[15];
        c->r[2] = *W(c->r[12] + (c->r[15] << 2));
        c->r[8] += c->r[2];
        if ((int32_t)c->r[8] < 0) c->r[8] = 0;
        c->r[2] = (int32_t)c->r[8] < 89;
        if (c->r[2] == 0) c->r[8] = 0x58;
        c->r[2] = *W((c->r[8] << 2) + c->r[5]);
        if (ARG(0) != 0) c->r[3] = (c->r[15] << 4) & 0xF0;
        else {
            c->r[14] = (c->r[15] & 0xF) | c->r[3];
            *B(c->r[11]) = (uint8_t)c->r[14];
            c->r[11]++;
        }
        c->r[6]--;
        ARG(0) = ARG(0) < 1;
        if ((int32_t)c->r[6] <= 0) break;
    }
done:
    if (ARG(0) == 0) *B(c->r[11]) = (uint8_t)c->r[3];
    *W(c->r[7]) = c->r[9];
    *B(c->r[7] + 4) = (uint8_t)c->r[8];
    c->r[16] = *W(c->r[29]);
    c->r[17] = *W(c->r[29] + 4);
    c->r[29] += 0x10;
}
SFA_FUNC(08807000, adpcm_encode_samples) { adpcm_block_run(c, 0); }
SFA_FUNC(088070A8, adpcm_encode_block) { adpcm_block_run(c, 1); }

/* (x): the 2P side's crouching hit (step 3). Without the +491 bit 0x10 the special 0x0894CC44
 * (0x11) then 0x08948E94 take it. With bit 8 a crouch (+193 1): a motion 0x13 crouch that is
 * airborne (+73), not on its +386 move, with 48 or more on +366 and within 24 of the floor
 * becomes a launch (steps 1, 0, 8; +236 7, facing +697, +235 1, 0x08949EB4). Otherwise the
 * reaction: +192 2, +235 1, 0x08863A50, 0x0886CA2C, the action 0x12 (0x18 in the air) + 3
 * crouching + the strength; a crouch hit at strength 2 knocks down (steps 1, 0, 5, +123 0). */
SFA_FUNC(08948F7C, hit_reaction_2p_crouch) {
    c->r[29] -= 0x20;
    uint32_t sp = c->r[29];
    uint32_t x = ARG(0);
    c->r[5] = (uint32_t)S8(x + 373);
    *W(sp + 16) = c->r[16];
    *W(sp + 20) = c->r[17];
    *W(sp + 24) = c->r[31];
    c->r[16] = x;
    if (c->r[5] != 0) {
        uint32_t in = (uint32_t)S8(x + 491);
        c->r[5] = in & 0x10;
        ARG(0) = in & 8;
        if (c->r[5] == 0) {
            ARG(0) = x; c->r[5] = 0x11;
            c->r[31] = 0x08948FC4u; f_0894CC44(c);
            ARG(0) = x; c->r[31] = 0x08948FCCu; f_08948E94(c);
            goto out;
        }
        int crouch = ARG(0) != 0;
        ARG(0) = 1;
        if (crouch) {
            c->r[5] = (uint32_t)S8(x + 338);
            c->r[6] = 0x13;
            *B(x + 193) = 1;
            if (c->r[5] == c->r[6]) {
                ARG(0) = 3;
                c->r[5] = (uint32_t)S8(x + 386);
                if (c->r[5] != 0) goto react;
                c->r[5] = S16(x + 366) < 48;
                if (c->r[5] != 0) goto react;
                c->r[5] = (uint32_t)S8(x + 73);
                if (c->r[5] == 0) goto react;
                c->r[5] = (uint32_t)(S16(x + 132) + 0x18);
                c->r[6] = (uint32_t)S16(x + 22);
                c->r[5] = (int32_t)c->r[6] < (int32_t)c->r[5];
                int far = c->r[5] != 0;
                c->r[5] = 1;
                if (!far) {
                    *B(x + 4) = 1;
                    c->r[5] = 8;
                    *B(x + 5) = 0;
                    *B(x + 6) = 8;
                    *B(x + 7) = 0;
                    c->r[5] = 7;
                    c->r[6] = (uint32_t)S8(x + 697);
                    *B(x + 236) = 7;
                    *B(x + 11) = (uint8_t)c->r[6];
                    *B(x + 235) = 1;
                    ARG(0) = x; c->r[31] = 0x089490A4u; f_08949EB4(c);
                    goto out;
                }
            }
        }
    }
    ARG(0) = 3;
react:
    c->r[17] = 2;
    *B(x + 7) = (uint8_t)ARG(0);
    ARG(0) = 1;
    *B(x + 192) = 2;
    *B(x + 235) = 1;
    ARG(0) = x; c->r[31] = 0x08949050u; f_08863A50(c);
    c->r[5] = (uint32_t)S8(x + 194);
    ARG(0) = x; c->r[31] = 0x0894905Cu; f_0886CA2C(c);
    ARG(0) = (uint32_t)S8(x + 78);
    c->r[5] = ARG(0) == 0 ? 0x12 : 0x18;
    c->r[6] = (uint32_t)S8(x + 193);
    ARG(0) = c->r[5];
    if (c->r[6] != 0) ARG(0) = (c->r[5] + 3) & 0xFFFF;
    c->r[6] = (uint32_t)S8(x + 194);
    c->r[5] = (ARG(0) + c->r[6]) & 0xFFFF;
    ARG(0) = x; c->r[31] = 0x089490E8u; f_08861674(c);
    ARG(0) = (uint32_t)S8(x + 193);
    if (ARG(0) != 0) {
        ARG(0) = (uint32_t)S8(x + 194);
        int str2 = ARG(0) == c->r[17];
        ARG(0) = 1;
        if (str2) {
            *B(x + 4) = 1;
            ARG(0) = 5;
            *B(x + 5) = 0;
            *B(x + 6) = 5;
            *B(x + 7) = 0;
            *B(x + 123) = 0;
        }
    }
out:
    c->r[16] = *W(sp + 16);
    c->r[17] = *W(sp + 20);
    c->r[31] = *W(sp + 24);
    c->r[29] += 0x20;
}

