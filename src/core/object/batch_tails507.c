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
void f_08809FC8(Cpu *c); void f_0880AEA8(Cpu *c); void f_08821330(Cpu *c); void f_08821368(Cpu *c);
void f_0882196C(Cpu *c); void f_08822934(Cpu *c); void f_08823304(Cpu *c); void f_08828C40(Cpu *c);
void f_088325DC(Cpu *c); void f_088356E8(Cpu *c); void f_08836538(Cpu *c); void f_0886163C(Cpu *c);
void f_088616EC(Cpu *c); void f_08861848(Cpu *c); void f_08861A14(Cpu *c); void f_08861BCC(Cpu *c);
void f_0886A6D4(Cpu *c); void f_0886B144(Cpu *c); void f_0886B68C(Cpu *c); void f_0886B880(Cpu *c);
void f_0886B954(Cpu *c); void f_0886DDCC(Cpu *c); void f_0886DEC8(Cpu *c); void f_0886E3CC(Cpu *c);
void f_0887C408(Cpu *c); void f_0887DD30(Cpu *c); void f_0887E560(Cpu *c); void f_088823E0(Cpu *c);
void f_088D2C8C(Cpu *c); void f_088D2E28(Cpu *c); void f_088D325C(Cpu *c); void f_088D32D8(Cpu *c);
void f_088D3B18(Cpu *c); void f_088D3B2C(Cpu *c); void f_088D3BEC(Cpu *c); void f_088D3EC0(Cpu *c);
void f_088D5E44(Cpu *c); void f_088D7F48(Cpu *c); void f_088E3604(Cpu *c); void f_088EB338(Cpu *c);
void f_088F6F9C(Cpu *c); void f_088F802C(Cpu *c); void f_08947BD0(Cpu *c); void f_08969F24(Cpu *c);
void f_08971AD4(Cpu *c); void f_08978AD8(Cpu *c); void f_08978BEC(Cpu *c); void f_089C5B08(Cpu *c);
void f_089C5B90(Cpu *c); void f_089C5BF4(Cpu *c); void f_089E12F0(Cpu *c);

/* (x, y, z, w, colour, depth): a two-vertex quad edge from the four screen coordinates scaled by
 * the 0x08E759E8/0x08E759EC factors and moved by 0x08E75A04/0x08E75A0C, drawn by 0x089E12F0 (the
 * vertex list on the stack, 2, 0x40). */
SFA_FUNC(0880E898, draw_scaled_line) {
    c->r[29] -= 0x40;
    ARG(0) = (uint32_t)((int32_t)(ARG(0) << 16) >> 16);
    c->r[6] = (uint32_t)((int32_t)(c->r[6] << 16) >> 16);
    c->f[12] = ARG(0);
    c->r[7] <<= 16;
    c->f[13] = c->r[6];
    ARG(0) = (uint32_t)((int32_t)c->r[7] >> 16);
    FSET(c, 12, (float)(int32_t)c->f[12]);
    FSET(c, 13, (float)(int32_t)c->f[13]);
    c->r[5] = (uint32_t)((int32_t)(c->r[5] << 16) >> 16);
    c->r[7] = 0x08E70000u;
    c->f[14] = *W(c->r[7] + 23016);
    c->f[15] = c->r[5];
    c->r[6] = 0x08E70000u;
    c->r[5] = c->r[29] + 0x20;
    FSET(c, 12, FS(c, 12) * FS(c, 14));
    c->f[16] = *W(c->r[6] + 23044);
    FSET(c, 13, FS(c, 13) * FS(c, 14));
    c->r[6] = c->r[29] + 0x28;
    *W(c->r[29] + 16) = c->r[5];
    FSET(c, 15, (float)(int32_t)c->f[15]);
    *W(c->r[29] + 20) = c->r[6];
    *W(c->r[29] + 24) = 0;
    c->r[5] = 0x08E70000u;
    c->f[14] = *W(c->r[5] + 23020);
    c->f[17] = ARG(0);
    FSET(c, 17, (float)(int32_t)c->f[17]);
    FSET(c, 15, FS(c, 15) * FS(c, 14));
    FSET(c, 12, FS(c, 12) + FS(c, 16));
    FSET(c, 13, FS(c, 13) + FS(c, 16));
    ARG(0) = 2;
    *W(c->r[29] + 28) = ARG(0);
    ARG(0) = 0x08E70000u;
    FSET(c, 14, FS(c, 17) * FS(c, 14));
    c->f[16] = *W(ARG(0) + 23052);
    c->f[12] = (uint32_t)CVT_TRUNC(c, FS(c, 12));
    FSET(c, 15, FS(c, 15) + FS(c, 16));
    c->f[13] = (uint32_t)CVT_TRUNC(c, FS(c, 13));
    FSET(c, 14, FS(c, 14) + FS(c, 16));
    ARG(0) = c->f[12];
    *H(c->r[29] + 32) = (uint16_t)ARG(0);
    c->f[15] = (uint32_t)CVT_TRUNC(c, FS(c, 15));
    ARG(0) = c->f[13];
    c->f[14] = (uint32_t)CVT_TRUNC(c, FS(c, 14));
    *H(c->r[29] + 36) = (uint16_t)ARG(0);
    *W(c->r[29] + 44) = c->r[8];
    *W(c->r[29] + 40) = c->r[8];
    ARG(0) = c->f[15];
    c->f[12] = c->r[9];
    *H(c->r[29] + 34) = (uint16_t)ARG(0);
    c->r[6] = c->f[14];
    c->r[5] = 2;
    FSET(c, 12, (float)(int32_t)c->f[12]);
    ARG(0) = c->r[29] + 0x10;
    *H(c->r[29] + 38) = (uint16_t)c->r[6];
    *W(c->r[29] + 48) = c->r[31];
    c->r[6] = 0x40; c->r[31] = 0x0880E98Cu; f_089E12F0(c);
    c->r[31] = *W(c->r[29] + 48);
    c->r[29] += 0x40;
}

