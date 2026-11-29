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
void f_08809BE4(Cpu *c); void f_0880AA74(Cpu *c); void f_08821368(Cpu *c); void f_0882196C(Cpu *c);
void f_088219B0(Cpu *c); void f_08822EAC(Cpu *c); void f_0886163C(Cpu *c); void f_08861674(Cpu *c);
void f_088616EC(Cpu *c); void f_08861724(Cpu *c); void f_08861848(Cpu *c); void f_08863114(Cpu *c);
void f_08864740(Cpu *c); void f_08867C30(Cpu *c); void f_0886B100(Cpu *c); void f_0886CA2C(Cpu *c);
void f_0886CC70(Cpu *c); void f_0886D678(Cpu *c); void f_0886E3CC(Cpu *c); void f_0887C408(Cpu *c);
void f_0887C4CC(Cpu *c); void f_0888288C(Cpu *c); void f_088A21C4(Cpu *c); void f_088A4164(Cpu *c);
void f_088A507C(Cpu *c); void f_088D31AC(Cpu *c); void f_088D38C4(Cpu *c); void f_088D399C(Cpu *c);
void f_088D3EC0(Cpu *c); void f_0891DDF0(Cpu *c); void f_0891E940(Cpu *c); void f_0891E9E0(Cpu *c);
void f_0893B1A4(Cpu *c); void f_0893B23C(Cpu *c); void f_0893B460(Cpu *c); void f_08941FCC(Cpu *c);
void f_08956840(Cpu *c); void f_08985D1C(Cpu *c); void f_08987118(Cpu *c); void f_08987404(Cpu *c);
void f_089AA3A0(Cpu *c); void f_089AB4BC(Cpu *c);

/* (obj): on its side's (+53 bit 0) pad: left/right 0x0887C4CC (0, 0x38, 0xC0) flips +10; button
 * 0x80 0x0887C4CC (0x39): with +10 clear the step (+8) on, else +6 on, +18 30, 0x08809BE4 (30)
 * and the 0x08B01F61 bit cleared in that side's score entry (+24 and +28). */
SFA_FUNC(0883ADA8, toggle_confirm_bits) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 53);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 0x08E75BA0u;
    c->r[5] &= 1;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    c->r[17] = (c->r[5] != 0 ? *W(c->r[17] + 12) : *W(c->r[17] + 56)) & 0xFFFF;
    ARG(0) = c->r[17] & 3;
    {
        int lr = ARG(0) != 0;
        ARG(0) = c->r[17] & 0x80;
        if (lr) {
            ARG(0) = 0;
            c->r[5] = 0x38; c->r[6] = 0xC0; c->r[31] = 0x0883AE00u; f_0887C4CC(c);
            ARG(0) = *H(c->r[16] + 10) ^ 1;
            *H(c->r[16] + 10) = (uint16_t)ARG(0);
            ARG(0) = c->r[17] & 0x80;
        }
    }
    {
        int press = ARG(0) != 0;
        ARG(0) = 0;
        if (!press) goto done;
    }
    c->r[5] = 0x39; c->r[6] = 0xC0; c->r[31] = 0x0883AE24u; f_0887C4CC(c);
    ARG(0) = *H(c->r[16] + 10);
    if (ARG(0) == 0) {
        ARG(0) = *H(c->r[16] + 8);
        *H(c->r[16] + 10) = 0;
        ARG(0) += 1;
        *H(c->r[16] + 8) = (uint16_t)ARG(0);
        goto done;
    }
    ARG(0) = *H(c->r[16] + 6);
    c->r[5] = 0x1E;
    ARG(0) += 1;
    *H(c->r[16] + 6) = (uint16_t)ARG(0);
    *H(c->r[16] + 18) = (uint16_t)c->r[5];
    ARG(0) = 0x1E; c->r[31] = 0x0883AE5Cu; f_08809BE4(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 53) & 1;
    ARG(0) = ARG(0) != 0 ? 0x092E3EA0u : 0x092E4338u;
    ARG(0) = *W(ARG(0) + 784);
    c->r[6] = (uint32_t)S8(0x08B01F60u + 1);
    c->r[5] = 1u << (c->r[6] & 31);
    c->r[7] = 0xFFFFFFFFu;
    c->r[6] = *W(ARG(0) + 24);
    c->r[5] ^= c->r[7];
    c->r[5] = c->r[6] & c->r[5];
    *W(ARG(0) + 24) = c->r[5];
    *W(ARG(0) + 28) = c->r[5];
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (a, b): on a's side pad: left/right 0x0887C4CC (0x38) flips +10; button 0x80 0x0887C4CC (0x39):
 * with +10 set the step (+8) on; else in mode 3 with b's +150 clear +6 on, +18 30 and 0x08809BE4
 * (30); in mode 3 otherwise +6 on, +18 30 and 0x0880AA74; other modes step 16. */
