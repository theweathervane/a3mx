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

static void frame_out(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }
static void frame_s0_out(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}
static void tail_s0_s1(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

void f_08863114(Cpu *c); void f_088D3A64(Cpu *c); void f_0886D468(Cpu *c); void f_088370D8(Cpu *c);
void f_088D31AC(Cpu *c); void f_08821368(Cpu *c); void f_088D2E04(Cpu *c); void f_089D8C40(Cpu *c);
void f_08821AA8(Cpu *c); void f_08821044(Cpu *c);


void f_088D3A64(Cpu *c); void f_088D31AC(Cpu *c); void f_088D34F4(Cpu *c); void f_088D2DB4(Cpu *c);
void f_088D35C0(Cpu *c);

/* (fighter): step 12, its speeds set (+100 0x58000, +108 -0x1800, +104 0, +96 0x20000 its way),
 * 0x0886CA2C (fighter, 8), 0x088616EC (fighter, 0x3C) and 0x0886DEC8 (0x20 frame). */
SFA_FUNC(089ADE08, step_c_jump_ca2c_16ec_3c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 0xC;
    *B(c->r[16] + 7) = 0xC;
    ARG(0) = 0x58000;
    c->r[5] = 0xFFFFE800u;
    *W(c->r[16] + 100) = 0x58000;
    *W(c->r[16] + 108) = 0xFFFFE800u;
    *W(c->r[16] + 104) = 0;
    c->r[5] = *B(c->r[16] + 11);
    ARG(0) = 0xFFFE0000u;
    *W(c->r[29] + 20) = c->r[31];
    if (c->r[5] != 0) ARG(0) = 0x20000;
    *W(c->r[16] + 96) = ARG(0);
    ARG(0) = c->r[16]; c->r[5] = 8; c->r[31] = 0x089ADE58u; f_0886CA2C(c);
    ARG(0) = c->r[16]; c->r[5] = 0x3C; c->r[31] = 0x089ADE64u; f_088616EC(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089ADE6Cu; f_0886DEC8(c);
    frame_s0_out(c);
}

/* (fighter): 0x08861848 while the byte at 0x092E124C or 0x092E1244 is set; else +7 one up and 0x0886163C
 * (fighter, 0x23 when its +692 is 6, else 0x24) (0x20 frame). (A copy of 0x0895809C.) */
SFA_FUNC(089B034C, unless_round_flags_163c_by_692_c) {
    c->r[29] -= 0x20;
    c->r[5] = 0x092E1228u;
    c->r[6] = (uint32_t)S8(c->r[5] + 36);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[6] == 0) {
        c->r[5] = (uint32_t)S8(c->r[5] + 28);
        if (c->r[5] == 0) {
            c->r[5] = *B(ARG(0) + 7);
            c->r[6] = (uint32_t)S8(ARG(0) + 692);
            c->r[5] += 1;
            *B(ARG(0) + 7) = (uint8_t)c->r[5];
            c->r[5] = 6;
            if (c->r[6] == 6) { c->r[5] = 0x23; c->r[31] = 0x089B0398u; f_0886163C(c); }
            else { c->r[5] = 0x24; c->r[31] = 0x089B03ACu; f_0886163C(c); }
            frame_out(c);
            return;
        }
    }
    c->r[31] = 0x089B03C0u; f_08861848(c);
    frame_out(c);
}

/* (obj): while its owner's (+88) +77 is below zero and the owner is within 0x70 to its left or 0x70 to
 * its right (x +18), +5 one up and 0x088219B0; then 0x088215C4 (0x20 frame). (A copy of 0x0895B014.) */
SFA_FUNC(089B335C, near_owner_up_5_19b0_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *W(c->r[16] + 88);
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 20) = c->r[31];
    if ((int32_t)c->r[5] < 0) {
        ARG(0) = (uint32_t)S16(ARG(0) + 18);
        c->r[5] = (uint32_t)S16(c->r[16] + 18);
        ARG(0) = ARG(0) - c->r[5] + 0x70;
        ARG(0) = (uint32_t)(int32_t)(int16_t)ARG(0) & 0xFFFF;
        ARG(0) = (int32_t)ARG(0) < 225;
        if (ARG(0) != 0) {
            c->r[5] = *B(c->r[16] + 5) + 1u;
            ARG(0) = c->r[16];
            *B(c->r[16] + 5) = (uint8_t)c->r[5];
            c->r[31] = 0x089B33B8u; f_088219B0(c);
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089B33C0u; f_088215C4(c);
    frame_s0_out(c);
}

/* (fighter): 0x088D3EC0 while its owner's (+92) +228 is clear; else, once that object is within 80 of
 * it (x +18), +7 one up and 0x088D3A64 (fighter, 5) (0x20 frame). */
SFA_FUNC(089B8570, near_owner_228_3a64_5) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 92);
    c->r[7] = *W(c->r[5] + 228);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[7] == 0) { c->r[31] = 0x089B85D8u; f_088D3EC0(c); frame_out(c); return; }
    c->r[7] = (uint32_t)S16(c->r[7] + 18);
    c->r[6] = (uint32_t)S16(ARG(0) + 18);
    c->r[5] = c->r[7] - c->r[6];
    c->r[7] = c->r[6] - c->r[7];
    if ((int32_t)c->r[5] >= 0) c->r[7] = (int32_t)c->r[5] < 81;
    else c->r[7] = (int32_t)c->r[7] < 81;
    if (c->r[7] != 0) {
        c->r[6] = *B(ARG(0) + 7) + 1u;
        c->r[5] = 5;
        *B(ARG(0) + 7) = (uint8_t)c->r[6];
        c->r[31] = 0x089B85C4u; f_088D3A64(c);
    }
    frame_out(c);
}

/* (fighter): 0x088D3EC0 and 0x088D31AC; then unless its +77 is set, +7 = 1, 0x088D34F4 (fighter, 4), +82
 * = 60, +96 = 0x80000 its way (+11), +104 = 0 and 0x088D2DB4 (0x20 frame). */
SFA_FUNC(089BA9D8, f3ec0_31ac_unless_77_34f4) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089BA9ECu; f_088D3EC0(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089BA9F4u; f_088D31AC(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    int set = ARG(0) != 0;
    ARG(0) = 1;
    if (!set) {
        *B(c->r[16] + 7) = 1;
        ARG(0) = c->r[16]; c->r[5] = 4; c->r[31] = 0x089BAA10u; f_088D34F4(c);
        ARG(0) = 0x3C;
        *H(c->r[16] + 82) = 0x3C;
        ARG(0) = 0x80000;
        *W(c->r[16] + 96) = 0x80000;
        ARG(0) = *B(c->r[16] + 11);
        *W(c->r[16] + 104) = 0;
        if (ARG(0) == 0) {
            ARG(0) = 0 - *W(c->r[16] + 96);
            *W(c->r[16] + 96) = ARG(0);
        }
        ARG(0) = c->r[16]; c->r[31] = 0x089BAA40u; f_088D2DB4(c);
    }
    frame_s0_out(c);
}

/* (fighter): 0x088D3EC0; then when its +77 is set, +7 one up, +82 = 60, +96 = 0x60000 its way (+11),
 * +104 = 0 and 0x088D35C0 (fighter, its facing) (0x20 frame). */
SFA_FUNC(089BC818, f3ec0_if_77_35c0) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089BC82Cu; f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7) + 1u;
        c->r[5] = 0x3C;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *H(c->r[16] + 82) = 0x3C;
        ARG(0) = 0x60000;
        *W(c->r[16] + 96) = 0x60000;
        ARG(0) = *B(c->r[16] + 11);
        *W(c->r[16] + 104) = 0;
        if (ARG(0) == 0) {
            c->r[5] = 0 - *W(c->r[16] + 96);
            *W(c->r[16] + 96) = c->r[5];
        }
        c->r[5] = ARG(0);
        ARG(0) = c->r[16]; c->r[31] = 0x089BC878u; f_088D35C0(c);
    }
    frame_s0_out(c);
}

void f_089BD024(Cpu *c); void f_089BD068(Cpu *c); void f_088D35D0(Cpu *c); void f_088D36D0(Cpu *c);
void f_088D2DBC(Cpu *c); void f_088D3960(Cpu *c);

/* (fighter): 0x088D3EC0; then unless its +77 is set, +7 one up, in the air (+73 = 1) and its speeds
 * set (+96 0x40000 its way (+11), +104 0, +100 0x40000, +108 -0x6000) (0x20 frame). */
SFA_FUNC(089BCC8C, f3ec0_unless_77_jump_40000) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089BCCA0u; f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 7) + 1u;
        c->r[5] = 0x40000;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *W(c->r[16] + 96) = 0x40000;
        *W(c->r[16] + 104) = 0;
        ARG(0) = 0xFFFFA000u;
        *W(c->r[16] + 100) = 0x40000;
        *W(c->r[16] + 108) = 0xFFFFA000u;
        c->r[5] = 1;
        ARG(0) = *B(c->r[16] + 11);
        *B(c->r[16] + 73) = 1;
        if (ARG(0) != 0) {
            ARG(0) = 0 - *W(c->r[16] + 96);
            *W(c->r[16] + 96) = ARG(0);
        }
    }
    frame_s0_out(c);
}

/* (fighter): when bit 7 of its +75 is set, +832 = 1, in the air (+73 = 1), 0x089BD024, +78 = -1,
 * 0x089BD068 and +492, +493, +262 cleared; else 0x088D31AC when its +77 is set, then 0x088D3EC0 (0x20
 * frame). */
SFA_FUNC(089BD1D0, by_75_d024_d068_or_31ac_3ec0) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) {
        ARG(0) = 1;
        *W(c->r[16] + 832) = 1;
        *B(c->r[16] + 73) = 1;
        ARG(0) = c->r[16]; c->r[31] = 0x089BD1FCu; f_089BD024(c);
        ARG(0) = 0xFFFFFFFFu;
        *B(c->r[16] + 78) = 0xFF;
        ARG(0) = c->r[16]; c->r[31] = 0x089BD20Cu; f_089BD068(c);
        *B(c->r[16] + 493) = 0;
        *B(c->r[16] + 492) = 0;
        *B(c->r[16] + 262) = 0;
    } else {
        ARG(0) = (uint32_t)S8(c->r[16] + 77);
        if (ARG(0) != 0) { ARG(0) = c->r[16]; c->r[31] = 0x089BD230u; f_088D31AC(c); }
        ARG(0) = c->r[16]; c->r[31] = 0x089BD238u; f_088D3EC0(c);
    }
    frame_s0_out(c);
}

