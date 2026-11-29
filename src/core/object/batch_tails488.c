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
void f_0880A6CC(Cpu *c); void f_0880B6CC(Cpu *c); void f_08816EDC(Cpu *c); void f_08819144(Cpu *c);
void f_08821424(Cpu *c); void f_088215C4(Cpu *c); void f_0882196C(Cpu *c); void f_088219B0(Cpu *c);
void f_08837690(Cpu *c); void f_0883771C(Cpu *c); void f_0883E0EC(Cpu *c); void f_0886163C(Cpu *c);
void f_088616EC(Cpu *c); void f_08861848(Cpu *c); void f_08862004(Cpu *c); void f_08864740(Cpu *c);
void f_0886B058(Cpu *c); void f_0886BF84(Cpu *c); void f_0886DDCC(Cpu *c); void f_0886E354(Cpu *c);
void f_0887684C(Cpu *c); void f_088768F0(Cpu *c); void f_088769D8(Cpu *c); void f_0887C614(Cpu *c);
void f_0887DF88(Cpu *c); void f_0887E520(Cpu *c); void f_0887FB60(Cpu *c); void f_0887FD2C(Cpu *c);
void f_088823E0(Cpu *c); void f_0888288C(Cpu *c); void f_08886E18(Cpu *c); void f_0888845C(Cpu *c);
void f_088A8E0C(Cpu *c); void f_088A8E64(Cpu *c); void f_088D31AC(Cpu *c); void f_088D3EC0(Cpu *c);
void f_088EFBF4(Cpu *c); void f_088EFEF0(Cpu *c); void f_088F3F48(Cpu *c); void f_088F3FA4(Cpu *c);
void f_088F58E4(Cpu *c); void f_088F8A9C(Cpu *c); void f_088F8AF8(Cpu *c); void f_088FBDF0(Cpu *c);
void f_08904B1C(Cpu *c); void f_0891EFAC(Cpu *c); void f_08932F1C(Cpu *c); void f_08948120(Cpu *c);
void f_0894CAB4(Cpu *c); void f_08952558(Cpu *c); void f_0895A6B0(Cpu *c); void f_0895F288(Cpu *c);
void f_089870B0(Cpu *c); void f_089870D8(Cpu *c); void f_08987404(Cpu *c); void f_08992FC0(Cpu *c);
void f_0899A368(Cpu *c); void f_089A84DC(Cpu *c); void f_089A85AC(Cpu *c); void f_089A9144(Cpu *c);
void f_089AAD28(Cpu *c); void f_089ADC14(Cpu *c); void f_089ADC84(Cpu *c); void f_089ADE08(Cpu *c);
void f_089ADE7C(Cpu *c); void f_089B0784(Cpu *c); void f_089B29CC(Cpu *c); void f_089BD2B4(Cpu *c);
void f_089D903C(Cpu *c); void f_089E0324(Cpu *c);

/* (slot): first (+7 clear) the slot set to state 19 (+8 1, +2 4, +11 -1); after it +4 0x4F,
 * 0x08816EDC (1, +3) and +2 6. */
SFA_FUNC(0881821C, slot_state_19_or_4f) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 7);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = 1; c->r[5] = 0x13;
        *B(c->r[16] + 8) = (uint8_t)ARG(0);
        ARG(0) = 4;
        *B(c->r[16] + 4) = (uint8_t)c->r[5];
        c->r[5] = 0xFFFFFFFFu;
        *B(c->r[16] + 2) = (uint8_t)ARG(0);
        *B(c->r[16] + 11) = (uint8_t)c->r[5];
    } else {
        ARG(0) = 0x4F;
        c->r[5] = (uint32_t)S8(c->r[16] + 3);
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
        ARG(0) = 1; c->r[31] = 0x08818278u; f_08816EDC(c);
        ARG(0) = 6;
        *B(c->r[16] + 2) = (uint8_t)ARG(0);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (state): kinds 2 / 3 (+11) skip the 0x089FE5F8 message (drawn while +1 is set); first (+0 clear)
 * the state set on, after it 0x0883E0EC. */
SFA_FUNC(0883E074, message_then_e0ec) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 32) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 11);
    c->r[5] = 2;
    *W(c->r[29] + 36) = c->r[31];
    int k2 = ARG(0) == c->r[5];
    c->r[5] = 3;
    if (!k2 && ARG(0) != c->r[5]) {
        ARG(0) = (uint32_t)S8(c->r[16] + 1);
        int none = ARG(0) == 0;
        ARG(0) = 0x08A00000u;
        if (!none) {
            c->r[5] = 2; c->r[6] = 0x78; c->r[7] = 5; c->r[8] = 0xB;
            ARG(0) = 0x089FE5F8u; c->r[31] = 0x0883E0C0u; f_0880A6CC(c);
        }
    }
    ARG(0) = (uint32_t)S8(c->r[16]);
    int started = ARG(0) != 0;
    ARG(0) += 1;
    if (!started) *B(c->r[16]) = (uint8_t)ARG(0);
    else { ARG(0) = c->r[16]; c->r[31] = 0x0883E0DCu; f_0883E0EC(c); }
    c->r[16] = *W(c->r[29] + 32);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}

