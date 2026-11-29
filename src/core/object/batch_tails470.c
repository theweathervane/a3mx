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

void f_08861848(Cpu *c); void f_0886A6D4(Cpu *c); void f_08821330(Cpu *c); void f_08862004(Cpu *c);
void f_0886469C(Cpu *c); void f_0886AE04(Cpu *c); void f_08863A50(Cpu *c); void f_0886CA2C(Cpu *c);
void f_08861674(Cpu *c); void f_088219B0(Cpu *c); void f_088215C4(Cpu *c); void f_0887DD30(Cpu *c);

/* The fighter (s0) faces (+11) away from the 0x08821330 object when beyond its x + 0xC0 (with +373 set),
 * or by bits 0..1 of +362 (bit 1 clear faces right, neither left as it is). */
static void face_by_1330_or_362_at(Cpu *c, uint32_t ra) {
    if (S8(c->r[16] + 373) != 0) {
        ARG(0) = c->r[16]; c->r[31] = ra; f_08821330(c);
        c->r[5] = (uint32_t)S16(c->r[16] + 18);
        int beyond = (int32_t)((uint32_t)S16(c->r[2] + 18) + 0xC0) < (int32_t)c->r[5];
        *B(c->r[16] + 11) = beyond ? 1 : 0;
    } else {
        ARG(0) = *H(c->r[16] + 362);
        c->r[5] = ARG(0) & 3;
        if (c->r[5] != 0) *B(c->r[16] + 11) = (ARG(0) & 2) == 0 ? 1 : 0;
    }
}

/* (fighter): until bit 7 of +75 is set 0x08861848; then with 0x0886A6D4 (fighter, 0x3F, or 0x40 with
 * +193 set) failing +7 one up and the move 0x30; else it faces by 0x08821330 or +362, +7 = 3 and the
 * move 0 (s0 kept, 0x20 frame). */
SFA_FUNC(08956354, special_3f_40_face_0) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] >= 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x08956374u; f_08861848(c);
        frame_s0_out(c);
        return;
    }
    c->r[5] = S8(c->r[16] + 193) != 0 ? 0x40 : 0x3F;
    ARG(0) = c->r[16]; c->r[31] = 0x08956398u; f_0886A6D4(c);
    if (c->r[2] == 0) {
        c->r[5] = *B(c->r[16] + 7) + 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        ARG(0) = c->r[16];
        c->r[5] = 0x30; c->r[31] = 0x089563B8u; f_088616EC(c);
        frame_s0_out(c);
        return;
    }
    face_by_1330_or_362_at(c, 0x089563D0u);
    *B(c->r[16] + 7) = 3;
    ARG(0) = c->r[16];
    c->r[5] = 0; c->r[31] = 0x0895642Cu; f_088616EC(c);
    frame_s0_out(c);
}

/* (fighter): the same as 0x0890C8B8: 0x0886469C when 0x08862004 holds; until bit 7 of +75 is set
 * 0x08861848; then the special 0x0886AE04 (fighter, 0x52), failing with +7 one up, +82 cleared and the
 * move 0x32; else it faces by 0x08821330 or +362, +7 = 3 and the move 0x33 (s0 kept, 0x20 frame). */
SFA_FUNC(089564F4, special_52_face_33_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); c->r[31] = 0x08956508u; f_08862004(c);
    if (c->r[2] != 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x08956518u; f_0886469C(c);
        frame_s0_out(c);
        return;
    }
    int go = S8(c->r[16] + 75) < 0;
    ARG(0) = c->r[16];
    if (!go) { c->r[31] = 0x08956530u; f_08861848(c); frame_s0_out(c); return; }
    c->r[5] = 0x52; c->r[31] = 0x08956540u; f_0886AE04(c);
    if (c->r[2] == 0) {
        *H(c->r[16] + 82) = 0;
        *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
        ARG(0) = c->r[16];
        c->r[5] = 0x32; c->r[31] = 0x08956564u; f_088616EC(c);
        frame_s0_out(c);
        return;
    }
    face_by_1330_or_362_at(c, 0x0895657Cu);
    *B(c->r[16] + 7) = 3;
    ARG(0) = c->r[16];
    c->r[5] = 0x33; c->r[31] = 0x089565D8u; f_088616EC(c);
    frame_s0_out(c);
}

/* Two copies: the fighter (a0): +7 = 3, +192 = 2, +235 = 1, 0x08863A50 and 0x0886CA2C (fighter, +194); the move 0x12 (0x18
 * in the air, +78), 3 more with +193 set, plus the side +194, by 0x08861674; on the ground with +386
 * negative, +193 clear and side 2 it restarts at step 1.0.5.0 with +96 = 0x18000 (s0, s1 kept, 0x20
 * frame). */
static void start_move_12_18_side_at(Cpu *c, const uint32_t *b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 2;
    *B(c->r[16] + 7) = 3;
    ARG(0) = 1;
    *B(c->r[16] + 192) = 2;
    *B(c->r[16] + 235) = 1;
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = b[0]; f_08863A50(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; c->r[31] = b[1]; f_0886CA2C(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 78);
    ARG(0) = c->r[5] == 0 ? 0x12 : 0x18;
    c->r[6] = (uint32_t)S8(c->r[16] + 193);
    c->r[5] = ARG(0);
    if (c->r[6] != 0) c->r[5] = (ARG(0) + 3) & 0xFFFF;
    c->r[6] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16];
    c->r[5] = (c->r[5] + c->r[6]) & 0xFFFF; c->r[31] = b[2]; f_08861674(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 78);
    if (ARG(0) != 0) { tail_s0_s1(c); return; }
    ARG(0) = (uint32_t)S8(c->r[16] + 386);
    if ((int32_t)ARG(0) >= 0) { tail_s0_s1(c); return; }
    ARG(0) = (uint32_t)S8(c->r[16] + 193);
    if (ARG(0) != 0) { tail_s0_s1(c); return; }
    int two = (uint32_t)S8(c->r[16] + 194) == c->r[17];
    ARG(0) = 1;
    if (!two) { tail_s0_s1(c); return; }
    *B(c->r[16] + 4) = 1;
    *B(c->r[16] + 5) = 0;
    *B(c->r[16] + 6) = 5;
    *B(c->r[16] + 7) = 0;
    ARG(0) = 0x18000;
    *W(c->r[16] + 96) = 0x18000;
    tail_s0_s1(c);
}

/* Two copies: the fighter (a0): with +77 set and 0x0886A6D4 (fighter, n) holding it faces away from the 0x08821330
 * object when beyond its x + 0xC0 (as halves, with +373 set) or by bits 0..1 of +362, +240 = 0x3C, +7 =
 * 3 and the move 1; failing, +7 one up and 0x08861848, which also runs while +77 is clear (s0, s1 kept,
 * 0x20 frame). */
static void special_a6d4_face_1_at(Cpu *c, uint32_t n, const uint32_t *b) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = c->r[16];
        c->r[5] = n; c->r[31] = b[0]; f_0886A6D4(c);
        if (c->r[2] == 0) {
            ARG(0) = *B(c->r[16] + 7) + 1;
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
        } else {
            ARG(0) = (uint32_t)S8(c->r[16] + 373);
            c->r[17] = 1;
            if (ARG(0) != 0) {
                ARG(0) = c->r[16]; c->r[31] = b[1]; f_08821330(c);
                c->r[5] = (uint32_t)S16(c->r[16] + 18) & 0xFFFF;
                ARG(0) = ((uint32_t)S16(c->r[2] + 18) + 0xC0) & 0xFFFF;
                ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
                *B(c->r[16] + 11) = ARG(0) != 0 ? 1 : 0;
            } else {
                ARG(0) = *H(c->r[16] + 362);
                c->r[5] = ARG(0) & 3;
                ARG(0) &= 2;
                if (c->r[5] != 0) *B(c->r[16] + 11) = ARG(0) != 0 ? 0 : 1;
            }
            *H(c->r[16] + 240) = 0x3C;
            c->r[5] = 3;
            *B(c->r[16] + 7) = 3;
            ARG(0) = c->r[16];
            c->r[5] = 1; c->r[31] = b[2]; f_088616EC(c);
            tail_s0_s1(c);
            return;
        }
    }
    ARG(0) = c->r[16]; c->r[31] = b[3]; f_08861848(c);
    tail_s0_s1(c);
}

/* (obj): with no shake (+37 and +78 of 0x092E1228 clear) it follows its owner (+88) at step 1.0.8 with
 * speed +96 not negative, 0x50 ahead of its x (+18), then 0x088219B0, and 0x088215C4 when +59 and +66 of
 * 0x08E75910 add up odd; else +4 one up; with a shake 0x088215C4 (s0 kept, 0x20 frame). */
SFA_FUNC(0895B5A8, follow_owner_step_108) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S8(0x092E1228u + 37);
    c->r[5] = (uint32_t)S8(0x092E1228u + 78);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[6] | c->r[5];
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) != 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x0895B67Cu; f_088215C4(c);
        frame_s0_out(c);
        return;
    }
    ARG(0) = *W(c->r[16] + 88);
    int follow = 0;
    c->r[5] = *W(ARG(0) + 96);
    if ((int32_t)c->r[5] >= 0) {
        c->r[5] = *B(ARG(0) + 4);
        c->r[6] = 1;
        if (c->r[5] == c->r[6]) {
            c->r[5] = *B(ARG(0) + 5);
            if (c->r[5] == 0) {
                c->r[5] = *B(ARG(0) + 6);
                c->r[6] = 8;
                follow = c->r[5] == c->r[6];
            }
        }
    }
    if (!follow) {
        *B(c->r[16] + 4) = (uint8_t)(*B(c->r[16] + 4) + 1);
        frame_s0_out(c);
        return;
    }
    c->r[5] = *B(ARG(0) + 11);
    ARG(0) = (uint32_t)S16(ARG(0) + 18) + (c->r[5] != 0 ? 0xFFFFFFB0u : 0x50);
    *H(c->r[16] + 18) = (uint16_t)ARG(0);
    ARG(0) = c->r[16]; c->r[31] = 0x0895B638u; f_088219B0(c);
    c->r[5] = (uint32_t)S8(0x08E75910u + 59);
    ARG(0) = (c->r[5] + (uint32_t)S8(0x08E75910u + 66)) & 1;
    if (ARG(0) != 0) { ARG(0) = c->r[16]; c->r[31] = 0x0895B660u; f_088215C4(c); }
    frame_s0_out(c);
}

/* (fighter): +7 from the side's (+194) byte at 0x08A85DDC, +127 = 0xE and the opponent's (+92) +127
 * 0x15 when it is in the air (+73), else 0xE; 0x0887DD30 (fighter, +76), +696 and +123 cleared, +262 and
 * +235 = 1, the speeds +96, +104, +100 and +108 from the side's row of 0x08A85DE0 and the move +194 * 2
 * + 0x5D (s0 kept, 0x20 frame). */
SFA_FUNC(08960308, throw_start_5ddc_rows) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[5] = *W(c->r[16] + 92);
    c->r[6] = *B(ARG(0) + 0x08A85DDCu);
    *B(c->r[16] + 7) = (uint8_t)c->r[6];
    *B(c->r[16] + 127) = 0xE;
    c->r[6] = (uint32_t)S8(c->r[5] + 73);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[6] != 0 ? 0x15 : 0xE;
    *B(c->r[5] + 127) = (uint8_t)ARG(0);
    c->r[5] = (uint32_t)S8(c->r[16] + 76);
    ARG(0) = c->r[16]; c->r[31] = 0x08960364u; f_0887DD30(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    *B(c->r[16] + 696) = 0;
    *B(c->r[16] + 123) = 0;
    *B(c->r[16] + 262) = 1;
    *B(c->r[16] + 235) = 1;
    c->r[5] = (ARG(0) << 4) + 0x08A85DE0u;
    *W(c->r[16] + 96) = *W(c->r[5]);
    *W(c->r[16] + 104) = *W(c->r[5] + 4);
    c->r[6] = *W(c->r[5] + 8);
    *W(c->r[16] + 100) = c->r[6];
    *W(c->r[16] + 108) = *W(c->r[5] + 12);
    c->r[5] = ((ARG(0) << 1) + 0x5D) & 0xFFFF;
    ARG(0) = c->r[16]; c->r[31] = 0x089603C4u; f_088616EC(c);
    frame_s0_out(c);
}

void f_0887C408(Cpu *c); void f_08822EAC(Cpu *c); void f_0886163C(Cpu *c); void f_0886DDCC(Cpu *c);
void f_0886E3CC(Cpu *c); void f_0886B144(Cpu *c); void f_08822D2C(Cpu *c); void f_0897CAD4(Cpu *c);
void f_0897D3E8(Cpu *c);

/* (fighter): with +123 set it is cleared and 0x0887C408 (fighter, +337, 0x20D) runs; while +77 is set
 * 0x08861848; else it flies (+73 = 1, x and y by the speed, the up speed by its pull) until y reaches
 * the floor +132, then y the floor (+20 cleared), +7 one up, +235 and +73 cleared and 0x08861674
 * (fighter, 0x20) (s0 kept, 0x20 frame). */
SFA_FUNC(089626E4, fly_to_floor_20) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 123);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        c->r[5] = (uint32_t)S8(c->r[16] + 337);
        *B(c->r[16] + 123) = 0;
        ARG(0) = c->r[16];
        c->r[6] = 0x20D; c->r[31] = 0x08962710u; f_0887C408(c);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x08962724u; f_08861848(c);
        frame_s0_out(c);
        return;
    }
    ARG(0) = *W(c->r[16] + 20);
    c->r[5] = *W(c->r[16] + 16);
    c->r[6] = *W(c->r[16] + 100);
    c->r[7] = 1;
    c->r[8] = *W(c->r[16] + 96);
    *B(c->r[16] + 73) = 1;
    *W(c->r[16] + 20) = ARG(0) + c->r[6];
    *W(c->r[16] + 16) = c->r[5] + c->r[8];
    c->r[5] = *W(c->r[16] + 108);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = c->r[6] + c->r[5];
    c->r[6] = (uint32_t)S16(c->r[16] + 22);
    *W(c->r[16] + 100) = c->r[5];
    if ((int32_t)ARG(0) < (int32_t)c->r[6]) {
        c->r[5] = 1;
        ARG(0) = c->r[16]; c->r[31] = 0x08962778u; f_08861848(c);
        frame_s0_out(c);
        return;
    }
    c->r[5] = *B(c->r[16] + 7);
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    *B(c->r[16] + 7) = (uint8_t)(c->r[5] + 1);
    *B(c->r[16] + 235) = 0;
    *B(c->r[16] + 73) = 0;
    *H(c->r[16] + 20) = 0;
    ARG(0) = c->r[16];
    c->r[5] = 0x20; c->r[31] = 0x089627ACu; f_08861674(c);
    frame_s0_out(c);
}

/* (fighter): +74 = 1 when +760 is set and +373 clear; 0x08861848; at +77 (cleared) a new object
 * 0x08822EAC (0x27, 0) owned by it (+88) with look +0x52 + 4, its +82, +337 (+86) and +164, the count
 * +0x53 one up, and the fighter's bit (+337) set in +11 of 0x092E1228 (s0 kept, 0x20 frame). */
SFA_FUNC(0896AD78, spawn_27_mark_bit) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 373);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        int none = *H(c->r[16] + 760) == 0;
        ARG(0) = 1;
        if (!none) *B(c->r[16] + 74) = 1;
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0896ADA8u; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) { frame_s0_out(c); return; }
    *B(c->r[16] + 77) = 0;
    ARG(0) = 0x27;
    c->r[5] = 0; c->r[31] = 0x0896ADC4u; f_08822EAC(c);
    ARG(0) = c->r[2];
    c->r[5] = c->r[16] + 0x52;
    if (ARG(0) != 0) {
        c->r[6] = (uint32_t)S8(c->r[5]) + 4;
        c->r[5] += 1;
        *B(ARG(0) + 3) = (uint8_t)c->r[6];
        c->r[6] = (uint32_t)S16(c->r[16] + 82);
        *W(ARG(0) + 88) = c->r[16];
        *H(ARG(0) + 82) = (uint16_t)c->r[6];
        c->r[6] = (uint32_t)S8(c->r[5]) + 1;
        *B(c->r[5]) = (uint8_t)c->r[6];
        *H(ARG(0) + 86) = (uint16_t)S8(c->r[16] + 337);
        c->r[5] = *W(c->r[16] + 164);
        *W(ARG(0) + 164) = c->r[5];
    }
    ARG(0) = 1u << ((uint32_t)S8(c->r[16] + 337) & 31);
    c->r[5] = 0x092E1228u;
    c->r[6] = (uint32_t)S8(c->r[5] + 11);
    ARG(0) |= c->r[6];
    *B(c->r[5] + 11) = (uint8_t)ARG(0);
    frame_s0_out(c);
}

/* (fighter): at step 0 +7 = 1, +82 = 0x3C, +11 = +697 and 0x0886163C (fighter, 0); at step 1, with no
 * pause (+36 and +28 of 0x092E1228 clear) +7 = 2 and 0x0886163C (fighter, 0x24), else 0x08861848; later
 * +82 counts down and at zero sets the fighter's bit (+337) in +11 of 0x092E1228, then 0x08861848 (0x20
 * frame). */
