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

void f_08863114(Cpu *c); void f_0886CA2C(Cpu *c); void f_08861674(Cpu *c); void f_08861848(Cpu *c);
void f_0886163C(Cpu *c); void f_08821330(Cpu *c); void f_0882196C(Cpu *c); void f_08822D2C(Cpu *c);
void f_08821368(Cpu *c); void f_089C3B0C(Cpu *c); void f_088D3A64(Cpu *c);

/* (fighter): the next step at +7, faces +697, +235 set, 0x08863114, 0x0886CA2C (+194); then
 * 0x08861674 with +194 * 2 + 6, one on with +386 at 1 (no +373) or when the +194 half of 0x08A92516 is
 * under +508; at +194 2 with pad +290 bit 2 instead a hop (step 2, +100 0x40000, +108 -0x6000, +96
 * 0x36000 the facing way) and 0x1F. */
SFA_FUNC(0897B1C0, attack_or_hop_2516) {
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
    ARG(0) = c->r[16]; c->r[31] = 0x0897B1F8u; f_08863114(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; c->r[31] = 0x0897B204u; f_0886CA2C(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    c->r[6] = (uint32_t)S8(c->r[16] + 373);
    ARG(0) = ((c->r[5] << 1) + 6) & 0xFFFF;
    if (c->r[6] == 0 && (uint32_t)S8(c->r[16] + 386) == c->r[17]) {
        ARG(0) = (ARG(0) + 1) & 0xFFFF;
    } else {
        c->r[7] = 0x08A90000u;
        c->r[6] = (int32_t)(uint32_t)S16(c->r[5] + c->r[5] + 0x08A92516u) < (int32_t)(uint32_t)S16(c->r[16] + 508);
        if (c->r[6] != 0) ARG(0) = (ARG(0) + 1) & 0xFFFF;
    }
    c->r[6] = 2;
    if (c->r[5] == c->r[6] && (*H(c->r[16] + 290) & 2)) {
        *B(c->r[16] + 7) = 2;
        *W(c->r[16] + 100) = 0x40000;
        *W(c->r[16] + 108) = 0xFFFFA000u;
        *W(c->r[16] + 96) = *B(c->r[16] + 11) != 0 ? 0x36000 : 0xFFFCA000u;
        *W(c->r[16] + 104) = 0;
        ARG(0) = 0x1F;
    }
    c->r[5] = ARG(0);
    ARG(0) = c->r[16]; c->r[31] = 0x0897B2D0u; f_08861674(c);
    tail_s0_s1(c);
}

/* (fighter): the +197 count on, +696 and +543 clear, airborne; with a pad direction (+362 & 3) step
 * 0x13 (+78 1) or, against the facing's mask of 0x08A927B4, 0x14 (+78 -1), else 0x12 (+78 0), by
 * 0x0886163C; then the four speeds from the +78 row of 0x08A92784. */
SFA_FUNC(0897F198, jump_by_direction) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (c->r[5] < 1u) & 0x80;
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) != 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x0897F1C4u; f_08861848(c);
        frame_s0_out(c);
        return;
    }
    c->r[6] = 1;
    *B(c->r[16] + 197) = (uint8_t)((uint32_t)S8(c->r[16] + 197) + 1);
    *B(c->r[16] + 696) = 0;
    *B(c->r[16] + 73) = 1;
    *B(c->r[16] + 543) = 0;
    ARG(0) = *H(c->r[16] + 362);
    c->r[5] = 0x12;
    c->r[7] = ARG(0) & 3;
    *B(c->r[16] + 78) = 0;
    if (c->r[7] != 0) {
        c->r[7] = 0x08A927B4u;
        c->r[5] = *H(*B(c->r[16] + 11) * 2 + c->r[7]);
        ARG(0) &= c->r[5];
        if (ARG(0) != 0) { ARG(0) = 0xFFFFFFFFu; c->r[5] = 0x14; *B(c->r[16] + 78) = 0xFF; }
        else { ARG(0) = 0xFFFFFFFFu; c->r[5] = 0x13; *B(c->r[16] + 78) = 1; }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0897F238u; f_0886163C(c);
    ARG(0) = ((uint32_t)S8(c->r[16] + 78) + 1) << 2;
    c->r[7] = 0x08A92784u;
    for (int k = 0; k < 4; k++) *W(c->r[16] + 96 + 4 * k) = *W((((ARG(0) + k) & 0xFFFF) << 2) + c->r[7]);
    frame_s0_out(c);
}

/* (object, +88 the owner, its +92 the target): the next step at +4, facing xor the owner's, +14 and +38
 * from the owner, +12/+13/+24 from the target, +121 from +337; placed on the 0x08821330 fighter (0x180
 * further with +337) and the owner's floor plus its +3 look's offsets from 0x08A92B48 / 0x08A92B58 (x
 * flipped with +337); then 0x0882196C with +12 of 0x08A911AC. */
SFA_FUNC(089827E8, place_on_fighter_by_look) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(c->r[16] + 88);
    c->r[5] = *W(c->r[17] + 92);
    *B(c->r[16] + 4) = (uint8_t)(*B(c->r[16] + 4) + 1);
    *B(c->r[16] + 11) = (uint8_t)(*B(c->r[16] + 11) ^ *B(c->r[17] + 11));
    *B(c->r[16] + 14) = *B(c->r[17] + 14);
    *H(c->r[16] + 38) = (uint16_t)S16(c->r[17] + 38);
    *B(c->r[16] + 12) = (uint8_t)S8(c->r[5] + 12);
    *B(c->r[16] + 13) = *B(c->r[5] + 13);
    *H(c->r[16] + 24) = *H(c->r[5] + 24);
    ARG(0) = c->r[17];
    c->r[5] = (uint32_t)S8(c->r[17] + 337);
    *W(c->r[29] + 24) = c->r[31];
    *B(c->r[16] + 121) = (uint8_t)c->r[5];
    c->r[31] = 0x08982858u; f_08821330(c);
    *H(c->r[16] + 18) = (uint16_t)S16(c->r[2] + 18);
    ARG(0) = (uint32_t)S16(c->r[16] + 18);
    if (S8(c->r[17] + 337) != 0) {
        *H(c->r[16] + 18) = (uint16_t)(ARG(0) + 0x180);
        ARG(0) = (uint32_t)S16(c->r[16] + 18);
    }
    *H(c->r[16] + 132) = (uint16_t)S16(c->r[17] + 132);
    *H(c->r[16] + 22) = (uint16_t)S16(c->r[17] + 132);
    c->r[6] = (uint32_t)*B(c->r[16] + 3) * 2;
    c->r[5] = (uint32_t)S16(c->r[6] + 0x08A92B58u) & 0xFFFF;
    c->r[6] = (uint32_t)S16(c->r[6] + 0x08A92B48u) & 0xFFFF;
    if (S8(c->r[17] + 337) != 0) c->r[6] = ~c->r[6] & 0xFFFF;
    *H(c->r[16] + 18) = (uint16_t)(ARG(0) + c->r[6]);
    *H(c->r[16] + 22) = (uint16_t)((uint32_t)S16(c->r[16] + 22) + c->r[5]);
    c->r[5] = *W(0x08A911ACu + 12);
    ARG(0) = c->r[16]; c->r[31] = 0x089828F0u; f_0882196C(c);
    tail_s0_s1(c);
}

/* (fighter): the same as 0x088F9900 (batch 474) with a child of kind 0x25, +13 copied and +260 from
 * 0x08AA2BB4. */
SFA_FUNC(089ACD04, spawn_child_25_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089ACD20u; f_08861848(c);
    c->r[18] = 1;
    if ((uint32_t)S8(c->r[16] + 77) == c->r[18]) {
        *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
        c->r[17] = 8;
        *H(c->r[16] + 82) = 8;
        ARG(0) = c->r[16]; c->r[5] = 0x25; c->r[6] = 4;
        c->r[31] = 0x089ACD54u; f_08822D2C(c);
        ARG(0) = c->r[2];
        if (ARG(0) != 0) {
            uint32_t o = ARG(0), s = c->r[16];
            *B(o + 122) = (uint8_t)S8(s + 122);
            *B(o + 121) = (uint8_t)S8(s + 121);
            *B(o + 81) = (uint8_t)S8(s + 81);
            *B(o + 346) = (uint8_t)((uint32_t)S8(s + 194) + 0xC);
            *H(o + 112) = (uint16_t)(((uint32_t)S8(s + 194) << 1) + 3);
            *B(o + 255) = 3;
            *B(o + 347) = 1;
            *B(o + 14) = *B(s + 14);
            *B(o + 11) = *B(s + 11);
            *B(o + 12) = (uint8_t)S8(s + 12);
            *B(o + 13) = *B(s + 13);
            *H(o + 38) = (uint16_t)S16(s + 38);
            *W(o + 16) = *W(s + 16);
            *W(o + 88) = s;
            *W(o + 20) = *W(s + 20);
            *B(s + 536) = (uint8_t)(*B(s + 536) + 1);
            *B(o + 260) = (uint8_t)S8((uint32_t)S8(s + 194) + 0x08AA2BB4u);
            *B(o + 311) = 2;
            *B(o + 312) = 8;
            c->r[5] = *B(o + 260); c->r[6] = 2;
        }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (fighter): the CPU's next move into +692: its +692 entry of 0x08AB1498, else a roll's remainder by 8
 * of 0x08AB1498 (or of 0x08AB14A0 without +5 of 0x092E1228); with +820 clear, move 2 is the next step
 * with +820 0x23 and 0x089C3B0C (1, 0), others 0x0886163C with the move + 0x23. */
SFA_FUNC(089BECB8, cpu_pick_move_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 692);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = 0x08AB1498u;
    if (ARG(0) != 0) {
        ARG(0) = *B(ARG(0) + c->r[17]);
        c->r[5] = *B(c->r[16] + 7) + 1;
    } else {
        int far = S8(0x092E1228u + 5) == 0;
        c->r[31] = far ? 0x089BED0Cu : 0x089BED50u; f_08821368(c);
        c->r[5] = *B(c->r[16] + 7) + 1;
        ARG(0) = c->r[2];
        ARG(0) = (int32_t)ARG(0) >= 0 ? ARG(0) & 7 : 0 - ((0 - ARG(0)) & 7);
        if (far) { c->r[17] = *B(ARG(0) + c->r[17] + 8); ARG(0) = c->r[17]; }
        else ARG(0) = *B(ARG(0) + c->r[17]);
    }
    *B(c->r[16] + 692) = (uint8_t)ARG(0);
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    c->r[5] = 2;
    *W(c->r[16] + 820) = 0;
    if (ARG(0) == c->r[5]) {
        *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
        *W(c->r[16] + 820) = 0x23;
        ARG(0) = c->r[16]; c->r[5] = 1; c->r[6] = 0;
        c->r[31] = 0x089BEDD0u; f_089C3B0C(c);
    } else {
        c->r[5] = ARG(0) + 0x23;
        ARG(0) = c->r[16]; c->r[31] = 0x089BEDA4u; f_0886163C(c);
    }
    tail_s0_s1(c);
}

/* (fighter): the next step, faces +697, +235 set, 0x08863114, 0x0886CA2C (+194), then 0x088D3A64 with
 * the strength: with +386 at 1 (no +373) +194 * 2 (one on with pad +290 bit 1 clear; step 5 for +194 0,
 * step 2 for 1); otherwise by +194 and +508: 0 is step 5 with 0 (+508 under 32) or 1, 1 is step 2 with 2
 * (+508 under 44) or 3, 2 is 4 (+508 under 58) or 5, negatives 1 and others 0. */
SFA_FUNC(089BFA30, strength_by_508) {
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
    ARG(0) = c->r[16]; c->r[31] = 0x089BFA68u; f_08863114(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; c->r[31] = 0x089BFA74u; f_0886CA2C(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 373);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    if (ARG(0) == 0 && (uint32_t)S8(c->r[16] + 386) == c->r[17]) {
        c->r[6] = *H(c->r[16] + 290) & 1;
        ARG(0) = c->r[5] + c->r[5];
        if (c->r[6] == 0) ARG(0) += 1;
        if (c->r[5] == 0) *B(c->r[16] + 7) = 5;
        else if (c->r[5] == c->r[17]) *B(c->r[16] + 7) = 2;
        c->r[5] = ARG(0);
    } else {
        int32_t k = (int32_t)c->r[5];
        ARG(0) = k < 2;
        if (k == 0) {
            c->r[5] = (int32_t)(uint32_t)S16(c->r[16] + 508) < 32;
            *B(c->r[16] + 7) = 5;
            c->r[5] = c->r[5] != 0 ? 0 : 1;
        } else if (k < 0) {
            c->r[5] = ARG(0);
        } else if (k == 1) {
            c->r[5] = (int32_t)(uint32_t)S16(c->r[16] + 508) < 44;
            *B(c->r[16] + 7) = 2;
            c->r[5] = c->r[5] != 0 ? 2 : 3;
        } else if (k == 2) {
            c->r[5] = (int32_t)(uint32_t)S16(c->r[16] + 508) < 58;
            c->r[5] = c->r[5] != 0 ? 4 : 5;
        } else {
            c->r[5] = 0;
        }
        ARG(0) = c->r[5];
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089BFB68u; f_088D3A64(c);
    tail_s0_s1(c);
}

void f_0886E294(Cpu *c); void f_088616EC(Cpu *c); void f_0886AE04(Cpu *c); void f_0886DEC8(Cpu *c);
void f_0886DDCC(Cpu *c); void f_08971DA8(Cpu *c); void f_08862004(Cpu *c); void f_08864740(Cpu *c);
void f_0886B058(Cpu *c); void f_0886469C(Cpu *c); void f_0887C408(Cpu *c);

/* Two copies: (fighter): +543 2 and 0x08861848; a negative +77 is step 3 in the air (+96/+100 from the +194 rows of
 * the table and 12 bytes on, +104 -0x8000, +108 -0x6000); a +77 of 2 (cleared) a slide (+96 0x80000, +104
 * -0x8000); without +77 a +237 hit (cleared) sets +573 from 24 bytes on (by the 0x0886E294 pick with
 * +81, else +194), else the slide runs (+16 by +96 the facing way, slowed by +104 until it stops). */
static void slide_by_77_at(Cpu *c, uint32_t rows, const uint32_t *b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    c->r[16] = ARG(0);
    c->r[17] = 2;
    *W(c->r[29] + 24) = c->r[31];
    *B(c->r[16] + 543) = 2;
    c->r[31] = b[0]; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if ((int32_t)ARG(0) < 0) {
        *B(c->r[16] + 7) = 3;
        *W(c->r[16] + 104) = 0xFFFF8000u;
        *W(c->r[16] + 108) = 0xFFFFA000u;
        ARG(0) = (uint32_t)S8(c->r[16] + 194) << 2;
        *W(c->r[16] + 96) = *W(ARG(0) + rows);
        *W(c->r[16] + 100) = *W(ARG(0) + rows + 0xC);
        tail_s0_s1(c);
        return;
    }
    if (ARG(0) == c->r[17]) {
        *B(c->r[16] + 77) = 0;
        *W(c->r[16] + 96) = 0x80000;
        *W(c->r[16] + 104) = 0xFFFF8000u;
        ARG(0) = (uint32_t)S8(c->r[16] + 77);
    }
    if (ARG(0) == 0) {
        if (S8(c->r[16] + 237) != 0) {
            *B(c->r[16] + 237) = 0;
            ARG(0) = c->r[16]; c->r[31] = b[1]; f_0886E294(c);
            c->r[5] = (uint32_t)S8(c->r[16] + 81);
            ARG(0) = c->r[5] != 0 ? c->r[2] : (uint32_t)S8(c->r[16] + 194);
            c->r[5] = rows + 0x18;
            *B(c->r[16] + 573) = (uint8_t)S8(ARG(0) + c->r[5]);
        } else {
            c->r[6] = *B(c->r[16] + 11);
            c->r[5] = *W(c->r[16] + 96);
            ARG(0) = *W(c->r[16] + 16);
            *W(c->r[16] + 16) = c->r[6] != 0 ? ARG(0) + c->r[5] : ARG(0) - c->r[5];
            ARG(0) = c->r[5] + *W(c->r[16] + 104);
            *W(c->r[16] + 96) = ARG(0);
            if ((int32_t)ARG(0) < 0) {
                *W(c->r[16] + 104) = 0;
                *W(c->r[16] + 96) = 0;
            }
        }
    }
    tail_s0_s1(c);
}

/* (fighter): the slide with its rows at 0x08A49790. */
SFA_FUNC(088F9260, slide_by_77) {
    static const uint32_t b[2] = { 0x088F9280u, 0x088F9318u };
    slide_by_77_at(c, 0x08A49790u, b);
}

/* (fighter): the same with its rows at 0x08AA2B6C. */
SFA_FUNC(089AC6E4, slide_by_77_b) {
    static const uint32_t b[2] = { 0x089AC704u, 0x089AC79Cu };
    slide_by_77_at(c, 0x08AA2B6Cu, b);
}

/* (fighter): the round intro by its +6 phase: 0 faces +697 and starts 0 (0x0886163C); 1 moves on once
 * +36 and +28 of 0x092E1228 are clear, with 0x08861848; 2 sets 60 at +82 and starts the +692 - 1 move of
 * 0x08A7906C (or the one for +32 of 0x08E75910 & 15) + 0x23; 3 runs +82 down, its end setting the bit of
 * +337 in +11 of 0x092E1228, with 0x08861848. */
SFA_FUNC(08948C44, intro_phases_b) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 6);
    *W(c->r[29] + 16) = c->r[31];
    c->r[6] = 1;
    if (c->r[5] == 0) {
        c->r[5] += 1;
        c->r[6] = (uint32_t)S8(ARG(0) + 697);
        *B(ARG(0) + 6) = (uint8_t)c->r[5];
        *B(ARG(0) + 11) = (uint8_t)c->r[6];
        c->r[5] = 0;
        c->r[31] = 0x08948C70u; f_0886163C(c);
    } else if (c->r[5] == 1) {
        c->r[7] = 2;
        c->r[6] = 0x092E1228u;
        if (S8(c->r[6] + 36) == 0) {
            c->r[6] = (uint32_t)S8(c->r[6] + 28);
            c->r[5] += 1;
            if (c->r[6] == 0) *B(ARG(0) + 6) = (uint8_t)c->r[5];
        }
        c->r[31] = 0x08948CB0u; f_08861848(c);
    } else if (c->r[5] == 2) {
        c->r[7] = 3;
        c->r[6] = (uint32_t)S8(ARG(0) + 692);
        *B(ARG(0) + 6) = 3;
        c->r[5] = c->r[6] & 0xFFFF;
        *H(ARG(0) + 82) = 0x3C;
        if (c->r[5] != 0) c->r[5] = (c->r[5] - 1) & 0xFFFF;
        else c->r[5] = *B(0x08E75910u + 32) & 0xF;
        c->r[6] = 0x08A7906Cu;
        c->r[5] = (*B(c->r[5] + c->r[6]) + 0x23) & 0xFFFF;
        c->r[31] = 0x08948D20u; f_0886163C(c);
    } else {
        c->r[7] = 3;
        if (c->r[5] == 3) {
            c->r[5] = (uint32_t)S16(ARG(0) + 82);
            if (c->r[5] != 0) {
                c->r[5] -= 1;
                *H(ARG(0) + 82) = (uint16_t)c->r[5];
                if ((int16_t)c->r[5] == 0) {
                    c->r[7] = 0x092E1228u;
                    c->r[5] = c->r[6] << ((uint32_t)S8(ARG(0) + 337) & 31);
                    *B(c->r[7] + 11) = (uint8_t)((uint32_t)S8(c->r[7] + 11) | c->r[5]);
                }
            }
            c->r[31] = 0x08948D74u; f_08861848(c);
        }
    }
    frame_out(c);
}

/* (fighter): 0x0886AE04 with 0x71 (0x72 with +193): when it fails the next step and 0x2E; otherwise
 * the facing set (towards the 0x08821330 partner within 0xC0 with +373, else turned by pad +752 bit 1),
 * 12 at +0x53 and step 2 standing (+100 0) with 0x20 and 0x0886DDCC, or with +193 step 7 turned round
 * and dropping (-0x4000) with 0x1F and 0x0886DEC8 (s0..s2 and ra kept at +16). */
SFA_FUNC(08960BE4, start_turn_71) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = S8(c->r[16] + 193) != 0 ? 0x72 : 0x71;
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x08960C18u; f_0886AE04(c);
    if (c->r[2] == 0) {
        c->r[5] = *B(c->r[16] + 7) + 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        ARG(0) = c->r[16]; c->r[5] = 0x2E;
        c->r[31] = 0x08960C38u; f_088616EC(c);
    } else {
        c->r[18] = 0xC;
        c->r[17] = c->r[16] + 0x52;
        if (S8(c->r[16] + 373) != 0) {
            ARG(0) = c->r[16]; c->r[31] = 0x08960C54u; f_08821330(c);
            ARG(0) = (uint32_t)S16(c->r[2] + 18) + 0xC0;
            c->r[5] = (int32_t)(uint32_t)S16(c->r[16] + 18) < (int32_t)ARG(0);
            if (c->r[5] != 0) { c->r[5] = 1; *B(c->r[16] + 11) = 1; }
            else *B(c->r[16] + 11) = 0;
        } else {
            c->r[5] = *H(c->r[16] + 752) & 1;
            if (c->r[5] != 0) { c->r[5] = *B(c->r[16] + 11) ^ 1; *B(c->r[16] + 11) = (uint8_t)c->r[5]; }
        }
        ARG(0) = (uint32_t)S8(c->r[16] + 193);
        if (ARG(0) != 0) {
            *B(c->r[16] + 7) = 7;
            *B(c->r[16] + 11) = (uint8_t)(*B(c->r[16] + 11) ^ 1);
            *W(c->r[16] + 96) = 0;
            *W(c->r[16] + 100) = 0;
            *W(c->r[16] + 104) = 0;
            *W(c->r[16] + 108) = 0xFFFFC000u;
            *B(c->r[17] + 1) = (uint8_t)c->r[18];
            ARG(0) = c->r[16]; c->r[5] = 0x1F;
            c->r[31] = 0x08960CDCu; f_088616EC(c);
            ARG(0) = c->r[16]; c->r[31] = 0x08960CE4u; f_0886DEC8(c);
        } else {
            *B(c->r[16] + 7) = 2;
            *B(c->r[17] + 1) = (uint8_t)c->r[18];
            *W(c->r[16] + 100) = 0;
            ARG(0) = c->r[16]; c->r[5] = 0x20;
            c->r[31] = 0x08960D04u; f_088616EC(c);
            ARG(0) = c->r[16]; c->r[31] = 0x08960D0Cu; f_0886DDCC(c);
        }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (object, +88 the owner): the next step at +4, 0x08971DA8, shown; placed off the 0x08821330 fighter and
 * the owner's floor by the pair at +0x53 (12 on with the owner's +337) of its +0x52 row of 0x08A8E3BC
 * (x, then y 12 bytes on), +86 and +164 from the owner, then 0x0882196C with the 0x08A8C90C entry for
 * the +0x52 byte of 0x08A8E324 (s0..s4 and ra kept at +16, 0x30 frame). */
SFA_FUNC(08971068, place_by_row_3bc) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 32) = c->r[20];
    c->r[20] = *W(c->r[16] + 88);
    *B(c->r[16] + 4) = (uint8_t)(*B(c->r[16] + 4) + 1);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[19];
    *W(c->r[29] + 36) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x089710A0u; f_08971DA8(c);
    *B(c->r[16] + 9) = 1;
    c->r[19] = c->r[16] + 0x52;
    c->r[18] = *W(((uint32_t)S8(c->r[19]) << 2) + 0x08A8E3BCu);
    c->r[17] = (uint32_t)S8(c->r[19] + 1);
    if (S8(c->r[20] + 337) != 0) c->r[17] += 0xC;
    ARG(0) = c->r[20]; c->r[31] = 0x089710F0u; f_08821330(c);
    ARG(0) = c->r[18] + c->r[17] + c->r[17];
    *H(c->r[16] + 18) = (uint16_t)((uint32_t)S16(c->r[2] + 18) + (uint32_t)S16(ARG(0)));
    *H(c->r[16] + 132) = (uint16_t)S16(c->r[20] + 132);
    *H(c->r[16] + 22) = (uint16_t)((uint32_t)S16(c->r[16] + 132) + (uint32_t)S16(ARG(0) + 12));
    *H(c->r[16] + 86) = (uint16_t)S8(c->r[20] + 337);
    *W(c->r[16] + 164) = *W(c->r[20] + 164);
    c->r[5] = *W(((uint32_t)*B((uint32_t)S8(c->r[19]) + 0x08A8E324u) << 2) + 0x08A8C90Cu);
    ARG(0) = c->r[16]; c->r[31] = 0x08971170u; f_0882196C(c);
    for (int k = 0; k < 5; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}

