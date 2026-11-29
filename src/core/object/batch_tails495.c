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
void f_08808424(Cpu *c); void f_088139CC(Cpu *c); void f_08816B90(Cpu *c); void f_08821044(Cpu *c);
void f_08821330(Cpu *c); void f_08821384(Cpu *c); void f_08821424(Cpu *c); void f_088215C4(Cpu *c);
void f_088219B0(Cpu *c); void f_08821AA8(Cpu *c); void f_0882E228(Cpu *c); void f_0882E264(Cpu *c);
void f_08837098(Cpu *c); void f_08848654(Cpu *c); void f_088486CC(Cpu *c); void f_0884A158(Cpu *c);
void f_0886163C(Cpu *c); void f_088616EC(Cpu *c); void f_08861848(Cpu *c); void f_08861A14(Cpu *c);
void f_08862004(Cpu *c); void f_0886469C(Cpu *c); void f_08864740(Cpu *c); void f_0886B144(Cpu *c);
void f_0886B68C(Cpu *c); void f_0886BB1C(Cpu *c); void f_0886BE50(Cpu *c); void f_0886CA2C(Cpu *c);
void f_0886DDCC(Cpu *c); void f_0886E3CC(Cpu *c); void f_0887684C(Cpu *c); void f_088768F0(Cpu *c);
void f_08876998(Cpu *c); void f_0887C408(Cpu *c); void f_0887C4CC(Cpu *c); void f_0887C614(Cpu *c);
void f_0887DD30(Cpu *c); void f_0887E560(Cpu *c); void f_088823E0(Cpu *c); void f_088D2D34(Cpu *c);
void f_088D2DE4(Cpu *c); void f_088D31EC(Cpu *c); void f_088D3488(Cpu *c); void f_088D34F4(Cpu *c);
void f_088D35D0(Cpu *c); void f_088D3DD8(Cpu *c); void f_088D3EC0(Cpu *c); void f_088D3F24(Cpu *c);
void f_088D7EA0(Cpu *c); void f_088D821C(Cpu *c); void f_088EA99C(Cpu *c); void f_08928CC8(Cpu *c);
void f_0893D69C(Cpu *c); void f_08941270(Cpu *c); void f_08947BD0(Cpu *c); void f_08952500(Cpu *c);
void f_08956840(Cpu *c); void f_08956880(Cpu *c); void f_0895A644(Cpu *c); void f_0895A71C(Cpu *c);
void f_0895FBA8(Cpu *c); void f_0897536C(Cpu *c); void f_08989CF4(Cpu *c); void f_08989D2C(Cpu *c);
void f_08989DA4(Cpu *c); void f_08992668(Cpu *c); void f_089989B8(Cpu *c); void f_08999D54(Cpu *c);
void f_089A0454(Cpu *c); void f_089A04A4(Cpu *c); void f_089A04D8(Cpu *c); void f_089A080C(Cpu *c);
void f_089A4D58(Cpu *c); void f_089A84DC(Cpu *c); void f_089C4C04(Cpu *c); void f_089C4C80(Cpu *c);
void f_089C5B08(Cpu *c); void f_089C8764(Cpu *c); void f_089CA064(Cpu *c); void f_089CF024(Cpu *c);
void f_089CF0A4(Cpu *c); void f_089D5618(Cpu *c); void f_089D68A8(Cpu *c); void f_089D69A0(Cpu *c);
void f_089D8C40(Cpu *c); void f_089D97C0(Cpu *c); void f_089E32CC(Cpu *c); void f_089E358C(Cpu *c);

/* (obj): started from its parent (+88): the state (+4) on, +78 cleared, fn, then the parent's
 * position, colours, facing, character (+86) and +164 copied. */
static void copy_parent_fn(Cpu *c, void (*fn)(Cpu *), uint32_t b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 4);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(c->r[16] + 88);
    ARG(0) += 1;
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    *B(c->r[16] + 78) = 0;
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = b; fn(c);
    ARG(0) = *W(c->r[17] + 16);
    c->r[5] = c->r[16] + 0x10;
    c->r[6] = c->r[17] + 0x14;
    *W(c->r[5]) = ARG(0);
    c->r[5] = *W(c->r[6]);
    ARG(0) = c->r[16] + 0x14;
    *W(ARG(0)) = c->r[5];
    ARG(0) = (uint32_t)S8(c->r[17] + 12); *B(c->r[16] + 12) = (uint8_t)ARG(0);
    ARG(0) = *B(c->r[17] + 13); *B(c->r[16] + 13) = (uint8_t)ARG(0);
    ARG(0) = *B(c->r[17] + 11); *B(c->r[16] + 11) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)S8(c->r[17] + 337);
    *H(c->r[16] + 86) = (uint16_t)ARG(0);
    ARG(0) = *W(c->r[17] + 164);
    *W(c->r[16] + 164) = ARG(0);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (task): once 0x089E32CC is done, by 0x089E358C's result: negative step 4 with +4 0x13; past
 * 0x08816B90 (+3, 1) step 3 with +4 cleared, +11 -1 and +5 4; else step 0 with +11 cleared and +6
 * from +3. */
