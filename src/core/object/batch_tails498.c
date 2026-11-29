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
void f_088054F0(Cpu *c); void f_0880A39C(Cpu *c); void f_0880A6CC(Cpu *c); void f_0880AEA8(Cpu *c);
void f_0880B6CC(Cpu *c); void f_0881304C(Cpu *c); void f_088131E0(Cpu *c); void f_088158A4(Cpu *c);
void f_08816AE4(Cpu *c); void f_08816F5C(Cpu *c); void f_08818CB8(Cpu *c); void f_08818CD8(Cpu *c);
void f_0881DF10(Cpu *c); void f_08821368(Cpu *c); void f_08821384(Cpu *c); void f_08821424(Cpu *c);
void f_088215C4(Cpu *c); void f_088219B0(Cpu *c); void f_0882235C(Cpu *c); void f_08822934(Cpu *c);
void f_08823304(Cpu *c); void f_08823338(Cpu *c); void f_0882DD5C(Cpu *c); void f_08837690(Cpu *c);
void f_0883771C(Cpu *c); void f_088379B8(Cpu *c); void f_088432FC(Cpu *c); void f_0886163C(Cpu *c);
void f_088616EC(Cpu *c); void f_08861848(Cpu *c); void f_08861A14(Cpu *c); void f_08861BCC(Cpu *c);
void f_08862004(Cpu *c); void f_08863114(Cpu *c); void f_0886469C(Cpu *c); void f_0886A6D4(Cpu *c);
void f_0886B058(Cpu *c); void f_0886B144(Cpu *c); void f_0886DFC4(Cpu *c); void f_0886E3CC(Cpu *c);
void f_088768F0(Cpu *c); void f_0887C408(Cpu *c); void f_08886E18(Cpu *c); void f_08887AFC(Cpu *c);
void f_08891FA0(Cpu *c); void f_0889280C(Cpu *c); void f_088BFDD8(Cpu *c); void f_088C3734(Cpu *c);
void f_088D2B5C(Cpu *c); void f_088D325C(Cpu *c); void f_08947BD0(Cpu *c); void f_08971C70(Cpu *c);
void f_08978D00(Cpu *c); void f_0897B680(Cpu *c); void f_0897B6EC(Cpu *c); void f_0897B72C(Cpu *c);
void f_0898AEEC(Cpu *c); void f_0898AF18(Cpu *c); void f_08991B2C(Cpu *c); void f_08997CB0(Cpu *c);
void f_08999D54(Cpu *c); void f_0899A324(Cpu *c); void f_089ADC14(Cpu *c); void f_089ADC84(Cpu *c);
void f_089ADE08(Cpu *c); void f_089ADE7C(Cpu *c); void f_089CCEC0(Cpu *c); void f_089D8C40(Cpu *c);
void f_089D8D40(Cpu *c); void f_089D9864(Cpu *c); void f_089DA230(Cpu *c); void f_089DA5DC(Cpu *c);
void f_089DBF60(Cpu *c); void f_089DC0A8(Cpu *c); void f_089DC544(Cpu *c); void f_089E04EC(Cpu *c);
void f_089E0540(Cpu *c); void f_089ED540(Cpu *c); void f_089EE210(Cpu *c); void f_089FB6A8(Cpu *c);
void f_089FB928(Cpu *c); void f_089FBA04(Cpu *c); void hle_sceIoClose(Cpu *c); void hle_sceIoRead(Cpu *c);

/* (fighter): fn once 0x08862004 is set or its target (+600) is not at state 1/0/8; else with +123 set
 * it is cleared and the +82 count down: at 0 fn, otherwise (or without +123) 0x08861848. */
static void target_wait_fn(Cpu *c, void (*fn)(Cpu *), uint32_t b0, uint32_t b1, uint32_t b2, uint32_t b3,
                           uint32_t b4, uint32_t b5) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 600);
    c->r[31] = b0; f_08862004(c);
    if (c->r[2] != 0) { ARG(0) = c->r[16]; c->r[31] = b1; fn(c); goto done; }
    ARG(0) = *B(c->r[17] + 4);
    c->r[5] = 1;
    {
        int ok = ARG(0) == c->r[5];
        if (ok) { ARG(0) = *B(c->r[17] + 5); ok = ARG(0) == 0; }
        if (ok) {
            ARG(0) = *B(c->r[17] + 6);
            c->r[5] = 8;
            ok = ARG(0) == c->r[5];
        }
        if (!ok) { ARG(0) = c->r[16]; c->r[31] = b2; fn(c); goto done; }
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 123);
    if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = b5; f_08861848(c); goto done; }
    ARG(0) = (uint32_t)S16(c->r[16] + 82);
    *B(c->r[16] + 123) = 0;
    ARG(0) -= 1;
    c->r[5] = ARG(0) << 16;
    *H(c->r[16] + 82) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
    if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = b3; fn(c); }
    else { ARG(0) = c->r[16]; c->r[31] = b4; f_08861848(c); }
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): 0x08862004; with +77 set: falling state 2 and move 0x28; else when 0x0886A6D4 (0x2E) is
 * set state 3, +77 cleared, the owner nudged 1 toward its facing, 0x08978D00 and 0x08861A14 (owner's
 * +696 set, 0); without +77 0x08861848. */