/* The end of a routine with s0, s1 kept in a 0x20 frame (a1 a kind): 0x088D3A64 (s0, k) for kind 0
 * or 1 (with +7 = 2; k 2 when s0's +508 is below 44, else 3), kind 2 (k 4 below 58, else 5), and
 * any other (k 0). */
SFA_FUNC(089BFAE0, tail_3a64_by_kind_508) {
    ARG(0) = (int32_t)c->r[5] < 2;
    int low = ARG(0) != 0;
    ARG(0) = 2;
    if (low) {
        c->r[5] = (uint32_t)S16(c->r[16] + 508);
        *B(c->r[16] + 7) = 2;
        ARG(0) = 3;
        c->r[5] = (int32_t)c->r[5] < 44;
        if (c->r[5] != 0) ARG(0) = 2;
        c->r[5] = ARG(0);
    } else {
        ARG(0) = (int32_t)c->r[5] < 3;
        if (ARG(0) != 0) {
            c->r[5] = (uint32_t)S16(c->r[16] + 508);
            ARG(0) = 5;
            c->r[5] = (int32_t)c->r[5] < 58;
            if (c->r[5] != 0) ARG(0) = 4;
        }
        c->r[5] = ARG(0);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089BFB68u; f_088D3A64(c);
    tail_s0_s1(c);
}

/* (fighter): 0x08862004 and 0x088D35D0; when that answers 1, +7 = 7, +73 and +591 cleared, 0x088D36D0,
 * 0x088D2DBC, 0x088D3960 (fighter, 0, 0), 0x088616EC (fighter, 0xC + +194) and +262 cleared; else
 * 0x088D3EC0 (0x20 frame). */
SFA_FUNC(089C18CC, f35d0_land_step_7_16ec_c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089C18E0u; f_08862004(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089C18E8u; f_088D35D0(c);
    ARG(0) = 1;
    int other = c->r[2] != 1;
    ARG(0) = 7;
    if (other) { ARG(0) = c->r[16]; c->r[31] = 0x089C1940u; f_088D3EC0(c); frame_s0_out(c); return; }
    *B(c->r[16] + 7) = 7;
    *B(c->r[16] + 73) = 0;
    *B(c->r[16] + 591) = 0;
    ARG(0) = c->r[16]; c->r[31] = 0x089C1908u; f_088D36D0(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089C1910u; f_088D2DBC(c);
    ARG(0) = c->r[16]; c->r[5] = 0; c->r[6] = 0; c->r[31] = 0x089C1920u; f_088D3960(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16];
    c->r[5] += 0xC; c->r[31] = 0x089C1930u; f_088616EC(c);
    *B(c->r[16] + 262) = 0;
    frame_s0_out(c);
}

/* (fighter): 0x08862004 and 0x088D35D0; when that answers 1, +73 cleared, +7 one up, 0x088D36D0,
 * 0x088D2DBC, 0x088D3960 (fighter, 0, 0) and 0x088616EC (fighter, k), +262 cleared after it when
 * asked; else 0x088D3EC0 (0x20 frame). Two copies. */
static void f35d0_land_up_16ec_at(Cpu *c, uint32_t k, int clear262, const uint32_t *b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = b[0]; f_08862004(c);
    ARG(0) = c->r[16]; c->r[31] = b[1]; f_088D35D0(c);
    ARG(0) = 1;
    if (c->r[2] != 1) { ARG(0) = c->r[16]; c->r[31] = b[6]; f_088D3EC0(c); frame_s0_out(c); return; }
    ARG(0) = *B(c->r[16] + 7);
    *B(c->r[16] + 73) = 0;
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = c->r[16]; c->r[31] = b[2]; f_088D36D0(c);
    ARG(0) = c->r[16]; c->r[31] = b[3]; f_088D2DBC(c);
    ARG(0) = c->r[16]; c->r[5] = 0; c->r[6] = 0; c->r[31] = b[4]; f_088D3960(c);
    ARG(0) = c->r[16]; c->r[5] = k; c->r[31] = b[5]; f_088616EC(c);
    if (clear262) *B(c->r[16] + 262) = 0;
    frame_s0_out(c);
}
SFA_FUNC(089C19D0, f35d0_land_up_16ec_9) {
    static const uint32_t b[7] = { 0x089C19E4u, 0x089C19ECu, 0x089C1A10u, 0x089C1A18u, 0x089C1A28u, 0x089C1A34u, 0x089C1A44u };
    f35d0_land_up_16ec_at(c, 9, 1, b);
}
SFA_FUNC(089C2C6C, f35d0_land_up_16ec_26) {
    static const uint32_t b[7] = { 0x089C2C80u, 0x089C2C88u, 0x089C2CACu, 0x089C2CB4u, 0x089C2CC4u, 0x089C2CD0u, 0x089C2CE0u };
    f35d0_land_up_16ec_at(c, 0x26, 0, b);
}

void f_088D31EC(Cpu *c); void f_089CA064(Cpu *c); void f_08821044(Cpu *c); void f_08821AA8(Cpu *c);
void f_089D8C40(Cpu *c);

/* (obj): shown (+1) as its owner (+88) is; unless the byte at 0x092E124D or 0x092E1276 is set, the
 * handler a table holds for its +7, called; then 0x08821424 (0x20 frame). Two copies. */
static void shown_as_owner_step_7_at(Cpu *c, uint32_t table, uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *W(c->r[16] + 88);
    c->r[6] = *B(ARG(0) + 1);
    c->r[5] = 0x092E0000u;
    ARG(0) = c->r[5] + 0x1228;
    *B(c->r[16] + 1) = (uint8_t)c->r[6];
    c->r[5] = (uint32_t)S8(ARG(0) + 37);
    *W(c->r[29] + 20) = c->r[31];
    if (c->r[5] == 0) {
        ARG(0) = (uint32_t)S8(ARG(0) + 78);
        if (ARG(0) == 0) {
            ARG(0) = *B(c->r[16] + 7);
            c->r[5] = table;
            ARG(0) = (ARG(0) << 2) + c->r[5];
            c->r[5] = *W(ARG(0));
            ARG(0) = c->r[16]; c->r[31] = b1; rt_call_indirect(c, c->r[5]);
        }
    }
    ARG(0) = c->r[16]; c->r[31] = b2; f_08821424(c);
    frame_s0_out(c);
}
SFA_FUNC(089C4E54, shown_as_owner_step_7) { shown_as_owner_step_7_at(c, 0x08AB1844u, 0x089C4EB0u, 0x089C4EB8u); }
SFA_FUNC(089C5514, shown_as_owner_step_7_b) { shown_as_owner_step_7_at(c, 0x08AB1874u, 0x089C5570u, 0x089C5578u); }

/* (fighter): 0x088D3EC0, 0x088D31EC, 0x089CA064 and 0x088D35D0; when that answers 1, +73 cleared, +7 one
 * up, 0x088D36D0, 0x088D2DBC, 0x088D3960 (fighter, 0, 0) and 0x088616EC (fighter, 0x38 + +194) (0x20
 * frame). */
SFA_FUNC(089C9804, four_calls_land_up_16ec_38) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089C9818u; f_088D3EC0(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089C9820u; f_088D31EC(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089C9828u; f_089CA064(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089C9830u; f_088D35D0(c);
    ARG(0) = 1;
    if (c->r[2] == 1) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 73) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; c->r[31] = 0x089C9854u; f_088D36D0(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089C985Cu; f_088D2DBC(c);
        ARG(0) = c->r[16]; c->r[5] = 0; c->r[6] = 0; c->r[31] = 0x089C986Cu; f_088D3960(c);
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        ARG(0) = c->r[16];
        c->r[5] += 0x38; c->r[31] = 0x089C987Cu; f_088616EC(c);
    }
    frame_s0_out(c);
}

/* (obj, rec): 0x08821AA8 while the rec's +2 is below its +80; then +5 one up, it turns round (+11
 * flipped, +96 negated when it now faces left) and 0x089D8C40 (obj, 0x20) (0x20 frame). */
SFA_FUNC(089D0788, wait_80_turn_8c40_20) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S16(c->r[5] + 2);
    c->r[6] = (uint32_t)S8(ARG(0) + 80);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
    if (c->r[5] != 0) { c->r[31] = 0x089D07F0u; f_08821AA8(c); frame_out(c); return; }
    c->r[5] = *B(ARG(0) + 5) + 1u;
    c->r[6] = *B(ARG(0) + 11) ^ 1u;
    *B(ARG(0) + 5) = (uint8_t)c->r[5];
    *B(ARG(0) + 11) = (uint8_t)c->r[6];
    c->r[5] = *B(ARG(0) + 11);
    if (c->r[5] == 0) {
        c->r[5] = 0 - *W(ARG(0) + 96);
        *W(ARG(0) + 96) = c->r[5];
    }
    c->r[5] = 0x20; c->r[31] = 0x089D07DCu; f_089D8C40(c);
    frame_out(c);
}

/* (obj): 0x08821044; once y (+22) is not past its floor (+132) (as half-words), it lands there (+20
 * cleared), +5 one up and 0x089D8C40 (obj, k), else 0x08821AA8; then 0x088215C4 (0x20 frame). Three
 * copies. */
static void f1044_land_8c40_15c4_at(Cpu *c, uint32_t k, const uint32_t *b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = b[0]; f_08821044(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    c->r[6] = ARG(0) & 0xFFFF;
    c->r[5] &= 0xFFFF;
    c->r[5] = (int32_t)c->r[6] < (int32_t)c->r[5];
    if (c->r[5] == 0) {
        c->r[5] = *B(c->r[16] + 5);
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        ARG(0) = c->r[5] + 1;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
        *H(c->r[16] + 20) = 0;
        ARG(0) = c->r[16]; c->r[5] = k; c->r[31] = b[1]; f_089D8C40(c);
    } else {
        ARG(0) = c->r[16]; c->r[31] = b[2]; f_08821AA8(c);
    }
    ARG(0) = c->r[16]; c->r[31] = b[3]; f_088215C4(c);
    frame_s0_out(c);
}

/* (obj, rec): 0x08821AA8 while the rec's +2 is below its +120; then +5 one up, +83 = 4, +82 = 1 and
 * 0x089D8C40 (obj, 0) (0x20 frame). */
SFA_FUNC(089D4804, wait_120_then_82_8c40_0) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 120);
    c->r[5] = (uint32_t)S16(c->r[5] + 2);
    c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] != 0) { c->r[31] = 0x089D486Cu; f_08821AA8(c); frame_out(c); return; }
    c->r[5] = *B(ARG(0) + 5) + 1u;
    c->r[6] = ARG(0) + 0x52;
    *B(ARG(0) + 5) = (uint8_t)c->r[5];
    c->r[5] = 4;
    c->r[7] = c->r[6] + 1;
    *B(c->r[7]) = 4;
    c->r[5] = 1;
    *B(c->r[6]) = 1;
    c->r[5] = 0; c->r[31] = 0x089D4858u; f_089D8C40(c);
    frame_out(c);
}