/* (fighter, +92 the opponent): 0x08862004: landed on the floor (+132), +73 clear, 0x08864740 with a +123
 * hit, else step 0xA in the air (+100 0x40000, +108 -0x8000, +282 clear) with 0x47; in the air a
 * +123 hit or a set opponent +599 (with +373, or a pad +752 direction) is 0x08861848, otherwise
 * 0x0886B058 (0x2C) when it takes step 3 with 0xB (with +193) or step 7 with 0xC, and 0x0886DEC8. */
SFA_FUNC(08974DB4, land_or_air_attack) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 92);
    c->r[31] = 0x08974DD0u; f_08862004(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 123);
    if (c->r[2] != 0) {
        c->r[5] = (uint32_t)S16(c->r[16] + 132);
        *H(c->r[16] + 20) = 0;
        *H(c->r[16] + 22) = (uint16_t)c->r[5];
        *B(c->r[16] + 73) = 0;
        if (ARG(0) != 0) {
            ARG(0) = c->r[16]; c->r[31] = 0x08974DF4u; f_08864740(c);
        } else {
            *B(c->r[16] + 7) = 0xA;
            *W(c->r[16] + 100) = 0x40000;
            *W(c->r[16] + 108) = 0xFFFF8000u;
            *B(c->r[16] + 282) = 0;
            *B(c->r[16] + 73) = 1;
            ARG(0) = c->r[16]; c->r[5] = 0x47;
            c->r[31] = 0x08974E2Cu; f_088616EC(c);
        }
        tail_s0_s1(c);
        return;
    }
    uint32_t ra = 0x08974E44u;
    int plain = ARG(0) != 0;
    if (!plain) {
        if (S8(c->r[16] + 373) == 0 && (*H(c->r[16] + 752) & 3) == 0) {
            plain = 1; ra = 0x08974E88u;
        } else {
            plain = S8(c->r[17] + 599) != 0; ra = 0x08974E78u;
        }
    }
    if (plain) {
        ARG(0) = c->r[16]; c->r[31] = ra; f_08861848(c);
        tail_s0_s1(c);
        return;
    }
    ARG(0) = c->r[16]; c->r[5] = 0x2C;
    c->r[31] = 0x08974EA4u; f_0886B058(c);
    if (c->r[2] == 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x08974EB4u; f_08861848(c);
    } else {
        if (S8(c->r[16] + 193) != 0) {
            *B(c->r[16] + 7) = 3;
            ARG(0) = c->r[16]; c->r[5] = 0xB;
            c->r[31] = 0x08974ED8u; f_088616EC(c);
        } else {
            *B(c->r[16] + 7) = 7;
            ARG(0) = c->r[16]; c->r[5] = 0xC;
            c->r[31] = 0x08974EF0u; f_088616EC(c);
        }
        ARG(0) = c->r[16]; c->r[31] = 0x08974EF8u; f_0886DEC8(c);
    }
    tail_s0_s1(c);
}

/* (fighter, +92 the target): a +96 slide (bit 1 of +77 moves +16 by it, bit 2 slows it by +104 until
 * it turns, then stops); with +75 bit 0x80 it faces +697 and 0x0886469C; a +123 of 1 (cleared) on a
 * target on the ground and not marked (+112 bit 0x8000) is the next step, 0x0887C408 (+337, 0x209), +82
 * from 0x08A926B8 and step +194 + 0x22; otherwise 0x08861848. */
SFA_FUNC(0897DBE8, slide_then_grab) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *W(c->r[16] + 96);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = *W(c->r[16] + 92);
    if (ARG(0) != 0) {
        c->r[6] = (uint32_t)S8(c->r[16] + 77);
        if (c->r[6] & 1) *W(c->r[16] + 16) += ARG(0);
        c->r[6] &= 2;
        if (c->r[6] != 0) {
            c->r[6] = *W(c->r[16] + 104);
            c->r[7] = 0x80000000u;
            ARG(0) += c->r[6];
            c->r[6] = ARG(0) ^ c->r[6];
            *W(c->r[16] + 96) = ARG(0);
            if ((c->r[6] & c->r[7]) == 0) {
                *W(c->r[16] + 96) = 0;
                *W(c->r[16] + 104) = 0;
            }
        }
    }
    if (S8(c->r[16] + 75) & 0x80) {
        c->r[5] = (uint32_t)S8(c->r[16] + 697);
        *B(c->r[16] + 11) = (uint8_t)c->r[5];
        ARG(0) = c->r[16]; c->r[31] = 0x0897DC74u; f_0886469C(c);
        frame_s0_out(c);
        return;
    }
    c->r[6] = 1;
    uint32_t ra = 0;
    if ((uint32_t)S8(c->r[16] + 123) != c->r[6]) ra = 0x0897DC90u;
    else {
        *B(c->r[16] + 123) = 0;
        if (S8(c->r[5] + 73) != 0) ra = 0x0897DCACu;
        else if (S16(c->r[5] + 112) & 0x8000) ra = 0x0897DCC8u;
    }
    if (ra != 0) {
        ARG(0) = c->r[16]; c->r[31] = ra; f_08861848(c);
        frame_s0_out(c);
        return;
    }
    c->r[5] = (uint32_t)S8(c->r[16] + 337);
    *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
    ARG(0) = c->r[16]; c->r[6] = 0x209;
    c->r[31] = 0x0897DCE8u; f_0887C408(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[5] = 0x08A926B8u;
    *H(c->r[16] + 82) = (uint16_t)S8(ARG(0) + c->r[5]);
    c->r[5] = (ARG(0) + 0x22) & 0xFFFF;
    ARG(0) = c->r[16]; c->r[31] = 0x0897DD18u; f_088616EC(c);
    frame_s0_out(c);
}

/* The same as 0x08872A1C (batch 474), with kind 2 counting only when the other's +80 is set: whether a
 * hit counts for the stun meter, then +778/+112/+782/+780 as there. */
static void stun_meter_at(Cpu *c, int kind2) {
    c->r[10] = 3;
    if (kind2) {
        ARG(0) = (uint32_t)S8(ARG(0) + 80);
        if (ARG(0) == 0) return;
    } else if (c->r[9] == c->r[10]) {
        c->r[10] = 4;
        c->r[8] = (uint32_t)S8(c->r[5] + 791);
        ARG(0) = *W(c->r[5] + 816);
        if (c->r[8] == 0) {
            int none = ARG(0) == 0;
            ARG(0) = c->r[8] + 1;
            if (none) return;
            *B(c->r[5] + 791) = (uint8_t)ARG(0);
        } else if (ARG(0) == 0) {
            ARG(0) = (int32_t)S8(c->r[5] + 126) < 2;
            if (ARG(0) != 0) { *B(c->r[5] + 791) = 0; return; }
        }
    } else {
        c->r[10] = 4;
        if (c->r[9] == c->r[10]) {
            ARG(0) = *B(c->r[6] + 19);
            if (ARG(0) != c->r[8]) return;
        } else {
            c->r[8] = 5;
            if (c->r[9] == c->r[8]) {
                ARG(0) = (uint32_t)S8(ARG(0) + 135);
                if (ARG(0) == 0) return;
            }
        }
    }
    ARG(0) = (uint32_t)S8(c->r[5] + 810);
    c->r[8] = 4;
    if (ARG(0) == c->r[8]) return;
    c->r[9] = (uint32_t)S8(c->r[5] + 588);
    c->r[8] = 2;
    ARG(0) = (uint32_t)S16(c->r[5] + 778);
    if (c->r[9] != 0) {
        c->r[9] = (uint32_t)((int32_t)c->r[7] >> 3);
        c->r[7] = (uint32_t)(int32_t)(int16_t)(c->r[7] + c->r[9]);
    }
    c->r[9] = (uint32_t)S16(c->r[5] + 112) - c->r[7];
    *H(c->r[5] + 112) = (uint16_t)c->r[9];
    c->r[10] = 0x08E70000u;
    c->r[9] = (uint32_t)S8(0x08E75910u + 114);
    int keep;
    if (c->r[9] == c->r[8]) {
        keep = 1;
    } else {
        c->r[6] = *B(c->r[6] + 8) & 0x80;
        keep = c->r[6] != 0;
    }
    if (keep) {
        c->r[6] = (uint32_t)S16(c->r[5] + 112);
        if ((int32_t)c->r[6] < 0) *H(c->r[5] + 112) = 0;
    }
    ARG(0) += c->r[7];
    *H(c->r[5] + 778) = (uint16_t)ARG(0);
    *H(c->r[5] + 782) = (uint16_t)c->r[7];
    c->r[6] = (uint32_t)S16(c->r[5] + 780);
    ARG(0) = (uint32_t)S16(c->r[5] + 778);
    c->r[6] = (int32_t)c->r[6] < (int32_t)ARG(0);
    if (c->r[6] != 0) *H(c->r[5] + 780) = (uint16_t)ARG(0);
}

/* (tail, a0 the other, a1 the fighter, a2 the pad, a3 the amount, t1 the kind): the stun meter add with
 * kind 2 too. */
SFA_FUNC(088729FC, stun_meter_add_k2) {
    c->r[8] = 2;
    stun_meter_at(c, c->r[9] == c->r[8]);
}

void f_08822EAC(Cpu *c); void f_088D3B88(Cpu *c); void f_089C47B0(Cpu *c);

/* Two copies: (fighter): faces +697, step 1, +235 set, 0x08863114; at +194 1 with pad +290 bit 2 a hop (step 2,
 * 0x0886CA2C (1), +96 0x36000 the facing way, +100 0x40000, +108 -0x6000, 0x1F); otherwise 0x0886CA2C
 * (+194) and 0x08861674 with +194 * 2 + 6, one on (with +373 or +386 not above 0) when the +194 half of
 * the table is under +508, else when +290 bit 1 is clear, and 0xA read as 0x22 for a negative +386. */
static void attack_or_hop_at(Cpu *c, uint32_t table, const uint32_t *b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 1;
    ARG(0) = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 235) = 1;
    *B(c->r[16] + 7) = 1;
    *B(c->r[16] + 11) = (uint8_t)ARG(0);
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = b[0]; f_08863114(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[5] = ARG(0);
    if (ARG(0) == c->r[17] && (*H(c->r[16] + 290) & 2)) {
        *B(c->r[16] + 7) = 2;
        ARG(0) = c->r[16]; c->r[5] = 1;
        c->r[31] = b[1]; f_0886CA2C(c);
        ARG(0) = 0x36000;
        c->r[5] = *B(c->r[16] + 11);
        *W(c->r[16] + 96) = ARG(0);
        if (c->r[5] == 0) *W(c->r[16] + 96) = 0 - *W(c->r[16] + 96);
        *W(c->r[16] + 100) = 0x40000;
        *W(c->r[16] + 108) = 0xFFFFA000u;
        ARG(0) = c->r[16]; c->r[5] = 0x1F;
        c->r[31] = b[2]; f_08861674(c);
        tail_s0_s1(c);
        return;
    }
    c->r[5] = ARG(0);
    ARG(0) = c->r[16]; c->r[31] = b[3]; f_0886CA2C(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[7] = (uint32_t)S8(c->r[16] + 373);
    c->r[6] = (ARG(0) << 1) + 6;
    c->r[5] = (uint32_t)S8(c->r[16] + 386);
    if (c->r[7] != 0 || !((int32_t)c->r[5] > 0)) {
        c->r[7] = table;
        ARG(0) = (int32_t)(uint32_t)S16(ARG(0) + ARG(0) + c->r[7]) < (int32_t)(uint32_t)S16(c->r[16] + 508);
        if (ARG(0) != 0) c->r[6] += 1;
    } else {
        ARG(0) = *H(c->r[16] + 290) & 1;
        if (ARG(0) == 0) c->r[6] += 1;
    }
    if ((int32_t)c->r[5] < 0) {
        ARG(0) = 0xA;
        if (c->r[6] == ARG(0)) c->r[6] = 0x22;
    }
    c->r[5] = c->r[6] & 0xFFFF;
    ARG(0) = c->r[16]; c->r[31] = b[4]; f_08861674(c);
    tail_s0_s1(c);
}

/* (fighter): the attack or hop with its halves at 0x08A49638. */
SFA_FUNC(088F6C80, attack_or_hop_9638) {
    static const uint32_t b[5] = { 0x088F6CB0u, 0x088F6CE0u, 0x088F6D1Cu, 0x088F6D2Cu, 0x088F6DACu };
    attack_or_hop_at(c, 0x08A49638u, b);
}

/* (fighter): the same with its halves at 0x08AA2A14. */
SFA_FUNC(089AA090, attack_or_hop_2a14) {
    static const uint32_t b[5] = { 0x089AA0C0u, 0x089AA0F0u, 0x089AA12Cu, 0x089AA13Cu, 0x089AA1BCu };
    attack_or_hop_at(c, 0x08AA2A14u, b);
}

/* (object, +88 the owner): moves (+16/+96/+104, +20/+100/+108) and counts +82 down in its low byte;
 * with bit 0x80 the high byte counts too, look 7, and once that runs out a fresh pass (+5 on, +82 marked
 * 0x7000) from (0x340, 0x90) going left (or from 0x170 turned round going right without +139) with the
 * owner's layer (-1), look +13 + 3, frame 0x14D and +148 3. */
SFA_FUNC(08900758, flyby_pass) {
    c->r[6] = *W(ARG(0) + 88);
    c->r[7] = *W(ARG(0) + 96);
    c->r[8] = *W(ARG(0) + 104);
    c->r[5] = *W(ARG(0) + 16) + c->r[7];
    c->r[9] = *W(ARG(0) + 20);
    *W(ARG(0) + 16) = c->r[5];
    c->r[5] = c->r[7] + c->r[8];
    c->r[7] = *W(ARG(0) + 100);
    c->r[8] = (uint32_t)S16(ARG(0) + 82);
    *W(ARG(0) + 96) = c->r[5];
    c->r[5] = *W(ARG(0) + 108);
    c->r[9] += c->r[7];
    c->r[8] -= 1;
    *W(ARG(0) + 20) = c->r[9];
    c->r[5] = c->r[7] + c->r[5];
    *H(ARG(0) + 82) = (uint16_t)c->r[8];
    *W(ARG(0) + 100) = c->r[5];
    c->r[5] = (uint32_t)S16(ARG(0) + 82);
    c->r[7] = c->r[5] & 0x80;
    c->r[5] &= 0xFF01;
    if (c->r[7] == 0) return;
    *H(ARG(0) + 82) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)S16(ARG(0) + 82);
    c->r[7] = 7;
    c->r[5] -= 0x100;
    *H(ARG(0) + 24) = 7;
    *H(ARG(0) + 82) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)S16(ARG(0) + 82);
    if ((int32_t)c->r[5] >= 0) return;
    c->r[7] = *B(ARG(0) + 5);
    *H(ARG(0) + 82) = (uint16_t)(c->r[5] & 0xFF);
    *B(ARG(0) + 5) = (uint8_t)(c->r[7] + 1);
    *H(ARG(0) + 82) = (uint16_t)((uint32_t)S16(ARG(0) + 82) | 0x7000);
    *H(ARG(0) + 18) = 0x340;
    *H(ARG(0) + 22) = 0x90;
    *W(ARG(0) + 96) = 0;
    *W(ARG(0) + 104) = 0xFFFFC000u;
    *W(ARG(0) + 100) = 0;
    *W(ARG(0) + 108) = 0xC00;
    if (S8(ARG(0) + 139) == 0) {
        *B(ARG(0) + 11) = (uint8_t)(*B(ARG(0) + 11) ^ 1);
        *H(ARG(0) + 18) = 0x170;
        *W(ARG(0) + 104) = 0x4000;
    }
    *B(ARG(0) + 12) = (uint8_t)((uint32_t)S8(c->r[6] + 12) - 1);
    *B(ARG(0) + 13) = (uint8_t)(*B(c->r[6] + 13) + 3);
    *H(ARG(0) + 24) = 3;
    *H(ARG(0) + 84) = 0x14D;
    *W(ARG(0) + 148) = 3;
    c->r[5] = 0x14D; c->r[6] = 3; c->r[7] = 0x170;
}

/* Two copies: (fighter): the round intro by +6: 0 faces +697 and starts 0; 1 moves on unless +28 of 0x092E1228,
 * with 0x08861848; 2 sets 120 at +82 and starts 0x28 (0x29 with +76 of 0x092E1228); 3 makes an object
 * (the given kind, type 5) for a +77 hit (cleared) and runs +82 down, its end setting the bit of +337 in +11 of
 * 0x092E1228, with 0x08861848. */
static void intro_spawn_at(Cpu *c, uint32_t kind, const uint32_t *b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 6);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = 1;
    if (ARG(0) == 0) {
        *B(c->r[16] + 6) = 1;
        *B(c->r[16] + 11) = (uint8_t)S8(c->r[16] + 697);
        ARG(0) = c->r[16]; c->r[5] = 0;
        c->r[31] = b[0]; f_0886163C(c);
    } else if (ARG(0) == c->r[17]) {
        c->r[5] = (uint32_t)S8(0x092E1228u + 28);
        ARG(0) += 1;
        if (c->r[5] == 0) *B(c->r[16] + 6) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; c->r[31] = b[1]; f_08861848(c);
    } else if (ARG(0) == 2) {
        *B(c->r[16] + 6) = 3;
        *H(c->r[16] + 82) = 0x78;
        c->r[5] = (uint32_t)S8(0x092E1228u + 76);
        c->r[5] = c->r[5] != 0 ? 0x29 : 0x28;
        ARG(0) = c->r[16]; c->r[31] = b[2]; f_0886163C(c);
    } else if (ARG(0) == 3) {
        if (S8(c->r[16] + 77) != 0) {
            *B(c->r[16] + 77) = 0;
            ARG(0) = kind; c->r[5] = 5;
            c->r[31] = b[3]; f_08822EAC(c);
            if (c->r[2] != 0) {
                *B(c->r[2] + 1) = 0;
                *W(c->r[2] + 88) = c->r[16];
            }
        }
        ARG(0) = (uint32_t)S16(c->r[16] + 82);
        if (ARG(0) != 0) {
            ARG(0) -= 1;
            *H(c->r[16] + 82) = (uint16_t)ARG(0);
            if ((int16_t)ARG(0) == 0) {
                c->r[5] = 0x092E1228u;
                ARG(0) = c->r[17] << ((uint32_t)S8(c->r[16] + 337) & 31);
                *B(c->r[5] + 11) = (uint8_t)((uint32_t)S8(c->r[5] + 11) | ARG(0));
            }
        }
        ARG(0) = c->r[16]; c->r[31] = b[4]; f_08861848(c);
    } else {
        c->r[5] = 3;
    }
    tail_s0_s1(c);
}

/* (fighter): the round intro making 0x3A objects. */
SFA_FUNC(0890D0EC, intro_phases_c) {
    static const uint32_t b[5] = { 0x0890D128u, 0x0890D158u, 0x0890D19Cu, 0x0890D1C8u, 0x0890D21Cu };
    intro_spawn_at(c, 0x3A, b);
}

/* (fighter): the same making 0x73 objects. */
SFA_FUNC(08956D28, intro_phases_d) {
    static const uint32_t b[5] = { 0x08956D64u, 0x08956D94u, 0x08956DD8u, 0x08956E04u, 0x08956E58u };
    intro_spawn_at(c, 0x73, b);
}

/* (object, +88 the owner and its +228 the fighter): on its first visit (+5) it follows the fighter
 * (place, facing) offset by the pair of 0x08AB17F0 for the fighter's +296 look (+10) and starts
 * 0x089C47B0 (8), once the fighter is in steps 0 or 1 (else it is hidden and moves on); afterwards
 * 0x088D3B88, hidden again and restarted when +75 goes negative. */
SFA_FUNC(089C460C, follow_fighter_look_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *W(c->r[16] + 88);
    c->r[7] = *B(c->r[16] + 5);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = *W(ARG(0) + 228);
    if (c->r[7] != 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x089C4718u; f_088D3B88(c);
        if (S8(c->r[16] + 75) < 0) {
            *B(c->r[16] + 5) = 0;
            *B(c->r[16] + 1) = 0;
        }
        frame_s0_out(c);
        return;
    }
    c->r[5] = (int32_t)*B(ARG(0) + 4) < 2;
    if (c->r[5] == 0) {
        *B(c->r[16] + 1) = 0;
        *B(c->r[16] + 4) = (uint8_t)(*B(c->r[16] + 4) + 1);
        frame_s0_out(c);
        return;
    }
    c->r[6] = (uint32_t)S8(*W(ARG(0) + 296) + 10);
    c->r[5] = c->r[7] + 1;
    if (c->r[6] == 0) { frame_s0_out(c); return; }
    *B(c->r[16] + 5) = (uint8_t)c->r[5];
    *B(c->r[16] + 1) = 1;
    *W(c->r[16] + 16) = *W(ARG(0) + 16);
    *W(c->r[16] + 20) = *W(ARG(0) + 20);
    *B(c->r[16] + 11) = *B(ARG(0) + 11);
    c->r[6] = (c->r[6] << 2) + 0x08AB17F0u;
    c->r[8] = *B(c->r[16] + 11);
    c->r[7] = (uint32_t)S16(c->r[16] + 18);
    c->r[5] = (uint32_t)S16(c->r[6]);
    ARG(0) = (uint32_t)S16(c->r[16] + 22);
    *H(c->r[16] + 18) = (uint16_t)(c->r[8] != 0 ? c->r[7] + c->r[5] : c->r[7] - c->r[5]);
    c->r[7] = ARG(0) + (uint32_t)S16(c->r[6] + 2);
    *H(c->r[16] + 22) = (uint16_t)c->r[7];
    ARG(0) = c->r[16]; c->r[5] = 8;
    c->r[31] = 0x089C4708u; f_089C47B0(c);
    frame_s0_out(c);
}

void f_08823338(Cpu *c); void f_08821A64(Cpu *c); void f_08821AA8(Cpu *c); void f_0882324C(Cpu *c);
void f_089E1618(Cpu *c);

/* (fighter): 0x08861848; a negative +77 is step 3 in the air (+96/+100 from the +194 rows of
 * 0x08A45558 / 0x08A45564, +104 -0x8000, +108 -0x6000); a +77 of 2 (cleared) a slide (+96 0x80000,
 * +104 -0x8000); without +77 a +237 hit (cleared) sets +573 from 0x08A45570 (by the 0x0886E294 pick
 * with +81, else +194), and the slide runs (+16 by +96 the facing way, slowed by +104 until it stops);
 * +543 2 throughout. */
SFA_FUNC(088F4470, slide_by_77_c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x088F4488u; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    c->r[17] = 2;
    if ((int32_t)ARG(0) < 0) {
        *B(c->r[16] + 543) = 2;
        *B(c->r[16] + 7) = 3;
        *W(c->r[16] + 104) = 0xFFFF8000u;
        *W(c->r[16] + 108) = 0xFFFFA000u;
        ARG(0) = (uint32_t)S8(c->r[16] + 194) << 2;
        *W(c->r[16] + 96) = *W(ARG(0) + 0x08A45558u);
        *W(c->r[16] + 100) = *W(ARG(0) + 0x08A45564u);
        tail_s0_s1(c);
        return;
    }
    if (ARG(0) == c->r[17]) {
        *B(c->r[16] + 77) = 0;
        *W(c->r[16] + 96) = 0x80000;
        *W(c->r[16] + 104) = 0xFFFF8000u;
        ARG(0) = (uint32_t)S8(c->r[16] + 77);
    }
    if (ARG(0) == 0) {
        if (S8(c->r[16] + 237) != 0) {
            *B(c->r[16] + 237) = 0;
            ARG(0) = c->r[16]; c->r[31] = 0x088F4524u; f_0886E294(c);
            c->r[5] = (uint32_t)S8(c->r[16] + 81);
            ARG(0) = c->r[5] != 0 ? c->r[2] : (uint32_t)S8(c->r[16] + 194);
            c->r[5] = 0x08A45570u;
            *B(c->r[16] + 573) = (uint8_t)S8(ARG(0) + c->r[5]);
        }
        c->r[6] = *B(c->r[16] + 11);
        c->r[5] = *W(c->r[16] + 96);
        ARG(0) = *W(c->r[16] + 16);
        *W(c->r[16] + 16) = c->r[6] != 0 ? ARG(0) + c->r[5] : ARG(0) - c->r[5];
        ARG(0) = c->r[5] + *W(c->r[16] + 104);
        *W(c->r[16] + 96) = ARG(0);
        if ((int32_t)ARG(0) < 0) {
            *W(c->r[16] + 104) = 0;
            *W(c->r[16] + 96) = 0;
        }
    }
    *B(c->r[16] + 543) = 2;
    tail_s0_s1(c);
}

