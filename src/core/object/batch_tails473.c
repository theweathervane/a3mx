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

void f_0886CA2C(Cpu *c); void f_08861674(Cpu *c); void f_0886163C(Cpu *c); void f_08861848(Cpu *c);
void f_0886469C(Cpu *c); void f_0886A6D4(Cpu *c); void f_08821330(Cpu *c); void f_0886DEC8(Cpu *c);
void f_08861BCC(Cpu *c); void f_0886B68C(Cpu *c); void f_0886E3CC(Cpu *c); void f_0886DDCC(Cpu *c);
void f_0886B144(Cpu *c); void f_08822EAC(Cpu *c);

/* (fighter): with bit 2 of +290 and under 0x30 above the floor it restarts at step 1.0.5.0 with
 * 0x0886CA2C (fighter, 2) and the move +194 + 0x31; else 0x0886CA2C (fighter, +194) and the move side +
 * 0xF (0x15 in the air, +78), 0x18 more unless the side's half at 0x08A743CE is below +508, by
 * 0x08861674 (s0 kept, 0x20 frame). */
SFA_FUNC(0893CBDC, start_move_f_15_by_43ce) {
    c->r[29] -= 0x20;
    c->r[5] = *H(ARG(0) + 290);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[5] & 4;
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) != 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 22) & 0xFFFF;
        c->r[5] = ((uint32_t)S16(c->r[16] + 132) + 0x30) & 0xFFFF;
        ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
        int near = ARG(0) == 0;
        ARG(0) = 1;
        if (near) {
            *B(c->r[16] + 4) = 1;
            *B(c->r[16] + 5) = 0;
            *B(c->r[16] + 6) = 5;
            *B(c->r[16] + 7) = 0;
            ARG(0) = c->r[16];
            c->r[5] = 2; c->r[31] = 0x0893CC64u; f_0886CA2C(c);
            c->r[5] = ((uint32_t)S8(c->r[16] + 194) + 0x31) & 0xFFFF;
            ARG(0) = c->r[16]; c->r[31] = 0x0893CC78u; f_08861674(c);
            frame_s0_out(c);
            return;
        }
    }
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; c->r[31] = 0x0893CC28u; f_0886CA2C(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 78);
    c->r[6] = (uint32_t)S8(c->r[16] + 194);
    c->r[5] = ARG(0) != 0 ? 0x15 : 0xF;
    c->r[7] = 0x08A70000u;
    ARG(0) = c->r[6] + c->r[6];
    c->r[7] = ARG(0) + 0x08A743CEu;
    c->r[8] = (uint32_t)S16(c->r[16] + 508) & 0xFFFF;
    c->r[7] = *H(c->r[7]);
    c->r[7] = (int32_t)c->r[7] < (int32_t)c->r[8];
    ARG(0) = c->r[5];
    if (c->r[7] == 0) ARG(0) = (uint32_t)(int32_t)(int16_t)(c->r[5] + 0x18);
    c->r[5] = (ARG(0) + c->r[6]) & 0xFFFF;
    ARG(0) = c->r[16]; c->r[31] = 0x0893CCD0u; f_08861674(c);
    frame_s0_out(c);
}

/* (fighter): the intro steps (+6): 0 → +11 = +697 and 0x0886163C (fighter, 0); 1 → on with no pause
 * (+28 of 0x092E1228) and 0x08861848; 2 → +82 = 0x78 and the move 0x28 (0x29 with +76 of 0x092E1228 set);
 * 3 → +82 counts down and at zero sets the fighter's bit (+337) in +11 of 0x092E1228, with 0x08861848
 * (0x20 frame). */
SFA_FUNC(08948D80, intro_steps_28_29) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 6);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = 1;
    if (c->r[6] == 0) {
        c->r[5] = 1;
        c->r[6] = (uint32_t)S8(ARG(0) + 697);
        *B(ARG(0) + 6) = 1;
        *B(ARG(0) + 11) = (uint8_t)c->r[6];
        c->r[5] = 0; c->r[31] = 0x08948DACu; f_0886163C(c);
        frame_out(c);
        return;
    }
    c->r[7] = 2;
    if (c->r[6] == c->r[5]) {
        c->r[5] = (uint32_t)S8(0x092E1228u + 28);
        int wait = c->r[5] != 0;
        c->r[5] = c->r[6] + 1;
        if (!wait) *B(ARG(0) + 6) = (uint8_t)c->r[5];
        c->r[31] = 0x08948DE0u; f_08861848(c);
        frame_out(c);
        return;
    }
    if (c->r[6] == c->r[7]) {
        c->r[7] = 3;
        c->r[5] = c->r[6] + 1;
        *B(ARG(0) + 6) = (uint8_t)c->r[5];
        c->r[6] = 0x78;
        c->r[5] = 0x092E1228u;
        *H(ARG(0) + 82) = 0x78;
        c->r[5] = (uint32_t)S8(c->r[5] + 76);
        int alt = c->r[5] != 0;
        c->r[5] = alt ? 0x29 : 0x28; c->r[31] = alt ? 0x08948E34u : 0x08948E20u; f_0886163C(c);
        frame_out(c);
        return;
    }
    c->r[7] = 3;
    if (c->r[6] != c->r[7]) { frame_out(c); return; }
    c->r[6] = (uint32_t)S16(ARG(0) + 82);
    int zero = c->r[6] == 0;
    c->r[6] -= 1;
    if (!zero) {
        c->r[7] = c->r[6] << 16;
        *H(ARG(0) + 82) = (uint16_t)c->r[6];
        c->r[6] = (uint32_t)((int32_t)c->r[7] >> 16);
        int left = c->r[6] != 0;
        c->r[7] = 0x092E0000u;
        if (!left) {
            c->r[6] = (uint32_t)S8(ARG(0) + 337);
            c->r[7] += 0x1228;
            c->r[8] = (uint32_t)S8(c->r[7] + 11);
            c->r[5] = c->r[5] << (c->r[6] & 31);
            c->r[5] |= c->r[8];
            *B(c->r[7] + 11) = (uint8_t)c->r[5];
        }
    }
    c->r[31] = 0x08948E88u; f_08861848(c);
    frame_out(c);
}

/* (fighter): at step 0 +7 = 1, +696 and +235 cleared, +262 = 1, +644 = 3, 0x0886CA2C (fighter, 4), the
 * move 0x1D and +74 the side's byte at 0x08A83218; at step 1 +77 (cleared) gives +74 the side's byte at
 * 0x08A8321C, and once bit 7 of +75 is set +7 = 2 and the move +194 + 0x1E, else 0x08861848; at step 2
 * once bit 7 of +75 is set +262 cleared and 0x0886469C, else 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(08955E3C, steps_1d_1e_by_3218) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = 1;
    if (c->r[5] == 0) {
        *B(c->r[16] + 7) = 1;
        *B(c->r[16] + 696) = 0;
        *B(c->r[16] + 235) = 0;
        c->r[5] = 3;
        *B(c->r[16] + 262) = 1;
        *B(c->r[16] + 644) = 3;
        ARG(0) = c->r[16];
        c->r[5] = 4; c->r[31] = 0x08955E80u; f_0886CA2C(c);
        ARG(0) = c->r[16];
        c->r[5] = 0x1D; c->r[31] = 0x08955E8Cu; f_088616EC(c);
        c->r[5] = 0x08A83218u;
        ARG(0) = *B((uint32_t)S8(c->r[16] + 194) + c->r[5]);
        *B(c->r[16] + 74) = (uint8_t)ARG(0);
        frame_s0_out(c);
        return;
    }
    int one = c->r[5] == ARG(0);
    ARG(0) = 2;
    if (one) {
        ARG(0) = (uint32_t)S8(c->r[16] + 77);
        if (ARG(0) != 0) {
            c->r[6] = 0x08A8321Cu;
            *B(c->r[16] + 77) = 0;
            ARG(0) = *B((uint32_t)S8(c->r[16] + 194) + c->r[6]);
            *B(c->r[16] + 74) = (uint8_t)ARG(0);
        }
        ARG(0) = (uint32_t)S8(c->r[16] + 75);
        if ((int32_t)ARG(0) < 0) {
            ARG(0) = (uint32_t)S8(c->r[16] + 194);
            c->r[5] += 1;
            *B(c->r[16] + 7) = (uint8_t)c->r[5];
            c->r[5] = (ARG(0) + 0x1E) & 0xFFFF;
            ARG(0) = c->r[16]; c->r[31] = 0x08955F0Cu; f_088616EC(c);
        } else {
            ARG(0) = c->r[16]; c->r[31] = 0x08955EECu; f_08861848(c);
        }
        frame_s0_out(c);
        return;
    }
    if (c->r[5] != ARG(0)) { frame_s0_out(c); return; }
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) {
        *B(c->r[16] + 262) = 0;
        ARG(0) = c->r[16]; c->r[31] = 0x08955F40u; f_0886469C(c);
    } else {
        ARG(0) = c->r[16]; c->r[31] = 0x08955F30u; f_08861848(c);
    }
    frame_s0_out(c);
}

/* (fighter): while +77 is clear 0x08861848; then with 0x0886A6D4 (fighter, 0x55, or 0x56 with +193
 * set) failing +7 one up and 0x08861848; else it faces away from the 0x08821330 object when left of its
 * x + 0xC0 (with +373 set) or turns by bit 0 of +752, then +7 = 7, turned again and the move 0x1D with
 * +193 set, else +7 = 3 and the move 0x1E, and 0x0886DEC8 (s0 kept, 0x20 frame). */
SFA_FUNC(08960654, special_55_56_turn_1d_1e) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = (uint32_t)S8(c->r[16] + 77);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = 0x55;
    if (c->r[5] == 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x08960678u; f_08861848(c);
        frame_s0_out(c);
        return;
    }
    c->r[5] = (uint32_t)S8(c->r[16] + 193);
    if (c->r[5] != 0) ARG(0) = 0x56;
    c->r[5] = ARG(0);
    ARG(0) = c->r[16]; c->r[31] = 0x08960698u; f_0886A6D4(c);
    if (c->r[2] == 0) {
        c->r[5] = *B(c->r[16] + 7) + 1;
        ARG(0) = c->r[16];
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[31] = 0x089606B4u; f_08861848(c);
        frame_s0_out(c);
        return;
    }
    if (S8(c->r[16] + 373) != 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x089606CCu; f_08821330(c);
        ARG(0) = (uint32_t)S16(c->r[2] + 18) + 0xC0;
        c->r[5] = (int32_t)S16(c->r[16] + 18) < (int32_t)ARG(0);
        ARG(0) = (uint32_t)S8(c->r[16] + 193);
        if (c->r[5] != 0) { c->r[5] = 1; *B(c->r[16] + 11) = 1; }
        else *B(c->r[16] + 11) = 0;
    } else {
        c->r[5] = *H(c->r[16] + 752) & 1;
        ARG(0) = (uint32_t)S8(c->r[16] + 193);
        if (c->r[5] != 0) {
            c->r[5] = *B(c->r[16] + 11) ^ 1;
            *B(c->r[16] + 11) = (uint8_t)c->r[5];
        }
    }
    int b193 = ARG(0) != 0;
    ARG(0) = 3;
    uint32_t ra;
    if (b193) {
        ARG(0) = *B(c->r[16] + 11);
        c->r[5] = 7;
        *B(c->r[16] + 7) = 7;
        ARG(0) ^= 1;
        *B(c->r[16] + 11) = (uint8_t)ARG(0);
        c->r[5] = 0x1D; ra = 0x08960738u;
    } else {
        *B(c->r[16] + 7) = 3;
        c->r[5] = 0x1E; ra = 0x08960750u;
    }
    ARG(0) = c->r[16]; c->r[31] = ra; f_088616EC(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08960758u; f_0886DEC8(c);
    frame_s0_out(c);
}

/* (fighter): 0x08861BCC with its opponent (+92) pressed 3 down (and, every fourth frame by +820, 0xC
 * back up with 0x0886B68C (fighter, 0x6F) and 0x0886E3CC (9, 4) for both); the wait +82 one down and
 * when out +7 one up, 0x0886DDCC, 0x0886B144 (fighter, +194 + 0x70), the move 0x28 and 0x0886E3CC (9, 8)
 * for both; else 0x08861848 unless +52 of 0x092E1228 is set (s0, s1 kept, 0x20 frame). */
SFA_FUNC(089A4E20, press_opp_then_release_28) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 92); c->r[31] = 0x089A4E3Cu; f_08861BCC(c);
    ARG(0) = (uint32_t)S16(c->r[17] + 22) - 3;
    *H(c->r[17] + 22) = (uint16_t)ARG(0);
    ARG(0) = *W(c->r[16] + 820) - 1;
    *W(c->r[16] + 820) = ARG(0);
    if ((int32_t)ARG(0) < 0) {
        *W(c->r[16] + 820) = 3;
        c->r[5] = (uint32_t)S16(c->r[17] + 22) + 0xC;
        ARG(0) = c->r[16];
        *H(c->r[17] + 22) = (uint16_t)c->r[5];
        c->r[5] = 0x6F; c->r[31] = 0x089A4E78u; f_0886B68C(c);
        ARG(0) = c->r[16];
        c->r[5] = 9;
        c->r[6] = 4; c->r[31] = 0x089A4E88u; f_0886E3CC(c);
        ARG(0) = c->r[17];
        c->r[5] = 9;
        c->r[6] = 4; c->r[31] = 0x089A4E98u; f_0886E3CC(c);
    }
    ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
    c->r[5] = ARG(0) << 16;
    *H(c->r[16] + 82) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
    int waiting = (int32_t)ARG(0) >= 0;
    ARG(0) = 0x092E0000u;
    if (waiting) {
        ARG(0) = (uint32_t)S8(0x092E1228u + 52);
        if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = 0x089A4F24u; f_08861848(c); }
        tail_s0_s1(c);
        return;
    }
    c->r[5] = *B(c->r[16] + 7) + 1;
    ARG(0) = c->r[16];
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    c->r[31] = 0x089A4EC8u; f_0886DDCC(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194) + 0x70;
    ARG(0) = c->r[16]; c->r[31] = 0x089A4ED8u; f_0886B144(c);
    ARG(0) = c->r[16];
    c->r[5] = 0x28; c->r[31] = 0x089A4EE4u; f_088616EC(c);
    ARG(0) = c->r[16];
    c->r[5] = 9;
    c->r[6] = 8; c->r[31] = 0x089A4EF4u; f_0886E3CC(c);
    ARG(0) = c->r[17];
    c->r[5] = 9;
    c->r[6] = 8; c->r[31] = 0x089A4F04u; f_0886E3CC(c);
    tail_s0_s1(c);
}

/* (obj): on +76 (cleared) a new object 0x08822EAC (0x4B, 0) it holds (+88) at its position with look 7,
 * +9 = 1, its +11, +120 (+116), +80 (+13), +118, +119, +12, +86 and +148 and the rest cleared; on +77
 * (cleared) +5 one up (s0 kept, 0x20 frame). */
