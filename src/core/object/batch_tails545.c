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
void f_08821384(Cpu *c); void f_08821424(Cpu *c); void f_088215C4(Cpu *c); void f_0886163C(Cpu *c);
void f_088616EC(Cpu *c); void f_08861848(Cpu *c); void f_0886469C(Cpu *c); void f_088768F0(Cpu *c);
void f_0887C408(Cpu *c); void f_0887C614(Cpu *c); void f_0887E14C(Cpu *c); void f_08882E68(Cpu *c);
void f_08883858(Cpu *c); void f_08883910(Cpu *c); void f_08883A20(Cpu *c); void f_08883A80(Cpu *c);
void f_08883B08(Cpu *c); void f_08883B10(Cpu *c); void f_08883B50(Cpu *c); void f_08941964(Cpu *c);
void f_089419F0(Cpu *c); void f_0895AAE4(Cpu *c); void f_0895AB60(Cpu *c); void f_089600F4(Cpu *c);
void f_08960130(Cpu *c); void f_0897FD50(Cpu *c); void f_089B64A0(Cpu *c); void f_089D6BF0(Cpu *c);
void f_089DB494(Cpu *c); void f_089DB558(Cpu *c); void f_089DC544(Cpu *c); void f_089DC578(Cpu *c);
void f_089EAF18(Cpu *c); void f_089EAF80(Cpu *c); void f_089EAF94(Cpu *c);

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

/* (x, y, z): y's throw check: a y facing its +697 direction, x's +195 bit 1 and z's +19 not 2
 * throw through 0x089B64A0 (x, y) with the 0x09358410 +45 flag set (1); else the 0x0887C408 hit
 * (y, y's side +337, 0x217) and 0. */
