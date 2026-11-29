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

void f_0891B994(Cpu *c); void f_0891DD70(Cpu *c); void f_0886C2B4(Cpu *c); void f_0886BF84(Cpu *c);
void f_0886DBE8(Cpu *c); void f_08861848(Cpu *c); void f_088616EC(Cpu *c); void f_0886163C(Cpu *c);
void f_0886B144(Cpu *c); void f_0886DDCC(Cpu *c);

/* (obj): 0x0886E3CC (its owner (+88), 0xA, 0xA); for kind 5 (+3) a new object 0x08822EAC (0x15, 0xC) set
 * to 1, 0, 0x15, 0xC (+0..+3) owned by the owner with its +337 (+86) and +164; then +4 cleared, +10 the
 * byte for its kind's low five bits at 0x08A5B130 and kind 0xB (s0, s1 kept, 0x20 frame). */
SFA_FUNC(0891397C, by_kind_spawn_15_to_kind_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(c->r[16] + 88);
    c->r[5] = 0xA;
    ARG(0) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[6] = 0xA; c->r[31] = 0x089139A4u; f_0886E3CC(c);
    ARG(0) = *B(c->r[16] + 3);
    c->r[5] = 5;
    int five = ARG(0) == c->r[5];
    ARG(0) = 0x15;
    if (five) {
        c->r[5] = 0xC; c->r[31] = 0x089139BCu; f_08822EAC(c);
        ARG(0) = c->r[2];
        c->r[5] = 1;
        if (ARG(0) != 0) {
            *B(ARG(0)) = 1;
            c->r[5] = 0x15;
            *B(ARG(0) + 1) = 0;
            c->r[6] = 0xC;
            *B(ARG(0) + 2) = 0x15;
            *B(ARG(0) + 3) = 0xC;
            *W(ARG(0) + 88) = c->r[17];
            c->r[5] = (uint32_t)S8(c->r[17] + 337);
            *H(ARG(0) + 86) = (uint16_t)c->r[5];
            c->r[5] = *W(c->r[17] + 164);
            *W(ARG(0) + 164) = c->r[5];
        }
    }
    ARG(0) = *B(c->r[16] + 3);
    c->r[5] = 0x08A5B130u;
    ARG(0) &= 0x1F;
    *B(c->r[16] + 4) = 0;
    ARG(0) = (uint32_t)S8(ARG(0) + c->r[5]);
    c->r[5] = 0xB;
    *B(c->r[16] + 10) = (uint8_t)ARG(0);
    *B(c->r[16] + 3) = 0xB;
    tail_s0_s1(c);
}

/* (fighter): 0x08861848 while the round's bytes at 0x092E124C or 0x092E1244 are set; else +6 one up,
 * +82 = 0x3C, +78 a level (6 with the round's byte at 0x092E126E set, else +692 less one, or with +692
 * clear by its +112: below 28, 56, 84, 112 as 0..3, 0x90 as 4, else 5) and 0x0886163C (fighter, the byte
 * for it at 0x08A642F8) (0x20 frame). */
SFA_FUNC(08918348, step_by_level_42f8_163c) {
    c->r[29] -= 0x20;
    c->r[5] = 0x092E1228u;
    c->r[6] = (uint32_t)S8(c->r[5] + 36);
    *W(c->r[29] + 16) = c->r[31];
    int busy = c->r[6] != 0;
    if (!busy) {
        c->r[6] = (uint32_t)S8(c->r[5] + 28);
        busy = c->r[6] != 0;
    }
    if (busy) { c->r[31] = 0x08918410u; f_08861848(c); frame_out(c); return; }
    c->r[6] = *B(ARG(0) + 6) + 1u;
    c->r[7] = 0x3C;
    *B(ARG(0) + 6) = (uint8_t)c->r[6];
    *H(ARG(0) + 82) = 0x3C;
    c->r[6] = (uint32_t)S8(c->r[5] + 70);
    int fixed = c->r[6] != 0;
    c->r[5] = 6;
    if (!fixed) {
        c->r[5] = (uint32_t)S8(ARG(0) + 692) - 1;
        int set = (int32_t)c->r[5] >= 0;
        c->r[6] = 0x08A60000u;
        if (!set) {
            static const int32_t lim[4] = { 28, 56, 84, 112 };
            c->r[6] = (uint32_t)S16(ARG(0) + 112);
            int found = 0;
            for (uint32_t k = 0; k < 4 && !found; k++) {
                c->r[7] = (int32_t)c->r[6] < lim[k];
                if (c->r[7] != 0) { c->r[5] = k; found = 1; }
            }
            if (!found) {
                c->r[7] = 0x90;
                c->r[5] = c->r[6] == c->r[7] ? 4 : 5;
            }
        }
    }
    c->r[6] = 0x08A60000u;
    *B(ARG(0) + 78) = (uint8_t)c->r[5];
    c->r[6] = 0x08A642F8u;
    c->r[5] += c->r[6];
    c->r[5] = *B(c->r[5]); c->r[31] = 0x089183FCu; f_0886163C(c);
    frame_out(c);
}

/* (fighter): 0x0891B994 and 0x0891DD70; while its +77 is clear 0x08861848; then +77 cleared, +7 one up,
 * +78 cleared (-1 when its opponent's (+92) +112 is negative), the opponent's +568 and +698 = 1, 0x0886B144
 * (fighter, +194 + 0x3B) and its speeds set (+96 0x20000, +100 0x40000, +104 0, +108 -0x4000, +96 and +104
 * turned the other way facing left) (s0 kept, 0x20 frame). */
SFA_FUNC(0891AC18, b994_dd70_by_77_b144_3b_leap) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); c->r[31] = 0x0891AC2Cu; f_0891B994(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0891AC34u; f_0891DD70(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = 0x0891AC48u; f_08861848(c); frame_s0_out(c); return; }
    ARG(0) = *B(c->r[16] + 7);
    *B(c->r[16] + 77) = 0;
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = *W(c->r[16] + 92);
    *B(c->r[16] + 78) = 0;
    c->r[5] = 1;
    *B(ARG(0) + 568) = 1;
    c->r[6] = (uint32_t)S16(ARG(0) + 112);
    *B(ARG(0) + 698) = 1;
    if ((int32_t)c->r[6] < 0) {
        ARG(0) = 0xFFFFFFFFu;
        *B(c->r[16] + 78) = 0xFF;
    }
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16];
    c->r[5] += 0x3B; c->r[31] = 0x0891AC90u; f_0886B144(c);
    *W(c->r[16] + 96) = 0x20000;
    *W(c->r[16] + 100) = 0x40000;
    *W(c->r[16] + 104) = 0;
    ARG(0) = 0xFFFFC000u;
    c->r[5] = *B(c->r[16] + 11);
    *W(c->r[16] + 108) = 0xFFFFC000u;
    if (c->r[5] == 0) {
        ARG(0) = *W(c->r[16] + 96);
        c->r[5] = *W(c->r[16] + 104);
        ARG(0) = 0 - ARG(0);
        *W(c->r[16] + 96) = ARG(0);
        ARG(0) = 0 - c->r[5];
        *W(c->r[16] + 104) = ARG(0);
    }
    frame_s0_out(c);
}

/* (fighter): at +77 = 1, a new object 0x08822EAC (0x3B, 2) with +9 = 3, owned by it (+88) and its
 * opponent (+92), its facing (+11), 0x33 ahead of it and 0x3B above its floor (+132), its +337 (+86) and
 * +164; then +77 cleared and +7 one up (s0 kept, 0x20 frame). */
SFA_FUNC(08934020, by_77_spawn_3b_2_ahead) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    c->r[6] = 1;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != c->r[6]) { frame_s0_out(c); return; }
    ARG(0) = 0x3B;
    c->r[5] = 2; c->r[31] = 0x08934048u; f_08822EAC(c);
    c->r[5] = c->r[2];
    ARG(0) = 3;
    if (c->r[5] == 0) { frame_s0_out(c); return; }
    *B(c->r[5] + 9) = 3;
    *W(c->r[5] + 88) = c->r[16];
    ARG(0) = *W(c->r[16] + 92);
    *W(c->r[5] + 92) = ARG(0);
    ARG(0) = *B(c->r[16] + 11);
    *B(c->r[5] + 11) = (uint8_t)ARG(0);
    c->r[6] = *B(c->r[16] + 11);
    ARG(0) = (uint32_t)S16(c->r[16] + 18);
    ARG(0) += c->r[6] != 0 ? 0x33u : 0xFFFFFFCDu;
    *H(c->r[5] + 18) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)S16(c->r[16] + 132) + 0x3B;
    *H(c->r[5] + 22) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 337);
    *H(c->r[5] + 86) = (uint16_t)ARG(0);
    ARG(0) = *W(c->r[16] + 164);
    *W(c->r[5] + 164) = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    *B(c->r[16] + 77) = 0;
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    frame_s0_out(c);
}

/* (fighter): 0x08861848; when its +77 is set, +77 cleared and +82 one down: below zero +7 one up and
 * 0x088616EC (fighter, 0x22), else 0x0886E3CC (its opponent (+92), 9, 8) and (fighter, 9, 0xC) and
 * 0x0886B68C (fighter, the byte at 0x08A7452C for +194 + +82); then 0x0886DDCC (s0, s1 kept, 0x20 frame). */
SFA_FUNC(0893F38C, after_1848_hits_by_82_b68c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0); c->r[31] = 0x0893F3A4u; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        *B(c->r[16] + 77) = 0;
        c->r[17] = c->r[16] + 0x52;
        ARG(0) = (uint32_t)S8(c->r[17]) - 1;
        c->r[5] = ARG(0) << 24;
        *B(c->r[17]) = (uint8_t)ARG(0);
        ARG(0) = (uint32_t)((int32_t)c->r[5] >> 24);
        if ((int32_t)ARG(0) < 0) {
            c->r[5] = *B(c->r[16] + 7);
            ARG(0) = c->r[16];
            c->r[5] += 1;
            *B(c->r[16] + 7) = (uint8_t)c->r[5];
            c->r[5] = 0x22; c->r[31] = 0x0893F3ECu; f_088616EC(c);
        } else {
            ARG(0) = *W(c->r[16] + 92);
            c->r[5] = 9;
            c->r[6] = 8; c->r[31] = 0x0893F400u; f_0886E3CC(c);
            ARG(0) = c->r[16];
            c->r[5] = 9;
            c->r[6] = 0xC; c->r[31] = 0x0893F410u; f_0886E3CC(c);
            ARG(0) = (uint32_t)((int32_t)((uint32_t)*B(c->r[17]) << 24) >> 24);
            c->r[5] = (uint32_t)S8(c->r[16] + 194);
            ARG(0) = c->r[5] + ARG(0);
            c->r[5] = 0x08A7452Cu;
            ARG(0) += c->r[5];
            c->r[5] = (uint32_t)S8(ARG(0));
            ARG(0) = c->r[16]; c->r[31] = 0x0893F43Cu; f_0886B68C(c);
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0893F444u; f_0886DDCC(c);
    tail_s0_s1(c);
}

/* (fighter): with bit 7 of its +386 set, when (in the air, +73 set) 0x0886C2B4 answers (+192 = 2) or (on
 * the ground) 0x0886BF84 answers (+192 cleared, it faces its +697), step 1, 0, 7, 0 (+4..+7), +236 = 2,
 * +235 = 1, 0x0886DBE8 and 1; otherwise 0 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(0894F6C4, try_c2b4_or_bf84_step_1_0_7_dbe8) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 386);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] >= 0) { c->r[2] = 0; tail_s0_s1(c); return; }
    ARG(0) = (uint32_t)S8(c->r[16] + 73);
    if (ARG(0) != 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x0894F6F4u; f_0886C2B4(c);
        int none = c->r[2] == 0;
        ARG(0) = 2;
        if (none) { c->r[2] = 0; tail_s0_s1(c); return; }
        *B(c->r[16] + 192) = 2;
    } else {
        ARG(0) = c->r[16]; c->r[31] = 0x0894F750u; f_0886BF84(c);
        if (c->r[2] == 0) { c->r[2] = 0; tail_s0_s1(c); return; }
        ARG(0) = (uint32_t)S8(c->r[16] + 697);
        *B(c->r[16] + 192) = 0;
        *B(c->r[16] + 11) = (uint8_t)ARG(0);
    }
    c->r[5] = 1;
    ARG(0) = 7;
    c->r[17] = 1;
    *B(c->r[16] + 4) = 1;
    *B(c->r[16] + 5) = 0;
    *B(c->r[16] + 6) = 7;
    ARG(0) = 2;
    *B(c->r[16] + 7) = 0;
    *B(c->r[16] + 236) = 2;
    *B(c->r[16] + 235) = 1;
    ARG(0) = c->r[16]; c->r[31] = 0x0894F730u; f_0886DBE8(c);
    c->r[2] = c->r[17];
    tail_s0_s1(c);
}

void f_0886C9F0(Cpu *c); void f_0886C7E4(Cpu *c); void f_0886DD68(Cpu *c); void f_0886D3E0(Cpu *c);
void f_08821368(Cpu *c); void f_08971DA8(Cpu *c); void f_0886DEC8(Cpu *c);

/* (fighter): 0 when its +634 is set; on the ground (+73 clear) once 0x0886C9F0 and 0x0886C7E4 both
 * answer, step 1, 0, 8, 0 (+4..+7), +236 = 9, it faces its +697 (+11), 0x0886DD68 and 1; in the air
 * with +251 clear once 0x0886C2B4 answers the same step and 0x0886DD68 but answering 0, as the original
 * does (s0, s1 kept, 0x20 frame). */
SFA_FUNC(08953A14, try_step_1_0_8_dd68_b) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 634);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 0;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 73);
        if (ARG(0) == 0) {
            ARG(0) = c->r[16]; c->r[31] = 0x08953A48u; f_0886C9F0(c);
            if (c->r[2] != 0) {
                ARG(0) = c->r[16]; c->r[31] = 0x08953A58u; f_0886C7E4(c);
                int none = c->r[2] == 0;
                ARG(0) = 1;
                if (!none) {
                    *B(c->r[16] + 4) = 1;
                    ARG(0) = 8;
                    *B(c->r[16] + 5) = 0;
                    *B(c->r[16] + 6) = 8;
                    *B(c->r[16] + 7) = 0;
                    ARG(0) = 9;
                    c->r[5] = (uint32_t)S8(c->r[16] + 697);
                    *B(c->r[16] + 236) = 9;
                    c->r[17] = 1;
                    *B(c->r[16] + 11) = (uint8_t)c->r[5];
                    ARG(0) = c->r[16]; c->r[31] = 0x08953A90u; f_0886DD68(c);
                }
            }
        } else {
            ARG(0) = (uint32_t)S8(c->r[16] + 251);
            if (ARG(0) == 0) {
                ARG(0) = c->r[16]; c->r[31] = 0x08953AA8u; f_0886C2B4(c);
                int none = c->r[2] == 0;
                ARG(0) = 1;
                if (!none) {
                    *B(c->r[16] + 4) = 1;
                    ARG(0) = 8;
                    *B(c->r[16] + 5) = 0;
                    *B(c->r[16] + 6) = 8;
                    ARG(0) = 9;
                    *B(c->r[16] + 7) = 0;
                    *B(c->r[16] + 236) = 9;
                    ARG(0) = c->r[16]; c->r[31] = 0x08953AD4u; f_0886DD68(c);
                }
            }
        }
    }
    c->r[2] = c->r[17];
    tail_s0_s1(c);
}

/* (fighter): with bit 7 of its +386 set, a +366 (as unsigned) of 48 or more and 0x0886C6EC answering,
 * step 1, 0, 8, 0 (+4..+7), it faces its +697 (+11), +235 = 1 and with bits 7..9 of its +760 set +236 =
 * 0xB and 0x0886D3E0, else +236 = 9 and 0x0886D2EC, and 1; otherwise 0 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(08958BD8, try_c6ec_step_1_0_8_by_760) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 386);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] >= 0) { c->r[2] = 0; tail_s0_s1(c); return; }
    ARG(0) = (uint32_t)S16(c->r[16] + 366) & 0xFFFF;
    ARG(0) = (int32_t)ARG(0) < 48;
    if (ARG(0) != 0) { c->r[2] = 0; tail_s0_s1(c); return; }
    ARG(0) = c->r[16]; c->r[31] = 0x08958C10u; f_0886C6EC(c);
    int none = c->r[2] == 0;
    ARG(0) = 1;
    if (none) { c->r[2] = 0; tail_s0_s1(c); return; }
    *B(c->r[16] + 4) = 1;
    *B(c->r[16] + 5) = 0;
    ARG(0) = 8;
    c->r[5] = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 6) = 8;
    *B(c->r[16] + 7) = 0;
    *B(c->r[16] + 11) = (uint8_t)c->r[5];
    ARG(0) = *H(c->r[16] + 760);
    c->r[17] = 1;
    ARG(0) &= 0x380;
    *B(c->r[16] + 235) = 1;
    if (ARG(0) != 0) {
        ARG(0) = 0xB;
        *B(c->r[16] + 236) = 0xB;
        ARG(0) = c->r[16]; c->r[31] = 0x08958C70u; f_0886D3E0(c);
    } else {
        ARG(0) = 9;
        *B(c->r[16] + 236) = 9;
        ARG(0) = c->r[16]; c->r[31] = 0x08958C58u; f_0886D2EC(c);
    }
    c->r[2] = c->r[17];
    tail_s0_s1(c);
}

/* (obj): while its owner's (+88) +915 is set, +5 one up, +96 the word for its +82 at 0x08A8E3D4, +100
 * 0x40000, +104 0, +108 -0x5800, +96 and +100 each with 0x08821368 added, and +82 = 2; then 0x088215C4
 * (s0..s2 kept, 0x20 frame). */