SFA_FUNC(089753D8, push_owner_1a14) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 92);
    c->r[31] = 0x089753F4u; f_08862004(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = 0x08975408u; f_08861848(c); goto done; }
    ARG(0) = *W(c->r[16] + 100);
    c->r[5] = 0x80000000u;
    ARG(0) &= c->r[5];
    {
        int fall = ARG(0) != 0;
        ARG(0) = 2;
        if (fall) {
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            ARG(0) = c->r[16];
            c->r[5] = 0x28; c->r[31] = 0x0897548Cu; f_088616EC(c);
            goto done;
        }
    }
    ARG(0) = c->r[16];
    c->r[5] = 0x2E; c->r[31] = 0x0897542Cu; f_0886A6D4(c);
    {
        int none = c->r[2] == 0;
        ARG(0) = 3;
        if (none) goto done;
    }
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 77) = 0;
    c->r[5] = (uint32_t)S16(c->r[17] + 18);
    c->r[6] = *B(c->r[16] + 11);
    ARG(0) = 1;
    if (c->r[6] != 0) ARG(0) = 0xFFFFFFFFu;
    ARG(0) = c->r[5] + ARG(0);
    *H(c->r[17] + 18) = (uint16_t)ARG(0);
    ARG(0) = c->r[16]; c->r[31] = 0x08975460u; f_08978D00(c);
    c->r[5] = (uint32_t)S8(c->r[17] + 696);
    ARG(0) = c->r[16];
    c->r[5] = 0 < c->r[5];
    c->r[6] = 0; c->r[31] = 0x08975474u; f_08861A14(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

SFA_FUNC(08991A5C, target_wait_1b2c) { target_wait_fn(c, f_08991B2C, 0x08991A78u, 0x08991A88u, 0x08991AC0u, 0x08991AF8u, 0x08991B08u, 0x08991B18u); }
SFA_FUNC(08997BE0, target_wait_7cb0) { target_wait_fn(c, f_08997CB0, 0x08997BFCu, 0x08997C0Cu, 0x08997C44u, 0x08997C7Cu, 0x08997C8Cu, 0x08997C9Cu); }

/* (obj): unless the round is stopped, first (+6 clear) +6 on, 0x0899A324, +82 2, 0x088768F0 and its
 * colour from the parent's plus +76; later the +82 timer and then reset to state 1/1/0/0/0; then
 * 0x08821424. */
SFA_FUNC(0899A190, flash_then_reset) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(ARG(0) + 88);
    c->r[6] = (uint32_t)S8(0x092E124Du);
    c->r[5] = (uint32_t)S8(0x092E1276u);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[6] | c->r[5];
    *W(c->r[29] + 24) = c->r[31];
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 6);
        int later = ARG(0) != 0;
        ARG(0) += 1;
        if (!later) {
            *B(c->r[16] + 6) = (uint8_t)ARG(0);
            ARG(0) = c->r[16]; c->r[31] = 0x0899A1DCu; f_0899A324(c);
            ARG(0) = 2;
            *H(c->r[16] + 82) = (uint16_t)ARG(0);
            ARG(0) = c->r[16]; c->r[31] = 0x0899A1ECu; f_088768F0(c);
            ARG(0) = *B(c->r[17] + 13);
            c->r[5] = (uint32_t)S8(c->r[16] + 76);
            ARG(0) += c->r[5];
            *B(c->r[16] + 13) = (uint8_t)ARG(0);
        } else {
            ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
            c->r[5] = ARG(0) << 16;
            *H(c->r[16] + 82) = (uint16_t)ARG(0);
            ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
            int left = ARG(0) != 0;
            ARG(0) = 1;
            if (!left) {
                *B(c->r[16]) = (uint8_t)ARG(0);
                *B(c->r[16] + 4) = (uint8_t)ARG(0);
                *B(c->r[16] + 5) = 0;
                *B(c->r[16] + 6) = 0;
                *B(c->r[16] + 7) = 0;
            }
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0899A238u; f_08821424(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj): unless its parent (+88) has +135 set it hops (step on, +1 set, colour +138, x 2, +100 8.5,
 * y -0x3000, floor at y), 0x089D8C40 (0) and 0x088215C4; else 0x089D8D40 (obj, parent), +1 from the
 * parent's and with it 0x088215C4. */
SFA_FUNC(089D6F74, hop_or_follow) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(ARG(0) + 88);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S8(c->r[17] + 135);
    *W(c->r[29] + 24) = c->r[31];
    int follow = ARG(0) != 0;
    ARG(0) = c->r[16];
    if (follow) {
        c->r[5] = c->r[17]; c->r[31] = 0x089D7000u; f_089D8D40(c);
        ARG(0) = *B(c->r[17] + 1);
        *B(c->r[16] + 1) = (uint8_t)ARG(0);
        ARG(0) = *B(c->r[17] + 1);
        if (ARG(0) != 0) { ARG(0) = c->r[16]; c->r[31] = 0x089D701Cu; f_088215C4(c); }
    } else {
        ARG(0) = *B(c->r[16] + 5);
        c->r[5] = 1;
        ARG(0) += 1;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
        ARG(0) = (uint32_t)S8(c->r[16] + 138);
        *B(c->r[16] + 1) = (uint8_t)c->r[5];
        *B(c->r[16] + 13) = (uint8_t)ARG(0);
        ARG(0) = 0x20000;
        *W(c->r[16] + 96) = ARG(0);
        *W(c->r[16] + 104) = 0;
        ARG(0) = 0x88000;
        *W(c->r[16] + 100) = ARG(0);
        c->r[5] = 0xFFFFD000u;
        ARG(0) = (uint32_t)S16(c->r[16] + 22);
        *W(c->r[16] + 108) = c->r[5];
        *H(c->r[16] + 132) = (uint16_t)ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = 0; c->r[31] = 0x089D6FE8u; f_089D8C40(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089D6FF0u; f_088215C4(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj): 1 when its animation frame entry (0x09358BE0 +276 table) gives a new non-zero +121:
 * 0x089D9864 (+121, +138) and +127 from the +300 table; else 0. */
SFA_FUNC(089D8424, frame_pick_9864) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *W(c->r[16] + 28);
    *W(c->r[29] + 20) = c->r[17];
    ARG(0) = *H(ARG(0) + 8);
    c->r[17] = 0x09358BE0u;
    c->r[6] = ARG(0) + ARG(0);
    c->r[5] = *W(c->r[17] + 276);
    ARG(0) += c->r[6];
    ARG(0) <<= 2;
    ARG(0) = c->r[5] + ARG(0);
    c->r[5] = (uint32_t)S8(c->r[16] + 121) & 0xFF;
    ARG(0) = *B(ARG(0) + 1);
    *W(c->r[29] + 24) = c->r[31];
    int same = ARG(0) == c->r[5];
    c->r[5] = ARG(0) << 24;
    c->r[2] = 0;
    if (!same) {
        *B(c->r[16] + 121) = (uint8_t)ARG(0);
        ARG(0) = (uint32_t)((int32_t)c->r[5] >> 24);
        if (ARG(0) != 0) {
            c->r[5] = (uint32_t)S8(c->r[16] + 121);
            c->r[6] = (uint32_t)S8(c->r[16] + 138);
            ARG(0) = c->r[16]; c->r[31] = 0x089D8490u; f_089D9864(c);
            ARG(0) = (uint32_t)S8(c->r[16] + 121);
            c->r[5] = *W(c->r[17] + 300);
            ARG(0) <<= 5;
            ARG(0) = c->r[5] + ARG(0);
            ARG(0) = *B(ARG(0) + 16);
            c->r[2] = 1;
            *B(c->r[16] + 127) = (uint8_t)ARG(0);
        }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj, arg): the state (+4) on, 0x089DBF60, +88 from -+100, 0x089DA230 and 0x089DC0A8 (+24) by
 * 0x092E125B, +171 from the first side's, 0x089CCEC0 for character 0x29, then 0x089DA5DC (obj,
 * arg). */
SFA_FUNC(089DA174, setup_side_a5dc) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = ARG(0);
    ARG(0) = *B(c->r[17] + 4);
    *W(c->r[29] + 16) = c->r[16];
    ARG(0) += 1;
    c->r[16] = c->r[5];
    *B(c->r[17] + 4) = (uint8_t)ARG(0);
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[31];
    ARG(0) = c->r[17]; c->r[31] = 0x089DA1A4u; f_089DBF60(c);
    ARG(0) = *W(c->r[17] + 100);
    c->r[5] = c->r[17] + 0x58;
    ARG(0) = 0 - ARG(0);
    *W(c->r[5]) = ARG(0);
    c->r[18] = 0x092E1228u;
    ARG(0) = (uint32_t)S8(c->r[18] + 51) & 0xFFFF;
    c->r[31] = 0x089DA1D0u; f_089DA230(c);
    c->r[5] = (uint32_t)S8(c->r[18] + 51);
    ARG(0) = c->r[17];
    c->r[5] = (c->r[5] + 0x18) & 0xFFFF;
    c->r[31] = 0x089DA1E4u; f_089DC0A8(c);
    ARG(0) = 0x092E3EA0u;
    c->r[5] = (uint32_t)S8(ARG(0) + 171);
    *B(c->r[17] + 171) = (uint8_t)c->r[5];
    ARG(0) = (uint32_t)S8(ARG(0) + 338);
    c->r[6] = 0x29;
    int other = ARG(0) != c->r[6];
    ARG(0) = c->r[17];
    if (!other) { c->r[31] = 0x089DA20Cu; f_089CCEC0(c); ARG(0) = c->r[17]; }
    c->r[5] = c->r[16]; c->r[31] = 0x089DA218u; f_089DA5DC(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (obj, counter): until the count, step 0 0x089DC544 (obj, counter), step 1 drifting (x +1,
 * y +1/2) until +75 goes negative (then state 2); 0x088219B0 and 0x088215C4; at the count state 2. */
SFA_FUNC(089DD044, until_drift) {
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
            ARG(0) = c->r[16]; c->r[31] = 0x089DD08Cu; f_089DC544(c);
        } else {
            ARG(0) = 1;
            if (c->r[5] == ARG(0)) {
                ARG(0) = *W(c->r[16] + 16);
                c->r[5] = 0x10000;
                c->r[6] = *W(c->r[16] + 20);
                ARG(0) += c->r[5];
                c->r[5] = 0x8000;
                *W(c->r[16] + 16) = ARG(0);
                ARG(0) = c->r[6] + c->r[5];
                c->r[5] = (uint32_t)S8(c->r[16] + 75);
                *W(c->r[16] + 20) = ARG(0);
                if ((int32_t)c->r[5] < 0) {
                    ARG(0) = 2;
                    *B(c->r[16] + 4) = (uint8_t)ARG(0);
                }
            }
        }
        ARG(0) = c->r[16]; c->r[31] = 0x089DD0D4u; f_088219B0(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089DD0DCu; f_088215C4(c);
    } else {
        ARG(0) = 2;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (tail, s0 the file, s1 the size, s7 the record, frame 0xD0): the file read and closed, the
 * record's entry count (+4096) and its entry offsets (+4100..) set from the loaded header; 0
 * returned; s0..s7, fp and ra restored. */
SFA_FUNC(089E29F4, load_index_tail) {
    ARG(0) = c->r[16];
    c->r[6] = c->r[17]; c->r[31] = 0x089E2A00u; hle_sceIoRead(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089E2A08u; hle_sceIoClose(c);
    c->r[8] = *W(c->r[29] + 164);
    ARG(0) = *W(c->r[23] + 24);
    c->r[7] = *W(c->r[29] + 160);
    c->r[16] = c->r[8] + ARG(0);
    c->r[16] += c->r[7];
    c->r[5] = *W(c->r[16] + 20);
    c->r[6] = *W(c->r[16] + 16);
    ARG(0) = 0;
    c->r[5] = c->r[5] - c->r[6] + 1;
    *W(c->r[23] + 4096) = c->r[5];
    c->r[23] = c->r[5];
    c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[23];
    int any = c->r[5] != 0;
    c->r[5] = c->r[16] + 0x20;
    if (any) {
        c->r[6] = c->r[8] + c->r[7];
        do {
            c->r[7] = *W(c->r[16] + 8);
            { int64_t m = (int64_t)(int32_t)c->r[7] * (int32_t)ARG(0); c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32); }
            ARG(0) += 1;
            c->r[7] = (int32_t)ARG(0) < (int32_t)c->r[23];
            c->r[8] = c->lo;
            c->r[8] = c->r[5] + c->r[8];
            *W(c->r[6] + 4100) = c->r[8];
            c->r[6] += 4;
        } while (c->r[7] != 0);
    }
    c->r[2] = 0;
    c->r[16] = *W(c->r[29] + 168);
    c->r[17] = *W(c->r[29] + 172);
    c->r[18] = *W(c->r[29] + 176);
    c->r[19] = *W(c->r[29] + 180);
    c->r[20] = *W(c->r[29] + 184);
    c->r[21] = *W(c->r[29] + 188);
    c->r[22] = *W(c->r[29] + 192);
    c->r[23] = *W(c->r[29] + 196);
    c->r[30] = *W(c->r[29] + 200);
    c->r[31] = *W(c->r[29] + 204);
    c->r[29] += 0xD0;
}

/* (tail, a0 the kind, s1 the index, s0 the arg, frame 0x30): kinds below 2 release the 0x08D52380
 * slot's second handle (0x089ED540, 0x089E0540 twice, its 128 entries through 0x089EE210) and reopen
 * it with 0x089E04EC; s0..s4 and ra restored. */
SFA_FUNC(089E2EBC, slot_release_tail_b) {
    ARG(0) = (int32_t)ARG(0) < 2;
    int low = ARG(0) != 0;
    ARG(0) = 0xA414;
    if (low) {
        { int64_t m = (int64_t)(int32_t)c->r[19] * (int32_t)ARG(0); c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32); }
        c->r[18] = 0x08D52380u;
        c->r[17] = c->lo;
        c->r[19] = c->r[17] + c->r[18];
        ARG(0) = *W(c->r[19] + 4);
        if (ARG(0) != 0) {
            ARG(0) = *W(c->r[19] + 8);
            c->r[20] = c->r[17];
            c->r[31] = 0x089E2F88u; f_089ED540(c);
            ARG(0) = *W(c->r[19]);
            *W(c->r[19] + 8) = 0;
            c->r[31] = 0x089E2F94u; f_089E0540(c);
            ARG(0) = *W(c->r[19] + 4);
            *W(c->r[19]) = 0;
            c->r[31] = 0x089E2FA0u; f_089E0540(c);
            *W(c->r[19] + 4) = 0;
            c->r[17] = 0;
            c->r[18] = c->r[20] + c->r[18];
            do {
                ARG(0) = *W(c->r[18] + 20);
                if (ARG(0) != 0) {
                    ARG(0) = *W(c->r[18] + 24);
                    c->r[31] = 0x089E2FC0u; f_089EE210(c);
                    *W(c->r[18] + 24) = 0;
                }
                c->r[17] += 1;
                ARG(0) = (int32_t)c->r[17] < 128;
                c->r[18] += 0x148;
            } while (ARG(0) != 0);
        }
        ARG(0) = c->r[16]; c->r[31] = 0x089E2FDCu; f_089E04EC(c);
        *W(c->r[19] + 4) = c->r[2];
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[19] = *W(c->r[29] + 28);
    c->r[20] = *W(c->r[29] + 32);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}

/* (a, b, c the three side records): 0x088131E0 (a, b, c), the wait for 0x08E7606C (0x088054F0 (1)
 * each frame), the camera (0x08E75C48..) from 0x092E89DC, 0x088158A4 and 0x0881304C (a, b, c). */
static void three_sides_setup(Cpu *c, uint32_t a, uint32_t b, uint32_t cc, uint32_t base) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[19];
    *W(c->r[29] + 20) = c->r[17];
    c->r[19] = a;
    c->r[18] = b;
    c->r[17] = cc;
    ARG(0) = c->r[19];
    c->r[5] = c->r[18];
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 32) = c->r[31];
    c->r[6] = c->r[17]; c->r[31] = base + 0x40; f_088131E0(c);
    c->r[16] = 0x08E76068u;
    ARG(0) = *B(c->r[16] + 4);
    if (ARG(0) == 0) {
        do {
            ARG(0) = 1; c->r[31] = base + 0x5C; f_088054F0(c);
            ARG(0) = *B(c->r[16] + 4);
        } while (ARG(0) == 0);
    }
    ARG(0) = 0x092F0000u;
    c->r[5] = (uint32_t)S16(ARG(0) - 30244);
    c->r[6] = ARG(0) + 0xFFFF89DCu;
    ARG(0) = 0x08E70000u;
    c->r[7] = (uint32_t)S16(c->r[6] + 2);
    *H(ARG(0) + 23624) = (uint16_t)c->r[5];
    ARG(0) += 0x5C48;
    c->r[5] = (uint32_t)S16(c->r[6] + 4);
    *H(ARG(0) + 2) = (uint16_t)c->r[7];
    *H(ARG(0) + 4) = (uint16_t)c->r[5];
    c->r[31] = base + 0x94; f_088158A4(c);
    ARG(0) = c->r[19];
    c->r[5] = c->r[18];
    c->r[6] = c->r[17]; c->r[31] = base + 0xA4; f_0881304C(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[19] = *W(c->r[29] + 28);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

SFA_FUNC(088132F8, sides_setup_1_3_4) { three_sides_setup(c, 0x092E3EA0u, 0x092E47D0u, 0x092E4C68u, 0x088132F8u); }
SFA_FUNC(088133B8, sides_setup_2_3_4) { three_sides_setup(c, 0x092E4338u, 0x092E47D0u, 0x092E4C68u, 0x088133B8u); }
SFA_FUNC(08813478, sides_setup_1_2_3) { three_sides_setup(c, 0x092E3EA0u, 0x092E4338u, 0x092E47D0u, 0x08813478u); }

/* The 0x09523C60 dialog loop: +8 / +10 set, then each frame its +2 step handler (0x08A07820 table)
 * with the frame's usual calls and the 0x089FE098 message, until the step is 0; 0x0880A39C,
 * 0x08822934, 0x08823304 and its +11 returned. */
SFA_FUNC(08818094, dialog_loop_7820) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 40) = c->r[18];
    c->r[18] = 0x09523C60u;
    ARG(0) = 1;
    *W(c->r[29] + 32) = c->r[16];
    *W(c->r[29] + 36) = c->r[17];
    *B(c->r[18] + 8) = (uint8_t)ARG(0);
    c->r[17] = 0x08A07820u;
    c->r[16] = 0x089FE098u;
    *B(c->r[18] + 10) = (uint8_t)ARG(0);
    *W(c->r[29] + 44) = c->r[31];
    do {
        c->r[31] = 0x088180D4u; f_08818CB8(c);
        c->r[31] = 0x088180DCu; f_08816AE4(c);
        c->r[5] = (uint32_t)S8(c->r[18] + 2) << 2;
        c->r[5] += c->r[17];
        c->r[5] = *W(c->r[5]);
        ARG(0) = c->r[18]; c->r[31] = 0x088180F4u; rt_call_indirect(c, c->r[5]);
        c->r[31] = 0x088180FCu; f_08887AFC(c);
        c->r[31] = 0x08818104u; f_08837690(c);
        c->r[31] = 0x0881810Cu; f_08818CD8(c);
        ARG(0) = c->r[16]; c->r[5] = 2; c->r[6] = 0x78; c->r[7] = 5;
        c->r[8] = 0xB; c->r[31] = 0x08818124u; f_0880A6CC(c);
        c->r[31] = 0x0881812Cu; f_088D2B5C(c);
        c->r[31] = 0x08818134u; f_0880B6CC(c);
        ARG(0) = 1; c->r[31] = 0x0881813Cu; f_088054F0(c);
        ARG(0) = (uint32_t)S8(c->r[18] + 2);
    } while (ARG(0) != 0);
    c->r[31] = 0x08818150u; f_0880A39C(c);
    c->r[31] = 0x08818158u; f_08822934(c);
    c->r[31] = 0x08818160u; f_08823304(c);
    c->r[2] = (uint32_t)S8(c->r[18] + 11);
    c->r[16] = *W(c->r[29] + 32);
    c->r[17] = *W(c->r[29] + 36);
    c->r[18] = *W(c->r[29] + 40);
    c->r[31] = *W(c->r[29] + 44);
    c->r[29] += 0x30;
}

/* The 0x09523C60 dialog loop from step 0: each frame its +2 step handler (0x08A07844 table) with
 * the frame's usual calls and the 0x089FE0B0 message, until the step is 0; then 0x0880A39C,
 * 0x08822934, 0x08823304 and 0x08816F5C. */
SFA_FUNC(088186F8, dialog_loop_7844) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 40) = c->r[18];
    c->r[18] = 0x09523C60u;
    *W(c->r[29] + 32) = c->r[16];
    *W(c->r[29] + 36) = c->r[17];
    c->r[17] = 0x08A07844u;
    c->r[16] = 0x089FE0B0u;
    *B(c->r[18] + 2) = 0;
    *W(c->r[29] + 44) = c->r[31];
    do {
        c->r[31] = 0x08818730u; f_08818CB8(c);
        c->r[31] = 0x08818738u; f_08816AE4(c);
        c->r[5] = (uint32_t)S8(c->r[18] + 2) << 2;
        c->r[5] += c->r[17];
        c->r[5] = *W(c->r[5]);
        ARG(0) = c->r[18]; c->r[31] = 0x08818750u; rt_call_indirect(c, c->r[5]);
        c->r[31] = 0x08818758u; f_08887AFC(c);
        c->r[31] = 0x08818760u; f_08837690(c);
        ARG(0) = c->r[16]; c->r[5] = 2; c->r[6] = 0x88; c->r[7] = 5;
        c->r[8] = 0xB; c->r[31] = 0x08818778u; f_0880A6CC(c);
        c->r[31] = 0x08818780u; f_088D2B5C(c);
        c->r[31] = 0x08818788u; f_08818CD8(c);
        c->r[31] = 0x08818790u; f_0880B6CC(c);
        ARG(0) = 1; c->r[31] = 0x08818798u; f_088054F0(c);
        ARG(0) = (uint32_t)S8(c->r[18] + 2);
    } while (ARG(0) != 0);
    c->r[31] = 0x088187ACu; f_0880A39C(c);
    c->r[31] = 0x088187B4u; f_08822934(c);
    c->r[31] = 0x088187BCu; f_08823304(c);
    c->r[31] = 0x088187C4u; f_08816F5C(c);
    c->r[16] = *W(c->r[29] + 32);
    c->r[17] = *W(c->r[29] + 36);
    c->r[18] = *W(c->r[29] + 40);
    c->r[31] = *W(c->r[29] + 44);
    c->r[29] += 0x30;
}