SFA_FUNC(0883AEC0, toggle_confirm_mode) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S8(ARG(0) + 53);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[18];
    c->r[17] = ARG(0);
    c->r[18] = 0x08E75BA0u;
    ARG(0) = c->r[6] & 1;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 28) = c->r[31];
    c->r[16] = c->r[5];
    c->r[18] = (ARG(0) != 0 ? *W(c->r[18] + 12) : *W(c->r[18] + 56)) & 0xFFFF;
    ARG(0) = c->r[18] & 3;
    {
        int lr = ARG(0) != 0;
        ARG(0) = c->r[18] & 0x80;
        if (lr) {
            ARG(0) = 0;
            c->r[5] = 0x38; c->r[6] = 0xC0; c->r[31] = 0x0883AF20u; f_0887C4CC(c);
            ARG(0) = *H(c->r[17] + 10) ^ 1;
            *H(c->r[17] + 10) = (uint16_t)ARG(0);
            ARG(0) = c->r[18] & 0x80;
        }
    }
    {
        int press = ARG(0) != 0;
        ARG(0) = 0;
        if (!press) goto done;
    }
    c->r[5] = 0x39; c->r[6] = 0xC0; c->r[31] = 0x0883AF44u; f_0887C4CC(c);
    ARG(0) = *H(c->r[17] + 10);
    if (ARG(0) != 0) {
        ARG(0) = *H(c->r[17] + 8);
        *H(c->r[17] + 10) = 0;
        ARG(0) += 1;
        *H(c->r[17] + 8) = (uint16_t)ARG(0);
        goto done;
    }
    c->r[5] = (uint32_t)S8(c->r[17] + 114);
    ARG(0) = 3;
    if (c->r[5] == ARG(0)) {
        c->r[6] = (uint32_t)S8(c->r[16] + 150);
        if (c->r[6] == 0) {
            ARG(0) = *H(c->r[17] + 6);
            c->r[5] = 0x1E;
            ARG(0) += 1;
            *H(c->r[17] + 6) = (uint16_t)ARG(0);
            *H(c->r[17] + 18) = (uint16_t)c->r[5];
            ARG(0) = 0x1E; c->r[31] = 0x0883AF88u; f_08809BE4(c);
            goto done;
        }
    }
    {
        int other = c->r[5] != ARG(0);
        ARG(0) = 0x10;
        if (!other) {
            ARG(0) = *H(c->r[17] + 6);
            c->r[5] = 0x1E;
            ARG(0) += 1;
            *H(c->r[17] + 6) = (uint16_t)ARG(0);
            *H(c->r[17] + 18) = (uint16_t)c->r[5]; c->r[31] = 0x0883AFB0u; f_0880AA74(c);
            goto done;
        }
    }
    *H(c->r[17] + 10) = 0;
    *H(c->r[17] + 8) = (uint16_t)ARG(0);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (obj): with 0x088A21C4 set, or a 0x088A507C direction (bits 4..9), 0x088A4164; else left/right
 * steps the selection: in modes 13 and 19 the 0x09358492 slot (by 0x092E1260, 0..4 wrapping),
 * otherwise the side's +126 (0..3) at 0x08E75910 + +337. */
SFA_FUNC(088A4044, select_step) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); c->r[31] = 0x088A4058u; f_088A21C4(c);
    if (c->r[2] != 0) { ARG(0) = c->r[16]; c->r[31] = 0x088A4094u; f_088A4164(c); goto done; }
    ARG(0) = c->r[16]; c->r[31] = 0x088A4068u; f_088A507C(c);
    ARG(0) = (uint32_t)((int32_t)(c->r[2] << 16) >> 16);
    c->r[5] = ARG(0) & 0x3F0;
    {
        int dir = c->r[5] != 0;
        c->r[5] = ARG(0) & 3;
        if (dir) { ARG(0) = c->r[16]; c->r[31] = 0x088A4084u; f_088A4164(c); goto done; }
    }
    {
        int none = c->r[5] == 0;
        c->r[5] = 0x08E70000u;
        if (none) goto done;
    }
    c->r[5] = 0x08E75910u;
    c->r[6] = (uint32_t)S8(c->r[5] + 114);
    c->r[7] = 0xD;
    {
        int list = c->r[6] == c->r[7];
        c->r[7] = 0x13;
        if (!list) list = c->r[6] == c->r[7];
        if (list) {
            c->r[5] = 0x092E0000u + 0x1228;
            c->r[5] = (uint32_t)S16(c->r[5] + 56);
            c->r[6] = 0x09358410u;
            c->r[5] = c->r[5] + c->r[5] + c->r[6];
            c->r[6] = (uint32_t)S16(c->r[5] + 82);
            c->r[7] = ARG(0) & 2;
            ARG(0) = (uint32_t)((int32_t)((c->r[6] + 1) << 16) >> 16);
            if (c->r[7] != 0) ARG(0) = (uint32_t)((int32_t)((ARG(0) - 2) << 16) >> 16);
            c->r[6] = (int32_t)ARG(0) < 5;
            if (c->r[6] == 0) ARG(0) = 0;
            if ((int32_t)ARG(0) < 0) ARG(0) = 4;
            *H(c->r[5] + 82) = (uint16_t)ARG(0);
            goto done;
        }
    }
    c->r[6] = (uint32_t)S8(c->r[16] + 337);
    c->r[7] = ARG(0);
    ARG(0) = c->r[6] + c->r[5];
    c->r[5] = *B(ARG(0) + 126);
    c->r[6] = c->r[7] & 1;
    c->r[16] = (c->r[5] + 1) & 0xFF;
    if (c->r[6] != 0) c->r[16] = (c->r[16] - 2) & 0xFF;
    c->r[5] = c->r[16] & 3;
    *B(ARG(0) + 126) = (uint8_t)c->r[5];
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): every 3 frames (+92) +12/+13 from its parent's (+88) and the +93 blink (+12 -1, +13 on);
 * step 0 on with +82 10, step 1 the +82 wait (then the step on, +94/+95 0x13/0xF, parent's +73
 * 0x1D), step 2 0x0891E940, 0x0891E9E0 and 0x0891DDF0; then 0x088219B0. */