SFA_FUNC(089711CC, scatter_by_owner_393) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 88);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[5] + 0x390;
    ARG(0) = (uint32_t)S8(ARG(0) + 3);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[31];
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 5);
        c->r[17] = c->r[16] + 0x52;
        ARG(0) += 1;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
        ARG(0) = (uint32_t)((int32_t)((uint32_t)*B(c->r[17]) << 24) >> 24) << 2;
        c->r[5] = 0x08A8E3D4u;
        ARG(0) += c->r[5];
        ARG(0) = *W(ARG(0));
        c->r[5] = 0x40000;
        *W(c->r[16] + 96) = ARG(0);
        *W(c->r[16] + 100) = 0x40000;
        ARG(0) = 0xFFFFA800u;
        *W(c->r[16] + 104) = 0;
        *W(c->r[16] + 108) = 0xFFFFA800u;
        c->r[18] = *W(c->r[16] + 96); c->r[31] = 0x08971248u; f_08821368(c);
        ARG(0) = c->r[18] + c->r[2];
        *W(c->r[16] + 96) = ARG(0);
        c->r[18] = *W(c->r[16] + 100); c->r[31] = 0x08971258u; f_08821368(c);
        ARG(0) = c->r[18] + c->r[2];
        *W(c->r[16] + 100) = ARG(0);
        ARG(0) = 2;
        *B(c->r[17]) = 2;
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08971270u; f_088215C4(c);
    for (int k = 0; k < 3; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (obj): +4 one up, 0x08971DA8, +9 = 1, +12 and +13 cleared, at its owner's (+88) x and floor (+18,
 * +22), +100 = -0x8000, +108 0x1800 plus 0x08821368 & 0xF, +96 0x40000 with +104 that less 0x1300
 * (facing right -0x40000 and 0x1300 less it), +86 = 5 and 0x0887DF88 (obj, 0x16) (s0, s1 kept, 0x20
 * frame). */
SFA_FUNC(089714DC, scatter_from_owner_df88) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 4);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(c->r[16] + 88);
    ARG(0) += 1;
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x08971508u; f_08971DA8(c);
    ARG(0) = 1;
    *B(c->r[16] + 9) = 1;
    *B(c->r[16] + 12) = 0;
    *B(c->r[16] + 13) = 0;
    ARG(0) = (uint32_t)S16(c->r[17] + 18);
    *H(c->r[16] + 18) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)S16(c->r[17] + 132);
    *H(c->r[16] + 22) = (uint16_t)ARG(0); c->r[31] = 0x0897152Cu; f_08821368(c);
    c->r[5] = 0xFFFF8000u;
    *W(c->r[16] + 100) = 0xFFFF8000u;
    ARG(0) = c->r[2] & 0xF;
    c->r[5] = *B(c->r[16] + 11);
    c->r[6] = ARG(0) + 0x1800;
    *W(c->r[16] + 108) = c->r[6];
    if (c->r[5] != 0) {
        c->r[5] = 0x1300;
        c->r[6] = 0xFFFC0000u;
        *W(c->r[16] + 96) = 0xFFFC0000u;
        ARG(0) = c->r[5] - ARG(0);
        *W(c->r[16] + 104) = ARG(0);
    } else {
        c->r[5] = 0x40000;
        ARG(0) += 0xFFFFED00u;
        *W(c->r[16] + 96) = 0x40000;
        *W(c->r[16] + 104) = ARG(0);
    }
    ARG(0) = 5;
    *H(c->r[16] + 86) = 5;
    ARG(0) = c->r[16];
    c->r[5] = 0x16; c->r[31] = 0x08971584u; f_0887DF88(c);
    tail_s0_s1(c);
}

/* (fighter): with its +77 clear 0x08861848 and 0x0886DEC8; else +7 one up, +82 = 2, on its floor, +73
 * cleared, 0x0886E3CC (fighter, 0xA, 0xA) and (its opponent (+92), 0xA, 0xA), the round's byte at
 * 0x092E124B = 0x1E, 0x0887DD30 (fighter, 0x36), +96 0x40000 facing right (else -0x40000), 0x08861848 and
 * 0x0886DDCC (s0, s1 kept, 0x20 frame). */
SFA_FUNC(089750D0, by_77_land_e3cc_dd30_36) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(ARG(0) + 92);
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x089750F8u; f_08861848(c);
        ARG(0) = c->r[16]; c->r[31] = 0x08975100u; f_0886DEC8(c);
        tail_s0_s1(c);
        return;
    }
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = 2;
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    *H(c->r[16] + 82) = 2;
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    *B(c->r[16] + 73) = 0;
    ARG(0) = c->r[16];
    c->r[5] = 0xA;
    c->r[6] = 0xA; c->r[31] = 0x08975138u; f_0886E3CC(c);
    ARG(0) = c->r[17];
    c->r[5] = 0xA;
    c->r[6] = 0xA; c->r[31] = 0x08975148u; f_0886E3CC(c);
    c->r[5] = 0x092E1228u;
    ARG(0) = 0x1E;
    *B(c->r[5] + 35) = 0x1E;
    ARG(0) = c->r[16];
    c->r[5] = 0x36; c->r[31] = 0x08975164u; f_0887DD30(c);
    ARG(0) = *B(c->r[16] + 11);
    c->r[17] = ARG(0) != 0 ? 0x40000u : 0xFFFC0000u;
    *W(c->r[16] + 96) = c->r[17];
    ARG(0) = c->r[16]; c->r[31] = 0x08975180u; f_08861848(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08975188u; f_0886DDCC(c);
    tail_s0_s1(c);
}

/* (fighter): 0x08861848; when its +77 is set, +7 one up, +77 cleared, it turns round (+11), +96 =
 * 0x40000, +104 = 0x4000, and a new object 0x08822EAC (0x1B, 0) set to 1, 0, 0x1B, 0 (+0..+3) with its
 * facing, +337 (+86), +164 and +121, owned by it (+88), and its own +108 the new object's first byte, as
 * the original does (s0 kept, 0x20 frame). */
SFA_FUNC(0897A4B0, after_1848_turn_spawn_1b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); c->r[31] = 0x0897A4C4u; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = *B(c->r[16] + 11);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 77) = 0;
        ARG(0) = c->r[5] ^ 1;
        *B(c->r[16] + 11) = (uint8_t)ARG(0);
        ARG(0) = 0x40000;
        c->r[5] = 0x4000;
        *W(c->r[16] + 96) = 0x40000;
        *W(c->r[16] + 104) = 0x4000;
        ARG(0) = 0x1B;
        c->r[5] = 0; c->r[31] = 0x0897A508u; f_08822EAC(c);
        ARG(0) = c->r[2];
        c->r[5] = 1;
        if (ARG(0) != 0) {
            *B(ARG(0)) = 1;
            c->r[5] = 0x1B;
            *B(ARG(0) + 1) = 0;
            *B(ARG(0) + 2) = 0x1B;
            *B(ARG(0) + 3) = 0;
            c->r[5] = *B(c->r[16] + 11);
            *B(ARG(0) + 11) = (uint8_t)c->r[5];
            c->r[5] = (uint32_t)S8(c->r[16] + 337);
            *H(ARG(0) + 86) = (uint16_t)c->r[5];
            c->r[5] = *W(c->r[16] + 164);
            c->r[6] = *B(ARG(0));
            *W(ARG(0) + 164) = c->r[5];
            c->r[5] = (uint32_t)S8(c->r[16] + 121);
            *W(ARG(0) + 88) = c->r[16];
            *B(ARG(0) + 121) = (uint8_t)c->r[5];
            *W(c->r[16] + 108) = c->r[6];
        }
    }
    frame_s0_out(c);
}

void f_08863114(Cpu *c); void f_089C47B0(Cpu *c); void f_0886CA2C(Cpu *c); void f_08837098(Cpu *c);

/* (fighter): unless its +108 is set, +7 one up, it turns round (+11), +96 0xC0000 facing right (else
 * -0xC0000), +104 0 and a new object 0x08822EAC (0x1B, 1) set to 1, 0, 0x1B, 1 (+0..+3) with its facing,
 * +337 (+86), +164 and +121, owned by it (+88) (s0 kept, 0x20 frame). */
SFA_FUNC(0897A66C, turn_dash_spawn_1b_1) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 108);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) { frame_s0_out(c); return; }
    ARG(0) = *B(c->r[16] + 7) + 1u;
    c->r[5] = *B(c->r[16] + 11) ^ 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 11) = (uint8_t)c->r[5];
    *W(c->r[16] + 96) = 0xC0000;
    ARG(0) = *B(c->r[16] + 11);
    *W(c->r[16] + 104) = 0;
    if (ARG(0) == 0) {
        ARG(0) = 0xFFF40000u;
        *W(c->r[16] + 96) = 0xFFF40000u;
        *W(c->r[16] + 104) = 0;
    }
    ARG(0) = 0x1B;
    c->r[5] = 1; c->r[31] = 0x0897A6C8u; f_08822EAC(c);
    ARG(0) = c->r[2];
    c->r[5] = 1;
    if (ARG(0) != 0) {
        *B(ARG(0)) = 1;
        c->r[6] = 0x1B;
        *B(ARG(0) + 1) = 0;
        *B(ARG(0) + 2) = 0x1B;
        *B(ARG(0) + 3) = 1;
        c->r[5] = *B(c->r[16] + 11);
        *B(ARG(0) + 11) = (uint8_t)c->r[5];
        c->r[5] = (uint32_t)S8(c->r[16] + 337);
        *H(ARG(0) + 86) = (uint16_t)c->r[5];
        c->r[5] = *W(c->r[16] + 164);
        *W(ARG(0) + 164) = c->r[5];
        c->r[5] = (uint32_t)S8(c->r[16] + 121);
        *W(ARG(0) + 88) = c->r[16];
        *B(ARG(0) + 121) = (uint8_t)c->r[5];
    }
    frame_s0_out(c);
}

/* (fighter): when its +77 is clear, +237 cleared, +7 one up, 0x0886E294, +573 the byte at 0x08A957E0 for
 * its answer, in the air (+73 = 1) and its speeds the four words for +194 at 0x08A957B0 (+96, +104,
 * +100, +108; +96 and +104 turned round facing left); then 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(0898BE14, by_77_e294_leap_by_194_57b0) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 237) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; c->r[31] = 0x0898BE44u; f_0886E294(c);
        ARG(0) = 0x08A957E0u;
        ARG(0) = *B(c->r[2] + ARG(0));
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        *B(c->r[16] + 573) = (uint8_t)ARG(0);
        ARG(0) = c->r[5] << 4;
        c->r[5] = 0x08A957B0u;
        c->r[6] = 1;
        *B(c->r[16] + 73) = 1;
        ARG(0) += c->r[5];
        c->r[5] = *W(ARG(0));
        *W(c->r[16] + 96) = c->r[5];
        c->r[5] = *W(ARG(0) + 4);
        *W(c->r[16] + 104) = c->r[5];
        c->r[5] = *W(ARG(0) + 8);
        c->r[6] = *B(c->r[16] + 11);
        *W(c->r[16] + 100) = c->r[5];
        ARG(0) = *W(ARG(0) + 12);
        *W(c->r[16] + 108) = ARG(0);
        if (c->r[6] == 0) {
            ARG(0) = *W(c->r[16] + 96);
            c->r[5] = *W(c->r[16] + 104);
            ARG(0) = 0 - ARG(0);
            *W(c->r[16] + 96) = ARG(0);
            ARG(0) = 0 - c->r[5];
            *W(c->r[16] + 104) = ARG(0);
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0898BEC0u; f_08861848(c);
    frame_s0_out(c);
}

/* The same as 0x0898E3B4 with the owner's opponent (+88, +92) and the scripts at 0x08A94BC0 and
 * 0x08A94BC4 (0x20 frame). */
SFA_FUNC(0898E47C, approach_owner_opp_scripts_4bc0) {
    c->r[29] -= 0x20;
    c->r[6] = *W(ARG(0) + 88);
    c->r[5] = *B(ARG(0) + 5);
    *W(c->r[29] + 16) = c->r[31];
    c->r[6] = *W(c->r[6] + 92);
    if ((int32_t)c->r[5] > 0) {
        c->r[6] = (int32_t)c->r[5] < 2;
        if (c->r[6] == 0) { frame_out(c); return; }
        c->r[6] = (uint32_t)S16(ARG(0) + 82) - 1;
        c->r[7] = c->r[6] << 16;
        *H(ARG(0) + 82) = (uint16_t)c->r[6];
        c->r[6] = (uint32_t)((int32_t)c->r[7] >> 16);
        int keep = (int32_t)c->r[6] >= 0;
        c->r[5] += 1;
        if (keep) { frame_out(c); return; }
        *B(ARG(0) + 5) = (uint8_t)c->r[5];
        c->r[5] = *W(0x08A94BC4u); c->r[31] = 0x0898E53Cu; f_0882196C(c);
        frame_out(c);
        return;
    }
    c->r[7] = *W(ARG(0) + 16);
    c->r[8] = *W(ARG(0) + 96);
    c->r[7] += c->r[8];
    *W(ARG(0) + 16) = c->r[7];
    c->r[7] = (uint32_t)S16(ARG(0) + 18);
    c->r[6] = (uint32_t)S16(c->r[6] + 18);
    c->r[6] = ((c->r[7] - c->r[6]) + 0x50) & 0xFFFF;
    c->r[6] = (int32_t)c->r[6] < 161;
    int near = c->r[6] != 0;
    c->r[5] += 1;
    if (!near) { frame_out(c); return; }
    *B(ARG(0) + 5) = (uint8_t)c->r[5];
    c->r[6] = 8;
    *H(ARG(0) + 82) = 8;
    c->r[5] = *W(0x08A94BC0u); c->r[31] = 0x0898E504u; f_0882196C(c);
    frame_out(c);
}

/* The same as 0x088F8864 with its pairs at 0x08AA2B0C (s0 kept, 0x20 frame). */
SFA_FUNC(089ABC4C, start_push_by_194_2b0c_16ec_12) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 1;
    *B(c->r[16] + 262) = 1;
    *B(c->r[16] + 7) = 1;
    ARG(0) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 6; c->r[31] = 0x089ABC74u; f_0886CA2C(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089ABC7Cu; f_08837098(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194) << 3;
    c->r[5] = 0x08AA2B0Cu;
    ARG(0) += c->r[5];
    c->r[5] = *W(ARG(0) + 4);
    c->r[6] = (uint32_t)S8(c->r[16] + 78);
    *W(c->r[16] + 108) = c->r[5];
    c->r[5] = *W(ARG(0));
    ARG(0) = *W(c->r[16] + 96);
    if ((int32_t)c->r[6] < 0) {
        ARG(0) = (uint32_t)((int32_t)ARG(0) >> 1);
        *W(c->r[16] + 96) = ARG(0);
    }
    int neg;
    if (ARG(0) == 0) {
        c->r[6] = *B(c->r[16] + 11);
        neg = c->r[6] == 0;
    } else {
        neg = (int32_t)ARG(0) < 0;
    }
    if (neg) c->r[5] = 0 - c->r[5];
    ARG(0) += c->r[5];
    *W(c->r[16] + 96) = ARG(0);
    ARG(0) = 3;
    c->r[5] = c->r[16] + 0x334;
    *B(c->r[5] + 4) = 3;
    ARG(0) = c->r[16];
    c->r[5] = 0x12; c->r[31] = 0x089ABCFCu; f_088616EC(c);
    frame_s0_out(c);
}

/* (fighter): +7 one up, +235 = 1, it faces its +697 (+11), 0x08863114, 0x0886CA2C (fighter, +194),
 * then by +194: 0 0x088D3A64 (fighter, 0xF), 1 (fighter, 0x10), 2 +7 = 2, +96 0x30000 its way, +104 0
 * and (fighter, 0x11) (s0 kept, 0x20 frame). */
