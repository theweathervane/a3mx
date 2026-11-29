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
void f_0880A6CC(Cpu *c); void f_0880B6CC(Cpu *c); void f_088177A0(Cpu *c); void f_08817834(Cpu *c);
void f_08821044(Cpu *c); void f_08821424(Cpu *c); void f_088215C4(Cpu *c); void f_0882196C(Cpu *c);
void f_088219B0(Cpu *c); void f_08821AA8(Cpu *c); void f_08822EAC(Cpu *c); void f_08837098(Cpu *c);
void f_088370D8(Cpu *c); void f_08837690(Cpu *c); void f_0883771C(Cpu *c); void f_08848630(Cpu *c);
void f_0886163C(Cpu *c); void f_088616EC(Cpu *c); void f_08861724(Cpu *c); void f_08861848(Cpu *c);
void f_08862004(Cpu *c); void f_0886469C(Cpu *c); void f_0886B144(Cpu *c); void f_0886CA2C(Cpu *c);
void f_0886D440(Cpu *c); void f_0886D468(Cpu *c); void f_0886DDCC(Cpu *c); void f_0886E3CC(Cpu *c);
void f_0887C614(Cpu *c); void f_0887D144(Cpu *c); void f_0888288C(Cpu *c); void f_08883818(Cpu *c);
void f_08883B08(Cpu *c); void f_08883B50(Cpu *c); void f_08887AFC(Cpu *c); void f_088B9F50(Cpu *c);
void f_088D3EC0(Cpu *c); void f_088D4CC8(Cpu *c); void f_088E11C0(Cpu *c); void f_088E12FC(Cpu *c);
void f_088EFBF4(Cpu *c); void f_088EFEF0(Cpu *c); void f_088F3F48(Cpu *c); void f_088F3FA4(Cpu *c);
void f_088F8A9C(Cpu *c); void f_088F8AF8(Cpu *c); void f_08912F48(Cpu *c); void f_089195F4(Cpu *c);
void f_0892DC70(Cpu *c); void f_08936594(Cpu *c); void f_08941D14(Cpu *c); void f_089455BC(Cpu *c);
void f_0894670C(Cpu *c); void f_08946C9C(Cpu *c); void f_08947BD0(Cpu *c); void f_08948690(Cpu *c);
void f_08956840(Cpu *c); void f_08956880(Cpu *c); void f_0895A644(Cpu *c); void f_0895FBA8(Cpu *c);
void f_0897AF00(Cpu *c); void f_0897EED0(Cpu *c); void f_0897FD20(Cpu *c); void f_0898947C(Cpu *c);
void f_0898B0F0(Cpu *c); void f_0898BCDC(Cpu *c); void f_0898D634(Cpu *c); void f_0898EC4C(Cpu *c);
void f_0899311C(Cpu *c); void f_089A1658(Cpu *c); void f_089A9144(Cpu *c); void f_089A9D68(Cpu *c);
void f_089CA098(Cpu *c); void f_089CA224(Cpu *c); void f_089CF024(Cpu *c); void f_089D89A4(Cpu *c);
void f_089D8BF8(Cpu *c); void f_089D8C40(Cpu *c); void f_089DC488(Cpu *c); void f_089DD414(Cpu *c);
void hle_sceKernelTerminateDeleteThread(Cpu *c);

/* The state (+7) on, 0x0886D440 and 0x088370D8, then move 0x2B, or 0x2F with +73 (each call from
 * its own return address). */