SFA_FUNC(088184C4, io_size_step) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x088184E0u; f_089E32CC(c);
    c->r[18] = 0xFFFFFFFFu;
    if (c->r[2] != c->r[18]) {
        c->r[31] = 0x088184F4u; f_089E358C(c);
        c->r[17] = c->r[2];
        ARG(0) = 4;
        if ((int32_t)c->r[17] < 0) {
            c->r[5] = 0x13;
            *B(c->r[16] + 2) = (uint8_t)ARG(0);
            *B(c->r[16] + 4) = (uint8_t)c->r[5];
            *B(c->r[16] + 9) = 0;
        } else {
            ARG(0) = (uint32_t)S8(c->r[16] + 3);
            c->r[5] = 1; c->r[31] = 0x08818520u; f_08816B90(c);
            ARG(0) = (int32_t)c->r[17] < (int32_t)c->r[2];
            int big = ARG(0) != 0;
            ARG(0) = 3;
            if (big) {
                *B(c->r[16] + 2) = (uint8_t)ARG(0);
                *B(c->r[16] + 4) = 0;
                ARG(0) = 4;
                *B(c->r[16] + 11) = (uint8_t)c->r[18];
                *B(c->r[16] + 5) = (uint8_t)ARG(0);
            } else {
                ARG(0) = (uint32_t)S8(c->r[16] + 3);
                *B(c->r[16] + 2) = 0;
                *B(c->r[16] + 11) = 0;
                *B(c->r[16] + 6) = (uint8_t)ARG(0);
            }
        }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (tail, a0 the choice, s0 the menu, s2 the row): at 3 the page (+4) 1 with +6 cleared, 0x0884A158
 * (0), +20's bit 3 cleared and sound 0x39; then the menu's texts (0x08A136E4, 0x08A1372C..) drawn;
 * s0..s3 and ra restored from the 0x30 frame. */
SFA_FUNC(08849AF4, menu_texts_tail) {
    c->r[5] = 3;
    int three = ARG(0) == c->r[5];
    ARG(0) = 0x08A10000u;
    if (three) {
        ARG(0) = 1;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
        *B(c->r[16] + 6) = 0;
        ARG(0) = 0; c->r[31] = 0x08849B14u; f_0884A158(c);
        ARG(0) = *B(c->r[16] + 20);
        c->r[5] = 0xFFFFFFF7u;
        ARG(0) &= c->r[5];
        *B(c->r[16] + 20) = (uint8_t)ARG(0);
        ARG(0) = 6; c->r[5] = 0x39;
        c->r[6] = 0xC0; c->r[31] = 0x08849B34u; f_0887C4CC(c);
        ARG(0) = 0x08A10000u;
    }
    c->r[5] = 6;
    ARG(0) += 0x36E4; c->r[31] = 0x08849D58u; f_08848654(c);
    ARG(0) = 0x08A10000u;
    c->r[5] = *B(c->r[16] + 22);
    c->r[17] = ARG(0) + 0x372C;
    c->r[6] = *B(c->r[16] + 4);
    ARG(0) = c->r[17]; c->r[31] = 0x08849D70u; f_088486CC(c);
    c->r[5] = *B(c->r[16] + 22);
    c->r[6] = *B(c->r[16] + 6);
    ARG(0) = c->r[17] + 8; c->r[31] = 0x08849D80u; f_088486CC(c);
    ARG(0) = c->r[18] << 3;
    c->r[5] = c->r[17] + 0x10;
    ARG(0) += c->r[5];
    c->r[5] = *B(c->r[16] + 22);
    c->r[6] = *B(c->r[16] + 12); c->r[31] = 0x08849D98u; f_088486CC(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[19] = *W(c->r[29] + 28);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

/* (obj): with +75 negative 0x0886469C (0x08864740 with +192 set); else by +77 (negative:
 * 0x0886BE50 at 1, then 0x0886BB1C) back to state 0 with +567 -1; then 0x088D3EC0 and 0x088D3F24. */
SFA_FUNC(088D3F5C, hit_state_3f24) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 192);
        if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = 0x088D3F88u; f_0886469C(c); }
        else { ARG(0) = c->r[16]; c->r[31] = 0x088D3F98u; f_08864740(c); }
    } else {
        ARG(0) = (uint32_t)S8(c->r[16] + 77);
        int bb = 1;
        if ((int32_t)ARG(0) < 0) {
            ARG(0) = c->r[16]; c->r[31] = 0x088D3FB4u; f_0886BE50(c);
            ARG(0) = 1;
            int one = c->r[2] == ARG(0);
            ARG(0) = 0xFFFFFFFFu;
            if (one) {
                *B(c->r[16] + 7) = 0;
                *B(c->r[16] + 567) = (uint8_t)ARG(0);
                bb = 0;
            } else {
                ARG(0) = c->r[16]; c->r[31] = 0x088D3FD4u; f_0886BB1C(c);
            }
        } else {
            ARG(0) = c->r[16]; c->r[31] = 0x088D3FF0u; f_0886BB1C(c);
        }
        if (bb) {
            int set = c->r[2] != 0;
            ARG(0) = 0xFFFFFFFFu;
            if (set) {
                *B(c->r[16] + 7) = 0;
                *B(c->r[16] + 567) = (uint8_t)ARG(0);
            }
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x088D4008u; f_088D3EC0(c);
    ARG(0) = c->r[16]; c->r[31] = 0x088D4010u; f_088D3F24(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): with +386 set 0x0893D69C; else reset to state 1/0/7/0 (+236 5, +235 set, facing from
 * +697, +573 0x19, the owner's +127 0x15), move 0x16 and +777 set. */
SFA_FUNC(0893D604, reset_m16_d69c) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 386);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) { ARG(0) = c->r[16]; c->r[31] = 0x0893D688u; f_0893D69C(c); }
    else {
        ARG(0) = 1;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
        ARG(0) = 7;
        *B(c->r[16] + 5) = 0;
        *B(c->r[16] + 6) = (uint8_t)ARG(0);
        *B(c->r[16] + 7) = 0;
        ARG(0) = 5;
        c->r[5] = (uint32_t)S8(c->r[16] + 697);
        *B(c->r[16] + 236) = (uint8_t)ARG(0);
        c->r[17] = 1;
        *B(c->r[16] + 11) = (uint8_t)c->r[5];
        *B(c->r[16] + 235) = (uint8_t)c->r[17];
        *B(c->r[16] + 696) = 0;
        *B(c->r[16] + 127) = 0;
        ARG(0) = 0x19;
        c->r[5] = *W(c->r[16] + 92);
        *B(c->r[16] + 573) = (uint8_t)ARG(0);
        ARG(0) = 0x15;
        *B(c->r[5] + 127) = (uint8_t)ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = 0x16; c->r[31] = 0x0893D678u; f_088616EC(c);
        *B(c->r[16] + 777) = (uint8_t)c->r[17];
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): at +77 1 state 4, airborne, +77 cleared and a jump by +194 (x from the 0x08A76320 table
 * by facing, +100 8 + +194 / 2, y -0x6C00 or -0x7000 for 2) and 0x0886DDCC; else 0x08947BD0. */
SFA_FUNC(08944F88, jump_by_194) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S8(ARG(0) + 77);
    c->r[5] = 1;
    *W(c->r[29] + 16) = c->r[31];
    int one = c->r[6] == c->r[5];
    c->r[6] = 4;
    if (!one) { c->r[31] = 0x08944FA8u; f_08947BD0(c); }
    else {
        c->r[7] = (uint32_t)S8(ARG(0) + 194);
        *B(ARG(0) + 7) = (uint8_t)c->r[6];
        *B(ARG(0) + 73) = (uint8_t)c->r[5];
        c->r[6] = 0x08A76320u;
        c->r[5] = c->r[7] << 2;
        *B(ARG(0) + 77) = 0;
        c->r[5] += c->r[6];
        c->r[6] = *W(c->r[5]);
        c->r[5] = c->r[7] << 15;
        c->r[8] = 0x80000;
        c->r[5] += c->r[8];
        *W(ARG(0) + 100) = c->r[5];
        *W(ARG(0) + 104) = 0;
        c->r[5] = 0xFFFF9400u;
        c->r[8] = 2;
        if (c->r[7] == c->r[8]) c->r[5] = 0xFFFF9000u;
        c->r[7] = *B(ARG(0) + 11);
        *W(ARG(0) + 108) = c->r[5];
        if (c->r[7] == 0) c->r[6] = 0 - c->r[6];
        *W(ARG(0) + 96) = c->r[6];
        c->r[31] = 0x08945018u; f_0886DDCC(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): 0x08861848; with +76 negative cleared, 0x0887DD30 (0x40, 0x41) and sound 0x220; then
 * 0x0895A644 and the state (+7) on once x is within 0x60..0x120 of +108. */
SFA_FUNC(08957E68, near_x_step) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08957E7Cu; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 76);
    if ((int32_t)ARG(0) < 0) {
        *B(c->r[16] + 76) = 0;
        ARG(0) = c->r[16];
        c->r[5] = 0x40; c->r[31] = 0x08957E98u; f_0887DD30(c);
        ARG(0) = c->r[16];
        c->r[5] = 0x41; c->r[31] = 0x08957EA4u; f_0887DD30(c);
        c->r[5] = (uint32_t)S8(c->r[16] + 337);
        ARG(0) = c->r[16];
        c->r[6] = 0x220; c->r[31] = 0x08957EB4u; f_0887C408(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08957EBCu; f_0895A644(c);
    c->r[5] = (uint32_t)S16(c->r[16] + 18);
    ARG(0) = *H(c->r[16] + 0x6C);
    ARG(0) = (uint32_t)(int32_t)(int16_t)(c->r[5] - ARG(0));
    ARG(0) = (uint32_t)(int32_t)(int16_t)(ARG(0) - 0x60);
    ARG(0) &= 0xFFFF;
    ARG(0) = (int32_t)ARG(0) < 193;
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7) + 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x08861848; with +77 set cleared, the state (+7) on and 0x0895A71C 0 and 1; then its
 * +83 timer down, marking its character's bit in 0x092E1233 when out. */
SFA_FUNC(0895811C, pieces_timer83) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08958130u; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    int go = ARG(0) != 0;
    ARG(0) = c->r[16] + 0x52;
    if (go) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 77) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = 0; c->r[31] = 0x08958158u; f_0895A71C(c);
        ARG(0) = c->r[16];
        c->r[5] = 1; c->r[31] = 0x08958164u; f_0895A71C(c);
        ARG(0) = c->r[16] + 0x52;
    }
    ARG(0) += 1;
    c->r[5] = (uint32_t)S8(ARG(0)) - 1;
    c->r[6] = c->r[5] << 24;
    *B(ARG(0)) = (uint8_t)c->r[5];
    ARG(0) = (uint32_t)((int32_t)c->r[6] >> 24);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 337);
        c->r[5] = 1;
        ARG(0) = c->r[5] << (ARG(0) & 31);
        c->r[5] = 0x092E1228u;
        c->r[6] = (uint32_t)S8(c->r[5] + 11);
        ARG(0) = c->r[6] | ARG(0);
        *B(c->r[5] + 11) = (uint8_t)ARG(0);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter, facing, dx): 0x08821330; with its owner airborne the +840 wait counts down: while it
 * lasts state 10, the facing, x at 0x08821330's plus dx and move 0x50; else 0x0895FBA8. */