SFA_FUNC(0891E4D8, blink_steps) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[16] + 0x5C;
    c->r[5] = *W(c->r[16] + 88);
    c->r[6] = (uint32_t)S8(ARG(0)) - 1;
    c->r[7] = c->r[6] << 24;
    *B(ARG(0)) = (uint8_t)c->r[6];
    c->r[6] = (uint32_t)((int32_t)c->r[7] >> 24);
    *W(c->r[29] + 20) = c->r[31];
    {
        int wait = (int32_t)c->r[6] >= 0;
        c->r[6] = 2;
        if (!wait) {
            *B(ARG(0)) = (uint8_t)c->r[6];
            c->r[6] = (uint32_t)S8(c->r[5] + 12);
            *B(c->r[16] + 12) = (uint8_t)c->r[6];
            c->r[6] = *B(c->r[5] + 13);
            *B(c->r[16] + 13) = (uint8_t)c->r[6];
            c->r[6] = (uint32_t)S8(ARG(0) + 1) ^ 1;
            *B(ARG(0) + 1) = (uint8_t)c->r[6];
            c->r[6] = (uint32_t)S8(ARG(0) + 1);
            if (c->r[6] != 0) {
                c->r[6] = *B(c->r[16] + 13);
                c->r[7] = 0xFFFFFFFFu;
                *B(c->r[16] + 12) = (uint8_t)c->r[7];
                c->r[6] += 1;
                *B(c->r[16] + 13) = (uint8_t)c->r[6];
            }
        }
    }
    c->r[6] = *B(c->r[16] + 6);
    c->r[7] = 1;
    if (c->r[6] == 0) {
        ARG(0) = c->r[6] + 1;
        c->r[5] = 0xA;
        *B(c->r[16] + 6) = (uint8_t)ARG(0);
        *H(c->r[16] + 82) = (uint16_t)c->r[5];
        ARG(0) = c->r[16]; c->r[31] = 0x0891E570u; f_088219B0(c);
        goto done;
    }
    if (c->r[6] == c->r[7]) {
        c->r[7] = (uint32_t)S16(c->r[16] + 82) - 1;
        c->r[8] = c->r[7] << 16;
        *H(c->r[16] + 82) = (uint16_t)c->r[7];
        c->r[7] = (uint32_t)((int32_t)c->r[8] >> 16);
        int wait = (int32_t)c->r[7] >= 0;
        c->r[6] += 1;
        if (!wait) {
            *B(c->r[16] + 6) = (uint8_t)c->r[6];
            c->r[6] = 0x13;
            c->r[7] = 0xF;
            *B(ARG(0) + 2) = (uint8_t)c->r[6];
            *B(ARG(0) + 3) = (uint8_t)c->r[7];
            ARG(0) = 0x1D;
            *B(c->r[5] + 73) = (uint8_t)ARG(0);
        }
        ARG(0) = c->r[16]; c->r[31] = 0x0891E5C0u; f_088219B0(c);
        goto done;
    }
    ARG(0) = 2;
    if (c->r[6] != ARG(0)) goto done;
    ARG(0) = c->r[16]; c->r[31] = 0x0891E5D8u; f_0891E940(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0891E5E0u; f_0891E9E0(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0891E5E8u; f_0891DDF0(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0891E5F0u; f_088219B0(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): its +83 wait, then 0x0893B1A4 and 0x088219B0; at the end the step (+5) on and with the
 * parent's (+88) owner's +698 clear the step on again, +83 24 and 0x0893B23C; else a hit spark:
 * 0x0886E3CC (8, 12) for the parent and its owner, a random +/-32 jitter (0x08821368), +78 0x51 +
 * 0x08E75952 bit 0, 0x0893B460 and 0x0887C408 (parent's +337, 0x220). */
SFA_FUNC(0893AFD8, spark_or_b23c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[16] + 0x52 + 1;
    c->r[5] = (uint32_t)S8(ARG(0)) - 1;
    c->r[6] = c->r[5] << 24;
    *B(ARG(0)) = (uint8_t)c->r[5];
    c->r[5] = (uint32_t)((int32_t)c->r[6] >> 24);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[31];
    if ((int32_t)c->r[5] >= 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x0893B0E4u; f_0893B1A4(c);
        ARG(0) = c->r[16]; c->r[31] = 0x0893B0ECu; f_088219B0(c);
        goto done;
    }
    c->r[5] = *B(c->r[16] + 5);
    c->r[18] = *W(c->r[16] + 88);
    c->r[5] += 1;
    *B(c->r[16] + 5) = (uint8_t)c->r[5];
    c->r[17] = *W(c->r[18] + 92);
    c->r[5] = (uint32_t)S8(c->r[17] + 698);
    if (c->r[5] == 0) {
        c->r[5] = *B(c->r[16] + 5) + 1;
        c->r[6] = 0x18;
        *B(c->r[16] + 5) = (uint8_t)c->r[5];
        *B(ARG(0)) = (uint8_t)c->r[6];
        ARG(0) = c->r[16]; c->r[31] = 0x0893B050u; f_0893B23C(c);
        goto done;
    }
    ARG(0) = c->r[18];
    c->r[5] = 8; c->r[6] = 0xC; c->r[31] = 0x0893B064u; f_0886E3CC(c);
    ARG(0) = c->r[17];
    c->r[5] = 8; c->r[6] = 0xC; c->r[31] = 0x0893B074u; f_0886E3CC(c);
    c->r[17] = (uint32_t)S16(c->r[16] + 18); c->r[31] = 0x0893B07Cu; f_08821368(c);
    ARG(0) = c->r[17] + (c->r[2] & 0x3F) - 0x20;
    *H(c->r[16] + 18) = (uint16_t)ARG(0);
    c->r[17] = (uint32_t)S16(c->r[16] + 22); c->r[31] = 0x0893B094u; f_08821368(c);
    ARG(0) = c->r[17] + (c->r[2] & 0x3F) - 0x20;
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    ARG(0) = 0x08E75910u;
    c->r[5] = (uint32_t)S8(ARG(0) + 66);
    ARG(0) = c->r[16];
    c->r[5] = (c->r[5] & 1) + 0x51;
    *B(c->r[16] + 78) = (uint8_t)c->r[5]; c->r[31] = 0x0893B0C4u; f_0893B460(c);
    c->r[5] = (uint32_t)S8(c->r[18] + 337);
    ARG(0) = c->r[16];
    c->r[6] = 0x220; c->r[31] = 0x0893B0D4u; f_0887C408(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (obj): with its parent (+88) live the step (+4) on, settings from the parent (+12..+14, +9 3,
 * +22 6 above, +18 48 ahead, +3 from +338), +15 set, +82 1, +38 6 and +24 from the parent (or 5
 * with +38/+22 6 more in rounds 0x1A/0x1C); 0x0888288C, 0x0882196C (0x08A739BC word) and
 * 0x08941FCC. */
SFA_FUNC(08941EB4, child_from_parent_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *W(c->r[16] + 88);
    c->r[5] = *B(ARG(0) + 1);
    *W(c->r[29] + 20) = c->r[31];
    if (c->r[5] == 0) goto done;
    c->r[5] = *B(c->r[16] + 4) + 1;
    *B(c->r[16] + 4) = (uint8_t)c->r[5];
    c->r[5] = (uint32_t)S8(ARG(0) + 12);
    c->r[6] = 3;
    *B(c->r[16] + 12) = (uint8_t)c->r[5];
    c->r[5] = *B(ARG(0) + 13);
    *B(c->r[16] + 13) = (uint8_t)c->r[5];
    c->r[5] = *B(ARG(0) + 14);
    *B(c->r[16] + 9) = (uint8_t)c->r[6];
    *B(c->r[16] + 14) = (uint8_t)c->r[5];
    c->r[5] = (uint32_t)S16(ARG(0) + 22) + 6;
    *H(c->r[16] + 22) = (uint16_t)c->r[5];
    c->r[6] = *B(ARG(0) + 11);
    c->r[5] = (uint32_t)S16(ARG(0) + 18);
    c->r[5] += c->r[6] != 0 ? 0x30 : 0xFFFFFFD0u;
    *H(c->r[16] + 18) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)S8(ARG(0) + 338);
    c->r[6] = 1;
    *B(c->r[16] + 3) = (uint8_t)c->r[5];
    c->r[5] = 1;
    *B(c->r[16] + 15) = (uint8_t)c->r[6];
    *H(c->r[16] + 82) = (uint16_t)c->r[5];
    *B(c->r[16] + 11) = 0;
    c->r[5] = 6;
    *B(c->r[16] + 78) = 0;
    *H(c->r[16] + 38) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)S16(0x092E0000u + 4648);
    c->r[6] = 0x1C;
    int extra = c->r[5] == c->r[6];
    c->r[6] = 0x1A;
    if (!extra) extra = c->r[5] == c->r[6];
    if (extra) {
        ARG(0) = (uint32_t)S16(c->r[16] + 38);
        c->r[5] = 5;
        c->r[6] = (uint32_t)S16(c->r[16] + 22);
        *H(c->r[16] + 24) = (uint16_t)c->r[5];
        ARG(0) += 6;
        *H(c->r[16] + 38) = (uint16_t)ARG(0);
        ARG(0) = c->r[6] + 6;
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
    } else {
        ARG(0) = *H(ARG(0) + 24);
        *H(c->r[16] + 24) = (uint16_t)ARG(0);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08941FA4u; f_0888288C(c);
    ARG(0) = 0x08A70000u;
    c->r[5] = *W(ARG(0) + 14780);
    ARG(0) = c->r[16]; c->r[31] = 0x08941FB4u; f_0882196C(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08941FBCu; f_08941FCC(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* The 08947948/089B4558 rebound: when its timer runs out the bounce count steps: 0 reverses x at
 * 4x for 5 frames, 1 reverses it at a quarter for 20, 2 the state (+7) on, 0x08861724 (2) and x 3
 * away from its facing for 7; each with 0x088D399C (-0x43, 0x58); while it lasts the end steps.
 * Timer and count are +82/+824 (half), or +828/+832 (words) for `w`. */
static void rebound_steps(Cpu *c, uint32_t base, int w) {
    uint32_t cnt = w ? 832 : 824;
    c->r[29] -= 0x20;
    c->r[5] = w ? *W(ARG(0) + 828) : (uint32_t)S16(ARG(0) + 82);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] > 0) {
        if (w) {
            ARG(0) = c->r[16]; c->r[31] = base + 0x100; f_088D3EC0(c);
            ARG(0) = (uint32_t)S8(c->r[16] + 76);
            if (ARG(0) == 0) goto done;
            c->r[5] = *W(c->r[16] + 828);
            ARG(0) = c->r[16];
            c->r[5] -= 1;
            *W(c->r[16] + 828) = c->r[5]; c->r[31] = base + 0x120; f_088D31AC(c);
        } else {
            ARG(0) = c->r[16]; c->r[31] = base + 0x100; f_08861848(c);
            ARG(0) = *W(c->r[16] + 28);
            ARG(0) = (uint32_t)S8(ARG(0) + 2);
            if (ARG(0) == 0) goto done;
            c->r[5] = (uint32_t)S16(c->r[16] + 82);
            ARG(0) = c->r[16];
            c->r[5] -= 1;
            *H(c->r[16] + 82) = (uint16_t)c->r[5]; c->r[31] = base + 0x124; f_088D31AC(c);
        }
        goto done;
    }
#define SET_TIMER(v) do { if (w) *W(c->r[16] + 828) = (v); else *H(c->r[16] + 82) = (uint16_t)(v); } while (0)
    ARG(0) = *W(c->r[16] + cnt);
    c->r[5] = (int32_t)ARG(0) < 2;
    if ((int32_t)ARG(0) <= 0) {
        if ((int32_t)ARG(0) < 0) goto done;
        c->r[5] = *W(c->r[16] + 96);
        c->r[6] = 5;
        c->r[5] = 0 - (c->r[5] << 2);
        *W(c->r[16] + 96) = c->r[5];
        ARG(0) += 1;
        SET_TIMER(c->r[6]);
        *W(c->r[16] + cnt) = ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = 0xFFFFFFBDu; c->r[6] = 0x58; c->r[31] = base + 0x5C; f_088D399C(c);
        goto done;
    }
    if (c->r[5] != 0) {
        c->r[5] = *W(c->r[16] + 96);
        ARG(0) += 1;
        c->r[6] = (uint32_t)((int32_t)c->r[5] >> 2) >> 30;
        c->r[5] += c->r[6];
        c->r[5] = 0 - (uint32_t)((int32_t)c->r[5] >> 2);
        c->r[6] = 0x14;
        *W(c->r[16] + 96) = c->r[5];
        SET_TIMER(c->r[6]);
        *W(c->r[16] + cnt) = ARG(0);
        goto done;
    }
    ARG(0) = (int32_t)ARG(0) < 3;
    if (ARG(0) == 0) goto done;
    c->r[5] = *B(c->r[16] + 7);
    ARG(0) = c->r[16];
    c->r[5] += 1;
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    c->r[5] = 2; c->r[31] = base + 0xC4; f_08861724(c);
    c->r[5] = *B(c->r[16] + 11);
    ARG(0) = c->r[5] == 0 ? 0x30000 : 0xFFFD0000u;
    c->r[5] = 7;
    *W(c->r[16] + 96) = ARG(0);
    SET_TIMER(c->r[5]);
    ARG(0) = c->r[16];
    c->r[5] = 0xFFFFFFBDu; c->r[6] = 0x58; c->r[31] = base + 0xF0; f_088D399C(c);
#undef SET_TIMER
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

SFA_FUNC(08947948, rebound_steps_a) { rebound_steps(c, 0x08947948u, 0); }
SFA_FUNC(089B4558, rebound_steps_b) { rebound_steps(c, 0x089B4558u, 1); }

/* (fighter): by +194: 0/1 state 0 a jump-in (on, facing from +697, +235 set, 0x08863114,
 * 0x0886CA2C (+194), move +194 + 0xF), state 1 0x0886D678; 2 state 0 a dash (x 10, y step -0xC000,
 * 0x08863114, 0x0886CA2C (2), move 0x11), state 1 with +75 negative 0x08864740, else (with +77 set
 * and moving forward 0x08956840) 0x08861848. */
SFA_FUNC(089530BC, entry_by_level) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = 1;
    int low = c->r[5] == 0;
    if (!low) {
        low = c->r[5] == ARG(0);
        c->r[6] = 2;
    }
    if (low) {
        c->r[5] = *B(c->r[16] + 7);
        if (c->r[5] == 0) {
            c->r[5] += 1;
            c->r[6] = (uint32_t)S8(c->r[16] + 697);
            *B(c->r[16] + 7) = (uint8_t)c->r[5];
            *B(c->r[16] + 11) = (uint8_t)c->r[6];
            *B(c->r[16] + 235) = (uint8_t)ARG(0);
            ARG(0) = c->r[16]; c->r[31] = 0x08953108u; f_08863114(c);
            c->r[5] = (uint32_t)S8(c->r[16] + 194);
            ARG(0) = c->r[16]; c->r[31] = 0x08953114u; f_0886CA2C(c);
            c->r[5] = (uint32_t)S8(c->r[16] + 194);
            ARG(0) = c->r[16];
            c->r[5] = (c->r[5] + 0xF) & 0xFFFF; c->r[31] = 0x08953128u; f_08861674(c);
        } else if (c->r[5] == ARG(0)) {
            ARG(0) = c->r[16]; c->r[31] = 0x08953140u; f_0886D678(c);
        }
        goto done;
    }
    if (c->r[5] != c->r[6]) goto done;
    c->r[5] = *B(c->r[16] + 7);
    if (c->r[5] == 0) {
        c->r[5] += 1;
        c->r[6] = (uint32_t)S8(c->r[16] + 697);
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        *B(c->r[16] + 11) = (uint8_t)c->r[6];
        *B(c->r[16] + 235) = (uint8_t)ARG(0);
        ARG(0) = 0xA0000;
        *W(c->r[16] + 96) = ARG(0);
        ARG(0) = 0xFFFF4000u;
        *W(c->r[16] + 104) = ARG(0);
        ARG(0) = c->r[16]; c->r[31] = 0x0895318Cu; f_08863114(c);
        ARG(0) = c->r[16];
        c->r[5] = 2; c->r[31] = 0x08953198u; f_0886CA2C(c);
        ARG(0) = c->r[16];
        c->r[5] = 0x11; c->r[31] = 0x089531A4u; f_08861674(c);
        goto done;
    }
    if (c->r[5] != ARG(0)) goto done;
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) { ARG(0) = c->r[16]; c->r[31] = 0x089531C8u; f_08864740(c); goto done; }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = *W(c->r[16] + 96);
        if ((int32_t)ARG(0) >= 0) { ARG(0) = c->r[16]; c->r[31] = 0x089531ECu; f_08956840(c); }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089531F4u; f_08861848(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): 0x08861848 unless +77 is set; on +77 with its owner's +228 move at step 3+: airborne it is
 * thrown (step 5, x 2 (mirrored for +337 set), y 4 falling 0x4000, +82 32) and the obj goes to
 * state 0x1C with 0x088D38C4 (0, 0x58), 0x0887C408 (+337, 0) and 0x08861724 (2); grounded +77 is
 * cleared; with +77 clear and +75 negative the state on, the move's step on and 0x0886163C (0x24). */
SFA_FUNC(0896BC44, throw_owner_move) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 92);
    c->r[6] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(c->r[5] + 228);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[6] == 0) { ARG(0) = c->r[16]; c->r[31] = 0x0896BC70u; f_08861848(c); }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 75);
        if ((int32_t)ARG(0) >= 0) goto done;
        ARG(0) = *B(c->r[16] + 7) + 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        c->r[5] = *B(c->r[17] + 5);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[17] + 5) = (uint8_t)c->r[5];
        c->r[5] = 0x24; c->r[31] = 0x0896BD54u; f_0886163C(c);
        goto done;
    }
    ARG(0) = *B(c->r[17] + 5);
    ARG(0) = (int32_t)ARG(0) < 3;
    if (ARG(0) != 0) goto done;
    ARG(0) = (uint32_t)S8(c->r[17] + 73);
    c->r[5] = 1;
    {
        int ground = ARG(0) != c->r[5];
        ARG(0) = 5;
        if (ground) { *B(c->r[16] + 77) = 0; goto done; }
    }
    *B(c->r[17] + 5) = (uint8_t)ARG(0);
    ARG(0) = 0x20000;
    *W(c->r[17] + 96) = ARG(0);
    *W(c->r[17] + 104) = 0;
    ARG(0) = 0x40000;
    c->r[5] = 0xFFFFC000u;
    *W(c->r[17] + 100) = ARG(0);
    *W(c->r[17] + 108) = c->r[5];
    ARG(0) = (uint32_t)S8(c->r[16] + 337);
    if (ARG(0) != 0) {
        ARG(0) = 0 - *W(c->r[17] + 96);
        *W(c->r[17] + 96) = ARG(0);
    }
    ARG(0) = 0x20;
    *H(c->r[17] + 82) = (uint16_t)ARG(0);
    ARG(0) = 0x1C;
    c->r[5] = 4;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *H(c->r[16] + 82) = (uint16_t)c->r[5];
    ARG(0) = c->r[16];
    c->r[5] = 0; c->r[6] = 0x58; c->r[31] = 0x0896BCFCu; f_088D38C4(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 337);
    ARG(0) = c->r[16];
    c->r[6] = 0; c->r[31] = 0x0896BD0Cu; f_0887C408(c);
    ARG(0) = c->r[16];
    c->r[5] = 2; c->r[31] = 0x0896BD18u; f_08861724(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): unless +760 bits 4..6 are clear and 0x08867C30 (0x35) is not set: the state (+7) on,
 * and with +290 set and 0x0886B100 (0x3F) a special (state 1/0/8/11, facing from +697, +236 10)
 * with 0x0886E3CC (the 0x08A93D88 entry, 4) for its owner, else move +194 + 0x25; otherwise
 * 0x08987118, 0x08987404 and once within 32 of its floor landed with 0x08985D1C, else 0x08861848. */
SFA_FUNC(08985B8C, special_or_land_5d1c) {
    c->r[29] -= 0x20;
    c->r[5] = *H(ARG(0) + 760);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[5] & 0x70;
    *W(c->r[29] + 20) = c->r[31];
    {
        int dir = ARG(0) != 0;
        ARG(0) = c->r[16];
        if (!dir) {
            c->r[5] = 0x35; c->r[31] = 0x08985BB4u; f_08867C30(c);
            if (c->r[2] == 0) {
                ARG(0) = c->r[16]; c->r[31] = 0x08985C5Cu; f_08987118(c);
                ARG(0) = c->r[16]; c->r[31] = 0x08985C64u; f_08987404(c);
                ARG(0) = (uint32_t)S16(c->r[16] + 132);
                c->r[5] = (uint32_t)S16(c->r[16] + 22);
                c->r[6] = ARG(0) - 0x20;
                c->r[5] = (int32_t)c->r[6] < (int32_t)c->r[5];
                if (c->r[5] != 0) { ARG(0) = c->r[16]; c->r[31] = 0x08985C84u; f_08861848(c); goto done; }
                c->r[5] = *B(c->r[16] + 7);
                c->r[6] = 0;
                c->r[5] += 1;
                *B(c->r[16] + 7) = (uint8_t)c->r[5];
                *H(c->r[16] + 22) = (uint16_t)ARG(0);
                *B(c->r[16] + 73) = 0;
                ARG(0) = 0;
                *H(c->r[16] + 20) = 0;
                ARG(0) = c->r[16]; c->r[31] = 0x08985CB0u; f_08985D1C(c);
                goto done;
            }
        }
    }
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = *H(c->r[16] + 290);
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = c->r[16];
        c->r[5] = 0x3F; c->r[31] = 0x08985BDCu; f_0886B100(c);
        int no = c->r[2] == 0;
        ARG(0) = 1;
        if (!no) {
            *B(c->r[16] + 4) = (uint8_t)ARG(0);
            ARG(0) = 8;
            *B(c->r[16] + 5) = 0;
            *B(c->r[16] + 6) = (uint8_t)ARG(0);
            c->r[5] = 0xB;
            ARG(0) = (uint32_t)S8(c->r[16] + 697);
            *B(c->r[16] + 7) = (uint8_t)c->r[5];
            *B(c->r[16] + 11) = (uint8_t)ARG(0);
            *B(c->r[16] + 235) = 0;
            ARG(0) = 0xA;
            c->r[5] = (uint32_t)S8(c->r[16] + 194);
            *B(c->r[16] + 236) = (uint8_t)ARG(0);
            ARG(0) = c->r[5] + 0x08A93D88u;
            c->r[6] = *W(c->r[16] + 92);
            c->r[5] = *B(ARG(0) + 1);
            ARG(0) = c->r[6];
            c->r[6] = 4; c->r[31] = 0x08985C34u; f_0886E3CC(c);
            goto done;
        }
    }
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16];
    c->r[5] += 0x25; c->r[31] = 0x08985C4Cu; f_088616EC(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): while its partner (+600) holds in step 1/0/7: with +78 clear 0x08861848; else unless
 * +77 is set the +656/+100/+820 spawning (0x08822EAC (0x39, 4) children every 6 frames) as in
 * 0x089965B4, and the +82 count; once it (or the hold) ends the state (+7) on, +78 -1, +656
 * cleared and move 0x52. */