SFA_FUNC(0897212C, wait_3c_then_24_mark_bit) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 7);
    *W(c->r[29] + 16) = c->r[31];
    c->r[6] = 1;
    if (c->r[5] == 0) {
        *B(ARG(0) + 7) = 1;
        c->r[6] = 0x3C;
        c->r[5] = (uint32_t)S8(ARG(0) + 697);
        *H(ARG(0) + 82) = 0x3C;
        *B(ARG(0) + 11) = (uint8_t)c->r[5];
        c->r[5] = 0; c->r[31] = 0x08972160u; f_0886163C(c);
        frame_out(c);
        return;
    }
    if (c->r[5] == c->r[6]) {
        c->r[6] = 0x092E1228u;
        c->r[7] = (uint32_t)S8(c->r[6] + 36);
        if (c->r[7] != 0) { c->r[31] = 0x08972190u; f_08861848(c); frame_out(c); return; }
        c->r[6] = (uint32_t)S8(c->r[6] + 28);
        c->r[5] += 1;
        if (c->r[6] != 0) { c->r[31] = 0x089721ACu; f_08861848(c); frame_out(c); return; }
        *B(ARG(0) + 7) = (uint8_t)c->r[5];
        c->r[5] = 0x24; c->r[31] = 0x089721C4u; f_0886163C(c);
        frame_out(c);
        return;
    }
    c->r[5] = (uint32_t)S16(ARG(0) + 82);
    int zero = c->r[5] == 0;
    c->r[5] -= 1;
    if (!zero) {
        c->r[7] = c->r[5] << 16;
        *H(ARG(0) + 82) = (uint16_t)c->r[5];
        c->r[5] = (uint32_t)((int32_t)c->r[7] >> 16);
        int left = c->r[5] != 0;
        c->r[7] = 0x092E0000u;
        if (!left) {
            c->r[5] = (uint32_t)S8(ARG(0) + 337);
            c->r[7] += 0x1228;
            c->r[8] = (uint32_t)S8(c->r[7] + 11);
            c->r[5] = c->r[6] << (c->r[5] & 31);
            c->r[5] |= c->r[8];
            *B(c->r[7] + 11) = (uint8_t)c->r[5];
        }
    }
    c->r[31] = 0x0897220Cu; f_08861848(c);
    frame_out(c);
}

/* (fighter): with bit 7 of +75 set 0x0886469C; while +77 is clear 0x08861848 and 0x0886DDCC; a
 * negative +77 (cleared) shakes (+35 of 0x092E1228 = 0x1E) with 0x0886E3CC (0xA, 0x14) for it and its
 * opponent (+92) and 0x0887DD30 (fighter, 0x34); a positive one (cleared) gives +260 from the side's
 * (+194) byte at 0x08A90162, 0x0886B144 (fighter, 0x2F), 0x08861848 and 0x0886DDCC (s0, s1 kept, 0x20
 * frame). */
SFA_FUNC(08975B08, hit_77_shake_or_b144) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(ARG(0) + 92);
    c->r[5] = (uint32_t)S8(ARG(0) + 75) & 0x80;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x08975B34u; f_0886469C(c);
        tail_s0_s1(c);
        return;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    int set = ARG(0) != 0;
    ARG(0) &= 0x80;
    if (!set) {
        ARG(0) = c->r[16]; c->r[31] = 0x08975B50u; f_08861848(c);
        ARG(0) = c->r[16]; c->r[31] = 0x08975B58u; f_0886DDCC(c);
        tail_s0_s1(c);
        return;
    }
    c->r[5] = 0x092E0000u;
    if (ARG(0) != 0) {
        *B(c->r[16] + 77) = 0;
        *B(0x092E1228u + 35) = 0x1E;
        ARG(0) = c->r[16];
        c->r[5] = 0xA;
        c->r[6] = 0x14; c->r[31] = 0x08975B88u; f_0886E3CC(c);
        ARG(0) = c->r[17];
        c->r[5] = 0xA;
        c->r[6] = 0x14; c->r[31] = 0x08975B98u; f_0886E3CC(c);
        ARG(0) = c->r[16];
        c->r[5] = 0x34; c->r[31] = 0x08975BA4u; f_0887DD30(c);
        tail_s0_s1(c);
        return;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    *B(c->r[16] + 77) = 0;
    c->r[5] = (uint32_t)S8(ARG(0) + 0x08A90162u);
    ARG(0) = c->r[16];
    *B(c->r[16] + 260) = (uint8_t)c->r[5];
    c->r[5] = 0x2F; c->r[31] = 0x08975BD4u; f_0886B144(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08975BDCu; f_08861848(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08975BE4u; f_0886DDCC(c);
    tail_s0_s1(c);
}

/* (fighter): with its opponent (+92) at step +117 = 0xD and its +112 not negative the opponent's +568 =
 * 1; then with no pause (+13 and +14 of 0x092E1228 clear) +591 = 1 and a new object 0x08822EAC (0x16, 0)
 * it owns and holds (+88 both ways) with +73 and +72 = 1, look +338, its +12, +13, +14, +24, +38 and
 * +15, and y the floor +132 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(089788D8, spawn_16_on_opp_step_d) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *W(c->r[16] + 92);
    c->r[6] = *B(ARG(0) + 117);
    c->r[5] = 0xD;
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    if (c->r[6] != c->r[5]) { tail_s0_s1(c); return; }
    c->r[5] = (uint32_t)S16(ARG(0) + 112);
    c->r[17] = 1;
    if ((int32_t)c->r[5] < 0) { tail_s0_s1(c); return; }
    *B(ARG(0) + 568) = 1;
    c->r[5] = (uint32_t)S8(0x092E1228u + 14);
    ARG(0) = c->r[5] | (uint32_t)S8(0x092E1228u + 13);
    if (ARG(0) != 0) { tail_s0_s1(c); return; }
    *B(c->r[16] + 591) = 1;
    ARG(0) = 0x16;
    c->r[5] = 0; c->r[31] = 0x0897893Cu; f_08822EAC(c);
    ARG(0) = c->r[2];
    if (ARG(0) == 0) { tail_s0_s1(c); return; }
    *B(ARG(0) + 73) = 1;
    *B(ARG(0) + 3) = *B(c->r[16] + 338);
    *W(ARG(0) + 88) = c->r[16];
    *B(ARG(0) + 12) = *B(c->r[16] + 12);
    *B(ARG(0) + 13) = *B(c->r[16] + 13);
    *B(ARG(0) + 14) = *B(c->r[16] + 14);
    *B(ARG(0) + 72) = 1;
    *H(ARG(0) + 24) = *H(c->r[16] + 24);
    *H(ARG(0) + 38) = *H(c->r[16] + 38);
    *B(ARG(0) + 15) = *B(c->r[16] + 15);
    c->r[5] = (uint32_t)S16(c->r[16] + 132);
    *H(ARG(0) + 22) = (uint16_t)c->r[5];
    *W(c->r[16] + 88) = ARG(0);
    tail_s0_s1(c);
}

/* (fighter): 0x08861848; at +77 +7 = 3, +262 cleared and a new object 0x08822D2C (fighter, 0x21, 3) set
 * to 1 and set up by 0x0897CAD4 (fighter, it) with its +80, +255 = 5, +346 the side, +347 and +112
 * cleared, the floor +132, +10 = 4, +260 = 0xE, +311 = 2 and +312 = 8; the fighter holds it (+228), its
 * +536 one up, +0x338 = 1 and 0x0897D3E8 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(0897D310, spawn_21_held_cad4) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0); c->r[31] = 0x0897D328u; f_08861848(c);
    int set = S8(c->r[16] + 77) != 0;
    ARG(0) = 3;
    if (!set) { tail_s0_s1(c); return; }
    *B(c->r[16] + 7) = 3;
    *B(c->r[16] + 262) = 0;
    ARG(0) = c->r[16];
    c->r[5] = 0x21;
    c->r[6] = 3; c->r[31] = 0x0897D34Cu; f_08822D2C(c);
    c->r[17] = c->r[2];
    ARG(0) = 1;
    if (c->r[17] == 0) { tail_s0_s1(c); return; }
    *B(c->r[17]) = 1;
    ARG(0) = c->r[16];
    c->r[5] = c->r[17]; c->r[31] = 0x0897D368u; f_0897CAD4(c);
    *B(c->r[17] + 80) = *B(c->r[16] + 80);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    *B(c->r[17] + 255) = 5;
    *B(c->r[17] + 346) = (uint8_t)ARG(0);
    *B(c->r[17] + 347) = 0;
    *H(c->r[17] + 112) = 0;
    *H(c->r[17] + 132) = *H(c->r[16] + 132);
    *B(c->r[17] + 10) = 4;
    *W(c->r[16] + 228) = c->r[17];
    *B(c->r[16] + 536) = (uint8_t)(*B(c->r[16] + 536) + 1);
    *B(c->r[17] + 260) = 0xE;
    *B(c->r[17] + 311) = 2;
    *B(c->r[17] + 312) = 8;
    c->r[5] = c->r[16] + 0x334;
    *B(c->r[5] + 4) = 1;
    ARG(0) = c->r[16]; c->r[31] = 0x0897D3D4u; f_0897D3E8(c);
    tail_s0_s1(c);
}

void f_0882196C(Cpu *c); void f_0886B68C(Cpu *c); void f_08987440(Cpu *c); void f_0887C65C(Cpu *c);
void f_0887FC70(Cpu *c);

/* (fighter): the move 0x12 / 0x18 by side. */
SFA_FUNC(089584C8, start_move_12_18_side) {
    static const uint32_t b[3] = { 0x089584FCu, 0x08958508u, 0x08958540u };
    start_move_12_18_side_at(c, b);
}

/* (fighter): the same start as 0x089584C8. */
SFA_FUNC(089B07FC, start_move_12_18_side_b) {
    static const uint32_t b[3] = { 0x089B0830u, 0x089B083Cu, 0x089B0874u };
    start_move_12_18_side_at(c, b);
}

/* (fighter): the special 0x29, facing, then the move 1. */
SFA_FUNC(0895A204, special_29_face_1) {
    static const uint32_t b[4] = { 0x0895A22Cu, 0x0895A248u, 0x0895A2B4u, 0x0895A2D8u };
    special_a6d4_face_1_at(c, 0x29, b);
}

/* (fighter): the special 0x5C, facing, then the move 1. */
SFA_FUNC(089B254C, special_5c_face_1) {
    static const uint32_t b[4] = { 0x089B2574u, 0x089B2590u, 0x089B25FCu, 0x089B2620u };
    special_a6d4_face_1_at(c, 0x5C, b);
}

/* (obj): one step on (+4) with +9 = 2, +72 = 1 and its owner's (+88) +24, +12, +13, +14 and +38; x the
 * owner's 0x08821330 object's +18 plus 0x2E0 (less 0x160 when +11 is set), y the owner's floor +132,
 * speed (0xC0000, 0) with no pull and 0x0882196C (obj, the word +688 of 0x08A90CF0) (s0, s1 kept, 0x20
 * frame). */
SFA_FUNC(08982148, place_by_owner_floor_c0000) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(c->r[16] + 88);
    *B(c->r[16] + 4) = (uint8_t)(*B(c->r[16] + 4) + 1);
    *B(c->r[16] + 9) = 2;
    *B(c->r[16] + 72) = 1;
    *H(c->r[16] + 24) = *H(c->r[17] + 24);
    *B(c->r[16] + 12) = *B(c->r[17] + 12);
    *B(c->r[16] + 13) = *B(c->r[17] + 13);
    *B(c->r[16] + 14) = *B(c->r[17] + 14);
    ARG(0) = c->r[17];
    c->r[5] = (uint32_t)S16(c->r[17] + 38);
    *W(c->r[29] + 24) = c->r[31];
    *H(c->r[16] + 38) = (uint16_t)c->r[5];
    c->r[31] = 0x089821ACu; f_08821330(c);
    c->r[5] = *B(c->r[16] + 11);
    ARG(0) = (uint32_t)S16(c->r[2] + 18) + (c->r[5] != 0 ? 0xFFFFFEA0u : 0x2E0);
    *H(c->r[16] + 18) = (uint16_t)ARG(0);
    c->r[17] = (uint32_t)S16(c->r[17] + 132);
    *H(c->r[16] + 22) = (uint16_t)c->r[17];
    *W(c->r[16] + 96) = 0xC0000;
    *W(c->r[16] + 104) = 0;
    *W(c->r[16] + 100) = 0;
    *W(c->r[16] + 108) = 0;
    c->r[5] = *W(0x08A90CF0u + 688);
    ARG(0) = c->r[16]; c->r[31] = 0x08982200u; f_0882196C(c);
    tail_s0_s1(c);
}

/* (fighter): on reaching the floor +132 +7 one up, the shake (+35 of 0x092E1228 = 0x1E), y the floor
 * (+20 and +73 cleared), the opponent's (+92) +698 = 1, 0x0886B68C (fighter, +194 + 0x5C) and 0x0886E3CC
 * (_, 4) for it and the opponent with the side's two bytes at 0x08A93D88; then 0x08987440 (s0, s1 kept,
 * 0x20 frame). */
SFA_FUNC(0898510C, land_shake_e3cc_3d88) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S16(ARG(0) + 132);
    c->r[6] = (uint32_t)S16(ARG(0) + 22);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (int32_t)c->r[5] < (int32_t)c->r[6];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    if (ARG(0) == 0) {
        *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
        *B(0x092E1228u + 35) = 0x1E;
        *H(c->r[16] + 22) = *H(c->r[16] + 132);
        *B(c->r[16] + 73) = 0;
        *H(c->r[16] + 20) = 0;
        *B(*W(c->r[16] + 92) + 698) = 1;
        ARG(0) = c->r[16];
        c->r[5] = (uint32_t)S8(c->r[16] + 194) + 0x5C; c->r[31] = 0x08985184u; f_0886B68C(c);
        c->r[17] = 0x08A93D88u;
        c->r[5] = *B((uint32_t)S8(c->r[16] + 194) + c->r[17]);
        ARG(0) = c->r[16];
        c->r[6] = 4; c->r[31] = 0x089851A4u; f_0886E3CC(c);
        c->r[6] = *B((uint32_t)S8(c->r[16] + 194) + c->r[17] + 1);
        ARG(0) = *W(c->r[16] + 92);
        c->r[5] = c->r[6];
        c->r[6] = 4; c->r[31] = 0x089851C4u; f_0886E3CC(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089851CCu; f_08987440(c);
    tail_s0_s1(c);
}

/* (fighter): a new object 0x08822D2C (fighter, 6, 0) owned and held by it (+88, +228, its +536 one up)
 * with its +122, +81, +121, side (+346, +112 = side + 2), +255 = 5, +347 = 1, +14, +11, +12, +13 + 3,
 * +38, x and y, and +139 cleared (s0 kept, 0x20 frame). */
SFA_FUNC(0899A368, spawn_6_held_side) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = 6;
    *W(c->r[29] + 20) = c->r[31];
    c->r[6] = 0; c->r[31] = 0x0899A384u; f_08822D2C(c);
    ARG(0) = c->r[2];
    if (ARG(0) != 0) {
        *B(ARG(0) + 122) = *B(c->r[16] + 122);
        *B(ARG(0) + 81) = *B(c->r[16] + 81);
        *B(ARG(0) + 121) = *B(c->r[16] + 121);
        *B(ARG(0) + 346) = *B(c->r[16] + 194);
        c->r[6] = 5;
        c->r[7] = 1;
        *H(ARG(0) + 112) = (uint16_t)((uint32_t)S8(c->r[16] + 194) + 2);
        *B(ARG(0) + 255) = 5;
        *B(ARG(0) + 347) = 1;
        *B(ARG(0) + 14) = *B(c->r[16] + 14);
        *B(ARG(0) + 11) = *B(c->r[16] + 11);
        *B(ARG(0) + 12) = *B(c->r[16] + 12);
        *B(ARG(0) + 13) = (uint8_t)(*B(c->r[16] + 13) + 3);
        *H(ARG(0) + 38) = *H(c->r[16] + 38);
        *H(ARG(0) + 18) = *H(c->r[16] + 18);
        *W(ARG(0) + 88) = c->r[16];
        *H(ARG(0) + 22) = *H(c->r[16] + 22);
        *B(ARG(0) + 139) = 0;
        c->r[5] = *B(c->r[16] + 536);
        *W(c->r[16] + 228) = ARG(0);
        ARG(0) = c->r[5] + 1;
        *B(c->r[16] + 536) = (uint8_t)ARG(0);
    }
    frame_s0_out(c);
}

/* (fighter): the same as 0x088F982C with the byte list at 0x08AA2BA8 and the offset pairs at
 * 0x08AA2BAC. */
SFA_FUNC(089ACC30, step_77_offset_2bac) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); c->r[31] = 0x089ACC44u; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if ((int32_t)ARG(0) < 0) {
        *B(c->r[16] + 7) = 2;
        *B(c->r[16] + 237) = 0;
        c->r[5] = (uint32_t)S8(c->r[16] + 81);
        ARG(0) = c->r[5] == 0 ? (uint32_t)S8(c->r[16] + 194) : 3;
        c->r[5] = 0x08AA2BA8u;
        *B(c->r[16] + 573) = (uint8_t)S8(ARG(0) + c->r[5]);
        frame_s0_out(c);
        return;
    }
    if ((int32_t)ARG(0) <= 0) { frame_s0_out(c); return; }
    c->r[5] = (uint32_t)S8(c->r[16] + 237);
    ARG(0) -= 1;
    if (c->r[5] == 0) {
        c->r[5] = (uint32_t)S8(c->r[16] + 81);
        *B(c->r[16] + 237) = c->r[5] != 0 ? 1 : 0xFF;
        ARG(0) = c->r[16]; c->r[31] = 0x089ACCB4u; f_0887C65C(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 77) - 1;
    }
    uint32_t p = (ARG(0) << 2) + 0x08AA2BACu;
    c->r[5] = (uint32_t)S16(p);
    c->r[6] = (uint32_t)S16(p + 2);
    *B(c->r[16] + 77) = 0;
    ARG(0) = c->r[16]; c->r[31] = 0x089ACCF4u; f_0887FC70(c);
    frame_s0_out(c);
}

void f_088D3B88(Cpu *c); void f_0882324C(Cpu *c); void f_088D3B64(Cpu *c); void f_088D3EC0(Cpu *c);
void f_08821368(Cpu *c); void f_088D2C8C(Cpu *c); void f_089C47B0(Cpu *c); void f_089D8C40(Cpu *c);