/* (fighter): the stands stepped (0x0886E354) by 0x092E1228's +56: 0 the fighter's partner's (+92),
 * 1..2 both, 3 the first only, others none. */
SFA_FUNC(0886E2C8, stands_by_56) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S16(0x092E1228u + 56);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)c->r[5] > 0) {
        ARG(0) = (int32_t)c->r[5] < 3;
        int both = ARG(0) != 0;
        ARG(0) = 0x092E0000u;
        if (both) {
            ARG(0) = 0x092E47D0u; c->r[31] = 0x0886E328u; f_0886E354(c);
            ARG(0) = 0x092E4C68u; c->r[31] = 0x0886E334u; f_0886E354(c);
        } else {
            ARG(0) = (int32_t)c->r[5] < 4;
            int one = ARG(0) != 0;
            ARG(0) = 0x092E0000u;
            if (one) { ARG(0) = 0x092E47D0u; c->r[31] = 0x0886E348u; f_0886E354(c); }
        }
    } else if ((int32_t)c->r[5] >= 0) {
        ARG(0) = *W(ARG(0) + 92);
        c->r[31] = 0x0886E2F4u; f_0886E354(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): its throw (speeds +96 / +100, pulls +104 / +108) by +78: clear 0x3A0000 / -0x180000 /
 * -0x74000 / 0x30000, set -0x3A0000 / 0x180000 / 0x74000 / -0x30000; then 0x0887FB60. */
SFA_FUNC(0887F578, throw_by_78) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 78);
    *W(c->r[29] + 16) = c->r[31];
    int set = c->r[5] != 0;
    c->r[5] = 0xFFC60000u;
    if (!set) {
        c->r[5] = 0x3A0000u; *W(ARG(0) + 96) = c->r[5];
        c->r[5] = 0xFFE80000u; *W(ARG(0) + 100) = c->r[5];
        c->r[5] = 0xFFF8C000u; *W(ARG(0) + 104) = c->r[5];
        c->r[5] = 0x30000u; *W(ARG(0) + 108) = c->r[5];
    } else {
        *W(ARG(0) + 96) = c->r[5];
        c->r[5] = 0x180000u; *W(ARG(0) + 100) = c->r[5];
        c->r[5] = 0x74000u; *W(ARG(0) + 104) = c->r[5];
        c->r[5] = 0xFFFD0000u; *W(ARG(0) + 108) = c->r[5];
    }
    c->r[31] = 0x0887F5DCu; f_0887FB60(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): once the owner is gone its character's bit set in 0x092E1233; with +77 it is cleared
 * and 0x0887E520 (fighter, 7, 0x47); then 0x08861848 (a second kind). */
SFA_FUNC(08956B80, gone_mark_e520_b) {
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
        c->r[6] = 0x47; c->r[31] = 0x08956BD8u; f_0887E520(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08956BE0u; f_08861848(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): drawn only while 0x092E1228's +37 / +78 are set; else 0x0895A6B0, then moved and drawn,
 * or the state (+4) on once the owner is gone. */
SFA_FUNC(0895B20C, pause_or_step) {
    c->r[29] -= 0x20;
    c->r[5] = 0x092E1228u;
    c->r[6] = (uint32_t)S8(c->r[5] + 37);
    c->r[5] = (uint32_t)S8(c->r[5] + 78);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[6] | c->r[5];
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) != 0) { ARG(0) = c->r[16]; c->r[31] = 0x0895B278u; f_088215C4(c); }
    else {
        ARG(0) = c->r[16]; c->r[31] = 0x0895B240u; f_0895A6B0(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 75);
        if ((int32_t)ARG(0) < 0) {
            ARG(0) = *B(c->r[16] + 4) + 1;
            *B(c->r[16] + 4) = (uint8_t)ARG(0);
        } else {
            ARG(0) = c->r[16]; c->r[31] = 0x0895B254u; f_088219B0(c);
            ARG(0) = c->r[16]; c->r[31] = 0x0895B25Cu; f_088215C4(c);
        }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x0895F288 with +123 negative; else on 0x08862004 state 4 (+7), y at the floor, +20 /
 * +73 / +262 cleared and move 0x2C, or 0x08861848. */
SFA_FUNC(0895F168, land_move2c) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 123);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) { ARG(0) = c->r[16]; c->r[31] = 0x0895F188u; f_0895F288(c); }
    else {
        ARG(0) = c->r[16]; c->r[31] = 0x0895F198u; f_08862004(c);
        int land = c->r[2] != 0;
        ARG(0) = 4;
        if (land) {
            c->r[5] = (uint32_t)S16(c->r[16] + 132);
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            *H(c->r[16] + 22) = (uint16_t)c->r[5];
            *H(c->r[16] + 20) = 0;
            *B(c->r[16] + 73) = 0;
            *B(c->r[16] + 262) = 0;
            ARG(0) = c->r[16];
            c->r[5] = 0x2C; c->r[31] = 0x0895F1D4u; f_088616EC(c);
        } else { ARG(0) = c->r[16]; c->r[31] = 0x0895F1A8u; f_08861848(c); }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): 0x089870D8 when 0x089870B0 is set; else its countdown (+82): at 0 the state (+7) on with
 * +82 20, otherwise 0x08987404 and 0x08861848. */
