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
void f_088215C4(Cpu *c); void f_0886163C(Cpu *c); void f_088616EC(Cpu *c); void f_08861724(Cpu *c);
void f_08861848(Cpu *c); void f_0886469C(Cpu *c); void f_08864740(Cpu *c); void f_0886BE50(Cpu *c);
void f_0887E14C(Cpu *c); void f_08880660(Cpu *c); void f_08881F94(Cpu *c); void f_08883858(Cpu *c);
void f_08883B08(Cpu *c); void f_08883B10(Cpu *c); void f_08883B50(Cpu *c); void f_088D3180(Cpu *c);
void f_088D3DD8(Cpu *c); void f_0892B188(Cpu *c); void f_0892CD1C(Cpu *c); void f_0892D244(Cpu *c);
void f_0892E028(Cpu *c); void f_0892E034(Cpu *c); void f_0892E17C(Cpu *c); void f_0892E198(Cpu *c);
void f_0892E1E4(Cpu *c); void f_0892E220(Cpu *c); void f_0892E254(Cpu *c); void f_0892E260(Cpu *c);
void f_0892E46C(Cpu *c); void f_089407BC(Cpu *c); void f_0896006C(Cpu *c); void f_089A0E3C(Cpu *c);
void f_089A0E84(Cpu *c); void f_089B616C(Cpu *c); void f_089B644C(Cpu *c); void f_089C5B30(Cpu *c);
void f_089DC544(Cpu *c); void f_089DD188(Cpu *c); void f_089EC3F0(Cpu *c);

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
/* The effect set-up's first calls: 0x08883858 (e, p, kind), 0x08883B10 (e, p, k2), in a 0x20
 * frame keeping s0 (p) and s1 (e). */
static void effect_begin(Cpu *c, uint32_t kind, uint32_t k2, uint32_t ra) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    c->r[16] = c->r[5];
    c->r[17] = ARG(0);
    *W(c->r[29] + 24) = c->r[31];
    c->r[6] = kind; c->r[31] = ra; f_08883858(c);
    ARG(0) = c->r[17]; c->r[5] = c->r[16];
    c->r[6] = k2; c->r[31] = ra + 0x10; f_08883B10(c);
}
static void effect_end(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}


/* (x): in round state 6 (0x08E75910 +6) the step on and, by +599, action 0x19 (with the +20
 * timer 0x1E) or the turn to +697 with 0x08880660 and action 0x1A (step 2); else 0x08861848. */
SFA_FUNC(0885F390, round6_actions) {
    uint32_t x = frame_x_in(c);
    ARG(0) = 0x08E75910u;
    c->r[6] = *H(ARG(0) + 6);
    c->r[5] = 6;
    if (c->r[6] != 6) { call_x(c, x, f_08861848, 0x0885F3C0u); frame_x_out(c); return; }
    c->r[5] = *B(x + 7) + 1;
    c->r[6] = (uint32_t)S8(x + 599);
    *B(x + 7) = (uint8_t)c->r[5];
    if (c->r[6] != 0) {
        *H(ARG(0) + 20) = 0x1E;
        c->r[5] = 0x19;
        call_x(c, x, f_08861724, 0x0885F3ECu);
    } else {
        c->r[5] = (uint32_t)S8(x + 697);
        *B(x + 7) = 2;
        *B(x + 11) = (uint8_t)c->r[5];
        call_x(c, x, f_08880660, 0x0885F40Cu);
        c->r[5] = 0x1A;
        call_x(c, x, f_08861724, 0x0885F418u);
    }
    frame_x_out(c);
}

/* (x, y, z): y's grab check: y facing its +697 direction, x's +8 clear, x's +195 holding the bit
 * of y's +194 and z's +19 not 2 grab through 0x089B644C (y) with the 0x09358410 +45 flag and y's
 * +270 set (1); else 0. */
