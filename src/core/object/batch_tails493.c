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
void f_088054F0(Cpu *c); void f_08805530(Cpu *c); void f_08807A80(Cpu *c); void f_0880A6CC(Cpu *c);
void f_0880ABD4(Cpu *c); void f_08814384(Cpu *c); void f_08816A78(Cpu *c); void f_08816B74(Cpu *c);
void f_08821044(Cpu *c); void f_08821368(Cpu *c); void f_088215C4(Cpu *c); void f_088219B0(Cpu *c);
void f_08821FC8(Cpu *c); void f_08822EAC(Cpu *c); void f_088370D8(Cpu *c); void f_0886163C(Cpu *c);
void f_088616EC(Cpu *c); void f_08861848(Cpu *c); void f_08861A14(Cpu *c); void f_08862004(Cpu *c);
void f_0886469C(Cpu *c); void f_08867C84(Cpu *c); void f_08868208(Cpu *c); void f_08869734(Cpu *c);
void f_0886A6D4(Cpu *c); void f_0886B144(Cpu *c); void f_0886B68C(Cpu *c); void f_0886CCC0(Cpu *c);
void f_0886D440(Cpu *c); void f_0886DB2C(Cpu *c); void f_0886DC3C(Cpu *c); void f_0886DDCC(Cpu *c);
void f_0886E3CC(Cpu *c); void f_0887A10C(Cpu *c); void f_0887C408(Cpu *c); void f_0887C614(Cpu *c);
void f_0887C6E4(Cpu *c); void f_08880C8C(Cpu *c); void f_088A1030(Cpu *c); void f_088A4874(Cpu *c);
void f_088A6C74(Cpu *c); void f_088A8540(Cpu *c); void f_088A8664(Cpu *c); void f_088A8E0C(Cpu *c);
void f_088A8E64(Cpu *c); void f_088D2E04(Cpu *c); void f_088D32F4(Cpu *c); void f_088D35B0(Cpu *c);
void f_088D3DD8(Cpu *c); void f_088D3EC0(Cpu *c); void f_088EA464(Cpu *c); void f_088EEE78(Cpu *c);
void f_088F2EF4(Cpu *c); void f_08900408(Cpu *c); void f_08906620(Cpu *c); void f_08919004(Cpu *c);
void f_0891A234(Cpu *c); void f_0891B9E0(Cpu *c); void f_08936AD8(Cpu *c); void f_089455BC(Cpu *c);
void f_08951444(Cpu *c); void f_08952500(Cpu *c); void f_08954694(Cpu *c); void f_0895CCB0(Cpu *c);
void f_08962804(Cpu *c); void f_0896287C(Cpu *c); void f_08962E3C(Cpu *c); void f_08967648(Cpu *c);
void f_0898C6CC(Cpu *c); void f_08992D68(Cpu *c); void f_08992FC0(Cpu *c); void f_08999070(Cpu *c);
void f_089992CC(Cpu *c); void f_089A6030(Cpu *c); void f_089A84DC(Cpu *c); void f_089ADF4C(Cpu *c);
void f_089B7BCC(Cpu *c); void f_089C5BF4(Cpu *c); void f_089CF024(Cpu *c); void f_089CF0A4(Cpu *c);
void f_089D72FC(Cpu *c); void f_089D7324(Cpu *c); void f_089DC544(Cpu *c); void f_089E32CC(Cpu *c);
void f_089E3838(Cpu *c);

/* The 16 queued sound slots (0x08E86E20, 0x24 apart): each live one stops its voice (0x08E76088 on,
 * 0xD8 apart: +188 cleared, 0x08807A80) and is cleared; then 0x08E87060 from 0x08E76084. */