/* (screen): 0x08823304, 0x0882235C, the page (+4) on with +22 1, two 0x08823338 (1, 0) sprites set
 * up (at 0xF0 / -0x10 with their speeds), then the frame's usual calls and the end of frame. */
SFA_FUNC(0882CA54, screen_two_sprites) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0882CA68u; f_08823304(c);
    c->r[31] = 0x0882CA70u; f_0882235C(c);
    ARG(0) = *H(c->r[16] + 4) + 1;
    c->r[5] = 1;
    *H(c->r[16] + 4) = (uint16_t)ARG(0);
    *H(c->r[16] + 22) = (uint16_t)c->r[5];
    ARG(0) = 1;
    c->r[5] = 0; c->r[31] = 0x0882CA90u; f_08823338(c);
    ARG(0) = c->r[2];
    c->r[5] = 0x00F00000u;
    if (ARG(0) != 0) {
        *W(ARG(0) + 8) = c->r[5];
        *W(ARG(0) + 108) = 0;
        c->r[6] = 0x38;
        *W(ARG(0) + 116) = c->r[5];
        *H(ARG(0) + 26) = (uint16_t)c->r[6];
    }
    ARG(0) = 1;
    c->r[5] = 0; c->r[31] = 0x0882CABCu; f_08823338(c);
    ARG(0) = c->r[2];
    c->r[5] = 0xFFF00000u;
    if (ARG(0) != 0) {
        *W(ARG(0) + 8) = c->r[5];
        c->r[5] = 0x30000;
        *W(ARG(0) + 108) = c->r[5];
        c->r[5] = 0x180000;
        c->r[6] = 0x30;
        *W(ARG(0) + 116) = c->r[5];
        *H(ARG(0) + 26) = (uint16_t)c->r[6];
    }
    c->r[31] = 0x0882CAECu; f_0882DD5C(c);
    c->r[31] = 0x0882CAF4u; f_08837690(c);
    c->r[31] = 0x0882CAFCu; f_088379B8(c);
    c->r[31] = 0x0882CB04u; f_0883771C(c);
    c->r[31] = 0x0882CB0Cu; f_08886E18(c);
    c->r[31] = 0x0882CB14u; f_08887AFC(c);
    c->r[31] = 0x0882CB1Cu; f_0881DF10(c);
    c->r[31] = 0x0882CB24u; f_0880B6CC(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (sprite): set up 0xA0 x 0x82 with layers 7, colours 1 / 0x20 / 0x90 and a 0x84 x 0x10 box, the
 * 0x09524AE8 state reset (0xFF / 0 / 5 / 0), then 0x088432FC. */
SFA_FUNC(08842ED0, sprite_setup_a0_82) {
    c->r[29] -= 0x20;
    c->r[5] = 7;
    *B(ARG(0) + 55) = (uint8_t)c->r[5];
    c->r[6] = 1;
    *B(ARG(0) + 56) = (uint8_t)c->r[5];
    c->r[5] = 0xA0;
    *B(ARG(0) + 93) = (uint8_t)c->r[6];
    c->r[7] = 0x82;
    *B(ARG(0) + 136) = (uint8_t)c->r[5];
    *H(ARG(0) + 6) = (uint16_t)c->r[7];
    *B(ARG(0) + 36) = (uint8_t)c->r[6];
    *B(ARG(0) + 37) = (uint8_t)c->r[6];
    *B(ARG(0) + 38) = (uint8_t)c->r[6];
    c->r[5] = 0x20;
    *B(ARG(0) + 39) = (uint8_t)c->r[6];
    *B(ARG(0) + 42) = (uint8_t)c->r[5];
    *B(ARG(0) + 43) = (uint8_t)c->r[5];
    *B(ARG(0) + 44) = (uint8_t)c->r[5];
    c->r[6] = 0x90;
    *B(ARG(0) + 45) = (uint8_t)c->r[5];
    *B(ARG(0) + 48) = (uint8_t)c->r[6];
    *B(ARG(0) + 49) = (uint8_t)c->r[6];
    *B(ARG(0) + 50) = (uint8_t)c->r[6];
    *B(ARG(0) + 51) = (uint8_t)c->r[6];
    *H(ARG(0) + 12) = 0;
    c->r[5] = 0x84;
    *H(ARG(0) + 24) = 0;
    c->r[6] = 0x10;
    *H(ARG(0) + 14) = (uint16_t)c->r[5];
    *H(ARG(0) + 26) = (uint16_t)c->r[6];
    c->r[5] = 0x09520000u;
    *B(ARG(0) + 130) = 0;
    c->r[6] = c->r[5] + 0x4AE8;
    c->r[7] = 5;
    *B(c->r[6] + 1) = 0;
    c->r[8] = 0xFF;
    *B(c->r[6] + 2) = (uint8_t)c->r[7];
    *B(c->r[5] + 19176) = (uint8_t)c->r[8];
    *W(c->r[29] + 16) = c->r[31];
    *B(c->r[6] + 3) = 0;
    c->r[31] = 0x08842F74u; f_088432FC(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (menu): both sides' records step (0x0889280C at +341 0, 0x08891FA0 at 1); once both are at 2 the
 * page (+8) on. */
SFA_FUNC(08892938, both_sides_ready) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 28) = c->r[19];
    c->r[19] = 0x092E3EA0u;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 24) = c->r[18];
    ARG(0) = (uint32_t)S8(c->r[19] + 341);
    c->r[18] = 0x092E4338u;
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 32) = c->r[31];
    c->r[17] = 2;
    if (ARG(0) == 0) { ARG(0) = c->r[19]; c->r[31] = 0x08892978u; f_0889280C(c); }
    else {
        c->r[5] = 1;
        if (ARG(0) == c->r[5]) { ARG(0) = c->r[19]; c->r[31] = 0x08892994u; f_08891FA0(c); }
    }
    ARG(0) = (uint32_t)S8(c->r[18] + 341);
    c->r[5] = 1;
    if (ARG(0) == 0) { ARG(0) = c->r[18]; c->r[31] = 0x088929A8u; f_0889280C(c); }
    else if (ARG(0) == c->r[5]) { ARG(0) = c->r[18]; c->r[31] = 0x088929C4u; f_08891FA0(c); }
    ARG(0) = (uint32_t)S8(c->r[19] + 341);
    if (ARG(0) == c->r[17]) {
        ARG(0) = (uint32_t)S8(c->r[18] + 341);
        if (ARG(0) == c->r[17]) {
            ARG(0) = *H(c->r[16] + 8) + 1;
            *H(c->r[16] + 8) = (uint16_t)ARG(0);
        }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[19] = *W(c->r[29] + 28);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

/* (obj): below +92 4, 0x088BFDD8 and +12, +14 and +6 scaled by the double at 0x08A3B170. */
SFA_FUNC(088BFB64, scale_12_14_6) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 92);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (int32_t)c->r[5] < 4;
    *W(c->r[29] + 20) = c->r[18];
    *W(c->r[29] + 24) = c->r[19];
    *W(c->r[29] + 28) = c->r[31];
    if (ARG(0) != 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x088BFB94u; f_088BFDD8(c);
        ARG(0) = (uint32_t)S16(c->r[16] + 12); c->r[31] = 0x088BFB9Cu; f_089FB928(c);
        c->r[19] = *W(0x08A3B174u);
        c->r[18] = *W(0x08A3B170u);
        c->r[5] = c->r[3]; c->r[7] = c->r[19]; c->r[6] = c->r[18];
        ARG(0) = c->r[2]; c->r[31] = 0x088BFBBCu; f_089FB6A8(c);
        c->r[5] = c->r[3];
        ARG(0) = c->r[2]; c->r[31] = 0x088BFBC8u; f_089FBA04(c);
        ARG(0) = (uint32_t)S16(c->r[16] + 14);
        *H(c->r[16] + 12) = (uint16_t)c->r[2];
        c->r[31] = 0x088BFBD4u; f_089FB928(c);
        c->r[5] = c->r[3]; c->r[7] = c->r[19]; c->r[6] = c->r[18];
        ARG(0) = c->r[2]; c->r[31] = 0x088BFBE8u; f_089FB6A8(c);
        c->r[5] = c->r[3];
        ARG(0) = c->r[2]; c->r[31] = 0x088BFBF4u; f_089FBA04(c);
        ARG(0) = (uint32_t)S16(c->r[16] + 6);
        *H(c->r[16] + 14) = (uint16_t)c->r[2];
        c->r[31] = 0x088BFC00u; f_089FB928(c);
        c->r[5] = c->r[3]; c->r[7] = c->r[19]; c->r[6] = c->r[18];
        ARG(0) = c->r[2]; c->r[31] = 0x088BFC14u; f_089FB6A8(c);
        c->r[5] = c->r[3];
        ARG(0) = c->r[2]; c->r[31] = 0x088BFC20u; f_089FBA04(c);
        *H(c->r[16] + 6) = (uint16_t)c->r[2];
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[18] = *W(c->r[29] + 20);
    c->r[19] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (obj): the state (+4) on, layer 0 with look 7 and colours (-1, 4), 0x088C3734, x from the
 * 0x08A3C49C table by +3, y 0xD0, +86 0x12, +148 3, +164 cleared and 0x0880AEA8 (0, 0x092D9E48, 0,
 * 0, 0x10). */
SFA_FUNC(088C3630, setup_by_3_aea8) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 32) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 4);
    *H(c->r[16] + 38) = 0;
    ARG(0) += 1;
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    *B(c->r[16] + 11) = 0;
    *B(c->r[16] + 15) = 0;
    *B(c->r[16] + 14) = 0;
    ARG(0) = 0xFFFFFFFFu;
    *B(c->r[16] + 9) = 0;
    c->r[5] = 4;
    *B(c->r[16] + 12) = (uint8_t)ARG(0);
    ARG(0) = 7;
    *B(c->r[16] + 13) = (uint8_t)c->r[5];
    *H(c->r[16] + 24) = (uint16_t)ARG(0);
    *W(c->r[29] + 36) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x088C3680u; f_088C3734(c);
    ARG(0) = *B(c->r[16] + 3);
    c->r[5] = 0x08A3C49Cu;
    ARG(0) += ARG(0);
    ARG(0) += c->r[5];
    ARG(0) = (uint32_t)S16(ARG(0));
    c->r[5] = 0xD0;
    *H(c->r[16] + 18) = (uint16_t)ARG(0);
    ARG(0) = 0x12;
    *H(c->r[16] + 22) = (uint16_t)c->r[5];
    c->r[5] = 3;
    *H(c->r[16] + 86) = (uint16_t)ARG(0);
    *W(c->r[16] + 148) = c->r[5];
    ARG(0) = 0x092E0000u;
    *W(c->r[16] + 164) = 0;
    ARG(0) += 0xFFFF9E00u;
    c->r[5] = *W(ARG(0) + 72);
    ARG(0) = 0; c->r[6] = 0; c->r[7] = 0;
    c->r[8] = 0x10; c->r[31] = 0x088C36D8u; f_0880AEA8(c);
    c->r[16] = *W(c->r[29] + 32);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}