/* (a, b): on 0x088E3604 0x08822934 and 0x08823304; with a's +22 set 0x08809FC8 and 0x088D7F48 on
 * 0x088D5E44, else 0x088325DC (a, b); otherwise a's timers cleared and for mode 7 (+114)
 * 0x08828C40 (a, b) keeping b's +79, else +73 from +45, 0x08836538 and both 852-byte score
 * entries (0x09358528, 0x0935887C) cleared. */
SFA_FUNC(0882D4AC, mode_end_or_clear) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = c->r[5];
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[31];
    c->r[16] = ARG(0); c->r[31] = 0x0882D4CCu; f_088E3604(c);
    if (c->r[2] == 0) goto done;
    c->r[31] = 0x0882D4DCu; f_08822934(c);
    c->r[31] = 0x0882D4E4u; f_08823304(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 22);
    if (ARG(0) != 0) {
        c->r[31] = 0x0882D4F8u; f_08809FC8(c);
        c->r[31] = 0x0882D500u; f_088D5E44(c);
        int no = c->r[2] == 0;
        ARG(0) = c->r[16];
        if (!no) { ARG(0) = c->r[16]; c->r[31] = 0x0882D510u; f_088D7F48(c); }
        else { c->r[5] = c->r[17]; c->r[31] = 0x0882D520u; f_088325DC(c); }
        goto done;
    }
    *H(c->r[16] + 22) = 0;
    *H(c->r[16] + 20) = 0;
    *H(c->r[16] + 18) = 0;
    *H(c->r[16] + 16) = 0;
    *H(c->r[16] + 14) = 0;
    *H(c->r[16] + 10) = 0;
    *H(c->r[16] + 8) = 0;
    *H(c->r[16] + 6) = 0;
    *H(c->r[16] + 4) = 0;
    ARG(0) = (uint32_t)S8(c->r[16] + 114);
    c->r[5] = 7;
    *H(c->r[16] + 2) = 0;
    if (ARG(0) == c->r[5]) {
        *H(c->r[16]) = 0;
        c->r[18] = (uint32_t)S8(c->r[17] + 79);
        ARG(0) = c->r[16];
        c->r[5] = c->r[17]; c->r[31] = 0x0882D56Cu; f_08828C40(c);
        *B(c->r[17] + 79) = (uint8_t)c->r[18];
        goto done;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 45);
    *B(c->r[16] + 73) = (uint8_t)ARG(0); c->r[31] = 0x0882D580u; f_08836538(c);
    c->r[5] = 0x09358410u;
    c->r[16] = 0;
    ARG(0) = c->r[5] + 0x118;
    do {
        *B(ARG(0)) = 0;
        c->r[16] += 1;
        c->r[6] = c->r[16] < 0x354u;
        ARG(0) += 1;
    } while (c->r[6] != 0);
    ARG(0) = c->r[5] + 0x46C;
    c->r[16] = 0;
    do {
        *B(ARG(0)) = 0;
        c->r[16] += 1;
        c->r[5] = c->r[16] < 0x354u;
        ARG(0) += 1;
    } while (c->r[5] != 0);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (obj): 0x088356E8 (0x09510000) gives a row; the step (+4) on, +1 set, +148 10, flags cleared,
 * +24 7, +72/+168 set and +84 from the 0x08A3CF70 table as in 0x088D11D8. */
SFA_FUNC(088D10D4, row_table_init) {
    c->r[29] -= 0x10;
    *W(c->r[29]) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 4) = c->r[17];
    ARG(0) = 0x09510000u;
    c->r[17] = 0;
    *W(c->r[29] + 8) = c->r[18];
    *W(c->r[29] + 12) = c->r[31];
    c->r[18] = 0x0950FF40u; c->r[31] = 0x088D10FCu; f_088356E8(c);
    ARG(0) = *B(c->r[16] + 4) + 1;
    c->r[5] = 1;
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    ARG(0) = 0xA;
    *B(c->r[16] + 1) = (uint8_t)c->r[5];
    *W(c->r[16] + 148) = ARG(0);
    *W(c->r[16] + 164) = 0;
    *B(c->r[16] + 13) = (uint8_t)c->r[17];
    ARG(0) = 0;
    *B(c->r[16] + 12) = (uint8_t)c->r[17];
    *H(c->r[16] + 38) = 0;
    *B(c->r[16] + 14) = 0;
    *B(c->r[16] + 11) = 0;
    c->r[5] = 7;
    *B(c->r[16] + 9) = 0;
    ARG(0) = 1;
    *H(c->r[16] + 24) = (uint16_t)c->r[5];
    *B(c->r[16] + 72) = (uint8_t)ARG(0);
    *B(c->r[16] + 168) = (uint8_t)ARG(0);
    ARG(0) = (c->r[2] << 2) + 0x08A3CEC8u;
    c->r[5] = *B(c->r[18] + 4);
    ARG(0) = *W(ARG(0));
    c->r[5] <<= 2;
    c->r[6] = (uint32_t)S8(c->r[16] + 78);
    ARG(0) += c->r[5];
    ARG(0) += c->r[6];
    ARG(0) = (uint32_t)S8(ARG(0));
    c->r[5] = c->r[2] << 4;
    ARG(0) = (ARG(0) - 6) & 0xFF;
    c->r[5] = c->r[2] + c->r[5];
    c->r[6] = c->r[5] + ARG(0);
    ARG(0) = 0x08A3CF70u;
    c->r[6] += ARG(0);
    c->r[6] = *B(c->r[6]);
    c->r[7] = c->r[6] & 0x80;
    if (c->r[7] != 0) {
        c->r[6] &= 0x7F;
        c->r[5] += c->r[6];
        ARG(0) = c->r[5] + ARG(0);
        c->r[6] = *B(ARG(0));
    }
    ARG(0) = c->r[6] + 0x18;
    *H(c->r[16] + 84) = (uint16_t)ARG(0);
    c->r[16] = *W(c->r[29]);
    c->r[17] = *W(c->r[29] + 4);
    c->r[18] = *W(c->r[29] + 8);
    c->r[31] = *W(c->r[29] + 12);
    c->r[29] += 0x10;
}

