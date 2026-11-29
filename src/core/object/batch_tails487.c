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
void f_0880B6CC(Cpu *c); void f_08816FC4(Cpu *c); void f_08821044(Cpu *c); void f_08821330(Cpu *c);
void f_08821424(Cpu *c); void f_0882196C(Cpu *c); void f_088219B0(Cpu *c); void f_08821AA8(Cpu *c);
void f_08823338(Cpu *c); void f_088246DC(Cpu *c); void f_0882E208(Cpu *c); void f_0882E264(Cpu *c);
void f_08832898(Cpu *c); void f_08832A6C(Cpu *c); void f_088389A0(Cpu *c); void f_0886163C(Cpu *c);
void f_08861674(Cpu *c); void f_088616EC(Cpu *c); void f_08861848(Cpu *c); void f_08862004(Cpu *c);
void f_08864740(Cpu *c); void f_08864888(Cpu *c); void f_0886B68C(Cpu *c); void f_0886DDCC(Cpu *c);
void f_0886E3CC(Cpu *c); void f_088768F0(Cpu *c); void f_0887C408(Cpu *c); void f_0887DD30(Cpu *c);
void f_0887E520(Cpu *c); void f_0887FD2C(Cpu *c); void f_088823E0(Cpu *c); void f_08887AFC(Cpu *c);
void f_088D2E54(Cpu *c); void f_088D35B0(Cpu *c); void f_088D38C4(Cpu *c); void f_088D3968(Cpu *c);
void f_088F58B4(Cpu *c); void f_088F6958(Cpu *c); void f_08900408(Cpu *c); void f_0890EBB4(Cpu *c);
void f_08911550(Cpu *c); void f_08911C30(Cpu *c); void f_08913018(Cpu *c); void f_0892EB0C(Cpu *c);
void f_0892FB60(Cpu *c); void f_08937F24(Cpu *c); void f_0893E0B0(Cpu *c); void f_0893EC18(Cpu *c);
void f_089401BC(Cpu *c); void f_089402B4(Cpu *c); void f_08941394(Cpu *c); void f_08953F34(Cpu *c);
void f_08956840(Cpu *c); void f_08956880(Cpu *c); void f_0895A644(Cpu *c); void f_0895A6B0(Cpu *c);
void f_08966658(Cpu *c); void f_0897AF00(Cpu *c); void f_0897FD20(Cpu *c); void f_08982098(Cpu *c);
void f_08982394(Cpu *c); void f_08982494(Cpu *c); void f_089A1658(Cpu *c); void f_089A1FD4(Cpu *c);
void f_089A84DC(Cpu *c); void f_089A9144(Cpu *c); void f_089A9D68(Cpu *c); void f_089CEF6C(Cpu *c);
void f_089CF024(Cpu *c); void f_089CF0A4(Cpu *c); void f_089D8BF8(Cpu *c); void f_089D8C40(Cpu *c);
void f_089D9864(Cpu *c); void f_089DC488(Cpu *c); void f_089DD3E0(Cpu *c); void f_089DD414(Cpu *c);

/* (): the save check's answer (0x08816FC4) as a state: -1 gives 0, 0 gives 1, -245 gives -2 and
 * anything else -1. */
SFA_FUNC(08818680, save_check_state) {
    c->r[29] -= 0x10;
    *W(c->r[29]) = c->r[31];
    c->r[31] = 0x08818690u; f_08816FC4(c);
    ARG(0) = c->r[2];
    c->r[2] = 0xFFFFFFFFu;
    int none = ARG(0) == c->r[2];
    c->r[5] = (int32_t)ARG(0) < -244;
    if (none) c->r[2] = 0;
    else if (c->r[5] == 0) {
        if (ARG(0) == 0) c->r[2] = 1;
    } else {
        ARG(0) = (int32_t)ARG(0) < -245;
        if (ARG(0) == 0) c->r[2] = 0xFFFFFFFEu;
    }
    c->r[31] = *W(c->r[29]);
    c->r[29] += 0x10;
}

/* (tail, s0 the game, s1 the menu, s2 the state, s3 the base, s5 the arg): page (+8) set to the
 * state's +1 + base, the state's +2 3, the cursor (0x08823338 (0x11, 2)), 0x088389A0 (menu, arg, 1),
 * the state's +4 / +6 32, then 0x08887AFC and the end of frame; s0..s5 and ra restored from the 0x60
 * frame. */
