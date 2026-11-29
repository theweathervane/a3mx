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
void f_08807EF8(Cpu *c); void f_088080D8(Cpu *c); void f_08808144(Cpu *c); void f_0880A6CC(Cpu *c);
void f_0880A7B0(Cpu *c); void f_0887C4CC(Cpu *c); void f_089E0DC4(Cpu *c); void f_089EA7D8(Cpu *c);
void f_089EA7E4(Cpu *c); void f_089EA82C(Cpu *c); void f_089ECAA0(Cpu *c); void f_089ECADC(Cpu *c);
void f_089ECBF8(Cpu *c); void f_089ECC5C(Cpu *c); void f_089ECCAC(Cpu *c); void f_089ECD54(Cpu *c);
void f_089ECDC0(Cpu *c); void f_089F3470(Cpu *c);

/* The whole-file read's loop after a direct read (its 0x40 frame: s0 the file object, s1
 * 0x8000, s2 16, s3 the buffer 0x08E76E20): +148 the sectors left less the chunk, then each
 * chunk copied on (0x089E0DC4) and the next read (0x088080D8, finished by 0x08807EF8 when it
 * hands back a wait) until +144 is used up; then 0x08808144 and the size (+180). */
SFA_FUNC(08807574, file_read_rest) {
    uint32_t f = c->r[16];
    goto direct;
    for (;;) {
        if ((int32_t)ARG(0) < (int32_t)c->r[17]) {
            ARG(0) = *W(f + 148);
            c->r[5] = *W(f + 144);
            *W(f + 164) = ARG(0);
            *W(f + 152) = c->r[5];
        } else {
            *W(f + 164) = c->r[18];
            *W(f + 152) = c->r[17];
        }
        ARG(0) = *W(f + 164) << 11;
        c->r[2] = *W(f);
        c->r[6] = ARG(0);
        ARG(0) = c->r[2];
        c->r[5] = c->r[19];
        c->r[31] = 0x0880756Cu; f_088080D8(c);
        if (c->r[2] != 0) { ARG(0) = c->r[2]; c->r[31] = 0x08807590u; f_08807EF8(c); }
        else {
direct:
            ARG(0) = *W(f + 148);
            c->r[5] = *W(f + 164);
            ARG(0) -= c->r[5];
            *W(f + 148) = ARG(0);
        }
        *W(f + 136) = c->r[19];
        c->r[6] = *W(f + 152);
        ARG(0) = *W(f + 140);
        c->r[5] = *W(f + 136);
        *W(f + 156) = c->r[6];
        c->r[31] = 0x088075A8u; f_089E0DC4(c);
        ARG(0) = *W(f + 140);
        c->r[5] = *W(f + 156);
        c->r[6] = *W(f + 144);
        ARG(0) += c->r[5];
        c->r[5] = *W(f + 156);
        *W(f + 140) = ARG(0);
        ARG(0) = c->r[6] - c->r[5];
        *W(f + 144) = ARG(0);
        if ((int32_t)ARG(0) <= 0) break;
    }
    ARG(0) = f; c->r[31] = 0x088075D4u; f_08808144(c);
    c->r[16] = *W(f + 180);
    c->r[2] = c->r[16];
    uint32_t sp = c->r[29];
    c->r[16] = *W(sp + 32);
    c->r[17] = *W(sp + 36);
    c->r[18] = *W(sp + 40);
    c->r[19] = *W(sp + 44);
    c->r[31] = *W(sp + 48);
    c->r[29] += 0x40;
}

/* The continue prompt's two-line page and answer in its 0x30 frame (s0 the prompt block, s1
 * the pad; see 0x0883C880): the texts drawn, then 0x8080 goes on (sound 0x39, +0 on) or 0x100
 * confirms (sound 0x2F) to state 1 on the page the +28 / +29 / 0x08E75910 +118 choices make.
 * Returns 0. */
