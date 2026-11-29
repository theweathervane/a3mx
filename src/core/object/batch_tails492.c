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
void f_088054F0(Cpu *c); void f_08805530(Cpu *c); void f_0880A6CC(Cpu *c); void f_08817834(Cpu *c);
void f_0881CE4C(Cpu *c); void f_08821044(Cpu *c); void f_088215C4(Cpu *c); void f_0882196C(Cpu *c);
void f_08821AA8(Cpu *c); void f_088222C4(Cpu *c); void f_0882235C(Cpu *c); void f_08822934(Cpu *c);
void f_08822EAC(Cpu *c); void f_08823304(Cpu *c); void f_08826EC4(Cpu *c); void f_088370D8(Cpu *c);
void f_0886163C(Cpu *c); void f_08861674(Cpu *c); void f_088616EC(Cpu *c); void f_08861848(Cpu *c);
void f_08861A38(Cpu *c); void f_08861BE8(Cpu *c); void f_08862004(Cpu *c); void f_08864740(Cpu *c);
void f_0886B144(Cpu *c); void f_0886B2A4(Cpu *c); void f_0886C6EC(Cpu *c); void f_0886D3E0(Cpu *c);
void f_0886D440(Cpu *c); void f_0886DDCC(Cpu *c); void f_0886DEC8(Cpu *c); void f_08879C00(Cpu *c);
void f_0887B1A8(Cpu *c); void f_0887B6B8(Cpu *c); void f_0887B7CC(Cpu *c); void f_0887C408(Cpu *c);
void f_0887C614(Cpu *c); void f_0887C6E4(Cpu *c); void f_0887CDD0(Cpu *c); void f_088823E0(Cpu *c);
void f_08883B08(Cpu *c); void f_088CD7E4(Cpu *c); void f_088D31EC(Cpu *c); void f_088D363C(Cpu *c);
void f_088D3EC0(Cpu *c); void f_088D59F4(Cpu *c); void f_088DD124(Cpu *c); void f_088E4988(Cpu *c);
void f_088F58B4(Cpu *c); void f_088F7B2C(Cpu *c); void f_08909AF8(Cpu *c); void f_08913038(Cpu *c);
void f_08920E3C(Cpu *c); void f_089238A0(Cpu *c); void f_0893005C(Cpu *c); void f_089351BC(Cpu *c);
void f_08938C40(Cpu *c); void f_0893909C(Cpu *c); void f_0893949C(Cpu *c); void f_0893F894(Cpu *c);
void f_0894FDDC(Cpu *c); void f_089524C4(Cpu *c); void f_08953738(Cpu *c); void f_0895A798(Cpu *c);
void f_0896F6A8(Cpu *c); void f_08973780(Cpu *c); void f_0898820C(Cpu *c); void f_089886D8(Cpu *c);
void f_089A1C84(Cpu *c); void f_089A84DC(Cpu *c); void f_089AAF64(Cpu *c); void f_089B2AE0(Cpu *c);
void f_089CA098(Cpu *c); void f_089CF024(Cpu *c); void f_089D5618(Cpu *c); void f_089D6D00(Cpu *c);
void f_089D6EA4(Cpu *c); void f_089D8C40(Cpu *c); void f_089D9864(Cpu *c); void f_089DBF10(Cpu *c);
void f_089DC544(Cpu *c); void f_089DC84C(Cpu *c); void f_089E11C8(Cpu *c); void f_089F31AC(Cpu *c);
static void out76_b83(Cpu *c, uint32_t gdx, uint32_t glk, uint32_t gb, uint32_t adx, uint32_t alk,
                      uint32_t ab, void (*fn)(Cpu *), uint32_t b2, uint32_t b3) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 76);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 0xFFFFFFFFu;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 237) = (uint8_t)c->r[5];
        ARG(0) = c->r[16] + 0x53;
        c->r[5] = 0x1E;
        *B(ARG(0)) = (uint8_t)c->r[5];
        ARG(0) = (uint32_t)S8(c->r[16] + 73);
        int ground = ARG(0) == 0;
        ARG(0) = c->r[16];
        if (ground) { c->r[5] = gdx; c->r[6] = glk; c->r[31] = gb; f_088823E0(c); }
        else { c->r[5] = adx; c->r[6] = alk; c->r[31] = ab; f_088823E0(c); }
        ARG(0) = c->r[16]; c->r[31] = b2; fn(c);
    }
    ARG(0) = c->r[16]; c->r[31] = b3; f_08861848(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* As until_step2, with 0x08821AA8 before 0x088215C4. */
static void until_step2_aa8(Cpu *c, void (*a)(Cpu *), uint32_t ba, void (*b)(Cpu *), uint32_t bb,
                            uint32_t bm, uint32_t be) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 119) & 0xFF;
    c->r[7] = (uint32_t)S16(c->r[5] + 2);
    c->r[6] = (uint32_t)((int32_t)(c->r[6] << 16) >> 16);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[6] = (int32_t)c->r[7] < (int32_t)c->r[6];
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[5];
    if (c->r[6] != 0) {
        c->r[5] = *B(c->r[16] + 5);
        c->r[6] = 1;
        if (c->r[5] == 0) { c->r[5] = ARG(0); ARG(0) = c->r[16]; c->r[31] = ba; a(c); }
        else {
            int one = c->r[5] == c->r[6];
            c->r[5] = ARG(0);
            if (one) { ARG(0) = c->r[16]; c->r[31] = bb; b(c); }
        }
        ARG(0) = c->r[16]; c->r[31] = bm; f_08821AA8(c);
        ARG(0) = c->r[16]; c->r[31] = be; f_088215C4(c);
    } else {
        ARG(0) = 2;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* The fade: 0x08E75C44 from 0xFF down by 15 a frame (0x088054F0 (1) each) while 0x08E7596C is set
 * (cleared at the end); then 0x08E7596D cleared and 0x08805530. */
SFA_FUNC(0880ADF0, fade_out_wait) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 0x08E75910u;
    ARG(0) = 0xFFFFFFFFu;
    *B(c->r[17] + 92) = (uint8_t)ARG(0);
    *W(c->r[29] + 16) = c->r[16];
    ARG(0) = 0xFF;
    c->r[16] = 0x08E70000u;
    *H(c->r[16] + 23620) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)S8(c->r[17] + 92);
    *W(c->r[29] + 24) = c->r[31];
    while (ARG(0) != 0) {
        ARG(0) = 1; c->r[31] = 0x0880AE30u; f_088054F0(c);
        ARG(0) = (uint32_t)S16(c->r[16] + 23620) - 15;
        *H(c->r[16] + 23620) = (uint16_t)ARG(0);
        ARG(0) = (uint32_t)S16(c->r[16] + 23620);
        if ((int32_t)ARG(0) < 0) {
            *H(c->r[16] + 23620) = 0;
            *B(c->r[17] + 92) = 0;
        }
        ARG(0) = (uint32_t)S8(c->r[17] + 92);
    }
    *B(c->r[17] + 93) = 0;
    c->r[31] = 0x0880AE64u; f_08805530(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (menu, side): without the 0x09517E24 record 0x08826EC4; with it the page (+8) on, the side
 * readied (+15 / +43 / +72 cleared, +66 set), then sound 0x10A with 0x088222C4 / 0x0882235C when
 * the record's +12 is set, else 0x08826EC4 and the side's +59 cleared. */
SFA_FUNC(08827140, side_ready_page) {
    c->r[29] -= 0x20;
    c->r[6] = 0x09517A78u;
    c->r[7] = *W(c->r[6] + 940);
    *W(c->r[29] + 20) = c->r[31];
    if (c->r[7] == 0) { c->r[31] = 0x08827164u; f_08826EC4(c); }
    else {
        c->r[7] = *H(ARG(0) + 8);
        c->r[8] = 1;
        c->r[7] += 1;
        *H(ARG(0) + 8) = (uint16_t)c->r[7];
        *B(c->r[5] + 15) = 0;
        *B(ARG(0) + 43) = 0;
        *B(ARG(0) + 72) = 0;
        *B(c->r[5] + 66) = (uint8_t)c->r[8];
        c->r[6] = *W(c->r[6] + 940);
        c->r[6] = *W(c->r[6] + 12);
        if (c->r[6] != 0) {
            ARG(0) = 0x10A; c->r[31] = 0x088271A4u; f_0887C6E4(c);
            c->r[31] = 0x088271ACu; f_088222C4(c);
            c->r[31] = 0x088271B4u; f_0882235C(c);
        } else {
            *W(c->r[29] + 16) = c->r[5];
            c->r[31] = 0x088271C8u; f_08826EC4(c);
            ARG(0) = *W(c->r[29] + 16);
            *B(ARG(0) + 59) = 0;
        }
    }
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x0887B7CC when 0x0887B6B8 is set; else 0x0887B1A8 unless its owner (+92) has +536 set
 * and a live target (+228, +4 set) that 0x08879C00 (its +296) puts above +490. */
SFA_FUNC(0887A754, target_check_b1a8) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0887A768u; f_0887B6B8(c);
    if (c->r[2] != 0) { ARG(0) = c->r[16]; c->r[31] = 0x0887A778u; f_0887B7CC(c); goto done; }
    ARG(0) = *W(c->r[16] + 92);
    c->r[5] = *B(ARG(0) + 536);
    if (c->r[5] == 0) { ARG(0) = c->r[16]; c->r[31] = 0x0887A794u; f_0887B1A8(c); goto done; }
    ARG(0) = *W(ARG(0) + 228);
    if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = 0x0887A7ACu; f_0887B1A8(c); goto done; }
    c->r[5] = *B(ARG(0) + 4);
    {
        int live = c->r[5] != 0;
        c->r[5] = ARG(0);
        if (!live) { ARG(0) = c->r[16]; c->r[31] = 0x0887A7C4u; f_0887B1A8(c); goto done; }
    }
    c->r[6] = *W(c->r[5] + 296);
    ARG(0) = c->r[16]; c->r[31] = 0x0887A7D8u; f_08879C00(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 490);
    ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[2];
    if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = 0x0887A7F0u; f_0887B1A8(c); }
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): its +74 frame count down; at 0 the next 3-byte script entry (+28 by +75 * 3) sets the
 * count (+74), the look (+84) and the step (+75); then 0x08883B08 and 0x088215C4. */