SFA_FUNC(089D2C74, f1044_land_8c40_13_15c4) {
    static const uint32_t b[4] = { 0x089D2C88u, 0x089D2CC4u, 0x089D2CD4u, 0x089D2CDCu };
    f1044_land_8c40_15c4_at(c, 0x13, b);
}
SFA_FUNC(089D7030, f1044_land_8c40_0_15c4) {
    static const uint32_t b[4] = { 0x089D7044u, 0x089D7080u, 0x089D7090u, 0x089D7098u };
    f1044_land_8c40_15c4_at(c, 0, b);
}
SFA_FUNC(089D7108, f1044_land_8c40_0_15c4_b) {
    static const uint32_t b[4] = { 0x089D711Cu, 0x089D7158u, 0x089D7168u, 0x089D7170u };
    f1044_land_8c40_15c4_at(c, 0, b);
}

/* (obj): its owner's (+92) count one up (wrapping at 32), then the owner's +128 list entry (12 bytes)
 * for it set from this object: +0 its +28, +4 x (+18), +6 y (+22), +8 facing (+11). */
SFA_FUNC(089D6840, record_trail_entry) {
    c->r[5] = *W(ARG(0) + 92);
    c->r[7] = 0x20;
    c->r[6] = (uint32_t)S8(c->r[5]) + 1;
    *B(c->r[5]) = (uint8_t)c->r[6];
    c->r[5] = c->r[6] << 24;
    c->r[6] = (uint32_t)((int32_t)c->r[5] >> 24);
    c->r[5] = *W(ARG(0) + 92);
    if (c->r[6] == 0x20) { *B(c->r[5]) = 0; c->r[5] = *W(ARG(0) + 92); }
    c->r[5] = (uint32_t)S8(c->r[5]);
    c->r[6] = *W(ARG(0) + 128);
    c->r[7] = c->r[5] + c->r[5];
    c->r[5] = (c->r[5] + c->r[7]) << 2;
    c->r[7] = *W(ARG(0) + 28);
    c->r[5] = c->r[6] + c->r[5];
    *W(c->r[5]) = c->r[7];
    c->r[6] = *B(ARG(0) + 11);
    *B(c->r[5] + 8) = (uint8_t)c->r[6];
    c->r[6] = (uint32_t)S16(ARG(0) + 18);
    *H(c->r[5] + 4) = (uint16_t)c->r[6];
    ARG(0) = (uint32_t)S16(ARG(0) + 22);
    *H(c->r[5] + 6) = (uint16_t)ARG(0);
}

/* (obj): 0x08821044; once y (+22) is not past its floor (+132) (as half-words), y set to it, +5 one up
 * and 0x089D8C40 (obj, 0x1C), else 0x08821AA8; then 0x088215C4 (0x20 frame). */
SFA_FUNC(089D6DF4, f1044_floor_8c40_1c_15c4) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089D6E08u; f_08821044(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    c->r[6] = ARG(0) & 0xFFFF;
    c->r[5] &= 0xFFFF;
    c->r[5] = (int32_t)c->r[6] < (int32_t)c->r[5];
    if (c->r[5] == 0) {
        c->r[5] = *B(c->r[16] + 5);
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        ARG(0) = c->r[5] + 1;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; c->r[5] = 0x1C; c->r[31] = 0x089D6E40u; f_089D8C40(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089D6E48u; f_088215C4(c);
    } else {
        ARG(0) = c->r[16]; c->r[31] = 0x089D6E58u; f_08821AA8(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089D6E60u; f_088215C4(c);
    }
    frame_s0_out(c);
}

/* (obj, rec): while the rec's +2 is below its +119, 0x08821AA8, +13 by +76 (then cleared) and
 * 0x088215C4; then its step (+4) = 2 (0x20 frame). */
SFA_FUNC(089D777C, wait_119_add_76_to_13) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 119);
    c->r[5] = (uint32_t)S16(c->r[5] + 2);
    c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) { ARG(0) = 2; *B(c->r[16] + 4) = 2; frame_s0_out(c); return; }
    ARG(0) = c->r[16]; c->r[31] = 0x089D77B0u; f_08821AA8(c);
    ARG(0) = *B(c->r[16] + 13);
    c->r[5] = (uint32_t)S8(c->r[16] + 76);
    *B(c->r[16] + 76) = 0;
    ARG(0) += c->r[5];
    *B(c->r[16] + 13) = (uint8_t)ARG(0);
    ARG(0) = c->r[16]; c->r[31] = 0x089D77CCu; f_088215C4(c);
    frame_s0_out(c);
}

/* (obj): 0x08821044; once y (+22) is above its floor (+132), +5 one up, y set to the floor, all four
 * speeds cleared and 0x089D8C40 (obj, its +138) (0x20 frame). */
SFA_FUNC(089D7D84, f1044_to_floor_stop_8c40_138) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089D7D98u; f_08821044(c);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (int32_t)c->r[5] < (int32_t)ARG(0);
    if (c->r[5] != 0) {
        c->r[5] = *B(c->r[16] + 5) + 1u;
        c->r[6] = (uint32_t)S8(c->r[16] + 138);
        *B(c->r[16] + 5) = (uint8_t)c->r[5];
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        *W(c->r[16] + 108) = 0;
        *W(c->r[16] + 100) = 0;
        ARG(0) = c->r[6] << 24;
        *W(c->r[16] + 104) = 0;
        c->r[5] = (uint32_t)((int32_t)ARG(0) >> 24);
        *W(c->r[16] + 96) = 0;
        c->r[5] &= 0xFFFF;
        ARG(0) = c->r[16]; c->r[31] = 0x089D7DE4u; f_089D8C40(c);
    }
    frame_s0_out(c);
}

void f_08822EAC(Cpu *c);

/* (fighter, rec): the rec's +56 and +154 set by its +159: 5 gives (2, 1) when the fighter's +53 is 2
 * or (1, 0) when it is 1; 4 and 3 give (3, 0); 1 gives (0, 0); else nothing. */
SFA_FUNC(0882C81C, set_56_154_by_159) {
    c->r[6] = (uint32_t)S8(c->r[5] + 159);
    c->r[7] = 5;
    int five = c->r[6] == 5;
    c->r[7] = 4;
    if (five) {
        c->r[6] = (uint32_t)S8(ARG(0) + 53);
        ARG(0) = 2;
        int other = c->r[6] != 2;
        c->r[7] = 1;
        if (!other) { *H(c->r[5] + 56) = 2; *B(c->r[5] + 154) = 1; return; }
        if (c->r[6] != 1) return;
        *H(c->r[5] + 56) = 1;
        *B(c->r[5] + 154) = 0;
        return;
    }
    int four = c->r[6] == 4;
    ARG(0) = 3;
    if (four) { *H(c->r[5] + 56) = 3; *B(c->r[5] + 154) = 0; return; }
    if (c->r[6] == 3) { *H(c->r[5] + 56) = 3; *B(c->r[5] + 154) = 0; return; }
    ARG(0) = 1;
    if (c->r[6] != 1) return;
    *H(c->r[5] + 56) = 0;
    *B(c->r[5] + 154) = 0;
}

/* (): the record at 0x08B01F60's +32 gets two new objects 0x08822EAC (0x80, 2) at +40 and (0x80, 3) at
 * +44; the second's +78 = 1 and +84 the half-word for the record's +1 at 0x08A11FC0 (s0, s1 kept,
 * 0x20 frame). */
SFA_FUNC(0883B510, spawn_two_80_into_1f60) {
    c->r[29] -= 0x20;
    c->r[6] = 0x08B00000u;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = c->r[6] + 0x1F60;
    ARG(0) = 0x80;
    c->r[5] = 2;
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 32); c->r[31] = 0x0883B538u; f_08822EAC(c);
    *W(c->r[17] + 40) = c->r[2];
    ARG(0) = 0x80;
    c->r[5] = 3; c->r[31] = 0x0883B548u; f_08822EAC(c);
    ARG(0) = 1;
    *B(c->r[2] + 78) = 1;
    ARG(0) = (uint32_t)S8(c->r[16] + 1);
    c->r[5] = 0x08A11FC0u;
    ARG(0) = ARG(0) + ARG(0) + c->r[5];
    ARG(0) = *H(ARG(0));
    *H(c->r[2] + 84) = (uint16_t)ARG(0);
    *W(c->r[17] + 44) = c->r[2];
    tail_s0_s1(c);
}

/* (): copies 0x354 bytes from 0x09358528 (bit 0 of the byte at 0x08E75945 set) or 0x0935887C (clear)
 * into slot +144 (of the byte at 0x08E75910) of the 0x354-byte records at 0x09519588. */
SFA_FUNC(0883E1EC, copy_354_into_slot) {
    c->r[5] = 0x08E75910u;
    ARG(0) = (uint32_t)S8(c->r[5] + 53);
    c->r[6] = 0x09360000u;
    c->r[7] = ARG(0) & 1;
    ARG(0) = c->r[6] - 0x7BF0;
    ARG(0) += c->r[7] != 0 ? 0x118 : 0x46C;
    c->r[5] = (uint32_t)S8(c->r[5] + 144);
    c->r[6] = 0x354;
    { int64_t m = (int64_t)(int32_t)c->r[5] * (int32_t)c->r[6]; c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32); }
    c->r[6] = 0x09519588u;
    c->r[5] = 0;
    c->r[7] = c->lo;
    c->r[6] = c->r[7] + c->r[6];
    do {
        c->r[7] = *B(ARG(0));
        c->r[5] += 1;
        *B(c->r[6]) = (uint8_t)c->r[7];
        ARG(0) += 1;
        c->r[7] = c->r[5] < 0x354u;
        c->r[6] += 1;
    } while (c->r[7] != 0);
}

/* (obj): step (+4) one up and its picture set: +38, +15, +14, +11, +9 cleared, +24 = 7, at (0xC0,
 * 0x30), +84 = 0x11, +12 = 0xFF, +13 = 6, +148 = 3, +86 = 0x1D, +72 = 1. */
