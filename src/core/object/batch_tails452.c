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


void f_089E0B64(Cpu *c); void f_08868214(Cpu *c); void f_088681F8(Cpu *c); void f_08868208(Cpu *c);
void f_08870140(Cpu *c); void f_08871AC4(Cpu *c); void f_088724C0(Cpu *c); void f_088721B8(Cpu *c);
void f_08872410(Cpu *c);

/* (obj): 0x089E0B64 with the colours for its +2: below zero (0xFF800000, 0xFF800000, 0xFF100000), zero
 * (0xFF008000, 0xFF008000, 0xFF001000), above (0xFF000080, 0xFF000080, 0xFF000010) (0x20 frame). */
SFA_FUNC(0883CE48, colours_by_2_0b64) {
    c->r[29] -= 0x20;
    ARG(0) = (uint32_t)S8(ARG(0) + 2);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = 0xFF800000u; c->r[5] = ARG(0); c->r[6] = 0xFF100000u;
        c->r[31] = 0x0883CE6Cu; f_089E0B64(c);
    } else if (ARG(0) == 0) {
        ARG(0) = 0xFF008000u; c->r[6] = 0xFF001000u; c->r[5] = ARG(0);
        c->r[31] = 0x0883CE98u; f_089E0B64(c);
    } else {
        ARG(0) = 0xFF000080u; c->r[6] = 0xFF000010u; c->r[5] = ARG(0);
        c->r[31] = 0x0883CEB8u; f_089E0B64(c);
    }
    frame_out(c);
}

/* (obj): step (+4) one up and its picture set: +1 = 1, +148 = 3, +86 = 0x21, +164 cleared, +24 = 6,
 * +9, +14, +11 cleared, +12 = 1, +13 = 15, +84 = 0x57, at (0x38, 0x50). */
SFA_FUNC(08844B20, set_picture_57_at_38_50) {
    c->r[5] = *B(ARG(0) + 4) + 1u;
    c->r[6] = 1;
    *B(ARG(0) + 4) = (uint8_t)c->r[5];
    c->r[5] = 3;
    *B(ARG(0) + 1) = 1;
    c->r[6] = 0x21;
    *W(ARG(0) + 148) = 3;
    *H(ARG(0) + 86) = 0x21;
    c->r[5] = 6;
    *W(ARG(0) + 164) = 0;
    *H(ARG(0) + 24) = 6;
    *B(ARG(0) + 9) = 0;
    *B(ARG(0) + 14) = 0;
    c->r[5] = 1;
    *B(ARG(0) + 11) = 0;
    c->r[6] = 0xF;
    *B(ARG(0) + 12) = 1;
    c->r[5] = 0x57;
    *B(ARG(0) + 13) = 0xF;
    c->r[6] = 0x38;
    *H(ARG(0) + 84) = 0x57;
    c->r[5] = 0x50;
    *H(ARG(0) + 18) = 0x38;
    *H(ARG(0) + 22) = 0x50;
}

/* (obj): +93 = whether the object at +124 is shown (+1); when it is, +36..+39 cleared, +42..+45 = 0xFF,
 * +48..+51 = 0x40 and +6, +10 from its x (+18) and y (+22). */
SFA_FUNC(08845EA8, follow_124_when_shown) {
    c->r[5] = *W(ARG(0) + 124);
    *B(ARG(0) + 93) = 0;
    c->r[6] = *B(c->r[5] + 1);
    int off = c->r[6] == 0;
    c->r[6] = 1;
    if (off) return;
    *B(ARG(0) + 93) = 1;
    for (int k = 39; k >= 36; k--) *B(ARG(0) + k) = 0;
    c->r[6] = 0xFF;
    for (int k = 45; k >= 42; k--) *B(ARG(0) + k) = 0xFF;
    c->r[7] = 0x40;
    for (int k = 51; k >= 48; k--) *B(ARG(0) + k) = 0x40;
    c->r[6] = (uint32_t)S16(c->r[5] + 18);
    *H(ARG(0) + 6) = (uint16_t)c->r[6];
    c->r[5] = (uint32_t)S16(c->r[5] + 22);
    *H(ARG(0) + 10) = (uint16_t)c->r[5];
}

/* (fighter, rec, keys): the rec's count at +4 one down; at zero 0x088681F8 (rec); else 0x08868214 (rec)
 * when any of the keys' +2 directions (0x3F0) is in the fighter's +760 | +762, otherwise 0x08868208
 * (rec) (0x20 frame). */
SFA_FUNC(08868F8C, count_4_by_keys_760) {
    c->r[29] -= 0x20;
    c->r[8] = *B(c->r[5] + 4) - 1u;
    c->r[7] = c->r[8] & 0xFF;
    *W(c->r[29] + 16) = c->r[31];
    *B(c->r[5] + 4) = (uint8_t)c->r[8];
    if (c->r[7] == 0) { ARG(0) = c->r[5]; c->r[31] = 0x08868FE8u; f_088681F8(c); frame_out(c); return; }
    c->r[6] = *H(c->r[6] + 2);
    c->r[7] = *H(ARG(0) + 760);
    ARG(0) = *H(ARG(0) + 762);
    c->r[6] &= 0x3F0;
    ARG(0) = (c->r[7] | ARG(0)) & 0xFFFF;
    ARG(0) &= c->r[6];
    if (ARG(0) == 0) { ARG(0) = c->r[5]; c->r[31] = 0x08868FFCu; f_08868208(c); }
    else { ARG(0) = c->r[5]; c->r[31] = 0x08868FD4u; f_08868214(c); }
    frame_out(c);
}

/* (fighter, k): unless its +657 is already k, 0x08870140 (fighter, 0, the half-word for k at
 * 0x08A1C0AA), and again with 1 when its +593 is set (s0, s1 kept, 0x20 frame). */
SFA_FUNC(0886F518, set_657_by_table_0140) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = (uint32_t)(int32_t)(int8_t)c->r[5];
    c->r[5] = (uint32_t)S8(ARG(0) + 657);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != c->r[17]) {
        ARG(0) = 0x08A1C0B8u;
        c->r[17] = c->r[17] + c->r[17] + ARG(0);
        c->r[6] = *H(c->r[17] - 14);
        ARG(0) = c->r[16]; c->r[5] = 0; c->r[31] = 0x0886F55Cu; f_08870140(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 593);
        if (ARG(0) != 0) {
            c->r[6] = *H(c->r[17] - 14);
            ARG(0) = c->r[16]; c->r[5] = 1; c->r[31] = 0x0886F578u; f_08870140(c);
        }
    }
    tail_s0_s1(c);
}

/* The end of a routine with s0..s6 kept in a 0x30 frame: s4's +72 = s5; s1's +117 = 0xFF, +555 = 0x78,
 * +598 = 30; 0x08871AC4 (s1, s2), 0x088724C0 (s0, s1), 0x088721B8 (s0, s1, s2), 0x08872410 (s1, s2). */
SFA_FUNC(08875870, tail_set_117_four_calls) {
    *B(c->r[20] + 72) = (uint8_t)c->r[21];
    ARG(0) = 0xFF;
    c->r[5] = 0x78;
    *B(c->r[17] + 117) = 0xFF;
    ARG(0) = 0x1E;
    *B(c->r[17] + 555) = 0x78;
    *B(c->r[17] + 598) = 0x1E;
    ARG(0) = c->r[17]; c->r[5] = c->r[18]; c->r[31] = 0x08875898u; f_08871AC4(c);
    ARG(0) = c->r[16]; c->r[5] = c->r[17]; c->r[31] = 0x088758A4u; f_088724C0(c);
    ARG(0) = c->r[16]; c->r[5] = c->r[17]; c->r[6] = c->r[18]; c->r[31] = 0x088758B4u; f_088721B8(c);
    ARG(0) = c->r[17]; c->r[5] = c->r[18]; c->r[31] = 0x088758C0u; f_08872410(c);
    for (int k = 0; k < 7; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 44);
    c->r[29] += 0x30;
}

void f_0887A10C(Cpu *c); void f_08879C8C(Cpu *c); void f_088B9208(Cpu *c); void f_088B90E4(Cpu *c);
void f_088B9790(Cpu *c); void f_088D0C08(Cpu *c); void f_088B9F50(Cpu *c);

/* (fighter, x): 0x0887A10C (fighter, x) when its owner's (+92) steps are 1, 0, 8; else 0x08879C8C
 * (fighter, x) (0x20 frame). */
SFA_FUNC(08879B1C, by_owner_steps_a10c_or_9c8c) {
    c->r[29] -= 0x20;
    c->r[6] = *W(ARG(0) + 92);
    c->r[7] = c->r[5];
    c->r[8] = *B(c->r[6] + 4);
    c->r[5] = ARG(0);
    c->r[9] = 1;
    *W(c->r[29] + 16) = c->r[31];
    ARG(0) = c->r[7];
    if (c->r[8] == 1) {
        c->r[7] = *B(c->r[6] + 5);
        if (c->r[7] == 0) {
            c->r[6] = *B(c->r[6] + 6);
            c->r[7] = 8;
            int other = c->r[6] != 8;
            if (!other) {
                c->r[6] = ARG(0); ARG(0) = c->r[5]; c->r[5] = c->r[6];
                c->r[31] = 0x08879B6Cu; f_0887A10C(c);
                frame_out(c);
                return;
            }
        }
    }
    c->r[6] = ARG(0);
    ARG(0) = c->r[5]; c->r[5] = c->r[6]; c->r[31] = 0x08879B88u; f_08879C8C(c);
    frame_out(c);
}

/* (obj): 0x08821424 when the half-word at 0x08E75916 is set, the one at 0x08E75918 is 2 and the
 * player record's (0x09525DA0) +47 is below (its +44 - 1, no less than 0) / 6, when that is above
 * zero (0x20 frame). */
SFA_FUNC(088851BC, show_by_record_44_47) {
    c->r[29] -= 0x20;
    c->r[5] = 0x08E75910u;
    c->r[6] = *H(c->r[5] + 6);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[6] != 0) {
        c->r[5] = *H(c->r[5] + 8);
        c->r[6] = 2;
        int other = c->r[5] != 2;
        c->r[6] = 0x09520000u;
        if (!other) {
            c->r[6] += 0x5DA0;
            c->r[5] = (uint32_t)S8(c->r[6] + 44) - 1;
            if ((int32_t)c->r[5] < 0) c->r[5] = 0;
            c->r[7] = 6;
            DIV(c, c->r[5], c->r[7]);
            c->r[5] = c->lo;
            if ((int32_t)c->r[5] > 0) {
                c->r[6] = (uint32_t)S8(c->r[6] + 47);
                c->r[5] = (int32_t)c->r[6] < (int32_t)c->r[5];
                if (c->r[5] != 0) { c->r[31] = 0x08885228u; f_08821424(c); }
            }
        }
    }
    frame_out(c);
}