SFA_FUNC(0883997C, menu_cursor_tail) {
    ARG(0) = *B(c->r[18] + 1);
    c->r[5] = 3;
    ARG(0) += c->r[19];
    *H(c->r[16] + 8) = (uint16_t)ARG(0);
    *B(c->r[18] + 2) = (uint8_t)c->r[5];
    ARG(0) = 0x11;
    c->r[5] = 2; c->r[31] = 0x0883999Cu; f_08823338(c);
    ARG(0) = c->r[17]; c->r[5] = c->r[21];
    c->r[6] = 1; c->r[31] = 0x088399ACu; f_088389A0(c);
    ARG(0) = 0x20;
    *H(c->r[18] + 4) = (uint16_t)ARG(0);
    *H(c->r[18] + 6) = (uint16_t)ARG(0);
    c->r[31] = 0x08839BB8u; f_08887AFC(c);
    c->r[31] = 0x08839BC0u; f_0880B6CC(c);
    c->r[16] = *W(c->r[29] + 60);
    c->r[17] = *W(c->r[29] + 64);
    c->r[18] = *W(c->r[29] + 68);
    c->r[19] = *W(c->r[29] + 72);
    c->r[20] = *W(c->r[29] + 76);
    c->r[21] = *W(c->r[29] + 80);
    c->r[31] = *W(c->r[29] + 84);
    c->r[29] += 0x60;
}

/* (fighter): 0x088F6958 and the countdown (+82); below 0 state 5 (+6) with a push of -0x100000 /
 * 0x10000 (mirrored when facing left, +11 clear). */