SFA_FUNC(0883FDDC, set_picture_11_at_c0_30) {
    c->r[5] = *B(ARG(0) + 4);
    *H(ARG(0) + 38) = 0;
    c->r[5] += 1;
    *B(ARG(0) + 4) = (uint8_t)c->r[5];
    *B(ARG(0) + 15) = 0;
    *B(ARG(0) + 14) = 0;
    c->r[5] = 7;
    *B(ARG(0) + 11) = 0;
    *H(ARG(0) + 24) = 7;
    c->r[5] = 0xC0;
    *B(ARG(0) + 9) = 0;
    c->r[6] = 0x30;
    *H(ARG(0) + 18) = 0xC0;
    c->r[5] = 0x11;
    *H(ARG(0) + 22) = 0x30;
    c->r[6] = 0xFFFFFFFFu;
    *H(ARG(0) + 84) = 0x11;
    c->r[5] = 6;
    *B(ARG(0) + 12) = 0xFF;
    c->r[6] = 3;
    *B(ARG(0) + 13) = 6;
    c->r[5] = 0x1D;
    *W(ARG(0) + 148) = 3;
    c->r[6] = 1;
    *H(ARG(0) + 86) = 0x1D;
    *B(ARG(0) + 72) = 1;
}

/* (obj): its colour (+161..+163) 0x80 while the bytes at 0x08E75986 and 0x0951CE41 are both set, else
 * 0xFF; then 0x08821424 (0x20 frame). */
SFA_FUNC(08841CE8, colour_by_5986_ce41) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(0x08E75910u + 118);
    *W(c->r[29] + 16) = c->r[31];
    int set = c->r[5] != 0;
    c->r[5] = 0x09520000u;
    if (set) {
        c->r[5] -= 0x31D8;
        c->r[5] = (uint32_t)S8(c->r[5] + 25);
        set = c->r[5] != 0;
        c->r[5] = 0x80;
    }
    if (!set) c->r[5] = 0xFF;
    *B(ARG(0) + 163) = (uint8_t)c->r[5];
    *B(ARG(0) + 162) = (uint8_t)c->r[5];
    *B(ARG(0) + 161) = (uint8_t)c->r[5];
    c->r[31] = 0x08841D50u; f_08821424(c);
    frame_out(c);
}

/* (fighter): 0x08862004; when it says so and the fighter is falling (+100 below zero), it lands (y +20
 * its floor +132; +73, +235, +768, +773, +282 cleared), 0x0886163C (fighter, 0x11) and +6 one up;
 * otherwise 0x08861848 (0x20 frame). */
SFA_FUNC(08861284, f2004_land_163c_11_up_6) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08861298u; f_08862004(c);
    if (c->r[2] != 0) {
        ARG(0) = *W(c->r[16] + 100);
        if ((int32_t)ARG(0) < 0) {
            ARG(0) = (uint32_t)S16(c->r[16] + 132);
            *B(c->r[16] + 73) = 0;
            ARG(0) <<= 16;
            *W(c->r[16] + 20) = ARG(0);
            *B(c->r[16] + 235) = 0;
            *B(c->r[16] + 768) = 0;
            *B(c->r[16] + 773) = 0;
            *B(c->r[16] + 282) = 0;
            ARG(0) = c->r[16]; c->r[5] = 0x11; c->r[31] = 0x088612D8u; f_0886163C(c);
            ARG(0) = *B(c->r[16] + 6) + 1u;
            *B(c->r[16] + 6) = (uint8_t)ARG(0);
            frame_s0_out(c);
            return;
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x088612F0u; f_08861848(c);
    frame_s0_out(c);
}

void f_08868214(Cpu *c); void f_08868208(Cpu *c); void f_088681F8(Cpu *c); void f_0880AEA8(Cpu *c);
void f_0887A10C(Cpu *c); void f_08879C8C(Cpu *c); void f_0887B6B8(Cpu *c); void f_0887B7CC(Cpu *c);
void f_0887B1A8(Cpu *c);

/* (fighter, rec, keys): the rec's count at +4 one down; at zero 0x088681F8 (rec); else, by the
 * fighter's directions (+760 & 0xF): none, 0x08868208 (rec); some of the keys, 0x08868214 (rec);
 * others, 0x088681F8 (rec) (0x20 frame). */
SFA_FUNC(08869950, count_4_by_dirs_760) {
    c->r[29] -= 0x20;
    c->r[7] = *B(c->r[5] + 4) - 1u;
    *B(c->r[5] + 4) = (uint8_t)c->r[7];
    c->r[7] &= 0xFF;
    *W(c->r[29] + 16) = c->r[31];
    c->r[6] &= 0xFFFF;
    if (c->r[7] == 0) { ARG(0) = c->r[5]; c->r[31] = 0x088699B8u; f_088681F8(c); frame_out(c); return; }
    ARG(0) = *H(ARG(0) + 760) & 0xF;
    int none = ARG(0) == 0;
    ARG(0) &= c->r[6];
    if (none) { ARG(0) = c->r[5]; c->r[31] = 0x088699A4u; f_08868208(c); }
    else if (ARG(0) == 0) { ARG(0) = c->r[5]; c->r[31] = 0x088699CCu; f_088681F8(c); }
    else { ARG(0) = c->r[5]; c->r[31] = 0x08869990u; f_08868214(c); }
    frame_out(c);
}

/* (fighter, k): unless its +657 is already k, 0x0880AEA8 (0, the picture at its +416's +132 +
 * ((k - 0x24 + 6 * +376 + 1) << 5), 0, its +13, 2) (0x30 frame). */
SFA_FUNC(0886FBC8, picture_for_k_aea8) {
    c->r[29] -= 0x30;
    c->r[6] = *W(ARG(0) + 416);
    c->r[7] = *W(c->r[6] + 132);
    c->r[5] <<= 24;
    c->r[8] = (uint32_t)S8(ARG(0) + 657);
    c->r[6] = (uint32_t)((int32_t)c->r[5] >> 24);
    *W(c->r[29] + 32) = c->r[31];
    int same = c->r[8] == c->r[6];
    c->r[5] = c->r[7];
    if (!same) {
        c->r[7] = (uint32_t)S8(ARG(0) + 376);
        c->r[6] -= 0x24;
        c->r[8] = c->r[7] + c->r[7];
        c->r[7] += c->r[8];
        c->r[6] &= 0xFFFF;
        c->r[7] += c->r[7];
        c->r[6] = c->r[7] + c->r[6] + 1;
        c->r[6] &= 0xFFFF;
        c->r[6] <<= 5;
        c->r[7] = *B(ARG(0) + 13);
        c->r[5] += c->r[6];
        ARG(0) = 0;
        c->r[6] = 0;
        c->r[8] = 2; c->r[31] = 0x0886FC2Cu; f_0880AEA8(c);
    }
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

/* (fighter, list): +490 and +506 from the list's first two half-words; when +490 is below its +508, +482
 * cleared, +483 = 11 and steps 1, 0, 0, 0; else 0x0887A10C (fighter, the list past them) (0x20
 * frame). */
SFA_FUNC(08877C8C, take_490_506_or_a10c) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S16(c->r[5]);
    c->r[5] += 2;
    *H(ARG(0) + 490) = (uint16_t)c->r[6];
    c->r[7] = (uint32_t)S16(c->r[5]);
    c->r[8] = (uint32_t)S16(ARG(0) + 508);
    c->r[6] = (uint32_t)(int32_t)(int16_t)(c->r[6] - c->r[8]);
    c->r[2] = c->r[5] + 2;
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 506) = (uint16_t)c->r[7];
    if ((int32_t)c->r[6] < 0) {
        c->r[5] = 0xB;
        *B(ARG(0) + 482) = 0;
        c->r[6] = 1;
        *B(ARG(0) + 483) = 0xB;
        *B(ARG(0) + 4) = 1;
        *B(ARG(0) + 7) = 0;
        *B(ARG(0) + 6) = 0;
        *B(ARG(0) + 5) = 0;
        frame_out(c);
        return;
    }
    c->r[5] = c->r[2]; c->r[31] = 0x08877CC8u; f_0887A10C(c);
    frame_out(c);
}

/* (fighter, x): 0x0887A10C (fighter, x) when its owner (+92) is in the air (+73 is 1) and rising (+100
 * no less than zero); else 0x08879C8C (fighter, x) (0x20 frame). */
SFA_FUNC(08879328, by_owner_rising_a10c_or_9c8c) {
    c->r[29] -= 0x20;
    c->r[6] = *W(ARG(0) + 92);
    c->r[7] = c->r[5];
    c->r[8] = (uint32_t)S8(c->r[6] + 73);
    c->r[5] = ARG(0);
    c->r[9] = 1;
    *W(c->r[29] + 16) = c->r[31];
    ARG(0) = c->r[7];
    uint32_t back = 0x08879384u;
    if (c->r[8] == 1) {
        c->r[6] = *W(c->r[6] + 100);
        int rising = (int32_t)c->r[6] >= 0;
        c->r[6] = ARG(0);
        if (rising) {
            ARG(0) = c->r[5]; c->r[5] = c->r[6]; c->r[31] = 0x0887939Cu; f_0887A10C(c);
            frame_out(c);
            return;
        }
        back = 0x08879368u;
    }
    c->r[6] = ARG(0);
    ARG(0) = c->r[5]; c->r[5] = c->r[6]; c->r[31] = back; f_08879C8C(c);
    frame_out(c);
}

/* (fighter): 0x0887B7CC when 0x0887B6B8 says so; else 0x0887B1A8 unless its owner (+92) is in the air
 * (+73 is 1), or once the owner is falling (+100 below zero) and its y (+22) is no more than this
 * fighter's +490 above the owner's floor (+132) (0x20 frame). */
SFA_FUNC(0887A5F0, b6b8_b7cc_or_b1a8_by_owner) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0887A604u; f_0887B6B8(c);
    if (c->r[2] != 0) { ARG(0) = c->r[16]; c->r[31] = 0x0887A614u; f_0887B7CC(c); frame_s0_out(c); return; }
    ARG(0) = *W(c->r[16] + 92);
    c->r[5] = 1;
    c->r[6] = (uint32_t)S8(ARG(0) + 73);
    if (c->r[6] != 1) { ARG(0) = c->r[16]; c->r[31] = 0x0887A634u; f_0887B1A8(c); frame_s0_out(c); return; }
    c->r[5] = (uint32_t)S16(c->r[16] + 490);
    c->r[6] = (uint32_t)S16(ARG(0) + 132);
    c->r[7] = (uint32_t)S16(ARG(0) + 22);
    c->r[5] += c->r[6];
    c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[7];
    if (c->r[5] == 0) {
        ARG(0) = *W(ARG(0) + 100);
        if ((int32_t)ARG(0) < 0) { ARG(0) = c->r[16]; c->r[31] = 0x0887A668u; f_0887B1A8(c); }
    }
    frame_s0_out(c);
}