/* (fighter): its +456..+463 set (0, 0x30, 0x30, 0x2D, .. 0), +350 = 0x960, +346 = 0x258, +348 = 0xF000,
 * +474 cleared, and its +448 moved on: 0x25 becomes 0x15, 0x13 becomes 0x11. */
SFA_FUNC(0889268C, reset_456_and_448) {
    *B(ARG(0) + 463) = 0;
    c->r[5] = 0x30;
    *B(ARG(0) + 456) = 0;
    *B(ARG(0) + 457) = 0x30;
    c->r[6] = 0x2D;
    *B(ARG(0) + 458) = 0x30;
    c->r[5] = 0x960;
    *B(ARG(0) + 459) = 0x2D;
    c->r[6] = 0x258;
    *H(ARG(0) + 350) = 0x960;
    c->r[5] = 0xF000;
    *H(ARG(0) + 346) = 0x258;
    *H(ARG(0) + 348) = 0xF000;
    c->r[5] = (uint32_t)S8(ARG(0) + 448);
    c->r[6] = 0x25;
    *B(ARG(0) + 474) = 0;
    if (c->r[5] == 0x25) { c->r[5] = 0x15; *B(ARG(0) + 448) = 0x15; }
    c->r[5] = (uint32_t)S8(ARG(0) + 448);
    c->r[6] = 0x13;
    int other = c->r[5] != 0x13;
    c->r[5] = 0x11;
    if (!other) *B(ARG(0) + 448) = 0x11;
}

/* The end of a routine with s0..s3 kept in a 0x30 frame: s3 = s2 + 4 when bit 0 of s0's +337 is set;
 * then the bytes for s0's +456..+458 at 0x08A26DC0 written to s3 one after another. */
SFA_FUNC(088928C4, tail_write_456_by_6dc0) {
    ARG(0) = (uint32_t)S8(c->r[16] + 337) & 1;
    if (ARG(0) != 0) c->r[19] = c->r[18] + 4;
    c->r[5] = 0x08A26DC0u;
    ARG(0) = 0;
    do {
        c->r[6] = ARG(0) + c->r[16];
        c->r[6] = (uint32_t)S8(c->r[6] + 456);
        ARG(0) += 1;
        c->r[6] += c->r[5];
        c->r[6] = *B(c->r[6]);
        c->r[7] = (int32_t)ARG(0) < 3;
        *B(c->r[19]) = (uint8_t)c->r[6];
        c->r[19] += 1;
    } while (c->r[7] != 0);
    for (int k = 0; k < 4; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

/* The end of a routine with s0..s5 kept in a 0x40 frame: 0x088B90E4 (s0, s2, s1) when s5 is below 2,
 * 0x088B9208 (s0, s2, s1) when it is 2; then 0x088B9790 (s0, s1) and s1's +6 one up. */
SFA_FUNC(088BA16C, tail_by_s5_9790) {
    ARG(0) = (int32_t)c->r[21] < 2;
    int low = ARG(0) != 0;
    ARG(0) = c->r[16];
    if (low) {
        c->r[5] = c->r[18]; c->r[6] = c->r[17]; c->r[31] = 0x088BA1ACu; f_088B90E4(c);
        ARG(0) = c->r[16];
    } else {
        ARG(0) = (int32_t)c->r[21] < 3;
        int high = ARG(0) == 0;
        ARG(0) = c->r[16];
        if (!high) {
            c->r[5] = c->r[18]; c->r[6] = c->r[17]; c->r[31] = 0x088BA194u; f_088B9208(c);
            ARG(0) = c->r[16];
        }
    }
    c->r[5] = c->r[17]; c->r[31] = 0x088BA208u; f_088B9790(c);
    ARG(0) = (uint32_t)S16(c->r[17] + 6) + 1;
    *H(c->r[17] + 6) = (uint16_t)ARG(0);
    for (int k = 0; k < 6; k++) c->r[16 + k] = *W(c->r[29] + 32 + 4 * k);
    c->r[31] = *W(c->r[29] + 56);
    c->r[29] += 0x40;
}

/* The end of a routine in a 0x20 frame (a0 an object, a1 a count, a2 a record): 0x088D0C08 (a0, 2,
 * 0x11, the record's +2) for counts 17..23, 0x088215C4 (a0) for 24 and 25; then 0x088B9F50 (0) unless
 * the byte at 0x0950FF4A is 3. */
SFA_FUNC(088D0DD4, tail_by_count_0c08_or_15c4) {
    c->r[7] = (int32_t)c->r[5] < 17;
    int low = c->r[7] != 0;
    c->r[7] = (int32_t)c->r[5] < 24;
    int show = 0;
    if (!low && c->r[7] != 0) {
        c->r[7] = (uint32_t)S8(c->r[6] + 2) & 0xFF;
        c->r[5] = 2;
        c->r[6] = 0x11; c->r[31] = 0x088D0DFCu; f_088D0C08(c);
    } else {
        c->r[6] = 0x18;
        int is18 = c->r[5] == 0x18;
        c->r[6] = 0x19;
        if (is18) show = 1;
        else {
            int other = c->r[5] != 0x19;
            c->r[5] = 0x09510000u;
            show = !other;
        }
        if (show) { c->r[31] = 0x088D0E20u; f_088215C4(c); }
    }
    c->r[5] = 0x09510000u - 0xC0;
    c->r[5] = *B(c->r[5] + 10);
    ARG(0) = 3;
    if (c->r[5] != 3) { ARG(0) = 0; c->r[31] = 0x088D0E40u; f_088B9F50(c); }
    frame_out(c);
}

void f_0887FD2C(Cpu *c);

/* (fighter): steps 1, 0, 7, 0, +236 = 7, +696 and +127 cleared, +235 = 1, facing (+11) from +697, its
 * owner's (+92) +127 = 0x16, +573 = 0x1A, +777 = 1, then 0x088616EC (fighter, 0x16) (0x20 frame). Two
 * copies. */
static void steps_1_0_7_0_owner_16_at(Cpu *c, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 92);
    c->r[6] = 1;
    *B(ARG(0) + 4) = 1;
    c->r[6] = 7;
    *B(ARG(0) + 5) = 0;
    *B(ARG(0) + 6) = 7;
    c->r[6] = 7;
    *B(ARG(0) + 7) = 0;
    *B(ARG(0) + 236) = 7;
    *B(ARG(0) + 696) = 0;
    c->r[6] = 1;
    c->r[7] = (uint32_t)S8(ARG(0) + 697);
    *B(ARG(0) + 235) = 1;
    *B(ARG(0) + 127) = 0;
    *B(ARG(0) + 11) = (uint8_t)c->r[7];
    c->r[7] = 0x16;
    *B(c->r[5] + 127) = 0x16;
    c->r[5] = 0x1A;
    *B(ARG(0) + 573) = 0x1A;
    *B(ARG(0) + 777) = 1;
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = 0x16; c->r[31] = back; f_088616EC(c);
    frame_out(c);
}

/* (fighter): the handler a table holds for its +7, called; then +824 cleared when it
 * is set, the fighter is falling (+100 below zero) and y (+22) is less than 16 above its floor (+132)
 * (0x20 frame). Two copies. */
static void step_7_then_clear_824_at(Cpu *c, uint32_t table, uint32_t back) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = table;
    ARG(0) = (ARG(0) << 2) + c->r[5];
    c->r[5] = *W(ARG(0));
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = back; rt_call_indirect(c, c->r[5]);
    ARG(0) = *W(c->r[16] + 824);
    if (ARG(0) != 0) {
        ARG(0) = *W(c->r[16] + 100);
        if ((int32_t)ARG(0) < 0) {
            ARG(0) = (uint32_t)S16(c->r[16] + 22);
            c->r[5] = (uint32_t)S16(c->r[16] + 132);
            ARG(0) = (int32_t)(ARG(0) - c->r[5]) < 16;
            if (ARG(0) != 0) *W(c->r[16] + 824) = 0;
        }
    }
    frame_s0_out(c);
}

/* (obj): while the byte at 0x092E124D is set, 0x08821424; else, while its owner's (+88) +539 and +73
 * are clear, 0x088219B0 and 0x08821424; otherwise +5 cleared and its step (+4) one up (0x20 frame).
 * Two copies. */
static void by_owner_539_73_show_or_next_at(Cpu *c, uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(0x092E1228u + 37);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = *W(c->r[16] + 88);
    if (c->r[5] == 0) {
        c->r[5] = (uint32_t)S8(ARG(0) + 539);
        int next = c->r[5] != 0;
        if (!next) { ARG(0) = (uint32_t)S8(ARG(0) + 73); next = ARG(0) != 0; }
        if (next) {
            ARG(0) = *B(c->r[16] + 4);
            *B(c->r[16] + 5) = 0;
            ARG(0) += 1;
            *B(c->r[16] + 4) = (uint8_t)ARG(0);
            frame_s0_out(c);
            return;
        }
        ARG(0) = c->r[16]; c->r[31] = b1; f_088219B0(c);
    }
    ARG(0) = c->r[16]; c->r[31] = b2; f_08821424(c);
    frame_s0_out(c);
}

/* (fighter): steps 1, 0, 7, 0, +236 = 8, +235 = 1, +127 and +696 cleared, facing (+11) from +697, +573
 * = 0x1D, its owner's (+92) +127 = 0x19, +777 = 1, then 0x088616EC (fighter, 0x28) (0x20 frame). */
SFA_FUNC(088F2EF4, steps_1_0_7_0_owner_19) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 92);
    c->r[6] = 1;
    *B(ARG(0) + 4) = 1;
    c->r[6] = 7;
    *B(ARG(0) + 5) = 0;
    *B(ARG(0) + 6) = 7;
    c->r[6] = 8;
    *B(ARG(0) + 7) = 0;
    c->r[7] = 1;
    *B(ARG(0) + 236) = 8;
    *B(ARG(0) + 235) = 1;
    c->r[6] = (uint32_t)S8(ARG(0) + 697);
    *B(ARG(0) + 127) = 0;
    *B(ARG(0) + 696) = 0;
    c->r[8] = 0x1D;
    *B(ARG(0) + 11) = (uint8_t)c->r[6];
    *B(ARG(0) + 573) = 0x1D;
    c->r[6] = 0x19;
    *B(c->r[5] + 127) = 0x19;
    *B(ARG(0) + 777) = 1;
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = 0x28; c->r[31] = 0x088F2F54u; f_088616EC(c);
    frame_out(c);
}

