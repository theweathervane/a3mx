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
void f_0880ABD4(Cpu *c); void f_08821368(Cpu *c); void f_08821424(Cpu *c); void f_088215C4(Cpu *c);
void f_08821AA8(Cpu *c); void f_08821F58(Cpu *c); void f_0883DF50(Cpu *c); void f_0886163C(Cpu *c);
void f_088616EC(Cpu *c); void f_08861724(Cpu *c); void f_08861848(Cpu *c); void f_0886469C(Cpu *c);
void f_0886B68C(Cpu *c); void f_0886DC78(Cpu *c); void f_08876520(Cpu *c); void f_088768F0(Cpu *c);
void f_0887E14C(Cpu *c); void f_0887F578(Cpu *c); void f_0887FB60(Cpu *c); void f_08880660(Cpu *c);
void f_08883858(Cpu *c); void f_08883910(Cpu *c); void f_08883A20(Cpu *c); void f_08883B10(Cpu *c);
void f_088A131C(Cpu *c); void f_088A13BC(Cpu *c); void f_088D3A30(Cpu *c); void f_088F6F9C(Cpu *c);
void f_088F7094(Cpu *c); void f_088FC6B8(Cpu *c); void f_08912B60(Cpu *c); void f_08912BD0(Cpu *c);
void f_08923D3C(Cpu *c); void f_08923D84(Cpu *c); void f_08923EE0(Cpu *c); void f_08923F70(Cpu *c);
void f_0892B188(Cpu *c); void f_0892E17C(Cpu *c); void f_0892E198(Cpu *c); void f_0892E358(Cpu *c);
void f_0892E3A8(Cpu *c); void f_08932EA8(Cpu *c); void f_08939F50(Cpu *c); void f_08939FEC(Cpu *c);
void f_0893A0E0(Cpu *c); void f_0893A158(Cpu *c); void f_08940C00(Cpu *c); void f_08940C50(Cpu *c);
void f_08940D48(Cpu *c); void f_089418E4(Cpu *c); void f_0894192C(Cpu *c); void f_08947420(Cpu *c);
void f_0894743C(Cpu *c); void f_08947584(Cpu *c); void f_0894C730(Cpu *c); void f_0894C908(Cpu *c);
void f_0894DFA0(Cpu *c); void f_08956F1C(Cpu *c); void f_0895A684(Cpu *c); void f_0895FE60(Cpu *c);
void f_0895FE7C(Cpu *c); void f_0895FED0(Cpu *c); void f_0895FF08(Cpu *c); void f_0895FF6C(Cpu *c);
void f_0896000C(Cpu *c); void f_0899DF78(Cpu *c); void f_089BF4E0(Cpu *c); void f_089CF2B4(Cpu *c);
void f_089D28B4(Cpu *c); void f_089D6C68(Cpu *c); void f_089E0B64(Cpu *c); void f_089E8EE8(Cpu *c);
void f_089ED0A8(Cpu *c); void f_089ED9B0(Cpu *c); void f_089F1C68(Cpu *c); void f_089F2794(Cpu *c);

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

/* (x): the menu's 0x0883DF50 (3); once the +10 count reaches 2 the 0x089E0B64 fade to black,
 * 0x08821F58, 0x0880ABD4, the page +6 on and +18 1. */
SFA_FUNC(0883B11C, menu_fade_out) {
    uint32_t x = frame_x_in(c);
    ARG(0) = 3; c->r[31] = 0x0883B134u; f_0883DF50(c);
    if (!((int32_t)*H(x + 10) < 2)) {
        ARG(0) = 0xFF000000u; c->r[5] = ARG(0); c->r[6] = ARG(0);
        c->r[31] = 0x0883B150u; f_089E0B64(c);
        c->r[31] = 0x0883B158u; f_08821F58(c);
        c->r[31] = 0x0883B160u; f_0880ABD4(c);
        *H(x + 6) = (uint16_t)(*H(x + 6) + 1);
        c->r[5] = 1;
        *H(x + 18) = 1;
    } else ARG(0) = 0xFF000000u;
    frame_x_out(c);
}

/* (x): a hit (+75) steps on, takes the facing from +697 and runs 0x08880660 and action 0x1A;
 * else 0x08861848. */
SFA_FUNC(0885F428, hit_turn_action_1a) {
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    uint32_t x = frame_x_in(c);
    if (c->r[5] & 0x80) {
        uint32_t s = *B(x + 7);
        c->r[5] = (uint32_t)S8(x + 697);
        *B(x + 7) = (uint8_t)(s + 1);
        *B(x + 11) = (uint8_t)c->r[5];
        call_x(c, x, f_08880660, 0x0885F464u);
        c->r[5] = 0x1A;
        call_x(c, x, f_08861724, 0x0885F470u);
    } else call_x(c, x, f_08861848, 0x0885F480u);
    frame_x_out(c);
}

/* (x): the +82 count down; past 0 the round +5 on, +82 7 and 0x0887F578, else 0x0887FB60. */
SFA_FUNC(0887F634, round_count_down) {
    c->r[5] = ARG(0) + 0x52;
    c->r[6] = (uint32_t)S8(c->r[5]) - 1;
    *B(c->r[5]) = (uint8_t)c->r[6];
    c->r[6] &= 0x80;
    int past = c->r[6] != 0;
    if (past) {
        c->r[6] = *B(ARG(0) + 5) + 1;
        c->r[7] = 7;
        *B(ARG(0) + 5) = (uint8_t)c->r[6];
        *B(c->r[5]) = 7;
    }
    ra20_pick(c, !past, f_0887F578, 0x0887F670u, f_0887FB60, 0x0887F684u);
}

/* (e, p): an effect's set-up: 0x08883858 (e, p, kind), 0x08883B10 (e, p, k2), 0x08883910 (e,
 * size), 0x08883A20 (e, n). */
static void effect_setup(Cpu *c, uint32_t kind, uint32_t k2, uint32_t size, uint32_t n, uint32_t ra) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    c->r[16] = c->r[5];
    c->r[17] = ARG(0);
    *W(c->r[29] + 24) = c->r[31];
    c->r[6] = kind; c->r[31] = ra; f_08883858(c);
    ARG(0) = c->r[17]; c->r[5] = c->r[16];
    c->r[6] = k2; c->r[31] = ra + 0x10; f_08883B10(c);
    ARG(0) = c->r[17];
    c->r[5] = size; c->r[31] = ra + 0x1C; f_08883910(c);
    ARG(0) = c->r[17];
    c->r[5] = n; c->r[31] = ra + 0x28; f_08883A20(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}