/* (fighter): 0x0887B7CC when 0x0887B6B8 says so; else its count at +506 one down, and 0x0887B1A8 once
 * it was or becomes zero, or once its +490 is no less than its +508 (0x20 frame). */
SFA_FUNC(0887A904, b6b8_b7cc_or_count_506) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0887A918u; f_0887B6B8(c);
    if (c->r[2] != 0) { ARG(0) = c->r[16]; c->r[31] = 0x0887A928u; f_0887B7CC(c); frame_s0_out(c); return; }
    ARG(0) = (uint32_t)S16(c->r[16] + 506);
    int run = ARG(0) != 0;
    ARG(0) -= 1;
    if (!run) { ARG(0) = c->r[16]; c->r[31] = 0x0887A940u; f_0887B1A8(c); frame_s0_out(c); return; }
    *H(c->r[16] + 506) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)S16(c->r[16] + 506);
    if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = 0x0887A960u; f_0887B1A8(c); frame_s0_out(c); return; }
    ARG(0) = (uint32_t)S16(c->r[16] + 490);
    c->r[5] = (uint32_t)S16(c->r[16] + 508);
    ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = 0x0887A980u; f_0887B1A8(c); }
    frame_s0_out(c);
}

void f_0887DCCC(Cpu *c); void f_0881304C(Cpu *c); void f_088B53F4(Cpu *c); void f_088B544C(Cpu *c);
void f_088BAC18(Cpu *c); void f_08821F58(Cpu *c); void f_0880ABD4(Cpu *c); void f_08821330(Cpu *c);

/* (fighter): 0x0887B7CC when 0x0887B6B8 says so; else its count at +506 one down, and 0x0887B1A8 once
 * it was or becomes zero, or while its +490 is below its +508 (0x20 frame). */
SFA_FUNC(0887A990, b6b8_b7cc_or_count_506_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0887A9A4u; f_0887B6B8(c);
    if (c->r[2] != 0) { ARG(0) = c->r[16]; c->r[31] = 0x0887A9B4u; f_0887B7CC(c); frame_s0_out(c); return; }
    ARG(0) = (uint32_t)S16(c->r[16] + 506);
    int run = ARG(0) != 0;
    ARG(0) -= 1;
    if (!run) { ARG(0) = c->r[16]; c->r[31] = 0x0887A9CCu; f_0887B1A8(c); frame_s0_out(c); return; }
    *H(c->r[16] + 506) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)S16(c->r[16] + 506);
    if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = 0x0887A9ECu; f_0887B1A8(c); frame_s0_out(c); return; }
    ARG(0) = (uint32_t)S16(c->r[16] + 490);
    c->r[5] = (uint32_t)S16(c->r[16] + 508);
    ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (ARG(0) != 0) { ARG(0) = c->r[16]; c->r[31] = 0x0887AA0Cu; f_0887B1A8(c); }
    frame_s0_out(c);
}

/* (obj): 0x088219B0; then 0x0887DCCC when bit 7 of its +75 is set; else x (+18) 0xC0 past what
 * 0x08821330 answers when its +76 is set, x (+16) from +96 (and +77 cleared) when its +77 is set, and
 * 0x08821424 (0x20 frame). */
SFA_FUNC(0887DB60, f19b0_by_75_76_77_1424) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0887DB74u; f_088219B0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) { ARG(0) = c->r[16]; c->r[31] = 0x0887DB88u; f_0887DCCC(c); frame_s0_out(c); return; }
    ARG(0) = (uint32_t)S8(c->r[16] + 76);
    if (ARG(0) != 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x0887DBA0u; f_08821330(c);
        ARG(0) = (uint32_t)S16(c->r[2] + 18) + 0xC0;
        *H(c->r[16] + 18) = (uint16_t)ARG(0);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = *W(c->r[16] + 96);
        *B(c->r[16] + 77) = 0;
        *W(c->r[16] + 16) = ARG(0);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0887DBCCu; f_08821424(c);
    frame_s0_out(c);
}

/* The end of a routine with s0, s1 kept in a 0x30 frame: 0x0881304C (0x092E3EA0, 0x092E4338,
 * 0x092E47D0), 0x0880AEA8 (1, the word at 0x08A057B8, 0, 0x38, 6), the half-word at 0x08E75C50 from
 * the one at 0x092E89F8, then s0's +18 = 60 and +157 = -1. */
SFA_FUNC(08896748, tail_304c_aea8_set_5c50) {
    ARG(0) = 0x092E3EA0u;
    c->r[5] = 0x092E4338u;
    c->r[6] = 0x092E47D0u; c->r[31] = 0x08896764u; f_0881304C(c);
    ARG(0) = 0x08A0577Cu;
    c->r[5] = *W(ARG(0) + 60);
    ARG(0) = 1;
    c->r[6] = 0;
    c->r[7] = 0x38;
    c->r[8] = 6; c->r[31] = 0x08896784u; f_0880AEA8(c);
    ARG(0) = *H(0x092E89F8u);
    c->r[5] = 0x08E70000u;
    *H(0x08E75C50u) = (uint16_t)ARG(0);
    ARG(0) = 0x3C;
    c->r[5] = 0xFFFFFFFFu;
    *H(c->r[16] + 18) = 0x3C;
    *B(c->r[16] + 157) = 0xFF;
    c->r[16] = *W(c->r[29] + 32);
    c->r[17] = *W(c->r[29] + 36);
    c->r[31] = *W(c->r[29] + 40);
    c->r[29] += 0x30;
}

/* (obj): step (+4) one up and its picture set (+148 cleared, +86 = 10, +9 = 3, +38 and +11..+15
 * cleared, +24 = 7), then 0x088B53F4 and 0x088B544C (0x20 frame). */
SFA_FUNC(088B46D4, set_picture_a_53f4_544c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 4) + 1u;
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    ARG(0) = 0xA;
    *W(c->r[16] + 148) = 0;
    c->r[6] = 3;
    *H(c->r[16] + 86) = 0xA;
    c->r[5] = 0;
    *B(c->r[16] + 9) = 3;
    *H(c->r[16] + 38) = 0;
    for (int k = 15; k >= 12; k--) *B(c->r[16] + k) = 0;
    ARG(0) = 7;
    *B(c->r[16] + 11) = 0;
    *H(c->r[16] + 24) = 7;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x088B4730u; f_088B53F4(c);
    ARG(0) = c->r[16]; c->r[31] = 0x088B4738u; f_088B544C(c);
    frame_s0_out(c);
}

/* (obj): 0x088BAC18; +6 the half-word for its record's (+124) +13 at 0x08A3CAD4; then, unless the
 * half-word at 0x08E75916 is 3, +136 = 0xFF when the record's +12 is set (s0, s1 kept, 0x20 frame). */
SFA_FUNC(088CFA24, ac18_6_by_record_13) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 124); c->r[31] = 0x088CFA40u; f_088BAC18(c);
    ARG(0) = (uint32_t)S8(c->r[17] + 13);
    c->r[5] = 0x08A3CAD4u;
    ARG(0) = ARG(0) + ARG(0) + c->r[5];
    ARG(0) = *H(ARG(0));
    c->r[5] = 0x08E70000u;
    *H(c->r[16] + 6) = (uint16_t)ARG(0);
    ARG(0) = c->r[5] + 0x5910;
    ARG(0) = *H(ARG(0) + 6);
    c->r[5] = 3;
    if (ARG(0) != 3) {
        ARG(0) = (uint32_t)S8(c->r[17] + 12);
        int clear = ARG(0) == 0;
        ARG(0) = 0xFF;
        if (!clear) *B(c->r[16] + 136) = 0xFF;
    }
    tail_s0_s1(c);
}

/* (obj, rec): unless its +93 is set, 0x08821F58 and 0x0880ABD4, +2 = 3 and +4..+22 cleared (all but
 * +12, +14), and the rec's +55 and +56 cleared (s0, s1 kept, 0x10 frame). */
SFA_FUNC(088D1F28, unless_93_reset_and_rec) {
    c->r[29] -= 0x10;
    c->r[6] = (uint32_t)S8(ARG(0) + 93);
    *W(c->r[29] + 4) = c->r[17];
    c->r[17] = ARG(0);
    *W(c->r[29]) = c->r[16];
    *W(c->r[29] + 8) = c->r[31];
    c->r[16] = c->r[5];
    if (c->r[6] == 0) {
        c->r[31] = 0x088D1F50u; f_08821F58(c);
        c->r[31] = 0x088D1F58u; f_0880ABD4(c);
        ARG(0) = 3;
        *H(c->r[17] + 2) = 3;
        static const uint8_t offs[8] = { 22, 20, 18, 16, 10, 8, 6, 4 };
        for (int k = 0; k < 8; k++) *H(c->r[17] + offs[k]) = 0;
        *B(c->r[16] + 55) = 0;
        *H(c->r[16] + 56) = 0;
    }
    c->r[16] = *W(c->r[29]);
    c->r[17] = *W(c->r[29] + 4);
    c->r[31] = *W(c->r[29] + 8);
    c->r[29] += 0x10;
}

void f_088DD124(Cpu *c); void f_0886175C(Cpu *c);

/* (k): v0 = the 24-byte entry at 0x095239BE for the larger (k set) or smaller of 0x088DD124's answer
 * and the word at 0x0952398C (s0, s1 kept, 0x10 frame). */
SFA_FUNC(088E516C, entry_by_dd124_or_398c) {
    c->r[29] -= 0x10;
    *W(c->r[29]) = c->r[16];
    *W(c->r[29] + 4) = c->r[17];
    c->r[17] = 0x09520000u;
    c->r[16] = ARG(0);
    *W(c->r[29] + 8) = c->r[31];
    c->r[17] += 0x3980; c->r[31] = 0x088E518Cu; f_088DD124(c);
    c->r[6] = c->r[2];
    ARG(0) = *W(c->r[17] + 12);
    c->r[5] = c->r[6];
    c->r[7] = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (c->r[7] != 0) { c->r[5] = ARG(0); ARG(0) = c->r[6]; }
    if (c->r[16] != 0) c->r[5] = ARG(0);
    ARG(0) = c->r[5] << 3;
    c->r[5] = ARG(0) + ARG(0);
    ARG(0) += c->r[5];
    c->r[2] = c->r[17] + ARG(0) + 0x3E;
    c->r[16] = *W(c->r[29]);
    c->r[17] = *W(c->r[29] + 4);
    c->r[31] = *W(c->r[29] + 8);
    c->r[29] += 0x10;
}