/* (fighter): 0x08862004; when it says so, +7 one up, it lands (y +22 its floor +132, +73 cleared) and
 * 0x088616EC (fighter, 0x24 when its +78 is 1, else 0x25); otherwise 0x08861848 (0x20 frame). */
SFA_FUNC(088F9B30, f2004_land_16ec_24_25) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x088F9B44u; f_08862004(c);
    if (c->r[2] == 0) { ARG(0) = c->r[16]; c->r[31] = 0x088F9B94u; f_08861848(c); frame_s0_out(c); return; }
    ARG(0) = *B(c->r[16] + 7) + 1u;
    c->r[5] = (uint32_t)S16(c->r[16] + 132);
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *H(c->r[16] + 22) = (uint16_t)c->r[5];
    *B(c->r[16] + 73) = 0;
    c->r[5] = (uint32_t)S8(c->r[16] + 78);
    ARG(0) = 0x25;
    c->r[6] = 1;
    if (c->r[5] == 1) ARG(0) = 0x24;
    c->r[5] = ARG(0) & 0xFFFF;
    ARG(0) = c->r[16]; c->r[31] = 0x088F9B84u; f_088616EC(c);
    frame_s0_out(c);
}

/* (fighter): 0x08861848; then when its +76 or +77 is set, +7 one up, +237 = 1 when +81 is set (else
 * -1) and 0x0887FD2C (fighter, 0x34, 0x4C) (0x20 frame). */
SFA_FUNC(088FE79C, f61848_by_76_77_fd2c_4c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x088FE7B0u; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 76);
    c->r[5] = (uint32_t)S8(c->r[16] + 77);
    ARG(0) |= c->r[5];
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S8(c->r[16] + 81);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[5] != 0 ? 1 : 0xFFFFFFFFu;
        *B(c->r[16] + 237) = (uint8_t)ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = 0x34;
        c->r[6] = 0x4C; c->r[31] = 0x088FE7FCu; f_0887FD2C(c);
    }
    frame_s0_out(c);
}

void f_0886B68C(Cpu *c); void f_0886E3CC(Cpu *c); void f_0887DD30(Cpu *c); void f_08821330(Cpu *c);

/* (fighter): when its +77 is set, +7 one up, the byte at 0x092E124B = 0x30, 0x0886B68C (fighter, 0x5C),
 * 0x0886E3CC (its owner (+92), 9, 8) and 0x0886E3CC (fighter, 9, 12); then 0x08861848 (0x20 frame). */
SFA_FUNC(088FFAE0, if_77_b68c_two_e3cc) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = *B(c->r[16] + 7) + 1u;
        c->r[5] = 0x30;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = 0x092E1228u;
        *B(ARG(0) + 35) = 0x30;
        ARG(0) = c->r[16]; c->r[5] = 0x5C; c->r[31] = 0x088FFB20u; f_0886B68C(c);
        ARG(0) = *W(c->r[16] + 92); c->r[5] = 9; c->r[6] = 8; c->r[31] = 0x088FFB30u; f_0886E3CC(c);
        ARG(0) = c->r[16]; c->r[5] = 9; c->r[6] = 0xC; c->r[31] = 0x088FFB40u; f_0886E3CC(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x088FFB48u; f_08861848(c);
    frame_s0_out(c);
}

/* (fighter): when its +77 is above zero, +7 one up, +82 = n, +108 its x (+18), 0x0887DD30 (fighter, the
 * +1 of the record at +296) and 0x0886E3CC (fighter, the byte at 0x08A53756, 4); then 0x08861848 (0x20
 * frame). Two copies. */
static void if_77_up_82_dd30_e3cc_at(Cpu *c, uint32_t n, uint32_t b1, uint32_t b2, uint32_t b3) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] > 0) {
        ARG(0) = *B(c->r[16] + 7) + 1u;
        c->r[5] = n;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = (uint32_t)S16(c->r[16] + 18);
        *H(c->r[16] + 82) = (uint16_t)n;
        c->r[5] = *W(c->r[16] + 296);
        *W(c->r[16] + 108) = ARG(0);
        c->r[5] = *B(c->r[5] + 1);
        ARG(0) = c->r[16]; c->r[31] = b1; f_0887DD30(c);
        ARG(0) = 0x08A53754u;
        c->r[5] = *B(ARG(0) + 2);
        ARG(0) = c->r[16]; c->r[6] = 4; c->r[31] = b2; f_0886E3CC(c);
    }
    ARG(0) = c->r[16]; c->r[31] = b3; f_08861848(c);
    frame_s0_out(c);
}
SFA_FUNC(0890581C, if_77_up_82_8_dd30_e3cc) { if_77_up_82_dd30_e3cc_at(c, 8, 0x08905860u, 0x08905878u, 0x08905880u); }
SFA_FUNC(0890593C, if_77_up_82_10_dd30_e3cc) { if_77_up_82_dd30_e3cc_at(c, 0x10, 0x08905980u, 0x08905998u, 0x089059A0u); }

/* (fighter): when bit 7 of its +75 is set, +7 one up, 0x0886163C (fighter, 0x39) and x (+16) the
 * other's (0x08821330) + 0x600000 (0x1200000 when its +337 is set); else 0x08861848 (0x20 frame). */
SFA_FUNC(08905A60, by_75_163c_39_x_by_other) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] >= 0) { ARG(0) = c->r[16]; c->r[31] = 0x08905AC4u; f_08861848(c); frame_s0_out(c); return; }
    c->r[5] = *B(c->r[16] + 7) + 1u;
    ARG(0) = c->r[16];
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    c->r[5] = 0x39; c->r[31] = 0x08905A90u; f_0886163C(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08905A98u; f_08821330(c);
    c->r[6] = (uint32_t)S8(c->r[16] + 337);
    c->r[5] = c->r[2];
    ARG(0) = 0x600000;
    if (c->r[6] != 0) ARG(0) = 0x1200000;
    c->r[5] = *W(c->r[5] + 16);
    ARG(0) += c->r[5];
    *W(c->r[16] + 16) = ARG(0);
    frame_s0_out(c);
}

/* (fighter): when its +77 is 2, +7 one up, in the air (+73 = 1) and its speeds set (+96 -0x30000, +104
 * 0, +100 0x40000, +108 -0xE000); then 0x08861848 and 0x0886DDCC (0x20 frame). */
SFA_FUNC(089080F0, if_77_2_jump_ddcc) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    c->r[6] = 2;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 2) {
        ARG(0) = *B(c->r[16] + 7) + 1u;
        c->r[5] = 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 73) = 1;
        ARG(0) = 0xFFFD0000u;
        *W(c->r[16] + 96) = ARG(0);
        *W(c->r[16] + 104) = 0;
        ARG(0) = 0x40000;
        *W(c->r[16] + 100) = ARG(0);
        ARG(0) = 0xFFFF2000u;
        *W(c->r[16] + 108) = ARG(0);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08908148u; f_08861848(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08908150u; f_0886DDCC(c);
    frame_s0_out(c);
}

/* (fighter): its count at +82 one down; once below zero and its +77 is set, +7 one up, +100 = 0, +108 =
 * -0x4800 and 0x088616EC (fighter, 0x16); otherwise 0x08861848 (0x20 frame). */
SFA_FUNC(0890E9A0, count_82_if_77_drop_16ec_16) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S16(ARG(0) + 82) - 1;
    c->r[7] = c->r[6] << 16;
    c->r[5] = (uint32_t)((int32_t)c->r[7] >> 16);
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = (uint16_t)c->r[6];
    if ((int32_t)c->r[5] >= 0) { c->r[31] = 0x0890EA10u; f_08861848(c); frame_out(c); return; }
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    if (c->r[5] == 0) { c->r[31] = 0x0890E9D4u; f_08861848(c); frame_out(c); return; }
    c->r[5] = *B(ARG(0) + 7);
    c->r[6] = 0xFFFFB800u;
    c->r[5] += 1;
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    *W(ARG(0) + 100) = 0;
    *W(ARG(0) + 108) = 0xFFFFB800u;
    c->r[5] = 0x16; c->r[31] = 0x0890E9FCu; f_088616EC(c);
    frame_out(c);
}

void f_08913018(Cpu *c); void f_0891E940(Cpu *c); void f_0891E914(Cpu *c); void f_0886D468(Cpu *c);
void f_088370D8(Cpu *c); void f_0887D144(Cpu *c);

/* (fighter): 0x08913018; once y (+22) is below its floor (+132), +7 one up, it lands (y +20 the floor,
 * +73 cleared), +82 = 0x18 and 0x088616EC (fighter, 0x19); else 0x08861848 (0x20 frame). */
SFA_FUNC(0890EA1C, f3018_land_16ec_19) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0890EA30u; f_08913018(c);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (int32_t)c->r[5] < (int32_t)ARG(0);
    if (c->r[5] == 0) { ARG(0) = c->r[16]; c->r[31] = 0x0890EA80u; f_08861848(c); frame_s0_out(c); return; }
    c->r[5] = *B(c->r[16] + 7);
    ARG(0) <<= 16;
    c->r[5] += 1;
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    *W(c->r[16] + 20) = ARG(0);
    ARG(0) = 0x18;
    *B(c->r[16] + 73) = 0;
    *H(c->r[16] + 82) = 0x18;
    ARG(0) = c->r[16]; c->r[5] = 0x19; c->r[31] = 0x0890EA70u; f_088616EC(c);
    frame_s0_out(c);
}

/* (fighter): 0x08913018; once y (+22) is below its floor (+132), +7 one up, it lands (y +20 the floor,
 * +73 and +262 cleared), 0x0887C614 and 0x088616EC (fighter, 0xB); else 0x08861848 (0x20 frame). */
SFA_FUNC(08910B18, f3018_land_c614_16ec_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08910B2Cu; f_08913018(c);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (int32_t)c->r[5] < (int32_t)ARG(0);
    if (c->r[5] == 0) { ARG(0) = c->r[16]; c->r[31] = 0x08910B80u; f_08861848(c); frame_s0_out(c); return; }
    c->r[5] = *B(c->r[16] + 7);
    ARG(0) <<= 16;
    c->r[5] += 1;
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    *W(c->r[16] + 20) = ARG(0);
    *B(c->r[16] + 73) = 0;
    *B(c->r[16] + 262) = 0;
    ARG(0) = c->r[16]; c->r[31] = 0x08910B64u; f_0887C614(c);
    ARG(0) = c->r[16]; c->r[5] = 0xB; c->r[31] = 0x08910B70u; f_088616EC(c);
    frame_s0_out(c);
}