/* (): the 0x9B title pieces (kinds 0..7, 9, 0xA, 0xD, 0xE, and two 0xC with +82 3 and 4), six 0x9B kind
 * 8 and six kind 0xB pieces (+82 the index) each with a 0x1B 0x08823338 part (kinds 2 and 3, +98 the
 * index), then 0x1B parts of kind 0, five of kind 1 (+98 the index) and kind 4. */
SFA_FUNC(088D4DE8, title_pieces_spawn) {
    static const uint8_t kinds[14] = { 0, 1, 2, 3, 4, 5, 6, 7, 9, 0xA, 0xD, 0xE, 0xC, 0xC };
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    for (int k = 0; k < 14; k++) {
        ARG(0) = 0x9B; c->r[5] = kinds[k];
        c->r[31] = k < 13 ? 0x088D4E00u + 12 * (uint32_t)k : 0x088D4EA4u; f_08822EAC(c);
        if (k == 12) { ARG(0) = 3; *H(c->r[2] + 82) = 3; }
        if (k == 13) { ARG(0) = 4; *H(c->r[2] + 82) = 4; }
    }
    for (int pass = 0; pass < 2; pass++) {
        for (c->r[16] = 0; (int32_t)c->r[16] < 6; ) {
            ARG(0) = 0x9B; c->r[5] = pass == 0 ? 8 : 0xB;
            c->r[31] = pass == 0 ? 0x088D4EBCu : 0x088D4EF0u; f_08822EAC(c);
            *H(c->r[2] + 82) = (uint16_t)c->r[16];
            ARG(0) = 0x1B; c->r[5] = pass == 0 ? 2 : 3;
            c->r[31] = pass == 0 ? 0x088D4ECCu : 0x088D4F00u; f_08823338(c);
            *H(c->r[2] + 98) = (uint16_t)c->r[16];
            c->r[16] += 1;
            ARG(0) = 0x9B;
        }
    }
    ARG(0) = 0x1B; c->r[5] = 0;
    c->r[31] = 0x088D4F20u; f_08823338(c);
    for (c->r[16] = 0; (int32_t)c->r[16] < 5; ) {
        ARG(0) = 0x1B; c->r[5] = 1;
        c->r[31] = 0x088D4F30u; f_08823338(c);
        *H(c->r[2] + 98) = (uint16_t)c->r[16];
        c->r[16] += 1;
    }
    ARG(0) = 0x1B; c->r[5] = 4;
    c->r[31] = 0x088D4F50u; f_08823338(c);
    frame_s0_out(c);
}

/* (spark, +88 the owner): first shown at the owner (place, layer) and started by 0x08821A64 with the
 * owner's +416 table entry for +78; then (unless +42 of 0x092E1228 ends it) it slides (+16 by +96,
 * slowed by +104 to a stop), blinking with +59 of 0x08E75910 + its +3, with 0x08821AA8; at the end it
 * clears the owner's +48 / +52 (by +3) if that is it and 0x0882324C. */
SFA_FUNC(0891D680, slide_spark_steps) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 4);
    *W(c->r[29] + 16) = c->r[31];
    c->r[6] = 1;
    if (c->r[5] == 0) {
        *B(ARG(0) + 4) = 1;
        c->r[5] = *W(ARG(0) + 88);
        *B(ARG(0) + 1) = 1;
        *H(ARG(0) + 18) = (uint16_t)S16(c->r[5] + 18);
        *H(ARG(0) + 22) = (uint16_t)S16(c->r[5] + 22);
        c->r[7] = (uint32_t)S8(ARG(0) + 78);
        *H(ARG(0) + 24) = *H(c->r[5] + 24);
        c->r[6] = c->r[7] << 2;
        c->r[5] = *W(*W(*W(c->r[5] + 416)) + c->r[6]);
        c->r[31] = 0x0891D6DCu; f_08821A64(c);
    } else if (c->r[5] == c->r[6]) {
        c->r[6] = 2;
        if (S8(0x092E1228u + 42) != 0) {
            c->r[5] = 2;
            *B(ARG(0) + 4) = 2;
        } else {
            c->r[6] = *W(ARG(0) + 96);
            c->r[7] = *W(ARG(0) + 104);
            *W(ARG(0) + 16) += c->r[6];
            c->r[5] = c->r[6] + c->r[7];
            *W(ARG(0) + 96) = c->r[5];
            if (c->r[5] == 0) {
                *W(ARG(0) + 104) = 0;
                *W(ARG(0) + 96) = 0;
            }
            *B(ARG(0) + 1) = 1;
            c->r[6] = *B(ARG(0) + 3);
            c->r[5] = ((uint32_t)S8(0x08E75910u + 59) + c->r[6]) & 1;
            if (c->r[5] == 0) *B(ARG(0) + 1) = 0;
            c->r[31] = 0x0891D75Cu; f_08821AA8(c);
        }
    } else if (c->r[5] == 2) {
        c->r[6] = *B(ARG(0) + 3);
        c->r[5] = *W(ARG(0) + 88);
        uint32_t slot = c->r[6] != 0 ? 52 : 48;
        c->r[6] = *W(c->r[5] + slot);
        if (c->r[6] == ARG(0)) *W(c->r[5] + slot) = 0;
        c->r[31] = 0x0891D7B8u; f_0882324C(c);
    }
    frame_out(c);
}

/* (path, a1, flags; f12 the scale): flag bit 1 walks the path's points (+0 the halves, +4 the words,
 * +12 the count) in pairs through 0x089E1618 (pairs of 2 on the stack, the f12 scale each time), else
 * 0x089E1618 on the path itself (f20 and s0..s6 and ra kept at +48, 0x60 frame). */
SFA_FUNC(089E12F0, path_segments) {
    c->r[29] -= 0x60;
    *W(c->r[29] + 52) = c->r[16];
    *W(c->r[29] + 60) = c->r[18];
    c->r[18] = c->r[29] + 0x20;
    c->r[16] = ARG(0);
    ARG(0) = c->r[29] + 0x28;
    *W(c->r[29] + 16) = c->r[18];
    *W(c->r[29] + 20) = ARG(0);
    c->r[7] = 2;
    *W(c->r[29] + 24) = 0;
    *W(c->r[29] + 28) = 2;
    *W(c->r[29] + 48) = c->f[20];
    c->f[20] = c->f[12];
    c->r[7] = c->r[6] & 1;
    *W(c->r[29] + 56) = c->r[17];
    *W(c->r[29] + 64) = c->r[19];
    *W(c->r[29] + 68) = c->r[20];
    *W(c->r[29] + 72) = c->r[21];
    *W(c->r[29] + 76) = c->r[22];
    *W(c->r[29] + 80) = c->r[31];
    c->r[17] = c->r[6];
    if (c->r[7] == 0) {
        ARG(0) = c->r[16];
        c->f[12] = c->f[20];
        c->r[6] = c->r[17];
        c->r[31] = 0x089E13F0u; f_089E1618(c);
    } else {
        c->r[5] = *W(c->r[16]);
        c->r[6] = (uint32_t)S16(c->r[5]);
        c->r[5] = (uint32_t)S16(c->r[5] + 2);
        *H(c->r[18]) = (uint16_t)c->r[6];
        *H(c->r[18] + 2) = (uint16_t)c->r[5];
        c->r[5] = *W(*W(c->r[16] + 4));
        c->r[18] = 1;
        *W(ARG(0)) = c->r[5];
        c->r[19] = c->r[29] + 0x24;
        if (c->r[18] < *W(c->r[16] + 12)) {
            c->r[21] = c->r[29] + 0x2C;
            c->r[22] = c->r[29] + 0x10;
            c->r[20] = 4;
            do {
                ARG(0) = *W(c->r[16]) + c->r[20];
                c->f[12] = c->f[20];
                c->r[5] = (uint32_t)S16(ARG(0));
                ARG(0) = (uint32_t)S16(ARG(0) + 2);
                *H(c->r[19]) = (uint16_t)c->r[5];
                *H(c->r[19] + 2) = (uint16_t)ARG(0);
                c->r[5] = *W(c->r[16] + 4) + c->r[20];
                c->r[6] = *W(c->r[5]);
                *W(c->r[21]) = c->r[6];
                ARG(0) = c->r[22]; c->r[5] = 2; c->r[6] = c->r[17];
                c->r[31] = 0x089E13C4u; f_089E1618(c);
                c->r[18] += 1;
                c->r[20] += 4;
            } while (c->r[18] < *W(c->r[16] + 12));
        }
    }
    c->f[20] = *W(c->r[29] + 48);
    c->r[16] = *W(c->r[29] + 52);
    c->r[17] = *W(c->r[29] + 56);
    c->r[18] = *W(c->r[29] + 60);
    c->r[19] = *W(c->r[29] + 64);
    c->r[20] = *W(c->r[29] + 68);
    c->r[21] = *W(c->r[29] + 72);
    c->r[22] = *W(c->r[29] + 76);
    c->r[31] = *W(c->r[29] + 80);
    c->r[29] += 0x60;
}

void f_0886A6D4(Cpu *c); void f_08821044(Cpu *c); void f_088215C4(Cpu *c);

/* a * b into lo/hi, the low word back. */
static uint32_t mul_lo(Cpu *c, uint32_t a, uint32_t b) {
    int64_t m = (int64_t)(int32_t)a * (int32_t)b;
    c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
    return c->lo;
}

/* (-, object, player, out): a 5-byte score record: +1 a roll & 31 of the object's (+20) 32-byte row of
 * 0x08A0EF60, +0 that plus the 0x08A0F020 bonus for its 0x08A0F124 row + +9, +5 3 (or the player's
 * +248 without +13), +1 then from 0x08A0F13F by +5 & 15, +2 from 0x08A0F14F by the player's +357 (up to
 * 15), and the sum of +0..+2 into +3 (high) and +4 (low) (s0..s3 and ra kept at +0, 0x20 frame). */
SFA_FUNC(0882BD74, score_record) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 8) = c->r[18];
    c->r[18] = c->r[5];
    ARG(0) = (uint32_t)S16(c->r[18] + 20) + 0x08A0EF44u;
    *W(c->r[29]) = c->r[16];
    *W(c->r[29] + 4) = c->r[17];
    ARG(0) = (uint32_t)S8(ARG(0));
    c->r[16] = c->r[7];
    c->r[17] = c->r[6];
    *W(c->r[29] + 12) = c->r[19];
    *W(c->r[29] + 16) = c->r[31];
    c->r[19] = ARG(0) << 5;
    c->r[31] = 0x0882BDB4u; f_08821368(c);
    *B(c->r[16] + 1) = (uint8_t)S8(c->r[19] + (c->r[2] & 0x1F) + 0x08A0EF60u);
    ARG(0) = *B((uint32_t)S16(c->r[18] + 20) + 0x08A0F124u) + (uint32_t)S8(c->r[18] + 9);
    c->r[6] = *B(c->r[16] + 1);
    c->r[5] = c->r[6] + (uint32_t)S8(ARG(0) + 0x08A0F020u);
    *B(c->r[16]) = (uint8_t)c->r[5];
    c->r[5] = (uint32_t)S8(c->r[18] + 13);
    ARG(0) = c->r[5] != 0 ? 3 : ((uint32_t)S8(c->r[17] + 248) & 0xFF);
    *B(c->r[16] + 5) = (uint8_t)ARG(0);
    *B(c->r[16] + 1) = (uint8_t)S8((*B(c->r[16] + 5) & 0xF) + 0x08A0F13Fu);
    c->r[17] = (uint32_t)S8(c->r[17] + 357);
    if (!((int32_t)c->r[17] < 15)) c->r[17] = 0xF;
    *B(c->r[16] + 2) = (uint8_t)S8(c->r[17] + 0x08A0F14Fu);
    ARG(0) = *B(c->r[16]) + *B(c->r[16] + 1) + *B(c->r[16] + 2);
    c->r[6] = *B(c->r[16] + 2);
    c->r[5] = (uint32_t)((int32_t)ARG(0) >> 8);
    ARG(0) &= 0xFF;
    *B(c->r[16] + 3) = (uint8_t)c->r[5];
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    c->r[16] = *W(c->r[29]);
    c->r[17] = *W(c->r[29] + 4);
    c->r[18] = *W(c->r[29] + 8);
    c->r[19] = *W(c->r[29] + 12);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (player): its stored block (slot +5 of 0x08A12388 in 0x09517E38) copied into the live 0x354-byte
 * block of the other side (0x09358528 / 0x0935887C by bit 1 of +53 of 0x08E75910), which the side's
 * block (0x092E3EA0 / 0x092E4338) points at (+784) and takes its pick from (+338, +386, +352, +376,
 * +448, +450); +57 of 0x08E75910 from +53, and +858 and six words at +868 of 0x09517A78 from it. */
SFA_FUNC(0883D80C, load_player_block) {
    c->r[9] = 0x08E75910u;
    c->r[6] = (uint32_t)S8(c->r[9] + 53) & 1;
    c->r[7] = 0x09358410u;
    c->r[5] = 0x09517A78u;
    c->r[8] = c->r[6] != 0 ? 0 : 1;
    ARG(0) = (uint32_t)S8(((uint32_t)S8(ARG(0) + 5) << 2) + 0x08A12388u);
    c->r[2] = mul_lo(c, ARG(0), 0x354);
    c->r[6] = 0x354;
    c->r[10] = c->r[7] + 0x118;
    c->r[11] = c->r[2] + 0x09517E38u;
    c->r[8] = mul_lo(c, c->r[8], 0x354);
    c->r[6] = c->r[8] + c->r[10];
    c->r[10] = c->r[6];
    for (ARG(0) = 0; ARG(0) < 0x354u; ARG(0)++) {
        c->r[2] = (uint32_t)S8(c->r[11]);
        *B(c->r[10]) = (uint8_t)c->r[2];
        c->r[11] += 1;
        c->r[10] += 1;
    }
    ARG(0) = (S8(c->r[9] + 53) & 1) ? 0x092E3EA0u : 0x092E4338u;
    *W(ARG(0) + 784) = c->r[6];
    c->r[6] = c->r[8] + c->r[7];
    *B(ARG(0) + 338) = (uint8_t)S8(c->r[6] + 281);
    *B(ARG(0) + 386) = (uint8_t)S8(c->r[6] + 282);
    *W(ARG(0) + 352) = *W(c->r[6] + 288);
    c->r[11] = (uint32_t)S8(ARG(0) + 338);
    c->r[10] = (uint32_t)S8(c->r[6] + 283);
    c->r[2] = (uint32_t)S8(ARG(0) + 386);
    *B(ARG(0) + 376) = (uint8_t)c->r[10];
    *B(ARG(0) + 448) = (uint8_t)c->r[11];
    *B(ARG(0) + 450) = (uint8_t)c->r[2];
    ARG(0) = (uint32_t)S8(c->r[9] + 53);
    c->r[6] = (uint32_t)S8(c->r[6] + 317);
    *B(c->r[9] + 57) = (uint8_t)ARG(0);
    *B(c->r[5] + 858) = (uint8_t)c->r[6];
    c->r[9] = c->r[8] + c->r[7];
    for (ARG(0) = 0; (int32_t)ARG(0) < 6; ARG(0)++) {
        c->r[6] = *W(c->r[9] + 340);
        *W(c->r[5] + 868) = c->r[6];
        c->r[9] += 4;
        c->r[5] += 4;
    }
    c->r[6] = 0;
}

/* (window): the next step (+128), set up shown on layer 7 at (0x10, or 0x140 with +92 and +104 -1)
 * size 0x180 by 0x50, its first bounce (+112 from 0x08A25B88, +108 from 0x08A25B80, +141 on) and the
 * colours of palette entry +2 (0x1E) of 0x092DF980 split into its rows. */
SFA_FUNC(08888140, bounce_window_setup) {
    *B(ARG(0) + 128) = (uint8_t)(*B(ARG(0) + 128) + 1);
    *B(ARG(0) + 56) = 7;
    *B(ARG(0)) = 0;
    *B(ARG(0) + 3) = 0;
    *B(ARG(0) + 93) = 1;
    *B(ARG(0) + 55) = 7;
    *B(ARG(0) + 90) = 1;
    *B(ARG(0) + 140) = 1;
    *H(ARG(0) + 6) = 0;
    if (*B(ARG(0) + 92) != 0) {
        *H(ARG(0) + 10) = 0x140;
        *W(ARG(0) + 104) = 0xFFFFFFFFu;
    } else {
        *H(ARG(0) + 10) = 0x10;
        *W(ARG(0) + 104) = 0;
    }
    *B(ARG(0) + 141) = 0;
    c->r[5] = (uint32_t)S8(*B(ARG(0) + 141) + 0x08A25B88u);
    c->r[6] = ARG(0) + 1;
    c->r[7] = *B(c->r[6] + 140);
    *W(ARG(0) + 112) = c->r[5];
    c->r[5] = c->r[7] + c->r[7];
    *B(c->r[6] + 140) = (uint8_t)(c->r[7] + 1);
    c->r[5] = (uint32_t)S16(c->r[5] + 0x08A25B80u);
    *B(ARG(0) + 2) = 0x1E;
    *W(ARG(0) + 108) = c->r[5];
    *H(ARG(0) + 12) = 0;
    *H(ARG(0) + 24) = 0;
    *H(ARG(0) + 14) = 0x180;
    *H(ARG(0) + 26) = 0x50;
    c->r[5] = *H(((uint32_t)*B(ARG(0) + 2) << 5) + 0x092DF980u + 30);
    c->r[6] = (uint32_t)((int32_t)(c->r[5] & 0x7C00) >> 7);
    c->r[7] = (uint32_t)((int32_t)(c->r[5] & 0x3E0) >> 2);
    c->r[5] = (c->r[5] & 0x1F) << 3;
    for (int k = 0; k < 4; k++) {
        *B(ARG(0) + 36 + k) = (uint8_t)c->r[6];
        *B(ARG(0) + 42 + k) = (uint8_t)c->r[7];
        *B(ARG(0) + 48 + k) = (uint8_t)c->r[5];
    }
}

/* (fighter): 0x08861848 until +75 goes negative; then 0x0886A6D4 with 4 (1 at +194 0): when it fails
 * the next step with 1; otherwise step 3, 0x0886CA2C (3), the facing set (towards the 0x08821330
 * partner past 0xC0 with +373, else from the +362 pad bit 2) and turned round with 4, or with +193 6. */
SFA_FUNC(0893FE2C, start_turn_by_194) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] >= 0) {
        c->r[31] = 0x0893FF78u; f_08861848(c);
        frame_s0_out(c);
        return;
    }
    c->r[5] = S8(c->r[16] + 194) == 0 ? 1 : 4;
    ARG(0) = c->r[16]; c->r[31] = 0x0893FE60u; f_0886A6D4(c);
    if (c->r[2] == 0) {
        c->r[5] = *B(c->r[16] + 7) + 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        ARG(0) = c->r[16]; c->r[5] = 1;
        c->r[31] = 0x0893FF68u; f_088616EC(c);
        frame_s0_out(c);
        return;
    }
    *B(c->r[16] + 7) = 3;
    ARG(0) = c->r[16]; c->r[5] = 3;
    c->r[31] = 0x0893FE78u; f_0886CA2C(c);
    int by_partner = S8(c->r[16] + 373) != 0;
    if (by_partner) {
        ARG(0) = c->r[16]; c->r[31] = 0x0893FE8Cu; f_08821330(c);
        *B(c->r[16] + 11) = 0;
        ARG(0) = ((uint32_t)S16(c->r[2] + 18) + 0xC0) & 0xFFFF;
        c->r[5] = (uint32_t)S16(c->r[16] + 18) & 0xFFFF;
        c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
        if (c->r[5] != 0) *B(c->r[16] + 11) = (uint8_t)(*B(c->r[16] + 11) + 1);
    } else {
        ARG(0) = *H(c->r[16] + 362);
        if (ARG(0) & 3) {
            *B(c->r[16] + 11) = 0;
            if (ARG(0) & 2) *B(c->r[16] + 11) = (uint8_t)(*B(c->r[16] + 11) + 1);
        }
    }
    c->r[5] = (uint32_t)S8(c->r[16] + 193);
    ARG(0) = c->r[16];
    if (c->r[5] == 0) {
        c->r[5] = *B(c->r[16] + 11) ^ 1;
        *B(c->r[16] + 11) = (uint8_t)c->r[5];
        c->r[5] = 4;
        c->r[31] = by_partner ? 0x0893FEDCu : 0x0893FF38u; f_088616EC(c);
    } else {
        c->r[5] = 6;
        c->r[31] = by_partner ? 0x0893FEECu : 0x0893FF48u; f_088616EC(c);
    }
    frame_s0_out(c);
}

/* (object, count): until the count's +2 reaches its +119 step 2 at +4; once (+5) past its +120 four
 * 0x49 objects of kind 0x28 (+88 the object, +86 5, look from +24, +118/+119, +120 the index / 2, +12
 * -1, +128 the count's +276 halves, +13 from +138, +116 from +137, facing); then 0x08821044, 0x08821AA8
 * and 0x088215C4 (s0..s4 and ra kept at +16, 0x30 frame). */
