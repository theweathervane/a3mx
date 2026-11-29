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
void f_08814320(Cpu *c); void f_0881781C(Cpu *c); void f_08821044(Cpu *c); void f_08821330(Cpu *c);
void f_08821368(Cpu *c); void f_088215C4(Cpu *c); void f_08821AA8(Cpu *c); void f_08821F58(Cpu *c);
void f_08821F9C(Cpu *c); void f_08835AD8(Cpu *c); void f_0883B498(Cpu *c); void f_0883B4F0(Cpu *c);
void f_0883E04C(Cpu *c); void f_0886163C(Cpu *c); void f_08861674(Cpu *c); void f_088616EC(Cpu *c);
void f_08861724(Cpu *c); void f_08861848(Cpu *c); void f_0886AD68(Cpu *c); void f_0886B144(Cpu *c);
void f_0886DB2C(Cpu *c); void f_0886DDCC(Cpu *c); void f_0886DEC8(Cpu *c); void f_0887C408(Cpu *c);
void f_0887C4CC(Cpu *c); void f_0887CD7C(Cpu *c); void f_08880C8C(Cpu *c); void f_088823E0(Cpu *c);
void f_088A8E0C(Cpu *c); void f_088A8E64(Cpu *c); void f_088C9F94(Cpu *c); void f_088CA240(Cpu *c);
void f_088CA4EC(Cpu *c); void f_088CA798(Cpu *c); void f_088CAA44(Cpu *c); void f_088CAD58(Cpu *c);
void f_088CB06C(Cpu *c); void f_088CB380(Cpu *c); void f_088DCE6C(Cpu *c); void f_088EA464(Cpu *c);
void f_08908C24(Cpu *c); void f_0891A234(Cpu *c); void f_0891B9E0(Cpu *c); void f_089238A8(Cpu *c);
void f_08929154(Cpu *c); void f_0892919C(Cpu *c); void f_0892AB20(Cpu *c); void f_0892FB60(Cpu *c);
void f_08939CD4(Cpu *c); void f_089406EC(Cpu *c); void f_0895FBF8(Cpu *c); void f_089613C0(Cpu *c);
void f_0897CBBC(Cpu *c); void f_089A84DC(Cpu *c); void f_089C4BC4(Cpu *c); void f_089C4C04(Cpu *c);
void f_089C4C80(Cpu *c); void f_089CF024(Cpu *c); void f_089CFCE4(Cpu *c); void f_089CFD70(Cpu *c);
void f_089D032C(Cpu *c); void f_089D038C(Cpu *c); void f_089D15CC(Cpu *c); void f_089D1614(Cpu *c);
void f_089D16E0(Cpu *c); void f_089D1744(Cpu *c); void f_089D44D4(Cpu *c); void f_089D4804(Cpu *c);
void f_089D4878(Cpu *c); void f_089D4980(Cpu *c); void f_089D49D8(Cpu *c); void f_089D6840(Cpu *c);
void f_089D8BF8(Cpu *c); void f_089D8C40(Cpu *c); void f_089D8EEC(Cpu *c); void f_089D97C0(Cpu *c);
void f_089DC544(Cpu *c); void f_089DC6EC(Cpu *c); void f_089E0B64(Cpu *c); void f_089F33E4(Cpu *c);
void f_089F3470(Cpu *c);
static void until_count(Cpu *c, void (*first)(Cpu *), uint32_t b1, void (*next)(Cpu *), uint32_t b2,
                        uint32_t b3) {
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
        int on = c->r[5] != 0;
        c->r[5] = ARG(0);
        ARG(0) = c->r[16];
        if (on) { c->r[31] = b2; next(c); }
        else { c->r[31] = b1; first(c); }
        ARG(0) = c->r[16]; c->r[31] = b3; f_088215C4(c);
    } else {
        ARG(0) = 2;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* By the round's step (0x08B02E60, 0..3): a, b, cc or d; any other step does nothing. */
static void by_step4(Cpu *c, void (*a)(Cpu *), uint32_t ba, void (*b)(Cpu *), uint32_t bb,
                     void (*cc)(Cpu *), uint32_t bc, void (*d)(Cpu *), uint32_t bd) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S16(0x08B02E60u);
    *W(c->r[29] + 16) = c->r[31];
    int32_t s = (int32_t)c->r[5];
    c->r[6] = s < 2;
    if (c->r[6] != 0) {
        c->r[6] = s < 3;
        if (s == 0) { c->r[31] = ba; a(c); }
        else if (s > 0) { c->r[31] = bb; b(c); }
    } else {
        c->r[6] = s < 3;
        c->r[5] = s < 4;
        if (c->r[6] != 0) { c->r[31] = bc; cc(c); }
        else if (c->r[5] != 0) { c->r[31] = bd; d(c); }
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): if its +139 matches its parent's (+88), fn and the parent's facing (+11) and position
 * (+16 / +20) copied; else 0x089C4BC4. */
static void follow_parent(Cpu *c, void (*fn)(Cpu *), uint32_t b, uint32_t b_other) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(ARG(0) + 88);
    c->r[5] = (uint32_t)S8(ARG(0) + 139);
    c->r[6] = (uint32_t)S8(c->r[17] + 139);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == c->r[6]) {
        c->r[31] = b; fn(c);
        ARG(0) = *B(c->r[17] + 11);
        *B(c->r[16] + 11) = (uint8_t)ARG(0);
        c->r[5] = *W(c->r[17] + 16);
        ARG(0) = c->r[16] + 0x10;
        c->r[6] = c->r[17] + 0x14;
        *W(ARG(0)) = c->r[5];
        c->r[5] = *W(c->r[6]);
        ARG(0) = c->r[16] + 0x14;
        *W(ARG(0)) = c->r[5];
    } else { c->r[31] = b_other; f_089C4BC4(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (menu): its +16 countdown; at 0 sound 0x3D and 0x0883B498 (or 0x0883B4F0 with 0x09517DFC set),
 * then the page (+8) on. */
SFA_FUNC(0883AAE8, countdown_page) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S16(ARG(0) + 16);
    *W(c->r[29] + 16) = c->r[16];
    c->r[5] -= 1;
    c->r[16] = ARG(0);
    c->r[6] = c->r[5] << 16;
    *H(ARG(0) + 16) = (uint16_t)c->r[5];
    ARG(0) = (uint32_t)((int32_t)c->r[6] >> 16);
    *W(c->r[29] + 20) = c->r[31];
    int wait = ARG(0) != 0;
    ARG(0) = 0;
    if (!wait) {
        c->r[5] = 0x3D;
        c->r[6] = 0xC0; c->r[31] = 0x0883AB20u; f_0887C4CC(c);
        ARG(0) = (uint32_t)S8(0x09517A78u + 900);
        if (ARG(0) == 0) { c->r[31] = 0x0883AB3Cu; f_0883B498(c); }
        else { c->r[31] = 0x0883AB50u; f_0883B4F0(c); }
        ARG(0) = *H(c->r[16] + 8) + 1;
        *H(c->r[16] + 8) = (uint16_t)ARG(0);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): the state (+4) on, set up as a layer-3 sprite (look 7, +86 10, colours and box cleared),
 * 0x088A8E0C, 0x088A8E64, +82 / +34 / +32 cleared. */
SFA_FUNC(088A8C4C, setup_layer3) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 4) + 1;
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    ARG(0) = 0xA;
    *W(c->r[16] + 148) = 0;
    c->r[6] = 3;
    *H(c->r[16] + 86) = (uint16_t)ARG(0);
    c->r[5] = 0;
    *B(c->r[16] + 9) = (uint8_t)c->r[6];
    *H(c->r[16] + 38) = 0;
    *B(c->r[16] + 15) = 0;
    *B(c->r[16] + 14) = 0;
    *B(c->r[16] + 13) = 0;
    *B(c->r[16] + 12) = 0;
    ARG(0) = 7;
    *B(c->r[16] + 11) = 0;
    *H(c->r[16] + 24) = (uint16_t)ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x088A8CA8u; f_088A8E0C(c);
    ARG(0) = c->r[16]; c->r[31] = 0x088A8CB0u; f_088A8E64(c);
    *H(c->r[16] + 82) = 0;
    *H(c->r[16] + 34) = 0;
    *H(c->r[16] + 32) = 0;
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

SFA_FUNC(088C3B94, by_step_9f94) { by_step4(c, f_088C9F94, 0x088C3BCCu, f_088CA240, 0x088C3BF8u, f_088CA4EC, 0x088C3C0Cu, f_088CA798, 0x088C3C20u); }
SFA_FUNC(088C3D9C, by_step_aa44) { by_step4(c, f_088CAA44, 0x088C3DD4u, f_088CAD58, 0x088C3E00u, f_088CB06C, 0x088C3E14u, f_088CB380, 0x088C3E28u); }

/* (fighter): out on +76 (x 2, or -1 airborne, look 0x50) then 0x08908C24; then 0x08861848. */
SFA_FUNC(08907C28, out76_8c24) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 76);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 0xFFFFFFFFu;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = 0x1E;
        *B(c->r[16] + 237) = (uint8_t)c->r[5];
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
        c->r[5] = (uint32_t)S8(c->r[16] + 73);
        ARG(0) = 2;
        if (c->r[5] != 0) ARG(0) = 0xFFFFFFFFu;
        c->r[5] = (uint32_t)((int32_t)(ARG(0) << 16) >> 16);
        c->r[6] = 0x50;
        ARG(0) = c->r[16]; c->r[31] = 0x08907C80u; f_088823E0(c);
        ARG(0) = c->r[16]; c->r[31] = 0x08907C88u; f_08908C24(c);
        ARG(0) = c->r[16]; c->r[31] = 0x08907C90u; f_08861848(c);
    } else { ARG(0) = c->r[16]; c->r[31] = 0x08907CA0u; f_08861848(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 1 while +960 is set; else its +956 timer down and, when it wraps, +958 down: 1 with
 * 0x08939CD4 while that lasts, else 0. */
SFA_FUNC(08939B6C, timer_3bc_3be) {
    c->r[29] -= 0x20;
    c->r[5] = ARG(0) + 0x3A0;
    c->r[6] = (uint32_t)S8(c->r[5] + 32);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[6] != 0) c->r[2] = 1;
    else {
        c->r[6] = (uint32_t)S16(c->r[5] + 28) - 1;
        c->r[7] = c->r[6] << 16;
        *H(c->r[5] + 28) = (uint16_t)c->r[6];
        c->r[6] = (uint32_t)((int32_t)c->r[7] >> 16);
        c->r[2] = 0;
        if ((int32_t)c->r[6] < 0) {
            c->r[6] = (uint32_t)S8(c->r[5] + 30) - 1;
            c->r[7] = c->r[6] << 24;
            *B(c->r[5] + 30) = (uint8_t)c->r[6];
            c->r[5] = (uint32_t)((int32_t)c->r[7] >> 24);
            if ((int32_t)c->r[5] >= 0) { c->r[31] = 0x08939BC4u; f_08939CD4(c); c->r[2] = 1; }
            else c->r[2] = 0;
        }
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): out on +76 (+82 byte 30; 1 / 0x49, or -5 / 0x44 airborne) then 0x089613C0; then
 * 0x08861848. */
SFA_FUNC(0895CF88, out76_13c0) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 76);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 0xFFFFFFFFu;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 237) = (uint8_t)c->r[5];
        ARG(0) = 0x1E;
        c->r[5] = c->r[16] + 0x52;
        *B(c->r[5]) = (uint8_t)ARG(0);
        ARG(0) = (uint32_t)S8(c->r[16] + 73);
        int air = ARG(0) != 0;
        ARG(0) = c->r[16];
        if (air) { c->r[5] = 0xFFFFFFFBu; c->r[6] = 0x44; c->r[31] = 0x0895CFF0u; f_088823E0(c); }
        else { c->r[5] = 1; c->r[6] = 0x49; c->r[31] = 0x0895CFDCu; f_088823E0(c); }
        ARG(0) = c->r[16]; c->r[31] = 0x0895CFF8u; f_089613C0(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0895D000u; f_08861848(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): without 0x0886AD68 (0x8D) 0x0895FBF8; with it state 13 (+7), +591 cleared, facing
 * (+11) from whether 0x08821330 is more than 192 to the left, 0x0887CD7C, move 0x4D, 0x0886DEC8. */
SFA_FUNC(0895FC34, turn_move4d) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 0x8D; c->r[31] = 0x0895FC4Cu; f_0886AD68(c);
    int got = c->r[2] != 0;
    ARG(0) = 0xD;
    if (!got) { ARG(0) = c->r[16]; c->r[31] = 0x0895FC5Cu; f_0895FBF8(c); }
    else {
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 591) = 0;
        ARG(0) = c->r[16]; c->r[31] = 0x0895FC74u; f_08821330(c);
        ARG(0) = (uint32_t)S16(c->r[16] + 18);
        c->r[5] = (uint32_t)S16(c->r[2] + 18);
        ARG(0) = (int32_t)(ARG(0) - c->r[5]) < 193;
        int near = ARG(0) != 0;
        ARG(0) = 1;
        if (near) *B(c->r[16] + 11) = (uint8_t)ARG(0);
        else *B(c->r[16] + 11) = 0;
        ARG(0) = c->r[16]; c->r[31] = 0x0895FCA0u; f_0887CD7C(c);
        ARG(0) = c->r[16]; c->r[5] = 0x4D; c->r[31] = 0x0895FCACu; f_088616EC(c);
        ARG(0) = c->r[16]; c->r[31] = 0x0895FCB4u; f_0886DEC8(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): with +75's top bit 0x0897CBBC; else its +82 timer: at 0 (or reaching it, with +262
 * cleared) 0x0886DB2C; then 0x08861848. */