static void step7_2b_2f(Cpu *c, uint32_t b1, uint32_t b2, uint32_t b2b, uint32_t b2f) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] += 1;
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    c->r[31] = b1; f_0886D440(c);
    ARG(0) = c->r[16]; c->r[31] = b2; f_088370D8(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 73);
    int alt = ARG(0) != 0;
    ARG(0) = c->r[16];
    if (alt) { c->r[5] = 0x2F; c->r[31] = b2f; f_0886163C(c); }
    else { c->r[5] = 0x2B; c->r[31] = b2b; f_0886163C(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): the 196s cleared (0x089195F4) when +386 is clear, the gauge (+366) is 48 or more and
 * the flag at +at is clear; 0 otherwise. */
static void clear_196s_if(Cpu *c, uint32_t at, int sgn, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 386);
    *W(c->r[29] + 16) = c->r[31];
    c->r[2] = 0;
    if (c->r[5] == 0) {
        c->r[5] = (uint32_t)S16(ARG(0) + 366);
        c->r[5] = (int32_t)c->r[5] < 48;
        if (c->r[5] == 0) {
            c->r[5] = sgn ? (uint32_t)S8(ARG(0) + at) : *B(ARG(0) + at);
            c->r[2] = 0;
            if (c->r[5] == 0) { c->r[31] = back; f_089195F4(c); }
        }
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): the state on, then move 0x2B / 0x2F. */
SFA_FUNC(088FF07C, step7_2b_2f_a) { step7_2b_2f(c, 0x088FF09Cu, 0x088FF0A4u, 0x088FF0CCu, 0x088FF0BCu); }

/* (fighter): the state on, then move 0x2B / 0x2F. */
SFA_FUNC(08916DC8, step7_2b_2f_b) { step7_2b_2f(c, 0x08916DE8u, 0x08916DF0u, 0x08916E08u, 0x08916E18u); }

/* (fighter): the 196s cleared with a stock and +536 clear. */
SFA_FUNC(089194EC, clear_196s_if_536) { clear_196s_if(c, 536, 0, 0x0891953Cu); }

/* (fighter): the 196s cleared with a stock and +540 clear. */
SFA_FUNC(08919548, clear_196s_if_540) { clear_196s_if(c, 540, 1, 0x08919598u); }

/* (fighter): the state on, then move 0x2B / 0x2F. */
SFA_FUNC(08927EA4, step7_2b_2f_c) { step7_2b_2f(c, 0x08927EC4u, 0x08927ECCu, 0x08927EE4u, 0x08927EF4u); }

/* (fighter): +197 3, +235 1, +573 clear, 0x0892DC70, +192 2, +193 / +194 clear and move 0x1D
 * (0x088616EC). */
SFA_FUNC(0892E0B4, setup_197_move1d) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 3; c->r[5] = 1;
    *B(c->r[16] + 197) = (uint8_t)ARG(0);
    *B(c->r[16] + 235) = (uint8_t)c->r[5];
    *B(c->r[16] + 573) = 0;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x0892E0E0u; f_0892DC70(c);
    ARG(0) = 2;
    *B(c->r[16] + 192) = (uint8_t)ARG(0);
    *B(c->r[16] + 193) = 0;
    *B(c->r[16] + 194) = 0;
    ARG(0) = c->r[16];
    c->r[5] = 0x1D; c->r[31] = 0x0892E0FCu; f_088616EC(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): the state (+7) on, +262 set, 0x0886CA2C (fighter, 2), its pull (+108) down by 0x6000,
 * 0x08837098 and 0x08936594. */
SFA_FUNC(08936538, step7_jump_6594) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7) + 1;
    c->r[5] = 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 262) = (uint8_t)c->r[5];
    ARG(0) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 2; c->r[31] = 0x08936568u; f_0886CA2C(c);
    c->r[5] = *W(c->r[16] + 108);
    ARG(0) = c->r[16];
    c->r[5] += 0xFFFFA000u;
    *W(c->r[16] + 108) = c->r[5];
    c->r[31] = 0x0893657Cu; f_08837098(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08936584u; f_08936594(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): the state on, then move 0x2B / 0x2F. */
SFA_FUNC(089382E0, step7_2b_2f_d) { step7_2b_2f(c, 0x08938300u, 0x08938308u, 0x08938320u, 0x08938330u); }

/* (fighter): the state on, then move 0x2B / 0x2F. */
SFA_FUNC(0893E7B0, step7_2b_2f_e) { step7_2b_2f(c, 0x0893E7D0u, 0x0893E7D8u, 0x0893E800u, 0x0893E7F0u); }

/* (obj): 0x089455BC; once its speed (+100) turns negative state 15 (+7), pull -0x8000 and +104 /
 * +96 cleared; then 0x08861848. */
SFA_FUNC(08945A70, peak_state15) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08945A84u; f_089455BC(c);
    ARG(0) = *W(c->r[16] + 100);
    int up = (int32_t)ARG(0) >= 0;
    ARG(0) = 0xF;
    if (!up) {
        c->r[5] = 0xFFFF8000u;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *W(c->r[16] + 108) = c->r[5];
        *W(c->r[16] + 104) = 0;
        *W(c->r[16] + 96) = 0;
        ARG(0) = c->r[16]; c->r[31] = 0x08945AACu; f_08861848(c);
    } else { ARG(0) = c->r[16]; c->r[31] = 0x08945ABCu; f_08861848(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): with +96 negative state 6 (+7) and move 0x17 + +194 (0x088616EC); else 0x08956840 and
 * 0x08861848. */
SFA_FUNC(089557B4, by_96_move17) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 96);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 194);
        c->r[5] = 6;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = (ARG(0) + 0x17) & 0xFFFF;
        ARG(0) = c->r[16]; c->r[31] = 0x089557E8u; f_088616EC(c);
    } else {
        ARG(0) = c->r[16]; c->r[31] = 0x089557F8u; f_08956840(c);
        ARG(0) = c->r[16]; c->r[31] = 0x08955800u; f_08861848(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): the state on, then move 0x2B / 0x2F. */
SFA_FUNC(089598FC, step7_2b_2f_f) { step7_2b_2f(c, 0x0895991Cu, 0x08959924u, 0x0895993Cu, 0x0895994Cu); }

/* (fighter): the state on, then move 0x2B / 0x2F. */
SFA_FUNC(0895CF28, step7_2b_2f_g) { step7_2b_2f(c, 0x0895CF48u, 0x0895CF50u, 0x0895CF68u, 0x0895CF78u); }

/* (fighter): the state on, then move 0x2B / 0x2F. */
SFA_FUNC(08964AD4, step7_2b_2f_h) { step7_2b_2f(c, 0x08964AF4u, 0x08964AFCu, 0x08964B14u, 0x08964B24u); }

/* (fighter): the state on, then move 0x2B / 0x2F. */
SFA_FUNC(0896D038, step7_2b_2f_i) { step7_2b_2f(c, 0x0896D058u, 0x0896D060u, 0x0896D088u, 0x0896D078u); }

/* (fighter): the state on, then move 0x2B / 0x2F. */
SFA_FUNC(08973C40, step7_2b_2f_j) { step7_2b_2f(c, 0x08973C60u, 0x08973C68u, 0x08973C80u, 0x08973C90u); }

/* (fighter): 0x0897EED0 when +362 has the button for its facing (0x08A92770 by +11); then
 * 0x0897FD20. */
SFA_FUNC(0897F0F0, by_facing_button) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 11);
    c->r[7] = 0x08A92770u;
    c->r[5] += c->r[5];
    c->r[6] = *H(ARG(0) + 362);
    c->r[5] += c->r[7];
    c->r[5] = *H(c->r[5]);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[6] & c->r[5];
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) != 0) { ARG(0) = c->r[16]; c->r[31] = 0x0897F130u; f_0897EED0(c); }
    ARG(0) = c->r[16]; c->r[31] = 0x0897F138u; f_0897FD20(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): first (+7 clear) a child 0x3E (look +692) tied to it (+88); then 0x0898947C and
 * 0x08861848. */