SFA_FUNC(0883C9D8, continue_prompt_page2) {
    uint32_t M = c->r[16], pad = c->r[17];
    ARG(0) = 0x089FE5D4u; c->r[5] = 0; c->r[6] = 0x7C; c->r[7] = 0xD0; c->r[8] = 0xB;
    c->r[31] = 0x0883C9F4u; f_0880A6CC(c);
    ARG(0) = 3; c->r[5] = 0xB0; c->r[6] = 0xCC;
    c->r[31] = 0x0883CA04u; f_0880A7B0(c);
    if (pad & 0x8080) {
        ARG(0) = 0; c->r[5] = 0x39; c->r[6] = 0xC0;
        c->r[31] = 0x0883CA20u; f_0887C4CC(c);
        ARG(0) = (uint32_t)*H(M) + 1;
        *H(M) = (uint16_t)ARG(0);
    } else {
        ARG(0) = 0;
        if (pad & 0x100) {
            c->r[5] = 0x2F; c->r[6] = 0xC0;
            c->r[31] = 0x0883CA44u; f_0887C4CC(c);
            c->r[5] = (uint32_t)S8(M + 29);
            ARG(0) = (uint32_t)S8(M + 28);
            if (c->r[5] != 0) {
                uint32_t pick = ARG(0);
                ARG(0) = 1;
                if (pick != 0) { c->r[5] = 2; *H(M) = 1; *H(M + 2) = 2; }
            } else {
                c->r[5] = ARG(0);
                ARG(0) = 1;
                *H(M) = 1;
                if (c->r[5] != 0) { ARG(0) = 2; *H(M + 2) = 2; }
                else {
                    c->r[5] = (uint32_t)S8(0x08E75910u + 118);
                    *H(M + 2) = c->r[5] != 0 ? 1 : 0;
                }
            }
        }
    }
    c->r[2] = 0;
    uint32_t sp = c->r[29];
    c->r[16] = *W(sp + 32);
    c->r[17] = *W(sp + 36);
    c->r[31] = *W(sp + 40);
    c->r[29] += 0x30;
}

/* The SAS voice slots' update loop (its 0x40 frame: s2 the 28-byte slot, s3 the index, s0 /
 * s1 the envelope pair) from a slot at state 2 or more: state 1 slots start their voice (key
 * on 0x089ECADC, then pitch / volume / envelope set-up 0x089ECCAC, 0x089ECBF8, 0x089ECC5C,
 * 0x089ECDC0, 0x089ECD54, 0x089ECAA0) and clear; state 2 slots stop theirs (0x089ECADC) and
 * clear. 32 slots. */
SFA_FUNC(089E5918, sas_slots_update) {
    ARG(0) = (int32_t)ARG(0) < 3;
    goto test2;
    for (;;) {
        ARG(0) = *W(c->r[18]);
        c->r[5] = (int32_t)ARG(0) < 2;
        if (c->r[5] == 0) {
            ARG(0) = (int32_t)ARG(0) < 3;
test2:
            if (ARG(0) != 0) {
                ARG(0) = *W(c->r[18] + 4);
                c->r[31] = 0x089E592Cu; f_089ECADC(c);
                ARG(0) = c->r[18]; c->r[5] = 0; c->r[6] = 0x1C;
                c->r[31] = 0x089E593Cu; f_089F3470(c);
            }
        } else if ((int32_t)ARG(0) > 0) {
            uint32_t s = c->r[18];
            ARG(0) = *W(s + 4); c->r[31] = 0x089E5888u; f_089ECADC(c);
            ARG(0) = *W(s + 4); c->r[5] = *W(s + 8); c->r[6] = *W(s + 12); c->r[7] = 1;
            c->r[31] = 0x089E589Cu; f_089ECCAC(c);
            ARG(0) = *W(s + 4); c->r[5] = *W(s + 16); c->r[6] = *W(s + 20); c->r[7] = 0; c->r[8] = 0;
            c->r[31] = 0x089E58B4u; f_089ECBF8(c);
            ARG(0) = *W(s + 4); c->r[5] = *W(s + 24);
            c->r[31] = 0x089E58C0u; f_089ECC5C(c);
            ARG(0) = *W(s + 4); c->r[5] = 0xF; c->r[6] = 0; c->r[7] = 5; c->r[8] = 5; c->r[9] = 1;
            c->r[31] = 0x089E58DCu; f_089ECDC0(c);
            ARG(0) = *W(s + 4); c->r[5] = 0xF; c->r[6] = c->r[17]; c->r[7] = c->r[16]; c->r[8] = c->r[16]; c->r[9] = c->r[17];
            c->r[31] = 0x089E58F8u; f_089ECD54(c);
            ARG(0) = *W(s + 4); c->r[31] = 0x089E5900u; f_089ECAA0(c);
            ARG(0) = s; c->r[5] = 0; c->r[6] = 0x1C;
            c->r[31] = 0x089E5910u; f_089F3470(c);
        }
        c->r[19]++;
        ARG(0) = (int32_t)c->r[19] < 32;
        c->r[18] += 0x1C;
        if (ARG(0) == 0) break;
    }
    uint32_t sp = c->r[29];
    c->r[16] = *W(sp + 32);
    c->r[17] = *W(sp + 36);
    c->r[18] = *W(sp + 40);
    c->r[19] = *W(sp + 44);
    c->r[31] = *W(sp + 48);
    c->r[29] += 0x40;
}

