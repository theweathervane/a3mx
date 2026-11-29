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
void f_08821044(Cpu *c); void f_08821330(Cpu *c); void f_088215C4(Cpu *c); void f_08821AA8(Cpu *c);
void f_08822D2C(Cpu *c); void f_08823338(Cpu *c); void f_0882DB08(Cpu *c); void f_0886163C(Cpu *c);
void f_088616EC(Cpu *c); void f_08861848(Cpu *c); void f_08861A14(Cpu *c); void f_08863114(Cpu *c);
void f_0886469C(Cpu *c); void f_0886A6D4(Cpu *c); void f_0886B144(Cpu *c); void f_0886B68C(Cpu *c);
void f_0886B880(Cpu *c); void f_0886B954(Cpu *c); void f_0886CA2C(Cpu *c); void f_0886E3CC(Cpu *c);
void f_0886E758(Cpu *c); void f_0886E9A0(Cpu *c); void f_0887684C(Cpu *c); void f_08876998(Cpu *c);
void f_0887C408(Cpu *c); void f_0887DD30(Cpu *c); void f_08885910(Cpu *c); void f_08886C98(Cpu *c);
void f_088E4324(Cpu *c); void f_088E43B0(Cpu *c); void f_08924070(Cpu *c); void f_08934A08(Cpu *c);
void f_089392F8(Cpu *c); void f_08941634(Cpu *c); void f_089468FC(Cpu *c); void f_08946C34(Cpu *c);
void f_0895A71C(Cpu *c); void f_0896A34C(Cpu *c); void f_0896A3A8(Cpu *c); void f_08992FC0(Cpu *c);
void f_089992CC(Cpu *c); void f_089D84D8(Cpu *c); void f_089F3470(Cpu *c);

/* (fighter): reset its guard and hit settings (+251 set, +252 0x9A, +284 3, +286 0x1CE, +573 0x12,
 * owner's +127 10; from +366 when it is not 0x90), +192..+194 cleared, 0x0886E9A0 or 0x0886E758 by
 * +792 bit 30; then grounded 0x0886469C, or airborne its y step at most -0x50. */
SFA_FUNC(0886DC78, reset_guard_state) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *W(c->r[16] + 92);
    *B(c->r[16] + 270) = 0;
    *B(c->r[16] + 237) = 0;
    ARG(0) = 1;
    *B(c->r[16] + 656) = 0;
    c->r[6] = 0x9A;
    *B(c->r[16] + 251) = (uint8_t)ARG(0);
    ARG(0) = 3;
    *H(c->r[16] + 252) = (uint16_t)c->r[6];
    c->r[6] = 0x1CE;
    *H(c->r[16] + 284) = (uint16_t)ARG(0);
    ARG(0) = 0x12;
    *H(c->r[16] + 286) = (uint16_t)c->r[6];
    *B(c->r[16] + 573) = (uint8_t)ARG(0);
    ARG(0) = 0xA;
    *B(c->r[5] + 127) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)S16(c->r[16] + 366);
    c->r[6] = 0x90;
    *W(c->r[29] + 20) = c->r[31];
    {
        int same = ARG(0) == c->r[6];
        c->r[6] = ARG(0) + ARG(0);
        if (!same) {
            c->r[6] = ARG(0) + c->r[6];
            *H(c->r[16] + 252) = (uint16_t)ARG(0);
            ARG(0) = (uint32_t)((int32_t)ARG(0) >> 4);
            *H(c->r[16] + 286) = (uint16_t)c->r[6];
            ARG(0) += 2;
            *B(c->r[5] + 127) = (uint8_t)ARG(0);
            ARG(0) = (uint32_t)S8(c->r[5] + 127) + 6;
            *B(c->r[16] + 573) = (uint8_t)ARG(0);
        }
    }
    *B(c->r[16] + 192) = 0;
    ARG(0) = *W(c->r[16] + 792);
    *B(c->r[16] + 193) = 0;
    c->r[5] = 0x40000000;
    ARG(0) &= c->r[5];
    *B(c->r[16] + 194) = 0;
    if (ARG(0) != 0) { ARG(0) = c->r[16]; c->r[31] = 0x0886DD20u; f_0886E9A0(c); }
    else { ARG(0) = c->r[16]; c->r[31] = 0x0886DD30u; f_0886E758(c); }
    ARG(0) = (uint32_t)S8(c->r[16] + 73);
    if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = 0x0886DD44u; f_0886469C(c); }
    else {
        ARG(0) = *W(c->r[16] + 108);
        int down = (int32_t)ARG(0) < 0;
        ARG(0) = 0xFFFFFFB0u;
        if (!down) *W(c->r[16] + 108) = ARG(0);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): the step (+4) on and its fields cleared (+1 set, +86 7); its three parts from +0x40 set up
 * from the 0x08A258D0 table (8 bytes each) by 0x08885910; then 0x0882DB08. */