/* (fighter): when bit 7 of its +75 is set, +262 cleared and 0x0886469C; else, when its +77 is set, +77
 * cleared, its owner's (+92) +698 = 1 and 0x0886B144 (fighter, 0x54 + +194), then 0x08861848 (0x20
 * frame). */
SFA_FUNC(08917118, by_75_469c_or_77_b144) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = (uint32_t)S8(c->r[16] + 75);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] &= 0x80;
    ARG(0) = *W(c->r[16] + 92);
    if (c->r[5] != 0) {
        *B(c->r[16] + 262) = 0;
        ARG(0) = c->r[16]; c->r[31] = 0x08917144u; f_0886469C(c);
        frame_s0_out(c);
        return;
    }
    c->r[5] = (uint32_t)S8(c->r[16] + 77);
    if (c->r[5] != 0) {
        *B(c->r[16] + 77) = 0;
        c->r[5] = 1;
        *B(ARG(0) + 698) = 1;
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        ARG(0) = c->r[16];
        c->r[5] += 0x54; c->r[31] = 0x08917174u; f_0886B144(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0891717Cu; f_08861848(c);
    frame_s0_out(c);
}

/* (obj): while its +6 is clear: 0x0891E940; then, once y (+22) is not past its owner's (+88) floor
 * (+132), +6 one up, y set to it and 0x0891E914 (obj, 0xA); else 0x088219B0 (0x20 frame). */
SFA_FUNC(0891E7DC, e940_to_owner_floor_e914) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 6);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x0891E7FCu; f_0891E940(c);
        ARG(0) = *W(c->r[16] + 88);
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        c->r[6] = (uint32_t)S16(ARG(0) + 132);
        c->r[5] = (int32_t)c->r[6] < (int32_t)c->r[5];
        if (c->r[5] == 0) {
            c->r[5] = *B(c->r[16] + 6) + 1u;
            *B(c->r[16] + 6) = (uint8_t)c->r[5];
            c->r[5] = (uint32_t)S16(ARG(0) + 132);
            ARG(0) = c->r[16];
            *H(c->r[16] + 22) = (uint16_t)c->r[5];
            c->r[5] = 0xA; c->r[31] = 0x0891E834u; f_0891E914(c);
        } else {
            ARG(0) = c->r[16]; c->r[31] = 0x0891E844u; f_088219B0(c);
        }
    }
    frame_s0_out(c);
}

/* (fighter): +7 one up, +96 = 0x20000 its way (+11) and its other speeds cleared, 0x0886D468,
 * 0x088370D8, 0x0887D144, then 0x088616EC (fighter, 0x15 + +194) (0x20 frame). */
SFA_FUNC(08927104, up_slide_three_calls_16ec_15) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    *W(c->r[16] + 108) = 0;
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *W(c->r[16] + 100) = 0;
    *W(c->r[16] + 104) = 0;
    c->r[5] = *B(c->r[16] + 11);
    ARG(0) = 0x20000;
    *W(c->r[29] + 20) = c->r[31];
    if (c->r[5] == 0) ARG(0) = 0xFFFE0000u;
    *W(c->r[16] + 96) = ARG(0);
    ARG(0) = c->r[16]; c->r[31] = 0x08927148u; f_0886D468(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08927150u; f_088370D8(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08927158u; f_0887D144(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16];
    c->r[5] = (c->r[5] + 0x15) & 0xFFFF;
    c->r[31] = 0x0892716Cu; f_088616EC(c);
    frame_s0_out(c);
}

/* (fighter): 0x08861848; when its +77 is 3, +7 one up, in the air (+73 = 1) and +96 = 0xA0000 its way
 * (+11); otherwise x (+16) by +96 (0x20 frame). */
SFA_FUNC(08927264, f61848_by_77_3_leap_or_slide) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08927278u; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    c->r[5] = 3;
    if (ARG(0) == 3) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 1;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 73) = 1;
        c->r[5] = *B(c->r[16] + 11);
        ARG(0) = 0xA0000;
        if (c->r[5] == 0) ARG(0) = 0xFFF60000u;
        *W(c->r[16] + 96) = ARG(0);
    } else {
        ARG(0) = *W(c->r[16] + 16);
        c->r[5] = *W(c->r[16] + 96);
        ARG(0) += c->r[5];
        *W(c->r[16] + 16) = ARG(0);
    }
    frame_s0_out(c);
}

void f_089376A8(Cpu *c);

/* (fighter): 0x08861848; then unless its +76 is set, +237 cleared, +7 one up and +573 the byte at
 * 0x08A6A520 for 3 (when +81 is set) or for its +194 (0x20 frame). */
SFA_FUNC(089279D8, f61848_unless_76_573_by_a520) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089279ECu; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 76);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 237) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        c->r[5] = (uint32_t)S8(c->r[16] + 81);
        ARG(0) = 3;
        if (c->r[5] == 0) ARG(0) = (uint32_t)S8(c->r[16] + 194);
        c->r[5] = 0x08A6A520u;
        ARG(0) += c->r[5];
        ARG(0) = (uint32_t)S8(ARG(0));
        *B(c->r[16] + 573) = (uint8_t)ARG(0);
    }
    frame_s0_out(c);
}

/* (fighter): steps 1, 0, 7, 0, +236 = 2, +235 = 1, +127 and +696 cleared, facing (+11) from +697, +573
 * = 0x1B, +777 = 1, its owner's (+92) +127 = 0x17, then 0x088616EC (fighter, 2) (0x20 frame). */
SFA_FUNC(0892AB20, steps_1_0_7_0_owner_17) {
    c->r[29] -= 0x20;
    c->r[5] = 1;
    *B(ARG(0) + 4) = 1;
    c->r[5] = 7;
    *B(ARG(0) + 5) = 0;
    *B(ARG(0) + 6) = 7;
    c->r[5] = 2;
    *B(ARG(0) + 7) = 0;
    c->r[6] = 1;
    *B(ARG(0) + 236) = 2;
    *B(ARG(0) + 235) = 1;
    c->r[5] = (uint32_t)S8(ARG(0) + 697);
    *B(ARG(0) + 127) = 0;
    *B(ARG(0) + 696) = 0;
    c->r[7] = 0x1B;
    *B(ARG(0) + 11) = (uint8_t)c->r[5];
    *B(ARG(0) + 573) = 0x1B;
    c->r[5] = *W(ARG(0) + 92);
    *B(ARG(0) + 777) = 1;
    c->r[6] = 0x17;
    *B(c->r[5] + 127) = 0x17;
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = 2; c->r[31] = 0x0892AB80u; f_088616EC(c);
    frame_out(c);
}

/* (fighter): steps 1, 0, 7, 0, +236 = 3, +235 = 1, +127 and +696 cleared, facing (+11) from +697, +573
 * = 0x20, its owner's (+92) +127 = 0x1C, +777 = 1, then 0x088616EC (fighter, 0x19) (0x20 frame). */
SFA_FUNC(0893005C, steps_1_0_7_0_owner_1c) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 92);
    c->r[6] = 1;
    *B(ARG(0) + 4) = 1;
    c->r[6] = 7;
    *B(ARG(0) + 5) = 0;
    *B(ARG(0) + 6) = 7;
    c->r[6] = 3;
    *B(ARG(0) + 7) = 0;
    c->r[7] = 1;
    *B(ARG(0) + 236) = 3;
    *B(ARG(0) + 235) = 1;
    c->r[6] = (uint32_t)S8(ARG(0) + 697);
    *B(ARG(0) + 127) = 0;
    *B(ARG(0) + 696) = 0;
    c->r[8] = 0x20;
    *B(ARG(0) + 11) = (uint8_t)c->r[6];
    *B(ARG(0) + 573) = 0x20;
    c->r[6] = 0x1C;
    *B(c->r[5] + 127) = 0x1C;
    *B(ARG(0) + 777) = 1;
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = 0x19; c->r[31] = 0x089300BCu; f_088616EC(c);
    frame_out(c);
}

/* (fighter): at step 0, +262 and +7 = 1, +254 one down unless its +80 is set, +696 cleared and
 * 0x088616EC (fighter, 9); later 0x0886469C when bit 7 of its +75 is set, else 0x08861848 (0x20
 * frame). */
SFA_FUNC(08931AD0, start_262_254_or_by_75) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 7);
    *W(c->r[29] + 16) = c->r[31];
    int later = c->r[5] != 0;
    c->r[5] = 1;
    if (later) {
        c->r[5] = (uint32_t)S8(ARG(0) + 75);
        if ((int32_t)c->r[5] < 0) { c->r[31] = 0x08931B2Cu; f_0886469C(c); }
        else { c->r[31] = 0x08931B40u; f_08861848(c); }
        frame_out(c);
        return;
    }
    *B(ARG(0) + 262) = 1;
    c->r[6] = (uint32_t)S8(ARG(0) + 80);
    *B(ARG(0) + 7) = 1;
    if (c->r[6] == 0) {
        c->r[5] = (uint32_t)S8(ARG(0) + 254) - 1;
        *B(ARG(0) + 254) = (uint8_t)c->r[5];
    }
    *B(ARG(0) + 696) = 0;
    c->r[5] = 9; c->r[31] = 0x08931B0Cu; f_088616EC(c);
    frame_out(c);
}

/* (fighter): when bit 7 of its +75 is set, 0x0886E3CC (its owner (+92), 9, 8) and (fighter, 9, 8), +7
 * one up, 0x0887DD30 (fighter, 0x6C) and 0x088616EC (fighter, 4); else 0x08861848 (0x20 frame). */
SFA_FUNC(0893252C, by_75_two_e3cc_dd30_16ec_4) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] >= 0) { ARG(0) = c->r[16]; c->r[31] = 0x08932598u; f_08861848(c); frame_s0_out(c); return; }
    ARG(0) = *W(c->r[16] + 92); c->r[5] = 9; c->r[6] = 8; c->r[31] = 0x08932554u; f_0886E3CC(c);
    ARG(0) = c->r[16]; c->r[5] = 9; c->r[6] = 8; c->r[31] = 0x08932564u; f_0886E3CC(c);
    c->r[5] = *B(c->r[16] + 7) + 1u;
    ARG(0) = c->r[16];
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    c->r[5] = 0x6C; c->r[31] = 0x0893257Cu; f_0887DD30(c);
    ARG(0) = c->r[16]; c->r[5] = 4; c->r[31] = 0x08932588u; f_088616EC(c);
    frame_s0_out(c);
}