SFA_FUNC(089D74B8, spawn_four_49) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[6] = (uint32_t)(int32_t)(int16_t)(*B(c->r[16] + 119) & 0xFF);
    ARG(0) = (uint32_t)S16(c->r[5] + 2);
    c->r[6] = (int32_t)ARG(0) < (int32_t)c->r[6];
    for (int k = 1; k < 5; k++) *W(c->r[29] + 16 + 4 * k) = c->r[16 + k];
    *W(c->r[29] + 36) = c->r[31];
    if (c->r[6] == 0) {
        ARG(0) = 2;
        *B(c->r[16] + 4) = 2;
    } else {
        c->r[20] = *B(c->r[16] + 5);
        if (c->r[20] == 0) {
            c->r[6] = (uint32_t)(int32_t)(int16_t)(*B(c->r[16] + 120) & 0xFF);
            int early = (int32_t)ARG(0) < (int32_t)c->r[6];
            ARG(0) = c->r[20] + 1;
            if (!early) {
                *B(c->r[16] + 5) = (uint8_t)ARG(0);
                c->r[20] = *W(c->r[5] + 276);
                c->r[19] = 0;
                c->r[18] = 5;
                c->r[17] = 0xFFFFFFFFu;
                do {
                    ARG(0) = 0x49; c->r[5] = 0x28;
                    c->r[31] = 0x089D7540u; f_08822EAC(c);
                    ARG(0) = c->r[2];
                    if (ARG(0) != 0) {
                        *W(ARG(0) + 88) = c->r[16];
                        *H(ARG(0) + 86) = (uint16_t)c->r[18];
                        c->r[5] = *H(c->r[16] + 24);
                        *B(ARG(0) + 9) = 0;
                        *H(ARG(0) + 24) = (uint16_t)c->r[5];
                        *B(ARG(0) + 118) = *B(c->r[16] + 118);
                        c->r[6] = (uint32_t)((int32_t)c->r[19] >> 1);
                        *B(ARG(0) + 120) = (uint8_t)c->r[6];
                        *B(ARG(0) + 119) = *B(c->r[16] + 119);
                        *B(ARG(0) + 12) = (uint8_t)c->r[17];
                        *W(ARG(0) + 128) = c->r[20];
                        *B(ARG(0) + 13) = (uint8_t)S8(c->r[16] + 138);
                        *W(ARG(0) + 148) = 0;
                        *B(ARG(0) + 116) = (uint8_t)S8(c->r[16] + 137);
                        c->r[5] = *B(c->r[16] + 11);
                        *B(ARG(0) + 11) = (uint8_t)c->r[5];
                    }
                    c->r[19] += 1;
                    c->r[20] += 2;
                } while ((int32_t)c->r[19] < 4);
            }
        }
        ARG(0) = c->r[16]; c->r[31] = 0x089D75B4u; f_08821044(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089D75BCu; f_08821AA8(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089D75C4u; f_088215C4(c);
    }
    for (int k = 0; k < 5; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}

/* (owner, row, look): a 0x4D object of kind 3 (+119 from the owner, +12 1, +13 the look & 31, +116 from
 * the row's +20) for the 32-byte row of +300 of 0x09358BE0, placed at the owner plus the row's offsets
 * (+2/+0) and random spreads (+6/+4, rolled by 0x08821368), facing back from the row's +11, +86 5,
 * +148 from the owner (s0..s3 and ra kept at +16, 0x30 frame). */
SFA_FUNC(089D9864, spawn_4d_by_row) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[18];
    c->r[17] = c->r[5] & 0xFF;
    c->r[18] = c->r[6] & 0xFF;
    *W(c->r[29] + 28) = c->r[19];
    *W(c->r[29] + 32) = c->r[31];
    ARG(0) = 0x4D; c->r[5] = 3;
    c->r[31] = 0x089D9894u; f_08822EAC(c);
    c->r[19] = c->r[2];
    if (c->r[19] != 0) {
        *B(c->r[19] + 119) = *B(c->r[16] + 119);
        c->r[5] = 1;
        *B(c->r[19] + 12) = 1;
        *B(c->r[19] + 13) = (uint8_t)(c->r[18] & 0x1F);
        c->r[18] = *W(0x09358BE0u + 300) + (c->r[17] << 5);
        ARG(0) = *B(c->r[18] + 20);
        *B(c->r[19] + 116) = (uint8_t)ARG(0);
        c->r[31] = 0x089D98D8u; f_08821368(c);
        ARG(0) = (uint32_t)S16(c->r[18] + 6);
        c->r[6] = (uint32_t)S16(c->r[18] + 2);
        c->r[5] = c->r[2] & ARG(0);
        ARG(0) = c->r[5] - (uint32_t)((int32_t)ARG(0) >> 1) + c->r[6];
        c->r[17] = (uint32_t)(int32_t)(int16_t)ARG(0);
        c->r[31] = 0x089D98FCu; f_08821368(c);
        ARG(0) = (uint32_t)S16(c->r[18] + 4);
        c->r[5] = (uint32_t)S16(c->r[18]);
        c->r[6] = c->r[2] & ARG(0);
        ARG(0) = c->r[6] - (uint32_t)((int32_t)ARG(0) >> 1);
        c->r[6] = *B(c->r[16] + 11);
        ARG(0) += c->r[5];
        c->r[5] = (uint32_t)(int32_t)(int16_t)ARG(0);
        *B(c->r[19] + 11) = (uint8_t)(c->r[6] & 1);
        c->r[6] = *B(c->r[19] + 11);
        ARG(0) = (uint32_t)S16(c->r[16] + 18);
        *H(c->r[19] + 18) = (uint16_t)(c->r[6] != 0 ? ARG(0) - c->r[5] : ARG(0) + c->r[5]);
        c->r[17] = (uint32_t)S16(c->r[16] + 22) + c->r[17];
        *H(c->r[19] + 22) = (uint16_t)c->r[17];
        *B(c->r[19] + 11) = (uint8_t)(*B(c->r[18] + 11) ^ 1);
        c->r[5] = 5;
        *H(c->r[19] + 86) = 5;
        *W(c->r[19] + 148) = *W(c->r[16] + 148);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[19] = *W(c->r[29] + 28);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

void f_0880A6CC(Cpu *c); void f_0889DB8C(Cpu *c); void f_0886B68C(Cpu *c); void f_0886E3CC(Cpu *c);
void f_0887DD30(Cpu *c); void f_0886B144(Cpu *c); void f_0887335C(Cpu *c); void f_0886E17C(Cpu *c);
void f_0886D678(Cpu *c); void f_089CEF04(Cpu *c);

/* (window): the five option texts (0x089FEF98, 0x089FEFA4, 0x089FEFC0, 0x089FEFB0, 0x089FEFB8), +10 the
 * cursor row from 0x08A26B70 by +8 of 0x08E75910, and its green (+42) pulsing between 8 and 0x80 by 4
 * (+131 the direction) into +43..+45 (s0 and ra kept at +32, 0x30 frame). */
SFA_FUNC(0888AED4, options_texts_pulse) {
    static const uint32_t txt[5] = { 0x089FEF98u, 0x089FEFA4u, 0x089FEFC0u, 0x089FEFB0u, 0x089FEFB8u };
    static const uint8_t x[5] = { 0x78, 0x78, 0x80, 0xA0, 0xA0 }, y[5] = { 0x14, 0x44, 0x64, 0x84, 0xA4 };
    static const uint8_t col[5] = { 3, 9, 9, 9, 9 };
    static const uint32_t ra[5] = { 0x0888AF00u, 0x0888AF1Cu, 0x0888AF38u, 0x0888AF54u, 0x0888AF70u };
    c->r[29] -= 0x30;
    *W(c->r[29] + 32) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 36) = c->r[31];
    for (int k = 0; k < 5; k++) {
        ARG(0) = txt[k]; c->r[5] = 2; c->r[6] = x[k]; c->r[7] = y[k]; c->r[8] = col[k];
        c->r[31] = ra[k]; f_0880A6CC(c);
    }
    ARG(0) = (uint32_t)S16(*H(0x08E75910u + 8) * 2 + 0x08A26B70u);
    c->r[5] = *B(c->r[16] + 131);
    *H(c->r[16] + 10) = (uint16_t)ARG(0);
    ARG(0) = *B(c->r[16] + 42);
    if (c->r[5] != 0) {
        ARG(0) -= 4;
        c->r[6] = (int32_t)ARG(0) < 8;
        if (c->r[6] == 0) *B(c->r[16] + 42) = (uint8_t)ARG(0);
        else { *B(c->r[16] + 131) = (uint8_t)(c->r[5] ^ 1); c->r[5] = 8; *B(c->r[16] + 42) = 8; }
    } else {
        ARG(0) += 4;
        c->r[6] = (int32_t)ARG(0) < 129;
        if (c->r[6] != 0) *B(c->r[16] + 42) = (uint8_t)ARG(0);
        else { *B(c->r[16] + 131) = (uint8_t)(c->r[5] ^ 1); c->r[5] = 0x80; *B(c->r[16] + 42) = 0x80; }
    }
    ARG(0) = *B(c->r[16] + 42);
    *B(c->r[16] + 45) = (uint8_t)ARG(0);
    *B(c->r[16] + 44) = (uint8_t)ARG(0);
    *B(c->r[16] + 43) = (uint8_t)ARG(0);
    c->r[16] = *W(c->r[29] + 32);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}

/* (digit, +88 its owner): 0x0889DB8C (0, 0x12, 0), the next step, +148 1; the owner's count (+426 &
 * 0xFF) of 2 or more set as one digit (0x08A2AC10.. with a blank) or two (0x08A2AC24 tens, 0x08A2AC38
 * ones) into the halves at 0x08A297C6 / 0x08A297DE and 0x08A297CC / 0x08A297E4, with the 0x08A29870
 * frame for 2 or 3 digits by 0x0882196C; then +22 lifted by +77 and +100 0x10000. */
SFA_FUNC(0889D4A0, count_digits_setup) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = 0; c->r[6] = 0x12;
    *W(c->r[29] + 20) = c->r[31];
    c->r[7] = 0;
    c->r[31] = 0x0889D4C0u; f_0889DB8C(c);
    *B(c->r[16] + 4) = (uint8_t)(*B(c->r[16] + 4) + 1);
    c->r[5] = 1;
    *W(c->r[16] + 148) = 1;
    ARG(0) = (uint32_t)S16(*W(c->r[16] + 88) + 426) & 0xFF;
    c->r[6] = (int32_t)ARG(0) < 2;
    c->r[5] = 2;
    if (c->r[6] == 0) {
        c->r[8] = 0xA;
        DIV(c, ARG(0), c->r[8]);
        c->r[6] = 0x08A30000u;
        c->r[10] = 0x08A297C2u;
        c->r[9] = c->r[10] + 0x18;
        c->r[5] = 3;
        c->r[7] = c->r[9] + 6;
        c->r[11] = c->lo;
        c->r[6] = c->r[10] + 6;
        if (c->r[11] == 0) {
            ARG(0) = *H(ARG(0) + ARG(0) + 0x08A2AC14u - 4);
            c->r[8] = 0x4000;
            *H(c->r[9] + 4) = (uint16_t)ARG(0);
            *H(c->r[10] + 4) = (uint16_t)ARG(0);
            *H(c->r[7] + 4) = 0x4000;
            *H(c->r[6] + 4) = 0x4000;
        } else {
            DIV(c, ARG(0), c->r[8]);
            c->r[11] = 0x08A2AC24u;
            c->r[2] = 0x08A2AC38u;
            c->r[3] = c->lo;
            DIV(c, ARG(0), c->r[8]);
            ARG(0) = *H(c->r[3] + c->r[3] + c->r[11]);
            *H(c->r[9] + 4) = (uint16_t)ARG(0);
            *H(c->r[10] + 4) = (uint16_t)ARG(0);
            ARG(0) = *H(c->hi + c->hi + c->r[2]);
            *H(c->r[7] + 4) = (uint16_t)ARG(0);
            *H(c->r[6] + 4) = (uint16_t)ARG(0);
        }
    }
    c->r[5] = *W((c->r[5] << 2) + 0x08A29870u);
    ARG(0) = c->r[16]; c->r[31] = 0x0889D5B0u; f_0882196C(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77) & 0xFF;
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    *H(c->r[16] + 22) = (uint16_t)(c->r[5] - ARG(0));
    *W(c->r[16] + 100) = 0x10000;
    frame_s0_out(c);
}

/* (fighter): 0x08861848; at a +77 hit the next step and a 0x08822D2C child of kind 3 (1) copied from it
 * (+122, +121, +81, the hit into +132, +194 into +346, +255 6, +347 1, +14, facing, +12, +13, +38, the
 * place, +112 0, +260 from 0x08A4BB44, +311 2, +312 8, +86 from +337, +164), linked (+228/+88), with
 * +82 0x200 on and +536 on. */
SFA_FUNC(088FE874, spawn_child_3) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x088FE888u; f_08861848(c);
    if (S8(c->r[16] + 77) != 0) {
        *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
        ARG(0) = c->r[16]; c->r[5] = 3; c->r[6] = 1;
        c->r[31] = 0x088FE8B0u; f_08822D2C(c);
        ARG(0) = c->r[2];
        if (ARG(0) != 0) {
            uint32_t o = ARG(0), s = c->r[16];
            *B(o + 122) = (uint8_t)S8(s + 122);
            *B(o + 121) = (uint8_t)S8(s + 121);
            *B(o + 81) = (uint8_t)S8(s + 81);
            *H(o + 132) = (uint16_t)S8(s + 77);
            *B(o + 346) = (uint8_t)S8(s + 194);
            *B(o + 255) = 6;
            *B(o + 347) = 1;
            *B(o + 14) = *B(s + 14);
            *B(o + 11) = *B(s + 11);
            *B(o + 12) = (uint8_t)S8(s + 12);
            *B(o + 13) = *B(s + 13);
            *H(o + 38) = (uint16_t)S16(s + 38);
            *H(o + 18) = (uint16_t)S16(s + 18);
            *H(o + 112) = 0;
            *H(o + 22) = (uint16_t)S16(s + 22);
            *W(s + 228) = o;
            *W(o + 88) = s;
            *H(s + 82) = (uint16_t)((uint32_t)S16(s + 82) + 0x200);
            *B(s + 536) = (uint8_t)(*B(s + 536) + 1);
            *B(o + 311) = 2;
            *B(o + 312) = 8;
            *B(o + 260) = *B((uint32_t)S8(s + 194) + 0x08A4BB44u);
            *H(o + 86) = (uint16_t)S8(s + 337);
            c->r[5] = *W(s + 164);
            *W(o + 164) = c->r[5];
            c->r[6] = 0x08A4BB44u;
        }
    }
    frame_s0_out(c);
}

/* (fighter): the partner block picked by +594's lowest bit (0x092E3EA0 / 0x092E4338 / 0x092E47D0 /
 * 0x092E4C68) kept at +92; it slides (+16 by +96 the facing way, slowed by +104 to a stop); a negative
 * +77 is the next step with the partner's +698 set, 0x0887DD30 (0xB7), 0x0886B144 (+194 + 0xB8), the
 * fighter at +24 of 0x09358410 and 0x0887335C on the partner; a positive one (cleared) 0x0886B68C and
 * 0x0886E3CC (8, 4) on both; then 0x08861848 and 0x0886E17C. */
SFA_FUNC(0894B10C, push_partner_by_594) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[7] = (uint32_t)S8(c->r[16] + 594);
    c->r[6] = *W(c->r[16] + 16);
    c->r[5] = *W(c->r[16] + 96);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (c->r[7] & 1) c->r[17] = 0x092E3EA0u;
    else if (c->r[7] & 2) c->r[17] = 0x092E4338u;
    else if (c->r[7] & 4) c->r[17] = 0x092E47D0u;
    else if (c->r[7] & 8) c->r[17] = 0x092E4C68u;
    c->r[8] = c->r[7] & 4;
    c->r[7] = *B(c->r[16] + 11);
    *W(c->r[16] + 92) = c->r[17];
    c->r[6] = c->r[7] != 0 ? c->r[6] + c->r[5] : c->r[6] - c->r[5];
    *W(c->r[16] + 16) = c->r[6];
    c->r[6] = *W(c->r[16] + 104);
    c->r[5] += c->r[6];
    *W(c->r[16] + 96) = c->r[5];
    if ((int32_t)c->r[5] < 0) {
        *W(c->r[16] + 96) = 0;
        *W(c->r[16] + 104) = 0;
    }
    if ((int32_t)ARG(0) < 0) {
        *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
        *B(c->r[17] + 698) = 1;
        ARG(0) = c->r[16]; c->r[5] = 0xB7;
        c->r[31] = 0x0894B218u; f_0887DD30(c);
        c->r[5] = (uint32_t)S8(c->r[16] + 194) + 0xB8;
        ARG(0) = c->r[16]; c->r[31] = 0x0894B228u; f_0886B144(c);
        *W(0x09358410u + 24) = c->r[16];
        ARG(0) = c->r[17]; c->r[31] = 0x0894B23Cu; f_0887335C(c);
    } else {
        c->r[5] = ARG(0) + 0xB7;
        if (ARG(0) != 0) {
            *B(c->r[16] + 77) = 0;
            ARG(0) = c->r[16]; c->r[31] = 0x0894B1D4u; f_0886B68C(c);
            ARG(0) = c->r[16]; c->r[5] = 8; c->r[6] = 4;
            c->r[31] = 0x0894B1E4u; f_0886E3CC(c);
            ARG(0) = c->r[17]; c->r[5] = 8; c->r[6] = 4;
            c->r[31] = 0x0894B1F4u; f_0886E3CC(c);
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0894B244u; f_08861848(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0894B24Cu; f_0886E17C(c);
    tail_s0_s1(c);
}

/* (fighter): at step 0 the next step, faces +697, +235 set, 0x08863114, 0x0886CA2C (+194) and
 * 0x08861674 with +194 * 2 (0x1E at +194 2 with pad +290 bit 2), one on with +386 at 1 (no +373)
 * when +290 bit 1 is clear, else when the +194 half of 0x08A9AD7E is under +508; later steps
 * 0x0886D678. */
SFA_FUNC(0899A9B8, attack_by_ad7e) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *B(ARG(0) + 7);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[17] != 0) {
        c->r[31] = 0x0899AAF8u; f_0886D678(c);
        tail_s0_s1(c);
        return;
    }
    c->r[5] = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 7) = 1;
    c->r[17] = 1;
    *B(c->r[16] + 11) = (uint8_t)c->r[5];
    *B(c->r[16] + 235) = 1;
    ARG(0) = c->r[16]; c->r[31] = 0x0899A9F4u; f_08863114(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; c->r[31] = 0x0899AA00u; f_0886CA2C(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    c->r[6] = (uint32_t)S8(c->r[16] + 373);
    ARG(0) = (c->r[5] << 1) & 0xFFFF;
    int by_508 = c->r[6] != 0;
    if (!by_508) {
        if (c->r[5] == 2 && (*H(c->r[16] + 290) & 2)) {
            ARG(0) = c->r[16]; c->r[5] = 0x1E;
            c->r[31] = 0x0899AA50u; f_08861674(c);
            tail_s0_s1(c);
            return;
        }
        c->r[6] = (uint32_t)S8(c->r[16] + 386);
        by_508 = c->r[6] != c->r[17];
    }
    if (by_508) {
        c->r[6] = 0x08A9AD7Eu;
        c->r[5] = (int32_t)(uint32_t)S16(c->r[5] + c->r[5] + c->r[6]) < (int32_t)(uint32_t)S16(c->r[16] + 508);
        if (c->r[5] != 0) ARG(0) = (ARG(0) + 1) & 0xFFFF;
        c->r[5] = ARG(0);
        ARG(0) = c->r[16]; c->r[31] = 0x0899AAE8u; f_08861674(c);
    } else {
        c->r[5] = *H(c->r[16] + 290) & 1;
        if (c->r[5] == 0) {
            c->r[5] = (ARG(0) + 1) & 0xFFFF;
            ARG(0) = c->r[16]; c->r[31] = 0x0899AA9Cu; f_08861674(c);
        } else {
            c->r[5] = ARG(0);
            ARG(0) = c->r[16]; c->r[31] = 0x0899AA7Cu; f_08861674(c);
        }
    }
    tail_s0_s1(c);
}

/* (object): the burst: shown at the first point of 0x08AB621C flying (+96 0x80000, +100 -0x80000, 32
 * at +82) with 0x089CEF04 (+116), and five 0x49 objects of kind 0x27 copied from it (+118, +119, +86,
 * +148, +24, +9, +14, +13, +12, speeds) at the other points, each with 0x089CEF04 (s0..s4 and ra kept
 * at +16, 0x30 frame). */
SFA_FUNC(089CD538, burst_six_points) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 32) = c->r[20];
    c->r[16] = ARG(0);
    c->r[20] = 1;
    *W(c->r[29] + 28) = c->r[19];
    *B(c->r[16] + 4) = 1;
    c->r[19] = 0x08AB621Cu;
    *H(c->r[16] + 18) = (uint16_t)S16(c->r[19]);
    *H(c->r[16] + 22) = (uint16_t)S16(c->r[19] + 2);
    *W(c->r[16] + 96) = 0x80000;
    *W(c->r[16] + 100) = 0xFFF80000u;
    *W(c->r[29] + 24) = c->r[18];
    c->r[18] = 0x20;
    c->r[5] = *B(c->r[16] + 116);
    *H(c->r[16] + 82) = 0x20;
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 36) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x089CD59Cu; f_089CEF04(c);
    for (c->r[17] = 1; (int32_t)c->r[17] < 6; c->r[17]++) {
        ARG(0) = 0x49; c->r[5] = 0x27;
        c->r[31] = 0x089CD5ACu; f_08822EAC(c);
        ARG(0) = c->r[2];
        if (ARG(0) == 0) continue;
        *B(ARG(0) + 4) = (uint8_t)c->r[20];
        *B(ARG(0) + 118) = *B(c->r[16] + 118);
        *B(ARG(0) + 119) = *B(c->r[16] + 119);
        *H(ARG(0) + 86) = *H(c->r[16] + 86);
        *W(ARG(0) + 148) = *W(c->r[16] + 148);
        *H(ARG(0) + 24) = *H(c->r[16] + 24);
        *B(ARG(0) + 9) = *B(c->r[16] + 9);
        *B(ARG(0) + 14) = *B(c->r[16] + 14);
        *B(ARG(0) + 13) = *B(c->r[16] + 13);
        *B(ARG(0) + 12) = (uint8_t)S8(c->r[16] + 12);
        *W(ARG(0) + 96) = *W(c->r[16] + 96);
        *W(ARG(0) + 100) = *W(c->r[16] + 100);
        c->r[5] = (c->r[17] << 2) + c->r[19];
        c->r[6] = (uint32_t)S16(c->r[5]);
        *H(ARG(0) + 18) = (uint16_t)c->r[6];
        c->r[5] = (uint32_t)S16(c->r[5] + 2);
        *H(ARG(0) + 82) = (uint16_t)c->r[18];
        *H(ARG(0) + 22) = (uint16_t)c->r[5];
        c->r[5] = *B(c->r[16] + 116);
        c->r[31] = 0x089CD63Cu; f_089CEF04(c);
    }
    for (int k = 0; k < 5; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}

void f_0883296C(Cpu *c); void f_08868208(Cpu *c); void f_088681F8(Cpu *c); void f_0886892C(Cpu *c);
void f_08868100(Cpu *c); void f_0880AEA8(Cpu *c); void f_0880A39C(Cpu *c); void f_08821F9C(Cpu *c);
void f_0880ABD4(Cpu *c); void f_088F84BC(Cpu *c); void f_0886DB2C(Cpu *c);

/* (): unless +36 of 0x092E1228: in mode 3 (+114 of 0x08E75910) the round text 0x089FE2B4 and its
 * number (0x08B01F4C, from 0x08A0F6F9 by +907 of 0x09517A78) at 0x38 (0x110 on side 1), both look 7
 * shown; otherwise (no +89) the mode's +141..+143 into 0x08A0F7EA by 0x0883296C, drawn at 0x128 (0x14)
 * by 0xB8 (s0..s3 and ra kept at +32, 0x40 frame). */
SFA_FUNC(08832A6C, round_or_mode_text) {
    c->r[29] -= 0x40;
    ARG(0) = (uint32_t)S8(0x092E1228u + 36);
    for (int k = 0; k < 4; k++) *W(c->r[29] + 32 + 4 * k) = c->r[16 + k];
    *W(c->r[29] + 48) = c->r[31];
    c->r[16] = 0x08E70000u;
    if (ARG(0) == 0) {
        c->r[16] = 0x08E75910u;
        c->r[5] = (uint32_t)S8(c->r[16] + 114);
        ARG(0) = 0x09510000u;
        if (c->r[5] == 3) {
            ARG(0) = (uint32_t)S8((uint32_t)S8(0x09517A78u + 907) + 0x08A0F6F8u + 1);
            *B(0x08B01F4Cu) = (uint8_t)ARG(0);
            ARG(0) = (uint32_t)S8(c->r[16] + 53);
            c->r[17] = 0x08B01F4Cu;
            *B(c->r[17] + 1) = 0;
            c->r[16] = (ARG(0) & 1) ? 0x110 : 0x38;
            ARG(0) = 0x089FE2B4u; c->r[5] = 1; c->r[6] = c->r[16]; c->r[7] = 0; c->r[8] = 1;
            c->r[31] = 0x08832B04u; f_0880A6CC(c);
            c->r[18] = 7;
            c->r[19] = 1;
            *B(c->r[2] + 3) = 7;
            *B(c->r[2] + 12) = 1;
            c->r[6] = (uint32_t)(int32_t)(int16_t)(c->r[16] + 0x30);
            ARG(0) = c->r[17]; c->r[5] = 1; c->r[7] = 0; c->r[8] = 1;
            c->r[31] = 0x08832B34u; f_0880A6CC(c);
            *B(c->r[2] + 3) = 7;
            *B(c->r[2] + 12) = 1;
        } else {
            c->r[17] = c->r[16];
            if (S8(c->r[16] + 89) == 0) {
                c->r[5] = (uint32_t)S8(c->r[17] + 141);
                c->r[16] = 0x08A0F7EAu;
                c->r[6] = (uint32_t)S8(c->r[17] + 142);
                c->r[7] = (uint32_t)S8(c->r[17] + 143);
                ARG(0) = c->r[16]; c->r[31] = 0x08832B68u; f_0883296C(c);
                c->r[6] = (S8(c->r[17] + 53) & 1) ? 0x14 : 0x128;
                ARG(0) = c->r[16]; c->r[5] = 1; c->r[7] = 0xB8; c->r[8] = 3;
                c->r[31] = 0x08832B94u; f_0880A6CC(c);
            }
        }
    }
    for (int k = 0; k < 4; k++) c->r[16 + k] = *W(c->r[29] + 32 + 4 * k);
    c->r[31] = *W(c->r[29] + 48);
    c->r[29] += 0x40;
}

/* (player, menu): the same as 0x08868E74 (batch 473) with a +2 count of moves: the menu's +4 wait run
 * down (0x088681F8 at its end); with no pad direction 0x08868208; otherwise 0x0886892C with the next or
 * last cursor (+1, by +3) of 0x08A1B674 and, when it takes, +2 counted down (its end moving +0 on), the
 * cursor stored and 0x08868100, else 0x08868208 (s0..s2 and ra kept at +16). */