SFA_FUNC(089C043C, face_ca2c_3a64_by_194) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7) + 1u;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    c->r[5] = 1;
    ARG(0) = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 235) = 1;
    *B(c->r[16] + 11) = (uint8_t)ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x089C0470u; f_08863114(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; c->r[31] = 0x089C047Cu; f_0886CA2C(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    int32_t k = (int32_t)ARG(0);
    c->r[5] = k < 2;
    if (k > 0) {
        ARG(0) = k < 3;
        if (c->r[5] != 0) {
            ARG(0) = c->r[16];
            c->r[5] = 0x10; c->r[31] = 0x089C04C4u; f_088D3A64(c);
        } else {
            int two = ARG(0) != 0;
            ARG(0) = 2;
            if (two) {
                *B(c->r[16] + 7) = 2;
                *W(c->r[16] + 96) = 0x30000;
                ARG(0) = *B(c->r[16] + 11);
                *W(c->r[16] + 104) = 0;
                if (ARG(0) == 0) {
                    ARG(0) = 0 - *W(c->r[16] + 96);
                    *W(c->r[16] + 96) = ARG(0);
                }
                ARG(0) = c->r[16];
                c->r[5] = 0x11; c->r[31] = 0x089C04FCu; f_088D3A64(c);
            }
        }
    } else {
        ARG(0) = c->r[16];
        if (k == 0) { c->r[5] = 0xF; c->r[31] = 0x089C0498u; f_088D3A64(c); }
    }
    frame_s0_out(c);
}

/* (obj): +4 one up, +5, +1 and +78 cleared, 0x089C47B0 (obj, 0), and it takes its owner's (+88) +24,
 * +140 + 1, +13, +12, +11, position (+16, +20), +337 (+86) and +164 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(089C4040, start_47b0_copy_owner) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 4);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(c->r[16] + 88);
    ARG(0) += 1;
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    *B(c->r[16] + 5) = 0;
    *B(c->r[16] + 1) = 0;
    *B(c->r[16] + 78) = 0;
    ARG(0) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[5] = 0; c->r[31] = 0x089C407Cu; f_089C47B0(c);
    *H(c->r[16] + 24) = *H(c->r[17] + 24);
    ARG(0) = (uint32_t)S8(c->r[17] + 140) + 1;
    *B(c->r[16] + 140) = (uint8_t)ARG(0);
    *B(c->r[16] + 13) = *B(c->r[17] + 13);
    *B(c->r[16] + 12) = *B(c->r[17] + 12);
    ARG(0) = *B(c->r[17] + 11);
    c->r[5] = c->r[17] + 0x10;
    *B(c->r[16] + 11) = (uint8_t)ARG(0);
    ARG(0) = *W(c->r[5]);
    c->r[6] = c->r[16] + 0x10;
    c->r[5] = c->r[17] + 0x14;
    *W(c->r[6]) = ARG(0);
    c->r[5] = *W(c->r[5]);
    ARG(0) = c->r[16] + 0x14;
    *W(ARG(0)) = c->r[5];
    ARG(0) = (uint32_t)S8(c->r[17] + 337);
    *H(c->r[16] + 86) = (uint16_t)ARG(0);
    ARG(0) = *W(c->r[17] + 164);
    *W(c->r[16] + 164) = ARG(0);
    tail_s0_s1(c);
}

void f_0881AB28(Cpu *c); void f_0881A8E0(Cpu *c); void f_089FB928(Cpu *c); void f_089FB6A8(Cpu *c);
void f_089FBA04(Cpu *c); void f_08861724(Cpu *c); void f_08822F54(Cpu *c); void f_08821044(Cpu *c);

/* (the tail of a round step; a0 a slot, s0 a half, s1 and s3 two fighters, s2 the round): 0x0881AB28 (s1,
 * slot); then with s3 at step 0 (+7) its +3 = the half's low byte + 0xD0 and +7 = 1; else with bit 2 of
 * the round's +123 set, by s3's look (+3) 0x0881AB28 (s3, 0x092ECE00 for 0xE5, 0x092EDE00 for 0xF0), or
 * 0x0881A8E0 (s3, 0x092ECA00) with its +155 set, else 0x0881AB28 (s3, 0x092ECA00); then the caller's
 * s0..s4 and ra back and its 0x30 frame gone. */
SFA_FUNC(08819F4C, round_tail_look_ab28) {
    c->r[5] = ARG(0);
    ARG(0) = c->r[17]; c->r[31] = 0x08819F58u; f_0881AB28(c);
    ARG(0) = *B(c->r[19] + 7);
    if (ARG(0) == 0) {
        c->r[5] = (uint32_t)S16(c->r[16]);
        ARG(0) += 1;
        c->r[5] = (c->r[5] & 0xFF) + 0xD0;
        *B(c->r[19] + 3) = (uint8_t)c->r[5];
        *B(c->r[19] + 7) = (uint8_t)ARG(0);
    } else {
        ARG(0) = *B(c->r[18] + 123) & 4;
        if (ARG(0) != 0) {
            c->r[5] = *B(c->r[19] + 3);
            ARG(0) = 0x092E8A00u;
            c->r[6] = 0xE5;
            if (c->r[5] == c->r[6]) {
                c->r[5] = ARG(0) + 0x4400;
                ARG(0) = c->r[19]; c->r[31] = 0x08819FB4u; f_0881AB28(c);
            } else {
                c->r[6] = 0xF0;
                int f0 = c->r[5] == c->r[6];
                c->r[5] = ARG(0) + 0x5400;
                if (f0) {
                    ARG(0) = c->r[19]; c->r[31] = 0x08819FD0u; f_0881AB28(c);
                } else {
                    c->r[5] = (uint32_t)S8(c->r[19] + 155);
                    int none = c->r[5] == 0;
                    ARG(0) += 0x4000;
                    c->r[5] = ARG(0);
                    ARG(0) = c->r[19];
                    if (none) { c->r[31] = 0x0881A004u; f_0881AB28(c); }
                    else { c->r[31] = 0x08819FF0u; f_0881A8E0(c); }
                }
            }
        }
    }
    for (int k = 0; k < 5; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}

/* (effect): at (x, y), +88 = 3, the kind (+55), +56 = 1, +136 = 0xC0, its colour bytes set (+36, +37,
 * +42, +45, +46, +50, +52 = 0xFF, the rest of +36..+52 cleared), then x (+6) run through 0x089FB928,
 * 0x089FB6A8 (with the word pair) and 0x089FBA04 (0x10 frame). Two copies. */
static void effect_x_by_b928_b6a8_at(Cpu *c, uint32_t x, uint32_t kind, uint32_t y, uint32_t pair, const uint32_t *b) {
    c->r[29] -= 0x10;
    *W(c->r[29]) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = x;
    c->r[5] = 3;
    *H(c->r[16] + 6) = (uint16_t)x;
    c->r[6] = kind;
    *B(c->r[16] + 88) = 3;
    *B(c->r[16] + 55) = (uint8_t)kind;
    ARG(0) = y;
    c->r[5] = 1;
    *H(c->r[16] + 10) = (uint16_t)y;
    ARG(0) = 0xC0;
    *B(c->r[16] + 56) = 1;
    c->r[5] = 0xFF;
    *B(c->r[16] + 136) = 0xC0;
    static const uint8_t off[13] = { 36, 42, 48, 37, 43, 49, 38, 44, 50, 39, 45, 51, 40 };
    static const uint8_t val[13] = { 0xFF, 0xFF, 0, 0xFF, 0, 0, 0, 0, 0xFF, 0, 0xFF, 0, 0 };
    for (int k = 0; k < 13; k++) *B(c->r[16] + off[k]) = val[k];
    ARG(0) = (uint32_t)S16(c->r[16] + 6);
    *B(c->r[16] + 46) = 0xFF;
    *W(c->r[29] + 4) = c->r[31];
    *B(c->r[16] + 52) = 0xFF; c->r[31] = b[0]; f_089FB928(c);
    ARG(0) = (pair + 0x8000) & 0xFFFF0000u;
    c->r[7] = *W(pair + 4);
    c->r[6] = *W(pair);
    c->r[5] = c->r[3];
    ARG(0) = c->r[2]; c->r[31] = b[1]; f_089FB6A8(c);
    c->r[5] = c->r[3];
    ARG(0) = c->r[2]; c->r[31] = b[2]; f_089FBA04(c);
    *H(c->r[16] + 6) = (uint16_t)c->r[2];
    c->r[16] = *W(c->r[29]);
    c->r[31] = *W(c->r[29] + 4);
    c->r[29] += 0x10;
}
SFA_FUNC(08842708, effect_7_x_by_b928_b6a8) {
    static const uint32_t b[3] = { 0x08842790u, 0x088427A8u, 0x088427B4u };
    effect_x_by_b928_b6a8_at(c, 0x1A4, 7, 0x14A, 0x08A12CD8u, b);
}
SFA_FUNC(088EA04C, effect_5_x_by_b928_b6a8) {
    static const uint32_t b[3] = { 0x088EA0D4u, 0x088EA0ECu, 0x088EA0F8u };
    effect_x_by_b928_b6a8_at(c, 0x6B, 5, 0x15A, 0x08A3F378u, b);
}

/* (fighter): +78 and +73 = -1, +100 = 0x10000, +104 cleared, +96 0x60000 with its +134 set (else
 * -0x60000); with +816 clear +108 = -0x6800, else +7 = 3, +82 = 0x10, +108 = -0x5800, 0x0887C408 (fighter,
 * +337, +414 + 0x205) and 0x08861724 (fighter, 0x2D) (s0 kept, 0x20 frame). */
SFA_FUNC(0885D6C4, knocked_by_816_c408_1724) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 0xFFFFFFFFu;
    *B(c->r[16] + 78) = 0xFF;
    c->r[6] = *W(c->r[16] + 816);
    *B(c->r[16] + 73) = 0xFF;
    ARG(0) = (uint32_t)S8(c->r[16] + 134);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 0x10000;
    if (c->r[6] == 0) {
        c->r[6] = 0xFFFF9800u;
        *W(c->r[16] + 100) = 0x10000;
        *W(c->r[16] + 108) = 0xFFFF9800u;
        *W(c->r[16] + 104) = 0;
        ARG(0) = ARG(0) != 0 ? 0x60000u : 0xFFFA0000u;
        *W(c->r[16] + 96) = ARG(0);
        frame_s0_out(c);
        return;
    }
    c->r[6] = 3;
    c->r[7] = 0x10;
    *B(c->r[16] + 7) = 3;
    *H(c->r[16] + 82) = 0x10;
    c->r[6] = 0xFFFFA800u;
    *W(c->r[16] + 100) = 0x10000;
    *W(c->r[16] + 108) = 0xFFFFA800u;
    *W(c->r[16] + 104) = 0;
    ARG(0) = ARG(0) != 0 ? 0x60000u : 0xFFFA0000u;
    *W(c->r[16] + 96) = ARG(0);
    c->r[5] = (uint32_t)S8(c->r[16] + 337);
    c->r[6] = (uint32_t)S8(c->r[16] + 414);
    ARG(0) = c->r[16];
    c->r[6] += 0x205; c->r[31] = 0x0885D768u; f_0887C408(c);
    ARG(0) = c->r[16];
    c->r[5] = 0x2D; c->r[31] = 0x0885D774u; f_08861724(c);
    frame_s0_out(c);
}

/* (obj, source, n): +4 one up, +9 = 2, +24 = 7, +72 = 1, it takes the source's +14, floor (+132), +11,
 * +12 and +13 + 1, +86 = 0x1A, +148 = 3, +164 = 1, and a new object 0x08822F54 (0x25, 0) owned by it
 * (+88) with +78 = n, kept at its +48 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(08883858, copy_source_spawn_25_at_48) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = ARG(0);
    ARG(0) = *B(c->r[17] + 4) + 1u;
    c->r[7] = 2;
    *B(c->r[17] + 4) = (uint8_t)ARG(0);
    ARG(0) = 7;
    *B(c->r[17] + 9) = 2;
    *H(c->r[17] + 24) = 7;
    ARG(0) = *B(c->r[5] + 14);
    c->r[7] = 1;
    *B(c->r[17] + 14) = (uint8_t)ARG(0);
    *B(c->r[17] + 72) = 1;
    ARG(0) = (uint32_t)S16(c->r[5] + 132);
    *H(c->r[17] + 132) = (uint16_t)ARG(0);
    ARG(0) = *B(c->r[5] + 11);
    *B(c->r[17] + 11) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)S8(c->r[5] + 12);
    *B(c->r[17] + 12) = (uint8_t)ARG(0);
    ARG(0) = *B(c->r[5] + 13);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = c->r[6];
    ARG(0) += 1;
    c->r[6] = 0x1A;
    *B(c->r[17] + 13) = (uint8_t)ARG(0);
    c->r[5] = 3;
    *H(c->r[17] + 86) = 0x1A;
    ARG(0) = 1;
    *W(c->r[17] + 148) = 3;
    *W(c->r[17] + 164) = 1;
    ARG(0) = 0x25;
    *W(c->r[29] + 24) = c->r[31];
    c->r[5] = 0; c->r[31] = 0x088838E4u; f_08822F54(c);
    ARG(0) = c->r[2];
    if (ARG(0) != 0) {
        *B(ARG(0) + 78) = (uint8_t)c->r[16];
        *W(ARG(0) + 88) = c->r[17];
        *W(c->r[17] + 48) = ARG(0);
    }
    tail_s0_s1(c);
}

/* (obj, timer): step 2 (+4) once the timer's count (+2) reaches its +119; before that 0x088215C4, then
 * (unless a delay +127 is counting down at +5 set) +82 one up and the handler for its +5 at 0x08AB6914
 * called with (obj, timer) (s0, s1 kept, 0x20 frame). */
SFA_FUNC(089D8368, by_count_119_15c4_delay_handler_6914) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 119);
    c->r[6] &= 0xFF;
    c->r[7] = (uint32_t)S16(c->r[5] + 2);
    c->r[6] = (uint32_t)((int32_t)(c->r[6] << 16) >> 16);
    *W(c->r[29] + 20) = c->r[17];
    c->r[6] = (int32_t)c->r[7] < (int32_t)c->r[6];
    c->r[17] = ARG(0);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = c->r[5];
    if (c->r[6] == 0) {
        ARG(0) = 2;
        *B(c->r[17] + 4) = 2;
        tail_s0_s1(c);
        return;
    }
    ARG(0) = c->r[17]; c->r[31] = 0x089D83A4u; f_088215C4(c);
    c->r[5] = *B(c->r[17] + 5);
    if (c->r[5] != 0) {
        ARG(0) = (uint32_t)S8(c->r[17] + 127);
        int counting = ARG(0) != 0;
        ARG(0) -= 1;
        if (counting) { *B(c->r[17] + 127) = (uint8_t)ARG(0); tail_s0_s1(c); return; }
    }
    ARG(0) = (uint32_t)S16(c->r[17] + 82);
    c->r[5] <<= 2;
    ARG(0) += 1;
    *H(c->r[17] + 82) = (uint16_t)ARG(0);
    ARG(0) = 0x08AB6914u;
    ARG(0) = c->r[5] + ARG(0);
    c->r[6] = *W(ARG(0));
    ARG(0) = c->r[17];
    c->r[5] = c->r[16]; c->r[31] = 0x089D83E8u; rt_call_indirect(c, c->r[6]);
    tail_s0_s1(c);
}

/* (obj, timer): +4 one up once the timer's count (+2) reaches its +119; before that, with +5 clear,
 * 0x08821044 until its +120 and +5 = 1 from there; with +5 set x (+16) by +96 and y (+20) by +100; then
 * 0x08821424 (s0 kept, 0x20 frame). */
SFA_FUNC(089DAA58, by_count_119_120_1044_drift_1424) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[6] = *B(c->r[16] + 119);
    ARG(0) = (uint32_t)S16(c->r[5] + 2);
    c->r[5] = (uint32_t)((int32_t)((c->r[6] & 0xFF) << 16) >> 16);
    c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
    *W(c->r[29] + 20) = c->r[31];
    if (c->r[5] == 0) {
        ARG(0) = *B(c->r[16] + 4) + 1u;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
        frame_s0_out(c);
        return;
    }
    c->r[5] = *B(c->r[16] + 5);
    if (c->r[5] == 0) {
        c->r[6] = (uint32_t)((int32_t)((*B(c->r[16] + 120) & 0xFF) << 16) >> 16);
        int before = (int32_t)ARG(0) < (int32_t)c->r[6];
        ARG(0) = c->r[5] + 1;
        if (before) {
            ARG(0) = c->r[16]; c->r[31] = 0x089DAAD0u; f_08821044(c);
        } else {
            *B(c->r[16] + 5) = (uint8_t)ARG(0);
        }
        c->r[5] = *B(c->r[16] + 5);
    }
    if (c->r[5] != 0) {
        ARG(0) = *W(c->r[16] + 16);
        c->r[5] = *W(c->r[16] + 96);
        c->r[6] = *W(c->r[16] + 20);
        ARG(0) += c->r[5];
        c->r[5] = *W(c->r[16] + 100);
        *W(c->r[16] + 16) = ARG(0);
        ARG(0) = c->r[6] + c->r[5];
        *W(c->r[16] + 20) = ARG(0);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089DAB04u; f_08821424(c);
    frame_s0_out(c);
}

void f_088DD370(Cpu *c); void f_088DD124(Cpu *c); void f_088DD380(Cpu *c); void f_088DD114(Cpu *c);
void f_08911550(Cpu *c); void f_08913018(Cpu *c); void f_0887C614(Cpu *c); void f_0886469C(Cpu *c);
void f_08861674(Cpu *c);

/* (kind): 1 when the entries all have that kind (their +2; 0 means the kind of 0x088DD370's answer):
 * with 0x088DD124 answering, entry 0x088DD380 (0) alone, else each of the 0x088DD114 entries from the
 * last down; 0 for a missing entry or another kind (s0, s1 kept, 0x20 frame). */
SFA_FUNC(088E4684, entries_all_kind) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = ARG(0) & 0xFF;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    if (c->r[17] == 0) {
        c->r[31] = 0x088E46A8u; f_088DD370(c);
        c->r[17] = *B(c->r[2] + 2);
    }
    c->r[31] = 0x088E46B4u; f_088DD124(c);
    if (c->r[2] != 0) {
        ARG(0) = 0; c->r[31] = 0x088E46C4u; f_088DD380(c);
        ARG(0) = c->r[2];
        if (ARG(0) == 0) { c->r[2] = 0; tail_s0_s1(c); return; }
        ARG(0) = *B(ARG(0) + 2);
        c->r[2] = ARG(0) ^ c->r[17];
        c->r[2] = c->r[2] < 1u;
        tail_s0_s1(c);
        return;
    }
    c->r[31] = 0x088E46F8u; f_088DD114(c);
    c->r[16] = c->r[2];
    while ((int32_t)c->r[16] > 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x088E470Cu; f_088DD380(c);
        ARG(0) = c->r[2];
        if (ARG(0) == 0) { c->r[2] = 0; tail_s0_s1(c); return; }
        ARG(0) = *B(ARG(0) + 2);
        int other = ARG(0) != c->r[17];
        c->r[16] -= 1;
        if (other) { c->r[2] = 0; tail_s0_s1(c); return; }
    }
    c->r[2] = 1;
    tail_s0_s1(c);
}

/* (fighter): 0x08861848; with +77 clear, +7 = 5, in the air (+73 = 1), +96 and +104 cleared, +100 =
 * 0xA0000, +108 = -0x6000 and x (+18) 0x18 its way (+11); with +77 positive x (+16) 0x30000 its way;
 * then when its +76 is set the round's byte at 0x092E124B = 0x32 and +76 cleared (s0 kept, 0x20 frame). */
