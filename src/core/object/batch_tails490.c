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
void f_0880A6CC(Cpu *c); void f_0880AA74(Cpu *c); void f_0880B6CC(Cpu *c); void f_08821330(Cpu *c);
void f_08821424(Cpu *c); void f_088215C4(Cpu *c); void f_08822600(Cpu *c); void f_088325DC(Cpu *c);
void f_088370D8(Cpu *c); void f_08837690(Cpu *c); void f_0883771C(Cpu *c); void f_0883B3D4(Cpu *c);
void f_0883B448(Cpu *c); void f_0883B510(Cpu *c); void f_0886163C(Cpu *c); void f_088616EC(Cpu *c);
void f_08861848(Cpu *c); void f_08861A14(Cpu *c); void f_08861BCC(Cpu *c); void f_08867C84(Cpu *c);
void f_0886A144(Cpu *c); void f_0886B144(Cpu *c); void f_0886CA2C(Cpu *c); void f_0886DDCC(Cpu *c);
void f_0886DEC8(Cpu *c); void f_0886E294(Cpu *c); void f_0887335C(Cpu *c); void f_0887C4CC(Cpu *c);
void f_0887D144(Cpu *c); void f_0887DF88(Cpu *c); void f_0887FB14(Cpu *c); void f_0887FB60(Cpu *c);
void f_088823E0(Cpu *c); void f_08887AFC(Cpu *c); void f_0889682C(Cpu *c); void f_088D2B5C(Cpu *c);
void f_088D2D94(Cpu *c); void f_088D2E04(Cpu *c); void f_088D3EC0(Cpu *c); void f_088D5E44(Cpu *c);
void f_088E2304(Cpu *c); void f_088E36EC(Cpu *c); void f_088F12E0(Cpu *c); void f_089135C4(Cpu *c);
void f_08929244(Cpu *c); void f_0892E10C(Cpu *c); void f_0893432C(Cpu *c); void f_08956270(Cpu *c);
void f_0895768C(Cpu *c); void f_0895A71C(Cpu *c); void f_0895A754(Cpu *c); void f_08965B60(Cpu *c);
void f_0896A324(Cpu *c); void f_08978DEC(Cpu *c); void f_0897FD20(Cpu *c); void f_0898049C(Cpu *c);
void f_0898D198(Cpu *c); void f_08991B2C(Cpu *c); void f_08997CB0(Cpu *c); void f_089A0E3C(Cpu *c);
void f_089A2010(Cpu *c); void f_089A5344(Cpu *c); void f_089A84DC(Cpu *c); void f_089B2A9C(Cpu *c);
void f_089B6E4C(Cpu *c); void f_089BD53C(Cpu *c); void f_089C1DCC(Cpu *c); void f_089C2EB8(Cpu *c);
void f_089C96C4(Cpu *c); void f_089CEF6C(Cpu *c); void f_089D71FC(Cpu *c);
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

/* With +76 set: the state (+7) on, out of play (+237 -1), +82 30, 0x088823E0 (fighter, dx, look) by
 * +73 (each from its own call) and fn; then 0x08861848. */