/* (obj): gone by 0x0882324C once its +139 differs from its owner's (+88); else it takes the owner's
 * facing and position and runs 0x088D3B88; at its first step (+5) with the owner's +296 entry not at
 * +10 = 4, once bit 7 of +75 is set +5 = 1 and 0x088D3B64 (obj, 0x08AA4010, 6); later bit 7 of +75 ends
 * it by 0x0882324C (s0, s1 kept, 0x20 frame). */
SFA_FUNC(089B7D34, follow_owner_3b88_4010) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(ARG(0) + 88);
    c->r[5] = (uint32_t)S8(ARG(0) + 139);
    c->r[6] = (uint32_t)S8(c->r[17] + 139);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != c->r[6]) {
        ARG(0) = c->r[16]; c->r[31] = 0x089B7DA4u; f_0882324C(c);
        tail_s0_s1(c);
        return;
    }
    *B(c->r[16] + 11) = *B(c->r[17] + 11);
    *W(c->r[16] + 16) = *W(c->r[17] + 16);
    c->r[6] = *W(c->r[17] + 20);
    c->r[5] = c->r[16] + 0x14;
    *W(c->r[5]) = c->r[6];
    ARG(0) = c->r[16]; c->r[31] = 0x089B7D88u; f_088D3B88(c);
    ARG(0) = *B(c->r[16] + 5);
    if (ARG(0) != 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 75);
        if ((int32_t)ARG(0) < 0) { ARG(0) = c->r[16]; c->r[31] = 0x089B7E04u; f_0882324C(c); }
        tail_s0_s1(c);
        return;
    }
    c->r[5] = *W(c->r[17] + 296);
    c->r[6] = 4;
    c->r[5] = *B(c->r[5] + 10);
    if (c->r[5] == c->r[6]) { tail_s0_s1(c); return; }
    c->r[5] = (uint32_t)S8(c->r[16] + 75);
    ARG(0) += 1;
    if ((int32_t)c->r[5] >= 0) { tail_s0_s1(c); return; }
    *B(c->r[16] + 5) = (uint8_t)ARG(0);
    c->r[5] = 0x08AA4010u;
    ARG(0) = c->r[16];
    c->r[6] = 6; c->r[31] = 0x089B7DECu; f_088D3B64(c);
    tail_s0_s1(c);
}

/* (fighter): with the count +824 clear, 0x088D3EC0 and at +77 = 1 +824 one up and the pose 0x088D2C8C
 * picked by (0x08821368 + the round's +2) mod 3 from {0, 1, 2} on the stack, its result in +820; with
 * +824 set +820 counts down and at zero +7 one up and 0x0886163C (fighter, 0x30), else 0x088D3EC0 (s0,
 * s1 kept, 0x30 frame). */
SFA_FUNC(089BF19C, pose_by_chance_820) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 32) = c->r[17];
    c->r[17] = 1;
    *W(c->r[29] + 16) = 0;
    *W(c->r[29] + 20) = 1;
    c->r[5] = 2;
    c->r[6] = *W(ARG(0) + 824);
    *W(c->r[29] + 24) = 2;
    *W(c->r[29] + 28) = c->r[16];
    *W(c->r[29] + 36) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[6] != 0) {
        ARG(0) = *W(c->r[16] + 820) - 1;
        *W(c->r[16] + 820) = ARG(0);
        if (ARG(0) != 0) {
            ARG(0) = c->r[16]; c->r[31] = 0x089BF268u; f_088D3EC0(c);
        } else {
            c->r[5] = *B(c->r[16] + 7) + 1;
            ARG(0) = c->r[16];
            *B(c->r[16] + 7) = (uint8_t)c->r[5];
            c->r[5] = 0x30; c->r[31] = 0x089BF258u; f_0886163C(c);
        }
    } else {
        ARG(0) = c->r[16]; c->r[31] = 0x089BF1D4u; f_088D3EC0(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 77);
        if (ARG(0) == c->r[17]) {
            ARG(0) = *W(c->r[16] + 824) + 1;
            *W(c->r[16] + 824) = ARG(0);
            c->r[31] = 0x089BF1F0u; f_08821368(c);
            ARG(0) = c->r[2] + (uint32_t)S16(0x092E1228u + 2);
            c->r[5] = 3;
            DIV(c, ARG(0), c->r[5]);
            ARG(0) = c->r[16];
            c->r[5] = *W(c->r[29] + (c->hi << 2) + 16); c->r[31] = 0x089BF220u; f_088D2C8C(c);
            ARG(0) = (uint32_t)(int32_t)(int16_t)c->r[2];
            *W(c->r[16] + 820) = ARG(0);
        }
    }
    c->r[16] = *W(c->r[29] + 28);
    c->r[17] = *W(c->r[29] + 32);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}

/* (obj): at its first step (+5) it moves by its speed and, while above its owner's (+88) floor +132,
 * lands there (+5 = 1, +20 cleared) with 0x089C47B0 (obj, 7), else 0x088D3B88; later 0x088D3B88 only.
 * Then with +76 set the owner's entry +76 of its +292 table (when there is one, and not 0) goes to
 * 0x0887C408 (owner, +337, it), and +76 is cleared (s0, s1 kept, 0x20 frame). */
SFA_FUNC(089C3F30, step_land_owner_floor_c408) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 5);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 88);
    if (ARG(0) == 0) {
        c->r[7] = *W(c->r[16] + 20);
        *W(c->r[16] + 16) = *W(c->r[16] + 16) + *W(c->r[16] + 96);
        c->r[6] = *W(c->r[16] + 100);
        c->r[5] = c->r[7] + c->r[6];
        *W(c->r[16] + 20) = c->r[5];
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        c->r[6] = (uint32_t)S16(c->r[17] + 132);
        c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
        ARG(0) += 1;
        if (c->r[5] != 0) {
            *B(c->r[16] + 5) = (uint8_t)ARG(0);
            ARG(0) = (uint32_t)S16(c->r[17] + 132);
            *H(c->r[16] + 20) = 0;
            *H(c->r[16] + 22) = (uint16_t)ARG(0);
            ARG(0) = c->r[16];
            c->r[5] = 7; c->r[31] = 0x089C3FA0u; f_089C47B0(c);
        } else {
            ARG(0) = c->r[16]; c->r[31] = 0x089C3FB0u; f_088D3B88(c);
        }
    } else {
        ARG(0) = c->r[16]; c->r[31] = 0x089C3FC0u; f_088D3B88(c);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 76);
    if (ARG(0) == 0) { tail_s0_s1(c); return; }
    c->r[5] = *W(c->r[17] + 292);
    ARG(0) += ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = (uint32_t)S16(c->r[5] + ARG(0));
        c->r[6] = ARG(0);
        if (ARG(0) != 0) {
            c->r[5] = (uint32_t)S8(c->r[17] + 337);
            ARG(0) = c->r[17]; c->r[31] = 0x089C3FF4u; f_0887C408(c);
        }
    }
    *B(c->r[16] + 76) = 0;
    tail_s0_s1(c);
}

/* (fighter): 0x08861848; +282 and +270 = 1 while its +296 entry is 0xC (else cleared); with bit 7 of
 * +75 set 0x0886469C; else a set +76 (cleared) nudges x by it (turned with facing, and back again in the
 * air at +78 = 1), and x moves by +96 while +77 is clear (s0 kept, 0x20 frame). */
SFA_FUNC(089C9A50, nudge_x_by_76) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); c->r[31] = 0x089C9A64u; f_08861848(c);
    ARG(0) = *B(*W(c->r[16] + 296));
    c->r[5] = 0xC;
    int on = ARG(0) == c->r[5];
    ARG(0) = 1;
    *B(c->r[16] + 282) = on ? 1 : 0;
    *B(c->r[16] + 270) = on ? 1 : 0;
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x089C9AA0u; f_0886469C(c);
        frame_s0_out(c);
        return;
    }
    c->r[5] = (uint32_t)S8(c->r[16] + 76);
    if (c->r[5] != 0) {
        c->r[6] = *B(c->r[16] + 11);
        *B(c->r[16] + 76) = 0;
        ARG(0) = (uint32_t)S16(c->r[16] + 18);
        if (c->r[6] != 0) c->r[5] = (uint32_t)(int32_t)(int16_t)(0 - c->r[5]);
        c->r[6] = (uint32_t)S8(c->r[16] + 78);
        c->r[7] = 1;
        ARG(0) = c->r[6] != c->r[7] ? ARG(0) + c->r[5] : ARG(0) - c->r[5];
        *H(c->r[16] + 18) = (uint16_t)ARG(0);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) {
        ARG(0) = *W(c->r[16] + 16) + *W(c->r[16] + 96);
        c->r[5] = *W(c->r[16] + 96);
        *W(c->r[16] + 16) = ARG(0);
    }
    frame_s0_out(c);
}

/* (obj, table holder): r2 = 1 when the owner's (+88) +121 is set and new to +123, which takes it; then
 * by the +13 kind of that row (32 bytes) of the holder's +300 table: 0x22 pops it up (speed 0, up 0x3C000
 * with -0x1E00 pull) with +137, 0x10 uses +80 and else +136, for 0x089D8C40 (obj, that), with +127 the
 * owner's; else r2 = 0 (0x20 frame). */
SFA_FUNC(089D89A4, take_owner_121_kind) {
    c->r[29] -= 0x20;
    c->r[6] = *W(ARG(0) + 88);
    c->r[7] = (uint32_t)S8(c->r[6] + 121);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[7] == 0) { c->r[2] = 0; frame_out(c); return; }
    c->r[8] = (uint32_t)S8(ARG(0) + 123);
    if (c->r[7] == c->r[8]) { c->r[2] = 0; frame_out(c); return; }
    *B(ARG(0) + 123) = (uint8_t)c->r[7];
    c->r[7] = (uint32_t)S8(ARG(0) + 123) << 5;
    c->r[5] = *B(*W(c->r[5] + 300) + c->r[7] + 13) & 0xFF;
    c->r[7] = 0x22;
    int pop = c->r[5] == c->r[7];
    c->r[7] = 0x10;
    if (pop) {
        c->r[5] = (uint32_t)S8(ARG(0) + 137);
        *W(ARG(0) + 96) = 0;
        *W(ARG(0) + 100) = 0x3C000;
        *W(ARG(0) + 104) = 0;
        c->r[7] = 0xFFFFE200u;
        *W(ARG(0) + 108) = 0xFFFFE200u;
        c->r[5] &= 0xFFFF;
    } else if (c->r[5] == c->r[7]) {
        c->r[5] = (uint32_t)S8(ARG(0) + 80) & 0xFFFF;
    } else {
        c->r[5] = (uint32_t)S8(ARG(0) + 136) & 0xFFFF;
    }
    c->r[6] = (uint32_t)S8(c->r[6] + 127);
    *B(ARG(0) + 127) = (uint8_t)c->r[6];
    c->r[31] = 0x089D8A58u; f_089D8C40(c);
    c->r[2] = 1;
    frame_out(c);
}

/* (obj): a new object 0x08822EAC (0x50, 7) with its +11, +116, +24, +9, +13, +118, +136, +86 and +148,
 * the position for its +0x52 from the half pairs at 0x08AB6CE0, +119 = 0xFF and +12 = -1 (s0 kept, 0x20
 * frame). */
SFA_FUNC(089DD5C8, spawn_50_at_6ce0) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 0x50;
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 7; c->r[31] = 0x089DD5E4u; f_08822EAC(c);
    ARG(0) = c->r[2];
    if (ARG(0) != 0) {
        *B(ARG(0) + 11) = *B(c->r[16] + 11);
        *B(ARG(0) + 116) = *B(c->r[16] + 116);
        *H(ARG(0) + 24) = *H(c->r[16] + 24);
        *B(ARG(0) + 9) = *B(c->r[16] + 9);
        *B(ARG(0) + 13) = *B(c->r[16] + 13);
        uint32_t p = ((uint32_t)S8(c->r[16] + 0x52) << 2) + 0x08AB6CE0u;
        *H(ARG(0) + 18) = *H(p);
        *H(ARG(0) + 22) = *H(p + 2);
        c->r[6] = 0xFF;
        *B(ARG(0) + 118) = *B(c->r[16] + 118);
        c->r[7] = 0xFFFFFFFFu;
        *B(ARG(0) + 136) = *B(c->r[16] + 136);
        *B(ARG(0) + 119) = 0xFF;
        *B(ARG(0) + 12) = 0xFF;
        *H(ARG(0) + 86) = *H(c->r[16] + 86);
        c->r[5] = *W(c->r[16] + 148);
        *W(ARG(0) + 148) = c->r[5];
    }
    frame_s0_out(c);
}

void f_08837098(Cpu *c); void f_089247DC(Cpu *c); void f_08921FD8(Cpu *c);

/* (x, y, colour, text): the text into the 80 x 33 cell grid at 0x092DCA40 from (x, y) (nothing when
 * off it): each character a cell of 8, the low bits of the colour and the character; a space clears the
 * cell's character (0xFFFF) and moves on, a newline moves 0x80 bytes down, and 0 or '#' ends it. */
SFA_FUNC(0880A3E4, text_to_grid_ca40) {
    c->r[8] = c->r[6];
    c->r[6] = ARG(0) & 0xFFFF;
    ARG(0) = c->r[8] & 0xFFFF;
    c->r[8] = (int32_t)c->r[6] < 81;
    c->r[5] &= 0xFFFF;
    if (c->r[8] == 0) return;
    c->r[8] = (int32_t)c->r[5] < 33;
    int fits = c->r[8] != 0;
    c->r[8] = c->r[5] << 6;
    if (!fits) return;
    c->r[5] <<= 4;
    c->r[11] = ARG(0);
    ARG(0) = c->r[6] + c->r[8] + c->r[5];
    c->r[2] = (ARG(0) << 2) + 0x092DCA40u;
    c->r[6] = c->r[11] & 7;
    c->r[10] = 0x23;
    c->r[9] = 0xA;
    c->r[8] = 0x20;
    c->r[5] = 0xFFFFFFFFu;
    ARG(0) = 8;
    c->r[11] = *B(c->r[7]);
    for (;;) {
        if (c->r[11] == 0 || c->r[11] == c->r[10]) return;
        if (c->r[11] == c->r[9]) {
            c->r[7] += 1;
            c->r[2] += 0x80;
            c->r[11] = *B(c->r[7]);
        }
        if (c->r[11] == c->r[8]) {
            *H(c->r[2] + 2) = (uint16_t)c->r[5];
            c->r[7] += 1;
            c->r[2] += 4;
            c->r[11] = *B(c->r[7]);
        }
        if (c->r[11] == c->r[9] || c->r[11] == c->r[8] || c->r[11] == 0 || c->r[11] == c->r[10]) continue;
        c->r[11] = *B(c->r[7]);
        *B(c->r[2]) = (uint8_t)ARG(0);
        *B(c->r[2] + 1) = (uint8_t)c->r[6];
        c->r[7] += 1;
        *H(c->r[2] + 2) = (uint16_t)c->r[11];
        c->r[2] += 4;
        c->r[11] = *B(c->r[7]);
    }
}

/* (obj): +4 one up, +1 and +12 = 1, +38, +15, +14 and +11 cleared, +13 = 8; on the ground (+78) at (0x40,
 * 0x3A) with +84 from the half list at 0x08A12494 by the +13 of the current entry (+907) of the 24-byte
 * table at +860 of 0x09517A78, else at (0x8C, 0x2B) with +13 = 0x1E; then look 7, +9 cleared, +148 = 3
 * and +86 = 0x1D. */
SFA_FUNC(0883F924, start_panel_by_entry_2494) {
    *B(ARG(0) + 4) = (uint8_t)(*B(ARG(0) + 4) + 1);
    *B(ARG(0) + 1) = 1;
    *H(ARG(0) + 38) = 0;
    *B(ARG(0) + 15) = 0;
    *B(ARG(0) + 14) = 0;
    *B(ARG(0) + 11) = 0;
    *B(ARG(0) + 12) = 1;
    c->r[6] = 8;
    c->r[5] = (uint32_t)S8(ARG(0) + 78);
    *B(ARG(0) + 13) = 8;
    if (c->r[5] == 0) {
        *H(ARG(0) + 18) = 0x40;
        *H(ARG(0) + 22) = 0x3A;
        c->r[6] = *W(*W(0x09517A78u + 860));
        c->r[5] = (uint32_t)S8(0x09517A78u + 907) << 3;
        c->r[7] = c->r[5] + c->r[5];
        c->r[5] = c->r[6] + c->r[5] + c->r[7];
        c->r[5] = (uint32_t)S8(c->r[5] + 13);
        c->r[6] = 0x08A12494u;
        c->r[5] = *H(c->r[5] * 2 + c->r[6]);
        *H(ARG(0) + 84) = (uint16_t)c->r[5];
    } else {
        *H(ARG(0) + 18) = 0x8C;
        *H(ARG(0) + 22) = 0x2B;
        *B(ARG(0) + 13) = 0x1E;
    }
    *H(ARG(0) + 24) = 7;
    *B(ARG(0) + 9) = 0;
    c->r[5] = 3;
    c->r[6] = 0x1D;
    *W(ARG(0) + 148) = 3;
    *H(ARG(0) + 86) = 0x1D;
}

/* (obj): at its first step (+6) the wait +0x52 runs out and +6 goes one up with the round's (0x092E1228)
 * +44 = 2; then with +76 and +83 of the round clear +44 = 4 and +4 one up, else (with +83 set) +82 =
 * 0x3C, +7 = 0xF and +79 = 5 and it stops there; 0x088215C4 otherwise. Later +82 counts down and below
 * zero the round's +44 = 4 and +4 one up (0x20 frame). */