SFA_FUNC(089D8130, spawn_4b_held) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 76);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        *B(c->r[16] + 76) = 0;
        ARG(0) = 0x4B;
        c->r[5] = 0; c->r[31] = 0x089D8158u; f_08822EAC(c);
        uint32_t o = c->r[2];
        *B(o + 11) = *B(c->r[16] + 11);
        c->r[5] = 7;
        *B(o + 116) = *B(c->r[16] + 120);
        c->r[6] = 1;
        *H(o + 24) = 7;
        *B(o + 9) = 1;
        ARG(0) = (uint32_t)S8(c->r[16] + 80);
        *B(o + 117) = 0;
        *B(o + 13) = (uint8_t)ARG(0);
        *W(o + 16) = *W(c->r[16] + 16);
        *H(o + 112) = 0;
        *W(o + 20) = *W(c->r[16] + 20);
        *H(o + 114) = 0;
        *W(o + 96) = 0;
        *W(o + 100) = 0;
        *W(o + 104) = 0;
        *W(o + 108) = 0;
        *B(o + 118) = *B(c->r[16] + 118);
        *B(o + 120) = 0;
        *B(o + 119) = *B(c->r[16] + 119);
        *B(o + 80) = 0;
        *B(o + 136) = 0;
        *B(o + 137) = 0;
        *B(o + 138) = 0;
        *B(o + 73) = 0;
        *B(o + 12) = *B(c->r[16] + 12);
        *H(o + 86) = *H(c->r[16] + 86);
        ARG(0) = *W(c->r[16] + 148);
        *W(o + 88) = 0;
        *W(o + 148) = ARG(0);
        *W(c->r[16] + 88) = o;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 5);
        *B(c->r[16] + 77) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
    }
    frame_s0_out(c);
}

void f_088219B0(Cpu *c); void f_088215C4(Cpu *c); void f_088214E8(Cpu *c); void f_08823220(Cpu *c);
void f_08821368(Cpu *c);

/* (bytes, out, state, high): one IMA ADPCM nibble (the high one with a3 clear) of the byte decoded by
 * the step for the state's index (+4) from 0x08A02FD8 into the predictor (+0), clamped to a half and
 * stored, and the index moved by the nibble's entry at 0x08A02F98 (kept in 0..88). */
SFA_FUNC(0880728C, adpcm_nibble_2fd8) {
    c->r[10] = c->r[7];
    c->r[7] = *B(c->r[6] + 4);
    c->r[9] = ARG(0);
    ARG(0) = *W(c->r[6]);
    c->r[8] = *B(c->r[9]);
    if (c->r[10] == 0) c->r[8] = ((uint32_t)((int32_t)c->r[8] >> 4) & 0xF) & 0xFF;
    else c->r[8] = (c->r[8] & 0xF) & 0xFF;
    c->r[9] = c->r[7] << 2;
    c->r[10] = *W(c->r[9] + 0x08A02FD8u);
    c->r[11] = c->r[8] & 4;
    c->r[9] = (uint32_t)((int32_t)c->r[10] >> 3);
    if (c->r[11] != 0) c->r[9] = c->r[10] + c->r[9];
    c->r[11] = c->r[8] & 2;
    int two = c->r[11] != 0;
    c->r[11] = c->r[8] & 1;
    if (two) {
        c->r[11] = (uint32_t)((int32_t)c->r[10] >> 1);
        c->r[9] += c->r[11];
        c->r[11] = c->r[8] & 1;
    }
    int one = c->r[11] != 0;
    c->r[10] = (uint32_t)((int32_t)c->r[10] >> 2);
    if (one) c->r[9] += c->r[10];
    c->r[10] = c->r[8] & 8;
    if (c->r[10] != 0) c->r[9] = 0 - c->r[9];
    ARG(0) = c->r[9] + ARG(0);
    c->r[9] = (int32_t)0x7FFF < (int32_t)ARG(0);
    if (c->r[9] != 0) {
        c->r[9] = (int32_t)ARG(0) < -32768;
        ARG(0) = 0x7FFF;
    } else {
        c->r[9] = (int32_t)ARG(0) < -32768;
        if (c->r[9] != 0) ARG(0) = 0xFFFF8000u;
    }
    *H(c->r[5]) = (uint16_t)ARG(0);
    c->r[5] = 0x08A02F98u;
    c->r[8] <<= 2;
    c->r[5] = *W(c->r[8] + c->r[5]);
    c->r[7] += c->r[5];
    int neg = (int32_t)c->r[7] < 0;
    c->r[5] = (int32_t)c->r[7] < 89;
    if (neg) c->r[7] = 0;
    else if (c->r[5] == 0) c->r[7] = 0x58;
    *B(c->r[6] + 4) = (uint8_t)c->r[7];
    *W(c->r[6]) = ARG(0);
}

/* (fighter, list): for each entry up to its count +72 the three-byte rows of 0x08A0EEA8 (from row 10 with
 * +191 set): the first byte into 0x09517988 and the third into 0x095179B0, or a roll of 0x08821368 mod 3
 * less 1 when it is -2 (s0..s7 and fp kept at +0..+32, 0x30 frame). */
SFA_FUNC(0882F53C, rows_eea8_with_rolls) {
    c->r[29] -= 0x30;
    ARG(0) = (uint32_t)S8(ARG(0) + 191);
    *W(c->r[29]) = c->r[16];
    *W(c->r[29] + 4) = c->r[17];
    c->r[17] = 0;
    c->r[16] = c->r[5];
    *W(c->r[29] + 8) = c->r[18];
    *W(c->r[29] + 12) = c->r[19];
    *W(c->r[29] + 16) = c->r[20];
    *W(c->r[29] + 20) = c->r[21];
    *W(c->r[29] + 24) = c->r[22];
    *W(c->r[29] + 28) = c->r[23];
    *W(c->r[29] + 32) = c->r[30];
    *W(c->r[29] + 36) = c->r[31];
    if (ARG(0) != 0) c->r[17] = 0x1E;
    ARG(0) = (int32_t)S16(c->r[16] + 72) < 0;
    c->r[18] = 0;
    if (ARG(0) == 0) {
        c->r[19] = 0x08A0EEA8u;
        c->r[20] = 0x09517988u;
        c->r[23] = 0x095179B0u;
        c->r[21] = 0xFFFFFFFEu;
        c->r[22] = 3;
        do {
            ARG(0) = c->r[17] + c->r[19];
            c->r[5] = (uint32_t)S8(ARG(0));
            c->r[6] = c->r[18] + c->r[20];
            ARG(0) = (uint32_t)S8(ARG(0) + 2);
            *B(c->r[6]) = (uint8_t)c->r[5];
            c->r[30] = c->r[18] + c->r[23];
            if (ARG(0) == c->r[21]) {
                c->r[31] = 0x0882F5D0u; f_08821368(c);
                DIV(c, c->r[2], c->r[22]);
                ARG(0) = c->hi - 1;
            }
            *B(c->r[30]) = (uint8_t)ARG(0);
            c->r[30] = (uint32_t)S16(c->r[16] + 72);
            c->r[18] += 1;
            ARG(0) = (int32_t)c->r[30] < (int32_t)c->r[18];
            c->r[17] += 3;
        } while (ARG(0) == 0);
    }
    c->r[16] = *W(c->r[29]);
    for (int k = 1; k < 8; k++) c->r[16 + k] = *W(c->r[29] + 4 * k);
    c->r[30] = *W(c->r[29] + 32);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}

/* (v) / 16 rounded towards zero, the way the code does it. */
static uint32_t div16_t0(uint32_t v) {
    return (uint32_t)((int32_t)(v + ((uint32_t)((int32_t)v >> 4) >> 28)) >> 4);
}

/* Four copies: (tail, a0 the state, s0 the object): at state 1 it follows the layer 0x092E88A0 (its
 * offset (+8 - +32 + the camera's +112 of 0x092E5F78, +12 - +36) scaled by 15/16, or by the object's +100
 * / 16 across (mode 1) and also up (mode 2), the up part kept whole while +100 is negative) from its base
 * (+104, +108) unless held (mode 0: +26 clear; modes 1, 2: +14 set); with no shake (+37, +52 of 0x092E1228)
 * 0x088219B0; then 0x088214E8 (obj, +96 as a half) or 0x088215C4 when +96 is 0; other states
 * 0x08823220; then the caller's s0 and ra back and its 0x20 frame gone. */
static void follow_layer_x_at(Cpu *c, int mode, int sub_cam, void (*idle)(Cpu *), const uint32_t *b) {
    c->r[5] = 1;
    if (ARG(0) != c->r[5]) {
        ARG(0) = c->r[16]; c->r[31] = b[3]; f_08823220(c);
        frame_s0_out(c);
        return;
    }
    int held = mode == 0 ? *H(c->r[16] + 26) == 0 : *B(c->r[16] + 14) != 0;
    ARG(0) = mode == 0 ? *H(c->r[16] + 26) : *B(c->r[16] + 14);
    if (!held) {
        uint32_t l = 0x092E88A0u;
        c->r[5] = *W(l + 8) - *W(l + 32);
        if (mode == 0) {
            c->r[6] = *W(0x092E5F78u + 112);
            c->r[7] = *W(l + 12);
            c->r[5] = sub_cam ? c->r[5] - c->r[6] : c->r[5] + c->r[6];
            c->r[6] = (c->r[5] << 4) - c->r[5];
            c->r[8] = (uint32_t)((int32_t)c->r[6] >> 4);
            c->r[5] = c->r[7] - *W(l + 36);
            ARG(0) = div16_t0(c->r[6]);
            c->r[6] = *W(c->r[16] + 100);
        } else {
            uint32_t cam = *W(0x092E5F78u + 112);
            uint32_t sp = *W(c->r[16] + 100);
            c->r[5] = sub_cam ? c->r[5] - cam : c->r[5] + cam;
            { int64_t m = (int64_t)(int32_t)c->r[5] * (int32_t)sp; c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32); }
            c->r[5] = *W(l + 12) - *W(l + 36);
            ARG(0) = div16_t0(c->lo);
            c->r[6] = sp;
        }
        if ((int32_t)c->r[6] >= 0) {
            if (mode == 2) {
                { int64_t m = (int64_t)(int32_t)c->r[5] * (int32_t)c->r[6]; c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32); }
                c->r[5] = div16_t0(c->lo);
            } else {
                c->r[5] = div16_t0((c->r[5] << 4) - c->r[5]);
            }
        }
        c->r[6] = *W(c->r[16] + 104);
        c->r[7] = *W(c->r[16] + 108);
        *W(c->r[16] + 16) = c->r[6] + ARG(0);
        ARG(0) = c->r[7] + c->r[5];
        *W(c->r[16] + 20) = ARG(0);
    }
    ARG(0) = 0x092E1228u;
    c->r[5] = (uint32_t)S8(ARG(0) + 37);
    ARG(0) = c->r[5] | (uint32_t)S8(ARG(0) + 52);
    if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = b[0]; f_088219B0(c); }
    ARG(0) = *W(c->r[16] + 96);
    c->r[5] = ARG(0) << 16;
    if (ARG(0) != 0) {
        c->r[5] = (uint32_t)((int32_t)c->r[5] >> 16);
        ARG(0) = c->r[16]; c->r[31] = b[2]; f_088214E8(c);
    } else {
        ARG(0) = c->r[16]; c->r[31] = b[1]; idle(c);
    }
    frame_s0_out(c);
}

static void follow_layer_at(Cpu *c, int mode, const uint32_t *b) {
    follow_layer_x_at(c, mode, 0, f_088215C4, b);
}

/* (tail): the layer follow by 15/16, held by +26. */
SFA_FUNC(0884B41C, follow_layer_15_16_tail) {
    static const uint32_t b[4] = { 0x0884B4D8u, 0x0884B4ECu, 0x0884B500u, 0x0884B510u };
    follow_layer_at(c, 0, b);
}

/* (tail): the same as 0x0884B41C. */
SFA_FUNC(0884B844, follow_layer_15_16_tail_b) {
    static const uint32_t b[4] = { 0x0884B900u, 0x0884B914u, 0x0884B928u, 0x0884B938u };
    follow_layer_at(c, 0, b);
}

/* (tail): the layer follow by +100 / 16 across and 15/16 up, held by +14. */
SFA_FUNC(0884BD40, follow_layer_100_x_tail) {
    static const uint32_t b[4] = { 0x0884BDFCu, 0x0884BE10u, 0x0884BE24u, 0x0884BE34u };
    follow_layer_at(c, 1, b);
}

/* (tail): the layer follow by +100 / 16 both ways, held by +14. */
SFA_FUNC(0884BFB0, follow_layer_100_xy_tail) {
    static const uint32_t b[4] = { 0x0884C06Cu, 0x0884C080u, 0x0884C094u, 0x0884C0A4u };
    follow_layer_at(c, 2, b);
}

/* (tail): the same as 0x0884BFB0. */
SFA_FUNC(0884C3D4, follow_layer_100_xy_tail_c3d4) {
    static const uint32_t b[4] = { 0x0884C490u, 0x0884C4A4u, 0x0884C4B8u, 0x0884C4C8u };
    follow_layer_at(c, 2, b);
}

/* (tail): the same as 0x0884BFB0. */
SFA_FUNC(0884C9AC, follow_layer_100_xy_tail_c9ac) {
    static const uint32_t b[4] = { 0x0884CA68u, 0x0884CA7Cu, 0x0884CA90u, 0x0884CAA0u };
    follow_layer_at(c, 2, b);
}

/* (tail): the same as 0x0884BFB0. */
SFA_FUNC(0884CD9C, follow_layer_100_xy_tail_cd9c) {
    static const uint32_t b[4] = { 0x0884CE58u, 0x0884CE6Cu, 0x0884CE80u, 0x0884CE90u };
    follow_layer_at(c, 2, b);
}

/* (tail): the same as 0x0884BFB0. */
SFA_FUNC(0884D14C, follow_layer_100_xy_tail_d14c) {
    static const uint32_t b[4] = { 0x0884D208u, 0x0884D21Cu, 0x0884D230u, 0x0884D240u };
    follow_layer_at(c, 2, b);
}

/* (tail): the same as 0x0884BFB0. */
SFA_FUNC(0884DE5C, follow_layer_100_xy_tail_de5c) {
    static const uint32_t b[4] = { 0x0884DF18u, 0x0884DF2Cu, 0x0884DF40u, 0x0884DF50u };
    follow_layer_at(c, 2, b);
}

/* (tail): the same as 0x0884BFB0. */
SFA_FUNC(0884E26C, follow_layer_100_xy_tail_e26c) {
    static const uint32_t b[4] = { 0x0884E328u, 0x0884E33Cu, 0x0884E350u, 0x0884E360u };
    follow_layer_at(c, 2, b);
}

/* (tail): the same as 0x0884B41C. */
SFA_FUNC(08850A84, follow_layer_tail_50a84) {
    static const uint32_t b[4] = { 0x08850B40u, 0x08850B54u, 0x08850B68u, 0x08850B78u };
    follow_layer_at(c, 0, b);
}