SFA_FUNC(08868D28, menu_wait_or_move_b) {
    c->r[29] -= 0x20;
    c->r[6] = *B(c->r[5] + 4);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = ARG(0);
    ARG(0) = c->r[6] - 1;
    *B(c->r[5] + 4) = (uint8_t)ARG(0);
    ARG(0) &= 0xFF;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[31];
    c->r[16] = c->r[5];
    if (ARG(0) == 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x08868DC4u; f_088681F8(c);
    } else {
        c->r[5] = *H(c->r[17] + 362) & 0xF;
        ARG(0) = c->r[5];
        if (ARG(0) == 0) {
            ARG(0) = c->r[16]; c->r[31] = 0x08868DA4u; f_08868208(c);
        } else {
            c->r[6] = *B(c->r[16] + 3);
            c->r[7] = 1;
            c->r[18] = *B(c->r[16] + 1);
            c->r[18] = (c->r[6] == c->r[7] ? c->r[18] + 1 : c->r[18] - 1) & 3;
            c->r[6] = c->r[18] + c->r[18];
            ARG(0) = *H(c->r[6] + 0x08A1B674u);
            c->r[6] = ARG(0);
            ARG(0) = c->r[17]; c->r[31] = 0x08868DFCu; f_0886892C(c);
            if (c->r[2] == 0) {
                ARG(0) = c->r[16]; c->r[31] = 0x08868E2Cu; f_08868208(c);
            } else {
                ARG(0) = (*B(c->r[16] + 2) - 1);
                *B(c->r[16] + 2) = (uint8_t)ARG(0);
                if ((ARG(0) & 0xFF) == 0) *B(c->r[16]) = (uint8_t)(*B(c->r[16]) + 1);
                *B(c->r[16] + 1) = (uint8_t)c->r[18];
                ARG(0) = c->r[17]; c->r[5] = c->r[16];
                c->r[31] = 0x08868E5Cu; f_08868100(c);
            }
        }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (fighter, slot, row): the fighter's palette row (its side's +337 table at 0x092D9E00, the +376
 * colour's 160-byte block, or 256 for character 0x29) lightened by 4 in each channel (kept to 31) into
 * 16 halves on the stack (the first 0) and loaded by 0x0880AEA8 at +13 + slot (0x50 frame, ra at
 * +64). */
SFA_FUNC(08870198, lighten_palette_row) {
    c->r[29] -= 0x50;
    c->r[7] = (uint32_t)S8(ARG(0) + 337) << 2;
    c->r[9] = (uint32_t)S8(ARG(0) + 338);
    c->r[8] = *W(c->r[7] + 0x092D9E00u);
    c->r[6] &= 0xFF;
    c->r[7] = (uint32_t)S8(ARG(0) + 376);
    c->r[5] &= 0xFF;
    c->r[10] = 0x29;
    c->r[6] <<= 5;
    *W(c->r[29] + 64) = c->r[31];
    ARG(0) = *B(ARG(0) + 13);
    if (c->r[9] == c->r[10]) c->r[6] = c->r[8] + (c->r[7] << 8) + c->r[6];
    else c->r[6] = c->r[8] + (c->r[7] << 7) + (c->r[7] << 5) + c->r[6];
    c->r[10] = c->r[6] + 2;
    *H(c->r[29] + 32) = 0;
    c->r[6] = c->r[10];
    c->r[7] = c->r[29] + 2;
    for (c->r[9] = 1; (int32_t)c->r[9] < 16; c->r[9]++) {
        c->r[8] = *H(c->r[10]);
        c->r[10] = c->r[6] + 2;
        c->r[11] = (((c->r[8] & 0x7C00) >> 10) & 0xFFFF) + 4;
        c->r[6] = c->r[10];
        c->r[3] = (int32_t)c->r[11] < 31;
        c->r[2] = c->r[3] != 0 ? c->r[11] & 0xFFFF : 0x1F;
        c->r[3] = (((c->r[8] & 0x3E0) >> 5) & 0xFFFF) + 4;
        c->r[2] = (c->r[2] << 10) & 0xFFFF;
        c->r[12] = (int32_t)c->r[3] < 31;
        c->r[11] = c->r[12] != 0 ? c->r[3] & 0xFFFF : 0x1F;
        c->r[8] = (c->r[8] & 0x1F) + 4;
        c->r[3] = (c->r[11] << 5) & 0xFFFF;
        c->r[12] = (int32_t)c->r[8] < 31;
        c->r[11] = c->r[12] != 0 ? c->r[8] & 0xFFFF : 0x1F;
        c->r[8] = c->r[3] | c->r[11];
        c->r[11] = c->r[2] | 0x8000;
        c->r[8] |= c->r[11];
        *H(c->r[7] + 32) = (uint16_t)c->r[8];
        c->r[7] += 2;
    }
    c->r[8] = 0;
    c->r[7] = ARG(0) + c->r[5];
    c->r[5] = c->r[29] + 0x20;
    ARG(0) = 0; c->r[6] = 0; c->r[8] = 1;
    c->r[31] = 0x088702BCu; f_0880AEA8(c);
    c->r[31] = *W(c->r[29] + 64);
    c->r[29] += 0x50;
}

/* One side's palette: its +376 colour block (256 bytes for 0x29, else 160) of the given table by
 * 0x0880AEA8 at its +13. */
static void side_palette_at(Cpu *c, uint32_t p, uint32_t table, uint32_t ra29, uint32_t ra) {
    c->r[7] = (uint32_t)S8(p + 338);
    c->r[5] = (uint32_t)S8(p + 376);
    ARG(0) = *W(table);
    c->r[8] = 0x29;
    c->r[6] = *B(p + 13);
    int big = c->r[7] == c->r[8];
    c->r[7] = c->r[6];
    c->r[5] = big ? (c->r[5] << 8) : (c->r[5] << 7) + (c->r[5] << 5);
    c->r[6] = big ? 0 : c->r[5];
    c->r[5] = ARG(0) + c->r[5];
    ARG(0) = 0; c->r[6] = 0; c->r[8] = 3;
    c->r[31] = big ? ra29 : ra; f_0880AEA8(c);
}

/* (tail, s0 the setting, s1 and s3 the two sides): each side without +373 gets its palette back
 * (0x092D9E00, 0x092D9E04), then both +373 set to s0, +424 and +336 cleared, the +1 flags of both
 * sides and of 0x092E47D0 / 0x092E4C68 cleared, 0x0880A39C, 0x08821F9C and 0x0880ABD4; then s0..s4 and
 * ra back from +32 and the 0x40 frame gone. */
SFA_FUNC(088D2384, restore_palettes_tail) {
    if (S8(c->r[17] + 373) == 0) side_palette_at(c, c->r[17], 0x092D9E00u, 0x088D23C8u, 0x088D23F4u);
    ARG(0) = (uint32_t)S8(c->r[19] + 373);
    if (ARG(0) == 0) side_palette_at(c, c->r[19], 0x092D9E04u, 0x088D2438u, 0x088D2464u);
    *B(c->r[17] + 373) = (uint8_t)c->r[16];
    *B(c->r[19] + 373) = (uint8_t)c->r[16];
    *H(c->r[19] + 424) = 0;
    *H(c->r[17] + 424) = 0;
    *B(c->r[19] + 336) = 0;
    *B(c->r[17] + 336) = 0;
    *B(0x092E4C68u + 1) = 0;
    ARG(0) = 0x092E47D0u;
    *B(ARG(0) + 1) = 0;
    *B(c->r[19] + 1) = 0;
    *B(c->r[17] + 1) = 0;
    c->r[31] = 0x088D24A0u; f_0880A39C(c);
    c->r[31] = 0x088D24A8u; f_08821F9C(c);
    c->r[31] = 0x088D24B0u; f_0880ABD4(c);
    for (int k = 0; k < 5; k++) c->r[16 + k] = *W(c->r[29] + 32 + 4 * k);
    c->r[31] = *W(c->r[29] + 52);
    c->r[29] += 0x40;
}

/* A 0x08822D2C child of kind 2 (1) set up by 0x088F84BC with +346 3 on, the floor from the fighter, +260
 * and +312 8, +311 2. */
static uint32_t spawn_child_2b(Cpu *c, uint32_t ra_spawn, uint32_t ra_setup) {
    ARG(0) = c->r[16]; c->r[5] = 2; c->r[6] = 1;
    c->r[31] = ra_spawn; f_08822D2C(c);
    c->r[19] = c->r[2];
    ARG(0) = c->r[16];
    if (c->r[19] == 0) return 0;
    c->r[5] = c->r[19];
    c->r[31] = ra_setup; f_088F84BC(c);
    *B(c->r[19] + 346) = (uint8_t)((uint32_t)S8(c->r[19] + 346) + 3);
    c->r[18] = 8;
    *H(c->r[19] + 132) = (uint16_t)S16(c->r[16] + 132);
    c->r[17] = 2;
    return 1;
}

/* (fighter): 0x08862004: landed, the restart (+4 1, +6 3, +7 2, on the floor, +73 and +235 clear) with
 * 0x0886163C (0x11); otherwise 0x08861848 and at a +77 of 1 (cleared) step 2 with a child (+108
 * -0x2800), and with +251 and +286 at least +662 a second one with +280 from +662 (s0..s3 and ra kept at
 * +16, 0x30 frame). */
SFA_FUNC(088F8BBC, land_or_double_child) {
    c->r[29] -= 0x30;
    for (int k = 0; k < 4; k++) *W(c->r[29] + 16 + 4 * k) = c->r[16 + k];
    *W(c->r[29] + 32) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x088F8BDCu; f_08862004(c);
    if (c->r[2] != 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        *B(c->r[16] + 235) = 0;
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        *B(c->r[16] + 73) = 0;
        *B(c->r[16] + 4) = 1;
        *B(c->r[16] + 5) = 0;
        *B(c->r[16] + 6) = 3;
        *B(c->r[16] + 7) = 2;
        ARG(0) = c->r[16]; c->r[5] = 0x11;
        c->r[31] = 0x088F8C1Cu; f_0886163C(c);
    } else {
        ARG(0) = c->r[16]; c->r[31] = 0x088F8C2Cu; f_08861848(c);
        c->r[5] = 1;
        int hit = (uint32_t)S8(c->r[16] + 77) == c->r[5];
        ARG(0) = 2;
        if (hit) {
            *B(c->r[16] + 7) = 2;
            *B(c->r[16] + 77) = 0;
            if (spawn_child_2b(c, 0x088F8C54u, 0x088F8C68u)) {
                *B(c->r[19] + 260) = 8;
                *B(c->r[19] + 311) = 2;
                *B(c->r[19] + 312) = 8;
                ARG(0) = 0xFFFFD800u;
                c->r[5] = (uint32_t)S8(c->r[16] + 251);
                *W(c->r[16] + 108) = ARG(0);
                if (c->r[5] != 0
                    && !((int32_t)(uint32_t)S16(c->r[16] + 286) < (int32_t)(uint32_t)S16(c->r[16] + 662))
                    && spawn_child_2b(c, 0x088F8CC0u, 0x088F8CD4u)) {
                    ARG(0) = (uint32_t)S16(c->r[16] + 662);
                    *B(c->r[19] + 260) = 8;
                    *B(c->r[19] + 280) = (uint8_t)ARG(0);
                    *B(c->r[19] + 311) = 2;
                    *B(c->r[19] + 312) = 8;
                }
            }
        }
    }
    for (int k = 0; k < 4; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

/* (fighter): step 0 is the next step with +262 and +502 set (+502 clear and 0x0886CA2C (4) without
 * +540), 0x08837098 and step +194 + 4; step 1 0x08861848 and at a +77 hit a 0x08822D2C child of kind
 * 0x16 (0) (+122, +121, +255 2, +346 from +194, +14, +38, +336 1, +338 7, +88, +86, +164) and the next
 * step; step 2 0x0886469C with +75 negative, else a +77 bit 1 clears +262 (0x0886DB2C), and 0x08861848. */
SFA_FUNC(08919780, three_steps_child_16) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = 1;
    if (c->r[5] == 0) {
        *B(c->r[16] + 7) = 1;
        *B(c->r[16] + 262) = 1;
        c->r[5] = (uint32_t)S8(c->r[16] + 540);
        *B(c->r[16] + 502) = 1;
        if (c->r[5] == 0) {
            *B(c->r[16] + 502) = 0;
            ARG(0) = c->r[16]; c->r[5] = 4;
            c->r[31] = 0x089197C4u; f_0886CA2C(c);
        }
        ARG(0) = c->r[16]; c->r[31] = 0x089197CCu; f_08837098(c);
        c->r[5] = ((uint32_t)S8(c->r[16] + 194) + 4) & 0xFFFF;
        ARG(0) = c->r[16]; c->r[31] = 0x089197E0u; f_088616EC(c);
    } else if (c->r[5] == ARG(0)) {
        ARG(0) = c->r[16]; c->r[31] = 0x089197F8u; f_08861848(c);
        if (S8(c->r[16] + 77) != 0) {
            ARG(0) = c->r[16]; c->r[5] = 0x16; c->r[6] = 0;
            c->r[31] = 0x08919810u; f_08822D2C(c);
            ARG(0) = c->r[2];
            if (ARG(0) != 0) {
                uint32_t o = ARG(0), s = c->r[16];
                *B(o + 122) = (uint8_t)S8(s + 122);
                *B(o + 121) = (uint8_t)S8(s + 121);
                *B(o + 255) = 2;
                *B(o + 346) = (uint8_t)S8(s + 194);
                *B(o + 347) = 0;
                *B(o + 14) = *B(s + 14);
                *B(o + 336) = 1;
                *H(o + 38) = (uint16_t)S16(s + 38);
                *B(o + 337) = 0;
                *B(o + 338) = 7;
                *B(o + 339) = 0;
                *W(o + 88) = s;
                *H(o + 86) = *H(s + 86);
                *W(o + 164) = *W(s + 164);
                c->r[5] = *W(s + 164); c->r[6] = 1;
                ARG(0) = *B(s + 7) + 1;
                *B(s + 7) = (uint8_t)ARG(0);
            }
        }
    } else if (c->r[5] == 2) {
        if (S8(c->r[16] + 75) < 0) {
            ARG(0) = c->r[16]; c->r[31] = 0x089198A8u; f_0886469C(c);
        } else {
            if (S8(c->r[16] + 77) & 1) {
                *B(c->r[16] + 262) = 0;
                ARG(0) = c->r[16]; c->r[31] = 0x089198C8u; f_0886DB2C(c);
            }
            ARG(0) = c->r[16]; c->r[31] = 0x089198D0u; f_08861848(c);
        }
    } else {
        ARG(0) = 2;
    }
    frame_s0_out(c);
}

void f_0882FC2C(Cpu *c); void f_0882EACC(Cpu *c); void f_08830384(Cpu *c); void f_08821B6C(Cpu *c);
void f_0887C4CC(Cpu *c); void f_0887B528(Cpu *c); void f_0887B504(Cpu *c); void f_0887A10C(Cpu *c);
void f_0886B468(Cpu *c); void f_0886DC3C(Cpu *c); void f_088D3E9C(Cpu *c); void f_088D3D94(Cpu *c);
void f_088D34F4(Cpu *c); void f_08837098(Cpu *c);

/* (mode, state): the CPU opponent for the side by bit 1 of +57 (the other side's block): +48 the
 * player's +337, the character from 0x08A0E7AE by the player's +338 (0x24 with +191) into 0x09517988 and
 * +338 (+432 set, +375 31), its colour ((+34 & 15) * 10 entry of 0x08A0ED68 + 1, doubled; else 2) and
 * +386 (into 0x095179B0); character 0x24 keeps the state's first half at +98 (+100 0x24), others
 * 0x0882FC2C; then +411 -1 and the state's +17 set. */
SFA_FUNC(0882F220, pick_cpu_opponent) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = c->r[5];
    *H(c->r[16] + 20) = 0;
    *H(c->r[16] + 72) = 0;
    c->r[5] = (uint32_t)S8(ARG(0) + 57);
    c->r[7] = 0x092E3EA0u;
    c->r[8] = c->r[5] & 1;
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[18];
    c->r[18] = 0x092E4338u;
    c->r[6] = c->r[7];
    c->r[17] = 1;
    c->r[5] = 0x24;
    *W(c->r[29] + 28) = c->r[31];
    if (c->r[8] == 0) { c->r[6] = c->r[18]; c->r[18] = c->r[7]; }
    *B(c->r[16] + 48) = (uint8_t)S8(c->r[6] + 337);
    c->r[8] = *B((uint32_t)S8(c->r[6] + 338) + 0x08A0E7AEu);
    if (S8(ARG(0) + 191) != 0) c->r[8] = c->r[5];
    *B(0x09517988u) = (uint8_t)c->r[8];
    *B(c->r[18] + 338) = (uint8_t)c->r[8];
    c->r[7] = 0x1F;
    *B(c->r[18] + 432) = 1;
    *B(c->r[18] + 375) = 0x1F;
    c->r[9] = 2;
    if (c->r[8] == 0 || c->r[8] == c->r[5]) {
        c->r[7] = (uint32_t)S8(c->r[16] + 34) & 0xF;
        c->r[7] = (c->r[7] * 10) & 0xFF;
        c->r[7] = *B(c->r[7] + 0x08A0ED68u);
        c->r[9] = (c->r[7] + 1) << 1;
    } else {
        c->r[7] = 0;
    }
    *B(c->r[18] + 376) = (uint8_t)c->r[9];
    *B(c->r[18] + 449) = (uint8_t)c->r[9];
    *B(c->r[18] + 386) = (uint8_t)c->r[7];
    *B(0x095179B0u) = (uint8_t)c->r[7];
    c->r[9] = 0x09510000u;
    if (c->r[8] == c->r[5]) {
        ARG(0) = (uint32_t)S16(c->r[16]);
        *H(c->r[16] + 100) = (uint16_t)c->r[8];
        *H(c->r[16] + 98) = (uint16_t)ARG(0);
    } else {
        c->r[7] = (uint32_t)S8(c->r[18] + 338);
        c->r[5] = c->r[16];
        c->r[31] = 0x0882F330u; f_0882FC2C(c);
    }
    ARG(0) = 0xFFFFFFFFu;
    *B(c->r[18] + 411) = 0xFF;
    *B(c->r[16] + 17) = (uint8_t)c->r[17];
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (mode, state, player, block): unless +337 bit 2: with +79 0x0882EACC; otherwise both sides' +400
 * words and +404 halves merged, the state's +72 list (0x09517988) walked by 0x08830384 against side 0
 * to the first that fails, its index into +20 and, while in the list, its character and colour
 * (0x095179B0) into the block for 0x0882FC2C (s0..s6 and ra kept at +16, 0x30 frame). */
SFA_FUNC(088300B0, next_cpu_in_list) {
    c->r[29] -= 0x30;
    c->r[8] = (uint32_t)S8(c->r[6] + 337);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 32) = c->r[20];
    *W(c->r[29] + 36) = c->r[21];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[18];
    ARG(0) = c->r[8] & 2;
    c->r[17] = c->r[5];
    c->r[18] = c->r[6];
    c->r[20] = 0x092E3EA0u;
    c->r[21] = 0x092E4338u;
    *W(c->r[29] + 28) = c->r[19];
    *W(c->r[29] + 40) = c->r[22];
    *W(c->r[29] + 44) = c->r[31];
    c->r[19] = c->r[7];
    if (ARG(0) == 0) {
        if (S8(c->r[17] + 79) != 0) {
            ARG(0) = c->r[16]; c->r[5] = c->r[17];
            c->r[31] = 0x08830114u; f_0882EACC(c);
        } else {
            ARG(0) = *W(c->r[20] + 400) | *W(c->r[21] + 400);
            *W(c->r[21] + 400) = ARG(0);
            *W(c->r[20] + 400) = ARG(0);
            ARG(0) = (uint32_t)S16(c->r[20] + 404) | (uint32_t)S16(c->r[21] + 404);
            *H(c->r[21] + 404) = (uint16_t)ARG(0);
            *H(c->r[20] + 404) = (uint16_t)ARG(0);
            ARG(0) = (int32_t)S16(c->r[17] + 72) < 0;
            c->r[21] = 0;
            if (ARG(0) == 0) {
                c->r[22] = 0x09517988u;
                for (;;) {
                    ARG(0) = *B(c->r[21] + c->r[22]);
                    c->r[5] = c->r[20];
                    c->r[31] = 0x0883016Cu; f_08830384(c);
                    ARG(0) = (uint32_t)S16(c->r[17] + 72);
                    if (c->r[2] == 0) break;
                    c->r[21] += 1;
                    c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[21];
                    if (c->r[5] != 0) break;
                }
                ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[21];
            }
            *H(c->r[17] + 20) = (uint16_t)c->r[21];
            if (ARG(0) == 0) {
                *B(c->r[19] + 338) = *B(c->r[21] + 0x09517988u);
                *B(c->r[19] + 386) = *B(c->r[21] + 0x095179B0u);
                c->r[7] = (uint32_t)S8(c->r[19] + 338);
                ARG(0) = c->r[16]; c->r[5] = c->r[17]; c->r[6] = c->r[18];
                c->r[31] = 0x088301CCu; f_0882FC2C(c);
            }
        }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[19] = *W(c->r[29] + 28);
    c->r[20] = *W(c->r[29] + 32);
    c->r[21] = *W(c->r[29] + 36);
    c->r[22] = *W(c->r[29] + 40);
    c->r[31] = *W(c->r[29] + 44);
    c->r[29] += 0x30;
}

/* (menu): the side's 11-word pad block (0x08E75BA0, 0x08E75BCC for side 0) read by 0x08821B6C into
 * 0x09524A90, the cursor half into +894 of 0x09517A78; a confirm press (0x8080) moves the menu on (+8,
 * +10 clear) with sound 0x39 and three pieces (0x14 kinds 0 and 1, 4 kind 4) kept at 0x08B01F84.. (0x50
 * frame, s0, s1 and ra kept at +60). */
SFA_FUNC(0883BDF0, menu_confirm_pieces) {
    c->r[29] -= 0x50;
    *W(c->r[29] + 60) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S8(0x08E75910u + 53);
    c->r[5] = 0x08E70000u;
    c->r[6] = ARG(0) & 1;
    *W(c->r[29] + 64) = c->r[17];
    *W(c->r[29] + 68) = c->r[31];
    ARG(0) = 0x08E75BA0u;
    if (c->r[6] == 0) ARG(0) += 0x2C;
    for (int k = 0; k < 11; k++) *W(c->r[29] + 16 + 4 * k) = *W(ARG(0) + 4 * k);
    c->r[17] = 0x09520000u;
    c->r[5] = c->r[29] + 0x10;
    ARG(0) = 0x09524A90u;
    c->r[31] = 0x0883BE90u; f_08821B6C(c);
    ARG(0) = (uint32_t)S16(*B(0x09524A90u) * 2 + 0x09524AE0u);
    c->r[5] = 0x09517A78u;
    c->r[6] = *W(c->r[29] + 28);
    *H(c->r[5] + 894) = (uint16_t)ARG(0);
    ARG(0) = c->r[6] & 0x8080;
    if (ARG(0) != 0) {
        *H(c->r[16] + 10) = 0;
        *H(c->r[16] + 8) = (uint16_t)(*H(c->r[16] + 8) + 1);
        ARG(0) = 0; c->r[5] = 0x39; c->r[6] = 0xC0;
        c->r[31] = 0x0883BEE4u; f_0887C4CC(c);
        ARG(0) = 0x14; c->r[5] = 0;
        c->r[31] = 0x0883BEF0u; f_08823338(c);
        *W(0x08B01F84u) = c->r[2];
        *B(c->r[2] + 131) = 0;
        ARG(0) = 0x14; c->r[5] = 1;
        c->r[31] = 0x0883BF08u; f_08823338(c);
        *W(0x08B01F88u) = c->r[2];
        ARG(0) = 4; c->r[5] = 4;
        c->r[31] = 0x0883BF1Cu; f_08823338(c);
        ARG(0) = 0x08B00000u;
        *W(0x08B01F8Cu) = c->r[2];
    }
    c->r[16] = *W(c->r[29] + 60);
    c->r[17] = *W(c->r[29] + 64);
    c->r[31] = *W(c->r[29] + 68);
    c->r[29] += 0x50;
}

/* (fighter, script): the three halves of the script into +490..+494, 0x0887B528 (+490) and +236 3;
 * when 0x0887B504 does not take 0x0887A10C on the rest; otherwise (marking a partner of 0x0886B468 at
 * +356 when in state 1/1/2/0) the hit state (+482 2, +4 1, +6 7, others clear, faces +697),
 * 0x0886DC3C, +496/+497 from +492/+493 and the +492 / 2 handler of 0x08A2255C on the rest (s0..s2 and
 * ra kept at +16). */
SFA_FUNC(08878480, script_hit_start) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S16(c->r[5]);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = ARG(0);
    ARG(0) = c->r[5] + 2;
    *H(c->r[17] + 490) = (uint16_t)c->r[6];
    c->r[5] = (uint32_t)S16(ARG(0));
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0) + 2;
    *H(c->r[17] + 492) = (uint16_t)c->r[5];
    ARG(0) = (uint32_t)S16(c->r[16]);
    c->r[5] = (uint32_t)S16(c->r[17] + 490);
    *H(c->r[17] + 494) = (uint16_t)ARG(0);
    c->r[16] += 2;
    c->r[5] &= 0xFFFF;
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[31];
    ARG(0) = c->r[17]; c->r[31] = 0x088784CCu; f_0887B528(c);
    *B(c->r[17] + 236) = 3;
    ARG(0) = c->r[17]; c->r[31] = 0x088784DCu; f_0887B504(c);
    ARG(0) = c->r[17];
    if (c->r[2] == 0) {
        c->r[5] = c->r[16];
        c->r[31] = 0x08878508u; f_0887A10C(c);
    } else {
        if (*B(c->r[17] + 4) == 1 && *B(c->r[17] + 5) == 1 && *B(c->r[17] + 6) == 2 && *B(c->r[17] + 7) == 0) {
            c->r[18] = 2;
            ARG(0) = c->r[17]; c->r[31] = 0x0887854Cu; f_0886B468(c);
            *B(c->r[2] + 356) = (uint8_t)c->r[18];
        }
        ARG(0) = 2;
        *B(c->r[17] + 482) = 2;
        *B(c->r[17] + 483) = 0;
        *B(c->r[17] + 4) = 1;
        *B(c->r[17] + 6) = 7;
        *B(c->r[17] + 7) = 0;
        ARG(0) = (uint32_t)S8(c->r[17] + 697);
        *B(c->r[17] + 5) = 0;
        *B(c->r[17] + 235) = 0;
        *B(c->r[17] + 11) = (uint8_t)ARG(0);
        *B(c->r[17] + 696) = 0;
        *B(c->r[17] + 123) = 0;
        ARG(0) = c->r[17]; c->r[31] = 0x08878590u; f_0886DC3C(c);
        ARG(0) = (uint32_t)S8(c->r[17] + 492);
        c->r[5] = (uint32_t)S8(c->r[17] + 493);
        c->r[6] = (uint32_t)((int32_t)ARG(0) >> 1);
        *B(c->r[17] + 497) = (uint8_t)c->r[5];
        *B(c->r[17] + 496) = (uint8_t)ARG(0);
        c->r[6] = *W((c->r[6] << 2) + 0x08A2255Cu);
        ARG(0) = c->r[17]; c->r[5] = c->r[16];
        c->r[31] = 0x088785C4u; rt_call_indirect(c, c->r[6]);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (object, +88 the owner): the next step at +4, shown, +112/+114 clear, +255 5, its tables (+356
 * 0x08AA4184, +128 0x08AA4384, +200 0x08AA432C), 0x088D3E9C (0) and 0x088D3D94 (0x08AA417C, 0), the
 * +3 row's speeds of 0x08AA7270 (turned and placed 0x40 behind the owner facing left, else 0x40 in
 * front), the owner's +12/+13/facing, +141 -0x4C, +260 0xE, +311 2, +312 8, +170 and +171 set. */
SFA_FUNC(089B7F30, launch_from_owner_7270) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(c->r[16] + 88);
    *H(c->r[16] + 112) = 0;
    *B(c->r[16] + 4) = (uint8_t)(*B(c->r[16] + 4) + 1);
    *B(c->r[16] + 1) = 1;
    *H(c->r[16] + 114) = (uint16_t)S16(c->r[16] + 112);
    *B(c->r[16] + 255) = 5;
    *W(c->r[16] + 356) = 0x08AA4184u;
    *W(c->r[16] + 128) = 0x08AA4384u;
    *W(c->r[16] + 200) = 0x08AA432Cu;
    ARG(0) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[5] = 0;
    c->r[31] = 0x089B7FA0u; f_088D3E9C(c);
    ARG(0) = c->r[16]; c->r[5] = 0x08AA417Cu; c->r[6] = 0;
    c->r[31] = 0x089B7FB4u; f_088D3D94(c);
    ARG(0) = ((uint32_t)*B(c->r[16] + 3) << 3) + 0x08AA7270u;
    c->r[5] = *W(ARG(0));
    *W(c->r[16] + 96) = c->r[5];
    *W(c->r[16] + 100) = *W(ARG(0) + 4);
    ARG(0) = (uint32_t)S16(c->r[17] + 18);
    if (*B(c->r[17] + 11) != 0) {
        *H(c->r[16] + 18) = (uint16_t)(ARG(0) + 0x40);
    } else {
        *W(c->r[16] + 96) = 0 - *W(c->r[16] + 96);
        *H(c->r[16] + 18) = (uint16_t)(ARG(0) - 0x40);
    }
    *B(c->r[16] + 12) = (uint8_t)S8(c->r[17] + 12);
    *B(c->r[16] + 13) = *B(c->r[17] + 13);
    *B(c->r[16] + 11) = *B(c->r[17] + 11);
    *B(c->r[16] + 141) = 0xB4;
    *B(c->r[16] + 260) = 0xE;
    *B(c->r[16] + 311) = 2;
    *B(c->r[16] + 312) = 8;
    ARG(0) = 1;
    *B(c->r[16] + 170) = 1;
    *B(c->r[16] + 171) = 1;
    c->r[5] = 8; c->r[6] = 0xE;
    tail_s0_s1(c);
}

/* (fighter): faces right when +238 is 1; by +194 (0: the next step with 0x1D; 1 and 2: 0x088D34F4 (4)
 * with step 4 and 0x19, or without +193 step 6 and 0x1B; others nothing), then 0x08837098 and +262
 * set. */
SFA_FUNC(089BE138, attack_by_194_d) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = (uint32_t)S8(c->r[16] + 238);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 1;
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    *B(c->r[16] + 11) = c->r[5] == c->r[17] ? 1 : 0;
    int air = S8(c->r[16] + 193) != 0;
    int32_t k = (int32_t)ARG(0);
    if (k == 0) {
        *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
        ARG(0) = c->r[16]; c->r[5] = 0x1D;
        c->r[31] = air ? 0x089BE1A0u : 0x089BE22Cu; f_088616EC(c);
    } else if (k == 1 || k == 2) {
        *B(c->r[16] + 7) = air ? 4 : 6;
        ARG(0) = c->r[16]; c->r[5] = 4;
        c->r[31] = air ? (k == 1 ? 0x089BE1F0u : 0x089BE1C8u) : (k == 1 ? 0x089BE260u : 0x089BE284u);
        f_088D34F4(c);
        ARG(0) = c->r[16]; c->r[5] = air ? 0x19 : 0x1B;
        c->r[31] = air ? (k == 1 ? 0x089BE1FCu : 0x089BE1D4u) : (k == 1 ? 0x089BE26Cu : 0x089BE290u);
        f_088616EC(c);
    } else if (k > 0) {
        c->r[5] = 0;
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089BE298u; f_08837098(c);
    *B(c->r[16] + 262) = (uint8_t)c->r[17];
    tail_s0_s1(c);
}

void f_088DD114(Cpu *c); void f_088E3F98(Cpu *c); void f_088E3F44(Cpu *c); void f_08822600(Cpu *c);
void f_089F3430(Cpu *c); void f_088219B0(Cpu *c);

/* (mode): the backdrop pieces: in mode 0 with 8 or more at +30451 of 0x09510000 eight 0x47 objects from
 * the 3-byte rows of 0x08A2B9BA (kind, -, +10), then 0x08823338 (0xA, 0); in other modes the side
 * blocks for +56 of 0x092E1228 (1 or 2) kept on the stack and with 15 or more fifteen 0x47 objects from
 * the 3-byte rows of 0x08A2B9D2 (kind, block index into +92, +10) (s0, s1 and ra kept at +28, 0x30
 * frame). */
SFA_FUNC(088A49F0, backdrop_pieces) {
    c->r[29] -= 0x30;
    c->r[5] = ARG(0);
    *W(c->r[29] + 28) = c->r[16];
    *W(c->r[29] + 32) = c->r[17];
    *W(c->r[29] + 36) = c->r[31];
    ARG(0) = (uint32_t)S8(0x09510000u + 30451);
    if (c->r[5] == 0) {
        if (!((int32_t)ARG(0) < 8)) {
            ARG(0) = 0x08A2B9BAu;
            for (c->r[16] = 8; c->r[16] != 0; ) {
                c->r[5] = *B(ARG(0));
                c->r[17] = ARG(0) + 1;
                ARG(0) = 0x47;
                c->r[31] = 0x088A4A38u; f_08822EAC(c);
                ARG(0) = c->r[17] + 1;
                c->r[5] = *B(ARG(0));
                ARG(0) += 1;
                c->r[16] -= 1;
                *B(c->r[2] + 10) = (uint8_t)c->r[5];
            }
        }
        ARG(0) = 0xA; c->r[5] = 0;
        c->r[31] = 0x088A4A5Cu; f_08823338(c);
    } else {
        c->r[5] = (uint32_t)S16(0x092E1228u + 56);
        c->r[6] = 1;
        if (c->r[5] == c->r[6]) {
            *W(c->r[29] + 16) = 0x092E3EA0u;
            *W(c->r[29] + 20) = 0x092E47D0u;
            *W(c->r[29] + 24) = 0x092E4C68u;
        }
        c->r[6] = 2;
        if (c->r[5] == c->r[6]) {
            *W(c->r[29] + 16) = 0x092E4338u;
            *W(c->r[29] + 20) = 0x092E47D0u;
            *W(c->r[29] + 24) = 0x092E4C68u;
        }
        c->r[5] = 0x092E0000u;
        if (!((int32_t)ARG(0) < 15)) {
            ARG(0) = 0x08A2B9D2u;
            for (c->r[16] = 0xF; c->r[16] != 0; ) {
                c->r[5] = *B(ARG(0));
                c->r[17] = ARG(0) + 1;
                ARG(0) = 0x47;
                c->r[31] = 0x088A4AF0u; f_08822EAC(c);
                ARG(0) = *B(c->r[17]);
                c->r[5] = c->r[17] + 1;
                c->r[6] = *W(c->r[29] + (ARG(0) << 2) + 16);
                ARG(0) = c->r[5] + 1;
                *W(c->r[2] + 92) = c->r[6];
                c->r[5] = *B(c->r[5]);
                c->r[16] -= 1;
                *B(c->r[2] + 10) = (uint8_t)c->r[5];
            }
        } else {
            ARG(0) = 0x08A30000u;
        }
    }
    c->r[16] = *W(c->r[29] + 28);
    c->r[17] = *W(c->r[29] + 32);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}

/* (slot, record): the record's 208 bytes from +8 into slot's place at 0x09523438; for slot 0 also its 9
 * settings (+0xD8) into 0x09523C00 by 0x089F3430 and spread into 0x09523980's +45 and 0x08E75910 (+73/
 * +45, +47, +77/+76, +46/+116, +48, +118, +119, +156); in modes 2 and 3 of +42, +265/+266 1 and 0x18 when
 * 0x088DD114 gives 2 or more (else clear) (s0, s1 and ra kept at +16). */
SFA_FUNC(088D6688, store_record_slot) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = c->r[5];
    c->r[8] = ARG(0) * 208 + 0x09523438u;
    c->r[7] = c->r[16] + 8;
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    for (c->r[6] = 0, c->r[5] = 0x1A; c->r[5] != 0; c->r[5]--, c->r[6] += 8) {
        c->r[9] = c->r[7] + c->r[6];
        c->r[10] = *W(c->r[9]);
        c->r[9] = *W(c->r[9] + 4);
        c->r[11] = c->r[8] + c->r[6];
        *W(c->r[11]) = c->r[10];
        *W(c->r[11] + 4) = c->r[9];
    }
    if (ARG(0) == 0) {
        c->r[17] = 0x09523C00u;
        c->r[5] = c->r[16] + 0xD8;
        ARG(0) = c->r[17]; c->r[6] = 9;
        c->r[31] = 0x088D6708u; f_089F3430(c);
        c->r[16] = 0x09523980u;
        *B(c->r[16] + 45) = (uint8_t)S8(c->r[17]);
        c->r[5] = 0x08E75910u;
        ARG(0) = (uint32_t)S8(c->r[17] + 1);
        *B(c->r[5] + 73) = (uint8_t)ARG(0);
        *B(c->r[5] + 45) = (uint8_t)ARG(0);
        *B(c->r[5] + 47) = (uint8_t)S8(c->r[17] + 2);
        ARG(0) = (uint32_t)S8(c->r[17] + 3);
        *B(c->r[5] + 77) = (uint8_t)ARG(0);
        *B(c->r[5] + 76) = (uint8_t)ARG(0);
        ARG(0) = (uint32_t)S8(c->r[17] + 4);
        *B(c->r[5] + 46) = (uint8_t)ARG(0);
        *B(c->r[5] + 116) = (uint8_t)ARG(0);
        *B(c->r[5] + 48) = (uint8_t)S8(c->r[17] + 5);
        *B(c->r[5] + 118) = (uint8_t)S8(c->r[17] + 6);
        c->r[7] = 3;
        c->r[6] = (uint32_t)S8(c->r[17] + 7);
        ARG(0) = *B(c->r[16] + 42);
        *B(c->r[5] + 119) = (uint8_t)c->r[6];
        c->r[6] = (uint32_t)S8(c->r[17] + 8);
        *B(c->r[5] + 156) = (uint8_t)c->r[6];
        if (ARG(0) == c->r[7] || ARG(0) == 2) {
            c->r[31] = 0x088D678Cu; f_088DD114(c);
            ARG(0) = (int32_t)c->r[2] < 2;
            if (ARG(0) == 0) {
                ARG(0) = 1; c->r[5] = 0x18;
                *B(c->r[16] + 265) = 1;
                *B(c->r[16] + 266) = 0x18;
            } else {
                ARG(0) = 1;
                *B(c->r[16] + 265) = 0;
                *B(c->r[16] + 266) = 0;
            }
        } else {
            c->r[5] = 2;
            *B(c->r[16] + 265) = 0;
            *B(c->r[16] + 266) = 0;
        }
    } else {
        ARG(0) = 0x09520000u;
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (screen): the attract notice by its +0 phase: 0 sets 60 at +4 and goes on; 1 shows it (0x088E3F98 0)
 * for that long, then 1800 at +4; 2 (0x088E3F98 1) waits for it or a start press (bit 0x100 of
 * 0x08E75BAC) and plays sound 0x2F; 3 waits for 0x088E3F44; 4 clears +8 and 0x08822600; past 4 (or after
 * 4) the next +24 round with +2, +0 and +47 clear; always the 0x08A0104C text at (0x98, 4) (s0 and ra
 * kept at +32, 0x30 frame). */
SFA_FUNC(088D7AC4, attract_notice_steps) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 32) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *H(c->r[16]);
    *W(c->r[29] + 36) = c->r[31];
    c->r[5] = ARG(0) < 5u;
    int next = 0;
    if (c->r[5] == 0) {
        next = 1;
    } else {
        uint32_t ph = ARG(0);
        c->r[1] = ph == 0 || ph >= 3 ? 4 : ph + 1;
        if (ph == 0) {
            c->r[5] = 0x3C;
            *H(c->r[16] + 4) = 0x3C;
            *H(c->r[16]) = (uint16_t)(ph + 1);
            ph = 1;
        }
        if (ph == 1) {
            ARG(0) = 0; c->r[31] = 0x088D7B20u; f_088E3F98(c);
            ARG(0) = (uint32_t)S16(c->r[16] + 4) - 1;
            *H(c->r[16] + 4) = (uint16_t)ARG(0);
            if ((int16_t)ARG(0) == 0) {
                c->r[5] = 0x708;
                *H(c->r[16] + 4) = 0x708;
                *H(c->r[16]) = (uint16_t)(*H(c->r[16]) + 1);
            }
        } else if (ph == 2) {
            ARG(0) = 1; c->r[31] = 0x088D7B5Cu; f_088E3F98(c);
            int go = (*W(0x08E75BA0u + 12) & 0x100) != 0;
            if (!go) {
                ARG(0) = (uint32_t)S16(c->r[16] + 4) - 1;
                *H(c->r[16] + 4) = (uint16_t)ARG(0);
                go = (int16_t)ARG(0) == 0;
            }
            if (go) {
                ARG(0) = 0; c->r[5] = 0x2F; c->r[6] = 0xC0;
                c->r[31] = 0x088D7BA0u; f_0887C4CC(c);
                *H(c->r[16]) = (uint16_t)(*H(c->r[16]) + 1);
            }
        } else if (ph == 3) {
            c->r[31] = 0x088D7BB8u; f_088E3F44(c);
            if (c->r[2] != 0) *H(c->r[16]) = (uint16_t)(*H(c->r[16]) + 1);
        } else {
            *W(c->r[16] + 8) = 0;
            c->r[31] = 0x088D7BD8u; f_08822600(c);
            next = 1;
        }
    }
    if (next) {
        ARG(0) = *H(c->r[16] + 24);
        *H(c->r[16] + 2) = 0;
        *H(c->r[16] + 24) = (uint16_t)(ARG(0) + 1);
        *H(c->r[16]) = 0;
        *B(c->r[16] + 47) = 0;
    }
    ARG(0) = 0x08A0104Cu; c->r[5] = 2; c->r[6] = 0x98; c->r[7] = 4; c->r[8] = 9;
    c->r[31] = 0x088D7C0Cu; f_0880A6CC(c);
    c->r[16] = *W(c->r[29] + 32);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}