/* (obj): falling (+100 negative) with +193 matching want and its owner within 24 on x (or the
 * owner's +238 set) 0x0886B058 (snd) set goes to fn1; else the +82 count down and at 0 fn2. */
static void near_owner_count(Cpu *c, int want193, uint32_t snd, uint32_t bs, void (*fn1)(Cpu *),
                             uint32_t b1, void (*fn2)(Cpu *), uint32_t b2) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 100);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] >= 0) goto done;
    ARG(0) = (uint32_t)S8(c->r[16] + 193);
    if ((ARG(0) != 0) != want193) goto done;
    ARG(0) = *W(c->r[16] + 92);
    c->r[5] = (uint32_t)S8(ARG(0) + 238);
    if (c->r[5] == 0) {
        c->r[5] = (uint32_t)S16(c->r[16] + 18);
        ARG(0) = (uint32_t)S16(ARG(0) + 18);
        ARG(0) = (uint32_t)((int32_t)((c->r[5] - ARG(0)) << 16) >> 16);
        if ((int32_t)ARG(0) >= 0) ARG(0) = (int32_t)ARG(0) < 25;
        else {
            ARG(0) = (uint32_t)((int32_t)((0 - ARG(0)) << 16) >> 16);
            ARG(0) = (int32_t)ARG(0) < 25;
        }
        int near = ARG(0) != 0;
        ARG(0) = c->r[16];
        if (!near) goto done;
        c->r[5] = snd; c->r[31] = bs; f_0886B058(c);
        if (c->r[2] != 0) { ARG(0) = c->r[16]; c->r[31] = b1; fn1(c); goto done; }
    }
    ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
    c->r[5] = ARG(0) << 16;
    *H(c->r[16] + 82) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
    if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = b2; fn2(c); }
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): with +77 set state 7, airborne, the owner's +698 set, 0x0886B144 (0x58) and a jump by
 * +194 (x from the 0x08A76320 table by facing, +100 6 + +194, y -1/2 - +194 / 64); else
 * 0x08947BD0. */
