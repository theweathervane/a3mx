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
void f_0880A6CC(Cpu *c); void f_0880ABD4(Cpu *c); void f_0880B6CC(Cpu *c); void f_08816EDC(Cpu *c);
void f_08816FC4(Cpu *c); void f_088177A0(Cpu *c); void f_08817834(Cpu *c); void f_0881CE4C(Cpu *c);
void f_08821044(Cpu *c); void f_08821424(Cpu *c); void f_088215C4(Cpu *c); void f_0882196C(Cpu *c);
void f_088219B0(Cpu *c); void f_08821AA8(Cpu *c); void f_08822934(Cpu *c); void f_08823304(Cpu *c);
void f_088370D8(Cpu *c); void f_0885C374(Cpu *c); void f_0885D7D8(Cpu *c); void f_0886163C(Cpu *c);
void f_08861724(Cpu *c); void f_08861848(Cpu *c); void f_08862004(Cpu *c); void f_08863E1C(Cpu *c);
void f_0886469C(Cpu *c); void f_08864740(Cpu *c); void f_08864888(Cpu *c); void f_08869BE0(Cpu *c);
void f_08869C34(Cpu *c); void f_0886B144(Cpu *c); void f_0886D440(Cpu *c); void f_0886DB2C(Cpu *c);
void f_088768F0(Cpu *c); void f_088769D8(Cpu *c); void f_0887C4CC(Cpu *c); void f_0887C614(Cpu *c);
void f_0887C6E4(Cpu *c); void f_088806B4(Cpu *c); void f_08880C70(Cpu *c); void f_08883818(Cpu *c);
void f_08886BE8(Cpu *c); void f_08886C98(Cpu *c); void f_088D2DBC(Cpu *c); void f_088D2E04(Cpu *c);
void f_088D2E4C(Cpu *c); void f_088D31EC(Cpu *c); void f_088D35D0(Cpu *c); void f_088D3850(Cpu *c);
void f_088D38C4(Cpu *c); void f_088D3960(Cpu *c); void f_088D3ABC(Cpu *c); void f_088D3EC0(Cpu *c);
void f_088D3F24(Cpu *c); void f_088DDCBC(Cpu *c); void f_088F4140(Cpu *c); void f_088F50F4(Cpu *c);
void f_088F5360(Cpu *c); void f_088F5654(Cpu *c); void f_088F6958(Cpu *c); void f_08908280(Cpu *c);
void f_08913C14(Cpu *c); void f_08913C50(Cpu *c); void f_0891868C(Cpu *c); void f_08918754(Cpu *c);
void f_089188CC(Cpu *c); void f_089195F4(Cpu *c); void f_08921850(Cpu *c); void f_08922AC0(Cpu *c);
void f_08922BC0(Cpu *c); void f_08929154(Cpu *c); void f_0892CD1C(Cpu *c); void f_0892E46C(Cpu *c);
void f_0893917C(Cpu *c); void f_089393D4(Cpu *c); void f_08939734(Cpu *c); void f_0894067C(Cpu *c);
void f_08941394(Cpu *c); void f_08948690(Cpu *c); void f_0894CC08(Cpu *c); void f_089524C4(Cpu *c);
void f_08952604(Cpu *c); void f_08956840(Cpu *c); void f_08956880(Cpu *c); void f_08982694(Cpu *c);
void f_089826D0(Cpu *c); void f_08985D1C(Cpu *c); void f_08987118(Cpu *c); void f_08987404(Cpu *c);
void f_0898DBF4(Cpu *c); void f_08992FC0(Cpu *c); void f_089930FC(Cpu *c); void f_089992CC(Cpu *c);
void f_0899FF14(Cpu *c); void f_089A1FD4(Cpu *c); void f_089A2938(Cpu *c); void f_089A81D8(Cpu *c);
void f_089A84DC(Cpu *c); void f_089A9144(Cpu *c); void f_089AF94C(Cpu *c); void f_089CF024(Cpu *c);
void f_089CF0A4(Cpu *c); void f_089D8BF8(Cpu *c); void f_089D8C40(Cpu *c); void f_089D8EF4(Cpu *c);
void f_089D978C(Cpu *c); void f_089DD960(Cpu *c);