/* (fighter): unless paused (+36, +28 of 0x092E1228: 0x08861848) the next phase at +6 with step 0, 60
 * at +0x53, and the CPU's next move: +692 - 1 or a roll of 0x08A70660; outside mode +79 kept, else move
 * 1 rerolled as a roll mod 5 (one on when above 0); move 1 is 5 while paused (+13 or +38 of
 * 0x08E75910); +78 the move and 0x0886163C with its half of 0x08A70670. */
SFA_FUNC(08933D34, cpu_pick_move_c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 0x092E1228u;
    c->r[5] = (uint32_t)S8(c->r[17] + 36);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0 || S8(c->r[17] + 28) != 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x08933E74u; f_08861848(c);
        tail_s0_s1(c);
        return;
    }
    *B(c->r[16] + 7) = 0;
    *B(c->r[16] + 6) = (uint8_t)(*B(c->r[16] + 6) + 1);
    *B(c->r[16] + 0x53) = 0x3C;
    ARG(0) = (uint32_t)(int32_t)(int8_t)((uint32_t)S8(c->r[16] + 692) - 1);
    if ((int32_t)ARG(0) < 0) {
        c->r[31] = 0x08933DA4u; f_08821368(c);
        c->r[5] = 0x08A70660u;
        ARG(0) = (uint32_t)(int32_t)(int8_t)((uint32_t)S8((c->r[2] & 0xF) + c->r[5]) - 1);
    }
    c->r[5] = (uint32_t)S8(c->r[17] + 79);
    if (c->r[5] != 0) {
        c->r[5] = 1;
        if (ARG(0) == c->r[5]) {
            c->r[31] = 0x08933DE0u; f_08821368(c);
            ARG(0) = 5;
            DIV(c, c->r[2], ARG(0));
            ARG(0) = (uint32_t)(int32_t)(int8_t)c->hi;
            if ((int32_t)ARG(0) > 0) ARG(0) = (uint32_t)(int32_t)(int8_t)(ARG(0) + 1);
        }
    }
    *B(c->r[16] + 692) = (uint8_t)ARG(0);
    c->r[6] = (uint32_t)S8(0x08E75910u + 38);
    c->r[5] = (uint32_t)S8(c->r[17] + 13) | c->r[6];
    if (c->r[5] != 0) {
        c->r[5] = 1;
        if (ARG(0) == c->r[5]) ARG(0) = 5;
    }
    c->r[5] = ARG(0) + ARG(0);
    *B(c->r[16] + 78) = (uint8_t)ARG(0);
    c->r[5] = *H(c->r[5] + 0x08A70670u);
    ARG(0) = c->r[16]; c->r[31] = 0x08933E58u; f_0886163C(c);
    tail_s0_s1(c);
}

/* Two copies: (object, +88 the owner): unless paused (+37, +78 of 0x092E1228: 0x088215C4) it rides the
 * owner while the owner is in state 1/0/8 (else the next step at +4), its +0x52 count running down (its
 * end too): 0x088219B0, then placed at the owner plus the pair for +77 / 2 of the table (x turned, facing
 * from +76, flipped when the owner faces left) and 0x088215C4. */
static void ride_owner_at(Cpu *c, uint32_t table, const uint32_t *b) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S8(0x092E1228u + 37);
    c->r[5] = (uint32_t)S8(0x092E1228u + 78);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[6] | c->r[5];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    if (ARG(0) != 0) {
        ARG(0) = c->r[16]; c->r[31] = b[2]; f_088215C4(c);
        tail_s0_s1(c);
        return;
    }
    c->r[17] = *W(c->r[16] + 88);
    int ride = S8(c->r[17] + 76) >= 0 && *B(c->r[17] + 4) == 1 && *B(c->r[17] + 5) == 0 && *B(c->r[17] + 6) == 8;
    if (ride) {
        ARG(0) = c->r[16] + 0x52;
        c->r[5] = (uint32_t)S8(ARG(0)) - 1;
        *B(ARG(0)) = (uint8_t)c->r[5];
        ride = (int8_t)c->r[5] >= 0;
    }
    if (!ride) {
        *B(c->r[16] + 4) = (uint8_t)(*B(c->r[16] + 4) + 1);
        tail_s0_s1(c);
        return;
    }
    ARG(0) = c->r[16]; c->r[31] = b[0]; f_088219B0(c);
    ARG(0) = (uint32_t)(int32_t)(int8_t)((int32_t)S8(c->r[16] + 77) >> 1);
    c->r[7] = table;
    c->r[6] = *B(c->r[17] + 11);
    ARG(0) = ARG(0) + ARG(0) + c->r[7];
    c->r[5] = (uint32_t)S8(c->r[16] + 76);
    if (c->r[6] != 0) {
        *B(c->r[16] + 11) = (uint8_t)(c->r[5] ^ 1);
        *H(c->r[16] + 18) = (uint16_t)((uint32_t)S16(c->r[17] + 18) - (uint32_t)S16(ARG(0)));
    } else {
        *B(c->r[16] + 11) = (uint8_t)c->r[5];
        *H(c->r[16] + 18) = (uint16_t)((uint32_t)S16(c->r[17] + 18) + (uint32_t)S16(ARG(0)));
    }
    c->r[17] = (uint32_t)S16(c->r[17] + 22) + (uint32_t)S16(ARG(0) + 2);
    *H(c->r[16] + 22) = (uint16_t)c->r[17];
    ARG(0) = c->r[16]; c->r[31] = b[1]; f_088215C4(c);
    tail_s0_s1(c);
}

/* (object): the ride with its pairs at 0x08A8442C. */
SFA_FUNC(0895B3B0, ride_owner_442c) {
    static const uint32_t b[3] = { 0x0895B440u, 0x0895B4C0u, 0x0895B4ECu };
    ride_owner_at(c, 0x08A8442Cu, b);
}

/* (object): the same with its pairs at 0x08AA3E18. */
SFA_FUNC(089B36F8, ride_owner_3e18) {
    static const uint32_t b[3] = { 0x089B3788u, 0x089B3808u, 0x089B3834u };
    ride_owner_at(c, 0x08AA3E18u, b);
}

void f_08819498(Cpu *c); void f_0881C354(Cpu *c); void f_0881A8E0(Cpu *c); void f_0881AB28(Cpu *c);
void f_0886EB48(Cpu *c); void f_08822F54(Cpu *c); void f_08863A50(Cpu *c); void f_089B7590(Cpu *c);

/* (tail, a0 the step, s0 the pick, s1 and s3 the two portraits, s2 the state, s4 the menu): the menu's
 * next step at +7; each portrait first takes its look from the pick (+3 = pick + 0x70 / + 0xD0) and
 * then, on its state bit (+123 bits 1 and 4), its animation (s1: 0x08819498 for looks 0x7A and 0x8E,
 * 0x0881C354 for 0x90, else 0x0881A8E0 / 0x0881AB28 by +155 with 0x092E8A00; s3: 0x0881AB28 with
 * 0x092ECE00 / 0x092EDE00 for 0xE5 / 0xF0, else 0x0881A8E0 / 0x0881AB28 by +155 with 0x092ECA00);
 * then s0..s4 and ra back from +16 and the 0x30 frame gone. */