SFA_FUNC(088559D0, round_wait_52_then_44) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 6);
    c->r[5] = 0x092E1228u;
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[6] != 0) {
        c->r[6] = (uint32_t)S16(ARG(0) + 82) - 1;
        c->r[7] = c->r[6] << 16;
        *H(ARG(0) + 82) = (uint16_t)c->r[6];
        c->r[6] = (uint32_t)((int32_t)c->r[7] >> 16);
        int left = (int32_t)c->r[6] >= 0;
        c->r[6] = 4;
        if (!left) {
            *B(c->r[5] + 44) = 4;
            c->r[5] = *B(ARG(0) + 4) + 1;
            *B(ARG(0) + 4) = (uint8_t)c->r[5];
        }
        frame_out(c);
        return;
    }
    c->r[6] = ARG(0) + 0x52;
    c->r[7] = (uint32_t)S16(c->r[6]);
    c->r[8] = c->r[7] - 1;
    *H(c->r[6]) = (uint16_t)c->r[8];
    if (c->r[7] == 0) {
        *B(ARG(0) + 6) = (uint8_t)(*B(ARG(0) + 6) + 1);
        c->r[7] = 2;
        c->r[6] = (uint32_t)S8(c->r[5] + 76);
        *B(c->r[5] + 44) = 2;
        if (c->r[6] == 0) {
            c->r[6] = (uint32_t)S8(c->r[5] + 83);
            if (c->r[6] != 0) {
                c->r[5] = 0x3C;
                c->r[6] = 0xF;
                *H(ARG(0) + 82) = 0x3C;
                c->r[5] = 5;
                *B(ARG(0) + 7) = 0xF;
                *B(ARG(0) + 79) = 5;
                frame_out(c);
                return;
            }
        }
        c->r[6] = 4;
        *B(c->r[5] + 44) = 4;
        c->r[5] = *B(ARG(0) + 4) + 1;
        *B(ARG(0) + 4) = (uint8_t)c->r[5];
    }
    c->r[31] = 0x08855A40u; f_088215C4(c);
    frame_out(c);
}

/* (obj): unless at step +3 = 3, +86 = 0x1E, 0x1F or 0x20 by the state (0, 1 or 2, +1984 of the word
 * table 0x09358410) of the slot picked from 0x08A3D23A by the round's +56 and the +337 of the fighter
 * +76 from 0x08A17F88; then the handler for +3 from the list at 0x08A3D24C (0x20 frame). */
SFA_FUNC(088D0E84, slot_state_86_then_d24c) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 3);
    c->r[6] = 3;
    *W(c->r[29] + 16) = c->r[31];
    int three = c->r[5] == c->r[6];
    c->r[6] = 0x08A40000u;
    if (!three) {
        c->r[6] = *W(((uint32_t)S8(ARG(0) + 76) << 2) + 0x08A17F88u);
        c->r[7] = (uint32_t)S16(0x092E1228u + 56) << 2;
        c->r[6] = (uint32_t)S8(c->r[6] + 337);
        c->r[6] = (uint32_t)S8(c->r[7] + c->r[6] + 0x08A3D23Au);
        c->r[7] = (c->r[6] << 2) + 0x09358410u;
        c->r[6] = *W(c->r[7] + 1984);
        c->r[8] = 1;
        if (c->r[6] == 0) {
            *H(ARG(0) + 86) = 0x1E;
            c->r[6] = *W(c->r[7] + 1984);
        }
        if (c->r[6] == c->r[8]) {
            *H(ARG(0) + 86) = 0x1F;
            c->r[6] = *W(c->r[7] + 1984);
        }
        c->r[7] = 2;
        int two = c->r[6] == c->r[7];
        c->r[6] = 0x08A40000u;
        if (two) *H(ARG(0) + 86) = 0x20;
    }
    c->r[5] = *W((c->r[5] << 2) + 0x08A3D24Cu);
    c->r[6] = 0x08A3D24Cu;
    c->r[31] = 0x088D0F48u; rt_call_indirect(c, c->r[5]);
    frame_out(c);
}

/* (fighter): +7 one up, +262 = 1, 0x0886CA2C (fighter, 2) and 0x08837098; speed (0x80000, -0xC000) and
 * the mark +0x334 = x plus the offset (from 0x08A5FF6C by +290 with +373 set, else by +193) its way;
 * then 0x088616EC (fighter, +194 + 0xB) (s0 kept, 0x20 frame). */
SFA_FUNC(089157C0, start_mark_334_ff6c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
    *B(c->r[16] + 262) = 1;
    ARG(0) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 2; c->r[31] = 0x089157F0u; f_0886CA2C(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089157F8u; f_08837098(c);
    *W(c->r[16] + 96) = 0x80000;
    c->r[5] = (uint32_t)S8(c->r[16] + 373);
    *W(c->r[16] + 104) = 0xFFFF4000u;
    c->r[5] = c->r[5] != 0 ? (uint32_t)*H(c->r[16] + 290) * 2 : (uint32_t)S8(c->r[16] + 193) * 2;
    ARG(0) = (uint32_t)S16(c->r[5] + 0x08A5FF6Cu);
    c->r[5] = *B(c->r[16] + 11);
    if (c->r[5] == 0) ARG(0) = 0 - ARG(0);
    ARG(0) = (uint32_t)(int32_t)(int16_t)ARG(0);
    c->r[5] = (uint32_t)S16(c->r[16] + 18);
    c->r[6] = c->r[16] + 0x334;
    *H(c->r[6]) = (uint16_t)(c->r[5] + ARG(0));
    c->r[5] = ((uint32_t)S8(c->r[16] + 194) + 0xB) & 0xFFFF;
    ARG(0) = c->r[16]; c->r[31] = 0x08915884u; f_088616EC(c);
    frame_s0_out(c);
}

/* (fighter): +656 cleared, 0x08861848 and x by +96; until bit 7 of +75 is set 0x08921FD8; then +7 one
 * up, +73 = 1, +82 = 0x60, +671 and +1 cleared, speed 0x90000 its way and a new object 0x08822D2C
 * (fighter, 0x23, 0) set up by 0x089247DC (fighter, it) with +112 = +194 * 2 + 4, +255 = 5 and +347 = 1
 * (s0..s2 kept, 0x20 frame). */
SFA_FUNC(089222A8, dash_spawn_23_47dc) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[31];
    *B(c->r[16] + 656) = 0;
    c->r[31] = 0x089222C8u; f_08861848(c);
    c->r[5] = *W(c->r[16] + 96);
    c->r[6] = (uint32_t)S8(c->r[16] + 75);
    ARG(0) = *W(c->r[16] + 16) + c->r[5];
    *W(c->r[16] + 16) = ARG(0);
    if ((int32_t)c->r[6] >= 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x0892236Cu; f_08921FD8(c);
    } else {
        *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
        c->r[18] = 1;
        *B(c->r[16] + 73) = 1;
        *H(c->r[16] + 82) = 0x60;
        *B(c->r[16] + 671) = 0;
        ARG(0) = *B(c->r[16] + 11);
        *B(c->r[16] + 1) = 0;
        *W(c->r[16] + 96) = ARG(0) != 0 ? 0x90000 : 0xFFF70000u;
        ARG(0) = c->r[16];
        c->r[5] = 0x23;
        c->r[6] = 0; c->r[31] = 0x08922330u; f_08822D2C(c);
        c->r[17] = c->r[2];
        ARG(0) = c->r[16];
        if (c->r[17] != 0) {
            c->r[5] = c->r[17]; c->r[31] = 0x08922344u; f_089247DC(c);
            ARG(0) = ((uint32_t)S8(c->r[16] + 194) << 1) + 4;
            c->r[5] = 5;
            *H(c->r[17] + 112) = (uint16_t)ARG(0);
            *B(c->r[17] + 255) = 5;
            *B(c->r[17] + 347) = (uint8_t)c->r[18];
        }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

void f_0887E560(Cpu *c);

/* (fighter): +6 one up, +0x53 = 0x3C and the counter +692 one down (from a start out of the byte list
 * at 0x08A745E0 by the low bits of 0x08821368 when it is 0); +6 its byte at 0x08A745F6 and 0x0886163C
 * (fighter, its byte at 0x08A745F0) (s0..s2 kept, 0x20 frame). */
SFA_FUNC(089404A8, count_692_pick_45f0) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *B(c->r[16] + 6) = (uint8_t)(*B(c->r[16] + 6) + 1);
    c->r[5] = c->r[16] + 0x53;
    ARG(0) = 0x3C;
    *B(c->r[5]) = 0x3C;
    *W(c->r[29] + 24) = c->r[18];
    ARG(0) = (uint32_t)S8(c->r[16] + 692);
    c->r[18] = 0x08A745F6u;
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 28) = c->r[31];
    c->r[17] = 0x08A745F0u;
    if (ARG(0) == 0) {
        c->r[31] = 0x089404FCu; f_08821368(c);
        c->r[5] = 0x08A745E0u;
        ARG(0) = (uint32_t)S8((c->r[2] & 0xF) + c->r[5]) - 1;
    } else {
        ARG(0) -= 1;
    }
    *B(c->r[16] + 692) = (uint8_t)ARG(0);
    c->r[5] = (uint32_t)S8(c->r[16] + 692);
    ARG(0) = (uint32_t)S8(c->r[5] + c->r[18]);
    c->r[18] = c->r[5] + c->r[17];
    *B(c->r[16] + 6) = (uint8_t)ARG(0);
    c->r[5] = (uint32_t)S8(c->r[18]) & 0xFFFF;
    ARG(0) = c->r[16]; c->r[31] = 0x08940560u; f_0886163C(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (fighter): at +77 = 0xF (cleared) the shake (+35 of 0x092E1228 = 0x3C), 0x0887E560, 0x0886E3CC (8,
 * 0x10) for it and its opponent (+92), 0x08861848 and 0x0886B68C (fighter, 0x72); at +77 = 1 +7 = 7,
 * 0x0886B144 (fighter, 0x71), +73 = 1 and the jump back (0x28000 its way, up 0x40000 with -0x4000 pull),
 * then 0x08861848; else 0x08861848 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(08946E18, hit_77_f_shake_or_jump_back) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    c->r[5] = 0xF;
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = 1;
    if (ARG(0) == c->r[5]) {
        *B(c->r[16] + 77) = 0;
        *B(0x092E1228u + 35) = 0x3C;
        ARG(0) = c->r[16]; c->r[31] = 0x08946E58u; f_0887E560(c);
        ARG(0) = c->r[16];
        c->r[5] = 8;
        c->r[6] = 0x10; c->r[31] = 0x08946E68u; f_0886E3CC(c);
        ARG(0) = *W(c->r[16] + 92);
        c->r[5] = 8;
        c->r[6] = 0x10; c->r[31] = 0x08946E78u; f_0886E3CC(c);
        ARG(0) = c->r[16]; c->r[31] = 0x08946E80u; f_08861848(c);
        ARG(0) = c->r[16];
        c->r[5] = 0x72; c->r[31] = 0x08946E8Cu; f_0886B68C(c);
        tail_s0_s1(c);
        return;
    }
    int one = ARG(0) == c->r[17];
    ARG(0) = 7;
    if (one) {
        *B(c->r[16] + 7) = 7;
        ARG(0) = c->r[16];
        c->r[5] = 0x71; c->r[31] = 0x08946EACu; f_0886B144(c);
        *W(c->r[16] + 104) = 0;
        *W(c->r[16] + 100) = 0x40000;
        c->r[5] = 0xFFFFC000u;
        *W(c->r[16] + 108) = 0xFFFFC000u;
        c->r[5] = *B(c->r[16] + 11);
        *B(c->r[16] + 73) = (uint8_t)c->r[17];
        ARG(0) = c->r[5] != 0 ? 0xFFFD8000u : 0x28000;
        *W(c->r[16] + 96) = ARG(0);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08946EE8u; f_08861848(c);
    tail_s0_s1(c);
}

/* (fighter): until bit 7 of +75 is set 0x08861848; then a new object 0x08822D2C (fighter, 0x15, 0)
 * owned by it (+88, with +7 = 4) with +255 = 3, +347 = 1, its +14, +11, +122, +121, +38, +12, +13,
 * position and floor +132; then the move +194 * 2 + 0x23 (s0 kept, 0x20 frame). */
SFA_FUNC(08951AC8, spawn_15_move_23) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] >= 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x08951B8Cu; f_08861848(c);
        frame_s0_out(c);
        return;
    }
    ARG(0) = c->r[16];
    c->r[5] = 0x15;
    c->r[6] = 0; c->r[31] = 0x08951AF0u; f_08822D2C(c);
    ARG(0) = c->r[2];
    c->r[5] = 4;
    if (ARG(0) != 0) {
        *B(c->r[16] + 7) = 4;
        c->r[6] = 1;
        *B(ARG(0) + 255) = 3;
        *B(ARG(0) + 347) = 1;
        *B(ARG(0) + 14) = *B(c->r[16] + 14);
        *B(ARG(0) + 11) = *B(c->r[16] + 11);
        *B(ARG(0) + 122) = *B(c->r[16] + 122);
        *B(ARG(0) + 121) = *B(c->r[16] + 121);
        *H(ARG(0) + 38) = *H(c->r[16] + 38);
        *B(ARG(0) + 12) = *B(c->r[16] + 12);
        *B(ARG(0) + 13) = *B(c->r[16] + 13);
        *W(ARG(0) + 16) = *W(c->r[16] + 16);
        *W(ARG(0) + 20) = *W(c->r[16] + 20);
        c->r[5] = (uint32_t)S16(c->r[16] + 132);
        *W(ARG(0) + 88) = c->r[16];
        *H(ARG(0) + 132) = (uint16_t)c->r[5];
    }
    c->r[5] = (((uint32_t)S8(c->r[16] + 194) << 1) + 0x23) & 0xFFFF;
    ARG(0) = c->r[16]; c->r[31] = 0x08951B7Cu; f_088616EC(c);
    frame_s0_out(c);
}

/* (fighter): +7 one up, +235 = 1, +11 = +697, 0x08863114 and 0x0886CA2C (fighter, +194); side 2 with
 * +193 clear and bit 1 of +290 set dashes (+7 = 2, speed (0x90000, -0x9000), the move 0x1E); else the
 * move (+194 * 2 + 0x18, plus 6 with +193 set) / 2, both by 0x08861674 (s0 kept, 0x20 frame). */
SFA_FUNC(0896C1B8, start_move_half_or_dash) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
    c->r[5] = 1;
    ARG(0) = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 235) = 1;
    *B(c->r[16] + 11) = (uint8_t)ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x0896C1ECu; f_08863114(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; c->r[31] = 0x0896C1F8u; f_0886CA2C(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 193);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    if (ARG(0) == 0) {
        c->r[6] = 2;
        if (c->r[5] == c->r[6]) {
            c->r[6] = *H(c->r[16] + 290) & 2;
            if (c->r[6] != 0) {
                ARG(0) = 2;
                *B(c->r[16] + 7) = 2;
                *W(c->r[16] + 96) = 0x90000;
                *W(c->r[16] + 104) = 0xFFFF7000u;
                ARG(0) = c->r[16];
                c->r[5] = 0x1E; c->r[31] = 0x0896C260u; f_08861674(c);
                frame_s0_out(c);
                return;
            }
        }
    }
    c->r[5] = ((c->r[5] << 1) + 0x18) & 0xFFFF;
    if (ARG(0) != 0) c->r[5] = (c->r[5] + 6) & 0xFFFF;
    c->r[5] = ((uint32_t)((int32_t)c->r[5] >> 1)) & 0xFFFF;
    ARG(0) = c->r[16]; c->r[31] = 0x0896C288u; f_08861674(c);
    frame_s0_out(c);
}

/* (fighter): with +77 set and 0x0886A6D4 (fighter, 0x27) holding it faces away from the 0x08821330
 * object when beyond its x + 0xC0 (as halves, with +373 set) or by bits 0..1 of +362, +73 = 1, +240 =
 * 0x78, +82 cleared, +7 = 3 and the move 0; failing, +7 one up and 0x08861848, which also runs while +77
 * is clear (s0 kept, 0x20 frame). */
SFA_FUNC(0896EEB8, special_27_face_0) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = c->r[16];
        c->r[5] = 0x27; c->r[31] = 0x0896EEDCu; f_0886A6D4(c);
        if (c->r[2] == 0) {
            *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
        } else {
            if (S8(c->r[16] + 373) != 0) {
                ARG(0) = c->r[16]; c->r[31] = 0x0896EEF8u; f_08821330(c);
                c->r[5] = (uint32_t)S16(c->r[16] + 18) & 0xFFFF;
                ARG(0) = ((uint32_t)S16(c->r[2] + 18) & 0xFFFF) + 0xC0;
                *B(c->r[16] + 11) = (int32_t)ARG(0) < (int32_t)c->r[5] ? 1 : 0;
            } else {
                ARG(0) = *H(c->r[16] + 362);
                c->r[5] = ARG(0) & 3;
                if (c->r[5] != 0) *B(c->r[16] + 11) = (ARG(0) & 2) == 0 ? 1 : 0;
            }
            *B(c->r[16] + 73) = 1;
            c->r[5] = 0x78;
            *H(c->r[16] + 240) = 0x78;
            *H(c->r[16] + 82) = 0;
            *B(c->r[16] + 7) = 3;
            ARG(0) = c->r[16];
            c->r[5] = 0; c->r[31] = 0x0896EF70u; f_088616EC(c);
            frame_s0_out(c);
            return;
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0896EF90u; f_08861848(c);
    frame_s0_out(c);
}

/* (fighter): at step 0 with +77 set (cleared) +7 = 1 and the hop (+73 = 1, up 0x61000 with -0x5000
 * pull, no side speed); at step 1 0x08862004, and on reaching the floor +132 +7 = 2 and +74 = 1; then
 * 0x08861848, which also runs at step 2 (and at step 1 in the air only with +77 clear) (s0, s1 kept,
 * 0x20 frame). */
