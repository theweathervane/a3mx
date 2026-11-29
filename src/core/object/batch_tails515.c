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
void f_0880A39C(Cpu *c); void f_0880A6CC(Cpu *c); void f_0880B6CC(Cpu *c); void f_088215C4(Cpu *c);
void f_08821B6C(Cpu *c); void f_08822934(Cpu *c); void f_08822EAC(Cpu *c); void f_088230F4(Cpu *c);
void f_08823304(Cpu *c); void f_08823338(Cpu *c); void f_0882F9D0(Cpu *c); void f_088356E8(Cpu *c);
void f_08837690(Cpu *c); void f_0883F318(Cpu *c); void f_0885BF54(Cpu *c); void f_088616EC(Cpu *c);
void f_08861848(Cpu *c); void f_08861E94(Cpu *c); void f_08861EDC(Cpu *c); void f_08862484(Cpu *c);
void f_088628EC(Cpu *c); void f_088639C0(Cpu *c); void f_088639CC(Cpu *c); void f_08863A50(Cpu *c);
void f_08863B40(Cpu *c); void f_08863D4C(Cpu *c); void f_0886469C(Cpu *c); void f_08864740(Cpu *c);
void f_0886CA2C(Cpu *c); void f_08876998(Cpu *c); void f_08876BE4(Cpu *c); void f_0887709C(Cpu *c);
void f_0887A300(Cpu *c); void f_0887C4CC(Cpu *c); void f_088857FC(Cpu *c); void f_08885874(Cpu *c);
void f_08887AFC(Cpu *c); void f_088E3ED8(Cpu *c); void f_088E3F44(Cpu *c); void f_088E3FD0(Cpu *c);
void f_088E40D8(Cpu *c); void f_088E553C(Cpu *c); void f_08942FDC(Cpu *c);

/* (a): by the step +6: 0 0x088E3ED8 (0xFF), 0x08822934, 0x08823304, 0x08823338 (6, 0x10..0x14),
 * 0x08822EAC (0x9D, 0) and on; 1 once 0x088E3FD0 is done the four 0x088E40D8 rows, on a confirm
 * on with 0x0887C4CC (0x39); 2 on once 0x088E3F44 is done; 3 0x08822934, 0x08823304 and the
 * page +4 on; always 0x08837690, 0x08887AFC and 0x0880B6CC. */
SFA_FUNC(0882D02C, page_intro_steps) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 32) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *H(c->r[16] + 6);
    *W(c->r[29] + 36) = c->r[31];
    c->r[5] = (int32_t)ARG(0) < 2;
    if (c->r[5] == 0) {
        c->r[5] = (int32_t)ARG(0) < 3;
        ARG(0) = (int32_t)ARG(0) < 4;
        if (c->r[5] != 0) {
            c->r[31] = 0x0882D1B4u; f_088E3F44(c);
            ARG(0) = 1;
            if (c->r[2] != ARG(0)) goto tail;
            ARG(0) = *H(c->r[16] + 6) + 1;
            *H(c->r[16] + 6) = (uint16_t)ARG(0);
        } else if (ARG(0) != 0) {
            c->r[31] = 0x0882D1D8u; f_08822934(c);
            c->r[31] = 0x0882D1E0u; f_08823304(c);
            ARG(0) = *H(c->r[16] + 4);
            *H(c->r[16] + 6) = 0;
            ARG(0) += 1;
            *H(c->r[16] + 4) = (uint16_t)ARG(0);
        }
        goto tail;
    }
    c->r[5] = (int32_t)ARG(0) < 3;
    if ((int32_t)ARG(0) < 0) goto tail;
    if ((int32_t)ARG(0) > 0) {
        c->r[31] = 0x0882D0ECu; f_088E3FD0(c);
        ARG(0) = 1;
        {
            int done = c->r[2] == ARG(0);
            ARG(0) = 0x08A00000u;
            if (!done) goto tail;
        }
        static const uint16_t rows[4][3] = {
            { 0xE118, 0x38, 0x10 }, { 0xE12C, 0x48, 0x50 }, { 0xE13C, 0x48, 0x60 }, { 0xE14C, 0x38, 0x70 },
        };
        for (int i = 0; i < 4; i++) {
            ARG(0) = 0x089F0000u + rows[i][0];
            c->r[5] = 2;
            c->r[6] = rows[i][1];
            c->r[7] = rows[i][2];
            c->r[8] = 3; c->r[31] = 0x0882D110u + 0x1C * i; f_088E40D8(c);
            ARG(0) = 0x08A00000u;
        }
        ARG(0) = 0x08E75BA0u;
        c->r[5] = *W(ARG(0) + 12);
        ARG(0) = *W(ARG(0) + 56);
        ARG(0) = ((c->r[5] | ARG(0)) & 0xFFFF) & 0x80;
        if (ARG(0) == 0) goto tail;
        c->r[5] = *H(c->r[16] + 6);
        ARG(0) = 0;
        c->r[5] += 1;
        *H(c->r[16] + 6) = (uint16_t)c->r[5];
        c->r[5] = 0x39;
        c->r[6] = 0xC0; c->r[31] = 0x0882D1A4u; f_0887C4CC(c);
        goto tail;
    }
    ARG(0) = 0xFF; c->r[31] = 0x0882D064u; f_088E3ED8(c);
    c->r[31] = 0x0882D06Cu; f_08822934(c);
    c->r[31] = 0x0882D074u; f_08823304(c);
    for (int i = 0; i < 5; i++) {
        ARG(0) = 6;
        c->r[5] = 0x10 + i; c->r[31] = 0x0882D080u + 12 * i; f_08823338(c);
    }
    ARG(0) = 0x9D;
    c->r[5] = 0; c->r[31] = 0x0882D0BCu; f_08822EAC(c);
    ARG(0) = *H(c->r[16] + 6) + 1;
    *H(c->r[16] + 6) = (uint16_t)ARG(0);