SFA_FUNC(0895FF6C, wait_place_m50) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[18];
    c->r[16] = ARG(0);
    c->r[18] = c->r[5] & 0xFF;
    c->r[17] = c->r[6] & 0xFFFF;
    *W(c->r[29] + 28) = c->r[19];
    *W(c->r[29] + 32) = c->r[31];
    c->r[19] = *W(c->r[16] + 92);
    c->r[31] = 0x0895FF98u; f_08821330(c);
    ARG(0) = (uint32_t)S8(c->r[19] + 73);
    int wait = 0;
    if (ARG(0) != 0) {
        ARG(0) = *W(c->r[16] + 840) - 1;
        *W(c->r[16] + 840) = ARG(0);
        wait = (int32_t)ARG(0) >= 0;
    }
    if (!wait) { ARG(0) = c->r[16]; c->r[31] = 0x0895FFBCu; f_0895FBA8(c); }
    else {
        ARG(0) = 0xA;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 11) = (uint8_t)c->r[18];
        ARG(0) = c->r[16]; c->r[31] = 0x0895FFD8u; f_08821330(c);
        c->r[5] = (uint32_t)S16(c->r[2] + 18);
        ARG(0) = c->r[16];
        c->r[5] += c->r[17];
        *H(c->r[16] + 18) = (uint16_t)c->r[5];
        c->r[5] = 0x50; c->r[31] = 0x0895FFF0u; f_088616EC(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[19] = *W(c->r[29] + 28);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

/* (fighter): with +192 set +696 set and 0x08989D2C (state 0) or 0x08989DA4; else +696 cleared, the
 * state's (+7) handler from 0x08A95620 (0x08A95628 with +193 set) and 0x08989CF4. */
SFA_FUNC(08989A40, by_state_9cf4) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = (uint32_t)S8(c->r[16] + 192);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = *B(c->r[16] + 7);
    if (c->r[5] == 0) {
        c->r[5] = (uint32_t)S8(c->r[16] + 193);
        *B(c->r[16] + 696) = 0;
        int alt = c->r[5] != 0;
        ARG(0) <<= 2;
        c->r[5] = alt ? 0x08A95628u : 0x08A95620u;
        ARG(0) += c->r[5];
        c->r[5] = *W(ARG(0));
        ARG(0) = c->r[16]; c->r[31] = alt ? 0x08989AACu : 0x08989A84u; rt_call_indirect(c, c->r[5]);
        ARG(0) = c->r[16]; c->r[31] = alt ? 0x08989AB4u : 0x08989A8Cu; f_08989CF4(c);
    } else {
        c->r[5] = 1;
        *B(c->r[16] + 696) = (uint8_t)c->r[5];
        if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = 0x08989AD0u; f_08989D2C(c); }
        else { ARG(0) = c->r[16]; c->r[31] = 0x08989AE0u; f_08989DA4(c); }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): first (+5 clear) step 1, +0 2 and its parent's (+88) +228 cleared; unless 0x08999D54
 * (obj, parent) is set it moves (without +77 negative), 0x088768F0, its colour from the parent's
 * plus +76 and 0x08821384; then 0x08821424. */