SFA_FUNC(08871040, throw_or_hit) {
    c->r[29] -= 0x20;
    uint32_t x = ARG(0), y = c->r[5];
    c->r[7] = y;
    c->r[8] = *B(y + 11);
    c->r[9] = (uint32_t)S8(y + 697);
    c->r[5] = x;
    *W(c->r[29] + 16) = c->r[31];
    ARG(0) = y;
    int thr = 0;
    if (c->r[8] == c->r[9]) {
        c->r[7] = *B(x + 195) & 1;
        if (c->r[7] != 0) {
            c->r[6] = *B(c->r[6] + 19);
            c->r[7] = 2;
            int two = c->r[6] == 2;
            c->r[6] = y;
            thr = !two;
        }
    }
    if (thr) {
        ARG(0) = x; c->r[5] = y;
        c->r[31] = 0x0887108Cu; f_089B64A0(c);
        c->r[5] = 0x09358410u;
        ARG(0) = 1;
        *B(0x09358410u + 45) = 1;
        c->r[2] = 1;
    } else {
        c->r[5] = (uint32_t)S8(y + 337);
        c->r[6] = 0x217;
        c->r[31] = 0x088710B8u; f_0887C408(c);
        c->r[2] = 0;
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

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

/* (e, p): an effect rising from 0x20 higher: size 0x30, speeds 0 / -0x8000 / 0x400, timer
 * 0x40, 0x08883A20 (2). */
SFA_FUNC(08882BB0, effect_rise) {
    effect_begin(c, 1, 3, 0x08882BD0u);
    uint32_t e = c->r[17];
    ARG(0) = e; c->r[5] = 0x30; c->r[31] = 0x08882BECu; f_08883910(c);
    int32_t y = S16(e + 22);
    *W(e + 104) = 0;
    *H(e + 22) = (uint16_t)(y + 0x20);
    *W(e + 96) = 0;
    *W(e + 100) = 0xFFFF8000u;
    *W(e + 108) = 0x400;
    *H(e + 82) = 0x40;
    ARG(0) = e; c->r[5] = 2; c->r[31] = 0x08882C24u; f_08883A20(c);
    effect_end(c);
}

/* (e, p): an effect at p (0x30 ahead unless p faces +11), 0x20 over e's floor +132, timer 0xF,
 * +96 its x, 0x08883A20 (2). */
SFA_FUNC(088830A8, effect_at_owner) {
    effect_begin(c, 1, 3, 0x088830C8u);
    uint32_t e = c->r[17], p = c->r[16];
    uint32_t dx = *B(p + 11) != 0 ? 0 : 0x30;
    int32_t py = S16(e + 132);
    *H(e + 18) = (uint16_t)(S16(p + 18) + dx);
    *H(e + 22) = (uint16_t)(py + 0x20);
    c->r[5] = 0xF;
    *H(e + 82) = 0xF;
    *W(e + 96) = (uint32_t)S16(e + 18);
    ARG(0) = e; c->r[5] = 2; c->r[31] = 0x0888311Cu; f_08883A20(c);
    effect_end(c);
}

/* (x): with the part +5 set 0x08882E68; else unless the 0x092E1228 +151 flag is set 0x08883A80;
 * with it the flag -1, the part 1, the speeds -0x40000 / 0 / 0x78000 / -0x6000 and 0x08883A20
 * (n). */
static void effect_launch(Cpu *c, uint32_t n, uint32_t ra_pick, uint32_t ra_ab0, uint32_t ra_a20) {
    c->r[5] = *B(ARG(0) + 5);
    c->r[6] = 0x092E0000u;
    if (c->r[5] != 0) { ra20_pick(c, 0, f_08882E68, ra_pick, f_08882E68, ra_pick); return; }
    c->r[6] = 0x092E1228u;
    c->r[7] = (uint32_t)S8(c->r[6] + 151);
    c->r[5] += 1;
    if (c->r[7] == 0) { ra20_pick(c, 0, f_08883A80, ra_ab0, f_08883A80, ra_ab0); return; }
    uint32_t x = ARG(0);
    *B(x + 5) = (uint8_t)c->r[5];
    *B(c->r[6] + 151) = 0xFF;
    *W(x + 96) = 0xFFFC0000u;
    *W(x + 104) = 0;
    *W(x + 100) = 0x78000;
    c->r[6] = 0xFFFFA000u;
    *W(x + 108) = 0xFFFFA000u;
    c->r[5] = n;
    ra20_pick(c, 0, f_08883A20, ra_a20, f_08883A20, ra_a20);
}
SFA_FUNC(08883270, effect_launch_3) { effect_launch(c, 3, 0x088832F0u, 0x0888329Cu, 0x088832DCu); }
SFA_FUNC(0888338C, effect_launch_6) { effect_launch(c, 6, 0x0888340Cu, 0x088833B8u, 0x088833F8u); }

/* (e, p): an effect on p's spot facing away from it: +112 the 0x08883B50 (8) entry, +84 its +38,
 * 0x08883B08, 0x088215C4. */
SFA_FUNC(0888344C, effect_facing_away) {
    effect_begin(c, 2, 7, 0x0888346Cu);
    uint32_t e = c->r[17], p = c->r[16];
    *H(e + 18) = (uint16_t)S16(p + 18);
    ARG(0) = 8;
    c->r[5] = (uint32_t)S16(p + 132);
    *H(e + 22) = (uint16_t)c->r[5];
    c->r[31] = 0x08883494u; f_08883B50(c);
    ARG(0) = e + 0x70;
    *W(ARG(0)) = c->r[2];
    *B(e + 11) = (uint8_t)(*B(p + 11) ^ 1);
    c->r[5] = (uint32_t)S16(*W(e + 112) + 38);
    *H(e + 84) = (uint16_t)c->r[5];
    ARG(0) = e; c->r[31] = 0x088834BCu; f_08883B08(c);
    ARG(0) = e; c->r[31] = 0x088834C4u; f_088215C4(c);
    effect_end(c);
}

/* (x): a hit (+75) sets the step 1 with the speeds (vx, vy, ax -0x8000, ay -0x6000) and action
 * `act`; else the +77 clear and 0x08861848. */
static void hit_launch(Cpu *c, uint32_t vx, uint32_t vy, uint32_t act, uint32_t ra_act, uint32_t ra_flag, uint32_t ra_run) {
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    uint32_t x = frame_x_in(c);
    if ((int32_t)c->r[5] < 0) {
        *B(x + 7) = 1;
        *W(x + 96) = vx;
        *W(x + 104) = 0xFFFF8000u;
        *W(x + 100) = vy;
        *W(x + 108) = 0xFFFFA000u;
        c->r[5] = act;
        call_x(c, x, f_088616EC, ra_act);
    } else {
        if (S8(x + 77) != 0) { *B(x + 77) = 0; call_x(c, x, f_0887E14C, ra_flag); }
        call_x(c, x, f_08861848, ra_run);
    }
    frame_x_out(c);
}
SFA_FUNC(088EF774, hit_launch_17) { hit_launch(c, 0x80000, 0x90000, 0x17, 0x088EF7C0u, 0x088EF7E0u, 0x088EF7E8u); }
SFA_FUNC(088F369C, hit_launch_18) { hit_launch(c, 0xB0000, 0xA0000, 0x18, 0x088F36E8u, 0x088F3708u, 0x088F3710u); }
SFA_FUNC(088F82C4, hit_launch_45) { hit_launch(c, 0x80000, 0x90000, 0x45, 0x088F8310u, 0x088F8330u, 0x088F8338u); }

/* (x): step 0: a hit (+75) sets the step 1 with action 0x1B, else the +77 clear and
 * 0x08861848; later a hit runs 0x0886469C, else 0x08861848. */
SFA_FUNC(08930D68, step0_hit_1b) {
    uint32_t x = frame_x_in(c);
    c->r[5] = *B(x + 7);
    int32_t hit = S8(x + 75);
    if (c->r[5] != 0) {
        if (hit < 0) call_x(c, x, f_0886469C, 0x08930DDCu);
        else call_x(c, x, f_08861848, 0x08930DECu);
    } else if (hit < 0) {
        *B(x + 7) = 1;
        c->r[5] = 0x1B;
        call_x(c, x, f_088616EC, 0x08930D9Cu);
    } else {
        if (S8(x + 77) != 0) { *B(x + 77) = 0; call_x(c, x, f_0887E14C, 0x08930DBCu); }
        call_x(c, x, f_08861848, 0x08930DC4u);
    }
    frame_x_out(c);
}

/* (x): with the 0x092E1228 flags +37 and +78 clear, 0x088768F0 and 0x089419F0; a hit (+75) then
 * ends it (steps 2, 0, 0, 0, 0x08941964), else 0x08821384; then 0x08821424. */
SFA_FUNC(089417EC, idle_run_or_hit_end) {
    c->r[5] = 0x092E1228u;
    c->r[6] = (uint32_t)S8(c->r[5] + 37);
    c->r[5] = (uint32_t)S8(c->r[5] + 78);
    uint32_t x = frame_x_in(c);
    if ((c->r[6] | c->r[5]) == 0) {
        call_x(c, x, f_088768F0, 0x08941820u);
        call_x(c, x, f_089419F0, 0x08941828u);
        if (S8(x + 75) < 0) {
            *B(x + 4) = 2;
            *B(x + 5) = 0;
            *B(x + 6) = 0;
            *B(x + 7) = 0;
            call_x(c, x, f_08941964, 0x0894186Cu);
            frame_x_out(c);
            return;
        }
        call_x(c, x, f_08821384, 0x0894183Cu);
    }
    call_x(c, x, f_08821424, 0x08941844u);
    frame_x_out(c);
}

/* (x): by the part +5, 0x0895AB60 (set) or 0x0895AAE4. */
SFA_FUNC(0895AAA8, pick_5_5aae4) {
    c->r[5] = *B(ARG(0) + 5);
    ra20_pick(c, c->r[5] != 0, f_0895AAE4, 0x0895AAC4u, f_0895AB60, 0x0895AAD8u);
}

/* (x): step 0: a hit (+75) steps on with +696 cleared and action 1, else the +77 clear and
 * 0x08861848; later a hit runs 0x0886469C, else 0x08861848. */
SFA_FUNC(0895EBCC, step0_hit_action1) {
    uint32_t x = frame_x_in(c);
    c->r[5] = *B(x + 7);
    int32_t hit = S8(x + 75);
    if (c->r[5] != 0) {
        if (hit < 0) call_x(c, x, f_0886469C, 0x0895EC44u);
        else call_x(c, x, f_08861848, 0x0895EC54u);
    } else if (hit < 0) {
        *B(x + 7) = (uint8_t)(c->r[5] + 1);
        *B(x + 696) = 0;
        c->r[5] = 1;
        call_x(c, x, f_088616EC, 0x0895EC04u);
    } else {
        if (S8(x + 77) != 0) { *B(x + 77) = 0; call_x(c, x, f_0887E14C, 0x0895EC24u); }
        call_x(c, x, f_08861848, 0x0895EC2Cu);
    }
    frame_x_out(c);
}

/* (x): the direction +78 from 0x089600F4, stepped by 2 away from its flipped 0x20 half when it
 * comes back the same; 0x08960130 (x, +78), and the facing +11 by the x speed +96's sign. */
SFA_FUNC(0896006C, direction_78_turn) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    uint32_t x = c->r[16];
    c->r[5] = (uint32_t)S8(x + 78);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = (c->r[5] ^ 0x20) & 0xFF;
    c->r[31] = 0x08960090u; f_089600F4(c);
    uint32_t d = c->r[2];
    c->r[5] = c->r[17] & 0x20;
    if (c->r[17] == (d & 0xFF)) d = (c->r[5] == 0 ? d + 2 : d - 2) & 0xFF;
    *B(x + 78) = (uint8_t)d;
    ARG(0) = x; c->r[5] = (uint32_t)S8(x + 78);
    c->r[31] = 0x089600C8u; f_08960130(c);
    *B(x + 11) = (int32_t)*W(x + 96) >= 0 ? 1 : 0;
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (x): 0x0897FD50; landing (+22 above the floor +132) sets the floor as +20's height, clears +73
 * and +235, runs 0x0887C614, +197 2 and action 0x11; else 0x08861848. */
SFA_FUNC(0897F4FC, land_action_11) {
    uint32_t x = frame_x_in(c);
    call_x(c, x, f_0897FD50, 0x0897F510u);
    c->r[5] = (uint32_t)S16(x + 22);
    int32_t floor = S16(x + 132);
    if (S16(x + 22) < floor) {
        *W(x + 20) = (uint32_t)floor << 16;
        *B(x + 73) = 0;
        *B(x + 235) = 0;
        call_x(c, x, f_0887C614, 0x0897F558u);
        *B(x + 197) = 2;
        c->r[5] = 0x11;
        call_x(c, x, f_0886163C, 0x0897F56Cu);
    } else call_x(c, x, f_08861848, 0x0897F57Cu);
    frame_x_out(c);
}

SFA_FUNC(089AB6FC, hit_launch_45_b) { hit_launch(c, 0x80000, 0x90000, 0x45, 0x089AB748u, 0x089AB768u, 0x089AB770u); }

/* (x): the part +5 on, +1 0, +135 -1, +82 5, then 0x089D6BF0. */
SFA_FUNC(089D6BB8, part_on_then_6bf0) {
    c->r[29] -= 0x20;
    *B(ARG(0) + 5) = (uint8_t)(*B(ARG(0) + 5) + 1);
    c->r[7] = 0xFFFFFFFFu;
    *B(ARG(0) + 1) = 0;
    c->r[6] = 5;
    *B(ARG(0) + 135) = 0xFF;
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = 5;
    c->r[31] = 0x089D6BE4u; f_089D6BF0(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (x, p): p's +2 at x's +119 limit or more steps +4 on; under it 0x089DB558 (part set) or
 * 0x089DB494 (x, p), then 0x08821424. */
SFA_FUNC(089DB414, limit119_step4) {
    uint32_t x = ARG(0), p = c->r[5];
    int under = S16(p + 2) < (int32_t)*B(x + 119);
    frame_x_in(c);
    ARG(0) = p;
    if (!under) { *B(x + 4) = (uint8_t)(*B(x + 4) + 1); frame_x_out(c); return; }
    c->r[5] = p;
    if (*B(x + 5) != 0) call_x(c, x, f_089DB558, 0x089DB47Cu);
    else call_x(c, x, f_089DB494, 0x089DB46Cu);
    call_x(c, x, f_08821424, 0x089DB484u);
    frame_x_out(c);
}

/* (x, p): p's +2 at x's +119 limit or more ends it (+4 2); under it the part 0 0x089DC544, part
 * 1 0x089DC578 (x, p), then 0x088215C4. */
SFA_FUNC(089DC4BC, limit119_parts_b) {
    uint32_t x = ARG(0), p = c->r[5];
    int under = S16(p + 2) < (int32_t)*B(x + 119);
    frame_x_in(c);
    ARG(0) = p;
    if (!under) { *B(x + 4) = 2; frame_x_out(c); return; }
    uint32_t part = *B(x + 5);
    c->r[5] = p;
    c->r[6] = 1;
    if (part == 0) call_x(c, x, f_089DC544, 0x089DC504u);
    else if (part == 1) call_x(c, x, f_089DC578, 0x089DC51Cu);
    call_x(c, x, f_088215C4, 0x089DC524u);
    frame_x_out(c);
}

/* (ch, pa, pb): channel ch's +8 / +12 in 32-step units into *pa / *pb (0x089EAF80 / 0x089EAF94
 * / 0x089EAF18): 0, 0x80440005 or 0x8044000A. */
SFA_FUNC(089EAEAC, channel_steps_pair) {
    c->r[2] = 0x80440000u;
    c->r[3] = 0x80440005u;
    if (!(ARG(0) < 8)) { c->r[2] = c->r[3]; return; }
    c->r[3] = 0x8044000Au;
    if (c->r[5] == 0 || c->r[6] == 0) { c->r[2] = c->r[3]; return; }
    int64_t m = (int64_t)(int32_t)ARG(0) * 0x4C;
    c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
    c->r[7] = 0x08E70000u;
    c->r[11] = 0x08E72AE4u;
    c->r[10] = c->lo;
    c->r[9] = c->r[10] + c->r[11];
    int32_t v = (int32_t)*W(c->r[9] + 8);
    c->r[3] = (uint32_t)v;
    c->r[12] = v < 128;
    if (v <= 0) { f_089EAF94(c); return; }
    c->r[11] = (uint32_t)(v >> 31);
    if (v < 128) { f_089EAF80(c); return; }
    int32_t w = v - 1;
    *W(c->r[5]) = (uint32_t)((w + (int32_t)((uint32_t)(w >> 31) >> 27)) >> 5);
    f_089EAF18(c);
}