SFA_FUNC(0894514C, jump_by_194_b) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) { ARG(0) = c->r[16]; c->r[31] = 0x0894516Cu; f_08947BD0(c); }
    else {
        ARG(0) = 7;
        c->r[5] = 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 73) = (uint8_t)c->r[5];
        ARG(0) = *W(c->r[16] + 92);
        *B(c->r[16] + 77) = 0;
        *B(ARG(0) + 698) = (uint8_t)c->r[5];
        ARG(0) = c->r[16];
        c->r[5] = 0x58; c->r[31] = 0x0894519Cu; f_0886B144(c);
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        c->r[6] = c->r[5] << 2;
        ARG(0) = 0x08A76320u + c->r[6];
        c->r[6] = c->r[5] << 16;
        c->r[7] = 0x60000;
        ARG(0) = *W(ARG(0));
        c->r[6] += c->r[7];
        c->r[5] <<= 10;
        *W(c->r[16] + 100) = c->r[6];
        c->r[6] = 0xFFFF8000u;
        *W(c->r[16] + 104) = 0;
        c->r[5] = c->r[6] - c->r[5];
        c->r[6] = *B(c->r[16] + 11);
        *W(c->r[16] + 108) = c->r[5];
        if (c->r[6] != 0) ARG(0) = 0 - ARG(0);
        *W(c->r[16] + 96) = ARG(0);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): unless +77 is negative it moves (x by its speed, y at +102 plus +77) with 0x088219B0; else
 * the step (+5) on, the parent's +912 set, +82 64, y at +102, x speed tripled, 0x08971C70 and the
 * parent's 0x0886E3CC (8, 16); then 0x088215C4. */