SFA_FUNC(08986E0C, by_70b0_countdown) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08986E20u; f_089870B0(c);
    if (c->r[2] != 0) { ARG(0) = c->r[16]; c->r[31] = 0x08986E30u; f_089870D8(c); }
    else {
        ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
        c->r[5] = ARG(0) << 16;
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
        ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
        if (ARG(0) == 0) {
            ARG(0) = *B(c->r[16] + 7);
            c->r[5] = 0x14;
            ARG(0) += 1;
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            *H(c->r[16] + 82) = (uint16_t)c->r[5];
        } else {
            ARG(0) = c->r[16]; c->r[31] = 0x08986E70u; f_08987404(c);
            ARG(0) = c->r[16]; c->r[31] = 0x08986E78u; f_08861848(c);
        }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): x (+16) moved by its speed (+96) toward its facing, the speed by its pull (+104); once
 * it reverses 0x08864740, else 0x089A85AC and 0x08861848. */
SFA_FUNC(089A6BF4, slide_stop) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[6] = *B(c->r[16] + 11);
    c->r[5] = *W(c->r[16] + 16);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = *W(c->r[16] + 96);
    if (c->r[6] != 0) c->r[5] += ARG(0);
    else { c->r[6] = 0 - ARG(0); c->r[5] += c->r[6]; }
    c->r[6] = *W(c->r[16] + 104);
    *W(c->r[16] + 16) = c->r[5];
    ARG(0) += c->r[6];
    *W(c->r[16] + 96) = ARG(0);
    if ((int32_t)ARG(0) < 0) { ARG(0) = c->r[16]; c->r[31] = 0x089A6C40u; f_08864740(c); }
    else {
        ARG(0) = c->r[16]; c->r[31] = 0x089A6C50u; f_089A85AC(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089A6C58u; f_08861848(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x08862004; once falling the state (+7) on, pull -0x9000, motion cleared, move 0x14 and
 * 0x0886DDCC; else 0x089A84DC. */
SFA_FUNC(089A7514, fall_move14_c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089A7528u; f_08862004(c);
    ARG(0) = *W(c->r[16] + 100);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 0xFFFF0000u;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[5] + 0x7000;
        *W(c->r[16] + 108) = ARG(0);
        *W(c->r[16] + 104) = 0;
        *W(c->r[16] + 100) = 0;
        *W(c->r[16] + 96) = 0;
        ARG(0) = c->r[16];
        c->r[5] = 0x14; c->r[31] = 0x089A7564u; f_088616EC(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089A756Cu; f_0886DDCC(c);
    } else { ARG(0) = c->r[16]; c->r[31] = 0x089A757Cu; f_089A84DC(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj, other): with the other's +77 set the state (+5) on at the other's position, 0x089A9144 and
 * look 0x08A9D968's +32; then moved and freed. */
SFA_FUNC(089A9000, other_77_place_look) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S8(c->r[5] + 77);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[5];
    if (c->r[6] != 0) {
        c->r[5] = ARG(0);
        ARG(0) = *B(c->r[16] + 5) + 1;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
        c->r[6] = *W(c->r[5] + 16);
        ARG(0) = c->r[16];
        *W(c->r[16] + 16) = c->r[6];
        c->r[6] = *W(c->r[5] + 20);
        *W(c->r[16] + 20) = c->r[6];
        c->r[31] = 0x089A9044u; f_089A9144(c);
        ARG(0) = 0x08A9D968u;
        c->r[5] = *W(ARG(0) + 32);
        ARG(0) = c->r[16]; c->r[31] = 0x089A9058u; f_0882196C(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089A9060u; f_088219B0(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089A9068u; f_08821424(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 1 after starting (+4 1, +5 0, +6 7, +7 0, +236 8, +11 / +78 from +697, 0x089AAD28)
 * when 0x0886BF84 allows it, else 0. */
SFA_FUNC(089AAD88, try_start_ad28) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = 0;
    c->r[31] = 0x089AADA4u; f_0886BF84(c);
    int ok = c->r[2] != 0;
    ARG(0) = 1;
    if (ok) {
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
        ARG(0) = 7;
        *B(c->r[16] + 5) = 0;
        *B(c->r[16] + 6) = (uint8_t)ARG(0);
        *B(c->r[16] + 7) = 0;
        ARG(0) = 8;
        c->r[5] = (uint32_t)S8(c->r[16] + 697);
        *B(c->r[16] + 236) = (uint8_t)ARG(0);
        *B(c->r[16] + 11) = (uint8_t)c->r[5];
        c->r[17] = 1;
        *B(c->r[16] + 78) = (uint8_t)c->r[5];
        ARG(0) = c->r[16]; c->r[31] = 0x089AADE0u; f_089AAD28(c);
    }
    c->r[2] = c->r[17];
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* Falling with any of the buttons mask held (+760 | +762): with +290 bits 0..1, the partner (+92)
 * out of play and 0x0886B058 (fighter, move) the special (fn_yes), otherwise fn_no. */
static void fall_special(Cpu *c, uint32_t mask, uint32_t move, void (*fn_yes)(Cpu *), uint32_t b1,
                         void (*fn_no)(Cpu *), uint32_t b2, uint32_t b0) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 100);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) {
        ARG(0) = *H(c->r[16] + 760);
        c->r[5] = *H(c->r[16] + 762);
        ARG(0) = (ARG(0) | c->r[5]) & mask;
        if (ARG(0) != 0) {
            c->r[5] = *H(c->r[16] + 290) & 3;
            ARG(0) = *W(c->r[16] + 92);
            int yes = 0;
            if (c->r[5] != 0) {
                ARG(0) = (uint32_t)S8(ARG(0) + 238);
                int busy = ARG(0) != 0;
                ARG(0) = c->r[16];
                if (!busy) {
                    c->r[5] = move; c->r[31] = b0; f_0886B058(c);
                    yes = c->r[2] != 0;
                }
            }
            ARG(0) = c->r[16];
            if (yes) { c->r[31] = b1; fn_yes(c); }
            else { c->r[31] = b2; fn_no(c); }
        }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): punch buttons (0x70) while falling: 0x089ADC14 on move 0x5E, else 0x089ADC84. */
SFA_FUNC(089ADB90, fall_punch_5e) { fall_special(c, 0x70, 0x5E, f_089ADC14, 0x089ADBF4u, f_089ADC84, 0x089ADC04u, 0x089ADBE4u); }

/* (fighter): kick buttons (0x380) while falling: 0x089ADE08 on move 0x5F, else 0x089ADE7C. */
SFA_FUNC(089ADD84, fall_kick_5f) { fall_special(c, 0x380, 0x5F, f_089ADE08, 0x089ADDE8u, f_089ADE7C, 0x089ADDF8u, 0x089ADDD8u); }

/* (fighter): unless in play (+373) its x (+16) moved by its speed (+96) when +752 has bit 1 or 0
 * (bit 0 reversed), toward its facing; then 0x089B0784. */
SFA_FUNC(089B070C, drift_by_752) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 373);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] == 0) {
        c->r[5] = *H(ARG(0) + 752);
        c->r[7] = c->r[5] & 2;
        c->r[6] = *W(ARG(0) + 96);
        int move = 1;
        if (c->r[7] == 0) {
            c->r[5] &= 1;
            if (c->r[5] == 0) move = 0;
            else c->r[6] = 0 - c->r[6];
        }
        if (move) {
            c->r[5] = *B(ARG(0) + 11);
            if (c->r[5] == 0) c->r[6] = 0 - c->r[6];
            c->r[5] = *W(ARG(0) + 16) + c->r[6];
            *W(ARG(0) + 16) = c->r[5];
            c->r[31] = 0x089B0778u; f_089B0784(c);
        } else { c->r[31] = 0x089B074Cu; f_089B0784(c); }
    } else { c->r[31] = 0x089B0778u; f_089B0784(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): 0x089B29CC; at or below the floor the state (+7) on at the floor, +20 / +73 / +262
 * cleared; then 0x08861848 while +77 is clear. */
SFA_FUNC(089B1650, b29cc_land) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089B1664u; f_089B29CC(c);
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
        *B(c->r[16] + 262) = 0;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = 0x089B16B0u; f_08861848(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (tail, s0 the object): below 20 on its +82 0x089BD2B4; otherwise the +82 counted down, 0x089BD2B4
 * at 0, else 0x088D3EC0 and 0x088D31AC while +77 is clear; s0 and ra restored from the 0x20 frame. */
SFA_FUNC(089BCF30, count82_d2b4_tail) {
    ARG(0) = (uint32_t)S16(c->r[16] + 82);
    ARG(0) = (int32_t)ARG(0) < 20;
    if (ARG(0) != 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x089BCF48u; f_089BD2B4(c);
    } else {
        ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
        c->r[5] = ARG(0) << 16;
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
        ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
        if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = 0x089BCEA4u; f_089BD2B4(c); }
        else {
            ARG(0) = c->r[16]; c->r[31] = 0x089BCFACu; f_088D3EC0(c);
            ARG(0) = (uint32_t)S8(c->r[16] + 77);
            if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = 0x089BCFC0u; f_088D31AC(c); }
        }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): at +76 2: 0x089E0324 (0x11), 0x089D903C (obj, -24, 0x60, +136), +82 its animation's first
 * byte - 6 and the state (+5) on. */
SFA_FUNC(089D7A50, at_76_d903c) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 76);
    c->r[6] = 2;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == c->r[6]) {
        ARG(0) = 0x11; c->r[31] = 0x089D7A74u; f_089E0324(c);
        c->r[5] = (uint32_t)S8(c->r[16] + 136);
        ARG(0) = c->r[16];
        c->r[5] <<= 24;
        c->r[7] = (uint32_t)((int32_t)c->r[5] >> 24) & 0xFFFF;
        c->r[5] = 0xFFFFFFE8u;
        c->r[6] = 0x60; c->r[31] = 0x089D7A94u; f_089D903C(c);
        ARG(0) = *W(c->r[16] + 28);
        c->r[5] = *B(c->r[16] + 5);
        ARG(0) = *B(ARG(0));
        c->r[5] += 1;
        ARG(0) -= 6;
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
        *B(c->r[16] + 5) = (uint8_t)c->r[5];
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* With +76 set: state 2 (+7), out of play (+237 -1), +82 30, 0x088823E0 (fighter, dx, look) by +73
 * (clear / set pairs) and fn; then 0x08861848. */
static void out_by_76(Cpu *c, uint32_t dx0, uint32_t lk0, uint32_t dx1, uint32_t lk1,
                      void (*fn)(Cpu *), uint32_t b1, uint32_t b2, uint32_t b3) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 76);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = 2; c->r[5] = 0xFFFFFFFFu;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 237) = (uint8_t)c->r[5];
        ARG(0) = 0x1E;
        c->r[5] = (uint32_t)S8(c->r[16] + 73);
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
        if (c->r[5] != 0) { c->r[5] = dx1; ARG(0) = lk1; }
        else { c->r[5] = dx0; ARG(0) = lk0; }
        c->r[6] = ARG(0);
        ARG(0) = c->r[16]; c->r[31] = b1; f_088823E0(c);
        ARG(0) = c->r[16]; c->r[31] = b2; fn(c);
    }
    ARG(0) = c->r[16]; c->r[31] = b3; f_08861848(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): its timer (+112) counted down; while it lasts 0x0888845C, at the end step +129 on with
 * +141 / +140 / +6 reset and +10 0x50 (0x100 with +92). */
SFA_FUNC(0888833C, timer112_step) {
    c->r[29] -= 0x20;
    c->r[6] = *W(ARG(0) + 112) - 1;
    *W(c->r[29] + 16) = c->r[31];
    *W(ARG(0) + 112) = c->r[6];
    if ((int32_t)c->r[6] >= 0) { c->r[31] = 0x088883A8u; f_0888845C(c); }
    else {
        c->r[5] = *B(ARG(0) + 129) + 1;
        c->r[6] = 1;
        *B(ARG(0) + 129) = (uint8_t)c->r[5];
        *B(ARG(0) + 141) = 0;
        *B(ARG(0) + 140) = (uint8_t)c->r[6];
        c->r[5] = *B(ARG(0) + 92);
        *H(ARG(0) + 6) = 0;
        c->r[5] = c->r[5] != 0 ? 0x100 : 0x50;
        *H(ARG(0) + 10) = (uint16_t)c->r[5];
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): the state (+4) on, +148 cleared, +86 10, layer 3 (+9), +38 / +11..+15 cleared, +24 7,
 * 0x088A8E0C and 0x088A8E64. */
SFA_FUNC(088A8B60, obj_reset_8e0c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 4) + 1;
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    ARG(0) = 0xA;
    *W(c->r[16] + 148) = 0;
    c->r[6] = 3;
    *H(c->r[16] + 86) = (uint16_t)ARG(0);
    c->r[5] = 0;
    *B(c->r[16] + 9) = (uint8_t)c->r[6];
    *H(c->r[16] + 38) = 0;
    *B(c->r[16] + 15) = 0;
    *B(c->r[16] + 14) = 0;
    *B(c->r[16] + 13) = 0;
    *B(c->r[16] + 12) = 0;
    ARG(0) = 7;
    *B(c->r[16] + 11) = 0;
    *H(c->r[16] + 24) = (uint16_t)ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x088A8BBCu; f_088A8E0C(c);
    ARG(0) = c->r[16]; c->r[31] = 0x088A8BC4u; f_088A8E64(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (): the game's page handler (0x08E75910's +4, table at 0x08A3D2D4) (game, 0x092E1228); unless the
 * page became 12, the shared passes, the end of frame and 0x08819144. */
SFA_FUNC(088D1634, game_page_frame) {
    c->r[29] -= 0x20;
    ARG(0) = 0x08E70000u;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = 0x08E75910u;
    ARG(0) = *H(c->r[16] + 4) << 2;
    c->r[5] = 0x08A3D2D8u;
    ARG(0) += c->r[5];
    c->r[6] = *W(ARG(0) - 4);
    c->r[5] = 0x092E1228u;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16];
    c->r[31] = 0x088D1670u; rt_call_indirect(c, c->r[6]);
    ARG(0) = *H(c->r[16] + 4);
    c->r[5] = 0xC;
    if (ARG(0) != c->r[5]) {
        c->r[31] = 0x088D1688u; f_08837690(c);
        c->r[31] = 0x088D1690u; f_0883771C(c);
        c->r[31] = 0x088D1698u; f_08886E18(c);
        c->r[31] = 0x088D16A0u; f_0880B6CC(c);
        c->r[31] = 0x088D16A8u; f_08819144(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): 0x088EFEF0 when 0x088EFBF4 is set; else once the owner is gone its +820 timer counts down
 * (at 0 the state (+7) on and move 15), else 0x08861848. */
SFA_FUNC(088EFDBC, by_fbf4_timer820) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x088EFDD0u; f_088EFBF4(c);
    if (c->r[2] != 0) { ARG(0) = c->r[16]; c->r[31] = 0x088EFDE0u; f_088EFEF0(c); }
    else {
        ARG(0) = (uint32_t)S8(c->r[16] + 75);
        if ((int32_t)ARG(0) < 0) {
            ARG(0) = *W(c->r[16] + 820) - 1;
            *W(c->r[16] + 820) = ARG(0);
            if (ARG(0) == 0) {
                c->r[5] = *B(c->r[16] + 7);
                ARG(0) = c->r[16];
                c->r[5] += 1;
                *B(c->r[16] + 7) = (uint8_t)c->r[5];
                c->r[5] = 0xF; c->r[31] = 0x088EFE34u; f_088616EC(c);
            } else { ARG(0) = c->r[16]; c->r[31] = 0x088EFE14u; f_08861848(c); }
        } else { ARG(0) = c->r[16]; c->r[31] = 0x088EFDF8u; f_08861848(c); }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* check negative runs neg; otherwise once the owner is gone a timer byte (+0x334 + at) counts down
 * and at 0 state 2 (+7) and the move; else 0x08861848. */
static void sign_gone_timer(Cpu *c, void (*check)(Cpu *), uint32_t b0, void (*neg)(Cpu *), uint32_t b1,
                            uint32_t at, uint32_t move, uint32_t b2, uint32_t b3) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = b0; check(c);
    if ((int32_t)c->r[2] < 0) { ARG(0) = c->r[16]; c->r[31] = b1; neg(c); }
    else {
        ARG(0) = (uint32_t)S8(c->r[16] + 75);
        int live = (int32_t)ARG(0) >= 0;
        ARG(0) = c->r[16] + 0x334;
        int fire = 0;
        if (!live) {
            c->r[5] = (uint32_t)S8(ARG(0) + at) - 1;
            c->r[6] = c->r[5] << 24;
            *B(ARG(0) + at) = (uint8_t)c->r[5];
            ARG(0) = (uint32_t)((int32_t)c->r[6] >> 24);
            fire = ARG(0) == 0;
            ARG(0) = 2;
        }
        if (fire) {
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            ARG(0) = c->r[16];
            c->r[5] = move; c->r[31] = b2; f_088616EC(c);
        } else { ARG(0) = c->r[16]; c->r[31] = b3; f_08861848(c); }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): 0x088F3F48 when 0x088F3FA4 is negative, else the gone timer (+0x334) into move 9. */
SFA_FUNC(088F3DD0, sign_3fa4_timer) { sign_gone_timer(c, f_088F3FA4, 0x088F3DE4u, f_088F3F48, 0x088F3E44u, 0, 9, 0x088F3E24u, 0x088F3E34u); }

/* (fighter): out on +76, then 0x088F58E4. */
SFA_FUNC(088F49E0, out_by_76_58e4) { out_by_76(c, 0xFFFFFFDCu, 0x55, 0xFFFFFFFBu, 0x45, f_088F58E4, 0x088F4A38u, 0x088F4A40u, 0x088F4A48u); }

/* (obj): 0x088F8A9C when 0x088F8AF8 is negative, else the gone timer (+0x338) into move 0xD. */
SFA_FUNC(088F8924, sign_8af8_timer) { sign_gone_timer(c, f_088F8AF8, 0x088F8938u, f_088F8A9C, 0x088F8998u, 4, 0xD, 0x088F8978u, 0x088F8988u); }

/* (fighter): out on +76, then 0x088FBDF0. */
SFA_FUNC(088FB564, out_by_76_bdf0) { out_by_76(c, 0xD, 0x39, 1, 0x47, f_088FBDF0, 0x088FB5BCu, 0x088FB5C4u, 0x088FB5CCu); }

/* (fighter): out on +76, then 0x08904B1C. */
SFA_FUNC(08904400, out_by_76_4b1c) { out_by_76(c, 0xFFFFFFF9u, 0x47, 0xFFFFFFFDu, 0x50, f_08904B1C, 0x08904458u, 0x08904460u, 0x08904468u); }

/* (fighter): 0x08861848; at +77 2 voice 0x10 (+656), +77 cleared and 0x0891EFAC; at +77 3 it is
 * cleared and x (+18) moved 8 toward the facing. */
SFA_FUNC(08918578, on77_efac_step8) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0891858Cu; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    c->r[5] = 2;
    int two = ARG(0) == c->r[5];
    ARG(0) = 0x10;
    if (two) {
        *B(c->r[16] + 656) = (uint8_t)ARG(0);
        *B(c->r[16] + 77) = 0;
        ARG(0) = c->r[16]; c->r[31] = 0x089185ACu; f_0891EFAC(c);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    c->r[5] = 3;
    if (ARG(0) == c->r[5]) {
        c->r[5] = *B(c->r[16] + 11);
        *B(c->r[16] + 77) = 0;
        ARG(0) = (uint32_t)S16(c->r[16] + 18);
        ARG(0) = c->r[5] != 0 ? ARG(0) + 8 : ARG(0) - 8;
        *H(c->r[16] + 18) = (uint16_t)ARG(0);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): out on +76, then 0x08932F1C. */
SFA_FUNC(08930AB0, out_by_76_2f1c) { out_by_76(c, 1, 0x49, 0xFFFFFFFBu, 0x44, f_08932F1C, 0x08930B08u, 0x08930B10u, 0x08930B18u); }

/* (obj): the state (+6) on, facing flipped, +82 2, +123 cleared, 0x088769D8, then 0x0887684C with
 * +344 when not negative, else 0x088768F0. */
SFA_FUNC(0893A0E0, step6_flip_344) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 6);
    c->r[5] = *B(c->r[16] + 11);
    ARG(0) += 1;
    *B(c->r[16] + 6) = (uint8_t)ARG(0);
    ARG(0) = c->r[5] ^ 1;
    c->r[5] = 2;
    *B(c->r[16] + 11) = (uint8_t)ARG(0);
    *H(c->r[16] + 82) = (uint16_t)c->r[5];
    *B(c->r[16] + 123) = 0;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x0893A11Cu; f_088769D8(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 344);
    int neg = (int32_t)ARG(0) < 0;
    ARG(0) <<= 24;
    if (!neg) {
        c->r[5] = (uint32_t)((int32_t)ARG(0) >> 24) & 0xFFFF;
        ARG(0) = c->r[16]; c->r[31] = 0x0893A138u; f_0887684C(c);
    } else { ARG(0) = c->r[16]; c->r[31] = 0x0893A148u; f_088768F0(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): started (+4 1, +24 7, +86 5), 0x08948120 and look 0x0887DF88 by +73; kind 1 (+3) also
 * takes its speeds (+96 / +100) from the high / low bytes of +82. */
SFA_FUNC(08947F10, start_look_by_73) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 1; c->r[5] = 7;
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    ARG(0) = 5;
    *H(c->r[16] + 24) = (uint16_t)c->r[5];
    *H(c->r[16] + 86) = (uint16_t)ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x08947F40u; f_08948120(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 73);
    ARG(0) = c->r[16]; c->r[31] = 0x08947F4Cu; f_0887DF88(c);
    ARG(0) = *B(c->r[16] + 3);
    c->r[5] = 1;
    if (ARG(0) == c->r[5]) {
        ARG(0) = (uint32_t)S16(c->r[16] + 82);
        c->r[5] = (uint32_t)((int32_t)(ARG(0) & 0xFF00) >> 8);
        ARG(0) &= 0xFF;
        *W(c->r[16] + 96) = c->r[5];
        *W(c->r[16] + 100) = ARG(0);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x0894CAB4 set and at or below the floor: lands (y at the floor, +73 cleared,
 * 0x0887C614, +262 cleared, the state (+7) on, move 0x46); else 0x08861848. */
SFA_FUNC(0894AAD0, cab4_land_move46) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0894AAE4u; f_0894CAB4(c);
    int land = 0;
    if (c->r[2] != 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
        land = c->r[5] == 0;
        ARG(0) <<= 16;
    }
    if (land) {
        *W(c->r[16] + 20) = ARG(0);
        *B(c->r[16] + 73) = 0;
        ARG(0) = c->r[16]; c->r[31] = 0x0894AB20u; f_0887C614(c);
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 262) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = 0x46; c->r[31] = 0x0894AB3Cu; f_088616EC(c);
    } else { ARG(0) = c->r[16]; c->r[31] = 0x0894AB08u; f_08861848(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): out on +76, then 0x08952558. */
SFA_FUNC(08951EE0, out_by_76_2558) { out_by_76(c, 0xFFFFFFF9u, 0x47, 0xFFFFFFFDu, 0x50, f_08952558, 0x08951F38u, 0x08951F40u, 0x08951F48u); }

/* (obj): layer 2 (+9), x moved 256 back toward its facing with speed 0x40000 the other way, look
 * 0x08A94BB0's +0 and 0x0888288C. */
SFA_FUNC(0898DE20, step_back_look) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 2;
    c->r[6] = *B(c->r[16] + 11);
    *B(c->r[16] + 9) = (uint8_t)ARG(0);
    c->r[5] = (uint32_t)S16(c->r[16] + 18);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = 0x08A90000u;
    if (c->r[6] != 0) {
        c->r[6] = 0x40000u;
        c->r[5] -= 0x100;
    } else {
        c->r[6] = 0xFFFC0000u;
        c->r[5] += 0x100;
    }
    *W(c->r[16] + 96) = c->r[6];
    *H(c->r[16] + 18) = (uint16_t)c->r[5];
    c->r[5] = *W(ARG(0) + 19376);
    ARG(0) = c->r[16]; c->r[31] = 0x0898DE7Cu; f_0882196C(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0898DE84u; f_0888288C(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): first (+7 clear) the state on, +11 cleared and move 0x25 (0x26 when left of its
 * target, +600); after, 0x08992FC0 and 0x08861848. */
SFA_FUNC(08992E34, first_move25_26) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = *W(c->r[16] + 600);
    if (ARG(0) == 0) {
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 11) = 0;
        ARG(0) = (uint32_t)S16(c->r[16] + 18);
        c->r[5] = (uint32_t)S16(c->r[5] + 18);
        ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
        int left = ARG(0) != 0;
        ARG(0) = c->r[16];
        if (left) { c->r[5] = 0x26; c->r[31] = 0x08992E8Cu; f_0886163C(c); }
        else { c->r[5] = 0x25; c->r[31] = 0x08992E7Cu; f_0886163C(c); }
    } else {
        ARG(0) = c->r[16]; c->r[31] = 0x08992E9Cu; f_08992FC0(c);
        ARG(0) = c->r[16]; c->r[31] = 0x08992EA4u; f_08861848(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): +543 2; with +77 negative the state (+7) on, +237 1 (-1 without +81), 0x0887FD2C
 * (fighter, 0, 0x5B) and 0x0899A368; then 0x08861848. */
SFA_FUNC(08998054, by_77_fd2c_5b) {
    c->r[29] -= 0x20;
    c->r[5] = 2;
    c->r[6] = (uint32_t)S8(ARG(0) + 77);
    *B(ARG(0) + 543) = (uint8_t)c->r[5];
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[6] < 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S8(c->r[16] + 81);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[5] != 0 ? 1 : 0xFFFFFFFFu;
        *B(c->r[16] + 237) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; c->r[5] = 0;
        c->r[6] = 0x5B; c->r[31] = 0x089980ACu; f_0887FD2C(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089980B4u; f_0899A368(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089980BCu; f_08861848(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}