/* (fighter): 0x089376A8; once y (+22) is below its floor (+132), it lands there (+20, +73, +262
 * cleared), +7 one up, 0x0887C614 and 0x088616EC (fighter, 0x1F); else 0x08861848 (0x20 frame). */
SFA_FUNC(089386A0, f76a8_land_c614_16ec_1f) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089386B4u; f_089376A8(c);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (int32_t)c->r[5] < (int32_t)ARG(0);
    if (c->r[5] == 0) { ARG(0) = c->r[16]; c->r[31] = 0x08938708u; f_08861848(c); frame_s0_out(c); return; }
    c->r[5] = *B(c->r[16] + 7);
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    ARG(0) = c->r[5] + 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 73) = 0;
    *H(c->r[16] + 20) = 0;
    *B(c->r[16] + 262) = 0;
    ARG(0) = c->r[16]; c->r[31] = 0x089386ECu; f_0887C614(c);
    ARG(0) = c->r[16]; c->r[5] = 0x1F; c->r[31] = 0x089386F8u; f_088616EC(c);
    frame_s0_out(c);
}

void f_0886BF84(Cpu *c); void f_0886DBE8(Cpu *c); void f_08961448(Cpu *c);

/* (fighter): its count at +83, when set, one down; at zero, its side's bit (1 << +337) set in the byte
 * at 0x092E1233; then 0x08861848 (0x20 frame). */
SFA_FUNC(0894067C, count_83_mark_side) {
    c->r[29] -= 0x20;
    c->r[5] = ARG(0) + 0x52;
    c->r[6] = (uint32_t)S8(c->r[5] + 1);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] += 1;
    if (c->r[6] != 0) {
        c->r[6] = (uint32_t)S8(c->r[5]) - 1;
        c->r[7] = c->r[6] << 24;
        *B(c->r[5]) = (uint8_t)c->r[6];
        c->r[5] = (uint32_t)((int32_t)c->r[7] >> 24);
        if (c->r[5] == 0) {
            c->r[5] = (uint32_t)S8(ARG(0) + 337);
            c->r[6] = 1;
            c->r[5] = c->r[6] << (c->r[5] & 31);
            c->r[6] = 0x092E1228u;
            c->r[7] = (uint32_t)S8(c->r[6] + 11);
            c->r[5] = c->r[7] | c->r[5];
            *B(c->r[6] + 11) = (uint8_t)c->r[5];
        }
    }
    c->r[31] = 0x089406E0u; f_08861848(c);
    frame_out(c);
}

/* (fighter): v0 = whether 0x0886BF84 says so; when it does, steps 1, 0, 7, 0, +236 cleared, +235 = 1,
 * facing (+11) from +697 and 0x0886DBE8 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(0894F5D4, if_bf84_steps_1_0_7_0_dbe8) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = 0; c->r[31] = 0x0894F5F0u; f_0886BF84(c);
    int yes = c->r[2] != 0;
    ARG(0) = 1;
    if (yes) {
        *B(c->r[16] + 4) = 1;
        ARG(0) = 7;
        *B(c->r[16] + 5) = 0;
        *B(c->r[16] + 6) = 7;
        *B(c->r[16] + 7) = 0;
        *B(c->r[16] + 236) = 0;
        ARG(0) = 1;
        c->r[5] = (uint32_t)S8(c->r[16] + 697);
        *B(c->r[16] + 235) = 1;
        c->r[17] = 1;
        *B(c->r[16] + 11) = (uint8_t)c->r[5];
        ARG(0) = c->r[16]; c->r[31] = 0x0894F62Cu; f_0886DBE8(c);
    }
    c->r[2] = c->r[17];
    tail_s0_s1(c);
}

/* (fighter): its count at +82, when set, one down (+262 cleared when it reaches zero); then 0x0886A530
 * and 0x0886469C when bit 7 of its +75 is set, else 0x0886DB2C and 0x08861848 (0x20 frame). */
SFA_FUNC(089511A0, count_82_262_by_75) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S16(c->r[16] + 82);
    *W(c->r[29] + 20) = c->r[31];
    int none = ARG(0) == 0;
    ARG(0) -= 1;
    if (!none) {
        c->r[5] = ARG(0) << 16;
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
        ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
        if (ARG(0) == 0) *B(c->r[16] + 262) = 0;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x089511E8u; f_0886A530(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089511F0u; f_0886469C(c);
    } else {
        ARG(0) = c->r[16]; c->r[31] = 0x08951200u; f_0886DB2C(c);
        ARG(0) = c->r[16]; c->r[31] = 0x08951208u; f_08861848(c);
    }
    frame_s0_out(c);
}

/* (fighter): v0 = whether 0x0886BF84 says so; when it does, steps 1, 0, 7, 0, +236 = 13, +235 = 1 and
 * facing (+11) from +697 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(089538FC, if_bf84_steps_1_0_7_0_236_d) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = 0; c->r[31] = 0x08953918u; f_0886BF84(c);
    int yes = c->r[2] != 0;
    ARG(0) = 1;
    if (yes) {
        *B(c->r[16] + 4) = 1;
        ARG(0) = 7;
        *B(c->r[16] + 5) = 0;
        *B(c->r[16] + 6) = 7;
        ARG(0) = 0xD;
        *B(c->r[16] + 7) = 0;
        *B(c->r[16] + 236) = 0xD;
        c->r[5] = 1;
        ARG(0) = (uint32_t)S8(c->r[16] + 697);
        *B(c->r[16] + 235) = 1;
        c->r[17] = 1;
        *B(c->r[16] + 11) = (uint8_t)ARG(0);
    }
    c->r[2] = c->r[17];
    tail_s0_s1(c);
}

/* (fighter): +7 one up, 0x0886CA2C (fighter, 15), then its four speeds (+96..+108) from the 16 bytes
 * for its +194 at 0x08A830F8 (0x20 frame). */
SFA_FUNC(08954030, up_ca2c_speeds_by_194) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *B(c->r[16] + 7) + 1u;
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 0xF; c->r[31] = 0x08954054u; f_0886CA2C(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[5] = 0x08A830F8u;
    ARG(0) = (ARG(0) << 4) + c->r[5];
    c->r[5] = *W(ARG(0));
    *W(c->r[16] + 96) = c->r[5];
    c->r[5] = *W(ARG(0) + 4);
    *W(c->r[16] + 100) = c->r[5];
    c->r[5] = *W(ARG(0) + 8);
    *W(c->r[16] + 104) = c->r[5];
    ARG(0) = *W(ARG(0) + 12);
    *W(c->r[16] + 108) = ARG(0);
    frame_s0_out(c);
}

/* (fighter): +7 one up, +237 = 1 when +81 is set (else -1), +823 = 0x32, 0x0887D144, 0x0886D468,
 * 0x088370D8, then 0x088616EC (fighter, 9) (0x20 frame). */
SFA_FUNC(089548DC, up_237_823_three_calls_16ec_9) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 7);
    c->r[6] = (uint32_t)S8(ARG(0) + 81);
    c->r[5] += 1;
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    ARG(0) = c->r[6] != 0 ? 1 : 0xFFFFFFFFu;
    *B(c->r[16] + 237) = (uint8_t)ARG(0);
    ARG(0) = 0x32;
    c->r[5] = c->r[16] + 0x334;
    *B(c->r[5] + 3) = 0x32;
    ARG(0) = c->r[16]; c->r[31] = 0x08954928u; f_0887D144(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08954930u; f_0886D468(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08954938u; f_088370D8(c);
    ARG(0) = c->r[16]; c->r[5] = 9; c->r[31] = 0x08954944u; f_088616EC(c);
    frame_s0_out(c);
}

SFA_FUNC(088EEE78, steps_1_0_7_0_owner_16) { steps_1_0_7_0_owner_16_at(c, 0x088EEED8u); }
SFA_FUNC(08962E3C, steps_1_0_7_0_owner_16_b) { steps_1_0_7_0_owner_16_at(c, 0x08962E9Cu); }
SFA_FUNC(088EFC34, step_7_then_clear_824_near_floor) { step_7_then_clear_824_at(c, 0x08A43AF4u, 0x088EFC64u); }
SFA_FUNC(08963F74, step_7_then_clear_824_near_floor_b) { step_7_then_clear_824_at(c, 0x08A8A914u, 0x08963FA4u); }

/* (fighter): 0x08861848 while the byte at 0x092E124C or 0x092E1244 is set; else +7 one up and 0x0886163C
 * (fighter, 0x23 when its +692 is 6, else 0x24) (0x20 frame). */
SFA_FUNC(0895809C, unless_round_flags_163c_by_692) {
    c->r[29] -= 0x20;
    c->r[5] = 0x092E1228u;
    c->r[6] = (uint32_t)S8(c->r[5] + 36);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[6] == 0) {
        c->r[5] = (uint32_t)S8(c->r[5] + 28);
        if (c->r[5] == 0) {
            c->r[5] = *B(ARG(0) + 7);
            c->r[6] = (uint32_t)S8(ARG(0) + 692);
            c->r[5] += 1;
            *B(ARG(0) + 7) = (uint8_t)c->r[5];
            c->r[5] = 6;
            if (c->r[6] == 6) { c->r[5] = 0x23; c->r[31] = 0x089580E8u; f_0886163C(c); }
            else { c->r[5] = 0x24; c->r[31] = 0x089580FCu; f_0886163C(c); }
            frame_out(c);
            return;
        }
    }
    c->r[31] = 0x08958110u; f_08861848(c);
    frame_out(c);
}

/* (obj): while its owner's (+88) +77 is below zero and the owner is within 0x70 to its left or 0x70 to
 * its right (x +18), +5 one up and 0x088219B0; then 0x088215C4 (0x20 frame). */
