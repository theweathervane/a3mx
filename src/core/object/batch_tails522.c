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
void f_0880A6CC(Cpu *c); void f_08813770(Cpu *c); void f_08814ED8(Cpu *c); void f_088157A0(Cpu *c);
void f_08821330(Cpu *c); void f_08821368(Cpu *c); void f_08822EAC(Cpu *c); void f_08823338(Cpu *c);
void f_08837690(Cpu *c); void f_088616EC(Cpu *c); void f_08861848(Cpu *c); void f_08864888(Cpu *c);
void f_08869008(Cpu *c); void f_088694E0(Cpu *c); void f_0886A1E4(Cpu *c); void f_0886A264(Cpu *c);
void f_0886A2D8(Cpu *c); void f_0886AE04(Cpu *c); void f_0886B144(Cpu *c); void f_0886B68C(Cpu *c);
void f_0886DDCC(Cpu *c); void f_0886DEC8(Cpu *c); void f_0886E3CC(Cpu *c); void f_08877258(Cpu *c);
void f_0887C6E4(Cpu *c); void f_08887AFC(Cpu *c); void f_08891DF0(Cpu *c); void f_08892658(Cpu *c);
void f_08892A58(Cpu *c); void f_088969BC(Cpu *c); void f_088D5E7C(Cpu *c); void f_088E336C(Cpu *c);
void f_088E3604(Cpu *c); void f_0894CAB4(Cpu *c); void f_089585A4(Cpu *c); void f_089586AC(Cpu *c);
void f_0895871C(Cpu *c); void f_089588A0(Cpu *c); void f_08958920(Cpu *c); void f_089589A0(Cpu *c);
void f_08958A30(Cpu *c); void f_08958AC0(Cpu *c); void f_08958B50(Cpu *c); void f_08958BD8(Cpu *c);
void f_08958CA0(Cpu *c); void f_08958D38(Cpu *c); void f_089E11C8(Cpu *c);

/* (a, with the +92 target t): 0x0894CAB4; on the ground 0x08861848. In the air with a 0x08877258
 * target a coin (0x08821368) between the kick (step 6) and the leap; without one the back hop
 * (step 7: +96 -0x18000 against +11, +100 -0x10000, +108 -0x6000, 0x088616EC 0x43). Landed the
 * +752 bits choose: bit 3 the leap, bit 0 the back hop, else the kick. The leap: step on, +96/+100
 * a sixteenth of the way to t's +16 and to +132 + 0x8A (plus 0x4000), 0x088616EC (0x3B). The
 * kick: +78 cleared, the 0x08A79454 row by +194, high (+752 bit 1, or in the air the far/near
 * side of the 0x08821330 target against +11), its speeds and 0x088616EC (2 +194 + 0x35/0x36). */
SFA_FUNC(0894DAD8, leap_kick_pick) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[31];
    c->r[17] = *W(c->r[16] + 92); c->r[31] = 0x0894DAF8u; f_0894CAB4(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) >= 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x0894DB0Cu; f_08861848(c);
        goto out;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 373);
    c->r[5] = 0x08A80000u;
    if (ARG(0) != 0) {
        ARG(0) = c->r[16];
        c->r[5] = 0x08A78E70u; c->r[31] = 0x0894DB28u; f_08877258(c);
        {
            int none = c->r[2] == 0;
            ARG(0) = 7;
            if (none) goto back;
        }
        c->r[31] = 0x0894DB38u; f_08821368(c);
        ARG(0) = c->r[2] & 0x1;
        if (ARG(0) == 0) { ARG(0) = *B(c->r[16] + 7); goto leap; }
        ARG(0) = 6;
        goto kick;
    }
    ARG(0) = *H(c->r[16] + 752);
    c->r[5] = ARG(0) & 0x8;
    ARG(0) &= 0x1;
    if (c->r[5] != 0) { ARG(0) = *B(c->r[16] + 7); goto leap; }
    {
        int none = ARG(0) == 0;
        ARG(0) = 6;
        if (none) goto kick;
    }
    ARG(0) = 7;