tail:
    c->r[31] = 0x0882D1F8u; f_08837690(c);
    c->r[31] = 0x0882D200u; f_08887AFC(c);
    c->r[31] = 0x0882D208u; f_0880B6CC(c);
    c->r[16] = *W(c->r[29] + 32);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}

/* (a): the pad (0x08E75BA0, or +0x2C for an even +53) copied to 0x09524A38; with a direction
 * 0x08821B6C on 0x09524A28 until the row is 0 or 3 (once when +193 is set), its row to
 * 0x09524A30 and +14; else a confirm (0x0887C4CC 0x39) to page row + 2 or a cancel (0x2F) to
 * page 6; always 0x0880A6CC (0x089FE2BC), 0x08837690, 0x08887AFC and 0x0880B6CC. */
SFA_FUNC(08832DDC, row_pick_steps) {
    c->r[29] -= 0x40;
    *W(c->r[29] + 32) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 53);
    c->r[6] = ARG(0) & 1;
    ARG(0) = 0x09520000u;
    c->r[5] = c->r[6] != 0 ? 0x08E75BA0u : 0x08E75BCCu;
    *W(c->r[29] + 36) = c->r[17];
    *W(c->r[29] + 40) = c->r[18];
    *W(c->r[29] + 44) = c->r[19];
    *W(c->r[29] + 48) = c->r[31];
    c->r[17] = 0x09524A38u;
    {
        uint32_t w[11];
        for (int i = 0; i < 11; i++) w[i] = *W(c->r[5] + 4 * i);
        for (int i = 0; i < 11; i++) *W(c->r[17] + 4 * i) = w[i];
        c->r[6] = w[9];
        c->r[7] = w[7];
        c->r[5] = w[10];
    }
    ARG(0) = *W(c->r[17] + 4) & 0xF;
    if (ARG(0) != 0) {
        c->r[19] = 0x09524A28u;
        c->r[18] = 3;
        ARG(0) = c->r[19];
        for (;;) {
            c->r[5] = c->r[17]; c->r[31] = 0x08832E98u; f_08821B6C(c);
            c->r[5] = (uint32_t)S8(c->r[16] + 193);
            ARG(0) = *B(c->r[19] + 1);
            if (c->r[5] != 0 || ARG(0) == 0 || ARG(0) == c->r[18]) break;
            ARG(0) = c->r[19];
        }
        ARG(0) &= 0xFF;
        c->r[5] = 0x09520000u;
        *H(0x09524A30u) = (uint16_t)ARG(0);
        *H(c->r[16] + 14) = (uint16_t)ARG(0);
        ARG(0) = 0x08A00000u;
        goto tail;
    }
    c->r[17] = *W(c->r[17] + 12);
    ARG(0) = c->r[17] & 0x80;
    {
        int none = ARG(0) == 0;
        ARG(0) = c->r[17] & 0x100;
        if (!none) {
            ARG(0) = 0;
            c->r[5] = 0x39;
            c->r[6] = 0xC0; c->r[31] = 0x08832EE8u; f_0887C4CC(c);
            ARG(0) = *B(0x09524A29u);
            *H(c->r[16] + 6) = 0;
            ARG(0) += 2;
            *H(c->r[16] + 4) = (uint16_t)ARG(0);
        } else {
            int cancel = ARG(0) != 0;
            ARG(0) = 0x08A00000u;
            if (cancel) {
                ARG(0) = 0;
                c->r[5] = 0x2F;
                c->r[6] = 0xC0; c->r[31] = 0x08832F1Cu; f_0887C4CC(c);
                ARG(0) = 6;
                *H(c->r[16] + 4) = 6;
                *H(c->r[16] + 6) = 0;
            }
        }
    }
    ARG(0) = 0x08A00000u;