/* A fighter's step that runs 0x0886D440 and 0x088370D8 and then move 0x2B (0x2F with +73). */
static void move_2b_or_2f(Cpu *c, uint32_t b1, uint32_t b2, uint32_t b3, int mask) {
    c->r[31] = b1; f_0886D440(c);
    ARG(0) = c->r[16]; c->r[31] = b2; f_088370D8(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 73);
    ARG(0) = c->r[5] != 0 ? 0x2F : 0x2B;
    c->r[5] = mask ? ARG(0) & 0xFFFF : ARG(0);
    ARG(0) = c->r[16]; c->r[31] = b3; f_0886163C(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (screen): 0x08816FC4's answer: -1 leaves it, 0 sets the step (+2) to 4 and +4 to 0x37, others +4
 * 0xF. */
SFA_FUNC(08818A00, by_6fc4_answer) {
    c->r[29] -= 0x10;
    *W(c->r[29]) = c->r[16];
    *W(c->r[29] + 4) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08818A14u; f_08816FC4(c);
    ARG(0) = c->r[2];
    c->r[5] = 0xFFFFFFFFu;
    int none = ARG(0) == c->r[5];
    c->r[5] = 4;
    if (!none) {
        *B(c->r[16] + 2) = (uint8_t)c->r[5];
        ARG(0) = ARG(0) != 0 ? 0xF : 0x37;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
    }
    c->r[16] = *W(c->r[29]);
    c->r[31] = *W(c->r[29] + 4);
    c->r[29] += 0x10;
}

/* (fighter): +116 4, +631 clear, +270 set, 0x08880C70, +562 set and 0x0885C374. */
SFA_FUNC(0885C7CC, fighter_set_116_4) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 4;
    *B(c->r[16] + 116) = (uint8_t)ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 1;
    *B(c->r[16] + 631) = 0;
    *B(c->r[16] + 270) = (uint8_t)c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x0885C7FCu; f_08880C70(c);
    *B(c->r[16] + 562) = (uint8_t)c->r[17];
    ARG(0) = c->r[16]; c->r[31] = 0x0885C808u; f_0885C374(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): +541 cleared; with +238 set and 0x08863E1C (fighter, 1) the state (+7) steps on; then
 * 0x0885D7D8. */
SFA_FUNC(0885D784, check_3e1c_step7) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 238);
    *B(ARG(0) + 541) = 0;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = c->r[16];
        c->r[5] = 1; c->r[31] = 0x0885D7ACu; f_08863E1C(c);
        if (c->r[2] != 0) {
            ARG(0) = *B(c->r[16] + 7) + 1;
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0885D7C8u; f_0885D7D8(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): the state (+7) on, +1 set, 0x08883818 (fighter, 7), +372 clear and move 0x22. */
SFA_FUNC(08860C84, step7_move22) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7) + 1;
    c->r[5] = 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 1) = (uint8_t)c->r[5];
    ARG(0) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 7; c->r[31] = 0x08860CB4u; f_08883818(c);
    *B(c->r[16] + 372) = 0;
    ARG(0) = c->r[16];
    c->r[5] = 0x22; c->r[31] = 0x08860CC4u; f_0886163C(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): from 0x095176F3 3 on, 0x088806B4 for looks 0x10, 0x24 and 0x34. */
SFA_FUNC(08880660, looks_10_24_34) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(0x09510000u + 30451);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (int32_t)c->r[5] < 3;
    *W(c->r[29] + 20) = c->r[31];
    int few = ARG(0) != 0;
    ARG(0) = c->r[16];
    if (!few) {
        c->r[5] = 0x10; c->r[31] = 0x0888068Cu; f_088806B4(c);
        ARG(0) = c->r[16];
        c->r[5] = 0x24; c->r[31] = 0x08880698u; f_088806B4(c);
        ARG(0) = c->r[16];
        c->r[5] = 0x34; c->r[31] = 0x088806A4u; f_088806B4(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): once the owner is gone (+75 negative) 0x0886469C (0x08864740 with +192); then
 * 0x088D3EC0 and 0x088D3F24. */
SFA_FUNC(088D4020, gone_then_3ec0_3f24) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 192);
        int keep = ARG(0) != 0;
        ARG(0) = c->r[16];
        if (keep) { c->r[31] = 0x088D405Cu; f_08864740(c); }
        else { c->r[31] = 0x088D404Cu; f_0886469C(c); }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x088D4064u; f_088D3EC0(c);
    ARG(0) = c->r[16]; c->r[31] = 0x088D406Cu; f_088D3F24(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (id, data): the link slot for id (0x088DDCBC), when free (+14 clear), taken (+14 1, +12 2, +8
 * the data). */
SFA_FUNC(088DDDA0, link_slot_take) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = c->r[5];
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) &= 0xFF;
    c->r[31] = 0x088DDDB8u; f_088DDCBC(c);
    ARG(0) = c->r[2];
    if (ARG(0) != 0) {
        c->r[5] = (uint32_t)S8(ARG(0) + 14);
        int used = c->r[5] != 0;
        c->r[5] = 1;
        if (!used) {
            c->r[6] = 2;
            *B(ARG(0) + 14) = (uint8_t)c->r[5];
            *B(ARG(0) + 12) = (uint8_t)c->r[6];
            *W(ARG(0) + 8) = c->r[16];
        }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x08861848; with +77 set, state 2 (+7), +237 1 (-1 without +81) and 0x088F4140. */
SFA_FUNC(088F4088, state2_by_77) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x088F409Cu; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    int set = ARG(0) != 0;
    ARG(0) = 2;
    if (set) {
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        c->r[5] = (uint32_t)S8(c->r[16] + 81);
        ARG(0) = c->r[5] != 0 ? 1 : 0xFFFFFFFFu;
        *B(c->r[16] + 237) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; c->r[31] = 0x088F40C8u; f_088F4140(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): state 1 (+7), then move 0x2B / 0x2F. */
SFA_FUNC(088F498C, state1_move_2b_a) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16];
    move_2b_or_2f(c, 0x088F49ACu, 0x088F49B4u, 0x088F49D0u, 1);
}

/* (fighter): 0x088F5654 at +192 2; else 0x088F5360 with +193, 0x088F50F4 without. */
SFA_FUNC(088F5098, by_192_193_5654) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 192);
    c->r[6] = 2;
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] == c->r[6]) { c->r[31] = 0x088F50B8u; f_088F5654(c); }
    else {
        c->r[5] = (uint32_t)S8(ARG(0) + 193);
        if (c->r[5] != 0) { c->r[31] = 0x088F50D4u; f_088F5360(c); }
        else { c->r[31] = 0x088F50E8u; f_088F50F4(c); }
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): state 1 (+7), then move 0x2B / 0x2F (a second kind). */
SFA_FUNC(089043AC, state1_move_2b_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16];
    move_2b_or_2f(c, 0x089043CCu, 0x089043D4u, 0x089043F0u, 1);
}