static void out76_step(Cpu *c, uint32_t dx0, uint32_t lk0, uint32_t b0, uint32_t dx1, uint32_t lk1,
                       uint32_t b1, void (*fn)(Cpu *), uint32_t b2, uint32_t b3) {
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
        c->r[5] = (uint32_t)S8(c->r[16] + 73);
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
        ARG(0) = c->r[16];
        if (c->r[5] != 0) { c->r[5] = dx1; c->r[6] = lk1; c->r[31] = b1; f_088823E0(c); }
        else { c->r[5] = dx0; c->r[6] = lk0; c->r[31] = b0; f_088823E0(c); }
        ARG(0) = c->r[16]; c->r[31] = b2; fn(c);
    }
    ARG(0) = c->r[16]; c->r[31] = b3; f_08861848(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (tail, s0 the menu, s1 the state, s2 the presses): on 0x100 the state's +159 cleared, the page
 * (+4) on and sound 0x2F; then the 0x089FE160 message (0x40, 5), 0x08887AFC, the end of frame and
 * 0x088D2B5C; s0..s6 and ra restored from the 0x40 frame. */
SFA_FUNC(08830718, menu_back_tail) {
    ARG(0) = c->r[18] & 0x100;
    int back = ARG(0) != 0;
    ARG(0) = 0x08A00000u;
    if (back) {
        *B(c->r[17] + 159) = 0;
        c->r[5] = *H(c->r[16] + 4);
        ARG(0) = 0;
        c->r[5] += 1;
        *H(c->r[16] + 4) = (uint16_t)c->r[5];
        c->r[5] = 0x2F;
        c->r[6] = 0xC0; c->r[31] = 0x08830744u; f_0887C4CC(c);
    }
    c->r[5] = 2; c->r[6] = 0x40; c->r[7] = 5; c->r[8] = 0xB;
    ARG(0) = 0x089FE160u; c->r[31] = 0x08830760u; f_0880A6CC(c);
    c->r[31] = 0x08830768u; f_08887AFC(c);
    c->r[31] = 0x08830770u; f_0880B6CC(c);
    c->r[31] = 0x08830778u; f_088D2B5C(c);
    c->r[16] = *W(c->r[29] + 32);
    c->r[17] = *W(c->r[29] + 36);
    c->r[18] = *W(c->r[29] + 40);
    c->r[19] = *W(c->r[29] + 44);
    c->r[20] = *W(c->r[29] + 48);
    c->r[21] = *W(c->r[29] + 52);
    c->r[22] = *W(c->r[29] + 56);
    c->r[31] = *W(c->r[29] + 60);
    c->r[29] += 0x40;
}

/* (game, side): in mode 3 with the side's +150 clear 0x0883B3D4, the page (+8) on with +16 30 and
 * sound 0x3D; otherwise 0x0883B448, 0x0883B510 and page 9 (+10 cleared). */
SFA_FUNC(0883A86C, mode3_page) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S8(ARG(0) + 114);
    c->r[7] = 3;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    int go = 0;
    if (c->r[6] == c->r[7]) {
        ARG(0) = (uint32_t)S8(c->r[5] + 150);
        go = ARG(0) == 0;
    }
    if (go) {
        c->r[31] = 0x0883A89Cu; f_0883B3D4(c);
        ARG(0) = *H(c->r[16] + 8);
        c->r[5] = 0x1E;
        *H(c->r[16] + 16) = (uint16_t)c->r[5];
        ARG(0) += 1;
        *H(c->r[16] + 8) = (uint16_t)ARG(0);
        ARG(0) = 0; c->r[5] = 0x3D;
        c->r[6] = 0xC0; c->r[31] = 0x0883A8C0u; f_0887C4CC(c);
    } else {
        c->r[31] = 0x0883A8D0u; f_0883B448(c);
        c->r[31] = 0x0883A8D8u; f_0883B510(c);
        ARG(0) = 9;
        *H(c->r[16] + 8) = (uint16_t)ARG(0);
        *H(c->r[16] + 10) = 0;
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 1 when 0x08867C84 (fighter, 0x81) or 0x0886A144 is set, else whether all of +752's
 * punch bits (0x70) are held. */
SFA_FUNC(08869D18, check_7c84_a144_70) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *H(c->r[16] + 752);
    *W(c->r[29] + 24) = c->r[31];
    c->r[5] = 0x81; c->r[31] = 0x08869D38u; f_08867C84(c);
    if (c->r[2] != 0) c->r[2] = 1;
    else {
        ARG(0) = c->r[16]; c->r[31] = 0x08869D48u; f_0886A144(c);
        int set = c->r[2] != 0;
        ARG(0) = c->r[17] & 0x70;
        if (set) c->r[2] = 1;
        else { c->r[2] = ARG(0) ^ 0x70; c->r[2] = c->r[2] < 1u; }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj): its +82 counter down; while it lasts 0x0887FB60; when it wraps the state (+4) steps on
 * with +73, else first (+5 on) 0x0887FB14 and look 0x14. */
SFA_FUNC(0887F690, counter82_fb60) {
    c->r[29] -= 0x20;
    c->r[5] = ARG(0) + 0x52;
    c->r[6] = (uint32_t)S8(c->r[5]);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[6] - 1;
    *B(c->r[5]) = (uint8_t)ARG(0);
    ARG(0) &= 0x80;
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = 0x0887F6C4u; f_0887FB60(c); }
    else {
        ARG(0) = (uint32_t)S8(c->r[16] + 73);
        if (ARG(0) != 0) {
            ARG(0) = *B(c->r[16] + 4);
            *B(c->r[16] + 5) = 0;
            ARG(0) += 1;
            *B(c->r[16] + 4) = (uint8_t)ARG(0);
        } else {
            c->r[5] = *B(c->r[16] + 5);
            ARG(0) = c->r[16];
            c->r[5] += 1;
            *B(c->r[16] + 5) = (uint8_t)c->r[5];
            c->r[31] = 0x0887F6F8u; f_0887FB14(c);
            ARG(0) = c->r[16];
            c->r[5] = 0x14; c->r[31] = 0x0887F704u; f_0887DF88(c);
        }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (tail, a0 the count, s0 the menu): with fewer than 2 and 0x088E36EC, the page (+4) on by 2 with
 * +6 / +8 cleared; in the confirm form 0x088E2304 and +157 set with +32 / +33 / +59 cleared; then
 * 0x08822600 and 0x0889682C; then the shared passes and the end of frame; s0 and ra restored from
 * the 0x10 frame. */
SFA_FUNC(08893E78, menu_page_tail_b) {
    ARG(0) = (int32_t)ARG(0) < 2;
    if (ARG(0) != 0) {
        c->r[31] = 0x08893EBCu; f_088E36EC(c);
        if (c->r[2] != 0) {
            ARG(0) = *H(c->r[16] + 4);
            *H(c->r[16] + 8) = 0;
            ARG(0) += 2;
            *H(c->r[16] + 4) = (uint16_t)ARG(0);
            *H(c->r[16] + 6) = 0;
            c->r[31] = 0x08893EDCu; f_088D5E44(c);
            if (c->r[2] != 0) {
                c->r[31] = 0x08893EECu; f_088E2304(c);
                ARG(0) = 1;
                *B(c->r[16] + 157) = (uint8_t)ARG(0);
                *B(c->r[16] + 33) = 0;
                *B(c->r[16] + 32) = 0;
                *B(c->r[16] + 59) = 0;
            }
            c->r[31] = 0x08893F08u; f_08822600(c);
            c->r[31] = 0x08893F10u; f_0889682C(c);
        }
    }
    c->r[31] = 0x08893F18u; f_08837690(c);
    c->r[31] = 0x08893F20u; f_0883771C(c);
    c->r[31] = 0x08893F28u; f_0880B6CC(c);
    c->r[16] = *W(c->r[29]);
    c->r[31] = *W(c->r[29] + 4);
    c->r[29] += 0x10;
}

/* (game, state): unless +93 is set: modes 7 / 18 (+114) clear the game's fields and go back to the
 * mode menu (game, state); others set page 8 (+4) and 0x0880AA74. */
SFA_FUNC(088D210C, mode_end_or_page8) {
    c->r[29] -= 0x20;
    c->r[6] = c->r[5];
    c->r[7] = (uint32_t)S8(ARG(0) + 93);
    c->r[5] = ARG(0);
    *W(c->r[29] + 16) = c->r[31];
    ARG(0) = c->r[6];
    if (c->r[7] == 0) {
        c->r[6] = (uint32_t)S8(c->r[5] + 114);
        c->r[7] = 7;
        int k = c->r[6] == c->r[7];
        c->r[7] = 0x12;
        if (k || c->r[6] == c->r[7]) {
            *H(c->r[5] + 4) = 0;
            *H(c->r[5] + 6) = 0;
            *H(c->r[5] + 8) = 0;
            *H(c->r[5] + 22) = 0;
            *H(c->r[5] + 20) = 0;
            c->r[6] = ARG(0);
            *H(c->r[5] + 18) = 0;
            *H(c->r[5] + 16) = 0;
            ARG(0) = c->r[5];
            c->r[5] = c->r[6];
            c->r[31] = 0x088D216Cu; f_088325DC(c);
        } else {
            ARG(0) = 8;
            *H(c->r[5] + 4) = (uint16_t)ARG(0);
            c->r[31] = 0x088D2180u; f_0880AA74(c);
        }
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): out on +76 (0x13 / -3, 0x33 / 0x41), then 0x088F12E0. */
SFA_FUNC(088F07A4, out76_12e0) { out76_step(c, 0x13, 0x33, 0x088F07F0u, 0xFFFFFFFDu, 0x41, 0x088F0808u, f_088F12E0, 0x088F0810u, 0x088F0818u); }

/* (obj): started from its parent (+88): the state (+4) on, layer 2 (+9), facing / colours / box /
 * look / position / animation copied, then 0x089135C4. */
SFA_FUNC(0891354C, copy_from_parent) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 4);
    c->r[6] = *W(ARG(0) + 88);
    c->r[5] += 1;
    c->r[7] = 2;
    *B(ARG(0) + 4) = (uint8_t)c->r[5];
    *B(ARG(0) + 9) = (uint8_t)c->r[7];
    c->r[5] = *B(c->r[6] + 11); *B(ARG(0) + 11) = (uint8_t)c->r[5];
    c->r[5] = *B(c->r[6] + 14); *B(ARG(0) + 14) = (uint8_t)c->r[5];
    c->r[5] = (uint32_t)S16(c->r[6] + 38); *H(ARG(0) + 38) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)S8(c->r[6] + 12); *B(ARG(0) + 12) = (uint8_t)c->r[5];
    c->r[5] = *B(c->r[6] + 13); *B(ARG(0) + 13) = (uint8_t)c->r[5];
    c->r[5] = *H(c->r[6] + 24); *H(ARG(0) + 24) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)S16(c->r[6] + 18); *H(ARG(0) + 18) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)S16(c->r[6] + 22); *H(ARG(0) + 22) = (uint16_t)c->r[5];
    c->r[5] = *W(c->r[6] + 28);
    *W(c->r[29] + 16) = c->r[31];
    *W(ARG(0) + 28) = c->r[5];
    c->r[31] = 0x089135B8u; f_089135C4(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): out on +76 (-36 / -7, 0x64 / 0x5F), then 0x08929244. */