SFA_FUNC(08983250, hop_then_land_74) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = 1;
    if (ARG(0) == 0) {
        c->r[5] = (uint32_t)S8(c->r[16] + 77);
        ARG(0) += 1;
        if (c->r[5] != 0) {
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            ARG(0) = 0x61000;
            *B(c->r[16] + 77) = 0;
            *B(c->r[16] + 73) = 1;
            c->r[5] = 0xFFFFB000u;
            *W(c->r[16] + 100) = 0x61000;
            *W(c->r[16] + 108) = 0xFFFFB000u;
            *W(c->r[16] + 104) = 0;
            *W(c->r[16] + 96) = 0;
        }
        ARG(0) = c->r[16]; c->r[31] = 0x089832B0u; f_08861848(c);
        tail_s0_s1(c);
        return;
    }
    c->r[5] = 2;
    if (ARG(0) != c->r[17]) {
        if (ARG(0) == c->r[5]) { ARG(0) = c->r[16]; c->r[31] = 0x08983328u; f_08861848(c); }
        tail_s0_s1(c);
        return;
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089832C8u; f_08862004(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (c->r[5] == 0) {
        c->r[5] = *B(c->r[16] + 7);
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        *B(c->r[16] + 7) = (uint8_t)(c->r[5] + 1);
        *B(c->r[16] + 74) = (uint8_t)c->r[17];
        ARG(0) = c->r[16]; c->r[31] = 0x08983310u; f_08861848(c);
        tail_s0_s1(c);
        return;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = 0x089832F0u; f_08861848(c); }
    tail_s0_s1(c);
}

void f_08821424(Cpu *c); void f_08821044(Cpu *c);

/* (obj): +128 one up, +93 = 1, +3, +1, +12, +24 and every fade byte cleared, +55 and +56 = 7, +136 =
 * 0x50, the box from (9, entry +102 of the halves at 0x08A130B4) to (0x170, 0x1B); entry 0 instead has
 * +136 = 0x80, +98 = 0xFF, +94 cleared, +55 = 6 and +56 = 4. */
SFA_FUNC(08845A3C, panel_box_30b4) {
    *B(ARG(0) + 128) = (uint8_t)(*B(ARG(0) + 128) + 1);
    c->r[6] = 1;
    *B(ARG(0) + 93) = 1;
    *B(ARG(0) + 3) = 0;
    *B(ARG(0) + 1) = 0;
    *H(ARG(0) + 12) = 0;
    *H(ARG(0) + 24) = 0;
    for (int k = 0; k < 4; k++) {
        *B(ARG(0) + 36 + k) = 0;
        *B(ARG(0) + 42 + k) = 0;
        *B(ARG(0) + 48 + k) = 0;
    }
    *B(ARG(0) + 55) = 7;
    *B(ARG(0) + 56) = 7;
    c->r[5] = (uint32_t)S16(ARG(0) + 102);
    *B(ARG(0) + 136) = 0x50;
    *H(ARG(0) + 6) = 9;
    c->r[6] = *H(c->r[5] * 2 + 0x08A130B4u);
    *H(ARG(0) + 10) = (uint16_t)c->r[6];
    c->r[7] = 0x170;
    *H(ARG(0) + 14) = 0x170;
    c->r[6] = 0x1B;
    *H(ARG(0) + 26) = 0x1B;
    if (c->r[5] == 0) {
        *B(ARG(0) + 136) = 0x80;
        *H(ARG(0) + 98) = 0xFF;
        *H(ARG(0) + 94) = 0;
        c->r[5] = 6;
        c->r[6] = 4;
        *B(ARG(0) + 55) = 6;
        *B(ARG(0) + 56) = 4;
    }
}

/* Two copies: the fighter (a0): at step 0 +7 = 1, +11 = +697 and 0x0886163C (fighter, 0); at step 1,
 * with no pause (+36 and +28 of 0x092E1228 clear) +7 = 2, +82 = 0x3C and 0x0886163C (fighter, the move),
 * else 0x08861848; at step 2 +82 counts down and at zero sets the fighter's bit (+337) in +11 of
 * 0x092E1228, then 0x08861848 (0x20 frame). */
static void wait_then_mark_bit_at(Cpu *c, uint32_t move, const uint32_t *b) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 7);
    *W(c->r[29] + 16) = c->r[31];
    c->r[6] = 1;
    if (c->r[5] == 0) {
        c->r[5] = 1;
        c->r[6] = (uint32_t)S8(ARG(0) + 697);
        *B(ARG(0) + 7) = 1;
        *B(ARG(0) + 11) = (uint8_t)c->r[6];
        c->r[5] = 0; c->r[31] = b[0]; f_0886163C(c);
        frame_out(c);
        return;
    }
    c->r[7] = 2;
    if (c->r[5] == c->r[6]) {
        c->r[6] = 0x092E1228u;
        c->r[7] = (uint32_t)S8(c->r[6] + 36);
        if (c->r[7] == 0) {
            c->r[6] = (uint32_t)S8(c->r[6] + 28);
            c->r[5] += 1;
            if (c->r[6] == 0) {
                c->r[6] = 0x3C;
                *B(ARG(0) + 7) = (uint8_t)c->r[5];
                *H(ARG(0) + 82) = 0x3C;
                c->r[5] = move; c->r[31] = b[2]; f_0886163C(c);
                frame_out(c);
                return;
            }
        }
        c->r[31] = b[1]; f_08861848(c);
        frame_out(c);
        return;
    }
    if (c->r[5] != c->r[7]) { frame_out(c); return; }
    c->r[5] = (uint32_t)S16(ARG(0) + 82);
    int zero = c->r[5] == 0;
    c->r[5] -= 1;
    if (!zero) {
        c->r[7] = c->r[5] << 16;
        *H(ARG(0) + 82) = (uint16_t)c->r[5];
        c->r[5] = (uint32_t)((int32_t)c->r[7] >> 16);
        int left = c->r[5] != 0;
        c->r[7] = 0x092E0000u;
        if (!left) {
            c->r[5] = (uint32_t)S8(ARG(0) + 337);
            c->r[7] += 0x1228;
            c->r[8] = (uint32_t)S8(c->r[7] + 11);
            c->r[5] = c->r[6] << (c->r[5] & 31);
            c->r[5] |= c->r[8];
            *B(c->r[7] + 11) = (uint8_t)c->r[5];
        }
    }
    c->r[31] = b[3]; f_08861848(c);
    frame_out(c);
}

/* (fighter): the wait with the move 0x23. */
SFA_FUNC(0899DC58, wait_then_mark_bit_23) {
    static const uint32_t b[4] = { 0x0899DC84u, 0x0899DCC0u, 0x0899DCE0u, 0x0899DD34u };
    wait_then_mark_bit_at(c, 0x23, b);
}

/* (fighter): the wait with the move 0x24. */
SFA_FUNC(0899DD40, wait_then_mark_bit_24) {
    static const uint32_t b[4] = { 0x0899DD6Cu, 0x0899DDA8u, 0x0899DDC8u, 0x0899DE1Cu };
    wait_then_mark_bit_at(c, 0x24, b);
}

/* (fighter): until bit 7 of +75 is set 0x08861848; then with 0x0886A6D4 (fighter, 0x40) failing +7 one
 * up and the move 1; else +7 = 3, it faces right unless beyond its opponent's (+92) x + 0xC0 (with +373
 * set, after 0x08821330) or by bits 0..1 of +362 (bit 1 clear faces right), +240 = 0x78 and the move 2
 * (s0 kept, 0x20 frame). */
SFA_FUNC(089A7F9C, special_40_face_2) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] >= 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x089A8074u; f_08861848(c);
        frame_s0_out(c);
        return;
    }
    ARG(0) = c->r[16];
    c->r[5] = 0x40; c->r[31] = 0x089A7FC0u; f_0886A6D4(c);
    if (c->r[2] == 0) {
        c->r[5] = *B(c->r[16] + 7) + 1;
        ARG(0) = c->r[16];
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 1; c->r[31] = 0x089A8064u; f_088616EC(c);
        frame_s0_out(c);
        return;
    }
    c->r[5] = (uint32_t)S8(c->r[16] + 373);
    *B(c->r[16] + 7) = 3;
    if (c->r[5] != 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x089A7FDCu; f_08821330(c);
        ARG(0) = *W(c->r[16] + 92);
        *B(c->r[16] + 11) = 0;
        c->r[5] = (uint32_t)S16(c->r[16] + 18);
        int beyond = (int32_t)((uint32_t)S16(ARG(0) + 18) + 0xC0) < (int32_t)c->r[5];
        if (!beyond) *B(c->r[16] + 11) = (uint8_t)(*B(c->r[16] + 11) + 1);
    } else {
        ARG(0) = *H(c->r[16] + 362);
        c->r[5] = ARG(0) & 3;
        ARG(0) &= 2;
        if (c->r[5] != 0) {
            *B(c->r[16] + 11) = 0;
            if (ARG(0) == 0) *B(c->r[16] + 11) = (uint8_t)(*B(c->r[16] + 11) + 1);
        }
    }
    *H(c->r[16] + 240) = 0x78;
    ARG(0) = c->r[16];
    c->r[5] = 2; c->r[31] = 0x089A8044u; f_088616EC(c);
    frame_s0_out(c);
}

/* (obj, source): one step on (+4) with +9 = 1, +82 = 0x3C, +112 = 0x50, the source's +11, +13 and +12,
 * at its x 0x100 ahead (behind when facing left) and 0x140 below its y, moving 0x20000 back towards it
 * with up -0x70000 and 0x2000 pull; then 0x0882196C (obj, the word +28 of 0x08A9D968) and 0x08821424
 * (s0 kept, 0x20 frame). */
SFA_FUNC(089A8E5C, place_from_source_d968) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *B(c->r[16] + 4) = (uint8_t)(*B(c->r[16] + 4) + 1);
    *B(c->r[16] + 9) = 1;
    *H(c->r[16] + 82) = 0x3C;
    *H(c->r[16] + 112) = 0x50;
    *H(c->r[16] + 18) = *H(c->r[5] + 18);
    *H(c->r[16] + 22) = (uint16_t)((uint32_t)S16(c->r[5] + 22) + 0x140);
    *B(c->r[16] + 11) = *B(c->r[5] + 11);
    *B(c->r[16] + 13) = *B(c->r[5] + 13);
    *B(c->r[16] + 12) = *B(c->r[5] + 12);
    *W(c->r[16] + 100) = 0xFFF90000u;
    c->r[5] = 0x2000;
    c->r[6] = *B(c->r[16] + 11);
    *W(c->r[16] + 108) = 0x2000;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = (uint32_t)S16(c->r[16] + 18);
    if (c->r[6] != 0) {
        *H(c->r[16] + 18) = (uint16_t)(ARG(0) + 0x100);
        *W(c->r[16] + 96) = 0xFFFE0000u;
    } else {
        *H(c->r[16] + 18) = (uint16_t)(ARG(0) - 0x100);
        *W(c->r[16] + 96) = 0x20000;
    }
    *W(c->r[16] + 104) = 0;
    c->r[5] = *W(0x08A9D968u + 28);
    ARG(0) = c->r[16]; c->r[31] = 0x089A8F14u; f_0882196C(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089A8F1Cu; f_08821424(c);
    frame_s0_out(c);
}

/* (obj): 0x08821044; with side speed (+96 plus +104) it stops on reaching its target x (+112) and with
 * up speed (+100 plus +108) on reaching its target y (+114), the way set by the sign of +96 for both;
 * once neither moves +5 goes one up (s0, s1 kept, 0x20 frame). */
SFA_FUNC(089DC6EC, move_to_target_112_114) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = 0; c->r[31] = 0x089DC708u; f_08821044(c);
    ARG(0) = *W(c->r[16] + 96);
    c->r[5] = ARG(0) + *W(c->r[16] + 104);
    c->r[6] = ARG(0);
    if (c->r[5] != 0) {
        c->r[5] = (uint32_t)S16(c->r[16] + 112);
        c->r[17] = 1;
        ARG(0) = (uint32_t)S16(c->r[16] + 18);
        ARG(0) = (int32_t)c->r[6] >= 0 ? (int32_t)ARG(0) < (int32_t)c->r[5] : (int32_t)c->r[5] < (int32_t)ARG(0);
        if (ARG(0) == 0) {
            *H(c->r[16] + 18) = (uint16_t)c->r[5];
            *W(c->r[16] + 96) = 0;
            *W(c->r[16] + 104) = 0;
        }
    }
    ARG(0) = *W(c->r[16] + 100);
    c->r[5] = *W(c->r[16] + 108);
    ARG(0) += c->r[5];
    if (ARG(0) != 0) {
        c->r[6] = *W(c->r[16] + 96);
        c->r[5] = (uint32_t)S16(c->r[16] + 114);
        c->r[17] = 1;
        ARG(0) = (uint32_t)S16(c->r[16] + 22);
        ARG(0) = (int32_t)c->r[6] >= 0 ? (int32_t)ARG(0) < (int32_t)c->r[5] : (int32_t)c->r[5] < (int32_t)ARG(0);
        if (ARG(0) == 0) {
            *H(c->r[16] + 22) = (uint16_t)c->r[5];
            *W(c->r[16] + 100) = 0;
            *W(c->r[16] + 108) = 0;
        }
    }
    if (c->r[17] == 0) *B(c->r[16] + 5) = (uint8_t)(*B(c->r[16] + 5) + 1);
    tail_s0_s1(c);
}

void f_0890CC44(Cpu *c); void f_0890CC04(Cpu *c);

/* (obj): its frame +16 one up and the step for it from the byte list at 0x08A259AC (at 0 +5 goes one
 * up and +0x12 = -0x60); the two parts from +0x20 move by it along +4 and the three from +0x40 along +2,
 * each 0x10 apart, back when its +10 is negative. */
SFA_FUNC(08886A6C, parts_step_59ac) {
    c->r[5] = ARG(0) + 0x10;
    *B(c->r[5]) = (uint8_t)((uint32_t)S8(c->r[5]) + 1);
    c->r[5] = (uint32_t)S8(c->r[5]);
    c->r[6] = 0x08A259ACu;
    c->r[7] = (uint32_t)S8(c->r[5] + c->r[6]);
    c->r[6] = 1;
    if (c->r[7] == 0) {
        *B(ARG(0) + 5) = (uint8_t)(*B(ARG(0) + 5) + 1);
        c->r[5] = ARG(0) + 0x12;
        *B(c->r[5]) = 0xA0;
        c->r[6] = 1;
    }
    c->r[5] = ARG(0) + 0x20;
    do {
        c->r[9] = (uint32_t)S8(c->r[5] + 10);
        c->r[8] = (uint32_t)S16(c->r[5] + 4);
        c->r[8] = (int32_t)c->r[9] < 0 ? c->r[8] - c->r[7] : c->r[8] + c->r[7];
        *H(c->r[5] + 4) = (uint16_t)c->r[8];
        c->r[8] = c->r[6] - 1;
        c->r[9] = c->r[6];
        c->r[6] = (uint32_t)(int32_t)(int16_t)c->r[8];
        c->r[5] += 0x10;
    } while (c->r[9] != 0);
    c->r[6] = 2;
    c->r[5] = ARG(0) + 0x40;
    do {
        c->r[8] = (uint32_t)S8(c->r[5] + 10);
        ARG(0) = (uint32_t)S16(c->r[5] + 2);
        ARG(0) = (int32_t)c->r[8] < 0 ? ARG(0) - c->r[7] : ARG(0) + c->r[7];
        *H(c->r[5] + 2) = (uint16_t)ARG(0);
        ARG(0) = c->r[6] - 1;
        c->r[8] = c->r[6];
        c->r[6] = (uint32_t)(int32_t)(int16_t)ARG(0);
        c->r[5] += 0x10;
    } while (c->r[8] != 0);
}

/* Two copies: the fighter (a0): 0x08861848 and the flight (x by +96 its way, the speeds by their pulls)
 * until y reaches the floor +132; then +7 one up (with +80 set +262 and +73 cleared), y the floor, speed
 * 0x20000 with the side's pull from the list and 0x088616EC (fighter, 0x3A) (s0 kept, 0x20 frame). */
static void fly_land_pull_at(Cpu *c, uint32_t pulls, const uint32_t *b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); c->r[31] = b[0]; f_08861848(c);
    c->r[7] = *B(c->r[16] + 11);
    c->r[6] = *W(c->r[16] + 16);
    c->r[5] = *W(c->r[16] + 96);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[6] = c->r[7] != 0 ? c->r[6] + c->r[5] : c->r[6] - c->r[5];
    *W(c->r[16] + 16) = c->r[6];
    c->r[6] = *W(c->r[16] + 20);
    c->r[7] = *W(c->r[16] + 100);
    c->r[8] = *W(c->r[16] + 104);
    c->r[6] += c->r[7];
    c->r[5] += c->r[8];
    *W(c->r[16] + 20) = c->r[6];
    *W(c->r[16] + 96) = c->r[5];
    c->r[5] = *W(c->r[16] + 108);
    c->r[6] = (uint32_t)S16(c->r[16] + 22);
    c->r[5] = c->r[7] + c->r[5];
    *W(c->r[16] + 100) = c->r[5];
    c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[6];
    if (c->r[5] != 0) { frame_s0_out(c); return; }
    c->r[5] = *B(c->r[16] + 7) + 1;
    c->r[6] = (uint32_t)S8(c->r[16] + 80);
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    if (c->r[6] != 0) {
        *B(c->r[16] + 262) = 0;
        *B(c->r[16] + 73) = 0;
    }
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    *W(c->r[16] + 96) = 0x20000;
    c->r[5] = *W((c->r[5] << 2) + pulls);
    *W(c->r[16] + 104) = c->r[5];
    ARG(0) = c->r[16];
    c->r[5] = 0x3A; c->r[31] = b[1]; f_088616EC(c);
    frame_s0_out(c);
}