SFA_FUNC(08819EB8, portraits_step_tail) {
    *B(c->r[20] + 7) = (uint8_t)(ARG(0) + 1);
    ARG(0) = *B(c->r[17] + 7);
    if (ARG(0) == 0) {
        c->r[5] = ((uint32_t)S16(c->r[16]) & 0xFF) + 0x70;
        *B(c->r[17] + 3) = (uint8_t)c->r[5];
        *B(c->r[17] + 7) = (uint8_t)(ARG(0) + 1);
    } else if (*B(c->r[18] + 123) & 1) {
        ARG(0) = *B(c->r[17] + 3);
        c->r[5] = 0x7A;
        if (ARG(0) == c->r[5] || ARG(0) == 0x8E) {
            c->r[5] = 0x8E;
            ARG(0) = c->r[17]; c->r[31] = 0x08819EFCu; f_08819498(c);
        } else {
            c->r[5] = ARG(0);
            ARG(0) = 0x092E8A00u;
            c->r[6] = 0x90;
            if (c->r[5] == c->r[6]) {
                c->r[5] = ARG(0); ARG(0) = c->r[17];
                c->r[31] = 0x08819F24u; f_0881C354(c);
            } else if (S8(c->r[17] + 155) != 0) {
                c->r[5] = ARG(0); ARG(0) = c->r[17];
                c->r[31] = 0x08819F44u; f_0881A8E0(c);
            } else {
                c->r[5] = ARG(0); ARG(0) = c->r[17];
                c->r[31] = 0x08819F58u; f_0881AB28(c);
            }
        }
    }
    ARG(0) = *B(c->r[19] + 7);
    if (ARG(0) == 0) {
        c->r[5] = ((uint32_t)S16(c->r[16]) & 0xFF) + 0xD0;
        *B(c->r[19] + 3) = (uint8_t)c->r[5];
        *B(c->r[19] + 7) = (uint8_t)(ARG(0) + 1);
    } else if (*B(c->r[18] + 123) & 4) {
        c->r[5] = *B(c->r[19] + 3);
        ARG(0) = 0x092E8A00u;
        if (c->r[5] == 0xE5) {
            c->r[5] = ARG(0) + 0x4400; ARG(0) = c->r[19];
            c->r[31] = 0x08819FB4u; f_0881AB28(c);
        } else if (c->r[5] == 0xF0) {
            c->r[5] = ARG(0) + 0x5400; ARG(0) = c->r[19];
            c->r[31] = 0x08819FD0u; f_0881AB28(c);
        } else {
            c->r[6] = 0xF0;
            c->r[5] = (uint32_t)S8(c->r[19] + 155);
            ARG(0) += 0x4000;
            int b8 = c->r[5] != 0;
            c->r[5] = ARG(0); ARG(0) = c->r[19];
            if (b8) { c->r[31] = 0x08819FF0u; f_0881A8E0(c); }
            else { c->r[31] = 0x0881A004u; f_0881AB28(c); }
        }
    }
    for (int k = 0; k < 5; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}

/* (entry, +92 the player): the row +10 is shown while within the side's count (0x09517A28 / 0x09517A50
 * by the player's +337), else step 2: the next step, set up (look 7, shown, frame +11 0x0B) at x 0x98
 * (0xE8 on side 1) and 0xA0 less the 0x08A2521C half up, 0x0882196C with the row's character frame of
 * +16 of 0x08A29FC4; +160 0x80 when the other side's +2 is under the row + 1 (s0, s1 and ra kept at
 * +16). */
SFA_FUNC(08883EE4, ranking_row_setup) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *W(c->r[16] + 92);
    c->r[6] = (uint32_t)S8(c->r[5] + 337);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = *B(c->r[16] + 10);
    if (c->r[6] != 0) { c->r[6] = 0x09517A50u; c->r[17] = 0x09517A28u; }
    else { c->r[6] = 0x09517A28u; c->r[17] = 0x09517A50u; }
    c->r[7] = (int32_t)S8(c->r[6]) < (int32_t)ARG(0);
    if (c->r[7] != 0) {
        ARG(0) = 2;
        *B(c->r[16] + 4) = 2;
        tail_s0_s1(c);
        return;
    }
    c->r[8] = 1;
    *B(c->r[16] + 4) = (uint8_t)(*B(c->r[16] + 4) + 1);
    *W(c->r[16] + 148) = 0;
    *H(c->r[16] + 86) = 0xB;
    *W(c->r[16] + 164) = 1;
    *H(c->r[16] + 20) = 0;
    *H(c->r[16] + 16) = 0;
    *H(c->r[16] + 38) = 0;
    *B(c->r[16] + 15) = 0;
    *B(c->r[16] + 14) = 0;
    *B(c->r[16] + 13) = 0;
    *B(c->r[16] + 11) = 0;
    *B(c->r[16] + 9) = 0;
    *H(c->r[16] + 24) = 7;
    *B(c->r[16] + 12) = 0;
    *B(c->r[16] + 78) = 0xFF;
    c->r[7] = (uint32_t)S8(c->r[5] + 337);
    *H(c->r[16] + 18) = c->r[7] != 0 ? 0xE8 : 0x98;
    c->r[5] = (uint32_t)S16(ARG(0) + ARG(0) + 0x08A2521Cu);
    c->r[7] = 0xA0;
    *H(c->r[16] + 22) = (uint16_t)(c->r[7] - c->r[5]);
    *B(c->r[16] + 12) = 0;
    *B(c->r[16] + 13) = 0;
    ARG(0) = (uint32_t)S8(c->r[6] + ARG(0) + 3) << 3;
    c->r[5] = *W(0x08A29FC4u + 16) + ARG(0);
    ARG(0) = c->r[16]; c->r[31] = 0x08883FF8u; f_0882196C(c);
    ARG(0) = *B(c->r[16] + 10) + 1;
    c->r[5] = (uint32_t)S8(c->r[17] + 2);
    ARG(0) = (int32_t)c->r[5] < (int32_t)ARG(0);
    if (ARG(0) == 0) { ARG(0) = 0x80; *B(c->r[16] + 160) = 0x80; }
    else ARG(0) = 0x80;
    tail_s0_s1(c);
}

/* (tail, s3..s6 the four texts, s2 the line, s7 the third line's number, s0 the row offset, fp the
 * rows): the four lines (x 0x68, y 0x98..0xC8; lit (0xB) for lines 9, s7 and 0xB), then the row of seven
 * halves at fp + s0: each from 15 up drawn by its text of 0x08A37B44 at (0xB0, 0x18 + 16 per entry);
 * then s0..s7, fp and ra back from +36 and the 0x50 frame gone. */
SFA_FUNC(088B7778, menu_four_lines_seven_tail) {
    ARG(0) = c->r[19]; c->r[5] = 1; c->r[6] = 0x68; c->r[7] = 0x98; c->r[8] = 0xA;
    c->r[31] = 0x088B7790u; f_0880A6CC(c);
    ARG(0) = c->r[20]; c->r[5] = 1; c->r[6] = 0x68; c->r[7] = 0xA8;
    if (c->r[18] == 9) { c->r[8] = 0xB; c->r[31] = 0x088B77B4u; }
    else { c->r[8] = 0xA; c->r[31] = 0x088B77D0u; }
    f_0880A6CC(c);
    ARG(0) = c->r[21]; c->r[5] = 1; c->r[6] = 0x68; c->r[7] = 0xB8;
    if (c->r[18] == c->r[23]) { c->r[8] = 0xB; c->r[31] = 0x088B77F0u; }
    else { c->r[8] = 0xA; c->r[31] = 0x088B7810u; }
    f_0880A6CC(c);
    ARG(0) = c->r[22]; c->r[5] = 1; c->r[6] = 0x68; c->r[7] = 0xC8;
    if (c->r[18] == 0xB) { c->r[8] = 0xB; c->r[31] = 0x088B7834u; }
    else { c->r[8] = 0xA; c->r[31] = 0x088B7854u; }
    f_0880A6CC(c);
    c->r[30] += c->r[16];
    c->r[17] = 0x08A37B44u;
    c->r[16] = 0;
    do {
        ARG(0) = *H(c->r[30]);
        c->r[5] = (int32_t)ARG(0) < 15;
        c->r[30] += 2;
        if (c->r[5] == 0) {
            ARG(0) = *W((ARG(0) << 2) + c->r[17]);
            c->r[7] = (c->r[16] << 4) + 0x18;
            c->r[5] = 1; c->r[6] = 0xB0; c->r[8] = 0xB;
            c->r[31] = 0x088B7898u; f_0880A6CC(c);
        }
        c->r[16] = (c->r[16] + 1) & 0xFF;
        ARG(0) = (int32_t)c->r[16] < 7;
    } while (ARG(0) != 0);
    for (int k = 0; k < 8; k++) c->r[16 + k] = *W(c->r[29] + 36 + 4 * k);
    c->r[30] = *W(c->r[29] + 68);
    c->r[31] = *W(c->r[29] + 72);
    c->r[29] += 0x50;
}

/* (fighter): +171 clear, +12 -1, the 39-word table of 0x08A840F0 copied to its +416 block, 0x0886EB48
 * (0x15, 0x08A8418C), +86 from +337 and +164 1; in mode 0 (+56 of 0x092E1228) without +373 and with both
 * buttons 0xC0 held it takes the 0x08A8359C move (+0x3D8) and two 0x15 children (+78 0 / 1, kept at +40
 * / +44); then +0x3DC 0x08A8353C. */
SFA_FUNC(08957B00, setup_two_kind15) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *B(c->r[16] + 171) = 0;
    *B(c->r[16] + 12) = 0xFF;
    ARG(0) = *W(c->r[16] + 416);
    c->r[5] = 0x08A840F0u;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = c->r[16] + 0x3D8;
    *W(c->r[29] + 24) = c->r[31];
    for (c->r[6] = 0; c->r[6] < 0x27; c->r[6]++) {
        c->r[7] = *W(c->r[5]);
        *W(ARG(0)) = c->r[7];
        c->r[5] += 4;
        ARG(0) += 4;
    }
    ARG(0) = c->r[16]; c->r[5] = 0x15; c->r[6] = 0x08A8418Cu;
    c->r[31] = 0x08957B68u; f_0886EB48(c);
    *H(c->r[16] + 86) = (uint16_t)S8(c->r[16] + 337);
    c->r[5] = 1;
    *W(c->r[16] + 164) = 1;
    if (S8(c->r[16] + 373) == 0 && S16(0x092E1228u + 56) == 0 && (*H(c->r[16] + 362) & 0xC0) == 0xC0) {
        *W(c->r[17]) = 0x08A8359Cu;
        ARG(0) = 0x15; c->r[5] = 0;
        c->r[31] = 0x08957BC8u; f_08822F54(c);
        ARG(0) = c->r[2];
        c->r[5] = ARG(0);
        if (ARG(0) != 0) {
            *B(c->r[5] + 78) = 0;
            *W(c->r[5] + 88) = c->r[16];
            *W(c->r[16] + 40) = c->r[5];
            *H(c->r[5] + 86) = (uint16_t)S8(c->r[16] + 337);
            *W(c->r[5] + 164) = *W(c->r[16] + 164);
            ARG(0) = 0x15; c->r[5] = 0;
            c->r[31] = 0x08957C04u; f_08822F54(c);
            ARG(0) = c->r[2];
            c->r[5] = 1;
            if (ARG(0) != 0) {
                *B(ARG(0) + 78) = 1;
                *W(ARG(0) + 88) = c->r[16];
                *W(c->r[16] + 44) = ARG(0);
                *H(ARG(0) + 86) = (uint16_t)S8(c->r[16] + 337);
                c->r[5] = *W(c->r[16] + 164);
                *W(ARG(0) + 164) = c->r[5];
            }
        }
    }
    ARG(0) = 0x08A8353Cu;
    *W(c->r[17] + 4) = ARG(0);
    tail_s0_s1(c);
}

/* (fighter): step 3 with +235 set, 0x08863A50, 0x0886CA2C (+194), 0x089B7590, then 0x088D3A64 with the
 * attack for +194 0..2: 0x12.. standing, 0x15.. with +193, 0x18.. in the air (+78), 0x1B.. both. */