SFA_FUNC(088076C4, flush_voice_slots) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    c->r[16] = 0x08E76088u;
    c->r[17] = 0x08E86E20u;
    *W(c->r[29] + 24) = c->r[18];
    c->r[18] = 0;
    *W(c->r[29] + 28) = c->r[31];
    do {
        ARG(0) = *W(c->r[17]);
        if (ARG(0) != 0) {
            *W(c->r[16] + 188) = 0;
            ARG(0) = c->r[16]; c->r[31] = 0x0880770Cu; f_08807A80(c);
        }
        *W(c->r[17]) = 0;
        c->r[18] += 1;
        c->r[17] += 0x24;
        ARG(0) = c->r[18] < 0x10u;
        c->r[16] += 0xD8;
    } while (ARG(0) != 0);
    ARG(0) = *B(0x08E76084u);
    c->r[5] = 0x08E80000u;
    *B(c->r[5] + 28768) = (uint8_t)ARG(0);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (fighter, counter, keys, arg): when the held buttons (+764's 0x3F0) cover the keys, or
 * 0x08867C84 (fighter, arg) is set, the counter's +2 goes up and 0x08868208 (counter); else
 * 0x08869734 (fighter, counter). */
SFA_FUNC(088696A0, keys_or_7c84) {
    c->r[29] -= 0x20;
    c->r[8] = *H(ARG(0) + 764);
    c->r[6] = *H(c->r[6]);
    c->r[8] &= 0x3F0;
    c->r[8] &= c->r[6];
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = ARG(0);
    c->r[8] &= 0xFFFF;
    c->r[16] = c->r[5];
    *W(c->r[29] + 24) = c->r[31];
    int held = c->r[8] == c->r[6];
    ARG(0) = c->r[7];
    if (held) c->r[5] = c->r[16] + 2;
    else {
        c->r[5] = ARG(0);
        ARG(0) = c->r[17]; c->r[31] = 0x088696E0u; f_08867C84(c);
        int got = c->r[2] != 0;
        c->r[5] = c->r[16] + 2;
        if (!got) {
            ARG(0) = c->r[17];
            c->r[5] = c->r[16]; c->r[31] = 0x088696F4u; f_08869734(c);
            goto done;
        }
    }
    c->r[6] = *H(c->r[5]) + 1;
    ARG(0) = c->r[16];
    *H(c->r[5]) = (uint16_t)c->r[6];
    c->r[31] = 0x08869720u; f_08868208(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* The two pairs at 0x08A2B594: each pair swapped (0x088A1030) when its second's low nibble is
 * below its first's. */
SFA_FUNC(088A11BC, sort_pairs) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 24) = c->r[18];
    c->r[18] = 0x08A2B594u;
    ARG(0) = (uint32_t)S8(c->r[18]);
    c->r[5] = (uint32_t)S8(c->r[18] + 1);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = (uint32_t)S8(c->r[18] + 2);
    ARG(0) &= 0xFF;
    c->r[5] &= 0xFF;
    c->r[5] &= 0xF;
    ARG(0) &= 0xF;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = (uint32_t)S8(c->r[18] + 3);
    c->r[17] &= 0xFF;
    ARG(0) = (int32_t)c->r[5] < (int32_t)ARG(0);
    *W(c->r[29] + 28) = c->r[31];
    c->r[16] &= 0xFF;
    if (ARG(0) != 0) {
        c->r[5] = c->r[18] + 1;
        ARG(0) = c->r[18]; c->r[31] = 0x088A1214u; f_088A1030(c);
    }
    ARG(0) = c->r[16] & 0xF;
    c->r[5] = c->r[17] & 0xF;
    ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
    int swap = ARG(0) != 0;
    ARG(0) = c->r[18] + 2;
    if (swap) { c->r[5] = c->r[18] + 3; c->r[31] = 0x088A1230u; f_088A1030(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (menu): the page (+6) on with its timers reset (+16 16, +20 1), 0x08821FC8, sound 0x100, the four
 * sides' 0x088A6C74 (record, side) and 0x088A4874. */
SFA_FUNC(088A131C, page_sides_reset) {
    c->r[29] -= 0x20;
    c->r[5] = *H(ARG(0) + 6) + 1;
    c->r[6] = 0x10;
    *H(ARG(0) + 6) = (uint16_t)c->r[5];
    *H(ARG(0) + 16) = (uint16_t)c->r[6];
    *H(ARG(0) + 10) = 0;
    *H(ARG(0) + 8) = 0;
    c->r[5] = 1;
    *H(ARG(0) + 18) = 0;
    *H(ARG(0) + 20) = (uint16_t)c->r[5];
    *H(ARG(0) + 22) = 0;
    *B(ARG(0) + 72) = 0;
    *B(ARG(0) + 43) = 0;
    *W(c->r[29] + 16) = c->r[31];
    *B(ARG(0) + 39) = 0;
    c->r[31] = 0x088A1360u; f_08821FC8(c);
    ARG(0) = 0x100; c->r[31] = 0x088A1368u; f_0887C6E4(c);
    ARG(0) = 0x092E3EA0u; c->r[5] = 0; c->r[31] = 0x088A1378u; f_088A6C74(c);
    ARG(0) = 0x092E4338u; c->r[5] = 1; c->r[31] = 0x088A1388u; f_088A6C74(c);
    ARG(0) = 0x092E47D0u; c->r[5] = 2; c->r[31] = 0x088A1398u; f_088A6C74(c);
    ARG(0) = 0x092E4C68u; c->r[5] = 3; c->r[31] = 0x088A13A8u; f_088A6C74(c);
    c->r[31] = 0x088A13B0u; f_088A4874(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj, arg): the state (+4) on, +148 / +82 cleared, +86 8, 0x088A8664 (0), 0x088A8540 (arg), the
 * +22 timer 180 (179 with +160 0x80 when +10 has 0x10). */
SFA_FUNC(088A8488, setup_8664_8540) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 4) + 1;
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    ARG(0) = 8;
    *W(c->r[16] + 148) = 0;
    *H(c->r[16] + 86) = (uint16_t)ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = c->r[5];
    *H(c->r[16] + 82) = 0;
    ARG(0) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[5] = 0; c->r[31] = 0x088A84C8u; f_088A8664(c);
    ARG(0) = c->r[16];
    c->r[5] = c->r[17]; c->r[31] = 0x088A84D4u; f_088A8540(c);
    ARG(0) = 0xB4;
    c->r[5] = *B(c->r[16] + 10);
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    ARG(0) = c->r[5] & 0x10;
    if (ARG(0) != 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 22);
        c->r[5] = 0x80;
        *B(c->r[16] + 160) = (uint8_t)c->r[5];
        ARG(0) -= 1;
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (screen): without +93 0x08814384, the page (+4) on and 0x0880ABD4; with it the blink count (+20,
 * 1..7) on and the 0x08A00060 message drawn at (2, 0x18, 0x70, count). */
SFA_FUNC(088CC4B0, blink_message) {
    c->r[29] -= 0x30;
    c->r[5] = (uint32_t)S8(ARG(0) + 93);
    *W(c->r[29] + 32) = c->r[16];
    *W(c->r[29] + 36) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        c->r[31] = 0x088CC4D0u; f_08814384(c);
        ARG(0) = *H(c->r[16] + 4);
        *H(c->r[16] + 6) = 0;
        ARG(0) += 1;
        *H(c->r[16] + 4) = (uint16_t)ARG(0);
        c->r[31] = 0x088CC4E4u; f_0880ABD4(c);
    } else {
        ARG(0) = (uint32_t)S16(c->r[16] + 20) + 1;
        c->r[5] = 8;
        c->r[6] = ARG(0) << 16;
        *H(c->r[16] + 20) = (uint16_t)ARG(0);
        ARG(0) = (uint32_t)((int32_t)c->r[6] >> 16);
        int wrap = ARG(0) == c->r[5];
        ARG(0) = 0x08A00000u;
        if (wrap) {
            ARG(0) = 1;
            *H(c->r[16] + 20) = (uint16_t)ARG(0);
            ARG(0) = 0x08A00000u;
        }
        c->r[8] = (uint32_t)S16(c->r[16] + 20);
        c->r[5] = 2; c->r[6] = 0x18; c->r[7] = 0x70;
        ARG(0) += 0x60; c->r[31] = 0x088CC530u; f_0880A6CC(c);
    }
    c->r[16] = *W(c->r[29] + 32);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}

/* (obj, arg): 0 unless its owner (+92) is free (target's +5, +702, +543, +573, +270, +135, +73 all
 * clear) and 0x092E1236 is clear; then 0x088D32F4 (obj, owner, arg). */
SFA_FUNC(088D33E0, owner_free_32f4) {
    c->r[29] -= 0x20;
    c->r[6] = *W(ARG(0) + 92);
    c->r[8] = *W(c->r[6] + 296);
    c->r[7] = c->r[5];
    c->r[8] = *B(c->r[8] + 5);
    c->r[5] = ARG(0);
    *W(c->r[29] + 16) = c->r[31];
    ARG(0) = c->r[7];
    int busy = c->r[8] != 0;
    if (!busy) { c->r[7] = (uint32_t)S8(c->r[6] + 702); busy = c->r[7] != 0; }
    if (!busy) { c->r[7] = (uint32_t)S8(c->r[6] + 543); busy = c->r[7] != 0; }
    if (!busy) { c->r[7] = (uint32_t)S8(c->r[6] + 573); busy = c->r[7] != 0; }
    if (!busy) { c->r[7] = (uint32_t)S8(c->r[6] + 270); busy = c->r[7] != 0; }
    if (!busy) { c->r[7] = (uint32_t)S8(c->r[6] + 135); busy = c->r[7] != 0; }
    if (!busy) { c->r[7] = (uint32_t)S8(c->r[6] + 73); busy = c->r[7] != 0; c->r[7] = 0x092E0000u; }
    if (!busy) {
        c->r[7] = (uint32_t)S8(c->r[7] + 0x1228 + 14);
        busy = c->r[7] != 0;
        c->r[7] = ARG(0);
    }
    if (busy) c->r[2] = 0;
    else {
        ARG(0) = c->r[5];
        c->r[5] = c->r[6];
        c->r[6] = c->r[7]; c->r[31] = 0x088D346Cu; f_088D32F4(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): with +386 set 0x088EEE78; else reset to state 1/0/7/5 (+236 cleared, +235 / +777 set,
 * +194 2, facing from +697, the owner's +127 0x15, +573 0x19) and move 0x16. */
SFA_FUNC(088EEDE8, reset_m16_ee78) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S8(ARG(0) + 386);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = *W(ARG(0) + 92);
    if (c->r[6] != 0) { c->r[31] = 0x088EEE04u; f_088EEE78(c); }
    else {
        c->r[6] = 1;
        *B(ARG(0) + 4) = (uint8_t)c->r[6];
        c->r[6] = 7;
        *B(ARG(0) + 5) = 0;
        c->r[7] = 5;
        *B(ARG(0) + 6) = (uint8_t)c->r[6];
        *B(ARG(0) + 7) = (uint8_t)c->r[7];
        *B(ARG(0) + 236) = 0;
        c->r[6] = 1;
        *B(ARG(0) + 696) = 0;
        *B(ARG(0) + 235) = (uint8_t)c->r[6];
        c->r[7] = 2;
        c->r[8] = (uint32_t)S8(ARG(0) + 697);
        *B(ARG(0) + 194) = (uint8_t)c->r[7];
        *B(ARG(0) + 127) = 0;
        *B(ARG(0) + 11) = (uint8_t)c->r[8];
        c->r[7] = 0x15;
        *B(c->r[5] + 127) = (uint8_t)c->r[7];
        c->r[5] = 0x19;
        *B(ARG(0) + 573) = (uint8_t)c->r[5];
        *B(ARG(0) + 777) = (uint8_t)c->r[6];
        c->r[5] = 0x16; c->r[31] = 0x088EEE6Cu; f_088616EC(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): 0x08900408; landing (y at the floor) the state (+7) on, 0x092E124B 0x30, 0x0886B68C
 * (0x5D), 0x0886E3CC for the owner (9, 8) and itself (9, 12), move 2; else 0x08861848. */
SFA_FUNC(088FFD78, land_e3cc) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x088FFD8Cu; f_08900408(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (c->r[5] != 0) { ARG(0) = c->r[16]; c->r[31] = 0x088FFDA8u; f_08861848(c); }
    else {
        c->r[5] = *B(c->r[16] + 7);
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        ARG(0) = c->r[5] + 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        c->r[5] = 0x092E1228u;
        ARG(0) = 0x30;
        *B(c->r[5] + 35) = (uint8_t)ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = 0x5D; c->r[31] = 0x088FFDD8u; f_0886B68C(c);
        ARG(0) = *W(c->r[16] + 92);
        c->r[5] = 9; c->r[6] = 8; c->r[31] = 0x088FFDE8u; f_0886E3CC(c);
        ARG(0) = c->r[16];
        c->r[5] = 9; c->r[6] = 0xC; c->r[31] = 0x088FFDF8u; f_0886E3CC(c);
        ARG(0) = c->r[16];
        c->r[5] = 2; c->r[31] = 0x088FFE04u; f_088616EC(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): with +386 clear 0x08906620; else reset to state 1/0/7/0 (+236 8, +235 / +777 set, +194
 * 2, facing from +697, the owner's +127 0x11, +573 0x15) and move 0. */
SFA_FUNC(089066E0, reset_m0_6620) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S8(ARG(0) + 386);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = *W(ARG(0) + 92);
    if (c->r[6] == 0) { c->r[31] = 0x089066FCu; f_08906620(c); }
    else {
        c->r[6] = 1;
        *B(ARG(0) + 4) = (uint8_t)c->r[6];
        c->r[6] = 7;
        *B(ARG(0) + 5) = 0;
        *B(ARG(0) + 6) = (uint8_t)c->r[6];
        c->r[6] = 8;
        *B(ARG(0) + 7) = 0;
        c->r[7] = 1;
        *B(ARG(0) + 236) = (uint8_t)c->r[6];
        *B(ARG(0) + 235) = (uint8_t)c->r[7];
        c->r[6] = 2;
        c->r[8] = (uint32_t)S8(ARG(0) + 697);
        *B(ARG(0) + 194) = (uint8_t)c->r[6];
        *B(ARG(0) + 11) = (uint8_t)c->r[8];
        *B(ARG(0) + 696) = 0;
        *B(ARG(0) + 127) = 0;
        c->r[6] = 0x11;
        *B(c->r[5] + 127) = (uint8_t)c->r[6];
        c->r[5] = 0x15;
        *B(ARG(0) + 573) = (uint8_t)c->r[5];
        *B(ARG(0) + 777) = (uint8_t)c->r[7];
        c->r[5] = 0; c->r[31] = 0x08906764u; f_088616EC(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): 0x0891A234, 0x0891B9E0; with +77 set the state (+7) on, 0x0886B144 (0x3A), the hop
 * raised (+100 += 3.75) and x speed doubled, the owner released on its floor; move 0xB; else
 * 0x08861848. */
SFA_FUNC(0891A084, release_owner_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0891A098u; f_0891A234(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0891A0A0u; f_0891B9E0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = 0x0891A0B4u; f_08861848(c); }
    else {
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 0x3A; c->r[31] = 0x0891A0D0u; f_0886B144(c);
        ARG(0) = *W(c->r[16] + 100);
        c->r[5] = 0x3C000;
        c->r[6] = *W(c->r[16] + 96);
        ARG(0) += c->r[5];
        *W(c->r[16] + 100) = ARG(0);
        ARG(0) = c->r[6] + c->r[6];
        c->r[5] = *W(c->r[16] + 92);
        *W(c->r[16] + 96) = ARG(0);
        ARG(0) = (uint32_t)S16(c->r[5] + 132);
        *B(c->r[5] + 127) = 0;
        *H(c->r[5] + 22) = (uint16_t)ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = 0xB; c->r[31] = 0x0891A10Cu; f_088616EC(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): at +77 3: cleared, the state (+7) on, the owner (+92) 0x08880C8C and 0x0887C408 (0x2C),
 * the obj thrown up (+100 0x5C000, y -0x5400), the owner airborne with +656 set, 0x08861A14
 * (0x13, 2). */
SFA_FUNC(08934108, throw_owner_13) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    c->r[6] = 3;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == c->r[6]) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[17] = *W(c->r[16] + 92);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 77) = 0;
        ARG(0) = c->r[17]; c->r[31] = 0x08934144u; f_08880C8C(c);
        c->r[5] = (uint32_t)S8(c->r[17] + 337);
        ARG(0) = c->r[17];
        c->r[6] = 0x2C; c->r[31] = 0x08934154u; f_0887C408(c);
        ARG(0) = 0x5C000;
        c->r[5] = 0xFFFFAC00u;
        *W(c->r[16] + 100) = ARG(0);
        *W(c->r[16] + 108) = c->r[5];
        ARG(0) = 1;
        *B(c->r[17] + 73) = (uint8_t)ARG(0);
        *B(c->r[17] + 656) = (uint8_t)ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = 0x13; c->r[6] = 2; c->r[31] = 0x08934184u; f_08861A14(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): 0x08861848; with +75 negative 0x0886469C; with +77 set it is cleared and the
 * +194 * 3 + 3 pieces made (0x08936AD8 (fighter, i)). */
SFA_FUNC(08936A40, make_pieces) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08936A5Cu; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) { ARG(0) = c->r[16]; c->r[31] = 0x08936AC0u; f_0886469C(c); }
    else {
        ARG(0) = (uint32_t)S8(c->r[16] + 77);
        if (ARG(0) != 0) {
            ARG(0) = (uint32_t)S8(c->r[16] + 194);
            c->r[17] = 0;
            c->r[5] = ARG(0) + ARG(0);
            c->r[18] = ARG(0) + c->r[5] + 3;
            ARG(0) = (int32_t)c->r[17] < (int32_t)c->r[18];
            *B(c->r[16] + 77) = 0;
            if (ARG(0) != 0) {
                ARG(0) = c->r[16];
                do {
                    c->r[5] = c->r[17]; c->r[31] = 0x08936AA0u; f_08936AD8(c);
                    c->r[17] += 1;
                    ARG(0) = (int32_t)c->r[17] < (int32_t)c->r[18];
                    int more = ARG(0) != 0;
                    ARG(0) = c->r[16];
                    if (!more) break;
                } while (1);
            }
        }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (obj): with +75 negative state 7 (+7), the owner's +568 / +698 set, 0x0886B144 (0x5D), x speed 1,
 * facing flipped, +100 cleared and move 0x1A; else 0x089455BC while +100 is not negative, then
 * 0x08861848. */
SFA_FUNC(089456C4, flip_move1a) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) {
        ARG(0) = 7;
        c->r[5] = *W(c->r[16] + 92);
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = 1;
        *B(c->r[5] + 568) = (uint8_t)ARG(0);
        *B(c->r[5] + 698) = (uint8_t)ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = 0x5D; c->r[31] = 0x08945700u; f_0886B144(c);
        ARG(0) = *B(c->r[16] + 11);
        c->r[5] = 0x10000;
        *W(c->r[16] + 96) = c->r[5];
        ARG(0) ^= 1;
        *B(c->r[16] + 11) = (uint8_t)ARG(0);
        *W(c->r[16] + 100) = 0;
        ARG(0) = c->r[16];
        c->r[5] = 0x1A; c->r[31] = 0x08945724u; f_088616EC(c);
    } else {
        ARG(0) = *W(c->r[16] + 100);
        if ((int32_t)ARG(0) >= 0) { ARG(0) = c->r[16]; c->r[31] = 0x08945740u; f_089455BC(c); }
        ARG(0) = c->r[16]; c->r[31] = 0x08945748u; f_08861848(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): x moved by its speed (backwards when facing 0), the speed by +104; once it turns negative
 * the state (+7) on, move 0x3B and 0x0886DB2C; else 0x0886DB2C, 0x08861848 and 0x089ADF4C. */
SFA_FUNC(089AE304, slide_until_stop) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[6] = *B(c->r[16] + 11);
    c->r[5] = *W(c->r[16] + 16);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = *W(c->r[16] + 96);
    if (c->r[6] == 0) c->r[5] -= ARG(0);
    else c->r[5] += ARG(0);
    *W(c->r[16] + 16) = c->r[5];
    c->r[5] = *W(c->r[16] + 104);
    ARG(0) += c->r[5];
    *W(c->r[16] + 96) = ARG(0);
    if ((int32_t)ARG(0) < 0) {
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 0x3B; c->r[31] = 0x089AE360u; f_088616EC(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089AE368u; f_0886DB2C(c);
    } else {
        ARG(0) = c->r[16]; c->r[31] = 0x089AE378u; f_0886DB2C(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089AE380u; f_08861848(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089AE388u; f_089ADF4C(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): state 1 (+7), 0x0886D440, 0x088370D8, the 0x08822EAC (0x3F, 0) effect tied to it
 * (owner and colours) and 0x0886163C (0x2B, or 0x2F airborne). */
SFA_FUNC(089AE85C, effect_3f_move_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x089AE880u; f_0886D440(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089AE888u; f_088370D8(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 73);
    c->r[17] = 0x2B;
    if (ARG(0) != 0) c->r[17] = 0x2F;
    ARG(0) = 0x3F;
    c->r[5] = 0; c->r[31] = 0x089AE8A4u; f_08822EAC(c);
    ARG(0) = c->r[2];
    c->r[5] = c->r[17] & 0xFFFF;
    if (ARG(0) != 0) {
        *W(ARG(0) + 88) = c->r[16];
        c->r[5] = (uint32_t)S8(c->r[16] + 12); *B(ARG(0) + 12) = (uint8_t)c->r[5];
        c->r[5] = *B(c->r[16] + 13); *B(ARG(0) + 13) = (uint8_t)c->r[5];
        c->r[5] = *B(c->r[16] + 14); *B(ARG(0) + 14) = (uint8_t)c->r[5];
        c->r[5] = c->r[17] & 0xFFFF;
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089AE8D8u; f_0886163C(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj): 0x088D3EC0; at +77 2 cleared and 0x089B7BCC; at +77 1 cleared and the +828 wait counted
 * down: when out +123 cleared, state 6 (4 for +194 2) and move +194 + 0x1F. */
SFA_FUNC(089B6648, wait_move_by_194) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089B6660u; f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    c->r[17] = 2;
    if (ARG(0) == c->r[17]) {
        *B(c->r[16] + 77) = 0;
        ARG(0) = c->r[16]; c->r[31] = 0x089B667Cu; f_089B7BCC(c);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    c->r[5] = 1;
    if (ARG(0) == c->r[5]) {
        ARG(0) = *W(c->r[16] + 828);
        *B(c->r[16] + 77) = 0;
        ARG(0) -= 1;
        *W(c->r[16] + 828) = ARG(0);
        if (ARG(0) == 0) {
            *B(c->r[16] + 123) = 0;
            ARG(0) = (uint32_t)S8(c->r[16] + 194);
            c->r[5] = 6;
            if (ARG(0) == c->r[17]) c->r[5] = 4;
            *B(c->r[16] + 7) = (uint8_t)c->r[5];
            c->r[5] = ARG(0) + 0x1F;
            ARG(0) = c->r[16]; c->r[31] = 0x089B66C4u; f_088616EC(c);
        }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): the state (+7) on, +235 / +696 cleared, +262 set, +254 down without +80, 0x088D35B0,
 * 0x088D2E04 (0x2B or 0x2C by 0x08821368's low bit) and move 0. */
SFA_FUNC(089C2320, random_2b_2c) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 7);
    *B(ARG(0) + 235) = 0;
    c->r[5] += 1;
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    *B(ARG(0) + 696) = 0;
    c->r[5] = 1;
    c->r[6] = (uint32_t)S8(ARG(0) + 80);
    *B(ARG(0) + 262) = (uint8_t)c->r[5];
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[6] == 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 254) - 1;
        *B(c->r[16] + 254) = (uint8_t)ARG(0);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089C2368u; f_088D35B0(c);
    c->r[31] = 0x089C2370u; f_08821368(c);
    ARG(0) = c->r[2] & 1;
    int odd = ARG(0) != 0;
    ARG(0) = c->r[16];
    if (odd) { c->r[5] = 0x2C; c->r[31] = 0x089C239Cu; f_088D2E04(c); }
    else { c->r[5] = 0x2B; c->r[31] = 0x089C2388u; f_088D2E04(c); }
    ARG(0) = c->r[16];
    c->r[5] = 0; c->r[31] = 0x089C23A8u; f_088616EC(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): 0x088D3DD8, 0x089C5BF4; without +77 it moves by its speeds; its +141 countdown: at 0 the
 * state (+4) on with +7 / +1 cleared. */
SFA_FUNC(089C5724, move_countdown_141) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089C5738u; f_088D3DD8(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089C5740u; f_089C5BF4(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) {
        ARG(0) = *W(c->r[16] + 16);
        c->r[5] = *W(c->r[16] + 96);
        c->r[6] = *W(c->r[16] + 20);
        ARG(0) += c->r[5];
        c->r[5] = *W(c->r[16] + 100);
        *W(c->r[16] + 16) = ARG(0);
        ARG(0) = c->r[6] + c->r[5];
        *W(c->r[16] + 20) = ARG(0);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 141) - 1;
    c->r[5] = ARG(0) << 24;
    *B(c->r[16] + 141) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[5] >> 24);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 4);
        *B(c->r[16] + 7) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
        *B(c->r[16] + 1) = 0;
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj, counter): at step 0, once the count reaches +120, step 1 with +78 3; at step 1 0x08821044,
 * 0x089CF024, 0x089CF0A4 and the step on once landed (+78 clear); then 0x088215C4. */
SFA_FUNC(089CDF70, wait_then_fall) {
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
    } else {
        c->r[5] = 1;
        if (ARG(0) == c->r[5]) {
            ARG(0) = c->r[16]; c->r[31] = 0x089CDFCCu; f_08821044(c);
            ARG(0) = c->r[16]; c->r[31] = 0x089CDFD4u; f_089CF024(c);
            ARG(0) = c->r[16]; c->r[31] = 0x089CDFDCu; f_089CF0A4(c);
            ARG(0) = (uint32_t)S8(c->r[16] + 78);
            if (ARG(0) == 0) {
                ARG(0) = *B(c->r[16] + 5) + 1;
                *B(c->r[16] + 5) = (uint8_t)ARG(0);
            }
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089CDFFCu; f_088215C4(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): with +386 clear reset to state 1/0/7/5 (+236 cleared, +235 / +777 set, +194 2, facing
 * from +697, the owner's +127 0x15, +573 0x19) and move 0x16; else fn. */
static void reset_7_5_m16(Cpu *c, void (*fn)(Cpu *), uint32_t bf, uint32_t bm) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S8(ARG(0) + 386);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = *W(ARG(0) + 92);
    if (c->r[6] != 0) { c->r[31] = bf; fn(c); }
    else {
        c->r[6] = 1;
        *B(ARG(0) + 4) = (uint8_t)c->r[6];
        c->r[6] = 7;
        *B(ARG(0) + 5) = 0;
        c->r[7] = 5;
        *B(ARG(0) + 6) = (uint8_t)c->r[6];
        *B(ARG(0) + 7) = (uint8_t)c->r[7];
        *B(ARG(0) + 236) = 0;
        c->r[6] = 1;
        *B(ARG(0) + 696) = 0;
        *B(ARG(0) + 235) = (uint8_t)c->r[6];
        c->r[7] = 2;
        c->r[8] = (uint32_t)S8(ARG(0) + 697);
        *B(ARG(0) + 194) = (uint8_t)c->r[7];
        *B(ARG(0) + 127) = 0;
        *B(ARG(0) + 11) = (uint8_t)c->r[8];
        c->r[7] = 0x15;
        *B(c->r[5] + 127) = (uint8_t)c->r[7];
        c->r[5] = 0x19;
        *B(ARG(0) + 573) = (uint8_t)c->r[5];
        *B(ARG(0) + 777) = (uint8_t)c->r[6];
        c->r[5] = 0x16; c->r[31] = bm; f_088616EC(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): first (+7 clear) state 1 and 0x0886163C (+196 + 0x23); later, at +77 1, cleared and
 * unless check is set +656 0x22 and the 0x08822EAC (eff, 1) effect tied to it; then fin and
 * 0x08861848. */
static void effect_on_77(Cpu *c, void (*check)(Cpu *), uint32_t bc, uint32_t eff, uint32_t be,
                         void (*fin)(Cpu *), uint32_t bf, uint32_t b18, uint32_t bm) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) == 0) {
        c->r[5] = (uint32_t)S8(c->r[16] + 196);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        c->r[5] = (c->r[5] + 0x23) & 0xFFFF;
        ARG(0) = c->r[16]; c->r[31] = bm; f_0886163C(c);
    } else {
        ARG(0) = (uint32_t)S8(c->r[16] + 77);
        c->r[5] = 1;
        if (ARG(0) == c->r[5]) {
            *B(c->r[16] + 77) = 0;
            ARG(0) = c->r[16]; c->r[31] = bc; check(c);
            int set = c->r[2] != 0;
            ARG(0) = 0x22;
            if (!set) {
                *B(c->r[16] + 656) = (uint8_t)ARG(0);
                ARG(0) = eff;
                c->r[5] = 1; c->r[31] = be; f_08822EAC(c);
                ARG(0) = c->r[2];
                if (ARG(0) != 0) *W(ARG(0) + 88) = c->r[16];
            }
        }
        ARG(0) = c->r[16]; c->r[31] = bf; fin(c);
        ARG(0) = c->r[16]; c->r[31] = b18; f_08861848(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* The fade in: 0x08E75C44 from 0 up by 15 a frame (0x088054F0 (1) each) to 0xFF while 0x08E7596C is
 * set (cleared at the end); then 0x08E7596D cleared and 0x08805530. */
SFA_FUNC(0880AD60, fade_in_wait) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 24) = c->r[18];
    c->r[18] = 0x08E75910u;
    ARG(0) = 0xFFFFFFFFu;
    *W(c->r[29] + 20) = c->r[17];
    *B(c->r[18] + 92) = (uint8_t)ARG(0);
    c->r[17] = 0x08E70000u;
    *H(c->r[17] + 23620) = 0;
    ARG(0) = (uint32_t)S8(c->r[18] + 92);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 28) = c->r[31];
    c->r[16] = 0xFF;
    while (ARG(0) != 0) {
        ARG(0) = 1; c->r[31] = 0x0880ADA0u; f_088054F0(c);
        ARG(0) = (uint32_t)S16(c->r[17] + 23620) + 15;
        *H(c->r[17] + 23620) = (uint16_t)ARG(0);
        ARG(0) = (uint32_t)S16(c->r[17] + 23620);
        ARG(0) = (int32_t)ARG(0) < 255;
        if (ARG(0) == 0) {
            *H(c->r[17] + 23620) = (uint16_t)c->r[16];
            *B(c->r[18] + 92) = 0;
        }
        ARG(0) = (uint32_t)S8(c->r[18] + 92);
    }
    *B(c->r[18] + 93) = 0;
    c->r[31] = 0x0880ADD8u; f_08805530(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (task): once 0x089E32CC is done, by 0x089E3838's result: 0 step 2 and 0x08816A78 (1, +3); -251
 * or -191 step 7 and 0x08816B74 (+3, 1); else step 4 with +4 0x13 and +9 cleared. */
SFA_FUNC(08818424, io_result_step) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08818438u; f_089E32CC(c);
    ARG(0) = 0xFFFFFFFFu;
    if (c->r[2] != ARG(0)) {
        c->r[31] = 0x0881844Cu; f_089E3838(c);
        ARG(0) = c->r[2];
        c->r[5] = 0xFFFFFF05u;
        if (ARG(0) == 0) {
            ARG(0) = 2;
            c->r[5] = (uint32_t)S8(c->r[16] + 3);
            *B(c->r[16] + 2) = (uint8_t)ARG(0);
            ARG(0) = 1; c->r[31] = 0x0881846Cu; f_08816A78(c);
        } else {
            int err = ARG(0) == c->r[5];
            c->r[5] = 0xFFFFFF41u;
            if (!err) err = ARG(0) == c->r[5];
            if (!err) ARG(0) = 4;
            if (err) {
                ARG(0) = 7;
                c->r[5] = (uint32_t)S8(c->r[16] + 3);
                *B(c->r[16] + 2) = (uint8_t)ARG(0);
                ARG(0) = c->r[5];
                c->r[5] = 1; c->r[31] = 0x0881849Cu; f_08816B74(c);
            } else {
                c->r[5] = 0x13;
                *B(c->r[16] + 2) = (uint8_t)ARG(0);
                *B(c->r[16] + 4) = (uint8_t)c->r[5];
                *B(c->r[16] + 9) = 0;
            }
        }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter, arg): unless 0x0886CCC0 is set, 0x0887A10C (fighter, arg); with it reset to state
 * 1/0/5/0 (+482 3, +483 / +498 cleared, +235 set, facing from +697), 0x0886DC3C and the arg back. */
SFA_FUNC(08877DCC, reset_or_a10c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = ARG(0);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = c->r[5];
    c->r[31] = 0x08877DE8u; f_0886CCC0(c);
    int set = c->r[2] != 0;
    ARG(0) = 3;
    if (!set) {
        ARG(0) = c->r[17];
        c->r[5] = c->r[16]; c->r[31] = 0x08877DFCu; f_0887A10C(c);
    } else {
        *B(c->r[17] + 482) = (uint8_t)ARG(0);
        ARG(0) = 1;
        *B(c->r[17] + 483) = 0;
        c->r[5] = 5;
        *B(c->r[17] + 4) = (uint8_t)ARG(0);
        *B(c->r[17] + 6) = (uint8_t)c->r[5];
        *B(c->r[17] + 7) = 0;
        *B(c->r[17] + 5) = 0;
        ARG(0) = 1;
        c->r[5] = (uint32_t)S8(c->r[17] + 697);
        *B(c->r[17] + 235) = (uint8_t)ARG(0);
        *B(c->r[17] + 498) = 0;
        *B(c->r[17] + 11) = (uint8_t)c->r[5];
        ARG(0) = c->r[17]; c->r[31] = 0x08877E4Cu; f_0886DC3C(c);
        c->r[2] = c->r[16];
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj): the state (+4) on, set up as a layer-1 sprite (look 7, +86 10, colours cleared), 0x08E75926
 * made odd, 0x088A8E0C and 0x088A8E64. */
SFA_FUNC(088A8A58, setup_layer1) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 4) + 1;
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    ARG(0) = 0xA;
    *W(c->r[16] + 148) = 0;
    c->r[6] = 1;
    *H(c->r[16] + 86) = (uint16_t)ARG(0);
    c->r[5] = 0;
    *B(c->r[16] + 9) = (uint8_t)c->r[6];
    *H(c->r[16] + 38) = 0;
    *B(c->r[16] + 14) = 0;
    *B(c->r[16] + 13) = 0;
    *B(c->r[16] + 12) = 0;
    *B(c->r[16] + 11) = 0;
    ARG(0) = 7;
    c->r[5] = 0x08E75910u;
    *H(c->r[16] + 24) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)S16(c->r[5] + 22);
    c->r[6] = ARG(0) & 0xFF & 1;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) |= 1;
    if (c->r[6] == 0) *H(c->r[5] + 22) = (uint16_t)ARG(0);
    ARG(0) = c->r[16]; c->r[31] = 0x088A8AD0u; f_088A8E0C(c);
    ARG(0) = c->r[16]; c->r[31] = 0x088A8AD8u; f_088A8E64(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (sprite): set up 0xA0 x 0x70 with layers 7 / 5, colours 0x80 and 0x20; then 0x088EA464. */
SFA_FUNC(088EA358, sprite_setup_a0_b) {
    c->r[29] -= 0x20;
    c->r[5] = 7;
    c->r[6] = 5;
    *B(ARG(0) + 55) = (uint8_t)c->r[5];
    *B(ARG(0) + 56) = (uint8_t)c->r[6];
    c->r[5] = 0xA0;
    *B(ARG(0) + 2) = 0;
    c->r[6] = 0x70;
    *B(ARG(0) + 136) = (uint8_t)c->r[5];
    c->r[5] = 0xA0;
    *H(ARG(0) + 6) = (uint16_t)c->r[6];
    *H(ARG(0) + 10) = (uint16_t)c->r[5];
    *H(ARG(0) + 14) = 0;
    *H(ARG(0) + 12) = 0;
    *H(ARG(0) + 26) = 0;
    c->r[5] = 0x80;
    *H(ARG(0) + 24) = 0;
    *B(ARG(0) + 39) = (uint8_t)c->r[5];
    *B(ARG(0) + 38) = (uint8_t)c->r[5];
    *B(ARG(0) + 37) = (uint8_t)c->r[5];
    c->r[6] = 0x20;
    *B(ARG(0) + 36) = (uint8_t)c->r[5];
    *B(ARG(0) + 45) = (uint8_t)c->r[6];
    *B(ARG(0) + 44) = (uint8_t)c->r[6];
    *B(ARG(0) + 43) = (uint8_t)c->r[6];
    *B(ARG(0) + 42) = (uint8_t)c->r[6];
    *B(ARG(0) + 51) = (uint8_t)c->r[5];
    *B(ARG(0) + 50) = (uint8_t)c->r[5];
    *B(ARG(0) + 49) = (uint8_t)c->r[5];
    *W(c->r[29] + 16) = c->r[31];
    *B(ARG(0) + 48) = (uint8_t)c->r[5];
    c->r[31] = 0x088EA3D8u; f_088EA464(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): with +386 set 0x088F2EF4; else reset to state 1/0/7/5 (+194 2, +235 / +777 set, +236
 * cleared, facing from +697, +573 0x19, the owner's +127 0x15) and move 3. */
SFA_FUNC(088F2E60, reset_m3_2ef4) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 386);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] != 0) { c->r[31] = 0x088F2EE8u; f_088F2EF4(c); }
    else {
        c->r[5] = *W(ARG(0) + 92);
        c->r[6] = 1;
        *B(ARG(0) + 4) = (uint8_t)c->r[6];
        c->r[6] = 7;
        *B(ARG(0) + 5) = 0;
        c->r[7] = 5;
        *B(ARG(0) + 6) = (uint8_t)c->r[6];
        c->r[6] = 2;
        *B(ARG(0) + 7) = (uint8_t)c->r[7];
        c->r[7] = 1;
        *B(ARG(0) + 194) = (uint8_t)c->r[6];
        *B(ARG(0) + 235) = (uint8_t)c->r[7];
        *B(ARG(0) + 127) = 0;
        c->r[6] = (uint32_t)S8(ARG(0) + 697);
        *B(ARG(0) + 696) = 0;
        *B(ARG(0) + 236) = 0;
        c->r[8] = 0x19;
        *B(ARG(0) + 11) = (uint8_t)c->r[6];
        *B(ARG(0) + 573) = (uint8_t)c->r[8];
        c->r[6] = 0x15;
        *B(c->r[5] + 127) = (uint8_t)c->r[6];
        *B(ARG(0) + 777) = (uint8_t)c->r[7];
        c->r[5] = 3; c->r[31] = 0x088F2ED4u; f_088616EC(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): with +386 set 0x08919004; else reset to state 1/0/7/0 (+236 3, +573 12, the owner's
 * +127 8, facing from +697, +194..+199 cleared, +777 / +235 set). */
SFA_FUNC(08918F74, reset_no_move) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 386);
    *W(c->r[29] + 16) = c->r[31];
    int set = c->r[5] != 0;
    c->r[5] = 1;
    if (set) { c->r[31] = 0x08918FF8u; f_08919004(c); }
    else {
        *B(ARG(0) + 4) = (uint8_t)c->r[5];
        c->r[5] = 7;
        *B(ARG(0) + 5) = 0;
        *B(ARG(0) + 6) = (uint8_t)c->r[5];
        c->r[5] = 3;
        *B(ARG(0) + 7) = 0;
        *B(ARG(0) + 236) = (uint8_t)c->r[5];
        c->r[5] = *W(ARG(0) + 92);
        *B(ARG(0) + 127) = 0;
        c->r[6] = 8;
        *B(c->r[5] + 127) = (uint8_t)c->r[6];
        c->r[5] = 0xC;
        c->r[6] = (uint32_t)S8(ARG(0) + 697);
        *B(ARG(0) + 573) = (uint8_t)c->r[5];
        *B(ARG(0) + 11) = (uint8_t)c->r[6];
        *B(ARG(0) + 194) = 0;
        *B(ARG(0) + 199) = 0;
        *B(ARG(0) + 198) = 0;
        *B(ARG(0) + 197) = 0;
        c->r[5] = 1;
        *B(ARG(0) + 196) = 0;
        *B(ARG(0) + 777) = (uint8_t)c->r[5];
        *B(ARG(0) + 235) = (uint8_t)c->r[5];
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): landing (0x08952500 negative, y -0x4800, at the floor) state 3 (+7), grounded at the
 * floor with +262 / +235 cleared, 0x0887C614 and move +194 * 2 + 0x14; else 0x08951444 and
 * 0x08861848. */
SFA_FUNC(08951354, land_by_194) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08951368u; f_08952500(c);
    int land = 0;
    if ((int32_t)c->r[2] < 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = 0xFFFFB800u;
        c->r[6] = (uint32_t)S16(c->r[16] + 22);
        *W(c->r[16] + 108) = c->r[5];
        c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[6];
        land = c->r[5] == 0;
        c->r[5] = 3;
    }
    if (land) {
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        *H(c->r[16] + 20) = 0;
        *B(c->r[16] + 262) = 0;
        *B(c->r[16] + 235) = 0;
        *B(c->r[16] + 73) = 0;
        ARG(0) = c->r[16]; c->r[31] = 0x089513ACu; f_0887C614(c);
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        ARG(0) = c->r[16];
        c->r[5] = ((c->r[5] << 1) + 0x14) & 0xFFFF;
        c->r[31] = 0x089513C4u; f_088616EC(c);
    } else {
        ARG(0) = c->r[16]; c->r[31] = 0x089513DCu; f_08951444(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089513E4u; f_08861848(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): moved by its speeds and steps; landing (y at the floor) the state (+7) on, grounded
 * and move 0x2D; else 0x08954694. */
SFA_FUNC(08954604, fall_land_2d) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 16);
    c->r[6] = *W(ARG(0) + 96);
    c->r[7] = *W(ARG(0) + 20);
    c->r[8] = *W(ARG(0) + 100);
    c->r[9] = *W(ARG(0) + 104);
    c->r[5] += c->r[6];
    *W(ARG(0) + 16) = c->r[5];
    c->r[5] = c->r[7] + c->r[8];
    c->r[6] += c->r[9];
    *W(ARG(0) + 20) = c->r[5];
    *W(ARG(0) + 96) = c->r[6];
    c->r[6] = *W(ARG(0) + 108);
    c->r[5] = (uint32_t)S16(ARG(0) + 132);
    c->r[6] = c->r[8] + c->r[6];
    c->r[7] = (uint32_t)S16(ARG(0) + 22);
    *W(ARG(0) + 100) = c->r[6];
    c->r[6] = (int32_t)c->r[5] < (int32_t)c->r[7];
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[6] != 0) { c->r[31] = 0x08954688u; f_08954694(c); }
    else {
        c->r[6] = *B(ARG(0) + 7);
        *H(ARG(0) + 22) = (uint16_t)c->r[5];
        c->r[5] = c->r[6] + 1;
        *B(ARG(0) + 7) = (uint8_t)c->r[5];
        *B(ARG(0) + 73) = 0;
        c->r[5] = 0x2D; c->r[31] = 0x08954674u; f_088616EC(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): with +386 clear reset to state 1/0/7/0 (+236 7, +235 / +777 set, +194 2, facing from
 * +697, the owner's +127 0x14, +573 0x18) and move 0x28; else 0x0895CCB0. */
SFA_FUNC(0895CC20, reset_m28_ccb0) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S8(ARG(0) + 386);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = *W(ARG(0) + 92);
    if (c->r[6] != 0) { c->r[31] = 0x0895CC3Cu; f_0895CCB0(c); }
    else {
        c->r[6] = 1;
        *B(ARG(0) + 4) = (uint8_t)c->r[6];
        c->r[6] = 7;
        *B(ARG(0) + 5) = 0;
        *B(ARG(0) + 6) = (uint8_t)c->r[6];
        c->r[6] = 7;
        *B(ARG(0) + 7) = 0;
        *B(ARG(0) + 236) = (uint8_t)c->r[6];
        c->r[6] = 1;
        *B(ARG(0) + 696) = 0;
        *B(ARG(0) + 235) = (uint8_t)c->r[6];
        c->r[7] = 2;
        c->r[8] = (uint32_t)S8(ARG(0) + 697);
        *B(ARG(0) + 194) = (uint8_t)c->r[7];
        *B(ARG(0) + 127) = 0;
        *B(ARG(0) + 11) = (uint8_t)c->r[8];
        c->r[7] = 0x14;
        *B(c->r[5] + 127) = (uint8_t)c->r[7];
        c->r[5] = 0x18;
        *B(ARG(0) + 573) = (uint8_t)c->r[5];
        *B(ARG(0) + 777) = (uint8_t)c->r[6];
        c->r[5] = 0x28; c->r[31] = 0x0895CCA4u; f_088616EC(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): with +192 set +696 set and 0x08962804 (state 0) or 0x0896287C; else +696 cleared and
 * the state's (+7) handler from the 0x08A8A814 table (0x08A8A824 with +193 set). */
SFA_FUNC(08962298, by_state_192) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S8(ARG(0) + 192);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = *B(ARG(0) + 7);
    if (c->r[6] == 0) {
        c->r[6] = (uint32_t)S8(ARG(0) + 193);
        *B(ARG(0) + 696) = 0;
        int alt = c->r[6] != 0;
        c->r[5] <<= 2;
        if (!alt) {
            c->r[6] = 0x08A8A814u;
            c->r[5] += c->r[6];
            c->r[5] = *W(c->r[5]);
            c->r[31] = 0x089622D4u; rt_call_indirect(c, c->r[5]);
        } else {
            c->r[6] = 0x08A8A824u;
            c->r[5] += c->r[6];
            c->r[5] = *W(c->r[5]);
            c->r[31] = 0x089622F8u; rt_call_indirect(c, c->r[5]);
        }
    } else {
        c->r[6] = 1;
        *B(ARG(0) + 696) = (uint8_t)c->r[6];
        if (c->r[5] == 0) { c->r[31] = 0x08962318u; f_08962804(c); }
        else { c->r[31] = 0x0896232Cu; f_0896287C(c); }
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(08962DAC, reset_m16_2e3c) { reset_7_5_m16(c, f_08962E3C, 0x08962DC8u, 0x08962E30u); }

/* (fighter): with +386 clear reset to state 1/0/7/0 (+236 3, +235 / +777 set, +194 / +193 cleared,
 * facing from +697, the owner's +127 0x16, +573 0x1A) and move 0xB; else 0x08967648. */
SFA_FUNC(089675B8, reset_mb_7648) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S8(ARG(0) + 386);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = *W(ARG(0) + 92);
    if (c->r[6] != 0) { c->r[31] = 0x089675D4u; f_08967648(c); }
    else {
        c->r[6] = 3;
        c->r[7] = 1;
        *B(ARG(0) + 236) = (uint8_t)c->r[6];
        *B(ARG(0) + 4) = (uint8_t)c->r[7];
        c->r[6] = 7;
        *B(ARG(0) + 5) = 0;
        *B(ARG(0) + 6) = (uint8_t)c->r[6];
        *B(ARG(0) + 7) = 0;
        c->r[6] = 1;
        *B(ARG(0) + 696) = 0;
        *B(ARG(0) + 235) = (uint8_t)c->r[6];
        c->r[7] = (uint32_t)S8(ARG(0) + 697);
        *B(ARG(0) + 194) = 0;
        *B(ARG(0) + 127) = 0;
        *B(ARG(0) + 11) = (uint8_t)c->r[7];
        *B(ARG(0) + 193) = 0;
        c->r[7] = 0x16;
        *B(c->r[5] + 127) = (uint8_t)c->r[7];
        c->r[5] = 0x1A;
        *B(ARG(0) + 573) = (uint8_t)c->r[5];
        *B(ARG(0) + 777) = (uint8_t)c->r[6];
        c->r[5] = 0xB; c->r[31] = 0x0896763Cu; f_088616EC(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): with +75's top bit 0x0898C6CC and 0x0886A6D4 (0x1B, or 1 without +820): set gives
 * state 3 and move 3, else the state (+7) on and move 1; otherwise 0x08861848. */
SFA_FUNC(0898C848, check_a6d4_move) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[5] & 0x80;
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = 0x0898C870u; f_08861848(c); }
    else {
        ARG(0) = c->r[16]; c->r[31] = 0x0898C880u; f_0898C6CC(c);
        c->r[5] = *W(c->r[16] + 820);
        ARG(0) = 0x1B;
        if (c->r[5] == 0) ARG(0) = 1;
        c->r[5] = ARG(0);
        ARG(0) = c->r[16]; c->r[31] = 0x0898C89Cu; f_0886A6D4(c);
        int set = c->r[2] != 0;
        ARG(0) = 3;
        if (set) {
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            ARG(0) = c->r[16];
            c->r[5] = 3; c->r[31] = 0x0898C8B4u; f_088616EC(c);
        } else {
            c->r[5] = *B(c->r[16] + 7);
            ARG(0) = c->r[16];
            c->r[5] += 1;
            *B(c->r[16] + 7) = (uint8_t)c->r[5];
            c->r[5] = 1; c->r[31] = 0x0898C8D4u; f_088616EC(c);
        }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

SFA_FUNC(08992CC8, effect_77_39) { effect_on_77(c, f_08992D68, 0x08992D20u, 0x39, 0x08992D38u, f_08992FC0, 0x08992D50u, 0x08992D58u, 0x08992D00u); }
SFA_FUNC(08998FD0, effect_77_44) { effect_on_77(c, f_08999070, 0x08999028u, 0x44, 0x08999040u, f_089992CC, 0x08999058u, 0x08999060u, 0x08999008u); }

/* (fighter): with +386 set 0x089A6030; else reset to state 1/0/7/0 (+236 2, +235 / +777 set, +193
 * cleared, facing from +697, +573 0x1D, the owner's +127 0x1C) and move 0x22. */
SFA_FUNC(089A5FA0, reset_m22_6030) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 386);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] != 0) { c->r[31] = 0x089A6024u; f_089A6030(c); }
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
        c->r[8] = 0x1D;
        *B(ARG(0) + 11) = (uint8_t)c->r[6];
        *B(ARG(0) + 573) = (uint8_t)c->r[8];
        *B(ARG(0) + 193) = 0;
        c->r[6] = 0x1C;
        *B(c->r[5] + 127) = (uint8_t)c->r[6];
        *B(ARG(0) + 777) = (uint8_t)c->r[7];
        c->r[5] = 0x22; c->r[31] = 0x089A6010u; f_088616EC(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): landed (0x08862004 set): state 11 (+7), grounded at the floor, 0x092E124B 30, 0x0886E3CC
 * (9, 16) for the owner and itself, 0x0886B68C (0x4F), move 0x17 and 0x0886DDCC; else 0x089A84DC. */
SFA_FUNC(089A7A18, land_e3cc_17) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089A7A2Cu; f_08862004(c);
    int land = c->r[2] != 0;
    ARG(0) = 0xB;
    if (land) {
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        *H(c->r[16] + 20) = 0;
        *B(c->r[16] + 73) = 0;
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        c->r[5] = 0x092E1228u;
        ARG(0) = 0x1E;
        *B(c->r[5] + 35) = (uint8_t)ARG(0);
        ARG(0) = *W(c->r[16] + 92);
        c->r[5] = 9; c->r[6] = 0x10; c->r[31] = 0x089A7A68u; f_0886E3CC(c);
        ARG(0) = c->r[16];
        c->r[5] = 9; c->r[6] = 0x10; c->r[31] = 0x089A7A78u; f_0886E3CC(c);
        ARG(0) = c->r[16];
        c->r[5] = 0x4F; c->r[31] = 0x089A7A84u; f_0886B68C(c);
        ARG(0) = c->r[16];
        c->r[5] = 0x17; c->r[31] = 0x089A7A90u; f_088616EC(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089A7A98u; f_0886DDCC(c);
    } else { ARG(0) = c->r[16]; c->r[31] = 0x089A7AA8u; f_089A84DC(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj, counter): until the count, step 0 goes to 1; at 1 0x089D72FC, later 0x089D7324 (obj,
 * counter); then 0x088215C4; at the count the state (+4) 2. */
SFA_FUNC(089D7268, until_step_72fc) {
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
        if (c->r[5] == 0) {
            ARG(0) = c->r[5] + 1;
            *B(c->r[16] + 5) = (uint8_t)ARG(0);
        } else {
            int one = c->r[5] == c->r[6];
            c->r[5] = ARG(0);
            ARG(0) = c->r[16];
            if (one) { c->r[31] = 0x089D72C4u; f_089D72FC(c); }
            else { c->r[31] = 0x089D72D4u; f_089D7324(c); }
        }
        ARG(0) = c->r[16]; c->r[31] = 0x089D72DCu; f_088215C4(c);
    } else {
        ARG(0) = 2;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj, counter): until the count, step 0 0x089DC544 (obj, counter), at step 1 the state (+4) 2
 * once +75 is negative; then 0x088219B0 and 0x088215C4; at the count the state 2. */
SFA_FUNC(089DCBD8, until_step_c544_75) {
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
            ARG(0) = c->r[16]; c->r[31] = 0x089DCC20u; f_089DC544(c);
        } else {
            ARG(0) = 1;
            if (c->r[5] == ARG(0)) {
                ARG(0) = (uint32_t)S8(c->r[16] + 75);
                int neg = (int32_t)ARG(0) < 0;
                ARG(0) = 2;
                if (neg) *B(c->r[16] + 4) = (uint8_t)ARG(0);
            }
        }
        ARG(0) = c->r[16]; c->r[31] = 0x089DCC48u; f_088219B0(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089DCC50u; f_088215C4(c);
    } else {
        ARG(0) = 2;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}