/* Two copies: the fighter (a0) moves by its speed; falling (up speed negative) onto the floor +132 it lands: 0x0886E3CC
 * (9, 8) for the opponent (+92) and itself, +7 one up, +73 cleared, y the floor, 0x0887E560, the shake
 * (+35 of 0x092E1228 = +194 * 2 + 0x14), 0x0886B68C (fighter, 0x62) and 0x088616EC (fighter, 0x3E);
 * else 0x08861848; then 0x0886DDCC (s0 kept, 0x20 frame). */
static void fall_land_shake_62_at(Cpu *c, const uint32_t *b) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 16) + *W(ARG(0) + 96);
    c->r[7] = *W(ARG(0) + 20);
    c->r[6] = *W(ARG(0) + 100);
    *W(ARG(0) + 16) = c->r[5];
    c->r[5] = *W(ARG(0) + 108);
    c->r[7] += c->r[6];
    *W(ARG(0) + 20) = c->r[7];
    c->r[5] = c->r[6] + c->r[5];
    *W(ARG(0) + 100) = c->r[5];
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    int land = 0;
    if ((int32_t)c->r[5] < 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
        land = ARG(0) == 0;
    }
    if (land) {
        ARG(0) = *W(c->r[16] + 92);
        c->r[5] = 9;
        c->r[6] = 8; c->r[31] = b[0]; f_0886E3CC(c);
        ARG(0) = c->r[16];
        c->r[5] = 9;
        c->r[6] = 8; c->r[31] = b[1]; f_0886E3CC(c);
        c->r[5] = (uint32_t)S16(c->r[16] + 132);
        *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
        *B(c->r[16] + 73) = 0;
        *H(c->r[16] + 22) = (uint16_t)c->r[5];
        ARG(0) = c->r[16]; c->r[31] = b[2]; f_0887E560(c);
        c->r[5] = ((uint32_t)S8(c->r[16] + 194) << 1) + 0x14;
        c->r[6] = 0x092E1228u;
        *B(c->r[6] + 35) = (uint8_t)c->r[5];
        ARG(0) = c->r[16];
        c->r[5] = 0x62; c->r[31] = b[3]; f_0886B68C(c);
        ARG(0) = c->r[16];
        c->r[5] = 0x3E; c->r[31] = b[4]; f_088616EC(c);
    } else {
        ARG(0) = c->r[16]; c->r[31] = b[5]; f_08861848(c);
    }
    ARG(0) = c->r[16]; c->r[31] = b[6]; f_0886DDCC(c);
    frame_s0_out(c);
}

/* Two copies: the fighter (a0): +262 = 1 and 0x0886CA2C (fighter, +194 + 5) with 0x08837098; on the ground (+192 clear)
 * +7 = 1, +123 cleared, +78 = +194 * 3 and the move +78 + 0x1C; in the air +7 = 6, the up speed +100
 * raised by 0x8000 (0x20000 while not above 0x60000) and the move +194 * 2 + 0x25 (s0 kept, 0x20
 * frame). */
static void start_by_192_ground_air_at(Cpu *c, const uint32_t *b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[6] = (uint32_t)S8(c->r[16] + 192);
    ARG(0) = (uint32_t)S8(c->r[16] + 194) + 5;
    c->r[5] = 1;
    *W(c->r[29] + 20) = c->r[31];
    int air = c->r[6] != 0;
    c->r[6] = ARG(0);
    *B(c->r[16] + 7) = air ? 6 : 1;
    *B(c->r[16] + 262) = 1;
    ARG(0) = c->r[16];
    c->r[5] = c->r[6];
    if (!air) {
        c->r[31] = b[0]; f_0886CA2C(c);
        ARG(0) = c->r[16]; c->r[31] = b[1]; f_08837098(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 194);
        *B(c->r[16] + 123) = 0;
        c->r[5] = ARG(0) + ARG(0);
        ARG(0) += c->r[5];
        *B(c->r[16] + 78) = (uint8_t)ARG(0);
        c->r[5] = ((uint32_t)S8(c->r[16] + 78) + 0x1C) & 0xFFFF;
        ARG(0) = c->r[16]; c->r[31] = b[2]; f_088616EC(c);
        frame_s0_out(c);
        return;
    }
    c->r[31] = b[3]; f_0886CA2C(c);
    ARG(0) = c->r[16]; c->r[31] = b[4]; f_08837098(c);
    c->r[5] = *W(c->r[16] + 100);
    c->r[7] = (int32_t)0x60000 < (int32_t)c->r[5];
    c->r[6] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[7] == 0 ? 0x20000 : 0x8000;
    ARG(0) += c->r[5];
    c->r[5] = c->r[6] << 1;
    *W(c->r[16] + 100) = ARG(0);
    c->r[5] = (c->r[5] + 0x25) & 0xFFFF;
    ARG(0) = c->r[16]; c->r[31] = b[5]; f_088616EC(c);
    frame_s0_out(c);
}

/* Two copies: the fighter (a0): until bit 7 of +75 is set 0x08861848; then +7 = 2 and with 0x0886A6D4 (fighter, 0x91)
 * failing +7 = 3 and the move 1; else it turns (+11) when +373 is set and it is left of the layer
 * 0x092E88A0's x + 0xC0 (from facing right), or by bit 0 of +754, and the move 3 (s0 kept, 0x20 frame). */
static void special_91_turn_754_at(Cpu *c, const uint32_t *b) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] >= 0) {
        ARG(0) = c->r[16]; c->r[31] = b[0]; f_08861848(c);
        frame_s0_out(c);
        return;
    }
    *B(c->r[16] + 7) = 2;
    ARG(0) = c->r[16];
    c->r[5] = 0x91; c->r[31] = b[1]; f_0886A6D4(c);
    if (c->r[2] == 0) {
        *B(c->r[16] + 7) = 3;
        ARG(0) = c->r[16];
        c->r[5] = 1; c->r[31] = b[2]; f_088616EC(c);
        frame_s0_out(c);
        return;
    }
    uint32_t ra;
    if (S8(c->r[16] + 373) != 0) {
        *B(c->r[16] + 11) = 0;
        c->r[5] = (uint32_t)S16(0x092E88A0u + 18) + 0xC0;
        int left = (int32_t)S16(c->r[16] + 18) < (int32_t)c->r[5];
        if (left) { *B(c->r[16] + 11) = (uint8_t)(*B(c->r[16] + 11) ^ 1); ra = b[3]; }
        else ra = b[4];
    } else {
        if (*H(c->r[16] + 754) & 1) *B(c->r[16] + 11) = (uint8_t)(*B(c->r[16] + 11) ^ 1);
        ra = b[5];
    }
    ARG(0) = c->r[16];
    c->r[5] = 3; c->r[31] = ra; f_088616EC(c);
    frame_s0_out(c);
}

/* (fighter): 0x0890CC44; below up speed 0x20000 with +0x33C clear it is set and the move 0xF; else, once
 * falling, +7 one up, +100 = -0x80000, 0x0887C408 (fighter, +337, 0x20A), 0x0886E3CC (_, 4) for it and
 * the opponent (+92) with the side's two bytes at 0x08A58184 and the move 7; then 0x0890CC04 and
 * 0x08861848 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(0890ADA8, rise_then_fall_8184) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0); c->r[31] = 0x0890ADC0u; f_0890CC44(c);
    ARG(0) = *W(c->r[16] + 100);
    c->r[5] = (int32_t)ARG(0) < (int32_t)0x20000;
    int low = c->r[5] != 0;
    c->r[5] = c->r[16] + 0x334;
    if (low) {
        c->r[6] = (uint32_t)S8(c->r[5] + 8);
        if (c->r[6] == 0) {
            ARG(0) = 1;
            *B(c->r[5] + 8) = 1;
            ARG(0) = c->r[16];
            c->r[5] = 0xF; c->r[31] = 0x0890AE80u; f_088616EC(c);
            tail_s0_s1(c);
            return;
        }
    }
    if ((int32_t)ARG(0) < 0) {
        c->r[5] = (uint32_t)S8(c->r[16] + 337);
        *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
        *W(c->r[16] + 100) = 0xFFF80000u;
        ARG(0) = c->r[16];
        c->r[6] = 0x20A; c->r[31] = 0x0890AE0Cu; f_0887C408(c);
        c->r[17] = 0x08A58184u;
        c->r[5] = *B((uint32_t)S8(c->r[16] + 194) + c->r[17]);
        ARG(0) = c->r[16];
        c->r[6] = 4; c->r[31] = 0x0890AE2Cu; f_0886E3CC(c);
        c->r[6] = *B((uint32_t)S8(c->r[16] + 194) + c->r[17] + 1);
        ARG(0) = *W(c->r[16] + 92);
        c->r[5] = c->r[6];
        c->r[6] = 4; c->r[31] = 0x0890AE4Cu; f_0886E3CC(c);
        ARG(0) = c->r[16];
        c->r[5] = 7; c->r[31] = 0x0890AE58u; f_088616EC(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0890AE60u; f_0890CC04(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0890AE68u; f_08861848(c);
    tail_s0_s1(c);
}

/* (fighter): the ground or air start. */
SFA_FUNC(08902C58, start_by_192_ground_air) {
    static const uint32_t b[6] = { 0x08902C98u, 0x08902CA0u, 0x08902CC8u, 0x08902CECu, 0x08902CF4u, 0x08902D2Cu };
    start_by_192_ground_air_at(c, b);
}

/* (fighter): the same start as 0x08902C58. */
SFA_FUNC(08950720, start_by_192_ground_air_b) {
    static const uint32_t b[6] = { 0x08950760u, 0x08950768u, 0x08950790u, 0x089507B4u, 0x089507BCu, 0x089507F4u };
    start_by_192_ground_air_at(c, b);
}

/* Two copies: the fighter (a0): while +77 is set 0x08861848; else, falling with +82 clear to within 0x10 of the floor
 * +132, +82 = -1 and the move 0x34; then with 0x08862004 holding it lands: +7 one up, +82 = 0x17, the
 * shake (+35 of 0x092E1228 = 0x18), y the floor (+20, +73 and +77 cleared), the move 0x35, 0x0886DDCC and
 * 0x0886B68C (fighter, 0x55); else 0x08861848 (s0 kept, 0x20 frame). */
static void fall_then_land_35_shake_at(Cpu *c, const uint32_t *b) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = c->r[16]; c->r[31] = b[0]; f_08861848(c);
        frame_s0_out(c);
        return;
    }
    if (S16(c->r[16] + 82) == 0 && (int32_t)*W(c->r[16] + 100) < 0) {
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        ARG(0) = (int32_t)((uint32_t)S16(c->r[16] + 132) + 0x10) < (int32_t)c->r[5];
        int far = ARG(0) != 0;
        ARG(0) = 0xFFFFFFFFu;
        if (!far) {
            *H(c->r[16] + 82) = 0xFFFF;
            ARG(0) = c->r[16];
            c->r[5] = 0x34; c->r[31] = b[1]; f_088616EC(c);
        }
    }
    ARG(0) = c->r[16]; c->r[31] = b[2]; f_08862004(c);
    if (c->r[2] == 0) {
        ARG(0) = c->r[16]; c->r[31] = b[3]; f_08861848(c);
        frame_s0_out(c);
        return;
    }
    *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
    *H(c->r[16] + 82) = 0x17;
    *B(0x092E1228u + 35) = 0x18;
    *H(c->r[16] + 22) = *H(c->r[16] + 132);
    *B(c->r[16] + 73) = 0;
    *H(c->r[16] + 20) = 0;
    *B(c->r[16] + 77) = 0;
    ARG(0) = c->r[16];
    c->r[5] = 0x35; c->r[31] = b[4]; f_088616EC(c);
    ARG(0) = c->r[16]; c->r[31] = b[5]; f_0886DDCC(c);
    ARG(0) = c->r[16];
    c->r[5] = 0x55; c->r[31] = b[6]; f_0886B68C(c);
    frame_s0_out(c);
}

/* (fighter): restarts at step 1.0.7.0 with +235 = 1, +11 = +697 and +696 and +127 cleared; with +386
 * set +236 = 4, the opponent's (+92) +127 = 0x11, +573 = 0x15 and the move 6, else 6, 0x12, 0x16 and
 * the move 5; +777 = 1 and r2 = 1 (s0 kept, 0x20 frame). */
SFA_FUNC(089102D0, restart_by_386_moves_6_5) {
    c->r[29] -= 0x20;
    c->r[8] = *W(ARG(0) + 92);
    c->r[9] = (uint32_t)S8(ARG(0) + 386);
    c->r[7] = 1;
    c->r[6] = 7;
    c->r[5] = (uint32_t)S8(ARG(0) + 697);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = 1;
    int set = c->r[9] != 0;
    *B(ARG(0) + 4) = 1;
    *B(ARG(0) + 5) = 0;
    *B(ARG(0) + 6) = 7;
    c->r[6] = set ? 4 : 6;
    *B(ARG(0) + 7) = 0;
    *B(ARG(0) + 236) = (uint8_t)c->r[6];
    *B(ARG(0) + 11) = (uint8_t)c->r[5];
    *B(ARG(0) + 235) = 1;
    *B(ARG(0) + 696) = 0;
    *B(ARG(0) + 127) = 0;
    *B(c->r[8] + 127) = set ? 0x11 : 0x12;
    c->r[5] = set ? 0x15 : 0x16;
    *B(ARG(0) + 573) = (uint8_t)c->r[5];
    *B(ARG(0) + 777) = 1;
    c->r[5] = set ? 6 : 5;
    c->r[31] = set ? 0x0891033Cu : 0x08910394u; f_088616EC(c);
    c->r[2] = c->r[16];
    frame_s0_out(c);
}

/* (fighter): until bit 7 of +75 is set it notes (with +123 set) its opponent's (+92) step +117 in
 * +0x33D unless that is 0xFF, then 0x08861848; then +7 one up, +73 = 1, up 0x88000 with -0x6000 pull and
 * the move 0x23, the side speed towards the opponent ((its x - ours) << 12) when +0x33D is set, else
 * (0xC0000, -0x8000) its way (0x20 frame). */
SFA_FUNC(0891A620, jump_at_opp_by_33d) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = *W(ARG(0) + 92);
    if ((int32_t)c->r[6] >= 0) {
        c->r[6] = (uint32_t)S8(ARG(0) + 123);
        if (c->r[6] != 0) {
            c->r[5] = *B(c->r[5] + 117);
            c->r[6] = 0xFF;
            int none = c->r[5] == c->r[6];
            c->r[5] = 0xFF;
            if (!none) {
                c->r[6] = ARG(0) + 0x334;
                *B(c->r[6] + 9) = 0xFF;
            }
        }
        c->r[31] = 0x0891A6F4u; f_08861848(c);
        frame_out(c);
        return;
    }
    *B(ARG(0) + 7) = (uint8_t)(*B(ARG(0) + 7) + 1);
    *B(ARG(0) + 73) = 1;
    *W(ARG(0) + 100) = 0x88000;
    c->r[7] = 0xFFFFA000u;
    *W(ARG(0) + 108) = 0xFFFFA000u;
    c->r[6] = *B(ARG(0) + 0x334 + 9);
    if (c->r[6] != 0) {
        c->r[5] = (uint32_t)S16(c->r[5] + 18);
        c->r[6] = (uint32_t)S16(ARG(0) + 18);
        *W(ARG(0) + 104) = 0;
        c->r[5] = (c->r[5] - c->r[6]) << 12;
        *W(ARG(0) + 96) = c->r[5];
    } else {
        *W(ARG(0) + 96) = 0xC0000;
        c->r[6] = 0xFFFF8000u;
        c->r[5] = *B(ARG(0) + 11);
        *W(ARG(0) + 104) = 0xFFFF8000u;
        if (c->r[5] == 0) {
            c->r[6] = *W(ARG(0) + 104);
            *W(ARG(0) + 96) = 0 - *W(ARG(0) + 96);
            c->r[5] = 0 - c->r[6];
            *W(ARG(0) + 104) = c->r[5];
        }
    }
    c->r[5] = 0x23; c->r[31] = 0x0891A6BCu; f_088616EC(c);
    frame_out(c);
}

/* (fighter): with no pause (+36 and +28 of 0x092E1228 clear) +6 one up, +0x53 = 0x3C and the move from
 * the halves at 0x08A66C84 by +78 (+692 - 1, or a pick from the byte list 0x08A66C74 by the low bits of
 * 0x08821368 when +692 is 0) by 0x0886163C; else 0x08861848 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(0891FD78, pick_78_move_6c84) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 0x092E1228u;
    c->r[5] = (uint32_t)S8(ARG(0) + 36);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    int paused = c->r[5] != 0;
    if (!paused) { ARG(0) = (uint32_t)S8(ARG(0) + 28); paused = ARG(0) != 0; }
    if (paused) {
        ARG(0) = c->r[16]; c->r[31] = 0x0891FE40u; f_08861848(c);
        tail_s0_s1(c);
        return;
    }
    *B(c->r[16] + 6) = (uint8_t)(*B(c->r[16] + 6) + 1);
    c->r[5] = c->r[16] + 0x53;
    ARG(0) = 0x3C;
    *B(c->r[5]) = 0x3C;
    ARG(0) = (uint32_t)S8(c->r[16] + 692);
    c->r[17] = 0x08A66C84u;
    if (ARG(0) == 0) {
        c->r[31] = 0x0891FDE0u; f_08821368(c);
        c->r[5] = 0x08A66C74u;
        ARG(0) = (uint32_t)S8((c->r[2] & 0xF) + c->r[5]);
    } else {
        ARG(0) -= 1;
    }
    *B(c->r[16] + 78) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 78) * 2;
    c->r[17] = *H(ARG(0) + c->r[17]);
    ARG(0) = c->r[16];
    c->r[5] = c->r[17]; c->r[31] = 0x0891FE30u; f_0886163C(c);
    tail_s0_s1(c);
}

/* (obj): one step on (+4) with +72 and +9 = 1, +12 = 1 and +13 = 0x19, its owner's (+88) +338 (+78),
 * +24, +14, +11, +38 and position; the up speed's half +100 (turned with facing) in the scratch half
 * 0x08B03FA0 is added to x and the word +108 to y; then 0x0882196C (obj, the word +24 of 0x08A6A780)
 * (0x20 frame). */