SFA_FUNC(08886660, three_parts_init) {
    c->r[29] -= 0x30;
    c->r[5] = *B(ARG(0) + 4);
    *B(ARG(0) + 9) = 0;
    c->r[5] += 1;
    *B(ARG(0) + 4) = (uint8_t)c->r[5];
    *B(ARG(0) + 11) = 0;
    *B(ARG(0) + 14) = 0;
    *B(ARG(0) + 15) = 0;
    *H(ARG(0) + 38) = 0;
    *W(c->r[29] + 28) = c->r[19];
    c->r[19] = 1;
    *B(ARG(0) + 78) = 0;
    c->r[5] = 7;
    *B(ARG(0) + 1) = (uint8_t)c->r[19];
    *H(ARG(0) + 86) = (uint16_t)c->r[5];
    *W(ARG(0) + 148) = 0;
    *H(ARG(0) + 16) = 0;
    *H(ARG(0) + 18) = 0;
    *W(ARG(0) + 112) = 0;
    *W(ARG(0) + 116) = 0;
    *W(ARG(0) + 120) = 0;
    *W(c->r[29] + 20) = c->r[17];
    *W(ARG(0) + 124) = 0;
    c->r[17] = ARG(0) + 0x40;
    ARG(0) = 0x08A20000u;
    *W(c->r[29] + 24) = c->r[18];
    c->r[18] = 0x08A258D0u;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = 2;
    *W(c->r[29] + 32) = c->r[31];
    for (;;) {
        *B(c->r[17]) = (uint8_t)c->r[19];
        *B(c->r[17] + 1) = (uint8_t)c->r[19];
        ARG(0) = *H(c->r[18]);
        *H(c->r[17] + 2) = (uint16_t)ARG(0);
        ARG(0) = *H(c->r[18] + 2);
        *H(c->r[17] + 4) = (uint16_t)ARG(0);
        ARG(0) = (uint32_t)S8(c->r[18] + 4);
        *B(c->r[17] + 10) = (uint8_t)ARG(0);
        c->r[5] = *B(c->r[18] + 5);
        ARG(0) = c->r[17];
        *B(c->r[17] + 11) = (uint8_t)c->r[5];
        c->r[5] = *B(c->r[18] + 6); c->r[31] = 0x08886710u; f_08885910(c);
        ARG(0) = c->r[16];
        c->r[16] = (c->r[16] - 1) & 0xFFFF;
        c->r[18] += 8;
        c->r[17] += 0x10;
        if (ARG(0) == 0) break;
    }
    c->r[31] = 0x08886730u; f_0882DB08(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[19] = *W(c->r[29] + 28);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

/* (obj): its +18 wait, then 0x08886C98; at the end the two 0x08823338 (2, 0/1) slots, the parts'
 * +11 from the 0x08A25988 entry by +16 (stepped on), +18 the entry's wait: with none left the step
 * (+5) on, +16 cleared and +18 3. */
SFA_FUNC(08886864, parts_wait_step) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = ARG(0) + 0x12;
    c->r[5] = (uint32_t)S8(c->r[17]);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[5] - 1;
    c->r[5] = ARG(0) << 24;
    *B(c->r[17]) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[5] >> 24);
    *W(c->r[29] + 24) = c->r[31];
    {
        int out = (int32_t)ARG(0) < 0;
        ARG(0) = 2;
        if (!out) { ARG(0) = c->r[16]; c->r[31] = 0x088868A0u; f_08886C98(c); goto done; }
    }
    c->r[5] = 0; c->r[31] = 0x088868B0u; f_08823338(c);
    ARG(0) = 2;
    c->r[5] = 1; c->r[31] = 0x088868BCu; f_08823338(c);
    ARG(0) = c->r[16] + 0x10;
    c->r[5] = (uint32_t)S8(ARG(0));
    c->r[6] = 0x08A25988u;
    c->r[5] <<= 2;
    c->r[5] += c->r[6];
    c->r[7] = (uint32_t)S8(c->r[5] + 1);
    c->r[5] = (uint32_t)S8(c->r[5] + 2);
    c->r[8] = c->r[16] + 0x20;
    *B(c->r[8] + 11) = (uint8_t)c->r[7];
    c->r[8] += 0x10;
    *B(c->r[8] + 11) = (uint8_t)c->r[7];
    c->r[7] = c->r[8] + 0x10;
    *B(c->r[7] + 11) = (uint8_t)c->r[5];
    c->r[7] += 0x10;
    *B(c->r[7] + 11) = (uint8_t)c->r[5];
    c->r[7] += 0x10;
    *B(c->r[7] + 11) = (uint8_t)c->r[5];
    c->r[5] = (uint32_t)S8(ARG(0));
    c->r[7] = c->r[5] << 2;
    c->r[5] += 1;
    *B(ARG(0)) = (uint8_t)c->r[5];
    ARG(0) = c->r[7] + c->r[6];
    ARG(0) = (uint32_t)S8(ARG(0));
    *B(c->r[17]) = (uint8_t)ARG(0);
    if ((int32_t)ARG(0) >= 0) { ARG(0) = c->r[16]; c->r[31] = 0x08886948u; f_08886C98(c); goto done; }
    ARG(0) = *B(c->r[16] + 5);
    *H(c->r[16] + 16) = 0;
    ARG(0) += 1;
    *B(c->r[16] + 5) = (uint8_t)ARG(0);
    ARG(0) = 3;
    *B(c->r[17]) = (uint8_t)ARG(0);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj): every 30 frames (+6) an 0x088E4324 (2, -1) text: 0x089F3470 (.., 0, 9) and its 8 bytes
 * from the 0x08B03F18 row by +37 - 1 (or 0x08B03F50 when that is negative), +8 that index, and
 * 0x088E43B0. */
