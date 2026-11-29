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
void f_088099D4(Cpu *c); void f_08809FE8(Cpu *c); void f_0880A6CC(Cpu *c); void f_0880E788(Cpu *c);
void f_08816F5C(Cpu *c); void f_08821330(Cpu *c); void f_088215C4(Cpu *c); void f_0882196C(Cpu *c);
void f_088219B0(Cpu *c); void f_08821AA8(Cpu *c); void f_0882222C(Cpu *c); void f_08822934(Cpu *c);
void f_08822B88(Cpu *c); void f_08822EAC(Cpu *c); void f_08822EE4(Cpu *c); void f_08823304(Cpu *c);
void f_08823338(Cpu *c); void f_088233BC(Cpu *c); void f_0882DD5C(Cpu *c); void f_0882E228(Cpu *c);
void f_08837098(Cpu *c); void f_08848654(Cpu *c); void f_088486CC(Cpu *c); void f_088616EC(Cpu *c);
void f_08861724(Cpu *c); void f_08861848(Cpu *c); void f_08862004(Cpu *c); void f_0886AAE8(Cpu *c);
void f_0886AD68(Cpu *c); void f_0886B144(Cpu *c); void f_0886B250(Cpu *c); void f_0886B2DC(Cpu *c);
void f_0886B68C(Cpu *c); void f_0886B880(Cpu *c); void f_0886B954(Cpu *c); void f_0886DDCC(Cpu *c);
void f_0886DEC8(Cpu *c); void f_0886E3CC(Cpu *c); void f_0887C408(Cpu *c); void f_0887C4CC(Cpu *c);
void f_0887C6E4(Cpu *c); void f_0887CD7C(Cpu *c); void f_0887CE20(Cpu *c); void f_0887DD30(Cpu *c);
void f_0887DEE4(Cpu *c); void f_08886C98(Cpu *c); void f_08887798(Cpu *c); void f_088B9F50(Cpu *c);
void f_088D2B54(Cpu *c); void f_088D2E04(Cpu *c); void f_088D2E54(Cpu *c); void f_088D31EC(Cpu *c);
void f_088D35D0(Cpu *c); void f_088D36D0(Cpu *c); void f_088D392C(Cpu *c); void f_088D3B18(Cpu *c);
void f_088D3EC0(Cpu *c); void f_088D68C8(Cpu *c); void f_088DC48C(Cpu *c); void f_088DDC30(Cpu *c);
void f_088E3F98(Cpu *c); void f_088E3FD0(Cpu *c); void f_08903360(Cpu *c); void f_089033D4(Cpu *c);
void f_089049E4(Cpu *c); void f_0894CAF4(Cpu *c); void f_08950E50(Cpu *c); void f_08950EC4(Cpu *c);
void f_089524C4(Cpu *c); void f_08956840(Cpu *c); void f_08956880(Cpu *c); void f_0896CA44(Cpu *c);
void f_0897F9D0(Cpu *c); void f_08982394(Cpu *c); void f_08985514(Cpu *c); void f_08985550(Cpu *c);
void f_08985594(Cpu *c); void f_089855D4(Cpu *c); void f_08987440(Cpu *c); void f_0899102C(Cpu *c);
void f_089930FC(Cpu *c); void f_08997584(Cpu *c); void f_089A4D58(Cpu *c); void f_089A84DC(Cpu *c);
void f_089ACB8C(Cpu *c); void f_089C9A50(Cpu *c); void f_089CA098(Cpu *c); void f_089CA224(Cpu *c);
void f_089CEFC8(Cpu *c); void f_089CF024(Cpu *c); void f_089D8EF4(Cpu *c); void f_089DD414(Cpu *c);
void f_089DD960(Cpu *c); void f_089E04EC(Cpu *c); void f_089E0540(Cpu *c); void f_089E0B64(Cpu *c);
void f_089ED540(Cpu *c); void f_089EE210(Cpu *c); void f_089F33E4(Cpu *c); void hle_sceKernelSignalSema(Cpu *c);
void hle_sceKernelWaitSema(Cpu *c);

/* (fighter): fn1, fn2; landing (negative) stops the climb; its +820 frame count: at 0 the +821 step
 * on (mod 8) with +822 lowered by +824, and at 256 or below the state (+7) on with +822 256; then
 * fn3. */
