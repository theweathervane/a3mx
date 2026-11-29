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
void f_08809BE4(Cpu *c); void f_08821330(Cpu *c); void f_08821424(Cpu *c); void f_08823338(Cpu *c);
void f_088325DC(Cpu *c); void f_08837098(Cpu *c); void f_088392E4(Cpu *c); void f_088394E8(Cpu *c);
void f_088395BC(Cpu *c); void f_0883B510(Cpu *c); void f_088616EC(Cpu *c); void f_08861848(Cpu *c);
void f_0886469C(Cpu *c); void f_0886A530(Cpu *c); void f_0886A66C(Cpu *c); void f_0886A6D4(Cpu *c);
void f_0886B68C(Cpu *c); void f_0886B880(Cpu *c); void f_0886B954(Cpu *c); void f_0886CA2C(Cpu *c);
void f_0886DB2C(Cpu *c); void f_0886DDCC(Cpu *c); void f_0886E294(Cpu *c); void f_0886E3CC(Cpu *c);
void f_0887684C(Cpu *c); void f_088768F0(Cpu *c); void f_088769D8(Cpu *c); void f_0887C4CC(Cpu *c);
void f_0887C614(Cpu *c); void f_088D2ED8(Cpu *c); void f_088D3EC0(Cpu *c); void f_08903360(Cpu *c);
void f_089033D4(Cpu *c); void f_089049E4(Cpu *c); void f_08907EBC(Cpu *c); void f_08907EF8(Cpu *c);
void f_08950E50(Cpu *c); void f_08950EC4(Cpu *c); void f_089524C4(Cpu *c); void f_08956840(Cpu *c);
void f_08959E34(Cpu *c); void f_0896A1A0(Cpu *c); void f_0896A3C4(Cpu *c); void f_0899102C(Cpu *c);
void f_0899302C(Cpu *c); void f_089930FC(Cpu *c); void f_0899311C(Cpu *c); void f_08997584(Cpu *c);
void f_08999338(Cpu *c); void f_08999408(Cpu *c); void f_08999428(Cpu *c);

/* (side): its score entry (+784): +8 from +352, the +2 + 1 slot's points raised by 0x09517E10
 * (capped at 9999999); 0x088394E8 gives a count of 0x088395BC (entry, slot) steps, each raising
 * +4 (at most 31); returns whether there were any. */
SFA_FUNC(088393E0, score_add_steps) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 24) = c->r[18];
    c->r[18] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(c->r[18] + 784);
    ARG(0) = *W(c->r[18] + 352);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = (uint32_t)S8(c->r[17] + 2) + 1;
    *W(c->r[17] + 8) = ARG(0);
    c->r[5] = c->r[17] + (c->r[16] << 2);
    c->r[6] = *W(c->r[5] + 12);
    ARG(0) = *W(0x09517A78u + 920);
    c->r[7] = 0x00990000;
    c->r[6] += ARG(0);
    *W(c->r[5] + 12) = c->r[6];
    ARG(0) = 0x0098967F;
    c->r[6] = ARG(0) < c->r[6];
    *W(c->r[29] + 28) = c->r[19];
    *W(c->r[29] + 32) = c->r[31];
    if (c->r[6] != 0) *W(c->r[5] + 12) = ARG(0);
    ARG(0) = c->r[18];
    c->r[5] = c->r[17]; c->r[31] = 0x08839450u; f_088394E8(c);
    c->r[18] = c->r[2];
    c->r[19] = 0;
    if (c->r[18] == 0) { c->r[2] = 0; goto done; }
    ARG(0) = (int32_t)c->r[19] < (int32_t)c->r[18];
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[17] + 4);
        for (;;) {
            ARG(0) += 1;
            *B(c->r[17] + 4) = (uint8_t)ARG(0);
            ARG(0) = *B(c->r[17] + 4);
            ARG(0) = (int32_t)ARG(0) < 32;
            int room = ARG(0) != 0;
            ARG(0) = c->r[17];
            if (!room) {
                ARG(0) = 0x1F;
                *B(c->r[17] + 4) = (uint8_t)ARG(0);
                break;
            }
            c->r[5] = c->r[16]; c->r[31] = 0x08839498u; f_088395BC(c);
            c->r[19] += 1;
            ARG(0) = (int32_t)c->r[19] < (int32_t)c->r[18];
            if (ARG(0) == 0) break;
            ARG(0) = *B(c->r[17] + 4);
        }
    }
    c->r[2] = 1;
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[19] = *W(c->r[29] + 28);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

/* (a, b): the two score entries (0x09358528/0x0935887C) reset by 0x088392E4 and hung on the sides'
 * +784; then with a's +18 clear the side's (by +53 bit 0) entry flagged when 0x08B01F59 is 0 or 1,
 * else (or with +18 set) 0x088325DC (a, b); a's step (+4) on and its timers cleared. */