back:
    c->r[5] = *B(c->r[16] + 11);
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = c->r[5] != 0 ? 0x18000u : 0xFFFE8000u;
    *W(c->r[16] + 96) = ARG(0);
    *W(c->r[16] + 104) = 0;
    ARG(0) = 0xFFFF0000u;
    c->r[5] = 0xFFFFA000u;
    *W(c->r[16] + 100) = ARG(0);
    *W(c->r[16] + 108) = c->r[5];
    ARG(0) = c->r[16];
    c->r[5] = 0x43; c->r[31] = 0x0894DC50u; f_088616EC(c);
    goto out;
leap:
    c->r[5] = *W(c->r[16] + 16);
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = *W(c->r[17] + 16);
    c->r[6] = (uint32_t)S16(c->r[16] + 132);
    ARG(0) -= c->r[5];
    c->r[5] = (uint32_t)((int32_t)ARG(0) >> 4);
    c->r[6] += 0x8A;
    c->r[7] = *W(c->r[16] + 20);
    c->r[5] >>= 28;
    c->r[6] <<= 16;
    ARG(0) += c->r[5];
    c->r[5] = c->r[6] - c->r[7];
    ARG(0) = (uint32_t)((int32_t)ARG(0) >> 4);
    c->r[6] = (uint32_t)((int32_t)c->r[5] >> 4);
    *W(c->r[16] + 96) = ARG(0);
    ARG(0) = c->r[6] >> 28;
    ARG(0) = c->r[5] + ARG(0);
    ARG(0) = (uint32_t)((int32_t)ARG(0) >> 4) + 0x4000;
    *W(c->r[16] + 100) = ARG(0);
    *W(c->r[16] + 104) = 0;
    *W(c->r[16] + 108) = 0;
    ARG(0) = c->r[16];
    c->r[5] = 0x3B; c->r[31] = 0x0894DBD4u; f_088616EC(c);
    goto out;
kick:
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 373);
    *B(c->r[16] + 78) = 0;
    c->r[18] = 0x08A79454u;
    if (ARG(0) != 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x0894DC70u; f_08821330(c);
        ARG(0) = (uint32_t)S16(c->r[17] + 18);
        c->r[5] = (uint32_t)S16(c->r[2] + 18);
        c->r[6] = 2;
        ARG(0) -= c->r[5];
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        c->r[7] = (int32_t)ARG(0) < 192;
        ARG(0) = c->r[5] << 2;
        c->r[17] = *B(c->r[16] + 11);
        c->r[5] <<= 1;
        if (c->r[7] != 0) c->r[6] = 0;
        c->r[7] = c->r[17] != 0 ? c->r[6] ^ 0x2 : c->r[6];
    } else {
        ARG(0) = *H(c->r[16] + 752);
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        c->r[6] = ARG(0) & 0x2;
        ARG(0) = c->r[5] << 2;
        c->r[7] = 0;
        c->r[17] = *B(c->r[16] + 11);
        c->r[5] <<= 1;
        if (c->r[6] != 0) c->r[7] = 2;
    }
    c->r[6] = c->r[7] & 0x2;
    if (c->r[6] != 0) {
        ARG(0) = (ARG(0) + 0xC) << 2;
        c->r[6] = c->r[5] + 0x36;
    } else {
        ARG(0) <<= 2;
        c->r[6] = c->r[5] + 0x35;
    }
    ARG(0) += c->r[18];
    c->r[5] = *W(ARG(0));
    c->r[6] &= 0xFFFF;
    if (c->r[17] != 0) {
        *W(c->r[16] + 96) = c->r[5];
        c->r[5] = *W(ARG(0) + 4);
        *W(c->r[16] + 104) = c->r[5];
    } else {
        c->r[5] = 0 - c->r[5];
        *W(c->r[16] + 96) = c->r[5];
        c->r[5] = 0 - *W(ARG(0) + 4);
        *W(c->r[16] + 104) = c->r[5];
    }
    c->r[5] = *W(ARG(0) + 8);
    *W(c->r[16] + 100) = c->r[5];
    c->r[5] = *W(ARG(0) + 12);
    ARG(0) = c->r[16];
    *W(c->r[16] + 108) = c->r[5];
    c->r[5] = c->r[6]; c->r[31] = 0x0894DD4Cu; f_088616EC(c);
out:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (a, with the +92 target t): by step +7: 0 on and with 0x0886AE04 (0xCD) the catch (+96/+104
 * cleared, +108 -0x4800, +100 not above 0, turned on the ground by +752 bit 1, 0x088616EC 5 and
 * 0x0886DEC8), else landing 0x08864888 or on by 2 and 0x088616EC (2); 1 without a +76 cue and
 * landed within 8 0x08861848 and 0x0886DDCC, else on, +20 the floor, turned, 0x088616EC (6) and
 * 0x0886DDCC; 2 a +77 hit (0x092E124B 0x18, 0x0886B68C +77 + 0xCD, 0x0886E3CC 9/0xA for a and
 * t), a +76 cue the throw (on, 0x0886B144 0xCD, +96 4 against +11, +100 6, +108 -0x6000), then
 * 0x08861848 and 0x0886DEC8; 3 landing 0x08864888, else 0x08861848. */
SFA_FUNC(0894DFA0, catch_throw_steps) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 92);
    if (ARG(0) == 0) {
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = 0xCD; c->r[31] = 0x0894DFD4u; f_0886AE04(c);
        if (c->r[2] != 0) {
            *W(c->r[16] + 96) = 0;
            *W(c->r[16] + 104) = 0;
            ARG(0) = 0xFFFFB800u;
            c->r[5] = *W(c->r[16] + 100);
            *W(c->r[16] + 108) = ARG(0);
            if ((int32_t)c->r[5] >= 0) *W(c->r[16] + 100) = 0;
            ARG(0) = (uint32_t)S8(c->r[16] + 373);
            if (ARG(0) == 0) {
                ARG(0) = *H(c->r[16] + 752) & 0x2;
                if (ARG(0) != 0) {
                    ARG(0) = *B(c->r[16] + 11) ^ 1;
                    *B(c->r[16] + 11) = (uint8_t)ARG(0);
                }
            }
            ARG(0) = c->r[16];
            c->r[5] = 5; c->r[31] = 0x0894E078u; f_088616EC(c);
            ARG(0) = c->r[16]; c->r[31] = 0x0894E080u; f_0886DEC8(c);
            goto out;
        }
        ARG(0) = c->r[16]; c->r[31] = 0x0894DFE4u; f_0894CAB4(c);
        if (c->r[2] != 0) {
            ARG(0) = (uint32_t)S16(c->r[16] + 132);
            c->r[5] = (uint32_t)S16(c->r[16] + 22);
            ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
            if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = 0x0894E008u; f_08864888(c); goto out; }
        }
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        c->r[5] += 2;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 2; c->r[31] = 0x0894E024u; f_088616EC(c);
        goto out;
    }
    c->r[5] = 1;
    {
        int other = ARG(0) != c->r[5];
        c->r[5] = 2;
        if (!other) {
            ARG(0) = (uint32_t)S8(c->r[16] + 76);
            if (ARG(0) == 0) {
                ARG(0) = c->r[16]; c->r[31] = 0x0894E0A8u; f_0894CAB4(c);
                if (c->r[2] != 0) {
                    ARG(0) = (uint32_t)S16(c->r[16] + 132) + 8;
                    c->r[5] = (uint32_t)S16(c->r[16] + 22);
                    c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
                    if (c->r[5] == 0) {
                        c->r[5] = *B(c->r[16] + 7);
                        c->r[6] = *B(c->r[16] + 11);
                        c->r[5] += 1;
                        ARG(0) <<= 16;
                        *B(c->r[16] + 7) = (uint8_t)c->r[5];
                        *W(c->r[16] + 20) = ARG(0);
                        ARG(0) = c->r[6] ^ 1;
                        *B(c->r[16] + 11) = (uint8_t)ARG(0);
                        ARG(0) = c->r[16];
                        c->r[5] = 6; c->r[31] = 0x0894E108u; f_088616EC(c);
                        ARG(0) = c->r[16]; c->r[31] = 0x0894E110u; f_0886DDCC(c);
                        goto out;
                    }
                }
            }
            ARG(0) = c->r[16]; c->r[31] = 0x0894E0D0u; f_08861848(c);
            ARG(0) = c->r[16]; c->r[31] = 0x0894E0D8u; f_0886DDCC(c);
            goto out;
        }
    }
    {
        int other = ARG(0) != c->r[5];
        c->r[5] = 3;
        if (!other) {
            ARG(0) = (uint32_t)S8(c->r[16] + 77);
            c->r[5] = 0x092E0000u;
            if (ARG(0) != 0) {
                ARG(0) = 0x18;
                c->r[5] = 0x092E1228u;
                *B(c->r[5] + 35) = 0x18;
                c->r[5] = (uint32_t)S8(c->r[16] + 77);
                ARG(0) = c->r[16];
                c->r[5] += 0xCD; c->r[31] = 0x0894E148u; f_0886B68C(c);
                *B(c->r[16] + 77) = 0;
                ARG(0) = c->r[16];
                c->r[5] = 9;
                c->r[6] = 0xA; c->r[31] = 0x0894E15Cu; f_0886E3CC(c);
                ARG(0) = c->r[17];
                c->r[5] = 9;
                c->r[6] = 0xA; c->r[31] = 0x0894E16Cu; f_0886E3CC(c);
            }
            ARG(0) = (uint32_t)S8(c->r[16] + 76);
            if (ARG(0) != 0) {
                c->r[5] = *B(c->r[16] + 7);
                ARG(0) = c->r[16];
                c->r[5] += 1;
                *B(c->r[16] + 7) = (uint8_t)c->r[5];
                c->r[5] = 0xCD; c->r[31] = 0x0894E190u; f_0886B144(c);
                ARG(0) = *B(c->r[16] + 11);
                ARG(0) = ARG(0) != 0 ? 0xFFFC0000u : 0x40000u;
                *W(c->r[16] + 96) = ARG(0);
                *W(c->r[16] + 104) = 0;
                ARG(0) = 0x60000;
                c->r[5] = 0xFFFFA000u;
                *W(c->r[16] + 100) = ARG(0);
                *W(c->r[16] + 108) = c->r[5];
            }
            ARG(0) = c->r[16]; c->r[31] = 0x0894E1C8u; f_08861848(c);
            ARG(0) = c->r[16]; c->r[31] = 0x0894E1D0u; f_0886DEC8(c);
            goto out;
        }
    }
    if (ARG(0) != c->r[5]) goto out;
    ARG(0) = c->r[16]; c->r[31] = 0x0894E1E8u; f_0894CAB4(c);
    if (c->r[2] == 0) { ARG(0) = c->r[16]; c->r[31] = 0x0894E1F8u; f_08861848(c); goto out; }
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = 0x0894E218u; f_08864888(c); }
    else { ARG(0) = c->r[16]; c->r[31] = 0x0894E228u; f_08861848(c); }
out:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (a): the special moves' input checks in order: 0x0886A1E4 then 0x089585A4; for the eight
 * command buffers (+0x388.. with their codes) 0x08869008 then its move; the longest charge of
 * the seven 0x088694E0 buffers (from +0x378) to 0x08958B50; 0x0886A264 then 0x0895871C;
 * 0x0886A2D8 then 0x089586AC. Each move that starts ends the checks. */
SFA_FUNC(0895BA74, special_input_checks) {
    static const struct { uint16_t off, code; uint32_t ra; void (*move)(Cpu *); } cmds[8] = {
        { 0x388, 0x33, 0x0895BAB4u, f_08958BD8 }, { 0x390, 0x32, 0x0895BADCu, f_08958CA0 },
        { 0x398, 0x31, 0x0895BB04u, f_08958D38 }, { 0x370, 0x2A, 0x0895BB2Cu, f_08958AC0 },
        { 0x350, 0x2C, 0x0895BB54u, f_089588A0 }, { 0x358, 0x2D, 0x0895BB7Cu, f_08958920 },
        { 0x360, 0x2E, 0x0895BBA4u, f_089589A0 }, { 0x368, 0x2F, 0x0895BBCCu, f_08958A30 },
    };
    static const struct { uint16_t off, code; } charges[7] = {
        { 0x3A0, 0x36 }, { 0x3A8, 0x37 }, { 0x3B0, 0x38 }, { 0x380, 0x3D },
        { 0x3B8, 0x3A }, { 0x3C0, 0x3B }, { 0x3C8, 0x3C },
    };
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0); c->r[31] = 0x0895BA8Cu; f_0886A1E4(c);
    c->r[5] = c->r[16] + 0x388;
    if (c->r[2] != 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x0895BA9Cu; f_089585A4(c);
        if (c->r[2] != 0) goto out;
        c->r[5] = c->r[16] + 0x388;
    }
    for (int i = 0; i < 8; i++) {
        uint32_t next = c->r[16] + (i < 7 ? cmds[i + 1].off : 0x378);
        ARG(0) = c->r[16];
        c->r[6] = cmds[i].code; c->r[31] = cmds[i].ra; f_08869008(c);
        c->r[5] = next;
        if (c->r[2] != 0) {
            ARG(0) = c->r[16]; c->r[31] = cmds[i].ra + 0x10; cmds[i].move(c);
            if (c->r[2] != 0) goto out;
            c->r[5] = next;
        }
    }
    ARG(0) = c->r[16];
    c->r[6] = 0x39; c->r[31] = 0x0895BBF4u; f_088694E0(c);
    c->r[17] = c->r[2];
    for (int i = 0; i < 7; i++) {
        c->r[5] = c->r[16] + charges[i].off;
        ARG(0) = c->r[16];
        c->r[6] = charges[i].code; c->r[31] = 0x0895BC08u + 0x20 * i; f_088694E0(c);
        ARG(0) = c->r[2];
        c->r[5] = (int32_t)c->r[17] < (int32_t)ARG(0);
        if (c->r[5] != 0) c->r[17] = ARG(0);
    }
    {
        int none = c->r[17] == 0;
        c->r[5] = c->r[17] - 1;
        if (!none) {
            ARG(0) = c->r[16]; c->r[31] = 0x0895BCE8u; f_08958B50(c);
            if (c->r[2] != 0) goto out;
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0895BCF8u; f_0886A264(c);
    if (c->r[2] != 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x0895BD08u; f_0895871C(c);
        if (c->r[2] != 0) goto out;
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0895BD18u; f_0886A2D8(c);
    if (c->r[2] != 0) { ARG(0) = c->r[16]; c->r[31] = 0x0895BD28u; f_089586AC(c); }
out:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* The 088308B0 page on: +6 cleared, +4 on (twice with the side's +472), else unless 0x088D5E7C
 * the two 0x08823338 (0x10, 0/1) rows. */
static void result_page_on(Cpu *c, uint32_t ra) {
    *H(c->r[18] + 6) = 0;
    ARG(0) += 1;
    *H(c->r[18] + 4) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 472);
    if (ARG(0) != 0) {
        ARG(0) = *H(c->r[18] + 4) + 1;
        *H(c->r[18] + 4) = (uint16_t)ARG(0);
        ARG(0) = 0x08A00000u;
        return;
    }
    c->r[31] = ra; f_088D5E7C(c);
    {
        int skip = c->r[2] != 0;
        ARG(0) = 0x08A00000u;
        if (skip) return;
    }
    ARG(0) = 0x10;
    c->r[5] = 0; c->r[31] = ra + 0x14; f_08823338(c);
    ARG(0) = 0x10;
    c->r[5] = 1; c->r[31] = ra + 0x20; f_08823338(c);
    ARG(0) = 0x08A00000u;
}

/* (a, b): the result screen. Unless 0x088E3604: on the first frame (+6 0) the screen set up
 * (0x08813770, 0x08814ED8, 0x0887C6E4 0x132, +20 0x4B0 or 0x1E0 by 0x088D5E7C, b's +102,
 * 0x088E336C, 0x089E11C8, 0x088969BC, the six 0x08823338 rows; for mode +114 7 the 0x10/3 row,
 * two 0x08822EAC 0x98 pieces and +6 1; else +4 on, the 0x10 rows, the two winners' banners
 * (0x98, 5 on a double streak else +337 + 3) and three plus one pieces for each of b's +112/+116)
 * and 0x088157A0. Later, for the side by +53 and the 0x092E1277 mode: the select step (+340 by
 * 0x08892A58 / 0x08891DF0, or by +10 0x08892A58 / 0x08892658) and the page on; then the
 * 0x0880A6CC title (0x089FE0D0), 0x08837690 and 0x08887AFC. */
SFA_FUNC(088308B0, result_screen_steps) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 36) = c->r[17];
    c->r[17] = c->r[5];
    *W(c->r[29] + 32) = c->r[16];
    *W(c->r[29] + 40) = c->r[18];
    *W(c->r[29] + 44) = c->r[31];
    c->r[18] = ARG(0); c->r[31] = 0x088308D0u; f_088E3604(c);
    if (c->r[2] == 0) goto out;
    ARG(0) = *H(c->r[18] + 6);
    if (ARG(0) != 0) { ARG(0) = (uint32_t)S8(c->r[18] + 53); goto later; }
    c->r[31] = 0x088308ECu; f_08813770(c);
    c->r[31] = 0x088308F4u; f_08814ED8(c);
    ARG(0) = 0x132; c->r[31] = 0x088308FCu; f_0887C6E4(c);
    *H(c->r[18] + 22) = 0;
    ARG(0) = 0x08B00000u;
    *H(c->r[18] + 6) = 0;
    *B(ARG(0) + 7988) = 0;
    ARG(0) = 0x4B0;
    *H(c->r[18] + 20) = 0x4B0; c->r[31] = 0x08830918u; f_088D5E7C(c);
    ARG(0) = 0x1E0;
    if (c->r[2] != 0) *H(c->r[18] + 20) = 0x1E0;
    *H(c->r[17] + 102) = 0;
    ARG(0) = c->r[18];
    c->r[5] = 0; c->r[31] = 0x08830934u; f_088E336C(c);
    ARG(0) = 0x092D9E00u;
    c->r[5] = *W(ARG(0) + 32);
    ARG(0) = 0x092E0000u;
    c->r[6] = 0x200;
    ARG(0) = 0x092DF980u; c->r[31] = 0x08830950u; f_089E11C8(c);
    ARG(0) = 0x68D;
    c->r[5] = 0;
    c->r[6] = 4; c->r[31] = 0x08830960u; f_088969BC(c);
    {
        static const uint8_t rows[6] = { 0x10, 0x11, 0x12, 0x13, 0x14, 0x19 };
        for (int i = 0; i < 6; i++) {
            ARG(0) = 6;
            c->r[5] = rows[i]; c->r[31] = 0x0883096Cu + 12 * i; f_08823338(c);
        }
    }
    ARG(0) = (uint32_t)S8(c->r[18] + 114);
    c->r[5] = 7;
    {
        int other = ARG(0) != c->r[5];
        ARG(0) = 0x10;
        if (!other) {
            c->r[5] = 3; c->r[31] = 0x088309C0u; f_08823338(c);
            ARG(0) = 0x98;
            c->r[5] = 0; c->r[31] = 0x088309CCu; f_08822EAC(c);
            c->r[16] = 1;
            ARG(0) = 0x98;
            c->r[5] = 1; c->r[31] = 0x088309DCu; f_08822EAC(c);
            *H(c->r[18] + 6) = (uint16_t)c->r[16];
            goto finish;
        }
    }
    ARG(0) = *H(c->r[18] + 4) + 1;
    *H(c->r[18] + 4) = (uint16_t)ARG(0); c->r[31] = 0x088309F4u; f_088D5E7C(c);
    {
        int skip = c->r[2] != 0;
        ARG(0) = 0x10;
        if (!skip) {
            c->r[5] = 0; c->r[31] = 0x08830A04u; f_08823338(c);
            ARG(0) = 0x10;
            c->r[5] = 1; c->r[31] = 0x08830A10u; f_08823338(c);
        }
    }
    c->r[16] = *W(c->r[17] + 112);
    ARG(0) = (uint32_t)S16(c->r[16] + 426);
    c->r[17] = *W(c->r[17] + 116);
    if (ARG(0) == 0 && (ARG(0) = (uint32_t)S16(c->r[17] + 426), ARG(0) == 0)) {
        ARG(0) = 0x98;
        c->r[5] = 5; c->r[31] = 0x08830A34u; f_08822EAC(c);
    } else {
        ARG(0) = 0x98;
        c->r[5] = (uint32_t)S8(c->r[16] + 337);
        c->r[5] = (c->r[5] + 3) & 0xFF; c->r[31] = 0x08830A50u; f_08822EAC(c);
    }
    for (int side = 0; side < 2; side++) {
        uint32_t who = side ? c->r[17] : c->r[16];
        uint32_t base = side ? 0x08830A94u : 0x08830A60u;
        c->r[18] = 0;
        do {
            ARG(0) = 0x98;
            c->r[5] = 2; c->r[31] = base; f_08822EAC(c);
            *B(c->r[2] + 10) = (uint8_t)c->r[18];
            c->r[18] += 1;
            ARG(0) = (int32_t)c->r[18] < 3;
            *W(c->r[2] + 92) = who;
        } while (ARG(0) != 0);
        ARG(0) = 0x98;
        c->r[5] = 6; c->r[31] = base + 0x20; f_08822EAC(c);
        *W(c->r[2] + 92) = who;
    }
finish:
    c->r[31] = 0x08830AC0u; f_088157A0(c);
    goto out;
later:
    c->r[5] = 0x092E0000u;
    c->r[6] = ARG(0) & 0x1;
    c->r[5] = (uint32_t)S8(0x092E1228u + 79);
    ARG(0) = 5;
    c->r[16] = c->r[6] != 0 ? 0x092E3EA0u : 0x092E4338u;
    c->r[6] = 4;
    if (c->r[5] == 0 || c->r[5] == c->r[6] || c->r[5] == ARG(0)) {
        ARG(0) = *H(c->r[18] + 10);
        if (ARG(0) != 0) { ARG(0) = *H(c->r[18] + 4); result_page_on(c, 0x08830C14u); goto title; }
        c->r[31] = 0x08830BB8u; f_08892A58(c);
        {
            int none = c->r[2] == 0;
            ARG(0) = c->r[18];
            if (none) {
                c->r[5] = c->r[17]; c->r[31] = 0x08830BD8u; f_08892658(c);
                ARG(0) = 0x08A00000u;
                goto title;
            }
        }
        ARG(0) = *H(c->r[18] + 10) + 1;
        *H(c->r[18] + 10) = (uint16_t)ARG(0);
        ARG(0) = 0x08A00000u;
        goto title;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 340);
    if (ARG(0) != 0) { ARG(0) = *H(c->r[18] + 4); result_page_on(c, 0x08830B7Cu); goto title; }
    c->r[31] = 0x08830B20u; f_08892A58(c);
    if (c->r[2] != 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 340) + 1;
        *B(c->r[16] + 340) = (uint8_t)ARG(0);
        ARG(0) = 0x08A00000u;
        goto title;
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08830B40u; f_08891DF0(c);
    ARG(0) = 0x08A00000u;
title:
    c->r[5] = 2;
    c->r[6] = 0x58;
    c->r[7] = 5;
    c->r[8] = 0xB;
    ARG(0) = 0x089FE0D0u; c->r[31] = 0x08830C50u; f_0880A6CC(c);
    c->r[31] = 0x08830C58u; f_08837690(c);
    c->r[31] = 0x08830C60u; f_08887AFC(c);
out:
    c->r[16] = *W(c->r[29] + 32);
    c->r[17] = *W(c->r[29] + 36);
    c->r[18] = *W(c->r[29] + 40);
    c->r[31] = *W(c->r[29] + 44);
    c->r[29] += 0x30;
}