tail:
    c->r[5] = 2;
    c->r[6] = 0x88;
    c->r[7] = 5;
    c->r[8] = 0xB;
    ARG(0) = 0x089FE2BCu; c->r[31] = 0x08832F44u; f_0880A6CC(c);
    c->r[31] = 0x08832F4Cu; f_08837690(c);
    c->r[31] = 0x08832F54u; f_08887AFC(c);
    c->r[31] = 0x08832F5Cu; f_0880B6CC(c);
    c->r[16] = *W(c->r[29] + 32);
    c->r[17] = *W(c->r[29] + 36);
    c->r[18] = *W(c->r[29] + 40);
    c->r[19] = *W(c->r[29] + 44);
    c->r[31] = *W(c->r[29] + 48);
    c->r[29] += 0x40;
}

/* (a): the pad (as 08832DDC) copied to the stack; unless 0x08E75910's +93 is set: from a's +16 4
 * on 0x0883F318 (pad, +4, +16 - 4) moves +4, then the four 0x08B01FCC rows from +4 copied to
 * 0x09525840 (a half and three words each), and on a 0x8100 press 0x0887C4CC (0x2F), 0x0880A39C
 * and +10 on. */
SFA_FUNC(0883F184, row_table_scroll) {
    c->r[29] -= 0x50;
    *W(c->r[29] + 64) = c->r[17];
    *W(c->r[29] + 60) = c->r[16];
    c->r[16] = ARG(0);
    c->r[17] = 0x08E75910u;
    ARG(0) = (uint32_t)S8(c->r[17] + 53);
    c->r[5] = 0x08E70000u;
    c->r[6] = ARG(0) & 1;
    *W(c->r[29] + 68) = c->r[18];
    *W(c->r[29] + 72) = c->r[31];
    ARG(0) = c->r[6] != 0 ? 0x08E75BA0u : 0x08E75BCCu;
    {
        uint32_t w[11];
        for (int i = 0; i < 11; i++) w[i] = *W(ARG(0) + 4 * i);
        for (int i = 0; i < 11; i++) *W(c->r[29] + 16 + 4 * i) = w[i];
        c->r[6] = w[7];
        c->r[7] = w[8];
        ARG(0) = w[10];
    }
    c->r[5] = (uint32_t)S8(c->r[17] + 93);
    if (c->r[5] != 0) goto out;
    ARG(0) = (uint32_t)S8(c->r[16] + 16);
    c->r[5] = (int32_t)ARG(0) < 4;
    c->r[18] = 0x09525840u;
    if (c->r[5] == 0) {
        ARG(0) += 0xFFFFFFFCu;
        c->r[7] = c->r[29] + 0x10;
        c->r[6] = (uint32_t)(int32_t)(int8_t)ARG(0);
        c->r[5] = (uint32_t)S8(c->r[16] + 4);
        ARG(0) = c->r[7]; c->r[31] = 0x0883F250u; f_0883F318(c);
        *B(c->r[16] + 4) = (uint8_t)c->r[2];
    }
    c->r[6] = c->r[18];
    c->r[5] = 0;
    c->r[18] += 4;
    c->r[5] = 0x08B01FCCu;
    ARG(0) = 0;
    c->r[7] = c->r[5] + 4;
    for (;;) {
        c->r[8] = (((uint32_t)S8(c->r[16] + 4) + ARG(0)) << 4) + c->r[5];
        c->r[8] = (uint32_t)S16(c->r[8]);
        *H(c->r[6]) = (uint16_t)c->r[8];
        c->r[8] = (((uint32_t)S8(c->r[16] + 4) + ARG(0)) << 4) + c->r[7];
        c->r[9] = *W(c->r[8]);
        c->r[10] = *W(c->r[8] + 4);
        c->r[8] = *W(c->r[8] + 8);
        *W(c->r[18]) = c->r[9];
        *W(c->r[18] + 4) = c->r[10];
        *W(c->r[18] + 8) = c->r[8];
        ARG(0) += 1;
        c->r[6] += 0x10;
        c->r[8] = (int32_t)ARG(0) < 4;
        c->r[18] += 0x10;
        if (c->r[8] == 0) break;
    }
    ARG(0) = *W(c->r[29] + 28) & 0x8100;
    {
        int none = ARG(0) == 0;
        ARG(0) = 0;
        if (none) goto out;
    }
    c->r[5] = 0x2F;
    c->r[6] = 0xC0; c->r[31] = 0x0883F2E4u; f_0887C4CC(c);
    c->r[31] = 0x0883F2ECu; f_0880A39C(c);
    ARG(0) = *H(c->r[17] + 10) + 1;
    *H(c->r[17] + 10) = (uint16_t)ARG(0);
out:
    c->r[16] = *W(c->r[29] + 60);
    c->r[17] = *W(c->r[29] + 64);
    c->r[18] = *W(c->r[29] + 68);
    c->r[31] = *W(c->r[29] + 72);
    c->r[29] += 0x50;
}