SFA_FUNC(08882D38, effect_setup_3_7_28_4) { effect_setup(c, 3, 7, 0x28, 4, 0x08882D58u); }
SFA_FUNC(08882F3C, effect_setup_2_7_30_4) { effect_setup(c, 2, 7, 0x30, 4, 0x08882F5Cu); }
SFA_FUNC(08883214, effect_setup_2_4_28_2) { effect_setup(c, 2, 4, 0x28, 2, 0x08883234u); }
SFA_FUNC(08883330, effect_setup_2_7_28_5) { effect_setup(c, 2, 7, 0x28, 5, 0x08883350u); }

/* (a, b): 0x088A131C (a, b) when a's +6 is clear, else 0x088A13BC (a, b). */
SFA_FUNC(088A12C8, pick_by_6) {
    uint32_t a = ARG(0), b = c->r[5];
    c->r[7] = *H(a + 6);
    ARG(0) = a; c->r[5] = b; c->r[6] = b;
    ra20_pick(c, c->r[7] != 0, f_088A131C, 0x088A12F4u, f_088A13BC, 0x088A1310u);
}

/* (x): a hit (+75) steps on with action 0x18; else a +77 is cleared through 0x0887E14C and
 * 0x08861848 runs. */
SFA_FUNC(088F066C, hit_action_18) {
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    uint32_t x = frame_x_in(c);
    if ((int32_t)c->r[5] < 0) {
        *B(x + 7) = (uint8_t)(*B(x + 7) + 1);
        c->r[5] = 0x18;
        call_x(c, x, f_088616EC, 0x088F069Cu);
    } else {
        if (S8(x + 77) != 0) { *B(x + 77) = 0; call_x(c, x, f_0887E14C, 0x088F06BCu); }
        call_x(c, x, f_08861848, 0x088F06C4u);
    }
    frame_x_out(c);
}
/* (x): a hit (+75) runs 0x0886469C; else the same +77 clear and 0x08861848. */
SFA_FUNC(088F9104, hit_6469c) {
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    uint32_t x = frame_x_in(c);
    if ((int32_t)c->r[5] < 0) call_x(c, x, f_0886469C, 0x088F9124u);
    else {
        if (S8(x + 77) != 0) { *B(x + 77) = 0; call_x(c, x, f_0887E14C, 0x088F9144u); }
        call_x(c, x, f_08861848, 0x088F914Cu);
    }
    frame_x_out(c);
}

/* The landing step: with +73 set the step bytes +4..+7 become 1, 0, 3, 1. */
static void land_steps(uint32_t x) {
    if (S8(x + 73) == 0) return;
    *B(x + 4) = 1;
    *B(x + 5) = 0;
    *B(x + 6) = 3;
    *B(x + 7) = 1;
}
/* (x): the +82 timer down; at 0 the landing steps and 0x0886DC78, else 0x08861848. */
static void timer82_land(Cpu *c, uint32_t ra_land, uint32_t ra_run) {
    c->r[6] = (uint32_t)S16(ARG(0) + 82) - 1;
    c->r[7] = c->r[6] << 16;
    c->r[5] = (uint32_t)((int32_t)c->r[7] >> 16);
    *H(ARG(0) + 82) = (uint16_t)c->r[6];
    int done = c->r[5] == 0;
    if (done) {
        c->r[5] = (uint32_t)S8(ARG(0) + 73);
        land_steps(ARG(0));
        if (c->r[5] != 0) { c->r[5] = 1; c->r[6] = 3; } else c->r[5] = 1;
    }
    ra20_pick(c, done, f_08861848, ra_run, f_0886DC78, ra_land);
}
SFA_FUNC(088F0828, timer82_land_a) { timer82_land(c, 0x088F0884u, 0x088F0850u); }
SFA_FUNC(088F4A58, timer82_land_b) { timer82_land(c, 0x088F4AA0u, 0x088F4AB4u); }
SFA_FUNC(088FB5DC, timer82_land_c) { timer82_land(c, 0x088FB624u, 0x088FB638u); }
SFA_FUNC(08904478, timer82_land_d) { timer82_land(c, 0x089044C0u, 0x089044D4u); }

/* (x): +82 down by 0x100; when its high byte runs out the landing steps (step 1 first) and
 * 0x0886DC78, else 0x08861848. */
SFA_FUNC(088FF1E4, timer82_hi_land) {
    *H(ARG(0) + 82) = (uint16_t)(S16(ARG(0) + 82) - 0x100);
    c->r[5] = (uint32_t)S16(ARG(0) + 82) & 0xFF00;
    int done = c->r[5] == 0;
    if (done) {
        c->r[5] = (uint32_t)S8(ARG(0) + 73);
        if (c->r[5] != 0) {
            *B(ARG(0) + 7) = 1;
            *B(ARG(0) + 4) = 1;
            *B(ARG(0) + 5) = 0;
            *B(ARG(0) + 6) = 3;
            c->r[5] = 3;
        } else c->r[5] = 1;
    }
    ra20_pick(c, done, f_08861848, 0x088FF210u, f_0886DC78, 0x088FF240u);
}

/* (x): 0x088F7094 on the 2P side +373 with +386 clear and +491's 0x8, else 0x088F6F9C. */
SFA_FUNC(088F6F44, side_flag8_pick_b) {
    int b = S8(ARG(0) + 373) != 0 && S8(ARG(0) + 386) == 0 && (S8(ARG(0) + 491) & 8) != 0;
    c->r[5] = (uint32_t)S8(ARG(0) + 373);
    if (c->r[5] != 0) {
        c->r[5] = (uint32_t)S8(ARG(0) + 386);
        if (c->r[5] == 0) c->r[5] = (uint32_t)S8(ARG(0) + 491) & 8;
    }
    ra20_pick(c, !b, f_088F7094, 0x088F6F7Cu, f_088F6F9C, 0x088F6F90u);
}

/* (x, owner): a child's start: +4 1, the owner's +86, +164, +24, side +338 (into +3), +12, +13,
 * +14 copied, +78 cleared and +82 0x22, then 0x088FC6B8. */