/* (tail): the same as 0x0884B41C. */
SFA_FUNC(08854478, follow_layer_tail_54478) {
    static const uint32_t b[4] = { 0x08854534u, 0x08854548u, 0x0885455Cu, 0x0885456Cu };
    follow_layer_at(c, 0, b);
}

/* (tail): the same as 0x0884BFB0. */
SFA_FUNC(0884E9A8, follow_layer_tail_4e9a8) {
    static const uint32_t b[4] = { 0x0884EA64u, 0x0884EA78u, 0x0884EA8Cu, 0x0884EA9Cu };
    follow_layer_at(c, 2, b);
}

/* (tail): the same as 0x0884BFB0. */
SFA_FUNC(0884EE94, follow_layer_tail_4ee94) {
    static const uint32_t b[4] = { 0x0884EF50u, 0x0884EF64u, 0x0884EF78u, 0x0884EF88u };
    follow_layer_at(c, 2, b);
}

/* (tail): the same as 0x0884BFB0. */
SFA_FUNC(0884FF80, follow_layer_tail_4ff80) {
    static const uint32_t b[4] = { 0x0885003Cu, 0x08850050u, 0x08850064u, 0x08850074u };
    follow_layer_at(c, 2, b);
}

/* (tail): the same as 0x0884BFB0. */
SFA_FUNC(08850808, follow_layer_tail_50808) {
    static const uint32_t b[4] = { 0x088508C4u, 0x088508D8u, 0x088508ECu, 0x088508FCu };
    follow_layer_at(c, 2, b);
}

/* (tail): the same as 0x0884BFB0. */
SFA_FUNC(08850EB8, follow_layer_tail_50eb8) {
    static const uint32_t b[4] = { 0x08850F74u, 0x08850F88u, 0x08850F9Cu, 0x08850FACu };
    follow_layer_at(c, 2, b);
}

/* (tail): the same as 0x0884BFB0. */
SFA_FUNC(08851638, follow_layer_tail_51638) {
    static const uint32_t b[4] = { 0x088516F4u, 0x08851708u, 0x0885171Cu, 0x0885172Cu };
    follow_layer_at(c, 2, b);
}

void f_08821424(Cpu *c); void f_0880A6CC(Cpu *c); void f_0887C4CC(Cpu *c);

/* (tail): the layer follow by +100 / 16 both ways, held by +14, ending in 0x08821424 when +96 is 0. */
SFA_FUNC(08851DB8, follow_layer_100_xy_1424_tail) {
    static const uint32_t b[4] = { 0x08851E74u, 0x08851E88u, 0x08851E9Cu, 0x08851EACu };
    follow_layer_x_at(c, 2, 0, f_08821424, b);
}

/* (tail): the same as 0x08851DB8 with the camera's +112 taken off instead of added. */
SFA_FUNC(0885379C, follow_layer_100_xy_1424_back_tail) {
    static const uint32_t b[4] = { 0x08853858u, 0x0885386Cu, 0x08853880u, 0x08853890u };
    follow_layer_x_at(c, 2, 1, f_08821424, b);
}

/* (tail, s0/s1/s2 the texts, s6 the line, s7 the state): the three menu lines (s2, s1, s0 at y 0x68,
 * 0x80, 0x98) by 0x0880A6CC, lit (0xB) for the line s6 (3 or 4), then 0x089FF938 at (0x78, 5) and the
 * state's +79 text of 0x08A37AAC at (0xE0, 0x80); then s0..s7 and ra back from +32 and the 0x50 frame
 * gone. */
SFA_FUNC(088B7BF4, menu_three_lines_tail) {
    ARG(0) = c->r[18]; c->r[5] = 1; c->r[6] = 0x80; c->r[7] = 0x68; c->r[8] = 0xA;
    c->r[31] = 0x088B7C0Cu; f_0880A6CC(c);
    ARG(0) = c->r[17]; c->r[5] = 1; c->r[6] = 0x80; c->r[7] = 0x80;
    if (c->r[22] == 3) { c->r[8] = 0xB; c->r[31] = 0x088B7C30u; }
    else { c->r[8] = 0xA; c->r[31] = 0x088B7C50u; }
    f_0880A6CC(c);
    ARG(0) = c->r[16]; c->r[5] = 1; c->r[6] = 0x80; c->r[7] = 0x98;
    if (c->r[22] == 4) { c->r[8] = 0xB; c->r[31] = 0x088B7C74u; }
    else { c->r[8] = 0xA; c->r[31] = 0x088B7C94u; }
    f_0880A6CC(c);
    ARG(0) = 0x089FF938u; c->r[5] = 2; c->r[6] = 0x78; c->r[7] = 5; c->r[8] = 0xB;
    c->r[31] = 0x088B7CB0u; f_0880A6CC(c);
    ARG(0) = *W(((uint32_t)S8(c->r[23] + 79) << 2) + 0x08A37AACu);
    c->r[5] = 1; c->r[6] = 0xE0; c->r[7] = 0x80; c->r[8] = 0xB;
    c->r[31] = 0x088B7CDCu; f_0880A6CC(c);
    for (int k = 0; k < 8; k++) c->r[16 + k] = *W(c->r[29] + 32 + 4 * k);
    c->r[31] = *W(c->r[29] + 64);
    c->r[29] += 0x50;
}

/* (tail, s6/s7 the texts, s1 the line, s2 the slot, s4 the rows): the two lines (s6, s7 at x 0x68, y 0xB8
 * and 0xC8; s7 lit when s1 is 11), then the slot's (+4) 20-byte row of seven halves: each from 15 up
 * drawn by its text of 0x08A37B44 at (0xB0, 0x18 + 16 per entry); then s0..s7, fp and ra back from +32
 * and the 0x50 frame gone. */
SFA_FUNC(088B9A30, menu_two_lines_seven_tail) {
    ARG(0) = c->r[22]; c->r[5] = 1; c->r[6] = 0x68; c->r[7] = 0xB8; c->r[8] = 0xA;
    c->r[31] = 0x088B9A48u; f_0880A6CC(c);
    ARG(0) = c->r[23]; c->r[5] = 1; c->r[6] = 0x68; c->r[7] = 0xC8;
    if (c->r[17] == 11) { c->r[8] = 0xB; c->r[31] = 0x088B9A6Cu; }
    else { c->r[8] = 0xA; c->r[31] = 0x088B9A98u; }
    f_0880A6CC(c);
    ARG(0) = (uint32_t)S8(c->r[18] + 4);
    c->r[5] = ARG(0) << 4;
    ARG(0) <<= 2;
    c->r[16] = c->r[20] + c->r[5] + ARG(0);
    c->r[18] = 0x08A37B44u;
    c->r[17] = 0;
    do {
        ARG(0) = *H(c->r[16]);
        c->r[5] = (int32_t)ARG(0) < 15;
        c->r[16] += 2;
        if (c->r[5] == 0) {
            ARG(0) = *W((ARG(0) << 2) + c->r[18]);
            c->r[7] = (c->r[17] << 4) + 0x18;
            c->r[5] = 1; c->r[6] = 0xB0; c->r[8] = 0xB;
            c->r[31] = 0x088B9AECu; f_0880A6CC(c);
        }
        c->r[17] = (c->r[17] + 1) & 0xFF;
        ARG(0) = (int32_t)c->r[17] < 7;
    } while (ARG(0) != 0);
    for (int k = 0; k < 8; k++) c->r[16 + k] = *W(c->r[29] + 32 + 4 * k);
    c->r[30] = *W(c->r[29] + 64);
    c->r[31] = *W(c->r[29] + 68);
    c->r[29] += 0x50;
}

/* Three copies: (pad, cursor, last): the pad's 11 words kept at +60 of a 0x80 frame; button 2 moves the
 * cursor down (to last below 0) and button 1 up (to 0 past last), each with sound 0x38 (0x0887C4CC) and
 * the half at +2 of the given word set to 0x14; the cursor back in r2. */
static void menu_cursor_at(Cpu *c, uint32_t timer, const uint32_t *b) {
    c->r[29] -= 0x80;
    *W(c->r[29] + 108) = c->r[17];
    c->r[17] = (uint32_t)((int32_t)(c->r[6] << 24) >> 24);
    for (int k = 0; k < 11; k++) *W(c->r[29] + 60 + 4 * k) = *W(ARG(0) + 4 * k);
    ARG(0) = *W(c->r[29] + 72);
    *W(c->r[29] + 104) = c->r[16];
    *W(c->r[29] + 112) = c->r[31];
    c->r[16] = c->r[5];
    if (ARG(0) & 2) {
        ARG(0) = 0; c->r[5] = 0x38; c->r[6] = 0xC0;
        c->r[31] = b[0]; f_0887C4CC(c);
        c->r[5] = timer; ARG(0) = 0x14;
        c->r[16] -= 1;
        *H(c->r[5] + 2) = (uint16_t)ARG(0);
        if ((int32_t)c->r[16] < 0) c->r[16] = c->r[17];
    } else if (ARG(0) & 1) {
        ARG(0) = 0; c->r[5] = 0x38; c->r[6] = 0xC0;
        c->r[31] = b[1]; f_0887C4CC(c);
        c->r[5] = timer; ARG(0) = 0x14;
        c->r[16] += 1;
        *H(c->r[5] + 2) = (uint16_t)ARG(0);
        ARG(0) = (int32_t)c->r[17] < (int32_t)c->r[16];
        if (ARG(0) != 0) c->r[16] = 0;
    } else {
        ARG(0) = 0;
    }
    c->r[2] = c->r[16];
    c->r[16] = *W(c->r[29] + 104);
    c->r[17] = *W(c->r[29] + 108);
    c->r[31] = *W(c->r[29] + 112);
    c->r[29] += 0x80;
}

/* (pad, cursor, last): the menu cursor, its timer at 0x08B02E2C. */
SFA_FUNC(088C01F4, menu_cursor_2e2c) {
    static const uint32_t b[2] = { 0x088C0284u, 0x088C02BCu };
    menu_cursor_at(c, 0x08B02E2Cu, b);
}

/* (pad, cursor, last): the same with its timer at 0x08B02E3C. */
SFA_FUNC(088C1608, menu_cursor_2e3c) {
    static const uint32_t b[2] = { 0x088C1698u, 0x088C16D0u };
    menu_cursor_at(c, 0x08B02E3Cu, b);
}

void f_08861848(Cpu *c); void f_0887C408(Cpu *c); void f_0886E3CC(Cpu *c); void f_088616EC(Cpu *c);
void f_0886B144(Cpu *c); void f_08864D40(Cpu *c); void f_08874AA0(Cpu *c); void f_088768F0(Cpu *c);
void f_08821384(Cpu *c);

/* (pad, cursor, last): the same with its timer at 0x08B02E4C. */
SFA_FUNC(088C33DC, menu_cursor_2e4c) {
    static const uint32_t b[2] = { 0x088C346Cu, 0x088C34A4u };
    menu_cursor_at(c, 0x08B02E4Cu, b);
}

/* Two copies: (fighter): with +75 not negative just 0x08861848; at +194 = 2 the 0x13 step (+96 0x80000,
 * +104 0, 0x0887C408 with +337 and 0x225, the two bytes of the given table at +194 by 0x0886E3CC for the
 * fighter and its +92, then step 0x2E), otherwise 0x0886B144 (0x44), the next step at +7 with speeds
 * (-0x20000, 0x44000, 0, -0x4800), +73 set and step 0xD (s0, s1 and ra kept at +16, 0x20 frame). */
static void thrown_step_at(Cpu *c, uint32_t table, const uint32_t *b) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] >= 0) {
        c->r[31] = b[0]; f_08861848(c);
    } else if ((uint32_t)S8(c->r[16] + 194) == 2) {
        *B(c->r[16] + 7) = 0x13;
        c->r[5] = (uint32_t)S8(c->r[16] + 337);
        *W(c->r[16] + 96) = 0x80000;
        *W(c->r[16] + 104) = 0;
        ARG(0) = c->r[16]; c->r[6] = 0x225;
        c->r[31] = b[1]; f_0887C408(c);
        c->r[17] = table;
        ARG(0) = (uint32_t)S8(c->r[16] + 194) + c->r[17];
        c->r[5] = *B(ARG(0));
        ARG(0) = c->r[16]; c->r[6] = 4;
        c->r[31] = b[2]; f_0886E3CC(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 194) + c->r[17];
        c->r[6] = *B(ARG(0) + 1);
        ARG(0) = *W(c->r[16] + 92);
        c->r[5] = c->r[6]; c->r[6] = 4;
        c->r[31] = b[3]; f_0886E3CC(c);
        ARG(0) = c->r[16]; c->r[5] = 0x2E;
        c->r[31] = b[4]; f_088616EC(c);
    } else {
        ARG(0) = c->r[16]; c->r[5] = 0x44;
        c->r[31] = b[5]; f_0886B144(c);
        *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
        *W(c->r[16] + 96) = 0xFFFE0000u;
        *W(c->r[16] + 100) = 0x44000;
        *W(c->r[16] + 104) = 0;
        *W(c->r[16] + 108) = 0xFFFFB800u;
        *B(c->r[16] + 73) = 1;
        ARG(0) = c->r[16]; c->r[5] = 0xD;
        c->r[31] = b[6]; f_088616EC(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): the thrown step with its table at 0x08A58184. */
SFA_FUNC(0890B3D0, thrown_step_8184) {
    static const uint32_t b[7] = { 0x0890B3F4u, 0x0890B430u, 0x0890B450u, 0x0890B470u, 0x0890B47Cu,
                                   0x0890B48Cu, 0x0890B4CCu };
    thrown_step_at(c, 0x08A58184u, b);
}

/* (fighter): the same with its table at 0x08AA2F54. */
SFA_FUNC(0895500C, thrown_step_2f54) {
    static const uint32_t b[7] = { 0x08955030u, 0x0895506Cu, 0x0895508Cu, 0x089550ACu, 0x089550B8u,
                                   0x089550C8u, 0x08955108u };
    thrown_step_at(c, 0x08AA2F54u, b);
}

/* (object): 0x08861848, then the bob counter +82 stepped (kept in 0..63) and a half of 0x08A66CA8 (at
 * +82 / 4, 16 on when a 0x08821368 roll is odd) / 256 added to +20; then the +83 timer run down, its end
 * setting the bit of +337 in +11 of 0x092E1228 (s0..s2 and ra kept at +20, 0x30 frame). */
SFA_FUNC(0891FFFC, bob_and_timer) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 20) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 24) = c->r[17];
    *W(c->r[29] + 28) = c->r[18];
    *W(c->r[29] + 32) = c->r[31];
    *W(c->r[29] + 16) = 0;
    c->r[31] = 0x0892001Cu; f_08861848(c);
    c->r[18] = c->r[16] + 0x52;
    *B(c->r[18]) = (uint8_t)((uint32_t)S8(c->r[18]) + 1);
    c->r[17] = 0;
    *B(c->r[18]) = (uint8_t)((uint32_t)S8(c->r[18]) & 0x3F);
    c->r[31] = 0x08920040u; f_08821368(c);
    if (c->r[2] & 1) c->r[17] = 0x10;
    ARG(0) = c->r[17] + (uint32_t)((int32_t)S8(c->r[18]) >> 2);
    ARG(0) = (uint32_t)S16(ARG(0) + ARG(0) + 0x08A66CA8u);
    *H(c->r[29] + 18) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)*W(c->r[29] + 16) >> 8);
    *W(c->r[16] + 20) += ARG(0);
    *W(c->r[29] + 16) = ARG(0);
    ARG(0) = c->r[18] + 1;
    if (S8(ARG(0)) != 0) {
        c->r[5] = (uint32_t)S8(ARG(0)) - 1;
        *B(ARG(0)) = (uint8_t)c->r[5];
        if ((int8_t)c->r[5] == 0) {
            c->r[5] = 0x092E1228u;
            ARG(0) = 1u << ((uint32_t)S8(c->r[16] + 337) & 31);
            *B(c->r[5] + 11) = (uint8_t)((uint32_t)S8(c->r[5] + 11) | ARG(0));
        }
    }
    c->r[16] = *W(c->r[29] + 20);
    c->r[17] = *W(c->r[29] + 24);
    c->r[18] = *W(c->r[29] + 28);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