SFA_FUNC(08927F04, out76_9244) { out76_step(c, 0xFFFFFFDCu, 0x64, 0x08927F50u, 0xFFFFFFF9u, 0x5F, 0x08927F68u, f_08929244, 0x08927F70u, 0x08927F78u); }

/* (fighter): +573 / +696 / +7 / +197 cleared, +196 3, +543 5, 0x0892E10C, the facing (+78) from
 * +752 (bit 1 -1, bit 0 1, else 0) and move 0x10. */
SFA_FUNC(0892E034, setup_move10) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 0;
    *B(c->r[16] + 573) = (uint8_t)ARG(0);
    *B(c->r[16] + 696) = (uint8_t)ARG(0);
    c->r[5] = 3;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 196) = (uint8_t)c->r[5];
    c->r[5] = 5;
    *B(c->r[16] + 197) = (uint8_t)ARG(0);
    *B(c->r[16] + 543) = (uint8_t)c->r[5];
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x0892E070u; f_0892E10C(c);
    c->r[5] = 1;
    ARG(0) = *H(c->r[16] + 752);
    *B(c->r[16] + 78) = (uint8_t)c->r[5];
    c->r[5] = ARG(0) & 2;
    int b1 = c->r[5] != 0;
    c->r[5] = 0xFFFFFFFFu;
    if (!b1) {
        ARG(0) &= 1;
        *B(c->r[16] + 78) = (uint8_t)c->r[5];
        if (ARG(0) == 0) *B(c->r[16] + 78) = 0;
    }
    ARG(0) = c->r[16];
    c->r[5] = 0x10; c->r[31] = 0x0892E0A4u; f_0886163C(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): 0x0893432C; while its owner (+92) is above the floor the state (+7) on, the owner landed
 * (+73 / +20 cleared, y at the floor) and 0x08861A14 (obj, 0x16, 2); else 0x08861BCC. */