SFA_FUNC(088F0EA0, after_1848_hop_or_slide_by_77) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); c->r[31] = 0x088F0EB4u; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    c->r[5] = ARG(0);
    if ((int32_t)ARG(0) >= 0) {
        int set = c->r[5] != 0;
        ARG(0) = *B(c->r[16] + 11);
        if (set) {
            c->r[6] = ARG(0);
            c->r[5] = *W(c->r[16] + 16);
            ARG(0) = 0x30000;
            ARG(0) = c->r[6] != 0 ? c->r[5] + ARG(0) : c->r[5] - ARG(0);
            *W(c->r[16] + 16) = ARG(0);
        } else {
            c->r[5] = ARG(0);
            ARG(0) = 5;
            c->r[6] = 1;
            *B(c->r[16] + 7) = 5;
            *B(c->r[16] + 73) = 1;
            *W(c->r[16] + 96) = 0;
            *W(c->r[16] + 104) = 0;
            ARG(0) = 0xA0000;
            c->r[6] = 0xFFFFA000u;
            *W(c->r[16] + 100) = 0xA0000;
            *W(c->r[16] + 108) = 0xFFFFA000u;
            ARG(0) = (uint32_t)S16(c->r[16] + 18);
            ARG(0) += c->r[5] != 0 ? 0x18u : 0xFFFFFFE8u;
            *H(c->r[16] + 18) = (uint16_t)ARG(0);
        }
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 76);
    c->r[5] = 0x092E0000u;
    if (ARG(0) != 0) {
        ARG(0) = 0x32;
        c->r[5] = 0x092E1228u;
        *B(c->r[5] + 35) = 0x32;
        *B(c->r[16] + 76) = 0;
    }
    frame_s0_out(c);
}

/* (fighter): 0x0886469C once bit 7 of its +75 is set; else while its +77 or +76 says so, +82 takes a
 * new +77, and x (+16) moves its way (+11) by the word for +77 / 4 at 0x08A4B96C (+77 = 0x16 is cleared
 * and moves by the first); then 0x08861848 (0x20 frame). */
SFA_FUNC(088FCE20, by_77_glide_b96c) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)c->r[5] < 0) { c->r[31] = 0x088FCEDCu; f_0886469C(c); frame_out(c); return; }
    c->r[7] = (uint32_t)S8(ARG(0) + 77);
    c->r[5] = (uint32_t)S16(ARG(0) + 82);
    int changed = c->r[7] != c->r[5];
    c->r[5] = c->r[7] << 24;
    if (changed) {
        c->r[5] = (uint32_t)((int32_t)c->r[5] >> 24);
        *H(ARG(0) + 82) = (uint16_t)c->r[5];
    } else {
        c->r[5] = (uint32_t)S8(ARG(0) + 76);
        if (c->r[5] == 0) { c->r[31] = 0x088FCE74u; f_08861848(c); frame_out(c); return; }
    }
    c->r[5] = 0x08A50000u;
    c->r[8] = 0x16;
    c->r[6] = *W(ARG(0) + 16);
    int k16 = c->r[7] == c->r[8];
    c->r[5] = 0x08A4B96Cu;
    if (k16) {
        *B(ARG(0) + 77) = 0;
        c->r[7] = (uint32_t)S8(ARG(0) + 77);
    }
    c->r[7] = (uint32_t)((int32_t)c->r[7] >> 2) << 2;
    c->r[8] = *B(ARG(0) + 11);
    c->r[5] = c->r[7] + c->r[5];
    c->r[5] = *W(c->r[5]);
    c->r[5] = c->r[8] != 0 ? c->r[6] + c->r[5] : c->r[6] - c->r[5];
    *W(ARG(0) + 16) = c->r[5];
    c->r[31] = 0x088FCEC8u; f_08861848(c);
    frame_out(c);
}

/* (fighter): at step 0 (+7) +7 = 1, it faces its +697 (+11), +235 = 1, 0x08863114, 0x0886CA2C
 * (fighter, 2) and 0x08861674 (fighter, 0xA); at step 1 with its +77 set +7 = 2 and x (+18) 0x10 its way,
 * then 0x08861848; at step 2 0x0886469C once bit 7 of +75 is set, else 0x08861848 (s0 kept, 0x20
 * frame). Two copies. */
static void steps_ca2c_2_1674_a_nudge_at(Cpu *c, const uint32_t *b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 1;
    if (ARG(0) == 0) {
        ARG(0) += 1;
        c->r[6] = (uint32_t)S8(c->r[16] + 697);
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 11) = (uint8_t)c->r[6];
        *B(c->r[16] + 235) = 1;
        ARG(0) = c->r[16]; c->r[31] = b[0]; f_08863114(c);
        ARG(0) = c->r[16];
        c->r[5] = 2; c->r[31] = b[1]; f_0886CA2C(c);
        ARG(0) = c->r[16];
        c->r[5] = 0xA; c->r[31] = b[2]; f_08861674(c);
        frame_s0_out(c);
        return;
    }
    int one = ARG(0) == c->r[5];
    c->r[5] = 2;
    if (one) {
        c->r[5] = (uint32_t)S8(c->r[16] + 77);
        int none = c->r[5] == 0;
        ARG(0) += 1;
        if (!none) {
            c->r[5] = *B(c->r[16] + 11);
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            ARG(0) = (uint32_t)S16(c->r[16] + 18);
            ARG(0) += c->r[5] != 0 ? 0x10u : 0xFFFFFFF0u;
            *H(c->r[16] + 18) = (uint16_t)ARG(0);
        }
        ARG(0) = c->r[16]; c->r[31] = b[3]; f_08861848(c);
    } else if (ARG(0) == c->r[5]) {
        ARG(0) = (uint32_t)S8(c->r[16] + 75);
        if ((int32_t)ARG(0) < 0) { ARG(0) = c->r[16]; c->r[31] = b[4]; f_0886469C(c); }
        else { ARG(0) = c->r[16]; c->r[31] = b[5]; f_08861848(c); }
    }
    frame_s0_out(c);
}
SFA_FUNC(089092E0, steps_ca2c_2_1674_a_nudge) {
    static const uint32_t b[6] = { 0x08909318u, 0x08909324u, 0x08909330u, 0x08909378u, 0x089093ACu, 0x0890939Cu };
    steps_ca2c_2_1674_a_nudge_at(c, b);
}
SFA_FUNC(08952F20, steps_ca2c_2_1674_a_nudge_b) {
    static const uint32_t b[6] = { 0x08952F58u, 0x08952F64u, 0x08952F70u, 0x08952FB8u, 0x08952FECu, 0x08952FDCu };
    steps_ca2c_2_1674_a_nudge_at(c, b);
}

/* (fighter): 0x08911550 and 0x08913018; falling (+100 negative) to below its floor (+132), +7 one up, y on
 * the floor, +73 cleared, 0x0887C614, x (+18) 0x18 its way (-0x19 facing left, as the original's 0xFFE7
 * half) and 0x088616EC (fighter, 0x10, or 0x36 with bit 7 of +386 set); else 0x08861848 (s0 kept, 0x20
 * frame). */
SFA_FUNC(08910F38, after_1550_3018_land_16ec) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); c->r[31] = 0x08910F4Cu; f_08911550(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08910F54u; f_08913018(c);
    ARG(0) = *W(c->r[16] + 100);
    c->r[5] = 0x80000000u;
    ARG(0) &= c->r[5];
    if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = 0x08910FF8u; f_08861848(c); frame_s0_out(c); return; }
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (int32_t)c->r[5] < (int32_t)ARG(0);
    if (c->r[5] == 0) { ARG(0) = c->r[16]; c->r[31] = 0x08910FE8u; f_08861848(c); frame_s0_out(c); return; }
    c->r[5] = *B(c->r[16] + 7);
    ARG(0) <<= 16;
    c->r[5] += 1;
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    *W(c->r[16] + 20) = ARG(0);
    *B(c->r[16] + 73) = 0;
    ARG(0) = c->r[16]; c->r[31] = 0x08910F9Cu; f_0887C614(c);
    c->r[5] = *B(c->r[16] + 11);
    ARG(0) = c->r[5] == 0 ? 0xFFE7u : 0x18u;
    c->r[5] = (uint32_t)S16(c->r[16] + 18);
    c->r[6] = (uint32_t)S8(c->r[16] + 386);
    ARG(0) = c->r[5] + ARG(0);
    *H(c->r[16] + 18) = (uint16_t)ARG(0);
    ARG(0) = 0x10;
    c->r[5] = c->r[6] & 0x80;
    if (c->r[5] != 0) ARG(0) = 0x36;
    c->r[5] = ARG(0);
    ARG(0) = c->r[16]; c->r[31] = 0x08910FD8u; f_088616EC(c);
    frame_s0_out(c);
}

void f_0886D678(Cpu *c); void f_08923864(Cpu *c);

/* (fighter): after its first step 0x0886D678; at it +7 = 1, it faces its +697 (+11), +235 = 1,
 * 0x08863114, 0x0886CA2C (fighter, +194) and 0x08861674 (fighter, +194 * 2, one more when (with +373 set
 * or +386 not above zero) the half for +194 in the table is below its +508, or (+373 clear, +386 above
 * zero) bit 0 of +290 is clear) (s0 kept, 0x20 frame). Two copies. */
static void first_ca2c_1674_by_508_290_at(Cpu *c, uint32_t table, const uint32_t *b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[31];
    int later = ARG(0) != 0;
    ARG(0) += 1;
    if (later) { ARG(0) = c->r[16]; c->r[31] = b[0]; f_0886D678(c); frame_s0_out(c); return; }
    c->r[5] = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = 1;
    *B(c->r[16] + 11) = (uint8_t)c->r[5];
    *B(c->r[16] + 235) = 1;
    ARG(0) = c->r[16]; c->r[31] = b[1]; f_08863114(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; c->r[31] = b[2]; f_0886CA2C(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    c->r[6] = (uint32_t)S8(c->r[16] + 373);
    ARG(0) = c->r[5] << 1;
    int by290 = 0;
    if (c->r[6] == 0) {
        c->r[6] = (uint32_t)S8(c->r[16] + 386);
        by290 = (int32_t)c->r[6] > 0;
    }
    int more;
    if (by290) {
        c->r[5] = *H(c->r[16] + 290) & 1;
        more = c->r[5] == 0;
    } else {
        c->r[6] = table;
        c->r[5] = *H(c->r[5] + c->r[5] + c->r[6]);
        c->r[6] = (uint32_t)S16(c->r[16] + 508);
        c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
        more = c->r[5] != 0;
    }
    if (more) ARG(0) += 1;
    c->r[5] = ARG(0) & 0xFFFF;
    ARG(0) = c->r[16]; c->r[31] = b[3]; f_08861674(c);
    frame_s0_out(c);
}
SFA_FUNC(0891868C, first_ca2c_1674_by_508_290) {
    static const uint32_t b[4] = { 0x08918744u, 0x089186C4u, 0x089186D0u, 0x08918734u };
    first_ca2c_1674_by_508_290_at(c, 0x08A6431Cu, b);
}
SFA_FUNC(08952D50, first_ca2c_1674_by_508_290_b) {
    static const uint32_t b[4] = { 0x08952E08u, 0x08952D88u, 0x08952D94u, 0x08952DF8u };
    first_ca2c_1674_by_508_290_at(c, 0x08A83032u, b);
}

/* (fighter): 0x08861848 until bit 7 of its +75 is set; then when 0x0886A6D4 (fighter, 0x34) answers, +7
 * = 3, it faces right (+11) when (with +373 set) it is past 0xC0 right of 0x08821330's answer, or (with
 * +373 clear and bits 0..1 of +362 set) bit 1 is set, and 0x088616EC (fighter, 0); else +7 one up and
 * 0x088616EC (fighter, 0x26) (s0 kept, 0x20 frame). */
SFA_FUNC(0891BAC0, by_75_a6d4_face_16ec_0_or_26) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] >= 0) { ARG(0) = c->r[16]; c->r[31] = 0x0891BAE0u; f_08861848(c); frame_s0_out(c); return; }
    ARG(0) = c->r[16];
    c->r[5] = 0x34; c->r[31] = 0x0891BAF4u; f_0886A6D4(c);
    int got = c->r[2] != 0;
    ARG(0) = 3;
    if (!got) {
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 0x26; c->r[31] = 0x0891BB14u; f_088616EC(c);
        frame_s0_out(c);
        return;
    }
    c->r[5] = (uint32_t)S8(c->r[16] + 373);
    *B(c->r[16] + 7) = 3;
    if (c->r[5] != 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x0891BB30u; f_08821330(c);
        ARG(0) = (uint32_t)S16(c->r[2] + 18);
        c->r[5] = (uint32_t)S16(c->r[16] + 18);
        ARG(0) += 0xC0;
        ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
        int past = ARG(0) != 0;
        ARG(0) = 1;
        *B(c->r[16] + 11) = past ? 1 : 0;
    } else {
        ARG(0) = *H(c->r[16] + 362);
        c->r[5] = ARG(0) & 3;
        ARG(0) &= 2;
        if (c->r[5] != 0) {
            int clear = ARG(0) == 0;
            ARG(0) = 1;
            *B(c->r[16] + 11) = clear ? 0 : 1;
        }
    }
    ARG(0) = c->r[16];
    c->r[5] = 0; c->r[31] = 0x0891BB88u; f_088616EC(c);
    frame_s0_out(c);
}

/* (obj): a new object 0x08822EAC (0x29, 2) owned by it (+88) with its +14, +12, +13, +38, +24 and facing
 * (+11), 0x31 ahead of it and 0x52 above it, its +86 and +164 (s0 kept, 0x20 frame). */
SFA_FUNC(0891EBE4, spawn_29_ahead) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 0x29;
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 2; c->r[31] = 0x0891EC00u; f_08822EAC(c);
    ARG(0) = c->r[2];
    if (ARG(0) == 0) { frame_s0_out(c); return; }
    *B(ARG(0) + 14) = *B(c->r[16] + 14);
    *B(ARG(0) + 12) = *B(c->r[16] + 12);
    *B(ARG(0) + 13) = *B(c->r[16] + 13);
    *H(ARG(0) + 38) = *H(c->r[16] + 38);
    c->r[5] = *H(c->r[16] + 24);
    *W(ARG(0) + 88) = c->r[16];
    *H(ARG(0) + 24) = (uint16_t)c->r[5];
    c->r[5] = *B(c->r[16] + 11);
    *B(ARG(0) + 11) = (uint8_t)c->r[5];
    c->r[5] = (uint32_t)S16(c->r[16] + 18);
    c->r[6] = *B(ARG(0) + 11);
    *H(ARG(0) + 18) = (uint16_t)c->r[5];
    c->r[7] = (uint32_t)S16(c->r[16] + 22);
    c->r[5] = (uint32_t)S16(ARG(0) + 18);
    *H(ARG(0) + 22) = (uint16_t)c->r[7];
    c->r[5] += c->r[6] != 0 ? 0x31u : 0xFFFFFFCFu;
    *H(ARG(0) + 18) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)S16(ARG(0) + 22) + 0x52;
    *H(ARG(0) + 22) = (uint16_t)c->r[5];
    c->r[5] = *H(c->r[16] + 86);
    *H(ARG(0) + 86) = (uint16_t)c->r[5];
    c->r[5] = *W(c->r[16] + 164);
    *W(ARG(0) + 164) = c->r[5];
    frame_s0_out(c);
}

/* (fighter): 0x08923864 unless its +77 is 2; at +77 = 1, +7 one up, 0x0886B144 (fighter, 0x4C with its
 * opponent's (+92) +698 set, else 0x4D), +100 cleared and its push (+96 -0x10000 and +104 0x500 facing
 * right, else 0x10000 and -0x500); then 0x08861848 and 0x0886E3CC (opponent, 7, 4) (s0, s1 kept, 0x20
 * frame). */
SFA_FUNC(08923798, by_77_b144_4c_push_e3cc) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(ARG(0) + 92);
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    c->r[6] = 2;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != c->r[6]) { ARG(0) = c->r[16]; c->r[31] = 0x089237C4u; f_08923864(c); }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    c->r[5] = 1;
    if (ARG(0) == c->r[5]) {
        ARG(0) = *B(c->r[16] + 7) + 1u;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = (uint32_t)S8(c->r[17] + 698);
        int set = ARG(0) != 0;
        ARG(0) = c->r[16];
        if (set) { c->r[5] = 0x4C; c->r[31] = 0x08923808u; f_0886B144(c); }
        else { c->r[5] = 0x4D; c->r[31] = 0x089237F8u; f_0886B144(c); }
        ARG(0) = *B(c->r[16] + 11);
        *W(c->r[16] + 100) = 0;
        if (ARG(0) != 0) {
            ARG(0) = 0xFFFF0000u;
            c->r[5] = 0x500;
        } else {
            ARG(0) = 0x10000;
            c->r[5] = 0xFFFFFB00u;
        }
        *W(c->r[16] + 96) = ARG(0);
        *W(c->r[16] + 104) = c->r[5];
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08923840u; f_08861848(c);
    ARG(0) = c->r[17];
    c->r[5] = 7;
    c->r[6] = 4; c->r[31] = 0x08923850u; f_0886E3CC(c);
    tail_s0_s1(c);
}

/* (fighter, step): 0x08861848 until bit 7 of its +75 is set; then when 0x0886A6D4 (fighter, step)
 * answers, +7 = 3, it faces left (+11 cleared) unless (with +373 set) it is past 0xC0 right of
 * 0x08821330's answer or (with +373 clear) bit 1 of +362 is clear, and 0x088616EC (fighter, 4); else +7
 * = 2 and 0x088616EC (fighter, 0x3B) (s0 kept, 0x20 frame). */