SFA_FUNC(0897CB24, timer82_db2c) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[5] & 0x80;
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) != 0) { ARG(0) = c->r[16]; c->r[31] = 0x0897CB4Cu; f_0897CBBC(c); }
    else {
        ARG(0) = (uint32_t)S16(c->r[16] + 82);
        int left = ARG(0) != 0;
        ARG(0) -= 1;
        if (!left) {
            ARG(0) = c->r[16]; c->r[31] = 0x0897CB64u; f_0886DB2C(c);
            ARG(0) = c->r[16]; c->r[31] = 0x0897CB6Cu; f_08861848(c);
        } else {
            c->r[5] = ARG(0) << 16;
            *H(c->r[16] + 82) = (uint16_t)ARG(0);
            ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
            if (ARG(0) == 0) {
                *B(c->r[16] + 262) = 0;
                ARG(0) = c->r[16]; c->r[31] = 0x0897CB94u; f_0886DB2C(c);
                ARG(0) = c->r[16]; c->r[31] = 0x0897CB9Cu; f_08861848(c);
            } else { ARG(0) = c->r[16]; c->r[31] = 0x0897CBACu; f_08861848(c); }
        }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): with +77 clear the state (+7) on, airborne, speeds set (x +-1 by facing, +100 5, y
 * -0x2800), 0x08861848 and 0x0886DDCC; else 0x089A84DC. */