SFA_FUNC(08883A80, script_step3) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = (uint32_t)S8(c->r[16] + 74);
    ARG(0) = *W(c->r[16] + 28);
    c->r[5] -= 1;
    c->r[6] = c->r[5] << 24;
    *B(c->r[16] + 74) = (uint8_t)c->r[5];
    c->r[5] = (uint32_t)((int32_t)c->r[6] >> 24);
    *W(c->r[29] + 20) = c->r[31];
    if (c->r[5] == 0) {
        c->r[5] = (uint32_t)S8(c->r[16] + 75);
        c->r[6] = c->r[5] + c->r[5];
        c->r[5] += c->r[6];
        ARG(0) += c->r[5];
        *W(c->r[16] + 28) = ARG(0);
        c->r[5] = *B(ARG(0));
        ARG(0) += 1;
        *B(c->r[16] + 74) = (uint8_t)c->r[5];
        c->r[5] = *B(ARG(0)) & 0xFF;
        ARG(0) += 1;
        *H(c->r[16] + 84) = (uint16_t)c->r[5];
        ARG(0) = *B(ARG(0));
        *B(c->r[16] + 75) = (uint8_t)ARG(0);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08883AF0u; f_08883B08(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08883AF8u; f_088215C4(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (tail, s0 the screen): its palettes (+0x100.. +0x280) copied from 0x09335A60.., 0x092E0980 set,
 * 0x0881CE4C (0, 1) and sound 0x107; s0..s2 and ra restored from the 0x20 frame. */
SFA_FUNC(088BC3C0, screen_palettes_tail) {
    ARG(0) = c->r[16] + 0x100; c->r[6] = 0x10; c->r[5] = 0x09335A60u; c->r[31] = 0x088BC3D4u; f_089E11C8(c);
    ARG(0) = c->r[16] + 0x120; c->r[6] = 0x10; c->r[5] = 0x09335AC0u; c->r[31] = 0x088BC3E8u; f_089E11C8(c);
    ARG(0) = c->r[16] + 0x140; c->r[6] = 0x10; c->r[5] = 0x09335A80u; c->r[31] = 0x088BC3FCu; f_089E11C8(c);
    ARG(0) = c->r[16] + 0x160; c->r[6] = 0x20; c->r[5] = 0x09335AE0u; c->r[31] = 0x088BC410u; f_089E11C8(c);
    ARG(0) = c->r[16] + 0x280; c->r[6] = 0x10; c->r[5] = 0x09335B60u; c->r[31] = 0x088BC424u; f_089E11C8(c);
    ARG(0) = 1;
    c->r[5] = 0x092E0000u;
    *W(c->r[5] + 2432) = ARG(0);
    ARG(0) = 0;
    c->r[5] = 1; c->r[31] = 0x088BC43Cu; f_0881CE4C(c);
    ARG(0) = 0x107; c->r[31] = 0x088BC444u; f_0887C6E4(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (tail, a0 the step, s0 the screen): below 2 the step (+1) on and 0x08817834 (0, 1, or 4 with
 * 0x08A05898 set); at 2 0x08822934, 0x08823304, 0x088CD7E4 and the screen reset; s0..s2 and ra
 * restored from the 0x20 frame. */
SFA_FUNC(088CC928, screen_step_tail) {
    c->r[5] = (int32_t)ARG(0) < 2;
    if (c->r[5] != 0) {
        ARG(0) += 1;
        *B(c->r[16] + 1) = (uint8_t)ARG(0);
        ARG(0) = *W(0x08A05898u);
        int set = ARG(0) != 0;
        ARG(0) = 0;
        if (set) { c->r[5] = 4; c->r[31] = 0x088CCA20u; f_08817834(c); }
        else { c->r[5] = 1; c->r[31] = 0x088CCA10u; f_08817834(c); }
    } else {
        ARG(0) = (int32_t)ARG(0) < 3;
        if (ARG(0) != 0) {
            c->r[31] = 0x088CCA30u; f_08822934(c);
            c->r[31] = 0x088CCA38u; f_08823304(c);
            c->r[31] = 0x088CCA40u; f_088CD7E4(c);
            ARG(0) = 0x08E75910u;
            *H(ARG(0) + 4) = 0;
            *B(c->r[16] + 1) = 0;
            *B(c->r[16] + 9) = 0;
        }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* The 0x08A3F798 message from the 0x08A015C0 text with 0x088DD124 + 1 (through 0x088E4988 when
 * 0x088D59F4 (0x09523980) is set), drawn at (1, 0x78, 4, 0xB). */
SFA_FUNC(088EC9B8, draw_count_msg) {
    c->r[29] -= 0x30;
    ARG(0) = 0x09520000u;
    *W(c->r[29] + 32) = c->r[16];
    *W(c->r[29] + 36) = c->r[17];
    *W(c->r[29] + 40) = c->r[31];
    ARG(0) += 0x3980; c->r[31] = 0x088EC9D4u; f_088D59F4(c);
    c->r[17] = 0x08A3F798u;
    c->r[16] = 0x08A015C0u;
    if (c->r[2] != 0) {
        c->r[31] = 0x088EC9F0u; f_088DD124(c);
        ARG(0) = c->r[2]; c->r[31] = 0x088EC9F8u; f_088E4988(c);
        c->r[6] = c->r[2] + 1;
        ARG(0) = c->r[17];
        c->r[5] = c->r[16]; c->r[31] = 0x088ECA08u; f_089F31AC(c);
    } else {
        c->r[31] = 0x088ECA18u; f_088DD124(c);
        c->r[6] = c->r[2] + 1;
        ARG(0) = c->r[17];
        c->r[5] = c->r[16]; c->r[31] = 0x088ECA28u; f_089F31AC(c);
    }
    ARG(0) = c->r[17];
    c->r[5] = 1; c->r[6] = 0x78; c->r[7] = 4; c->r[8] = 0xB;
    c->r[31] = 0x088ECA40u; f_0880A6CC(c);
    c->r[16] = *W(c->r[29] + 32);
    c->r[17] = *W(c->r[29] + 36);
    c->r[31] = *W(c->r[29] + 40);
    c->r[29] += 0x30;
}

/* (fighter): +696 cleared; landing when 0x089524C4 is negative and y has reached the floor: state 4
 * (+7), y at the floor, grounded, facing flipped for +194 2, 0x0887C614 and 0x08861674 (0x22); else
 * 0x08861848. */
SFA_FUNC(0894F078, land_move22) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    *B(c->r[16] + 696) = 0;
    c->r[31] = 0x0894F090u; f_089524C4(c);
    int land = 0;
    if ((int32_t)c->r[2] < 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
        land = c->r[5] == 0;
        c->r[5] = 4;
    }
    if (land) {
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        *H(c->r[16] + 20) = 0;
        ARG(0) = (uint32_t)S8(c->r[16] + 194);
        c->r[5] = 2;
        *B(c->r[16] + 73) = 0;
        if (ARG(0) == c->r[5]) {
            ARG(0) = *B(c->r[16] + 11) ^ 1;
            *B(c->r[16] + 11) = (uint8_t)ARG(0);
        }
        ARG(0) = c->r[16]; c->r[31] = 0x0894F0DCu; f_0887C614(c);
        ARG(0) = c->r[16];
        c->r[5] = 0x22; c->r[31] = 0x0894F0E8u; f_08861674(c);
    } else { ARG(0) = c->r[16]; c->r[31] = 0x0894F0F8u; f_08861848(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 1 when, with +386 clear, 0x0886C6EC is set: 0x0894FDDC, reset to state 1/0/8/0 (+236 7,
 * +235 set, facing from +697) and 0x0886D3E0; else 0. */
SFA_FUNC(0894F9F8, try_reset_8) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 386);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 0;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x0894FA20u; f_0886C6EC(c);
        if (c->r[2] != 0) {
            c->r[17] = 1;
            ARG(0) = c->r[16]; c->r[31] = 0x0894FA34u; f_0894FDDC(c);
            ARG(0) = 1;
            *B(c->r[16] + 4) = (uint8_t)ARG(0);
            ARG(0) = 8;
            *B(c->r[16] + 5) = 0;
            *B(c->r[16] + 6) = (uint8_t)ARG(0);
            ARG(0) = 7;
            *B(c->r[16] + 7) = 0;
            *B(c->r[16] + 236) = (uint8_t)ARG(0);
            c->r[5] = 1;
            ARG(0) = (uint32_t)S8(c->r[16] + 697);
            *B(c->r[16] + 235) = (uint8_t)c->r[5];
            *B(c->r[16] + 11) = (uint8_t)ARG(0);
            ARG(0) = c->r[16]; c->r[31] = 0x0894FA6Cu; f_0886D3E0(c);
        }
    }
    c->r[2] = c->r[17];
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

SFA_FUNC(0895995C, out76_a798) { out76_b83(c, 0x13, 0x33, 0x089599B4u, 0xFFFFFFFDu, 0x41, 0x089599C8u, f_0895A798, 0x089599D0u, 0x089599D8u); }
SFA_FUNC(0896D098, out76_f6a8) { out76_b83(c, 1, 0x49, 0x0896D104u, 0xFFFFFFFBu, 0x44, 0x0896D0F0u, f_0896F6A8, 0x0896D10Cu, 0x0896D114u); }

/* (fighter): with +77 set 0x0886B2A4, +282 cleared, the state (+7) on and a hop (x 2 by facing,
 * +100 1, y -0x6000, airborne); then 0x08861848. */
SFA_FUNC(0897565C, hop_b2a4) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) { ARG(0) = c->r[16]; c->r[31] = 0x0897567Cu; f_08861848(c); }
    else {
        ARG(0) = c->r[16]; c->r[31] = 0x0897568Cu; f_0886B2A4(c);
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 282) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = 0x10000;
        c->r[5] = 0xFFFFA000u;
        *W(c->r[16] + 100) = ARG(0);
        *W(c->r[16] + 108) = c->r[5];
        ARG(0) = 1;
        *W(c->r[16] + 104) = 0;
        *B(c->r[16] + 73) = (uint8_t)ARG(0);
        c->r[5] = *B(c->r[16] + 11);
        ARG(0) = 0xFFFE0000u;
        if (c->r[5] != 0) ARG(0) = 0x20000;
        *W(c->r[16] + 96) = ARG(0);
        ARG(0) = c->r[16]; c->r[31] = 0x089756D4u; f_08861848(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): at +192 2 0x089A1C84; else the state's (+7) handler (0x08A9C110 table, or 0x08A9C12C with
 * +193 set) then 0x0886DDCC (or 0x0886DEC8). */
SFA_FUNC(089A1684, by_state_table) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 192);
    c->r[6] = 2;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == c->r[6]) { ARG(0) = c->r[16]; c->r[31] = 0x089A16A8u; f_089A1C84(c); }
    else {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S8(c->r[16] + 193);
        int alt = c->r[5] != 0;
        ARG(0) <<= 2;
        if (!alt) {
            c->r[5] = 0x08A9C110u;
            ARG(0) += c->r[5];
            c->r[5] = *W(ARG(0));
            ARG(0) = c->r[16]; c->r[31] = 0x089A16D8u; rt_call_indirect(c, c->r[5]);
            ARG(0) = c->r[16]; c->r[31] = 0x089A16E0u; f_0886DDCC(c);
        } else {
            c->r[5] = 0x08A9C12Cu;
            ARG(0) += c->r[5];
            c->r[5] = *W(ARG(0));
            ARG(0) = c->r[16]; c->r[31] = 0x089A1700u; rt_call_indirect(c, c->r[5]);
            ARG(0) = c->r[16]; c->r[31] = 0x089A1708u; f_0886DEC8(c);
        }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

SFA_FUNC(089B1CB0, out76_2ae0) { out76_b83(c, 0x13, 0x33, 0x089B1D08u, 0xFFFFFFFDu, 0x41, 0x089B1D1Cu, f_089B2AE0, 0x089B1D24u, 0x089B1D2Cu); }

/* (obj): 0x089CA098; without +77 0x088D3EC0; with it the +828 wait counts down, and once out its
 * owner (+92) gets 0x088D31EC, 0x088D3EC0 and 0x088D363C (-0x40): at 1 the obj's +74 set, state
 * (+7) on and 0x088D3EC0. */
SFA_FUNC(089C9184, wait_then_owner) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 92);
    c->r[31] = 0x089C91A0u; f_089CA098(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = 0x089C91B4u; f_088D3EC0(c); }
    else {
        ARG(0) = *W(c->r[16] + 828);
        int out = ARG(0) == 0;
        ARG(0) -= 1;
        if (!out) *W(c->r[16] + 828) = ARG(0);
        else {
            ARG(0) = c->r[17]; c->r[31] = 0x089C91D4u; f_088D31EC(c);
            ARG(0) = c->r[17]; c->r[31] = 0x089C91DCu; f_088D3EC0(c);
            ARG(0) = c->r[17];
            c->r[5] = 0xFFFFFFC0u; c->r[31] = 0x089C91E8u; f_088D363C(c);
            c->r[17] = 1;
            if (c->r[2] == c->r[17]) {
                ARG(0) = *B(c->r[16] + 7);
                *B(c->r[16] + 74) = (uint8_t)c->r[17];
                ARG(0) += 1;
                *B(c->r[16] + 7) = (uint8_t)ARG(0);
                ARG(0) = c->r[16]; c->r[31] = 0x089C920Cu; f_088D3EC0(c);
            }
        }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj): 0x08821044; the step (+104) dropped once falling slower than -2; 0x089CF024; on the
 * ground (+78 clear) the step (+5) on with speed 1, step -0.5 and +92 -1.0; then 0x08821AA8. */
SFA_FUNC(089D1D1C, move_bounce_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089D1D30u; f_08821044(c);
    ARG(0) = *W(c->r[16] + 104);
    if (ARG(0) != 0) {
        ARG(0) = *W(c->r[16] + 96);
        c->r[5] = 0xFFFE0000u;
        ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
        if (ARG(0) == 0) *W(c->r[16] + 104) = 0;
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089D1D5Cu; f_089CF024(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 78);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 5);
        c->r[5] = 0x10000;
        ARG(0) += 1;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
        ARG(0) = 0xFFFF8000u;
        *W(c->r[16] + 96) = c->r[5];
        *W(c->r[16] + 104) = ARG(0);
        ARG(0) = c->r[16] + 0x58;
        c->r[5] = 0xFFFF0000u;
        *W(ARG(0) + 4) = c->r[5];
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089D1D98u; f_08821AA8(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj, counter): once the count reaches +80 the step (+5) on, +126 cleared, +78 set and
 * 0x089D8C40 (0), the step 5 when 0x089D5618 is set; before then 0x08821AA8. */
SFA_FUNC(089D53A8, at_count_8c40) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S16(c->r[5] + 2);
    c->r[6] = (uint32_t)S8(ARG(0) + 80);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (int32_t)c->r[5] < (int32_t)c->r[6];
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) != 0) { ARG(0) = c->r[16]; c->r[31] = 0x089D5428u; f_08821AA8(c); }
    else {
        ARG(0) = *B(c->r[16] + 5);
        c->r[5] = 1;
        ARG(0) += 1;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
        *B(c->r[16] + 126) = 0;
        *B(c->r[16] + 78) = (uint8_t)c->r[5];
        ARG(0) = c->r[16]; c->r[31] = 0x089D53ECu; f_089D5618(c);
        int set = c->r[2] != 0;
        ARG(0) = 5;
        if (set) {
            *B(c->r[16] + 5) = (uint8_t)ARG(0);
            ARG(0) = c->r[16];
            c->r[5] = 0; c->r[31] = 0x089D5418u; f_089D8C40(c);
        } else {
            ARG(0) = c->r[16];
            c->r[5] = 0; c->r[31] = 0x089D5400u; f_089D8C40(c);
        }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj, counter): 0x08821AA8; with +77 negative 0x089D6D00 (obj, counter); else (with +77 and +76
 * set: +76 cleared, +82 5 and 0x089D9864 (0)) 0x089D6EA4 and, with +77 still set, 0x088215C4. */
SFA_FUNC(089D6C68, step_6ea4) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = ARG(0);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = c->r[5];
    c->r[31] = 0x089D6C84u; f_08821AA8(c);
    ARG(0) = (uint32_t)S8(c->r[17] + 77);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = c->r[17];
        c->r[5] = c->r[16]; c->r[31] = 0x089D6CECu; f_089D6D00(c);
    } else {
        if ((int32_t)ARG(0) > 0) {
            ARG(0) = (uint32_t)S8(c->r[17] + 76);
            if (ARG(0) != 0) {
                *B(c->r[17] + 76) = 0;
                ARG(0) = 5;
                c->r[6] = (uint32_t)S8(c->r[17] + 138);
                *H(c->r[17] + 82) = (uint16_t)ARG(0);
                ARG(0) = c->r[17];
                c->r[5] = 0; c->r[31] = 0x089D6CC0u; f_089D9864(c);
            }
        }
        ARG(0) = c->r[17]; c->r[31] = 0x089D6CC8u; f_089D6EA4(c);
        ARG(0) = (uint32_t)S8(c->r[17] + 77);
        if (ARG(0) != 0) { ARG(0) = c->r[17]; c->r[31] = 0x089D6CDCu; f_088215C4(c); }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj): while x (+18) is short of +112 (both mirrored when moving left) it moves by its speeds
 * (+96 x; +100 + +104 y) and 0x089DBF10; once there the step (+5) on. */
SFA_FUNC(089DAB9C, move_until_x) {
    c->r[29] -= 0x20;
    c->r[7] = (uint32_t)S16(ARG(0) + 18);
    c->r[5] = *W(ARG(0) + 96);
    *W(c->r[29] + 16) = c->r[31];
    c->r[6] = (uint32_t)S16(ARG(0) + 112);
    if ((int32_t)c->r[5] < 0) {
        c->r[7] = (uint32_t)((int32_t)((0 - c->r[7]) << 16) >> 16);
        c->r[6] = (uint32_t)((int32_t)((0 - c->r[6]) << 16) >> 16);
    }
    c->r[6] = (int32_t)c->r[7] < (int32_t)c->r[6];
    if (c->r[6] == 0) {
        c->r[5] = *B(ARG(0) + 5) + 1;
        *B(ARG(0) + 5) = (uint8_t)c->r[5];
    } else {
        c->r[6] = *W(ARG(0) + 16);
        c->r[7] = *W(ARG(0) + 20);
        c->r[8] = *W(ARG(0) + 100);
        c->r[5] = c->r[6] + c->r[5];
        c->r[6] = *W(ARG(0) + 104);
        *W(ARG(0) + 16) = c->r[5];
        c->r[5] = c->r[7] + c->r[8];
        c->r[5] += c->r[6];
        *W(ARG(0) + 20) = c->r[5];
        c->r[31] = 0x089DAC14u; f_089DBF10(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(089DC7BC, until_step2_c84c) { until_step2_aa8(c, f_089DC544, 0x089DC804u, f_089DC84C, 0x089DC81Cu, 0x089DC824u, 0x089DC82Cu); }

/* (fighter): with +386 set fn; else reset to state 1/0/7/5 (+235 / +777 set, +236 cleared, facing
 * from +697, +573 0x19, the owner's +127 0x15) and move 0x44. */
static void reset_7_5_m44(Cpu *c, void (*fn)(Cpu *), uint32_t bf, uint32_t bm) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 386);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] != 0) { c->r[31] = bf; fn(c); }
    else {
        c->r[5] = *W(ARG(0) + 92);
        c->r[6] = 1;
        *B(ARG(0) + 4) = (uint8_t)c->r[6];
        c->r[6] = 7;
        *B(ARG(0) + 5) = 0;
        c->r[7] = 5;
        *B(ARG(0) + 6) = (uint8_t)c->r[6];
        c->r[6] = 1;
        *B(ARG(0) + 7) = (uint8_t)c->r[7];
        *B(ARG(0) + 235) = (uint8_t)c->r[6];
        *B(ARG(0) + 127) = 0;
        c->r[7] = (uint32_t)S8(ARG(0) + 697);
        *B(ARG(0) + 696) = 0;
        *B(ARG(0) + 236) = 0;
        c->r[8] = 0x19;
        *B(ARG(0) + 11) = (uint8_t)c->r[7];
        *B(ARG(0) + 573) = (uint8_t)c->r[8];
        c->r[7] = 0x15;
        *B(c->r[5] + 127) = (uint8_t)c->r[7];
        *B(ARG(0) + 777) = (uint8_t)c->r[6];
        c->r[5] = 0x44; c->r[31] = bm; f_088616EC(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): with +386 set fn; else reset to state 1/0/7/0 (+236 4, +235 / +777 set, +194 cleared,
 * facing from +697, +573 30, the owner's +127 0x1A) and move 0x1A. */
static void reset_7_0_m1a(Cpu *c, void (*fn)(Cpu *), uint32_t bf, uint32_t bm) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 386);
    *W(c->r[29] + 16) = c->r[31];
    int set = c->r[5] != 0;
    c->r[5] = 1;
    if (set) { c->r[31] = bf; fn(c); }
    else {
        *B(ARG(0) + 4) = (uint8_t)c->r[5];
        c->r[5] = 7;
        *B(ARG(0) + 5) = 0;
        *B(ARG(0) + 6) = (uint8_t)c->r[5];
        *B(ARG(0) + 7) = 0;
        c->r[5] = 4;
        c->r[6] = (uint32_t)S8(ARG(0) + 697);
        *B(ARG(0) + 236) = (uint8_t)c->r[5];
        c->r[5] = 1;
        *B(ARG(0) + 11) = (uint8_t)c->r[6];
        *B(ARG(0) + 235) = (uint8_t)c->r[5];
        *B(ARG(0) + 127) = 0;
        *B(ARG(0) + 194) = 0;
        *B(ARG(0) + 696) = 0;
        c->r[6] = 0x1E;
        c->r[7] = *W(ARG(0) + 92);
        *B(ARG(0) + 573) = (uint8_t)c->r[6];
        c->r[6] = 0x1A;
        *B(c->r[7] + 127) = (uint8_t)c->r[6];
        *B(ARG(0) + 777) = (uint8_t)c->r[5];
        c->r[5] = 0x1A; c->r[31] = bm; f_088616EC(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): with +77 clear the state (+7) on, airborne, 0x0886B144 (snd), speeds set (+100 5, y
 * -0x4800, x 3.5 or -3.5 by facing) and 0x08861848; else 0x089A84DC. */
static void launch_b144_1848(Cpu *c, uint32_t snd, uint32_t bs, uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 1;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 73) = (uint8_t)c->r[5];
        ARG(0) = c->r[16];
        c->r[5] = snd; c->r[31] = bs; f_0886B144(c);
        ARG(0) = 0x50000;
        c->r[5] = 0xFFFFB800u;
        *W(c->r[16] + 100) = ARG(0);
        *W(c->r[16] + 108) = c->r[5];
        c->r[5] = *B(c->r[16] + 11);
        ARG(0) = 0x38000;
        if (c->r[5] != 0) ARG(0) = 0xFFFC8000u;
        *W(c->r[16] + 96) = ARG(0);
        ARG(0) = c->r[16]; c->r[31] = b1; f_08861848(c);
    } else { ARG(0) = c->r[16]; c->r[31] = b2; f_089A84DC(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter, target): with the target's +75 negative it is grabbed: the fighter's +196 on, the
 * target's +573 0x1A / +579 cleared, facing and x copied, y at the floor, 0x08861A38 (target, 0x6B,
 * 1) and 0x0887CDD0; else 0x08861BE8 (target). */
static void grab_target(Cpu *c, uint32_t b0, uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S8(c->r[5] + 75);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[5];
    if ((int32_t)c->r[6] >= 0) { c->r[31] = b0; f_08861BE8(c); }
    else {
        c->r[5] = ARG(0);
        ARG(0) = (uint32_t)S8(c->r[16] + 196);
        c->r[6] = 0x1A;
        ARG(0) += 1;
        *B(c->r[16] + 196) = (uint8_t)ARG(0);
        *B(c->r[5] + 573) = (uint8_t)c->r[6];
        *B(c->r[5] + 579) = 0;
        ARG(0) = *B(c->r[16] + 11);
        *B(c->r[5] + 11) = (uint8_t)ARG(0);
        ARG(0) = (uint32_t)S16(c->r[16] + 18);
        *H(c->r[5] + 18) = (uint16_t)ARG(0);
        c->r[6] = (uint32_t)S16(c->r[16] + 132);
        ARG(0) = c->r[5];
        c->r[6] <<= 16;
        *W(c->r[5] + 20) = c->r[6];
        c->r[5] = 0x6B;
        c->r[6] = 1; c->r[31] = b1; f_08861A38(c);
        ARG(0) = c->r[16]; c->r[31] = b2; f_0887CDD0(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): landing (0x088F58B4 negative, y at the floor) stops it on the floor; then with +77 set
 * state 4 (+7), 0x092E124B 0x18 and 0x0886B144 (0x6A); then 0x08861848. */
SFA_FUNC(088F5290, land_b144_6a) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x088F52A4u; f_088F58B4(c);
    if ((int32_t)c->r[2] < 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
        int above = c->r[5] != 0;
        c->r[5] = 0;
        if (!above) {
            *H(c->r[16] + 22) = (uint16_t)ARG(0);
            *B(c->r[16] + 73) = 0;
            ARG(0) = 0;
            *W(c->r[16] + 108) = 0;
            *W(c->r[16] + 100) = 0;
            *H(c->r[16] + 20) = 0;
        }
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    int go = ARG(0) != 0;
    ARG(0) = 4;
    if (go) {
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        c->r[5] = 0x092E1228u;
        ARG(0) = 0x18;
        *B(c->r[5] + 35) = (uint8_t)ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = 0x6A; c->r[31] = 0x088F5304u; f_0886B144(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x088F530Cu; f_08861848(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

SFA_FUNC(088F7AA0, reset_m44_7b2c) { reset_7_5_m44(c, f_088F7B2C, 0x088F7B20u, 0x088F7B0Cu); }

/* (fighter): state 1 (+7), 0x0886D440, 0x088370D8, the 0x08822EAC (0x3F, 0) effect tied to it
 * (owner and colours) and 0x0886163C (0x2B, or 0x2F airborne). */
SFA_FUNC(088FB4D4, effect_3f_move) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x088FB4F8u; f_0886D440(c);
    ARG(0) = c->r[16]; c->r[31] = 0x088FB500u; f_088370D8(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 73);
    c->r[17] = 0x2B;
    if (ARG(0) != 0) c->r[17] = 0x2F;
    ARG(0) = 0x3F;
    c->r[5] = 0; c->r[31] = 0x088FB51Cu; f_08822EAC(c);
    ARG(0) = c->r[2];
    c->r[5] = c->r[17] & 0xFFFF;
    if (ARG(0) != 0) {
        *W(ARG(0) + 88) = c->r[16];
        c->r[5] = (uint32_t)S8(c->r[16] + 12); *B(ARG(0) + 12) = (uint8_t)c->r[5];
        c->r[5] = *B(c->r[16] + 13); *B(ARG(0) + 13) = (uint8_t)c->r[5];
        c->r[5] = *B(c->r[16] + 14); *B(ARG(0) + 14) = (uint8_t)c->r[5];
        c->r[5] = c->r[17] & 0xFFFF;
    }
    ARG(0) = c->r[16]; c->r[31] = 0x088FB550u; f_0886163C(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

SFA_FUNC(08909A6C, reset_m1a_9af8) { reset_7_0_m1a(c, f_08909AF8, 0x08909AECu, 0x08909AD8u); }

/* (fighter): out on +76 (-27 / 0x69 airborne, -2 / 0x4A on the ground) then 0x08913038 and
 * 0x08861848; else 0x08861848. */
SFA_FUNC(08911E4C, out76_3038) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 76);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) { ARG(0) = c->r[16]; c->r[31] = 0x08911E6Cu; f_08861848(c); }
    else {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 0xFFFFFFFFu;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 237) = (uint8_t)c->r[5];
        ARG(0) = 0x1E;
        c->r[5] = (uint32_t)S8(c->r[16] + 73);
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
        ARG(0) = c->r[16];
        if (c->r[5] != 0) { c->r[5] = 0xFFFFFFE5u; c->r[6] = 0x69; c->r[31] = 0x08911EA8u; f_088823E0(c); }
        else { c->r[5] = 0xFFFFFFFEu; c->r[6] = 0x4A; c->r[31] = 0x08911EC0u; f_088823E0(c); }
        ARG(0) = c->r[16]; c->r[31] = 0x08911EC8u; f_08913038(c);
        ARG(0) = c->r[16]; c->r[31] = 0x08911ED0u; f_08861848(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): with +386 clear 0x08920E3C; else reset to state 1/0/7/0 (+236 7, +573 0x1A, the owner's
 * +127 0x16), 0x089238A0, move 0x19 and +777 set. */
SFA_FUNC(08920DB0, reset_m19_38a0) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 386);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) { ARG(0) = c->r[16]; c->r[31] = 0x08920E2Cu; f_08920E3C(c); }
    else {
        ARG(0) = 1;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
        ARG(0) = 7;
        *B(c->r[16] + 5) = 0;
        *B(c->r[16] + 6) = (uint8_t)ARG(0);
        *B(c->r[16] + 7) = 0;
        *B(c->r[16] + 236) = (uint8_t)ARG(0);
        *B(c->r[16] + 696) = 0;
        ARG(0) = *W(c->r[16] + 92);
        *B(c->r[16] + 127) = 0;
        c->r[5] = 0x16;
        *B(ARG(0) + 127) = (uint8_t)c->r[5];
        ARG(0) = 0x1A;
        *B(c->r[16] + 573) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; c->r[31] = 0x08920E0Cu; f_089238A0(c);
        ARG(0) = c->r[16];
        c->r[5] = 0x19; c->r[31] = 0x08920E18u; f_088616EC(c);
        ARG(0) = 1;
        *B(c->r[16] + 777) = (uint8_t)ARG(0);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): with +386 set 0x0893005C; else reset to state 1/0/7/0 (+236 2, +235 / +777 set, facing
 * from +697, +573 0x1C, the owner's +127 0x18) and move 0x19. */
SFA_FUNC(0892FFD0, reset_m19_005c) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 386);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] != 0) { c->r[31] = 0x08930050u; f_0893005C(c); }
    else {
        c->r[5] = *W(ARG(0) + 92);
        c->r[6] = 1;
        *B(ARG(0) + 4) = (uint8_t)c->r[6];
        c->r[6] = 7;
        *B(ARG(0) + 5) = 0;
        *B(ARG(0) + 6) = (uint8_t)c->r[6];
        c->r[6] = 2;
        *B(ARG(0) + 7) = 0;
        c->r[7] = 1;
        *B(ARG(0) + 236) = (uint8_t)c->r[6];
        *B(ARG(0) + 235) = (uint8_t)c->r[7];
        c->r[6] = (uint32_t)S8(ARG(0) + 697);
        *B(ARG(0) + 127) = 0;
        *B(ARG(0) + 696) = 0;
        c->r[8] = 0x1C;
        *B(ARG(0) + 11) = (uint8_t)c->r[6];
        *B(ARG(0) + 573) = (uint8_t)c->r[8];
        c->r[6] = 0x18;
        *B(c->r[5] + 127) = (uint8_t)c->r[6];
        *B(ARG(0) + 777) = (uint8_t)c->r[7];
        c->r[5] = 0x19; c->r[31] = 0x0893003Cu; f_088616EC(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): with +80 set 0x08938C40; else the state (+7) on, airborne, thrown (+100 8, y -0.5, x 2 and
 * step 1/16 by facing) and 0x08861848. */
SFA_FUNC(08938BB4, throw_by_facing) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 80);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] != 0) { c->r[31] = 0x08938C34u; f_08938C40(c); }
    else {
        c->r[5] = *B(ARG(0) + 7);
        c->r[6] = 1;
        c->r[5] += 1;
        *B(ARG(0) + 7) = (uint8_t)c->r[5];
        *B(ARG(0) + 73) = (uint8_t)c->r[6];
        c->r[5] = 0x80000;
        *W(ARG(0) + 100) = c->r[5];
        c->r[6] = 0xFFFF8000u;
        c->r[5] = *B(ARG(0) + 11);
        *W(ARG(0) + 108) = c->r[6];
        if (c->r[5] == 0) {
            c->r[5] = 0x20000;
            c->r[6] = 0x1000;
        } else {
            c->r[5] = 0xFFFE0000u;
            c->r[6] = 0xFFFFF000u;
        }
        *W(ARG(0) + 96) = c->r[5];
        *W(ARG(0) + 104) = c->r[6];
        c->r[31] = 0x08938C20u; f_08861848(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): 0x08862004; unless +373 is set, 0x089351BC set goes to 0x0893909C; landing (y below the
 * floor) grounds it at the floor with 0x0887C614 and 0x08864740; else 0x08861848. */
SFA_FUNC(08939000, land_4740) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08939014u; f_08862004(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 373);
    if (ARG(0) == 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x08939028u; f_089351BC(c);
        if (c->r[2] != 0) { ARG(0) = c->r[16]; c->r[31] = 0x08939074u; f_0893909C(c); goto done; }
    }
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (int32_t)c->r[5] < (int32_t)ARG(0);
    if (c->r[5] != 0) {
        *B(c->r[16] + 73) = 0;
        *H(c->r[16] + 20) = 0;
        *H(c->r[16] + 16) = 0;
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        ARG(0) = c->r[16]; c->r[31] = 0x0893905Cu; f_0887C614(c);
        ARG(0) = c->r[16]; c->r[31] = 0x08939064u; f_08864740(c);
    } else { ARG(0) = c->r[16]; c->r[31] = 0x0893908Cu; f_08861848(c); }
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x08861848; with +77 clear the state (+7) on, the owner's +579 cleared and the three
 * 0x0893949C pieces (0x53..0x55); else 0x0886DEC8. */
SFA_FUNC(08939408, pieces_949c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0893941Cu; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = *W(c->r[16] + 92);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 77) = 0;
        *B(c->r[5] + 579) = 0;
        ARG(0) = c->r[16]; c->r[5] = 0x53; c->r[6] = 0; c->r[7] = 0;
        c->r[31] = 0x08939454u; f_0893949C(c);
        ARG(0) = c->r[16]; c->r[5] = 0x54; c->r[6] = 0xFFF90000u; c->r[7] = 0xFFFE0000u;
        c->r[31] = 0x08939468u; f_0893949C(c);
        ARG(0) = c->r[16]; c->r[5] = 0x55; c->r[6] = 0xFFEF0000u; c->r[7] = 0xFFFD0000u;
        c->r[31] = 0x0893947Cu; f_0893949C(c);
    } else { ARG(0) = c->r[16]; c->r[31] = 0x0893948Cu; f_0886DEC8(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): the state (+7) on, +262 set, still with y -1/128, 0x0893F894, +254 down without +80,
 * +235 / +696 cleared, the +82 timer 120 and move 0xA. */
SFA_FUNC(0893F790, hold_move_a) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7) + 1;
    c->r[5] = 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 262) = (uint8_t)c->r[5];
    *W(c->r[16] + 100) = 0;
    *W(c->r[16] + 104) = 0;
    ARG(0) = 0xFFFFFE00u;
    *W(c->r[16] + 96) = 0;
    *W(c->r[16] + 108) = ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x0893F7D0u; f_0893F894(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 80);
    if (ARG(0) == 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 254) - 1;
        *B(c->r[16] + 254) = (uint8_t)ARG(0);
    }
    *B(c->r[16] + 235) = 0;
    *B(c->r[16] + 696) = 0;
    ARG(0) = 0x78;
    c->r[5] = c->r[16] + 0x52;
    *B(c->r[5]) = (uint8_t)ARG(0);
    ARG(0) = c->r[16];
    c->r[5] = 0xA; c->r[31] = 0x0893F808u; f_088616EC(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): landing (0x089524C4 negative, y at the floor) the state (+7) on, 0x0887C614, facing
 * flipped, grounded at the floor and move 0x2D; else 0x08861848. */
