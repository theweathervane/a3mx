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
void f_088215C4(Cpu *c); void f_088616EC(Cpu *c); void f_08861848(Cpu *c); void f_0886469C(Cpu *c);
void f_0887E14C(Cpu *c); void f_0892CD1C(Cpu *c); void f_0892D190(Cpu *c); void f_0892E17C(Cpu *c);
void f_0892E198(Cpu *c); void f_0892E1E4(Cpu *c); void f_0892E1F0(Cpu *c); void f_0892E254(Cpu *c);
void f_0892E260(Cpu *c); void f_0892E358(Cpu *c); void f_0892E46C(Cpu *c); void f_0894071C(Cpu *c);
void f_0897EF20(Cpu *c); void f_0897EF7C(Cpu *c); void f_0897F84C(Cpu *c); void f_089CFB44(Cpu *c);
void f_089D36D0(Cpu *c); void f_089D3B6C(Cpu *c); void f_089D4C50(Cpu *c); void f_089EB3C4(Cpu *c);
void f_089EED98(Cpu *c); void f_089EEE3C(Cpu *c);

/* One of two routines on x (a0) in a fresh 0x20 frame with ra at +16: `b` when take_b. */
static void ra20_pick(Cpu *c, int take_b, void (*a)(Cpu *), uint32_t ra_a, void (*b)(Cpu *), uint32_t ra_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[31];
    if (take_b) { c->r[31] = ra_b; b(c); }
    else { c->r[31] = ra_a; a(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}
/* x kept in s0 in a fresh 0x20 frame (s0 +16, ra +20). */
static uint32_t frame_x_in(Cpu *c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    return c->r[16];
}
static void frame_x_out(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}
static void call_x(Cpu *c, uint32_t x, void (*fn)(Cpu *), uint32_t back) { ARG(0) = x; c->r[31] = back; fn(c); }

/* (x): a thrown start: steps 1, 0, 7, 0, +236 7, facing +697, +235 1, +194 2, +262 1, +696 0,
 * +127 0, +573 0x17, the thrower's (+92) +127 0x13; 0x0887E14C, +777 1 and action 0x13. */
SFA_FUNC(08926068, thrown_start_13) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    uint32_t x = c->r[16];
    uint32_t t = *W(x + 92);
    *B(x + 4) = 1;
    *B(x + 5) = 0;
    *B(x + 6) = 7;
    *B(x + 7) = 0;
    c->r[6] = (uint32_t)S8(x + 697);
    *B(x + 236) = 7;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 1;
    *B(x + 11) = (uint8_t)c->r[6];
    *B(x + 235) = 1;
    *B(x + 194) = 2;
    *B(x + 262) = 1;
    *B(x + 696) = 0;
    *B(x + 127) = 0;
    *B(x + 573) = 0x17;
    *B(t + 127) = 0x13;
    *W(c->r[29] + 24) = c->r[31];
    call_x(c, x, f_0887E14C, 0x089260DCu);
    *B(x + 777) = 1;
    c->r[5] = 0x13;
    call_x(c, x, f_088616EC, 0x089260ECu);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (x): +197 on, then 0x0892D190. */
SFA_FUNC(0892D16C, count197_then_chain) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 197) + 1;
    *W(c->r[29] + 16) = c->r[31];
    *B(ARG(0) + 197) = (uint8_t)c->r[5];
    c->r[31] = 0x0892D184u; f_0892D190(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (x): the first of 0x0892CD1C (0x0892E46C), 0x0892E254 (0x0892E260), 0x0892E17C (0x0892E198);
 * else a hit (+75) picks 0x0892E1F0 (0x0892E1E4 set) or 0x0892E358, otherwise 0x08861848. */
SFA_FUNC(0892D510, checks_chain_c) {
    uint32_t x = frame_x_in(c);
    call_x(c, x, f_0892CD1C, 0x0892D524u);
    if (c->r[2] != 0) { call_x(c, x, f_0892E46C, 0x0892D534u); frame_x_out(c); return; }
    call_x(c, x, f_0892E254, 0x0892D544u);
    if (c->r[2] != 0) { call_x(c, x, f_0892E260, 0x0892D554u); frame_x_out(c); return; }
    call_x(c, x, f_0892E17C, 0x0892D564u);
    if (c->r[2] != 0) { call_x(c, x, f_0892E198, 0x0892D574u); frame_x_out(c); return; }
    if (S8(x + 75) >= 0) { call_x(c, x, f_08861848, 0x0892D58Cu); frame_x_out(c); return; }
    call_x(c, x, f_0892E1E4, 0x0892D59Cu);
    if (c->r[2] != 0) call_x(c, x, f_0892E1F0, 0x0892D5ACu);
    else call_x(c, x, f_0892E358, 0x0892D5BCu);
    frame_x_out(c);
}

/* (x): a +77 of 1 runs 0x0894071C; else the step 2 with +656 cleared. */
SFA_FUNC(0893BFEC, flag77_1_or_step2) {
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    c->r[6] = 1;
    int one = c->r[5] == 1;
    c->r[5] = 2;
    if (!one) {
        c->r[29] -= 0x20;
        *W(c->r[29] + 16) = c->r[31];
        *B(ARG(0) + 7) = 2;
        *B(ARG(0) + 656) = 0;
        c->r[31] = *W(c->r[29] + 16);
        c->r[29] += 0x20;
        return;
    }
    ra20_pick(c, 0, f_0894071C, 0x0893C020u, f_0894071C, 0x0893C020u);
}

/* (x): a thrown start (steps 1, 0, 7, 0, +236 0xB, facing +697, +696 0, +235 1, +194 2, +127 0,
 * the thrower's +127 0x14, +573 0x18, +777 1), 0x0887E14C and action 6. */
SFA_FUNC(0894FC9C, thrown_start_b) {
    uint32_t x = frame_x_in(c);
    uint32_t t = *W(x + 92);
    *B(x + 4) = 1;
    *B(x + 5) = 0;
    *B(x + 6) = 7;
    *B(x + 7) = 0;
    c->r[6] = (uint32_t)S8(x + 697);
    *B(x + 236) = 0xB;
    *B(x + 11) = (uint8_t)c->r[6];
    *B(x + 696) = 0;
    *B(x + 235) = 1;
    *B(x + 194) = 2;
    *B(x + 127) = 0;
    *B(t + 127) = 0x14;
    *B(x + 573) = 0x18;
    *B(x + 777) = 1;
    call_x(c, x, f_0887E14C, 0x0894FD0Cu);
    c->r[5] = 6;
    call_x(c, x, f_088616EC, 0x0894FD18u);
    frame_x_out(c);
}

/* (x): a thrown start (steps 1, 0, 7, 0, +236 7, +696 0, +235 1, +127 0, facing +697, the
 * thrower's +127 0x15, +573 0x19), 0x0887E14C, action 4, +777 1. */
static void thrown_start_4(Cpu *c, uint32_t ra) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    uint32_t x = c->r[16];
    *B(x + 4) = 1;
    *B(x + 5) = 0;
    *B(x + 6) = 7;
    *B(x + 7) = 0;
    *B(x + 236) = 7;
    *B(x + 696) = 0;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 1;
    c->r[4] = (uint32_t)S8(x + 697);
    *B(x + 235) = 1;
    *B(x + 127) = 0;
    c->r[5] = *W(x + 92);
    *B(x + 11) = (uint8_t)c->r[4];
    *B(c->r[5] + 127) = 0x15;
    *B(x + 573) = 0x19;
    *W(c->r[29] + 24) = c->r[31];
    call_x(c, x, f_0887E14C, ra);
    c->r[5] = 4;
    call_x(c, x, f_088616EC, ra + 0xC);
    *B(x + 777) = 1;
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}
SFA_FUNC(08958814, thrown_start_4a) { thrown_start_4(c, 0x0895887Cu); }
SFA_FUNC(089B0B48, thrown_start_4b) { thrown_start_4(c, 0x089B0BB0u); }

/* (x): step 0: a hit (+75) steps on with action 0xC (0xD with +193), else the +77 clear and
 * 0x08861848; later a hit runs 0x0886469C, else 0x08861848. */
SFA_FUNC(08968674, step0_hit_c_d) {
    uint32_t x = frame_x_in(c);
    c->r[5] = *B(x + 7);
    int32_t hit = S8(x + 75);
    if (c->r[5] != 0) {
        if (hit < 0) call_x(c, x, f_0886469C, 0x08968704u);
        else call_x(c, x, f_08861848, 0x08968714u);
    } else if (hit < 0) {
        uint32_t s1 = c->r[5] + 1;
        c->r[5] = (uint32_t)S8(x + 193);
        *B(x + 7) = (uint8_t)s1;
        if (c->r[5] != 0) { c->r[5] = 0xD; call_x(c, x, f_088616EC, 0x089686C4u); }
        else { c->r[5] = 0xC; call_x(c, x, f_088616EC, 0x089686B0u); }
    } else {
        if (S8(x + 77) != 0) { *B(x + 77) = 0; call_x(c, x, f_0887E14C, 0x089686E4u); }
        call_x(c, x, f_08861848, 0x089686ECu);
    }
    frame_x_out(c);
}

/* (x): a hit (+75) takes action 0x49 (step 1), or with +193 action 0x4A (step 2, speeds 0x90000
 * / -0x8000); else the +77 clear and 0x08861848. */
SFA_FUNC(089740E8, hit_action_49_4a) {
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    uint32_t x = frame_x_in(c);
    if (c->r[5] & 0x80) {
        if (S8(x + 193) != 0) {
            *B(x + 7) = 2;
            *W(x + 96) = 0x90000;
            *W(x + 104) = 0xFFFF8000u;
            c->r[5] = 0x4A;
            call_x(c, x, f_088616EC, 0x08974150u);
        } else {
            *B(x + 7) = 1;
            c->r[5] = 0x49;
            call_x(c, x, f_088616EC, 0x08974128u);
        }
    } else {
        if (S8(x + 77) != 0) { *B(x + 77) = 0; call_x(c, x, f_0887E14C, 0x0897416Cu); }
        call_x(c, x, f_08861848, 0x08974174u);
    }
    frame_x_out(c);
}

/* (x): a hit (+75) runs 0x0897EF7C (+192 set) or 0x0897EF20; else with a negative +77
 * 0x0897F84C resets +197 / +567, then 0x08861848. */
SFA_FUNC(0897F7A4, hit_or_reset_197) {
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    uint32_t x = frame_x_in(c);
    if (c->r[5] & 0x80) {
        if (S8(x + 192) != 0) call_x(c, x, f_0897EF7C, 0x0897F7E8u);
        else call_x(c, x, f_0897EF20, 0x0897F7D8u);
    } else if (S8(x + 77) & 0x80) {
        call_x(c, x, f_0897F84C, 0x0897F804u);
        ARG(0) = 0xFFFFFFFFu;
        if (c->r[2] != 0) {
            *B(x + 197) = 0;
            *B(x + 567) = 0xFF;
            call_x(c, x, f_08861848, 0x0897F81Cu);
        } else call_x(c, x, f_08861848, 0x0897F82Cu);
    } else call_x(c, x, f_08861848, 0x0897F83Cu);
    frame_x_out(c);
}

/* (x): step 0: a hit (+75) steps on with action 8, else the +77 clear and 0x08861848; step 1 a
 * hit runs 0x0886469C, else 0x08861848. */
SFA_FUNC(08985640, step01_hit_8) {
    uint32_t x = frame_x_in(c);
    uint32_t s = *B(x + 7);
    c->r[5] = 1;
    if (s == 0) {
        if (S8(x + 75) < 0) {
            *B(x + 7) = 1;
            c->r[5] = 8;
            call_x(c, x, f_088616EC, 0x08985678u);
        } else {
            if (S8(x + 77) != 0) { *B(x + 77) = 0; call_x(c, x, f_0887E14C, 0x08985698u); }
            call_x(c, x, f_08861848, 0x089856A0u);
        }
    } else if (s == 1) {
        if (S8(x + 75) < 0) call_x(c, x, f_0886469C, 0x089856D4u);
        else call_x(c, x, f_08861848, 0x089856C4u);
    }
    frame_x_out(c);
}

/* (x): step 0: a hit (+75) sets the step 1 with action 0x23 (0x24 with +193), else the +77
 * clear and 0x08861848; later a hit runs 0x0886469C, else 0x08861848. */
SFA_FUNC(089A66A8, step0_hit_23_24) {
    uint32_t x = frame_x_in(c);
    c->r[5] = *B(x + 7);
    int32_t hit = S8(x + 75);
    if (c->r[5] != 0) {
        if (hit < 0) call_x(c, x, f_0886469C, 0x089A672Cu);
        else call_x(c, x, f_08861848, 0x089A673Cu);
    } else if (hit < 0) {
        *B(x + 7) = 1;
        c->r[5] = (uint32_t)S8(x + 193);
        c->r[5] = (c->r[5] != 0 ? 0x24 : 0x23) & 0xFFFF;
        call_x(c, x, f_088616EC, 0x089A66ECu);
    } else {
        if (S8(x + 77) != 0) { *B(x + 77) = 0; call_x(c, x, f_0887E14C, 0x089A670Cu); }
        call_x(c, x, f_08861848, 0x089A6714u);
    }
    frame_x_out(c);
}

/* (x, p): p's +2 at x's +119 limit or more ends it (+4 2); under it the part 0 0x089D36D0, 1
 * 0x089CFB44, 2 0x089D3B6C (x, p), then 0x088215C4. */
SFA_FUNC(089D3AC8, limit119_parts_d) {
    uint32_t x = ARG(0), p = c->r[5];
    int under = S16(p + 2) < (int32_t)*B(x + 119);
    frame_x_in(c);
    ARG(0) = p;
    if (!under) { *B(x + 4) = 2; frame_x_out(c); return; }
    uint32_t part = *B(x + 5);
    c->r[5] = p;
    if (part == 0) call_x(c, x, f_089D36D0, 0x089D3B10u);
    else if (part == 1) call_x(c, x, f_089CFB44, 0x089D3B2Cu);
    else if (part == 2) call_x(c, x, f_089D3B6C, 0x089D3B44u);
    call_x(c, x, f_088215C4, 0x089D3B4Cu);
    frame_x_out(c);
}

/* (x, p): p's +2 at x's +119 limit or more ends it (+4 2); under it the part 0 moves on with
 * +78 3, part 1 runs 0x089D4C50 (x, p), others end it; then 0x088215C4. */
SFA_FUNC(089D4BB8, limit119_parts_e) {
    uint32_t x = ARG(0), p = c->r[5];
    int under = S16(p + 2) < (int32_t)*B(x + 119);
    frame_x_in(c);
    ARG(0) = p;
    if (!under) { *B(x + 4) = 2; frame_x_out(c); return; }
    uint32_t part = *B(x + 5);
    if (part == 0) {
        *B(x + 5) = 1;
        c->r[5] = 3;
        *B(x + 78) = 3;
    } else {
        c->r[5] = p;
        if (part == 1) call_x(c, x, f_089D4C50, 0x089D4C18u);
        else *B(x + 4) = 2;
    }
    call_x(c, x, f_088215C4, 0x089D4C30u);
    frame_x_out(c);
}

/* (ch): a taken channel ch has its 0x08E72D44 twin's state cleared and +24's 0x120000 set; a free
 * one its own state cleared; then 0 (0x089EB3C4); 0x80440005 for a bad channel. */
SFA_FUNC(089EB35C, channel_stop) {
    c->r[5] = ARG(0);
    c->r[2] = 0x80440000u;
    c->r[3] = 0x80440005u;
    if (!(ARG(0) < 8)) { c->r[2] = c->r[3]; return; }
    int64_t m = (int64_t)(int32_t)c->r[5] * 0x4C;
    c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
    c->r[8] = 0x08E72AE4u;
    c->r[7] = 0x08E72D44u;
    c->r[6] = c->lo;
    c->r[5] = c->r[6] + c->r[8];
    c->r[3] = *W(c->r[5] + 28);
    ARG(0) = c->r[6] + c->r[7];
    uint32_t e = c->r[5], t = ARG(0);
    if (c->r[3] == 0) {
        *W(e + 44) = 0;
        *W(e + 32) = 0;
        *W(e + 48) = 0;
        *W(e + 52) = 0;
        *W(e + 40) = 0;
    } else {
        c->r[11] = *W(e + 24);
        c->r[12] = 0x120000;
        *W(t + 44) = 0;
        c->r[10] = c->r[11] | 0x120000;
        *W(t + 28) = 0;
        *W(t + 32) = 0;
        *W(e + 24) = c->r[10];
        *W(t + 48) = 0;
        *W(t + 52) = 0;
        *W(t + 40) = 0;
    }
    f_089EB3C4(c);
}

/* (bank, note, pitch): the pitch (under 0x4000) normalised by its top bit and searched down the
 * 12-entry 0x08AD80D4 (bank) table; on into 0x089EED98 / 0x089EEE3C. */
SFA_FUNC(089EED18, pitch_octave_search) {
    c->r[6] &= 0xFFFF;
    c->r[7] = 0x3FFF;
    c->r[2] = c->r[6] < 0x4000;
    if (c->r[2] == 0) c->r[6] = c->r[7];
    c->r[11] = (uint32_t)(int32_t)(int16_t)c->r[5];
    c->r[12] = ARG(0) & 0xFFFF;
    c->r[9] = 0;
    c->r[10] = 0;
    c->r[5] = 0;
    c->r[7] = 0;
    c->r[8] = (uint32_t)((int32_t)c->r[6] >> 0);
    for (;;) {
        ARG(0) = c->r[8] & 1;
        if (ARG(0) != 0) c->r[9] = c->r[7];
        c->r[7] += 1;
        c->r[3] = (int32_t)c->r[7] < 14;
        c->r[8] = (uint32_t)((int32_t)c->r[6] >> (c->r[7] & 31));
        if (c->r[3] == 0) break;
    }
    c->r[15] = 0xF;
    c->r[14] = c->r[15] - c->r[9];
    ARG(0) = 0x08AE0000u;
    c->r[7] = 0x08AD80D4u;
    c->r[13] = c->r[6] << (c->r[14] & 31);
    c->r[3] = c->r[7] + 0x16;
    c->r[6] = c->r[13] & 0xFFFF;
    c->r[7] = 0xB;
    c->r[25] = *H(c->r[3]);
    for (;;) {
        c->r[24] = c->r[6] < c->r[25];
        c->r[3] -= 2;
        if (c->r[24] == 0) { f_089EEE3C(c); return; }
        c->r[7] -= 1;
        if ((int32_t)c->r[7] < 0) break;
        c->r[25] = *H(c->r[3]);
    }
    f_089EED98(c);
}