SFA_FUNC(08946558, by_75_a6d4_step_face_16ec_4) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[5] << 24;
    c->r[5] = (uint32_t)S8(c->r[16] + 75);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = (uint32_t)((int32_t)ARG(0) >> 24);
    if ((int32_t)c->r[5] >= 0) { ARG(0) = c->r[16]; c->r[31] = 0x08946618u; f_08861848(c); frame_s0_out(c); return; }
    c->r[5] = ARG(0);
    ARG(0) = c->r[16]; c->r[31] = 0x08946584u; f_0886A6D4(c);
    int got = c->r[2] != 0;
    ARG(0) = 3;
    if (!got) {
        ARG(0) = 2;
        *B(c->r[16] + 7) = 2;
        ARG(0) = c->r[16];
        c->r[5] = 0x3B; c->r[31] = 0x089465A0u; f_088616EC(c);
        frame_s0_out(c);
        return;
    }
    *B(c->r[16] + 7) = 3;
    ARG(0) = (uint32_t)S8(c->r[16] + 373);
    *B(c->r[16] + 11) = 0;
    if (ARG(0) != 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x089465C0u; f_08821330(c);
        ARG(0) = (uint32_t)S16(c->r[2] + 18);
        c->r[5] = (uint32_t)S16(c->r[16] + 18);
        ARG(0) += 0xC0;
        ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
        int past = ARG(0) != 0;
        ARG(0) = c->r[16];
        if (past) { ARG(0) = 1; *B(c->r[16] + 11) = 1; ARG(0) = c->r[16]; }
    } else {
        ARG(0) = *H(c->r[16] + 362) & 2;
        int set = ARG(0) != 0;
        ARG(0) = c->r[16];
        if (!set) { ARG(0) = 1; *B(c->r[16] + 11) = 1; ARG(0) = c->r[16]; }
    }
    c->r[5] = 4; c->r[31] = 0x08946608u; f_088616EC(c);
    frame_s0_out(c);
}

/* (fighter): +262 and +7 = 1, 0x0886CA2C (fighter, +194 + 7), 0x08837098, x (+18) 0x18 its way, +123
 * cleared, its speeds the four words for +194 at 0x08A7E878 (+96, +104, +100, +108), +82 = +194 + 1 and
 * 0x088616EC (fighter, +194 * 2 + 0x13) (s0 kept, 0x20 frame). */
SFA_FUNC(0895124C, start_leap_by_194_e878) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 1;
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    *B(c->r[16] + 262) = 1;
    *B(c->r[16] + 7) = 1;
    c->r[5] += 7;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x08951278u; f_0886CA2C(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08951280u; f_08837098(c);
    c->r[5] = *B(c->r[16] + 11);
    ARG(0) = c->r[5] != 0 ? 0x18u : 0xFFFFFFE8u;
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    c->r[6] = (uint32_t)S16(c->r[16] + 18);
    c->r[7] = c->r[5] << 2;
    ARG(0) = c->r[6] + ARG(0);
    c->r[6] = c->r[7] << 16;
    *H(c->r[16] + 18) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[6] >> 16) << 2;
    c->r[6] = 0x08A7E878u;
    *B(c->r[16] + 123) = 0;
    ARG(0) += c->r[6];
    *W(c->r[16] + 96) = *W(ARG(0));
    c->r[6] = *W(ARG(0) + 4);
    c->r[7] = c->r[5] + 1;
    *W(c->r[16] + 104) = c->r[6];
    c->r[6] = *W(ARG(0) + 8);
    c->r[5] <<= 1;
    *W(c->r[16] + 100) = c->r[6];
    ARG(0) = *W(ARG(0) + 12);
    c->r[5] += 0x13;
    *W(c->r[16] + 108) = ARG(0);
    *H(c->r[16] + 82) = (uint16_t)c->r[7];
    c->r[5] &= 0xFFFF;
    ARG(0) = c->r[16]; c->r[31] = 0x089512FCu; f_088616EC(c);
    frame_s0_out(c);
}

void f_0896A34C(Cpu *c);

/* (fighter): 0x08861848; at +77 = 1 0x0896A34C; at +77 = 2 +77 cleared and x (+18) 0x10 its way; then once
 * bit 7 of +75 is set +7 one up, +123 cleared, +96 the word for +194 at 0x08A8B830 and 0x088616EC
 * (fighter, +194 + 0x24); until then 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(08967E98, after_1848_by_77_a34c_nudge_16ec) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); c->r[31] = 0x08967EACu; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    c->r[5] = 1;
    if (ARG(0) == c->r[5]) { ARG(0) = c->r[16]; c->r[31] = 0x08967EC4u; f_0896A34C(c); }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    c->r[5] = 2;
    if (ARG(0) == c->r[5]) {
        c->r[5] = *B(c->r[16] + 11);
        *B(c->r[16] + 77) = 0;
        ARG(0) = (uint32_t)S16(c->r[16] + 18);
        ARG(0) += c->r[5] != 0 ? 0x10u : 0xFFFFFFF0u;
        *H(c->r[16] + 18) = (uint16_t)ARG(0);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) >= 0) { ARG(0) = c->r[16]; c->r[31] = 0x08967F0Cu; f_08861848(c); frame_s0_out(c); return; }
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    c->r[6] = 0x08A8B830u;
    ARG(0) = c->r[5] << 2;
    *B(c->r[16] + 123) = 0;
    ARG(0) += c->r[6];
    ARG(0) = *W(ARG(0));
    c->r[5] += 0x24;
    *W(c->r[16] + 96) = ARG(0);
    c->r[5] &= 0xFFFF;
    ARG(0) = c->r[16]; c->r[31] = 0x08967F4Cu; f_088616EC(c);
    frame_s0_out(c);
}

/* (fighter): 0x08861848 while its +77 is set; else in the air (+73 = 1), x (+16) by +96, +96 by +104,
 * +100 by +108 and y (+20) by the new +100; with +123 set +7 = 5, it stands on its floor (+132), +73
 * cleared and 0x08861674 (fighter, 0x1F); else once y (+22) is below the floor +7 = 6 and on the floor
 * (0x20 frame). */
SFA_FUNC(08972F30, arc_land_by_123_1674_1f) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] != 0) { c->r[31] = 0x08972F4Cu; f_08861848(c); frame_out(c); return; }
    c->r[5] = *W(ARG(0) + 16);
    c->r[6] = 1;
    c->r[7] = *W(ARG(0) + 96);
    *B(ARG(0) + 73) = 1;
    c->r[6] = *W(ARG(0) + 104);
    c->r[8] = *W(ARG(0) + 100);
    c->r[5] += c->r[7];
    c->r[9] = *W(ARG(0) + 108);
    *W(ARG(0) + 16) = c->r[5];
    c->r[5] = c->r[7] + c->r[6];
    *W(ARG(0) + 96) = c->r[5];
    c->r[5] = c->r[8] + c->r[9];
    c->r[6] = *W(ARG(0) + 20);
    *W(ARG(0) + 100) = c->r[5];
    c->r[5] = c->r[6] + c->r[5];
    c->r[6] = (uint32_t)S8(ARG(0) + 123);
    *W(ARG(0) + 20) = c->r[5];
    c->r[5] = (uint32_t)S16(ARG(0) + 132);
    if (c->r[6] != 0) {
        c->r[6] = 5;
        *B(ARG(0) + 7) = 5;
        *B(ARG(0) + 73) = 0;
        *H(ARG(0) + 22) = (uint16_t)c->r[5];
        *H(ARG(0) + 20) = 0;
        c->r[5] = 0x1F; c->r[31] = 0x08972FE8u; f_08861674(c);
        frame_out(c);
        return;
    }
    c->r[6] = (uint32_t)S16(ARG(0) + 22);
    c->r[6] = (int32_t)c->r[6] < (int32_t)c->r[5];
    int below = c->r[6] != 0;
    c->r[6] = 6;
    if (below) {
        *B(ARG(0) + 7) = 6;
        *B(ARG(0) + 73) = 0;
        *H(ARG(0) + 22) = (uint16_t)c->r[5];
        *H(ARG(0) + 20) = 0;
    }
    frame_out(c);
}

/* (fighter): +7 one up, +96 and +100 six 256ths of the way to its opponent (+92) (+100 plus 0x8C000),
 * +104 0, +108 -0x7000, facing the opponent (+11) and x (+18) 0x39 that way, y (+22) 0x13 up, and
 * 0x088616EC (fighter, 0x12) (0x20 frame). */
SFA_FUNC(08985AD4, leap_at_opponent_16ec_12) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 7);
    c->r[6] = *W(ARG(0) + 92);
    c->r[5] += 1;
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    c->r[5] = *W(c->r[6] + 16);
    c->r[7] = *W(ARG(0) + 16);
    c->r[5] -= c->r[7];
    c->r[7] = c->r[5] + c->r[5];
    c->r[5] += c->r[7];
    c->r[5] += c->r[5];
    c->r[7] = (uint32_t)((int32_t)c->r[5] >> 8);
    *W(ARG(0) + 96) = c->r[7];
    c->r[5] = *W(c->r[6] + 20);
    c->r[6] = *W(ARG(0) + 20);
    c->r[5] -= c->r[6];
    c->r[6] = c->r[5] + c->r[5];
    c->r[5] += c->r[6];
    c->r[5] += c->r[5];
    c->r[5] = (uint32_t)((int32_t)c->r[5] >> 8);
    c->r[6] = 0x90000;
    *W(ARG(0) + 100) = c->r[5];
    c->r[6] = 0x8C000;
    c->r[5] += c->r[6];
    *W(ARG(0) + 100) = c->r[5];
    c->r[6] = (uint32_t)S16(ARG(0) + 22);
    c->r[5] = 0xFFFF9000u;
    *W(ARG(0) + 104) = 0;
    *W(ARG(0) + 108) = 0xFFFF9000u;
    *B(ARG(0) + 11) = 0;
    c->r[5] = c->r[6] + 0x13;
    *H(ARG(0) + 22) = (uint16_t)c->r[5];
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = 0xFFFFFFC7u;
    if ((int32_t)c->r[7] >= 0) {
        c->r[5] = 1;
        *B(ARG(0) + 11) = 1;
        c->r[5] = 0x39;
    }
    c->r[7] = (uint32_t)S16(ARG(0) + 18);
    c->r[5] = c->r[7] + c->r[5];
    *H(ARG(0) + 18) = (uint16_t)c->r[5];
    c->r[5] = 0x12; c->r[31] = 0x08985B80u; f_088616EC(c);
    frame_out(c);
}

/* (fighter): +7 one up, it faces its +697 (+11), +235 = 1, 0x08863114, 0x0886CA2C (fighter, +194), then
 * 0x08861674 (fighter, +194 * 2 + 6, one more when the half for +194 at 0x08A9563E is below its +508), or
 * at +194 = 1 with bit 1 of +290 set +7 = 2 and (fighter, 0x1E) (s0, s1 kept, 0x20 frame). */
SFA_FUNC(08989B9C, face_ca2c_1674_by_563e_290) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = (uint32_t)S8(c->r[16] + 697);
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 1;
    *B(c->r[16] + 11) = (uint8_t)c->r[5];
    *B(c->r[16] + 235) = 1;
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x08989BD4u; f_08863114(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; c->r[31] = 0x08989BE0u; f_0886CA2C(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = 0x08A9563Eu;
    c->r[6] = (c->r[5] << 1) + 6;
    c->r[7] = c->r[5] + c->r[5] + ARG(0);
    ARG(0) = c->r[6] & 0xFFFF;
    c->r[6] = (uint32_t)S16(c->r[7]);
    c->r[7] = (uint32_t)S16(c->r[16] + 508);
    c->r[6] = (int32_t)c->r[6] < (int32_t)c->r[7];
    if (c->r[6] != 0) ARG(0) = (ARG(0) + 1) & 0xFFFF;
    int one = c->r[5] == c->r[17];
    c->r[5] = ARG(0);
    if (one) {
        c->r[5] = *H(c->r[16] + 290) & 2;
        int set = c->r[5] != 0;
        c->r[5] = ARG(0);
        if (set) {
            ARG(0) = 2;
            *B(c->r[16] + 7) = 2;
            ARG(0) = 0x1E;
            c->r[5] = 0x1E;
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08989C4Cu; f_08861674(c);
    tail_s0_s1(c);
}

void f_088D3B64(Cpu *c);

/* (fighter): +543 = 2, 0x08861848, +82 one down and below zero +237 cleared, +7 one up, 0x0886E294,
 * +573 the byte in the table for its answer (for +194 with +81 clear), its push (+96 0x90000 and +104
 * -0x8000 facing right, else -0x90000 and 0x8000) and 0x088616EC (fighter, 0x62) (s0 kept, 0x20 frame).
 * Two copies. */
static void count_82_e294_push_16ec_62_at(Cpu *c, uint32_t table, const uint32_t *b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 2;
    *B(c->r[16] + 543) = 2;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = b[0]; f_08861848(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
    c->r[5] = ARG(0) << 16;
    *H(c->r[16] + 82) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
    if ((int32_t)ARG(0) >= 0) { frame_s0_out(c); return; }
    ARG(0) = *B(c->r[16] + 7);
    *B(c->r[16] + 237) = 0;
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = c->r[16]; c->r[31] = b[1]; f_0886E294(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 81);
    ARG(0) = c->r[2];
    if (c->r[5] == 0) ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[5] = table;
    ARG(0) = (uint32_t)S8(ARG(0) + c->r[5]);
    c->r[5] = *B(c->r[16] + 11);
    *B(c->r[16] + 573) = (uint8_t)ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = 0x90000;
        c->r[5] = 0xFFFF8000u;
    } else {
        ARG(0) = 0xFFF70000u;
        c->r[5] = 0x8000;
    }
    *W(c->r[16] + 96) = ARG(0);
    *W(c->r[16] + 104) = c->r[5];
    ARG(0) = c->r[16];
    c->r[5] = 0x62; c->r[31] = b[2]; f_088616EC(c);
    frame_s0_out(c);
}
SFA_FUNC(08990BAC, count_82_e294_push_16ec_62) {
    static const uint32_t b[3] = { 0x08990BCCu, 0x08990C00u, 0x08990C5Cu };
    count_82_e294_push_16ec_62_at(c, 0x08A967BCu, b);
}
SFA_FUNC(08997104, count_82_e294_push_16ec_62_b) {
    static const uint32_t b[3] = { 0x08997124u, 0x08997158u, 0x089971B4u };
    count_82_e294_push_16ec_62_at(c, 0x08A989D8u, b);
}

/* (fighter): +543 = 2, 0x08861848, and unless bit 7 of its +77 is set, +237 cleared, +7 one up,
 * 0x0886E294, +573 the byte at 0x08A9889C for its answer (for +194 with +81 clear), in the air (+73 = 1)
 * and its speeds the four words for +194 at 0x08A988A0 (+96, +104, +100, +108) (s0 kept, 0x20 frame). */
SFA_FUNC(089960A8, after_1848_by_77_e294_leap_88a0) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 2;
    *B(c->r[16] + 543) = 2;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x089960C8u; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77) & 0x80;
    if (ARG(0) != 0) { frame_s0_out(c); return; }
    ARG(0) = *B(c->r[16] + 7);
    *B(c->r[16] + 237) = 0;
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = c->r[16]; c->r[31] = 0x089960F0u; f_0886E294(c);
    c->r[6] = (uint32_t)S8(c->r[16] + 81);
    c->r[5] = c->r[2];
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    if (c->r[6] == 0) c->r[5] = ARG(0);
    c->r[6] = 0x08A9889Cu;
    c->r[5] = *B(c->r[5] + c->r[6]);
    ARG(0) <<= 4;
    *B(c->r[16] + 573) = (uint8_t)c->r[5];
    c->r[5] = 0x08A988A0u;
    c->r[6] = 1;
    *B(c->r[16] + 73) = 1;
    ARG(0) += c->r[5];
    *W(c->r[16] + 96) = *W(ARG(0));
    *W(c->r[16] + 104) = *W(ARG(0) + 4);
    c->r[5] = *W(ARG(0) + 8);
    *W(c->r[16] + 100) = c->r[5];
    ARG(0) = *W(ARG(0) + 12);
    *W(c->r[16] + 108) = ARG(0);
    frame_s0_out(c);
}

/* (fighter): 0x08861848 until bit 7 of its +75 is set (or, for the first copy, while +75 is above zero);
 * then when 0x0886A6D4 (fighter, kind) answers, +7 = 3, it faces right (+11) when (with +373 set) it is
 * past 0xC0 right of 0x08821330's answer, or (with +373 clear and bits 0..1 of +362 set) bit 1 is clear,
 * and 0x088616EC (fighter, step); else +7 one up and 0x088616EC (fighter, 0x31) (s0 kept, 0x20 frame).
 * Two copies. */
static void by_75_a6d4_face_16ec_at(Cpu *c, int le0, uint32_t kind, uint32_t step, const uint32_t *b) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    int go = le0 ? (int32_t)c->r[5] <= 0 : (int32_t)c->r[5] < 0;
    if (!go) { ARG(0) = c->r[16]; c->r[31] = b[0]; f_08861848(c); frame_s0_out(c); return; }
    ARG(0) = c->r[16];
    c->r[5] = kind; c->r[31] = b[1]; f_0886A6D4(c);
    int got = c->r[2] != 0;
    ARG(0) = 3;
    if (!got) {
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 0x31; c->r[31] = b[2]; f_088616EC(c);
        frame_s0_out(c);
        return;
    }
    c->r[5] = (uint32_t)S8(c->r[16] + 373);
    *B(c->r[16] + 7) = 3;
    if (c->r[5] != 0) {
        ARG(0) = c->r[16]; c->r[31] = b[3]; f_08821330(c);
        ARG(0) = (uint32_t)S16(c->r[2] + 18);
        c->r[5] = (uint32_t)S16(c->r[16] + 18);
        ARG(0) += 0xC0;
        ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
        int past = ARG(0) != 0;
        ARG(0) = 1;
        *B(c->r[16] + 11) = past ? 1 : 0;
    } else {
        ARG(0) = *H(c->r[16] + 362);
        c->r[5] = ARG(0) & 3;
        ARG(0) &= 2;
        if (c->r[5] != 0) {
            int clear = ARG(0) == 0;
            ARG(0) = 1;
            *B(c->r[16] + 11) = clear ? 1 : 0;
        }
    }
    ARG(0) = c->r[16];
    c->r[5] = step; c->r[31] = b[4]; f_088616EC(c);
    frame_s0_out(c);
}
SFA_FUNC(089A1740, by_75_a6d4_face_16ec_33) {
    static const uint32_t b[5] = { 0x089A1760u, 0x089A1774u, 0x089A1794u, 0x089A17B0u, 0x089A1808u };
    by_75_a6d4_face_16ec_at(c, 1, 1, 0x33, b);
}
SFA_FUNC(089A1A60, by_75_a6d4_face_16ec_34) {
    static const uint32_t b[5] = { 0x089A1A80u, 0x089A1A94u, 0x089A1AB4u, 0x089A1AD0u, 0x089A1B28u };
    by_75_a6d4_face_16ec_at(c, 0, 2, 0x34, b);
}

