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
void f_088D7C1C(Cpu *c); void f_089F3430(Cpu *c);

/* A pad word's kicks, START and SELECT (0x80 / 0x100 / 0x200 / 0x4000 / 0x8000) into fp and s7..s4,
 * as each way in of 0x08864DFC leaves them (the punches and directions go to its frame). */
static void kicks_start_select(Cpu *c, uint32_t w)
{
    c->r[30] = w & 0x80;
    c->r[23] = w & 0x100;
    c->r[22] = w & 0x200;
    c->r[21] = w & 0x4000;
    c->r[20] = w & 0x8000;
}

/* (f): a fighter's pad turned into game bits once a frame. The pad is the fighter's own (+775: 0..2,
 * 0x08E75BA4 / 0x08E75BD0 / 0x08E75BFC; -1 none: nothing changes) in modes 13 and 19; in TRAINING (2)
 * the fighter's own held word (+362) for player +2; in the Variable modes (15, 7 with 0x092E1277 5,
 * 16 with 0x092E12C7 3) the starter's (0x08E75945 bit 0: pad 1's, else pad 0's), else pad 0's for
 * player number 0 and pad 1's for any other. The pad's buttons go into the 16-byte row of the player
 * at 0x08B0264E (one halfword a button: 0x10 0x20 0x40 0x80 0x100 0x200 0x4000 0x8000); then each of
 * the eight buttons held looks up its config entry (0x09523438 + 208 a player when 0x088D7C1C says so,
 * else 0x08A058A0 + 20 a player): an entry below 15 is one of the basic attack bits (the 30-byte
 * table at 0x08A19782 copied to the frame), 15..38 an entry of the character's (+338) first table
 * (0x08A1B3F8, 8 bytes an entry; its count 0x08A1B4A0), 39 on its second (0x08A1B4F4; count
 * 0x08A1B59C), past the count nothing; the entry is
 * kept at +1150 + 2 a button. +752 (and +764) the directions with every attack. playercfg.c adds L2 /
 * R2 and hands fighters to other pads. A 0x80 frame keeping s0..s7, fp and ra. */