/* (fighter): the handler the table at 0x08A454E0 holds for its +7, called; then +821 cleared when it is
 * set, the fighter is falling (+100 below zero) and y (+22) is less than 32 above its floor (+132)
 * (0x20 frame). */
SFA_FUNC(088F3C3C, step_7_then_clear_821_near_floor) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = 0x08A454E0u;
    ARG(0) = (ARG(0) << 2) + c->r[5];
    c->r[5] = *W(ARG(0));
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x088F3C6Cu; rt_call_indirect(c, c->r[5]);
    ARG(0) = c->r[16] + 0x334;
    c->r[5] = (uint32_t)S8(ARG(0) + 1);
    if (c->r[5] != 0) {
        c->r[5] = *W(c->r[16] + 100);
        if ((int32_t)c->r[5] < 0) {
            c->r[5] = (uint32_t)S16(c->r[16] + 22);
            c->r[6] = (uint32_t)S16(c->r[16] + 132);
            c->r[5] = (int32_t)(c->r[5] - c->r[6]) < 32;
            if (c->r[5] != 0) *B(ARG(0) + 1) = 0;
        }
    }
    frame_s0_out(c);
}

/* (fighter): when its +77 is 1, +77 cleared and the byte at 0x092E124B = 0x18; its count at +82, when
 * set, one down, and at zero its side's bit (1 << +337) set in the byte at 0x092E1233; then 0x08861848
 * (0x20 frame). */
SFA_FUNC(088FBC5C, by_77_1_count_82_mark_side) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S8(ARG(0) + 77);
    c->r[5] = 1;
    *W(c->r[29] + 16) = c->r[31];
    int other = c->r[6] != 1;
    c->r[7] = 0x092E0000u;
    if (!other) {
        *B(ARG(0) + 77) = 0;
        c->r[6] = 0x18;
        c->r[7] += 0x1228;
        *B(c->r[7] + 35) = 0x18;
    }
    c->r[6] = (uint32_t)S16(ARG(0) + 82);
    int none = c->r[6] == 0;
    c->r[6] -= 1;
    if (!none) {
        c->r[7] = c->r[6] << 16;
        *H(ARG(0) + 82) = (uint16_t)c->r[6];
        c->r[6] = (uint32_t)((int32_t)c->r[7] >> 16);
        int run = c->r[6] != 0;
        c->r[7] = 0x092E0000u;
        if (!run) {
            c->r[6] = (uint32_t)S8(ARG(0) + 337);
            c->r[7] += 0x1228;
            c->r[8] = (uint32_t)S8(c->r[7] + 11);
            c->r[5] <<= (c->r[6] & 31);
            c->r[5] = c->r[8] | c->r[5];
            *B(c->r[7] + 11) = (uint8_t)c->r[5];
        }
    }
    c->r[31] = 0x088FBCC4u; f_08861848(c);
    frame_out(c);
}

/* (fighter): +820 the high byte of +822, 0x088616EC (fighter, 0x1D + +78), +28 by ten times +821, then
 * 0x0886175C (s0, s1 kept, 0x20 frame). Two copies. */
static void set_820_16ec_skip_28_at(Cpu *c, uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = c->r[16] + 0x334;
    ARG(0) = (uint32_t)S16(c->r[17] + 2) & 0xFF00;
    ARG(0) = (uint32_t)((int32_t)ARG(0) >> 8);
    *B(c->r[17]) = (uint8_t)ARG(0);
    c->r[5] = (uint32_t)S8(c->r[16] + 78);
    ARG(0) = c->r[16];
    c->r[5] += 0x1D;
    *W(c->r[29] + 24) = c->r[31];
    c->r[5] &= 0xFFFF; c->r[31] = b1; f_088616EC(c);
    ARG(0) = *B(c->r[17] + 1);
    c->r[6] = ARG(0) << 3;
    c->r[5] = *W(c->r[16] + 28);
    c->r[6] = ARG(0) + c->r[6];
    ARG(0) += c->r[6];
    ARG(0) = c->r[5] + ARG(0);
    *W(c->r[16] + 28) = ARG(0);
    ARG(0) = c->r[16]; c->r[31] = b2; f_0886175C(c);
    tail_s0_s1(c);
}

/* (fighter): 0x0886469C when bit 7 of its +75 is set; else, unless its +77 is set, x (+16) by +96 its
 * way (+11) and +96 by +104 (both cleared once it is no longer above zero); then 0x08861848 (0x20
 * frame). */
SFA_FUNC(08905CD8, by_75_469c_or_slow_slide) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)c->r[5] < 0) { c->r[31] = 0x08905CF4u; f_0886469C(c); frame_out(c); return; }
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    if (c->r[5] == 0) {
        c->r[6] = *W(ARG(0) + 96);
        c->r[7] = *B(ARG(0) + 11);
        c->r[5] = c->r[6];
        if (c->r[7] == 0) c->r[5] = 0 - c->r[6];
        c->r[7] = *W(ARG(0) + 16);
        c->r[8] = *W(ARG(0) + 104);
        c->r[5] = c->r[7] + c->r[5];
        *W(ARG(0) + 16) = c->r[5];
        c->r[5] = c->r[6] + c->r[8];
        *W(ARG(0) + 96) = c->r[5];
        if ((int32_t)c->r[5] <= 0) {
            *W(ARG(0) + 104) = 0;
            *W(ARG(0) + 96) = 0;
        }
    }
    c->r[31] = 0x08905D48u; f_08861848(c);
    frame_out(c);
}

/* (fighter): +108 less 0x2000, 0x08862004; once y (+22) is not past its floor (+132), it lands there
 * (+20, +73 cleared), +7 one up and 0x0887C614; then 0x08861848 unless bit 7 of its +77 is set (0x20
 * frame). */
SFA_FUNC(089060CC, fall_2004_land_c614_by_77) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *W(c->r[16] + 108);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] -= 0x2000;
    *W(c->r[16] + 108) = c->r[5]; c->r[31] = 0x089060ECu; f_08862004(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (c->r[5] == 0) {
        c->r[5] = *B(c->r[16] + 7);
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        ARG(0) = c->r[5] + 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *H(c->r[16] + 20) = 0;
        *B(c->r[16] + 73) = 0;
        ARG(0) = c->r[16]; c->r[31] = 0x08906120u; f_0887C614(c);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if ((int32_t)ARG(0) >= 0) { ARG(0) = c->r[16]; c->r[31] = 0x08906134u; f_08861848(c); }
    frame_s0_out(c);
}

void f_08908BD8(Cpu *c); void f_08908C04(Cpu *c); void f_0887FD2C(Cpu *c);

/* (fighter): 0x08908BD8; once y (+22) is not past its floor (+132), it lands there (+20, +73 cleared),
 * +7 one up and 0x0887C614; then 0x08861848 unless its +77 is 2 (0x20 frame). Two copies. */
static void bd8_land_c614_unless_77_2_at(Cpu *c, uint32_t b1, uint32_t b2, uint32_t b3) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = b1; f_08908BD8(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (c->r[5] == 0) {
        c->r[5] = *B(c->r[16] + 7);
        c->r[6] = 0;
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        *B(c->r[16] + 73) = 0;
        ARG(0) = 0;
        *H(c->r[16] + 20) = 0;
        ARG(0) = c->r[16]; c->r[31] = b2; f_0887C614(c);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    c->r[5] = 2;
    if (ARG(0) != 2) { ARG(0) = c->r[16]; c->r[31] = b3; f_08861848(c); }
    frame_s0_out(c);
}
SFA_FUNC(08907FF8, bd8_land_c614_unless_77_2) { bd8_land_c614_unless_77_2_at(c, 0x0890800Cu, 0x08908048u, 0x08908060u); }
SFA_FUNC(089086D8, bd8_land_c614_unless_77_2_b) { bd8_land_c614_unless_77_2_at(c, 0x089086ECu, 0x08908728u, 0x08908740u); }

/* (fighter): 0x08908C04; when it answers below zero and y (+22) is not past its floor (+132), it lands
 * there (+20, +73 cleared), +7 one up and 0x0887C614; then 0x08861848 unless its +77 is set (0x20
 * frame). */
SFA_FUNC(089089CC, c04_land_c614_unless_77) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089089E0u; f_08908C04(c);
    if ((int32_t)c->r[2] < 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
        if (c->r[5] == 0) {
            c->r[5] = *B(c->r[16] + 7);
            c->r[6] = 0;
            c->r[5] += 1;
            *B(c->r[16] + 7) = (uint8_t)c->r[5];
            *H(c->r[16] + 22) = (uint16_t)ARG(0);
            *B(c->r[16] + 73) = 0;
            ARG(0) = 0;
            *H(c->r[16] + 20) = 0;
            ARG(0) = c->r[16]; c->r[31] = 0x08908A24u; f_0887C614(c);
        }
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = 0x08908A38u; f_08861848(c); }
    frame_s0_out(c);
}

/* (fighter): steps 1, 0, 7, 0, +236 = 8, facing (+11) from +697, +235 = 1, +127, +194, +696 cleared,
 * its owner's (+92) +127 = 0x1B, +573 = 0x1F, +777 = 1, then 0x088616EC (fighter, 0x1A) (0x20 frame).
 * Two copies. */
static void steps_1_0_7_0_owner_1b_at(Cpu *c, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[5] = 1;
    *B(ARG(0) + 4) = 1;
    c->r[5] = 7;
    *B(ARG(0) + 5) = 0;
    *B(ARG(0) + 6) = 7;
    *B(ARG(0) + 7) = 0;
    c->r[5] = 8;
    c->r[6] = (uint32_t)S8(ARG(0) + 697);
    *B(ARG(0) + 236) = 8;
    c->r[5] = 1;
    *B(ARG(0) + 11) = (uint8_t)c->r[6];
    *B(ARG(0) + 235) = 1;
    *B(ARG(0) + 127) = 0;
    *B(ARG(0) + 194) = 0;
    c->r[6] = *W(ARG(0) + 92);
    *B(ARG(0) + 696) = 0;
    c->r[7] = 0x1B;
    *B(c->r[6] + 127) = 0x1B;
    c->r[6] = 0x1F;
    *B(ARG(0) + 573) = 0x1F;
    *B(ARG(0) + 777) = 1;
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = 0x1A; c->r[31] = back; f_088616EC(c);
    frame_out(c);
}

/* (fighter): 0x08861848; when its +77 is set it steps 0x1B forward (x +18, -0x1C facing left); then,
 * when bit 7 of its +75 is set, +820 cleared and 0x0886469C (0x20 frame). */
SFA_FUNC(0890F668, f61848_step_by_77_469c_by_75) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0890F67Cu; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    c->r[5] = (uint32_t)S8(c->r[16] + 77);
    ARG(0) &= 0x80;
    uint32_t back = 0x0890F6A0u;
    if (c->r[5] != 0) {
        c->r[6] = *B(c->r[16] + 11);
        c->r[5] = 0xFFE4;
        if (c->r[6] != 0) c->r[5] = 0x1B;
        c->r[6] = (uint32_t)S16(c->r[16] + 18);
        c->r[5] = c->r[6] + c->r[5];
        *H(c->r[16] + 18) = (uint16_t)c->r[5];
        if (ARG(0) == 0) { frame_s0_out(c); return; }
        back = 0x0890F6D8u;
    } else {
        int none = ARG(0) == 0;
        ARG(0) = c->r[16] + 0x334;
        if (none) { frame_s0_out(c); return; }
    }
    ARG(0) = c->r[16] + 0x334;
    *B(ARG(0)) = 0;
    ARG(0) = c->r[16]; c->r[31] = back; f_0886469C(c);
    frame_s0_out(c);
}