static void sink_steps(Cpu *c, void (*fn1)(Cpu *), uint32_t b1, void (*fn2)(Cpu *), uint32_t b2,
                       void (*fn3)(Cpu *), uint32_t b3) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = b1; fn1(c);
    ARG(0) = c->r[16]; c->r[31] = b2; fn2(c);
    int neg = (int32_t)c->r[2] < 0;
    ARG(0) = c->r[16] + 0x334;
    if (neg) { *W(c->r[16] + 108) = 0; *W(c->r[16] + 100) = 0; }
    c->r[5] = *B(ARG(0)) - 1;
    *B(ARG(0)) = (uint8_t)c->r[5];
    c->r[5] &= 0xFF;
    if (c->r[5] == 0) {
        c->r[5] = *B(ARG(0) + 1);
        c->r[6] = (uint32_t)S16(ARG(0) + 2);
        c->r[5] += 1;
        *B(ARG(0) + 1) = (uint8_t)c->r[5];
        c->r[5] = (uint32_t)S16(ARG(0) + 4);
        c->r[7] = *B(ARG(0) + 1);
        c->r[5] = c->r[6] - c->r[5];
        c->r[6] = c->r[7] & 7;
        *H(ARG(0) + 2) = (uint16_t)c->r[5];
        *B(ARG(0) + 1) = (uint8_t)c->r[6];
        c->r[5] = (uint32_t)S16(ARG(0) + 2);
        c->r[5] = (int32_t)c->r[5] < 257;
        if (c->r[5] != 0) {
            c->r[5] = *B(c->r[16] + 7);
            c->r[6] = 0x100;
            c->r[5] += 1;
            *B(c->r[16] + 7) = (uint8_t)c->r[5];
            *H(ARG(0) + 2) = (uint16_t)c->r[6];
        }
        ARG(0) = c->r[16]; c->r[31] = b3; fn3(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (tail, a0 the row, a1 / a3 the cursor values, s0 the menu, s2 the row): rows 0..2 step the value
 * (+6) by a0 (doubled at row 3), sound 0x38, then the menu's texts drawn; s0..s3 and ra restored
 * from the 0x30 frame. */
SFA_FUNC(08849CF0, menu_row_tail) {
    c->r[6] = (int32_t)c->r[6] < 3;
    int low = c->r[6] != 0;
    c->r[6] = 3;
    int skip_store = 0;
    if (low) {
        int diff = c->r[7] != c->r[5];
        ARG(0) = c->r[7] + ARG(0);
        if (!diff) *B(c->r[16] + 6) = (uint8_t)ARG(0);
        ARG(0) = 6;
    } else {
        if (c->r[7] == c->r[6]) ARG(0) += ARG(0);
        else if (c->r[7] != c->r[5]) { ARG(0) = 6; skip_store = 1; }
        else ARG(0) += ARG(0);
        if (!skip_store) {
            ARG(0) = c->r[7] + ARG(0);
            *B(c->r[16] + 6) = (uint8_t)ARG(0);
            ARG(0) = 6;
        }
    }
    c->r[5] = 0x38;
    c->r[6] = 0xC0; c->r[31] = 0x08849D48u; f_0887C4CC(c);
    ARG(0) = 0x08A10000u;
    c->r[5] = 6;
    ARG(0) += 0x36E4; c->r[31] = 0x08849D58u; f_08848654(c);
    ARG(0) = 0x08A10000u;
    c->r[5] = *B(c->r[16] + 22);
    c->r[17] = ARG(0) + 0x372C;
    c->r[6] = *B(c->r[16] + 4);
    ARG(0) = c->r[17]; c->r[31] = 0x08849D70u; f_088486CC(c);
    c->r[5] = *B(c->r[16] + 22);
    c->r[6] = *B(c->r[16] + 6);
    ARG(0) = c->r[17] + 8; c->r[31] = 0x08849D80u; f_088486CC(c);
    ARG(0) = c->r[18] << 3;
    c->r[5] = c->r[17] + 0x10;
    ARG(0) += c->r[5];
    c->r[5] = *B(c->r[16] + 22);
    c->r[6] = *B(c->r[16] + 12); c->r[31] = 0x08849D98u; f_088486CC(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[19] = *W(c->r[29] + 28);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

/* (obj): its +18 frame count; at the end the step (+5) on, +16 cleared and its five sparks (+32 on,
 * 16 apart) set from the 0x08A25998 offsets; else 0x08886C98. */
SFA_FUNC(088869CC, sparks_5998) {
    c->r[29] -= 0x20;
    c->r[5] = ARG(0) + 0x12;
    c->r[6] = (uint32_t)S8(c->r[5]) - 1;
    c->r[7] = c->r[6] << 24;
    *B(c->r[5]) = (uint8_t)c->r[6];
    c->r[5] = (uint32_t)((int32_t)c->r[7] >> 24);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)c->r[5] < 0) {
        c->r[5] = *B(ARG(0) + 5);
        *H(ARG(0) + 16) = 0;
        c->r[5] += 1;
        *B(ARG(0) + 5) = (uint8_t)c->r[5];
        c->r[7] = ARG(0) + 0x20;
        ARG(0) = 0x08A25998u;
        c->r[6] = 0;
        c->r[5] = 1;
        do {
            c->r[8] = c->r[6] << 1;
            c->r[8] += c->r[8];
            *B(c->r[7] + 1) = (uint8_t)c->r[5];
            c->r[8] += ARG(0);
            c->r[9] = (uint32_t)S16(c->r[8]);
            c->r[6] += 1;
            *H(c->r[7] + 2) = (uint16_t)c->r[9];
            c->r[8] = (uint32_t)S16(c->r[8] + 2);
            c->r[6] = (uint32_t)((int32_t)(c->r[6] << 16) >> 16);
            *H(c->r[7] + 4) = (uint16_t)c->r[8];
            c->r[8] = (int32_t)c->r[6] < 5;
            c->r[7] += 0x10;
        } while (c->r[8] != 0);
    } else { c->r[31] = 0x08886A60u; f_08886C98(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* The two fighters' 0x08887798 colours (0x48 / 0x118): in mode 7 with 0x092E12A1 5 and 0x092E1260 3
 * by the third side's +92 (order by 0x08E75945 2); otherwise for 0x092E12B0 and 0x092E12B4. */
SFA_FUNC(088876C0, fighter_colours) {
    c->r[29] -= 0x20;
    ARG(0) = 0x08E75910u;
    c->r[6] = (uint32_t)S8(ARG(0) + 114);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = 0x092E0000u;
    c->r[5] = 7;
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] += 0x1228;
    int normal = 1;
    if (c->r[6] == c->r[5]) {
        c->r[5] = (uint32_t)S8(c->r[16] + 79);
        c->r[6] = 5;
        if (c->r[5] == c->r[6]) {
            c->r[5] = (uint32_t)S16(c->r[16] + 56);
            c->r[6] = 3;
            int three = c->r[5] == c->r[6];
            c->r[16] = 0x092E0000u;
            if (!three) goto done;
            c->r[5] = (uint32_t)S8(ARG(0) + 53);
            c->r[16] += 0x47D0;
            c->r[6] = 2;
            int two = c->r[5] == c->r[6];
            ARG(0) = *W(c->r[16] + 92);
            if (two) {
                c->r[5] = 0x118; c->r[31] = 0x08887724u; f_08887798(c);
                ARG(0) = c->r[16];
                c->r[5] = 0x48; c->r[31] = 0x08887730u; f_08887798(c);
            } else {
                c->r[5] = 0x48; c->r[31] = 0x08887740u; f_08887798(c);
                ARG(0) = c->r[16];
                c->r[5] = 0x118; c->r[31] = 0x0888774Cu; f_08887798(c);
            }
            goto done;
        }
        normal = 0;
        ARG(0) = *W(c->r[16] + 136);
    }
    if (normal) ARG(0) = *W(c->r[16] + 136);
    c->r[5] = 0x48; c->r[31] = 0x08887760u; f_08887798(c);
    ARG(0) = *W(c->r[16] + 140);
    c->r[5] = 0x118; c->r[31] = 0x0888776Cu; f_08887798(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

SFA_FUNC(08902DFC, sink_steps_3360) { sink_steps(c, f_089033D4, 0x08902E10u, f_089049E4, 0x08902E18u, f_08903360, 0x08902E94u); }

/* (fighter): unless +77 is negative the state (+7) on, 0x0882E228, the owner's +1 set, 0x0887DD30
 * (0x14) keeping the owner, a hop (x 9 step -0.5, +100 7, y -0x6000, airborne) and 0x0886E3CC
 * (10, 8); then 0x08861848. */
SFA_FUNC(08925268, hop_dd30_14) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 24) = c->r[18];
    c->r[18] = *W(ARG(0) + 92);
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = c->r[18];
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 28) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] >= 0) {
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[31] = 0x089252A4u; f_0882E228(c);
        ARG(0) = 1;
        *B(c->r[18] + 1) = (uint8_t)ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = 0x14; c->r[31] = 0x089252B8u; f_0887DD30(c);
        *W(c->r[16] + 92) = c->r[17];
        ARG(0) = 0x90000;
        c->r[5] = 0xFFFF8000u;
        *W(c->r[16] + 96) = ARG(0);
        *W(c->r[16] + 104) = c->r[5];
        ARG(0) = 0x70000;
        c->r[5] = 0xFFFFA000u;
        *W(c->r[16] + 100) = ARG(0);
        ARG(0) = 1;
        *W(c->r[16] + 108) = c->r[5];
        *B(c->r[16] + 73) = (uint8_t)ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = 0xA; c->r[6] = 8; c->r[31] = 0x089252F4u; f_0886E3CC(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089252FCu; f_08861848(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (fighter): with 0x0894CAF4 set state 6, +78 -1 and move 0x54; else unless the owner's +702 is set,
 * 0x0886AD68 (+194 + 0xC4) set steps the state (+7) on with 0x0887CD7C, move +194 * 2 + 0x56 and
 * 0x0886DEC8; otherwise 0x08861848. */
SFA_FUNC(0894B45C, check_move54) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 92);
    c->r[31] = 0x0894B478u; f_0894CAF4(c);
    int set = c->r[2] != 0;
    ARG(0) = 6;
    if (set) {
        c->r[5] = 0xFFFFFFFFu;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 78) = (uint8_t)c->r[5];
        ARG(0) = c->r[16];
        c->r[5] = 0x54; c->r[31] = 0x0894B498u; f_088616EC(c);
        goto done;
    }
    ARG(0) = (uint32_t)S8(c->r[17] + 702);
    if (ARG(0) == 0) {
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        ARG(0) = c->r[16];
        c->r[5] += 0xC4; c->r[31] = 0x0894B4BCu; f_0886AD68(c);
        if (c->r[2] != 0) {
            c->r[5] = *B(c->r[16] + 7);
            ARG(0) = c->r[16];
            c->r[5] += 1;
            *B(c->r[16] + 7) = (uint8_t)c->r[5];
            c->r[31] = 0x0894B4E4u; f_0887CD7C(c);
            c->r[5] = (uint32_t)S8(c->r[16] + 194);
            ARG(0) = c->r[16];
            c->r[5] = ((c->r[5] << 1) + 0x56) & 0xFFFF;
            c->r[31] = 0x0894B4FCu; f_088616EC(c);
            ARG(0) = c->r[16]; c->r[31] = 0x0894B504u; f_0886DEC8(c);
            goto done;
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0894B4CCu; f_08861848(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

SFA_FUNC(089508C4, sink_steps_0e50) { sink_steps(c, f_08950EC4, 0x089508D8u, f_089524C4, 0x089508E0u, f_08950E50, 0x0895095Cu); }

/* (fighter): with +75 negative the state (+7) on, sound 0x225 and move 0x14; else 0x0886E3CC (…, 4)
 * for itself and its owner from the 0x08A82F54 pair by +194, 0x08956840 and 0x08861848. */
SFA_FUNC(089551C0, hit_or_e3cc) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S8(c->r[16] + 337);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[16];
        c->r[6] = 0x225; c->r[31] = 0x089551F8u; f_0887C408(c);
        ARG(0) = c->r[16];
        c->r[5] = 0x14; c->r[31] = 0x08955204u; f_088616EC(c);
    } else {
        ARG(0) = (uint32_t)S8(c->r[16] + 194);
        c->r[17] = 0x08A82F54u;
        ARG(0) += c->r[17];
        c->r[5] = *B(ARG(0));
        ARG(0) = c->r[16];
        c->r[6] = 4; c->r[31] = 0x0895522Cu; f_0886E3CC(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 194);
        c->r[5] = *W(c->r[16] + 92);
        ARG(0) += c->r[17];
        c->r[6] = *B(ARG(0) + 1);
        ARG(0) = c->r[5];
        c->r[5] = c->r[6];
        c->r[6] = 4; c->r[31] = 0x0895524Cu; f_0886E3CC(c);
        ARG(0) = c->r[16]; c->r[31] = 0x08955254u; f_08956840(c);
        ARG(0) = c->r[16]; c->r[31] = 0x0895525Cu; f_08861848(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): 0x08956840, 0x08956880; its +831 count down (at 0 the state (+7) on, grounded at the
 * floor); else landing at the floor does the same; then 0x08861848. */
SFA_FUNC(089555DC, count_or_land) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089555F0u; f_08956840(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089555F8u; f_08956880(c);
    c->r[5] = c->r[16] + 0x334;
    ARG(0) = (uint32_t)S8(c->r[5] + 3);
    int zero = ARG(0) == 0;
    ARG(0) -= 1;
    if (!zero) {
        c->r[6] = ARG(0) << 24;
        *B(c->r[5] + 3) = (uint8_t)ARG(0);
        ARG(0) = (uint32_t)((int32_t)c->r[6] >> 24);
        if (ARG(0) == 0) {
            ARG(0) = *B(c->r[16] + 7);
            c->r[5] = (uint32_t)S16(c->r[16] + 132);
            ARG(0) += 1;
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            *B(c->r[16] + 73) = 0;
            *H(c->r[16] + 22) = (uint16_t)c->r[5];
            ARG(0) = c->r[16]; c->r[31] = 0x08955658u; f_08861848(c);
            goto done;
        }
    }
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (c->r[5] == 0) {
        c->r[5] = *B(c->r[16] + 7);
        *B(c->r[16] + 73) = 0;
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        ARG(0) = c->r[16]; c->r[31] = 0x08955680u; f_08861848(c);
    }
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): moving back the state (+7) on with step -0x6000; else 0x08956840 and on +123 (cleared),
 * with its owner grounded and +117 not 0xFF: +112 negative the same, else state 7 with +235 set;
 * then 0x08861848. */
SFA_FUNC(08955704, owner_check_step) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 96);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 0xFFFFA000u;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *W(c->r[16] + 104) = c->r[5];
    } else {
        ARG(0) = c->r[16]; c->r[31] = 0x0895573Cu; f_08956840(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 123);
        if (ARG(0) != 0) {
            ARG(0) = *W(c->r[16] + 92);
            *B(c->r[16] + 123) = 0;
            c->r[5] = (uint32_t)S8(ARG(0) + 73);
            if (c->r[5] == 0) {
                c->r[5] = *B(ARG(0) + 117);
                c->r[6] = 0xFF;
                if (c->r[5] != c->r[6]) {
                    ARG(0) = (uint32_t)S16(ARG(0) + 112);
                    int pos = (int32_t)ARG(0) >= 0;
                    ARG(0) = 7;
                    if (!pos) {
                        ARG(0) = *B(c->r[16] + 7);
                        c->r[5] = 0xFFFFA000u;
                        ARG(0) += 1;
                        *B(c->r[16] + 7) = (uint8_t)ARG(0);
                        *W(c->r[16] + 104) = c->r[5];
                    } else {
                        c->r[5] = 1;
                        *B(c->r[16] + 7) = (uint8_t)ARG(0);
                        *B(c->r[16] + 235) = (uint8_t)c->r[5];
                    }
                }
            }
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089557A4u; f_08861848(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): with +386 set 0x0896CA44; else reset to state 1/0/7/0 (+236 11, +235 set, +194 2,
 * facing from +697, the owner's +127 0x15, +573 0x19), move 0x31 and +777 set. */
SFA_FUNC(0896C9A4, reset_m31_ca44) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 386);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) { ARG(0) = c->r[16]; c->r[31] = 0x0896CA30u; f_0896CA44(c); }
    else {
        ARG(0) = 1;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
        ARG(0) = 7;
        *B(c->r[16] + 5) = 0;
        *B(c->r[16] + 6) = (uint8_t)ARG(0);
        ARG(0) = 0xB;
        *B(c->r[16] + 7) = 0;
        *B(c->r[16] + 236) = (uint8_t)ARG(0);
        c->r[17] = 1;
        *B(c->r[16] + 696) = 0;
        *B(c->r[16] + 235) = (uint8_t)c->r[17];
        ARG(0) = 2;
        c->r[5] = (uint32_t)S8(c->r[16] + 697);
        *B(c->r[16] + 194) = (uint8_t)ARG(0);
        *B(c->r[16] + 127) = 0;
        ARG(0) = *W(c->r[16] + 92);
        *B(c->r[16] + 11) = (uint8_t)c->r[5];
        c->r[5] = 0x15;
        *B(ARG(0) + 127) = (uint8_t)c->r[5];
        ARG(0) = 0x19;
        *B(c->r[16] + 573) = (uint8_t)ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = 0x31; c->r[31] = 0x0896CA20u; f_088616EC(c);
        *B(c->r[16] + 777) = (uint8_t)c->r[17];
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj): 0x088219B0, 0x08982394; its distance to the parent's 0x08821330 (less 64) at 0x08B03FFC;
 * within 256 the step (+5) on with +104 1/4, sound 0x216 and 0x0882196C (the 0x08A90F80 entry);
 * then 0x088215C4. */
SFA_FUNC(08981F38, near_parent_216) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 88);
    c->r[31] = 0x08981F54u; f_088219B0(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08981F5Cu; f_08982394(c);
    ARG(0) = c->r[17]; c->r[31] = 0x08981F64u; f_08821330(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 18);
    c->r[5] = (uint32_t)S16(c->r[2] + 18);
    c->r[6] = 0x08B00000u;
    ARG(0) -= c->r[5];
    *H(c->r[6] + 16380) = (uint16_t)ARG(0);
    ARG(0) = *H(c->r[6] + 16380) + 0xFFFFFFC0u;
    *H(c->r[6] + 16380) = (uint16_t)ARG(0);
    ARG(0) = *H(c->r[6] + 16380);
    ARG(0) = (int32_t)ARG(0) < 256;
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 5);
        c->r[5] = 0x4000;
        ARG(0) += 1;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
        *W(c->r[16] + 104) = c->r[5];
        c->r[5] = (uint32_t)S8(c->r[17] + 337);
        ARG(0) = c->r[17];
        c->r[6] = 0x216; c->r[31] = 0x08981FB8u; f_0887C408(c);
        ARG(0) = 0x08A90CF0u;
        c->r[5] = *W(ARG(0) + 656);
        ARG(0) = c->r[16]; c->r[31] = 0x08981FCCu; f_0882196C(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08981FD4u; f_088215C4(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj): 0x089A4D58 (obj, owner); once the owner sinks to 116 below the floor it is held there, the
 * state (+7) on, +82 from the 0x08A9D73C table by +194, +820 3 and move 0x27; else 0x08861848. */
SFA_FUNC(089A4D7C, sink_owner_m27) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(c->r[16] + 92);
    *W(c->r[29] + 24) = c->r[31];
    c->r[5] = c->r[17]; c->r[31] = 0x089A4D9Cu; f_089A4D58(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132) + 0x74;
    c->r[5] = (uint32_t)S16(c->r[17] + 22);
    c->r[6] = (uint32_t)((int32_t)(ARG(0) << 16) >> 16);
    c->r[5] = (int32_t)c->r[6] < (int32_t)c->r[5];
    if (c->r[5] != 0) { ARG(0) = c->r[16]; c->r[31] = 0x089A4DC4u; f_08861848(c); }
    else {
        *H(c->r[17] + 22) = (uint16_t)ARG(0);
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = 0x08A9D73Cu;
        ARG(0) = c->r[5] + ARG(0);
        ARG(0) = (uint32_t)S8(ARG(0));
        c->r[5] = 3;
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
        *W(c->r[16] + 820) = c->r[5];
        ARG(0) = c->r[16];
        c->r[5] = 0x27; c->r[31] = 0x089A4E0Cu; f_088616EC(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj): with +77 set cleared and 0x0886B68C (0x41): set, or with the owner's +698 clear, or
 * 0x0886B954 after 0x0886B880, the state (+7) on and move 3 (0x0886E3CC (9, 8) for owner and
 * itself first when not set); else 0x089A84DC. */
SFA_FUNC(089A80C0, hit_move3) {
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
        c->r[5] = 0x41; c->r[31] = 0x089A80F0u; f_0886B68C(c);
        if (c->r[2] != 0) goto step;
        ARG(0) = *W(c->r[16] + 92);
        c->r[5] = 9; c->r[6] = 8; c->r[31] = 0x089A8108u; f_0886E3CC(c);
        ARG(0) = c->r[16];
        c->r[5] = 9; c->r[6] = 8; c->r[31] = 0x089A8118u; f_0886E3CC(c);
    }
    ARG(0) = (uint32_t)S8(c->r[17] + 698);
    if (ARG(0) == 0) goto step;
    ARG(0) = c->r[16]; c->r[31] = 0x089A812Cu; f_0886B880(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089A8134u; f_0886B954(c);
    if (c->r[2] != 0) goto step;
    ARG(0) = c->r[16]; c->r[31] = 0x089A8144u; f_089A84DC(c);
    goto done;
step:
    c->r[5] = *B(c->r[16] + 7);
    ARG(0) = c->r[16];
    c->r[5] += 1;
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    c->r[5] = 3; c->r[31] = 0x089A816Cu; f_088616EC(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj): 0x08861848, 0x08862004; within 56 of its owner's x the state (+7) on, +82 / +605 16,
 * 0x0887DEE4 (±32 by facing, 0) and sound 0x36. */
SFA_FUNC(089BF6E0, near_owner_36) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 92);
    c->r[31] = 0x089BF6FCu; f_08861848(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089BF704u; f_08862004(c);
    c->r[6] = (uint32_t)S16(c->r[16] + 18);
    c->r[5] = (uint32_t)S16(c->r[17] + 18);
    ARG(0) = c->r[6] - c->r[5];
    int pos = (int32_t)ARG(0) >= 0;
    c->r[6] = c->r[5] - c->r[6];
    if (pos) c->r[6] = (int32_t)ARG(0) < 56;
    else c->r[6] = (int32_t)c->r[6] < 56;
    if (c->r[6] != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 0x10;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *H(c->r[16] + 82) = (uint16_t)c->r[5];
        *B(c->r[16] + 605) = (uint8_t)c->r[5];
        c->r[5] = *B(c->r[16] + 11);
        ARG(0) = 0x20;
        if (c->r[5] == 0) ARG(0) = 0xFFFFFFE0u;
        c->r[5] = ARG(0);
        ARG(0) = c->r[16];
        c->r[6] = 0; c->r[31] = 0x089BF764u; f_0887DEE4(c);
        c->r[5] = (uint32_t)S8(c->r[16] + 337);
        ARG(0) = c->r[16];
        c->r[6] = 0x36; c->r[31] = 0x089BF774u; f_0887C408(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj): its held target from 0x089CA224 (+840), 0x088D3EC0, 0x089CA098; with +76 the target drops
 * 8; with +77 the state (+7) on, the target released (+573 cleared), 0x0886AAE8 (+224's +0x4C0) and
 * 0x0886B2DC (0x26) with its +127 cleared; else the target's +127 0x7F. */
SFA_FUNC(089C7DAC, hold_release) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *W(c->r[16] + 840);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) &= 0xFF; c->r[31] = 0x089C7DCCu; f_089CA224(c);
    c->r[17] = c->r[2];
    ARG(0) = c->r[16]; c->r[31] = 0x089C7DD8u; f_088D3EC0(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089C7DE0u; f_089CA098(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 76);
    if (ARG(0) != 0) {
        ARG(0) = (uint32_t)S16(c->r[17] + 22) + 8;
        *H(c->r[17] + 22) = (uint16_t)ARG(0);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    int go = ARG(0) != 0;
    ARG(0) = 0x7F;
    if (go) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = c->r[17];
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[17] + 573) = 0;
        c->r[6] = *W(c->r[16] + 224);
        ARG(0) = c->r[16];
        c->r[6] += 0x4C0; c->r[31] = 0x089C7E28u; f_0886AAE8(c);
        ARG(0) = c->r[16];
        c->r[5] = c->r[17];
        c->r[6] = 0x26; c->r[31] = 0x089C7E38u; f_0886B2DC(c);
        *B(c->r[17] + 127) = 0;
    } else *B(c->r[17] + 127) = (uint8_t)ARG(0);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj, counter): until the count, first (step 0) step 1 and 0x089D8EF4 (obj, counter), later once
 * the +82 wait runs out the same; then 0x08821AA8 and 0x088215C4; at the count the state (+4) 2. */
SFA_FUNC(089D4E30, until_wait_8ef4) {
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
        c->r[6] = ARG(0);
        if (c->r[5] == 0) {
            ARG(0) = c->r[5] + 1;
            *B(c->r[16] + 5) = (uint8_t)ARG(0);
            ARG(0) = c->r[16];
            c->r[5] = c->r[6]; c->r[31] = 0x089D4E80u; f_089D8EF4(c);
        } else {
            c->r[5] = (uint32_t)S16(c->r[16] + 82) - 1;
            c->r[6] = c->r[5] << 16;
            *H(c->r[16] + 82) = (uint16_t)c->r[5];
            c->r[5] = (uint32_t)((int32_t)c->r[6] >> 16);
            int wait = (int32_t)c->r[5] >= 0;
            c->r[5] = ARG(0);
            if (!wait) { ARG(0) = c->r[16]; c->r[31] = 0x089D4EACu; f_089D8EF4(c); }
        }
        ARG(0) = c->r[16]; c->r[31] = 0x089D4EB4u; f_08821AA8(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089D4EBCu; f_088215C4(c);
    } else {
        ARG(0) = 2;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): its +83 timer: when it runs out, airborne the state (+4) on, else the step (+5) on and
 * 0x089DD414 (0x7F); while it lasts 0x089DD960 with +82 or +78 set, else 0x088219B0. */
SFA_FUNC(089DD2C8, timer83_dd414) {
    c->r[29] -= 0x20;
    c->r[5] = ARG(0) + 0x52;
    c->r[6] = c->r[5] + 1;
    c->r[7] = (uint32_t)S8(c->r[6]) - 1;
    *B(c->r[6]) = (uint8_t)c->r[7];
    c->r[6] = c->r[7] & 0x80;
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[6] != 0) {
        c->r[5] = (uint32_t)S8(ARG(0) + 73);
        if (c->r[5] != 0) {
            c->r[5] = *B(ARG(0) + 4);
            *B(ARG(0) + 5) = 0;
            c->r[5] += 1;
            *B(ARG(0) + 4) = (uint8_t)c->r[5];
        } else {
            c->r[6] = *B(ARG(0) + 5);
            c->r[5] = 0x7F;
            c->r[6] += 1;
            *B(ARG(0) + 5) = (uint8_t)c->r[6];
            c->r[31] = 0x089DD328u; f_089DD414(c);
        }
    } else {
        c->r[5] = *B(c->r[5]);
        c->r[5] = (uint32_t)((int32_t)(c->r[5] << 24) >> 24);
        int go = c->r[5] != 0;
        if (!go) { c->r[5] = (uint32_t)S8(ARG(0) + 78); go = c->r[5] != 0; }
        if (go) { c->r[31] = 0x089DD358u; f_089DD960(c); }
        else { c->r[31] = 0x089DD36Cu; f_088219B0(c); }
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (tail, s1 the index, s0 the arg, frame 0x30): the 0x08D52380 slot (0xA414 apart) is released
 * (0x089ED540, 0x089E0540 twice, its 128 0x148 entries' +24 through 0x089EE210) and reopened by
 * 0x089E04EC; s0..s4 and ra restored. */
SFA_FUNC(089E2ED0, slot_release_tail) {
    ARG(0) = 0xA414;
    { int64_t m = (int64_t)(int32_t)c->r[19] * (int32_t)ARG(0); c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32); }
    c->r[18] = 0x08D52380u;
    c->r[17] = c->lo;
    c->r[19] = c->r[17] + c->r[18];
    ARG(0) = *W(c->r[19]);
    if (ARG(0) != 0) {
        ARG(0) = *W(c->r[19] + 8);
        c->r[20] = c->r[17];
        c->r[31] = 0x089E2F00u; f_089ED540(c);
        ARG(0) = *W(c->r[19]);
        *W(c->r[19] + 8) = 0;
        c->r[31] = 0x089E2F0Cu; f_089E0540(c);
        ARG(0) = *W(c->r[19] + 4);
        *W(c->r[19]) = 0;
        c->r[31] = 0x089E2F18u; f_089E0540(c);
        *W(c->r[19] + 4) = 0;
        c->r[17] = 0;
        c->r[18] = c->r[20] + c->r[18];
        do {
            ARG(0) = *W(c->r[18] + 20);
            if (ARG(0) != 0) {
                ARG(0) = *W(c->r[18] + 24);
                c->r[31] = 0x089E2F38u; f_089EE210(c);
                *W(c->r[18] + 24) = 0;
            }
            c->r[17] += 1;
            ARG(0) = (int32_t)c->r[17] < 128;
            c->r[18] += 0x148;
        } while (ARG(0) != 0);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089E2F54u; f_089E04EC(c);
    *W(c->r[19]) = c->r[2];
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[19] = *W(c->r[29] + 28);
    c->r[20] = *W(c->r[29] + 32);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}

/* (fighter): 0x08861848 and fn; landing (with +76 and 0x08862004) the state (+7) on, +82 15, at the
 * floor and move 0x5D; else with +77 set cleared and two 0x08822EAC (eff, 6 / 7) effects tied to
 * it. */
static void land_or_effects(Cpu *c, void (*fn)(Cpu *), uint32_t b18, uint32_t bf, uint32_t bg,
                            uint32_t bm, uint32_t eff, uint32_t be1, uint32_t be2) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = b18; f_08861848(c);
    ARG(0) = c->r[16]; c->r[31] = bf; fn(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 76);
    if (ARG(0) != 0) {
        ARG(0) = c->r[16]; c->r[31] = bg; f_08862004(c);
        if (c->r[2] != 0) {
            ARG(0) = *B(c->r[16] + 7);
            c->r[6] = (uint32_t)S16(c->r[16] + 132);
            ARG(0) += 1;
            c->r[5] = 0xF;
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            *H(c->r[16] + 82) = (uint16_t)c->r[5];
            *B(c->r[16] + 73) = 0;
            ARG(0) = c->r[6] << 16;
            *W(c->r[16] + 20) = ARG(0);
            ARG(0) = c->r[16];
            c->r[5] = 0x5D; c->r[31] = bm; f_088616EC(c);
            goto done;
        }
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        *B(c->r[16] + 77) = 0;
        ARG(0) = eff;
        c->r[5] = 6; c->r[31] = be1; f_08822EAC(c);
        ARG(0) = c->r[2];
        if (ARG(0) != 0) {
            *W(ARG(0) + 88) = c->r[16];
            ARG(0) = eff;
            c->r[5] = 7; c->r[31] = be2; f_08822EAC(c);
            ARG(0) = c->r[2];
            if (ARG(0) != 0) *W(ARG(0) + 88) = c->r[16];
        }
    }
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (_, _, counter): 0x08822B88, 0x088B9F50 0 and 1, 0x088233BC for each of the 32 0x092E2B88 slots
 * (0x94 apart) with +90 set and +91 3, 0x0882DD5C, 0x08822EE4 (2, 0), 0x08823338 (0x1A, 0), the
 * counter on, 0x08809FE8, 0x088099D4 and 0x088D2B54. */
SFA_FUNC(088358E0, close_slots_step) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[19];
    *W(c->r[29] + 32) = c->r[31];
    c->r[16] = c->r[6];
    c->r[31] = 0x08835900u; f_08822B88(c);
    ARG(0) = 0; c->r[31] = 0x08835908u; f_088B9F50(c);
    ARG(0) = 1; c->r[31] = 0x08835910u; f_088B9F50(c);
    c->r[19] = 0x092E2B88u;
    c->r[18] = 0;
    c->r[17] = 3;
    do {
        ARG(0) = *B(c->r[19] + 90);
        if (ARG(0) != 0) {
            ARG(0) = *B(c->r[19] + 91);
            if (ARG(0) == c->r[17]) { ARG(0) = c->r[19]; c->r[31] = 0x08835940u; f_088233BC(c); }
        }
        c->r[18] += 1;
        ARG(0) = (int32_t)c->r[18] < 32;
        c->r[19] += 0x94;
    } while (ARG(0) != 0);
    c->r[31] = 0x08835958u; f_0882DD5C(c);
    ARG(0) = 2;
    c->r[5] = 0; c->r[31] = 0x08835964u; f_08822EE4(c);
    ARG(0) = 0x1A;
    c->r[5] = 0; c->r[31] = 0x08835970u; f_08823338(c);
    ARG(0) = *B(c->r[16]) + 1;
    *B(c->r[16]) = (uint8_t)ARG(0);
    c->r[31] = 0x08835980u; f_08809FE8(c);
    c->r[31] = 0x08835988u; f_088099D4(c);
    c->r[31] = 0x08835990u; f_088D2B54(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[19] = *W(c->r[29] + 28);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

/* The game's exit step (0x08E75910, without +93): mode 14 0x08822934 / 0x08823304 / 0x0882222C and
 * +12 on; page 3 (+2) a cleared 0x089E0B64; else sound 0x108 and the same three with +18 / +10 / +6
 * cleared; then 0x08816F5C. */
SFA_FUNC(0883E640, game_exit_step) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = 0x08E75910u;
    ARG(0) = (uint32_t)S8(c->r[16] + 93);
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) == 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 114);
        c->r[5] = 0xE;
        if (ARG(0) == c->r[5]) {
            c->r[31] = 0x0883E678u; f_08822934(c);
            c->r[31] = 0x0883E680u; f_08823304(c);
            c->r[31] = 0x0883E688u; f_0882222C(c);
            ARG(0) = (uint32_t)S16(c->r[16] + 12) + 1;
            *H(c->r[16] + 12) = (uint16_t)ARG(0);
            c->r[31] = 0x0883E698u; f_08816F5C(c);
        } else {
            ARG(0) = *H(c->r[16] + 2);
            c->r[5] = 3;
            if (ARG(0) == c->r[5]) {
                *H(c->r[16] + 4) = 0;
                ARG(0) = 0; c->r[5] = 0;
                c->r[6] = 0; c->r[31] = 0x0883E6C0u; f_089E0B64(c);
            } else {
                ARG(0) = 0x108; c->r[31] = 0x0883E6D0u; f_0887C6E4(c);
                c->r[31] = 0x0883E6D8u; f_08822934(c);
                c->r[31] = 0x0883E6E0u; f_08823304(c);
                c->r[31] = 0x0883E6E8u; f_0882222C(c);
                *H(c->r[16] + 18) = 0;
                *H(c->r[16] + 10) = 0;
                *H(c->r[16] + 6) = 0;
            }
            c->r[31] = 0x0883E6FCu; f_08816F5C(c);
        }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (tail, s0 the menu, s1 the box): +0 on; with 0x088E3FD0 set the frame (0x0880E788), the box
 * (0x088DDC30) and 0x088E3F98 (1); then the 0x08A3EA04 text by +42 + +43 drawn and 0x088D68C8; s0..s2
 * and ra restored from the 0x30 frame. */
SFA_FUNC(088D9A48, menu_box_tail) {
    ARG(0) = *H(c->r[16]) + 1;
    *H(c->r[16]) = (uint16_t)ARG(0);
    c->r[31] = 0x088D9A84u; f_088E3FD0(c);
    int show = c->r[2] != 0;
    c->r[8] = 0xA0800000u;
    if (show) {
        ARG(0) = 0x6D; c->r[5] = 0x7C; c->r[6] = 0x113; c->r[7] = 0x92; c->r[9] = 0x13;
        c->r[8] += 0x80; c->r[31] = 0x088D9AA8u; f_0880E788(c);
        ARG(0) = c->r[17] + 4; c->r[5] = 0x70; c->r[6] = 0x84; c->r[7] = 0;
        c->r[8] = 0x13; c->r[31] = 0x088D9AC0u; f_088DDC30(c);
        ARG(0) = 1; c->r[31] = 0x088D9AC8u; f_088E3F98(c);
    }
    ARG(0) = *B(c->r[16] + 42);
    c->r[5] = *B(c->r[16] + 43);
    c->r[6] = 0x08A40000u;
    ARG(0) = (ARG(0) + c->r[5]) << 2;
    c->r[5] = c->r[6] + 0xFFFFEA04u;
    ARG(0) += c->r[5];
    ARG(0) = *W(ARG(0));
    c->r[5] = 2; c->r[6] = 0x30; c->r[7] = 4; c->r[8] = 9;
    c->r[31] = 0x088D9CB0u; f_0880A6CC(c);
    ARG(0) = c->r[16]; c->r[31] = 0x088D9CB8u; f_088D68C8(c);
    c->r[16] = *W(c->r[29] + 32);
    c->r[17] = *W(c->r[29] + 36);
    c->r[18] = *W(c->r[29] + 40);
    c->r[31] = *W(c->r[29] + 44);
    c->r[29] += 0x30;
}

/* (key): under the 0x09523728 lock, the 0x09523720 list's entry whose +4 matches the key
 * (0x089F33E4, 6) is removed with 0x088DC48C (list, entry, previous). */
SFA_FUNC(088DC734, list_remove_key) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 24) = c->r[18];
    c->r[18] = 0x09523720u;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *W(c->r[18] + 8);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 28) = c->r[19];
    *W(c->r[29] + 32) = c->r[31];
    c->r[17] = 0;
    if (ARG(0) != 0) { c->r[5] = 1; c->r[6] = 0; c->r[31] = 0x088DC770u; hle_sceKernelWaitSema(c); }
    c->r[19] = *W(c->r[18]);
    if (c->r[19] == 0) ARG(0) = *W(c->r[18] + 8);
    else {
        ARG(0) = c->r[19] + 4;
        for (;;) {
            c->r[5] = c->r[16];
            c->r[6] = 6; c->r[31] = 0x088DC78Cu; f_089F33E4(c);
            int other = c->r[2] != 0;
            ARG(0) = c->r[18];
            if (!other) {
                c->r[5] = c->r[19];
                c->r[6] = c->r[17]; c->r[31] = 0x088DC7A0u; f_088DC48C(c);
                ARG(0) = *W(c->r[18] + 8);
                break;
            }
            c->r[17] = c->r[19];
            c->r[19] = *W(c->r[17]);
            int more = c->r[19] != 0;
            ARG(0) = c->r[19] + 4;
            if (!more) { ARG(0) = *W(c->r[18] + 8); break; }
        }
    }
    if (ARG(0) != 0) { c->r[5] = 1; c->r[31] = 0x088DC7CCu; hle_sceKernelSignalSema(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[19] = *W(c->r[29] + 28);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

/* (fighter): with +77 positive the state (+7) on, +82 24, +108 from x, 0x0886E3CC (0x08A53757, 8),
 * a 0x0887DEE4 piece (±56) turned round with +139 2, and sound 0x36; then 0x08861848. */
SFA_FUNC(089059B0, piece_turn_36) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] > 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 0x18;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = (uint32_t)S16(c->r[16] + 18);
        *H(c->r[16] + 82) = (uint16_t)c->r[5];
        *W(c->r[16] + 108) = ARG(0);
        ARG(0) = (uint32_t)S8(c->r[16] + 337);
        c->r[17] = 0x38;
        if (ARG(0) != 0) c->r[17] = 0xFFFFFFC8u;
        ARG(0) = 0x08A53754u;
        c->r[5] = *B(ARG(0) + 3);
        ARG(0) = c->r[16];
        c->r[6] = 8; c->r[31] = 0x08905A10u; f_0886E3CC(c);
        ARG(0) = c->r[16];
        c->r[5] = c->r[17];
        c->r[6] = 0; c->r[31] = 0x08905A20u; f_0887DEE4(c);
        ARG(0) = *B(c->r[2] + 11);
        c->r[5] = 2;
        *B(c->r[2] + 139) = (uint8_t)c->r[5];
        ARG(0) ^= 1;
        *B(c->r[2] + 11) = (uint8_t)ARG(0);
        c->r[5] = (uint32_t)S8(c->r[16] + 337);
        ARG(0) = c->r[16];
        c->r[6] = 0x36; c->r[31] = 0x08905A44u; f_0887C408(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08905A4Cu; f_08861848(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): with +77 set 0x0886B250, state 2 and a hop (x 3 by facing, +100 6, y -0x6000,
 * airborne) then 0x08861848; else with +373 clear and a button (+760 0x3F0) held state 5 and move 7,
 * otherwise 0x08861848. */
SFA_FUNC(08975568, hop_or_press) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x08975588u; f_0886B250(c);
        ARG(0) = 2;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = 0x60000;
        c->r[5] = 0xFFFFA000u;
        *W(c->r[16] + 100) = ARG(0);
        *W(c->r[16] + 108) = c->r[5];
        ARG(0) = 1;
        *W(c->r[16] + 104) = 0;
        *B(c->r[16] + 73) = (uint8_t)ARG(0);
        c->r[5] = *B(c->r[16] + 11);
        ARG(0) = 0xFFFD0000u;
        if (c->r[5] != 0) ARG(0) = 0x30000;
        *W(c->r[16] + 96) = ARG(0);
        ARG(0) = c->r[16]; c->r[31] = 0x089755C8u; f_08861848(c);
        goto done;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 373);
    if (ARG(0) == 0) {
        ARG(0) = *H(c->r[16] + 760) & 0x3F0;
        int press = ARG(0) != 0;
        ARG(0) = 5;
        if (press) {
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            ARG(0) = c->r[16];
            c->r[5] = 7; c->r[31] = 0x0897560Cu; f_088616EC(c);
            goto done;
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089755F4u; f_08861848(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): +197 on, +235 set; with +123 the look (+10) on mod 4 and +844 32, else +10 cleared;
 * 0x0897F9D0; facing from +362's low bits (1 or 2); move +10 + 0x32. */
SFA_FUNC(0897F698, cycle_look_m32) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 197) + 1;
    *B(ARG(0) + 197) = (uint8_t)c->r[5];
    c->r[6] = 1;
    c->r[5] = (uint32_t)S8(ARG(0) + 123);
    *B(ARG(0) + 235) = (uint8_t)c->r[6];
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) *B(c->r[16] + 10) = 0;
    else {
        ARG(0) = *B(c->r[16] + 10);
        c->r[5] = 0x20;
        ARG(0) += 1;
        *B(c->r[16] + 10) = (uint8_t)ARG(0);
        ARG(0) = *B(c->r[16] + 10) & 3;
        *B(c->r[16] + 10) = (uint8_t)ARG(0);
        ARG(0) = c->r[16] + 0x334;
        *B(ARG(0) + 16) = (uint8_t)c->r[5];
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0897F6F8u; f_0897F9D0(c);
    ARG(0) = *H(c->r[16] + 362);
    c->r[5] = ARG(0) & 3;
    ARG(0) &= 2;
    if (c->r[5] != 0) {
        int two = ARG(0) != 0;
        ARG(0) = 1;
        if (two) *B(c->r[16] + 11) = 0;
        else *B(c->r[16] + 11) = (uint8_t)ARG(0);
    }
    c->r[5] = *B(c->r[16] + 10);
    ARG(0) = c->r[16];
    c->r[5] = (c->r[5] + 0x32) & 0xFFFF;
    c->r[31] = 0x0897F730u; f_088616EC(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): below its +830 floor the climb stops; 0x089855D4, 0x08987440; then by +123 0x08985550,
 * by +648 or its +238 bit for the facing 0x08985514, else 0x08985594 below x speed 5. */
SFA_FUNC(0898538C, pick_5514) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S16(ARG(0) + 0x33C + 2);
    c->r[6] = (uint32_t)S16(ARG(0) + 22);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (int32_t)c->r[5] < (int32_t)c->r[6];
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) == 0) { *W(c->r[16] + 108) = 0; *W(c->r[16] + 100) = 0; }
    ARG(0) = c->r[16]; c->r[31] = 0x089853C4u; f_089855D4(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089853CCu; f_08987440(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 123);
    if (ARG(0) != 0) { ARG(0) = c->r[16]; c->r[31] = 0x089853E0u; f_08985550(c); goto done; }
    ARG(0) = (uint32_t)S8(c->r[16] + 648);
    if (ARG(0) != 0) { ARG(0) = c->r[16]; c->r[31] = 0x089853F8u; f_08985514(c); goto done; }
    ARG(0) = *B(c->r[16] + 11);
    c->r[5] = (uint32_t)S8(c->r[16] + 238);
    c->r[6] = 1;
    ARG(0) = c->r[6] << (ARG(0) & 31);
    ARG(0) = c->r[5] & ARG(0);
    if (ARG(0) != 0) { ARG(0) = c->r[16]; c->r[31] = 0x08985420u; f_08985514(c); goto done; }
    ARG(0) = *W(c->r[16] + 96);
    c->r[5] = 0x50000;
    ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (ARG(0) != 0) { ARG(0) = c->r[16]; c->r[31] = 0x08985440u; f_08985594(c); }
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x089930FC without +77; at the +238 facing or when the +82 timer runs out the state
 * (+7) on, a dash (±3, step ±3/16 by facing) and move 0x59; else 0x08861848. */
SFA_FUNC(08990710, dash_m59) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) { ARG(0) = c->r[16]; c->r[31] = 0x08990730u; f_089930FC(c); }
    c->r[5] = (uint32_t)S8(c->r[16] + 238) - 1;
    ARG(0) = *B(c->r[16] + 11);
    int go = c->r[5] == ARG(0);
    if (!go) {
        c->r[5] = (uint32_t)S16(c->r[16] + 82) - 1;
        c->r[6] = c->r[5] << 16;
        *H(c->r[16] + 82) = (uint16_t)c->r[5];
        c->r[5] = (uint32_t)((int32_t)c->r[6] >> 16);
        go = (int32_t)c->r[5] < 0;
    }
    if (go) {
        c->r[5] = *B(c->r[16] + 7) + 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        if (ARG(0) == 0) {
            ARG(0) = 0xFFFD0000u;
            c->r[5] = 0xFFFFD000u;
        } else {
            ARG(0) = 0x30000;
            c->r[5] = 0x3000;
        }
        *W(c->r[16] + 96) = ARG(0);
        *W(c->r[16] + 104) = c->r[5];
        ARG(0) = c->r[16];
        c->r[5] = 0x59; c->r[31] = 0x089907ACu; f_088616EC(c);
    } else { ARG(0) = c->r[16]; c->r[31] = 0x08990768u; f_08861848(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

SFA_FUNC(08990E9C, land_or_fx_39) { land_or_effects(c, f_0899102C, 0x08990EB0u, 0x08990EB8u, 0x08990ECCu, 0x08990F04u, 0x39, 0x08990F24u, 0x08990F40u); }
SFA_FUNC(089973F4, land_or_fx_44) { land_or_effects(c, f_08997584, 0x08997408u, 0x08997410u, 0x08997424u, 0x0899745Cu, 0x44, 0x0899747Cu, 0x08997498u); }

/* (fighter): landed (0x08862004 set): the state (+7) on, grounded at the floor, 0x092E124B 30,
 * 0x0886E3CC (8, 8) for the owner and itself, 0x0886B68C (the 0x08A9E7F4 entry by +194), move 6 and
 * 0x0886DDCC; else 0x089A84DC. */
SFA_FUNC(089A6ED4, land_e3cc_6) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089A6EE8u; f_08862004(c);
    if (c->r[2] == 0) { ARG(0) = c->r[16]; c->r[31] = 0x089A6F80u; f_089A84DC(c); }
    else {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S16(c->r[16] + 132);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *H(c->r[16] + 20) = 0;
        *B(c->r[16] + 73) = 0;
        *H(c->r[16] + 22) = (uint16_t)c->r[5];
        c->r[5] = 0x092E1228u;
        ARG(0) = 0x1E;
        *B(c->r[5] + 35) = (uint8_t)ARG(0);
        ARG(0) = *W(c->r[16] + 92);
        c->r[5] = 8; c->r[6] = 8; c->r[31] = 0x089A6F2Cu; f_0886E3CC(c);
        ARG(0) = c->r[16];
        c->r[5] = 8; c->r[6] = 8; c->r[31] = 0x089A6F3Cu; f_0886E3CC(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 194);
        c->r[5] = 0x08AA0000u;
        ARG(0) += ARG(0);
        c->r[5] += 0xFFFFE7F4u;
        ARG(0) += c->r[5];
        c->r[5] = *H(ARG(0));
        ARG(0) = c->r[16]; c->r[31] = 0x089A6F5Cu; f_0886B68C(c);
        ARG(0) = c->r[16];
        c->r[5] = 6; c->r[31] = 0x089A6F68u; f_088616EC(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089A6F70u; f_0886DDCC(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): state 1, +262 set; with +373 +235 cleared and +78 from facing ^ +497, else +644 2;
 * 0x08837098, a dash (x 11.5, or 8 with +193; step -0x3000), +549 -1 (0 with +80), move 0x14,
 * 0x0887CE20 and 0x089ACB8C. */
SFA_FUNC(089AC9EC, dash_m14) {
    c->r[29] -= 0x20;
    c->r[5] = 1;
    *B(ARG(0) + 262) = (uint8_t)c->r[5];
    c->r[6] = (uint32_t)S8(ARG(0) + 373);
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[6] != 0) {
        ARG(0) = *B(c->r[16] + 11);
        c->r[5] = (uint32_t)S8(c->r[16] + 497);
        *B(c->r[16] + 235) = 0;
        ARG(0) ^= c->r[5];
        *B(c->r[16] + 78) = (uint8_t)ARG(0);
    } else {
        ARG(0) = 2;
        *B(c->r[16] + 644) = (uint8_t)ARG(0);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089ACA38u; f_08837098(c);
    ARG(0) = 0xFFFFD000u;
    *W(c->r[16] + 104) = ARG(0);
    c->r[5] = (uint32_t)S8(c->r[16] + 193);
    ARG(0) = 0xB8000;
    if (c->r[5] != 0) ARG(0) = 0x80000;
    *W(c->r[16] + 96) = ARG(0);
    c->r[5] = 0xFFFFFFFFu;
    ARG(0) = (uint32_t)S8(c->r[16] + 80);
    *B(c->r[16] + 549) = (uint8_t)c->r[5];
    if (ARG(0) != 0) *B(c->r[16] + 549) = 0;
    ARG(0) = c->r[16];
    c->r[5] = 0x14; c->r[31] = 0x089ACA78u; f_088616EC(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089ACA80u; f_0887CE20(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089ACA88u; f_089ACB8C(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): its owner (+92) through 0x088D31EC / 0x088D3EC0, itself 0x088D3EC0 / 0x089CA098; when
 * 0x088D35D0 (owner) is 1 the state (+7) on, 0x088D3B18 (0), the owner thrown (0x088D36D0,
 * 0x08861724 (0x14), 0x088D2E54 (0x34), 0x088D392C), 0x0886B144 (0x44), and with the owner's +112
 * negative 0x088D2E04 (0x32) with +844 1. */
SFA_FUNC(089C9220, throw_owner_14) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 24) = c->r[18];
    c->r[18] = *W(c->r[16] + 92);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 28) = c->r[31];
    ARG(0) = c->r[18]; c->r[31] = 0x089C9244u; f_088D31EC(c);
    ARG(0) = c->r[18]; c->r[31] = 0x089C924Cu; f_088D3EC0(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089C9254u; f_088D3EC0(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089C925Cu; f_089CA098(c);
    ARG(0) = c->r[18]; c->r[31] = 0x089C9264u; f_088D35D0(c);
    c->r[17] = 1;
    if (c->r[2] == c->r[17]) {
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) = 0;
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[31] = 0x089C9284u; f_088D3B18(c);
        ARG(0) = c->r[18]; c->r[31] = 0x089C928Cu; f_088D36D0(c);
        ARG(0) = c->r[18];
        c->r[5] = 0x14; c->r[31] = 0x089C9298u; f_08861724(c);
        ARG(0) = c->r[16];
        c->r[5] = 0x44; c->r[31] = 0x089C92A4u; f_0886B144(c);
        ARG(0) = c->r[18];
        c->r[5] = 0x34; c->r[31] = 0x089C92B0u; f_088D2E54(c);
        ARG(0) = c->r[18];
        c->r[5] = 0; c->r[6] = 0; c->r[31] = 0x089C92C0u; f_088D392C(c);
        ARG(0) = (uint32_t)S16(c->r[18] + 112);
        int pos = (int32_t)ARG(0) >= 0;
        ARG(0) = c->r[16];
        if (!pos) {
            c->r[5] = 0x32; c->r[31] = 0x089C92D4u; f_088D2E04(c);
            *W(c->r[16] + 844) = c->r[17];
        }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (fighter): the state (+7) on, its holds cleared (+543 / +573 / +270 / +696), facing from +697,
 * +653 / +78 set, +542 / +643 3, +644 2, move 0x3B, knocked back (4.5 against facing), 0x08861848,
 * 0x089C9A50 and +262 set. */
SFA_FUNC(089C99A4, knockback_3b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    *B(c->r[16] + 543) = 0;
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 573) = 0;
    ARG(0) = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 270) = 0;
    *B(c->r[16] + 696) = 0;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 1;
    *B(c->r[16] + 11) = (uint8_t)ARG(0);
    ARG(0) = 3;
    *B(c->r[16] + 653) = (uint8_t)c->r[17];
    *B(c->r[16] + 542) = (uint8_t)ARG(0);
    c->r[5] = 2;
    *B(c->r[16] + 643) = (uint8_t)ARG(0);
    *B(c->r[16] + 644) = (uint8_t)c->r[5];
    *B(c->r[16] + 78) = (uint8_t)c->r[17];
    ARG(0) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[5] = 0x3B; c->r[31] = 0x089C9A08u; f_088616EC(c);
    ARG(0) = 0xFFFB8000u;
    c->r[5] = *B(c->r[16] + 11);
    *W(c->r[16] + 96) = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = 0 - *W(c->r[16] + 96);
        *W(c->r[16] + 96) = ARG(0);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089C9A30u; f_08861848(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089C9A38u; f_089C9A50(c);
    *B(c->r[16] + 262) = (uint8_t)c->r[17];
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj, counter): step 0 waits for the +120 count (then step 1 with +78 1); step 1 moves (x by its
 * speed), 0x089CF024 and on landing the step on with +88 from -+100; later 0x089CEFC8; then
 * 0x088215C4. */
SFA_FUNC(089CE2E4, wait_slide_land) {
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
            c->r[5] = 1;
            *B(c->r[16] + 5) = (uint8_t)ARG(0);
            *B(c->r[16] + 78) = (uint8_t)c->r[5];
        }
    } else {
        c->r[5] = 1;
        if (ARG(0) != c->r[5]) { ARG(0) = c->r[16]; c->r[31] = 0x089CE384u; f_089CEFC8(c); }
        else {
            c->r[5] = *W(c->r[16] + 16);
            c->r[6] = *W(c->r[16] + 96);
            ARG(0) = c->r[16];
            c->r[5] += c->r[6];
            *W(c->r[16] + 16) = c->r[5];
            c->r[31] = 0x089CE350u; f_089CF024(c);
            ARG(0) = (uint32_t)S8(c->r[16] + 78);
            if (ARG(0) == 0) {
                ARG(0) = *B(c->r[16] + 5);
                c->r[5] = *W(c->r[16] + 100);
                ARG(0) += 1;
                *B(c->r[16] + 5) = (uint8_t)ARG(0);
                ARG(0) = 0 - c->r[5];
                c->r[5] = c->r[16] + 0x58;
                *W(c->r[5]) = ARG(0);
            }
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089CE38Cu; f_088215C4(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}