SFA_FUNC(0892F34C, place_by_owner_3fa0) {
    c->r[29] -= 0x20;
    c->r[6] = *W(ARG(0) + 88);
    c->r[7] = 1;
    *B(ARG(0) + 4) = (uint8_t)(*B(ARG(0) + 4) + 1);
    *B(ARG(0) + 72) = 1;
    *B(ARG(0) + 9) = 1;
    *B(ARG(0) + 78) = *B(c->r[6] + 338);
    *H(ARG(0) + 24) = *H(c->r[6] + 24);
    *B(ARG(0) + 12) = *B(c->r[6] + 12);
    *B(ARG(0) + 14) = *B(c->r[6] + 14);
    *B(ARG(0) + 11) = *B(c->r[6] + 11);
    *H(ARG(0) + 38) = *H(c->r[6] + 38);
    *H(ARG(0) + 18) = *H(c->r[6] + 18);
    c->r[5] = (uint32_t)S16(c->r[6] + 22);
    *B(ARG(0) + 12) = 1;
    *H(ARG(0) + 22) = (uint16_t)c->r[5];
    c->r[8] = 0x19;
    c->r[5] = *W(ARG(0) + 100);
    *B(ARG(0) + 13) = 0x19;
    c->r[6] = 0x08B00000u;
    *H(c->r[6] + 16288) = (uint16_t)c->r[5];
    c->r[7] = *B(ARG(0) + 11);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = (uint32_t)S16(c->r[6] + 16288);
    if (c->r[7] != 0) {
        *H(c->r[6] + 16288) = (uint16_t)(0 - c->r[5]);
        c->r[5] = (uint32_t)S16(c->r[6] + 16288);
    }
    c->r[6] = (uint32_t)S16(ARG(0) + 18);
    c->r[7] = (uint32_t)S16(ARG(0) + 22);
    *H(ARG(0) + 18) = (uint16_t)(c->r[6] + c->r[5]);
    c->r[6] = *W(ARG(0) + 108);
    c->r[5] = c->r[7] + c->r[6];
    *H(ARG(0) + 22) = (uint16_t)c->r[5];
    c->r[5] = *W(0x08A6A780u + 24);
    c->r[31] = 0x0892F410u; f_0882196C(c);
    frame_out(c);
}

/* (fighter): the special 0x91 with the turn by +754. */
SFA_FUNC(0890458C, special_91_turn_754) {
    static const uint32_t b[6] = { 0x0890466Cu, 0x089045B8u, 0x089045D0u, 0x08904630u, 0x08904610u, 0x0890465Cu };
    special_91_turn_754_at(c, b);
}

/* (fighter): the same as 0x0890458C. */
SFA_FUNC(0895206C, special_91_turn_754_b) {
    static const uint32_t b[6] = { 0x0895214Cu, 0x08952098u, 0x089520B0u, 0x08952110u, 0x089520F0u, 0x0895213Cu };
    special_91_turn_754_at(c, b);
}

/* (fighter): the fall and landing 0x35. */
SFA_FUNC(0890C9F8, fall_then_land_35_shake) {
    static const uint32_t b[7] = { 0x0890CA18u, 0x0890CA60u, 0x0890CA68u, 0x0890CA78u, 0x0890CAC8u, 0x0890CAD0u, 0x0890CADCu };
    fall_then_land_35_shake_at(c, b);
}

/* (fighter): the same as 0x0890C9F8. */
SFA_FUNC(08956634, fall_then_land_35_shake_b) {
    static const uint32_t b[7] = { 0x08956654u, 0x0895669Cu, 0x089566A4u, 0x089566B4u, 0x08956704u, 0x0895670Cu, 0x08956718u };
    fall_then_land_35_shake_at(c, b);
}

/* (fighter): with 0x08862004 holding +11 = +697 and 0x0886469C; until bit 7 of +75 is set 0x08861848;
 * then the special 0x0886AE04 (fighter, 0x23), failing with +7 one up and the move 3; else it faces by
 * 0x08821330 or +362, +7 = 3 and the move 0x1E (s0 kept, 0x20 frame). */
SFA_FUNC(08980358, special_23_face_1e) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); c->r[31] = 0x0898036Cu; f_08862004(c);
    if (c->r[2] != 0) {
        c->r[5] = (uint32_t)S8(c->r[16] + 697);
        ARG(0) = c->r[16];
        *B(c->r[16] + 11) = (uint8_t)c->r[5];
        c->r[31] = 0x08980444u; f_0886469C(c);
        frame_s0_out(c);
        return;
    }
    int go = ((uint32_t)S8(c->r[16] + 75) & 0x80) != 0;
    ARG(0) = c->r[16];
    if (!go) { c->r[31] = 0x0898038Cu; f_08861848(c); frame_s0_out(c); return; }
    c->r[5] = 0x23; c->r[31] = 0x0898039Cu; f_0886AE04(c);
    if (c->r[2] == 0) {
        c->r[5] = *B(c->r[16] + 7) + 1;
        ARG(0) = c->r[16];
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 3; c->r[31] = 0x089803BCu; f_088616EC(c);
        frame_s0_out(c);
        return;
    }
    face_by_1330_or_362_at(c, 0x089803D4u);
    *B(c->r[16] + 7) = 3;
    ARG(0) = c->r[16];
    c->r[5] = 0x1E; c->r[31] = 0x08980430u; f_088616EC(c);
    frame_s0_out(c);
}

/* Two copies: the fighter (a0): 0x08987440; on reaching the floor +132 +7 one up, the shake (+35 of
 * 0x092E1228), y the floor (+20 and +73 cleared), the opponent's (+92) +698 = 1, 0x0886B68C (fighter,
 * the side's byte of the list) and 0x0886E3CC (_, 4) for it and the opponent with the side's two bytes
 * at 0x08A93D88 (s0, s1 kept, 0x20 frame). */
static void land_shake_b68c_3d88_at(Cpu *c, uint32_t shake, uint32_t list, const uint32_t *b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0); c->r[31] = b[0]; f_08987440(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (ARG(0) != 0) { tail_s0_s1(c); return; }
    *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
    *B(0x092E1228u + 35) = (uint8_t)shake;
    *H(c->r[16] + 22) = *H(c->r[16] + 132);
    *B(c->r[16] + 73) = 0;
    *H(c->r[16] + 20) = 0;
    *B(*W(c->r[16] + 92) + 698) = 1;
    c->r[5] = (uint32_t)S8((uint32_t)S8(c->r[16] + 194) + list);
    ARG(0) = c->r[16]; c->r[31] = b[1]; f_0886B68C(c);
    c->r[17] = 0x08A93D88u;
    c->r[5] = *B((uint32_t)S8(c->r[16] + 194) + c->r[17]);
    ARG(0) = c->r[16];
    c->r[6] = 4; c->r[31] = b[2]; f_0886E3CC(c);
    c->r[6] = *B((uint32_t)S8(c->r[16] + 194) + c->r[17] + 1);
    ARG(0) = *W(c->r[16] + 92);
    c->r[5] = c->r[6];
    c->r[6] = 4; c->r[31] = b[3]; f_0886E3CC(c);
    tail_s0_s1(c);
}

/* (fighter): the landing with shake 0x1E and the list at 0x08A9465C. */
SFA_FUNC(089860CC, land_shake_1e_465c) {
    static const uint32_t b[4] = { 0x089860E4u, 0x08986154u, 0x08986174u, 0x08986194u };
    land_shake_b68c_3d88_at(c, 0x1E, 0x08A9465Cu, b);
}

/* (fighter): the landing with shake 0x3C and the list at 0x08A94660. */
SFA_FUNC(089862B4, land_shake_3c_4660) {
    static const uint32_t b[4] = { 0x089862CCu, 0x0898633Cu, 0x0898635Cu, 0x0898637Cu };
    land_shake_b68c_3d88_at(c, 0x3C, 0x08A94660u, b);
}

/* (obj, source): one step on (+4) with +9 = 1, +82 = 0x28, the source's +11, +13 and +12, 0xC0 behind
 * its x (ahead when facing left) and 0x110 below its y, moving 0x40000 its way with -0x800 drag, up
 * -0x40000 with 0x800 pull; then 0x0882196C (obj, the word +56 of 0x08A9D968) and 0x08821424 (s0 kept,
 * 0x20 frame). */
SFA_FUNC(089A91D0, place_from_source_d968_56) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *B(c->r[16] + 4) = (uint8_t)(*B(c->r[16] + 4) + 1);
    *B(c->r[16] + 9) = 1;
    *H(c->r[16] + 82) = 0x28;
    *H(c->r[16] + 18) = *H(c->r[5] + 18);
    *H(c->r[16] + 22) = (uint16_t)((uint32_t)S16(c->r[5] + 22) + 0x110);
    *B(c->r[16] + 11) = *B(c->r[5] + 11);
    *B(c->r[16] + 13) = *B(c->r[5] + 13);
    *B(c->r[16] + 12) = *B(c->r[5] + 12);
    c->r[6] = 0xFFFC0000u;
    *W(c->r[16] + 100) = c->r[6];
    c->r[5] = 0x800;
    c->r[8] = *B(c->r[16] + 11);
    *W(c->r[16] + 108) = 0x800;
    c->r[7] = (uint32_t)S16(c->r[16] + 18);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = 0x08A9D968u;
    if (c->r[8] != 0) {
        c->r[5] = c->r[7] - 0xC0;
        *H(c->r[16] + 18) = (uint16_t)c->r[5];
        c->r[5] = 0x40000;
        c->r[6] = 0xFFFFF800u;
        *W(c->r[16] + 96) = 0x40000;
        *W(c->r[16] + 104) = 0xFFFFF800u;
    } else {
        c->r[7] += 0xC0;
        *H(c->r[16] + 18) = (uint16_t)c->r[7];
        *W(c->r[16] + 96) = c->r[6];
        *W(c->r[16] + 104) = c->r[5];
    }
    c->r[7] = *W(ARG(0) + 56);
    ARG(0) = c->r[16];
    c->r[5] = c->r[7]; c->r[31] = 0x089A928Cu; f_0882196C(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089A9294u; f_08821424(c);
    frame_s0_out(c);
}

void f_0881E058(Cpu *c); void f_0881E148(Cpu *c);

/* (fighter): the flight and landing with the pulls at 0x08A4988C. */
SFA_FUNC(088FAEA8, fly_land_pull_988c) {
    static const uint32_t b[2] = { 0x088FAEBCu, 0x088FAF6Cu };
    fly_land_pull_at(c, 0x08A4988Cu, b);
}

/* (fighter): the flight and landing with the pulls at 0x08AA2C60. */
SFA_FUNC(089AE230, fly_land_pull_2c60) {
    static const uint32_t b[2] = { 0x089AE244u, 0x089AE2F4u };
    fly_land_pull_at(c, 0x08AA2C60u, b);
}

/* (fighter): the fall and landing 0x62 / 0x3E. */
SFA_FUNC(088FB178, fall_land_shake_62) {
    static const uint32_t b[7] = { 0x088FB1DCu, 0x088FB1ECu, 0x088FB20Cu, 0x088FB230u, 0x088FB23Cu, 0x088FB24Cu, 0x088FB254u };
    fall_land_shake_62_at(c, b);
}

/* (fighter): the same as 0x088FB178. */
SFA_FUNC(089AE500, fall_land_shake_62_b) {
    static const uint32_t b[7] = { 0x089AE564u, 0x089AE574u, 0x089AE594u, 0x089AE5B8u, 0x089AE5C4u, 0x089AE5D4u, 0x089AE5DCu };
    fall_land_shake_62_at(c, b);
}

/* (emitter): its wait +33 one down; at zero the slot +32's particle (+120 table) is started when free
 * (+0 = 1, the source's (+108) position (+12) and speed (+0x30) words, +4 bit 11 and scale +72 = 1.0)
 * with +33 = 2 and +32 the other slot; when busy +33 = 1 to try again. */
SFA_FUNC(08805D98, emit_particle_by_slot) {
    c->r[5] = (uint32_t)S8(ARG(0) + 33) - 1;
    c->r[6] = c->r[5] << 24;
    *B(ARG(0) + 33) = (uint8_t)c->r[5];
    c->r[5] = (uint32_t)((int32_t)c->r[6] >> 24);
    if (c->r[5] != 0) return;
    c->r[5] = (uint32_t)S8(ARG(0) + 32);
    c->r[6] = *W(ARG(0) + (c->r[5] << 2) + 120);
    c->r[7] = *W(c->r[6]);
    int busy = c->r[7] != 0;
    c->r[7] = 2;
    if (busy) {
        c->r[5] = 1;
        *B(ARG(0) + 33) = 1;
        return;
    }
    c->r[8] = c->r[5] + 1;
    *B(ARG(0) + 33) = 2;
    c->r[5] = c->r[8] & 1;
    if ((int32_t)c->r[8] < 0) c->r[5] = 0 - c->r[5];
    c->r[7] = *W(ARG(0) + 108);
    *B(ARG(0) + 32) = (uint8_t)c->r[5];
    *W(c->r[6]) = 1;
    ARG(0) = c->r[7] + 0xC;
    c->f[12] = *W(ARG(0));
    c->f[13] = *W(ARG(0) + 4);
    c->r[5] = c->r[6] + 0xC;
    c->f[14] = *W(ARG(0) + 8);
    *W(c->r[5]) = c->f[12];
    *W(c->r[5] + 4) = c->f[13];
    *W(c->r[5] + 8) = c->f[14];
    ARG(0) = c->r[7] + 0x30;
    c->r[7] = *W(ARG(0));
    c->r[8] = *W(ARG(0) + 4);
    c->r[5] = c->r[6] + 0x30;
    ARG(0) = *W(ARG(0) + 8);
    *W(c->r[5]) = c->r[7];
    *W(c->r[5] + 4) = c->r[8];
    *W(c->r[5] + 8) = ARG(0);
    ARG(0) = *W(c->r[6] + 4) | 0x800;
    c->r[5] = 0x3F800000u;
    c->f[12] = c->r[5];
    *W(c->r[6] + 4) = ARG(0);
    *W(c->r[6] + 72) = c->f[12];
}

/* (tail, s0 the stage, s1 the round, s2 and s3 inputs): at state 0x20 with no shake (+37 and +52 of the
 * round clear) the scroll +80 moves on 3 (wrapping at 0x200); then 0x0881E058 (stage, s3) and 0x0881E148
 * (stage, s2), the stage's position (+16, +20) and saved copy (+40, +44) from +32 / +36, and the layer
 * 0x092E8940's x (+34 + +88) and y (the negative of +38 less the camera +74 plus +90) as 16.16 words; then
 * the caller's s0..s3 and ra back and its 0x30 frame gone. */
SFA_FUNC(0881DE34, stage_scroll_tail_8940) {
    c->r[5] = 0x20;
    int st = ARG(0) == c->r[5];
    ARG(0) = c->r[16];
    if (st) {
        ARG(0) = (uint32_t)S8(c->r[17] + 37);
        c->r[5] = (uint32_t)S8(c->r[17] + 52);
        ARG(0) |= c->r[5];
        int shake = ARG(0) != 0;
        ARG(0) = c->r[16];
        if (!shake) {
            ARG(0) = *W(c->r[16] + 80) + 0x30000;
            *W(c->r[16] + 80) = ARG(0);
            c->r[5] = 0x1FF0000;
            ARG(0) &= c->r[5];
            *W(c->r[16] + 80) = ARG(0);
            ARG(0) = c->r[16];
        }
    }
    c->r[5] = c->r[19]; c->r[31] = 0x0881DE7Cu; f_0881E058(c);
    ARG(0) = c->r[16];
    c->r[5] = c->r[18]; c->r[31] = 0x0881DE88u; f_0881E148(c);
    ARG(0) = *W(c->r[16] + 32);
    c->r[5] = *W(c->r[16] + 36);
    c->r[6] = (uint32_t)S16(c->r[16] + 34);
    c->r[7] = (uint32_t)S16(c->r[16] + 88);
    *W(c->r[16] + 16) = ARG(0);
    *W(c->r[16] + 20) = c->r[5];
    c->r[5] = 0x092E8940u;
    *W(c->r[5] + 16) = (c->r[6] + c->r[7]) << 16;
    *H(c->r[16] + 16) = *H(c->r[16] + 32);
    c->r[6] = (uint32_t)S16(c->r[16] + 38);
    ARG(0) = (uint32_t)S16(c->r[17] + 74);
    c->r[7] = (uint32_t)S16(c->r[16] + 90);
    ARG(0) = (0 - (c->r[6] - ARG(0) + c->r[7])) << 16;
    *W(c->r[5] + 96) = ARG(0);
    ARG(0) = *H(c->r[16] + 36);
    c->r[6] = *W(c->r[16] + 32);
    *H(c->r[16] + 20) = (uint16_t)ARG(0);
    c->r[5] = *W(c->r[16] + 36);
    *W(c->r[16] + 40) = c->r[6];
    *W(c->r[16] + 44) = c->r[5];
    for (int k = 0; k < 4; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

/* (fighter): the step +7 handler by its state: on the ground (+192 = 0) from 0x08AB5CFC (0x08AB5D0C
 * with +193 set) with +696 cleared, in the air (+192 = 1) from 0x08AB5D1C (0x08AB5D24) with +696 = 1,
 * else from 0x08AB5D34 (0x20 frame). */
SFA_FUNC(089C6748, step_by_192_193_5cfc) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 7);
    c->r[6] = (uint32_t)S8(ARG(0) + 192);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] <<= 2;
    uint32_t ra;
    if (c->r[6] == 0) {
        c->r[6] = (uint32_t)S8(ARG(0) + 193);
        *B(ARG(0) + 696) = 0;
        if (c->r[6] == 0) { c->r[6] = 0x08AB5CFCu; ra = 0x089C6784u; }
        else { c->r[6] = 0x08AB5D0Cu; ra = 0x089C67A8u; }
    } else {
        c->r[7] = c->r[6];
        c->r[6] = 1;
        if (c->r[7] == c->r[6]) {
            c->r[7] = (uint32_t)S8(ARG(0) + 193);
            *B(ARG(0) + 696) = 1;
            if (c->r[7] == 0) { c->r[6] = 0x08AB5D1Cu; ra = 0x089C67E8u; }
            else { c->r[6] = 0x08AB5D24u; ra = 0x089C680Cu; }
        } else {
            c->r[6] = 0x08AB5D34u; ra = 0x089C682Cu;
        }
    }
    c->r[5] = *W(c->r[5] + c->r[6]);
    c->r[31] = ra; rt_call_indirect(c, c->r[5]);
    frame_out(c);
}