/* (fighter): when its +77 is set, +7 one up, +237 = 1 when +81 is set (else -1) and 0x0887FD2C
 * (fighter, 0, 0x5C); then 0x08861848 (0x20 frame). */
SFA_FUNC(08911928, if_77_up_fd2c_5c) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) { ARG(0) = c->r[16]; c->r[31] = 0x08911948u; f_08861848(c); frame_s0_out(c); return; }
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = (uint32_t)S8(c->r[16] + 81);
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = c->r[5] != 0 ? 1 : 0xFFFFFFFFu;
    *B(c->r[16] + 237) = (uint8_t)ARG(0);
    ARG(0) = c->r[16];
    c->r[5] = 0;
    c->r[6] = 0x5C; c->r[31] = 0x08911988u; f_0887FD2C(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08911990u; f_08861848(c);
    frame_s0_out(c);
}

void f_08913018(Cpu *c); void f_0887C408(Cpu *c); void f_0886B144(Cpu *c);

/* (fighter): 0x08913018; once y (+22) is below its floor (+132), +7 one up, it lands (y +20 the floor,
 * +73 cleared), 0x0887C614 and 0x088616EC (fighter, 0x37 + +194); else 0x08861848 (0x20 frame). */
SFA_FUNC(08911B64, f3018_land_c614_16ec_37) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08911B78u; f_08913018(c);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (int32_t)c->r[5] < (int32_t)ARG(0);
    if (c->r[5] == 0) { ARG(0) = c->r[16]; c->r[31] = 0x08911BD0u; f_08861848(c); frame_s0_out(c); return; }
    c->r[5] = *B(c->r[16] + 7);
    ARG(0) <<= 16;
    c->r[5] += 1;
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    *W(c->r[16] + 20) = ARG(0);
    *B(c->r[16] + 73) = 0;
    ARG(0) = c->r[16]; c->r[31] = 0x08911BACu; f_0887C614(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16];
    c->r[5] = (c->r[5] + 0x37) & 0xFFFF; c->r[31] = 0x08911BC0u; f_088616EC(c);
    frame_s0_out(c);
}

/* (fighter): the handler for its +7 called, from the table at 0x08A644EC (then 0x0886DDCC) when its
 * +192 is 2, else from the one at 0x08A644D0 (then 0x0886DEC8) (0x20 frame). */
SFA_FUNC(0891BA1C, step_7_by_192_c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = (uint32_t)S8(c->r[16] + 192);
    ARG(0) = *B(c->r[16] + 7);
    c->r[6] = 2;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) <<= 2;
    if (c->r[5] == 2) {
        c->r[5] = 0x08A644ECu;
        ARG(0) += c->r[5];
        c->r[5] = *W(ARG(0));
        ARG(0) = c->r[16]; c->r[31] = 0x0891BA80u; rt_call_indirect(c, c->r[5]);
        ARG(0) = c->r[16]; c->r[31] = 0x0891BA88u; f_0886DDCC(c);
    } else {
        c->r[5] = 0x08A644D0u;
        ARG(0) += c->r[5];
        c->r[5] = *W(ARG(0));
        ARG(0) = c->r[16]; c->r[31] = 0x0891BA58u; rt_call_indirect(c, c->r[5]);
        ARG(0) = c->r[16]; c->r[31] = 0x0891BA60u; f_0886DEC8(c);
    }
    frame_s0_out(c);
}

/* (fighter): when bit 7 of its +75 is set, +7 one up, in the air (+73 = 1), its speeds set (+96
 * -0x28000 when its +11 is set, else 0x28000; +100 0x80000; +108 -0x8000) and 0x0886163C (fighter,
 * 0x14); else 0x08861848 (0x20 frame). */
SFA_FUNC(08924D00, by_75_leap_163c_14) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)c->r[5] >= 0) { c->r[31] = 0x08924D1Cu; f_08861848(c); frame_out(c); return; }
    c->r[5] = *B(ARG(0) + 7);
    c->r[6] = *B(ARG(0) + 11);
    c->r[5] += 1;
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    c->r[5] = c->r[6] != 0 ? 0xFFFD8000u : 0x28000u;
    *W(ARG(0) + 96) = c->r[5];
    c->r[5] = 0x80000;
    c->r[6] = 0xFFFF8000u;
    *W(ARG(0) + 100) = 0x80000;
    c->r[5] = 1;
    *W(ARG(0) + 108) = 0xFFFF8000u;
    *B(ARG(0) + 73) = 1;
    c->r[5] = 0x14; c->r[31] = 0x08924D6Cu; f_0886163C(c);
    frame_out(c);
}

/* (obj): at its owner's (+88) place moved by the pair of half-words at 0x08A6A620 for the owner's
 * record's (+296) +8 (x the other way when the owner faces right). */
SFA_FUNC(08928EEC, at_owner_by_record_8) {
    c->r[8] = *W(ARG(0) + 88);
    c->r[5] = *W(c->r[8] + 296);
    c->r[5] = *B(c->r[5] + 8);
    c->r[9] = *B(c->r[8] + 11);
    c->r[5] = (uint32_t)(int32_t)(int16_t)(c->r[5] << 1);
    c->r[6] = c->r[5] + c->r[5];
    c->r[5] = 0x08A6A620u;
    c->r[7] = (uint32_t)S16(c->r[8] + 18);
    c->r[6] += c->r[5];
    c->r[5] = (uint32_t)S16(c->r[6]);
    c->r[5] = c->r[9] != 0 ? c->r[7] - c->r[5] : c->r[7] + c->r[5];
    *H(ARG(0) + 18) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)S16(c->r[8] + 22);
    c->r[6] = (uint32_t)S16(c->r[6] + 2);
    c->r[5] += c->r[6];
    *H(ARG(0) + 22) = (uint16_t)c->r[5];
}

/* (fighter): 0x08861848; then when its +77 is set, +7 one up, +100 and +96 cleared, +108 = -0x6000,
 * 0x0886B144 (fighter, 1) and, when its owner's (+92) +698 is set, the owner's +538 cleared and
 * 0x0887C408 (fighter, its +337, 0x211) (0x20 frame). */
SFA_FUNC(089325A8, f61848_if_77_drop_b144_c408) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089325BCu; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7);
        *W(c->r[16] + 100) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = 0xFFFFA000u;
        *W(c->r[16] + 96) = 0;
        *W(c->r[16] + 108) = 0xFFFFA000u;
        ARG(0) = c->r[16]; c->r[5] = 1; c->r[31] = 0x089325F0u; f_0886B144(c);
        ARG(0) = *W(c->r[16] + 92);
        c->r[5] = (uint32_t)S8(ARG(0) + 698);
        if (c->r[5] != 0) {
            *B(ARG(0) + 538) = 0;
            c->r[5] = (uint32_t)S8(c->r[16] + 337);
            ARG(0) = c->r[16];
            c->r[6] = 0x211; c->r[31] = 0x08932614u; f_0887C408(c);
        }
    }
    frame_s0_out(c);
}

/* (fighter): 0x08862004; once it is falling (+100 below zero), +262 cleared and steps 1, 0, 3, 1 when
 * its +386 is set, else +7 one up and 0x08861848; while rising, 0x08861848 (0x20 frame). */
SFA_FUNC(08938F88, f2004_falling_by_386) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08938F9Cu; f_08862004(c);
    ARG(0) = *W(c->r[16] + 100);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 386);
        *B(c->r[16] + 262) = 0;
        if (ARG(0) != 0) {
            ARG(0) = 1;
            *B(c->r[16] + 4) = 1;
            c->r[5] = 3;
            *B(c->r[16] + 5) = 0;
            *B(c->r[16] + 6) = 3;
            *B(c->r[16] + 7) = 1;
            frame_s0_out(c);
            return;
        }
        ARG(0) = *B(c->r[16] + 7) + 1u;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08938FC8u; f_08861848(c);
    frame_s0_out(c);
}

void f_088768F0(Cpu *c); void f_0893F1D0(Cpu *c);

/* (obj): y (+20) by +100, +100 by +108; once y (+22) is below 40, +5 one up, y set to 40 (+20 cleared),
 * +100 = 0x20000 and +108 = -0x4000; then 0x088768F0 (0x20 frame). */
SFA_FUNC(0893A2C0, rise_to_40_768f0) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 20);
    c->r[6] = *W(ARG(0) + 100);
    c->r[7] = *W(ARG(0) + 108);
    c->r[5] += c->r[6];
    *W(ARG(0) + 20) = c->r[5];
    c->r[5] = (uint32_t)S16(ARG(0) + 22) & 0xFFFF;
    c->r[6] += c->r[7];
    c->r[5] = (int32_t)c->r[5] < 40;
    *W(c->r[29] + 16) = c->r[31];
    *W(ARG(0) + 100) = c->r[6];
    if (c->r[5] != 0) {
        c->r[5] = *B(ARG(0) + 5) + 1u;
        c->r[6] = 0x28;
        *B(ARG(0) + 5) = (uint8_t)c->r[5];
        *H(ARG(0) + 22) = 0x28;
        *H(ARG(0) + 20) = 0;
        c->r[5] = 0x20000;
        c->r[6] = 0xFFFFC000u;
        *W(ARG(0) + 100) = 0x20000;
        *W(ARG(0) + 108) = 0xFFFFC000u;
    }
    c->r[31] = 0x0893A324u; f_088768F0(c);
    frame_out(c);
}

/* (fighter): +7 one up, +108 and +100 cleared, +96 the word for its +194 at 0x08A743BC its way (+11)
 * with +104 = 0x10000 against it, then 0x08861848 (0x20 frame). */