SFA_FUNC(08970644, move_or_burst) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(c->r[16] + 88);
    c->r[5] = (uint32_t)S8(c->r[16] + 77);
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16] + 0x64;
    if ((int32_t)c->r[5] >= 0) {
        c->r[6] = *W(c->r[16] + 16);
        c->r[7] = *W(c->r[16] + 96);
        c->r[6] += c->r[7];
        *W(c->r[16] + 16) = c->r[6];
        c->r[6] = (uint32_t)S16(ARG(0) + 2);
        ARG(0) = c->r[16];
        c->r[5] += c->r[6];
        *H(c->r[16] + 22) = (uint16_t)c->r[5];
        c->r[31] = 0x0897068Cu; f_088219B0(c);
    } else {
        c->r[5] = *B(c->r[16] + 5);
        c->r[6] = 1;
        c->r[5] += 1;
        *B(c->r[16] + 5) = (uint8_t)c->r[5];
        c->r[5] = c->r[17] + 0x390;
        *B(c->r[5]) = (uint8_t)c->r[6];
        c->r[5] = 0x40;
        *H(c->r[16] + 82) = (uint16_t)c->r[5];
        c->r[5] = *W(c->r[16] + 96);
        ARG(0) = (uint32_t)S16(ARG(0) + 2);
        c->r[6] = c->r[5] + c->r[5];
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        ARG(0) = c->r[5] + c->r[6];
        *W(c->r[16] + 96) = ARG(0);
        ARG(0) = c->r[16]; c->r[31] = 0x089706D4u; f_08971C70(c);
        ARG(0) = c->r[17];
        c->r[5] = 8; c->r[6] = 0x10; c->r[31] = 0x089706E4u; f_0886E3CC(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089706ECu; f_088215C4(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): the state (+7) on, facing from +697, +235 set, 0x08863114; then 0x0897B6EC when the
 * +836 flag is set (and, without +373, 0x0897B72C is set), else 0x0897B680 (always with +193). */
SFA_FUNC(0897B5A4, pick_b680_b6ec) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = (uint32_t)S8(c->r[16] + 697);
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = 1;
    *B(c->r[16] + 11) = (uint8_t)c->r[5];
    *B(c->r[16] + 235) = (uint8_t)ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x0897B5D8u; f_08863114(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 193);
    if (ARG(0) != 0) { ARG(0) = c->r[16]; c->r[31] = 0x0897B670u; f_0897B680(c); goto done; }
    ARG(0) = (uint32_t)S8(c->r[16] + 373);
    {
        int set = ARG(0) != 0;
        ARG(0) = c->r[16] + 0x334;
        if (set) {
            ARG(0) = (uint32_t)S8(ARG(0) + 8);
            if (ARG(0) != 0) { ARG(0) = c->r[16]; c->r[31] = 0x0897B660u; f_0897B6EC(c); }
            else { ARG(0) = c->r[16]; c->r[31] = 0x0897B650u; f_0897B680(c); }
            goto done;
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0897B5F8u; f_0897B72C(c);
    {
        int none = c->r[2] == 0;
        ARG(0) = c->r[16] + 0x334;
        if (none) { ARG(0) = c->r[16]; c->r[31] = 0x0897B634u; f_0897B680(c); goto done; }
    }
    ARG(0) = (uint32_t)S8(ARG(0) + 8);
    if (ARG(0) != 0) { ARG(0) = c->r[16]; c->r[31] = 0x0897B624u; f_0897B6EC(c); }
    else { ARG(0) = c->r[16]; c->r[31] = 0x0897B614u; f_0897B680(c); }
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): without +77 0x08861848, 0x08861BCC and 0x0886DFC4; with it cleared, the state (+7) on,
 * +282 set, a hop (x 2 with step -5/256 by facing, +100 4, y -0x5000), 0x0886B144 (0x22, or 0x23
 * at +192 2) and 0x0886163C (0x14). */
SFA_FUNC(089801F0, hop_b144_22) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x08980210u; f_08861848(c);
        ARG(0) = c->r[16]; c->r[31] = 0x08980218u; f_08861BCC(c);
        ARG(0) = c->r[16]; c->r[31] = 0x08980220u; f_0886DFC4(c);
    } else {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 1;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 77) = 0;
        *B(c->r[16] + 282) = (uint8_t)c->r[5];
        ARG(0) = 0x20000;
        c->r[5] = 0xFFFFFB00u;
        *W(c->r[16] + 96) = ARG(0);
        *W(c->r[16] + 104) = c->r[5];
        ARG(0) = 0x40000;
        *W(c->r[16] + 100) = ARG(0);
        c->r[5] = 0xFFFFB000u;
        ARG(0) = *B(c->r[16] + 11);
        *W(c->r[16] + 108) = c->r[5];
        if (ARG(0) != 0) {
            ARG(0) = 0xFFFE0000u;
            c->r[5] = 0x500;
            *W(c->r[16] + 96) = ARG(0);
            *W(c->r[16] + 104) = c->r[5];
        }
        c->r[5] = (uint32_t)S8(c->r[16] + 192);
        ARG(0) = 0x22;
        c->r[6] = 2;
        if (c->r[5] == c->r[6]) ARG(0) = 0x23;
        c->r[5] = ARG(0);
        ARG(0) = c->r[16]; c->r[31] = 0x08980298u; f_0886B144(c);
        ARG(0) = c->r[16];
        c->r[5] = 0x14; c->r[31] = 0x089802A4u; f_0886163C(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): with +77 and +832 set (+262 cleared) 0x0898AF18 at 2 or 0x0898AEEC; else with +76 it is
 * cleared and one of four 0x08A95764 sounds by 0x08821368; then +75's top bit gives 0x0886E3CC (0, 1)
 * and 0x0886469C, else 0x08861848. */
SFA_FUNC(0898B7D4, hit_sound_or) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = *W(c->r[16] + 832);
        *B(c->r[16] + 262) = 0;
        if (ARG(0) != 0) {
            c->r[5] = 2;
            if (ARG(0) == c->r[5]) { ARG(0) = c->r[16]; c->r[31] = 0x0898B810u; f_0898AF18(c); }
            else { ARG(0) = c->r[16]; c->r[31] = 0x0898B820u; f_0898AEEC(c); }
            goto done;
        }
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 76);
    if (ARG(0) != 0) {
        *B(c->r[16] + 76) = 0;
        c->r[17] = (uint32_t)S8(c->r[16] + 337);
        c->r[31] = 0x0898B840u; f_08821368(c);
        ARG(0) = c->r[2] & 3;
        c->r[5] = 0x08A95764u;
        ARG(0) += ARG(0);
        ARG(0) += c->r[5];
        c->r[6] = *H(ARG(0));
        ARG(0) = c->r[16];
        c->r[5] = c->r[17]; c->r[31] = 0x0898B864u; f_0887C408(c);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 75) & 0x80;
    {
        int hit = ARG(0) != 0;
        ARG(0) = c->r[16];
        if (hit) {
            c->r[5] = 0; c->r[6] = 1; c->r[31] = 0x0898B880u; f_0886E3CC(c);
            ARG(0) = c->r[16]; c->r[31] = 0x0898B888u; f_0886469C(c);
        } else { c->r[31] = 0x0898B898u; f_08861848(c); }
    }
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj, link): without the link's +0 the state (+4) on; else unless 0x08999D54 (obj, linked +88) is
 * set the +82 timer: when out it moves (without +77 negative), 0x088219B0 and its colour from the
 * linked one's plus +76 with 0x08821384; freed (0x08821424) once +82 is negative. */