SFA_FUNC(0895B014, near_owner_up_5_19b0) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *W(c->r[16] + 88);
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 20) = c->r[31];
    if ((int32_t)c->r[5] < 0) {
        ARG(0) = (uint32_t)S16(ARG(0) + 18);
        c->r[5] = (uint32_t)S16(c->r[16] + 18);
        ARG(0) = ARG(0) - c->r[5] + 0x70;
        ARG(0) = (uint32_t)(int32_t)(int16_t)ARG(0) & 0xFFFF;
        ARG(0) = (int32_t)ARG(0) < 225;
        if (ARG(0) != 0) {
            c->r[5] = *B(c->r[16] + 5) + 1u;
            ARG(0) = c->r[16];
            *B(c->r[16] + 5) = (uint8_t)c->r[5];
            c->r[31] = 0x0895B070u; f_088219B0(c);
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0895B078u; f_088215C4(c);
    frame_s0_out(c);
}

/* (fighter): 0x08861848; then unless its +77 is set, +7 one up, in the air (+73 = 1) and its speeds set
 * (+96 0x40000, +104 -0x800, +100 0x88000, +108 -0x5800); then 0x0886DDCC (0x20 frame). */
SFA_FUNC(0895F8C4, f61848_unless_77_jump_ddcc) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0895F8D8u; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 7) + 1u;
        c->r[5] = 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 73) = 1;
        ARG(0) = 0x40000;
        *W(c->r[16] + 96) = 0x40000;
        c->r[5] = 0xFFFFF800u;
        ARG(0) = 0x90000;
        *W(c->r[16] + 104) = 0xFFFFF800u;
        ARG(0) = 0x88000;
        c->r[5] = 0xFFFFA800u;
        *W(c->r[16] + 100) = 0x88000;
        *W(c->r[16] + 108) = 0xFFFFA800u;
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0895F924u; f_0886DDCC(c);
    frame_s0_out(c);
}

/* (fighter): 0x08961448; once y (+22) is not past its floor (+132), it lands there (+20, +73, +235,
 * +262 cleared), +7 one up and 0x088616EC (fighter, 0xC); else 0x08861848 (0x20 frame). */
SFA_FUNC(08960500, f1448_land_16ec_c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08960514u; f_08961448(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (c->r[5] != 0) { ARG(0) = c->r[16]; c->r[31] = 0x08960564u; f_08861848(c); frame_s0_out(c); return; }
    c->r[5] = *B(c->r[16] + 7);
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    ARG(0) = c->r[5] + 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *H(c->r[16] + 20) = 0;
    *B(c->r[16] + 73) = 0;
    *B(c->r[16] + 235) = 0;
    *B(c->r[16] + 262) = 0;
    ARG(0) = c->r[16]; c->r[5] = 0xC; c->r[31] = 0x08960554u; f_088616EC(c);
    frame_s0_out(c);
}

void f_08963F34(Cpu *c); void f_0886E294(Cpu *c); void f_0896F62C(Cpu *c);

SFA_FUNC(088F1D28, by_owner_539_73_show_or_next) { by_owner_539_73_show_or_next_at(c, 0x088F1D6Cu, 0x088F1D74u); }
SFA_FUNC(089665C4, by_owner_539_73_show_or_next_b) { by_owner_539_73_show_or_next_at(c, 0x08966608u, 0x08966610u); }

/* (fighter): 0x08963F34; when it says so, 0x0887C614 and it lands (y +22 its floor +132, +20 cleared),
 * then 0x0886469C when its +373 is set, else +7 one up and 0x088616EC (fighter, 0x2E); otherwise
 * 0x08861848 (0x20 frame). */
SFA_FUNC(0896481C, f3f34_land_by_373) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08964830u; f_08963F34(c);
    if (c->r[2] == 0) { ARG(0) = c->r[16]; c->r[31] = 0x08964840u; f_08861848(c); frame_s0_out(c); return; }
    ARG(0) = c->r[16]; c->r[31] = 0x08964850u; f_0887C614(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S8(c->r[16] + 373);
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    *H(c->r[16] + 20) = 0;
    if (c->r[5] != 0) { ARG(0) = c->r[16]; c->r[31] = 0x0896488Cu; f_0886469C(c); frame_s0_out(c); return; }
    c->r[5] = *B(c->r[16] + 7) + 1u;
    ARG(0) = c->r[16];
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    c->r[5] = 0x2E; c->r[31] = 0x0896487Cu; f_088616EC(c);
    frame_s0_out(c);
}

/* (fighter): 0x08861848; then unless its +77 is set, +237 cleared, +7 one up, 0x0886E294 and +573 the
 * byte at 0x08A8B828 for 3 (when +81 is set) or for its +194 (0x20 frame). */
SFA_FUNC(08967CCC, f61848_unless_77_e294_573) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08967CE0u; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 237) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; c->r[31] = 0x08967D04u; f_0886E294(c);
        c->r[5] = (uint32_t)S8(c->r[16] + 81);
        ARG(0) = 0x08A8B828u;
        if (c->r[5] != 0) ARG(0) = (uint32_t)S8(ARG(0) + 3);
        else {
            c->r[5] = (uint32_t)S8(c->r[16] + 194);
            ARG(0) = c->r[5] + ARG(0);
            ARG(0) = (uint32_t)S8(ARG(0));
        }
        *B(c->r[16] + 573) = (uint8_t)ARG(0);
    }
    frame_s0_out(c);
}

/* (fighter): the handler for its +7 called, from the table at 0x08A8B9D8 (then 0x0886DDCC) when its
 * +192 is 2, else from the one at 0x08A8B9BC (0x20 frame). */
SFA_FUNC(08969D54, step_7_by_192) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = (uint32_t)S8(c->r[16] + 192);
    ARG(0) = *B(c->r[16] + 7);
    c->r[6] = 2;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) <<= 2;
    if (c->r[5] == 2) {
        c->r[5] = 0x08A8B9D8u;
        ARG(0) += c->r[5];
        c->r[5] = *W(ARG(0));
        ARG(0) = c->r[16]; c->r[31] = 0x08969DB0u; rt_call_indirect(c, c->r[5]);
        ARG(0) = c->r[16]; c->r[31] = 0x08969DB8u; f_0886DDCC(c);
    } else {
        c->r[5] = 0x08A8B9BCu;
        ARG(0) += c->r[5];
        c->r[5] = *W(ARG(0));
        ARG(0) = c->r[16]; c->r[31] = 0x08969D90u; rt_call_indirect(c, c->r[5]);
    }
    frame_s0_out(c);
}

/* (fighter): its count at +83 one down; once below zero, +7 one up and its side's bit (1 << +337) set
 * in the byte at 0x092E1233; then 0x08861848 (0x20 frame). */
SFA_FUNC(0896ABAC, count_83_up_mark_side) {
    c->r[29] -= 0x20;
    c->r[5] = ARG(0) + 0x53;
    c->r[6] = (uint32_t)S8(c->r[5]) - 1;
    c->r[7] = c->r[6] << 24;
    *B(c->r[5]) = (uint8_t)c->r[6];
    c->r[5] = (uint32_t)((int32_t)c->r[7] >> 24);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)c->r[5] < 0) {
        c->r[5] = *B(ARG(0) + 7) + 1u;
        c->r[6] = 0x092E0000u;
        *B(ARG(0) + 7) = (uint8_t)c->r[5];
        c->r[5] = c->r[6] + 0x1228;
        c->r[6] = (uint32_t)S8(ARG(0) + 337);
        c->r[7] = (uint32_t)S8(c->r[5] + 11);
        c->r[8] = 1;
        c->r[6] = c->r[8] << (c->r[6] & 31);
        c->r[6] = c->r[7] | c->r[6];
        *B(c->r[5] + 11) = (uint8_t)c->r[6];
    }
    c->r[31] = 0x0896AC0Cu; f_08861848(c);
    frame_out(c);
}

/* (fighter): 0x0896F62C; once y (+22) is not past its floor (+132) (as half-words), it lands there (+20,
 * +73 cleared), +7 one up and 0x0887C614; then 0x08861848 unless its +77 is set (0x20 frame). */
SFA_FUNC(0896F118, f62c_land_c614_unless_77) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0896F12Cu; f_0896F62C(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    c->r[6] = ARG(0) & 0xFFFF;
    c->r[5] &= 0xFFFF;
    c->r[5] = (int32_t)c->r[6] < (int32_t)c->r[5];
    if (c->r[5] == 0) {
        c->r[5] = *B(c->r[16] + 7);
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        ARG(0) = c->r[5] + 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *H(c->r[16] + 20) = 0;
        *B(c->r[16] + 73) = 0;
        ARG(0) = c->r[16]; c->r[31] = 0x0896F168u; f_0887C614(c);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = 0x0896F17Cu; f_08861848(c); }
    frame_s0_out(c);
}

void f_0886AE04(Cpu *c); void f_0886D678(Cpu *c); void f_08987440(Cpu *c); void f_08864888(Cpu *c);

/* (fighter): 0x0886CA2C (fighter, 3), +262 = 1; then when 0x0886AE04 (fighter, 0x2A) says so, +7 = 2,
 * 0x088616EC (fighter, 0x2A) and 0x0886DEC8; else +7 one up and 0x088616EC (fighter, 0x2C) (0x20
 * frame). */
SFA_FUNC(08975E6C, ca2c_by_ae04_16ec_2a_2c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 3; c->r[31] = 0x08975E84u; f_0886CA2C(c);
    ARG(0) = 1;
    *B(c->r[16] + 262) = 1;
    ARG(0) = c->r[16]; c->r[5] = 0x2A; c->r[31] = 0x08975E98u; f_0886AE04(c);
    int no = c->r[2] == 0;
    ARG(0) = 2;
    if (!no) {
        *B(c->r[16] + 7) = 2;
        ARG(0) = c->r[16]; c->r[5] = 0x2A; c->r[31] = 0x08975EB0u; f_088616EC(c);
        ARG(0) = c->r[16]; c->r[31] = 0x08975EB8u; f_0886DEC8(c);
    } else {
        c->r[5] = *B(c->r[16] + 7) + 1u;
        ARG(0) = c->r[16];
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 0x2C; c->r[31] = 0x08975ED8u; f_088616EC(c);
    }
    frame_s0_out(c);
}

/* (fighter): 0x0886D678; then when its +77 is set, +7 one up, +82 = 14 and its speeds set (+96
 * 0x70000, +104 -0x7000, the other way facing left) (0x20 frame). */
SFA_FUNC(0897B86C, d678_if_77_slide_70000) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0897B880u; f_0886D678(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7) + 1u;
        c->r[5] = 0xE;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = *B(c->r[16] + 11);
        *H(c->r[16] + 82) = 0xE;
        if (ARG(0) != 0) {
            ARG(0) = 0x70000; c->r[5] = 0xFFFF9000u;
            *W(c->r[16] + 96) = 0x70000; *W(c->r[16] + 104) = 0xFFFF9000u;
        } else {
            ARG(0) = 0xFFF90000u; c->r[5] = 0x7000;
            *W(c->r[16] + 96) = 0xFFF90000u; *W(c->r[16] + 104) = 0x7000;
        }
    }
    frame_s0_out(c);
}

/* (fighter): when its +77 is set, +7 one up and, when its +135 is set, 0x0886B144 (fighter, 0x24);
 * then 0x08861848 and 0x0886DDCC (0x20 frame). */