SFA_FUNC_WRAPPED(08864DFC, fighter_read_pad, playercfg_read_pad) {
    c->r[29] -= 0x80;
    uint32_t sp = c->r[29];
    *W(sp + 88) = c->r[16];
    c->r[16] = ARG(0);
    *W(sp + 92) = c->r[17];
    *W(sp + 96) = c->r[18];
    *W(sp + 100) = c->r[19];
    *W(sp + 104) = c->r[20];
    *W(sp + 108) = c->r[21];
    *W(sp + 112) = c->r[22];
    *W(sp + 116) = c->r[23];
    *W(sp + 120) = c->r[30];
    *W(sp + 124) = c->r[31];
    /* the basic attack bits, 15 halfwords, onto the frame */
    ARG(0) = sp + 16;
    c->r[5] = 0x08A19782u;
    c->r[6] = 0x1E;
    c->r[31] = 0x08864E40u; f_089F3430(c);
    /* the character's two special tables and their counts */
    {
        uint32_t ch = (uint32_t)S8(c->r[16] + 338);
        c->r[6] = ch << 2;
        c->r[5] = *W(c->r[6] + 0x08A1B3F8u);
        ARG(0) = ch + ch;
        c->r[7] = ARG(0) + 0x08A1B4A0u;
        c->r[8] = 0x08A1B4F4u;
        *W(sp + 76) = c->r[5];
        c->r[5] = *H(c->r[7]);
        c->r[6] += c->r[8];
        c->r[7] = 0x08A1B59Cu;
        c->r[6] = *W(c->r[6]);
        *H(sp + 72) = (uint16_t)c->r[5];
        ARG(0) = *H(ARG(0) + c->r[7]);
        *W(sp + 68) = c->r[6];
        c->r[5] = 0x08E75910u;
        *H(sp + 64) = (uint16_t)ARG(0);
    }
    c->r[7] = (uint32_t)S8(c->r[5] + 114);
    c->r[17] = 0;
    ARG(0) = 0xD;
    c->r[9] = c->r[16];
    if (c->r[7] != ARG(0)) {
        ARG(0) = 0x13;
        c->r[8] = 0x08B00000u;
        if (c->r[7] != ARG(0)) goto other_modes;
    }
    /* modes 13 and 19: the fighter's own pad */
    c->r[18] = (uint32_t)S8(c->r[9] + 775);
    ARG(0) = 1;
    if (c->r[18] == 0) {
        *W(sp + 84) = c->r[9];
        ARG(0) = *W(0x08E75BA4u) & 0xFFFF;
    } else {
        int one = c->r[18] == ARG(0);
        ARG(0) = 2;
        if (one) {
            *W(sp + 84) = c->r[9];
            ARG(0) = *W(0x08E75BD0u) & 0xFFFF;
        } else {
            int two = c->r[18] == ARG(0);
            ARG(0) = 0xFFFFFFFFu;
            if (two) {
                *W(sp + 84) = c->r[9];
                ARG(0) = *W(0x08E75BFCu) & 0xFFFF;
            } else {
                *W(sp + 84) = c->r[9];
                if (c->r[18] == ARG(0)) goto done;   /* no pad */
            }
        }
    }
    c->r[5] = ARG(0) & 0x10;
    *W(sp + 56) = c->r[5];
    c->r[5] = ARG(0) & 0x20;
    c->r[6] = ARG(0) & 0x40;
    *W(sp + 52) = c->r[5];
    c->r[19] = c->r[18] << 4;
    c->r[8] = 0x08B0264Eu;
    *W(sp + 48) = c->r[6];
    c->r[5] = ARG(0) & 0xF;
    c->r[16] = c->r[19] + c->r[8];
    kicks_start_select(c, ARG(0));
    *W(sp + 80) = c->r[5];
    goto configs;

other_modes:
    *W(sp + 84) = c->r[9];
    ARG(0) = 2;
    c->r[8] += 0x264E;
    if (c->r[7] == ARG(0)) {
        /* TRAINING: the fighter's own held word, for its player */
        uint32_t f = *W(sp + 84);
        c->r[5] = *B(f + 2);
        c->r[20] = *H(f + 362);
        c->r[18] = (uint32_t)(int32_t)(int8_t)c->r[5];
        ARG(0) = c->r[20] & 0x10;
        c->r[5] = c->r[20] & 0x20;
        *W(sp + 56) = ARG(0);
        ARG(0) = c->r[20] & 0x40;
        *W(sp + 52) = c->r[5];
        *W(sp + 48) = ARG(0);
        c->r[19] = c->r[18] << 4;
        ARG(0) = c->r[20] & 0xF;
        c->r[16] = c->r[19] + c->r[8];
        kicks_start_select(c, c->r[20]);
        *W(sp + 80) = ARG(0);
        goto configs;
    }
    c->r[6] = 0x08E75BA0u;
    c->r[10] = 0xF;
    if (c->r[7] == c->r[10]) goto variable;
    c->r[10] = 7;
    {
        int seven = c->r[7] == c->r[10];
        c->r[10] = 0x10;
        if (seven) {
            c->r[11] = (uint32_t)S8(0x092E1228u + 79);
            c->r[10] = 5;
            if (c->r[11] == c->r[10]) { c->r[5] = (uint32_t)S8(c->r[5] + 53); goto variable_pad; }
            c->r[10] = 0x10;
        }
    }
    {
        int sixteen = c->r[7] == c->r[10];
        c->r[10] = 0x092E0000u;
        if (!sixteen) { c->r[18] = *B(c->r[9] + 2); goto by_player; }
        c->r[10] = (uint32_t)S8(0x092E1228u + 159);
        c->r[7] = 3;
        if (c->r[10] != c->r[7]) { c->r[18] = *B(c->r[9] + 2); goto by_player; }
    }
variable:
    c->r[5] = (uint32_t)S8(c->r[5] + 53);
variable_pad:
    /* the Variable modes: the starter's pad (pad 1's when 0x08E75945 bit 0, else pad 0's) */
    c->r[7] = c->r[5] & 1;
    if (c->r[7] == 0) c->r[6] = *W(c->r[6] + 48) & 0xFFFF;
    else c->r[6] = *W(c->r[6] + 4) & 0xFFFF;
    *W(sp + 84) = c->r[9];
    c->r[7] = c->r[6] & 0x10;
    c->r[10] = c->r[6] & 0x20;
    *W(sp + 56) = c->r[7];
    c->r[11] = c->r[6] & 0x40;
    *W(sp + 52) = c->r[10];
    *W(sp + 48) = c->r[11];
    c->r[7] = c->r[6] & 0xF;
    c->r[18] = 0;
    kicks_start_select(c, c->r[6]);
    *W(sp + 80) = c->r[7];
    if (c->r[5] == ARG(0)) {                         /* (0x08E75945 2: the second player's row) */
        *W(sp + 84) = c->r[9];
        c->r[18] = 1;
    }
    c->r[19] = c->r[18] << 4;
    c->r[16] = c->r[19] + c->r[8];
    goto configs;

by_player:
    /* pad 0's for player number 0, pad 1's for any other */
    if (c->r[18] != 0) ARG(0) = *W(c->r[6] + 48);
    else ARG(0) = *W(c->r[6] + 4);
    *W(sp + 84) = c->r[9];
    ARG(0) &= 0xFFFF;
    c->r[5] = ARG(0) & 0x10;
    c->r[6] = ARG(0) & 0x20;
    *W(sp + 56) = c->r[5];
    c->r[5] = ARG(0) & 0x40;
    *W(sp + 52) = c->r[6];
    c->r[18] = (uint32_t)(int32_t)(int8_t)c->r[18];
    *W(sp + 48) = c->r[5];
    c->r[19] = c->r[18] << 4;
    c->r[5] = ARG(0) & 0xF;
    c->r[16] = c->r[19] + c->r[8];
    kicks_start_select(c, ARG(0));
    *W(sp + 80) = c->r[5];

configs:
    /* the player's button configs: the other set (208 each) when 0x088D7C1C says so */
    *W(sp + 60) = c->r[8];
    c->r[31] = 0x08865114u; f_088D7C1C(c);
    ARG(0) = c->r[18] << 4;
    if (c->r[2] != 0) {
        ARG(0) = (c->r[18] * 3) << 4;
        c->r[5] = c->r[18] << 8;
        c->r[18] = c->r[5] - ARG(0) + 0x09523438u;
        ARG(0) = 0x09520000u + 0x3438;
    } else {
        c->r[5] = c->r[18] << 2;
        c->r[18] = ARG(0) + c->r[5] + 0x08A058A0u;
        ARG(0) = 0x08A058A0u;
    }
    /* the player's row of buttons */
    *H(c->r[16]) = (uint16_t)*W(sp + 56);
    *H(c->r[16] + 2) = (uint16_t)*W(sp + 52);
    *H(c->r[16] + 4) = (uint16_t)*W(sp + 48);
    c->r[5] = *W(sp + 52);
    c->r[6] = *W(sp + 48);
    *H(c->r[16] + 6) = (uint16_t)c->r[30];
    *H(c->r[16] + 8) = (uint16_t)c->r[23];
    *H(c->r[16] + 10) = (uint16_t)c->r[22];
    *H(c->r[16] + 12) = (uint16_t)c->r[21];
    *H(c->r[16] + 14) = (uint16_t)c->r[20];
    /* each held button's config entry into the attack bits */
    c->r[11] = *W(sp + 84);
    c->r[7] = *H(sp + 64);
    c->r[8] = *W(sp + 68);
    c->r[19] += *W(sp + 60);
    c->r[9] = *H(sp + 72);
    c->r[16] = 0;
    ARG(0) = c->r[11];
    c->r[10] = *W(sp + 76);
    do {
        c->r[5] = *H(c->r[19]);
        if (c->r[5] == 0) { c->r[16] += 1; goto next; }
        c->r[5] = *H(c->r[18]);
        if ((int32_t)c->r[5] < 15) {
            c->r[6] = c->r[5] - 15;
            c->r[17] = (c->r[17] | *H(sp + 16 + c->r[5] * 2)) & 0xFFFF;
            c->r[6] = *H(sp + 16 + c->r[5] * 2);
        } else {
            c->r[6] = (c->r[5] - 15) & 0xFFFF;
            c->r[2] = (int32_t)c->r[6] < 24;
            if (c->r[2] != 0) {
                c->r[2] = (int32_t)c->r[6] < (int32_t)c->r[9];
                c->r[6] <<= 2;
                if (c->r[2] != 0) {
                    c->r[6] = *H(c->r[10] + c->r[6] + c->r[6]);
                    c->r[17] = (c->r[17] | c->r[6]) & 0xFFFF;
                }
            } else {
                c->r[2] = (int32_t)c->r[6] < (int32_t)c->r[9];
                c->r[6] = (c->r[6] - 24) & 0xFFFF;
                c->r[2] = (int32_t)c->r[6] < (int32_t)c->r[7];
                c->r[6] <<= 2;
                if (c->r[2] != 0) {
                    c->r[6] = *H(c->r[8] + c->r[6] + c->r[6]);
                    c->r[17] = (c->r[17] | c->r[6]) & 0xFFFF;
                }
            }
        }
        *H(ARG(0) + 1150) = (uint16_t)c->r[5];
        c->r[16] += 1;
next:
        c->r[19] += 2;
        c->r[18] += 2;
        c->r[5] = (int32_t)c->r[16] < 8;
        ARG(0) += 2;
    } while (c->r[5] != 0);
    ARG(0) = *W(sp + 80) | c->r[17];
    *H(c->r[11] + 752) = (uint16_t)ARG(0);
    ARG(0) = *H(c->r[11] + 752);
    *H(c->r[11] + 764) = (uint16_t)ARG(0);
done:
    c->r[16] = *W(sp + 88);
    c->r[17] = *W(sp + 92);
    c->r[18] = *W(sp + 96);
    c->r[19] = *W(sp + 100);
    c->r[20] = *W(sp + 104);
    c->r[21] = *W(sp + 108);
    c->r[22] = *W(sp + 112);
    c->r[23] = *W(sp + 116);
    c->r[30] = *W(sp + 120);
    c->r[31] = *W(sp + 124);
    c->r[29] += 0x80;
}