SFA_FUNC(089B76F0, attack_by_194_e) {
    static const uint8_t base[4] = { 0x12, 0x15, 0x18, 0x1B };
    static const uint32_t ra[4][3] = {
        { 0x089B775Cu, 0x089B7790u, 0x089B7780u }, { 0x089B77B0u, 0x089B77E4u, 0x089B77D4u },
        { 0x089B780Cu, 0x089B7840u, 0x089B7830u }, { 0x089B7860u, 0x089B7890u, 0x089B78A0u } };
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *B(c->r[16] + 7) = 3;
    *W(c->r[29] + 20) = c->r[31];
    c->r[31] = 0x089B7710u; f_08863A50(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    *B(c->r[16] + 235) = 1;
    ARG(0) = c->r[16]; c->r[31] = 0x089B7724u; f_0886CA2C(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089B772Cu; f_089B7590(c);
    c->r[6] = (uint32_t)S8(c->r[16] + 78);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = (uint32_t)S8(c->r[16] + 193);
    int row = (c->r[6] != 0 ? 2 : 0) + (ARG(0) != 0 ? 1 : 0);
    int32_t k = (int32_t)c->r[5];
    ARG(0) = c->r[16];
    if (k >= 0 && k <= 2) {
        c->r[5] = base[row] + (uint32_t)k;
        c->r[31] = ra[row][k]; f_088D3A64(c);
    }
    frame_s0_out(c);
}

/* (object, count): until the count's +2 reaches its +119 the next step at +4; then each time its +82
 * wait runs out (restarting at +73 - 1) a 0x4D object of kind 1 at a random point of the 0x08AB6B34
 * table (x and y / 16 shifted down by +138), +116 the point's bit 1, +12 -1 and +13/+119/+86/+148 from it
 * (s0..s4 and ra kept at +16, 0x30 frame). */
SFA_FUNC(089DAE60, spawn_4d_random_point) {
    c->r[29] -= 0x30;
    c->r[6] = (uint32_t)(int32_t)(int16_t)(*B(ARG(0) + 119) & 0xFF);
    c->r[5] = (int32_t)(uint32_t)S16(c->r[5] + 2) < (int32_t)c->r[6];
    for (int k = 0; k < 5; k++) *W(c->r[29] + 16 + 4 * k) = c->r[16 + k];
    *W(c->r[29] + 36) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        *B(c->r[16] + 4) = (uint8_t)(*B(c->r[16] + 4) + 1);
    } else {
        ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
        if ((int16_t)ARG(0) < 0) {
            ARG(0) = (uint32_t)S8(c->r[16] + 73) - 1;
            c->r[5] = (uint32_t)S8(c->r[16] + 138);
            *H(c->r[16] + 82) = (uint16_t)ARG(0);
            c->r[17] = (uint32_t)(int32_t)(int8_t)c->r[5];
            c->r[31] = 0x089DAEE4u; f_08821368(c);
            c->r[18] = c->r[2] & 0x3F;
            c->r[20] = 0x08AB6B34u;
            ARG(0) = (uint32_t)S16((c->r[18] << 2) + c->r[20]);
            c->r[19] = (uint32_t)((int32_t)ARG(0) >> 4);
            c->r[19] = (uint32_t)((int32_t)c->r[19] >> (c->r[17] & 31));
            c->r[31] = 0x089DAF0Cu; f_08821368(c);
            c->r[18] = (uint32_t)(int32_t)(int16_t)(c->r[18] + (c->r[2] & 0x3F));
            c->r[5] = (uint32_t)S16((c->r[18] << 2) + c->r[20] + 2);
            c->r[5] = (uint32_t)((int32_t)c->r[5] >> 4);
            c->r[17] = (uint32_t)((int32_t)c->r[5] >> (c->r[17] & 31));
            ARG(0) = 0x4D; c->r[5] = 1;
            c->r[31] = 0x089DAF40u; f_08822EAC(c);
            ARG(0) = c->r[2];
            if (ARG(0) != 0) {
                *H(ARG(0) + 18) = (uint16_t)c->r[19];
                *H(ARG(0) + 22) = (uint16_t)c->r[17];
                *W(ARG(0) + 88) = c->r[16];
                *B(ARG(0) + 116) = (uint8_t)(c->r[18] & 1);
                *B(ARG(0) + 12) = 0xFF;
                *B(ARG(0) + 13) = *B(c->r[16] + 13);
                *B(ARG(0) + 119) = *B(c->r[16] + 119);
                *H(ARG(0) + 86) = *H(c->r[16] + 86);
                c->r[5] = *W(c->r[16] + 148);
                *W(ARG(0) + 148) = c->r[5];
                c->r[6] = 0xFFFFFFFFu;
            }
        }
    }
    for (int k = 0; k < 5; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}

void f_08848654(Cpu *c); void f_0887B1B8(Cpu *c); void f_0886D29C(Cpu *c); void f_08864D40(Cpu *c);
void f_0887C614(Cpu *c); void f_08971DA8(Cpu *c);

/* The same as the end of 0x08849624 (batch 474): 0x08848654 (0x08A13690, 7) and the four values
 * 0x08A137CC (+20 bit 1), 0x08A137D4 (+45), 0x08A137F4 (+46) and 0x08A13804 (the menu's +27) drawn at
 * (0xB0, 0x40 / 0x60 / 0x70 / 0x80); then s0..s2 and ra back from +32 and the 0x30 frame gone. */
static void options_values_draw(Cpu *c) {
    static const uint32_t ra[4] = { 0x088496B8u, 0x088496E4u, 0x08849710u, 0x0884973Cu };
    static const uint32_t tab[4] = { 0x08A137CCu, 0x08A137D4u, 0x08A137F4u, 0x08A13804u };
    static const uint8_t row[4] = { 0x40, 0x60, 0x70, 0x80 };
    ARG(0) = 0x08A13690u; c->r[5] = 7;
    c->r[31] = 0x08849688u; f_08848654(c);
    for (int k = 0; k < 4; k++) {
        uint32_t v = k == 0 ? (*B(c->r[16] + 20) & 1)
                   : k == 1 ? (uint32_t)S8(c->r[17] + 45)
                   : k == 2 ? (uint32_t)S8(c->r[17] + 46)
                   : (uint32_t)S8(c->r[16] + 27);
        ARG(0) = *W((v << 2) + tab[k]);
        c->r[5] = 3; c->r[6] = 0xB0; c->r[7] = row[k]; c->r[8] = 3;
        c->r[31] = ra[k]; f_0880A6CC(c);
    }
    c->r[16] = *W(c->r[29] + 32);
    c->r[17] = *W(c->r[29] + 36);
    c->r[18] = *W(c->r[29] + 40);
    c->r[31] = *W(c->r[29] + 44);
    c->r[29] += 0x30;
}

/* (tail, s0 the menu, s1 the state, s2 the line): line 4 resets the options (+20 bit 1 off, +45 3,
 * +46/+116 1, +48/+118/+27 0, sound 0x39, then +48 and +27 from the menu's +28 and +22 of 0x092E1228
 * from 0x08A13824); then the values drawn as 0x08849624 does. */
SFA_FUNC(08849488, options_reset_tail) {
    ARG(0) = 4;
    if (c->r[18] == ARG(0)) {
        *B(c->r[16] + 20) = (uint8_t)(*B(c->r[16] + 20) & 0xFE);
        *B(c->r[17] + 45) = 3;
        *B(c->r[17] + 116) = 1;
        *B(c->r[17] + 46) = 1;
        *B(c->r[17] + 48) = 0;
        *B(c->r[17] + 118) = 0;
        *B(c->r[16] + 27) = 0;
        ARG(0) = 6; c->r[5] = 0x39; c->r[6] = 0xC0;
        c->r[31] = 0x088494D4u; f_0887C4CC(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 28);
        *B(c->r[17] + 48) = (uint8_t)ARG(0);
        *B(c->r[16] + 27) = (uint8_t)ARG(0);
        *B(0x092E1228u + 22) = *B((uint32_t)S8(c->r[17] + 48) + 0x08A13824u);
    }
    options_values_draw(c);
}

/* (fighter, +92 the opponent): the next step, shown unless +36 of 0x092E1228 is -1, +579 clear; placed
 * 0x80 off the 0x08821330 partner (facing it, 0xC0 + / - 0x80 by whether the opponent is within 192)
 * 0x100 up dropping (-0x4000), airborne with its throw flags cleared and +788 set; 0x0886163C with 0x12
 * (+386 -1) or 0x1B; character 0x1C runs its +416 table (+140) handler; with +373 +485 clear and
 * 0x0887B1B8 (s0..s3 and ra kept at +16, 0x30 frame). */
SFA_FUNC(08860758, drop_in_by_partner) {
    c->r[29] -= 0x30;
    c->r[5] = *B(ARG(0) + 7) + 1;
    *W(c->r[29] + 28) = c->r[19];
    c->r[19] = *W(ARG(0) + 92);
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    c->r[5] = (uint32_t)S8(0x092E1228u + 36);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[18];
    c->r[18] = 0xFFFFFFFFu;
    c->r[17] = 1;
    c->r[16] = ARG(0);
    *W(c->r[29] + 32) = c->r[31];
    if (c->r[5] != c->r[18]) *B(c->r[16] + 1) = 1;
    *B(c->r[16] + 579) = 0;
    ARG(0) = c->r[16]; c->r[31] = 0x088607ACu; f_08821330(c);
    *H(c->r[16] + 18) = (uint16_t)((uint32_t)S16(c->r[2] + 18) + 0xC0);
    ARG(0) = (int32_t)((uint32_t)S16(c->r[19] + 18) - (uint32_t)S16(c->r[2] + 18)) < 192;
    c->r[19] = (uint32_t)S16(c->r[16] + 18);
    if (ARG(0) != 0) {
        *B(c->r[16] + 11) = 0;
        *H(c->r[16] + 18) = (uint16_t)(c->r[19] + 0x80);
    } else {
        *B(c->r[16] + 11) = 1;
        *H(c->r[16] + 18) = (uint16_t)(c->r[19] - 0x80);
    }
    *H(c->r[16] + 22) = 0x100;
    *W(c->r[16] + 96) = 0;
    *W(c->r[16] + 104) = 0;
    *W(c->r[16] + 100) = 0;
    *W(c->r[16] + 108) = 0xFFFFC000u;
    *B(c->r[16] + 73) = 1;
    *B(c->r[16] + 774) = 0;
    for (int k = 480; k <= 484; k++) *B(c->r[16] + k) = 0;
    *B(c->r[16] + 788) = 1;
    c->r[5] = (uint32_t)S8(c->r[16] + 386) == c->r[18] ? 0x12 : 0x1B;
    ARG(0) = c->r[16];
    c->r[31] = c->r[5] == 0x12 ? 0x08860840u : 0x08860854u; f_0886163C(c);
    if (S8(c->r[16] + 338) == 0x1C) {
        c->r[5] = *W(*W(*W(c->r[16] + 416) + 140));
        ARG(0) = c->r[16]; c->r[31] = 0x08860878u; rt_call_indirect(c, c->r[5]);
    }
    if (S8(c->r[16] + 373) != 0) {
        *B(c->r[16] + 485) = 0;
        ARG(0) = c->r[16]; c->r[31] = 0x08860890u; f_0887B1B8(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[19] = *W(c->r[29] + 28);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

/* (fighter): 0x08862004; until it lands coming down 0x08861848; landed it is the round start (phase 2,
 * +543 5, on the floor, faces +697, 0x0886D29C, its round state cleared, +82 0x40C, 0x08864D40, +656 4
 * for character 9 with +540, 0x0887C614) walking in at its 0x08A194E0 speed (turned for the facing and
 * again with +563, step 0x1F then, else 0x1E). */
SFA_FUNC(08860F60, land_round_start) {
    static const uint16_t clear[] = { 73, 235, 126, 125, 560, 561, 562, 127, 626, 624, 625, 588, 595, 591,
                                      688, 270, 592, 770, 596, 671, 538, 539 };
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08860F74u; f_08862004(c);
    ARG(0) = ((int32_t)*W(c->r[16] + 100) < 0) ^ 1;
    c->r[5] = c->r[2] < 1u;
    ARG(0) = c->r[5] | ARG(0);
    if (ARG(0) != 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x08860F98u; f_08861848(c);
        frame_s0_out(c);
        return;
    }
    c->r[5] = (uint32_t)S16(c->r[16] + 132);
    *B(c->r[16] + 6) = 2;
    *B(c->r[16] + 543) = 5;
    *W(c->r[16] + 20) = c->r[5] << 16;
    *B(c->r[16] + 11) = (uint8_t)S8(c->r[16] + 697);
    ARG(0) = c->r[16]; c->r[31] = 0x08860FC8u; f_0886D29C(c);
    for (unsigned k = 0; k < sizeof clear / sizeof clear[0]; k++) *B(c->r[16] + clear[k]) = 0;
    *H(c->r[16] + 778) = 0;
    *W(c->r[16] + 244) = 0;
    *H(c->r[16] + 82) = 0x40C;
    *B(c->r[16] + 656) = 0;
    ARG(0) = c->r[16]; c->r[31] = 0x0886103Cu; f_08864D40(c);
    if (S8(c->r[16] + 338) == 9 && S8(c->r[16] + 540) != 0) *B(c->r[16] + 656) = 4;
    ARG(0) = c->r[16]; c->r[31] = 0x08861064u; f_0887C614(c);
    ARG(0) = *W(((uint32_t)S8(c->r[16] + 338) << 2) + 0x08A194E0u);
    c->r[6] = *B(c->r[16] + 11);
    c->r[5] = 0x1E;
    if (c->r[6] != 0) ARG(0) = 0 - ARG(0);
    c->r[6] = (uint32_t)S8(c->r[16] + 563);
    if (c->r[6] != 0) { ARG(0) = 0 - ARG(0); c->r[5] = 0x1F; }
    *W(c->r[16] + 96) = ARG(0);
    ARG(0) = c->r[16]; c->r[31] = 0x088610ACu; f_0886163C(c);
    frame_s0_out(c);
}

/* (object, +88 the owner, its +92 the target): the next step at +4, 0x08971DA8, shown at the owner
 * 0x48 up, its floor the owner's plus the +0x53 half of 0x08A8E214, flying at the target (+96 the gap
 * plus the 0x08A8E244 word / 64, +100 from 0x08A8E2A4, +108 -0x5800), +86/+164 from the owner; then
 * 0x0882196C with the +0x52 entry of 0x08A8CA14 and 0x088215C4 (s0..s2 and ra kept at +16). */
SFA_FUNC(08970D20, fly_at_target) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(c->r[16] + 88);
    *W(c->r[29] + 24) = c->r[18];
    c->r[18] = *W(c->r[17] + 92);
    *B(c->r[16] + 4) = (uint8_t)(*B(c->r[16] + 4) + 1);
    *W(c->r[29] + 28) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x08970D54u; f_08971DA8(c);
    *B(c->r[16] + 9) = 1;
    *H(c->r[16] + 18) = (uint16_t)S16(c->r[17] + 18);
    c->r[5] = c->r[16] + 0x52;
    *H(c->r[16] + 22) = (uint16_t)((uint32_t)S16(c->r[17] + 22) + 0x48);
    uint32_t k = (uint32_t)S8(c->r[5] + 1);
    *H(c->r[16] + 132) = (uint16_t)((uint32_t)S16(c->r[17] + 132) + (uint32_t)S16(k * 2 + 0x08A8E214u));
    k = (uint32_t)S8(c->r[5] + 1);
    ARG(0) = *W((k << 2) + 0x08A8E244u) + *W(c->r[18] + 16) - *W(c->r[16] + 16);
    *W(c->r[16] + 96) = (uint32_t)((int32_t)ARG(0) >> 6);
    k = (uint32_t)S8(c->r[5] + 1);
    *W(c->r[16] + 100) = *W((k << 2) + 0x08A8E2A4u);
    c->r[6] = 0xFFFFA800u;
    *W(c->r[16] + 104) = 0;
    *W(c->r[16] + 108) = c->r[6];
    *H(c->r[16] + 86) = (uint16_t)S8(c->r[17] + 337);
    *W(c->r[16] + 164) = *W(c->r[17] + 164);
    c->r[5] = *W(((uint32_t)S8(c->r[5]) << 2) + 0x08A8C90Cu + 264);
    ARG(0) = c->r[16]; c->r[31] = 0x08970E48u; f_0882196C(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08970E50u; f_088215C4(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (object, +88 the owner): as 0x08979290 (batch 474) on the first visit (+5): placed 0x60 behind (or
 * 0x240 ahead) of the 0x08821330 fighter running at 0x50000 the owner's way, facing back, 0x0882196C
 * with +192 of 0x08A8E920; then it runs (+16 by +96) until within 80 of the owner (+196), then waits
 * for +75 bit 0x80 (+204), with 0x088219B0 otherwise. */
SFA_FUNC(0897939C, run_to_owner) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 5);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 88);
    if (ARG(0) == 0) {
        *B(c->r[16] + 5) = 1;
        ARG(0) = c->r[16]; c->r[31] = 0x089793CCu; f_08821330(c);
        *H(c->r[16] + 18) = (uint16_t)S16(c->r[2] + 18);
        c->r[5] = *B(c->r[17] + 11);
        ARG(0) = (uint32_t)S16(c->r[16] + 18);
        if (c->r[5] == 0) {
            *H(c->r[16] + 18) = (uint16_t)(ARG(0) - 0x60);
            *W(c->r[16] + 96) = 0x50000;
        } else {
            *H(c->r[16] + 18) = (uint16_t)(ARG(0) + 0x240);
            *W(c->r[16] + 96) = 0xFFFB0000u;
        }
        c->r[17] = *B(c->r[17] + 11) ^ 1;
        *B(c->r[16] + 11) = (uint8_t)c->r[17];
        c->r[5] = *W(0x08A8E920u + 192);
        ARG(0) = c->r[16]; c->r[31] = 0x0897942Cu; f_0882196C(c);
    } else if (ARG(0) == 1) {
        c->r[5] = *W(c->r[16] + 16) + *W(c->r[16] + 96);
        *W(c->r[16] + 16) = c->r[5];
        c->r[5] = (((uint32_t)S16(c->r[16] + 18) - (uint32_t)S16(c->r[17] + 18) + 0x50) & 0xFFFF);
        c->r[5] = (int32_t)c->r[5] < 161;
        ARG(0) += 1;
        if (c->r[5] != 0) {
            *B(c->r[16] + 5) = (uint8_t)ARG(0);
            c->r[5] = *W(0x08A8E920u + 196);
            ARG(0) = c->r[16]; c->r[31] = 0x08979498u; f_0882196C(c);
        } else {
            ARG(0) = c->r[16]; c->r[31] = 0x08979478u; f_088219B0(c);
        }
    } else if (ARG(0) == 2) {
        c->r[5] = (uint32_t)S8(c->r[16] + 75) & 0x80;
        ARG(0) += 1;
        if (c->r[5] != 0) {
            *B(c->r[16] + 5) = (uint8_t)ARG(0);
            c->r[5] = *W(0x08A8E920u + 204);
            ARG(0) = c->r[16]; c->r[31] = 0x089794E0u; f_0882196C(c);
        } else {
            ARG(0) = c->r[16]; c->r[31] = 0x089794C0u; f_088219B0(c);
        }
    } else {
        c->r[5] = 2;
        ARG(0) = c->r[16]; c->r[31] = 0x089794F0u; f_088219B0(c);
    }
    tail_s0_s1(c);
}

/* (fighter): the next step, faces +697, +235 set, 0x08863114, 0x0886CA2C (+194), then 0x088D3A64 with
 * the strength: with +386 at 1 (no +373) +194 * 2 + 6 (one on with pad +290 bit 1 clear, and at +194 2
 * then a step-2 dash at 0x80000 the facing way); otherwise by +194 and +508: 0 is 6 (+508 under 48) or
 * 7, 1 is 8 or 9, 2 is 0xA (under 42) or the dash with 0xB, negatives 1 and others 0. */
SFA_FUNC(089B8D8C, strength_by_508_b) {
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
    ARG(0) = c->r[16]; c->r[31] = 0x089B8DC4u; f_08863114(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; c->r[31] = 0x089B8DD0u; f_0886CA2C(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    int dash = 0;
    if (S8(c->r[16] + 373) == 0 && (uint32_t)S8(c->r[16] + 386) == c->r[17]) {
        c->r[6] = *H(c->r[16] + 290) & 1;
        ARG(0) = c->r[5] + c->r[5] + 6;
        if (c->r[6] == 0) {
            ARG(0) += 1;
            if (c->r[5] == 2) dash = 1;
        }
    } else {
        int32_t k = (int32_t)c->r[5];
        ARG(0) = k < 2;
        if (k == 0) ARG(0) = (int32_t)(uint32_t)S16(c->r[16] + 508) < 48 ? 6 : 7;
        else if (k < 0) ARG(0) = 1;
        else if (k == 1) ARG(0) = (int32_t)(uint32_t)S16(c->r[16] + 508) < 48 ? 8 : 9;
        else if (k == 2) {
            if ((int32_t)(uint32_t)S16(c->r[16] + 508) < 42) ARG(0) = 0xA;
            else { dash = 1; ARG(0) = 0xB; }
        } else ARG(0) = 0;
    }
    if (dash) {
        *B(c->r[16] + 7) = 2;
        *W(c->r[16] + 96) = 0x80000;
        *W(c->r[16] + 104) = 0;
        if (*B(c->r[16] + 11) == 0) *W(c->r[16] + 96) = 0 - *W(c->r[16] + 96);
    }
    c->r[5] = ARG(0);
    ARG(0) = c->r[16]; c->r[31] = 0x089B8EECu; f_088D3A64(c);
    tail_s0_s1(c);
}

void f_0890C634(Cpu *c);

/* (marker): for cursor 0..3 (+20 of 0x08B02E4C) its frame +84 from the bytes of 0x08A3C482 (two per
 * cursor, the second for look +3 1) and x +18 from 0x08A3C49C (+2 for look 1, else +4; 0x20 less for
 * cursor 3 look 1); other cursors leave it. */
SFA_FUNC(088C3734, marker_by_cursor) {
    c->r[5] = (uint32_t)S16(0x08B02E4Cu + 20);
    c->r[6] = (int32_t)c->r[5] < 2;
    int32_t k = (int32_t)c->r[5];
    c->r[6] = k < 3;
    c->r[9] = c->r[5];
    if (k < 0) return;
    if (k > 3) { c->r[5] = 0; return; }
    c->r[6] = 0x08A3C482u;
    c->r[5] = 0x08A3C49Cu;
    int one = *B(ARG(0) + 3) == 1;
    c->r[7] = *B(ARG(0) + 3);
    c->r[8] = 1;
    *H(ARG(0) + 84) = (uint16_t)(*B(c->r[6] + 1 + 2 * (uint32_t)k + (one ? 1 : 0)) & 0xFF);
    c->r[6] = *B(c->r[6] + 1 + 2 * (uint32_t)k + (one ? 1 : 0));
    c->r[5] = (uint32_t)S16(c->r[5] + (one ? 2 : 4));
    if (one && k == 3) c->r[5] -= 0x20;
    *H(ARG(0) + 18) = (uint16_t)c->r[5];
}

/* (fighter): by +7: 0 lands on the floor and arms it (+35 of 0x092E1228 and +0x336 10, 0x0886CA2C (7),
 * 0x08837098, faces +697, step 0x25); 1 waits for +75 to go negative (step 2, +0x33A from +194 + 1,
 * +235 set, step 0x26); 2 runs at 0x80000 the facing way, each +77 hit (cleared) using one of +0x33A
 * (when gone the next step with 0x24); 3 is 0x0890C634. */
SFA_FUNC(0890C42C, dash_hits_steps) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 1;
    if (ARG(0) == 0) {
        *B(c->r[16] + 7) = 1;
        c->r[5] = (uint32_t)S16(c->r[16] + 132);
        *H(c->r[16] + 22) = (uint16_t)c->r[5];
        *B(0x092E1228u + 35) = 0xA;
        c->r[6] = c->r[16] + 0x334;
        *B(c->r[6] + 2) = 0xA;
        ARG(0) = c->r[16]; c->r[5] = 7;
        c->r[31] = 0x0890C47Cu; f_0886CA2C(c);
        ARG(0) = c->r[16]; c->r[31] = 0x0890C484u; f_08837098(c);
        c->r[5] = (uint32_t)S8(c->r[16] + 697);
        *B(c->r[16] + 11) = (uint8_t)c->r[5];
        ARG(0) = c->r[16]; c->r[5] = 0x25;
        c->r[31] = 0x0890C498u; f_088616EC(c);
    } else if (ARG(0) == c->r[5]) {
        c->r[6] = (uint32_t)S8(c->r[16] + 75);
        ARG(0) += 1;
        if ((int32_t)c->r[6] >= 0) {
            ARG(0) = c->r[16]; c->r[31] = 0x0890C4BCu; f_08861848(c);
        } else {
            c->r[6] = (uint32_t)S8(c->r[16] + 194);
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            c->r[6] += 1;
            *B(c->r[16] + 0x33A) = (uint8_t)c->r[6];
            c->r[6] = c->r[16] + 0x334;
            *B(c->r[16] + 235) = (uint8_t)c->r[5];
            ARG(0) = c->r[16]; c->r[5] = 0x26;
            c->r[31] = 0x0890C4E8u; f_088616EC(c);
        }
    } else if (ARG(0) == 2) {
        c->r[5] = 3;
        if (S8(c->r[16] + 77) != 0) {
            *B(c->r[16] + 77) = 0;
            ARG(0) = c->r[16] + 0x334;
            c->r[5] = (uint32_t)S8(ARG(0) + 6) - 1;
            *B(ARG(0) + 6) = (uint8_t)c->r[5];
            if ((int8_t)c->r[5] < 0) {
                c->r[5] = *B(c->r[16] + 7) + 1;
                *B(c->r[16] + 7) = (uint8_t)c->r[5];
                ARG(0) = c->r[16]; c->r[5] = 0x24;
                c->r[31] = 0x0890C558u; f_088616EC(c);
                frame_s0_out(c);
                return;
            }
        }
        c->r[6] = *B(c->r[16] + 11);
        c->r[5] = *W(c->r[16] + 16);
        ARG(0) = 0x80000;
        *W(c->r[16] + 16) = c->r[6] != 0 ? c->r[5] + ARG(0) : c->r[5] - ARG(0);
        ARG(0) = c->r[16]; c->r[31] = 0x0890C578u; f_08861848(c);
    } else {
        c->r[5] = 3;
        if (ARG(0) == c->r[5]) { ARG(0) = c->r[16]; c->r[31] = 0x0890C590u; f_0890C634(c); }
    }
    frame_s0_out(c);
}

/* (fighter): the next step, faces +697, +235 set, 0x08863114; with pad +290 bit 2 +194 1 is step 2 with
 * 0x0886CA2C (1) and 0x1E, +194 2 with +386 step 3 with 0x0886CA2C (2) and 0x21; otherwise 0x0886CA2C
 * (+194) and 0x08861674 with +194 * 2, one on with +386 at 1 (no +373) when +290 bit 1 is clear, else
 * when the +194 half of 0x08A8A834 is under +508, and 0x22 more for a negative +386. */
SFA_FUNC(08962338, attack_by_a834) {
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
    ARG(0) = c->r[16]; c->r[31] = 0x08962370u; f_08863114(c);
    c->r[5] = *H(c->r[16] + 290) & 2;
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    if (c->r[5] != 0) {
        if (ARG(0) == c->r[17]) {
            *B(c->r[16] + 7) = 2;
            ARG(0) = c->r[16]; c->r[5] = 1;
            c->r[31] = 0x089623B0u; f_0886CA2C(c);
            ARG(0) = c->r[16]; c->r[5] = 0x1E;
            c->r[31] = 0x089623BCu; f_08861674(c);
            tail_s0_s1(c);
            return;
        }
        c->r[5] = (uint32_t)S8(c->r[16] + 386);
        if (c->r[5] != 0) {
            c->r[5] = 2;
            if (ARG(0) == c->r[5]) {
                *B(c->r[16] + 7) = 3;
                ARG(0) = c->r[16]; c->r[5] = 2;
                c->r[31] = 0x08962418u; f_0886CA2C(c);
                ARG(0) = c->r[16]; c->r[5] = 0x21;
                c->r[31] = 0x08962424u; f_08861674(c);
                tail_s0_s1(c);
                return;
            }
        }
    }
    c->r[5] = ARG(0);
    ARG(0) = c->r[16]; c->r[31] = 0x089623E4u; f_0886CA2C(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[7] = (uint32_t)S8(c->r[16] + 373);
    c->r[5] = (ARG(0) << 1) & 0xFFFF;
    c->r[6] = (uint32_t)S8(c->r[16] + 386);
    if (c->r[7] == 0 && c->r[6] == c->r[17]) {
        if ((*H(c->r[16] + 290) & 1) == 0) c->r[5] = (c->r[5] + 1) & 0xFFFF;
    } else {
        c->r[7] = 0x08A8A834u;
        c->r[4] = (int32_t)(uint32_t)S16(ARG(0) + ARG(0) + c->r[7]) < (int32_t)(uint32_t)S16(c->r[16] + 508);
        if (c->r[4] != 0) c->r[5] = (c->r[5] + 1) & 0xFFFF;
    }
    if ((int32_t)c->r[6] < 0) c->r[5] = (c->r[5] + 0x22) & 0xFFFF;
    ARG(0) = c->r[16]; c->r[31] = 0x0896249Cu; f_08861674(c);
    tail_s0_s1(c);
}

void f_08876EA0(Cpu *c);

/* Whether one of the 12 objects from base (0x168 apart) is live (+0 1, +136 not negative), on the other
 * side (+121) and within 80 across. */
static int near_foe_in(Cpu *c, uint32_t base) {
    c->r[6] = base;
    for (c->r[18] = 0; (int32_t)c->r[18] < 12; c->r[6] += 0x168) {
        c->r[7] = *B(c->r[6]);
        if (c->r[7] == c->r[17] && S8(c->r[6] + 136) >= 0 && (uint32_t)S8(c->r[6] + 121) != c->r[5]) {
            c->r[7] = (((uint32_t)S16(c->r[6] + 18) - ARG(0) + 0x50) & 0xFFFF);
            c->r[7] = (int32_t)c->r[7] < 160;
            if (c->r[7] != 0) return 1;
        }
        c->r[18] += 1;
        c->r[7] = (int32_t)c->r[18] < 12;
    }
    return 0;
}

/* (fighter): r2 1 when a foe object of either list (0x0950FFB0, 0x09511090) is within 80 across, or one
 * of its four +263 checks of 0x08A17F88 takes by 0x08876EA0; else 0 (s0..s3 and ra kept at +16, 0x30
 * frame). */
SFA_FUNC(08876D3C, foe_near_check) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = (uint32_t)S8(c->r[16] + 121);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[18];
    c->r[18] = 0;
    c->r[17] = 1;
    ARG(0) = (uint32_t)S16(c->r[16] + 18);
    *W(c->r[29] + 28) = c->r[19];
    *W(c->r[29] + 32) = c->r[31];
    int hit = near_foe_in(c, 0x0950FFB0u) || near_foe_in(c, 0x09511090u);
    if (!hit) {
        c->r[19] = 0x08A17F88u;
        for (c->r[18] = 0; (int32_t)c->r[18] < 4; c->r[19] += 4) {
            ARG(0) = (uint32_t)S8(c->r[16] + 263);
            c->r[5] = c->r[17] << (c->r[18] & 31);
            ARG(0) &= c->r[5];
            if (ARG(0) != 0) {
                c->r[5] = *W(c->r[19]);
                ARG(0) = c->r[16]; c->r[31] = 0x08876E48u; f_08876EA0(c);
                if (c->r[2] != 0) { hit = 1; break; }
            }
            c->r[18] += 1;
            ARG(0) = (int32_t)c->r[18] < 4;
        }
    }
    c->r[2] = hit ? c->r[17] : 0;
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[19] = *W(c->r[29] + 28);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

/* (fighter): the next step, faces +697, +235 set, 0x08863114; at +194 1 with pad +290 bit 2 (+386 not
 * negative) a hop (step 2, 0x0886CA2C (1), +96 0x36000 the facing way, +100 0x40000, +108 -0x6000,
 * +123 clear, 0x1F); otherwise 0x0886CA2C (+194) and 0x08861674 with +194 * 2 + 6, one on with +386 at
 * 1 (no +373) when +290 bit 1 is clear, else when the +194 half of 0x08A8A83A is under +508, and 0x22
 * more for a negative +386. */
SFA_FUNC(08962584, attack_or_hop_a83a) {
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
    ARG(0) = c->r[16]; c->r[31] = 0x089625BCu; f_08863114(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 386);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    if ((int32_t)c->r[5] >= 0 && ARG(0) == c->r[17] && (*H(c->r[16] + 290) & 2)) {
        *B(c->r[16] + 7) = 2;
        ARG(0) = c->r[16]; c->r[5] = 1;
        c->r[31] = 0x089625F4u; f_0886CA2C(c);
        *W(c->r[16] + 96) = *B(c->r[16] + 11) != 0 ? 0x36000 : 0xFFFCA000u;
        *W(c->r[16] + 100) = 0x40000;
        *W(c->r[16] + 108) = 0xFFFFA000u;
        *B(c->r[16] + 123) = 0;
        ARG(0) = c->r[16]; c->r[5] = 0x1F;
        c->r[31] = 0x08962638u; f_08861674(c);
        tail_s0_s1(c);
        return;
    }
    c->r[5] = ARG(0);
    ARG(0) = c->r[16]; c->r[31] = 0x0896264Cu; f_0886CA2C(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[7] = (uint32_t)S8(c->r[16] + 373);
    c->r[5] = ((ARG(0) << 1) + 6) & 0xFFFF;
    c->r[6] = (uint32_t)S8(c->r[16] + 386);
    if (c->r[7] == 0 && c->r[6] == c->r[17]) {
        if ((*H(c->r[16] + 290) & 1) == 0) c->r[5] = (c->r[5] + 1) & 0xFFFF;
    } else {
        c->r[7] = 0x08A8A83Au;
        c->r[4] = (int32_t)(uint32_t)S16(ARG(0) + ARG(0) + c->r[7]) < (int32_t)(uint32_t)S16(c->r[16] + 508);
        if (c->r[4] != 0) c->r[5] = (c->r[5] + 1) & 0xFFFF;
    }
    if ((int32_t)c->r[6] < 0) c->r[5] = (c->r[5] + 0x22) & 0xFFFF;
    ARG(0) = c->r[16]; c->r[31] = 0x089626D0u; f_08861674(c);
    tail_s0_s1(c);
}

/* (object, +88 the owner): as 0x0897939C on the first visit with +244 of 0x08A8E920; then it runs (+16
 * by +96) until within 32 of the owner (+216), then waits for +75 bit 0x80 (+192), with 0x088219B0
 * otherwise. */
SFA_FUNC(08979504, run_to_owner_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 5);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 88);
    if (ARG(0) == 0) {
        *B(c->r[16] + 5) = 1;
        ARG(0) = c->r[16]; c->r[31] = 0x08979534u; f_08821330(c);
        *H(c->r[16] + 18) = (uint16_t)S16(c->r[2] + 18);
        c->r[5] = *B(c->r[17] + 11);
        ARG(0) = (uint32_t)S16(c->r[16] + 18);
        if (c->r[5] == 0) {
            *H(c->r[16] + 18) = (uint16_t)(ARG(0) - 0x60);
            *W(c->r[16] + 96) = 0x50000;
        } else {
            *H(c->r[16] + 18) = (uint16_t)(ARG(0) + 0x240);
            *W(c->r[16] + 96) = 0xFFFB0000u;
        }
        c->r[17] = *B(c->r[17] + 11) ^ 1;
        *B(c->r[16] + 11) = (uint8_t)c->r[17];
        c->r[5] = *W(0x08A8E920u + 244);
        ARG(0) = c->r[16]; c->r[31] = 0x08979594u; f_0882196C(c);
        tail_s0_s1(c);
        return;
    }
    c->r[6] = *W(c->r[16] + 16);
    c->r[7] = 1;
    c->r[5] = c->r[6] + *W(c->r[16] + 96);
    *W(c->r[16] + 16) = c->r[5];
    if (ARG(0) == c->r[7]) {
        c->r[5] = (((uint32_t)S16(c->r[16] + 18) - (uint32_t)S16(c->r[17] + 18)) & 0xFFFF) + 0x20;
        c->r[5] = (int32_t)c->r[5] < 65;
        ARG(0) += 1;
        if (c->r[5] != 0) {
            *B(c->r[16] + 5) = (uint8_t)ARG(0);
            c->r[5] = *W(0x08A8E920u + 216);
            ARG(0) = c->r[16]; c->r[31] = 0x089795FCu; f_0882196C(c);
        } else {
            ARG(0) = c->r[16]; c->r[31] = 0x089795DCu; f_088219B0(c);
        }
    } else if (ARG(0) == 2) {
        c->r[6] = (uint32_t)S8(c->r[16] + 75);
        c->r[5] = c->r[6] & 0x80;
        ARG(0) += 1;
        if (c->r[5] != 0) {
            *B(c->r[16] + 5) = (uint8_t)ARG(0);
            c->r[5] = *W(0x08A8E920u + 192);
            ARG(0) = c->r[16]; c->r[31] = 0x0897964Cu; f_0882196C(c);
        } else {
            ARG(0) = c->r[16]; c->r[31] = 0x0897962Cu; f_088219B0(c);
        }
    } else {
        c->r[6] = 2;
        ARG(0) = c->r[16]; c->r[31] = 0x0897965Cu; f_088219B0(c);
    }
    tail_s0_s1(c);
}