SFA_FUNC(089A7490, launch_5_dd) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 1;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 73) = (uint8_t)c->r[5];
        ARG(0) = 0x50000;
        c->r[5] = 0xFFFFD800u;
        *W(c->r[16] + 100) = ARG(0);
        *W(c->r[16] + 108) = c->r[5];
        *W(c->r[16] + 104) = 0;
        c->r[5] = *B(c->r[16] + 11);
        ARG(0) = 0xFFFF0000u;
        if (c->r[5] != 0) ARG(0) = 0x10000;
        *W(c->r[16] + 96) = ARG(0);
        ARG(0) = c->r[16]; c->r[31] = 0x089A74ECu; f_08861848(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089A74F4u; f_0886DDCC(c);
    } else { ARG(0) = c->r[16]; c->r[31] = 0x089A7504u; f_089A84DC(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): with +77 clear the state (+7) on, airborne, 0x0886B144 (0x46), speeds set (+100 5, y
 * -0x4800, x 3.5 or -3.5 by facing); else 0x089A84DC. */
SFA_FUNC(089A7814, launch_b144) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 1;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 73) = (uint8_t)c->r[5];
        ARG(0) = c->r[16];
        c->r[5] = 0x46; c->r[31] = 0x089A784Cu; f_0886B144(c);
        ARG(0) = 0x50000;
        c->r[5] = 0xFFFFB800u;
        *W(c->r[16] + 100) = ARG(0);
        *W(c->r[16] + 108) = c->r[5];
        c->r[5] = *B(c->r[16] + 11);
        ARG(0) = 0x38000;
        if (c->r[5] != 0) ARG(0) = 0xFFFC8000u;
        *W(c->r[16] + 96) = ARG(0);
    } else { ARG(0) = c->r[16]; c->r[31] = 0x089A7884u; f_089A84DC(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

SFA_FUNC(089C4A98, follow_parent_4c04) { follow_parent(c, f_089C4C04, 0x089C4AE0u, 0x089C4AC4u); }
SFA_FUNC(089C4B1C, follow_parent_4c80) { follow_parent(c, f_089C4C80, 0x089C4B64u, 0x089C4B48u); }

SFA_FUNC(089CFC64, until_count_fce4) { until_count(c, f_089CFCE4, 0x089CFCACu, f_089CFD70, 0x089CFCBCu, 0x089CFCC4u); }

/* (obj, counter): until the count 0x089D032C (or 0x089D038C once started) on (obj, counter); then
 * the state (+4) 2. */
SFA_FUNC(089D02A8, until_count_032c) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 119) & 0xFF;
    c->r[7] = c->r[5];
    c->r[5] = (uint32_t)S16(c->r[7] + 2);
    c->r[6] = (uint32_t)((int32_t)(c->r[6] << 16) >> 16);
    c->r[6] = (int32_t)c->r[5] < (int32_t)c->r[6];
    c->r[5] = ARG(0);
    *W(c->r[29] + 16) = c->r[31];
    ARG(0) = c->r[7];
    if (c->r[6] != 0) {
        c->r[6] = *B(c->r[5] + 5);
        int on = c->r[6] != 0;
        c->r[6] = ARG(0);
        ARG(0) = c->r[5];
        c->r[5] = c->r[6];
        if (on) { c->r[31] = 0x089D030Cu; f_089D038C(c); }
        else { c->r[31] = 0x089D02F4u; f_089D032C(c); }
    } else {
        ARG(0) = 2;
        *B(c->r[5] + 4) = (uint8_t)ARG(0);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): x (+16) moved by its speed, 0x089CF024; on the ground (+78 clear) the step (+5) on,
 * 0x089D97C0 (0xC), +121 cleared, +82 2 and 0x089D8C40 (0x1C); else 0x08821AA8. */
SFA_FUNC(089D1060, move_land_8c40) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *W(c->r[16] + 16);
    c->r[6] = *W(c->r[16] + 96);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] += c->r[6];
    *W(c->r[16] + 16) = c->r[5];
    c->r[31] = 0x089D1084u; f_089CF024(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 78);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 5);
        c->r[6] = (uint32_t)S8(c->r[16] + 138);
        ARG(0) += 1;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = 0xC; c->r[31] = 0x089D10ACu; f_089D97C0(c);
        ARG(0) = 2;
        *B(c->r[16] + 121) = 0;
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = 0x1C; c->r[31] = 0x089D10C4u; f_089D8C40(c);
    } else { ARG(0) = c->r[16]; c->r[31] = 0x089D10D4u; f_08821AA8(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

SFA_FUNC(089D1660, until_count_16e0) { until_count(c, f_089D16E0, 0x089D16A8u, f_089D1744, 0x089D16B8u, 0x089D16C0u); }

/* (obj, counter): until the count, 0x089D44D4 then (once started 0x08821044 and 0x08821AA8)
 * 0x088215C4; then the state (+4) 2. */
SFA_FUNC(089D453C, until_count_44d4) {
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
        int on = c->r[5] != 0;
        c->r[5] = ARG(0);
        ARG(0) = c->r[16];
        if (on) {
            c->r[31] = 0x089D4590u; f_08821044(c);
            ARG(0) = c->r[16]; c->r[31] = 0x089D4598u; f_08821AA8(c);
        } else { c->r[31] = 0x089D4580u; f_089D44D4(c); }
        ARG(0) = c->r[16]; c->r[31] = 0x089D45A0u; f_088215C4(c);
    } else {
        ARG(0) = 2;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

SFA_FUNC(089D4784, until_count_4804) { until_count(c, f_089D4804, 0x089D47CCu, f_089D4878, 0x089D47DCu, 0x089D47E4u); }
SFA_FUNC(089D4900, until_count_4980) { until_count(c, f_089D4980, 0x089D4948u, f_089D49D8, 0x089D4958u, 0x089D4960u); }

/* (obj, counter): until the count, the step's (+5) handler from the table (obj, counter), then mid
 * and 0x088215C4; then the state (+4) 2. */
static void until_table(Cpu *c, uint32_t table, uint32_t bi, void (*mid)(Cpu *), uint32_t bm,
                        uint32_t be) {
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
        c->r[5] = ARG(0);
        ARG(0) = (*B(c->r[16] + 5) << 2) + table;
        c->r[6] = table;
        c->r[6] = *W(ARG(0));
        ARG(0) = c->r[16]; c->r[31] = bi; rt_call_indirect(c, c->r[6]);
        ARG(0) = c->r[16]; c->r[31] = bm; mid(c);
        ARG(0) = c->r[16]; c->r[31] = be; f_088215C4(c);
    } else {
        ARG(0) = 2;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj, counter): until the count, a at step 0 or b at step 1 (obj, counter), then 0x088215C4;
 * then the state (+4) 2. */
static void until_step2(Cpu *c, void (*a)(Cpu *), uint32_t ba, void (*b)(Cpu *), uint32_t bb,
                        uint32_t be) {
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
        if (c->r[5] == 0) { c->r[5] = ARG(0); ARG(0) = c->r[16]; c->r[31] = ba; a(c); }
        else {
            int one = c->r[5] == c->r[6];
            c->r[5] = ARG(0);
            if (one) { ARG(0) = c->r[16]; c->r[31] = bb; b(c); }
        }
        ARG(0) = c->r[16]; c->r[31] = be; f_088215C4(c);
    } else {
        ARG(0) = 2;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): out on +76 with the +83 timer 30 (ground gdx / glk, airborne adx / alk), then fn;
 * then 0x08861848. */
static void out76_b83(Cpu *c, uint32_t gdx, uint32_t glk, uint32_t gb, uint32_t adx, uint32_t alk,
                      uint32_t ab, void (*fn)(Cpu *), uint32_t b2, uint32_t b3) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 76);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 0xFFFFFFFFu;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 237) = (uint8_t)c->r[5];
        ARG(0) = c->r[16] + 0x53;
        c->r[5] = 0x1E;
        *B(ARG(0)) = (uint8_t)c->r[5];
        ARG(0) = (uint32_t)S8(c->r[16] + 73);
        int ground = ARG(0) == 0;
        ARG(0) = c->r[16];
        if (ground) { c->r[5] = gdx; c->r[6] = glk; c->r[31] = gb; f_088823E0(c); }
        else { c->r[5] = adx; c->r[6] = alk; c->r[31] = ab; f_088823E0(c); }
        ARG(0) = c->r[16]; c->r[31] = b2; fn(c);
    }
    ARG(0) = c->r[16]; c->r[31] = b3; f_08861848(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj, other): its +18 countdown; when it runs out its fields (+2..+22, +72, +69) cleared, the
 * other's +15 / +81 cleared, +43 set, 0x08821F9C (other) and 0x08814320. */