/* (obj): +4 one up, +5 and +78 cleared, +1 = 1, 0x088D3B64 (obj, 0x08AA4010, 5), it takes its owner's
 * (+88) position (+16, +20), +12, +13, +11, +337 (+86) and +164, and +170, +171 = 1 (s0, s1 kept, 0x20
 * frame). */
SFA_FUNC(089B7C7C, start_3b64_copy_owner) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 4);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(c->r[16] + 88);
    ARG(0) += 1;
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    ARG(0) = 1;
    *B(c->r[16] + 5) = 0;
    *B(c->r[16] + 1) = 1;
    *B(c->r[16] + 78) = 0;
    ARG(0) = c->r[16];
    c->r[6] = 5;
    *W(c->r[29] + 24) = c->r[31];
    c->r[5] = 0x08AA4010u; c->r[31] = 0x089B7CC4u; f_088D3B64(c);
    ARG(0) = *W(c->r[17] + 0x10);
    c->r[5] = c->r[16] + 0x10;
    c->r[6] = c->r[17] + 0x14;
    *W(c->r[5]) = ARG(0);
    c->r[5] = *W(c->r[6]);
    ARG(0) = c->r[16] + 0x14;
    *W(ARG(0)) = c->r[5];
    *B(c->r[16] + 12) = *B(c->r[17] + 12);
    *B(c->r[16] + 13) = *B(c->r[17] + 13);
    *B(c->r[16] + 11) = *B(c->r[17] + 11);
    ARG(0) = (uint32_t)S8(c->r[17] + 337);
    *H(c->r[16] + 86) = (uint16_t)ARG(0);
    ARG(0) = *W(c->r[17] + 164);
    c->r[5] = 1;
    *W(c->r[16] + 164) = ARG(0);
    *B(c->r[16] + 170) = 1;
    *B(c->r[16] + 171) = 1;
    tail_s0_s1(c);
}

void f_08823338(Cpu *c); void f_088214E8(Cpu *c);

/* (fighter): 0x08861848 until bit 7 of its +75 is set; then when 0x0886A6D4 (fighter, 0x27) answers, +7
 * one up, it faces right (+11) when (with +373 set) it is past 0xC0 right of 0x08821330's answer, or
 * (with +373 clear and bits 0..1 of +362 set) bit 1 is clear, and 0x088616EC (fighter, 2); else +7 = 3
 * and 0x088616EC (fighter, 0x46) (s0 kept, 0x20 frame). */
SFA_FUNC(089BD71C, by_75_a6d4_27_face_16ec_2) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] >= 0) { ARG(0) = c->r[16]; c->r[31] = 0x089BD73Cu; f_08861848(c); frame_s0_out(c); return; }
    ARG(0) = c->r[16];
    c->r[5] = 0x27; c->r[31] = 0x089BD750u; f_0886A6D4(c);
    int got = c->r[2] != 0;
    ARG(0) = 3;
    if (!got) {
        *B(c->r[16] + 7) = 3;
        ARG(0) = c->r[16];
        c->r[5] = 0x46; c->r[31] = 0x089BD768u; f_088616EC(c);
        frame_s0_out(c);
        return;
    }
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = (uint32_t)S8(c->r[16] + 373);
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x089BD78Cu; f_08821330(c);
        ARG(0) = (uint32_t)S16(c->r[2] + 18);
        c->r[5] = (uint32_t)S16(c->r[16] + 18);
        ARG(0) += 0xC0;
        ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
        int past = ARG(0) != 0;
        ARG(0) = 1;
        *B(c->r[16] + 11) = past ? 1 : 0;
    } else {
        ARG(0) = *H(c->r[16] + 362);
        c->r[5] = ARG(0) & 3;
        ARG(0) &= 2;
        if (c->r[5] != 0) {
            int clear = ARG(0) == 0;
            ARG(0) = 1;
            *B(c->r[16] + 11) = clear ? 1 : 0;
        }
    }
    ARG(0) = c->r[16];
    c->r[5] = 2; c->r[31] = 0x089BD7E4u; f_088616EC(c);
    frame_s0_out(c);
}

/* (round): the screen pieces: 0x08823338 (0x16, 6) and (0x16, 5), new objects 0x08822EAC (0x80, 0),
 * (0x81, 0), (0x81, 1), (0x81, 2), (0x80, 1), (0x81, 5) and (0x80, 7) (the last kept at 0x08B01F80), and
 * with the byte at 0x08E75982 at 3 and the round's +150 clear 0x08823338 (0x16, 1) placed at (8, 0xC0)
 * with +14 = 0xA8 and +26 = 0x70 (s0 kept, 0x20 frame). */
SFA_FUNC(0883B2F0, round_screen_pieces) {
    static const uint32_t kind[7] = { 0x80, 0x81, 0x81, 0x81, 0x80, 0x81, 0x80 };
    static const uint32_t sub[7] = { 0, 0, 1, 2, 1, 5, 7 };
    static const uint32_t ra[7] = { 0x0883B324u, 0x0883B330u, 0x0883B33Cu, 0x0883B348u, 0x0883B354u,
                                    0x0883B360u, 0x0883B36Cu };
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 0x16;
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 6; c->r[31] = 0x0883B30Cu; f_08823338(c);
    ARG(0) = 0x16;
    c->r[5] = 5; c->r[31] = 0x0883B318u; f_08823338(c);
    for (int k = 0; k < 7; k++) {
        ARG(0) = kind[k];
        c->r[5] = sub[k]; c->r[31] = ra[k]; f_08822EAC(c);
    }
    ARG(0) = 0x08B01F60u;
    c->r[5] = 0x08E70000u;
    *W(ARG(0) + 32) = c->r[2];
    c->r[5] = (uint32_t)S8(0x08E75982u);
    ARG(0) = 3;
    if (c->r[5] == ARG(0)) {
        ARG(0) = (uint32_t)S8(c->r[16] + 150);
        int set = ARG(0) != 0;
        ARG(0) = 0x16;
        if (!set) {
            c->r[5] = 1; c->r[31] = 0x0883B3A4u; f_08823338(c);
            ARG(0) = 8;
            c->r[5] = 0xC0;
            *H(c->r[2] + 6) = 8;
            ARG(0) = 0xA8;
            *H(c->r[2] + 10) = 0xC0;
            c->r[5] = 0x70;
            *H(c->r[2] + 14) = 0xA8;
            *H(c->r[2] + 26) = 0x70;
        }
    }
    frame_s0_out(c);
}

/* (effect): every fourth frame (+82) its frame +112 steps (0..3), then each entry of its list (+156, six
 * bytes, up to a -1 in the halves at 0x09524A98) takes the byte at 0x08A12A6C for the frame (+4 more for
 * entries with bit 7 set), the entry after the last flagged (bit 15); then 0x088215C4 (0x20 frame). */
SFA_FUNC(08840A0C, effect_frames_2a6c) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S16(ARG(0) + 82);
    c->r[7] = 0x09520000u;
    *W(c->r[29] + 16) = c->r[31];
    c->r[7] = 0x09524A98u;
    if (c->r[5] == 0) {
        c->r[5] = (uint32_t)S16(ARG(0) + 112) + 1;
        c->r[6] = 3;
        *H(ARG(0) + 112) = (uint16_t)c->r[5];
        *H(ARG(0) + 82) = 3;
        c->r[5] = (uint32_t)S16(ARG(0) + 112);
        c->r[5] = (int32_t)c->r[5] < 4;
        if (c->r[5] == 0) *H(ARG(0) + 112) = 0;
    } else {
        c->r[5] -= 1;
        *H(ARG(0) + 82) = (uint16_t)c->r[5];
    }
    c->r[5] = *W(ARG(0) + 156);
    c->r[6] = 0xFFFFFFFFu;
    c->r[8] = c->r[5] - 6;
    c->r[5] = 0x08A10000u;
    c->r[8] += 6;
    c->r[7] -= 2;
    c->r[5] = 0x08A12A6Cu;
    for (;;) {
        c->r[10] = c->r[8];
        c->r[7] += 2;
        c->r[8] = (uint32_t)S16(c->r[7]);
        if (c->r[8] == c->r[6]) break;
        c->r[9] = (uint32_t)S16(ARG(0) + 112);
        c->r[11] = c->r[8] & 0x80;
        c->r[9] += c->r[5];
        c->r[8] = c->r[10] + 6;
        c->r[9] = (uint32_t)S8(c->r[9]);
        if (c->r[11] != 0) c->r[9] += 4;
        *H(c->r[10] + 4) = (uint16_t)c->r[9];
    }
    c->r[5] = *H(c->r[10] + 4) | 0x8000;
    *H(c->r[10] + 4) = (uint16_t)c->r[5]; c->r[31] = 0x08840AC0u; f_088215C4(c);
    frame_out(c);
}

/* (obj): with the round's bytes at 0x092E124D and 0x092E125C clear, 0x08821044 and 0x088219B0; once
 * within 0x30 of 0xA8 right of the object at 0x092E88A0, sub-step 2, 0 (+5, +6), +82 = 0x78 plus
 * 0x08821368 & 0x3F, +112, +135 and its speeds cleared; then 0x088214E8 (obj, 0x180) (s0, s1 kept, 0x20
 * frame). */
SFA_FUNC(08853128, near_88a0_wait_14e8) {
    c->r[29] -= 0x20;
    c->r[5] = 0x092E1228u;
    c->r[6] = (uint32_t)S8(c->r[5] + 37);
    c->r[5] = (uint32_t)S8(c->r[5] + 52);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 0x092F0000u;
    c->r[5] = c->r[6] | c->r[5];
    c->r[17] = 0x092E88A0u;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x08853164u; f_08821044(c);
        ARG(0) = c->r[16]; c->r[31] = 0x0885316Cu; f_088219B0(c);
    }
    ARG(0) = (uint32_t)S16(c->r[17] + 18);
    c->r[5] = (uint32_t)S16(c->r[16] + 18);
    c->r[17] = ARG(0) - c->r[5] + 0xA8;
    if ((int32_t)c->r[17] < 0) c->r[17] = 0 - c->r[17];
    c->r[17] &= 0xFFFF;
    ARG(0) = (int32_t)c->r[17] < 48;
    int near = ARG(0) != 0;
    ARG(0) = c->r[16];
    if (near) {
        ARG(0) = 2;
        *B(c->r[16] + 5) = 2;
        *B(c->r[16] + 6) = 0; c->r[31] = 0x088531ACu; f_08821368(c);
        ARG(0) = (c->r[2] & 0x3F) + 0x78;
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
        *H(c->r[16] + 112) = 0;
        *B(c->r[16] + 135) = 0;
        *W(c->r[16] + 96) = 0;
        *W(c->r[16] + 104) = 0;
        *W(c->r[16] + 100) = 0;
        *W(c->r[16] + 108) = 0;
        ARG(0) = c->r[16];
    }
    c->r[5] = 0x180; c->r[31] = 0x088531DCu; f_088214E8(c);
    tail_s0_s1(c);
}

/* (obj): +4 one up, +148 = 3, +86 = 8, +20, +16, +38, +15, +14, +11 and +9 cleared, +24 = 7, y (+22)
 * 0x88, x (+18) 0x124 with its owner's (+92) +337 set (else 0x60), +84 0x233 + the difference of the
 * two settings bytes at 0x09517A50 and 0x09517A2A (or 0x09517A28 and 0x09517A52), +12 = 1 and +13 = 3
 * (leaf). */
SFA_FUNC(08884160, setup_by_side_settings_84) {
    c->r[5] = *B(ARG(0) + 4) + 1u;
    c->r[6] = 3;
    *B(ARG(0) + 4) = (uint8_t)c->r[5];
    c->r[5] = 8;
    *W(ARG(0) + 148) = 3;
    *H(ARG(0) + 86) = 8;
    *H(ARG(0) + 20) = 0;
    *H(ARG(0) + 16) = 0;
    *H(ARG(0) + 38) = 0;
    *B(ARG(0) + 15) = 0;
    *B(ARG(0) + 14) = 0;
    *B(ARG(0) + 13) = 0;
    *B(ARG(0) + 11) = 0;
    c->r[5] = 7;
    *B(ARG(0) + 9) = 0;
    *H(ARG(0) + 24) = 7;
    c->r[5] = *W(ARG(0) + 92);
    *B(ARG(0) + 12) = 0;
    c->r[6] = 0x88;
    *H(ARG(0) + 22) = 0x88;
    c->r[7] = (uint32_t)S8(c->r[5] + 337);
    c->r[6] = 0x09517A50u;
    c->r[5] = 0x09517A28u;
    if (c->r[7] != 0) {
        c->r[7] = 0x124;
        *H(ARG(0) + 18) = 0x124;
        c->r[6] = (uint32_t)S8(c->r[6]);
        c->r[5] = (uint32_t)S8(c->r[5] + 2);
        c->r[5] = c->r[6] - c->r[5] + 0x233;
    } else {
        c->r[7] = 0x60;
        *H(ARG(0) + 18) = 0x60;
        c->r[5] = (uint32_t)S8(c->r[5]);
        c->r[6] = (uint32_t)S8(c->r[6] + 2);
        c->r[5] = c->r[5] - c->r[6] + 0x233;
    }
    c->r[6] = 1;
    *H(ARG(0) + 84) = (uint16_t)c->r[5];
    c->r[5] = 3;
    *B(ARG(0) + 12) = 1;
    *B(ARG(0) + 13) = 3;
}

/* (effect): +128 one up, +93 = 1, kind 7 (+55), +56, +1, +3 and +131 cleared, +136 = 0x80, at x 0xD8 (+6)
 * and y 0xD2 less its +92 * 32 (0x10 more up at +92 = 4), +12 and +24 cleared, +14 = 0x9C, +26 = 0x18 and
 * the bytes +36..+39, +42..+45 and +48..+51 = 0xC0 (leaf). */
SFA_FUNC(0888B09C, effect_7_row_by_92) {
    c->r[5] = *B(ARG(0) + 128) + 1u;
    c->r[6] = 1;
    *B(ARG(0) + 128) = (uint8_t)c->r[5];
    c->r[5] = 7;
    *B(ARG(0) + 93) = 1;
    *B(ARG(0) + 55) = 7;
    *B(ARG(0) + 56) = 0;
    *B(ARG(0) + 1) = 0;
    c->r[5] = *B(ARG(0) + 92);
    c->r[6] = 0x80;
    *B(ARG(0) + 3) = 0;
    c->r[7] = 0xD8;
    *B(ARG(0) + 136) = 0x80;
    *H(ARG(0) + 6) = 0xD8;
    c->r[6] = c->r[5] << 5;
    c->r[7] = 0xD2;
    c->r[6] = c->r[7] - c->r[6];
    *H(ARG(0) + 10) = (uint16_t)c->r[6];
    c->r[6] = 4;
    int four = c->r[5] == c->r[6];
    c->r[5] = 0x9C;
    if (four) {
        c->r[5] = (uint32_t)S16(ARG(0) + 10) - 0x10;
        *H(ARG(0) + 10) = (uint16_t)c->r[5];
        c->r[5] = 0x9C;
    }
    *H(ARG(0) + 12) = 0;
    *H(ARG(0) + 14) = 0x9C;
    c->r[5] = 0x18;
    *H(ARG(0) + 24) = 0;
    *H(ARG(0) + 26) = 0x18;
    c->r[5] = 0xC0;
    *B(ARG(0) + 131) = 0;
    for (int k = 3; k >= 0; k--) *B(ARG(0) + 36 + k) = 0xC0;
    for (int k = 3; k >= 0; k--) *B(ARG(0) + 42 + k) = 0xC0;
    for (int k = 3; k >= 0; k--) *B(ARG(0) + 48 + k) = 0xC0;
}

void f_088A0588(Cpu *c); void f_088EB790(Cpu *c);