SFA_FUNC(088FC654, child_start_copy) {
    uint32_t x = ARG(0), o = c->r[5];
    c->r[29] -= 0x20;
    *B(x + 4) = 1;
    *H(x + 86) = *H(o + 86);
    *W(x + 164) = *W(o + 164);
    *H(x + 24) = *H(o + 24);
    *B(x + 3) = (uint8_t)S8(o + 338);
    *B(x + 12) = (uint8_t)S8(o + 12);
    *B(x + 13) = *B(o + 13);
    c->r[6] = *B(o + 14);
    *B(x + 78) = 0;
    c->r[7] = 0x22;
    *B(x + 14) = (uint8_t)c->r[6];
    *W(c->r[29] + 16) = c->r[31];
    *H(x + 82) = 0x22;
    c->r[31] = 0x088FC6ACu; f_088FC6B8(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (x): a negative +77 sets the step 1 (0x0887E14C) and the throw speeds 0xA0000 / -0x8000 /
 * 0x80000 / -0x6000; then 0x08861848. */
SFA_FUNC(08906D44, throw_start_speeds) {
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    uint32_t x = frame_x_in(c);
    if ((int32_t)c->r[5] < 0) {
        *B(x + 7) = 1;
        call_x(c, x, f_0887E14C, 0x08906D6Cu);
        *W(x + 96) = 0xA0000;
        *W(x + 104) = 0xFFFF8000u;
        *W(x + 100) = 0x80000;
        *W(x + 108) = 0xFFFFA000u;
    }
    call_x(c, x, f_08861848, 0x08906D94u);
    frame_x_out(c);
}

/* (x): a +77 is cleared and steps on (0x0887E14C); then 0x08861848. */
SFA_FUNC(08907B48, flag77_step_run) {
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    uint32_t x = frame_x_in(c);
    if (c->r[5] != 0) {
        uint32_t s = *B(x + 7);
        *B(x + 77) = 0;
        *B(x + 7) = (uint8_t)(s + 1);
        call_x(c, x, f_0887E14C, 0x08907B88u);
        call_x(c, x, f_08861848, 0x08907B90u);
    } else call_x(c, x, f_08861848, 0x08907B68u);
    frame_x_out(c);
}

SFA_FUNC(08907CB0, timer82_land_e) { timer82_land(c, 0x08907D0Cu, 0x08907CD8u); }
SFA_FUNC(08911EE0, timer82_land_f) { timer82_land(c, 0x08911F3Cu, 0x08911F08u); }
SFA_FUNC(08916E8C, timer82_land_g) { timer82_land(c, 0x08916EE8u, 0x08916EB4u); }
SFA_FUNC(08927F88, timer82_land_h) { timer82_land(c, 0x08927FE4u, 0x08927FB0u); }
SFA_FUNC(0892BF40, timer82_land_i) { timer82_land(c, 0x0892BF9Cu, 0x0892BF68u); }
SFA_FUNC(08930B28, timer82_land_j) { timer82_land(c, 0x08930B70u, 0x08930B84u); }

/* (x): without a +77 0x08912B60; with one it is cleared and 0x0886B68C (0x5D) picks 0x08912BD0
 * (set) or 0x08912B60. */
SFA_FUNC(08912AF8, flag77_check_5d) {
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    uint32_t x = frame_x_in(c);
    if (c->r[5] == 0) call_x(c, x, f_08912B60, 0x08912B18u);
    else {
        *B(x + 77) = 0;
        c->r[5] = 0x5D;
        call_x(c, x, f_0886B68C, 0x08912B30u);
        if (c->r[2] != 0) call_x(c, x, f_08912BD0, 0x08912B40u);
        else call_x(c, x, f_08912B60, 0x08912B50u);
    }
    frame_x_out(c);
}

/* (x): the first step +7 sets it (0x0887E14C); later a hit (+75) runs 0x0886469C, else
 * 0x08861848. */
SFA_FUNC(08916C38, first_step_or_hit) {
    c->r[5] = *B(ARG(0) + 7);
    int later = c->r[5] != 0;
    c->r[5] += 1;
    if (!later) {
        *B(ARG(0) + 7) = (uint8_t)c->r[5];
        ra20_pick(c, 0, f_0887E14C, 0x08916C54u, f_0887E14C, 0x08916C54u);
        return;
    }
    c->r[5] = (uint32_t)S8(ARG(0) + 75) & 0x80;
    ra20_pick(c, c->r[5] == 0, f_0886469C, 0x08916C78u, f_08861848, 0x08916C8Cu);
}

/* (x): unless 0x08923F70 says so, x moves (+16 by +96, +96 by +104), 0x088768F0 and
 * 0x08923EE0; then 0x088215C4. */
static void fall_unless_23f70(Cpu *c, uint32_t ra) {
    uint32_t x = frame_x_in(c);
    call_x(c, x, f_08923F70, ra);
    if (c->r[2] == 0) {
        uint32_t v = *W(x + 96), a = *W(x + 104);
        *W(x + 16) = *W(x + 16) + v;
        *W(x + 96) = v + a;
        call_x(c, x, f_088768F0, ra + 0x2C);
        call_x(c, x, f_08923EE0, ra + 0x34);
    }
    call_x(c, x, f_088215C4, ra + 0x3C);
    frame_x_out(c);
}
SFA_FUNC(08923C74, fall_unless_a) { fall_unless_23f70(c, 0x08923C88u); }
SFA_FUNC(08923E48, fall_unless_b) { fall_unless_23f70(c, 0x08923E5Cu); }

/* (x): with the 0x092E1228 flags +37 and +78 clear, 0x08923D84 (x's +6 set) or 0x08923D3C;
 * then 0x088215C4. */
SFA_FUNC(08923CD4, idle_pick_6) {
    c->r[5] = 0x092E1228u;
    c->r[6] = (uint32_t)S8(c->r[5] + 37);
    c->r[5] = (uint32_t)S8(c->r[5] + 78);
    uint32_t x = frame_x_in(c);
    if ((c->r[6] | c->r[5]) == 0) {
        if (*B(x + 6) != 0) call_x(c, x, f_08923D84, 0x08923D24u);
        else call_x(c, x, f_08923D3C, 0x08923D14u);
    }
    call_x(c, x, f_088215C4, 0x08923D2Cu);
    frame_x_out(c);
}

/* (x, s1 the other): the three-in-a-row move by its step +3: 0 the hit (when the other's frame
 * +1 is set: the -40 / 0x3C push, 0x0887E14C, action 0x13, step on, both +127 / +605 0xD), 1 a
 * +75 0x40 hit (action 0x23, +82 0x48, step on), 2 the +82 wait (action 0xB at 0, step on), 3 a
 * +75 0x80 hit ends it (steps 1, 0, 0, 0, +591 cleared, action 0); then the +127 countdown,
 * 0x08861848 at 0. */
SFA_FUNC(0892552C, three_in_a_row_steps) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    uint32_t x = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    uint32_t s = *B(x + 3);
    c->r[17] = *W(x + 92);
    uint32_t y = c->r[17];
    if (s == 0) {
        if (*B(*W(y + 296) + 1) != 0) {
            ARG(0) = x; c->r[5] = 0xFFFFFFD8u; c->r[6] = 0x3C;
            c->r[31] = 0x089255A0u; f_088D3A30(c);
            call_x(c, x, f_0887E14C, 0x089255A8u);
            c->r[5] = 0x13;
            call_x(c, x, f_088616EC, 0x089255B4u);
            *B(x + 3) = (uint8_t)(*B(x + 3) + 1);
            *B(x + 127) = 0xD;
            *B(y + 127) = 0xD;
            *B(x + 605) = 0xD;
            *B(y + 605) = 0xD;
        }
    } else if (s == 1) {
        if (S8(x + 75) & 0x40) {
            c->r[5] = 0x23;
            call_x(c, x, f_0886163C, 0x089255ECu);
            uint32_t st = *B(x + 3);
            *H(x + 82) = 0x48;
            *B(x + 3) = (uint8_t)(st + 1);
        }
    } else if (s == 2) {
        int32_t t = S16(x + 82) - 1;
        *H(x + 82) = (uint16_t)t;
        if ((int16_t)t <= 0) {
            c->r[5] = 0xB;
            call_x(c, x, f_0886163C, 0x08925628u);
            *B(x + 3) = (uint8_t)(*B(x + 3) + 1);
        }
    } else if (s == 3) {
        if (S8(x + 75) & 0x80) {
            *B(x + 4) = 1;
            *B(x + 5) = 0;
            *B(x + 6) = 0;
            *B(x + 7) = 0;
            *B(x + 591) = 0;
            c->r[5] = 0;
            call_x(c, x, f_0886163C, 0x08925680u);
            c->r[16] = *W(c->r[29] + 16);
            c->r[17] = *W(c->r[29] + 20);
            c->r[31] = *W(c->r[29] + 24);
            c->r[29] += 0x20;
            return;
        }
    }
    int32_t w = S8(x + 127);
    if (w != 0) *B(x + 127) = (uint8_t)(w - 1);
    else call_x(c, x, f_08861848, 0x08925658u);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (x): a hit (+75) runs 0x0886469C; else a +77 is cleared through 0x0887E14C and 0x0892B188,
 * then 0x08861848. */
SFA_FUNC(0892B438, hit_or_flag77_b188) {
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    uint32_t x = frame_x_in(c);
    if ((int32_t)c->r[5] < 0) call_x(c, x, f_0886469C, 0x0892B458u);
    else {
        if (S8(x + 77) != 0) {
            *B(x + 77) = 0;
            call_x(c, x, f_0887E14C, 0x0892B478u);
            call_x(c, x, f_0892B188, 0x0892B480u);
        }
        call_x(c, x, f_08861848, 0x0892B488u);
    }
    frame_x_out(c);
}

/* (x): 0x0892E17C picks 0x0892E198; else a hit (+75) the next routine, otherwise 0x08861848. */
static void e17c_pick(Cpu *c, void (*hit)(Cpu *), uint32_t ra) {
    uint32_t x = frame_x_in(c);
    call_x(c, x, f_0892E17C, ra);
    if (c->r[2] != 0) call_x(c, x, f_0892E198, ra + 0x10);
    else if (S8(x + 75) < 0) call_x(c, x, hit, ra + 0x28);
    else call_x(c, x, f_08861848, ra + 0x38);
    frame_x_out(c);
}
SFA_FUNC(0892D110, e17c_pick_e3a8) { e17c_pick(c, f_0892E3A8, 0x0892D124u); }
SFA_FUNC(0892D244, e17c_pick_e358) { e17c_pick(c, f_0892E358, 0x0892D258u); }

/* (x): a hit (+75) steps on with action 0x1A; else the +77 clear and 0x08861848. */
SFA_FUNC(08930BC4, hit_action_1a) {
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    uint32_t x = frame_x_in(c);
    if ((int32_t)c->r[5] < 0) {
        *B(x + 7) = (uint8_t)(*B(x + 7) + 1);
        c->r[5] = 0x1A;
        call_x(c, x, f_088616EC, 0x08930BF4u);
    } else {
        if (S8(x + 77) != 0) { *B(x + 77) = 0; call_x(c, x, f_0887E14C, 0x08930C14u); }
        call_x(c, x, f_08861848, 0x08930C1Cu);
    }
    frame_x_out(c);
}

/* (x): a hit (+75) takes action 0x32 or, by 0x08821368's low bits, 0x33; then 0x08932EA8. */
SFA_FUNC(08932BF8, hit_action_32_33) {
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    uint32_t x = c->r[16];
    if ((int32_t)c->r[5] < 0) {
        c->r[17] = 0x32;
        c->r[31] = 0x08932C1Cu; f_08821368(c);
        if ((c->r[2] & 3) == 0) c->r[17] = 0x33;
        c->r[5] = c->r[17] & 0xFFFF;
        call_x(c, x, f_0886163C, 0x08932C34u);
    }
    call_x(c, x, f_08932EA8, 0x08932C3Cu);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (x): with the 0x092E1228 flags +37 and +78 clear, `set` (x's +6 set) or `clear`; then
 * `after`. */
static void idle_pick(Cpu *c, void (*clear)(Cpu *), uint32_t ra_c, void (*set)(Cpu *), uint32_t ra_s,
                      void (*after)(Cpu *), uint32_t ra_a) {
    c->r[5] = 0x092E1228u;
    c->r[6] = (uint32_t)S8(c->r[5] + 37);
    c->r[5] = (uint32_t)S8(c->r[5] + 78);
    uint32_t x = frame_x_in(c);
    if ((c->r[6] | c->r[5]) == 0) {
        if (*B(x + 6) != 0) call_x(c, x, set, ra_s);
        else call_x(c, x, clear, ra_c);
    }
    call_x(c, x, after, ra_a);
    frame_x_out(c);
}
SFA_FUNC(08939EE8, idle_pick_39f50) { idle_pick(c, f_08939F50, 0x08939F28u, f_08939FEC, 0x08939F38u, f_08821424, 0x08939F40u); }
SFA_FUNC(0893A078, idle_pick_3a0e0) { idle_pick(c, f_0893A0E0, 0x0893A0B8u, f_0893A158, 0x0893A0C8u, f_08821424, 0x0893A0D0u); }
SFA_FUNC(08940B98, idle_pick_40c00_a) { idle_pick(c, f_08940C00, 0x08940BD8u, f_08940C50, 0x08940BE8u, f_08821424, 0x08940BF0u); }
SFA_FUNC(08940CE0, idle_pick_40c00_b) { idle_pick(c, f_08940C00, 0x08940D20u, f_08940D48, 0x08940D30u, f_08821424, 0x08940D38u); }
SFA_FUNC(0894187C, idle_pick_418e4) { idle_pick(c, f_089418E4, 0x089418BCu, f_0894192C, 0x089418CCu, f_08876520, 0x089418D4u); }

/* (x): by +692 (4: 0x08947420, 5: 0x0894743C), then 0x08947584 and 0x08861848. */
SFA_FUNC(089473C0, mode692_run) {
    uint32_t x = frame_x_in(c);
    int32_t m = S8(x + 692);
    c->r[5] = m == 4 ? 4 : 5;
    if (m == 4) call_x(c, x, f_08947420, 0x089473E8u);
    else if (m == 5) call_x(c, x, f_0894743C, 0x08947400u);
    call_x(c, x, f_08947584, 0x08947408u);
    call_x(c, x, f_08861848, 0x08947410u);
    frame_x_out(c);
}

/* (x): +192 2 runs 0x0894DFA0; else +193 picks 0x0894C908 (set) or 0x0894C730. */
SFA_FUNC(0894C6D4, pick_192_193) {
    c->r[5] = (uint32_t)S8(ARG(0) + 192);
    c->r[6] = 2;
    if (c->r[5] == 2) { ra20_pick(c, 0, f_0894DFA0, 0x0894C6F4u, f_0894DFA0, 0x0894C6F4u); return; }
    c->r[5] = (uint32_t)S8(ARG(0) + 193);
    ra20_pick(c, c->r[5] != 0, f_0894C730, 0x0894C710u, f_0894C908, 0x0894C724u);
}

SFA_FUNC(08951F58, timer82_land_k) { timer82_land(c, 0x08951FA0u, 0x08951FB4u); }
SFA_FUNC(08964BB8, timer82_land_l) { timer82_land(c, 0x08964C14u, 0x08964BE0u); }

/* (x): a child's next part: +4 on, the owner's (+88) +24, side +338 (into +3), +12, +13, +14
 * copied, +78 cleared, then 0x08956F1C. */
SFA_FUNC(08956EC8, child_next_copy) {
    uint32_t x = ARG(0);
    c->r[29] -= 0x20;
    c->r[6] = *W(x + 88);
    uint32_t o = c->r[6];
    *B(x + 4) = (uint8_t)(*B(x + 4) + 1);
    *H(x + 24) = *H(o + 24);
    *B(x + 3) = (uint8_t)S8(o + 338);
    *B(x + 12) = (uint8_t)S8(o + 12);
    *B(x + 13) = *B(o + 13);
    c->r[5] = *B(o + 14);
    *B(x + 78) = 0;
    *W(c->r[29] + 16) = c->r[31];
    *B(x + 14) = (uint8_t)c->r[5];
    c->r[31] = 0x08956F10u; f_08956F1C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (x): 0x0895A684; a rise that turned (+100 negative) steps on with the speeds 0 / 0 / 0 /
 * -0x7000; without a +77 then 0x08861848. */
SFA_FUNC(08959298, rise_top_step) {
    uint32_t x = frame_x_in(c);
    call_x(c, x, f_0895A684, 0x089592ACu);
    if ((int32_t)*W(x + 100) < 0) {
        uint32_t s = *B(x + 7);
        *W(x + 100) = 0;
        *B(x + 7) = (uint8_t)(s + 1);
        *W(x + 104) = 0;
        *W(x + 96) = 0;
        *W(x + 108) = 0xFFFF9000u;
    }
    if (S8(x + 77) == 0) call_x(c, x, f_08861848, 0x089592ECu);
    frame_x_out(c);
}

/* (x): the byte timer +82 down; at 0 the landing (+4 1 with +73 set; +5 0, +6 3, +7 1) and
 * 0x0886DC78, else 0x08861848. */
SFA_FUNC(0895D010, timer82b_land) {
    c->r[5] = ARG(0) + 0x52;
    c->r[6] = (uint32_t)S8(c->r[5]) - 1;
    *B(c->r[5]) = (uint8_t)c->r[6];
    int done = (int8_t)c->r[6] == 0;
    if (done) {
        c->r[6] = (uint32_t)S8(ARG(0) + 73);
        c->r[5] = 1;
        if (c->r[6] != 0) *B(ARG(0) + 4) = 1;
        c->r[6] = 3;
        *B(ARG(0) + 5) = 0;
        *B(ARG(0) + 6) = 3;
        *B(ARG(0) + 7) = 1;
    }
    ra20_pick(c, done, f_08861848, 0x0895D040u, f_0886DC78, 0x0895D06Cu);
}

/* (x): a hit (+75) sets the step 1, clears +123 and takes action 2; else the +77 clear and
 * 0x08861848. */
SFA_FUNC(0895D378, hit_action_2) {
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    uint32_t x = frame_x_in(c);
    if ((int32_t)c->r[5] < 0) {
        *B(x + 7) = 1;
        *B(x + 123) = 0;
        c->r[5] = 2;
        call_x(c, x, f_088616EC, 0x0895D3A8u);
    } else {
        if (S8(x + 77) != 0) { *B(x + 77) = 0; call_x(c, x, f_0887E14C, 0x0895D3C8u); }
        call_x(c, x, f_08861848, 0x0895D3D0u);
    }
    frame_x_out(c);
}

/* (x): `check` negative runs `neg`; else 0x0895FED0 negative runs 0x0895FF6C (x, 1, 0). */
static void check_then(Cpu *c, void (*check)(Cpu *), int le, void (*neg)(Cpu *), uint32_t ra) {
    uint32_t x = frame_x_in(c);
    call_x(c, x, check, ra);
    int32_t r = (int32_t)c->r[2];
    if (le ? r > 0 : r < 0) call_x(c, x, neg, ra + 0x10);
    else {
        call_x(c, x, f_0895FED0, ra + 0x20);
        if ((int32_t)c->r[2] < 0) {
            ARG(0) = x; c->r[5] = 1; c->r[6] = 0;
            c->r[31] = ra + 0x34; f_0895FF6C(c);
        } else ARG(0) = x;
    }
    frame_x_out(c);
}
SFA_FUNC(0895FD58, check_fe60) { check_then(c, f_0895FE60, 0, f_0895FF08, 0x0895FD6Cu); }
SFA_FUNC(0895FE08, check_fe7c) { check_then(c, f_0895FE7C, 1, f_0896000C, 0x0895FE1Cu); }

/* (x): the +82 timer down; past 0 the part +6 on, +82 3, 0x0887E14C and action 0x16. */
SFA_FUNC(08962180, timer82_part_on) {
    c->r[5] = (uint32_t)S16(ARG(0) + 82) - 1;
    uint32_t x = frame_x_in(c);
    *H(x + 82) = (uint16_t)c->r[5];
    if ((int16_t)c->r[5] < 0) {
        *B(x + 6) = (uint8_t)(*B(x + 6) + 1);
        *H(x + 82) = 3;
        call_x(c, x, f_0887E14C, 0x089621C8u);
        c->r[5] = 0x16;
        call_x(c, x, f_088616EC, 0x089621D4u);
    }
    frame_x_out(c);
}

/* (x): the +82 timer down; at 0 +4 1 (with +73 set), +5 0, +6 3, +7 1 and 0x0886DC78, else
 * 0x08861848. */
SFA_FUNC(08967B44, timer82_land_m) {
    c->r[6] = (uint32_t)S16(ARG(0) + 82) - 1;
    c->r[7] = c->r[6] << 16;
    c->r[5] = (uint32_t)((int32_t)c->r[7] >> 16);
    *H(ARG(0) + 82) = (uint16_t)c->r[6];
    int done = c->r[5] == 0;
    if (done) {
        c->r[6] = (uint32_t)S8(ARG(0) + 73);
        c->r[5] = 1;
        if (c->r[6] != 0) *B(ARG(0) + 4) = 1;
        c->r[6] = 3;
        *B(ARG(0) + 5) = 0;
        *B(ARG(0) + 6) = 3;
        *B(ARG(0) + 7) = 1;
    }
    ra20_pick(c, done, f_08861848, 0x08967B6Cu, f_0886DC78, 0x08967B9Cu);
}

/* (x): a hit (+75) steps on with action `act`; else the +77 clear and 0x08861848. */
static void hit_action(Cpu *c, uint32_t act, uint32_t ra_act, uint32_t ra_flag, uint32_t ra_run) {
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    uint32_t x = frame_x_in(c);
    if ((int32_t)c->r[5] < 0) {
        *B(x + 7) = (uint8_t)(*B(x + 7) + 1);
        c->r[5] = act;
        call_x(c, x, f_088616EC, ra_act);
    } else {
        if (S8(x + 77) != 0) { *B(x + 77) = 0; call_x(c, x, f_0887E14C, ra_flag); }
        call_x(c, x, f_08861848, ra_run);
    }
    frame_x_out(c);
}
SFA_FUNC(0896ED88, hit_action_3d) { hit_action(c, 0x3D, 0x0896EDB8u, 0x0896EDD8u, 0x0896EDE0u); }
SFA_FUNC(0899F8B0, hit_action_3a) { hit_action(c, 0x3A, 0x0899F8E0u, 0x0899F900u, 0x0899F908u); }
SFA_FUNC(089BD598, hit_action_48) { hit_action(c, 0x48, 0x089BD5C8u, 0x089BD5E8u, 0x089BD5F0u); }

/* (x): a hit (+75) runs 0x0886469C; else the +77 clear and 0x08861848. */
SFA_FUNC(089AC588, hit_6469c_b) {
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    uint32_t x = frame_x_in(c);
    if ((int32_t)c->r[5] < 0) call_x(c, x, f_0886469C, 0x089AC5A8u);
    else {
        if (S8(x + 77) != 0) { *B(x + 77) = 0; call_x(c, x, f_0887E14C, 0x089AC5C8u); }
        call_x(c, x, f_08861848, 0x089AC5D0u);
    }
    frame_x_out(c);
}

SFA_FUNC(08973D24, timer82_land_n) { timer82_land(c, 0x08973D80u, 0x08973D4Cu); }
SFA_FUNC(0897D748, timer82_land_o) { timer82_land(c, 0x0897D7A4u, 0x0897D770u); }
SFA_FUNC(0898AAE0, timer82_land_p) { timer82_land(c, 0x0898AB3Cu, 0x0898AB08u); }
SFA_FUNC(0899F4CC, timer82_land_q) { timer82_land(c, 0x0899F528u, 0x0899F4F4u); }
SFA_FUNC(089A395C, timer82_land_r) { timer82_land(c, 0x089A39B8u, 0x089A3984u); }
SFA_FUNC(089A65C0, timer82_land_s) { timer82_land(c, 0x089A6608u, 0x089A661Cu); }
SFA_FUNC(089AE964, timer82_land_t) { timer82_land(c, 0x089AE9ACu, 0x089AE9C0u); }
SFA_FUNC(089B6DE4, timer82_land_u) { timer82_land(c, 0x089B6E40u, 0x089B6E0Cu); }
SFA_FUNC(089BD4D4, timer82_land_v) { timer82_land(c, 0x089BD530u, 0x089BD4FCu); }

/* (x): a +77 clears, steps on (0x0887E14C) and sets the x speed +96 to +-0x80000 by the facing
 * +11; then 0x08861848. */
SFA_FUNC(0897D7E4, flag77_step_speed) {
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    uint32_t x = frame_x_in(c);
    if (c->r[5] != 0) {
        uint32_t s = *B(x + 7);
        *B(x + 77) = 0;
        *B(x + 7) = (uint8_t)(s + 1);
        call_x(c, x, f_0887E14C, 0x0897D814u);
        c->r[5] = *B(x + 11);
        *W(x + 96) = 0x80000;
        if (c->r[5] == 0) *W(x + 96) = 0xFFF80000u;
    }
    call_x(c, x, f_08861848, 0x0897D834u);
    frame_x_out(c);
}

/* (x): a hit (+75) takes the facing from +697 and runs 0x0886469C; else the +77 clear and
 * 0x08861848. */
SFA_FUNC(0897D9D8, hit_turn_6469c) {
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    uint32_t x = frame_x_in(c);
    if (c->r[5] & 0x80) {
        c->r[5] = (uint32_t)S8(x + 697);
        *B(x + 11) = (uint8_t)c->r[5];
        call_x(c, x, f_0886469C, 0x0897DA08u);
    } else {
        if (S8(x + 77) != 0) { *B(x + 77) = 0; call_x(c, x, f_0887E14C, 0x0897DA24u); }
        call_x(c, x, f_08861848, 0x0897DA2Cu);
    }
    frame_x_out(c);
}

/* (x): +82 down by 0x100; when its high byte runs out the landing (step 1 first) and
 * 0x0886DC78, else 0x08861848. */
SFA_FUNC(0899B8B4, timer82_hi_land_b) {
    *H(ARG(0) + 82) = (uint16_t)(S16(ARG(0) + 82) - 0x100);
    c->r[5] = (uint32_t)S16(ARG(0) + 82) & 0xFF00;
    int done = c->r[5] == 0;
    if (done) {
        c->r[5] = (uint32_t)S8(ARG(0) + 73);
        if (c->r[5] != 0) {
            *B(ARG(0) + 7) = 1;
            *B(ARG(0) + 4) = 1;
            *B(ARG(0) + 5) = 0;
            *B(ARG(0) + 6) = 3;
            c->r[5] = 3;
        } else c->r[5] = 1;
    }
    ra20_pick(c, done, f_08861848, 0x0899B8E0u, f_0886DC78, 0x0899B910u);
}

/* (x): the step on, action `act`, x +18 moved 0x20 away from the 2P side +337, +282 and +591
 * set, then the next routine. */
static void step_on_action_shift(Cpu *c, uint32_t act, void (*then)(Cpu *), uint32_t ra) {
    uint32_t x = frame_x_in(c);
    *B(x + 7) = (uint8_t)(*B(x + 7) + 1);
    c->r[5] = act;
    call_x(c, x, f_0886163C, ra);
    c->r[5] = (uint32_t)S8(x + 337);
    int32_t px = S16(x + 18);
    *H(x + 18) = (uint16_t)(c->r[5] != 0 ? px - 0x20 : px + 0x20);
    *B(x + 282) = 1;
    *B(x + 591) = 1;
    call_x(c, x, then, ra + 0x34);
    frame_x_out(c);
}
SFA_FUNC(0899DF10, step_on_32_shift) { step_on_action_shift(c, 0x32, f_0899DF78, 0x0899DF34u); }
SFA_FUNC(089BF478, step_on_38_shift) { step_on_action_shift(c, 0x38, f_089BF4E0, 0x089BF49Cu); }

/* (x): a +77 is cleared through 0x0887E14C; then a hit (+75) runs 0x0886469C, else
 * 0x08861848. */
SFA_FUNC(089A3A60, flag77_then_hit) {
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    uint32_t x = frame_x_in(c);
    if (c->r[5] != 0) { *B(x + 77) = 0; call_x(c, x, f_0887E14C, 0x089A3A84u); }
    if (S8(x + 75) < 0) call_x(c, x, f_0886469C, 0x089A3A98u);
    else call_x(c, x, f_08861848, 0x089A3AA8u);
    frame_x_out(c);
}

SFA_FUNC(089C2B08, hit_action_24) { hit_action(c, 0x24, 0x089C2B38u, 0x089C2B58u, 0x089C2B60u); }
SFA_FUNC(089C2F14, hit_action_2c) { hit_action(c, 0x2C, 0x089C2F44u, 0x089C2F64u, 0x089C2F6Cu); }
SFA_FUNC(089C98C0, hit_action_41) { hit_action(c, 0x41, 0x089C98F0u, 0x089C9910u, 0x089C9918u); }
SFA_FUNC(089C2E50, timer82_land_w) { timer82_land(c, 0x089C2EACu, 0x089C2E78u); }
SFA_FUNC(089C965C, timer82_land_x) { timer82_land(c, 0x089C96B8u, 0x089C9684u); }

/* (x, p): unless p's +2 is under x's +118 limit (0 for none), x's part +5 on and 0x089CF2B4
 * (x, p). */
SFA_FUNC(089CF254, limit118_next) {
    uint32_t x = ARG(0), p = c->r[5];
    c->r[29] -= 0x20;
    c->r[6] = *B(x + 118);
    *W(c->r[29] + 16) = c->r[31];
    int32_t lim = (int32_t)c->r[6];
    if (lim == 0 || !(S16(p + 2) < lim)) {
        *B(x + 5) = (uint8_t)(*B(x + 5) + 1);
        ARG(0) = x; c->r[5] = p; c->r[6] = p;
        c->r[31] = 0x089CF2A8u; f_089CF2B4(c);
    } else { ARG(0) = p; c->r[5] = x; }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (x): the +127 wait; at 0 0x08821AA8 and 0x089D28B4, the part +5 on with a +77. */
SFA_FUNC(089D269C, wait127_then) {
    uint32_t x = frame_x_in(c);
    int32_t w = S8(x + 127);
    if (w != 0) *B(x + 127) = (uint8_t)(w - 1);
    else {
        call_x(c, x, f_08821AA8, 0x089D26C8u);
        call_x(c, x, f_089D28B4, 0x089D26D0u);
        if (S8(x + 77) != 0) *B(x + 5) = (uint8_t)(*B(x + 5) + 1);
    }
    frame_x_out(c);
}

/* (x, p): p's +2 under x's +136 runs 0x089D6C68 (x, p); else the part +5 on, +1 1 and
 * 0x088215C4. */
SFA_FUNC(089D6D70, limit136_or_next) {
    uint32_t x = ARG(0), p = c->r[5];
    int under = S16(p + 2) < S8(x + 136);
    if (under) {
        c->r[6] = p; ARG(0) = x; c->r[5] = p;
        ra20_pick(c, 0, f_089D6C68, 0x089D6DCCu, f_089D6C68, 0x089D6DCCu);
        return;
    }
    c->r[5] = x;
    *B(x + 5) = (uint8_t)(*B(x + 5) + 1);
    c->r[6] = 1;
    *B(x + 1) = 1;
    ARG(0) = x;
    ra20_pick(c, 0, f_088215C4, 0x089D6DB0u, f_088215C4, 0x089D6DB0u);
}

/* Tail of the primitive list (s0 the context, a2 its position): the 0xD3 state word (t3 << 10 |
 * t2 << 9 | t5 << 8 | 1), 0x089E8EE8 (the context, 6, 0x1280011C, a3, 0, t1), then a closing
 * 0xD3000000; s0 and ra restored, the 0x10 frame popped. */
SFA_FUNC(089E9588, list_primitive_d3_tail) {
    uint32_t ctx = c->r[16], p = c->r[6];
    *W(p) = (c->r[11] << 10 | c->r[10] << 9 | c->r[13] << 8) | 0xD3000001u;
    c->r[13] = p + 4;
    *W(ctx + 8) = p + 4;
    ARG(0) = ctx; c->r[5] = 6; c->r[6] = 0x1280011Cu; c->r[8] = 0;
    c->r[31] = 0x089E95CCu; f_089E8EE8(c);
    c->r[10] = *W(ctx + 8);
    c->r[31] = *W(c->r[29] + 4);
    c->r[11] = 0xD3000000u;
    c->r[8] = c->r[10] + 4;
    *W(ctx + 8) = c->r[8];
    c->r[16] = *W(c->r[29]);
    *W(c->r[10]) = 0xD3000000u;
    c->r[29] += 0x10;
}

/* The channel table at 0x08E72AE4 (0x4C each). */
static uint32_t channel_at(Cpu *c, uint32_t ch) {
    int64_t m = (int64_t)(int32_t)ch * 0x4C;
    c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
    return c->lo + 0x08E72AE4u;
}
/* (ch, a, b): channel ch's +8 / +12 set (each up to 0x1000): 0, 0x80440005 (bad channel) or
 * 0x8044000A. */
SFA_FUNC(089EAF9C, channel_range_set) {
    uint32_t r = 0x80440005u;
    if (ARG(0) < 8) {
        r = 0x8044000Au;
        if (c->r[5] < 0x1001 && c->r[6] < 0x1001) {
            uint32_t e = channel_at(c, ARG(0));
            r = 0;
            *W(e + 12) = c->r[6];
            *W(e + 8) = c->r[5];
        }
    }
    c->r[7] = r;
    c->r[2] = r;
}
/* (ch, pa, pb): channel ch's +8 / +12 into *pa / *pb. */
SFA_FUNC(089EAFF8, channel_range_get) {
    uint32_t r = 0x80440005u;
    if (ARG(0) < 8) {
        r = 0x8044000Au;
        if (c->r[5] != 0 && c->r[6] != 0) {
            uint32_t e = channel_at(c, ARG(0));
            r = 0;
            *W(c->r[5]) = *W(e + 8);
            *W(c->r[6]) = *W(e + 12);
        }
    }
    c->r[7] = r;
    c->r[2] = r;
}
/* (ch, m): channel ch's mode (1 or 2) in the low byte of +24. */
SFA_FUNC(089EB700, channel_mode_set) {
    uint32_t r = 0x80440005u;
    if (ARG(0) < 8) {
        r = 0x80440008u;
        if (c->r[5] - 1 < 2) {
            uint32_t e = channel_at(c, ARG(0));
            r = 0;
            *W(e + 24) = (*W(e + 24) & 0xFFFFFF00u) | c->r[5];
        }
    }
    c->r[6] = r;
    c->r[2] = r;
}
/* (ch): a taken channel ch has its 0x08E72D44 twin's +28 cleared and +24's 0x140000 set. */
SFA_FUNC(089EB760, channel_release_mark) {
    uint32_t r = 0x80440005u;
    if (ARG(0) < 8) {
        uint32_t e = channel_at(c, ARG(0));
        r = 0;
        if (*W(e + 28) != 0) {
            *W(c->lo + 0x08E72D44u + 28) = 0;
            *W(e + 24) |= 0x140000;
        }
    }
    c->r[5] = r;
    c->r[2] = r;
}

/* (a, n): while the voice state at 0x08AD80D0 is set and n is under 0x4000, 0x089F2794 (a,
 * 0x089ED0A8 (a, n)); else 0x80450001 / 0x8054000A. */
SFA_FUNC(089EE00C, voice_size_call) {
    c->r[29] -= 0x10;
    *W(c->r[29]) = c->r[16];
    *W(c->r[29] + 4) = c->r[31];
    c->r[16] = ARG(0);
    c->r[6] = 0x80450001u;
    if (*W(0x08AD80D0u) != 0xFFFFFFFFu) {
        c->r[6] = 0x8054000Au;
        if (c->r[5] < 0x4000) {
            c->r[31] = 0x089EE04Cu; f_089ED0A8(c);
            c->r[5] = c->r[2];
            ARG(0) = c->r[16]; c->r[31] = 0x089EE058u; f_089F2794(c);
            c->r[6] = c->r[2];
        }
    }
    c->r[31] = *W(c->r[29] + 4);
    c->r[16] = *W(c->r[29]);
    c->r[2] = c->r[6];
    c->r[29] += 0x10;
}

/* (): every one of the 32 voices stopped (0x089ED9B0 (v, 0), 0x089F1C68 (v)): 0, or 0x80450001
 * while the voice state at 0x08AD80D0 is unset. */
SFA_FUNC(089EE0E8, voices_stop_all) {
    c->r[29] -= 0x10;
    *W(c->r[29] + 4) = c->r[31];
    *W(c->r[29]) = c->r[16];
    ARG(0) = 0x80450001u;
    if (*W(0x08AD80D0u) != 0xFFFFFFFFu) {
        for (c->r[16] = 0; c->r[16] < 0x20;) {
            ARG(0) = c->r[16]; c->r[5] = 0;
            c->r[31] = 0x089EE11Cu; f_089ED9B0(c);
            ARG(0) = c->r[16]; c->r[16] += 1;
            c->r[31] = 0x089EE128u; f_089F1C68(c);
        }
        ARG(0) = 0;
    }
    c->r[31] = *W(c->r[29] + 4);
    c->r[16] = *W(c->r[29]);
    c->r[2] = ARG(0);
    c->r[29] += 0x10;
}

/* The sequence slots at 0x08E74308 (129): slot n's entry, or 0 for a bad or empty slot. */
static uint32_t seq_slot_at(uint32_t n) {
    if (!(n < 0x81)) return 0;
    return *W(0x08E74308u + (n << 2));
}
/* (n): a slot in state 2 moved to 1: 0, 0x80540007 or 0x8054000C. */
SFA_FUNC(089EF688, seq_slot_state_1) {
    uint32_t s = seq_slot_at(ARG(0)), r = 0x80540007u;
    if (s) {
        r = 0x8054000Cu;
        if (*B(s) == 2) { *B(s) = 1; r = 0; }
    }
    c->r[5] = r;
    c->r[2] = r;
}
/* (n, bit): bit (under 16) of slot n's +44 cleared. */
SFA_FUNC(089EFDE4, seq_slot_bit_clear) {
    uint32_t s = seq_slot_at(ARG(0)), r = 0x80540007u;
    if (s) {
        r = 0x8054000Au;
        if (c->r[5] < 16) { *W(s + 44) &= ~(1u << c->r[5]); r = 0; }
    }
    c->r[6] = r;
    c->r[2] = r;
}
/* (n, v): the low half of slot n's +44 set to v. */
SFA_FUNC(089EFE48, seq_slot_44_low) {
    uint32_t s = seq_slot_at(ARG(0)), r = 0x80540007u;
    if (s) { *W(s + 44) = (*W(s + 44) & 0xFFFF0000u) | (c->r[5] & 0xFFFF); r = 0; }
    c->r[6] = r;
    c->r[2] = r;
}

/* (n): the +1 byte of sound bank n (0x08E74534, 0x68 each, under the 0x08E74508 count), or
 * 0x80450001 (no sound state at 0x08AD81EC) / 0x80540011. */
SFA_FUNC(089F2844, bank_byte1) {
    uint32_t r = 0x80450001u;
    if (*W(0x08AD81ECu) != 0xFFFFFFFFu) {
        r = 0x80540011u;
        if (ARG(0) < *W(0x08E74508u)) {
            int64_t m = (int64_t)(int32_t)ARG(0) * 0x68;
            c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
            r = (uint32_t)S8(c->lo + 0x08E74534u + 1);
        }
    }
    c->r[5] = r;
    c->r[2] = r;
}