SFA_FUNC(0883A5D0, score_entries_reset) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = ARG(0);
    *W(c->r[29] + 24) = c->r[18];
    c->r[18] = 0x09358410u;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 28) = c->r[19];
    c->r[19] = c->r[18] + 0x118;
    c->r[16] = c->r[5];
    *W(c->r[29] + 32) = c->r[31];
    ARG(0) = c->r[19]; c->r[31] = 0x0883A604u; f_088392E4(c);
    c->r[18] += 0x46C;
    ARG(0) = c->r[18]; c->r[31] = 0x0883A610u; f_088392E4(c);
    c->r[5] = 0x092E3EA0u;
    *W(c->r[5] + 784) = c->r[19];
    ARG(0) = 0x092E4338u;
    *W(ARG(0) + 784) = c->r[18];
    c->r[6] = (uint32_t)S8(c->r[17] + 53) & 1;
    ARG(0) = c->r[6] == 0 ? *W(ARG(0) + 784) : *W(c->r[5] + 784);
    c->r[5] = (uint32_t)S16(c->r[17] + 18);
    {
        int set = c->r[5] != 0;
        c->r[5] = 0x08B00000u;
        if (set) {
            ARG(0) = c->r[17];
            c->r[5] = c->r[16]; c->r[31] = 0x0883A6A4u; f_088325DC(c);
        } else {
            c->r[6] = *B(c->r[5] + 0x1F58 + 1);
            int some = c->r[6] != 0;
            c->r[5] = 1;
            if (!some || c->r[6] == c->r[5]) *B(ARG(0)) = (uint8_t)c->r[5];
            else {
                ARG(0) = c->r[17];
                c->r[5] = c->r[16]; c->r[31] = 0x0883A68Cu; f_088325DC(c);
            }
        }
    }
    ARG(0) = *H(c->r[17] + 4) + 1;
    *H(c->r[17] + 4) = (uint16_t)ARG(0);
    *H(c->r[17] + 22) = 0;
    *H(c->r[17] + 20) = 0;
    *H(c->r[17] + 18) = 0;
    *H(c->r[17] + 8) = 0;
    *H(c->r[17] + 6) = 0;
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[19] = *W(c->r[29] + 28);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

/* (obj): on its side's (by +53 bit 0) button 0x80 0x0887C4CC (0, 0x39, 0xC0) and: with 0x08B01F61
 * set 0x0883B510 and step 9; else by 0x09517DFC the three 0x08823338 (0x16, 4..2) slots and the step
 * (+8) on, or 0x08809BE4 (30), +6 on and +18 30. */
SFA_FUNC(0883AB6C, confirm_side_b510) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 53);
    c->r[5] = 0x08E70000u;
    c->r[6] = ARG(0) & 1;
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = 0x08E75BA0u;
    ARG(0) = (c->r[6] != 0 ? *W(ARG(0) + 12) : *W(ARG(0) + 56)) & 0xFFFF;
    ARG(0) &= 0x80;
    c->r[5] = 0x08B00000u;
    if (ARG(0) == 0) goto done;
    c->r[5] = (uint32_t)S8(0x08B01F60u + 1);
    ARG(0) = 0xFFFFFFFFu;
    {
        int none = c->r[5] == ARG(0);
        ARG(0) = 0x09510000u;
        if (!none) {
            ARG(0) = 0;
            c->r[5] = 0x39; c->r[6] = 0xC0; c->r[31] = 0x0883ABD8u; f_0887C4CC(c);
            c->r[31] = 0x0883ABE0u; f_0883B510(c);
            ARG(0) = 9;
            *H(c->r[16] + 8) = (uint16_t)ARG(0);
            *H(c->r[16] + 10) = 0;
            goto done;
        }
    }
    ARG(0) = (uint32_t)S8(0x09517A78u + 900);
    c->r[17] = 0x1E;
    if (ARG(0) == 0) {
        ARG(0) = 0;
        c->r[5] = 0x39; c->r[6] = 0xC0; c->r[31] = 0x0883AC10u; f_0887C4CC(c);
        for (uint32_t i = 0; i < 3; i++) {
            ARG(0) = 0x16;
            c->r[5] = 4 - i; c->r[31] = 0x0883AC1Cu + 12u * i; f_08823338(c);
        }
        ARG(0) = *H(c->r[16] + 8);
        *H(c->r[16] + 10) = 0;
        ARG(0) += 1;
        *H(c->r[16] + 8) = (uint16_t)ARG(0);
    } else {
        ARG(0) = 0x1E; c->r[31] = 0x0883AC50u; f_08809BE4(c);
        ARG(0) = 0;
        c->r[5] = 0x39; c->r[6] = 0xC0; c->r[31] = 0x0883AC60u; f_0887C4CC(c);
        ARG(0) = *H(c->r[16] + 6);
        *H(c->r[16] + 8) = 0;
        ARG(0) += 1;
        *H(c->r[16] + 6) = (uint16_t)ARG(0);
        *H(c->r[16] + 18) = (uint16_t)c->r[17];
    }
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* The 088FC158/089AF590 step (obj): unless the round is stopped or paused: first (+6 set) turned
 * round, +82 2, 0x088769D8 and by kind (+3) 0x0887684C (+346 + 0xE for 1, + 0xB for 4) or 0x088768F0; later the +82 count and at
 * its end reset to state 1/1/0/0/0 with x reversed and y stopped, then 0x088768F0; always
 * 0x08821424. */