SFA_FUNC(089342AC, owner_land_1a14) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 92);
    c->r[31] = 0x089342C8u; f_0893432C(c);
    ARG(0) = (uint32_t)S16(c->r[17] + 22);
    c->r[5] = (uint32_t)S16(c->r[17] + 132);
    ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 0x16;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = (uint32_t)S16(c->r[17] + 132);
        *B(c->r[17] + 73) = 0;
        *H(c->r[17] + 20) = 0;
        *H(c->r[17] + 22) = (uint16_t)ARG(0);
        ARG(0) = c->r[16];
        c->r[6] = 2; c->r[31] = 0x08934308u; f_08861A14(c);
    } else { ARG(0) = c->r[16]; c->r[31] = 0x08934318u; f_08861BCC(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): first (+7 clear) the state on, +262 set, +254 down without +80, +696 cleared and move
 * 0x21; at state 1 0x08956270 once the owner is gone, else 0x08861848. */
SFA_FUNC(08955B94, first_move21_or) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 7);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = 1;
    if (c->r[6] == 0) {
        c->r[6] += 1;
        *B(ARG(0) + 7) = (uint8_t)c->r[6];
        c->r[6] = (uint32_t)S8(ARG(0) + 80);
        *B(ARG(0) + 262) = (uint8_t)c->r[5];
        if (c->r[6] == 0) {
            c->r[5] = (uint32_t)S8(ARG(0) + 254) - 1;
            *B(ARG(0) + 254) = (uint8_t)c->r[5];
        }
        *B(ARG(0) + 696) = 0;
        c->r[5] = 0x21; c->r[31] = 0x08955BD4u; f_088616EC(c);
    } else if (c->r[6] == c->r[5]) {
        c->r[5] = (uint32_t)S8(ARG(0) + 75);
        if ((int32_t)c->r[5] < 0) { c->r[31] = 0x08955BFCu; f_08956270(c); }
        else { c->r[31] = 0x08955C10u; f_08861848(c); }
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): 0x0895768C set steps it on (+4); its countdown (+82): while it lasts freed, at the end
 * held at 0 and freed on odd frames (0x08E75910's +59). */
SFA_FUNC(08957504, countdown_free) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08957518u; f_0895768C(c);
    if (c->r[2] != 0) {
        ARG(0) = *B(c->r[16] + 4) + 1;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
    }
    ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
    c->r[5] = ARG(0) << 16;
    *H(c->r[16] + 82) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
    int wait = (int32_t)ARG(0) >= 0;
    ARG(0) = 0x08E70000u;
    if (wait) { ARG(0) = c->r[16]; c->r[31] = 0x08957578u; f_08821424(c); }
    else {
        *H(c->r[16] + 82) = 0;
        ARG(0) += 0x5910;
        ARG(0) = (uint32_t)S8(ARG(0) + 59) & 1;
        if (ARG(0) != 0) { ARG(0) = c->r[16]; c->r[31] = 0x08957568u; f_08821424(c); }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x0895A754 with +77 negative; its +83 timer down; when it runs out its character's bit
 * set in 0x092E1233; then 0x08861848. */
SFA_FUNC(089581B8, timer83_mark) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) { ARG(0) = c->r[16]; c->r[31] = 0x089581D8u; f_0895A754(c); }
    ARG(0) = c->r[16] + 0x53;
    c->r[5] = (uint32_t)S8(ARG(0)) - 1;
    c->r[6] = c->r[5] << 24;
    *B(ARG(0)) = (uint8_t)c->r[5];
    ARG(0) = (uint32_t)((int32_t)c->r[6] >> 24);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 337);
        c->r[5] = 1;
        ARG(0) = c->r[5] << (ARG(0) & 31);
        c->r[5] = 0x092E1228u;
        c->r[6] = (uint32_t)S8(c->r[5] + 11);
        ARG(0) = c->r[6] | ARG(0);
        *B(c->r[5] + 11) = (uint8_t)ARG(0);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08958224u; f_08861848(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj, counter): until the count, 0x089D71FC then 0x089CEF6C. */