/* (obj, source): 0x088A0588 when the source's +1 is clear; with the source's opponent's (+92) +338 at
 * 0x1C it takes the source's +11, +12, +13 + 0xC, spot (+18, +22) and +24, +1 = 1, and on a new +36 runs
 * 0x0882196C (obj, the word at 0x08A289A0 + 0x130); else 0x088A0588 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(0889FE10, follow_source_by_338_1c) {
    c->r[29] -= 0x20;
    c->r[6] = *B(c->r[5] + 1);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = ARG(0);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = c->r[5];
    if (c->r[6] == 0) { ARG(0) = c->r[17]; c->r[31] = 0x0889FE38u; f_088A0588(c); }
    ARG(0) = *W(c->r[16] + 92);
    c->r[5] = 0x1C;
    ARG(0) = (uint32_t)S8(ARG(0) + 338);
    if (ARG(0) != c->r[5]) { ARG(0) = c->r[17]; c->r[31] = 0x0889FEC4u; f_088A0588(c); tail_s0_s1(c); return; }
    *B(c->r[17] + 11) = *B(c->r[16] + 11);
    *B(c->r[17] + 12) = *B(c->r[16] + 12);
    c->r[5] = *B(c->r[16] + 13) + 0xCu;
    *B(c->r[17] + 13) = (uint8_t)c->r[5];
    c->r[5] = (uint32_t)S16(c->r[16] + 18);
    c->r[6] = 1;
    *H(c->r[17] + 18) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    *H(c->r[17] + 22) = (uint16_t)c->r[5];
    c->r[5] = *H(c->r[16] + 24);
    c->r[7] = *H(c->r[17] + 36);
    *H(c->r[17] + 24) = (uint16_t)c->r[5];
    *B(c->r[17] + 1) = 1;
    if (ARG(0) != c->r[7]) {
        ARG(0) = (uint32_t)((int32_t)(ARG(0) << 24) >> 24);
        *H(c->r[17] + 36) = (uint16_t)ARG(0);
        ARG(0) = 0x08A28950u;
        c->r[5] = *W(ARG(0) + 80);
        ARG(0) = c->r[17];
        c->r[5] += 0x130; c->r[31] = 0x0889FEB4u; f_0882196C(c);
    }
    tail_s0_s1(c);
}

/* (the tail of a menu draw; s0 and s1 two texts, s6 a pick, s7 the settings): 0x0880A6CC (s1, 1, 0x80,
 * 0x80, 0xA), (s0, 1, 0x80, 0x98, 0xB at pick 4 else 0xA), (0x089FF938, 2, 0x78, 5, 0xB) and (the text
 * for the settings' +79 at 0x08A37AAC, 1, 0xE0, 0x80, 0xB); then the caller's s0..s7 and ra back and its
 * 0x50 frame gone. */
SFA_FUNC(088B7C38, menu_tail_texts_7aac) {
    ARG(0) = c->r[17];
    c->r[5] = 1;
    c->r[6] = 0x80;
    c->r[7] = 0x80;
    c->r[8] = 0xA; c->r[31] = 0x088B7C50u; f_0880A6CC(c);
    ARG(0) = 4;
    int four = c->r[22] == ARG(0);
    ARG(0) = c->r[16];
    c->r[5] = 1;
    c->r[6] = 0x80;
    c->r[7] = 0x98;
    if (four) { c->r[8] = 0xB; c->r[31] = 0x088B7C74u; f_0880A6CC(c); }
    else { c->r[8] = 0xA; c->r[31] = 0x088B7C94u; f_0880A6CC(c); }
    c->r[5] = 2;
    c->r[6] = 0x78;
    c->r[7] = 5;
    c->r[8] = 0xB;
    ARG(0) = 0x089FF938u; c->r[31] = 0x088B7CB0u; f_0880A6CC(c);
    ARG(0) = (uint32_t)S8(c->r[23] + 79);
    c->r[5] = 0x08A37AACu;
    ARG(0) = *W((ARG(0) << 2) + c->r[5]);
    c->r[5] = 1;
    c->r[6] = 0xE0;
    c->r[7] = 0x80;
    c->r[8] = 0xB; c->r[31] = 0x088B7CDCu; f_0880A6CC(c);
    for (int k = 0; k < 8; k++) c->r[16 + k] = *W(c->r[29] + 32 + 4 * k);
    c->r[31] = *W(c->r[29] + 64);
    c->r[29] += 0x50;
}

/* (obj): +38, +15, +11, +14 and +9 cleared, +4 one up, +12 = -1, +13 = 1, +24 = 7, +84 the byte and x
 * (+18) the half for its kind (+3) in the two tables, y (+22) 0xD0, +86 = 0x12, +148 = 3, +164 cleared and
 * 0x0880AEA8 (0, the word at 0x092D9E48, 0, 0, 0x10) (0x30 frame). Two copies. */
static void setup_by_kind_aea8_at(Cpu *c, uint32_t bytes, uint32_t halves, uint32_t ra) {
    c->r[29] -= 0x30;
    c->r[5] = *B(ARG(0) + 4);
    *H(ARG(0) + 38) = 0;
    c->r[5] += 1;
    *B(ARG(0) + 4) = (uint8_t)c->r[5];
    *B(ARG(0) + 15) = 0;
    *B(ARG(0) + 11) = 0;
    *B(ARG(0) + 14) = 0;
    c->r[5] = 0xFFFFFFFFu;
    *B(ARG(0) + 9) = 0;
    c->r[6] = 1;
    *B(ARG(0) + 12) = 0xFF;
    *B(ARG(0) + 13) = 1;
    c->r[5] = 7;
    c->r[6] = *B(ARG(0) + 3);
    *H(ARG(0) + 24) = 7;
    c->r[5] = bytes;
    c->r[5] = *B(c->r[6] + c->r[5]) & 0xFF;
    *H(ARG(0) + 84) = (uint16_t)c->r[5];
    c->r[6] += c->r[6];
    c->r[5] = halves;
    c->r[5] = (uint32_t)S16(c->r[6] + c->r[5]);
    c->r[6] = 0xD0;
    *H(ARG(0) + 18) = (uint16_t)c->r[5];
    c->r[5] = 0x12;
    *H(ARG(0) + 22) = 0xD0;
    c->r[6] = 3;
    *H(ARG(0) + 86) = 0x12;
    *W(ARG(0) + 148) = 3;
    *W(ARG(0) + 164) = 0;
    ARG(0) = 0x092D9E00u;
    c->r[5] = *W(ARG(0) + 72);
    ARG(0) = 0;
    c->r[6] = 0;
    c->r[7] = 0;
    *W(c->r[29] + 32) = c->r[31];
    c->r[8] = 0x10; c->r[31] = ra; f_0880AEA8(c);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}
SFA_FUNC(088C0440, setup_by_kind_b47e_aea8) { setup_by_kind_aea8_at(c, 0x08A3B47Eu, 0x08A3B478u, 0x088C04F0u); }
SFA_FUNC(088C1854, setup_by_kind_b862_aea8) { setup_by_kind_aea8_at(c, 0x08A3B862u, 0x08A3B870u, 0x088C1904u); }

/* (the tail of a menu item; a0 the menu, a1 the level, s0 the item): the texts at the words 0x08A3F69C
 * (level below 2, at 0x90, 0x70) or 0x08A3F6A0 (level 2, at 0x70, 0x80) drawn by 0x0880A6CC in colour
 * 0xB when the menu's +46 picks them (1, 2), else 0xA; then +129 = 1 and +93 cleared unless 0x088EB790
 * (3) answers; then the caller's s0 and ra back and its 0x30 frame gone. */
SFA_FUNC(088EB944, menu_item_tail_f698) {
    int32_t n = (int32_t)c->r[5];
    c->r[6] = n < 2;
    c->r[5] = n < 3;
    if (c->r[6] != 0) {
        c->r[5] = (uint32_t)S8(ARG(0) + 46);
        c->r[6] = 1;
        int hit = c->r[5] == c->r[6];
        ARG(0) = *W(0x08A3F69Cu);
        c->r[5] = 2;
        c->r[6] = 0x90;
        c->r[7] = 0x70;
        if (hit) { c->r[8] = 0xB; c->r[31] = 0x088EB9D4u; f_0880A6CC(c); }
        else { c->r[8] = 0xA; c->r[31] = 0x088EB9F0u; f_0880A6CC(c); }
    } else if (c->r[5] != 0) {
        c->r[5] = (uint32_t)S8(ARG(0) + 46);
        c->r[6] = 2;
        int hit = c->r[5] == c->r[6];
        ARG(0) = *W(0x08A3F6A0u);
        c->r[5] = 2;
        c->r[6] = 0x70;
        c->r[7] = 0x80;
        if (hit) { c->r[8] = 0xB; c->r[31] = 0x088EBA20u; f_0880A6CC(c); }
        else { c->r[8] = 0xA; c->r[31] = 0x088EBA3Cu; f_0880A6CC(c); }
    }
    ARG(0) = 3; c->r[31] = 0x088EBA44u; f_088EB790(c);
    int busy = c->r[2] != 0;
    ARG(0) = 1;
    if (!busy) {
        *B(c->r[16] + 129) = 1;
        *B(c->r[16] + 93) = 0;
    }
    c->r[16] = *W(c->r[29] + 32);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}

/* (fighter): at its first step (+7 clear) +262 and +7 = 1, +96 the word for +194 in the table (turned
 * round facing left), 0x0886CA2C (fighter, +194 + 5), 0x08837098 and 0x088616EC (fighter, +194 + 0x30);
 * later 0x0886469C once bit 7 of +75 is set, until then x (+16) by +96 while +77 is set and 0x08861848
 * (s0 kept, 0x20 frame). Two copies. */
static void start_slide_or_469c_at(Cpu *c, uint32_t table, const uint32_t *b) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 7);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        c->r[5] = 1;
        ARG(0) = (uint32_t)S8(c->r[16] + 194);
        *B(c->r[16] + 262) = 1;
        *B(c->r[16] + 7) = 1;
        c->r[6] = table;
        c->r[5] = *W((ARG(0) << 2) + c->r[6]);
        c->r[6] = *B(c->r[16] + 11);
        *W(c->r[16] + 96) = c->r[5];
        if (c->r[6] == 0) {
            c->r[5] = 0 - *W(c->r[16] + 96);
            *W(c->r[16] + 96) = c->r[5];
        }
        c->r[5] = ARG(0) + 5;
        ARG(0) = c->r[16]; c->r[31] = b[0]; f_0886CA2C(c);
        ARG(0) = c->r[16]; c->r[31] = b[1]; f_08837098(c);
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        ARG(0) = c->r[16];
        c->r[5] = (c->r[5] + 0x30) & 0xFFFF; c->r[31] = b[2]; f_088616EC(c);
        frame_s0_out(c);
        return;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) { ARG(0) = c->r[16]; c->r[31] = b[3]; f_0886469C(c); frame_s0_out(c); return; }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = *W(c->r[16] + 16);
        c->r[5] = *W(c->r[16] + 96);
        ARG(0) += c->r[5];
        *W(c->r[16] + 16) = ARG(0);
    }
    ARG(0) = c->r[16]; c->r[31] = b[4]; f_08861848(c);
    frame_s0_out(c);
}
SFA_FUNC(08903414, start_slide_1578_or_469c) {
    static const uint32_t b[5] = { 0x08903474u, 0x0890347Cu, 0x08903490u, 0x089034ACu, 0x089034D4u };
    start_slide_or_469c_at(c, 0x08A51578u, b);
}
SFA_FUNC(08950F04, start_slide_e850_or_469c) {
    static const uint32_t b[5] = { 0x08950F64u, 0x08950F6Cu, 0x08950F80u, 0x08950F9Cu, 0x08950FC4u };
    start_slide_or_469c_at(c, 0x08A7E850u, b);
}

void f_08913018(Cpu *c); void f_0886D468(Cpu *c); void f_088370D8(Cpu *c); void f_0887D144(Cpu *c);

/* (fighter): 0x08913018; falling (+100 negative) to below its floor (+132), +7 one up, y on the floor,
 * +73 cleared, the round's byte at 0x092E124B = 0x40, 0x0886B68C (fighter, 0x5E), 0x0886E3CC (fighter,
 * 0xA, 0x14) and (its opponent (+92), 0xA, 0x14) and 0x088616EC (fighter, 4); else 0x08861848 (s0, s1
 * kept, 0x20 frame). */
SFA_FUNC(08912E10, after_3018_land_b68c_5e_e3cc) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 92); c->r[31] = 0x08912E2Cu; f_08913018(c);
    ARG(0) = *W(c->r[16] + 100);
    c->r[5] = 0x80000000u;
    ARG(0) &= c->r[5];
    if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = 0x08912ED4u; f_08861848(c); tail_s0_s1(c); return; }
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (int32_t)c->r[5] < (int32_t)ARG(0);
    if (c->r[5] == 0) { ARG(0) = c->r[16]; c->r[31] = 0x08912EC4u; f_08861848(c); tail_s0_s1(c); return; }
    c->r[5] = *B(c->r[16] + 7);
    ARG(0) <<= 16;
    c->r[5] += 1;
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    *W(c->r[16] + 20) = ARG(0);
    c->r[5] = 0x092E1228u;
    *B(c->r[16] + 73) = 0;
    ARG(0) = 0x40;
    *B(c->r[5] + 35) = 0x40;
    ARG(0) = c->r[16];
    c->r[5] = 0x5E; c->r[31] = 0x08912E88u; f_0886B68C(c);
    ARG(0) = c->r[16];
    c->r[5] = 0xA;
    c->r[6] = 0x14; c->r[31] = 0x08912E98u; f_0886E3CC(c);
    ARG(0) = c->r[17];
    c->r[5] = 0xA;
    c->r[6] = 0x14; c->r[31] = 0x08912EA8u; f_0886E3CC(c);
    ARG(0) = c->r[16];
    c->r[5] = 4; c->r[31] = 0x08912EB4u; f_088616EC(c);
    tail_s0_s1(c);
}

/* (fighter): when its +77 is set, +77 cleared, the round's byte at 0x092E124B = 0x18 and 0x0886B68C
 * (fighter, 0x5B); then once bit 7 of +75 is set +7 one up, in the air (+73 = 1), 0x0886B144 (fighter,
 * 0x5A), its speeds set (+96 0x20000 and +104 -0x500, the other way facing right, +100 0x40000, +108
 * -0x5000) and 0x0886163C (fighter, 0x14); until then 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(08917714, by_77_b68c_5b_by_75_leap_163c) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        c->r[5] = 0x092E1228u;
        *B(c->r[16] + 77) = 0;
        ARG(0) = 0x18;
        *B(c->r[5] + 35) = 0x18;
        ARG(0) = c->r[16];
        c->r[5] = 0x5B; c->r[31] = 0x0891774Cu; f_0886B68C(c);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) >= 0) { ARG(0) = c->r[16]; c->r[31] = 0x08917760u; f_08861848(c); frame_s0_out(c); return; }
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = 1;
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 73) = 1;
    ARG(0) = c->r[16];
    c->r[5] = 0x5A; c->r[31] = 0x08917784u; f_0886B144(c);
    ARG(0) = *B(c->r[16] + 11);
    if (ARG(0) != 0) {
        ARG(0) = 0xFFFE0000u;
        c->r[5] = 0x500;
    } else {
        ARG(0) = 0x20000;
        c->r[5] = 0xFFFFFB00u;
    }
    *W(c->r[16] + 96) = ARG(0);
    *W(c->r[16] + 104) = c->r[5];
    ARG(0) = 0x40000;
    c->r[5] = 0xFFFFB000u;
    *W(c->r[16] + 100) = 0x40000;
    *W(c->r[16] + 108) = 0xFFFFB000u;
    ARG(0) = c->r[16];
    c->r[5] = 0x14; c->r[31] = 0x089177CCu; f_0886163C(c);
    frame_s0_out(c);
}

/* (fighter): 0x08861848; at +77 = 1 +77 cleared and +656 = 0x1F; at +77 = 2 +7 one up, +77 and +82
 * cleared, in the air (+73 = 1) 0x20 above its floor and +656 cleared; then while +83 counts down to
 * zero, at zero the round's byte at 0x092E1233 gets the bit for its +337 (s0 kept, 0x20 frame). */
SFA_FUNC(0891FF3C, after_1848_by_77_count_83_flag) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); c->r[31] = 0x0891FF50u; f_08861848(c);
    c->r[6] = (uint32_t)S8(c->r[16] + 77);
    c->r[5] = 1;
    ARG(0) = c->r[16] + 0x52;
    if (c->r[6] == c->r[5]) {
        c->r[6] = 0x1F;
        *B(c->r[16] + 77) = 0;
        *B(c->r[16] + 656) = 0x1F;
    }
    c->r[6] = (uint32_t)S8(c->r[16] + 77);
    c->r[7] = 2;
    if (c->r[6] == c->r[7]) {
        c->r[6] = *B(c->r[16] + 7);
        *B(c->r[16] + 77) = 0;
        c->r[6] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[6];
        *B(ARG(0)) = 0;
        c->r[6] = (uint32_t)S16(c->r[16] + 132);
        *B(c->r[16] + 73) = 1;
        c->r[6] += 0x20;
        *H(c->r[16] + 22) = (uint16_t)c->r[6];
        *B(c->r[16] + 656) = 0;
    }
    c->r[6] = *B(ARG(0) + 1);
    c->r[6] = (uint32_t)((int32_t)(c->r[6] << 24) >> 24);
    ARG(0) += 1;
    if (c->r[6] != 0) {
        c->r[6] = (uint32_t)S8(ARG(0)) - 1;
        c->r[7] = c->r[6] << 24;
        *B(ARG(0)) = (uint8_t)c->r[6];
        ARG(0) = (uint32_t)((int32_t)c->r[7] >> 24);
        int left = ARG(0) != 0;
        c->r[6] = 0x092E0000u;
        if (!left) {
            ARG(0) = (uint32_t)S8(c->r[16] + 337);
            c->r[6] = 0x092E1228u;
            c->r[7] = (uint32_t)S8(c->r[6] + 11);
            ARG(0) = c->r[5] << (ARG(0) & 31);
            ARG(0) = c->r[7] | ARG(0);
            *B(c->r[6] + 11) = (uint8_t)ARG(0);
        }
    }
    frame_s0_out(c);
}