/* (panel): the step (+128) on, +54 0x11, +88 set, +55 7, 0x088EB338 with the 0x08A3F4F8 row by
 * +92, +6/+10 from the 0x08A3F508 pair, flags and colours cleared, +136 0xFF, +137..+139 set and
 * 0x0880AEA8 (0, 0x08A3F50C, 0, 0x62, 6). */
SFA_FUNC(088EB3AC, panel_row_init) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 32) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 128) + 1;
    c->r[5] = 0x11;
    *B(c->r[16] + 128) = (uint8_t)ARG(0);
    *B(c->r[16] + 54) = (uint8_t)c->r[5];
    *W(c->r[29] + 36) = c->r[17];
    c->r[17] = 1;
    ARG(0) = *B(c->r[16] + 92);
    c->r[5] = 7;
    *B(c->r[16] + 88) = (uint8_t)c->r[17];
    *B(c->r[16] + 55) = (uint8_t)c->r[5];
    c->r[5] = (ARG(0) << 4) + 0x08A3F4F8u;
    ARG(0) = 0x08A3F4F8u;
    *W(c->r[29] + 40) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x088EB400u; f_088EB338(c);
    ARG(0) = (*B(c->r[16] + 92) << 2) + 0x08A3F508u;
    c->r[5] = *H(ARG(0));
    *H(c->r[16] + 6) = (uint16_t)c->r[5];
    c->r[6] = 9;
    ARG(0) = *H(ARG(0) + 2);
    *B(c->r[16] + 56) = (uint8_t)c->r[6];
    *H(c->r[16] + 10) = (uint16_t)ARG(0);
    *B(c->r[16] + 93) = 0;
    *B(c->r[16] + 3) = 0;
    *B(c->r[16] + 89) = (uint8_t)c->r[17];
    ARG(0) = 0xFF;
    *B(c->r[16] + 137) = (uint8_t)c->r[17];
    c->r[5] = 1;
    *B(c->r[16] + 136) = (uint8_t)ARG(0);
    *B(c->r[16] + 139) = (uint8_t)c->r[5];
    *B(c->r[16] + 140) = 0;
    static const uint8_t cleared[12] = { 51, 50, 49, 48, 45, 44, 43, 42, 39, 38, 37, 36 };
    for (int i = 0; i < 12; i++) *B(c->r[16] + cleared[i]) = 0;
    *B(c->r[16] + 138) = (uint8_t)c->r[5];
    ARG(0) = 0;
    c->r[6] = 0;
    c->r[7] = 0x62;
    c->r[8] = 6;
    c->r[5] = 0x08A3F50Cu; c->r[31] = 0x088EB4A0u; f_0880AEA8(c);
    c->r[16] = *W(c->r[29] + 32);
    c->r[17] = *W(c->r[29] + 36);
    c->r[31] = *W(c->r[29] + 40);
    c->r[29] += 0x30;
}

/* (fighter): airborne: with +290 bit 1 and +366 at least 48 and no +228 move a jump attack
 * (state 1/0/8/0, +236 9), else with +193 set (state 1/0/7/0, +236 3), else with no +228 move and
 * at least 48 above its floor (state 1/0/7/0, +236 4); each with +235 set and 0x088F802C; otherwise
 * +490 bits 0..3 flipped to 1001 and 0x088F6F9C. */