SFA_FUNC(0882B460, countdown_reset) {
    c->r[29] -= 0x10;
    c->r[6] = (uint32_t)S16(ARG(0) + 18);
    c->r[7] = c->r[5];
    c->r[5] = c->r[6] - 1;
    c->r[6] = c->r[5] << 16;
    *H(ARG(0) + 18) = (uint16_t)c->r[5];
    c->r[5] = ARG(0);
    c->r[6] = (uint32_t)((int32_t)c->r[6] >> 16);
    *W(c->r[29]) = c->r[31];
    ARG(0) = c->r[7];
    if ((int32_t)c->r[6] < 0) {
        *H(c->r[5] + 2) = 0;
        *H(c->r[5] + 22) = 0;
        *H(c->r[5] + 20) = 0;
        *H(c->r[5] + 18) = 0;
        *H(c->r[5] + 16) = 0;
        *H(c->r[5] + 14) = 0;
        *H(c->r[5] + 10) = 0;
        *H(c->r[5] + 8) = 0;
        *H(c->r[5] + 6) = 0;
        *H(c->r[5] + 4) = 0;
        *B(ARG(0) + 15) = 0;
        *B(c->r[5] + 72) = 0;
        *B(ARG(0) + 81) = 0;
        *B(c->r[5] + 69) = 0;
        ARG(0) = 1;
        *B(c->r[5] + 43) = (uint8_t)ARG(0);
        c->r[31] = 0x0882B4D0u; f_08821F9C(c);
        c->r[31] = 0x0882B4D8u; f_08814320(c);
    }
    c->r[31] = *W(c->r[29]);
    c->r[29] += 0x10;
}