/* The 0885BFC0 move checks: 0x08863B40 then 0x08863D4C, or 0x088639C0 then 0x088639CC; the ras
 * from base. Returns nonzero when one was taken. */
static int move_checks(Cpu *c, uint32_t base) {
    ARG(0) = c->r[16]; c->r[31] = base; f_08863B40(c);
    if (c->r[2] != 0) { ARG(0) = c->r[16]; c->r[31] = base + 0x10; f_08863D4C(c); return 1; }
    ARG(0) = c->r[16]; c->r[31] = base + 0x20; f_088639C0(c);
    if (c->r[2] != 0) { ARG(0) = c->r[16]; c->r[31] = base + 0x30; f_088639CC(c); return 1; }
    return 0;
}

/* (a): with +75 bit 7 +606 cleared and on the ground the move checks, 0x08862484/0x088628EC or
 * 0x08864740/0x0886469C by +752 bit 2; in the air the +539/+481..483/+270 clear, 0x0887A300 with
 * +486, 0x08876BE4/0x0887709C or 0x08864740/0x0886469C by +696. Else with +82 counting down
 * 0x08861848 when +77; at 0 0x08861848 in the air, or the move checks, 0x08861E94/0x08861EDC and
 * by +696/+752 bit 2 0x0885BF54 (+696 1 or 0) or 0x08861848. */
SFA_FUNC(0885BFC0, idle_move_checks) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[5] & 0x80;
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) == 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 82);
        int counting = ARG(0) != 0;
        ARG(0) -= 1;
        if (counting) {
            c->r[5] = (uint32_t)S8(c->r[16] + 77);
            *H(c->r[16] + 82) = (uint16_t)ARG(0);
            if (c->r[5] != 0) { ARG(0) = c->r[16]; c->r[31] = 0x0885C1DCu; f_08861848(c); }
            goto out;
        }
        ARG(0) = (uint32_t)S8(c->r[16] + 373);
        if (ARG(0) != 0) { ARG(0) = c->r[16]; c->r[31] = 0x0885C100u; f_08861848(c); goto out; }
        if (move_checks(c, 0x0885C110u)) goto out;
        ARG(0) = c->r[16]; c->r[31] = 0x0885C150u; f_08861E94(c);
        if (c->r[2] != 0) { ARG(0) = c->r[16]; c->r[31] = 0x0885C160u; f_08861EDC(c); goto out; }
        ARG(0) = *H(c->r[16] + 752);
        c->r[5] = (uint32_t)S8(c->r[16] + 696);
        {
            int set = c->r[5] != 0;
            ARG(0) &= 0x4;
            if (!set) {
                int clear = ARG(0) == 0;
                ARG(0) = 1;
                if (clear) { ARG(0) = c->r[16]; c->r[31] = 0x0885C198u; f_08861848(c); goto out; }
                *B(c->r[16] + 696) = 1;
                ARG(0) = c->r[16]; c->r[31] = 0x0885C188u; f_0885BF54(c);
                goto out;
            }
        }
        if (ARG(0) == 0) {
            *B(c->r[16] + 696) = 0;
            ARG(0) = c->r[16]; c->r[31] = 0x0885C1C0u; f_0885BF54(c);
        } else {
            ARG(0) = c->r[16]; c->r[31] = 0x0885C1B0u; f_08861848(c);
        }
        goto out;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 373);
    *B(c->r[16] + 606) = 0;
    if (ARG(0) == 0) {
        if (move_checks(c, 0x0885BFF4u)) goto out;
        ARG(0) = c->r[16]; c->r[31] = 0x0885C034u; f_08862484(c);
        if (c->r[2] != 0) { ARG(0) = c->r[16]; c->r[31] = 0x0885C044u; f_088628EC(c); goto out; }
        ARG(0) = *H(c->r[16] + 752) & 0x4;
        if (ARG(0) != 0) { ARG(0) = c->r[16]; c->r[31] = 0x0885C060u; f_08864740(c); }
        else { ARG(0) = c->r[16]; c->r[31] = 0x0885C070u; f_0886469C(c); }
        goto out;
    }
    *B(c->r[16] + 539) = 0;
    *B(c->r[16] + 483) = 0;
    *B(c->r[16] + 482) = 0;
    *B(c->r[16] + 481) = 0;
    ARG(0) = (uint32_t)S16(c->r[16] + 486);
    *B(c->r[16] + 270) = 0;
    if (ARG(0) != 0) { ARG(0) = c->r[16]; c->r[31] = 0x0885C09Cu; f_0887A300(c); }
    ARG(0) = c->r[16]; c->r[31] = 0x0885C0A4u; f_08876BE4(c);
    if (c->r[2] != 0) { ARG(0) = c->r[16]; c->r[31] = 0x0885C0B4u; f_0887709C(c); goto out; }
    ARG(0) = (uint32_t)S8(c->r[16] + 696);
    if (ARG(0) != 0) { ARG(0) = c->r[16]; c->r[31] = 0x0885C0DCu; f_08864740(c); }
    else { ARG(0) = c->r[16]; c->r[31] = 0x0885C0CCu; f_0886469C(c); }
out:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (a): a child of +88 (o) by step +4: 0 the start (+9 1, +112 0xFFF, +344 -1, +80 1, o's +24,
 * +171, +128 and +200 copied), 0x08876998 and 0x088857FC; 1 0x08885874, then with o's +251 the
 * +82 count (at 0 +32 from +34 and 0x088857FC, ending unless o's +1) and 0x088215C4 unless o's
 * +572, else the 2 end; 2 by o's step 1/0/8 0x088857FC and 0x088215C4 or step 3; else 0x088230F4. */
SFA_FUNC(08885648, child_follow_steps) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(c->r[16] + 88);
    c->r[5] = *B(c->r[16] + 4);
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = 1;
    if (c->r[5] == 0) {
        c->r[5] += 1;
        c->r[6] = 1;
        *B(c->r[16] + 4) = (uint8_t)c->r[5];
        c->r[5] = 0xFFF;
        *B(c->r[16] + 9) = 1;
        *H(c->r[16] + 112) = 0xFFF;
        *B(c->r[16] + 123) = 0;
        *B(c->r[16] + 116) = 0;
        c->r[5] = 0xFFFFFFFFu;
        *B(c->r[16] + 127) = 0;
        *B(c->r[16] + 344) = 0xFF;
        *B(c->r[16] + 80) = 1;
        ARG(0) = *H(c->r[17] + 24);
        *H(c->r[16] + 24) = (uint16_t)ARG(0);
        ARG(0) = (uint32_t)S8(c->r[17] + 171);
        *B(c->r[16] + 171) = (uint8_t)ARG(0);
        c->r[5] = *W(c->r[17] + 128);
        ARG(0) = c->r[16];
        *W(c->r[16] + 128) = c->r[5];
        c->r[5] = *W(c->r[17] + 200);
        *W(c->r[16] + 200) = c->r[5]; c->r[31] = 0x088856C4u; f_08876998(c);
        ARG(0) = c->r[16];
        c->r[5] = c->r[17]; c->r[31] = 0x088856D0u; f_088857FC(c);
        goto out;
    }
    c->r[6] = 2;
    if (c->r[5] == ARG(0)) {
        ARG(0) = c->r[16];
        c->r[5] = c->r[17]; c->r[31] = 0x088856ECu; f_08885874(c);
        ARG(0) = (uint32_t)S8(c->r[17] + 251);
        {
            int clear = ARG(0) == 0;
            ARG(0) = 2;
            if (clear) {
                *B(c->r[16]) = 2;
                *B(c->r[16] + 4) = 2;
                *B(c->r[16] + 5) = 0;
                *B(c->r[16] + 6) = 0;
                *B(c->r[16] + 7) = 0;
                *B(c->r[16] + 136) = 0;
                goto out;
            }
        }
        ARG(0) = (uint32_t)S8(c->r[17] + 572);
        if (ARG(0) != 0) goto out;
        ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
        c->r[5] = ARG(0) << 16;
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
        ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
        if ((int32_t)ARG(0) >= 0) {
            ARG(0) = (uint32_t)S16(c->r[16] + 32) + 1;
            *H(c->r[16] + 32) = (uint16_t)ARG(0);
        } else {
            ARG(0) = (uint32_t)S16(c->r[16] + 34);
            *H(c->r[16] + 82) = 0;
            *H(c->r[16] + 32) = (uint16_t)ARG(0);
            ARG(0) = c->r[16];
            c->r[5] = c->r[17]; c->r[31] = 0x08885738u; f_088857FC(c);
            ARG(0) = *B(c->r[17] + 1);
            if (ARG(0) == 0) goto out;
        }
        ARG(0) = c->r[16]; c->r[31] = 0x0888575Cu; f_088215C4(c);
        goto out;
    }
    if (c->r[5] != c->r[6]) {
        ARG(0) = c->r[16]; c->r[31] = 0x088857E8u; f_088230F4(c);
        goto out;
    }
    c->r[5] = *B(c->r[17] + 4);
    if (c->r[5] == ARG(0)) {
        ARG(0) = *B(c->r[17] + 5);
        if (ARG(0) == 0) {
            ARG(0) = *B(c->r[17] + 6);
            c->r[5] = 8;
            if (ARG(0) == c->r[5]) {
                ARG(0) = c->r[16];
                c->r[5] = c->r[17]; c->r[31] = 0x088857D0u; f_088857FC(c);
                ARG(0) = c->r[16]; c->r[31] = 0x088857D8u; f_088215C4(c);
                goto out;
            }
        }
    }
    ARG(0) = 3;
    *B(c->r[16] + 4) = 3;
    *B(c->r[16] + 5) = 0;
    *B(c->r[16] + 6) = 0;
    *B(c->r[16] + 7) = 0;
out:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (a): unless 0x0950FF40's +10 is 3 only +128 counted on; else the colour row: 0x088356E8 (v)
 * and the 0x08A25E92 byte at 17 v + its +4 + a's +100 (bit 7 a step to another), its
 * 0x08A25BC8 kind 0/1/2 (negative 1), with a's +102 1 a's +100 0/1/2 instead, and the 12 bytes
 * of the 0x08A26298 row k to +36..+39, +42..+45 and +48..+51. */
SFA_FUNC(08889028, colour_row_pick) {
    c->r[29] -= 0x10;
    *W(c->r[29] + 4) = c->r[17];
    c->r[17] = 0x0950FF40u;
    c->r[6] = *B(c->r[17] + 10);
    c->r[5] = 3;
    *W(c->r[29]) = c->r[16];
    *W(c->r[29] + 8) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[6] != c->r[5]) {
        ARG(0) = *B(c->r[16] + 128) + 1;
        *B(c->r[16] + 128) = (uint8_t)ARG(0);
        goto out;
    }
    c->r[31] = 0x08889068u; f_088356E8(c);
    ARG(0) = *B(c->r[17] + 4);
    c->r[17] = (uint32_t)S16(c->r[16] + 100);
    c->r[5] = c->r[2] + (c->r[2] << 4);
    c->r[6] = 0x08A25E92u;
    ARG(0) = *B(ARG(0) + c->r[17] + c->r[5] + c->r[6]);
    c->r[7] = ARG(0) & 0x80;
    if (c->r[7] != 0) ARG(0) = *B(c->r[5] + (ARG(0) & 0x7F) + c->r[6]);
    ARG(0) = c->r[5] + ARG(0);
    {
        int32_t v = S8(ARG(0) + 0x08A25BC8u);
        uint32_t k;
        if (v > 0) k = v == 1 ? 1 : v == 2 ? 2 : 0;
        else k = v < 0 ? 1 : 0;
        c->r[5] = (uint32_t)S16(c->r[16] + 102);
        c->r[6] = 1;
        if (c->r[5] == c->r[6]) {
            int32_t s = (int32_t)c->r[17];
            if (s == 0) k = 0;
            else if (s == 1) k = 1;
            else if (s == 2) k = 2;
        }
        c->r[5] = k + k;
        ARG(0) = (k + c->r[5]) << 2;
    }
    c->r[5] = 0x08A26298u;
    ARG(0) += c->r[5];
    {
        static const uint8_t to[12] = { 36, 42, 48, 37, 43, 49, 38, 44, 50, 39, 45, 51 };
        for (int i = 0; i < 12; i++) *B(c->r[16] + to[i]) = *B(ARG(0) + i);
        c->r[5] = *B(ARG(0) + 10);
        ARG(0) = *B(ARG(0) + 11);
    }
out:
    c->r[16] = *W(c->r[29]);
    c->r[17] = *W(c->r[29] + 4);
    c->r[31] = *W(c->r[29] + 8);
    c->r[29] += 0x10;
}