SFA_FUNC(08999C34, linked_timer) {
    c->r[29] -= 0x20;
    c->r[6] = *B(c->r[5]);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = c->r[5];
    if (c->r[6] == 0) {
        ARG(0) = *B(c->r[16] + 4) + 1;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
        goto done;
    }
    c->r[17] = *W(c->r[17] + 88);
    ARG(0) = c->r[16];
    c->r[5] = c->r[17]; c->r[31] = 0x08999C74u; f_08999D54(c);
    if (c->r[2] == 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
        c->r[5] = ARG(0) << 16;
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
        ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
        if ((int32_t)ARG(0) < 0) {
            ARG(0) = (uint32_t)S8(c->r[16] + 77);
            if ((int32_t)ARG(0) >= 0) {
                ARG(0) = *W(c->r[16] + 16);
                c->r[5] = *W(c->r[16] + 96);
                ARG(0) += c->r[5];
                *W(c->r[16] + 16) = ARG(0);
            }
            ARG(0) = c->r[16]; c->r[31] = 0x08999CBCu; f_088219B0(c);
            c->r[5] = *B(c->r[17] + 13);
            c->r[6] = (uint32_t)S8(c->r[16] + 76);
            ARG(0) = c->r[16];
            c->r[5] += c->r[6];
            *B(c->r[16] + 13) = (uint8_t)c->r[5];
            c->r[31] = 0x08999CD4u; f_08821384(c);
        }
    }
    ARG(0) = (uint32_t)S16(c->r[16] + 82);
    if ((int32_t)ARG(0) < 0) { ARG(0) = c->r[16]; c->r[31] = 0x08999CE8u; f_08821424(c); }
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

SFA_FUNC(089ADAC4, near_owner_5e) { near_owner_count(c, 0, 0x5E, 0x089ADB34u, f_089ADC14, 0x089ADB68u, f_089ADC84, 0x089ADB80u); }
SFA_FUNC(089ADCB8, near_owner_5f) { near_owner_count(c, 1, 0x5F, 0x089ADD28u, f_089ADE08, 0x089ADD5Cu, f_089ADE7C, 0x089ADD74u); }

/* (fighter): by its +236 kind (0x08A017B0 table): 0..2 and 9 yes; 3 / 4 yes unless +386 is negative;
 * 5 0x088D325C unless +386 is positive, 6 unless it is set; 7 yes with +254 set (+235 cleared);
 * else no. */
SFA_FUNC(089B57E8, kind_allows) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 236);
    *W(c->r[29] + 16) = c->r[31];
    c->r[6] = c->r[5] < 0xAu;
    int no = 1;
    if (c->r[6] != 0) {
        uint32_t k = c->r[5];
        c->r[5] <<= 2;
        c->r[1] = *W(0x08A00000u + c->r[5] + 6064);
        switch (k) {
        case 0: case 1: case 2: case 9:
            c->r[2] = 1; no = 0;
            break;
        case 3: case 4:
            ARG(0) = (uint32_t)S8(ARG(0) + 386);
            if ((int32_t)ARG(0) >= 0) { c->r[2] = 1; no = 0; }
            break;
        case 5:
            c->r[5] = (uint32_t)S8(ARG(0) + 386);
            if ((int32_t)c->r[5] <= 0) { c->r[31] = 0x089B5878u; f_088D325C(c); no = 0; }
            break;
        case 6:
            c->r[5] = (uint32_t)S8(ARG(0) + 386);
            if (c->r[5] == 0) { c->r[31] = 0x089B5898u; f_088D325C(c); no = 0; }
            break;
        case 7:
            c->r[5] = (uint32_t)S8(ARG(0) + 254);
            if (c->r[5] != 0) { *B(ARG(0) + 235) = 0; c->r[2] = 1; no = 0; }
            break;
        default:
            break;
        }
    }
    if (no) c->r[2] = 0;
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}