SFA_FUNC(08990290, held_spawn_count) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *W(c->r[16] + 600);
    c->r[6] = *B(c->r[5] + 4);
    ARG(0) = 1;
    *W(c->r[29] + 20) = c->r[31];
    if (c->r[6] != ARG(0)) goto end_hold;
    c->r[6] = *B(c->r[5] + 5);
    if (c->r[6] != 0) goto end_hold;
    c->r[5] = *B(c->r[5] + 6);
    c->r[6] = 7;
    if (c->r[5] != c->r[6]) goto end_hold;
    c->r[5] = (uint32_t)S8(c->r[16] + 78);
    if (c->r[5] == 0) { ARG(0) = c->r[16]; c->r[31] = 0x089902E4u; f_08861848(c); goto done; }
    c->r[5] = (uint32_t)S8(c->r[16] + 77);
    if (c->r[5] == 0) {
        c->r[5] = (uint32_t)S8(c->r[16] + 76);
        c->r[6] = *W(c->r[16] + 100);
        c->r[5] = (uint32_t)((int32_t)c->r[5] >> 1);
        *B(c->r[16] + 656) = (uint8_t)c->r[5];
        c->r[5] = c->r[6] - 1;
        *W(c->r[16] + 100) = c->r[5];
        if ((int32_t)c->r[5] < 0) {
            *W(c->r[16] + 100) = ARG(0);
            ARG(0) = c->r[16];
            c->r[5] = 1; c->r[31] = 0x08990320u; f_0886CC70(c);
        }
        ARG(0) = *W(c->r[16] + 820) - 1;
        *W(c->r[16] + 820) = ARG(0);
        if ((int32_t)ARG(0) < 0) {
            ARG(0) = 5;
            *W(c->r[16] + 820) = ARG(0);
            ARG(0) = 0x39;
            c->r[5] = 4; c->r[31] = 0x08990344u; f_08822EAC(c);
            ARG(0) = c->r[2];
            if (ARG(0) != 0) {
                c->r[5] = *W(c->r[16] + 96);
                *W(ARG(0) + 88) = c->r[16];
                *B(ARG(0) + 78) = (uint8_t)c->r[5];
                ARG(0) = *W(c->r[16] + 96) + 2;
                *W(c->r[16] + 96) = ARG(0);
            }
        }
    }
    ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
    c->r[5] = ARG(0) << 16;
    *H(c->r[16] + 82) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
    if ((int32_t)ARG(0) >= 0) { ARG(0) = c->r[16]; c->r[31] = 0x0899038Cu; f_08861848(c); goto done; }