SFA_FUNC(0898941C, first_child_3e) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[31];
    int started = ARG(0) != 0;
    ARG(0) += 1;
    if (!started) {
        c->r[5] = (uint32_t)S8(c->r[16] + 692);
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        c->r[5] &= 0xFF;
        ARG(0) = 0x3E; c->r[31] = 0x0898944Cu; f_08822EAC(c);
        ARG(0) = c->r[2];
        if (ARG(0) != 0) *W(ARG(0) + 88) = c->r[16];
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08989464u; f_0898947C(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0898946Cu; f_08861848(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): the state on, then move 0x2B / 0x2F. */
SFA_FUNC(0898A9FC, step7_2b_2f_k) { step7_2b_2f(c, 0x0898AA1Cu, 0x0898AA24u, 0x0898AA3Cu, 0x0898AA4Cu); }

/* (obj): 0x08861848; 0x0898BCDC with +77; then 0x0886469C once the owner is gone, else
 * 0x0898B0F0. */
SFA_FUNC(0898BC7C, by_77_bcdc_then) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0898BC90u; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) { ARG(0) = c->r[16]; c->r[31] = 0x0898BCA4u; f_0898BCDC(c); }
    ARG(0) = (uint32_t)S8(c->r[16] + 75) & 0x80;
    if (ARG(0) != 0) { ARG(0) = c->r[16]; c->r[31] = 0x0898BCBCu; f_0886469C(c); }
    else { ARG(0) = c->r[16]; c->r[31] = 0x0898BCCCu; f_0898B0F0(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): 0x0898D634 (obj, row * 16) for rows 7 down to 0. */
SFA_FUNC(0898D580, rows_d634) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 7;
    c->r[16] = ARG(0);
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[17] << 4;
    do {
        c->r[5] = (uint32_t)(int32_t)(int16_t)ARG(0);
        ARG(0) = c->r[16]; c->r[31] = 0x0898D5ACu; f_0898D634(c);
        ARG(0) = c->r[17] - 1;
        c->r[17] = (uint32_t)(int32_t)(int16_t)ARG(0);
        ARG(0) = c->r[17] << 4;
    } while ((int32_t)c->r[17] >= 0);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj): layer 2 (+9), +82 0x60, x from the parent (+88), look 0x08A94BB0's +32 and 0x0888288C. */
SFA_FUNC(0898DD40, start_on_parent_x) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *W(c->r[16] + 88);
    c->r[5] = 2; c->r[6] = 0x60;
    *B(c->r[16] + 9) = (uint8_t)c->r[5];
    *H(c->r[16] + 82) = (uint16_t)c->r[6];
    ARG(0) = (uint32_t)S16(ARG(0) + 18);
    c->r[5] = 0x08A90000u;
    *H(c->r[16] + 18) = (uint16_t)ARG(0);
    ARG(0) = 0x08A94BB0u;
    c->r[5] = *W(ARG(0) + 32);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x0898DD80u; f_0882196C(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0898DD88u; f_0888288C(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (): the eight worker threads (12-byte records at 0x08AD8FE8) stopped: each in use (+0) is
 * marked free and its thread (+8) ended (sceKernelTerminateDeleteThread). */
SFA_FUNC(088055BC, workers_stop) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 0;
    c->r[16] = 0x08AD8FE8u;
    *W(c->r[29] + 24) = c->r[31];
    do {
        ARG(0) = *H(c->r[16]);
        if (ARG(0) != 0) {
            ARG(0) = *W(c->r[16] + 8);
            *H(c->r[16]) = 0;
            c->r[31] = 0x088055F0u; hle_sceKernelTerminateDeleteThread(c);
        }
        c->r[17] += 1;
        ARG(0) = c->r[17] < 8u;
        c->r[16] += 0xC;
    } while (ARG(0) != 0);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (rec): the 0x089FE098 message (at 0x78, 5), 0x08817834 (1, 0), the record reset and marked. */
SFA_FUNC(088176C0, rec_message_reset_1) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 32) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 0x089FE098u;
    c->r[5] = 2; c->r[6] = 0x78; c->r[7] = 5; c->r[8] = 0xB;
    *W(c->r[29] + 36) = c->r[17];
    *W(c->r[29] + 40) = c->r[31];
    c->r[31] = 0x088176F0u; f_0880A6CC(c);
    c->r[17] = 1;
    ARG(0) = 1;
    c->r[5] = 0; c->r[31] = 0x08817700u; f_08817834(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08817708u; f_088177A0(c);
    *B(c->r[16]) = (uint8_t)c->r[17];
    c->r[16] = *W(c->r[29] + 32);
    c->r[17] = *W(c->r[29] + 36);
    c->r[31] = *W(c->r[29] + 40);
    c->r[29] += 0x30;
}

/* (_, _, state): in mode 2 (0x08E75910's +114) 0x088B9F50 (1) and 0x08848630; otherwise the
 * state set (+10 2, +0 1, +1 0) and 0x088B9F50 (1). */
SFA_FUNC(088354A8, state_or_mode2) {
    c->r[29] -= 0x20;
    ARG(0) = 0x08E75910u;
    c->r[7] = (uint32_t)S8(ARG(0) + 114);
    c->r[5] = 2;
    *W(c->r[29] + 16) = c->r[31];
    int mode2 = c->r[7] == c->r[5];
    ARG(0) = c->r[6];
    if (mode2) {
        ARG(0) = 1; c->r[31] = 0x088354F8u; f_088B9F50(c);
        c->r[31] = 0x08835500u; f_08848630(c);
    } else {
        c->r[5] = 2; c->r[6] = 1;
        *B(ARG(0) + 10) = (uint8_t)c->r[5];
        *B(ARG(0)) = (uint8_t)c->r[6];
        *B(ARG(0) + 1) = 0;
        ARG(0) = 1; c->r[31] = 0x088354E4u; f_088B9F50(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (v): v kept at 0x08B01FAE, the sub-page handler (0x08E75910's +10, table at 0x08A123F0) called on
 * 0x08B01FA3, then the shared passes and the end of frame. */
SFA_FUNC(0883DF50, subpage_frame) {
    c->r[29] -= 0x20;
    c->r[5] = 0x08B01FA3u;
    *B(c->r[5] + 11) = (uint8_t)ARG(0);
    ARG(0) = 0x08E75910u;
    ARG(0) = *H(ARG(0) + 10) << 2;
    c->r[6] = 0x08A123F0u;
    ARG(0) += c->r[6];
    c->r[6] = *W(ARG(0));
    *W(c->r[29] + 16) = c->r[31];
    ARG(0) = c->r[5];
    c->r[31] = 0x0883DF8Cu; rt_call_indirect(c, c->r[6]);
    c->r[31] = 0x0883DF94u; f_08837690(c);
    c->r[31] = 0x0883DF9Cu; f_08887AFC(c);
    c->r[31] = 0x0883DFA4u; f_0883771C(c);
    c->r[31] = 0x0883DFACu; f_0880B6CC(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): the state (+7) on, +1 set, +82 45, 0x08883818 (fighter, 1), +656 0x2B and
 * 0x08861724 (fighter, 0x1B). */
SFA_FUNC(0885FD6C, step7_wait45_1b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7) + 1;
    c->r[5] = 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = 0x2D;
    *B(c->r[16] + 1) = (uint8_t)c->r[5];
    *H(c->r[16] + 82) = (uint16_t)ARG(0);
    ARG(0) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 1; c->r[31] = 0x0885FDA4u; f_08883818(c);
    ARG(0) = 0x2B;
    *B(c->r[16] + 656) = (uint8_t)ARG(0);
    ARG(0) = c->r[16];
    c->r[5] = 0x1B; c->r[31] = 0x0885FDB8u; f_08861724(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): 1 after 0x0898EC4C when 0x0899311C is set and 0x092E1228's +56 is 3, else 0. */
SFA_FUNC(0898F1EC, check_311c_ec4c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0898F200u; f_0899311C(c);
    int go = 0;
    c->r[5] = 0x092E0000u;
    if (c->r[2] != 0) {
        c->r[5] = (uint32_t)S16(0x092E1228u + 56);
        ARG(0) = 3;
        go = c->r[5] == ARG(0);
    }
    if (go) {
        ARG(0) = c->r[16]; c->r[31] = 0x0898F224u; f_0898EC4C(c);
        c->r[2] = 1;
    } else c->r[2] = 0;
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): the state on, then move 0x2B / 0x2F. */
SFA_FUNC(0899B74C, step7_2b_2f_l) { step7_2b_2f(c, 0x0899B76Cu, 0x0899B774u, 0x0899B79Cu, 0x0899B78Cu); }

/* (fighter): the state on, then move 0x2B / 0x2F. */
SFA_FUNC(0899F3E8, step7_2b_2f_m) { step7_2b_2f(c, 0x0899F408u, 0x0899F410u, 0x0899F428u, 0x0899F438u); }

/* (fighter): 0x089A1658; +77 negative clears +123, positive steps the state (+7) on (clearing +123
 * when set); then 0x08861848. */
SFA_FUNC(089A1498, by_77_step7_123) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089A14ACu; f_089A1658(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if ((int32_t)ARG(0) < 0) *B(c->r[16] + 123) = 0;
    else if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S8(c->r[16] + 123);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        if (c->r[5] != 0) *B(c->r[16] + 123) = 0;
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089A14E8u; f_08861848(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): the state on, then move 0x2B / 0x2F. */
SFA_FUNC(089A3878, step7_2b_2f_n) { step7_2b_2f(c, 0x089A3898u, 0x089A38A0u, 0x089A38B8u, 0x089A38C8u); }

/* (obj, other): moved; with +77 clear the state (+5) on and 0x089A9144 (obj, other); then freed. */
SFA_FUNC(089A9350, move_step5_9144) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = ARG(0);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = c->r[5];
    c->r[31] = 0x089A936Cu; f_088219B0(c);
    ARG(0) = (uint32_t)S8(c->r[17] + 77);
    if (ARG(0) == 0) {
        c->r[5] = *B(c->r[17] + 5);
        ARG(0) = c->r[17];
        c->r[5] += 1;
        *B(c->r[17] + 5) = (uint8_t)c->r[5];
        c->r[5] = c->r[16]; c->r[31] = 0x089A9390u; f_089A9144(c);
    }
    ARG(0) = c->r[17]; c->r[31] = 0x089A9398u; f_08821424(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): 0x089A9D68 and the countdown (+82); below 0 the state (+6) 4, +82 0x2F and
 * 0x08861724 (fighter, 0x2B). */
SFA_FUNC(089A9B6C, countdown_9d68) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089A9B80u; f_089A9D68(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
    c->r[5] = ARG(0) << 16;
    *H(c->r[16] + 82) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
    int wait = (int32_t)ARG(0) >= 0;
    ARG(0) = 4;
    if (!wait) {
        c->r[5] = 0x2F;
        *B(c->r[16] + 6) = (uint8_t)ARG(0);
        *H(c->r[16] + 82) = (uint16_t)c->r[5];
        ARG(0) = c->r[16];
        c->r[5] = 0x2B; c->r[31] = 0x089A9BB4u; f_08861724(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): the state on, then move 0x2B / 0x2F. */
SFA_FUNC(089B1C50, step7_2b_2f_o) { step7_2b_2f(c, 0x089B1C70u, 0x089B1C78u, 0x089B1C90u, 0x089B1CA0u); }

/* (fighter): the state on, then move 0x2B / 0x2F. */
SFA_FUNC(089B6D00, step7_2b_2f_p) { step7_2b_2f(c, 0x089B6D20u, 0x089B6D28u, 0x089B6D40u, 0x089B6D50u); }

/* (fighter): the state on, then move 0x2B / 0x2F. */
SFA_FUNC(089BD3F0, step7_2b_2f_q) { step7_2b_2f(c, 0x089BD410u, 0x089BD418u, 0x089BD430u, 0x089BD440u); }

/* (fighter): the state on, then move 0x2B / 0x2F. */
SFA_FUNC(089C2D6C, step7_2b_2f_r) { step7_2b_2f(c, 0x089C2D8Cu, 0x089C2D94u, 0x089C2DACu, 0x089C2DBCu); }

/* (obj): its owner record (0x089CA224 by +840's low byte), 0x088D3EC0 and 0x089CA098; once the
 * owner is gone (+75 negative) the record's +125 cleared and 0x0886469C. */
SFA_FUNC(089C7E58, owner_rec_steps) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *W(c->r[16] + 840);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) &= 0xFF;
    c->r[31] = 0x089C7E78u; f_089CA224(c);
    c->r[17] = c->r[2];
    ARG(0) = c->r[16]; c->r[31] = 0x089C7E84u; f_088D3EC0(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089C7E8Cu; f_089CA098(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) {
        *B(c->r[17] + 125) = 0;
        ARG(0) = c->r[16]; c->r[31] = 0x089C7EA4u; f_0886469C(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): the state on, then move 0x2B / 0x2F. */
SFA_FUNC(089C9578, step7_2b_2f_s) { step7_2b_2f(c, 0x089C9598u, 0x089C95A0u, 0x089C95B8u, 0x089C95C8u); }

/* (obj): 0x08821044 and 0x089CF024; without +78 the state (+5) on and 0x089D8C40 (obj, 0), else
 * 0x08821AA8. */
SFA_FUNC(089D56F8, steps_step5_8c40) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089D570Cu; f_08821044(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089D5714u; f_089CF024(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 78);
    if (ARG(0) == 0) {
        c->r[5] = *B(c->r[16] + 5);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 5) = (uint8_t)c->r[5];
        c->r[5] = 0; c->r[31] = 0x089D5738u; f_089D8C40(c);
    } else { ARG(0) = c->r[16]; c->r[31] = 0x089D5748u; f_08821AA8(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): once the owner is gone (+75 negative) the state (+5) on, 0x089D8BF8 and 0x089D8C40 (obj,
 * 0), else 0x08821AA8; then drawn. */
SFA_FUNC(089D70A8, gone_8bf8_draw) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) {
        c->r[5] = *B(c->r[16] + 5);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 5) = (uint8_t)c->r[5];
        c->r[31] = 0x089D70D4u; f_089D8BF8(c);
        ARG(0) = c->r[16];
        c->r[5] = 0; c->r[31] = 0x089D70E0u; f_089D8C40(c);
    } else { ARG(0) = c->r[16]; c->r[31] = 0x089D70F0u; f_08821AA8(c); }
    ARG(0) = c->r[16]; c->r[31] = 0x089D70F8u; f_088215C4(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): 0x089D89A4; once below its floor (+22 < +132) it lands there with its motion cleared and
 * 0x089D8C40 (obj, +116). */
SFA_FUNC(089D8BA0, land_on_floor) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089D8BB4u; f_089D89A4(c);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (int32_t)c->r[5] < (int32_t)ARG(0);
    if (c->r[5] != 0) {
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        *W(c->r[16] + 108) = 0;
        *W(c->r[16] + 104) = 0;
        c->r[5] = *B(c->r[16] + 116);
        *W(c->r[16] + 100) = 0;
        *W(c->r[16] + 96) = 0;
        ARG(0) = c->r[16]; c->r[31] = 0x089D8BE8u; f_089D8C40(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj, arg): the state (+4) on, +38 / +14 cleared, 0x089DD414 (obj, +116) and 0x089DC488 (obj,
 * arg). */
SFA_FUNC(089DC3F0, step4_d414_c488) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 4);
    *W(c->r[29] + 20) = c->r[17];
    ARG(0) += 1;
    c->r[17] = c->r[5];
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    c->r[5] = *B(c->r[16] + 116);
    *H(c->r[16] + 38) = 0;
    *B(c->r[16] + 14) = 0;
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x089DC428u; f_089DD414(c);
    ARG(0) = c->r[16];
    c->r[5] = c->r[17]; c->r[31] = 0x089DC434u; f_089DC488(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* The state (+7) on, +1 set, +82 the wait, 0x08883818 (fighter, kind), +656 the voice and then
 * fn (fighter, move). */
static void step7_wait_voice(Cpu *c, uint32_t wait, uint32_t kind, uint32_t voice, void (*fn)(Cpu *),
                             uint32_t move, uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7) + 1;
    c->r[5] = 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = wait;
    *B(c->r[16] + 1) = (uint8_t)c->r[5];
    *H(c->r[16] + 82) = (uint16_t)ARG(0);
    ARG(0) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = kind; c->r[31] = b1; f_08883818(c);
    ARG(0) = voice;
    *B(c->r[16] + 656) = (uint8_t)ARG(0);
    ARG(0) = c->r[16];
    c->r[5] = move; c->r[31] = b2; fn(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 32 frames, kind 1, voice 0x2B, then 0x08861724 (0x1B). */
SFA_FUNC(0885FF40, wait32_voice2b) { step7_wait_voice(c, 0x20, 1, 0x2B, f_08861724, 0x1B, 0x0885FF78u, 0x0885FF8Cu); }

/* (fighter): 60 frames, kind 1, voice 0x2B, then move 0. */
SFA_FUNC(088600A4, wait60_voice2b) { step7_wait_voice(c, 0x3C, 1, 0x2B, f_0886163C, 0, 0x088600DCu, 0x088600F0u); }

/* (fighter): 60 frames, kind 2, voice 0x2C, then move 0. */
SFA_FUNC(08860208, wait60_voice2c) { step7_wait_voice(c, 0x3C, 2, 0x2C, f_0886163C, 0, 0x08860240u, 0x08860254u); }

/* (fighter): 60 frames, kind 3, voice 0x2D, then move 0. */
SFA_FUNC(0886036C, wait60_voice2d) { step7_wait_voice(c, 0x3C, 3, 0x2D, f_0886163C, 0, 0x088603A4u, 0x088603B8u); }

/* (obj, which): its look record (0x08883B50 (which), at +28) read into +74, +84 and +75, then
 * 0x08883B08 and drawn. */
SFA_FUNC(08883A20, obj_look_record) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[5]; c->r[31] = 0x08883A38u; f_08883B50(c);
    *W(c->r[16] + 28) = c->r[2];
    ARG(0) = *B(c->r[2]);
    c->r[5] = c->r[2] + 1;
    *B(c->r[16] + 74) = (uint8_t)ARG(0);
    ARG(0) = *B(c->r[5]) & 0xFF;
    c->r[5] += 1;
    *H(c->r[16] + 84) = (uint16_t)ARG(0);
    c->r[5] = *B(c->r[5]);
    ARG(0) = c->r[16];
    *B(c->r[16] + 75) = (uint8_t)c->r[5];
    c->r[31] = 0x08883A68u; f_08883B08(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08883A70u; f_088215C4(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (tail, a0 the page, s0 / s1 the game): at 0x0950FF40's +10 2 the page (+6, a0 + 1) is set and
 * 0x088D4CC8 (s1, s0, 0x0950FF40); then the shared passes and the end of frame; s0..s3 and ra
 * restored from the 0x30 frame. */
SFA_FUNC(088D4B88, page_set_tail) {
    c->r[18] = 0x0950FF40u;
    c->r[6] = *B(c->r[18] + 10);
    c->r[5] = 2;
    ARG(0) += 1;
    if (c->r[6] == c->r[5]) {
        *H(c->r[17] + 6) = (uint16_t)ARG(0);
        ARG(0) = c->r[17]; c->r[5] = c->r[16]; c->r[6] = c->r[18];
        c->r[31] = 0x088D4BB4u; f_088D4CC8(c);
    }
    c->r[31] = 0x088D4C9Cu; f_08837690(c);
    c->r[31] = 0x088D4CA4u; f_08887AFC(c);
    c->r[31] = 0x088D4CACu; f_0880B6CC(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[19] = *W(c->r[29] + 28);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

/* (tail, s4 / s1 the link and peer, s0 the session, s5 the counters): 0x088E11C0 (s4, s1, 0) and
 * 0x088E12FC, the session's +30 / +33 cleared, the counters' +2 on with +4 / +6 cleared, and its
 * +36 returned; s0..s5 and ra restored from the 0x40 frame. */
SFA_FUNC(088E2E00, link_round_tail) {
    ARG(0) = c->r[20]; c->r[5] = c->r[17];
    c->r[6] = 0; c->r[31] = 0x088E2E10u; f_088E11C0(c);
    c->r[31] = 0x088E2E18u; f_088E12FC(c);
    *H(c->r[16] + 30) = 0;
    *B(c->r[16] + 33) = 0;
    ARG(0) = *H(c->r[21] + 2);
    *H(c->r[21] + 6) = 0;
    ARG(0) += 1;
    *H(c->r[21] + 2) = (uint16_t)ARG(0);
    *H(c->r[21] + 4) = 0;
    c->r[2] = (uint32_t)S8(c->r[16] + 36);
    c->r[16] = *W(c->r[29] + 24);
    c->r[17] = *W(c->r[29] + 28);
    c->r[18] = *W(c->r[29] + 32);
    c->r[19] = *W(c->r[29] + 36);
    c->r[20] = *W(c->r[29] + 40);
    c->r[21] = *W(c->r[29] + 44);
    c->r[31] = *W(c->r[29] + 48);
    c->r[29] += 0x40;
}

/* (obj): 0x088EFEF0 when 0x088EFBF4 is set; else once the owner is gone the state (+7) on and move
 * 0x21, or 0x08861848. */
SFA_FUNC(088EFE44, by_fbf4_or_move21) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x088EFE58u; f_088EFBF4(c);
    if (c->r[2] != 0) { ARG(0) = c->r[16]; c->r[31] = 0x088EFE68u; f_088EFEF0(c); }
    else {
        ARG(0) = (uint32_t)S8(c->r[16] + 75);
        if ((int32_t)ARG(0) < 0) {
            c->r[5] = *B(c->r[16] + 7);
            ARG(0) = c->r[16];
            c->r[5] += 1;
            *B(c->r[16] + 7) = (uint8_t)c->r[5];
            c->r[5] = 0x21; c->r[31] = 0x088EFE9Cu; f_0886163C(c);
        } else { ARG(0) = c->r[16]; c->r[31] = 0x088EFE80u; f_08861848(c); }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* check (obj) negative runs neg; otherwise once the owner is gone state 3 (+7) and move 0x21, else
 * 0x08861848. */
static void sign_gone_move21(Cpu *c, void (*check)(Cpu *), uint32_t b0, void (*neg)(Cpu *), uint32_t b1,
                             uint32_t b2, uint32_t b3) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = b0; check(c);
    if ((int32_t)c->r[2] < 0) { ARG(0) = c->r[16]; c->r[31] = b1; neg(c); }
    else {
        ARG(0) = (uint32_t)S8(c->r[16] + 75);
        int live = (int32_t)ARG(0) >= 0;
        ARG(0) = 3;
        if (!live) {
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            ARG(0) = c->r[16];
            c->r[5] = 0x21; c->r[31] = b2; f_0886163C(c);
        } else { ARG(0) = c->r[16]; c->r[31] = b3; f_08861848(c); }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): 0x088F3F48 when 0x088F3FA4 is negative, else gone / 0x08861848. */
SFA_FUNC(088F3E54, sign_3fa4_gone) { sign_gone_move21(c, f_088F3FA4, 0x088F3E68u, f_088F3F48, 0x088F3EACu, 0x088F3E8Cu, 0x088F3E9Cu); }

/* (obj): 0x088F8A9C when 0x088F8AF8 is negative, else gone / 0x08861848. */
SFA_FUNC(088F89A8, sign_8af8_gone) { sign_gone_move21(c, f_088F8AF8, 0x088F89BCu, f_088F8A9C, 0x088F8A00u, 0x088F89E0u, 0x088F89F0u); }

/* (fighter): 0x08861848 while +77 is clear; then the state (+7) on, move 0x62 (0x0886B144), speed
 * 0x40000 (+100) and 0x08912F48. */
SFA_FUNC(08912EE8, by_77_move62) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) { ARG(0) = c->r[16]; c->r[31] = 0x08912F08u; f_08861848(c); }
    else {
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 0x62; c->r[31] = 0x08912F28u; f_0886B144(c);
        ARG(0) = 0x40000u;
        *W(c->r[16] + 100) = ARG(0);
        ARG(0) = c->r[16]; c->r[31] = 0x08912F38u; f_08912F48(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): the state (+4) on, +82 32, +72 set, look 0x08A737BC's +8 and 0x08941D14. */
SFA_FUNC(08941CB8, step4_look_37bc) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 4) + 1;
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    c->r[5] = 0x20;
    ARG(0) = c->r[16] + 0x52;
    *B(ARG(0)) = (uint8_t)c->r[5];
    ARG(0) = 1;
    *B(c->r[16] + 72) = (uint8_t)ARG(0);
    ARG(0) = 0x08A737BCu;
    c->r[5] = *W(ARG(0) + 8);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x08941CFCu; f_0882196C(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08941D04u; f_08941D14(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): on 0x08862004 state 5 (+7), y at the floor (+132 << 16), +73 cleared, move 6
 * (0x088616EC) and 0x0886DDCC; else 0x08947BD0. */
SFA_FUNC(08944684, land_move6) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08944698u; f_08862004(c);
    if (c->r[2] != 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = 5;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        ARG(0) <<= 16;
        *W(c->r[16] + 20) = ARG(0);
        *B(c->r[16] + 73) = 0;
        ARG(0) = c->r[16];
        c->r[5] = 6; c->r[31] = 0x089446D0u; f_088616EC(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089446D8u; f_0886DDCC(c);
    } else { ARG(0) = c->r[16]; c->r[31] = 0x089446A8u; f_08947BD0(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* With +193 set fn, else the state handler (+7, table at tab); then 0x0886DDCC. */
static void by_193_table(Cpu *c, void (*fn)(Cpu *), uint32_t b1, uint32_t tab, uint32_t b2, uint32_t b3) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 193);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) { ARG(0) = c->r[16]; c->r[31] = b1; fn(c); }
    else {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = tab;
        ARG(0) <<= 2;
        ARG(0) += c->r[5];
        c->r[5] = *W(ARG(0));
        ARG(0) = c->r[16];
        c->r[31] = b2; rt_call_indirect(c, c->r[5]);
    }
    ARG(0) = c->r[16]; c->r[31] = b3; f_0886DDCC(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x0894670C with +193, else its state handler (0x08A76620). */
SFA_FUNC(0894649C, by_193_670c) { by_193_table(c, f_0894670C, 0x089464BCu, 0x08A76620u, 0x089464E4u, 0x089464ECu); }

/* (fighter): 0x08946C9C with +193, else its state handler (0x08A76648). */
SFA_FUNC(08946964, by_193_6c9c) { by_193_table(c, f_08946C9C, 0x08946984u, 0x08A76648u, 0x089469ACu, 0x089469B4u); }

/* (obj, other): with other's +77 clear step 2 (+5), +82 1, +13 down by 3 and 0x08948690 (obj, 0xC);
 * then moved and drawn. */
SFA_FUNC(08948558, step2_8690_c) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(c->r[5] + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = 2;
        c->r[5] = *B(c->r[16] + 13);
        c->r[6] = 1;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
        *H(c->r[16] + 82) = (uint16_t)c->r[6];
        ARG(0) = c->r[5] - 3;
        *B(c->r[16] + 13) = (uint8_t)ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = 0xC; c->r[31] = 0x08948598u; f_08948690(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089485A0u; f_088219B0(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089485A8u; f_088215C4(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): 0x08956880; above its floor 0x08956840, else +73 / +262 cleared, 0x0887C614, y at the
 * floor and 0x0886469C. */
SFA_FUNC(0895437C, fall_to_floor_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08954390u; f_08956880(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (ARG(0) != 0) { ARG(0) = c->r[16]; c->r[31] = 0x089543ACu; f_08956840(c); }
    else {
        *B(c->r[16] + 73) = 0;
        ARG(0) = c->r[16]; c->r[31] = 0x089543BCu; f_0887C614(c);
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        *B(c->r[16] + 262) = 0;
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        ARG(0) = c->r[16]; c->r[31] = 0x089543D0u; f_0886469C(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): 0x0895A644; once +96 turns negative the state (+7) on; 0x08861848 while +77 is clear;
 * then 0x0886E3CC (obj, 9, 4). */
SFA_FUNC(0895A118, a644_step7_e3cc) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0895A12Cu; f_0895A644(c);
    ARG(0) = *W(c->r[16] + 96);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = *B(c->r[16] + 7) + 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    int set = ARG(0) != 0;
    ARG(0) = c->r[16];
    if (!set) { c->r[31] = 0x0895A158u; f_08861848(c); ARG(0) = c->r[16]; }
    c->r[5] = 9;
    c->r[6] = 4; c->r[31] = 0x0895A168u; f_0886E3CC(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): with the owner's (+92) +73 set the timer (+840) counts down; while it lasts state 8
 * (+7), y at the floor and move 0x51 (0x088616EC); otherwise 0x0895FBA8. */
SFA_FUNC(0896000C, timer_840_move51) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 92);
    c->r[5] = (uint32_t)S8(c->r[5] + 73);
    *W(c->r[29] + 16) = c->r[31];
    int hold = 0;
    if (c->r[5] != 0) {
        c->r[5] = *W(ARG(0) + 840) - 1;
        *W(ARG(0) + 840) = c->r[5];
        hold = (int32_t)c->r[5] >= 0;
    }
    if (hold) {
        c->r[5] = 8;
        c->r[6] = (uint32_t)S16(ARG(0) + 132);
        *B(ARG(0) + 7) = (uint8_t)c->r[5];
        *H(ARG(0) + 22) = (uint16_t)c->r[6];
        c->r[5] = 0x51; c->r[31] = 0x08960060u; f_088616EC(c);
    } else { c->r[31] = 0x0896003Cu; f_0895FBA8(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): 0x0897AF00; once the owner is gone the state (+7) on, +82 cleared and move 2, else
 * 0x08861848. */
SFA_FUNC(0897ABB0, af00_gone_move2) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0897ABC4u; f_0897AF00(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75) & 0x80;
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7);
        *H(c->r[16] + 82) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = 2; c->r[31] = 0x0897ABF0u; f_0886163C(c);
    } else { ARG(0) = c->r[16]; c->r[31] = 0x0897AC00u; f_08861848(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): the state (+7) on, 0x0886D440 and 0x088370D8, then move 0x2B (0x2F with +73) (s1
 * holds the move). */
SFA_FUNC(0897D664, step7_move_s1) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[17];
    ARG(0) += 1;
    c->r[17] = 0x2B;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x0897D690u; f_0886D440(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0897D698u; f_088370D8(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 73);
    if (ARG(0) != 0) c->r[17] = 0x2F;
    ARG(0) = c->r[16];
    c->r[5] = c->r[17]; c->r[31] = 0x0897D6B0u; f_0886163C(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): the state (+7) on, +543 8, 0x0887D144, 0x0886D468, 0x088370D8, 0x0898BCDC and move
 * 0x30 + +194 (0x088616EC). */
SFA_FUNC(0898BB50, step7_move30) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7) + 1;
    c->r[5] = 8;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 543) = (uint8_t)c->r[5];
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x0898BB7Cu; f_0887D144(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0898BB84u; f_0886D468(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0898BB8Cu; f_088370D8(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0898BB94u; f_0898BCDC(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16];
    c->r[5] = (c->r[5] + 0x30) & 0xFFFF;
    c->r[31] = 0x0898BBA8u; f_088616EC(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}