SFA_FUNC(089D7180, until_count_71fc) { until_count(c, f_089D71FC, 0x089D71C4u, f_089CEF6C, 0x089D71D4u, 0x089D71DCu); }

/* As out76_step, with the flag byte at +77. */
static void out77_step(Cpu *c, uint32_t dx0, uint32_t lk0, uint32_t b0, uint32_t dx1, uint32_t lk1,
                       uint32_t b1, void (*fn)(Cpu *), uint32_t b2, uint32_t b3) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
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
        c->r[5] = (uint32_t)S8(c->r[16] + 73);
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
        ARG(0) = c->r[16];
        if (c->r[5] != 0) { c->r[5] = dx1; c->r[6] = lk1; c->r[31] = b1; f_088823E0(c); }
        else { c->r[5] = dx0; c->r[6] = lk0; c->r[31] = b0; f_088823E0(c); }
        ARG(0) = c->r[16]; c->r[31] = b2; fn(c);
    }
    ARG(0) = c->r[16]; c->r[31] = b3; f_08861848(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): +197 -1; unless its target (+600) is at state 1/0/8 with +78 clear, +573 / +579
 * cleared, fn and +96 doubled. */
static void target_check_double(Cpu *c, void (*fn)(Cpu *), uint32_t b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *W(c->r[16] + 600);
    c->r[5] = 0xFFFFFFFFu;
    *B(c->r[16] + 197) = (uint8_t)c->r[5];
    c->r[5] = *B(ARG(0) + 4);
    c->r[6] = 1;
    *W(c->r[29] + 20) = c->r[31];
    int skip = 0;
    if (c->r[5] == c->r[6]) {
        c->r[5] = *B(ARG(0) + 5);
        if (c->r[5] == 0) {
            c->r[5] = *B(ARG(0) + 6);
            c->r[6] = 8;
            if (c->r[5] == c->r[6]) {
                ARG(0) = (uint32_t)S8(ARG(0) + 78);
                skip = ARG(0) == 0;
            }
        }
    }
    if (!skip) {
        *B(c->r[16] + 573) = 0;
        *B(c->r[16] + 579) = 0;
        ARG(0) = c->r[16]; c->r[31] = b; fn(c);
        ARG(0) = *W(c->r[16] + 96) << 1;
        *W(c->r[16] + 96) = ARG(0);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): fn with +77 negative; its +83 timer down; when it runs out its character's bit set in
 * 0x092E1233; then 0x08861848. */
static void timer83_mark_h(Cpu *c, void (*fn)(Cpu *), uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) { ARG(0) = c->r[16]; c->r[31] = b1; fn(c); }
    ARG(0) = c->r[16] + 0x53;
    c->r[5] = (uint32_t)S8(ARG(0)) - 1;
    c->r[6] = c->r[5] << 24;
    *B(ARG(0)) = (uint8_t)c->r[5];
    ARG(0) = (uint32_t)((int32_t)c->r[6] >> 24);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 337);
        c->r[5] = 1;
        ARG(0) = c->r[5] << (ARG(0) & 31);
        c->r[5] = 0x092E1228u;
        c->r[6] = (uint32_t)S8(c->r[5] + 11);
        ARG(0) = c->r[6] | ARG(0);
        *B(c->r[5] + 11) = (uint8_t)ARG(0);
    }
    ARG(0) = c->r[16]; c->r[31] = b2; f_08861848(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): the state (+7) on, +696 / +260 cleared, +543 2, +83 -1; 0x0887D144, 0x0886CA2C
 * (-0x90), 0x088370D8, 0x0895A71C 5 and 6, move 0x31. */