SFA_FUNC(088E4FF8, timed_text_row) {
    c->r[29] -= 0x30;
    c->r[5] = (uint32_t)S16(ARG(0) + 6) - 1;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[6] = c->r[5] << 16;
    *H(ARG(0) + 6) = (uint16_t)c->r[5];
    ARG(0) = (uint32_t)((int32_t)c->r[6] >> 16);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[19];
    *W(c->r[29] + 32) = c->r[20];
    *W(c->r[29] + 36) = c->r[31];
    {
        int wait = ARG(0) != 0;
        ARG(0) = 2;
        if (wait) goto done;
    }
    c->r[5] = 0xFFFFFFFFu; c->r[31] = 0x088E503Cu; f_088E4324(c);
    c->r[20] = c->r[2];
    ARG(0) = 0x1E;
    if (c->r[20] != 0) {
        c->r[18] = *B(c->r[16] + 37) - 1;
        c->r[19] = 7;
        c->r[17] = (uint32_t)((int32_t)(c->r[18] << 24) >> 24);
        ARG(0) = c->r[20];
        c->r[5] = 0;
        c->r[6] = 9; c->r[31] = 0x088E506Cu; f_089F3470(c);
        c->r[6] = c->r[17] + 0x31 + 0x08B03F18u;
        ARG(0) = 0x08B03F50u;
        do {
            c->r[5] = c->r[19] + c->r[20];
            if ((int32_t)c->r[17] < 0) c->r[7] = (uint32_t)S8(c->r[19] + ARG(0));
            else c->r[7] = (uint32_t)S8(c->r[6]);
            *B(c->r[5]) = (uint8_t)c->r[7];
            c->r[19] -= 1;
            c->r[6] -= 7;
        } while ((int32_t)c->r[19] >= 0);
        *B(c->r[20] + 8) = (uint8_t)c->r[18];
        ARG(0) = c->r[20]; c->r[31] = 0x088E50BCu; f_088E43B0(c);
        ARG(0) = 0x1E;
    }
    *H(c->r[16] + 6) = (uint16_t)ARG(0);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[19] = *W(c->r[29] + 28);
    c->r[20] = *W(c->r[29] + 32);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}

/* (obj): 0x08924070 with the four side slots (0x092E3EA0, 0x092E4338, 0x092E47D0, 0x092E4C68)
 * ordered by its parent's (+88) +337: 0..3. */