/* (fighter): +656 cleared; a +123 hit clears itself and runs the +0x3A9 count down, step 0x3B when it
 * goes below 0; then the +83 timer run down: while it lasts and +11 is not +238 - 1 the x speed (+96) is
 * added, 0x08864D40, +78 flipped and added into +13, and 0x08861848; at its end (or at +11 = +238 - 1)
 * the next step at +7, 0x08864D40, the y half (+20) 0 and +22 from +132, +73 clear and step 0x3C. */
SFA_FUNC(0892328C, hit_then_slide_step) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 123);
    *B(ARG(0) + 656) = 0;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        *B(c->r[16] + 123) = 0;
        c->r[5] = c->r[16] + 0x3A0;
        ARG(0) = (uint32_t)S8(c->r[5] + 9);
        if ((int32_t)ARG(0) >= 0) {
            ARG(0) -= 1;
            *B(c->r[5] + 9) = (uint8_t)ARG(0);
            if ((int8_t)ARG(0) < 0) {
                ARG(0) = c->r[16]; c->r[5] = 0x3B;
                c->r[31] = 0x089232DCu; f_088616EC(c);
            }
        }
    }
    ARG(0) = c->r[16] + 0x53;
    c->r[5] = (uint32_t)S8(ARG(0)) - 1;
    *B(ARG(0)) = (uint8_t)c->r[5];
    int ended = (int8_t)c->r[5] < 0;
    if (!ended) {
        ARG(0) = (uint32_t)S8(c->r[16] + 238) - 1;
        c->r[5] = *B(c->r[16] + 11);
        ended = ARG(0) == c->r[5];
    }
    if (!ended) {
        c->r[6] = *W(c->r[16] + 96);
        c->r[5] = *W(c->r[16] + 16) + c->r[6];
        *W(c->r[16] + 16) = c->r[5];
        ARG(0) = c->r[16];
        c->r[31] = 0x0892332Cu; f_08864D40(c);
        c->r[5] = *B(c->r[16] + 13);
        *B(c->r[16] + 78) = (uint8_t)((uint32_t)S8(c->r[16] + 78) ^ 1);
        c->r[6] = (uint32_t)S8(c->r[16] + 78);
        c->r[5] += c->r[6];
        *B(c->r[16] + 13) = (uint8_t)c->r[5];
        ARG(0) = c->r[16];
        c->r[31] = 0x08923350u; f_08861848(c);
    } else {
        c->r[5] = *B(c->r[16] + 7) + 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        ARG(0) = c->r[16];
        c->r[31] = 0x08923370u; f_08864D40(c);
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        *H(c->r[16] + 20) = 0;
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        *B(c->r[16] + 73) = 0;
        ARG(0) = c->r[16]; c->r[5] = 0x3C;
        c->r[31] = 0x0892338Cu; f_088616EC(c);
    }
    frame_s0_out(c);
}

/* (object): unless paused (+37, +78 of 0x092E1228): 0x08874AA0 sets state 2 (+4..+7) when it hits,
 * otherwise a +22 under 40 is lifted to 40 with state 2; with +347 and a +77 landing (cleared) +18 from
 * +0x150 and +0x152 added to +22; then it moves (+16 by +96, +20 by +100, +100 by +108), 0x088768F0 and
 * 0x08821384; then always 0x08821424. */
SFA_FUNC(08939DE0, fall_to_floor_40) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = (uint32_t)S8(0x092E1228u + 37) | (uint32_t)S8(0x092E1228u + 78);
    if (ARG(0) == 0) {
        ARG(0) = c->r[16];
        c->r[31] = 0x08939E14u; f_08874AA0(c);
        int lift = c->r[2] != 0;
        if (!lift && (int32_t)S16(c->r[16] + 22) < 40) { *H(c->r[16] + 22) = 40; lift = 1; }
        if (lift) {
            *B(c->r[16] + 4) = 2;
            *B(c->r[16] + 5) = 0;
            *B(c->r[16] + 6) = 0;
            *B(c->r[16] + 7) = 0;
        }
        if (S8(c->r[16] + 347) != 0 && S8(c->r[16] + 77) != 0) {
            *B(c->r[16] + 77) = 0;
            *H(c->r[16] + 18) = (uint16_t)S16(c->r[16] + 0x150);
            *H(c->r[16] + 22) = (uint16_t)(S16(c->r[16] + 22) + S16(c->r[16] + 0x152));
        }
        c->r[5] = *W(c->r[16] + 100);
        *W(c->r[16] + 16) += *W(c->r[16] + 96);
        *W(c->r[16] + 20) += c->r[5];
        *W(c->r[16] + 100) = c->r[5] + *W(c->r[16] + 108);
        ARG(0) = c->r[16];
        c->r[31] = 0x08939EC8u; f_088768F0(c);
        ARG(0) = c->r[16];
        c->r[31] = 0x08939ED0u; f_08821384(c);
    }
    ARG(0) = c->r[16];
    c->r[31] = 0x08939ED8u; f_08821424(c);
    frame_s0_out(c);
}

void f_0886AE04(Cpu *c); void f_08821330(Cpu *c); void f_08822EAC(Cpu *c); void f_08863114(Cpu *c);
void f_0886CA2C(Cpu *c); void f_08861674(Cpu *c); void f_0881B7C8(Cpu *c); void f_0881AB28(Cpu *c);

/* (fighter): 0x0886AE04 with 0x46 (0x3B with +193); when it fails the next step at +7 and step 0x3A;
 * otherwise the facing +11 set (towards the 0x08821330 partner past 0xC0 with +373, else from the +362
 * pad bits 2 and 1), step 2 and, without +193, a 0x27 object (its +88 the fighter) with step 4 and 0x3E,
 * or with +193 step 0x3B. */
SFA_FUNC(0896F1D4, start_or_spawn_27) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = (uint32_t)S8(c->r[16] + 193);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = c->r[5] != 0 ? 0x3B : 0x46;
    ARG(0) = c->r[16];
    c->r[31] = 0x0896F200u; f_0886AE04(c);
    if (c->r[2] == 0) {
        c->r[5] = *B(c->r[16] + 7) + 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        ARG(0) = c->r[16]; c->r[5] = 0x3A;
        c->r[31] = 0x0896F2DCu; f_088616EC(c);
        frame_s0_out(c);
        return;
    }
    if (S8(c->r[16] + 373) != 0) {
        ARG(0) = c->r[16];
        c->r[31] = 0x0896F21Cu; f_08821330(c);
        ARG(0) = ((uint32_t)S16(c->r[2] + 18) + 0xC0) & 0xFFFF;
        c->r[5] = (uint32_t)S16(c->r[16] + 18) & 0xFFFF;
        *B(c->r[16] + 11) = (int32_t)ARG(0) < (int32_t)c->r[5] ? 1 : 0;
    } else {
        ARG(0) = *H(c->r[16] + 362);
        if (ARG(0) & 3) *B(c->r[16] + 11) = (ARG(0) & 2) ? 0 : 1;
    }
    c->r[5] = (uint32_t)S8(c->r[16] + 193);
    *B(c->r[16] + 7) = 2;
    if (c->r[5] != 0) {
        ARG(0) = c->r[16]; c->r[5] = 0x3B;
        c->r[31] = 0x0896F2C0u; f_088616EC(c);
    } else {
        ARG(0) = 0x27; c->r[5] = 0xB;
        c->r[31] = 0x0896F28Cu; f_08822EAC(c);
        if (c->r[2] != 0) *W(c->r[2] + 88) = c->r[16];
        *B(c->r[16] + 7) = 4;
        ARG(0) = c->r[16]; c->r[5] = 0x3E;
        c->r[31] = 0x0896F2ACu; f_088616EC(c);
    }
    frame_s0_out(c);
}

/* (object): five 0x27 objects of kind 3 (each with +88 the object, +123 from 0x08A8E458 by the owner's
 * (+88) +376, +78 copied, and the y and x speed halves (+98, +102) picked from the rows of 0x08A8E460 and
 * 0x08A8E488 by a 0x08821368 roll & 3, the row going down by 4 each time) (s0..s7 and ra kept at +16,
 * 0x40 frame). */
SFA_FUNC(08971C70, spawn_five_27) {
    c->r[29] -= 0x40;
    for (int k = 0; k < 8; k++) *W(c->r[29] + 16 + 4 * k) = c->r[16 + k];
    *W(c->r[29] + 48) = c->r[31];
    c->r[23] = *W(ARG(0) + 88);
    c->r[22] = 4;
    c->r[19] = 0x10;
    c->r[16] = ARG(0);
    c->r[20] = 0x08A8E458u;
    c->r[18] = 0x08A8E460u;
    c->r[17] = 0x08A8E488u;
    do {
        ARG(0) = 0x27; c->r[5] = 3;
        c->r[31] = 0x08971CCCu; f_08822EAC(c);
        c->r[21] = c->r[2];
        if (c->r[21] != 0) {
            ARG(0) = *B((uint32_t)S8(c->r[23] + 376) + c->r[20]);
            *W(c->r[21] + 88) = c->r[16];
            *B(c->r[21] + 123) = (uint8_t)ARG(0);
            ARG(0) = (uint32_t)S8(c->r[16] + 78);
            *B(c->r[21] + 78) = (uint8_t)ARG(0);
            c->r[31] = 0x08971CF8u; f_08821368(c);
            ARG(0) = (uint32_t)S16(((c->r[2] & 3) + c->r[19]) * 2 + c->r[18]);
            c->r[5] = c->r[21] + 0x60;
            *H(c->r[5] + 2) = (uint16_t)ARG(0);
            c->r[31] = 0x08971D18u; f_08821368(c);
            ARG(0) = (uint32_t)S16(((c->r[2] & 3) + c->r[19]) * 2 + c->r[17]);
            c->r[5] = c->r[21] + 0x64;
            *H(c->r[5] + 2) = (uint16_t)ARG(0);
        }
        c->r[22] -= 1;
        c->r[19] -= 4;
    } while ((int32_t)c->r[22] >= 0);
    for (int k = 0; k < 8; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 48);
    c->r[29] += 0x40;
}

/* (fighter): the next step at +7, +235 set and +11 from +697, 0x08863114; by +194: 1 is step 2 with
 * speeds (+96 0x40000 with +11 else -0x40000, +100 0x40000 or 0x50000 when +386 is -1, +108 -0x8000),
 * others step 4 with +123 clear and speeds (+100 0x30000, +108 -0x8000, +96/+104 0x60000/-0x6000 with
 * +11 else -0x38000/0x1800); then 0x0886CA2C (+194) and 0x08861674 (+194 + 12). */