SFA_FUNC(08950D74, land_flip_2d) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08950D88u; f_089524C4(c);
    int land = 0;
    if ((int32_t)c->r[2] < 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
        land = ARG(0) == 0;
    }
    if (land) {
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[31] = 0x08950DB8u; f_0887C614(c);
        ARG(0) = *B(c->r[16] + 11);
        c->r[5] = (uint32_t)S16(c->r[16] + 132);
        ARG(0) ^= 1;
        *B(c->r[16] + 11) = (uint8_t)ARG(0);
        *H(c->r[16] + 22) = (uint16_t)c->r[5];
        *B(c->r[16] + 73) = 0;
        ARG(0) = 0;
        *H(c->r[16] + 20) = 0;
        ARG(0) = c->r[16];
        c->r[5] = 0x2D; c->r[31] = 0x08950DE8u; f_088616EC(c);
    } else { ARG(0) = c->r[16]; c->r[31] = 0x08950DF8u; f_08861848(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

SFA_FUNC(089536AC, reset_m1a_3738) { reset_7_0_m1a(c, f_08953738, 0x0895372Cu, 0x08953718u); }

/* (fighter): with +386 set 0x08973780; else reset to state 1/0/7/0 (+236 3, +235 / +777 set, +193
 * cleared, facing from +697, +573 0x20, the owner's +127 0x1C) and move 0x1E. */
SFA_FUNC(089736F4, reset_m1e_3780) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S8(ARG(0) + 386);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = *W(ARG(0) + 92);
    if (c->r[6] != 0) { c->r[31] = 0x08973710u; f_08973780(c); }
    else {
        c->r[6] = 1;
        *B(ARG(0) + 4) = (uint8_t)c->r[6];
        c->r[6] = 7;
        *B(ARG(0) + 5) = 0;
        *B(ARG(0) + 6) = (uint8_t)c->r[6];
        c->r[6] = 3;
        *B(ARG(0) + 7) = 0;
        *B(ARG(0) + 236) = (uint8_t)c->r[6];
        *B(ARG(0) + 696) = 0;
        c->r[6] = 1;
        c->r[7] = (uint32_t)S8(ARG(0) + 697);
        *B(ARG(0) + 235) = (uint8_t)c->r[6];
        *B(ARG(0) + 127) = 0;
        *B(ARG(0) + 11) = (uint8_t)c->r[7];
        c->r[7] = 0x1C;
        *B(c->r[5] + 127) = (uint8_t)c->r[7];
        c->r[5] = 0x20;
        *B(ARG(0) + 573) = (uint8_t)c->r[5];
        *B(ARG(0) + 193) = 0;
        *B(ARG(0) + 777) = (uint8_t)c->r[6];
        c->r[5] = 0x1E; c->r[31] = 0x08973774u; f_088616EC(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): the state (+4) on, thrown (+100 2, y -1/16, x 0.5 or -0.5 when 0x0898820C), sound 0x225
 * for its parent's (+88) character, 0x0882196C (the 0x08A92E1C entry) and 0x089886D8. */
SFA_FUNC(08988648, throw_snd_225) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 24) = c->r[18];
    c->r[18] = *W(c->r[16] + 88);
    ARG(0) = *B(c->r[16] + 4) + 1;
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    ARG(0) = 0x20000;
    c->r[5] = 0xFFFFF000u;
    *W(c->r[16] + 100) = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[16] + 108) = c->r[5];
    c->r[17] = 0x8000;
    *W(c->r[29] + 28) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x0898868Cu; f_0898820C(c);
    if (c->r[2] != 0) c->r[17] = 0xFFFF8000u;
    *W(c->r[16] + 96) = c->r[17];
    c->r[5] = (uint32_t)S8(c->r[18] + 337);
    ARG(0) = c->r[18];
    c->r[6] = 0x225; c->r[31] = 0x089886A8u; f_0887C408(c);
    ARG(0) = 0x08A90000u;
    c->r[5] = *W(ARG(0) + 11804);
    ARG(0) = c->r[16]; c->r[31] = 0x089886B8u; f_0882196C(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089886C0u; f_089886D8(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

SFA_FUNC(08991CEC, grab_target_1cec) { grab_target(c, 0x08991D10u, 0x08991D60u, 0x08991D68u); }
SFA_FUNC(08997E70, grab_target_7e70) { grab_target(c, 0x08997E94u, 0x08997EE4u, 0x08997EECu); }
SFA_FUNC(089A6F90, launch_b144_42) { launch_b144_1848(c, 0x42, 0x089A6FC8u, 0x089A6FFCu, 0x089A700Cu); }
SFA_FUNC(089A83B0, launch_b144_3a) { launch_b144_1848(c, 0x3A, 0x089A83E8u, 0x089A841Cu, 0x089A842Cu); }
SFA_FUNC(089AAED8, reset_m44_af64) { reset_7_5_m44(c, f_089AAF64, 0x089AAF58u, 0x089AAF44u); }