SFA_FUNC(08923F70, order_four_sides) {
    c->r[29] -= 0x20;
    ARG(0) = *W(ARG(0) + 88);
    ARG(0) = (uint32_t)S8(ARG(0) + 337);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = (int32_t)ARG(0) < 2;
    int low = c->r[5] != 0;
    c->r[5] = (int32_t)ARG(0) < 3;
    if (low) {
        c->r[8] = ARG(0);
        if ((int32_t)ARG(0) < 0) goto done;
        c->r[7] = 0x092E4338u;
        c->r[6] = 0x092E47D0u;
        c->r[5] = 0x092E4C68u;
        ARG(0) = 0x092E3EA0u;
        if ((int32_t)c->r[8] > 0) {
            c->r[8] = c->r[5];
            c->r[5] = c->r[6];
            c->r[6] = c->r[8]; c->r[31] = 0x08924008u; f_08924070(c);
        } else {
            c->r[8] = c->r[5];
            c->r[9] = ARG(0);
            ARG(0) = c->r[7];
            c->r[5] = c->r[6];
            c->r[6] = c->r[8];
            c->r[7] = c->r[9]; c->r[31] = 0x08923FD4u; f_08924070(c);
        }
        goto done;
    }
    {
        int two = c->r[5] != 0;
        ARG(0) = (int32_t)ARG(0) < 4;
        if (two) {
            ARG(0) = 0x092E3EA0u;
            c->r[5] = 0x092E4338u;
            c->r[6] = 0x092E4C68u;
            c->r[7] = 0x092E47D0u; c->r[31] = 0x08924038u; f_08924070(c);
            goto done;
        }
    }
    {
        int three = ARG(0) != 0;
        ARG(0) = 0x092E0000u;
        if (three) {
            c->r[5] = 0x092E4338u;
            c->r[6] = 0x092E47D0u;
            c->r[7] = 0x092E4C68u;
            ARG(0) = 0x092E3EA0u; c->r[31] = 0x08924064u; f_08924070(c);
        }
    }
done:
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): the state (+7) on, facing from +697, +235 set, 0x08863114, 0x0886CA2C (+194); then
 * 0x08934A08 with move +194 * 2 + 6, one more for +290 bit 0 (with +373 clear and +386 1) or else
 * when the 0x08A70720 entry by +194 is below +508. */
SFA_FUNC(08934914, pick_4a08) {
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
    *B(c->r[16] + 235) = (uint8_t)c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x0893494Cu; f_08863114(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; c->r[31] = 0x08934958u; f_0886CA2C(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    c->r[6] = (uint32_t)S8(c->r[16] + 373);
    ARG(0) = ((c->r[5] << 1) + 6) & 0xFFFF;
    int table = c->r[6] != 0;
    if (!table) {
        c->r[6] = (uint32_t)S8(c->r[16] + 386);
        table = c->r[6] != c->r[17];
    }
    c->r[6] = 0x08A70000u;
    if (!table) {
        c->r[5] = *H(c->r[16] + 290) & 1;
        int more = c->r[5] == 0;
        c->r[5] = ARG(0);
        if (more) { ARG(0) = (ARG(0) + 1) & 0xFFFF; c->r[5] = ARG(0); }
        ARG(0) = c->r[16]; c->r[31] = 0x089349A0u; f_08934A08(c);
    } else {
        c->r[5] += c->r[5];
        c->r[6] = 0x08A70720u;
        c->r[5] += c->r[6];
        c->r[5] = (uint32_t)S16(c->r[5]) & 0xFFFF;
        c->r[6] = (uint32_t)S16(c->r[16] + 508) & 0xFFFF;
        c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
        int more = c->r[5] != 0;
        c->r[5] = ARG(0);
        if (more) { ARG(0) = (ARG(0) + 1) & 0xFFFF; c->r[5] = ARG(0); }
        ARG(0) = c->r[16]; c->r[31] = 0x089349F4u; f_08934A08(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): with +75 negative 0x0886A6D4 (0x26, or 0x27 with +193 set): set gives state 3 and
 * facing from the 0x08821330 side (+0xC0 below +18) with +373 set, else from the +362 bits 0..1;
 * then 0x089392F8; clear the state (+7) on and move 0x3B; with +75 not negative 0x08861848. */
SFA_FUNC(089391EC, face_then_92f8) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] >= 0) { ARG(0) = c->r[16]; c->r[31] = 0x089392E8u; f_08861848(c); goto done; }
    ARG(0) = (uint32_t)S8(c->r[16] + 193);
    {
        int b = ARG(0) != 0;
        ARG(0) = c->r[16];
        if (!b) { c->r[5] = 0x26; c->r[31] = 0x0893921Cu; f_0886A6D4(c); }
        else { c->r[5] = 0x27; c->r[31] = 0x0893922Cu; f_0886A6D4(c); }
    }
    ARG(0) = c->r[2];
    {
        int none = ARG(0) == 0;
        ARG(0) = 3;
        if (none) {
            c->r[5] = *B(c->r[16] + 7);
            ARG(0) = c->r[16];
            c->r[5] += 1;
            *B(c->r[16] + 7) = (uint8_t)c->r[5];
            c->r[5] = 0x3B; c->r[31] = 0x089392D8u; f_088616EC(c);
            goto done;
        }
    }
    c->r[5] = (uint32_t)S8(c->r[16] + 373);
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x0893924Cu; f_08821330(c);
        *B(c->r[16] + 11) = 0;
        ARG(0) = ((uint32_t)S16(c->r[2] + 18) + 0xC0) & 0xFFFF;
        c->r[5] = (uint32_t)S16(c->r[16] + 18) & 0xFFFF;
        ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
        if (ARG(0) != 0) {
            ARG(0) = *B(c->r[16] + 11) + 1;
            *B(c->r[16] + 11) = (uint8_t)ARG(0);
        }
        ARG(0) = c->r[16]; c->r[31] = 0x08939284u; f_089392F8(c);
    } else {
        ARG(0) = *H(c->r[16] + 362);
        c->r[5] = ARG(0) & 3;
        ARG(0) &= 2;
        if (c->r[5] != 0) {
            *B(c->r[16] + 11) = 0;
            if (ARG(0) != 0) {
                ARG(0) = *B(c->r[16] + 11) + 1;
                *B(c->r[16] + 11) = (uint8_t)ARG(0);
            }
        }
        ARG(0) = c->r[16]; c->r[31] = 0x089392B8u; f_089392F8(c);
    }
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): the step (+4) on, +9 cleared, the 0x08A734E4 tables into +352/+356/+128/+200,
 * 0x08876998; x speed from the 0x08A746A0 entry by +346 (mirrored and 0x53 back when facing 0),
 * +344 +346 + 0x12, +22 0x39 up, 0x0887684C (+344) and 0x08941634. */