/* (obj, _, count): 0x08835AD8 against the four sides' records (0x092E3EA0 on, 0x498 apart); with
 * none of them, *count on. */
SFA_FUNC(088359AC, count_if_none) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 16) = c->r[6];
    *W(c->r[29] + 24) = c->r[17];
    *W(c->r[29] + 28) = c->r[31];
    c->r[5] = 0x092E3EA0u; c->r[31] = 0x088359D0u; f_08835AD8(c);
    c->r[17] = c->r[2];
    ARG(0) = c->r[16];
    c->r[5] = 0x092E4338u; c->r[31] = 0x088359E4u; f_08835AD8(c);
    c->r[17] |= c->r[2];
    ARG(0) = c->r[16];
    c->r[5] = 0x092E47D0u; c->r[31] = 0x088359F8u; f_08835AD8(c);
    c->r[17] |= c->r[2];
    ARG(0) = c->r[16];
    c->r[5] = 0x092E4C68u; c->r[31] = 0x08835A0Cu; f_08835AD8(c);
    c->r[5] = c->r[17] | c->r[2];
    ARG(0) = *W(c->r[29] + 16);
    if (c->r[5] == 0) {
        c->r[5] = *B(ARG(0)) + 1;
        *B(ARG(0)) = (uint8_t)c->r[5];
    }
    c->r[16] = *W(c->r[29] + 20);
    c->r[17] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (obj): by its +11: below 2 0x08821F9C and 0x089E0B64 (0xFF000080, 0xFF000080, 0xFF000010); 2 or
 * 3 0x08821F58; then 0x0881781C, the frame count (0x08E7591A) on and 0x0883E04C. */