SFA_FUNC(08972D2C, knock_step_by_194) {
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
    ARG(0) = c->r[16];
    c->r[31] = 0x08972D64u; f_08863114(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[5] = ARG(0);
    if (ARG(0) != 0) {
        c->r[6] = *B(c->r[16] + 11);
        c->r[5] = 0xFFFF8000u;
        if (ARG(0) == c->r[17]) {
            *B(c->r[16] + 7) = 2;
            c->r[7] = (uint32_t)S8(c->r[16] + 386) != 0xFFFFFFFFu ? 0x40000 : 0x50000;
            *W(c->r[16] + 108) = c->r[5];
            *W(c->r[16] + 100) = c->r[7];
            *W(c->r[16] + 96) = c->r[6] != 0 ? 0x40000 : 0xFFFC0000u;
        } else {
            *B(c->r[16] + 7) = 4;
            *B(c->r[16] + 123) = 0;
            *W(c->r[16] + 100) = 0x30000;
            *W(c->r[16] + 108) = c->r[5];
            if (c->r[6] != 0) {
                *W(c->r[16] + 96) = 0x60000;
                *W(c->r[16] + 104) = 0xFFFFA000u;
            } else {
                *W(c->r[16] + 96) = 0xFFFC8000u;
                *W(c->r[16] + 104) = 0x1800;
            }
        }
        c->r[5] = ARG(0);
    }
    ARG(0) = c->r[16];
    c->r[31] = 0x08972E04u; f_0886CA2C(c);
    c->r[5] = ((uint32_t)S8(c->r[16] + 194) + 12) & 0xFFFF;
    ARG(0) = c->r[16];
    c->r[31] = 0x08972E18u; f_08861674(c);
    tail_s0_s1(c);
}

/* (tail, a0 the step, s0 the player, s1 and s3 the two objects): s1 to state 8 and the step after a0;
 * s3 at step 0 to state 6 and step 1, otherwise (with 0x0951F950's +304) by the player's +308 row of
 * 0x08A07918 (+8): 2 is 0x0881B7C8 with +3 0xFF, others 0x0881AB28 with +3 0xDA (row 0) or 0xFF; then
 * s0..s4 and ra back from +16 and the 0x30 frame gone. */
SFA_FUNC(0881A510, pair_state_tail) {
    *W(c->r[17] + 60) = 8;
    *B(c->r[17] + 131) = 0;
    *B(c->r[17] + 7) = (uint8_t)(ARG(0) + 1);
    ARG(0) = *B(c->r[19] + 7);
    c->r[5] = 6;
    if (ARG(0) == 0) {
        *W(c->r[19] + 60) = c->r[5];
        *B(c->r[19] + 131) = 0;
        *B(c->r[19] + 7) = (uint8_t)(ARG(0) + 1);
    } else if (*B(0x0951F950u + 304) != 0) {
        ARG(0) = *W(c->r[16] + 308);
        c->r[5] = 0x08A07918u;
        if (ARG(0) == 2) {
            *B(c->r[19] + 3) = 0xFF;
            c->r[5] = *W(*W(c->r[16] + 308) * 12 + c->r[5] + 8);
            ARG(0) = c->r[19];
            c->r[31] = 0x0881A580u; f_0881B7C8(c);
        } else {
            *B(c->r[19] + 3) = ARG(0) == 0 ? 0xDA : 0xFF;
            c->r[16] = *W(*W(c->r[16] + 308) * 12 + c->r[5] + 8);
            ARG(0) = c->r[19]; c->r[5] = c->r[16];
            c->r[31] = 0x0881A5DCu; f_0881AB28(c);
        }
    }
    for (int k = 0; k < 5; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}

/* (tail, a0 the level, a2 the counts, a3 the state, t0 the bar, s0, s1, s3, s4 the fighters): the
 * 32-byte bar filled with 0x40, then the two counts at a2 by the level (doubled; from 0x08A0F9B8 with
 * +79, else capped at 7) as zeros and 0x20s from its start; then a 0x08821368 roll & 31 picks a byte at
 * s2 + 6 set into +499 of each fighter with +373; then s0..s4 and ra back from +0 and the 0x20 frame
 * gone. */
SFA_FUNC(088373F4, bar_fill_and_pick_tail) {
    c->r[5] = (uint32_t)S8(c->r[7] + 79);
    int held = c->r[5] != 0;
    c->r[5] = (int32_t)ARG(0) < 8;
    if (held) {
        ARG(0) = (uint32_t)S8(ARG(0) + 0x08A0F9B8u);
        c->r[5] = 0x08A0F9B8u;
    } else if (c->r[5] == 0) {
        ARG(0) = 7;
    }
    ARG(0) += ARG(0);
    c->r[6] += ARG(0);
    c->r[9] = c->r[8];
    ARG(0) = 0x40;
    for (c->r[5] = 0x20; c->r[5] != 0; c->r[5]--) { *B(c->r[9]) = (uint8_t)ARG(0); c->r[9] += 1; }
    c->r[7] = c->r[6] + 1;
    c->r[6] = (uint32_t)S8(c->r[6]);
    ARG(0) = c->r[6] - 1;
    if (c->r[6] != 0) {
        c->r[6] = 0;
        do { *B(c->r[8]) = 0; ARG(0) -= 1; c->r[8] += 1; } while ((int32_t)ARG(0) >= 0);
    }
    c->r[7] = (uint32_t)S8(c->r[7]);
    int n = c->r[7] != 0;
    c->r[7] -= 1;
    if (n) {
        ARG(0) = 0x20;
        do { *B(c->r[8]) = 0x20; c->r[7] -= 1; c->r[8] += 1; } while ((int32_t)c->r[7] >= 0);
    }
    c->r[31] = 0x08837490u; f_08821368(c);
    c->r[18] = (uint32_t)S8((c->r[2] & 0x1F) + c->r[18] + 6);
    c->r[7] = (uint32_t)S8(c->r[16] + 373);
    ARG(0) = (uint32_t)S8(c->r[17] + 373);
    c->r[5] = (uint32_t)S8(c->r[19] + 373);
    c->r[6] = (uint32_t)S8(c->r[20] + 373);
    if (c->r[7] != 0) *B(c->r[16] + 499) = (uint8_t)c->r[18];
    if (ARG(0) != 0) *B(c->r[17] + 499) = (uint8_t)c->r[18];
    if (c->r[5] != 0) *B(c->r[19] + 499) = (uint8_t)c->r[18];
    if (c->r[6] != 0) *B(c->r[20] + 499) = (uint8_t)c->r[18];
    for (int k = 0; k < 5; k++) c->r[16 + k] = *W(c->r[29] + 4 * k);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (object): the +82 timer run down; at 0 it restarts at 3 and the frame +114 steps (kept in 0..8) into
 * +13 (+6); then the offsets +18 and +22 (negated) from the frame's pair in the table of 0x08A126B0 by
 * 0x09517DD0, at the wave half of 0x09524A98 by 0x09524A90 (& 0x7F); then 0x088215C4. */
SFA_FUNC(08840C38, wave_offsets_step) {
    c->r[29] -= 0x20;
    c->r[9] = (uint32_t)S16(ARG(0) + 82);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[9] == 0) {
        *H(ARG(0) + 114) = (uint16_t)(S16(ARG(0) + 114) + 1);
        *H(ARG(0) + 82) = 3;
        if ((int32_t)S16(ARG(0) + 114) >= 9) *H(ARG(0) + 114) = 0;
        *B(ARG(0) + 13) = (uint8_t)(S16(ARG(0) + 114) + 6);
    } else {
        *H(ARG(0) + 82) = (uint16_t)(c->r[9] - 1);
    }
    c->r[5] = ((uint32_t)S16(*B(0x09524A90u) * 2 + 0x09524A98u) & 0x7F) << 1;
    c->r[8] = *W(((uint32_t)S8(0x09517DD0u) << 2) + 0x08A126B0u);
    c->r[6] = ARG(0);
    ARG(0) = c->r[8] + c->r[5] + c->r[5];
    *H(c->r[6] + 18) = (uint16_t)S16(ARG(0));
    *H(c->r[6] + 22) = (uint16_t)(0 - (uint32_t)S16(ARG(0) + 2));
    ARG(0) = c->r[6];
    c->r[31] = 0x08840D24u; f_088215C4(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

void f_089F3430(Cpu *c); void f_08862004(Cpu *c); void f_0886163C(Cpu *c); void f_0887C614(Cpu *c);
void f_0886D468(Cpu *c); void f_088370D8(Cpu *c); void f_0887D144(Cpu *c); void f_0886DDCC(Cpu *c);

/* a * b into lo/hi, the low word back. */
static uint32_t mul_lo(Cpu *c, uint32_t a, uint32_t b) {
    int64_t m = (int64_t)(int32_t)a * (int32_t)b;
    c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
    return c->lo;
}

/* The end of a layer follow: with no shake (+37, +52 of 0x092E1228) 0x088219B0; then 0x088214E8 (obj,
 * +96, as a half when asked) or 0x088215C4 when +96 is 0; then the caller's s0 and ra back. */
static void follow_end_at(Cpu *c, int half, const uint32_t *b) {
    ARG(0) = 0x092E1228u;
    c->r[5] = (uint32_t)S8(ARG(0) + 37);
    ARG(0) = c->r[5] | (uint32_t)S8(ARG(0) + 52);
    if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = b[0]; f_088219B0(c); }
    ARG(0) = *W(c->r[16] + 96);
    c->r[5] = half ? ARG(0) << 16 : ARG(0);
    if (ARG(0) != 0) {
        if (half) c->r[5] = (uint32_t)((int32_t)c->r[5] >> 16);
        ARG(0) = c->r[16]; c->r[31] = b[2]; f_088214E8(c);
    } else {
        ARG(0) = c->r[16]; c->r[31] = b[1]; f_088215C4(c);
    }
    frame_s0_out(c);
}

/* (tail, a0 the state, s0 the object): the layer follow (as 0x0884BFB0) scaled by the low seven bits of
 * +100 / 16, the up part kept whole while +100 is negative. */
SFA_FUNC(0884F484, follow_layer_7f_tail) {
    static const uint32_t b[3] = { 0x0884F544u, 0x0884F558u, 0x0884F56Cu };
    if (ARG(0) != 1) {
        c->r[5] = 1;
        ARG(0) = c->r[16]; c->r[31] = 0x0884F57Cu; f_08823220(c);
        frame_s0_out(c);
        return;
    }
    if (*B(c->r[16] + 14) == 0) {
        uint32_t l = 0x092E88A0u;
        c->r[7] = *W(c->r[16] + 100);
        c->r[5] = c->r[7] & 0x7F;
        c->r[6] = *W(l + 8) - *W(l + 32) + *W(0x092E5F78u + 112);
        ARG(0) = div16_t0(mul_lo(c, c->r[6], c->r[5]));
        c->r[6] = *W(l + 12) - *W(l + 36);
        if ((int32_t)c->r[7] >= 0) c->r[6] = div16_t0(mul_lo(c, c->r[6], c->r[5]));
        *W(c->r[16] + 16) = *W(c->r[16] + 104) + ARG(0);
        *W(c->r[16] + 20) = *W(c->r[16] + 108) + c->r[6];
    }
    follow_end_at(c, 1, b);
}

/* Four copies: (tail, a0 the state, s0 the object): the layer follow (as 0x0884F484) with the up part by
 * the whole +100 / 16 unless its bit 0x80 is set, and +96 passed whole or as a half. */
static void follow_layer_7f80_at(Cpu *c, int half, const uint32_t *b) {
    if (ARG(0) != 1) {
        c->r[5] = 1;
        ARG(0) = c->r[16]; c->r[31] = b[3]; f_08823220(c);
        frame_s0_out(c);
        return;
    }
    if (*B(c->r[16] + 14) == 0) {
        uint32_t l = 0x092E88A0u;
        c->r[6] = *W(c->r[16] + 100);
        c->r[8] = c->r[6] & 0x7F;
        c->r[5] = *W(l + 8) - *W(l + 32) + *W(0x092E5F78u + 112);
        ARG(0) = div16_t0(mul_lo(c, c->r[5], c->r[8]));
        c->r[7] = c->r[6] & 0x80;
        c->r[5] = *W(l + 12) - *W(l + 36);
        if (c->r[7] == 0) c->r[5] = div16_t0(mul_lo(c, c->r[5], c->r[6]));
        *W(c->r[16] + 16) = *W(c->r[16] + 104) + ARG(0);
        *W(c->r[16] + 20) = *W(c->r[16] + 108) + c->r[5];
    }
    follow_end_at(c, half, b);
}

/* (tail): the layer follow with +96 passed whole. */
SFA_FUNC(08854044, follow_layer_7f_80_tail) {
    static const uint32_t b[4] = { 0x08854108u, 0x0885411Cu, 0x0885412Cu, 0x0885413Cu };
    follow_layer_7f80_at(c, 0, b);
}

/* (object): the 32-byte bob table of 0x08A16004 copied to the stack; more than 48 across from the
 * layer 0x092E88A0's +18 (less 0xD0) it moves 0x28000 towards it; the +112 timer run down, at 0 the next
 * (+135, kept in 0..15) pair: +100 its first byte << 16 and +112 its second, with +100 added to +20 (s0
 * and ra kept at +48, 0x40 frame). */
SFA_FUNC(08852F40, bob_towards_layer) {
    c->r[29] -= 0x40;
    *W(c->r[29] + 48) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[29] + 0x10; c->r[5] = 0x08A16004u; c->r[6] = 0x20;
    *W(c->r[29] + 52) = c->r[31];
    c->r[31] = 0x08852F64u; f_089F3430(c);
    c->r[5] = (uint32_t)S16(c->r[16] + 18);
    ARG(0) = (uint32_t)S16(0x092E88A0u + 18);
    c->r[6] = ARG(0) - c->r[5] + 0xD0;
    c->r[7] = (uint32_t)S16(c->r[16] + 112);
    c->r[6] = ((int32_t)c->r[6] < 0 ? 0 - c->r[6] : c->r[6]) & 0xFFFF;
    ARG(0) += 0xC0;
    if ((int32_t)c->r[6] >= 49) {
        c->r[6] = (int32_t)c->r[5] < (int32_t)ARG(0);
        c->r[5] = 0x28000;
        ARG(0) = *W(c->r[16] + 16);
        ARG(0) = c->r[6] ? ARG(0) + c->r[5] : ARG(0) - c->r[5];
        *W(c->r[16] + 16) = ARG(0);
    }
    ARG(0) = c->r[7] - 1;
    if (c->r[7] != 0) {
        *H(c->r[16] + 112) = (uint16_t)ARG(0);
    } else {
        c->r[5] = (uint32_t)S8(c->r[16] + 135);
        ARG(0) = c->r[29] + c->r[5] + c->r[5];
        c->r[6] = (uint32_t)S8(ARG(0) + 16) << 16;
        ARG(0) = (uint32_t)S8(ARG(0) + 17);
        *W(c->r[16] + 100) = c->r[6];
        *H(c->r[16] + 112) = (uint16_t)ARG(0);
        c->r[5] += 1;
        ARG(0) = (int32_t)c->r[5] < 16 ? (uint32_t)(int32_t)(int8_t)c->r[5] : 0;
        *B(c->r[16] + 135) = (uint8_t)ARG(0);
        *W(c->r[16] + 20) = *W(c->r[16] + 20) + *W(c->r[16] + 100);
    }
    c->r[16] = *W(c->r[29] + 48);
    c->r[31] = *W(c->r[29] + 52);
    c->r[29] += 0x40;
}

/* (fighter): its 0x354-byte block (+337) at 0x09358528 copied from the +127 - 1 entry of 0x09519588,
 * +439 and +430 clear, +376 and +449 from the entry's +3, and +386 from its +2 (or -1 with +431 in mode 6
 * of 0x08E75910's +114, or 0x10 with 0x092E1228's +159 at 2); the entry kept at +144 of 0x08E75910. */
SFA_FUNC(088A2ED8, load_fighter_block) {
    c->r[10] = (uint32_t)S8(ARG(0) + 127) - 1;
    c->r[12] = mul_lo(c, (uint32_t)S8(ARG(0) + 337), 0x354) + 0x09358528u;
    c->r[9] = mul_lo(c, (uint32_t)(int32_t)(int16_t)c->r[10], 0x354) + 0x09519588u;
    for (uint32_t k = 0; k < 0x354; k += 4) *W(c->r[12] + k) = *W(c->r[9] + k);
    c->r[2] = 0; c->r[3] = 0x350;
    c->r[11] = c->r[9] + 0x350;
    c->r[8] = *W(c->r[11]);
    c->r[7] = (uint32_t)S8(c->r[9] + 3);
    *B(ARG(0) + 439) = 0;
    *B(ARG(0) + 376) = (uint8_t)c->r[7];
    *B(ARG(0) + 449) = (uint8_t)c->r[7];
    *B(ARG(0) + 430) = 0;
    c->r[6] = 0x08E75910u;
    c->r[8] = (uint32_t)S8(c->r[6] + 114);
    int special = c->r[8] == 6;
    if (!special && c->r[8] == 0x10) special = S8(0x092E1228u + 159) == 2;
    c->r[5] = (uint32_t)S8(ARG(0) + 431);
    if (special && c->r[5] != 0) c->r[5] = 0xFFFFFFFFu;
    else c->r[5] = (uint32_t)S8(c->r[9] + 2);
    *B(ARG(0) + 386) = (uint8_t)c->r[5];
    *B(c->r[6] + 144) = (uint8_t)c->r[10];
}

/* (fighter): the +82 timer run down, at its end the bounce speeds (+96 0x10000, +100 0x74000, +104
 * -0x280, +108 -0x5000, x ones flipped with +11), then 0x08861848; once it is out 0x08862004: a landing is
 * step 5 with +22 from +132, +73 clear, 0x0887C614 and step 0x24 (+78 at 1) or 0x25; otherwise with +75
 * negative +235 clear, the next step at +7 and 0x0886163C (0x21), else 0x08861848. */
SFA_FUNC(088F9A18, bounce_then_land) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S16(c->r[16] + 82);
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) != 0) {
        ARG(0) -= 1;
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
        if ((int16_t)ARG(0) == 0) {
            *W(c->r[16] + 100) = 0x74000;
            *W(c->r[16] + 108) = 0xFFFFB000u;
            *W(c->r[16] + 96) = 0x10000;
            *W(c->r[16] + 104) = 0xFFFFFD80u;
            if (*B(c->r[16] + 11) != 0) {
                *W(c->r[16] + 96) = 0 - *W(c->r[16] + 96);
                *W(c->r[16] + 104) = 0 - *W(c->r[16] + 104);
            }
        }
        ARG(0) = c->r[16];
        c->r[31] = 0x088F9A90u; f_08861848(c);
    } else {
        ARG(0) = c->r[16];
        c->r[31] = 0x088F9AA0u; f_08862004(c);
        if (c->r[2] != 0) {
            c->r[5] = (uint32_t)S16(c->r[16] + 132);
            *B(c->r[16] + 7) = 5;
            *H(c->r[16] + 22) = (uint16_t)c->r[5];
            *B(c->r[16] + 73) = 0;
            ARG(0) = c->r[16];
            c->r[31] = 0x088F9B00u; f_0887C614(c);
            c->r[5] = (uint32_t)S8(c->r[16] + 78) == 1 ? 0x24 : 0x25;
            ARG(0) = c->r[16];
            c->r[31] = 0x088F9B20u; f_088616EC(c);
        } else if (S8(c->r[16] + 75) >= 0) {
            ARG(0) = c->r[16];
            c->r[31] = 0x088F9AE0u; f_08861848(c);
        } else {
            *B(c->r[16] + 235) = 0;
            *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
            ARG(0) = c->r[16]; c->r[5] = 0x21;
            c->r[31] = 0x088F9AD0u; f_0886163C(c);
        }
    }
    frame_s0_out(c);
}