/* The state (+7) stepped on, then move 0x2B / 0x2F. */
static void step7_move_2b(Cpu *c, uint32_t b1, uint32_t b2, uint32_t b3, int mask) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] += 1;
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    move_2b_or_2f(c, b1, b2, b3, mask);
}

/* (fighter): the state on, then move 0x2B / 0x2F. */
SFA_FUNC(08907BD4, step7_move_2b_a) { step7_move_2b(c, 0x08907BF4u, 0x08907BFCu, 0x08907C18u, 1); }

/* (fighter): 0x08908280 at +192 2, else its state handler (+7, 0x08A53B10). */
SFA_FUNC(08907D18, by_192_or_table) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 192);
    c->r[6] = 2;
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] == c->r[6]) { c->r[31] = 0x08907D38u; f_08908280(c); }
    else {
        c->r[5] = *B(ARG(0) + 7);
        c->r[6] = 0x08A53B10u;
        c->r[5] <<= 2;
        c->r[5] += c->r[6];
        c->r[5] = *W(c->r[5]);
        c->r[31] = 0x08907D60u; rt_call_indirect(c, c->r[5]);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): the state on, then move 0x2B / 0x2F (the move not masked). */
SFA_FUNC(08911DF8, step7_move_2b_b) { step7_move_2b(c, 0x08911E18u, 0x08911E20u, 0x08911E3Cu, 0); }

/* (obj): 0x08913C14; once y (+22) is above 4 it is held at 4 and the state (+4) steps on; then
 * 0x08913C50. */
SFA_FUNC(08913BC4, rise_to_4) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08913BD8u; f_08913C14(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 22);
    ARG(0) = (int32_t)ARG(0) < 4;
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 4);
        c->r[5] = 4;
        *H(c->r[16] + 22) = (uint16_t)c->r[5];
        ARG(0) += 1;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08913C04u; f_08913C50(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x089188CC with +192; else +696 cleared and 0x08918754 with +193, 0x0891868C
 * without. */
SFA_FUNC(08918630, by_192_193_88cc) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 192);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] != 0) { c->r[31] = 0x08918680u; f_089188CC(c); }
    else {
        c->r[5] = (uint32_t)S8(ARG(0) + 193);
        *B(ARG(0) + 696) = 0;
        if (c->r[5] != 0) { c->r[31] = 0x0891866Cu; f_08918754(c); }
        else { c->r[31] = 0x08918658u; f_0891868C(c); }
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): 0x08922AC0 when 0x08921850 is set; else 0x08922BC0 without +77, then 0x08861848. */
SFA_FUNC(08922A68, by_1850_2ac0) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08922A7Cu; f_08921850(c);
    if (c->r[2] != 0) { ARG(0) = c->r[16]; c->r[31] = 0x08922AB0u; f_08922AC0(c); }
    else {
        ARG(0) = (uint32_t)S8(c->r[16] + 77);
        if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = 0x08922A98u; f_08922BC0(c); }
        ARG(0) = c->r[16]; c->r[31] = 0x08922AA0u; f_08861848(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* The state (+4) on, 0x0898DBF4, layer 3 (+9) and the look from 0x08A94BB0 + at. */
static void step4_look(Cpu *c, uint32_t at, uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *B(c->r[16] + 4);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] += 1;
    *B(c->r[16] + 4) = (uint8_t)c->r[5];
    c->r[31] = b1; f_0898DBF4(c);
    ARG(0) = 3;
    *B(c->r[16] + 9) = (uint8_t)ARG(0);
    ARG(0) = 0x08A94BB0u;
    c->r[5] = *W(ARG(0) + at);
    ARG(0) = c->r[16]; c->r[31] = b2; f_0882196C(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): stepped on with look +72. */
SFA_FUNC(0898D6D8, step4_look_72) { step4_look(c, 72, 0x0898D6F8u, 0x0898D714u); }

/* (obj): stepped on with look +76. */
SFA_FUNC(0898D7AC, step4_look_76) { step4_look(c, 76, 0x0898D7CCu, 0x0898D7E8u); }

/* (obj): 0x089A2938, or once the owner is gone (+75 negative) the state (+7) on and move
 * 0x30 + +78. */
SFA_FUNC(089A29C8, gone_move_30) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)c->r[5] >= 0) { c->r[31] = 0x089A2A0Cu; f_089A2938(c); }
    else {
        c->r[5] = *B(ARG(0) + 7);
        c->r[6] = (uint32_t)S8(ARG(0) + 78);
        c->r[5] += 1;
        *B(ARG(0) + 7) = (uint8_t)c->r[5];
        c->r[5] = (c->r[6] + 0x30) & 0xFFFF;
        c->r[31] = 0x089A29F8u; f_0886163C(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): 0x08821044, 0x089CF024 and 0x089CF0A4, the state (+5) on unless +78, then 0x08821AA8. */
SFA_FUNC(089D4C50, steps_step5_1aa8) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089D4C64u; f_08821044(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089D4C6Cu; f_089CF024(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089D4C74u; f_089CF0A4(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 78);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 5) + 1;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089D4C94u; f_08821AA8(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): the state (+5) on, +83 5, 0x089DD960 and moved (0x088219B0). */
SFA_FUNC(089DD22C, step5_d960_move) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 5) + 1;
    c->r[5] = c->r[16] + 0x52;
    *B(c->r[16] + 5) = (uint8_t)ARG(0);
    ARG(0) = 5;
    c->r[5] += 1;
    *B(c->r[5]) = (uint8_t)ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x089DD260u; f_089DD960(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089DD268u; f_088219B0(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): 0x089DD960 and moved, or once the owner is gone the state (+4) on with +5 cleared. */
SFA_FUNC(089DD378, d960_or_step4) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) {
        ARG(0) = *B(c->r[16] + 4);
        *B(c->r[16] + 5) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
    } else {
        ARG(0) = c->r[16]; c->r[31] = 0x089DD3ACu; f_089DD960(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089DD3B4u; f_088219B0(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* State 1 (+7), then move 0x2B / 0x2F. */
static void state1_move_2b(Cpu *c, uint32_t b1, uint32_t b2, uint32_t b3) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16];
    move_2b_or_2f(c, b1, b2, b3, 1);
}

/* (obj): 0x08929154; when it is clear the state (+7) steps on with +77 cleared; then 0x08861848
 * unless +77 is negative. */
SFA_FUNC(08924F50, check_9154_step7) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08924F64u; f_08929154(c);
    if (c->r[2] == 0) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 77) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if ((int32_t)ARG(0) >= 0) { ARG(0) = c->r[16]; c->r[31] = 0x08924F90u; f_08861848(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): state 1, then move 0x2B / 0x2F. */
SFA_FUNC(0892BE78, state1_move_2b_c) { state1_move_2b(c, 0x0892BE98u, 0x0892BEA0u, 0x0892BEBCu); }

/* (fighter): 0x0892E46C when +824 is set, else +196 / +7 / +551 / +235 cleared, +696 / +197 2 and
 * move 1 (0x0886163C). */
SFA_FUNC(0892E3A8, by_824_move1) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 824);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] != 0) { c->r[31] = 0x0892E3C4u; f_0892E46C(c); }
    else {
        *B(ARG(0) + 196) = 0;
        c->r[5] = 2;
        *B(ARG(0) + 7) = 0;
        *B(ARG(0) + 696) = (uint8_t)c->r[5];
        *B(ARG(0) + 197) = (uint8_t)c->r[5];
        *B(ARG(0) + 551) = 0;
        *B(ARG(0) + 235) = 0;
        c->r[5] = 1; c->r[31] = 0x0892E3F0u; f_0886163C(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): state 1, then move 0x2B / 0x2F. */
SFA_FUNC(08930A5C, state1_move_2b_d) { state1_move_2b(c, 0x08930A7Cu, 0x08930A84u, 0x08930AA0u); }

/* (fighter): 0x08939734 at +192 2; else 0x089393D4 with +193, 0x0893917C without. */
SFA_FUNC(08939120, by_192_193_9734) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 192);
    c->r[6] = 2;
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] == c->r[6]) { c->r[31] = 0x08939140u; f_08939734(c); }
    else {
        c->r[5] = (uint32_t)S8(ARG(0) + 193);
        if (c->r[5] != 0) { c->r[31] = 0x0893915Cu; f_089393D4(c); }
        else { c->r[31] = 0x08939170u; f_0893917C(c); }
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): at +77 1 the state (+6) steps on with speed 0x18000 (+100) and pull -0x2000 (+108); then
 * 0x0894067C. */