SFA_FUNC(08959EC0, setup_move31) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7) + 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    c->r[5] = 2;
    *B(c->r[16] + 696) = 0;
    *B(c->r[16] + 543) = (uint8_t)c->r[5];
    ARG(0) = c->r[16] + 0x52;
    *B(c->r[16] + 260) = 0;
    c->r[5] = 0xFFFFFFFFu;
    ARG(0) += 1;
    *B(ARG(0)) = (uint8_t)c->r[5];
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x08959F04u; f_0887D144(c);
    ARG(0) = c->r[16]; c->r[5] = 0xFFFFFF70u; c->r[31] = 0x08959F10u; f_0886CA2C(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08959F18u; f_088370D8(c);
    ARG(0) = c->r[16]; c->r[5] = 5; c->r[31] = 0x08959F24u; f_0895A71C(c);
    ARG(0) = c->r[16]; c->r[5] = 6; c->r[31] = 0x08959F30u; f_0895A71C(c);
    ARG(0) = c->r[16]; c->r[5] = 0x31; c->r[31] = 0x08959F3Cu; f_088616EC(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

SFA_FUNC(08964B34, out76_5b60) { out76_step(c, 0x13, 0x33, 0x08964B80u, 0xFFFFFFFDu, 0x41, 0x08964B98u, f_08965B60, 0x08964BA0u, 0x08964BA8u); }
SFA_FUNC(08967AC0, out76_a324) { out76_step(c, 1, 0x49, 0x08967B0Cu, 0xFFFFFFFBu, 0x44, 0x08967B24u, f_0896A324, 0x08967B2Cu, 0x08967B34u); }
SFA_FUNC(08973CA0, out76_8dec) { out76_step(c, 0x13, 0x33, 0x08973CECu, 0xFFFFFFFDu, 0x41, 0x08973D04u, f_08978DEC, 0x08973D0Cu, 0x08973D14u); }

/* (obj): 0x0897FD20, then with 0x08821330's +18 64 or more past its own (unsigned 16-bit, under
 * 512) the state (+7) on and its character's bit set in 0x092E1233; then 0x08861848. */
SFA_FUNC(0897A56C, far_mark) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0897A580u; f_0897FD20(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0897A588u; f_08821330(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 18);
    c->r[5] = (uint32_t)S16(c->r[2] + 18);
    ARG(0) = ((ARG(0) - c->r[5] + 0x40) & 0xFFFF);
    ARG(0) = (int32_t)ARG(0) < 512;
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 0x092E0000u;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[5] + 0x1228;
        c->r[5] = (uint32_t)S8(c->r[16] + 337);
        c->r[6] = (uint32_t)S8(ARG(0) + 11);
        c->r[7] = 1;
        c->r[5] = c->r[7] << (c->r[5] & 31);
        c->r[5] = c->r[6] | c->r[5];
        *B(ARG(0) + 11) = (uint8_t)c->r[5];
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0897A5DCu; f_08861848(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

SFA_FUNC(0897D6C4, out76_049c) { out76_step(c, 0x13, 0x33, 0x0897D710u, 0xFFFFFFFDu, 0x41, 0x0897D728u, f_0898049C, 0x0897D730u, 0x0897D738u); }
SFA_FUNC(0898AA5C, out76_d198) { out76_step(c, 0x13, 0x33, 0x0898AAA8u, 0xFFFFFFFDu, 0x41, 0x0898AAC0u, f_0898D198, 0x0898AAC8u, 0x0898AAD0u); }
SFA_FUNC(08991C24, target_check_1b2c) { target_check_double(c, f_08991B2C, 0x08991C88u); }
SFA_FUNC(08997DA8, target_check_7cb0) { target_check_double(c, f_08997CB0, 0x08997E0Cu); }
SFA_FUNC(0899F448, out76_2010) { out76_step(c, 1, 0x30, 0x0899F494u, 0xFFFFFFFDu, 0x41, 0x0899F4ACu, f_089A2010, 0x0899F4B4u, 0x0899F4BCu); }

/* (fighter): with +77 clear: +237 cleared, 0x089A0E3C, the state (+7) from the 0x08A9C0B8 table
 * by +194, 0x0886E294, and +573 from the 0x08A9C0BB table by +194 (or by its result with +81
 * set); then 0x08861848. */
SFA_FUNC(089A09C0, set_by_194) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        *B(c->r[16] + 237) = 0;
        ARG(0) = c->r[16]; c->r[31] = 0x089A09E4u; f_089A0E3C(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 194);
        c->r[5] = 0x08A9C0B8u;
        ARG(0) += c->r[5];
        c->r[5] = *B(ARG(0));
        ARG(0) = c->r[16];
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[31] = 0x089A0A04u; f_0886E294(c);
        c->r[5] = (uint32_t)S8(c->r[16] + 81);
        ARG(0) = c->r[2];
        if (c->r[5] == 0) ARG(0) = (uint32_t)S8(c->r[16] + 194);
        c->r[5] = 0x08A9C0BBu;
        ARG(0) += c->r[5];
        ARG(0) = (uint32_t)S8(ARG(0));
        *B(c->r[16] + 573) = (uint8_t)ARG(0);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089A0A30u; f_08861848(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

SFA_FUNC(089A38D8, out76_5344) { out76_step(c, 0x13, 0x33, 0x089A3924u, 0xFFFFFFFDu, 0x41, 0x089A393Cu, f_089A5344, 0x089A3944u, 0x089A394Cu); }

/* (obj): with +77 clear the state (+7) on, airborne (+73), the speeds set (x +-1 by facing, y
 * -0x2800, x step from the 0x08A9E7DC table by +194); then 0x089A84DC. */
SFA_FUNC(089A6DEC, launch_by_194) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] == 0) {
        c->r[5] = *B(ARG(0) + 7);
        c->r[6] = 1;
        c->r[5] += 1;
        *B(ARG(0) + 7) = (uint8_t)c->r[5];
        *B(ARG(0) + 73) = (uint8_t)c->r[6];
        c->r[5] = 0xFFFFD800u;
        *W(ARG(0) + 104) = 0;
        *W(ARG(0) + 108) = c->r[5];
        c->r[6] = *B(ARG(0) + 11);
        c->r[5] = 0xFFFF0000u;
        if (c->r[6] != 0) c->r[5] = 0x10000;
        c->r[6] = (uint32_t)S8(ARG(0) + 194);
        *W(ARG(0) + 96) = c->r[5];
        c->r[5] = c->r[6] << 2;
        c->r[6] = 0x08A9E7DCu;
        c->r[5] += c->r[6];
        c->r[5] = *W(c->r[5]);
        *W(ARG(0) + 100) = c->r[5];
    }
    c->r[31] = 0x089A6E58u; f_089A84DC(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(089B0468, timer83_mark_2a9c) { timer83_mark_h(c, f_089B2A9C, 0x089B0488u, 0x089B04D4u); }
SFA_FUNC(089B6D60, out77_6e4c) { out77_step(c, 0, 0x40, 0x089B6DACu, 0, 0x40, 0x089B6DC4u, f_089B6E4C, 0x089B6DCCu, 0x089B6DD4u); }

/* (obj): 0x088D3EC0; with +76 clear the state (+7) on, the speeds set (x 4 by facing, y step -0.5,
 * +100 4), 0x088D2D94 and 0x088D2E04 (obj, 9); then 0x0886DDCC. */
SFA_FUNC(089BAE4C, launch_d2e04) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089BAE60u; f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 76);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 0x40000;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *W(c->r[16] + 96) = c->r[5];
        *W(c->r[16] + 104) = 0;
        *W(c->r[16] + 100) = c->r[5];
        ARG(0) = 0xFFFF8000u;
        c->r[5] = *B(c->r[16] + 11);
        *W(c->r[16] + 108) = ARG(0);
        if (c->r[5] != 0) {
            ARG(0) = 0 - *W(c->r[16] + 96);
            *W(c->r[16] + 96) = ARG(0);
        }
        ARG(0) = c->r[16]; c->r[31] = 0x089BAEACu; f_088D2D94(c);
        ARG(0) = c->r[16]; c->r[5] = 9; c->r[31] = 0x089BAEB8u; f_088D2E04(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089BAEC0u; f_0886DDCC(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

SFA_FUNC(089BD450, out77_d53c) { out77_step(c, 0, 0x40, 0x089BD49Cu, 0, 0x40, 0x089BD4B4u, f_089BD53C, 0x089BD4BCu, 0x089BD4C4u); }

/* (obj): with +77 set the state (+7) on, 0x0886B144 (obj, 0x2F), 0x0887335C (obj, owner +92), the
 * facing (+11) flipped and 0x088D3EC0; else 0x088D3EC0, 0x0886DEC8 and 0x089C1DCC. */
SFA_FUNC(089C1D40, flip_or_step) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(ARG(0) + 92);
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 0x2F; c->r[31] = 0x089C1D78u; f_0886B144(c);
        ARG(0) = c->r[16];
        c->r[5] = c->r[17]; c->r[31] = 0x089C1D84u; f_0887335C(c);
        c->r[5] = *B(c->r[16] + 11);
        ARG(0) = c->r[16];
        c->r[5] ^= 1;
        *B(c->r[16] + 11) = (uint8_t)c->r[5];
        c->r[31] = 0x089C1D98u; f_088D3EC0(c);
    } else {
        ARG(0) = c->r[16]; c->r[31] = 0x089C1DA8u; f_088D3EC0(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089C1DB0u; f_0886DEC8(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089C1DB8u; f_089C1DCC(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

SFA_FUNC(089C2DCC, out77_2eb8) { out77_step(c, 0, 0x40, 0x089C2E18u, 0, 0x40, 0x089C2E30u, f_089C2EB8, 0x089C2E38u, 0x089C2E40u); }
SFA_FUNC(089C95D8, out77_96c4) { out77_step(c, 0, 0x40, 0x089C9624u, 0, 0x40, 0x089C963Cu, f_089C96C4, 0x089C9644u, 0x089C964Cu); }