/* (fighter): on the first visit (+196) +196 set, +0x33C/+0x33D and +123 clear, 0x0886D468, 0x088370D8,
 * 0x0887D144 without +540 and step +194 + 0x20; on the second the +7 step of the +194 table (0, 1, 2 at
 * 0x08A64404, 0x08A64428, 0x08A6444C); then always 0x0886DDCC. */
SFA_FUNC(0891A260, three_tables_by_194) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 196);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = ARG(0);
    if (ARG(0) == 0) {
        *B(c->r[16] + 196) = 1;
        ARG(0) = c->r[16] + 0x334;
        *B(ARG(0) + 9) = 0;
        *B(ARG(0) + 8) = 0;
        *B(c->r[16] + 123) = 0;
        ARG(0) = c->r[16]; c->r[31] = 0x0891A29Cu; f_0886D468(c);
        ARG(0) = c->r[16]; c->r[31] = 0x0891A2A4u; f_088370D8(c);
        if (S8(c->r[16] + 540) == 0) { ARG(0) = c->r[16]; c->r[31] = 0x0891A2B8u; f_0887D144(c); }
        c->r[5] = ((uint32_t)S8(c->r[16] + 194) + 0x20) & 0xFFFF;
        ARG(0) = c->r[16];
        c->r[31] = 0x0891A2CCu; f_088616EC(c);
    } else if (ARG(0) == 1) {
        static const uint32_t tab[3] = { 0x08A64404u, 0x08A64428u, 0x08A6444Cu };
        static const uint32_t ra[3] = { 0x0891A30Cu, 0x0891A33Cu, 0x0891A36Cu };
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        if (c->r[5] < 3) {
            uint32_t k = c->r[5];
            ARG(0) = (uint32_t)*B(c->r[16] + 7) << 2;
            c->r[5] = *W(ARG(0) + tab[k]);
            ARG(0) = c->r[16];
            c->r[31] = ra[k]; rt_call_indirect(c, c->r[5]);
        } else {
            ARG(0) = 2;
        }
    }
    ARG(0) = c->r[16];
    c->r[31] = 0x0891A374u; f_0886DDCC(c);
    frame_s0_out(c);
}

void f_08971D6C(Cpu *c); void f_0882196C(Cpu *c); void f_08822F54(Cpu *c); void f_0886E294(Cpu *c);

/* (object): by its +5 step through the jump table at 0x08A01790: 0x088215C4; the rise (0x08971D6C, the
 * next step once it is coming down within 113 of the floor +132), 0x088219B0 and 0x088215C4; the +82 count
 * (0x08971D6C, the next step at 0 and 0x088215C4 on odd counts); or the end (+4 on, the owner's (+88) +228
 * cleared when it is this one). */
SFA_FUNC(08971AD4, rise_count_end_steps) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 5);
    *W(c->r[29] + 20) = c->r[31];
    c->r[6] = ARG(0) < 7u;
    c->r[5] = *W(c->r[16] + 88);
    if (c->r[6] != 0) {
        c->r[1] = *W(0x08A01790u + (ARG(0) << 2));
        switch (c->r[1]) {
        case 0x08971B0Cu:
            ARG(0) = c->r[16]; c->r[31] = 0x08971B14u; f_088215C4(c);
            break;
        case 0x08971B14u:
        case 0x08971B64u:
            break;
        case 0x08971B1Cu:
            ARG(0) = c->r[16]; c->r[31] = 0x08971B24u; f_08971D6C(c);
            if ((int32_t)*W(c->r[16] + 100) < 0
                && (int32_t)((uint32_t)S16(c->r[16] + 22) - (uint32_t)S16(c->r[16] + 132)) < 113)
                *B(c->r[16] + 5) = (uint8_t)(*B(c->r[16] + 5) + 1);
            ARG(0) = c->r[16]; c->r[31] = 0x08971B5Cu; f_088219B0(c);
            ARG(0) = c->r[16]; c->r[31] = 0x08971B64u; f_088215C4(c);
            break;
        case 0x08971B6Cu:
            ARG(0) = c->r[16]; c->r[31] = 0x08971B74u; f_08971D6C(c);
            ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
            *H(c->r[16] + 82) = (uint16_t)ARG(0);
            if ((int16_t)ARG(0) != 0) {
                if (S16(c->r[16] + 82) & 1) { ARG(0) = c->r[16]; c->r[31] = 0x08971BB4u; f_088215C4(c); }
            } else {
                *B(c->r[16] + 5) = (uint8_t)(*B(c->r[16] + 5) + 1);
            }
            break;
        case 0x08971BBCu:
            *B(c->r[16] + 4) = (uint8_t)(*B(c->r[16] + 4) + 1);
            if (*W(c->r[5] + 228) == c->r[16]) *W(c->r[5] + 228) = 0;
            break;
        default:
            rt_bad_jump(c, c->r[1], 0x08971B04u);
            return;
        }
    }
    frame_s0_out(c);
}

/* (fighter): the next step at +7, +235 set and +11 from +697, 0x08863114 and 0x0886CA2C (+194); at
 * +194 = 2 step 2 with +18 moved 12 the facing way; then 0x08861674 with +194 * 2, one on (with +373, or
 * +386 not 1) when the +194 half of 0x08A8FF98 is under +508, (with +386 at 1) when +290 bit 1 is clear. */
SFA_FUNC(089728F4, step_by_194_and_508) {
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
    ARG(0) = c->r[16]; c->r[31] = 0x0897292Cu; f_08863114(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; c->r[31] = 0x08972938u; f_0886CA2C(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    if (ARG(0) == 2) {
        *B(c->r[16] + 7) = 2;
        c->r[6] = (uint32_t)S16(c->r[16] + 18);
        c->r[7] = *B(c->r[16] + 11);
        c->r[5] = c->r[7] != 0 ? 0xC : 0xFFFFFFF4u;
        *H(c->r[16] + 18) = (uint16_t)(c->r[6] + c->r[5]);
    }
    c->r[5] = (ARG(0) << 1) & 0xFFFF;
    c->r[6] = (uint32_t)S8(c->r[16] + 373);
    int by_508 = c->r[6] != 0;
    if (!by_508) {
        c->r[6] = (uint32_t)S8(c->r[16] + 386);
        by_508 = c->r[6] != c->r[17];
    }
    c->r[6] = 0x08A90000u;
    if (by_508) {
        ARG(0) = (uint32_t)S16(ARG(0) + ARG(0) + 0x08A8FF98u);
        c->r[6] = (uint32_t)S16(c->r[16] + 508);
        if ((int32_t)ARG(0) < (int32_t)c->r[6]) c->r[5] = (c->r[5] + 1) & 0xFFFF;
        ARG(0) = c->r[16]; c->r[31] = 0x089729E4u; f_08861674(c);
    } else {
        if ((*H(c->r[16] + 290) & 1) == 0) c->r[5] = (c->r[5] + 1) & 0xFFFF;
        ARG(0) = c->r[16]; c->r[31] = 0x089729A8u; f_08861674(c);
    }
    tail_s0_s1(c);
}

/* (fighter): by its +6 phase: 0 faces +697 and starts step 0 (0x0886163C); 1 moves on unless +28 of
 * 0x092E1228 and 0x08861848; 2 sets 120 at +82 and starts 0x31 (0x28 with +0x33C, 0x29 with +76 of
 * 0x092E1228); 3 runs +82 down, its end setting the bit of +337 in +11 of 0x092E1228, and 0x08861848. */
SFA_FUNC(08983384, intro_phases) {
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
        c->r[31] = 0x089833B0u; f_0886163C(c);
    } else if (c->r[5] == 1) {
        c->r[7] = 2;
        c->r[6] = (uint32_t)S8(0x092E1228u + 28);
        c->r[5] += 1;
        if (c->r[6] == 0) *B(ARG(0) + 6) = (uint8_t)c->r[5];
        c->r[31] = 0x089833E4u; f_08861848(c);
    } else if (c->r[5] == 2) {
        c->r[7] = 3;
        *B(ARG(0) + 6) = 3;
        *H(ARG(0) + 82) = 0x78;
        c->r[6] = (uint32_t)S8(ARG(0) + 0x33C);
        c->r[5] = c->r[6] == 0 ? 0x31 : 0x28;
        c->r[6] = (uint32_t)S8(0x092E1228u + 76);
        if (c->r[6] != 0) c->r[5] = 0x29;
        c->r[31] = 0x08983438u; f_0886163C(c);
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
            c->r[31] = 0x0898348Cu; f_08861848(c);
        }
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (object, its +88 the owner): moves (+16 by +96, +20 by +100, +100 by +108); at or under the owner's
 * floor (+132) the next step at +5 on the floor, 0x0882196C with the second word of 0x08A92E1C and,
 * without +139 and outside modes 0xD and 0x13 of 0x08E75910's +114, a 0x12 object (0x08822F54) linked
 * both ways (+88, +92, +96 the owner's +0x33C, +86, +164; the object's +40); then 0x088219B0 and
 * 0x08821424. */
SFA_FUNC(0898873C, fall_and_spawn_12) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(ARG(0) + 88);
    *W(ARG(0) + 16) += *W(ARG(0) + 96);
    c->r[6] = *W(ARG(0) + 100);
    *W(ARG(0) + 20) += c->r[6];
    *W(ARG(0) + 100) = c->r[6] + *W(ARG(0) + 108);
    c->r[5] = (uint32_t)S16(c->r[17] + 132);
    c->r[6] = (uint32_t)S16(ARG(0) + 22);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 24) = c->r[31];
    if (!((int32_t)c->r[5] < (int32_t)c->r[6])) {
        *B(c->r[16] + 5) = (uint8_t)(*B(c->r[16] + 5) + 1);
        ARG(0) = (uint32_t)S16(c->r[17] + 132);
        *H(c->r[16] + 20) = 0;
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        c->r[5] = *W(0x08A92E1Cu + 4);
        ARG(0) = c->r[16]; c->r[31] = 0x089887C0u; f_0882196C(c);
        if (S8(c->r[16] + 139) == 0) {
            ARG(0) = (uint32_t)S8(0x08E75910u + 114);
            if (ARG(0) != 0xD && ARG(0) != 0x13) {
                ARG(0) = 0x12; c->r[5] = 0;
                c->r[31] = 0x089887F0u; f_08822F54(c);
                ARG(0) = c->r[2];
                if (ARG(0) != 0) {
                    *B(ARG(0) + 1) = 0;
                    *W(ARG(0) + 88) = c->r[16];
                    *W(ARG(0) + 92) = *W(c->r[16] + 88);
                    *W(ARG(0) + 96) = c->r[17] + 0x33C;
                    c->r[5] = *H(c->r[16] + 86);
                    *W(c->r[16] + 40) = ARG(0);
                    *H(ARG(0) + 86) = (uint16_t)c->r[5];
                    *W(ARG(0) + 164) = *W(c->r[16] + 164);
                }
            }
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08988834u; f_088219B0(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0898883Cu; f_08821424(c);
    tail_s0_s1(c);
}

/* Two copies: (fighter): the +82 wait run down; past it the next step at +7, +73 set, +237 clear and
 * 0x0886E294; then by +194 (or the 0x0886E294 pick with +81) +573 from the bytes at rows - 8, +82 from
 * rows - 4 and the speeds (+96, +104 turned for the facing, +100, +108) from the 16-byte +194 row. */
static void launch_row_at(Cpu *c, uint32_t rows, const uint32_t *b) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S16(ARG(0) + 82) - 1;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *H(ARG(0) + 82) = (uint16_t)c->r[5];
    *W(c->r[29] + 20) = c->r[31];
    if ((int16_t)c->r[5] < 0) {
        *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
        *B(c->r[16] + 73) = 1;
        *B(c->r[16] + 237) = 0;
        ARG(0) = c->r[16]; c->r[31] = b[0]; f_0886E294(c);
        c->r[6] = (uint32_t)S8(c->r[16] + 194);
        c->r[7] = (uint32_t)S8(c->r[16] + 81);
        ARG(0) = (c->r[6] << 4) + rows;
        c->r[5] = c->r[7] != 0 ? c->r[2] : c->r[6];
        *B(c->r[16] + 573) = (uint8_t)S8(c->r[5] + rows - 8);
        *H(c->r[16] + 82) = (uint16_t)S8(c->r[5] + rows - 4);
        if (*B(c->r[16] + 11) != 0) {
            *W(c->r[16] + 96) = *W(ARG(0));
            *W(c->r[16] + 104) = *W(ARG(0) + 4);
        } else {
            *W(c->r[16] + 96) = 0 - *W(ARG(0));
            *W(c->r[16] + 104) = 0 - *W(ARG(0) + 4);
        }
        *W(c->r[16] + 100) = *W(ARG(0) + 8);
        *W(c->r[16] + 108) = *W(ARG(0) + 12);
    }
    frame_s0_out(c);
}

/* (fighter): the launch with its rows at 0x08A96844. */
SFA_FUNC(08991964, launch_row_6844) {
    static const uint32_t b[1] = { 0x089919B0u };
    launch_row_at(c, 0x08A96844u, b);
}

/* (fighter): the same with its rows at 0x08A98A30. */
SFA_FUNC(08997AE8, launch_row_8a30) {
    static const uint32_t b[1] = { 0x08997B34u };
    launch_row_at(c, 0x08A98A30u, b);
}

void f_088D3EC0(Cpu *c); void f_088D35D0(Cpu *c); void f_088D36D0(Cpu *c); void f_088D2DBC(Cpu *c);
void f_088D3960(Cpu *c); void f_0886469C(Cpu *c); void f_088D34F4(Cpu *c); void f_0886A6D4(Cpu *c);
void f_0880AEA8(Cpu *c); void f_089DC074(Cpu *c); void f_089DA5DC(Cpu *c);

/* (fighter): 0x088D3EC0, 0x08862004 and 0x088D35D0; at 1 a landing (+73 clear, 0x088D36D0, 0x088D2DBC,
 * 0x088D3960 with 0, 0 and 0x0886469C); otherwise a +77 hit (cleared) moves +18 by 4, 8 or 12 (+194 0,
 * 1, 2) the facing way and, when 0x0886AE04 takes step +194 + 0x4D, the next step at +7, 0x088D34F4 (4),
 * step 0x16 and 0x0886DDCC. */
SFA_FUNC(089BABF0, land_or_shove_by_194) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089BAC08u; f_088D3EC0(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089BAC10u; f_08862004(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089BAC18u; f_088D35D0(c);
    c->r[17] = 1;
    if (c->r[2] == c->r[17]) {
        *B(c->r[16] + 73) = 0;
        ARG(0) = c->r[16]; c->r[31] = 0x089BAC44u; f_088D36D0(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089BAC4Cu; f_088D2DBC(c);
        ARG(0) = c->r[16]; c->r[5] = 0; c->r[6] = 0;
        c->r[31] = 0x089BAC5Cu; f_088D3960(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089BAC64u; f_0886469C(c);
        tail_s0_s1(c);
        return;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        c->r[6] = (uint32_t)S8(c->r[16] + 194);
        *B(c->r[16] + 77) = 0;
        ARG(0) = (uint32_t)S16(c->r[16] + 18);
        if ((int32_t)c->r[6] > 0) c->r[5] = c->r[6] == 1 ? 8 : c->r[6] == 2 ? 0xC : 0;
        else if (c->r[6] == 0) c->r[5] = 4;
        c->r[7] = *B(c->r[16] + 11);
        ARG(0) = c->r[7] == 0 ? ARG(0) - c->r[5] : ARG(0) + c->r[5];
        *H(c->r[16] + 18) = (uint16_t)ARG(0);
        c->r[5] = c->r[6] + 0x4D;
        ARG(0) = c->r[16]; c->r[31] = 0x089BACE0u; f_0886AE04(c);
        if (c->r[2] == c->r[17]) {
            c->r[5] = *B(c->r[16] + 7) + 1;
            *B(c->r[16] + 7) = (uint8_t)c->r[5];
            ARG(0) = c->r[16]; c->r[5] = 4;
            c->r[31] = 0x089BAD00u; f_088D34F4(c);
            ARG(0) = c->r[16]; c->r[5] = 0x16;
            c->r[31] = 0x089BAD0Cu; f_088616EC(c);
            ARG(0) = c->r[16]; c->r[31] = 0x089BAD14u; f_0886DDCC(c);
        }
    }
    tail_s0_s1(c);
}

/* (fighter): with +75 not negative just 0x08861848; else 0x0886A6D4 with 0x1F (0x20 with +193): when it
 * fails step 3 and 0x3D; otherwise the facing +11 set (towards the 0x08821330 partner past 0xC0 with +373,
 * else from the +362 pad bits) and the next step with 2, or with +193 step 4 with 120 at +240, +828 and
 * +832 clear, and step 0. */
SFA_FUNC(089C9BBC, start_or_hold_1f) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] >= 0) {
        c->r[31] = 0x089C9BDCu; f_08861848(c);
        frame_s0_out(c);
        return;
    }
    c->r[5] = S8(c->r[16] + 193) != 0 ? 0x20 : 0x1F;
    ARG(0) = c->r[16]; c->r[31] = 0x089C9C00u; f_0886A6D4(c);
    if (c->r[2] == 0) {
        *B(c->r[16] + 7) = 3;
        ARG(0) = c->r[16]; c->r[5] = 0x3D;
        c->r[31] = 0x089C9C18u; f_088616EC(c);
        frame_s0_out(c);
        return;
    }
    if (S8(c->r[16] + 373) != 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x089C9C34u; f_08821330(c);
        ARG(0) = (uint32_t)S16(c->r[2] + 18) + 0xC0;
        c->r[5] = (uint32_t)S16(c->r[16] + 18);
        *B(c->r[16] + 11) = (int32_t)ARG(0) < (int32_t)c->r[5] ? 1 : 0;
    } else {
        ARG(0) = *H(c->r[16] + 362);
        if (ARG(0) & 3) *B(c->r[16] + 11) = (ARG(0) & 2) ? 0 : 1;
    }
    c->r[5] = (uint32_t)S8(c->r[16] + 193);
    if (c->r[5] == 0) {
        c->r[5] = *B(c->r[16] + 7) + 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        ARG(0) = c->r[16]; c->r[5] = 2;
        c->r[31] = 0x089C9CA4u; f_088616EC(c);
    } else {
        *B(c->r[16] + 7) = 4;
        *H(c->r[16] + 240) = 0x78;
        *W(c->r[16] + 828) = 0;
        *W(c->r[16] + 832) = 0;
        ARG(0) = c->r[16]; c->r[5] = 0;
        c->r[31] = 0x089C9CCCu; f_088616EC(c);
    }
    frame_s0_out(c);
}

/* (object): with +76 the next step at +5 and a 0x4B object copied from it (facing, +116 + 2, look 7,
 * +9 set, +137 into +13, the place, no speeds, +118/+119, +73, +12, +86, +148 and +170 set) and kept at
 * +88, with +74 one less. */
SFA_FUNC(089D78EC, spawn_4b_copy) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 76);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        *B(c->r[16] + 5) = (uint8_t)(*B(c->r[16] + 5) + 1);
        ARG(0) = 0x4B; c->r[5] = 0;
        c->r[31] = 0x089D791Cu; f_08822EAC(c);
        uint32_t o = c->r[2], s = c->r[16];
        *B(o + 11) = *B(s + 11);
        *B(o + 116) = (uint8_t)(*B(s + 116) + 2);
        *H(o + 24) = 7;
        *B(o + 9) = 1;
        *B(o + 117) = 0;
        *B(o + 13) = (uint8_t)S8(s + 137);
        *H(o + 18) = (uint16_t)S16(s + 18);
        *W(o + 108) = 0;
        *H(o + 22) = (uint16_t)S16(s + 22);
        *W(o + 104) = 0;
        *W(o + 100) = 0;
        *W(o + 96) = 0;
        *H(o + 114) = 0;
        *H(o + 112) = 0;
        *B(o + 118) = *B(s + 118);
        *B(o + 120) = 0;
        *B(o + 119) = *B(s + 119);
        *B(o + 80) = 0;
        *B(o + 136) = 0;
        *B(o + 137) = 0;
        *B(o + 138) = 0;
        *B(o + 73) = (uint8_t)S8(s + 73);
        *B(o + 12) = (uint8_t)S8(s + 12);
        *H(o + 86) = *H(s + 86);
        *B(o + 170) = 1;
        *W(o + 148) = *W(s + 148);
        *W(o + 88) = 0;
        ARG(0) = (uint32_t)S8(s + 74);
        *W(s + 88) = o;
        ARG(0) -= 1;
        *B(s + 74) = (uint8_t)ARG(0);
        c->r[5] = 1; c->r[6] = 1;
    }
    frame_s0_out(c);
}