SFA_FUNC(08940578, launch_on_77) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    c->r[6] = 1;
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] == c->r[6]) {
        c->r[5] = *B(ARG(0) + 6) + 1;
        c->r[6] = 0x20000u;
        *B(ARG(0) + 6) = (uint8_t)c->r[5];
        c->r[5] = c->r[6] - 0x8000;
        c->r[6] = 0xFFFFE000u;
        *W(ARG(0) + 100) = c->r[5];
        *W(ARG(0) + 108) = c->r[6];
    }
    c->r[31] = 0x089405B8u; f_0894067C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): the state (+6) on, its facing (+11) flipped, 0x088769D8, +82 2 and 0x088768F0. */
SFA_FUNC(08940C00, step6_flip) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 6);
    c->r[5] = *B(c->r[16] + 11);
    ARG(0) += 1;
    *B(c->r[16] + 6) = (uint8_t)ARG(0);
    ARG(0) = c->r[5] ^ 1;
    *B(c->r[16] + 11) = (uint8_t)ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x08940C30u; f_088769D8(c);
    ARG(0) = 2;
    *H(c->r[16] + 82) = (uint16_t)ARG(0);
    ARG(0) = c->r[16]; c->r[31] = 0x08940C40u; f_088768F0(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): the state (+4) on once the parent's (+88) +296's +10 is clear; then 0x088768F0 and
 * 0x08941394. */
