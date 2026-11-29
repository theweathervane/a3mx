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
void f_0880A6CC(Cpu *c); void f_0880B6CC(Cpu *c); void f_08813770(Cpu *c); void f_08814320(Cpu *c);
void f_08814ED8(Cpu *c); void f_08821044(Cpu *c); void f_088215C4(Cpu *c); void f_088219B0(Cpu *c);
void f_08821F9C(Cpu *c); void f_08822934(Cpu *c); void f_08823304(Cpu *c); void f_08828C40(Cpu *c);
void f_0882C6FC(Cpu *c); void f_0882C7A8(Cpu *c); void f_0882C81C(Cpu *c); void f_0882E0D0(Cpu *c);
void f_08837690(Cpu *c); void f_0886163C(Cpu *c); void f_088616EC(Cpu *c); void f_08861848(Cpu *c);
void f_0886B68C(Cpu *c); void f_0886E3CC(Cpu *c); void f_0887C4CC(Cpu *c); void f_0887E3E0(Cpu *c);
void f_08887AFC(Cpu *c); void f_08891DF0(Cpu *c); void f_08892A58(Cpu *c); void f_088969BC(Cpu *c);
void f_088D3A30(Cpu *c); void f_08956840(Cpu *c); void f_08956880(Cpu *c); void f_089CF024(Cpu *c);
void f_089E11C8(Cpu *c);

/* (fighter): as 0x0890B204 with 0x08956880/0x08956840, the 0x08A82F54 pair and the 0x08A831C8
 * moves. */