/* (object): set up on the first visit (+4: shown, look 7 at (0xC0, 0x38), +86 0x19, +148 3, +84 from
 * +312 of 0x09358BE0, then 0x0880AEA8 for 0x08AB6978); afterwards the three texts 0x08A018A0,
 * 0x08A018B8 and 0x08A018C8 by 0x0880A6CC and 0x088215C4 (s0 and ra kept at +32, 0x30 frame). */
SFA_FUNC(089D948C, title_texts_step) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 32) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 4);
    *W(c->r[29] + 36) = c->r[31];
    if (ARG(0) == 0) {
        *B(c->r[16] + 4) = 1;
        *B(c->r[16] + 1) = 1;
        *B(c->r[16] + 9) = 0;
        *H(c->r[16] + 24) = 7;
        *B(c->r[16] + 14) = 0;
        *B(c->r[16] + 11) = 0;
        *H(c->r[16] + 18) = 0xC0;
        *H(c->r[16] + 22) = 0x38;
        *B(c->r[16] + 12) = 1;
        *B(c->r[16] + 13) = 0;
        *H(c->r[16] + 86) = 0x19;
        *W(c->r[16] + 148) = 3;
        *H(c->r[16] + 84) = (uint16_t)*W(0x09358BE0u + 312);
        ARG(0) = 0; c->r[5] = 0x08AB6978u; c->r[6] = 0; c->r[7] = 0; c->r[8] = 1;
        c->r[31] = 0x089D9520u; f_0880AEA8(c);
    } else {
        ARG(0) = 0x08A018A0u; c->r[5] = 2; c->r[6] = 0x18; c->r[7] = 0x30; c->r[8] = 3;
        c->r[31] = 0x089D9544u; f_0880A6CC(c);
        ARG(0) = 0x08A018B8u; c->r[5] = 3; c->r[6] = 0x7C; c->r[7] = 0x8A; c->r[8] = 3;
        c->r[31] = 0x089D9560u; f_0880A6CC(c);
        ARG(0) = 0x08A018C8u; c->r[5] = 1; c->r[6] = 0x68; c->r[7] = 0xD0; c->r[8] = 4;
        c->r[31] = 0x089D957Cu; f_0880A6CC(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089D9584u; f_088215C4(c);
    }
    c->r[16] = *W(c->r[29] + 32);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}

/* (object, arg): the next step at +4, the speeds +96 and +100 times 256, +86 5 with +138, 0x089DC074
 * (+116), the place kept at +0x7C, the pushes +104/+108 from the +73 pair of 0x08AB6A68 (of 0x08AB6A88,
 * turned with +137, for look 0x14 without +138); then 0x089DA5DC (object, arg). */
SFA_FUNC(089DA3E0, start_push_by_73) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 4) + 1;
    c->r[7] = *W(ARG(0) + 96);
    c->r[8] = *W(ARG(0) + 100);
    *B(ARG(0) + 4) = (uint8_t)c->r[6];
    *W(ARG(0) + 96) = c->r[7] << 8;
    c->r[6] = c->r[8] << 8;
    c->r[7] = (uint32_t)S8(ARG(0) + 138);
    *W(c->r[29] + 20) = c->r[17];
    *W(ARG(0) + 100) = c->r[6];
    c->r[17] = ARG(0);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = c->r[5];
    if (c->r[7] != 0) *H(c->r[17] + 86) = 5;
    c->r[5] = *B(c->r[17] + 116);
    ARG(0) = c->r[17]; c->r[31] = 0x089DA438u; f_089DC074(c);
    *W(c->r[17] + 0x7C) = *W(c->r[17] + 16);
    *W(c->r[17] + 0x80) = *W(c->r[17] + 20);
    ARG(0) = (uint32_t)S8(c->r[17] + 73) << 2;
    c->r[5] = ARG(0) + 0x08AB6A68u;
    *W(c->r[17] + 104) = (uint32_t)S16(c->r[5]);
    *W(c->r[17] + 108) = (uint32_t)S16(c->r[5] + 2);
    if (*B(c->r[17] + 3) == 0x14 && S8(c->r[17] + 138) == 0) {
        ARG(0) += 0x08AB6A88u;
        *W(c->r[17] + 104) = (uint32_t)S16(ARG(0));
        *W(c->r[17] + 108) = (uint32_t)S16(ARG(0) + 2);
        if (S8(c->r[17] + 137) != 0) {
            *W(c->r[17] + 104) = 0 - *W(c->r[17] + 104);
            *W(c->r[17] + 108) = 0 - *W(c->r[17] + 108);
        }
    }
    ARG(0) = c->r[17]; c->r[5] = c->r[16];
    c->r[31] = 0x089DA4D0u; f_089DA5DC(c);
    tail_s0_s1(c);
}

/* (object): a 0x50 object of kind 0x12 copied from it (facing, +116, +24, +9, +13), placed at the
 * +82 half of 0x08AB6D20 plus a 0x08821368 roll & 31 across and 0x100 up, falling (+100 -0x60000 or
 * -0x40000 by a second roll), with +118, +136, +86 and +148 copied and +12 -1. */
SFA_FUNC(089DD860, spawn_50_spark) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = 0x50; c->r[5] = 0x12;
    c->r[31] = 0x089DD880u; f_08822EAC(c);
    c->r[17] = c->r[2];
    if (c->r[17] != 0) {
        *B(c->r[17] + 11) = *B(c->r[16] + 11);
        *B(c->r[17] + 116) = *B(c->r[16] + 116);
        *H(c->r[17] + 24) = *H(c->r[16] + 24);
        *B(c->r[17] + 9) = *B(c->r[16] + 9);
        ARG(0) = *B(c->r[16] + 13);
        *B(c->r[17] + 13) = (uint8_t)ARG(0);
        c->r[31] = 0x089DD8B8u; f_08821368(c);
        ARG(0) = (uint32_t)S16((uint32_t)S8(c->r[16] + 0x52) * 2 + 0x08AB6D20u);
        c->r[5] = c->r[2] & 0x1F;
        ARG(0) += c->r[5];
        c->r[6] = 0x100;
        *H(c->r[17] + 18) = (uint16_t)ARG(0);
        *H(c->r[17] + 22) = 0x100;
        *W(c->r[17] + 96) = 0;
        *W(c->r[17] + 100) = 0;
        *W(c->r[17] + 104) = 0;
        *W(c->r[17] + 108) = 0;
        c->r[31] = 0x089DD904u; f_08821368(c);
        *W(c->r[17] + 100) = (c->r[2] & 1) ? 0xFFFA0000u : 0xFFFC0000u;
        *B(c->r[17] + 118) = *B(c->r[16] + 118);
        *B(c->r[17] + 136) = (uint8_t)S8(c->r[16] + 136);
        c->r[5] = 0xFFFFFFFFu;
        *B(c->r[17] + 12) = 0xFF;
        *H(c->r[17] + 86) = *H(c->r[16] + 86);
        ARG(0) = *W(c->r[16] + 148);
        *W(c->r[17] + 148) = ARG(0);
    }
    tail_s0_s1(c);
}

void f_088576EC(Cpu *c); void f_08868208(Cpu *c); void f_088681F8(Cpu *c); void f_0886892C(Cpu *c);
void f_08868100(Cpu *c);

/* (tail): the layer follow with +96 passed as a half. */
SFA_FUNC(0884B0B8, follow_layer_7f_80_half_tail) {
    static const uint32_t b[4] = { 0x0884B17Cu, 0x0884B190u, 0x0884B1A4u, 0x0884B1B4u };
    follow_layer_7f80_at(c, 1, b);
}