/* (obj): the script step: its wait +74 one down and at zero, unless the entry's (+28) +1 is clear, its
 * bit 6 ends it (+75 = -1) or it moves to the next entry +6 (eight bytes each; +152 set when its +4
 * changes) taking +74..+77 from it and, with +77 clear, +74 the low byte of +82 and +82 one down (not
 * below 2); then 0x088215C4 (0x20 frame). */
SFA_FUNC(089CDCAC, script_step_entries_8) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 74);
    c->r[6] = *W(ARG(0) + 28);
    c->r[7] = c->r[5] - 1;
    c->r[8] = c->r[7] << 24;
    *B(ARG(0) + 74) = (uint8_t)c->r[7];
    c->r[7] = (uint32_t)((int32_t)c->r[8] >> 24);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = c->r[6];
    if (c->r[7] == 0) {
        c->r[7] = (uint32_t)S8(c->r[5] + 1);
        int end = c->r[7] == 0;
        c->r[7] &= 0x40;
        if (!end) {
            if (c->r[7] != 0) {
                c->r[5] = 0xFFFFFFFFu;
                *B(ARG(0) + 75) = 0xFF;
            } else {
                c->r[5] = (uint32_t)S16(c->r[5] + 6);
                c->r[7] = *H(c->r[6] + 4);
                c->r[5] = c->r[6] + (c->r[5] << 3);
                c->r[6] = *H(c->r[5] + 4);
                int moved = c->r[7] != c->r[6];
                c->r[6] = 1;
                *W(ARG(0) + 152) = moved ? 1 : 0;
                *W(ARG(0) + 28) = c->r[5];
                *B(ARG(0) + 74) = *B(c->r[5]);
                *B(ARG(0) + 75) = *B(c->r[5] + 1);
                *B(ARG(0) + 76) = *B(c->r[5] + 2);
                c->r[6] = (uint32_t)S8(c->r[5] + 2);
                c->r[5] = (uint32_t)S8(c->r[5] + 3);
                *B(ARG(0) + 77) = (uint8_t)c->r[5];
                c->r[5] = (uint32_t)S8(ARG(0) + 77);
                if (c->r[5] == 0) {
                    c->r[5] = (uint32_t)S16(ARG(0) + 82);
                    c->r[6] = (uint32_t)(int32_t)(int8_t)c->r[5] - 1;
                    *B(ARG(0) + 74) = (uint8_t)c->r[5];
                    c->r[5] = (uint32_t)(int32_t)(int16_t)c->r[6];
                    c->r[6] = (int32_t)c->r[5] < 2;
                    if (c->r[6] != 0) c->r[5] = 2;
                    *H(ARG(0) + 82) = (uint16_t)c->r[5];
                }
            }
        }
    }
    c->r[31] = 0x089CDD7Cu; f_088215C4(c);
    frame_out(c);
}

void f_088231C8(Cpu *c); void f_0887C4CC(Cpu *c); void f_08848654(Cpu *c); void f_0880AEA8(Cpu *c);
void f_08870140(Cpu *c);

/* (stage, _, y, _, x, ..., r10, r11): the layer 0x092E88A0 starts (+123 = 0xF) at x (+16 and +32) and
 * y (+96 and +100) as 16.16 words; the stage's view box (0x10, 0) to (0x100, 0x280), its position (+18,
 * +22) from +34 / +38 and the layer at that plus the scroll (+88, +90) less the camera's y (+74 of
 * 0x092E1228); then +56 and +57 the stage's half +2 of 0x08A09468 with the bits of r11 and r10 cleared
 * and +1 = 1. */
SFA_FUNC(0881ED74, stage_layer_88a0_start) {
    c->r[7] = 0x092E88A0u;
    c->r[5] = 0xF;
    c->r[8] <<= 16;
    *B(c->r[7] + 123) = 0xF;
    *W(c->r[7] + 16) = c->r[8];
    c->r[5] = c->r[6] << 16;
    *W(c->r[7] + 32) = c->r[8];
    *W(c->r[7] + 96) = c->r[5];
    *W(c->r[7] + 100) = c->r[5];
    *H(ARG(0) + 64) = 0x10;
    *H(ARG(0) + 66) = 0;
    c->r[6] = (uint32_t)S16(ARG(0) + 34);
    *H(ARG(0) + 68) = 0x100;
    *H(ARG(0) + 70) = 0x280;
    c->r[5] = (uint32_t)S16(ARG(0) + 38);
    c->r[8] = (uint32_t)S16(ARG(0) + 88);
    *H(ARG(0) + 18) = (uint16_t)c->r[6];
    *H(ARG(0) + 22) = (uint16_t)c->r[5];
    *W(c->r[7] + 16) = (c->r[6] + c->r[8]) << 16;
    c->r[5] = (uint32_t)S16(ARG(0) + 38);
    c->r[6] = (uint32_t)S16(0x092E1228u + 74);
    c->r[8] = (uint32_t)S16(ARG(0) + 90);
    c->r[5] = (0 - (c->r[5] - c->r[6] + c->r[8])) << 16;
    *W(c->r[7] + 96) = c->r[5];
    c->r[5] = ((uint32_t)*B(ARG(0) + 2) << 1) + 0x08A09468u;
    c->r[7] = ~c->r[11];
    c->r[6] = c->r[7] & (uint32_t)S16(c->r[5]);
    *B(ARG(0) + 56) = (uint8_t)c->r[6];
    c->r[8] = ~c->r[10];
    c->r[5] = c->r[8] & (uint32_t)S16(c->r[5]);
    c->r[6] = 1;
    *B(ARG(0) + 57) = (uint8_t)c->r[5];
    *B(ARG(0) + 1) = 1;
}

/* (obj): in the air (+78) it slides on by 0x18 a step: at step 1 until x reaches 0xC0, then (with +78 =
 * 1) +5 cleared and +10 of 0x08E75910 = 1, else +82 = 0x78 and step 2; at step 2 the wait +82 runs out
 * into step 3; at step 3 until x reaches 0x240, then +10 of 0x08E75910 = 1 and 0x088231C8; then
 * 0x088215C4 (s0 kept, 0x20 frame). */
SFA_FUNC(0883FE84, slide_in_c0_240) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 78);
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) != 0) {
        c->r[6] = *B(c->r[16] + 5);
        c->r[5] = 1;
        if (c->r[6] == c->r[5]) {
            c->r[7] = 0xC0;
            *H(c->r[16] + 18) = (uint16_t)((uint32_t)S16(c->r[16] + 18) + 0x18);
            c->r[6] = (uint32_t)S16(c->r[16] + 18);
            if (c->r[6] == c->r[7]) {
                int one = ARG(0) == c->r[5];
                ARG(0) = 0x78;
                if (one) {
                    *B(c->r[16] + 5) = 0;
                    ARG(0) = 1;
                    c->r[5] = 0x08E75910u;
                    *H(c->r[5] + 10) = 1;
                } else {
                    c->r[5] = 2;
                    *H(c->r[16] + 82) = 0x78;
                    *B(c->r[16] + 5) = 2;
                }
            }
        } else {
            ARG(0) = 2;
            if (c->r[6] == ARG(0)) {
                ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
                c->r[5] = ARG(0) << 16;
                *H(c->r[16] + 82) = (uint16_t)ARG(0);
                ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
                int left = ARG(0) != 0;
                ARG(0) = 3;
                if (!left) *B(c->r[16] + 5) = 3;
            } else {
                ARG(0) = 3;
                if (c->r[6] == ARG(0)) {
                    c->r[5] = 0x240;
                    *H(c->r[16] + 18) = (uint16_t)((uint32_t)S16(c->r[16] + 18) + 0x18);
                    ARG(0) = (uint32_t)S16(c->r[16] + 18);
                    int there = ARG(0) == c->r[5];
                    c->r[5] = 0x08E70000u;
                    if (there) {
                        ARG(0) = 1;
                        c->r[5] += 0x5910;
                        *H(c->r[5] + 10) = 1;
                        ARG(0) = c->r[16]; c->r[31] = 0x0883FF60u; f_088231C8(c);
                    }
                }
            }
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0883FF68u; f_088215C4(c);
    frame_s0_out(c);
}

/* (obj): picked (+98 is the half +2 of 0x0951CE28) it is lit: +88 = 4, +136 = 0xFF and every fade byte
 * the level +112, which bounces between 8 and 248 by the step +116; else +88 cleared, +136 = 0x80 and
 * the fades cleared; +93 = 1 either way. */
SFA_FUNC(08842C10, pick_glow_112_116) {
    c->r[5] = *H(ARG(0) + 98);
    c->r[6] = *H(0x0951CE28u + 2);
    int picked = c->r[5] == c->r[6];
    c->r[5] = 4;
    if (!picked) {
        c->r[5] = 0x80;
        *B(ARG(0) + 88) = 0;
        *B(ARG(0) + 136) = 0x80;
        for (int k = 0; k < 4; k++) {
            *B(ARG(0) + 36 + k) = 0;
            *B(ARG(0) + 42 + k) = 0;
            *B(ARG(0) + 48 + k) = 0;
        }
        c->r[5] = 1;
        *B(ARG(0) + 93) = 1;
        return;
    }
    *B(ARG(0) + 88) = 4;
    c->r[7] = 0xFF;
    c->r[6] = *W(ARG(0) + 112);
    *B(ARG(0) + 136) = 0xFF;
    for (int k = 0; k < 4; k++) {
        *B(ARG(0) + 36 + k) = (uint8_t)c->r[6];
        *B(ARG(0) + 42 + k) = (uint8_t)c->r[6];
        *B(ARG(0) + 48 + k) = (uint8_t)c->r[6];
    }
    c->r[7] = (int32_t)c->r[6] < 8;
    c->r[5] = *W(ARG(0) + 116);
    int turn = c->r[7] != 0;
    if (!turn) {
        c->r[7] = (int32_t)c->r[6] < 248;
        turn = c->r[7] == 0;
    }
    if (turn) {
        c->r[5] = 0 - c->r[5];
        *W(ARG(0) + 116) = c->r[5];
    }
    c->r[5] = c->r[6] + c->r[5];
    *W(ARG(0) + 112) = c->r[5];
    c->r[5] = 1;
    *B(ARG(0) + 93) = 1;
}

/* (obj): +128 one up, +93 = 1, +3, +1, +12, +24 and every fade byte cleared, +55 = 6, +56 = 7, +136 =
 * 0x50, the box from (8, entry +102 of the halves at 0x08A130DC less 0x2C) to (0x170, 0x1B); entry 0
 * instead has +136 = 0x80, +55 = 5, +98 = 0xFF, +56 = 1 and +94 cleared. */
SFA_FUNC(08845CA4, panel_box_30dc) {
    *B(ARG(0) + 128) = (uint8_t)(*B(ARG(0) + 128) + 1);
    c->r[5] = 1;
    *B(ARG(0) + 93) = 1;
    *B(ARG(0) + 3) = 0;
    *B(ARG(0) + 1) = 0;
    *H(ARG(0) + 12) = 0;
    *H(ARG(0) + 24) = 0;
    for (int k = 0; k < 4; k++) {
        *B(ARG(0) + 36 + k) = 0;
        *B(ARG(0) + 42 + k) = 0;
        *B(ARG(0) + 48 + k) = 0;
    }
    *B(ARG(0) + 55) = 6;
    *B(ARG(0) + 56) = 7;
    c->r[7] = (uint32_t)S16(ARG(0) + 102);
    *B(ARG(0) + 136) = 0x50;
    *H(ARG(0) + 6) = 8;
    c->r[6] = *H(c->r[7] * 2 + 0x08A130DCu) - 0x2C;
    *H(ARG(0) + 10) = (uint16_t)c->r[6];
    c->r[8] = 0x170;
    *H(ARG(0) + 14) = 0x170;
    c->r[6] = 0x1B;
    *H(ARG(0) + 26) = 0x1B;
    if (c->r[7] == 0) {
        *B(ARG(0) + 136) = 0x80;
        c->r[7] = 5;
        *B(ARG(0) + 55) = 5;
        c->r[6] = 0xFF;
        *H(ARG(0) + 98) = 0xFF;
        *B(ARG(0) + 56) = 1;
        *H(ARG(0) + 94) = 0;
    }
}

/* (tail, s0 the object, a0 a choice, a1 the state): state 1 gives +23 = 1 and look 5.0.0, the choice
 * look 3.0.0, 7 look 6.0.1 and 3 look 9.0.0 with +22 cleared, each with the sound 0x0887C4CC (6, 0x39,
 * 0xC0); then 0x08848654 (0x08A134E8, 9) and the caller's s0, s1 and ra back and its 0x20 frame gone. */
SFA_FUNC(08848B0C, look_by_state_c4cc_tail) {
    c->r[6] = 1;
    int hit = 1;
    if (c->r[5] == c->r[6]) {
        *B(c->r[16] + 23) = 1;
        *B(c->r[16] + 1) = 5;
        *B(c->r[16] + 2) = 0;
        *B(c->r[16] + 3) = 0;
    } else if (c->r[5] == ARG(0)) {
        *B(c->r[16] + 1) = 3;
        *B(c->r[16] + 2) = 0;
        *B(c->r[16] + 3) = 0;
    } else if (c->r[5] == 7) {
        *B(c->r[16] + 1) = 6;
        *B(c->r[16] + 2) = 0;
        *B(c->r[16] + 3) = 1;
    } else if (c->r[5] == 3) {
        *B(c->r[16] + 1) = 9;
        *B(c->r[16] + 2) = 0;
        *B(c->r[16] + 3) = 0;
        *B(c->r[16] + 22) = 0;
    } else {
        hit = 0;
    }
    if (hit) {
        uint32_t ra = c->r[5] == 1 ? 0x08848B40u : c->r[5] == ARG(0) ? 0x08848B70u
                    : c->r[5] == 7 ? 0x08848BA8u : 0x08848BE0u;
        ARG(0) = 6;
        c->r[5] = 0x39;
        c->r[6] = 0xC0; c->r[31] = ra; f_0887C4CC(c);
    }
    ARG(0) = 0x08A134E8u;
    c->r[5] = 9; c->r[31] = 0x08848BF0u; f_08848654(c);
    tail_s0_s1(c);
}

/* (fighter): its palette by 0x0880AEA8 (0, the side's (+337) palette base at 0x092D9E00 plus +376 rows
 * of 0x100, or of 0xA0 unless +338 is 0x29, 0, +13, 2), then 0x08870140 (fighter, n, 0x801F) for 4 and 5
 * (at 0x29), else 3 and 4 too with +593 at least 2 (s0, s1 kept, 0x30 frame). */
SFA_FUNC(0886F42C, palette_by_376_0140) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 32) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 337) << 2;
    c->r[5] = 0x092D9E00u;
    c->r[7] = (uint32_t)S8(c->r[16] + 338);
    c->r[6] = *W(ARG(0) + c->r[5]);
    c->r[5] = (uint32_t)S8(c->r[16] + 376);
    c->r[8] = 0x29;
    ARG(0) = *B(c->r[16] + 13);
    *W(c->r[29] + 36) = c->r[17];
    *W(c->r[29] + 40) = c->r[31];
    c->r[17] = 0x801F;
    if (c->r[7] == c->r[8]) {
        c->r[5] <<= 8;
        c->r[7] = ARG(0);
        c->r[5] = c->r[6] + c->r[5];
        ARG(0) = 0;
        c->r[6] = 0;
        c->r[8] = 2; c->r[31] = 0x0886F48Cu; f_0880AEA8(c);
        ARG(0) = c->r[16];
        c->r[5] = 4;
        c->r[6] = c->r[17]; c->r[31] = 0x0886F49Cu; f_08870140(c);
        ARG(0) = c->r[16];
        c->r[5] = 5;
        c->r[6] = c->r[17]; c->r[31] = 0x0886F4ACu; f_08870140(c);
    } else {
        c->r[7] = ARG(0);
        ARG(0) = c->r[5] << 7;
        c->r[5] <<= 5;
        c->r[5] = c->r[6] + ARG(0) + c->r[5];
        ARG(0) = 0;
        c->r[6] = 0;
        c->r[8] = 2; c->r[31] = 0x0886F4D8u; f_0880AEA8(c);
        ARG(0) = c->r[16];
        c->r[5] = 3;
        c->r[6] = c->r[17]; c->r[31] = 0x0886F4E8u; f_08870140(c);
        ARG(0) = (int32_t)S8(c->r[16] + 593) < 2;
        int few = ARG(0) != 0;
        ARG(0) = c->r[16];
        if (!few) {
            c->r[5] = 4;
            c->r[6] = c->r[17]; c->r[31] = 0x0886F504u; f_08870140(c);
        }
    }
    c->r[16] = *W(c->r[29] + 32);
    c->r[17] = *W(c->r[29] + 36);
    c->r[31] = *W(c->r[29] + 40);
    c->r[29] += 0x30;
}