SFA_FUNC(089412D4, step4_by_parent_296) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 88);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *W(c->r[5] + 296);
    ARG(0) = *B(ARG(0) + 10);
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 4) + 1;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0894130Cu; f_088768F0(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08941314u; f_08941394(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): state 1, then move 0x2B / 0x2F. */
SFA_FUNC(08943AB4, state1_move_2b_e) { state1_move_2b(c, 0x08943AD4u, 0x08943ADCu, 0x08943AF8u); }

/* (obj, other): with other's +77 clear, step 2 (+5) and 0x08948690 (obj, +78 + 1); then moved and
 * drawn. */
SFA_FUNC(0894848C, step2_8690_move_draw) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(c->r[5] + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 78);
        c->r[5] = 2;
        *B(c->r[16] + 5) = (uint8_t)c->r[5];
        c->r[5] = (ARG(0) + 1) & 0xFF;
        ARG(0) = c->r[16]; c->r[31] = 0x089484C0u; f_08948690(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089484C8u; f_088219B0(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089484D0u; f_088215C4(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): once the owner is gone (+75 negative) the owner's (+92) +543 set to 5 and 0x0894CC08,
 * else 0x0886DB2C and 0x08861848. */
SFA_FUNC(0894AB4C, gone_543_or_db2c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = (uint32_t)S8(c->r[16] + 75);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = *W(c->r[16] + 92);
    if ((int32_t)c->r[5] < 0) {
        c->r[5] = 5;
        *B(ARG(0) + 543) = (uint8_t)c->r[5];
        ARG(0) = c->r[16]; c->r[31] = 0x0894AB78u; f_0894CC08(c);
    } else {
        ARG(0) = c->r[16]; c->r[31] = 0x0894AB88u; f_0886DB2C(c);
        ARG(0) = c->r[16]; c->r[31] = 0x0894AB90u; f_08861848(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): state 1, then move 0x2B / 0x2F. */
SFA_FUNC(08951E8C, state1_move_2b_f) { state1_move_2b(c, 0x08951EACu, 0x08951EB4u, 0x08951ED0u); }

/* An effect started from its owner: +4 1, +24 from the owner's, the character byte (+338) at +ch,
 * +12..+14 copied, +78 cleared, then fn. */
static void effect_from_owner(Cpu *c, uint32_t ch, void (*fn)(Cpu *), uint32_t back) {
    c->r[29] -= 0x20;
    c->r[6] = 1;
    *B(ARG(0) + 4) = (uint8_t)c->r[6];
    c->r[6] = *H(c->r[5] + 24);
    *H(ARG(0) + 24) = (uint16_t)c->r[6];
    c->r[6] = (uint32_t)S8(c->r[5] + 338);
    *B(ARG(0) + ch) = (uint8_t)c->r[6];
    c->r[6] = (uint32_t)S8(c->r[5] + 12);
    *B(ARG(0) + 12) = (uint8_t)c->r[6];
    c->r[6] = *B(c->r[5] + 13);
    *B(ARG(0) + 13) = (uint8_t)c->r[6];
    c->r[6] = *B(c->r[5] + 14);
    *B(ARG(0) + 78) = 0;
    *W(c->r[29] + 16) = c->r[31];
    *B(ARG(0) + 14) = (uint8_t)c->r[6];
    c->r[31] = back; fn(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (effect, owner): started from the owner (character at +7), then 0x08952604. */
SFA_FUNC(089525B8, effect_from_owner_a) { effect_from_owner(c, 7, f_08952604, 0x089525F8u); }

/* (obj): 0x08982694; once y (+22) is above 4 it is held at 4 and the state (+4) steps on; then
 * 0x089826D0. */
SFA_FUNC(08982644, rise_to_4_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08982658u; f_08982694(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 22);
    ARG(0) = (int32_t)ARG(0) < 4;
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 4);
        c->r[5] = 4;
        *H(c->r[16] + 22) = (uint16_t)c->r[5];
        ARG(0) += 1;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08982684u; f_089826D0(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): 0x089930FC with +77; then 0x08861848, or 0x0886469C once the owner is gone. */
SFA_FUNC(089907BC, by_77_30fc_then) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) { ARG(0) = c->r[16]; c->r[31] = 0x089907DCu; f_089930FC(c); }
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) { ARG(0) = c->r[16]; c->r[31] = 0x08990800u; f_0886469C(c); }
    else { ARG(0) = c->r[16]; c->r[31] = 0x089907F0u; f_08861848(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): 0x089A1FD4 and 0x08861848; with +77 set the state (+7) steps on and y (+22) drops 8. */
SFA_FUNC(0899E7A8, a1fd4_drop_8) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0899E7BCu; f_089A1FD4(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0899E7C4u; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[5] + 8;
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): with +77 set the state (+7) on, +77 cleared, +73 set and 0x0899FF14; then 0x08861848. */
SFA_FUNC(089A156C, by_77_ff14) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 1;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 77) = 0;
        *B(c->r[16] + 73) = (uint8_t)c->r[5];
        ARG(0) = c->r[16]; c->r[31] = 0x089A15A4u; f_0899FF14(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089A15ACu; f_08861848(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): state 1, then move 0x2B / 0x2F. */
SFA_FUNC(089A64F4, state1_move_2b_g) { state1_move_2b(c, 0x089A6514u, 0x089A651Cu, 0x089A6538u); }

/* (effect, owner): started from the owner (character at +3), then 0x089AF94C. */
SFA_FUNC(089AF900, effect_from_owner_b) { effect_from_owner(c, 3, f_089AF94C, 0x089AF940u); }

/* (obj): +824 1, +123 -1, +127 12, 0x088D3850, 0x088D2E04 (obj, 10) and 0x088D2E4C. */
SFA_FUNC(089B644C, obj_setup_824) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 1;
    c->r[5] = 0xFFFFFFFFu;
    *W(c->r[16] + 824) = ARG(0);
    ARG(0) = 0xC;
    *B(c->r[16] + 123) = (uint8_t)c->r[5];
    *B(c->r[16] + 127) = (uint8_t)ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x089B647Cu; f_088D3850(c);
    ARG(0) = c->r[16];
    c->r[5] = 0xA; c->r[31] = 0x089B6488u; f_088D2E04(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089B6490u; f_088D2E4C(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (tail, s0 the object): 0x088D38C4 (obj, -16, 0x40), +77 cleared; with +73 set and 0x08862004 the
 * +73 is cleared and y (+20) set to +132 << 16; s0, s1 and ra restored from the 0x20 frame. */
SFA_FUNC(089B74EC, land_tail) {
    ARG(0) = c->r[16];
    c->r[5] = 0xFFFFFFF0u;
    c->r[6] = 0x40; c->r[31] = 0x089B74FCu; f_088D38C4(c);
    *B(c->r[16] + 77) = 0;
    ARG(0) = (uint32_t)S8(c->r[16] + 73);
    if (ARG(0) != 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x089B7514u; f_08862004(c);
        if (c->r[2] != 0) {
            ARG(0) = (uint32_t)S16(c->r[16] + 132);
            *B(c->r[16] + 73) = 0;
            ARG(0) <<= 16;
            *W(c->r[16] + 20) = ARG(0);
        }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj): 0x088D31EC and 0x088D3EC0; when 0x088D35D0 gives 1, 0x088D3ABC, 0x088D2DBC and
 * 0x088D3960 (obj, 0, 0). */
SFA_FUNC(089C6C64, steps_then_3960) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089C6C78u; f_088D31EC(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089C6C80u; f_088D3EC0(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089C6C88u; f_088D35D0(c);
    ARG(0) = 1;
    if (c->r[2] == ARG(0)) {
        ARG(0) = c->r[16]; c->r[31] = 0x089C6C9Cu; f_088D3ABC(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089C6CA4u; f_088D2DBC(c);
        ARG(0) = c->r[16]; c->r[5] = 0;
        c->r[6] = 0; c->r[31] = 0x089C6CB4u; f_088D3960(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): x (+16) moved by its speed (+96), 0x089CF024, then the state (+5) on unless +78. */
SFA_FUNC(089D377C, move_cf024_step5) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *W(c->r[16] + 16);
    c->r[6] = *W(c->r[16] + 96);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] += c->r[6];
    *W(c->r[16] + 16) = c->r[5];
    c->r[31] = 0x089D37A0u; f_089CF024(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 78);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 5) + 1;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj, arg): the countdown (+82); below 0 0x089D8EF4 (obj, arg); then 0x08821AA8. */
SFA_FUNC(089D4B68, countdown_8ef4) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S16(ARG(0) + 82) - 1;
    c->r[7] = c->r[6] << 16;
    *H(ARG(0) + 82) = (uint16_t)c->r[6];
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[6] = (uint32_t)((int32_t)c->r[7] >> 16);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[5];
    if ((int32_t)c->r[6] < 0) {
        c->r[5] = ARG(0);
        ARG(0) = c->r[16]; c->r[31] = 0x089D4BA0u; f_089D8EF4(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089D4BA8u; f_08821AA8(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (): 1 when any of the eight slots answers 0x08816EDC (3, slot), else 0. */
SFA_FUNC(08816F04, any_slot_6edc) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = 0;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = 3;
    do {
        c->r[5] = c->r[16];
        c->r[31] = 0x08816F20u; f_08816EDC(c);
        int hit = c->r[2] != 0;
        c->r[16] += 1;
        if (hit) { c->r[2] = 1; goto out; }
        ARG(0) = (int32_t)c->r[16] < 8;
        int more = ARG(0) != 0;
        ARG(0) = 3;
        if (!more) break;
    } while (1);
    c->r[2] = 0;
out:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (rec): the 0x089FE0A4 message (at 0x78, 5), 0x08817834 (0, 0), the record reset (0x088177A0) and
 * marked (+0 1). */
SFA_FUNC(08817720, rec_message_reset) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 32) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 0x089FE0A4u;
    c->r[5] = 2; c->r[6] = 0x78; c->r[7] = 5; c->r[8] = 0xB;
    *W(c->r[29] + 36) = c->r[31];
    c->r[31] = 0x0881774Cu; f_0880A6CC(c);
    ARG(0) = 0;
    c->r[5] = 0; c->r[31] = 0x08817758u; f_08817834(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08817760u; f_088177A0(c);
    ARG(0) = 1;
    *B(c->r[16]) = (uint8_t)ARG(0);
    c->r[16] = *W(c->r[29] + 32);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}

/* (screen, arg): unless +145 is set, its page handler (+4, table at 0x08A0F194) (screen, arg); then
 * the end of frame. */
SFA_FUNC(0882D288, screen_page_frame) {
    c->r[29] -= 0x20;
    c->r[6] = c->r[5];
    c->r[7] = (uint32_t)S8(ARG(0) + 145);
    c->r[5] = ARG(0);
    *W(c->r[29] + 16) = c->r[31];
    ARG(0) = c->r[6];
    if (c->r[7] == 0) {
        c->r[6] = ARG(0);
        ARG(0) = *H(c->r[5] + 4) << 2;
        c->r[7] = 0x08A0F194u;
        ARG(0) += c->r[7];
        c->r[7] = *W(ARG(0));
        ARG(0) = c->r[5];
        c->r[5] = c->r[6];
        c->r[31] = 0x0882D2CCu; rt_call_indirect(c, c->r[7]);
    }
    c->r[31] = 0x0882D2D4u; f_0880B6CC(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): the state (+7) on, +1 set, +82 60, 0x08883818 (fighter, 8) and move 0. */
SFA_FUNC(08860DF0, step7_wait60_move0) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7) + 1;
    c->r[5] = 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = 0x3C;
    *B(c->r[16] + 1) = (uint8_t)c->r[5];
    *H(c->r[16] + 82) = (uint16_t)ARG(0);
    ARG(0) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 8; c->r[31] = 0x08860E28u; f_08883818(c);
    ARG(0) = c->r[16];
    c->r[5] = 0; c->r[31] = 0x08860E34u; f_0886163C(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 1 when 0x08869BE0 or 0x08869C34 is set, else 0. */
SFA_FUNC(08869F34, either_9be0_9c34) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08869F48u; f_08869BE0(c);
    ARG(0) = c->r[16];
    if (c->r[2] != 0) c->r[2] = 1;
    else {
        c->r[16] = 0;
        c->r[31] = 0x08869F58u; f_08869C34(c);
        if (c->r[2] != 0) c->r[16] = 1;
        c->r[2] = c->r[16];
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): unless 0x08886BE8 is set, the state (+5) on with sound 0x114 and +16 / +18 cleared; then
 * 0x08886C98. */
SFA_FUNC(0888680C, step5_sound_114) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08886820u; f_08886BE8(c);
    if (c->r[2] == 0) {
        c->r[5] = *B(c->r[16] + 5);
        ARG(0) = 0;
        c->r[5] += 1;
        *B(c->r[16] + 5) = (uint8_t)c->r[5];
        c->r[5] = 0x114;
        c->r[6] = 0xC0; c->r[31] = 0x08886844u; f_0887C4CC(c);
        *H(c->r[16] + 16) = 0;
        *H(c->r[16] + 18) = 0;
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08886854u; f_08886C98(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (credits): unless +93 is set: 0x0880ABD4, the page (+6) on, 0x08822934 and 0x08823304, +18 15,
 * 0x0881CE4C (0, 1) and 0x0887C6E4 (0x102). */
SFA_FUNC(088D19DC, credits_next_page) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 93);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        c->r[31] = 0x088D19FCu; f_0880ABD4(c);
        ARG(0) = *H(c->r[16] + 6) + 1;
        *H(c->r[16] + 6) = (uint16_t)ARG(0);
        c->r[31] = 0x088D1A0Cu; f_08822934(c);
        c->r[31] = 0x088D1A14u; f_08823304(c);
        ARG(0) = 0xF;
        *H(c->r[16] + 18) = (uint16_t)ARG(0);
        ARG(0) = 0;
        c->r[5] = 1; c->r[31] = 0x088D1A28u; f_0881CE4C(c);
        ARG(0) = 0x102; c->r[31] = 0x088D1A30u; f_0887C6E4(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): the state (+7) on, 0x0886D440 and 0x088370D8, then move 0x2B (0x2F with +73). */
SFA_FUNC(088F0744, step7_move_2b_c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] += 1;
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    c->r[31] = 0x088F0764u; f_0886D440(c);
    ARG(0) = c->r[16]; c->r[31] = 0x088F076Cu; f_088370D8(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 73);
    int alt = ARG(0) != 0;
    ARG(0) = c->r[16];
    if (alt) { c->r[5] = 0x2F; c->r[31] = 0x088F0794u; f_0886163C(c); }
    else { c->r[5] = 0x2B; c->r[31] = 0x088F0784u; f_0886163C(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x088F6958 and the countdown (+82); below 0 the state (+6) 4, +82 0x2F and
 * 0x08861724 (fighter, 0x2B). */
SFA_FUNC(088F675C, countdown_6958) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x088F6770u; f_088F6958(c);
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
        c->r[5] = 0x2B; c->r[31] = 0x088F67A4u; f_08861724(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0 at +386 1; else the 196s cleared (0x089195F4) with at least 48 gauge (+366), 0
 * otherwise. */
SFA_FUNC(08919498, clear_196s_if_stock) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 386);
    c->r[6] = 1;
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] == c->r[6]) c->r[2] = 0;
    else {
        c->r[5] = (uint32_t)S16(ARG(0) + 366);
        c->r[5] = (int32_t)c->r[5] < 48;
        c->r[2] = 0;
        if (c->r[5] == 0) { c->r[31] = 0x089194E0u; f_089195F4(c); }
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): 0x0892E46C when 0x0892CD1C is set, else its +197 handler (table at 0x08A6BF08). */
SFA_FUNC(0892D7F4, by_cd1c_or_197) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0892D808u; f_0892CD1C(c);
    if (c->r[2] != 0) { ARG(0) = c->r[16]; c->r[31] = 0x0892D818u; f_0892E46C(c); }
    else {
        ARG(0) = (uint32_t)S8(c->r[16] + 197);
        c->r[5] = 0x08A6BF08u;
        ARG(0) <<= 2;
        ARG(0) += c->r[5];
        c->r[5] = *W(ARG(0));
        ARG(0) = c->r[16];
        c->r[31] = 0x0892D83Cu; rt_call_indirect(c, c->r[5]);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): 0x08864888 when 0x089524C4 is negative and the object is at or below its floor (+132 >=
 * +22), else 0x08861848. */
SFA_FUNC(089523EC, land_or_61848) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08952400u; f_089524C4(c);
    int land = 0;
    if ((int32_t)c->r[2] < 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
        land = ARG(0) == 0;
    }
    ARG(0) = c->r[16];
    if (land) { c->r[31] = 0x08952424u; f_08864888(c); }
    else { c->r[31] = 0x0895243Cu; f_08861848(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): 0x08956880; above its floor (+132 < +22) 0x08956840, else +73 cleared, y set to the floor,
 * 0x0887C614 and 0x0886469C. */
SFA_FUNC(08955308, fall_to_floor) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0895531Cu; f_08956880(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (c->r[5] != 0) { ARG(0) = c->r[16]; c->r[31] = 0x08955338u; f_08956840(c); }
    else {
        *B(c->r[16] + 73) = 0;
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        ARG(0) = c->r[16]; c->r[31] = 0x0895534Cu; f_0887C614(c);
        ARG(0) = c->r[16]; c->r[31] = 0x08955354u; f_0886469C(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): 0x08987118 and 0x08987404; within 32 of its floor (+132 - 32 < +22) 0x08861848, else
 * 0x08985D1C. */
SFA_FUNC(08985CC0, near_floor_or_5d1c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08985CD4u; f_08987118(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08985CDCu; f_08987404(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    ARG(0) -= 32;
    ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
    int near = ARG(0) != 0;
    ARG(0) = c->r[16];
    if (near) { c->r[31] = 0x08985CFCu; f_08861848(c); }
    else { c->r[31] = 0x08985D0Cu; f_08985D1C(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* First (+7 clear) the state on, +11 cleared and move 0x25; after, fn and 0x08861848. */
static void first_move25(Cpu *c, void (*fn)(Cpu *), uint32_t b1, uint32_t b2, uint32_t b3) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[31];
    int started = ARG(0) != 0;
    ARG(0) += 1;
    if (!started) {
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 11) = 0;
        ARG(0) = c->r[16];
        c->r[5] = 0x25; c->r[31] = b1; f_0886163C(c);
    } else {
        ARG(0) = c->r[16]; c->r[31] = b2; fn(c);
        ARG(0) = c->r[16]; c->r[31] = b3; f_08861848(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): move 0x25 first, then 0x08992FC0. */
SFA_FUNC(08992DDC, first_move25_2fc0) { first_move25(c, f_08992FC0, 0x08992E0Cu, 0x08992E1Cu, 0x08992E24u); }

/* (fighter): move 0x25 first, then 0x089992CC. */
SFA_FUNC(089990E4, first_move25_92cc) { first_move25(c, f_089992CC, 0x08999114u, 0x08999124u, 0x0899912Cu); }

/* (fighter): with +77 set the state (+7) on, move 0x40 (0x0886B144) and 0x089A81D8, else
 * 0x089A84DC. */
SFA_FUNC(089A8180, by_77_move40) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 0x40; c->r[31] = 0x089A81B0u; f_0886B144(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089A81B8u; f_089A81D8(c);
    } else { ARG(0) = c->r[16]; c->r[31] = 0x089A81C8u; f_089A84DC(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* With the other's +77 clear the state (+4) on and +5 cleared; then 0x089A9144 (obj, other), moved
 * and freed. */
static void other_77_step(Cpu *c, uint32_t b1, uint32_t b2, uint32_t b3) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S8(c->r[5] + 77);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[5];
    if (c->r[6] == 0) {
        c->r[5] = *B(c->r[16] + 4);
        *B(c->r[16] + 5) = 0;
        c->r[5] += 1;
        *B(c->r[16] + 4) = (uint8_t)c->r[5];
    }
    c->r[5] = ARG(0);
    ARG(0) = c->r[16]; c->r[31] = b1; f_089A9144(c);
    ARG(0) = c->r[16]; c->r[31] = b2; f_088219B0(c);
    ARG(0) = c->r[16]; c->r[31] = b3; f_08821424(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj, other): stepped by the other's +77, then 0x089A9144, moved and freed. */
SFA_FUNC(089A90EC, other_77_step_a) { other_77_step(c, 0x089A9124u, 0x089A912Cu, 0x089A9134u); }

/* (obj, other): the same (a second kind). */
SFA_FUNC(089A93AC, other_77_step_b) { other_77_step(c, 0x089A93E4u, 0x089A93ECu, 0x089A93F4u); }

/* (obj): once the owner is gone (+75 negative) the state (+5) on, 0x089D8BF8 and 0x089D8C40 (obj,
 * 0x13); else 0x08821AA8. */
SFA_FUNC(089D2C1C, gone_8bf8_8c40) {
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
        c->r[31] = 0x089D2C48u; f_089D8BF8(c);
        ARG(0) = c->r[16];
        c->r[5] = 0x13; c->r[31] = 0x089D2C54u; f_089D8C40(c);
    } else { ARG(0) = c->r[16]; c->r[31] = 0x089D2C64u; f_08821AA8(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): +86 5, placed at its parent's (+88) position plus its own, +11 cleared and 0x089D978C with
 * its +116. */
SFA_FUNC(089D9684, place_on_parent_978c) {
    c->r[29] -= 0x20;
    c->r[5] = 5;
    c->r[6] = *W(ARG(0) + 88);
    *H(ARG(0) + 86) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)S16(ARG(0) + 18);
    c->r[7] = (uint32_t)S16(c->r[6] + 18);
    c->r[8] = (uint32_t)S16(ARG(0) + 22);
    c->r[5] += c->r[7];
    *H(ARG(0) + 18) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)S16(c->r[6] + 22);
    c->r[6] = *B(ARG(0) + 116);
    c->r[5] = c->r[8] + c->r[5];
    *H(ARG(0) + 22) = (uint16_t)c->r[5];
    *B(ARG(0) + 11) = 0;
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = c->r[6] & 0xFFFF;
    c->r[31] = 0x089D96C8u; f_089D978C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): 0x08821044, +78 3, 0x089CF024 and 0x089CF0A4, then drawn on odd frames (0x08E75910's +32
 * bit 0). */
SFA_FUNC(089DD188, steps_draw_odd) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089DD19Cu; f_08821044(c);
    ARG(0) = 3;
    *B(c->r[16] + 78) = (uint8_t)ARG(0);
    ARG(0) = c->r[16]; c->r[31] = 0x089DD1ACu; f_089CF024(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089DD1B4u; f_089CF0A4(c);
    ARG(0) = 0x08E75910u;
    ARG(0) = *B(ARG(0) + 32) & 1;
    if (ARG(0) != 0) { ARG(0) = c->r[16]; c->r[31] = 0x089DD1D4u; f_088215C4(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}