SFA_FUNC(088F7094, air_attack_pick) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 73);
    *W(c->r[29] + 16) = c->r[31];
    uint32_t st6 = 0, st236 = 0;
    int go = 0;
    if (c->r[5] != 0) {
        c->r[5] = *H(ARG(0) + 290) & 2;
        if (c->r[5] != 0) {
            c->r[5] = (uint32_t)S16(ARG(0) + 366);
            c->r[5] = (int32_t)c->r[5] < 48;
            if (c->r[5] == 0) {
                c->r[5] = *W(ARG(0) + 228);
                if (c->r[5] == 0) { go = 1; st6 = 8; st236 = 9; }
            }
        } else {
            c->r[5] = (uint32_t)S8(ARG(0) + 193);
            int b = c->r[5] != 0;
            c->r[5] = 1;
            if (b) { go = 1; st6 = 7; st236 = 3; }
            else {
                c->r[5] = *W(ARG(0) + 228);
                if (c->r[5] == 0) {
                    c->r[5] = (uint32_t)S16(ARG(0) + 132) + 0x30;
                    c->r[6] = (uint32_t)S16(ARG(0) + 22);
                    c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
                    if (c->r[5] != 0) { go = 1; st6 = 7; st236 = 4; }
                }
            }
        }
    }
    if (go) {
        c->r[5] = 1;
        *B(ARG(0) + 4) = (uint8_t)c->r[5];
        *B(ARG(0) + 5) = 0;
        *B(ARG(0) + 6) = (uint8_t)st6;
        *B(ARG(0) + 7) = 0;
        *B(ARG(0) + 236) = (uint8_t)st236;
        c->r[5] = 1;
        *B(ARG(0) + 235) = (uint8_t)c->r[5]; c->r[31] = 0x088F7178u; f_088F802C(c);
    } else {
        c->r[5] = ARG(0);
        ARG(0) = (uint32_t)S8(c->r[5] + 490) ^ 0xB;
        *B(c->r[5] + 490) = (uint8_t)ARG(0);
        c->r[6] = (uint32_t)S8(c->r[5] + 490);
        ARG(0) = c->r[5];
        c->r[6] |= 9;
        *B(c->r[5] + 490) = (uint8_t)c->r[6]; c->r[31] = 0x088F71A4u; f_088F6F9C(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* The 088FF0DC/0899B7AC hit (fighter): with +77 set the state (+7) on, +237 -1, +82 0x1E00, 0x088823E0 (-2, 0x4E airborne,
 * else -6, 0x4C) and the five +848.. words cleared; then 0x08861848. */
static void hit_clear_slots(Cpu *c, uint32_t base) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = *B(c->r[16] + 7) + 1;
        c->r[5] = 0xFFFFFFFFu;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 237) = (uint8_t)c->r[5];
        ARG(0) = 0x1E00;
        c->r[5] = (uint32_t)S8(c->r[16] + 73);
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
        ARG(0) = c->r[16];
        if (c->r[5] != 0) { c->r[5] = 0xFFFFFFFEu; c->r[6] = 0x4E; c->r[31] = base + 0x4C; f_088823E0(c); }
        else { c->r[5] = 0xFFFFFFFAu; c->r[6] = 0x4C; c->r[31] = base + 0x64; f_088823E0(c); }
        for (uint32_t off = 0x350; off <= 0x370; off += 8) *W(c->r[16] + off) = 0;
        ARG(0) = 3;
        c->r[5] = 0;
    }
    ARG(0) = c->r[16]; c->r[31] = base + 0xF8; f_08861848(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

SFA_FUNC(088FF0DC, hit_clear_slots_a) { hit_clear_slots(c, 0x088FF0DCu); }
SFA_FUNC(0899B7AC, hit_clear_slots_b) { hit_clear_slots(c, 0x0899B7ACu); }

/* (fighter): by +77: clear 0x08947BD0; 15 the 0x092E124B shake (+194 * 8 + 0x3C), 0x0886E3CC (8,
 * 16) for both, 0x0887E560, 0x08861848 and 0x0886B68C (+194 + 0x4A); else state 6, airborne, the
 * owner's +698 set, 0x0886B144 (0x39) and a launch (x from the 0x08A76320 table by +194, mirrored
 * when facing 1; y +194 + 6, y step -0x8400); then 0x0886DDCC. */
SFA_FUNC(089446E8, launch_or_shake) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[5] = 0xF;
    if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = 0x08944710u; f_08947BD0(c); goto done; }
    c->r[17] = (uint32_t)S8(c->r[16] + 194);
    if (ARG(0) == c->r[5]) {
        ARG(0) = (c->r[17] << 3) + 0x3C;
        c->r[5] = 0x092E1228u;
        *B(c->r[16] + 77) = 0;
        *B(c->r[5] + 35) = (uint8_t)ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = 8; c->r[6] = 0x10; c->r[31] = 0x089447C4u; f_0886E3CC(c);
        ARG(0) = *W(c->r[16] + 92);
        c->r[5] = 8; c->r[6] = 0x10; c->r[31] = 0x089447D4u; f_0886E3CC(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089447DCu; f_0887E560(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089447E4u; f_08861848(c);
        c->r[5] = c->r[17] + 0x4A;
        ARG(0) = c->r[16]; c->r[31] = 0x089447F0u; f_0886B68C(c);
    } else {
        ARG(0) = 6;
        *B(c->r[16] + 77) = 0;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        c->r[5] = 1;
        ARG(0) = *W(c->r[16] + 92);
        *B(c->r[16] + 73) = (uint8_t)c->r[5];
        *B(ARG(0) + 698) = (uint8_t)c->r[5];
        ARG(0) = c->r[16];
        c->r[5] = 0x39; c->r[31] = 0x08944748u; f_0886B144(c);
        ARG(0) = (c->r[17] << 2) + 0x08A76320u;
        ARG(0) = *W(ARG(0));
        c->r[5] = c->r[17] << 16;
        *W(c->r[16] + 96) = ARG(0);
        ARG(0) = c->r[5] + 0x60000;
        *W(c->r[16] + 100) = ARG(0);
        *W(c->r[16] + 104) = 0;
        ARG(0) = 0xFFFF7C00u;
        c->r[5] = *B(c->r[16] + 11);
        *W(c->r[16] + 108) = ARG(0);
        if (c->r[5] != 0) {
            ARG(0) = 0 - *W(c->r[16] + 96);
            *W(c->r[16] + 96) = ARG(0);
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089447F8u; f_0886DDCC(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): with +75 not negative 0x0886A6D4 (0x4C, or 0x4D with +193 set): set gives facing toward
 * the 0x08821330 side (+373 set) or from +362 bits 0..1, then 0x08969F24; clear the state (+7) on
 * and move 4; with +75 negative 0x08861848. */
SFA_FUNC(08969DF0, face_then_9f24) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) { ARG(0) = c->r[16]; c->r[31] = 0x08969E10u; f_08861848(c); goto done; }
    ARG(0) = (uint32_t)S8(c->r[16] + 193);
    {
        int b = ARG(0) != 0;
        ARG(0) = c->r[16];
        uint32_t ra;
        if (b) { c->r[5] = 0x4D; c->r[31] = 0x08969E30u; f_0886A6D4(c); ra = 0x08969E64u; }
        else { c->r[5] = 0x4C; c->r[31] = 0x08969E7Cu; f_0886A6D4(c); ra = 0x08969E9Cu; }
        if (c->r[2] == 0) {
            c->r[5] = *B(c->r[16] + 7);
            ARG(0) = c->r[16];
            c->r[5] += 1;
            *B(c->r[16] + 7) = (uint8_t)c->r[5];
            c->r[5] = 4; c->r[31] = ra; f_088616EC(c);
            goto done;
        }
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 373);
    if (ARG(0) != 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x08969EB4u; f_08821330(c);
        *B(c->r[16] + 11) = 0;
        ARG(0) = (uint32_t)S16(c->r[2] + 18) + 0xC0;
        c->r[5] = (uint32_t)S16(c->r[16] + 18);
        ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
        if (ARG(0) != 0) {
            ARG(0) = *B(c->r[16] + 11) + 1;
            *B(c->r[16] + 11) = (uint8_t)ARG(0);
        }
        ARG(0) = c->r[16]; c->r[31] = 0x08969EE4u; f_08969F24(c);
        goto done;
    }
    ARG(0) = *H(c->r[16] + 362);
    c->r[5] = ARG(0) & 3;
    ARG(0) &= 1;
    if (c->r[5] != 0) {
        int b0 = ARG(0) != 0;
        ARG(0) = 1;
        *B(c->r[16] + 11) = b0 ? 0 : (uint8_t)ARG(0);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08969F14u; f_08969F24(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): the step (+4) on, settings copied from its parent (+88) and the parent's owner, +72/+9
 * set, +132 40, +82 0, +73 from 0x08821368 (0..3); x 0x2E0 (0x220 for the parent's +337 set), y
 * 8 above the floor (16 for odd +73), 0x0882196C with the 0x08A8C94C entry by +73 and
 * 0x08971AD4. */
SFA_FUNC(089719C8, child_random_place) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 4);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(c->r[16] + 88);
    ARG(0) += 1;
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    ARG(0) = *B(c->r[17] + 11);
    c->r[5] = *W(c->r[17] + 92);
    *B(c->r[16] + 11) = (uint8_t)ARG(0);
    ARG(0) = *H(c->r[17] + 24);
    *H(c->r[16] + 24) = (uint16_t)ARG(0);
    ARG(0) = *B(c->r[17] + 14);
    *B(c->r[16] + 14) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)S16(c->r[17] + 38);
    *H(c->r[16] + 38) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)S8(c->r[5] + 12);
    *B(c->r[16] + 12) = (uint8_t)ARG(0);
    ARG(0) = *B(c->r[5] + 13);
    *B(c->r[16] + 13) = (uint8_t)ARG(0);
    ARG(0) = *H(c->r[5] + 86);
    *H(c->r[16] + 86) = (uint16_t)ARG(0);
    ARG(0) = *W(c->r[5] + 164);
    c->r[6] = 1;
    *W(c->r[16] + 164) = ARG(0);
    c->r[5] = 1;
    *B(c->r[16] + 72) = (uint8_t)c->r[6];
    ARG(0) = 0x28;
    *B(c->r[16] + 9) = (uint8_t)c->r[5];
    *H(c->r[16] + 132) = (uint16_t)ARG(0);
    *W(c->r[29] + 24) = c->r[31];
    *H(c->r[16] + 82) = 0; c->r[31] = 0x08971A50u; f_08821368(c);
    ARG(0) = c->r[2] & 3;
    *B(c->r[16] + 73) = (uint8_t)ARG(0);
    c->r[6] = (uint32_t)S8(c->r[16] + 73);
    c->r[8] = 0x08A8C90Cu;
    c->r[7] = (uint32_t)S8(c->r[17] + 337);
    ARG(0) = (c->r[6] << 2) + c->r[8];
    c->r[5] = (uint32_t)S16(c->r[16] + 132);
    c->r[7] = c->r[7] != 0 ? 0x220 : 0x2E0;
    *H(c->r[16] + 18) = (uint16_t)c->r[7];
    c->r[6] &= 1;
    c->r[5] += c->r[6] != 0 ? 0x10 : 8;
    *H(c->r[16] + 22) = (uint16_t)c->r[5];
    c->r[5] = *W(ARG(0) + 64);
    ARG(0) = c->r[16]; c->r[31] = 0x08971AB8u; f_0882196C(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08971AC0u; f_08971AD4(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): state 0: on, +82 60, facing from +697 then toward the 0x08821330 side (within 192),
 * 0x0886163C (0); state 1: once the round is running and not over state 2, 0x08978AD8 (1) and
 * 0x0886163C (0x26); later the +82 count, at its end its bit (+337) set in 0x092E1233; else
 * 0x08861848. */
SFA_FUNC(08972314, wait_round_flag_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 1;
    if (ARG(0) == 0) {
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        c->r[5] = 0x3C;
        ARG(0) = (uint32_t)S8(c->r[16] + 697);
        *H(c->r[16] + 82) = (uint16_t)c->r[5];
        *B(c->r[16] + 11) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; c->r[31] = 0x08972350u; f_08821330(c);
        ARG(0) = (uint32_t)S16(c->r[16] + 18);
        c->r[5] = (uint32_t)S16(c->r[2] + 18);
        ARG(0) -= c->r[5];
        ARG(0) = (int32_t)ARG(0) < 192;
        int near = ARG(0) != 0;
        ARG(0) = 1;
        *B(c->r[16] + 11) = near ? (uint8_t)ARG(0) : 0;
        ARG(0) = c->r[16];
        c->r[5] = 0; c->r[31] = 0x08972380u; f_0886163C(c);
        goto done;
    }
    if (ARG(0) == c->r[5]) {
        c->r[5] = 0x092E1228u;
        c->r[6] = (uint32_t)S8(c->r[5] + 36);
        if (c->r[6] != 0) { ARG(0) = c->r[16]; c->r[31] = 0x089723ACu; f_08861848(c); goto done; }
        c->r[5] = (uint32_t)S8(c->r[5] + 28);
        int over = c->r[5] != 0;
        ARG(0) += 1;
        if (over) { ARG(0) = c->r[16]; c->r[31] = 0x089723C4u; f_08861848(c); goto done; }
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = 1; c->r[31] = 0x089723DCu; f_08978AD8(c);
        ARG(0) = c->r[16];
        c->r[5] = 0x26; c->r[31] = 0x089723E8u; f_0886163C(c);
        goto done;
    }
    ARG(0) = (uint32_t)S16(c->r[16] + 82);
    {
        int zero = ARG(0) == 0;
        ARG(0) -= 1;
        if (!zero) {
            c->r[6] = ARG(0) << 16;
            *H(c->r[16] + 82) = (uint16_t)ARG(0);
            ARG(0) = (uint32_t)((int32_t)c->r[6] >> 16);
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
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0897242Cu; f_08861848(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x08978BEC on +77; with +75 bit 7 the owner's +702 cleared, 0x0887C408 (+337, 0x2E)
 * and by +194: 2+ state 0 (+236 11, +671/+591 set) and move 0x18; 1 state 12 and move 0x44; 0
 * state 8, move 0x45 and grounded; each then 0x0886DEC8; else 0x08861BCC and with the owner's +75
 * bit 7 0x08861A14 (0x1A, 2), then 0x08861848. */
SFA_FUNC(089773CC, land_pick_by_level) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(ARG(0) + 92);
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        *B(c->r[16] + 77) = 0;
        ARG(0) = c->r[16]; c->r[31] = 0x089773F8u; f_08978BEC(c);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 75) & 0x80;
    if (ARG(0) != 0) {
        *B(c->r[17] + 702) = 0;
        c->r[5] = (uint32_t)S8(c->r[16] + 337);
        ARG(0) = c->r[16];
        c->r[6] = 0x2E; c->r[31] = 0x0897741Cu; f_0887C408(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 194);
        c->r[5] = (int32_t)ARG(0) < 2;
        int low = c->r[5] != 0;
        ARG(0) = (int32_t)ARG(0) < 1;
        if (!low) {
            ARG(0) = 0xB;
            *B(c->r[16] + 236) = (uint8_t)ARG(0);
            *B(c->r[16] + 7) = 0;
            ARG(0) = 1;
            *B(c->r[17] + 671) = (uint8_t)ARG(0);
            *B(c->r[16] + 671) = (uint8_t)ARG(0);
            *B(c->r[16] + 591) = (uint8_t)ARG(0);
            ARG(0) = c->r[16];
            c->r[5] = 0x18; c->r[31] = 0x08977454u; f_088616EC(c);
            ARG(0) = c->r[16]; c->r[31] = 0x0897745Cu; f_0886DEC8(c);
        } else {
            int zero = ARG(0) != 0;
            ARG(0) = 0xC;
            if (zero) {
                ARG(0) = 8;
                *B(c->r[16] + 7) = (uint8_t)ARG(0);
                ARG(0) = c->r[16];
                c->r[5] = 0x45; c->r[31] = 0x08977480u; f_088616EC(c);
                ARG(0) = c->r[16]; c->r[31] = 0x08977488u; f_0886DEC8(c);
                ARG(0) = (uint32_t)S16(c->r[16] + 132);
                *H(c->r[16] + 20) = 0;
                *H(c->r[16] + 22) = (uint16_t)ARG(0);
            } else {
                *B(c->r[16] + 7) = (uint8_t)ARG(0);
                ARG(0) = c->r[16];
                c->r[5] = 0x44; c->r[31] = 0x089774A8u; f_088616EC(c);
                ARG(0) = c->r[16]; c->r[31] = 0x089774B0u; f_0886DEC8(c);
            }
        }
        goto done;
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089774C0u; f_08861BCC(c);
    ARG(0) = (uint32_t)S8(c->r[17] + 75) & 0x80;
    {
        int set = ARG(0) != 0;
        ARG(0) = c->r[16];
        if (!set) { ARG(0) = c->r[16]; c->r[31] = 0x089774D8u; f_08861848(c); goto done; }
    }
    c->r[5] = 0x1A; c->r[6] = 2; c->r[31] = 0x089774ECu; f_08861A14(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089774F4u; f_08861848(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj): with +77 set it is cleared and on 0x0886B68C (0x6A) the ending (0x0887DD30 (0x6A),
 * 0x0886B144 (0x69), state 5, move 0x47), else +82 down and 0x0886E3CC (9, 10) for both; then
 * 0x0886B880 and with +82 set the ending when the owner's +698 is clear or 0x0886B954 is set; else
 * 0x08861848. */
SFA_FUNC(0898CD20, hit_or_b144_69b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(ARG(0) + 92);
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        *B(c->r[16] + 77) = 0;
        ARG(0) = c->r[16];
        c->r[5] = 0x6A; c->r[31] = 0x0898CD50u; f_0886B68C(c);
        int no = c->r[2] == 0;
        ARG(0) = c->r[16];
        if (!no) {
            c->r[5] = 0x6A; c->r[31] = 0x0898CD60u; f_0887DD30(c);
            ARG(0) = c->r[16];
            c->r[5] = 0x69; c->r[31] = 0x0898CD6Cu; f_0886B144(c);
            ARG(0) = 5;
            goto ending;
        }
        c->r[5] = (uint32_t)S16(c->r[16] + 82);
        ARG(0) = c->r[16];
        c->r[5] -= 1;
        *H(c->r[16] + 82) = (uint16_t)c->r[5];
        c->r[5] = 9; c->r[6] = 0xA; c->r[31] = 0x0898CDB0u; f_0886E3CC(c);
        ARG(0) = c->r[17];
        c->r[5] = 9; c->r[6] = 0xA; c->r[31] = 0x0898CDC0u; f_0886E3CC(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0898CDC8u; f_0886B880(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 82);
    if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = 0x0898CDF0u; f_08861848(c); goto done; }
    ARG(0) = (uint32_t)S8(c->r[17] + 698);
    if (ARG(0) != 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x0898CE0Cu; f_0886B954(c);
        if (c->r[2] == 0) { ARG(0) = c->r[16]; c->r[31] = 0x0898CE3Cu; f_08861848(c); goto done; }
    }
    ARG(0) = c->r[16];
    c->r[5] = 0x6A; c->r[31] = 0x0898CE20u; f_0887DD30(c);
    ARG(0) = c->r[16];
    c->r[5] = 0x69; c->r[31] = 0x0898CE2Cu; f_0886B144(c);
    ARG(0) = 5;
ending:
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = c->r[16];
    c->r[5] = 0x47; c->r[31] = 0x0898CD80u; f_088616EC(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj): 0x088D3EC0; +75 1 is cleared with 0x088D3B18 (0); +77 1 is cleared and by +692 0x088D2C8C
 * (0/4: 6 for 30 frames, 1: 7 for 54, 3: 5 for 72, 5: by 0x08821368 bit 0 5 or 7) into +820; then
 * the +820 count and at its end with +75 negative 0x088D3B2C. */
SFA_FUNC(089BEDE4, pick_2c8c_timer) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0); c->r[31] = 0x089BEDFCu; f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    c->r[17] = 1;
    if (ARG(0) == c->r[17]) {
        *B(c->r[16] + 75) = 0;
        ARG(0) = 0; c->r[31] = 0x089BEE18u; f_088D3B18(c);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == c->r[17]) {
        ARG(0) = (uint32_t)S8(c->r[16] + 692);
        c->r[5] = ARG(0) < 6u;
        *B(c->r[16] + 77) = 0;
        if (c->r[5] != 0) {
            uint32_t mv, t;
            c->r[1] = 2;
            if (ARG(0) == 1) { mv = 7; t = 0x36; }
            else {
                c->r[1] = 3;
                if (ARG(0) == 2) goto count;
                c->r[1] = 5;
                if (ARG(0) == 3) { mv = 5; t = 0x48; }
                else if (ARG(0) == 5) {
                    c->r[31] = 0x089BEEA8u; f_08821368(c);
                    ARG(0) = c->r[2] & 1;
                    int odd = ARG(0) != 0;
                    ARG(0) = c->r[16];
                    if (odd) { c->r[5] = 5; c->r[31] = 0x089BEEC0u; f_088D2C8C(c); ARG(0) = 0x48; }
                    else { c->r[5] = 7; c->r[31] = 0x089BEED4u; f_088D2C8C(c); ARG(0) = 0x36; }
                    *W(c->r[16] + 820) = ARG(0);
                    goto count;
                } else { mv = 6; t = 0x1E; }
            }
            ARG(0) = c->r[16];
            c->r[5] = mv;
            c->r[31] = mv == 7 ? 0x089BEE7Cu : mv == 5 ? 0x089BEE94u : 0x089BEE64u;
            f_088D2C8C(c);
            ARG(0) = t;
            *W(c->r[16] + 820) = ARG(0);
        }
    }
count:
    ARG(0) = *W(c->r[16] + 820);
    if (ARG(0) != 0) {
        ARG(0) -= 1;
        *W(c->r[16] + 820) = ARG(0);
    }
    if (ARG(0) == 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 75);
        if ((int32_t)ARG(0) < 0) { ARG(0) = c->r[16]; c->r[31] = 0x089BEF0Cu; f_088D3B2C(c); }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): whether its +236 move may go on, by kind: 0 with +386 not negative, 1/11 always, 2 with
 * +386 set, 3 (+820 cleared), 4 (+235 cleared), 5 0x088D325C with +386 clear, 6 0x088D32D8 with
 * +386 not positive, 7 with +254 set (+235 cleared); 9 clears +78; others no. */
SFA_FUNC(089C1170, move_may_continue) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 236);
    *W(c->r[29] + 16) = c->r[31];
    c->r[6] = c->r[5] < 0xCu;
    if (c->r[6] == 0) goto no;
    c->r[5] <<= 2;
    c->r[1] = *W(0x08A00000u + c->r[5] + 6192);
    switch (c->r[5] >> 2) {
    case 7:
        c->r[5] = (uint32_t)S8(ARG(0) + 254);
        if (c->r[5] == 0) goto no;
        *B(ARG(0) + 235) = 0;
        goto yes;
    case 4: *B(ARG(0) + 235) = 0; goto yes;
    case 3: *W(ARG(0) + 820) = 0; goto yes;
    case 1: case 11: goto yes;
    case 0:
        ARG(0) = (uint32_t)S8(ARG(0) + 386);
        if ((int32_t)ARG(0) < 0) goto no;
        goto yes;
    case 2:
        ARG(0) = (uint32_t)S8(ARG(0) + 386);
        if (ARG(0) == 0) goto no;
        goto yes;
    case 5:
        c->r[5] = (uint32_t)S8(ARG(0) + 386);
        if (c->r[5] != 0) goto no;
        c->r[31] = 0x089C1244u; f_088D325C(c);
        goto out;
    case 6:
        c->r[5] = (uint32_t)S8(ARG(0) + 386);
        if ((int32_t)c->r[5] > 0) goto no;
        c->r[31] = 0x089C1264u; f_088D32D8(c);
        goto out;
    case 9: *B(ARG(0) + 78) = 0; goto no;
    default: goto no;
    }
yes:
    c->r[2] = 1;
    goto out;
no:
    c->r[2] = 0;
out:
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): with its parent's (+88) +76 clear the state (+7) on, +141 30, a hop (x 4 mirrored when
 * facing 1, y 8), 0x089C5B08 (0x50) and on 0x088D3BEC 0x088D2E28 (0x13); else 0x089C5B90, held to
 * the parent unless its +127 is positive, +234 and the live flag from the +296 script byte for
 * both, and 0x089C5BF4. */
SFA_FUNC(089C5610, held_or_hop) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(ARG(0) + 88);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S8(c->r[17] + 76);
    *W(c->r[29] + 24) = c->r[31];
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 0x1E;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 141) = (uint8_t)c->r[5];
        ARG(0) = 0x40000;
        *W(c->r[16] + 96) = ARG(0);
        ARG(0) = 0x80000;
        *W(c->r[16] + 100) = ARG(0);
        ARG(0) = *B(c->r[16] + 11);
        *W(c->r[16] + 108) = 0;
        if (ARG(0) != 0) {
            ARG(0) = 0 - *W(c->r[16] + 96);
            *W(c->r[16] + 96) = ARG(0);
        }
        ARG(0) = c->r[16];
        c->r[5] = 0x50; c->r[31] = 0x089C567Cu; f_089C5B08(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089C5684u; f_088D3BEC(c);
        int no = c->r[2] == 0;
        ARG(0) = c->r[16];
        if (!no) { c->r[5] = 0x13; c->r[31] = 0x089C5694u; f_088D2E28(c); }
        goto done;
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089C56A4u; f_089C5B90(c);
    ARG(0) = (uint32_t)S8(c->r[17] + 127);
    if ((int32_t)ARG(0) <= 0) {
        ARG(0) = *W(c->r[16] + 16);
        c->r[5] = *W(c->r[17] + 96);
        ARG(0) -= c->r[5];
        *W(c->r[16] + 16) = ARG(0);
        ARG(0) = *W(c->r[17] + 20);
        *W(c->r[16] + 20) = ARG(0);
    }
    ARG(0) = *W(c->r[16] + 296);
    ARG(0) = *B(ARG(0) + 1);
    {
        int more = ARG(0) != 0;
        ARG(0) = 1;
        if (!more) {
            *B(c->r[16] + 234) = 0;
            *B(c->r[16]) = (uint8_t)ARG(0);
        }
    }
    ARG(0) = *W(c->r[17] + 296);
    ARG(0) = *B(ARG(0) + 1);
    if (ARG(0) == 0) {
        *B(c->r[17] + 234) = 0;
        *B(c->r[17] + 123) = 0;
    } else {
        ARG(0) = (uint32_t)S8(c->r[17] + 123);
        int set = ARG(0) != 0;
        ARG(0) = 1;
        if (set) *B(c->r[17] + 234) = (uint8_t)ARG(0);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089C5710u; f_089C5BF4(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}