SFA_FUNC(088F67B4, countdown_push) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x088F67C8u; f_088F6958(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
    c->r[5] = ARG(0) << 16;
    *H(c->r[16] + 82) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
    int wait = (int32_t)ARG(0) >= 0;
    ARG(0) = 5;
    if (!wait) {
        *B(c->r[16] + 6) = (uint8_t)ARG(0);
        ARG(0) = 0xFFF00000u;
        *W(c->r[16] + 96) = ARG(0);
        ARG(0) = 0x10000;
        c->r[5] = *B(c->r[16] + 11);
        *W(c->r[16] + 104) = ARG(0);
        if (c->r[5] == 0) {
            ARG(0) = 0x100000;
            *W(c->r[16] + 96) = ARG(0);
            ARG(0) = 0xFFFF0000u;
            *W(c->r[16] + 104) = ARG(0);
        }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x08861848 while +77 is clear; else 0x08900408 and, at or below the floor, the state
 * (+7) on at the floor and 0x08864740, or 0x08861848. */
SFA_FUNC(088FFF6C, by_77_0408_land) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) { ARG(0) = c->r[16]; c->r[31] = 0x088FFF8Cu; f_08861848(c); }
    else {
        ARG(0) = c->r[16]; c->r[31] = 0x088FFF9Cu; f_08900408(c);
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
        if (c->r[5] == 0) {
            c->r[5] = *B(c->r[16] + 7);
            *H(c->r[16] + 22) = (uint16_t)ARG(0);
            ARG(0) = c->r[5] + 1;
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            ARG(0) = c->r[16]; c->r[31] = 0x088FFFD4u; f_08864740(c);
        } else { ARG(0) = c->r[16]; c->r[31] = 0x088FFFB8u; f_08861848(c); }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x0890EBB4 and 0x08913018; once falling (+100 sign) the state (+7) on, +10 0xFF, +82
 * 24 and voice 0x220; then 0x08861848. */
SFA_FUNC(0890E92C, fall_voice220) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0890E940u; f_0890EBB4(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0890E948u; f_08913018(c);
    ARG(0) = *W(c->r[16] + 100);
    c->r[5] = 0x80000000u;
    ARG(0) &= c->r[5];
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 0xFF;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 10) = (uint8_t)c->r[5];
        ARG(0) = 0x18;
        c->r[5] = (uint32_t)S8(c->r[16] + 337);
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
        ARG(0) = c->r[16];
        c->r[6] = 0x220; c->r[31] = 0x0890E988u; f_0887C408(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0890E990u; f_08861848(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): with +77 negative the state (+7) on, 0x0882E208, 0x0882E264 (0), +1 set, the
 * partner's (+92) +1 cleared and 0x088823E0 (fighter, -72, 0x28); then 0x08861848. */
SFA_FUNC(089251F4, by_77_e208) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(ARG(0) + 92);
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) {
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[31] = 0x08925228u; f_0882E208(c);
        ARG(0) = 0; c->r[31] = 0x08925230u; f_0882E264(c);
        ARG(0) = 1;
        *B(c->r[16] + 1) = (uint8_t)ARG(0);
        *B(c->r[17] + 1) = 0;
        ARG(0) = c->r[16];
        c->r[5] = 0xFFFFFFB8u;
        c->r[6] = 0x28; c->r[31] = 0x0892524Cu; f_088823E0(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08925254u; f_08861848(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): 0x0892FB60 (fighter, +194 * 2, the table at 0x08A6DA88 by +194); 4 sets state 2
 * (+7); then 0x08861674 with the result. */
SFA_FUNC(0892F988, fb60_then_1674) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[5] = 0x08A70000u;
    c->r[6] = ARG(0) + ARG(0);
    c->r[5] = 0x08A6DA88u;
    ARG(0) <<= 1;
    c->r[6] += c->r[5];
    c->r[5] = ARG(0) & 0xFFFF;
    c->r[6] = (uint32_t)S16(c->r[6]);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x0892F9C0u; f_0892FB60(c);
    ARG(0) = c->r[2];
    c->r[5] = 4;
    int four = ARG(0) == c->r[5];
    c->r[5] = ARG(0) & 0xFFFF;
    if (four) {
        c->r[5] = 2;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = ARG(0) & 0xFFFF;
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0892F9E4u; f_08861674(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): first (+7 clear) 0x08937F24; after, when its target (+228) is at step 2 the state (+6)
 * on, the target's speed (+96) doubled and +82 0x7C; then 0x08861848. */
SFA_FUNC(08933BF8, by_target_double) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 7);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = *W(ARG(0) + 228);
    if (c->r[6] == 0) { c->r[31] = 0x08933C14u; f_08937F24(c); }
    else {
        if (c->r[5] != 0) {
            c->r[6] = *B(c->r[5] + 4);
            c->r[7] = 2;
            if (c->r[6] == c->r[7]) {
                c->r[6] = *B(ARG(0) + 6) + 1;
                c->r[7] = 0x7C;
                *B(ARG(0) + 6) = (uint8_t)c->r[6];
                c->r[6] = *W(c->r[5] + 96) << 1;
                *W(c->r[5] + 96) = c->r[6];
                *H(ARG(0) + 82) = (uint16_t)c->r[7];
            }
        }
        c->r[31] = 0x08933C60u; f_08861848(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): 0x08861848 and 0x0893E0B0; with +76 the state (+7) on and 0x0893EC18; else at or below
 * the floor the voice (+656) cleared and 0x08862004. */
SFA_FUNC(0893EAD4, by_76_ec18) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0893EAE8u; f_08861848(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0893EAF0u; f_0893E0B0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 76);
    if (ARG(0) != 0) {
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[31] = 0x0893EB10u; f_0893EC18(c);
    } else {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        ARG(0) &= 0xFFFF;
        c->r[5] &= 0xFFFF;
        ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
        if (ARG(0) != 0) {
            *B(c->r[16] + 656) = 0;
            ARG(0) = c->r[16]; c->r[31] = 0x0893EB3Cu; f_08862004(c);
        }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): 0x08956840 and 0x08956880; its +0x337 timer down to 0 runs 0x08953F34, as does reaching
 * the floor. */
SFA_FUNC(08953EC0, timer_337_3f34) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08953ED4u; f_08956840(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08953EDCu; f_08956880(c);
    c->r[5] = c->r[16] + 0x334;
    ARG(0) = (uint32_t)S8(c->r[5] + 3);
    int zero = ARG(0) == 0;
    ARG(0) -= 1;
    if (!zero) {
        c->r[6] = ARG(0) << 24;
        *B(c->r[5] + 3) = (uint8_t)ARG(0);
        ARG(0) = (uint32_t)((int32_t)c->r[6] >> 24);
        if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = 0x08953F08u; f_08953F34(c); }
    }
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = 0x08953F24u; f_08953F34(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x0897FD20; within 64..320 right of the nearest the state (+7) on and move 0x40, else
 * 0x08861848. */
SFA_FUNC(0897AC10, near_move40_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0897AC24u; f_0897FD20(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0897AC2Cu; f_08821330(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 18);
    c->r[5] = (uint32_t)S16(c->r[2] + 18);
    ARG(0) = ((ARG(0) - c->r[5]) - 64) & 0xFFFF;
    ARG(0) = (int32_t)ARG(0) < 257;
    if (ARG(0) != 0) {
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 0x40; c->r[31] = 0x0897AC70u; f_0886163C(c);
    } else { ARG(0) = c->r[16]; c->r[31] = 0x0897AC54u; f_08861848(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): 0x08982394; once more than 0x1D0 from the nearest to the parent (+88) the state (+4) steps
 * on; then 0x08982098. */
SFA_FUNC(0898202C, far_step4) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 88);
    c->r[31] = 0x08982048u; f_08982394(c);
    ARG(0) = c->r[17]; c->r[31] = 0x08982050u; f_08821330(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 18);
    c->r[5] = (uint32_t)S16(c->r[2] + 18);
    ARG(0) = ((ARG(0) - c->r[5]) + 0x50) & 0xFFFF;
    ARG(0) = (int32_t)ARG(0) < 544;
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 4) + 1;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08982084u; f_08982098(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj): once 385 or more right of, or left of, the parent's nearest: 0x0886E3CC (parent, 10, 8)
 * and 0x08982494. */
SFA_FUNC(08982AB0, off_range_e3cc) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(c->r[16] + 88);
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[17]; c->r[31] = 0x08982AD0u; f_08821330(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 18);
    c->r[5] = (uint32_t)S16(c->r[2] + 18);
    ARG(0) -= c->r[5];
    c->r[5] = (int32_t)ARG(0) < 385;
    int out = c->r[5] == 0;
    ARG(0) &= 0x8000;
    if (out || ARG(0) != 0) {
        ARG(0) = c->r[17]; c->r[5] = 0xA;
        c->r[6] = 8; c->r[31] = 0x08982B00u; f_0886E3CC(c);
        ARG(0) = c->r[16]; c->r[31] = 0x08982B08u; f_08982494(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): 0x089A1FD4, then its +0x334 x moved by how far it went (toward its facing, +11). */
SFA_FUNC(089A0E84, track_x_move) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = (uint32_t)S16(c->r[16] + 18);
    c->r[31] = 0x089A0EA0u; f_089A1FD4(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 18) - c->r[17];
    c->r[7] = *B(c->r[16] + 11);
    c->r[6] = ARG(0) << 16;
    c->r[5] = c->r[16] + 0x334;
    c->r[6] = (uint32_t)((int32_t)c->r[6] >> 16);
    ARG(0) = (uint32_t)S16(c->r[5]);
    ARG(0) = c->r[7] != 0 ? ARG(0) + c->r[6] : ARG(0) - c->r[6];
    *H(c->r[5]) = (uint16_t)ARG(0);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): 0x089A1658; once the owner is gone the state (+7) on and move 0x42 (0x3F with +0x33C),
 * else 0x08861848. */
SFA_FUNC(089A14F8, gone_move42) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089A150Cu; f_089A1658(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = c->r[16] + 0x334;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = (uint32_t)S8(c->r[5] + 8);
        int alt = ARG(0) != 0;
        ARG(0) = c->r[16];
        if (alt) { c->r[5] = 0x3F; c->r[31] = 0x089A155Cu; f_088616EC(c); }
        else { c->r[5] = 0x42; c->r[31] = 0x089A154Cu; f_088616EC(c); }
    } else { ARG(0) = c->r[16]; c->r[31] = 0x089A1520u; f_08861848(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* 0x08821044, 0x089CF024 and 0x089CF0A4; without +78 the state (+5) on and 0x089D8C40 (obj, the
 * look byte at +at), else 0x08821AA8. */
static void steps_look_by(Cpu *c, uint32_t at, uint32_t b1, uint32_t b2, uint32_t b3, uint32_t b4, uint32_t b5) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = b1; f_08821044(c);
    ARG(0) = c->r[16]; c->r[31] = b2; f_089CF024(c);
    ARG(0) = c->r[16]; c->r[31] = b3; f_089CF0A4(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 78);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 5);
        c->r[5] = (uint32_t)S8(c->r[16] + at);
        ARG(0) += 1;
        c->r[5] <<= 24;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
        c->r[5] = (uint32_t)((int32_t)c->r[5] >> 24) & 0xFFFF;
        ARG(0) = c->r[16]; c->r[31] = b4; f_089D8C40(c);
    } else { ARG(0) = c->r[16]; c->r[31] = b5; f_08821AA8(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): steps, then the look from +138. */
SFA_FUNC(089D20E0, steps_look_138) { steps_look_by(c, 138, 0x089D20F4u, 0x089D20FCu, 0x089D2104u, 0x089D2134u, 0x089D2144u); }

/* (obj): the countdown (+82); below 0 the state (+5) on, 0x089D8BF8 and 0x089D8C40 (obj, 0), else
 * 0x08821AA8. */
SFA_FUNC(089D39F0, countdown_8bf8_8c40) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S16(ARG(0) + 82) - 1;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[6] = c->r[5] << 16;
    *H(ARG(0) + 82) = (uint16_t)c->r[5];
    ARG(0) = (uint32_t)((int32_t)c->r[6] >> 16);
    *W(c->r[29] + 20) = c->r[31];
    if ((int32_t)ARG(0) < 0) {
        c->r[5] = *B(c->r[16] + 5);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 5) = (uint8_t)c->r[5];
        c->r[31] = 0x089D3A30u; f_089D8BF8(c);
        ARG(0) = c->r[16];
        c->r[5] = 0; c->r[31] = 0x089D3A3Cu; f_089D8C40(c);
    } else { ARG(0) = c->r[16]; c->r[31] = 0x089D3A4Cu; f_08821AA8(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj, counter): 0x089CEF6C; once the counter's +2 reaches its +80 the state (+5) on with +96 /
 * +104 from +100 / +108; then 0x08821AA8. */
SFA_FUNC(089D46BC, ef6c_count_step5) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = c->r[5];
    c->r[31] = 0x089D46D8u; f_089CEF6C(c);
    ARG(0) = (uint32_t)S16(c->r[17] + 2);
    c->r[5] = (uint32_t)S8(c->r[16] + 80);
    ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 5);
        c->r[5] = *W(c->r[16] + 100);
        ARG(0) += 1;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
        ARG(0) = *W(c->r[16] + 108);
        *W(c->r[16] + 96) = c->r[5];
        *W(c->r[16] + 104) = ARG(0);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089D4710u; f_08821AA8(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj): steps, then the look from +137. */
SFA_FUNC(089D59B8, steps_look_137) { steps_look_by(c, 137, 0x089D59CCu, 0x089D59D4u, 0x089D59DCu, 0x089D5A0Cu, 0x089D5A1Cu); }

/* (obj, arg): the state (+4) on, +38 / +14 / +148 cleared, +86 5, 0x089DD3E0, 0x089DD414 (obj,
 * +116) and 0x089DC488 (obj, arg). */
SFA_FUNC(089DC2F8, step4_d3e0_d414) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 4) + 1;
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    *H(c->r[16] + 38) = 0;
    ARG(0) = 5;
    *B(c->r[16] + 14) = 0;
    *H(c->r[16] + 86) = (uint16_t)ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = c->r[5];
    *W(c->r[16] + 148) = 0;
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x089DC338u; f_089DD3E0(c);
    c->r[5] = *B(c->r[16] + 116);
    ARG(0) = c->r[16]; c->r[31] = 0x089DC344u; f_089DD414(c);
    ARG(0) = c->r[16];
    c->r[5] = c->r[17]; c->r[31] = 0x089DC350u; f_089DC488(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (game, state): its page handler (+6, table at 0x08A12048) (game, state), 0x088246DC, 0x08832898
 * with the state's +79, then 0x08832A6C. */
SFA_FUNC(08837F64, game_page_step) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = ARG(0);
    *W(c->r[29] + 16) = c->r[16];
    ARG(0) = *H(c->r[17] + 6);
    c->r[16] = c->r[5];
    c->r[5] = 0x08A12048u;
    ARG(0) <<= 2;
    ARG(0) += c->r[5];
    c->r[6] = *W(ARG(0));
    ARG(0) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[5] = c->r[16];
    c->r[31] = 0x08837FA0u; rt_call_indirect(c, c->r[6]);
    ARG(0) = c->r[17];
    c->r[5] = c->r[16]; c->r[31] = 0x08837FACu; f_088246DC(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 79);
    int set = ARG(0) != 0;
    ARG(0) = c->r[17];
    if (set) { c->r[5] = c->r[16]; c->r[31] = 0x08837FC0u; f_08832898(c); }
    c->r[31] = 0x08837FC8u; f_08832A6C(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): 0x088F58B4; at or below the floor it lands: y at the floor, 0x092E124B 24, state 5
 * (+7) and x speed (+96) 0x60000 (-0x60000 facing right); then 0x08861848. */
SFA_FUNC(088F57AC, land_bounce) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x088F57C0u; f_088F58B4(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (c->r[5] == 0) {
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        c->r[5] = 0x092E1228u;
        ARG(0) = 0x18;
        *B(c->r[5] + 35) = (uint8_t)ARG(0);
        ARG(0) = 5;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        c->r[5] = *B(c->r[16] + 11);
        ARG(0) = c->r[5] != 0 ? 0xFFFA0000u : 0x60000u;
        *W(c->r[16] + 96) = ARG(0);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x088F580Cu; f_08861848(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): once the owner is gone its character's bit (+337) set in 0x092E1233; with +77 it is
 * cleared and 0x0887E520 (fighter, 7, 0x47); then 0x08861848. */
SFA_FUNC(0890CF44, gone_mark_e520) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 337);
        c->r[5] = 1;
        ARG(0) = c->r[5] << (ARG(0) & 31);
        c->r[5] = 0x092E1228u;
        c->r[6] = (uint32_t)S8(c->r[5] + 11);
        ARG(0) = c->r[6] | ARG(0);
        *B(c->r[5] + 11) = (uint8_t)ARG(0);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        *B(c->r[16] + 77) = 0;
        ARG(0) = c->r[16]; c->r[5] = 7;
        c->r[6] = 0x47; c->r[31] = 0x0890CF9Cu; f_0887E520(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0890CFA4u; f_08861848(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x08911C30 once the owner is gone; else without +77 0x08911550, 0x08913018 and
 * 0x08861848; with +77, 0x08911C30 while +123 is clear, otherwise +123 cleared and 0x08861848. */
SFA_FUNC(08911ADC, by_gone_77_123) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[5] & 0x80;
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) != 0) { ARG(0) = c->r[16]; c->r[31] = 0x08911B04u; f_08911C30(c); }
    else {
        ARG(0) = (uint32_t)S8(c->r[16] + 77);
        if (ARG(0) == 0) {
            ARG(0) = c->r[16]; c->r[31] = 0x08911B1Cu; f_08911550(c);
            ARG(0) = c->r[16]; c->r[31] = 0x08911B24u; f_08913018(c);
            ARG(0) = c->r[16]; c->r[31] = 0x08911B2Cu; f_08861848(c);
        } else {
            ARG(0) = (uint32_t)S8(c->r[16] + 123);
            if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = 0x08911B44u; f_08911C30(c); }
            else {
                *B(c->r[16] + 123) = 0;
                ARG(0) = c->r[16]; c->r[31] = 0x08911B54u; f_08861848(c);
            }
        }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): with +76 state 2 (+7), out of play (+237 -1), +82 30, 0x088823E0 (fighter, 0 / 8,
 * 0x3B / 0x3F by +73) and 0x0892EB0C; then 0x08861848. */
SFA_FUNC(0892BECC, by_76_out) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 76);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = 2; c->r[5] = 0xFFFFFFFFu;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = 0x1E;
        *B(c->r[16] + 237) = (uint8_t)c->r[5];
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
        c->r[6] = (uint32_t)S8(c->r[16] + 73);
        c->r[5] = 0;
        ARG(0) = 0x3B;
        if (c->r[6] != 0) { c->r[5] = 8; ARG(0) = 0x3F; }
        c->r[6] = ARG(0);
        ARG(0) = c->r[16]; c->r[31] = 0x0892BF20u; f_088823E0(c);
        ARG(0) = c->r[16]; c->r[31] = 0x0892BF28u; f_0892EB0C(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0892BF30u; f_08861848(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x089402B4 at +192 2; else 0x089401BC with +193, its state handler (table at
 * 0x08A74580) and 0x0886DDCC without. */
SFA_FUNC(0893FD88, by_192_193_table) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 192);
    c->r[6] = 2;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == c->r[6]) { ARG(0) = c->r[16]; c->r[31] = 0x0893FDACu; f_089402B4(c); }
    else {
        ARG(0) = (uint32_t)S8(c->r[16] + 193);
        if (ARG(0) != 0) { ARG(0) = c->r[16]; c->r[31] = 0x0893FDC8u; f_089401BC(c); }
        else {
            ARG(0) = *B(c->r[16] + 7);
            c->r[5] = 0x08A74580u;
            ARG(0) <<= 2;
            ARG(0) += c->r[5];
            c->r[5] = *W(ARG(0));
            ARG(0) = c->r[16];
            c->r[31] = 0x0893FDECu; rt_call_indirect(c, c->r[5]);
            ARG(0) = c->r[16]; c->r[31] = 0x0893FDF4u; f_0886DDCC(c);
        }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): while the parent's (+88) data (+296) +10 is clear the state (+4) steps on; once set it
 * restarts (+4 1, +5..+7 / +0 cleared, +112 0xFF); then 0x088768F0 and 0x08941394. */
SFA_FUNC(08941324, by_parent_296_restart) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 88);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *W(c->r[5] + 296);
    ARG(0) = *B(ARG(0) + 10);
    *W(c->r[29] + 20) = c->r[31];
    int set = ARG(0) != 0;
    ARG(0) = 1;
    if (!set) {
        ARG(0) = *B(c->r[16] + 4) + 1;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
    } else {
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
        *B(c->r[16] + 5) = 0;
        *B(c->r[16] + 6) = 0;
        *B(c->r[16] + 7) = 0;
        c->r[5] = 0xFF;
        *B(c->r[16]) = (uint8_t)ARG(0);
        *H(c->r[16] + 112) = (uint16_t)c->r[5];
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0894137Cu; f_088768F0(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08941384u; f_08941394(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): 0x0895A6B0; falling at or below the floor it lands (y at the floor, +20 / +73 cleared)
 * into 0x08864888, else 0x08861848. */
SFA_FUNC(08958450, a6b0_land_4888) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08958464u; f_0895A6B0(c);
    ARG(0) = *W(c->r[16] + 100);
    int land = 0;
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        c->r[6] = ARG(0) & 0xFFFF;
        c->r[5] &= 0xFFFF;
        c->r[5] = (int32_t)c->r[6] < (int32_t)c->r[5];
        land = c->r[5] == 0;
    }
    if (land) {
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        *H(c->r[16] + 20) = 0;
        *B(c->r[16] + 73) = 0;
        ARG(0) = c->r[16]; c->r[31] = 0x089584A0u; f_08864888(c);
    } else { ARG(0) = c->r[16]; c->r[31] = 0x089584B8u; f_08861848(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): 0x0895A644; within -64..448 of the nearest it is moved and freed, else the state (+4)
 * steps on. */
SFA_FUNC(0895AE70, near_move_free) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0895AE84u; f_0895A644(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0895AE8Cu; f_08821330(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 18);
    c->r[5] = (uint32_t)S16(c->r[2] + 18);
    ARG(0) = ARG(0) - c->r[5] + 0x40;
    ARG(0) = (uint32_t)(int32_t)(int16_t)ARG(0) & 0xFFFF;
    ARG(0) = (int32_t)ARG(0) < 513;
    if (ARG(0) != 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x0895AEBCu; f_088219B0(c);
        ARG(0) = c->r[16]; c->r[31] = 0x0895AEC4u; f_08821424(c);
    } else {
        ARG(0) = *B(c->r[16] + 4) + 1;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): with +77 the state (+7) on, +237 1 (-1 without +81), 0x08966658 and 0x0887FD2C
 * (fighter, 0x28, 0x3C); then 0x08861848. */
SFA_FUNC(08964638, by_77_fd2c) {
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
        ARG(0) = c->r[5] != 0 ? 1 : 0xFFFFFFFFu;
        *B(c->r[16] + 237) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; c->r[31] = 0x08964680u; f_08966658(c);
        ARG(0) = c->r[16]; c->r[5] = 0x28;
        c->r[6] = 0x3C; c->r[31] = 0x08964690u; f_0887FD2C(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08964698u; f_08861848(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x0897AF00, +74 set to 1 when negative; once the owner is gone the state (+7) on and
 * move 2, else 0x08861848. */
SFA_FUNC(0897AAD0, af00_74_gone_move2) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0897AAE4u; f_0897AF00(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 74) & 0x80;
    int neg = ARG(0) != 0;
    ARG(0) = 1;
    if (neg) *B(c->r[16] + 74) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 75) & 0x80;
    if (ARG(0) != 0) {
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 2; c->r[31] = 0x0897AB20u; f_0886163C(c);
    } else { ARG(0) = c->r[16]; c->r[31] = 0x0897AB30u; f_08861848(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x08862004; once falling the state (+7) on, +100 cleared, the pull from 0x08A9E7E8 by
 * +194 and move 5; then 0x089A84DC. */
SFA_FUNC(089A6E64, fall_pull_move5) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089A6E78u; f_08862004(c);
    ARG(0) = *W(c->r[16] + 100);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[5] << 2;
        c->r[5] = 0x08A9E7E8u;
        *W(c->r[16] + 100) = 0;
        ARG(0) += c->r[5];
        c->r[5] = *W(ARG(0));
        ARG(0) = c->r[16];
        *W(c->r[16] + 108) = c->r[5];
        c->r[5] = 5; c->r[31] = 0x089A6EBCu; f_088616EC(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089A6EC4u; f_089A84DC(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj, other): at the other's +77 3 the state (+5) on with look 0x08A9D968's +40; then 0x089A9144
 * (obj, other), moved and freed. */
SFA_FUNC(089A9078, other_77_look) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S8(c->r[5] + 77);
    *W(c->r[29] + 20) = c->r[17];
    c->r[7] = 3;
    c->r[17] = ARG(0);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = c->r[5];
    if (c->r[6] == c->r[7]) {
        ARG(0) = *B(c->r[17] + 5);
        c->r[5] = 0x08AA0000u;
        ARG(0) += 1;
        *B(c->r[17] + 5) = (uint8_t)ARG(0);
        ARG(0) = 0x08A9D968u;
        c->r[5] = *W(ARG(0) + 40);
        ARG(0) = c->r[17]; c->r[31] = 0x089A90BCu; f_0882196C(c);
    }
    ARG(0) = c->r[17];
    c->r[5] = c->r[16]; c->r[31] = 0x089A90C8u; f_089A9144(c);
    ARG(0) = c->r[17]; c->r[31] = 0x089A90D0u; f_088219B0(c);
    ARG(0) = c->r[17]; c->r[31] = 0x089A90D8u; f_08821424(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): 0x089A9D68 and the countdown (+82); below 0 state 5 (+6) with a push of -0x100000 /
 * 0x10000 (mirrored facing left). */
SFA_FUNC(089A9BC4, countdown_push_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089A9BD8u; f_089A9D68(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
    c->r[5] = ARG(0) << 16;
    *H(c->r[16] + 82) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
    int wait = (int32_t)ARG(0) >= 0;
    ARG(0) = 5;
    if (!wait) {
        *B(c->r[16] + 6) = (uint8_t)ARG(0);
        ARG(0) = 0xFFF00000u;
        *W(c->r[16] + 96) = ARG(0);
        ARG(0) = 0x10000;
        c->r[5] = *B(c->r[16] + 11);
        *W(c->r[16] + 104) = ARG(0);
        if (c->r[5] == 0) {
            ARG(0) = 0x100000;
            *W(c->r[16] + 96) = ARG(0);
            ARG(0) = 0xFFFF0000u;
            *W(c->r[16] + 104) = ARG(0);
        }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): the state (+7) on, +235 / +696 cleared, +828 0x66, +262 set, +254 down by one without
 * +80, 0x088D35B0 and move 0x18. */
SFA_FUNC(089B6B44, step7_move18) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 7);
    *B(ARG(0) + 235) = 0;
    c->r[5] += 1;
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    c->r[5] = 0x66;
    *B(ARG(0) + 696) = 0;
    *W(ARG(0) + 828) = c->r[5];
    c->r[6] = 1;
    c->r[5] = (uint32_t)S8(ARG(0) + 80);
    *B(ARG(0) + 262) = (uint8_t)c->r[6];
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 254) - 1;
        *B(c->r[16] + 254) = (uint8_t)ARG(0);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089B6B94u; f_088D35B0(c);
    ARG(0) = c->r[16];
    c->r[5] = 0x18; c->r[31] = 0x089B6BA0u; f_088616EC(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (tail, a0 the kind, s0 the fighter): below 19 the shot (0x088D2E54 (6), 0x088D38C4 (-32, 16),
 * move 0x52, 0x088D3968 (-32, 0)); 19 does 0x0887DD30 (0x67); others nothing; +77 cleared; s0, s1
 * and ra restored from the 0x20 frame. */
SFA_FUNC(089B71BC, shot_by_kind_tail) {
    c->r[5] = (int32_t)ARG(0) < 19;
    int low = c->r[5] != 0;
    ARG(0) = (int32_t)ARG(0) < 20;
    if (low) {
        ARG(0) = c->r[16];
        c->r[5] = 6; c->r[31] = 0x089B7204u; f_088D2E54(c);
        ARG(0) = c->r[16]; c->r[5] = 0xFFFFFFE0u;
        c->r[6] = 0x10; c->r[31] = 0x089B7214u; f_088D38C4(c);
        ARG(0) = c->r[16];
        c->r[5] = 0x52; c->r[31] = 0x089B7220u; f_0886B68C(c);
        ARG(0) = c->r[16]; c->r[5] = 0xFFFFFFE0u;
        c->r[6] = 0; c->r[31] = 0x089B7230u; f_088D3968(c);
    } else {
        int nineteen = ARG(0) != 0;
        ARG(0) = c->r[16];
        if (nineteen) { c->r[5] = 0x67; c->r[31] = 0x089B7244u; f_0887DD30(c); }
    }
    *B(c->r[16] + 77) = 0;
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* The effect's frame (+121) from its animation (+28's +8 entry, 12 bytes each, of 0x09358BE0's
 * +276 list) byte +1; on a change to non-zero 0x089D9864 (obj, frame + delta, +138). */
static void anim_frame_9864(Cpu *c, uint32_t delta, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 28);
    c->r[5] = *H(c->r[5] + 8);
    c->r[6] = 0x09358BE0u;
    c->r[7] = c->r[5] + c->r[5];
    c->r[6] = *W(c->r[6] + 276);
    c->r[5] += c->r[7];
    c->r[5] <<= 2;
    c->r[5] = c->r[6] + c->r[5];
    c->r[6] = (uint32_t)S8(ARG(0) + 121);
    c->r[5] = *B(c->r[5] + 1);
    c->r[6] &= 0xFF;
    *W(c->r[29] + 16) = c->r[31];
    int same = c->r[5] == c->r[6];
    c->r[6] = c->r[5] << 24;
    if (!same) {
        *B(ARG(0) + 121) = (uint8_t)c->r[5];
        c->r[5] = (uint32_t)((int32_t)c->r[6] >> 24);
        if (c->r[5] != 0) {
            c->r[5] = (uint32_t)S8(ARG(0) + 121);
            c->r[6] = (uint32_t)S8(ARG(0) + 138);
            c->r[5] += delta;
            c->r[31] = back; f_089D9864(c);
        }
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (effect): its frame, 0x089D9864 with frame - 60. */
SFA_FUNC(089D28B4, anim_frame_minus60) { anim_frame_9864(c, 0xFFFFFFC4u, 0x089D2914u); }

/* (effect): its frame, 0x089D9864 with frame - 56. */
SFA_FUNC(089D2920, anim_frame_minus56) { anim_frame_9864(c, 0xFFFFFFC8u, 0x089D2980u); }

/* (obj): with +78 moved (+16 by +96) and 0x089CF024; with +77 the state (+5) on and the facing (+11)
 * flipped; then 0x08821AA8. */
SFA_FUNC(089D3F7C, move_flip_1aa8) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 78);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        c->r[5] = *W(c->r[16] + 16);
        c->r[6] = *W(c->r[16] + 96);
        ARG(0) = c->r[16];
        c->r[5] += c->r[6];
        *W(c->r[16] + 16) = c->r[5];
        c->r[31] = 0x089D3FACu; f_089CF024(c);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 5);
        c->r[5] = *B(c->r[16] + 11);
        ARG(0) += 1;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
        ARG(0) = c->r[5] ^ 1;
        *B(c->r[16] + 11) = (uint8_t)ARG(0);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089D3FD8u; f_08821AA8(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): moved and 0x089CF024; without +78 the state (+5) on, x set to +112 and 0x089D8C40 (obj,
 * 0), else 0x08821AA8. */
SFA_FUNC(089D5338, move_snap_x_look0) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *W(c->r[16] + 16);
    c->r[6] = *W(c->r[16] + 96);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] += c->r[6];
    *W(c->r[16] + 16) = c->r[5];
    c->r[31] = 0x089D535Cu; f_089CF024(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 78);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 5);
        c->r[5] = (uint32_t)S16(c->r[16] + 112);
        ARG(0) += 1;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
        *H(c->r[16] + 18) = (uint16_t)c->r[5];
        ARG(0) = c->r[16];
        c->r[5] = 0; c->r[31] = 0x089D5388u; f_089D8C40(c);
    } else { ARG(0) = c->r[16]; c->r[31] = 0x089D5398u; f_08821AA8(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}