/* (a): for each of the 8 slots from 7 down with +254 clear: a fresh pick (0x088E553C with +42 1,
 * else 0x0882F9D0 on the slot's +0x40/+0x43/+0x3E/+0x54) until its +64 matches no set slot (at
 * most 255 tries), then +254 set; +262 1. */
SFA_FUNC(088E565C, slot_unique_picks) {
    c->r[29] -= 0x40;
    *W(c->r[29] + 24) = c->r[18];
    c->r[18] = ARG(0) + 0xA8;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 28) = c->r[19];
    *W(c->r[29] + 32) = c->r[20];
    *W(c->r[29] + 36) = c->r[21];
    *W(c->r[29] + 40) = c->r[22];
    *W(c->r[29] + 44) = c->r[23];
    c->r[19] = 7;
    c->r[23] = c->r[18] + 0x40;
    c->r[22] = c->r[18] + 0x43;
    c->r[21] = c->r[18] + 0x3E;
    c->r[20] = c->r[18] + 0x54;
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 48) = c->r[30];
    *W(c->r[29] + 52) = c->r[31];
    do {
        c->r[30] = c->r[19] + c->r[16];
        ARG(0) = (uint32_t)S8(c->r[30] + 254);
        if (ARG(0) != 0) { c->r[19] -= 1; goto next; }
        ARG(0) = *B(c->r[16] + 42);
        c->r[5] = 1;
        c->r[17] = 0;
        if (ARG(0) == c->r[5]) {
            ARG(0) = c->r[16];
            for (;;) {
                c->r[5] = c->r[19]; c->r[31] = 0x088E56D0u; f_088E553C(c);
                c->r[6] = 1;
                c->r[7] = *B(c->r[18] + 64);
                c->r[5] = 7;
                ARG(0) = c->r[16] + 0xA8;
                for (;;) {
                    c->r[8] = (uint32_t)S8(c->r[5] + c->r[16] + 254);
                    if (c->r[8] != 0) {
                        c->r[8] = *B(ARG(0) + 64);
                        if (c->r[8] == c->r[7]) { c->r[5] -= 1; c->r[6] = 0; break; }
                    }
                    c->r[5] -= 1;
                    int more = (int32_t)c->r[5] >= 0;
                    ARG(0) -= 0x18;
                    if (!more) break;
                }
                c->r[17] = (c->r[17] + 1) & 0xFF;
                if (c->r[17] == 0) { ARG(0) = 1; break; }
                ARG(0) = c->r[16];
                if (c->r[6] != 0) { ARG(0) = 1; break; }
            }
        } else {
            ARG(0) = c->r[23];
            for (;;) {
                c->r[5] = c->r[22];
                c->r[6] = c->r[21];
                c->r[7] = c->r[20]; c->r[31] = 0x088E5740u; f_0882F9D0(c);
                c->r[5] = 1;
                ARG(0) = *B(c->r[18] + 64);
                c->r[6] = 7;
                c->r[7] = c->r[16] + 0xA8;
                for (;;) {
                    c->r[8] = (uint32_t)S8(c->r[6] + c->r[16] + 254);
                    if (c->r[8] != 0) {
                        c->r[8] = *B(c->r[7] + 64);
                        if (c->r[8] == ARG(0)) { c->r[6] -= 1; c->r[5] = 0; break; }
                    }
                    c->r[6] -= 1;
                    int more = (int32_t)c->r[6] >= 0;
                    c->r[7] -= 0x18;
                    if (!more) break;
                }
                c->r[17] = (c->r[17] + 1) & 0xFF;
                if (c->r[17] == 0) { ARG(0) = 1; break; }
                ARG(0) = c->r[23];
                if (c->r[5] != 0) { ARG(0) = 1; break; }
            }
        }
        *B(c->r[30] + 254) = (uint8_t)ARG(0);
        c->r[19] -= 1;
    next:
        c->r[18] -= 0x18;
        c->r[23] -= 0x18;
        c->r[22] -= 0x18;
        c->r[21] -= 0x18;
        c->r[20] -= 0x18;
    } while ((int32_t)c->r[19] >= 0);
    ARG(0) = 1;
    *B(c->r[16] + 262) = 1;
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[19] = *W(c->r[29] + 28);
    c->r[20] = *W(c->r[29] + 32);
    c->r[21] = *W(c->r[29] + 36);
    c->r[22] = *W(c->r[29] + 40);
    c->r[23] = *W(c->r[29] + 44);
    c->r[30] = *W(c->r[29] + 48);
    c->r[31] = *W(c->r[29] + 52);
    c->r[29] += 0x40;
}