SFA_FUNC(0894154C, child_speed_init) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 4);
    *B(c->r[16] + 9) = 0;
    ARG(0) += 1;
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    *W(c->r[16] + 352) = 0x08A734E4u;
    *W(c->r[16] + 356) = 0x08A73564u;
    *W(c->r[16] + 128) = 0x08A71280u;
    ARG(0) = 0x08A71188u;
    *W(c->r[16] + 200) = ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x089415A4u; f_08876998(c);
    c->r[6] = (uint32_t)S8(c->r[16] + 346);
    *B(c->r[16] + 73) = 0;
    *W(c->r[16] + 100) = 0;
    ARG(0) = c->r[6] << 2;
    c->r[5] = 0x08A746A0u;
    c->r[7] = *B(c->r[16] + 11);
    c->r[5] = ARG(0) + c->r[5];
    c->r[5] = *W(c->r[5]);
    ARG(0) = (uint32_t)S16(c->r[16] + 18);
    if (c->r[7] == 0) {
        c->r[5] = 0 - c->r[5];
        ARG(0) -= 0x53;
    } else ARG(0) += 0x53;
    *W(c->r[16] + 96) = c->r[5];
    *H(c->r[16] + 18) = (uint16_t)ARG(0);
    ARG(0) = c->r[6] + 0x12;
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    *B(c->r[16] + 344) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 344) << 24;
    c->r[5] += 0x39;
    *H(c->r[16] + 22) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)((int32_t)ARG(0) >> 24) & 0xFFFF;
    ARG(0) = c->r[16]; c->r[31] = 0x0894161Cu; f_0887684C(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08941624u; f_08941634(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* The 089467EC/08946B24 hit step: when +77 is taken it is cleared, 0x0886E3CC (8, 16) for itself
 * and its owner and 0x0886B68C (mv, or mv + 1 once +824 is set): set gives fn; then 0x0886B880 and
 * with +824 set fn when the owner's +698 is clear or 0x0886B954 is set; otherwise 0x08861848. */
static void hit_824_fn(Cpu *c, int one, uint32_t mv, void (*fn)(Cpu *), uint32_t base) {
    c->r[29] -= 0x20;
    int take;
    if (one) {
        *W(c->r[29] + 16) = c->r[16];
        c->r[16] = ARG(0);
        c->r[5] = (uint32_t)S8(c->r[16] + 77);
        ARG(0) = 1;
        *W(c->r[29] + 20) = c->r[17];
        *W(c->r[29] + 24) = c->r[18];
        *W(c->r[29] + 28) = c->r[31];
        c->r[18] = *W(c->r[16] + 92);
        take = c->r[5] == ARG(0);
    } else {
        *W(c->r[29] + 24) = c->r[18];
        c->r[18] = *W(ARG(0) + 92);
        c->r[5] = (uint32_t)S8(ARG(0) + 77);
        *W(c->r[29] + 16) = c->r[16];
        *W(c->r[29] + 20) = c->r[17];
        *W(c->r[29] + 28) = c->r[31];
        c->r[16] = ARG(0);
        take = c->r[5] != 0;
    }
    if (take) {
        *B(c->r[16] + 77) = 0;
        uint32_t v = *W(c->r[16] + 824);
        if (one) c->r[5] = v; else ARG(0) = v;
        c->r[17] = mv + 1;
        if (v == 0) {
            if (!one) ARG(0) = 1;
            *W(c->r[16] + 824) = 1;
            c->r[17] = mv;
        }
        ARG(0) = c->r[16];
        c->r[5] = 8; c->r[6] = 0x10; c->r[31] = base + 0x50; f_0886E3CC(c);
        ARG(0) = *W(c->r[16] + 92);
        c->r[5] = 8; c->r[6] = 0x10; c->r[31] = base + 0x60; f_0886E3CC(c);
        ARG(0) = c->r[16];
        c->r[5] = c->r[17]; c->r[31] = base + 0x6C; f_0886B68C(c);
        if (c->r[2] != 0) { ARG(0) = c->r[16]; c->r[31] = base + 0xA0; fn(c); goto done; }
    }
    ARG(0) = c->r[16]; c->r[31] = base + 0x7C; f_0886B880(c);
    ARG(0) = *W(c->r[16] + 824);
    if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = base + 0x90; f_08861848(c); goto done; }
    ARG(0) = (uint32_t)S8(c->r[18] + 698);
    if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = base + 0xC8; fn(c); goto done; }
    ARG(0) = c->r[16]; c->r[31] = base + 0xD8; f_0886B954(c);
    ARG(0) = c->r[16];
    if (c->r[2] != 0) { c->r[31] = base + 0xE8; fn(c); }
    else { c->r[31] = base + 0xF8; f_08861848(c); }
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

SFA_FUNC(089467EC, hit_824_68fc) { hit_824_fn(c, 1, 0x6D, f_089468FC, 0x089467ECu); }
SFA_FUNC(08946B24, hit_824_6c34) { hit_824_fn(c, 0, 0x6F, f_08946C34, 0x08946B24u); }

/* (fighter): unless +77 is set: the state (+7) on, 0x0895A71C (7), an 0x08822D2C (0x1D, 0) child
 * copying its settings (+121/+122, +194 into +346, +14, +11, +38, +18, +22, +86 from +337, +164,
 * parent +88, +255 5); then x speed (+194 << 16) + 0xD0000, y step -0x6000; always 0x08861848. */
SFA_FUNC(0895A028, spawn_copy_speed) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 7; c->r[31] = 0x0895A058u; f_0895A71C(c);
        ARG(0) = c->r[16];
        c->r[5] = 0x1D; c->r[6] = 0; c->r[31] = 0x0895A068u; f_08822D2C(c);
        ARG(0) = c->r[2];
        if (ARG(0) != 0) {
            c->r[5] = (uint32_t)S8(c->r[16] + 122);
            c->r[6] = 5;
            *B(ARG(0) + 122) = (uint8_t)c->r[5];
            c->r[5] = (uint32_t)S8(c->r[16] + 121);
            *B(ARG(0) + 121) = (uint8_t)c->r[5];
            c->r[5] = (uint32_t)S8(c->r[16] + 194);
            *B(ARG(0) + 255) = (uint8_t)c->r[6];
            *B(ARG(0) + 346) = (uint8_t)c->r[5];
            *B(ARG(0) + 347) = 0;
            c->r[5] = *B(c->r[16] + 14);
            *B(ARG(0) + 14) = (uint8_t)c->r[5];
            c->r[5] = *B(c->r[16] + 11);
            *B(ARG(0) + 11) = (uint8_t)c->r[5];
            c->r[5] = (uint32_t)S16(c->r[16] + 38);
            *H(ARG(0) + 38) = (uint16_t)c->r[5];
            c->r[5] = (uint32_t)S16(c->r[16] + 18);
            *H(ARG(0) + 18) = (uint16_t)c->r[5];
            c->r[5] = (uint32_t)S16(c->r[16] + 22);
            *H(ARG(0) + 112) = 0;
            *H(ARG(0) + 22) = (uint16_t)c->r[5];
            *W(ARG(0) + 88) = c->r[16];
            c->r[5] = (uint32_t)S8(c->r[16] + 337);
            *H(ARG(0) + 86) = (uint16_t)c->r[5];
            c->r[5] = *W(c->r[16] + 164);
            *W(ARG(0) + 164) = c->r[5];
        }
        ARG(0) = (uint32_t)S8(c->r[16] + 194);
        c->r[5] = 0xD0000;
        ARG(0) = (ARG(0) << 16) + c->r[5];
        c->r[5] = 0xFFFFA000u;
        *W(c->r[16] + 96) = ARG(0);
        *W(c->r[16] + 104) = c->r[5];
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0895A108u; f_08861848(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): 0x0896A3A8 and with its owner below 39 the owner stopped; 0x0896A34C; below -8 0x0886B68C
 * (+194 + 0x61), 0x08861A14 (0x2E, 2), 0x0886E3CC (10, 8) for both, the state (+7) on, 0x092E124B
 * 0x30, +22 8, 0x0887DD30 (0x58), 0x0887C408 (+337, 0x23), +22 0x30 up and move 0x2D; then
 * 0x08861848. */
SFA_FUNC(089694D4, drop_owner_stop) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 92); c->r[31] = 0x089694F0u; f_0896A3A8(c);
    ARG(0) = (uint32_t)S16(c->r[17] + 22);
    ARG(0) = (int32_t)ARG(0) < 39;
    if (ARG(0) != 0) {
        *W(c->r[17] + 96) = 0;
        *W(c->r[17] + 100) = 0;
        *W(c->r[17] + 104) = 0;
        *W(c->r[17] + 108) = 0;
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08969518u; f_0896A34C(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 22);
    ARG(0) = (int32_t)ARG(0) < -8;
    if (ARG(0) != 0) {
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        ARG(0) = c->r[16];
        c->r[5] += 0x61; c->r[31] = 0x08969538u; f_0886B68C(c);
        ARG(0) = c->r[16];
        c->r[5] = 0x2E; c->r[6] = 2; c->r[31] = 0x08969548u; f_08861A14(c);
        ARG(0) = c->r[16];
        c->r[5] = 0xA; c->r[6] = 8; c->r[31] = 0x08969558u; f_0886E3CC(c);
        ARG(0) = c->r[17];
        c->r[5] = 0xA; c->r[6] = 8; c->r[31] = 0x08969568u; f_0886E3CC(c);
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 0x30;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = 0x092E1228u;
        *B(ARG(0) + 35) = (uint8_t)c->r[5];
        ARG(0) = 8;
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = 0x58; c->r[31] = 0x08969598u; f_0887DD30(c);
        c->r[5] = (uint32_t)S8(c->r[16] + 337);
        ARG(0) = c->r[16];
        c->r[6] = 0x23; c->r[31] = 0x089695A8u; f_0887C408(c);
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        ARG(0) = c->r[16];
        c->r[5] += 0x30;
        *H(c->r[16] + 22) = (uint16_t)c->r[5];
        c->r[5] = 0x2D; c->r[31] = 0x089695C0u; f_088616EC(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089695C8u; f_08861848(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj): with +77 set it is cleared, the state (+7) on and on 0x0886B68C (0x6A) the ending
 * (0x0886B144 (0x69), state 5, move 0x47), else +82 down; then 0x0886B880 and with +82 set the ending
 * after 0x0887DD30 (0x6A) when the owner's +698 is clear or 0x0886B954 is set; else 0x08861848. */
SFA_FUNC(0898CC10, hit_or_b144_69) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(ARG(0) + 92);
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 77) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = 0x6A; c->r[31] = 0x0898CC4Cu; f_0886B68C(c);
        int no = c->r[2] == 0;
        ARG(0) = c->r[16];
        if (!no) {
            c->r[5] = 0x69; c->r[31] = 0x0898CC5Cu; f_0886B144(c);
            ARG(0) = 5;
            goto ending;
        }
        ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0898CC98u; f_0886B880(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 82);
    if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = 0x0898CCC0u; f_08861848(c); goto done; }
    ARG(0) = (uint32_t)S8(c->r[17] + 698);
    if (ARG(0) != 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x0898CCDCu; f_0886B954(c);
        if (c->r[2] == 0) { ARG(0) = c->r[16]; c->r[31] = 0x0898CD0Cu; f_08861848(c); goto done; }
    }
    ARG(0) = c->r[16];
    c->r[5] = 0x6A; c->r[31] = 0x0898CCF0u; f_0887DD30(c);
    ARG(0) = c->r[16];
    c->r[5] = 0x69; c->r[31] = 0x0898CCFCu; f_0886B144(c);
    ARG(0) = 5;
ending:
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = c->r[16];
    c->r[5] = 0x47; c->r[31] = 0x0898CC70u; f_088616EC(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* The 08992EB4/089991BC entrance: state 0 on and move 0x58; state 1 once +75 bit 7 is set, state 2
 * placed from 0x092E88B2 (+x_norm, or +x_5 for +196 5) facing `face` and move 0x59; state 2 the same
 * wait, state 3 and 0x0886163C (0x27); state 3 fn; waiting 0x08861848. */
static void entrance_steps(Cpu *c, uint32_t base, uint32_t k, uint32_t x_norm, uint32_t x_5, int face,
                           void (*fn)(Cpu *)) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 1;
    if (ARG(0) == 0) {
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = 0x58; c->r[31] = base + 0x30; f_088616EC(c);
        goto done;
    }
    {
        int one = ARG(0) == c->r[5];
        c->r[5] = 2;
        if (one) {
            c->r[5] = (uint32_t)S8(c->r[16] + 75) & 0x80;
            ARG(0) += 1;
            if (c->r[5] == 0) { ARG(0) = c->r[16]; c->r[31] = base + 0x9C + k; f_08861848(c); goto done; }
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            c->r[5] = (uint32_t)S8(c->r[16] + 196);
            ARG(0) = x_norm;
            c->r[6] = 5;
            if (c->r[5] == c->r[6]) ARG(0) = x_5;
            c->r[5] = (uint32_t)S16(0x092E88A0u + 18);
            if (face) c->r[6] = 1;
            ARG(0) = c->r[5] + ARG(0);
            *H(c->r[16] + 18) = (uint16_t)ARG(0);
            *B(c->r[16] + 11) = face ? (uint8_t)c->r[6] : 0;
            ARG(0) = c->r[16];
            c->r[5] = 0x59; c->r[31] = base + 0x8C + k; f_088616EC(c);
            goto done;
        }
    }
    {
        int two = ARG(0) == c->r[5];
        c->r[5] = 3;
        if (two) {
            c->r[5] = (uint32_t)S8(c->r[16] + 75) & 0x80;
            ARG(0) += 1;
            if (c->r[5] == 0) { ARG(0) = c->r[16]; c->r[31] = base + 0xDC + k; f_08861848(c); goto done; }
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            ARG(0) = c->r[16];
            c->r[5] = 0x27; c->r[31] = base + 0xCC + k; f_0886163C(c);
            goto done;
        }
    }
    if (ARG(0) == c->r[5]) {
        ARG(0) = c->r[16]; c->r[31] = base + 0xF4 + k; fn(c);
        ARG(0) = c->r[16]; c->r[31] = base + 0xFC + k; f_08861848(c);
    }
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

SFA_FUNC(08992EB4, entrance_left) { entrance_steps(c, 0x08992EB4u, 0, 0xE8, 0xA0, 0, f_08992FC0); }
SFA_FUNC(089991BC, entrance_right) { entrance_steps(c, 0x089991BCu, 4, 0x98, 0xE0, 1, f_089992CC); }

/* (obj, ref): once ref's +2 reaches +119 step 2; else 0x088215C4 and (after the +127 wait when the
 * step +5 is set) the 0x08AB6934 handler by step (obj, ref), then with the parent's (+88) +139 set
 * 0x089D84D8 (parent's +82) choosing 0x08821AA8, else 0x08821044 and 0x08821AA8. */
SFA_FUNC(089D88A4, step_handler_6934) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 119);
    *W(c->r[29] + 24) = c->r[18];
    c->r[18] = *W(ARG(0) + 88);
    c->r[6] &= 0xFF;
    c->r[7] = (uint32_t)S16(c->r[5] + 2);
    c->r[6] = (uint32_t)((int32_t)(c->r[6] << 16) >> 16);
    *W(c->r[29] + 20) = c->r[17];
    c->r[6] = (int32_t)c->r[7] < (int32_t)c->r[6];
    c->r[17] = ARG(0);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 28) = c->r[31];
    c->r[16] = c->r[5];
    if (c->r[6] == 0) {
        ARG(0) = 2;
        *B(c->r[17] + 4) = (uint8_t)ARG(0);
        goto done;
    }
    ARG(0) = c->r[17]; c->r[31] = 0x089D88E8u; f_088215C4(c);
    c->r[5] = *B(c->r[17] + 5);
    ARG(0) = c->r[5] << 2;
    if (c->r[5] != 0) {
        ARG(0) = (uint32_t)S8(c->r[17] + 127);
        int wait = ARG(0) != 0;
        ARG(0) -= 1;
        if (wait) { *B(c->r[17] + 127) = (uint8_t)ARG(0); goto done; }
        ARG(0) = c->r[5] << 2;
    }
    c->r[5] = 0x08AB6934u;
    ARG(0) += c->r[5];
    c->r[6] = *W(ARG(0));
    ARG(0) = c->r[17];
    c->r[5] = c->r[16]; c->r[31] = 0x089D8920u; rt_call_indirect(c, c->r[6]);
    ARG(0) = (uint32_t)S8(c->r[18] + 139);
    if (ARG(0) != 0) {
        c->r[5] = (uint32_t)S16(c->r[18] + 82);
        ARG(0) = c->r[17];
        c->r[5] &= 0xFFFF; c->r[31] = 0x089D896Cu; f_089D84D8(c);
        if (c->r[2] != 0) { ARG(0) = c->r[17]; c->r[31] = 0x089D897Cu; f_08821AA8(c); }
    } else {
        ARG(0) = c->r[17]; c->r[31] = 0x089D8934u; f_08821044(c);
        ARG(0) = c->r[17]; c->r[31] = 0x089D893Cu; f_08821AA8(c);
    }
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}