SFA_FUNC(0897D8D8, if_77_up_b144_by_135) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    uint32_t b1 = 0x0897D8F8u, b2 = 0x0897D900u;
    if (c->r[5] != 0) {
        ARG(0) = *B(c->r[16] + 7) + 1u;
        c->r[5] = (uint32_t)S8(c->r[16] + 135);
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        if (c->r[5] != 0) {
            ARG(0) = c->r[16]; c->r[5] = 0x24; c->r[31] = 0x0897D940u; f_0886B144(c);
            b1 = 0x0897D948u; b2 = 0x0897D950u;
        } else { b1 = 0x0897D924u; b2 = 0x0897D92Cu; }
    }
    ARG(0) = c->r[16]; c->r[31] = b1; f_08861848(c);
    ARG(0) = c->r[16]; c->r[31] = b2; f_0886DDCC(c);
    frame_s0_out(c);
}

/* (fighter): 0x08861848; then unless its +76 is set, +7, +196, +237 cleared, 0x0886E294, +573 cleared
 * (when +81 is set) or the half-word for its +194 at 0x08A927EA, and +502 cleared (0x20 frame). */
SFA_FUNC(0897FCAC, f61848_unless_76_e294_573_502) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0897FCC0u; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 76);
    if (ARG(0) == 0) {
        *B(c->r[16] + 7) = 0;
        *B(c->r[16] + 196) = 0;
        *B(c->r[16] + 237) = 0;
        ARG(0) = c->r[16]; c->r[31] = 0x0897FCE0u; f_0886E294(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 81);
        if (ARG(0) != 0) *B(c->r[16] + 573) = 0;
        else {
            ARG(0) = (uint32_t)S8(c->r[16] + 194);
            c->r[5] = 0x08A927EAu;
            ARG(0) = ARG(0) + ARG(0) + c->r[5];
            ARG(0) = (uint32_t)S16(ARG(0));
            *B(c->r[16] + 573) = (uint8_t)ARG(0);
        }
        *B(c->r[16] + 502) = 0;
    }
    frame_s0_out(c);
}

/* (fighter): when its +77 is set, +7 one up, +237 = 1 when +81 is set (else -1) and 0x0887FD2C
 * (fighter, 0x28 when bit 7 of its +386 is set, else 0x23, 0x60); then 0x08861848 (0x20 frame). */
SFA_FUNC(08985A20, if_77_up_fd2c_by_386) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S8(c->r[16] + 81);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = 0xFFFFFFFFu;
        if (c->r[5] != 0) ARG(0) = 1;
        *B(c->r[16] + 237) = (uint8_t)ARG(0);
        c->r[5] = (uint32_t)S8(c->r[16] + 386);
        ARG(0) = 0x23;
        if ((int32_t)c->r[5] < 0) ARG(0) = 0x28;
        c->r[5] = ARG(0);
        c->r[6] = 0x60;
        ARG(0) = c->r[16]; c->r[31] = 0x08985A78u; f_0887FD2C(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08985A80u; f_08861848(c);
    frame_s0_out(c);
}

/* (fighter): 0x08987440; once it is falling (+100 below zero) and y (+22) is no more than 0x20 above its
 * floor (+132), it lands there (+20, +73 cleared) and 0x08864888; else 0x08861848 (0x20 frame). */
SFA_FUNC(08985DCC, f7440_land_near_floor_4888) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08985DE0u; f_08987440(c);
    ARG(0) = *W(c->r[16] + 100);
    if ((int32_t)ARG(0) >= 0) { ARG(0) = c->r[16]; c->r[31] = 0x08985DF4u; f_08861848(c); frame_s0_out(c); return; }
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    c->r[6] = ARG(0) - 0x20;
    c->r[5] = (int32_t)c->r[6] < (int32_t)c->r[5];
    int high = c->r[5] != 0;
    c->r[5] = 0;
    if (high) { ARG(0) = c->r[16]; c->r[31] = 0x08985E18u; f_08861848(c); frame_s0_out(c); return; }
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    *B(c->r[16] + 73) = 0;
    ARG(0) = 0;
    *H(c->r[16] + 20) = 0;
    ARG(0) = c->r[16]; c->r[31] = 0x08985E38u; f_08864888(c);
    frame_s0_out(c);
}

void f_0882196C(Cpu *c);

/* (fighter): 0x08862004; once y (+22) is not past its floor (+132), it lands there (+20, +262, +73
 * cleared), +7 one up and 0x088616EC (fighter, 0x39 + +194); else 0x08861848 (0x20 frame). */
SFA_FUNC(0898BF20, f2004_land_16ec_39) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0898BF34u; f_08862004(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (c->r[5] != 0) { ARG(0) = c->r[16]; c->r[31] = 0x0898BF50u; f_08861848(c); frame_s0_out(c); return; }
    c->r[5] = *B(c->r[16] + 7);
    c->r[6] = (uint32_t)S8(c->r[16] + 194);
    c->r[5] += 1;
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    *H(c->r[16] + 20) = 0;
    *B(c->r[16] + 262) = 0;
    c->r[5] = c->r[6] + 0x39;
    *B(c->r[16] + 73) = 0;
    c->r[5] &= 0xFFFF;
    ARG(0) = c->r[16]; c->r[31] = 0x0898BF84u; f_088616EC(c);
    frame_s0_out(c);
}

/* (fighter): +7 one up; then when 0x0886AE04 (fighter, 0x1F when its +193 is set, else 0x1D) says so,
 * +7 = 2 and 0x088616EC (fighter, 4), else 0x088616EC (fighter, 2) (0x20 frame). */
SFA_FUNC(0898CE90, up_ae04_by_193_16ec) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = (uint32_t)S8(c->r[16] + 193);
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = 0x1F;
    *W(c->r[29] + 20) = c->r[31];
    if (c->r[5] == 0) ARG(0) = 0x1D;
    c->r[5] = ARG(0);
    ARG(0) = c->r[16]; c->r[31] = 0x0898CEC8u; f_0886AE04(c);
    ARG(0) = c->r[16];
    if (c->r[2] != 0) {
        ARG(0) = 2;
        *B(c->r[16] + 7) = 2;
        ARG(0) = c->r[16]; c->r[5] = 4; c->r[31] = 0x0898CEE4u; f_088616EC(c);
    } else {
        c->r[5] = 2; c->r[31] = 0x0898CEF4u; f_088616EC(c);
    }
    frame_s0_out(c);
}

/* (obj): +9 = 2, +82 = 0x60, it moves 0x100 back (x +18) and +96 = 0xA0000 its way (+11), then
 * 0x0882196C (obj, the word at 0x08A94BCC) (0x20 frame). */
SFA_FUNC(0898DFA4, back_100_speed_196c) {
    c->r[29] -= 0x20;
    c->r[5] = 2;
    *B(ARG(0) + 9) = 2;
    c->r[6] = 0x60;
    c->r[7] = *B(ARG(0) + 11);
    *H(ARG(0) + 82) = 0x60;
    c->r[6] = (uint32_t)S16(ARG(0) + 18);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = 0x08A94BB0u;
    if (c->r[7] != 0) {
        c->r[7] = 0xA0000;
        c->r[6] -= 0x100;
    } else {
        c->r[7] = 0xFFF60000u;
        c->r[6] += 0x100;
    }
    *W(ARG(0) + 96) = c->r[7];
    *H(ARG(0) + 18) = (uint16_t)c->r[6];
    c->r[6] = *W(c->r[5] + 28);
    c->r[5] = c->r[6]; c->r[31] = 0x0898E004u; f_0882196C(c);
    frame_out(c);
}

/* (fighter): the handler the table at 0x08A96708 holds for its +7, called; then the one at 0x08A96714
 * holds for its +196, called with (fighter, its +600 as it was) (s0, s1 kept, 0x20 frame). */
SFA_FUNC(0899018C, step_7_then_196_with_600) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = 0x08A96708u;
    ARG(0) <<= 2;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(c->r[16] + 600);
    ARG(0) += c->r[5];
    c->r[5] = *W(ARG(0));
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x089901C4u; rt_call_indirect(c, c->r[5]);
    ARG(0) = (uint32_t)S8(c->r[16] + 196);
    c->r[5] = 0x08A96714u;
    ARG(0) = (ARG(0) << 2) + c->r[5];
    c->r[6] = *W(ARG(0));
    ARG(0) = c->r[16]; c->r[5] = c->r[17]; c->r[31] = 0x089901E8u; rt_call_indirect(c, c->r[6]);
    tail_s0_s1(c);
}

/* (fighter): +7 one up, +696 = 1, +543 = 2, +123, +78, +196..+199 cleared, 0x0887D144, 0x0886D468,
 * 0x088370D8, then 0x088616EC (fighter, 0x67) (0x20 frame). Two copies. */
static void up_543_three_calls_16ec_67_at(Cpu *c, uint32_t b1, uint32_t b2, uint32_t b3, uint32_t b4) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7) + 1u;
    c->r[5] = 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = 2;
    *B(c->r[16] + 696) = 1;
    *B(c->r[16] + 543) = 2;
    *B(c->r[16] + 123) = 0;
    *B(c->r[16] + 78) = 0;
    for (int k = 199; k >= 196; k--) *B(c->r[16] + k) = 0;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = b1; f_0887D144(c);
    ARG(0) = c->r[16]; c->r[31] = b2; f_0886D468(c);
    ARG(0) = c->r[16]; c->r[31] = b3; f_088370D8(c);
    ARG(0) = c->r[16]; c->r[5] = 0x67; c->r[31] = b4; f_088616EC(c);
    frame_s0_out(c);
}

/* (fighter): 0x08861848; then when bit 7 of its +77 is set, +7 one up, +82 = 0x31, +237 = 1 when +81 is
 * set (else -1) and 0x0887FD2C (fighter, -2, 0x1E) (0x20 frame). Two copies. */
static void f61848_by_77_neg_fd2c_1e_at(Cpu *c, uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = b1; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = *B(c->r[16] + 7) + 1u;
        c->r[5] = 0x31;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = (uint32_t)S8(c->r[16] + 81);
        *H(c->r[16] + 82) = 0x31;
        ARG(0) = ARG(0) != 0 ? 1 : 0xFFFFFFFFu;
        *B(c->r[16] + 237) = (uint8_t)ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = 0xFFFFFFFEu;
        c->r[6] = 0x1E; c->r[31] = b2; f_0887FD2C(c);
    }
    frame_s0_out(c);
}

void f_08999370(Cpu *c);