/* The debug print's colour by format (t2: 1 the 5-5-5-1 pack, then 0x089EA7D8; 2 the 4-4-4-4
 * pack, then 0x089EA7E4; other the full word as it is) and, for the full word, the glyph loop
 * from its first byte (see 0x089EA82C). */
SFA_FUNC(089EA864, debug_print_format) {
    c->r[25] = 1;
    int f1 = c->r[10] == c->r[25];
    c->r[25] = 2;
    if (f1) {
        c->r[2] = (uint32_t)((int32_t)ARG(0) >> 3);
        c->r[6] = (uint32_t)((int32_t)c->r[13] >> 7);
        c->r[10] = c->r[6] << 15;
        c->r[13] = c->r[2] << 10;
        c->r[3] = (uint32_t)((int32_t)c->r[3] >> 3);
        c->r[2] = c->r[10] | c->r[13];
        f_089EA7D8(c);
        return;
    }
    if (c->r[10] == c->r[25]) {
        c->r[6] = (uint32_t)((int32_t)c->r[13] >> 4);
        c->r[10] = (uint32_t)((int32_t)ARG(0) >> 4);
        c->r[25] = c->r[6] << 12;
        c->r[2] = c->r[10] << 8;
        c->r[6] = (uint32_t)((int32_t)c->r[3] >> 4);
        c->r[10] = c->r[25] | c->r[2];
        c->r[13] = c->r[6] << 4;
        c->r[2] = c->r[10] | c->r[13];
        c->r[12] = (uint32_t)((int32_t)c->r[12] >> 4);
        f_089EA7E4(c);
        return;
    }
    c->r[2] = (uint32_t)S8(c->r[7]);
    if (c->r[2] != 0) {
        c->r[3] = c->r[2];
        c->r[10] = 0xA;
        ARG(0) = c->r[3] - 0x20;
        if (c->r[3] == c->r[10]) {
            c->r[8] = c->r[14];
            c->r[5] += 8;
            c->r[7]++;
            f_089EA82C(c);
            return;
        }
        c->r[11]++;
        c->r[12] = (int32_t)c->r[11] < 1024;
        *W(c->r[9]) = c->r[8];
        c->r[7]++;
        c->r[8] += 8;
        *B(c->r[9] + 12) = (uint8_t)ARG(0);
        *W(c->r[9] + 4) = c->r[5];
        *W(c->r[9] + 8) = c->r[6];
        c->r[9] += 0x10;
        if (c->r[12] != 0) { f_089EA82C(c); return; }
    }
    c->r[9] = *W(c->r[24] - 25544);
    c->r[14] = c->r[15] + 0x1C3C;
    c->r[7] = c->r[9] << 2;
    c->r[5] = c->r[7] + c->r[14];
    *W(c->r[5]) = c->r[11];
}