SFA_FUNC(0899A24C, follow_colour) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 5);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 88);
    if (ARG(0) == 0) {
        ARG(0) += 1;
        c->r[5] = 2;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
        *B(c->r[16]) = (uint8_t)c->r[5];
        *W(c->r[17] + 228) = 0;
    }
    ARG(0) = c->r[16];
    c->r[5] = c->r[17]; c->r[31] = 0x0899A28Cu; f_08999D54(c);
    if (c->r[2] == 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 77);
        if ((int32_t)ARG(0) >= 0) {
            ARG(0) = *W(c->r[16] + 16);
            c->r[5] = *W(c->r[16] + 96);
            ARG(0) += c->r[5];
            *W(c->r[16] + 16) = ARG(0);
        }
        ARG(0) = c->r[16]; c->r[31] = 0x0899A2B8u; f_088768F0(c);
        c->r[5] = *B(c->r[17] + 13);
        c->r[6] = (uint32_t)S8(c->r[16] + 76);
        ARG(0) = c->r[16];
        c->r[5] += c->r[6];
        *B(c->r[16] + 13) = (uint8_t)c->r[5];
        c->r[31] = 0x0899A2D0u; f_08821384(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0899A2D8u; f_08821424(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj): 0x089A4D58 (obj, owner); once falling (+100 negative) the state (+7) on, the owner's facing
 * (+11 ^ 3), +261 -1 and x 45 to its side, and 0x08861A14 (0x2E, 2); else 0x08861848. */
SFA_FUNC(089A4CBC, fall_place_owner) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(c->r[16] + 92);
    *W(c->r[29] + 24) = c->r[31];
    c->r[5] = c->r[17]; c->r[31] = 0x089A4CDCu; f_089A4D58(c);
    ARG(0) = *W(c->r[16] + 100);
    if ((int32_t)ARG(0) >= 0) { ARG(0) = c->r[16]; c->r[31] = 0x089A4CF0u; f_08861848(c); }
    else {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 0xFFFFFFFFu;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = *B(c->r[17] + 11) ^ 3;
        *B(c->r[17] + 11) = (uint8_t)ARG(0);
        *B(c->r[17] + 261) = (uint8_t)c->r[5];
        c->r[5] = *B(c->r[16] + 11);
        ARG(0) = (uint32_t)S16(c->r[16] + 18);
        if (c->r[5] == 0) ARG(0) += 0xFFFFFFD3u;
        else ARG(0) += 0x2D;
        *H(c->r[17] + 18) = (uint16_t)ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = 0x2E; c->r[6] = 2; c->r[31] = 0x089A4D44u; f_08861A14(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): landed (0x08862004 set): the state (+7) on, grounded at the floor, 0x092E124B 30,
 * 0x0886E3CC (9, 8) for the owner and itself, 0x0886B68C (+194 + 0x47), move 0x15 and 0x0886DDCC;
 * else 0x089A84DC. */
SFA_FUNC(089A758C, land_e3cc_15) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089A75A0u; f_08862004(c);
    if (c->r[2] == 0) { ARG(0) = c->r[16]; c->r[31] = 0x089A7628u; f_089A84DC(c); }
    else {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S16(c->r[16] + 132);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *H(c->r[16] + 20) = 0;
        *B(c->r[16] + 73) = 0;
        *H(c->r[16] + 22) = (uint16_t)c->r[5];
        c->r[5] = 0x092E1228u;
        ARG(0) = 0x1E;
        *B(c->r[5] + 35) = (uint8_t)ARG(0);
        ARG(0) = *W(c->r[16] + 92);
        c->r[5] = 9; c->r[6] = 8; c->r[31] = 0x089A75E4u; f_0886E3CC(c);
        ARG(0) = c->r[16];
        c->r[5] = 9; c->r[6] = 8; c->r[31] = 0x089A75F4u; f_0886E3CC(c);
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        ARG(0) = c->r[16];
        c->r[5] += 0x47; c->r[31] = 0x089A7604u; f_0886B68C(c);
        ARG(0) = c->r[16];
        c->r[5] = 0x15; c->r[31] = 0x089A7610u; f_088616EC(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089A7618u; f_0886DDCC(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): with +75 negative the state (+7) on, airborne, a hop (x 1 against facing, y -0x2800,
 * +100 from the 0x08A9E870 table by +194), move 0x16 and 0x0886DDCC; else 0x089A84DC. */
SFA_FUNC(089A7638, hop_by_194) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] >= 0) { ARG(0) = c->r[16]; c->r[31] = 0x089A76C4u; f_089A84DC(c); }
    else {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 1;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = 0xFFFFD800u;
        *B(c->r[16] + 73) = (uint8_t)c->r[5];
        *W(c->r[16] + 108) = ARG(0);
        *W(c->r[16] + 104) = 0;
        c->r[5] = *B(c->r[16] + 11);
        ARG(0) = 0x10000;
        if (c->r[5] != 0) ARG(0) = 0xFFFF0000u;
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        *W(c->r[16] + 96) = ARG(0);
        ARG(0) = c->r[5] << 2;
        c->r[5] = 0x08A9E870u;
        ARG(0) += c->r[5];
        c->r[5] = *W(ARG(0));
        ARG(0) = c->r[16];
        *W(c->r[16] + 100) = c->r[5];
        c->r[5] = 0x16; c->r[31] = 0x089A76ACu; f_088616EC(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089A76B4u; f_0886DDCC(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

SFA_FUNC(089C4970, copy_parent_4c04) { copy_parent_fn(c, f_089C4C04, 0x089C49A0u); }
SFA_FUNC(089C4A04, copy_parent_4c80) { copy_parent_fn(c, f_089C4C80, 0x089C4A34u); }

/* (obj): 0x088D3DD8; moved by its speeds (y speed by +108); landing on its parent's floor the state
 * (+7) on, +234 cleared, at the floor and 0x089C5B08 (4). */
SFA_FUNC(089C51DC, fall_to_parent_floor) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 88);
    c->r[31] = 0x089C51F8u; f_088D3DD8(c);
    ARG(0) = *W(c->r[16] + 16);
    c->r[5] = *W(c->r[16] + 96);
    c->r[6] = *W(c->r[16] + 20);
    ARG(0) += c->r[5];
    c->r[5] = *W(c->r[16] + 100);
    *W(c->r[16] + 16) = ARG(0);
    ARG(0) = *W(c->r[16] + 108);
    c->r[6] += c->r[5];
    *W(c->r[16] + 20) = c->r[6];
    ARG(0) = c->r[5] + ARG(0);
    *W(c->r[16] + 100) = ARG(0);
    ARG(0) = (uint32_t)S16(c->r[16] + 22);
    c->r[5] = (uint32_t)S16(c->r[17] + 132);
    ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 234) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = (uint32_t)S16(c->r[17] + 132);
        *H(c->r[16] + 20) = 0;
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = 4; c->r[31] = 0x089C5260u; f_089C5B08(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj): 0x088D31EC, 0x089CA064; 0x089C8764 when 0x088D35D0 is 1; else with +77 set it is cleared and
 * the +828 wait counted down: when out the state (+7) on and move 0x1E (+194 1) or 0x1F (+194 2);
 * otherwise 0x088D3EC0. */
SFA_FUNC(089C8654, wait_move_1e_1f) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089C8668u; f_088D31EC(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089C8670u; f_089CA064(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089C8678u; f_088D35D0(c);
    ARG(0) = 1;
    if (c->r[2] == ARG(0)) { ARG(0) = c->r[16]; c->r[31] = 0x089C868Cu; f_089C8764(c); goto done; }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = *W(c->r[16] + 828);
        *B(c->r[16] + 77) = 0;
        ARG(0) -= 1;
        *W(c->r[16] + 828) = ARG(0);
        if (ARG(0) == 0) {
            c->r[5] = *B(c->r[16] + 7);
            ARG(0) = (uint32_t)S8(c->r[16] + 194);
            c->r[5] += 1;
            *B(c->r[16] + 7) = (uint8_t)c->r[5];
            if ((int32_t)ARG(0) > 0) {
                c->r[5] = (int32_t)ARG(0) < 2;
                int one = c->r[5] != 0;
                ARG(0) = (int32_t)ARG(0) < 3;
                if (one) {
                    ARG(0) = c->r[16];
                    c->r[5] = 0x1E; c->r[31] = 0x089C86F4u; f_088616EC(c);
                } else {
                    int two = ARG(0) != 0;
                    ARG(0) = c->r[16];
                    if (two) { c->r[5] = 0x1F; c->r[31] = 0x089C86E0u; f_088616EC(c); }
                }
            }
            goto done;
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089C8704u; f_088D3EC0(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (tail, a1 the step, s0 the obj, s1 the camera): at steps 0..1 it moves (x with the 0x092E88A0
 * scroll) and 0x089CF024, the step on once landed; at 0..2 the camera (+162 / +166) from
 * 0x092E88A0's position; +10 and +314 from +162; s0, s1 and ra restored from the 0x20 frame. */
SFA_FUNC(089CE72C, camera_follow_tail) {
    ARG(0) = (int32_t)c->r[5] < 2;
    int low = ARG(0) != 0;
    ARG(0) = (int32_t)c->r[5] < 3;
    if (low) {
        ARG(0) = *W(c->r[16] + 16);
        c->r[5] = *W(c->r[16] + 96);
        c->r[6] = 0x092F0000u;
        ARG(0) += c->r[5];
        *W(c->r[16] + 16) = ARG(0);
        c->r[6] = 0x092E88A0u;
        c->r[7] = *W(c->r[6] + 16);
        ARG(0) = c->r[16];
        c->r[5] = c->r[7] + c->r[5];
        *W(c->r[6] + 16) = c->r[5];
        c->r[31] = 0x089CE7B4u; f_089CF024(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 78);
        int air = ARG(0) != 0;
        ARG(0) = 0x092F0000u;
        if (!air) {
            ARG(0) = *B(c->r[16] + 5) + 1;
            *B(c->r[16] + 5) = (uint8_t)ARG(0);
            ARG(0) = 0x092F0000u;
        }
    }
    if (low || ARG(0) != 0) {
        ARG(0) = 0x092E88A0u;
        c->r[5] = (uint32_t)S16(ARG(0) + 18);
        ARG(0) = (uint32_t)S16(ARG(0) + 22);
        *H(c->r[17] + 162) = (uint16_t)c->r[5];
        *H(c->r[17] + 166) = (uint16_t)ARG(0);
    }
    ARG(0) = (uint32_t)S16(c->r[17] + 162);
    *H(c->r[17] + 10) = (uint16_t)ARG(0);
    *H(c->r[17] + 314) = (uint16_t)ARG(0);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj): with +75 negative the step (+5) on by 2 and 0x089D8C40 (0x19); else its animation frame
 * entry (0x09358BE0 +276 table) with +1 set steps it on and 0x089D97C0 (0xD); then 0x08821AA8. */
SFA_FUNC(089D0878, hit_or_frame_97c0) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) {
        c->r[5] = *B(c->r[16] + 5);
        ARG(0) = c->r[16];
        c->r[5] += 2;
        *B(c->r[16] + 5) = (uint8_t)c->r[5];
        c->r[5] = 0x19; c->r[31] = 0x089D08A8u; f_089D8C40(c);
    } else {
        ARG(0) = *W(c->r[16] + 28);
        c->r[5] = 0x09358BE0u;
        ARG(0) = *H(ARG(0) + 8);
        c->r[6] = ARG(0) + ARG(0);
        c->r[5] = *W(c->r[5] + 276);
        ARG(0) += c->r[6];
        ARG(0) <<= 2;
        ARG(0) = c->r[5] + ARG(0);
        ARG(0) = *B(ARG(0) + 1);
        if (ARG(0) != 0) {
            ARG(0) = *B(c->r[16] + 5);
            c->r[6] = (uint32_t)S8(c->r[16] + 138);
            ARG(0) += 1;
            *B(c->r[16] + 5) = (uint8_t)ARG(0);
            ARG(0) = c->r[16];
            c->r[5] = 0xD; c->r[31] = 0x089D08FCu; f_089D97C0(c);
        }
        ARG(0) = c->r[16]; c->r[31] = 0x089D0904u; f_08821AA8(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): with check set and at the floor (+132 - 32), state 5, grounded, 0x0887C614 and move 0x2F;
 * else with +77 set the state (+7) on and 0x0886B144 (0x4C), or 0x08861848 and 0x0886DDCC. */
static void land_2f_or_4c(Cpu *c, void (*check)(Cpu *), uint32_t bc, uint32_t bs, uint32_t bl,
                          uint32_t bm, uint32_t b18, uint32_t bd) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = bc; check(c);
    int land = 0;
    if (c->r[2] != 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        ARG(0) += 0xFFFFFFE0u;
        c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
        if (c->r[5] == 0) { *H(c->r[16] + 22) = (uint16_t)ARG(0); land = 1; }
    }
    if (land) {
        ARG(0) = 5;
        *H(c->r[16] + 20) = 0;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; c->r[31] = bl; f_0887C614(c);
        ARG(0) = c->r[16];
        c->r[5] = 0x2F; c->r[31] = bm; f_088616EC(c);
    } else {
        ARG(0) = (uint32_t)S8(c->r[16] + 77);
        if (ARG(0) != 0) {
            c->r[5] = *B(c->r[16] + 7);
            ARG(0) = c->r[16];
            c->r[5] += 1;
            *B(c->r[16] + 7) = (uint8_t)c->r[5];
            c->r[5] = 0x4C; c->r[31] = bs; f_0886B144(c);
        } else {
            ARG(0) = c->r[16]; c->r[31] = b18; f_08861848(c);
            ARG(0) = c->r[16]; c->r[31] = bd; f_0886DDCC(c);
        }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* The round reset: 0x088D7EA0 (1); unless 0x08E75C52 is 2, 0x088139CC (2), the camera and 0x092E5FF8
 * reset, the current voice's (0x08E76088 + 0xD8 * 0x08E76084) fields cleared and 0x08808424 (10);
 * then 0x088D7EA0 (0). */
SFA_FUNC(088148A4, round_reset) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[31];
    ARG(0) = 1; c->r[31] = 0x088148B4u; f_088D7EA0(c);
    c->r[5] = *H(0x08E75C52u);
    ARG(0) = 2;
    if (c->r[5] != ARG(0)) {
        ARG(0) = 2; c->r[31] = 0x088148D0u; f_088139CC(c);
        ARG(0) = 0x092E88A0u;
        c->r[5] = 2;
        *H(ARG(0) + 90) = 0;
        *B(ARG(0) + 123) = (uint8_t)c->r[5];
        c->r[5] = 0x01400000u;
        *W(ARG(0) + 8) = c->r[5];
        ARG(0) = 0x092E5F78u;
        c->r[5] = *B(0x08E76084u);
        c->r[6] = 0x60;
        *H(ARG(0) + 128) = (uint16_t)c->r[6];
        ARG(0) = c->r[5] << 5;
        c->r[5] = ARG(0) - c->r[5];
        c->r[5] <<= 3;
        ARG(0) = c->r[5] - ARG(0);
        c->r[5] = 0x08E76088u;
        ARG(0) += c->r[5];
        *B(ARG(0) + 202) = 0;
        *B(ARG(0) + 203) = 0;
        *H(ARG(0) + 208) = 0;
        *B(ARG(0) + 204) = 0;
        ARG(0) = 0xA; c->r[31] = 0x08814938u; f_08808424(c);
    }
    ARG(0) = 0; c->r[31] = 0x08814940u; f_088D7EA0(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (tail, a0 the step, s0 the cursor): below 2 by 0x095239AB (2 or 4: script 0x08A3EB24 restarted;
 * else +24 on), cleared and 0x088D821C; else script 0x08A3EB14 restarted; s0 and ra restored from
 * the 0x10 frame. */
SFA_FUNC(088D754C, cursor_script_tail) {
    ARG(0) = (int32_t)ARG(0) < 2;
    int low = ARG(0) != 0;
    ARG(0) = 0x09520000u;
    if (low) {
        ARG(0) = *B(ARG(0) + 0x3980 + 43);
        c->r[5] = 2;
        int restart = ARG(0) == c->r[5];
        c->r[5] = 4;
        if (!restart) restart = ARG(0) == c->r[5];
        if (restart) {
            ARG(0) = 0x08A3EB24u;
            *W(c->r[16] + 20) = ARG(0);
            *H(c->r[16] + 24) = 0;
            *H(c->r[16] + 2) = 0;
            *H(c->r[16]) = 0;
            *B(c->r[16] + 47) = 0;
        } else {
            ARG(0) = *H(c->r[16] + 24);
            *H(c->r[16] + 2) = 0;
            ARG(0) += 1;
            *H(c->r[16] + 24) = (uint16_t)ARG(0);
            *H(c->r[16]) = 0;
            *B(c->r[16] + 47) = 0;
        }
        c->r[31] = 0x088D75E4u; f_088D821C(c);
    } else {
        ARG(0) = 0x08A3EB14u;
        *W(c->r[16] + 20) = ARG(0);
        *H(c->r[16] + 24) = 0;
        *H(c->r[16] + 2) = 0;
        *H(c->r[16]) = 0;
        *B(c->r[16] + 47) = 0;
    }
    c->r[16] = *W(c->r[29]);
    c->r[31] = *W(c->r[29] + 4);
    c->r[29] += 0x10;
}

/* (sprite): without 0x0950FF4A 0x088EA99C; at step 0 (+129) it grows (+14 by 10, +26 by 6) to 160,
 * then step 1 and 0x0950FF4A 2; later +93 from whether 0x0950FF4A is not 3. */
SFA_FUNC(088EA78C, grow_banner) {
    c->r[29] -= 0x20;
    c->r[5] = 0x0950FF40u;
    c->r[7] = *B(c->r[5] + 10);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[7] == 0) { c->r[31] = 0x088EA7B0u; f_088EA99C(c); }
    else {
        c->r[6] = *B(ARG(0) + 129);
        if (c->r[6] == 0) {
            c->r[7] = (uint32_t)S16(ARG(0) + 14);
            c->r[8] = (int32_t)c->r[7] < 160;
            c->r[6] += 1;
            if (c->r[8] != 0) {
                c->r[5] = (uint32_t)S16(ARG(0) + 26);
                c->r[6] = c->r[7] + 0xA;
                *H(ARG(0) + 14) = (uint16_t)c->r[6];
                c->r[5] += 6;
                *H(ARG(0) + 26) = (uint16_t)c->r[5];
            } else {
                *B(ARG(0) + 129) = (uint8_t)c->r[6];
                ARG(0) = 2;
                *B(c->r[5] + 10) = (uint8_t)ARG(0);
            }
        } else {
            c->r[5] = 3;
            int three = c->r[7] == c->r[5];
            c->r[5] = 1;
            if (three) *B(ARG(0) + 93) = 0;
            else *B(ARG(0) + 93) = (uint8_t)c->r[5];
        }
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): the state (+7) on, 0x0882E264 (0xFFFFFF), 0x0882E228, the owner's +698 / +568 set and
 * +656 cleared on both, 0x0886B68C (0x65), 0x0886B144 (0x60) and thrown back (x -2.5, +100 5.5,
 * y -0x5000, airborne). */
SFA_FUNC(0891244C, throw_back_65) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(c->r[16] + 92);
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[31];
    ARG(0) = 0x00FFFFFFu; c->r[31] = 0x08912480u; f_0882E264(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08912488u; f_0882E228(c);
    *B(c->r[16] + 656) = 0;
    c->r[18] = 1;
    *B(c->r[17] + 698) = (uint8_t)c->r[18];
    *B(c->r[17] + 568) = (uint8_t)c->r[18];
    *B(c->r[17] + 656) = 0;
    ARG(0) = c->r[16];
    c->r[5] = 0x65; c->r[31] = 0x089124A8u; f_0886B68C(c);
    ARG(0) = c->r[16];
    c->r[5] = 0x60; c->r[31] = 0x089124B4u; f_0886B144(c);
    ARG(0) = 0xFFFD8000u;
    *W(c->r[16] + 96) = ARG(0);
    *W(c->r[16] + 104) = 0;
    ARG(0) = 0x58000;
    c->r[5] = 0xFFFFB000u;
    *W(c->r[16] + 100) = ARG(0);
    *W(c->r[16] + 108) = c->r[5];
    *B(c->r[16] + 73) = (uint8_t)c->r[18];
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (obj): started from its parent (+88): the state (+4) on, layer 3, facing / colours (one shade up
 * with +3 set) / layers / look / box / character / +164 copied, +72 set; then 0x08928CC8. */
SFA_FUNC(08928C28, copy_parent_shade) {
    c->r[29] -= 0x20;
    c->r[5] = ARG(0);
    c->r[6] = *W(c->r[5] + 88);
    ARG(0) = *B(c->r[5] + 4) + 1;
    c->r[7] = 3;
    *B(c->r[5] + 4) = (uint8_t)ARG(0);
    *B(c->r[5] + 9) = (uint8_t)c->r[7];
    ARG(0) = *B(c->r[6] + 11);
    c->r[7] = *B(c->r[5] + 3);
    *B(c->r[5] + 11) = (uint8_t)ARG(0);
    c->r[8] = (uint32_t)S8(c->r[6] + 12);
    ARG(0) = c->r[5];
    *B(c->r[5] + 12) = (uint8_t)c->r[8];
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = *B(c->r[6] + 13);
    if (c->r[7] != 0) c->r[5] += 1;
    c->r[7] = ARG(0);
    *B(c->r[7] + 13) = (uint8_t)c->r[5];
    ARG(0) = *B(c->r[6] + 14);
    c->r[5] = 1;
    *B(c->r[7] + 14) = (uint8_t)ARG(0);
    *B(c->r[7] + 72) = (uint8_t)c->r[5];
    ARG(0) = *B(c->r[6] + 15); *B(c->r[7] + 15) = (uint8_t)ARG(0);
    ARG(0) = *H(c->r[6] + 24); *H(c->r[7] + 24) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)S16(c->r[6] + 38); *H(c->r[7] + 38) = (uint16_t)ARG(0);
    c->r[5] = *H(c->r[6] + 86);
    ARG(0) = c->r[7];
    *H(c->r[7] + 86) = (uint16_t)c->r[5];
    c->r[5] = *W(c->r[6] + 164);
    *W(c->r[7] + 164) = c->r[5];
    c->r[31] = 0x08928CBCu; f_08928CC8(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): out on +76 with the +83 timer 30 (-59 / 0x51 on the ground, -15 / 0x54 airborne) and
 * its 20 words at +848 cleared; then 0x08861848. */
SFA_FUNC(08938340, out76_clear20) {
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
        int air = ARG(0) != 0;
        ARG(0) = c->r[16];
        if (air) { c->r[5] = 0xFFFFFFF1u; c->r[6] = 0x54; c->r[31] = 0x089383B0u; f_088823E0(c); }
        else { c->r[5] = 0xFFFFFFC5u; c->r[6] = 0x51; c->r[31] = 0x08938398u; f_088823E0(c); }
        c->r[5] = c->r[16] + 0x350;
        ARG(0) = 0;
        do {
            *W(c->r[5]) = 0;
            ARG(0) += 1;
            c->r[6] = (int32_t)ARG(0) < 20;
            c->r[5] += 4;
        } while (c->r[6] != 0);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089383D4u; f_08861848(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): the state (+4) on, layer 0, its handlers (0x08A734E4 / 0x08A73564 / 0x08A71174 /
 * 0x08A7113C), 0x08876998, grounded, +112 0xFF, +344 -1, 0x0887684C (+346 + 0x19), +78 0x16 and
 * 0x08941270. */
SFA_FUNC(089411D0, setup_handlers_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 4);
    *B(c->r[16] + 9) = 0;
    ARG(0) += 1;
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    ARG(0) = 0x08A734E4u; *W(c->r[16] + 352) = ARG(0);
    ARG(0) = 0x08A73564u; *W(c->r[16] + 356) = ARG(0);
    ARG(0) = 0x08A71174u; *W(c->r[16] + 128) = ARG(0);
    ARG(0) = 0x08A7113Cu; *W(c->r[16] + 200) = ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x08941228u; f_08876998(c);
    *B(c->r[16] + 73) = 0;
    c->r[5] = (uint32_t)S8(c->r[16] + 346);
    ARG(0) = 0xFF;
    c->r[6] = 0xFFFFFFFFu;
    *H(c->r[16] + 112) = (uint16_t)ARG(0);
    c->r[5] += 0x19;
    *B(c->r[16] + 344) = (uint8_t)c->r[6];
    c->r[5] &= 0xFFFF;
    ARG(0) = c->r[16]; c->r[31] = 0x08941250u; f_0887684C(c);
    ARG(0) = 0x16;
    *B(c->r[16] + 78) = (uint8_t)ARG(0);
    ARG(0) = c->r[16]; c->r[31] = 0x08941260u; f_08941270(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): landed (0x08862004 set): state 6 at the floor, grounded, 0x092E124B +194 * 8 + 60,
 * 0x0887E560, 0x0886E3CC (8, 16) for itself and the owner, move 0xC, 0x0886B68C (+194 + 0x55) and
 * 0x0886DDCC; else 0x08947BD0. */
SFA_FUNC(08944BBC, land_e3cc_c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08944BD4u; f_08862004(c);
    if (c->r[2] == 0) { ARG(0) = c->r[16]; c->r[31] = 0x08944BE4u; f_08947BD0(c); }
    else {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = 6;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        ARG(0) <<= 16;
        c->r[17] = (uint32_t)S8(c->r[16] + 194);
        *W(c->r[16] + 20) = ARG(0);
        ARG(0) = c->r[17] << 3;
        c->r[5] = 0x092E0000u;
        *B(c->r[16] + 73) = 0;
        ARG(0) += 0x3C;
        c->r[5] += 0x1228;
        *B(c->r[5] + 35) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; c->r[31] = 0x08944C20u; f_0887E560(c);
        ARG(0) = c->r[16];
        c->r[5] = 8; c->r[6] = 0x10; c->r[31] = 0x08944C30u; f_0886E3CC(c);
        ARG(0) = *W(c->r[16] + 92);
        c->r[5] = 8; c->r[6] = 0x10; c->r[31] = 0x08944C40u; f_0886E3CC(c);
        ARG(0) = c->r[16];
        c->r[5] = 0xC; c->r[31] = 0x08944C4Cu; f_088616EC(c);
        c->r[5] = c->r[17] + 0x55;
        ARG(0) = c->r[16]; c->r[31] = 0x08944C58u; f_0886B68C(c);
        ARG(0) = c->r[16]; c->r[31] = 0x08944C60u; f_0886DDCC(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): landing (0x08952500 negative, +75 negative, y -0x6000, at the floor) state 5,
 * grounded with +235 cleared, 0x0887C614 and move +194 * 2 + 0x1D; else 0x08861848. */
SFA_FUNC(08951890, land_by_194_1d) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089518A4u; f_08952500(c);
    int land = 0, mid = 0;
    if ((int32_t)c->r[2] < 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 75);
        if ((int32_t)ARG(0) < 0) {
            ARG(0) = (uint32_t)S16(c->r[16] + 132);
            c->r[5] = 0xFFFFA000u;
            c->r[6] = (uint32_t)S16(c->r[16] + 22);
            *W(c->r[16] + 108) = c->r[5];
            c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[6];
            land = c->r[5] == 0;
            mid = !land;
            c->r[5] = 5;
        }
    }
    if (land) {
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        ARG(0) = 0;
        *B(c->r[16] + 235) = 0;
        *B(c->r[16] + 73) = 0;
        *H(c->r[16] + 20) = 0;
        ARG(0) = c->r[16]; c->r[31] = 0x08951908u; f_0887C614(c);
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        ARG(0) = c->r[16];
        c->r[5] = ((c->r[5] << 1) + 0x1D) & 0xFFFF;
        c->r[31] = 0x08951920u; f_088616EC(c);
    } else if (mid) { ARG(0) = c->r[16]; c->r[31] = 0x089518DCu; f_08861848(c); }
    else { ARG(0) = c->r[16]; c->r[31] = 0x08951930u; f_08861848(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x08956880; rising slower than 2 the first time (+828's +8) move 0xF; falling the state
 * (+7) on, thrown (x 1.5, +100 -8), sound 0x207 and move 7; else 0x08956840 and 0x08861848. */
SFA_FUNC(089540E0, apex_move_f) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089540F4u; f_08956880(c);
    ARG(0) = *W(c->r[16] + 100);
    c->r[5] = 0x20000;
    c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
    int slow = c->r[5] != 0;
    c->r[5] = c->r[16] + 0x334;
    if (slow) {
        c->r[6] = (uint32_t)S8(c->r[5] + 8);
        if (c->r[6] == 0) {
            ARG(0) = 1;
            *B(c->r[5] + 8) = (uint8_t)ARG(0);
            ARG(0) = c->r[16];
            c->r[5] = 0xF; c->r[31] = 0x08954128u; f_088616EC(c);
            goto done;
        }
    }
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 0x20000;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[5] + 0xFFFF8000u;
        *W(c->r[16] + 96) = ARG(0);
        c->r[5] = (uint32_t)S8(c->r[16] + 337);
        ARG(0) = 0xFFF80000u;
        *W(c->r[16] + 100) = ARG(0);
        ARG(0) = c->r[16];
        c->r[6] = 0x207; c->r[31] = 0x0895417Cu; f_0887C408(c);
        ARG(0) = c->r[16];
        c->r[5] = 7; c->r[31] = 0x08954188u; f_088616EC(c);
    } else {
        ARG(0) = c->r[16]; c->r[31] = 0x08954140u; f_08956840(c);
        ARG(0) = c->r[16]; c->r[31] = 0x08954148u; f_08861848(c);
    }
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x08956880; rising slower than 2 the first time (+828's +8) move 0x10; falling the state
 * (+7) on with +830 10, and for +194 0 state 15 stopped with move 0xB; else 0x08956840 and
 * 0x08861848. */
SFA_FUNC(08954C7C, apex_move_10) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08954C90u; f_08956880(c);
    ARG(0) = *W(c->r[16] + 100);
    c->r[5] = 0x20000;
    c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
    int slow = c->r[5] != 0;
    c->r[5] = c->r[16] + 0x334;
    if (slow) {
        c->r[6] = (uint32_t)S8(c->r[5] + 8);
        if (c->r[6] == 0) {
            ARG(0) = 1;
            *B(c->r[5] + 8) = (uint8_t)ARG(0);
            ARG(0) = c->r[16];
            c->r[5] = 0x10; c->r[31] = 0x08954CC4u; f_088616EC(c);
            goto done;
        }
    }
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 0xA;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[16] + 0x334;
        *B(ARG(0) + 2) = (uint8_t)c->r[5];
        ARG(0) = (uint32_t)S8(c->r[16] + 194);
        int other = ARG(0) != 0;
        ARG(0) = 0xF;
        if (!other) {
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            *W(c->r[16] + 104) = 0;
            *W(c->r[16] + 96) = 0;
            ARG(0) = c->r[16];
            c->r[5] = 0xB; c->r[31] = 0x08954D24u; f_088616EC(c);
        }
    } else {
        ARG(0) = c->r[16]; c->r[31] = 0x08954CDCu; f_08956840(c);
        ARG(0) = c->r[16]; c->r[31] = 0x08954CE4u; f_08861848(c);
    }
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): the state (+7) on, x 160 toward its side, 0x0895A71C 2 and 3, the +82 timer 32, +108
 * at 0x08821330's x, sound 0x207, +1 set and 0x0886163C (0x40). */
SFA_FUNC(08957CFC, warp_move40) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = (uint32_t)S8(c->r[16] + 337);
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = (uint32_t)S16(c->r[16] + 18);
    if (c->r[5] == 0) ARG(0) += 0xFFFFFF60u;
    else ARG(0) += 0xA0;
    *H(c->r[16] + 18) = (uint16_t)ARG(0);
    ARG(0) = c->r[16];
    c->r[5] = 2; c->r[31] = 0x08957D44u; f_0895A71C(c);
    ARG(0) = c->r[16];
    c->r[5] = 3; c->r[31] = 0x08957D50u; f_0895A71C(c);
    ARG(0) = 0x20;
    c->r[5] = c->r[16] + 0x52;
    *B(c->r[5]) = (uint8_t)ARG(0);
    ARG(0) = c->r[16]; c->r[31] = 0x08957D64u; f_08821330(c);
    ARG(0) = (uint32_t)S16(c->r[2] + 18);
    c->r[5] = c->r[16] + 0x6C;
    *H(c->r[5]) = (uint16_t)ARG(0);
    c->r[5] = (uint32_t)S8(c->r[16] + 337);
    ARG(0) = c->r[16];
    c->r[6] = 0x207; c->r[31] = 0x08957D80u; f_0887C408(c);
    ARG(0) = 1;
    *B(c->r[16] + 1) = (uint8_t)ARG(0);
    ARG(0) = c->r[16];
    c->r[5] = 0x40; c->r[31] = 0x08957D94u; f_0886163C(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): 0x0897536C, 0x08861848; placed at its parent (+88) plus the 0x08A90106 offset by +77
 * (mirrored by facing). */
SFA_FUNC(08974D18, place_at_parent) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 88);
    c->r[31] = 0x08974D34u; f_0897536C(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08974D3Cu; f_08861848(c);
    ARG(0) = (uint32_t)S16(c->r[17] + 18);
    c->r[5] = (uint32_t)S8(c->r[16] + 77);
    *H(c->r[16] + 18) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)S16(c->r[17] + 22);
    c->r[8] = *B(c->r[16] + 11);
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    ARG(0) = c->r[5] << 1;
    c->r[5] = ARG(0) + ARG(0);
    ARG(0) = 0x08A90106u;
    c->r[7] = (uint32_t)S16(c->r[16] + 18);
    c->r[6] = (uint32_t)S16(c->r[16] + 22);
    c->r[5] += ARG(0);
    ARG(0) = (uint32_t)S16(c->r[5]);
    if (c->r[8] != 0) ARG(0) = c->r[7] + ARG(0);
    else ARG(0) = c->r[7] - ARG(0);
    *H(c->r[16] + 18) = (uint16_t)ARG(0);
    c->r[7] = (uint32_t)S16(c->r[5] + 2);
    c->r[7] = c->r[6] + c->r[7];
    *H(c->r[16] + 22) = (uint16_t)c->r[7];
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

SFA_FUNC(089926B0, land_2f_2668) { land_2f_or_4c(c, f_08992668, 0x089926C4u, 0x08992708u, 0x08992724u, 0x08992730u, 0x08992748u, 0x08992750u); }
SFA_FUNC(08998A00, land_2f_89b8) { land_2f_or_4c(c, f_089989B8, 0x08998A14u, 0x08998A58u, 0x08998A74u, 0x08998A80u, 0x08998A98u, 0x08998AA0u); }

/* (fighter): with +77 positive 0x08861848 and 0x089A04D8; else its +830 timer: when out 0x089A080C,
 * else the state (+7) on, +829 on, 0x0886CA2C (3), 0x08837098, 0x089A0454, 0x089A04A4 and move
 * 0x12. */
SFA_FUNC(089A064C, timer_move12) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] > 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x089A06ECu; f_08861848(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089A06F4u; f_089A04D8(c);
    } else {
        ARG(0) = c->r[16] + 0x334;
        c->r[5] = (uint32_t)S8(ARG(0) + 6) - 1;
        c->r[6] = c->r[5] << 24;
        *B(ARG(0) + 6) = (uint8_t)c->r[5];
        c->r[5] = (uint32_t)((int32_t)c->r[6] >> 24);
        int wait = (int32_t)c->r[5] >= 0;
        c->r[5] = ARG(0);
        if (!wait) { ARG(0) = c->r[16]; c->r[31] = 0x089A068Cu; f_089A080C(c); }
        else {
            ARG(0) = *B(c->r[16] + 7) + 1;
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            c->r[6] = (uint32_t)S8(c->r[5] + 5);
            ARG(0) = c->r[16];
            c->r[6] += 1;
            *B(c->r[5] + 5) = (uint8_t)c->r[6];
            c->r[5] = 3; c->r[31] = 0x089A06B8u; f_0886CA2C(c);
            ARG(0) = c->r[16]; c->r[31] = 0x089A06C0u; f_08837098(c);
            ARG(0) = c->r[16]; c->r[31] = 0x089A06C8u; f_089A0454(c);
            ARG(0) = c->r[16]; c->r[31] = 0x089A06D0u; f_089A04A4(c);
            ARG(0) = c->r[16];
            c->r[5] = 0x12; c->r[31] = 0x089A06DCu; f_088616EC(c);
        }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj, target): +840 the target's character, 0x088D3488; state 2, +235 set, +127 8 and the
 * target's 0x7F, +573 0x35 on both, 0x088D34F4 (4), 0x088D2DE4 (target), 0x088D2D34 and move 0xA
 * (+236 2) or 0xB. */
SFA_FUNC(089C7EB8, grab_target_ab) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = c->r[5];
    *W(c->r[29] + 16) = c->r[16];
    c->r[5] = (uint32_t)S8(c->r[17] + 337);
    c->r[16] = ARG(0);
    *W(c->r[29] + 24) = c->r[31];
    *W(c->r[16] + 840) = c->r[5];
    c->r[31] = 0x089C7EDCu; f_088D3488(c);
    ARG(0) = 2;
    c->r[5] = 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = 8;
    *B(c->r[16] + 235) = (uint8_t)c->r[5];
    *B(c->r[16] + 127) = (uint8_t)ARG(0);
    ARG(0) = 0x7F;
    *B(c->r[17] + 127) = (uint8_t)ARG(0);
    ARG(0) = 0x35;
    *B(c->r[16] + 573) = (uint8_t)ARG(0);
    *B(c->r[17] + 573) = (uint8_t)ARG(0);
    ARG(0) = c->r[16];
    c->r[5] = 4; c->r[31] = 0x089C7F14u; f_088D34F4(c);
    ARG(0) = c->r[17]; c->r[31] = 0x089C7F1Cu; f_088D2DE4(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089C7F24u; f_088D2D34(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 236);
    c->r[5] = 2;
    int two = ARG(0) == c->r[5];
    ARG(0) = c->r[16];
    if (two) { c->r[5] = 0xA; c->r[31] = 0x089C7F40u; f_088616EC(c); }
    else { c->r[5] = 0xB; c->r[31] = 0x089C7F50u; f_088616EC(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj, counter): at step 0, once the count reaches +120, step 1 with +78 3; at step 1 0x08821044,
 * 0x089CF024, 0x089CF0A4 and the step on once landed; 0x088219B0 then 0x088215C4. */
SFA_FUNC(089CE234, wait_then_fall_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 5);
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) == 0) {
        c->r[6] = *B(c->r[16] + 120) & 0xFF;
        c->r[5] = (uint32_t)S16(c->r[5] + 2);
        c->r[6] = (uint32_t)((int32_t)(c->r[6] << 16) >> 16);
        c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
        int wait = c->r[5] != 0;
        ARG(0) += 1;
        if (!wait) {
            c->r[5] = 3;
            *B(c->r[16] + 5) = (uint8_t)ARG(0);
            *B(c->r[16] + 78) = (uint8_t)c->r[5];
        }
        ARG(0) = c->r[16]; c->r[31] = 0x089CE284u; f_088219B0(c);
    } else {
        c->r[5] = 1;
        if (ARG(0) == c->r[5]) {
            ARG(0) = c->r[16]; c->r[31] = 0x089CE29Cu; f_08821044(c);
            ARG(0) = c->r[16]; c->r[31] = 0x089CE2A4u; f_089CF024(c);
            ARG(0) = c->r[16]; c->r[31] = 0x089CE2ACu; f_089CF0A4(c);
            ARG(0) = (uint32_t)S8(c->r[16] + 78);
            if (ARG(0) == 0) {
                ARG(0) = *B(c->r[16] + 5) + 1;
                *B(c->r[16] + 5) = (uint8_t)ARG(0);
            }
        }
        ARG(0) = c->r[16]; c->r[31] = 0x089CE2CCu; f_088219B0(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089CE2D4u; f_088215C4(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): x moved by its speed, 0x089CF024; on landing the step (+5) and +126 on and 0x089D8C40 (0),
 * the step 5 when 0x089D5618 is set, else +82 from +138; else 0x08821AA8. */
SFA_FUNC(089D5438, land_bounce_8c40) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *W(c->r[16] + 16);
    c->r[6] = *W(c->r[16] + 96);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] += c->r[6];
    *W(c->r[16] + 16) = c->r[5];
    c->r[31] = 0x089D545Cu; f_089CF024(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 78);
    if (ARG(0) != 0) { ARG(0) = c->r[16]; c->r[31] = 0x089D54D4u; f_08821AA8(c); }
    else {
        ARG(0) = *B(c->r[16] + 5);
        c->r[5] = (uint32_t)S8(c->r[16] + 126);
        ARG(0) += 1;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
        ARG(0) = c->r[5] + 1;
        *B(c->r[16] + 126) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; c->r[31] = 0x089D5488u; f_089D5618(c);
        int set = c->r[2] != 0;
        ARG(0) = 5;
        if (!set) {
            c->r[5] = (uint32_t)S8(c->r[16] + 138);
            ARG(0) = c->r[16];
            *H(c->r[16] + 82) = (uint16_t)c->r[5];
            c->r[5] = 0; c->r[31] = 0x089D54ACu; f_089D8C40(c);
        } else {
            *B(c->r[16] + 5) = (uint8_t)ARG(0);
            ARG(0) = c->r[16];
            c->r[5] = 0; c->r[31] = 0x089D54C4u; f_089D8C40(c);
        }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj, counter): until the count, step 0 0x089D69A0 (obj, counter); step 1 the +82 wait then step
 * 2; later 0x089D68A8 and 0x088215C4; at the count the state (+4) 2. */
SFA_FUNC(089D68F4, until_wait_69a0) {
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
        if (c->r[5] == 0) {
            c->r[5] = ARG(0);
            ARG(0) = c->r[16]; c->r[31] = 0x089D693Cu; f_089D69A0(c);
        } else {
            ARG(0) = 1;
            if (c->r[5] == ARG(0)) {
                ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
                c->r[6] = ARG(0) << 16;
                *H(c->r[16] + 82) = (uint16_t)ARG(0);
                ARG(0) = (uint32_t)((int32_t)c->r[6] >> 16);
                int wait = (int32_t)ARG(0) >= 0;
                ARG(0) = c->r[5] + 1;
                if (!wait) *B(c->r[16] + 5) = (uint8_t)ARG(0);
            } else {
                ARG(0) = c->r[16]; c->r[31] = 0x089D6978u; f_089D68A8(c);
                ARG(0) = c->r[16]; c->r[31] = 0x089D6980u; f_088215C4(c);
            }
        }
    } else {
        ARG(0) = 2;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}