SFA_FUNC(089917B0, up_543_three_calls_16ec_67) { up_543_three_calls_16ec_67_at(c, 0x089917FCu, 0x08991804u, 0x0899180Cu, 0x08991818u); }
SFA_FUNC(08997934, up_543_three_calls_16ec_67_b) { up_543_three_calls_16ec_67_at(c, 0x08997980u, 0x08997988u, 0x08997990u, 0x0899799Cu); }
SFA_FUNC(08991828, f61848_by_77_neg_fd2c_1e) { f61848_by_77_neg_fd2c_1e_at(c, 0x0899183Cu, 0x08991888u); }
SFA_FUNC(089979AC, f61848_by_77_neg_fd2c_1e_b) { f61848_by_77_neg_fd2c_1e_at(c, 0x089979C0u, 0x08997A0Cu); }

/* (obj, x): while the byte at 0x092E1252 is set, its step (+4) one up; else the handler a table holds
 * for its +3, called with (obj, x) (0x20 frame). Two copies. */
static void by_1252_next_or_step_3_at(Cpu *c, uint32_t table, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[6] = c->r[5];
    c->r[5] = 0x092E1228u;
    c->r[7] = (uint32_t)S8(c->r[5] + 42);
    c->r[5] = ARG(0);
    *W(c->r[29] + 16) = c->r[31];
    ARG(0) = c->r[6];
    if (c->r[7] != 0) {
        ARG(0) = *B(c->r[5] + 4) + 1u;
        *B(c->r[5] + 4) = (uint8_t)ARG(0);
        frame_out(c);
        return;
    }
    c->r[6] = ARG(0);
    ARG(0) = *B(c->r[5] + 3);
    c->r[7] = table;
    ARG(0) = (ARG(0) << 2) + c->r[7];
    c->r[7] = *W(ARG(0));
    ARG(0) = c->r[5];
    c->r[5] = c->r[6]; c->r[31] = back; rt_call_indirect(c, c->r[7]);
    frame_out(c);
}
SFA_FUNC(089934A0, by_1252_next_or_step_3) { by_1252_next_or_step_3_at(c, 0x08A96968u, 0x08993504u); }
SFA_FUNC(0899984C, by_1252_next_or_step_3_b) { by_1252_next_or_step_3_at(c, 0x08A98B88u, 0x089998B0u); }

/* (fighter): 0x08999370; when it says so and y (+22) is below its floor (+132), step 3, it lands (y
 * +20 the floor, +73 cleared), +104 = -0x4000 and 0x088616EC (fighter, 0x35); else 0x08861848 (0x20
 * frame). */
SFA_FUNC(08995558, f9370_land_step_3_35) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0899556Cu; f_08999370(c);
    if (c->r[2] != 0) {
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = (int32_t)c->r[5] < (int32_t)ARG(0);
        int below = c->r[5] != 0;
        c->r[5] = 3;
        if (below) {
            ARG(0) <<= 16;
            *B(c->r[16] + 7) = 3;
            *W(c->r[16] + 20) = ARG(0);
            ARG(0) = 0xFFFFC000u;
            *B(c->r[16] + 73) = 0;
            *W(c->r[16] + 104) = 0xFFFFC000u;
            ARG(0) = c->r[16]; c->r[5] = 0x35; c->r[31] = 0x089955BCu; f_088616EC(c);
            frame_s0_out(c);
            return;
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08995590u; f_08861848(c);
    frame_s0_out(c);
}

/* (fighter): 0x08999370; +73 cleared when it and +77 are set; then once +96 is below zero, +7 one up and
 * 0x088616EC (fighter, 0x25 + +194); else 0x08861848 (0x20 frame). */
SFA_FUNC(089961E8, f9370_back_16ec_25) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089961FCu; f_08999370(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 73);
    if (ARG(0) != 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 77);
        if (ARG(0) != 0) *B(c->r[16] + 73) = 0;
    }
    ARG(0) = *W(c->r[16] + 96);
    if ((int32_t)ARG(0) >= 0) { ARG(0) = c->r[16]; c->r[31] = 0x0899622Cu; f_08861848(c); frame_s0_out(c); return; }
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    c->r[5] = (c->r[5] + 0x25) & 0xFFFF;
    ARG(0) = c->r[16]; c->r[31] = 0x08996250u; f_088616EC(c);
    frame_s0_out(c);
}

void f_0887335C(Cpu *c);

/* (fighter): when its +77 is set, +7 one up, the byte at 0x092E124B = 0x30, 0x0886B68C (fighter, 0x52),
 * 0x0886E3CC (its owner (+92), 9, 4) and (fighter, 9, 4); then 0x08861848 (0x20 frame). */
SFA_FUNC(0899C7F8, if_77_b68c_52_two_e3cc) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = *B(c->r[16] + 7) + 1u;
        c->r[5] = 0x30;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = 0x092E1228u;
        *B(ARG(0) + 35) = 0x30;
        ARG(0) = c->r[16]; c->r[5] = 0x52; c->r[31] = 0x0899C838u; f_0886B68C(c);
        ARG(0) = *W(c->r[16] + 92); c->r[5] = 9; c->r[6] = 4; c->r[31] = 0x0899C848u; f_0886E3CC(c);
        ARG(0) = c->r[16]; c->r[5] = 9; c->r[6] = 4; c->r[31] = 0x0899C858u; f_0886E3CC(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0899C860u; f_08861848(c);
    frame_s0_out(c);
}

/* (fighter): when its +77 is set, +77 cleared, +7 one up, 0x0887DD30 (fighter, 0x55), 0x0887335C (its
 * owner (+92)), 0x0886B144 (fighter, 1), 0x0886E3CC (owner, 9, 4) and (fighter, 9, 4); then 0x08861848
 * (0x20 frame). */
SFA_FUNC(089A1968, if_77_dd30_335c_b144_two_e3cc) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 77) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; c->r[5] = 0x55; c->r[31] = 0x089A199Cu; f_0887DD30(c);
        ARG(0) = *W(c->r[16] + 92); c->r[31] = 0x089A19A4u; f_0887335C(c);
        ARG(0) = c->r[16]; c->r[5] = 1; c->r[31] = 0x089A19B0u; f_0886B144(c);
        ARG(0) = *W(c->r[16] + 92); c->r[5] = 9; c->r[6] = 4; c->r[31] = 0x089A19C0u; f_0886E3CC(c);
        ARG(0) = c->r[16]; c->r[5] = 9; c->r[6] = 4; c->r[31] = 0x089A19D0u; f_0886E3CC(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089A19D8u; f_08861848(c);
    frame_s0_out(c);
}

/* (fighter): 0x08861848 while the byte at 0x092E124C or 0x092E1244 is set; else +7 one up, +82 = 60,
 * +78 cleared and 0x0886163C (fighter, the byte for its +692 at 0x08A9D4A4) (0x20 frame). */
SFA_FUNC(089A28C4, unless_round_flags_163c_by_692_b) {
    c->r[29] -= 0x20;
    c->r[5] = 0x092E1228u;
    c->r[6] = (uint32_t)S8(c->r[5] + 36);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[6] == 0) {
        c->r[5] = (uint32_t)S8(c->r[5] + 28);
        if (c->r[5] == 0) {
            c->r[5] = *B(ARG(0) + 7);
            c->r[6] = 0x3C;
            c->r[5] += 1;
            *B(ARG(0) + 7) = (uint8_t)c->r[5];
            c->r[5] = (uint32_t)S8(ARG(0) + 692);
            *H(ARG(0) + 82) = 0x3C;
            c->r[6] = 0x08A9D4A4u;
            *B(ARG(0) + 78) = 0;
            c->r[5] += c->r[6];
            c->r[5] = *B(c->r[5]); c->r[31] = 0x089A292Cu; f_0886163C(c);
            frame_out(c);
            return;
        }
    }
    c->r[31] = 0x089A28F4u; f_08861848(c);
    frame_out(c);
}

/* (fighter): the handler for its +7 called, from the table at 0x08A9E8F8 when its +192 is 2, else from
 * the one at 0x08A9E8E0 and then 0x0886DDCC (0x20 frame). */
SFA_FUNC(089A7F04, step_7_by_192_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = (uint32_t)S8(c->r[16] + 192);
    ARG(0) = *B(c->r[16] + 7);
    c->r[6] = 2;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) <<= 2;
    if (c->r[5] == 2) {
        c->r[5] = 0x08A9E8F8u;
        ARG(0) += c->r[5];
        c->r[5] = *W(ARG(0));
        ARG(0) = c->r[16]; c->r[31] = 0x089A7F68u; rt_call_indirect(c, c->r[5]);
    } else {
        c->r[5] = 0x08A9E8E0u;
        ARG(0) += c->r[5];
        c->r[5] = *W(ARG(0));
        ARG(0) = c->r[16]; c->r[31] = 0x089A7F40u; rt_call_indirect(c, c->r[5]);
        ARG(0) = c->r[16]; c->r[31] = 0x089A7F48u; f_0886DDCC(c);
    }
    frame_s0_out(c);
}

/* (fighter): 0x0886469C when bit 7 of its +75 is set; else its count at +82, when set, one down (+262
 * cleared when it reaches zero), 0x0886DB2C unless the count is still running, and 0x08861848 (0x20
 * frame). Two copies. */
static void count_82_db2c_or_469c_at(Cpu *c, const uint32_t *b) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) { ARG(0) = c->r[16]; c->r[31] = b[3]; f_0886469C(c); frame_s0_out(c); return; }
    ARG(0) = (uint32_t)S16(c->r[16] + 82);
    int none = ARG(0) == 0;
    ARG(0) -= 1;
    if (none) { ARG(0) = c->r[16]; c->r[31] = b[1]; f_0886DB2C(c); }
    else {
        c->r[5] = ARG(0) << 16;
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
        ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
        if (ARG(0) == 0) { *B(c->r[16] + 262) = 0; ARG(0) = c->r[16]; c->r[31] = b[0]; f_0886DB2C(c); }
    }
    ARG(0) = c->r[16]; c->r[31] = b[2]; f_08861848(c);
    frame_s0_out(c);
}
SFA_FUNC(089AB970, count_82_db2c_or_469c) {
    static const uint32_t b[4] = { 0x089AB9B4u, 0x089AB9C4u, 0x089AB9CCu, 0x089AB9DCu };
    count_82_db2c_or_469c_at(c, b);
}
SFA_FUNC(089AD18C, count_82_db2c_or_469c_b) {
    static const uint32_t b[4] = { 0x089AD1D0u, 0x089AD1E0u, 0x089AD1E8u, 0x089AD1F8u };
    count_82_db2c_or_469c_at(c, b);
}