static void turn_then_reset_e(Cpu *c, uint32_t base) {
    c->r[29] -= 0x20;
    c->r[5] = 0x092E1228u;
    c->r[6] = (uint32_t)S8(c->r[5] + 37);
    c->r[5] = (uint32_t)S8(c->r[5] + 78);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[6] | c->r[5];
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 6);
        if (ARG(0) == 0) {
            ARG(0) = *B(c->r[16] + 11);
            c->r[5] = 1;
            *B(c->r[16] + 6) = (uint8_t)c->r[5];
            ARG(0) ^= 1;
            c->r[5] = 2;
            *B(c->r[16] + 11) = (uint8_t)ARG(0);
            *H(c->r[16] + 82) = (uint16_t)c->r[5];
            ARG(0) = c->r[16]; c->r[31] = base + 0x5C; f_088769D8(c);
            ARG(0) = *B(c->r[16] + 3);
            c->r[5] = 1;
            int one = ARG(0) == c->r[5];
            c->r[5] = 4;
            if (one) {
                c->r[5] = (uint32_t)S8(c->r[16] + 346);
                ARG(0) = c->r[16];
                c->r[5] = (c->r[5] + 0xE) & 0xFFFF; c->r[31] = base + 0x80; f_0887684C(c);
            } else if (ARG(0) == c->r[5]) {
                c->r[5] = (uint32_t)S8(c->r[16] + 346);
                ARG(0) = c->r[16];
                c->r[5] = (c->r[5] + 0xB) & 0xFFFF; c->r[31] = base + 0xA4; f_0887684C(c);
            } else { ARG(0) = c->r[16]; c->r[31] = base + 0xB4; f_088768F0(c); }
        } else {
            ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
            c->r[5] = ARG(0) << 16;
            *H(c->r[16] + 82) = (uint16_t)ARG(0);
            ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
            int wait = ARG(0) != 0;
            ARG(0) = 1;
            if (!wait) {
                *B(c->r[16]) = (uint8_t)ARG(0);
                c->r[5] = *W(c->r[16] + 96);
                *B(c->r[16] + 4) = (uint8_t)ARG(0);
                *B(c->r[16] + 5) = 0;
                *B(c->r[16] + 6) = 0;
                *B(c->r[16] + 7) = 0;
                ARG(0) = 0 - c->r[5];
                *W(c->r[16] + 96) = ARG(0);
                *W(c->r[16] + 100) = 0;
            }
            ARG(0) = c->r[16]; c->r[31] = base + 0x100; f_088768F0(c);
        }
    }
    ARG(0) = c->r[16]; c->r[31] = base + 0x108; f_08821424(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

SFA_FUNC(088FC158, turn_then_reset_e1) { turn_then_reset_e(c, 0x088FC158u); }
SFA_FUNC(089AF590, turn_then_reset_e2) { turn_then_reset_e(c, 0x089AF590u); }

/* The 08902F3C/08950A04 bounce: f1, f2; when the +82 wait runs out it falls (y -4 .., or landing the
 * state (+7) on, 0x0887C614, at the floor and move +78 + 0x1E); while waiting the +820 frame
 * counter steps the +821 phase (0..7) adding +824 to +822 up to +826, then fnext. */
static void bounce_frames(Cpu *c, uint32_t base, void (*f1)(Cpu *), void (*f2)(Cpu *), void (*fnext)(Cpu *)) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); c->r[31] = base + 0x14; f1(c);
    ARG(0) = c->r[16]; c->r[31] = base + 0x1C; f2(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
    c->r[5] = ARG(0) << 16;
    *H(c->r[16] + 82) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
    {
        int wait = (int32_t)ARG(0) >= 0;
        c->r[5] = c->r[16] + 0x334;
        if (!wait) {
            ARG(0) = (uint32_t)S16(c->r[16] + 132);
            c->r[5] = (uint32_t)S16(c->r[16] + 22);
            ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
            int above = ARG(0) != 0;
            ARG(0) = 0xFFFC0000u;
            if (!above) {
                c->r[5] = *B(c->r[16] + 7);
                ARG(0) = c->r[16];
                c->r[5] += 1;
                *B(c->r[16] + 7) = (uint8_t)c->r[5]; c->r[31] = base + 0x70; f_0887C614(c);
                ARG(0) = (uint32_t)S16(c->r[16] + 132);
                c->r[5] = (uint32_t)S8(c->r[16] + 78);
                *H(c->r[16] + 22) = (uint16_t)ARG(0);
                c->r[5] += 0x1E;
                *H(c->r[16] + 20) = 0;
                c->r[5] &= 0xFFFF;
                ARG(0) = c->r[16]; c->r[31] = base + 0x90; f_088616EC(c);
                goto done;
            }
            c->r[5] = 0xFFFFA000u;
            *W(c->r[16] + 100) = ARG(0);
            *W(c->r[16] + 108) = c->r[5];
            c->r[5] = c->r[16] + 0x334;
        }
    }
    ARG(0) = *B(c->r[5]) - 1;
    *B(c->r[5]) = (uint8_t)ARG(0);
    ARG(0) &= 0xFF;
    if (ARG(0) != 0) goto done;
    ARG(0) = *B(c->r[5] + 1);
    c->r[6] = (uint32_t)S16(c->r[5] + 2);
    ARG(0) += 1;
    *B(c->r[5] + 1) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)S16(c->r[5] + 4);
    c->r[7] = *B(c->r[5] + 1);
    ARG(0) = c->r[6] + ARG(0);
    c->r[6] = c->r[7] & 7;
    *H(c->r[5] + 2) = (uint16_t)ARG(0);
    *B(c->r[5] + 1) = (uint8_t)c->r[6];
    c->r[6] = (uint32_t)S16(c->r[5] + 2);
    ARG(0) = (uint32_t)S16(c->r[5] + 6);
    c->r[6] = (int32_t)c->r[6] < (int32_t)ARG(0);
    if (c->r[6] == 0) *H(c->r[5] + 2) = (uint16_t)ARG(0);
    ARG(0) = c->r[16]; c->r[31] = base + 0x100; fnext(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

SFA_FUNC(08902F3C, bounce_frames_a) { bounce_frames(c, 0x08902F3Cu, f_089033D4, f_089049E4, f_08903360); }
SFA_FUNC(08950A04, bounce_frames_b) { bounce_frames(c, 0x08950A04u, f_08950EC4, f_089524C4, f_08950E50); }

/* (fighter): with +75 negative on 0x0886A6D4 (0x5E, 0x5F with +193 set) faced toward the 0x08821330
 * side (+373 set) or by +754 bit 0, then 0x08907EBC (or 0x08907EF8 with +193 set); failing that the
 * state (+7) on and move 0x1F; with +75 not negative 0x08861848. */
SFA_FUNC(08907D94, face_then_7ebc) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] >= 0) { ARG(0) = c->r[16]; c->r[31] = 0x08907DB4u; f_08861848(c); goto done; }
    c->r[5] = (uint32_t)S8(c->r[16] + 193);
    ARG(0) = c->r[5] != 0 ? 0x5F : 0x5E;
    c->r[5] = ARG(0);
    ARG(0) = c->r[16]; c->r[31] = 0x08907DD8u; f_0886A6D4(c);
    if (c->r[2] == 0) {
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 0x1F; c->r[31] = 0x08907DF8u; f_088616EC(c);
        goto done;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 373);
    if (ARG(0) != 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x08907E10u; f_08821330(c);
        ARG(0) = (uint32_t)S16(c->r[2] + 18) + 0xC0;
        c->r[5] = (uint32_t)S16(c->r[16] + 18);
        ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
        int behind = ARG(0) != 0;
        ARG(0) = 1;
        *B(c->r[16] + 11) = behind ? (uint8_t)ARG(0) : 0;
        ARG(0) = (uint32_t)S8(c->r[16] + 193);
        if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = 0x08907E48u; f_08907EBC(c); }
        else { ARG(0) = c->r[16]; c->r[31] = 0x08907E58u; f_08907EF8(c); }
        goto done;
    }
    ARG(0) = *H(c->r[16] + 754);
    c->r[5] = (uint32_t)S8(c->r[16] + 193);
    ARG(0) &= 1;
    if (c->r[5] == 0) {
        if (ARG(0) != 0) {
            ARG(0) = *B(c->r[16] + 11) ^ 1;
            *B(c->r[16] + 11) = (uint8_t)ARG(0);
        }
        ARG(0) = c->r[16]; c->r[31] = 0x08907E88u; f_08907EBC(c);
    } else {
        if (ARG(0) == 0) {
            ARG(0) = *B(c->r[16] + 11) ^ 1;
            *B(c->r[16] + 11) = (uint8_t)ARG(0);
        }
        ARG(0) = c->r[16]; c->r[31] = 0x08907EACu; f_08907EF8(c);
    }
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): unless the round is stopped: first (+6 clear) turned round, 0x088769D8, +82 2 and
 * 0x0887684C (+344); in step 1 the +82 count and at its end reset to state 1/1/0/1/0 with x
 * reversed and +100 from the 0x08A6454C table (by +346, or its +12 word with +347 set), then
 * 0x088768F0; always 0x08821424. */