/* (fighter): +656 cleared, +7 one up, 0x0886D468, 0x088370D8, +644 = 2, +654 = -1, +502 and +671 = 1,
 * +123, +104, +100, +108, +935, +936 and +237 cleared, 0x0887D144, and +96 a sixteenth of the way (in
 * the high half) to 0x08821330's answer's x (+0x1C0 facing left), then 0x088616EC (fighter, 0x31) (s0
 * kept, 0x20 frame). */
SFA_FUNC(089221DC, dash_to_1330_16ec_31) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    *B(c->r[16] + 656) = 0;
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x08922204u; f_0886D468(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0892220Cu; f_088370D8(c);
    ARG(0) = 2;
    c->r[5] = 0xFFFFFFFFu;
    *B(c->r[16] + 644) = 2;
    ARG(0) = 1;
    *B(c->r[16] + 654) = 0xFF;
    *B(c->r[16] + 502) = 1;
    *B(c->r[16] + 671) = 1;
    *B(c->r[16] + 123) = 0;
    *W(c->r[16] + 104) = 0;
    *W(c->r[16] + 100) = 0;
    *W(c->r[16] + 108) = 0;
    ARG(0) = c->r[16] + 0x3A0;
    *B(ARG(0) + 7) = 0;
    *B(ARG(0) + 8) = 0;
    *B(c->r[16] + 237) = 0;
    ARG(0) = c->r[16]; c->r[31] = 0x08922250u; f_0887D144(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08922258u; f_08821330(c);
    *W(c->r[29] + 16) = 0;
    ARG(0) = (uint32_t)S16(c->r[2] + 18);
    c->r[5] = (uint32_t)S16(c->r[16] + 18);
    c->r[6] = *B(c->r[16] + 11);
    ARG(0) -= c->r[5];
    *H(c->r[29] + 18) = (uint16_t)ARG(0);
    if (c->r[6] == 0) {
        ARG(0) = (uint32_t)S16(c->r[29] + 18) + 0x1C0;
        *H(c->r[29] + 18) = (uint16_t)ARG(0);
    }
    c->r[5] = *W(c->r[29] + 16);
    ARG(0) = c->r[16];
    c->r[5] = (uint32_t)((int32_t)c->r[5] >> 4);
    *W(c->r[16] + 96) = c->r[5];
    c->r[5] = 0x31; c->r[31] = 0x08922298u; f_088616EC(c);
    c->r[16] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): once bit 7 of its +75 is set, step 1, 0, 3, 1 (+4..+7), in the air (+73 = 1), +696 and +262
 * cleared, +108 = -0x5A00 and with bit 7 of +78 set +100 0x74000, +96 0x78000 and +104 -0x500 and
 * 0x088616EC (fighter, 0xB), else +100 0x70000, +96 -0x78000, +104 0x500 and (fighter, 0xA), +96 and +104
 * turned round facing right; until then 0x08861848 (0x20 frame). */
SFA_FUNC(0893682C, by_75_leap_by_78_16ec_b_a) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    int wait = (int32_t)c->r[5] >= 0;
    c->r[5] = 1;
    if (wait) { c->r[31] = 0x089368E4u; f_08861848(c); frame_out(c); return; }
    *B(ARG(0) + 4) = 1;
    c->r[6] = 3;
    *B(ARG(0) + 5) = 0;
    *B(ARG(0) + 6) = 3;
    c->r[6] = 1;
    *B(ARG(0) + 7) = 1;
    *B(ARG(0) + 73) = 1;
    *B(ARG(0) + 696) = 0;
    c->r[6] = (uint32_t)S8(ARG(0) + 78);
    *B(ARG(0) + 262) = 0;
    c->r[5] = 0xFFFFA600u;
    if ((int32_t)c->r[6] < 0) {
        c->r[6] = 0x74000;
        *W(ARG(0) + 100) = 0x74000;
        *W(ARG(0) + 108) = 0xFFFFA600u;
        c->r[7] = 0x78000;
        c->r[6] = 0xFFFFFB00u;
        c->r[5] = 0xB;
    } else {
        c->r[6] = 0x70000;
        *W(ARG(0) + 100) = 0x70000;
        *W(ARG(0) + 108) = 0xFFFFA600u;
        c->r[7] = 0xFFF88000u;
        c->r[6] = 0x500;
        c->r[5] = 0xA;
    }
    c->r[8] = *B(ARG(0) + 11);
    if (c->r[8] != 0) {
        c->r[7] = 0 - c->r[7];
        c->r[6] = 0 - c->r[6];
    }
    *W(ARG(0) + 96) = c->r[7];
    *W(ARG(0) + 104) = c->r[6]; c->r[31] = 0x089368D0u; f_088616EC(c);
    frame_out(c);
}

/* (obj): with the round's byte at 0x092E124D and its owner's (+88) +127 clear, +82 counts down and at
 * zero +4 one up and 0x0882196C (obj, the script at 0x08A737C8); x (+16) by +96 and y (+20) by +100, and
 * 0x088219B0 and 0x08821424 unless the round's bytes at 0x08E7594B and 0x08E75952 sum to zero; with either
 * set only 0x08821424 (s0 kept, 0x20 frame). */
SFA_FUNC(08941D14, count_82_drift_19b0_1424) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(0x092E124Du);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = *W(c->r[16] + 88);
    int idle = c->r[5] != 0;
    if (!idle) {
        ARG(0) = (uint32_t)S8(ARG(0) + 127);
        idle = ARG(0) != 0;
        ARG(0) = c->r[16] + 0x52;
    }
    if (idle) { ARG(0) = c->r[16]; c->r[31] = 0x08941DCCu; f_08821424(c); frame_s0_out(c); return; }
    c->r[5] = (uint32_t)S8(ARG(0)) - 1;
    c->r[6] = c->r[5] << 24;
    *B(ARG(0)) = (uint8_t)c->r[5];
    ARG(0) = (uint32_t)((int32_t)c->r[6] >> 24);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 4);
        c->r[5] = 0x08A70000u;
        ARG(0) += 1;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
        ARG(0) = 0x08A737BCu;
        c->r[5] = *W(ARG(0) + 12);
        ARG(0) = c->r[16]; c->r[31] = 0x08941D80u; f_0882196C(c);
    }
    ARG(0) = *W(c->r[16] + 16);
    c->r[5] = *W(c->r[16] + 96);
    c->r[6] = *W(c->r[16] + 20);
    ARG(0) += c->r[5];
    c->r[5] = *W(c->r[16] + 100);
    *W(c->r[16] + 16) = ARG(0);
    ARG(0) = c->r[6] + c->r[5];
    *W(c->r[16] + 20) = ARG(0);
    ARG(0) = 0x08E75910u;
    c->r[5] = (uint32_t)S8(ARG(0) + 59);
    ARG(0) = (uint32_t)S8(ARG(0) + 66);
    ARG(0) = c->r[5] + ARG(0);
    if (ARG(0) == 0) { frame_s0_out(c); return; }
    ARG(0) = c->r[16]; c->r[31] = 0x08941DC4u; f_088219B0(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08941DCCu; f_08821424(c);
    frame_s0_out(c);
}

void f_0886EB48(Cpu *c); void f_08978890(Cpu *c);

/* (fighter): +171 cleared, +12 = -1, the 39 words at 0x08A82F80 copied to its block (+416), 0x0886EB48
 * (fighter, 0x14, 0x08A8301C), +86 its +337, +164 = 1, and a new object 0x08822F54 (6, 0) kept at its +40,
 * owned by it (+88) with its +86 and +164, the fighter taking its facing (+11) (s0 kept, 0x20 frame). */
SFA_FUNC(08952BA8, setup_block_2f80_spawn_6) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *B(c->r[16] + 171) = 0;
    ARG(0) = 0xFFFFFFFFu;
    c->r[5] = *W(c->r[16] + 416);
    *B(c->r[16] + 12) = 0xFF;
    ARG(0) = c->r[5];
    c->r[5] = 0x08A82F80u;
    c->r[6] = 0;
    *W(c->r[29] + 20) = c->r[31];
    do {
        c->r[7] = *W(c->r[5]);
        c->r[6] += 1;
        *W(ARG(0)) = c->r[7];
        c->r[5] += 4;
        c->r[7] = c->r[6] < 0x27u;
        ARG(0) += 4;
    } while (c->r[7] != 0);
    ARG(0) = c->r[16];
    c->r[5] = 0x14;
    c->r[6] = 0x08A8301Cu; c->r[31] = 0x08952C08u; f_0886EB48(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 337);
    c->r[5] = 1;
    *H(c->r[16] + 86) = (uint16_t)ARG(0);
    *W(c->r[16] + 164) = 1;
    ARG(0) = 6;
    c->r[5] = 0; c->r[31] = 0x08952C2Cu; f_08822F54(c);
    ARG(0) = c->r[2];
    if (ARG(0) != 0) {
        *W(c->r[16] + 40) = ARG(0);
        c->r[5] = *B(ARG(0) + 11);
        *B(c->r[16] + 11) = (uint8_t)c->r[5];
        *W(ARG(0) + 88) = c->r[16];
        c->r[5] = *H(c->r[16] + 86);
        *H(ARG(0) + 86) = (uint16_t)c->r[5];
        c->r[5] = *W(c->r[16] + 164);
        *W(ARG(0) + 164) = c->r[5];
    }
    frame_s0_out(c);
}

/* (fighter): x (+16) by +96; with its +77 clear 0x08978890; else +7 one up, +77 cleared, in the air (+73
 * = 1), +96 a 32nd of the way to 0x1E0 past 0x08821330's answer's x (-0x60 facing right), +82 = 0x20,
 * +100 = 0x60000, +108 = -0x6000, 0x08861848 and 0x0886DDCC (s0 kept, 0x20 frame). */
SFA_FUNC(089761B8, slide_by_77_leap_to_1330) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 16);
    c->r[6] = *W(ARG(0) + 96);
    c->r[7] = (uint32_t)S8(ARG(0) + 77);
    c->r[5] += c->r[6];
    *W(ARG(0) + 16) = c->r[5];
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[7] == 0) { ARG(0) = c->r[16]; c->r[31] = 0x089761E8u; f_08978890(c); frame_s0_out(c); return; }
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = 1;
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 77) = 0;
    *B(c->r[16] + 73) = 1;
    ARG(0) = c->r[16]; c->r[31] = 0x08976210u; f_08821330(c);
    c->r[6] = *B(c->r[16] + 11);
    c->r[5] = c->r[2];
    ARG(0) = c->r[6] != 0 ? 0xFFFFFFA0u : 0x1E0u;
    c->r[5] = (uint32_t)S16(c->r[5] + 18);
    c->r[6] = *W(c->r[16] + 16);
    ARG(0) += c->r[5];
    ARG(0) = (uint32_t)((int32_t)(ARG(0) << 16) >> 16) << 16;
    ARG(0) -= c->r[6];
    ARG(0) = (uint32_t)((int32_t)ARG(0) >> 5);
    c->r[5] = 0x20;
    *W(c->r[16] + 96) = ARG(0);
    *H(c->r[16] + 82) = 0x20;
    ARG(0) = 0x60000;
    c->r[5] = 0xFFFFA000u;
    *W(c->r[16] + 100) = 0x60000;
    *W(c->r[16] + 108) = 0xFFFFA000u;
    ARG(0) = c->r[16]; c->r[31] = 0x08976268u; f_08861848(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08976270u; f_0886DDCC(c);
    frame_s0_out(c);
}

/* (fighter): with its +77 clear, x (+16) 0x30000 its way and 0x08861848; then with bit 7 of +77 set +7
 * one up, in the air (+73 = 1), +108 = -0x8000, +104 cleared and +96, +100 the pair for +194 at
 * 0x08A90238 (+96 turned round facing left); else 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(08976EE8, walk_by_77_leap_0238) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        c->r[5] = *W(c->r[16] + 16);
        c->r[6] = *B(c->r[16] + 11);
        ARG(0) = c->r[6] != 0 ? 0x30000u : 0xFFFD0000u;
        ARG(0) = c->r[5] + ARG(0);
        *W(c->r[16] + 16) = ARG(0);
        ARG(0) = c->r[16]; c->r[31] = 0x08976F24u; f_08861848(c);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77) & 0x80;
    if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = 0x08976F3Cu; f_08861848(c); frame_s0_out(c); return; }
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = 1;
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    *B(c->r[16] + 73) = 1;
    c->r[6] = 0xFFFF8000u;
    ARG(0) <<= 3;
    c->r[5] = 0x08A90238u;
    *W(c->r[16] + 108) = 0xFFFF8000u;
    *W(c->r[16] + 104) = 0;
    ARG(0) += c->r[5];
    c->r[5] = *W(ARG(0));
    c->r[6] = *B(c->r[16] + 11);
    *W(c->r[16] + 96) = c->r[5];
    ARG(0) = *W(ARG(0) + 4);
    *W(c->r[16] + 100) = ARG(0);
    if (c->r[6] == 0) {
        ARG(0) = 0 - *W(c->r[16] + 96);
        *W(c->r[16] + 96) = ARG(0);
    }
    frame_s0_out(c);
}

/* (fighter): +7 = 3, it faces right (+11) when (by bits 0..1 of its +362) bit 1 is set, or with both
 * clear it is not past 0xC0 right of 0x08821330's answer; when y (+22) is under 64 it lands on its floor
 * (+20 cleared), +7 = 1, +96 = -0x1000, +104 0, +100 0x60000, +108 -0x8000, +82 = 8; then 0x088616EC
 * (fighter, 0x19) (s0 kept, 0x20 frame). */
SFA_FUNC(08984F6C, face_by_362_low_bounce_16ec_19) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 3;
    *B(c->r[16] + 7) = 3;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x08984F8Cu; f_08821330(c);
    ARG(0) = *H(c->r[16] + 362);
    c->r[5] = c->r[2];
    c->r[6] = ARG(0) & 3;
    *B(c->r[16] + 11) = 0;
    if (c->r[6] != 0) {
        ARG(0) &= 2;
        int none = ARG(0) == 0;
        ARG(0) = 1;
        if (!none) *B(c->r[16] + 11) = 1;
    } else {
        ARG(0) = (uint32_t)S16(c->r[5] + 18);
        c->r[5] = (uint32_t)S16(c->r[16] + 18);
        ARG(0) += 0xC0;
        ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
        int past = ARG(0) != 0;
        ARG(0) = 1;
        if (!past) *B(c->r[16] + 11) = 1;
    }
    ARG(0) = (uint32_t)S16(c->r[16] + 22);
    ARG(0) = (int32_t)ARG(0) < 64;
    int low = ARG(0) != 0;
    ARG(0) = c->r[16];
    if (low) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = 1;
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        *H(c->r[16] + 20) = 0;
        ARG(0) = 0xFFFFF000u;
        *B(c->r[16] + 7) = 1;
        *W(c->r[16] + 96) = 0xFFFFF000u;
        *W(c->r[16] + 104) = 0;
        ARG(0) = 0x60000;
        c->r[5] = 0xFFFF8000u;
        *W(c->r[16] + 100) = 0x60000;
        ARG(0) = 8;
        *W(c->r[16] + 108) = 0xFFFF8000u;
        *H(c->r[16] + 82) = 8;
        ARG(0) = c->r[16];
    }
    c->r[5] = 0x19; c->r[31] = 0x08985024u; f_088616EC(c);
    frame_s0_out(c);
}

/* (fighter): +82 one down; at zero +7 one up, +100 cleared when rising, and +96 set to reach 0x2E0 (side
 * +337 set) or 0x220 from its x (+16) in the frames its fall (+100 by +108) takes to come down from y
 * (+20) to its floor (+132) (0 when none), then 0x0886163C (fighter, 0x31) (0x20 frame). */
SFA_FUNC(0899E20C, count_82_aim_fall_163c_31) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S16(ARG(0) + 82) - 1;
    c->r[7] = c->r[6] << 16;
    c->r[5] = (uint32_t)((int32_t)c->r[7] >> 16);
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = (uint16_t)c->r[6];
    if (c->r[5] != 0) { frame_out(c); return; }
    c->r[5] = *B(ARG(0) + 7);
    c->r[6] = (uint32_t)S16(ARG(0) + 132);
    c->r[5] += 1;
    c->r[8] = *W(ARG(0) + 20);
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    c->r[5] = c->r[6] << 16;
    c->r[6] = *W(ARG(0) + 100);
    c->r[8] -= c->r[5];
    if ((int32_t)c->r[6] > 0) *W(ARG(0) + 100) = 0;
    c->r[7] = *W(ARG(0) + 100);
    c->r[5] = 0;
    c->r[6] = *W(ARG(0) + 108);
    for (;;) {
        if ((int32_t)c->r[8] <= 0) break;
        int up = (int32_t)c->r[6] >= 0;
        c->r[8] += c->r[7];
        if (up) break;
        c->r[7] += c->r[6];
        c->r[5] += 1;
    }
    if (c->r[5] == 0) {
        *W(ARG(0) + 96) = 0;
    } else {
        c->r[7] = (uint32_t)S8(ARG(0) + 337);
        c->r[6] = *W(ARG(0) + 16);
        c->r[7] = c->r[7] != 0 ? 0x2E00000u : 0x2200000u;
        c->r[6] = c->r[7] - c->r[6];
        DIV(c, c->r[6], c->r[5]);
        c->r[5] = c->lo;
        *W(ARG(0) + 96) = c->r[5];
    }
    c->r[5] = 0x31; c->r[31] = 0x0899E2C8u; f_0886163C(c);
    frame_out(c);
}