SFA_FUNC(0893C6D8, up_slide_by_194_brake) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 7);
    c->r[6] = (uint32_t)S8(ARG(0) + 194);
    c->r[5] += 1;
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    c->r[5] = c->r[6] << 2;
    *W(ARG(0) + 108) = 0;
    c->r[6] = 0x08A743BCu;
    *W(ARG(0) + 100) = 0;
    c->r[7] = *B(ARG(0) + 11);
    c->r[5] += c->r[6];
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = *W(c->r[5]);
    if (c->r[7] != 0) {
        *W(ARG(0) + 96) = c->r[5];
        c->r[5] = 0xFFFF0000u;
        *W(ARG(0) + 104) = 0xFFFF0000u;
    } else {
        c->r[5] = 0 - c->r[5];
        *W(ARG(0) + 96) = c->r[5];
        c->r[5] = 0x10000;
        *W(ARG(0) + 104) = 0x10000;
    }
    c->r[31] = 0x0893C73Cu; f_08861848(c);
    frame_out(c);
}

/* (fighter): v0 = 0 when it is in the air (+73) with bit 7 of its +386 set; else 1, with facing (+11)
 * and +78 from +697, +956 = 2 when its +497 is set (else 0) and one more when its +193 is set. */
SFA_FUNC(0893DBD4, face_697_set_956) {
    c->r[5] = (uint32_t)S8(ARG(0) + 73);
    if (c->r[5] != 0) {
        c->r[5] = (uint32_t)S8(ARG(0) + 386);
        if ((int32_t)c->r[5] < 0) { c->r[2] = 0; return; }
    }
    c->r[5] = (uint32_t)S8(ARG(0) + 697);
    c->r[6] = (uint32_t)S8(ARG(0) + 497);
    *B(ARG(0) + 11) = (uint8_t)c->r[5];
    c->r[7] = *B(ARG(0) + 11);
    c->r[5] = ARG(0) + 0x3B8;
    *B(ARG(0) + 78) = (uint8_t)c->r[7];
    if (c->r[6] != 0) { c->r[6] = 2; *B(c->r[5] + 4) = 2; }
    else *B(c->r[5] + 4) = 0;
    ARG(0) = (uint32_t)S8(ARG(0) + 193);
    if (ARG(0) != 0) {
        ARG(0) = (uint32_t)S8(c->r[5] + 4) + 1;
        *B(c->r[5] + 4) = (uint8_t)ARG(0);
    }
    c->r[2] = 1;
}

/* (fighter): 0x0893F1D0; once y (+22) is not past its floor (+132) (as half-words), it lands there (+20,
 * +73 cleared), +7 one up, 0x0887C614 and 0x0886163C (fighter, 0x11); else 0x08861848 (0x20 frame). */
SFA_FUNC(0893F508, f1d0_land_c614_163c_11) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0893F51Cu; f_0893F1D0(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    c->r[6] = ARG(0) & 0xFFFF;
    c->r[5] &= 0xFFFF;
    c->r[5] = (int32_t)c->r[6] < (int32_t)c->r[5];
    if (c->r[5] != 0) { ARG(0) = c->r[16]; c->r[31] = 0x0893F574u; f_08861848(c); frame_s0_out(c); return; }
    c->r[5] = *B(c->r[16] + 7);
    *B(c->r[16] + 73) = 0;
    c->r[5] += 1;
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    *H(c->r[16] + 20) = 0;
    ARG(0) = c->r[16]; c->r[31] = 0x0893F558u; f_0887C614(c);
    ARG(0) = c->r[16]; c->r[5] = 0x11; c->r[31] = 0x0893F564u; f_0886163C(c);
    frame_s0_out(c);
}

/* (fighter): x (+16) by +96; once it reaches the target x (+108) (from above when its +337 is set,
 * from below otherwise), it is set there, +6 = 3 and 0x0886163C (fighter, 0x23); else 0x08861848
 * (0x20 frame). */
SFA_FUNC(089477A8, slide_to_108_by_337_163c_23) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 16);
    c->r[7] = *W(ARG(0) + 96);
    c->r[6] = (uint32_t)S8(ARG(0) + 337);
    c->r[5] += c->r[7];
    *W(ARG(0) + 16) = c->r[5];
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = *W(ARG(0) + 108);
    int there;
    if (c->r[6] != 0) {
        c->r[7] = *W(ARG(0) + 16) - c->r[5];
        there = (int32_t)c->r[7] <= 0;
        if (there) c->r[6] = 3;
    } else {
        c->r[6] = *W(ARG(0) + 16) - c->r[5];
        there = (int32_t)c->r[6] >= 0;
        c->r[6] = 3;
    }
    if (!there) { c->r[31] = 0x089477FCu; f_08861848(c); frame_out(c); return; }
    *B(ARG(0) + 6) = 3;
    *W(ARG(0) + 16) = c->r[5];
    c->r[5] = 0x23; c->r[31] = 0x08947818u; f_0886163C(c);
    frame_out(c);
}

/* (fighter): 0x08861848; then when its +77 is set, +7 one up, facing (+11) from +697, +16 cleared,
 * +237 = 1 when +81 is set (else -1) and 0x0887FD2C (fighter, 12, 0x4D) (0x20 frame). */
SFA_FUNC(0894B35C, f61848_if_77_face_fd2c_4d) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0894B370u; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S8(c->r[16] + 697);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 11) = (uint8_t)c->r[5];
        ARG(0) = (uint32_t)S8(c->r[16] + 81);
        *H(c->r[16] + 16) = 0;
        ARG(0) = ARG(0) != 0 ? 1 : 0xFFFFFFFFu;
        *B(c->r[16] + 237) = (uint8_t)ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = 0xC;
        c->r[6] = 0x4D; c->r[31] = 0x0894B3C0u; f_0887FD2C(c);
    }
    frame_s0_out(c);
}

void f_08863114(Cpu *c); void f_0886D678(Cpu *c); void f_0886BF84(Cpu *c); void f_0886DB94(Cpu *c);
void f_0886DBE8(Cpu *c);

SFA_FUNC(08903360, set_820_16ec_skip_28) { set_820_16ec_skip_28_at(c, 0x0890339Cu, 0x089033C0u); }
SFA_FUNC(08950E50, set_820_16ec_skip_28_b) { set_820_16ec_skip_28_at(c, 0x08950E8Cu, 0x08950EB0u); }
SFA_FUNC(08909AF8, steps_1_0_7_0_owner_1b) { steps_1_0_7_0_owner_1b_at(c, 0x08909B5Cu); }
SFA_FUNC(08953738, steps_1_0_7_0_owner_1b_b) { steps_1_0_7_0_owner_1b_at(c, 0x0895379Cu); }

/* (fighter): unless its +77 is set, step 4, in the air (+73 = 1) and its speeds (+96, +104, +100, +108)
 * from the 16 bytes for its +194 at 0x08A7E908; then 0x08861848 (0x20 frame). */
SFA_FUNC(08951820, unless_77_jump_by_194_e908) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] == 0) {
        c->r[5] = (uint32_t)S8(ARG(0) + 194);
        c->r[6] = 4;
        *B(ARG(0) + 7) = 4;
        c->r[6] = 0x08A7E908u;
        c->r[7] = 1;
        c->r[5] <<= 4;
        *B(ARG(0) + 73) = 1;
        c->r[5] += c->r[6];
        c->r[6] = *W(c->r[5]);
        *W(ARG(0) + 96) = c->r[6];
        c->r[6] = *W(c->r[5] + 4);
        *W(ARG(0) + 104) = c->r[6];
        c->r[6] = *W(c->r[5] + 8);
        *W(ARG(0) + 100) = c->r[6];
        c->r[5] = *W(c->r[5] + 12);
        *W(ARG(0) + 108) = c->r[5];
    }
    c->r[31] = 0x08951884u; f_08861848(c);
    frame_out(c);
}

/* (fighter): at step 0, +7 one up, facing (+11) from +697, +235 = 1, 0x08863114, 0x0886CA2C (fighter,
 * +194) and 0x08861674 (fighter, 0xC + +194); at step 1, 0x0886D678 (0x20 frame). */
SFA_FUNC(0895303C, start_3114_ca2c_1674_or_d678) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[31];
    int later = c->r[5] != 0;
    ARG(0) = 1;
    if (later) {
        if (c->r[5] == 1) { ARG(0) = c->r[16]; c->r[31] = 0x089530ACu; f_0886D678(c); }
        frame_s0_out(c);
        return;
    }
    c->r[5] += 1;
    c->r[6] = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    *B(c->r[16] + 11) = (uint8_t)c->r[6];
    *B(c->r[16] + 235) = 1;
    ARG(0) = c->r[16]; c->r[31] = 0x08953074u; f_08863114(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; c->r[31] = 0x08953080u; f_0886CA2C(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16];
    c->r[5] = (c->r[5] + 0xC) & 0xFFFF; c->r[31] = 0x08953094u; f_08861674(c);
    frame_s0_out(c);
}

/* (fighter): v0 = whether 0x0886BF84 says so; when it does, steps 1, 0, 7, 0, +236 = n, +235 = 1,
 * facing (+11) from +697 and fn (s0, s1 kept, 0x20 frame). Two copies. */
static void if_bf84_steps_236_at(Cpu *c, uint32_t n, void (*fn)(Cpu *), uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = 0; c->r[31] = b1; f_0886BF84(c);
    int yes = c->r[2] != 0;
    ARG(0) = 1;
    if (yes) {
        *B(c->r[16] + 4) = 1;
        ARG(0) = 7;
        *B(c->r[16] + 5) = 0;
        *B(c->r[16] + 6) = 7;
        ARG(0) = n;
        *B(c->r[16] + 7) = 0;
        *B(c->r[16] + 236) = (uint8_t)n;
        c->r[5] = 1;
        ARG(0) = (uint32_t)S8(c->r[16] + 697);
        *B(c->r[16] + 235) = 1;
        *B(c->r[16] + 11) = (uint8_t)ARG(0);
        c->r[17] = 1;
        ARG(0) = c->r[16]; c->r[31] = b2; fn(c);
    }
    c->r[2] = c->r[17];
    tail_s0_s1(c);
}
SFA_FUNC(08953564, if_bf84_steps_236_2_db94) { if_bf84_steps_236_at(c, 2, f_0886DB94, 0x08953580u, 0x089535C0u); }
SFA_FUNC(089537A8, if_bf84_steps_236_5_dbe8) { if_bf84_steps_236_at(c, 5, f_0886DBE8, 0x089537C4u, 0x08953804u); }