SFA_FUNC(0891CB18, turn_then_reset_f) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 0x092E1228u;
    c->r[5] = (uint32_t)S8(ARG(0) + 37);
    *W(c->r[29] + 20) = c->r[31];
    if (c->r[5] != 0) goto tail;
    ARG(0) = (uint32_t)S8(ARG(0) + 78);
    if (ARG(0) != 0) goto tail;
    ARG(0) = *B(c->r[16] + 6);
    c->r[5] = 1;
    if (ARG(0) == 0) {
        c->r[5] = *B(c->r[16] + 11);
        ARG(0) += 1;
        *B(c->r[16] + 6) = (uint8_t)ARG(0);
        ARG(0) = c->r[5] ^ 1;
        *B(c->r[16] + 11) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; c->r[31] = 0x0891CB70u; f_088769D8(c);
        ARG(0) = 2;
        c->r[5] = c->r[16] + 0x52;
        *B(c->r[5]) = (uint8_t)ARG(0);
        c->r[5] = (uint32_t)S8(c->r[16] + 344) & 0xFFFF;
        ARG(0) = c->r[16]; c->r[31] = 0x0891CB94u; f_0887684C(c);
        goto tail;
    }
    {
        int other = ARG(0) != c->r[5];
        ARG(0) = c->r[16] + 0x52;
        if (other) goto tail;
    }
    c->r[5] = (uint32_t)S8(ARG(0)) - 1;
    c->r[6] = c->r[5] << 24;
    *B(ARG(0)) = (uint8_t)c->r[5];
    ARG(0) = (uint32_t)((int32_t)c->r[6] >> 24);
    {
        int wait = (int32_t)ARG(0) >= 0;
        ARG(0) = 1;
        if (!wait) {
            *B(c->r[16]) = (uint8_t)ARG(0);
            c->r[5] = *W(c->r[16] + 96);
            *B(c->r[16] + 4) = (uint8_t)ARG(0);
            *B(c->r[16] + 5) = 0;
            *B(c->r[16] + 6) = (uint8_t)ARG(0);
            *B(c->r[16] + 7) = 0;
            ARG(0) = 0 - c->r[5];
            c->r[5] = (uint32_t)S8(c->r[16] + 347);
            *W(c->r[16] + 96) = ARG(0);
            ARG(0) = 0x08A6454Cu;
            if (c->r[5] == 0) {
                c->r[5] = (uint32_t)S8(c->r[16] + 346) << 2;
                ARG(0) = *W(c->r[5] + ARG(0));
            } else ARG(0) = *W(ARG(0) + 12);
            *W(c->r[16] + 100) = ARG(0);
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0891CC18u; f_088768F0(c);
tail:
    ARG(0) = c->r[16]; c->r[31] = 0x0891CC20u; f_08821424(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): with +75 negative the state (+7) on, +820 from the 0x08A7E84A table by +194, x
 * speed slowed (moving: 3.5 the same way, else 1.5 away from its facing) and move +194 * 2 + 0x26;
 * else on 0x089524C4 negative at or below its floor state 9, turned round, grounded, 0x0887C614
 * and move 0x2C; then 0x08861848. */
SFA_FUNC(08950B78, slow_or_land_turn) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[5] + 0x08A7E84Au;
        ARG(0) = (uint32_t)S8(ARG(0));
        c->r[5] = c->r[16] + 0x334;
        *B(c->r[5]) = (uint8_t)ARG(0);
        ARG(0) = *W(c->r[16] + 96);
        c->r[5] = 0x38000;
        if (ARG(0) != 0) {
            if ((int32_t)ARG(0) <= 0) c->r[5] = 0 - c->r[5];
        } else {
            ARG(0) = *B(c->r[16] + 11);
            c->r[5] = 0x18000;
            if (ARG(0) == 0) c->r[5] = 0 - c->r[5];
        }
        ARG(0) = (uint32_t)S8(c->r[16] + 194);
        *W(c->r[16] + 96) = c->r[5];
        ARG(0) <<= 1;
        c->r[5] = ARG(0) + 0x26;
        *W(c->r[16] + 104) = 0;
        c->r[5] &= 0xFFFF;
        ARG(0) = c->r[16]; c->r[31] = 0x08950C0Cu; f_088616EC(c);
        goto done;
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08950C1Cu; f_089524C4(c);
    if ((int32_t)c->r[2] < 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
        if (c->r[5] == 0) {
            c->r[5] = *B(c->r[16] + 11);
            c->r[6] = 9;
            *B(c->r[16] + 7) = (uint8_t)c->r[6];
            c->r[5] ^= 1;
            *B(c->r[16] + 11) = (uint8_t)c->r[5];
            c->r[5] = 0;
            *H(c->r[16] + 22) = (uint16_t)ARG(0);
            *B(c->r[16] + 73) = 0;
            ARG(0) = 0;
            *H(c->r[16] + 20) = 0;
            ARG(0) = c->r[16]; c->r[31] = 0x08950C68u; f_0887C614(c);
            ARG(0) = c->r[16];
            c->r[5] = 0x2C; c->r[31] = 0x08950C74u; f_088616EC(c);
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08950C7Cu; f_08861848(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): state 0: on, +262/+502 set, 0x0886CA2C (7), 0x08837098, speeds from the 0x08A83158
 * pair by +194 and move +194 + 2; state 1: once +77 is taken the state on, then 0x08861848; state 2:
 * with +75 negative 0x0886A530 and 0x0886469C, else (+262 cleared on +77) 0x08956840 unless rising,
 * 0x0886DB2C and 0x08861848. */
SFA_FUNC(08954770, dash_steps) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = 1;
    if (ARG(0) == 0) {
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 262) = (uint8_t)c->r[17];
        ARG(0) = c->r[16];
        c->r[5] = 7; c->r[31] = 0x089547A8u; f_0886CA2C(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089547B0u; f_08837098(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 194);
        c->r[5] = ARG(0) << 3;
        c->r[6] = 0x08A83158u;
        *B(c->r[16] + 502) = (uint8_t)c->r[17];
        c->r[5] += c->r[6];
        c->r[6] = *W(c->r[5]);
        ARG(0) += 2;
        *W(c->r[16] + 96) = c->r[6];
        c->r[6] = *W(c->r[5] + 4);
        c->r[5] = ARG(0) & 0xFFFF;
        *W(c->r[16] + 104) = c->r[6];
        ARG(0) = c->r[16]; c->r[31] = 0x089547ECu; f_088616EC(c);
        goto done;
    }
    {
        int one = ARG(0) == c->r[17];
        c->r[5] = 2;
        if (one) {
            c->r[5] = (uint32_t)S8(c->r[16] + 77);
            ARG(0) += 1;
            if (c->r[5] != 0) {
                *B(c->r[16] + 77) = 0;
                *B(c->r[16] + 7) = (uint8_t)ARG(0);
            }
            ARG(0) = c->r[16]; c->r[31] = 0x08954818u; f_08861848(c);
            goto done;
        }
    }
    if (ARG(0) != c->r[5]) goto done;
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x0895483Cu; f_0886A530(c);
        ARG(0) = c->r[16]; c->r[31] = 0x08954844u; f_0886469C(c);
        goto done;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        *B(c->r[16] + 262) = 0;
        *B(c->r[16] + 77) = 0;
    }
    ARG(0) = *W(c->r[16] + 96);
    if ((int32_t)ARG(0) >= 0) { ARG(0) = c->r[16]; c->r[31] = 0x08954870u; f_08956840(c); }
    ARG(0) = c->r[16]; c->r[31] = 0x08954878u; f_0886DB2C(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08954880u; f_08861848(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): +543 2, 0x08861848; unless +77 is negative the state (+7) on, +237 cleared, +573 from
 * the 0x08A84320 table (by 0x0886E294, or +194 with +81 clear), +108 0x40, x 8 .., y step -0xA000,
 * +83 12 and move 0x2B (or 0x28 when 0x08959E34 is clear, or +236 is not 11 for +386 negative)
 * + +194. */
SFA_FUNC(08959B88, knock_back_pick) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 2;
    *B(c->r[16] + 543) = (uint8_t)ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x08959BACu; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if ((int32_t)ARG(0) < 0) goto done;
    ARG(0) = *B(c->r[16] + 7);
    *B(c->r[16] + 237) = 0;
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = c->r[16]; c->r[31] = 0x08959BD0u; f_0886E294(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 81);
    ARG(0) = c->r[2];
    if (c->r[5] == 0) ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[5] = 0x08A84320u;
    ARG(0) += c->r[5];
    ARG(0) = (uint32_t)S8(ARG(0));
    c->r[5] = 0x40;
    *B(c->r[16] + 573) = (uint8_t)ARG(0);
    ARG(0) = c->r[16] + 0x6C;
    *H(ARG(0)) = (uint16_t)c->r[5];
    ARG(0) = 0x80000;
    *W(c->r[16] + 96) = ARG(0);
    ARG(0) = 0xFFFF6000u;
    *W(c->r[16] + 104) = ARG(0);
    ARG(0) = c->r[16] + 0x52 + 1;
    c->r[5] = 0xC;
    *B(ARG(0)) = (uint8_t)c->r[5];
    ARG(0) = (uint32_t)S8(c->r[16] + 386);
    c->r[17] = 0x2B;
    if ((int32_t)ARG(0) >= 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x08959C38u; f_08959E34(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 194);
        if (c->r[2] == 0) c->r[17] = 0x28;
    } else {
        c->r[5] = (uint32_t)S8(c->r[16] + 236);
        c->r[6] = 0xB;
        ARG(0) = (uint32_t)S8(c->r[16] + 194);
        if (c->r[5] != c->r[6]) c->r[17] = 0x28;
    }
    c->r[5] = (c->r[17] + ARG(0)) & 0xFFFF;
    ARG(0) = c->r[16]; c->r[31] = 0x08959C74u; f_088616EC(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj): with +77 set 0x0886E3CC (9, 16) for both, it is cleared and 0x0886B68C (0x5E, or 0x59 the
 * first time with +80 clear; +820 0xFF): set gives 0x0896A1A0; then 0x0886B880 and with +820 set
 * 0x0896A1A0 when the owner's +698 is clear or 0x0886B954 is set; otherwise 0x0896A3C4. */
SFA_FUNC(0896A078, hit_or_a1a0) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(ARG(0) + 92);
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = c->r[16];
        c->r[5] = 9; c->r[6] = 0x10; c->r[31] = 0x0896A0A8u; f_0886E3CC(c);
        ARG(0) = c->r[17];
        c->r[5] = 9; c->r[6] = 0x10; c->r[31] = 0x0896A0B8u; f_0886E3CC(c);
        *B(c->r[16] + 77) = 0;
        c->r[5] = (uint32_t)S8(c->r[16] + 80);
        ARG(0) = 0x5E;
        if (c->r[5] != 0) {
            c->r[5] = 0xFF;
            *W(c->r[16] + 820) = c->r[5];
            c->r[5] = ARG(0);
        } else {
            c->r[5] = *W(c->r[16] + 820);
            int again = c->r[5] != 0;
            c->r[5] = ARG(0);
            if (!again) {
                c->r[5] = 0xFF;
                ARG(0) = 0x59;
                *W(c->r[16] + 820) = c->r[5];
                c->r[5] = ARG(0);
            }
        }
        ARG(0) = c->r[16]; c->r[31] = 0x0896A0F8u; f_0886B68C(c);
        if (c->r[2] != 0) { ARG(0) = c->r[16]; c->r[31] = 0x0896A170u; f_0896A1A0(c); goto done; }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0896A108u; f_0886B880(c);
    ARG(0) = *W(c->r[16] + 820);
    if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = 0x0896A154u; f_0896A3C4(c); goto done; }
    ARG(0) = (uint32_t)S8(c->r[17] + 698);
    if (ARG(0) != 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x0896A128u; f_0886B954(c);
        if (c->r[2] == 0) { ARG(0) = c->r[16]; c->r[31] = 0x0896A18Cu; f_0896A3C4(c); goto done; }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0896A138u; f_0896A1A0(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* The 08990C6C/089971C4 grab: f1 on +77; with +75 negative 0x0886469C; with +123 1, f2 and
 * 0x0886A66C (0x6D) the grab starts (its partner +600 put in state 1/0/8/8 with +236 14,
 * +552/+194 2, both cleared at +196..+199), f3 (0x500), move 0x63, 0x0886DDCC and f4; otherwise
 * +123 cleared; then 0x08861848. */
static void grab_start(Cpu *c, uint32_t base, void (*f1)(Cpu *), void (*f2)(Cpu *), void (*f3)(Cpu *),
                       void (*f4)(Cpu *)) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(ARG(0) + 600);
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) { ARG(0) = c->r[16]; c->r[31] = base + 0x28; f1(c); }
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) { ARG(0) = c->r[16]; c->r[31] = base + 0x3C; f_0886469C(c); goto done; }
    ARG(0) = (uint32_t)S8(c->r[16] + 123);
    c->r[5] = 1;
    if (ARG(0) != c->r[5]) { ARG(0) = c->r[16]; c->r[31] = base + 0x58; f_08861848(c); goto done; }
    ARG(0) = c->r[16]; c->r[31] = base + 0x68; f2(c);
    {
        int ok = c->r[2] != 0;
        ARG(0) = c->r[16];
        if (ok) {
            c->r[5] = 0x6D; c->r[31] = base + 0x78; f_0886A66C(c);
            ok = c->r[2] != 0;
        }
        if (!ok) {
            *B(c->r[16] + 123) = 0;
            ARG(0) = c->r[16]; c->r[31] = base + 0x8C; f_08861848(c);
            goto done;
        }
    }
    ARG(0) = *B(c->r[16] + 7);
    *B(c->r[16] + 199) = 0;
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 198) = 0;
    *B(c->r[16] + 197) = 0;
    *B(c->r[16] + 196) = 0;
    ARG(0) = 1;
    *B(c->r[17] + 4) = (uint8_t)ARG(0);
    ARG(0) = 8;
    *B(c->r[17] + 5) = 0;
    *B(c->r[17] + 6) = (uint8_t)ARG(0);
    c->r[5] = 0xE;
    *B(c->r[17] + 7) = (uint8_t)ARG(0);
    ARG(0) = 2;
    *B(c->r[17] + 236) = (uint8_t)c->r[5];
    *B(c->r[17] + 552) = (uint8_t)ARG(0);
    *B(c->r[17] + 194) = (uint8_t)ARG(0);
    *B(c->r[17] + 199) = 0;
    *B(c->r[17] + 198) = 0;
    *B(c->r[17] + 197) = 0;
    *B(c->r[17] + 196) = 0;
    ARG(0) = c->r[16];
    c->r[5] = 0x500; c->r[31] = base + 0xF4; f3(c);
    ARG(0) = c->r[16];
    c->r[5] = 0x63; c->r[31] = base + 0x100; f_088616EC(c);
    ARG(0) = c->r[16]; c->r[31] = base + 0x108; f_0886DDCC(c);
    ARG(0) = c->r[16]; c->r[31] = base + 0x110; f4(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

SFA_FUNC(08990C6C, grab_start_a) { grab_start(c, 0x08990C6Cu, f_089930FC, f_0899311C, f_0899302C, f_0899102C); }
SFA_FUNC(089971C4, grab_start_b) { grab_start(c, 0x089971C4u, f_08999408, f_08999428, f_08999338, f_08997584); }

/* (obj): unless the round is stopped or paused: first (+6 set) turned round, +82 2, 0x088769D8 and
 * 0x0887684C with the 0x08AA2D0C move by +346 (or 0x088768F0 for none); later the +82 count and at
 * its end reset to state 1/1/0/0/0 with x reversed and +100 from the 0x08AA2878 table by +346, then
 * 0x088768F0; always 0x08821424. */
SFA_FUNC(089AF6A8, turn_then_reset_g) {
    c->r[29] -= 0x20;
    c->r[5] = 0x092E1228u;
    c->r[6] = (uint32_t)S8(c->r[5] + 37);
    c->r[5] = (uint32_t)S8(c->r[5] + 78);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[6] | c->r[5];
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 6);
        if (ARG(0) == 0) {
            ARG(0) = *B(c->r[16] + 11);
            c->r[5] = 1;
            *B(c->r[16] + 6) = (uint8_t)c->r[5];
            ARG(0) ^= 1;
            c->r[5] = 2;
            *B(c->r[16] + 11) = (uint8_t)ARG(0);
            *H(c->r[16] + 82) = (uint16_t)c->r[5];
            ARG(0) = c->r[16]; c->r[31] = 0x089AF704u; f_088769D8(c);
            ARG(0) = (uint32_t)S8(c->r[16] + 346);
            c->r[5] = 0x08AA2D0Cu;
            ARG(0) += c->r[5];
            ARG(0) = (uint32_t)S8(ARG(0));
            c->r[5] = ARG(0) & 0xFFFF;
            if (ARG(0) != 0) { ARG(0) = c->r[16]; c->r[31] = 0x089AF728u; f_0887684C(c); }
            else { ARG(0) = c->r[16]; c->r[31] = 0x089AF738u; f_088768F0(c); }
        } else {
            ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
            c->r[5] = ARG(0) << 16;
            *H(c->r[16] + 82) = (uint16_t)ARG(0);
            ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
            int wait = ARG(0) != 0;
            ARG(0) = 1;
            if (!wait) {
                *B(c->r[16]) = (uint8_t)ARG(0);
                c->r[5] = *W(c->r[16] + 96);
                *B(c->r[16] + 4) = (uint8_t)ARG(0);
                *B(c->r[16] + 5) = 0;
                *B(c->r[16] + 6) = 0;
                ARG(0) = (uint32_t)S8(c->r[16] + 346);
                *B(c->r[16] + 7) = 0;
                c->r[5] = 0 - c->r[5];
                *W(c->r[16] + 96) = c->r[5];
                c->r[5] = 0x08AA2878u;
                ARG(0) = (ARG(0) << 2) + c->r[5];
                ARG(0) = *W(ARG(0));
                *W(c->r[16] + 100) = ARG(0);
            }
            ARG(0) = c->r[16]; c->r[31] = 0x089AF79Cu; f_088768F0(c);
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089AF7A4u; f_08821424(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): with +77 set it is cleared and, while its owner stands (+112 positive) and +832 is clear,
 * 0x088D2ED8 (0x24 the first time, +828 on, else 0x25); otherwise the state (+7) on and move 1;
 * then 0x0886B880 and with +828 set +832 set on 0x0886B954 (or with the owner's +698 clear the state
 * on and move 1); always 0x088D3EC0 unless moved. */
SFA_FUNC(089C9D6C, hold_count_2ed8) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(ARG(0) + 92);
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        *B(c->r[16] + 77) = 0;
        ARG(0) = (uint32_t)S16(c->r[17] + 112);
        int move = (int32_t)ARG(0) <= 0;
        if (!move) {
            ARG(0) = *W(c->r[16] + 832);
            move = ARG(0) != 0;
        }
        if (move) {
            c->r[5] = *B(c->r[16] + 7);
            ARG(0) = c->r[16];
            c->r[5] += 1;
            *B(c->r[16] + 7) = (uint8_t)c->r[5];
            c->r[5] = 1; c->r[31] = 0x089C9DE4u; f_088616EC(c);
            goto done;
        }
        ARG(0) = *W(c->r[16] + 828);
        int again = ARG(0) != 0;
        ARG(0) += 1;
        if (!again) {
            *W(c->r[16] + 828) = ARG(0);
            ARG(0) = c->r[16];
            c->r[5] = 0x24; c->r[31] = 0x089C9DC8u; f_088D2ED8(c);
        } else {
            ARG(0) = c->r[16];
            c->r[5] = 0x25; c->r[31] = 0x089C9E08u; f_088D2ED8(c);
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089C9E10u; f_0886B880(c);
    ARG(0) = *W(c->r[16] + 828);
    if (ARG(0) != 0) {
        ARG(0) = (uint32_t)S8(c->r[17] + 698);
        c->r[18] = 1;
        if (ARG(0) == 0) {
            c->r[5] = *B(c->r[16] + 7);
            ARG(0) = c->r[16];
            c->r[5] += 1;
            *B(c->r[16] + 7) = (uint8_t)c->r[5];
            c->r[5] = 1; c->r[31] = 0x089C9E78u; f_088616EC(c);
            goto done;
        }
        ARG(0) = c->r[16];
        c->r[5] = c->r[17]; c->r[31] = 0x089C9E34u; f_0886B954(c);
        if (c->r[2] == c->r[18]) *W(c->r[16] + 832) = c->r[18];
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089C9E48u; f_088D3EC0(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}