SFA_FUNC(08870F10, grab_check_644c) {
    c->r[29] -= 0x20;
    uint32_t x = ARG(0), y = c->r[5];
    c->r[7] = *B(y + 11);
    c->r[8] = (uint32_t)S8(y + 697);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    int ok = 0;
    if (c->r[7] == c->r[8] && *B(x + 8) == 0) {
        c->r[7] = (uint32_t)S8(y + 194);
        ARG(0) = *B(x + 195);
        c->r[16] = 1;
        c->r[7] = 1u << (c->r[7] & 31);
        if (ARG(0) & c->r[7]) {
            ARG(0) = *B(c->r[6] + 19);
            c->r[6] = 0x09360000u;
            ok = ARG(0) != 2;
        }
    }
    if (ok) {
        ARG(0) = 1;
        c->r[6] = 0x09358410u;
        *B(0x09358410u + 45) = 1;
        *B(y + 270) = (uint8_t)c->r[16];
        ARG(0) = y; c->r[31] = 0x08870F7Cu; f_089B644C(c);
        c->r[2] = c->r[16];
    } else c->r[2] = 0;
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (x, y, z): y's other grab check: y facing +697, x's +8 and +195 set, z's +19 not 2 and x's
 * +255 0 or 1 grab through 0x089B616C (y, x) with the 0x09358410 +45 flag (1); else 0. */
SFA_FUNC(08870FA4, grab_check_616c) {
    c->r[29] -= 0x20;
    uint32_t x = ARG(0), y = c->r[5];
    c->r[7] = y;
    c->r[8] = *B(y + 11);
    c->r[9] = (uint32_t)S8(y + 697);
    c->r[5] = x;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = y;
    int ok = 0;
    if (c->r[8] == c->r[9] && *B(x + 8) != 0 && *B(x + 195) != 0) {
        c->r[6] = *B(c->r[6] + 19);
        c->r[7] = 2;
        if (c->r[6] != 2) {
            c->r[6] = (uint32_t)S8(x + 255);
            c->r[16] = 1;
            ok = c->r[6] == 0 || c->r[6] == 1;
        }
    }
    if (ok) {
        c->r[7] = 0x09358410u;
        c->r[6] = 1;
        *B(0x09358410u + 45) = 1;
        c->r[31] = 0x08871018u; f_089B616C(c);
        c->r[2] = c->r[16];
    } else c->r[2] = 0;
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (e, p): an effect (kind 0, 3) on p's spot facing away from it with +9 1: +112 the 0x08883B50
 * (2) entry, +84 its +38, 0x08883B08, 0x088215C4. */
SFA_FUNC(08882968, effect_facing_away_2) {
    effect_begin(c, 0, 3, 0x08882988u);
    uint32_t e = c->r[17], p = c->r[16];
    *B(e + 9) = 1;
    *H(e + 18) = (uint16_t)S16(p + 18);
    ARG(0) = 2;
    c->r[5] = (uint32_t)S16(p + 132);
    *H(e + 22) = (uint16_t)c->r[5];
    c->r[31] = 0x088829B8u; f_08883B50(c);
    ARG(0) = e + 0x70;
    *W(ARG(0)) = c->r[2];
    *B(e + 11) = (uint8_t)(*B(p + 11) ^ 1);
    c->r[5] = (uint32_t)S16(*W(e + 112) + 38);
    *H(e + 84) = (uint16_t)c->r[5];
    ARG(0) = e; c->r[31] = 0x088829E0u; f_08883B08(c);
    ARG(0) = e; c->r[31] = 0x088829E8u; f_088215C4(c);
    effect_end(c);
}

/* (x): a thrown start: steps 1, 0, 7, 0, +236 0xB, facing +697, +696 0, +235 1, +194 2, +127 0,
 * the thrower's (+92) +127 0x14, +573 0x18, +777 1, 0x0887E14C and action 6. */
SFA_FUNC(089021D4, thrown_start) {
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
    call_x(c, x, f_0887E14C, 0x08902244u);
    c->r[5] = 6;
    call_x(c, x, f_088616EC, 0x08902250u);
    frame_x_out(c);
}

/* (x): with the step set the +82 timer down (0x0886469C at 0, else 0x08861848); without, a +77
 * sets the step 1 (0x0887E14C, 0x0892B188, +82 0x40), then 0x08861848. */
SFA_FUNC(0892B904, timer82_hit_or_flag) {
    c->r[5] = *B(ARG(0) + 7);
    uint32_t x = frame_x_in(c);
    if (c->r[5] != 0) {
        int32_t t = S16(x + 82) - 1;
        *H(x + 82) = (uint16_t)t;
        if ((int16_t)t == 0) call_x(c, x, f_0886469C, 0x0892B940u);
        else call_x(c, x, f_08861848, 0x0892B950u);
    } else {
        if (S8(x + 77) != 0) {
            *B(x + 7) = 1;
            *B(x + 77) = 0;
            call_x(c, x, f_0887E14C, 0x0892B974u);
            call_x(c, x, f_0892B188, 0x0892B97Cu);
            *H(x + 82) = 0x40;
        }
        call_x(c, x, f_08861848, 0x0892B98Cu);
    }
    frame_x_out(c);
}

/* (x): +696 2; the first of 0x0892CD1C (then 0x0892E46C), 0x0892E17C (0x0892E198), 0x0892E254
 * (0x0892E260) that holds, else 0x0892E220 unless 0x0892E1E4 (then 0x08861848). */
SFA_FUNC(0892CF10, checks_chain_a) {
    uint32_t x = frame_x_in(c);
    *B(x + 696) = 2;
    call_x(c, x, f_0892CD1C, 0x0892CF30u);
    if (c->r[2] != 0) { call_x(c, x, f_0892E46C, 0x0892CF40u); frame_x_out(c); return; }
    call_x(c, x, f_0892E17C, 0x0892CF50u);
    if (c->r[2] != 0) { call_x(c, x, f_0892E198, 0x0892CF60u); frame_x_out(c); return; }
    call_x(c, x, f_0892E254, 0x0892CF70u);
    if (c->r[2] != 0) { call_x(c, x, f_0892E260, 0x0892CF80u); frame_x_out(c); return; }
    call_x(c, x, f_0892E1E4, 0x0892CF90u);
    if (c->r[2] == 0) call_x(c, x, f_0892E220, 0x0892CFA0u);
    else call_x(c, x, f_08861848, 0x0892CFB0u);
    frame_x_out(c);
}

/* (x): the first of 0x0892CD1C (0x0892E46C), 0x0892E254 (0x0892E260), 0x0892E028 (0x0892E034)
 * that holds; else 0x0892D244 unless 0x0892E1E4, when +197 is cleared and action +77 + 7 taken. */
SFA_FUNC(0892D190, checks_chain_b) {
    uint32_t x = frame_x_in(c);
    call_x(c, x, f_0892CD1C, 0x0892D1A4u);
    if (c->r[2] != 0) { call_x(c, x, f_0892E46C, 0x0892D1B4u); frame_x_out(c); return; }
    call_x(c, x, f_0892E254, 0x0892D1C4u);
    if (c->r[2] != 0) { call_x(c, x, f_0892E260, 0x0892D1D4u); frame_x_out(c); return; }
    call_x(c, x, f_0892E028, 0x0892D1E4u);
    if (c->r[2] != 0) { call_x(c, x, f_0892E034, 0x0892D1F4u); frame_x_out(c); return; }
    call_x(c, x, f_0892E1E4, 0x0892D204u);
    if (c->r[2] == 0) { call_x(c, x, f_0892D244, 0x0892D214u); frame_x_out(c); return; }
    uint32_t f = (uint32_t)S8(x + 77);
    *B(x + 197) = 0;
    c->r[5] = ((f & 0xFF) + 7) & 0xFFFF;
    call_x(c, x, f_0886163C, 0x0892D234u);
    frame_x_out(c);
}

/* (x): no hit (+75): a negative +77 with 0x0886BE50 resets the step (+567 -1) and runs
 * 0x08861848; then 0x089407BC (resetting it the same) and 0x08861848. A hit: 0x08864740 with
 * +192 set, else 0x0886469C. */
SFA_FUNC(0894071C, hit_or_reset_567) {
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    uint32_t x = frame_x_in(c);
    if ((int32_t)c->r[5] < 0) {
        if (S8(x + 192) != 0) call_x(c, x, f_08864740, 0x089407ACu);
        else call_x(c, x, f_0886469C, 0x0894079Cu);
        frame_x_out(c);
        return;
    }
    if (S8(x + 77) < 0) {
        call_x(c, x, f_0886BE50, 0x08940748u);
        ARG(0) = 0xFFFFFFFFu;
        if (c->r[2] != 0) {
            *B(x + 7) = 0;
            *B(x + 567) = 0xFF;
            call_x(c, x, f_08861848, 0x08940760u);
        }
    }
    call_x(c, x, f_089407BC, 0x08940768u);
    ARG(0) = 0xFFFFFFFFu;
    if (c->r[2] != 0) {
        *B(x + 7) = 0;
        *B(x + 567) = 0xFF;
    }
    call_x(c, x, f_08861848, 0x08940780u);
    frame_x_out(c);
}

/* (x): a hit (+75) sets the step 6, +828 7, +836 0 and runs 0x0896006C; else 0x08861848. */
SFA_FUNC(0895F7A8, hit_step6_turn) {
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    int hit = (int32_t)c->r[5] < 0;
    c->r[5] = 6;
    if (hit) {
        c->r[6] = 7;
        *B(ARG(0) + 7) = 6;
        *W(ARG(0) + 828) = 7;
        *W(ARG(0) + 836) = 0;
    }
    ra20_pick(c, !hit, f_0896006C, 0x0895F7D0u, f_08861848, 0x0895F7E4u);
}

/* (x): a hit (+75) sets the step 1 with the speeds 0x80000 / 0x90000 and action 0x17; else the
 * +77 clear and 0x08861848. */
SFA_FUNC(089638FC, hit_launch_17_b) {
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    uint32_t x = frame_x_in(c);
    if (c->r[5] & 0x80) {
        *B(x + 7) = 1;
        *W(x + 96) = 0x80000;
        *W(x + 104) = 0xFFFF8000u;
        *W(x + 100) = 0x90000;
        *W(x + 108) = 0xFFFFA000u;
        c->r[5] = 0x17;
        call_x(c, x, f_088616EC, 0x0896394Cu);
    } else {
        if (S8(x + 77) != 0) { *B(x + 77) = 0; call_x(c, x, f_0887E14C, 0x0896396Cu); }
        call_x(c, x, f_08861848, 0x08963974u);
    }
    frame_x_out(c);
}

/* (x): a hit (+75) steps on with the speeds 0x5E000 / 0x80000 / -0x8000 / -0x5800 and action
 * 0x37; else the +77 clear and 0x08861848. */
SFA_FUNC(0899F5EC, hit_launch_37) {
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    uint32_t x = frame_x_in(c);
    if ((int32_t)c->r[5] < 0) {
        *B(x + 7) = (uint8_t)(*B(x + 7) + 1);
        *W(x + 96) = 0x5E000;
        *W(x + 100) = 0x80000;
        *W(x + 104) = 0xFFFF8000u;
        *W(x + 108) = 0xFFFFA800u;
        c->r[5] = 0x37;
        call_x(c, x, f_088616EC, 0x0899F640u);
    } else {
        if (S8(x + 77) != 0) { *B(x + 77) = 0; call_x(c, x, f_0887E14C, 0x0899F660u); }
        call_x(c, x, f_08861848, 0x0899F668u);
    }
    frame_x_out(c);
}

/* (x): 0x089A0E84; the +820 counter past `limit` steps on (0x089A0E3C), clears it and moves the
 * +827 action on (taken); else 0x08881F94. */
static void count820_action(Cpu *c, int32_t limit, uint32_t ra) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    uint32_t x = c->r[16];
    c->r[31] = ra; f_089A0E84(c);
    c->r[17] = x + 0x334;
    if (!(S16(c->r[17]) < limit)) {
        *B(x + 7) = (uint8_t)(*B(x + 7) + 1);
        call_x(c, x, f_089A0E3C, ra + 0x28);
        int32_t a = S8(c->r[17] + 7);
        *H(c->r[17]) = 0;
        *B(c->r[17] + 7) = (uint8_t)(a + 1);
        c->r[5] = (uint32_t)S8(c->r[17] + 7) & 0xFFFF;
        call_x(c, x, f_088616EC, ra + 0x50);
    } else call_x(c, x, f_08881F94, ra + 0x60);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}
SFA_FUNC(089A0A90, count820_action_8a) { count820_action(c, 8, 0x089A0AA8u); }
SFA_FUNC(089A0B6C, count820_action_16a) { count820_action(c, 16, 0x089A0B84u); }
SFA_FUNC(089A0C48, count820_action_8b) { count820_action(c, 8, 0x089A0C60u); }
SFA_FUNC(089A0D24, count820_action_16b) { count820_action(c, 16, 0x089A0D3Cu); }

/* (x): 0x088D3DD8, x moves by its speeds (+16 by +96, +20 by +100); below the owner's (+88)
 * floor +132 it lands there (step on, +234 0, +20 0, +22 the floor) with 0x089C5B30. */
SFA_FUNC(089C5588, fall_to_owner_floor) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    uint32_t x = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(x + 88);
    c->r[31] = 0x089C55A4u; f_088D3DD8(c);
    uint32_t vx = *W(x + 96), y = *W(x + 20);
    *W(x + 16) = *W(x + 16) + vx;
    *W(x + 20) = y + *W(x + 100);
    if (S16(x + 22) < S16(c->r[17] + 132)) {
        *B(x + 234) = 0;
        *B(x + 7) = (uint8_t)(*B(x + 7) + 1);
        c->r[4] = (uint32_t)S16(c->r[17] + 132);
        *H(x + 20) = 0;
        *H(x + 22) = (uint16_t)c->r[4];
        call_x(c, x, f_089C5B30, 0x089C55FCu);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (x): a hit (+75) steps on with the speeds 0x18000 / 0x40000 / 0 / -0x2000, 0x088D3180 and
 * action 0x40; else the +77 clear and 0x08861848. */
SFA_FUNC(089C9720, hit_launch_40) {
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    uint32_t x = frame_x_in(c);
    if ((int32_t)c->r[5] < 0) {
        *B(x + 7) = (uint8_t)(*B(x + 7) + 1);
        *W(x + 100) = 0x40000;
        *W(x + 96) = 0x18000;
        *W(x + 104) = 0;
        *W(x + 108) = 0xFFFFE000u;
        call_x(c, x, f_088D3180, 0x089C976Cu);
        c->r[5] = 0x40;
        call_x(c, x, f_088616EC, 0x089C9778u);
    } else {
        if (S8(x + 77) != 0) { *B(x + 77) = 0; call_x(c, x, f_0887E14C, 0x089C9798u); }
        call_x(c, x, f_08861848, 0x089C97A0u);
    }
    frame_x_out(c);
}

/* (x, p): p's +2 at x's +119 limit or more ends it (+4 2); under it the part 0 0x089DC544, part 1
 * 0x089DD188 (x, p). */
SFA_FUNC(089DD0FC, limit119_parts_c) {
    uint32_t x = ARG(0), p = c->r[5];
    int under = S16(p + 2) < (int32_t)*B(x + 119);
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = x;
    ARG(0) = p;
    if (!under) {
        *B(x + 4) = 2;
    } else {
        uint32_t part = *B(x + 5);
        c->r[7] = 1;
        c->r[6] = p;
        if (part == 0) { ARG(0) = x; c->r[5] = p; c->r[31] = 0x089DD148u; f_089DC544(c); }
        else if (part == 1) { ARG(0) = x; c->r[5] = p; c->r[31] = 0x089DD168u; f_089DD188(c); }
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* Tail of the channel rest's ring copy (a0 the ring, a1 the offset, t2 the length, t3 the
 * buffer, t4 the source): while the ring's +4 piece is shorter than what is left, that many
 * bytes are copied from t4 to t3 + a1 and the offset / length move on; then the last t2 bytes;
 * on into 0x089EC3F0 with the ring's +32 in t1. */
SFA_FUNC(089EC378, channel_ring_copy) {
    for (;;) {
        c->r[9] = *W(ARG(0) + 4);
        c->r[13] = (int32_t)c->r[9] < (int32_t)c->r[10];
        c->r[7] = c->r[11] + c->r[5];
        if (c->r[13] == 0) break;
        c->r[6] = c->r[12];
        c->r[8] = 0;
        if (c->r[9] != 0) {
            do {
                c->r[3] = *B(c->r[6]);
                c->r[8] += 1;
                c->r[14] = c->r[8] < c->r[9];
                *B(c->r[7]) = (uint8_t)c->r[3];
                c->r[6] += 1;
                c->r[7] += 1;
            } while (c->r[14] != 0);
        }
        c->r[7] = *W(ARG(0) + 4);
        c->r[10] -= c->r[7];
        c->r[5] += c->r[7];
    }
    c->r[5] = c->r[11] + c->r[5];
    c->r[6] = c->r[12];
    c->r[7] = 0;
    if (c->r[10] != 0) {
        do {
            c->r[12] = *B(c->r[6]);
            c->r[7] += 1;
            c->r[11] = c->r[7] < c->r[10];
            *B(c->r[5]) = (uint8_t)c->r[12];
            c->r[6] += 1;
            c->r[5] += 1;
        } while (c->r[11] != 0);
    }
    c->r[9] = *W(ARG(0) + 32);
    f_089EC3F0(c);
}