SFA_FUNC(0883DFB8, by_11_frame) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 11);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = (int32_t)ARG(0) < 2;
    int low = c->r[5] != 0;
    c->r[5] = 2;
    if (low) {
        c->r[31] = 0x0883DFE0u; f_08821F9C(c);
        ARG(0) = 0xFF000080u;
        c->r[6] = 0xFF000010u;
        c->r[5] = ARG(0);
        c->r[31] = 0x0883DFF8u; f_089E0B64(c);
    } else {
        int two = ARG(0) == c->r[5];
        c->r[5] = 3;
        if (two || ARG(0) == c->r[5]) { c->r[31] = 0x0883E018u; f_08821F58(c); }
    }
    c->r[31] = 0x0883E020u; f_0881781C(c);
    ARG(0) = 0x08E70000u;
    c->r[5] = ARG(0) + 0x5910;
    c->r[6] = *H(c->r[5] + 10) + 1;
    ARG(0) = c->r[16];
    *H(c->r[5] + 10) = (uint16_t)c->r[6];
    c->r[31] = 0x0883E03Cu; f_0883E04C(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (key, value): when 0x089F33E4 (key, 0x09523824, 6) matches, a 0x94 record on the stack (zeroed,
 * the key's two words) goes to 0x088DCE6C; the value is stored at the result's +228 (or at
 * 0x09523904 on no match). */
SFA_FUNC(088DD08C, make_record_228) {
    c->r[29] -= 0xC0;
    *W(c->r[29] + 172) = c->r[18];
    c->r[18] = 0x09520000u;
    *W(c->r[29] + 164) = c->r[16];
    c->r[16] = c->r[5];
    c->r[18] += 0x3820;
    *W(c->r[29] + 168) = c->r[17];
    c->r[17] = ARG(0);
    c->r[5] = c->r[18] + 4;
    *W(c->r[29] + 176) = c->r[31];
    c->r[6] = 6; c->r[31] = 0x088DD0BCu; f_089F33E4(c);
    if (c->r[2] != 0) {
        c->r[18] = c->r[29] + 0x10;
        ARG(0) = c->r[18];
        c->r[5] = 0;
        c->r[6] = 0x94; c->r[31] = 0x088DD0D8u; f_089F3470(c);
        ARG(0) = *W(c->r[17]);
        c->r[5] = *W(c->r[17] + 4);
        *W(c->r[29] + 16) = ARG(0);
        *W(c->r[29] + 20) = c->r[5];
        ARG(0) = c->r[18]; c->r[31] = 0x088DD0F0u; f_088DCE6C(c);
        c->r[18] = c->r[2];
    }
    if (c->r[18] != 0) *W(c->r[18] + 228) = c->r[16];
    c->r[16] = *W(c->r[29] + 164);
    c->r[17] = *W(c->r[29] + 168);
    c->r[18] = *W(c->r[29] + 172);
    c->r[31] = *W(c->r[29] + 176);
    c->r[29] += 0xC0;
}

/* (sprite): set up 0xA0 x 0x70 with look 12, colours 0xA0 and layers 7; then 0x088EA464. */
SFA_FUNC(088EA3E4, sprite_setup_a0) {
    c->r[29] -= 0x20;
    c->r[5] = 7;
    *B(ARG(0) + 55) = (uint8_t)c->r[5];
    *B(ARG(0) + 56) = (uint8_t)c->r[5];
    c->r[5] = 0xA0;
    *B(ARG(0) + 2) = 0;
    c->r[6] = 0x70;
    *B(ARG(0) + 136) = (uint8_t)c->r[5];
    *H(ARG(0) + 6) = (uint16_t)c->r[6];
    *H(ARG(0) + 24) = 0;
    c->r[6] = 0xA0;
    *H(ARG(0) + 12) = 0;
    c->r[7] = 0xC;
    *H(ARG(0) + 14) = (uint16_t)c->r[6];
    *H(ARG(0) + 26) = (uint16_t)c->r[7];
    *B(ARG(0) + 39) = 0;
    *B(ARG(0) + 38) = 0;
    *B(ARG(0) + 37) = 0;
    *B(ARG(0) + 36) = 0;
    *B(ARG(0) + 45) = (uint8_t)c->r[5];
    *B(ARG(0) + 44) = (uint8_t)c->r[5];
    *B(ARG(0) + 43) = (uint8_t)c->r[5];
    *B(ARG(0) + 42) = (uint8_t)c->r[5];
    *B(ARG(0) + 51) = (uint8_t)c->r[5];
    *B(ARG(0) + 50) = (uint8_t)c->r[5];
    *B(ARG(0) + 49) = (uint8_t)c->r[5];
    *W(c->r[29] + 16) = c->r[31];
    *B(ARG(0) + 48) = (uint8_t)c->r[5];
    c->r[31] = 0x088EA458u; f_088EA464(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): 0x0891A234, 0x0891B9E0; landing (y below the floor) the state (+7) on, y at the floor,
 * grounded, 0x08821368 (0) and move 0x1A or 0x1B by its low bit; else 0x08861848. */
SFA_FUNC(0891A11C, land_1a_1b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0891A130u; f_0891A234(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0891A138u; f_0891B9E0(c);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (int32_t)c->r[5] < (int32_t)ARG(0);
    if (c->r[5] == 0) { ARG(0) = c->r[16]; c->r[31] = 0x0891A154u; f_08861848(c); }
    else {
        c->r[5] = *B(c->r[16] + 7);
        c->r[6] = 0;
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        *B(c->r[16] + 73) = 0;
        ARG(0) = 0;
        *H(c->r[16] + 20) = 0;
        c->r[31] = 0x0891A17Cu; f_08821368(c);
        ARG(0) = c->r[2] & 1;
        int odd = ARG(0) != 0;
        ARG(0) = c->r[16];
        if (odd) { c->r[5] = 0x1A; c->r[31] = 0x0891A194u; f_088616EC(c); }
        else { c->r[5] = 0x1B; c->r[31] = 0x0891A1A4u; f_088616EC(c); }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

SFA_FUNC(08923030, out76_38a8) { out76_b83(c, 0, 0x59, 0x0892309Cu, 0xFFFFFFE3u, 0x56, 0x08923088u, f_089238A8, 0x089230A4u, 0x089230ACu); }

/* (fighter): 0x08929154 set stops it (+104 / +96); with 0x0892919C set and y below the floor the
 * state (+7) on, y at the floor (+20 word), grounded and move 0x11; else 0x08861848. */
SFA_FUNC(08925314, land_move11) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08925328u; f_08929154(c);
    if (c->r[2] != 0) { *W(c->r[16] + 104) = 0; *W(c->r[16] + 96) = 0; }
    ARG(0) = c->r[16]; c->r[31] = 0x08925340u; f_0892919C(c);
    if (c->r[2] == 0) { ARG(0) = c->r[16]; c->r[31] = 0x08925350u; f_08861848(c); }
    else {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
        if (c->r[5] != 0) { ARG(0) = c->r[16]; c->r[31] = 0x08925370u; f_08861848(c); }
        else {
            c->r[5] = *B(c->r[16] + 7);
            ARG(0) <<= 16;
            c->r[5] += 1;
            *B(c->r[16] + 7) = (uint8_t)c->r[5];
            *W(c->r[16] + 20) = ARG(0);
            *B(c->r[16] + 73) = 0;
            ARG(0) = c->r[16];
            c->r[5] = 0x11; c->r[31] = 0x08925398u; f_0886163C(c);
        }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): with +386 set 0x0892AB20; else reset to state 1/0/7/0 (+236 5, +235 / +777 set,
 * facing from +697, +573 0x18, the owner's +127 20) and move 1. */
SFA_FUNC(0892ABD8, reset_move1) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 386);
    *W(c->r[29] + 16) = c->r[31];
    int set = c->r[5] != 0;
    c->r[5] = 1;
    if (set) { c->r[31] = 0x0892ABF4u; f_0892AB20(c); }
    else {
        *B(ARG(0) + 4) = (uint8_t)c->r[5];
        c->r[5] = 7;
        *B(ARG(0) + 5) = 0;
        *B(ARG(0) + 6) = (uint8_t)c->r[5];
        c->r[5] = 5;
        *B(ARG(0) + 7) = 0;
        c->r[6] = 1;
        *B(ARG(0) + 236) = (uint8_t)c->r[5];
        *B(ARG(0) + 235) = (uint8_t)c->r[6];
        c->r[5] = (uint32_t)S8(ARG(0) + 697);
        *B(ARG(0) + 127) = 0;
        *B(ARG(0) + 696) = 0;
        c->r[7] = 0x18;
        *B(ARG(0) + 11) = (uint8_t)c->r[5];
        *B(ARG(0) + 573) = (uint8_t)c->r[7];
        c->r[5] = *W(ARG(0) + 92);
        *B(ARG(0) + 777) = (uint8_t)c->r[6];
        c->r[6] = 0x14;
        *B(c->r[5] + 127) = (uint8_t)c->r[6];
        c->r[5] = 1; c->r[31] = 0x0892AC54u; f_088616EC(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): 0x0892FB60 (obj, its +194 * 2 + 6, the 0x08A6DA8E entry); then 0x08861674 with the
 * result, or 30 (state 2) when +194 is 1 and +290 bit 1 is set. */
SFA_FUNC(0892FA7C, by_194_1674) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[5] = 0x08A70000u;
    c->r[6] = ARG(0) << 1;
    ARG(0) += ARG(0);
    c->r[5] += 0xFFFFDA8Eu;
    c->r[6] += 6;
    ARG(0) += c->r[5];
    c->r[5] = c->r[6] & 0xFFFF;
    c->r[6] = (uint32_t)S16(ARG(0));
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x0892FAB8u; f_0892FB60(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    c->r[6] = 1;
    ARG(0) = c->r[2];
    if (c->r[5] != c->r[6]) c->r[5] = ARG(0) & 0xFFFF;
    else {
        c->r[5] = *H(c->r[16] + 290) & 2;
        int bit = c->r[5] != 0;
        c->r[5] = ARG(0) & 0xFFFF;
        if (bit) {
            ARG(0) = 2;
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            ARG(0) = 0x1E;
            c->r[5] = ARG(0) & 0xFFFF;
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0892FAF0u; f_08861674(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): at +77 3: cleared, the state (+7) on, stopped, 0x08880C8C, 0x0887C408 (its character,
 * 0x2C), thrown up (+100 0x5C000, y -0x5400, airborne, +656 set) and 0x08861724 (0x13). */
SFA_FUNC(08934574, throw_up_13) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    c->r[6] = 3;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == c->r[6]) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 77) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *W(c->r[16] + 104) = 0;
        *W(c->r[16] + 96) = 0;
        ARG(0) = c->r[16]; c->r[31] = 0x089345B0u; f_08880C8C(c);
        c->r[5] = (uint32_t)S8(c->r[16] + 337);
        ARG(0) = c->r[16];
        c->r[6] = 0x2C; c->r[31] = 0x089345C0u; f_0887C408(c);
        ARG(0) = 0x5C000;
        c->r[5] = 0xFFFFAC00u;
        *W(c->r[16] + 100) = ARG(0);
        ARG(0) = 1;
        *W(c->r[16] + 108) = c->r[5];
        *B(c->r[16] + 73) = (uint8_t)ARG(0);
        *B(c->r[16] + 656) = (uint8_t)ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = 0x13; c->r[31] = 0x089345ECu; f_08861724(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

SFA_FUNC(0893E810, out76_06ec) { out76_b83(c, 2, 0x55, 0x0893E87Cu, 0, 0x55, 0x0893E868u, f_089406EC, 0x0893E884u, 0x0893E88Cu); }
SFA_FUNC(089CFFF0, until_table_64f4) { until_table(c, 0x08AB64F4u, 0x089D0044u, f_089D8EEC, 0x089D004Cu, 0x089D0054u); }
SFA_FUNC(089D016C, until_table_6500) { until_table(c, 0x08AB6500u, 0x089D01C0u, f_089D8EEC, 0x089D01C8u, 0x089D01D0u); }

/* (obj): 0x08821044; on landing (the floor not above y) the step (+5) on, 0x089D8BF8 and
 * 0x089D8C40 (0x2A, or 0x25 at +73 30); else 0x08821AA8; then 0x088215C4. */
SFA_FUNC(089D0BD0, land_8c40) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089D0BE4u; f_08821044(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132) & 0xFFFF;
    c->r[5] = (uint32_t)S16(c->r[16] + 22) & 0xFFFF;
    ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (ARG(0) == 0) {
        c->r[5] = *B(c->r[16] + 5);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 5) = (uint8_t)c->r[5];
        c->r[31] = 0x089D0C14u; f_089D8BF8(c);
        c->r[5] = (uint32_t)S8(c->r[16] + 73);
        ARG(0) = 0x2A;
        c->r[6] = 0x1E;
        if (c->r[5] == c->r[6]) ARG(0) = 0x25;
        c->r[5] = ARG(0);
        ARG(0) = c->r[16]; c->r[31] = 0x089D0C34u; f_089D8C40(c);
    } else { ARG(0) = c->r[16]; c->r[31] = 0x089D0C44u; f_08821AA8(c); }
    ARG(0) = c->r[16]; c->r[31] = 0x089D0C4Cu; f_088215C4(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

SFA_FUNC(089D1544, until_step2_15cc) { until_step2(c, f_089D15CC, 0x089D158Cu, f_089D1614, 0x089D15A4u, 0x089D15ACu); }

/* (obj): moved (x by its speed, the speed by +104), 0x089CF024; on the ground (+78 clear) the step
 * (+5) on with speed -2, step 0.5 and +92 2.0; then 0x08821AA8. */
SFA_FUNC(089D463C, move_bounce) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *W(c->r[16] + 16);
    c->r[5] = *W(c->r[16] + 96);
    c->r[6] = *W(c->r[16] + 104);
    ARG(0) += c->r[5];
    *W(c->r[16] + 16) = ARG(0);
    ARG(0) = c->r[5] + c->r[6];
    *W(c->r[16] + 96) = ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x089D4670u; f_089CF024(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 78);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 5);
        c->r[5] = 0xFFFE0000u;
        ARG(0) += 1;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
        ARG(0) = 0x8000;
        *W(c->r[16] + 96) = c->r[5];
        *W(c->r[16] + 104) = ARG(0);
        ARG(0) = c->r[16] + 0x58;
        c->r[5] = 0x20000;
        *W(ARG(0) + 4) = c->r[5];
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089D46ACu; f_08821AA8(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

SFA_FUNC(089D6668, until_table_6868) { until_table(c, 0x08AB6868u, 0x089D66BCu, f_089D6840, 0x089D66C4u, 0x089D66CCu); }
SFA_FUNC(089D6A20, until_table_6878) { until_table(c, 0x08AB6878u, 0x089D6A74u, f_089D6840, 0x089D6A7Cu, 0x089D6A84u); }
SFA_FUNC(089DC8B4, until_step2_c544) { until_step2(c, f_089DC544, 0x089DC8FCu, f_089DC6EC, 0x089DC914u, 0x089DC91Cu); }