/* (tail): the same as 0x0884B0B8. */
SFA_FUNC(0884DA14, follow_layer_7f_80_half_tail_b) {
    static const uint32_t b[4] = { 0x0884DAD8u, 0x0884DAECu, 0x0884DB00u, 0x0884DB10u };
    follow_layer_7f80_at(c, 1, b);
}

/* (tail): the same as 0x0884B0B8. */
SFA_FUNC(0884ECF8, follow_layer_7f_80_half_tail_c) {
    static const uint32_t b[4] = { 0x0884EDBCu, 0x0884EDD0u, 0x0884EDE4u, 0x0884EDF4u };
    follow_layer_7f80_at(c, 1, b);
}

/* (object): set up the score readout (+82 23, look 7 at (0xF6, 0x78), 0x0882196C with +36 of
 * 0x08A16B0C), then the digits of 0x095179D8 (three by 10 and its half by 1000) written by 0x088576EC
 * from the +28 entry's 6-byte row of 0x08A166D8, the last one's flag (0x8000 at -2) set. */
SFA_FUNC(088566E0, score_readout_setup) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *B(c->r[16] + 4) = (uint8_t)(*B(c->r[16] + 4) + 1);
    *H(c->r[16] + 82) = 0x17;
    *B(c->r[16] + 78) = 3;
    *B(c->r[16] + 9) = 4;
    *B(c->r[16] + 14) = 0;
    *H(c->r[16] + 86) = 6;
    *W(c->r[16] + 164) = 1;
    *W(c->r[16] + 148) = 1;
    *B(c->r[16] + 13) = 0;
    *B(c->r[16] + 12) = 0;
    *H(c->r[16] + 24) = 7;
    *H(c->r[16] + 18) = 0xF6;
    *H(c->r[16] + 22) = 0x78;
    c->r[5] = *W(0x08A16B0Cu + 36);
    c->r[6] = 0x09510000u;
    ARG(0) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = 0x095179D8u;
    c->r[31] = 0x08856770u; f_0882196C(c);
    ARG(0) = *H(*W(c->r[16] + 28) + 4);
    ARG(0) = ARG(0) * 6 + 0x08A166D8u;
    c->r[5] = *B(c->r[17]); c->r[6] = 0xA;
    c->r[31] = 0x0885679Cu; f_088576EC(c);
    c->r[5] = *B(c->r[17] + 1); ARG(0) = c->r[2]; c->r[6] = 0xA;
    c->r[31] = 0x088567ACu; f_088576EC(c);
    c->r[5] = *B(c->r[17] + 2); ARG(0) = c->r[2]; c->r[6] = 0xA;
    c->r[31] = 0x088567BCu; f_088576EC(c);
    c->r[5] = *H(c->r[17] + 4); ARG(0) = c->r[2]; c->r[6] = 0x3E8;
    c->r[31] = 0x088567CCu; f_088576EC(c);
    ARG(0) = *H(c->r[2] - 2) | 0x8000;
    *H(c->r[2] - 2) = (uint16_t)ARG(0);
    tail_s0_s1(c);
}

/* (player, menu): the menu's +4 wait run down (0x088681F8 at its end); with no pad direction (+362 &
 * 15) 0x08868208; otherwise 0x0886892C (player, direction, the next or last (+3 at 1) of the four halves
 * of 0x08A1B674 by +1) and, when it takes, +0 on and 0x08868100, else 0x08868208. */
SFA_FUNC(08868E74, menu_wait_or_move) {
    c->r[29] -= 0x20;
    c->r[6] = *B(c->r[5] + 4);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = ARG(0);
    ARG(0) = c->r[6] - 1;
    *B(c->r[5] + 4) = (uint8_t)ARG(0);
    ARG(0) &= 0xFF;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = c->r[5];
    if (ARG(0) == 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x08868F08u; f_088681F8(c);
        tail_s0_s1(c);
        return;
    }
    c->r[6] = *H(c->r[17] + 362) & 0xF;
    ARG(0) = c->r[6];
    if (ARG(0) == 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x08868EECu; f_08868208(c);
        tail_s0_s1(c);
        return;
    }
    c->r[7] = *B(c->r[16] + 3);
    c->r[8] = 1;
    c->r[5] = *B(c->r[16] + 1);
    c->r[5] = (c->r[7] == c->r[8] ? c->r[5] + 1 : c->r[5] - 1) & 3;
    c->r[5] += c->r[5];
    ARG(0) = *H(c->r[5] + 0x08A1B674u);
    c->r[5] = c->r[6];
    c->r[6] = ARG(0);
    ARG(0) = c->r[17]; c->r[31] = 0x08868F40u; f_0886892C(c);
    if (c->r[2] != 0) {
        c->r[5] = *B(c->r[16]) + 1;
        *B(c->r[16]) = (uint8_t)c->r[5];
        ARG(0) = c->r[17]; c->r[5] = c->r[16];
        c->r[31] = 0x08868F78u; f_08868100(c);
    } else {
        ARG(0) = c->r[16]; c->r[31] = 0x08868F50u; f_08868208(c);
    }
    tail_s0_s1(c);
}

/* Two copies: (object): set up the cursor marker by its look +3 (3: 0xB8 at (0xA0, 0xD0); 4: 0xB9 at (0xA0, 0x40);
 * the given look: 0xB7 at (2, 0xCC); others 0xB7 at (0x174, 0xCC) facing left), +86 0x12, +148 3, then 0x0880AEA8
 * with +72 of 0x092D9E00 (0x30 frame). */
static void cursor_marker_at(Cpu *c, uint32_t left_look, uint32_t ra) {
    c->r[29] -= 0x30;
    c->r[5] = *B(ARG(0) + 4) + 1;
    *H(ARG(0) + 38) = 0;
    *B(ARG(0) + 4) = (uint8_t)c->r[5];
    *B(ARG(0) + 15) = 0;
    *B(ARG(0) + 14) = 0;
    *B(ARG(0) + 9) = 0;
    *B(ARG(0) + 12) = 0xFF;
    c->r[7] = 1;
    *B(ARG(0) + 13) = 1;
    *H(ARG(0) + 24) = 7;
    c->r[6] = *B(ARG(0) + 3);
    c->r[5] = 3;
    *W(c->r[29] + 32) = c->r[31];
    *B(ARG(0) + 11) = 0;
    if (c->r[6] == 3) {
        *H(ARG(0) + 84) = 0xB8; *H(ARG(0) + 18) = 0xA0; *H(ARG(0) + 22) = 0xD0;
    } else if (c->r[6] == 4) {
        *H(ARG(0) + 84) = 0xB9; *H(ARG(0) + 18) = 0xA0; *H(ARG(0) + 22) = 0x40;
    } else if (c->r[6] == left_look) {
        *H(ARG(0) + 84) = 0xB7; *H(ARG(0) + 22) = 0xCC; *H(ARG(0) + 18) = 2;
    } else {
        *H(ARG(0) + 84) = 0xB7; *H(ARG(0) + 22) = 0xCC; *H(ARG(0) + 18) = 0x174;
        *B(ARG(0) + 11) = (uint8_t)c->r[7];
    }
    *H(ARG(0) + 86) = 0x12;
    *W(ARG(0) + 148) = c->r[5];
    *W(ARG(0) + 164) = 0;
    c->r[5] = *W(0x092D9E00u + 72);
    ARG(0) = 0; c->r[6] = 0; c->r[7] = 0; c->r[8] = 0x10;
    c->r[31] = ra; f_0880AEA8(c);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

/* (object): the cursor marker, at the left edge for look 0x15. */
SFA_FUNC(088C062C, cursor_marker_setup_15) {
    cursor_marker_at(c, 0x15, 0x088C0724u);
}

void f_08822D2C(Cpu *c); void f_089291EC(Cpu *c); void f_0886EB48(Cpu *c);

/* (object): the same at the left edge for look 0x19. */
SFA_FUNC(088C38EC, cursor_marker_setup_19) {
    cursor_marker_at(c, 0x19, 0x088C39E4u);
}

/* (fighter): 0x08861848; at a +77 of 2 (cleared) the next step at +7 and a 0x08822D2C child of kind 0xB
 * copied from it (+122, +121, +81, +194 + 6 into +346, +255 3, +347 1, +14, +337 into +86, +164, the
 * facing, +12, +13, +38, the place, +139 clear) linked both ways (+88, +228), +536 on and 0x089291EC
 * (fighter, child, 1). */
SFA_FUNC(08927A44, spawn_child_on_77) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08927A58u; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    c->r[5] = 2;
    if (ARG(0) == c->r[5]) {
        *B(c->r[16] + 77) = 0;
        *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
        ARG(0) = c->r[16]; c->r[5] = 0xB; c->r[6] = 0;
        c->r[31] = 0x08927A88u; f_08822D2C(c);
        ARG(0) = c->r[2];
        c->r[5] = ARG(0);
        if (ARG(0) != 0) {
            uint32_t o = c->r[5], s = c->r[16];
            *B(o + 122) = (uint8_t)S8(s + 122);
            *B(o + 121) = (uint8_t)S8(s + 121);
            *B(o + 81) = (uint8_t)S8(s + 81);
            *B(o + 346) = (uint8_t)((uint32_t)S8(s + 194) + 6);
            *B(o + 255) = 3;
            *B(o + 347) = 1;
            *B(o + 14) = *B(s + 14);
            *H(o + 86) = (uint16_t)S8(s + 337);
            *W(o + 164) = *W(s + 164);
            *B(o + 11) = *B(s + 11);
            *B(o + 12) = (uint8_t)S8(s + 12);
            *B(o + 13) = *B(s + 13);
            *H(o + 38) = (uint16_t)S16(s + 38);
            *H(o + 18) = (uint16_t)S16(s + 18);
            *B(o + 139) = 0;
            *H(o + 22) = (uint16_t)S16(s + 22);
            *W(o + 88) = s;
            *W(s + 228) = o;
            *B(s + 536) = (uint8_t)(*B(s + 536) + 1);
            c->r[7] = 1;
            ARG(0) = s; c->r[6] = 1;
            c->r[31] = 0x08927B3Cu; f_089291EC(c);
        }
    }
    frame_s0_out(c);
}

/* (fighter): +171 clear, +12 -1, the 39-word table of 0x08A7E65C copied to its +416 block,
 * 0x0886EB48 (0x12, 0x08A7E6F8), +86 from +337 and +164 1; then two 0x08822F54 kind 4 children (0 kept
 * at +44, 1 at +40), each with +88 the fighter, +86, +164 and its step +7 from +338. */
SFA_FUNC(0894E8BC, setup_two_kind4) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *B(c->r[16] + 171) = 0;
    *B(c->r[16] + 12) = 0xFF;
    ARG(0) = *W(c->r[16] + 416);
    c->r[5] = 0x08A7E65Cu;
    *W(c->r[29] + 20) = c->r[31];
    for (c->r[6] = 0; c->r[6] < 0x27; c->r[6]++) {
        c->r[7] = *W(c->r[5]);
        *W(ARG(0)) = c->r[7];
        c->r[5] += 4;
        ARG(0) += 4;
    }
    ARG(0) = c->r[16]; c->r[5] = 0x12; c->r[6] = 0x08A7E6F8u;
    c->r[31] = 0x0894E91Cu; f_0886EB48(c);
    *H(c->r[16] + 86) = (uint16_t)S8(c->r[16] + 337);
    *W(c->r[16] + 164) = 1;
    ARG(0) = 4; c->r[5] = 0;
    c->r[31] = 0x0894E940u; f_08822F54(c);
    ARG(0) = c->r[2];
    c->r[5] = ARG(0);
    if (ARG(0) != 0) {
        *W(c->r[5] + 88) = c->r[16];
        *H(c->r[5] + 86) = (uint16_t)S8(c->r[16] + 337);
        *W(c->r[5] + 164) = *W(c->r[16] + 164);
        c->r[6] = (uint32_t)S8(c->r[16] + 338);
        *W(c->r[16] + 44) = c->r[5];
        *B(c->r[5] + 7) = (uint8_t)c->r[6];
        ARG(0) = 4; c->r[5] = 1;
        c->r[31] = 0x0894E980u; f_08822F54(c);
        ARG(0) = c->r[2];
        if (ARG(0) != 0) {
            *W(ARG(0) + 88) = c->r[16];
            *H(ARG(0) + 86) = (uint16_t)S8(c->r[16] + 337);
            *W(ARG(0) + 164) = *W(c->r[16] + 164);
            c->r[5] = (uint32_t)S8(c->r[16] + 338);
            *W(c->r[16] + 40) = ARG(0);
            *B(ARG(0) + 7) = (uint8_t)c->r[5];
        }
    }
    frame_s0_out(c);
}

/* (object): by its +6 phase, each start set by 0x0882196C from the words of 0x08A8E920: 0 starts +196;
 * 1 waits for +75 bit 0x80, then 120 at +82 and +208; 2 runs +82 down, then +200; 3 waits for bit 0x80
 * again, then back to phase 0 and +5 with 300 at +82 and +192; while waiting 0x088219B0. */
SFA_FUNC(08979670, four_phase_anim) {
    const uint32_t t = 0x08A8E920u;
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 6);
    *W(c->r[29] + 16) = c->r[31];
    c->r[6] = 1;
    if (c->r[5] == 0) {
        *B(ARG(0) + 6) = 1;
        c->r[5] = *W(t + 196);
        c->r[31] = 0x0897969Cu; f_0882196C(c);
    } else if (c->r[5] == 1) {
        c->r[6] = (uint32_t)S8(ARG(0) + 75) & 0x80;
        c->r[5] = 2;
        if (c->r[6] != 0) {
            *B(ARG(0) + 6) = 2;
            c->r[6] = 0x78;
            *H(ARG(0) + 82) = 0x78;
            c->r[5] = *W(t + 208);
            c->r[31] = 0x089796F0u; f_0882196C(c);
        } else {
            c->r[31] = 0x089796C8u; f_088219B0(c);
        }
    } else if (c->r[5] == 2) {
        c->r[6] = (uint32_t)S16(ARG(0) + 82) - 1;
        *H(ARG(0) + 82) = (uint16_t)c->r[6];
        c->r[5] = 3;
        if ((int16_t)c->r[6] == 0) {
            *B(ARG(0) + 6) = 3;
            c->r[5] = *W(t + 200);
            c->r[31] = 0x08979748u; f_0882196C(c);
        } else {
            c->r[31] = 0x08979728u; f_088219B0(c);
        }
    } else {
        c->r[6] = 2;
        c->r[5] = (uint32_t)S8(ARG(0) + 75) & 0x80;
        if (c->r[5] != 0) {
            *B(ARG(0) + 6) = 0;
            *B(ARG(0) + 5) = 0;
            *H(ARG(0) + 82) = 0x12C;
            c->r[5] = *W(t + 192);
            c->r[31] = 0x08979790u; f_0882196C(c);
        } else {
            c->r[31] = 0x08979768u; f_088219B0(c);
        }
    }
    frame_out(c);
}