end_hold:
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = 0xFFFFFFFFu;
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 78) = (uint8_t)c->r[5];
    *B(c->r[16] + 656) = 0;
    ARG(0) = c->r[16];
    c->r[5] = 0x52; c->r[31] = 0x089903B4u; f_088616EC(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): as 0x088F7094 with the jump attack also needing +386 clear; then 0x089AB4BC, or
 * 0x089AA3A0 with +490 set to 1001. */
SFA_FUNC(089AA498, air_attack_pick_b) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 73);
    *W(c->r[29] + 16) = c->r[31];
    uint32_t st6 = 0, st236 = 0;
    int go = 0;
    if (c->r[5] != 0) {
        c->r[5] = *H(ARG(0) + 290) & 2;
        if (c->r[5] != 0) {
            c->r[5] = (uint32_t)S8(ARG(0) + 386);
            if (c->r[5] == 0) {
                c->r[5] = (uint32_t)S16(ARG(0) + 366);
                c->r[5] = (int32_t)c->r[5] < 48;
                if (c->r[5] == 0) {
                    c->r[5] = *W(ARG(0) + 228);
                    if (c->r[5] == 0) { go = 1; st6 = 8; st236 = 9; }
                }
            }
        } else {
            c->r[5] = (uint32_t)S8(ARG(0) + 193);
            int b = c->r[5] != 0;
            c->r[5] = 1;
            if (b) { go = 1; st6 = 7; st236 = 3; }
            else {
                c->r[5] = *W(ARG(0) + 228);
                if (c->r[5] == 0) {
                    c->r[5] = (uint32_t)S16(ARG(0) + 132) + 0x30;
                    c->r[6] = (uint32_t)S16(ARG(0) + 22);
                    c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
                    if (c->r[5] != 0) { go = 1; st6 = 7; st236 = 4; }
                }
            }
        }
    }
    if (go) {
        c->r[5] = 1;
        *B(ARG(0) + 4) = (uint8_t)c->r[5];
        *B(ARG(0) + 5) = 0;
        *B(ARG(0) + 6) = (uint8_t)st6;
        *B(ARG(0) + 7) = 0;
        *B(ARG(0) + 236) = (uint8_t)st236;
        c->r[5] = 1;
        *B(ARG(0) + 235) = (uint8_t)c->r[5]; c->r[31] = 0x089AA588u; f_089AB4BC(c);
    } else {
        c->r[5] = ARG(0);
        ARG(0) = (uint32_t)S8(c->r[5] + 490) ^ 0xB;
        *B(c->r[5] + 490) = (uint8_t)ARG(0);
        c->r[6] = (uint32_t)S8(c->r[5] + 490);
        ARG(0) = c->r[5];
        c->r[6] |= 9;
        *B(c->r[5] + 490) = (uint8_t)c->r[6]; c->r[31] = 0x089AA5B4u; f_089AA3A0(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}