/* The 08942E10 1/0/5/0 start: +4..+7 set and 0x0886CA2C (a, 1). */
static void start_105(Cpu *c) {
    ARG(0) = 1;
    *B(c->r[16] + 4) = 1;
    ARG(0) = 5;
    *B(c->r[16] + 5) = 0;
    *B(c->r[16] + 6) = 5;
    *B(c->r[16] + 7) = 0;
}

/* (a): +7 3, +192 2, +235 1, 0x08863A50 and 0x0886CA2C (+194); by +78 and +290 bits 3/2 with
 * +193/+194 either a 1/0/5/0 start and 0x088616EC (0x37 or 0x40 + k - 1, 0x34, or 0x35 + k), or
 * 0x08942FDC (a, k). */
SFA_FUNC(08942E10, land_recover_pick) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 3;
    *W(c->r[29] + 24) = c->r[18];
    c->r[18] = 2;
    *B(c->r[16] + 7) = 3;
    ARG(0) = 1;
    *B(c->r[16] + 192) = 2;
    *B(c->r[16] + 235) = 1;
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 28) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x08942E48u; f_08863A50(c);
    c->r[17] = (uint32_t)S8(c->r[16] + 194) & 0xFF;
    ARG(0) = c->r[16];
    c->r[5] = c->r[17]; c->r[31] = 0x08942E5Cu; f_0886CA2C(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 78);
    ARG(0) = *H(c->r[16] + 290);
    if (c->r[5] == 0) {
        ARG(0) &= 0x8;
        int bit = ARG(0) != 0;
        ARG(0) = c->r[16];
        if (bit && S8(c->r[16] + 193) == 0 && c->r[17] != 0) {
            start_105(c);
            *B(c->r[16] + 199) = (uint8_t)c->r[18];
            ARG(0) = c->r[16];
            c->r[5] = 1; c->r[31] = 0x08942EB0u; f_0886CA2C(c);
            ARG(0) = (uint32_t)S8(c->r[16] + 386);
            c->r[18] = (int32_t)ARG(0) < 0 ? 0x40 : 0x37;
            ARG(0) = (c->r[18] + c->r[17] - 1) << 16;
            c->r[5] = (uint32_t)((int32_t)ARG(0) >> 16) & 0xFFFF;
            ARG(0) = c->r[16]; c->r[31] = 0x08942EDCu; f_088616EC(c);
            goto out;
        }
        ARG(0) = c->r[16];
        c->r[5] = c->r[17]; c->r[31] = 0x08942EECu; f_08942FDC(c);
        goto out;
    }
    ARG(0) &= 0x4;
    if (ARG(0) == 0) {
        ARG(0) = c->r[16];
        c->r[5] = c->r[17]; c->r[31] = 0x08942FC4u; f_08942FDC(c);
        goto out;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 193);
    if (ARG(0) == 0) {
        ARG(0) = c->r[16];
        if (c->r[17] != c->r[18]) {
            c->r[5] = c->r[17]; c->r[31] = 0x08942F58u; f_08942FDC(c);
            goto out;
        }
        start_105(c);
        *B(c->r[16] + 199) = 0;
        ARG(0) = c->r[16];
        c->r[5] = 1; c->r[31] = 0x08942F3Cu; f_0886CA2C(c);
        c->r[5] = 0x34;
        ARG(0) = c->r[16]; c->r[31] = 0x08942F48u; f_088616EC(c);
        goto out;
    }
    ARG(0) = c->r[16];
    if (c->r[17] == c->r[18]) {
        c->r[5] = c->r[17]; c->r[31] = 0x08942FB4u; f_08942FDC(c);
        goto out;
    }
    start_105(c);
    ARG(0) = c->r[16];
    c->r[5] = 1; c->r[31] = 0x08942F8Cu; f_0886CA2C(c);
    ARG(0) = (c->r[17] + 0x35) << 16;
    c->r[5] = (uint32_t)((int32_t)ARG(0) >> 16) & 0xFFFF;
    ARG(0) = c->r[16]; c->r[31] = 0x08942FA4u; f_088616EC(c);
out:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}