SFA_FUNC(08954E40, land_dust_shake_b) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[19];
    *W(c->r[29] + 32) = c->r[31];
    c->r[16] = ARG(0); c->r[31] = 0x08954E60u; f_08956880(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (ARG(0) != 0) { ARG(0) = c->r[16]; c->r[31] = 0x08954E7Cu; f_08956840(c); goto done; }
    c->r[5] = *B(c->r[16] + 7);
    ARG(0) = c->r[16];
    c->r[5] += 1;
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    c->r[5] = 0x60; c->r[6] = 0x24; c->r[31] = 0x08954E9Cu; f_0887E3E0(c);
    ARG(0) = c->r[16];
    c->r[5] = 0x80; c->r[6] = 0x10; c->r[31] = 0x08954EACu; f_0887E3E0(c);
    ARG(0) = c->r[16];
    c->r[5] = 0x40; c->r[6] = 0x10; c->r[31] = 0x08954EBCu; f_0887E3E0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[5] = 0x08A80000u;
    c->r[17] = 0x08A82F54u;
    ARG(0) += c->r[17];
    c->r[5] = *B(ARG(0));
    ARG(0) = c->r[16];
    c->r[6] = 0x10; c->r[31] = 0x08954EDCu; f_0886E3CC(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[5] = *W(c->r[16] + 92);
    ARG(0) += c->r[17];
    c->r[6] = *B(ARG(0) + 1);
    ARG(0) = c->r[5];
    c->r[5] = c->r[6];
    c->r[6] = 0x10; c->r[31] = 0x08954EFCu; f_0886E3CC(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    *B(c->r[16] + 73) = 0;
    c->r[19] = 0x092E1228u;
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    c->r[5] = 0x1C;
    *B(c->r[19] + 35) = (uint8_t)c->r[5];
    c->r[6] = (uint32_t)S8(c->r[16] + 194);
    c->r[18] = 2;
    c->r[17] = c->r[16] + 0x334;
    ARG(0) = 0x08A831C8u;
    if (c->r[6] == c->r[18]) c->r[5] = 0xC;
    *B(c->r[17] + 2) = (uint8_t)c->r[5];
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    c->r[5] += c->r[5];
    ARG(0) = c->r[5] + ARG(0);
    ARG(0) = *H(ARG(0));
    c->r[5] = ARG(0);
    ARG(0) = c->r[16]; c->r[31] = 0x08954F6Cu; f_0886B68C(c);
    {
        int no = c->r[2] == 0;
        ARG(0) = c->r[16];
        if (!no) {
            ARG(0) = (uint32_t)S8(c->r[16] + 194);
            int two = ARG(0) == c->r[18];
            ARG(0) = c->r[16];
            if (!two) {
                ARG(0) = 0x30;
                *B(c->r[17] + 2) = (uint8_t)ARG(0);
                ARG(0) = 0x20;
                *B(c->r[19] + 35) = (uint8_t)ARG(0);
                ARG(0) = c->r[16];
            }
        }
    }
    c->r[5] = 0xC; c->r[31] = 0x08954F9Cu; f_088616EC(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[19] = *W(c->r[29] + 28);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

/* (obj): 0x08861848; +76 1 or 2 0x088D3A30 (-0x3E, 0x48 / -0x2E, 0x50) and cleared; the +77 step
 * (bit 7 turns round): 1 x 3, 2 a hop (y 8 falling 0x10000, raised 9, step 3), 3 moved x 6 with
 * its speeds, 4 x -4; x by facing; with +75 negative 0x0886163C (0x36) and the state (+7) on. */
SFA_FUNC(089BF4E0, step_moves_d3a30) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = 0; c->r[31] = 0x089BF4FCu; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 76);
    c->r[5] = 1;
    if (ARG(0) != 0) {
        int one = ARG(0) == c->r[5];
        c->r[5] = 2;
        if (one) {
            ARG(0) = c->r[16];
            c->r[5] = 0xFFFFFFC2u; c->r[6] = 0x48; c->r[31] = 0x089BF520u; f_088D3A30(c);
        } else {
            int two = ARG(0) == c->r[5];
            ARG(0) = c->r[16];
            if (two) { c->r[5] = 0xFFFFFFD2u; c->r[6] = 0x50; c->r[31] = 0x089BF540u; f_088D3A30(c); }
        }
        *B(c->r[16] + 76) = 0;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    c->r[5] = ARG(0) & 0x80;
    if (ARG(0) == 0) goto tail;
    if (c->r[5] != 0) {
        c->r[5] = *B(c->r[16] + 11) ^ 1;
        c->r[6] = ARG(0) & 0xF;
        *B(c->r[16] + 11) = (uint8_t)c->r[5];
        *B(c->r[16] + 77) = (uint8_t)c->r[6];
        ARG(0) &= 0xF;
    }
    c->r[5] = (int32_t)ARG(0) < 3;
    if (ARG(0) == 0) goto tail;
    if (c->r[5] != 0) {
        c->r[5] = (int32_t)ARG(0) < 4;
        int le0 = (int32_t)ARG(0) <= 0;
        ARG(0) = (int32_t)ARG(0) < 2;
        if (!le0) {
            int two = ARG(0) == 0;
            ARG(0) = 3;
            if (two) {
                c->r[5] = *W(c->r[16] + 20);
                *B(c->r[16] + 77) = (uint8_t)ARG(0);
                ARG(0) = 0xFFFF0000u;
                *W(c->r[16] + 108) = ARG(0);
                ARG(0) = c->r[5] + 0x90000;
                *W(c->r[16] + 20) = ARG(0);
                ARG(0) = 0x80000;
                *W(c->r[16] + 100) = ARG(0);
            } else c->r[17] = 3;
        }
        ARG(0) = *B(c->r[16] + 11);
    } else {
        c->r[5] = (int32_t)ARG(0) < 4;
        int three = c->r[5] != 0;
        ARG(0) = (int32_t)ARG(0) < 5;
        if (three) {
            ARG(0) = *W(c->r[16] + 20);
            c->r[5] = *W(c->r[16] + 100);
            c->r[6] = *W(c->r[16] + 108);
            ARG(0) += c->r[5];
            *W(c->r[16] + 20) = ARG(0);
            ARG(0) = c->r[5] + c->r[6];
            c->r[17] = 6;
            *W(c->r[16] + 100) = ARG(0);
            ARG(0) = *B(c->r[16] + 11);
        } else if (ARG(0) != 0) {
            c->r[17] = 0xFFFFFFFCu;
            ARG(0) = *B(c->r[16] + 11);
        } else ARG(0) = *B(c->r[16] + 11);
    }
    {
        int face = ARG(0) != 0;
        ARG(0) = 0 - c->r[17];
        if (!face) c->r[17] = (uint32_t)((int32_t)(ARG(0) << 16) >> 16);
    }
    ARG(0) = (uint32_t)S16(c->r[16] + 18) + c->r[17];
    *H(c->r[16] + 18) = (uint16_t)ARG(0);
tail:
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    {
        int pos = (int32_t)ARG(0) >= 0;
        ARG(0) = c->r[16];
        if (!pos) {
            c->r[5] = 0x36; c->r[31] = 0x089BF634u; f_0886163C(c);
            ARG(0) = *B(c->r[16] + 7) + 1;
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
        }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj, ref): step 0 once ref's +2 reaches +120 on; 1 moving on x until within 48 of +112 (then on
 * with +78 1); 2 x speed stepping, 0x089CF024 and on once +78 clears; 3 once ref's +2 reaches +80
 * stopped and on; later 0x08821044 and with +78 bit 1 the +4 step on; 0x088219B0 each frame and
 * 0x088215C4 always. */
SFA_FUNC(089CE0A8, approach_steps) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 5);
    *W(c->r[29] + 20) = c->r[31];
    c->r[6] = 1;
    if (ARG(0) == 0) {
        c->r[6] = *B(c->r[16] + 120) & 0xFF;
        c->r[5] = (uint32_t)S16(c->r[5] + 2);
        c->r[6] = (uint32_t)((int32_t)(c->r[6] << 16) >> 16);
        c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
        ARG(0) += 1;
        if (c->r[5] == 0) *B(c->r[16] + 5) = (uint8_t)ARG(0);
        goto tail;
    }
    if (ARG(0) == c->r[6]) {
        c->r[5] = *W(c->r[16] + 16);
        c->r[7] = *W(c->r[16] + 96);
        c->r[8] = (uint32_t)S16(c->r[16] + 112);
        c->r[5] += c->r[7];
        *W(c->r[16] + 16) = c->r[5];
        c->r[5] = (uint32_t)S16(c->r[16] + 18);
        c->r[5] = (uint32_t)((int32_t)((c->r[8] - c->r[5]) << 16) >> 16);
        if ((int32_t)c->r[5] < 0) c->r[5] = (uint32_t)((int32_t)((0 - c->r[5]) << 16) >> 16);
        c->r[5] = (int32_t)c->r[5] < 49;
        ARG(0) += 1;
        if (c->r[5] != 0) {
            *B(c->r[16] + 5) = (uint8_t)ARG(0);
            *B(c->r[16] + 78) = (uint8_t)c->r[6];
        }
        ARG(0) = c->r[16]; c->r[31] = 0x089CE148u; f_088219B0(c);
        goto tail;
    }
    c->r[6] = 2;
    {
        int other = ARG(0) != c->r[6];
        c->r[6] = 3;
        if (!other) {
            ARG(0) = *W(c->r[16] + 16);
            c->r[5] = *W(c->r[16] + 96);
            c->r[6] = *W(c->r[16] + 104);
            ARG(0) += c->r[5];
            *W(c->r[16] + 16) = ARG(0);
            ARG(0) = c->r[5] + c->r[6];
            *W(c->r[16] + 96) = ARG(0);
            ARG(0) = c->r[16]; c->r[31] = 0x089CE17Cu; f_089CF024(c);
            ARG(0) = (uint32_t)S8(c->r[16] + 78);
            if (ARG(0) == 0) {
                ARG(0) = *B(c->r[16] + 5) + 1;
                *B(c->r[16] + 5) = (uint8_t)ARG(0);
            }
            ARG(0) = c->r[16]; c->r[31] = 0x089CE19Cu; f_088219B0(c);
            goto tail;
        }
    }
    if (ARG(0) == c->r[6]) {
        c->r[6] = (uint32_t)S8(c->r[16] + 80);
        c->r[5] = (uint32_t)S16(c->r[5] + 2);
        c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
        ARG(0) += 1;
        if (c->r[5] == 0) {
            *B(c->r[16] + 5) = (uint8_t)ARG(0);
            *W(c->r[16] + 104) = 0;
            *W(c->r[16] + 96) = 0;
        }
        ARG(0) = c->r[16]; c->r[31] = 0x089CE1DCu; f_088219B0(c);
        goto tail;
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089CE1ECu; f_08821044(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 78) & 2;
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 4) + 1;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
        goto tail;
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089CE214u; f_088219B0(c);
tail:
    ARG(0) = c->r[16]; c->r[31] = 0x089CE21Cu; f_088215C4(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* The 0882C89C side reset: 0x0882C7A8 (a, b), 0x08821F9C, 0x0882C6FC, 0x0882C81C and the four
 * sides' +420/+422 cleared. */
static void round_sides_reset(Cpu *c, uint32_t ra) {
    ARG(0) = c->r[17];
    c->r[5] = c->r[16]; c->r[31] = ra; f_0882C7A8(c);
    c->r[31] = ra + 8; f_08821F9C(c);
    ARG(0) = c->r[17];
    c->r[5] = c->r[16]; c->r[31] = ra + 0x14; f_0882C6FC(c);
    ARG(0) = c->r[17];
    c->r[5] = c->r[16]; c->r[31] = ra + 0x20; f_0882C81C(c);
    static const uint32_t sides[4] = { 0x092E3EA0u, 0x092E4338u, 0x092E47D0u, 0x092E4C68u };
    for (int i = 0; i < 4; i++) {
        ARG(0) = sides[i];
        *H(ARG(0) + 420) = 0;
        *H(ARG(0) + 422) = 0;
    }
}

/* (a, b): 0x0882E0D0, 0x08813770, 0x08814320; by a's +22: 0 or 1 the round reset with +2 2 or 1;
 * 2 +0/+2 cleared, 0x0882C7A8, 0x08814ED8, 0x089E11C8 (0x092DF980, 0x092D9E20 word, 0x200),
 * 0x088969BC (0x68D, 0, 4) and 0x08828C40; always 0x08822934 and 0x08823304. */
SFA_FUNC(0882C89C, round_reset_steps) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = c->r[5];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = ARG(0); c->r[31] = 0x0882C8B8u; f_0882E0D0(c);
    c->r[31] = 0x0882C8C0u; f_08813770(c);
    c->r[31] = 0x0882C8C8u; f_08814320(c);
    ARG(0) = (uint32_t)S16(c->r[17] + 22);
    c->r[5] = (int32_t)ARG(0) < 2;
    if ((int32_t)ARG(0) > 0) {
        int one = c->r[5] != 0;
        ARG(0) = (int32_t)ARG(0) < 3;
        if (one) {
            ARG(0) = 1;
            *H(c->r[17] + 2) = (uint16_t)ARG(0);
            round_sides_reset(c, 0x0882C97Cu);
        } else if (ARG(0) != 0) {
            *H(c->r[17]) = 0;
            *H(c->r[17] + 2) = 0;
            ARG(0) = c->r[17];
            c->r[5] = c->r[16]; c->r[31] = 0x0882C9F0u; f_0882C7A8(c);
            c->r[31] = 0x0882C9F8u; f_08814ED8(c);
            ARG(0) = 0x092D9E00u;
            c->r[5] = *W(ARG(0) + 32);
            c->r[6] = 0x200;
            ARG(0) = 0x092DF980u; c->r[31] = 0x0882CA14u; f_089E11C8(c);
            ARG(0) = 0x68D;
            c->r[5] = 0;
            c->r[6] = 4; c->r[31] = 0x0882CA24u; f_088969BC(c);
            ARG(0) = c->r[17];
            c->r[5] = c->r[16]; c->r[31] = 0x0882CA30u; f_08828C40(c);
        }
    } else {
        int neg = (int32_t)ARG(0) < 0;
        ARG(0) = 2;
        if (!neg) {
            *H(c->r[17] + 2) = (uint16_t)ARG(0);
            round_sides_reset(c, 0x0882C8ECu);
        }
    }
    c->r[31] = 0x0882CA38u; f_08822934(c);
    c->r[31] = 0x0882CA40u; f_08823304(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (a): the frame (0x0880A6CC); for the side by a's +53 (1 0x092E3EA0, 2 0x092E4338): with +340
 * clear 0x08892A58 steps it on, else 0x08891DF0; on a confirm the a's +4 step on (by 2 unless
 * +478 is 100), 0x0887C4CC (0x39) and the side's select state reset (+340 2); always 0x08837690,
 * 0x08887AFC and 0x0880B6CC. */
SFA_FUNC(0882CE94, side_select_reset) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 32) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 36) = c->r[17];
    c->r[17] = 2;
    c->r[5] = 2;
    c->r[6] = 0x38;
    c->r[7] = 5;
    c->r[8] = 0xB;
    *W(c->r[29] + 40) = c->r[18];
    *W(c->r[29] + 44) = c->r[31];
    ARG(0) = 0x089FE104u; c->r[31] = 0x0882CECCu; f_0880A6CC(c);
    ARG(0) = 0x08E75BA0u;
    c->r[6] = *W(ARG(0) + 12);
    ARG(0) = *W(ARG(0) + 56);
    c->r[5] = (uint32_t)S8(c->r[16] + 53);
    ARG(0) = c->r[6] | ARG(0);
    c->r[6] = 1;
    ARG(0) &= 0xFFFF;
    if (c->r[5] == c->r[6]) c->r[18] = 0x092E3EA0u;
    else if (c->r[5] == c->r[17]) c->r[18] = 0x092E4338u;
    c->r[5] = (uint32_t)S8(c->r[18] + 340);
    {
        int active = c->r[5] != 0;
        ARG(0) &= 0x80;
        if (!active) {
            c->r[31] = 0x0882CF20u; f_08892A58(c);
            if (c->r[2] == 0) { ARG(0) = c->r[18]; c->r[31] = 0x0882CF40u; f_08891DF0(c); goto tail; }
            ARG(0) = (uint32_t)S8(c->r[18] + 340) + 1;
            *B(c->r[18] + 340) = (uint8_t)ARG(0);
            goto tail;
        }
    }
    if (ARG(0) == 0) goto tail;
    c->r[5] = *H(c->r[18] + 478);
    c->r[6] = 0x64;
    ARG(0) = *H(c->r[16] + 4);
    ARG(0) += c->r[5] != c->r[6] ? 2 : 1;
    *H(c->r[16] + 4) = (uint16_t)ARG(0);
    ARG(0) = 0;
    c->r[5] = 0x39; c->r[6] = 0xC0; c->r[31] = 0x0882CF84u; f_0887C4CC(c);
    *B(c->r[18] + 432) = 0;
    *B(c->r[18] + 431) = 0;
    *B(c->r[18] + 428) = 0;
    *B(c->r[18] + 385) = 0;
    *B(c->r[18] + 430) = 0;
    *B(c->r[18] + 356) = 0;
    ARG(0) = 0;
    *B(c->r[18] + 451) = 0;
    *H(c->r[18] + 426) = 0;
    c->r[5] = 0;
    *B(c->r[18] + 374) = 0;
    *B(c->r[18] + 373) = 0;
    *H(c->r[18] + 404) = 0;
    c->r[5] = (uint32_t)S8(c->r[18] + 448);
    *W(c->r[18] + 400) = 0;
    *W(c->r[18] + 352) = 0;
    ARG(0) = (uint32_t)S8(c->r[18] + 450);
    *B(c->r[18] + 338) = (uint8_t)c->r[5];
    c->r[5] = 0x90;
    *B(c->r[18] + 386) = (uint8_t)ARG(0);
    *H(c->r[18] + 420) = (uint16_t)c->r[5];
    *H(c->r[18] + 424) = 0;
    *B(c->r[18] + 412) = 0;
    *B(c->r[18] + 336) = 0;
    *B(c->r[18] + 340) = (uint8_t)c->r[17];
    *B(c->r[18] + 341) = 0;
tail:
    c->r[31] = 0x0882D004u; f_08837690(c);
    c->r[31] = 0x0882D00Cu; f_08887AFC(c);
    c->r[31] = 0x0882D014u; f_0880B6CC(c);
    c->r[16] = *W(c->r[29] + 32);
    c->r[17] = *W(c->r[29] + 36);
    c->r[18] = *W(c->r[29] + 40);
    c->r[31] = *W(c->r[29] + 44);
    c->r[29] += 0x30;
}
