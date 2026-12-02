/* Small leaves under the characters' move steps: starts and their states, steps with a speed, a pull and
 * an animation, the meter's checks and costs, CPU scripts by vitality, throws standing and counters.
 * Most run under moves no test scenario plays; checked with the snapshot test.
 */
#include "../object/step.h"
#include "../guest_mem.h"

#define GAME           0x08E75910u

void rt_call_indirect(Cpu *c, uint32_t addr);
void f_088EF4B8(Cpu *c);
void f_088616EC(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_08876998(Cpu *c);
void f_08861674(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_0886A2F4(Cpu *c);
void f_0886AE58(Cpu *c);
void f_08822EAC(Cpu *c);
void f_0886163C(Cpu *c);
void f_0893D900(Cpu *c);
void f_0886DC3C(Cpu *c);
void f_08863114(Cpu *c);
void f_088D2D14(Cpu *c);
void f_088D605C(Cpu *c);
void f_08869FEC(Cpu *c);
void f_0886E3CC(Cpu *c);
void f_0890EF5C(Cpu *c);
void f_0886DEC8(Cpu *c);

/* A step handler called as the PSP code calls it: (subject, the handler) in a0 / a1, s0 the subject (the
   handlers read it there), behind a frame of its own that keeps the return address. */
static void step_call(Cpu *c, uint32_t handler, gaddr subject, uint32_t s0) {
    uint32_t back = c->r[31], keep = c->r[16];
    c->r[29] -= 0x20;
    c->r[16] = s0;
    ARG(0) = subject; ARG(1) = handler;
    rt_call_indirect(c, handler);
    c->r[29] += 0x20;
    c->r[16] = keep; c->r[31] = back;
}

/* The state bytes +4..+7 of a move's start. */
static void state(gaddr o, uint32_t a, uint32_t b, uint32_t d, uint32_t e) {
    *B(o + 4) = (uint8_t)a; *B(o + 5) = (uint8_t)b; *B(o + 6) = (uint8_t)d; *B(o + 7) = (uint8_t)e;
}

/* The speeds and their changes: across (+96, +104) and upright (+100, +108). */
static void speeds(gaddr o, uint32_t vx, uint32_t ax, uint32_t vy, uint32_t ay) {
    *W(o + 96) = vx; *W(o + 104) = ax; *W(o + 100) = vy; *W(o + 108) = ay;
}

/* A projectile's step with a pull across (+104), turned by its facing (+11), an animation and
   0x088D2D14. */
static void step_pull_anim(Cpu *c, uint32_t step, uint32_t pull, uint32_t anim, uint32_t back) {
    gaddr o = ARG(0);
    *B(o + 7) = (uint8_t)step;
    uint8_t facing = *B(o + 11);
    *W(o + 104) = pull;
    if (facing == 0) *W(o + 104) = 0 - *W(o + 104);
    ARG(0) = o; ARG(1) = anim; f_088616EC(c);
    ARG(0) = o; f_088D2D14(c);
}

/* (fighter): move 3's start (state 1 / 0 / 7 / 0, +235 set) and 0x088EF4B8. */
SFA_FUNC(088EE9E0, move_3_start_ee9e0) {
    gaddr o = ARG(0);
    state(o, 1, 0, 7, 0);
    *B(o + 236) = 3;
    *B(o + 235) = 1;
    ARG(1) = 3; ARG(2) = 1;
    f_088EF4B8(c);
}

/* (fighter): step 6, falling by 0x5800 a frame from rest, +235 set, with the animation 10. */
SFA_FUNC(08910BE0, step_6_drop_anim_a) {
    gaddr o = ARG(0);
    *B(o + 7) = 6;
    speeds(o, 0, 0, 0, 0xFFFFA800u);
    *B(o + 235) = 1;
    ARG(1) = 0xA; f_088616EC(c);
}

/* (fighter): half the speed across, the meter by 1, and the animation 0x39. */
SFA_FUNC(08934D08, halve_speed_anim_39) {
    gaddr o = ARG(0);
    *W(o + 96) = (uint32_t)((int32_t)*W(o + 96) >> 1);
    ARG(0) = o; ARG(1) = 1; f_0886CA2C(c);
    ARG(0) = o; ARG(1) = 0x39; f_088616EC(c);
}

/* (fighter): step 7, the meter by 4, and the animation 0x1B. */
SFA_FUNC(0895DD5C, step_7_meter_anim_1b) {
    gaddr o = ARG(0);
    *B(o + 7) = 7;
    ARG(0) = o; ARG(1) = 4; f_0886CA2C(c);
    ARG(0) = o; ARG(1) = 0x1B; f_088616EC(c);
}

/* (fighter): whether the meter (+366) holds a super's cost by the choice (+386: 0x30 for 0, 0x90 for
   -1, else 0x48) with +251 clear. No frame. */
SFA_FUNC(088D3218, meter_holds_cost) {
    gaddr o = ARG(0);
    int32_t choice = S8(o + 386);
    int32_t cost = choice == 0 ? 0x30 : choice == -1 ? 0x90 : 0x48;
    RETURN(!(S16(o + 366) < cost) && S8(o + 251) == 0);
}

/* (fighter): a counter's state: 1 / 0 / 7 / 0, +235 set, +696 / +127 cleared, the opponent's +127 =
   0x15, +573 = 0x19 and +777 set. No frame. */
SFA_FUNC(088D3514, counter_state_15) {
    gaddr o = ARG(0), other = *W(o + 92);
    state(o, 1, 0, 7, 0);
    *B(o + 235) = 1; *B(o + 696) = 0; *B(o + 127) = 0;
    *B(other + 127) = 0x15;
    *B(o + 573) = 0x19; *B(o + 777) = 1;
}

/* (fighter): the cpu's script (+128) from the list of its kind (+346, the table 0x08A6A630) by its
   vitality (+112), then 0x08876998. */
SFA_FUNC(0892926C, cpu_script_by_kind) {
    gaddr o = ARG(0);
    gaddr list = *W(0x08A6A630u + (uint32_t)(S8(o + 346) << 2));
    uint32_t script = *W(list + (uint32_t)(S16(o + 112) << 2));
    *W(o + 128) = script;
    f_08876998(c);
}

/* (fighter): step 5, back at 0.5 and up at 8.0 with gravity 0.5, and the animation 9 + strength. */
SFA_FUNC(0895D85C, step_5_hop_back) {
    gaddr o = ARG(0);
    *B(o + 7) = 5;
    *W(o + 96) = 0xFFFF8000u; *W(o + 104) = 0;
    int32_t strength = S8(o + 194);
    *W(o + 100) = 0x80000; *W(o + 108) = 0xFFFF8000u;
    ARG(1) = (uint32_t)(strength + 9) & 0xFFFF; f_088616EC(c);
}

/* (fighter): the animation 15 + strength (0x08861674); the heavy one starts step 2 at 9.0 across,
   slowing by 0.5. */
SFA_FUNC(0890F88C, anim_f_by_strength) {
    gaddr o = ARG(0);
    uint32_t anim = (uint32_t)(S8(o + 194) + 0xF) & 0xFFFF;
    if (anim == 0x11) { *B(o + 7) = 2; *W(o + 96) = 0x90000; *W(o + 104) = 0xFFFF8000u; }
    ARG(1) = anim; f_08861674(c);
}

/* (fighter): the step's handler (+7 into the table 0x08A6BF34), then 0x0886DDCC. */
SFA_FUNC(0892E6BC, step_then_0886DDCC) {
    gaddr o = ARG(0);
    gaddr handler = *W(0x08A6BF34u + (uint32_t)*B(o + 7) * 4);
    step_call(c, handler, o, o);
    ARG(0) = o; f_0886DDCC(c);
}

/* (fighter): 1 for a choice below 0 with +193 set, the middle strength, and down held (+290 bit 2). */
SFA_FUNC(08934CC0, low_middle_check) {
    gaddr o = ARG(0);
    RETURN(S8(o + 386) < 0 && S8(o + 193) != 0 && S8(o + 194) == 1 && (*H(o + 290) & 4) != 0);
}

/* (fighter): the next step, the meter by 4, and the animation 0x1C + +78. */
SFA_FUNC(089385B8, next_step_meter_anim_1c) {
    gaddr o = ARG(0);
    *B(o + 7) = (uint8_t)(*B(o + 7) + 1);
    ARG(0) = o; ARG(1) = 4; f_0886CA2C(c);
    ARG(0) = o; ARG(1) = (uint32_t)(S8(o + 78) + 0x1C) & 0xFFFF; f_088616EC(c);
}

/* (fighter, kind): 0x0886A2F4 (fighter, 0); then, unless the opponent crouches (+696), the throw
   check 0x0886AE58 (fighter, opponent, kind), else 0. A frame keeping s0, s1. */
SFA_FUNC(0886B058, throw_check_standing) {
    gaddr o = ARG(0); uint32_t kind = ARG(1);
    ARG(0) = o; ARG(1) = 0; f_0886A2F4(c);
    gaddr other = *W(o + 92);
    RETURN(0);
    if (S8(other + 696) == 0) { ARG(0) = o; ARG(1) = other; ARG(2) = kind; f_0886AE58(c); }
}

/* (fighter): step 20 with +656 = 0x15, a new object of kind 0x18 / 3 owned by the fighter, and the
   cue 0x41. */
SFA_FUNC(08925138, step_20_spawn_18) {
    gaddr o = ARG(0);
    *B(o + 7) = 0x14; *B(o + 656) = 0x15;
    ARG(0) = 0x18; ARG(1) = 3; f_08822EAC(c);
    if (c->r[2] != 0) *W(c->r[2] + 88) = o;
    ARG(0) = o; ARG(1) = 0x41; f_0886163C(c);
}

/* (fighter): move 0's start facing the opponent (state 1 / 0 / 7 / 0), +78 the other way, +0x3BC =
   2, and 0x0893D900. */
SFA_FUNC(0893D8AC, move_0_start_3d8ac) {
    gaddr o = ARG(0);
    int8_t facing = S8(o + 697);
    *B(o + 4) = 1; *B(o + 5) = 0; *B(o + 11) = (uint8_t)facing; *B(o + 6) = 7;
    uint8_t now = *B(o + 11);
    *B(o + 7) = 0; *B(o + 236) = 0;
    *B(o + 78) = (uint8_t)(now ^ 1);
    ARG(1) = 2; ARG(2) = o + 0x3B8;
    *B(o + 0x3B8 + 4) = 2;
    f_0893D900(c);
}

/* (fighter): a new object of kind 0x27 / 0 owned by the fighter; +0x390 stays 1 when there was no
   room for it. A frame keeping s0, s1. */
SFA_FUNC(0896F514, spawn_27_flag_390) {
    gaddr o = ARG(0);
    *B(o + 0x390) = 1;
    ARG(0) = 0x27; ARG(1) = 0; f_08822EAC(c);
    if (c->r[2] != 0) { *W(c->r[2] + 88) = o; *B(o + 0x390) = 0; }
}

/* (fighter): 0x0886DC3C, 31 further on by its facing, 0x08863114 and the animation 0x23. */
SFA_FUNC(0890FA58, shift_31_anim_23) {
    gaddr o = ARG(0);
    f_0886DC3C(c);
    uint32_t d = *B(o + 11) != 0 ? 0x1F : 0xFFE0;
    uint32_t x = (uint32_t)S16(o + 18) + d;
    *H(o + 18) = (uint16_t)x;
    ARG(0) = o; ARG(1) = x; f_08863114(c);
    ARG(0) = o; ARG(1) = 0x23; f_08861674(c);
}

SFA_FUNC(089BAA50, step_2_pull_back_anim_c) { step_pull_anim(c, 2, 0xFFFF8000u, 0xC, 0x089BAA90u); }

SFA_FUNC(089BD2B4, step_2_pull_anim_3c)     { step_pull_anim(c, 2, 0x8000, 0x3C, 0x089BD2F4u); }

SFA_FUNC(089BD364, step_4_pull_anim_40)     { step_pull_anim(c, 4, 0x8000, 0x40, 0x089BD3A4u); }

/* (fighter): the meter by the strength, and the animation 0x18 + strength (0x1B + with +193). */
SFA_FUNC(08936414, meter_anim_by_strength) {
    gaddr o = ARG(0);
    ARG(0) = o; ARG(1) = (uint32_t)(int32_t)S8(o + 194); f_0886CA2C(c);
    int32_t strength = S8(o + 194);
    if (S8(o + 193) == 0) { ARG(0) = o; ARG(1) = (uint32_t)(strength + 0x18) & 0xFFFF; f_08861674(c); }
    else { ARG(0) = o; ARG(1) = (uint32_t)(strength + 0x1B) & 0xFFFF; f_08861674(c); }
}

/* (to, from, n): to's +1 = n, and n + 1 entries of four byte columns copied (from +3, +6, +9, +12 to
   +2, +5, +8, +11), then 0x088D605C with the same arguments (behind a frame that keeps the return
   address, as its callee needs). */
SFA_FUNC(088D61F8, columns_copy) {
    gaddr to = ARG(0), from = ARG(1); uint32_t n = ARG(2);
    *B(to + 1) = (uint8_t)n;
    uint32_t i = 0;
    do {
        *B(to + i + 2) = (uint8_t)S8(from + i + 3);
        *B(to + i + 5) = (uint8_t)S8(from + i + 6);
        *B(to + i + 8) = (uint8_t)S8(from + i + 9);
        *B(to + i + 11) = (uint8_t)S8(from + i + 12);
        i++;
    } while (!(n < i));
    uint32_t back = c->r[31];
    c->r[29] -= 0x20;
    ARG(3) = i;
    f_088D605C(c);
    c->r[29] += 0x20;
    c->r[31] = back;
}

/* (fighter): +193 and +194 cleared; unless all three punches are down (+760 | +762), +193 goes up
   when 0x08869FEC fails. */
SFA_FUNC(088F78F0, strength_reset_check) {
    gaddr o = ARG(0);
    uint32_t b = (uint32_t)(*H(o + 760) | *H(o + 762));
    *B(o + 193) = 0; *B(o + 194) = 0;
    if ((b & 0x70) != 0x70) {
        ARG(0) = o; f_08869FEC(c);
        if (c->r[2] == 0) *B(o + 193) = (uint8_t)(S8(o + 193) + 1);
    }
}

/* (fighter): a leap: state 1 / 0 / 8 / 1 with move 1, in the air, 12.0 across slowing by 0.5 and 8.0
   up with gravity 0x6000, and the animation 0x1A. */
SFA_FUNC(089079EC, leap_start_anim_1a) {
    gaddr o = ARG(0);
    state(o, 1, 0, 8, 1);
    *B(o + 236) = 1; *B(o + 73) = 1;
    speeds(o, 0xC0000, 0xFFFF8000u, 0x80000, 0xFFFFA000u);
    ARG(1) = 0x1A; f_088616EC(c);
}

/* (fighter): the cpu's script (+128) by its vitality from the list of its kind (+346: 3, 4, others),
   then 0x08876998. */
SFA_FUNC(0892EF20, cpu_script_by_kind_3) {
    gaddr o = ARG(0);
    int32_t kind = S8(o + 346);
    gaddr list = kind == 3 ? 0x08A6AD68u : kind == 4 ? 0x08A6AF44u : 0x08A6B198u;
    int32_t vital = S16(o + 112);
    ARG(2) = o;
    *W(o + 128) = *W(list + (uint32_t)(vital << 2));
    ARG(0) = o; f_08876998(c);
}

/* (fighter): move 10's start facing the opponent: state 1 / 0 / 7 / 0, +235 and +196..+199 cleared,
   +127 cleared and the opponent's = 0x17, +573 = 0x1B, +777 set. No frame. */
SFA_FUNC(08935708, move_10_start) {
    gaddr o = ARG(0);
    *B(o + 236) = 0xA;
    *B(o + 4) = 1; *B(o + 5) = 0; *B(o + 6) = 7;
    int8_t facing = S8(o + 697);
    *B(o + 7) = 0; *B(o + 235) = 0; *B(o + 11) = (uint8_t)facing;
    *B(o + 196) = 0; *B(o + 197) = 0; *B(o + 198) = 0; *B(o + 199) = 0;
    gaddr other = *W(o + 92);
    *B(o + 127) = 0;
    *B(other + 127) = 0x17;
    *B(o + 573) = 0x1B; *B(o + 777) = 1;
}

/* (fighter): move 4's start facing the opponent (state 1 / 0 / 7 / 0, +235 cleared), and 0x0886E3CC
   (the opponent, a byte of 0x08A93D89 by strength, 4). */
SFA_FUNC(08984D38, move_4_start_84d38) {
    gaddr o = ARG(0);
    *B(o + 4) = 1; *B(o + 5) = 0;
    int8_t facing = S8(o + 697);
    *B(o + 6) = 7; *B(o + 7) = 0; *B(o + 11) = (uint8_t)facing; *B(o + 235) = 0;
    int32_t strength = S8(o + 194);
    *B(o + 236) = 4;
    gaddr other = *W(o + 92);
    uint32_t v = *B(0x08A93D88u + (uint32_t)strength + 1);
    ARG(2) = 4;
    ARG(0) = other; ARG(1) = v; f_0886E3CC(c);
}

/* (fighter): the heavy one with +0x334 = 7 takes the animation 0x22 (0x08861674); else 0x0890EF5C. */
SFA_FUNC(0890EE6C, anim_22_or_0890EF5C) {
    gaddr o = ARG(0);
    int32_t strength = S8(o + 194);
    if (strength != 2) { f_0890EF5C(c); }
    else if (S8(o + 0x334) != 7) { f_0890EF5C(c); }
    else { ARG(1) = 0x22; f_08861674(c); }
}

/* (fighter): move 7's counter start facing the opponent: state 1 / 0 / 7 / 0, +235 set, +696 / +127
   cleared, +573 = 0x1C, the opponent's +127 = 0x18, and the animation 5. */
SFA_FUNC(088FDA00, move_7_counter_start) {
    gaddr o = ARG(0);
    *B(o + 4) = 1; *B(o + 6) = 7; *B(o + 7) = 0; *B(o + 5) = 0;
    int8_t facing = S8(o + 697);
    *B(o + 236) = 7; *B(o + 11) = (uint8_t)facing; *B(o + 235) = 1; *B(o + 696) = 0; *B(o + 127) = 0;
    *B(o + 573) = 0x1C;
    *B(*W(o + 92) + 127) = 0x18;
    ARG(1) = 5; f_088616EC(c);
}

/* (fighter): the next step: 2.0 across and 4.0 up with gravity 0x5800, the meter by 7, the animation
   8 and 0x0886DEC8. */
SFA_FUNC(089108D4, next_step_hop_anim_8) {
    gaddr o = ARG(0);
    *B(o + 7) = (uint8_t)(*B(o + 7) + 1);
    speeds(o, 0x20000, 0, 0x40000, 0xFFFFA800u);
    ARG(0) = o; ARG(1) = 7; f_0886CA2C(c);
    ARG(0) = o; ARG(1) = 8; f_088616EC(c);
    ARG(0) = o; f_0886DEC8(c);
}

/* ---- more small leaves: states, steps by their tables, cues, CPU plans ---- */

void f_0886D678(Cpu *c);
void f_08868100(Cpu *c);
void f_088616EC(Cpu *c);
void f_0886163C(Cpu *c);
void f_089BB148(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_08861848(Cpu *c);

/* A call with the caller's arguments passed on. */
static void pass_on_main(Cpu *c, GuestFunc fn) { fn(c); }

/* The object's step +7 set and a cue. */
static void step_cue(Cpu *c, uint32_t step, uint32_t cue, GuestFunc fn) {
    *B(ARG(0) + 7) = (uint8_t)step;
    ARG(1) = cue; fn(c);
}

/* (object): the next state (+4 on); five copies of it. */
static void state_next(Cpu *c) {
    gaddr o = ARG(0);
    ARG(1) = (uint32_t)*B(o + 4) + 1;
    *B(o + 4) = (uint8_t)ARG(1);
}

/* A step, +235 set, and the animation `base` plus the move's strength (+194). */
static void step_anim_by_strength(Cpu *c, uint32_t step, uint32_t base) {
    gaddr o = ARG(0);
    *B(o + 7) = (uint8_t)step;
    int32_t strength = S8(o + 194);
    ARG(2) = 1;
    *B(o + 235) = 1;
    ARG(1) = (uint32_t)(strength + (int32_t)base) & 0xFFFF; f_088616EC(c);
}

/* (object, plan): for a cpu fighter at the object's +600, its plan: +480 / +481 set, the plan's high
   byte in +482 and low in +483. Two copies. */
static void cpu_plan_set(Cpu *c) {
    gaddr f = *W(ARG(0) + 600);
    uint32_t plan = ARG(1) & 0xFFFF;
    if (f == 0 || S8(f + 373) == 0) return;
    *B(f + 480) = 1; *B(f + 481) = 1; *B(f + 482) = (uint8_t)(plan >> 8); *B(f + 483) = (uint8_t)plan;
}

/* (object): stops across: the speed +96 and its change +104 cleared. */
SFA_FUNC(088D36E0, stop_across) { gaddr o = ARG(0); *W(o + 96) = 0; *W(o + 104) = 0; }

/* (object): stops up and down: +100 and +108 cleared. */
SFA_FUNC(088D36EC, stop_upright) { gaddr o = ARG(0); *W(o + 100) = 0; *W(o + 108) = 0; }

/* (object): state 3. */
SFA_FUNC(0892F0DC, state_3) { ARG(1) = 3; *B(ARG(0) + 4) = 3; }

SFA_FUNC(08900590, state_next_00590) { state_next(c); }

SFA_FUNC(0890D3B8, state_next_0d3b8) { state_next(c); }

SFA_FUNC(08917AC4, state_next_17ac4) { state_next(c); }

SFA_FUNC(08928BBC, state_next_28bbc) { state_next(c); }

SFA_FUNC(08947D44, state_next_47d44) { state_next(c); }

/* (...): 0x0886D678 behind a frame; three copies. */
SFA_FUNC(08914BD8, call_0886D678_14bd8) { pass_on_main(c, f_0886D678); }

SFA_FUNC(0892582C, call_0886D678_2582c) { pass_on_main(c, f_0886D678); }

SFA_FUNC(08925AFC, call_0886D678_25afc) { pass_on_main(c, f_0886D678); }

/* (a, count): the count's byte up by one, then 0x08868100 with the same arguments. */
SFA_FUNC(088699D8, count_then_08868100) {
    gaddr p = ARG(1);
    uint32_t n = *B(p);
    ARG(2) = n + 1;
    *B(p) = (uint8_t)(n + 1);
    f_08868100(c);
}

/* (fighter): step 6 with the animation 0x18. */
SFA_FUNC(089079C8, step_6_anim_18) { step_cue(c, 6, 0x18, f_088616EC); }

/* (fighter): step 6 with the cue 0x32. */
SFA_FUNC(089253E8, step_6_cue_32) { step_cue(c, 6, 0x32, f_0886163C); }

/* (x, fighter): for character 27 in use, +0x33C cleared. */
SFA_FUNC(08981640, clear_33c_for_27) {
    gaddr o = ARG(1);
    if (*B(o) != 0 && S8(o + 338) == 0x1B) *B(o + 0x334 + 8) = 0;
}

/* (object): 0x089BB148 with the second layer's place (0x092E88B0) plus 0x04000000. */
SFA_FUNC(089BB0F0, call_089BB148_layer) {
    uint32_t at = *W(0x092E88B0u);
    ARG(2) = 0x04000000u;
    ARG(1) = at + 0x04000000u; f_089BB148(c);
}

SFA_FUNC(088F61C8, step_by_7_a495b8)   { run_step(c, *B(ARG(0) + 7), 0x08A495B8u, 6, 0x088F61F0u); }

SFA_FUNC(088F65D0, step_by_6_a495e8)   { run_step(c, *B(ARG(0) + 6), 0x08A495E8u, 6, 0x088F65F8u); }

SFA_FUNC(088F6AC0, step_by_7_a49614)   { run_step(c, *B(ARG(0) + 7), 0x08A49614u, 5, 0x088F6AE8u); }

SFA_FUNC(088F6C4C, step_by_7_a49628)   { run_step(c, *B(ARG(0) + 7), 0x08A49628u, 5, 0x088F6C74u); }

SFA_FUNC(089013B0, step_by_7_a51458)   { run_step(c, *B(ARG(0) + 7), 0x08A51458u, 5, 0x089013D8u); }

SFA_FUNC(089110B0, step_by_194_a5ade8) { run_step(c, (uint32_t)(int32_t)S8(ARG(0) + 194), 0x08A5ADE8u, 5, 0x089110D8u); }

SFA_FUNC(08943028, step_by_199_a764b8) { run_step(c, (uint32_t)(int32_t)S8(ARG(0) + 199), 0x08A764B8u, 5, 0x08943050u); }

SFA_FUNC(0899DEDC, step_by_7_a9be64)   { run_step(c, *B(ARG(0) + 7), 0x08A9BE64u, 5, 0x0899DF04u); }

SFA_FUNC(089AFF78, step_by_7_aa3b9c)   { run_step(c, *B(ARG(0) + 7), 0x08AA3B9Cu, 5, 0x089AFFA0u); }

/* (fighter): step 17 with the animation 0x3F + strength. */
SFA_FUNC(088FA8F0, step_17_anim_3f) { step_anim_by_strength(c, 0x11, 0x3F); }

/* (fighter): step 9 with the animation 0x37 + strength. */
SFA_FUNC(088FAAE8, step_9_anim_37) { step_anim_by_strength(c, 9, 0x37); }

/* (fighter, move): the move into +236 at step 0, +235 set, and +82 down by 30, not below 0. */
SFA_FUNC(08974578, move_start_less_30) {
    gaddr o = ARG(0);
    int32_t v = S16(o + 82);
    *B(o + 7) = 0;
    *B(o + 236) = (uint8_t)ARG(1);
    *B(o + 235) = 1;
    v -= 30;
    *H(o + 82) = (uint16_t)v;
    if ((int16_t)v < 0) *H(o + 82) = 0;
}

/* (fighter, n): the meter by n (0x0886CA2C), unless +540. */
SFA_FUNC(0891D014, meter_unless_540) {
    gaddr o = ARG(0); uint32_t n = ARG(1);
    int32_t off = S8(o + 540);
    if (off == 0) { ARG(2) = o; ARG(0) = o; ARG(1) = n; f_0886CA2C(c); }
}

SFA_FUNC(0899302C, cpu_plan_set_9302c) { cpu_plan_set(c); }

SFA_FUNC(08999338, cpu_plan_set_99338) { cpu_plan_set(c); }

/* (object): one frame of movement: the place (+16, +20) by the speeds (+96, +100), the speeds by
   their changes (+104, +108). */
SFA_FUNC(089049E4, move_one_frame) {
    gaddr o = ARG(0);
    uint32_t x = *W(o + 16), vx = *W(o + 96), ax = *W(o + 104), y = *W(o + 20);
    *W(o + 16) = x + vx;
    uint32_t vy = *W(o + 100);
    *W(o + 96) = vx + ax;
    uint32_t ay = *W(o + 108);
    *W(o + 20) = y + vy;
    c->r[2] = vy + ay;
    *W(o + 100) = vy + ay;
}

/* (fighter): 20 across, towards the middle by its side (+337), and the cue 0x40. */
SFA_FUNC(08924E58, shift_20_cue_40) {
    gaddr o = ARG(0);
    int32_t side = S8(o + 337);
    int32_t x = S16(o + 18);
    *H(o + 18) = (uint16_t)(side != 0 ? x - 20 : x + 20);
    ARG(1) = 0x40; f_0886163C(c);
}

/* (fighter): step 6, moving across at 2.0 and falling by 0x6000 a frame, with the animation 0x34. */
SFA_FUNC(0895D820, step_6_launch_anim_34) {
    gaddr o = ARG(0);
    *B(o + 7) = 6;
    *W(o + 96) = 0x20000; *W(o + 104) = 0; *W(o + 100) = 0; *W(o + 108) = 0xFFFFA000u;
    ARG(1) = 0x34; f_088616EC(c);
}

/* (fighter): ticked while the store +816 holds anything; then step 2 with +584 = 10. */
SFA_FUNC(0885D5D4, wait_store_empty) {
    gaddr o = ARG(0);
    uint32_t store = *W(o + 816);
    if (store != 0) { f_08861848(c); }
    else { *B(o + 7) = 2; *H(o + 584) = 10; }
}


void f_0882324C(Cpu *c);
void f_0886163C(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08862004(Cpu *c);
void f_0886469C(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_0886DEC8(Cpu *c);

/* (a0, rec): the rec's +40 cleared when it holds a0, then 0x0882324C (0x20 frame). Seven copies. */
static void forget_40_then_2324c(Cpu *c, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[6] = *W(ARG(1) + 40);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[6] == ARG(0)) *W(ARG(1) + 40) = 0;
    c->r[31] = back; f_0882324C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): the byte at +step becomes 1 and +11 takes +697, then f on (fighter, 0) (0x20 frame). */
static void step_1_then(Cpu *c, uint32_t step, GuestFn f, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[5] = 1;
    c->r[6] = (uint32_t)S8(ARG(0) + 697);
    *B(ARG(0) + step) = 1;
    *B(ARG(0) + 11) = (uint8_t)c->r[6];
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = 0;
    c->r[31] = back; f(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): its +7 = step, then f1 (fighter, arg) and f2 (fighter) (0x20 frame, s0 the fighter). */
static void set_step_then_two(Cpu *c, uint32_t step, GuestFn f1, uint32_t arg, GuestFn f2, uint32_t back) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = step;
    *B(c->r[16] + 7) = (uint8_t)step;
    ARG(0) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    ARG(1) = arg;
    c->r[31] = back; f1(c);
    ARG(0) = c->r[16];
    c->r[31] = back + 8; f2(c);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): landed (+75 below zero), it turns round (+11 flips) and 0x0886469C; otherwise
   0x08861848 (0x20 frame). */
static void landed_turn(Cpu *c, uint32_t back_land, uint32_t back_go) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)c->r[5] < 0) {
        c->r[6] = *B(ARG(0) + 11) ^ 1u;
        *B(ARG(0) + 11) = (uint8_t)c->r[6];
        c->r[31] = back_land; f_0886469C(c);
    } else {
        c->r[31] = back_go; f_08861848(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(089005A0, forget_40_d) { forget_40_then_2324c(c, 0x089005BCu); }

SFA_FUNC(08928BCC, forget_40_g) { forget_40_then_2324c(c, 0x08928BE8u); }

SFA_FUNC(0892F0E8, forget_40_h) { forget_40_then_2324c(c, 0x0892F104u); }

SFA_FUNC(08947D54, forget_40_j) { forget_40_then_2324c(c, 0x08947D70u); }

/* (obj): its owner's (+88) +40 cleared when it holds the object, then 0x0882324C (0x20 frame). */
SFA_FUNC(0890D3C8, owner_forget_40) {
    c->r[29] -= 0x20;
    ARG(1) = *W(ARG(0) + 88);
    ARG(2) = *W(ARG(1) + 40);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(0) == ARG(2)) *W(ARG(1) + 40) = 0;
    f_0882324C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(0892E864, step_6_is_1_then_6163c_b) { step_1_then(c, 6, f_0886163C, 0x0892E884u); }

SFA_FUNC(088FDB78, fighter_ready_536_48_b) {
    gaddr f = ARG(0);
    ARG(1) = (uint32_t)S8(f + 386);
    if (ARG(1) != 0) { c->r[2] = 0; return; }
    ARG(1) = *B(f + 536);
    if (ARG(1) != 0) { c->r[2] = 0; return; }
    ARG(0) = (int32_t)S16(f + 366) < 48;
    c->r[2] = ARG(0) == 0;
}

/* (obj): +18 moves 26 the way its +11 faces (-26 when clear), +22 moves 34 on. */
SFA_FUNC(0892F2EC, obj_step_18_22) {
    ARG(2) = *B(ARG(0) + 11);
    ARG(1) = ARG(2) != 0 ? 0x1Au : 0xFFFFFFE6u;
    ARG(2) = (uint32_t)S16(ARG(0) + 18);
    ARG(3) = (uint32_t)S16(ARG(0) + 22);
    ARG(1) = ARG(2) + ARG(1);
    *H(ARG(0) + 18) = (uint16_t)ARG(1);
    ARG(1) = ARG(3) + 0x22;
    *H(ARG(0) + 22) = (uint16_t)ARG(1);
}

/* (fighter): when its +386 is clear and its +366 at least 48, +196..+199 cleared and 1 returned;
   else 0. */
SFA_FUNC(088FDB2C, fighter_ready_clear_196s) {
    gaddr f = ARG(0);
    ARG(1) = (uint32_t)S8(f + 386);
    if (ARG(1) != 0) { c->r[2] = 0; return; }
    ARG(1) = (int32_t)S16(f + 366) < 48;
    if (ARG(1) != 0) { c->r[2] = 0; return; }
    *B(f + 199) = 0; *B(f + 198) = 0; *B(f + 197) = 0; *B(f + 196) = 0;
    c->r[2] = 1;
}

SFA_FUNC(08907EBC, step_3_616ec_1c_then_dec8) { set_step_then_two(c, 3, f_088616EC, 0x1C, f_0886DEC8, 0x08907EE0u); }

SFA_FUNC(08907EF8, step_6_616ec_1d_then_ddcc) { set_step_then_two(c, 6, f_088616EC, 0x1D, f_0886DDCC, 0x08907F1Cu); }

/* (fighter): landed (+75 below zero), +7 = 4 and 0x0886163C (fighter, 0x32); otherwise 0x08861848
   (0x20 frame). */
SFA_FUNC(089253A8, landed_step_4_or_go) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    int landed = (int32_t)ARG(1) < 0;
    ARG(1) = 4;
    if (landed) {
        *B(ARG(0) + 7) = 4;
        ARG(1) = 0x32;
        f_0886163C(c);
    } else {
        f_08861848(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* The end of a routine with s0, s1 kept (0x20 frame): s1 = 2, 0x0886163C on (s0, s1 + 0x23); s0's
   +7 would become 60 if s1 were 3 (it never is here). */
SFA_FUNC(0892E9C8, tail_6163c_25) {
    c->r[17] = 2;
    ARG(1) = (c->r[17] + 0x23) & 0xFFFF;
    ARG(0) = c->r[16];
    f_0886163C(c);
    int three = c->r[17] == 3;
    ARG(0) = 0x3C;
    if (three) *B(c->r[16] + 7) = 0x3C;
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): 0x08861848, then once landed (+75 below zero) its +591 cleared and 0x0886469C (0x20
   frame, s0). */
SFA_FUNC(0899E350, go_then_clear_591_469c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) {
        *B(c->r[16] + 591) = 0;
        ARG(0) = c->r[16]; f_0886469C(c);
    }
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

SFA_FUNC(0890823C, landed_turn_g) { landed_turn(c, 0x08908260u, 0x08908274u); }

SFA_FUNC(0892E75C, by_62004_e) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08862004(c);
    ARG(0) = c->r[16];
    if (c->r[2] == 0) { f_08861848(c); }
    else { f_0886469C(c); }
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (a0, rec): a search of up to four steps from the rec's +40 (2 apart) for a0, as the original
   has it (it finds nothing it uses), then 0x0882324C (0x20 frame). */
SFA_FUNC(08917AD4, look_40_then_2324c) {
    c->r[29] -= 0x20;
    ARG(2) = *W(ARG(1) + 40);
    ARG(1) = 0;
    *W(c->r[29] + 16) = c->r[31];
    for (;;) {
        int found = ARG(2) == ARG(0);
        ARG(1) += 1;
        if (found) break;
        ARG(1) &= 0xFFFF;
        ARG(3) = (int32_t)ARG(1) < 4;
        ARG(2) += 2;
        if (ARG(3) == 0) break;
    }
    f_0882324C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(0892E890, step_6_is_2_unless_round_b) {
    c->r[29] -= 0x20;
    ARG(1) = 0x092E1228u;
    ARG(2) = (uint32_t)S8(0x092E1228u + 36);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(2) == 0) {
        ARG(1) = (uint32_t)S8(0x092E1228u + 28);
        int set = ARG(1) != 0;
        ARG(1) = 2;
        if (!set) *B(ARG(0) + 6) = 2;
    }
    f_08861848(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08862004(Cpu *c);
void f_0886469C(Cpu *c);
void f_08864740(Cpu *c);
void f_0886A530(Cpu *c);
void f_0886B144(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_0887C614(Cpu *c);
void f_088D3EC0(Cpu *c);

/* (fighter): with its +77 set, +7 = step and 0x0886B144 (fighter, n); then 0x08861848 (0x20 frame,
   s0). Two copies. */
static void if_77_step_b144_then_go(Cpu *c, uint32_t step, uint32_t n, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = step;
        *B(c->r[16] + 7) = (uint8_t)step;
        ARG(0) = c->r[16]; ARG(1) = n;
        c->r[31] = back; f_0886B144(c);
    }
    ARG(0) = c->r[16];
    c->r[31] = back + 8; f_08861848(c);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): landed (+75 below zero), 0x08864740; otherwise 0x0886A530 and 0x08861848 (0x20 frame,
   s0). */
SFA_FUNC(08901640, landed_4740_or_a530_go) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) { f_08864740(c); }
    else {
        f_0886A530(c);
        ARG(0) = c->r[16]; f_08861848(c);
    }
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x08861848, its +7 one up when its +77 is set, then 0x0886DDCC (0x20 frame, s0). */
SFA_FUNC(089080AC, go_step_up_if_77_then_ddcc) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7) + 1u;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
    }
    ARG(0) = c->r[16];
    f_0886DDCC(c);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x0887C614 and 0x0886469C when 0x08862004 answers yes, else 0x08861848 (0x20 frame,
   s0). */
SFA_FUNC(08908458, by_62004_c614_469c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08862004(c);
    ARG(0) = c->r[16];
    if (c->r[2] == 0) { f_08861848(c); }
    else {
        f_0887C614(c);
        ARG(0) = c->r[16]; f_0886469C(c);
    }
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

SFA_FUNC(0892E7A0, if_77_step_3_b144_58) { if_77_step_b144_then_go(c, 3, 0x58, 0x0892E7CCu); }

/* (fighter): with its +77 set, its +7 one up and 0x0886B144 (fighter, 0x27); otherwise 0x088D3EC0
   (0x20 frame). */
SFA_FUNC(089BD7F4, step_up_b144_or_d3ec0) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) != 0) {
        ARG(2) = *B(ARG(0) + 7) + 1u;
        ARG(1) = 0x27;
        *B(ARG(0) + 7) = (uint8_t)ARG(2);
        f_0886B144(c);
    } else {
        f_088D3EC0(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): unless its +76 is set, its +7 one up and 0x088616EC (fighter, 0x36); otherwise
   0x088D3EC0 (0x20 frame). */
SFA_FUNC(089BDA08, step_up_616ec_or_d3ec0) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 76);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) == 0) {
        ARG(2) = *B(ARG(0) + 7) + 1u;
        ARG(1) = 0x36;
        *B(ARG(0) + 7) = (uint8_t)ARG(2);
        f_088616EC(c);
    } else {
        f_088D3EC0(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(089BDD08, d3ec0_then_landed_turn_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) {
        c->r[5] = *B(c->r[16] + 11) ^ 1u;
        ARG(0) = c->r[16];
        *B(c->r[16] + 11) = (uint8_t)c->r[5];
        f_0886469C(c);
    }
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_0886163C(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08862004(Cpu *c);
void f_0886469C(Cpu *c);
void f_0886DB2C(Cpu *c);
void f_0886DDCC(Cpu *c);

static void frame_out(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }
static void frame_s0_out(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): when +75 is below zero, the steps restarted at 1 (+5..+7 cleared) and 0x0886163C
 * (fighter, 0); else 0x08861848 (0x20 frame). */
SFA_FUNC(088F6568, restart_by_75) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    int ahead = (int32_t)ARG(1) >= 0;
    ARG(1) = 1;
    if (ahead) { f_08861848(c); frame_out(c); return; }
    *B(ARG(0) + 4) = 1;
    *B(ARG(0) + 5) = 0; *B(ARG(0) + 6) = 0; *B(ARG(0) + 7) = 0;
    ARG(1) = 0;
    f_0886163C(c);
    frame_out(c);
}

/* (obj): +5 one up, placed at y 0x100 and x 0x2E0 (or 0x220 when +139 is clear), +3 = 3. */
SFA_FUNC(089006B4, obj_place_by_139) {
    ARG(1) = *B(ARG(0) + 5) + 1u;
    *B(ARG(0) + 5) = (uint8_t)ARG(1);
    ARG(1) = (uint32_t)S8(ARG(0) + 139);
    *H(ARG(0) + 22) = 0x100;
    *H(ARG(0) + 18) = ARG(1) == 0 ? 0x220 : 0x2E0;
    *B(ARG(0) + 3) = 3;
}

/* (fighter): step 4; the half-word at 0x08B03F9A = 0xF (0x35 when bit 7 of +386 is set), then
 * 0x088616EC (fighter, it) (0x20 frame). */
SFA_FUNC(08911178, step_4_with_3f9a) {
    c->r[29] -= 0x20;
    ARG(1) = 4;
    *B(ARG(0) + 7) = 4;
    ARG(2) = 0xF;
    ARG(1) = 0x08B00000u;
    *H(0x08B03F9Au) = 0xF;
    ARG(2) = (uint32_t)S8(ARG(0) + 386);
    *W(c->r[29] + 16) = c->r[31];
    ARG(2) &= 0x80;
    int clear = ARG(2) == 0;
    ARG(2) = 0x35;
    if (!clear) *H(0x08B03F9Au) = 0x35;
    ARG(1) = *H(0x08B03F9Au);
    f_088616EC(c);
    frame_out(c);
}

/* (fighter): when +75 is below zero, +7 one up, +82 = 0x45 and 0x0886163C (fighter, 0x23); else
 * 0x08861848 (0x20 frame). */
SFA_FUNC(08925058, up_45_by_75) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)ARG(1) >= 0) { f_08861848(c); frame_out(c); return; }
    ARG(1) = *B(ARG(0) + 7) + 1u;
    ARG(2) = 0x45;
    *B(ARG(0) + 7) = (uint8_t)ARG(1);
    *H(ARG(0) + 82) = 0x45;
    ARG(1) = 0x23;
    f_0886163C(c);
    frame_out(c);
}

/* (fighter): when 0x08862004 says so, it turns round (+11) and 0x0886469C; else 0x08861848 (0x20 frame). */
SFA_FUNC(0892E7E4, turn_if_62004) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08862004(c);
    if (c->r[2] != 0) {
        c->r[5] = *B(c->r[16] + 11);
        ARG(0) = c->r[16];
        c->r[5] ^= 1;
        *B(c->r[16] + 11) = (uint8_t)c->r[5];
        f_0886469C(c);
    } else {
        ARG(0) = c->r[16];
        f_08861848(c);
    }
    frame_s0_out(c);
}

/* (fighter): 0x08861848; then when its +77 is set, +7 one up and +100 cleared if above zero; then
 * 0x0886DDCC (0x20 frame). */
SFA_FUNC(089084A4, f61848_if_77_up_stop) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7) + 1u;
        c->r[5] = *W(c->r[16] + 100);
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        if ((int32_t)c->r[5] > 0) *W(c->r[16] + 100) = 0;
    }
    ARG(0) = c->r[16];
    f_0886DDCC(c);
    frame_s0_out(c);
}

/* (fighter): when bit 7 of its +75 is set, 0x0886469C; else 0x0886DB2C then 0x08861848 (0x20 frame). */
SFA_FUNC(08910AC8, land_by_75_high) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[5] & 0x80;
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) != 0) {
        ARG(0) = c->r[16]; f_0886469C(c);
    } else {
        ARG(0) = c->r[16]; f_0886DB2C(c);
        ARG(0) = c->r[16]; f_08861848(c);
    }
    frame_s0_out(c);
}

/* (fighter): step 3, +104 = -0x8000, +82 = 8, then 0x088616EC (fighter, 0xD, or 0x33 when bit 7 of
 * +386 is set) (0x20 frame). */
SFA_FUNC(089110E4, step_3_fall_8) {
    c->r[29] -= 0x20;
    ARG(1) = 3;
    ARG(2) = 0xFFFF8000u;
    *B(ARG(0) + 7) = 3;
    *W(ARG(0) + 104) = 0xFFFF8000u;
    ARG(1) = 8;
    ARG(2) = (uint32_t)S8(ARG(0) + 386);
    *H(ARG(0) + 82) = 8;
    ARG(1) = 0xD;
    ARG(2) &= 0x80;
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(2) != 0) ARG(1) = 0x33;
    f_088616EC(c);
    frame_out(c);
}



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08862004(Cpu *c);
void f_0886469C(Cpu *c);
void f_0886A2F4(Cpu *c);
void f_0886AE58(Cpu *c);

static void frame_out_tails444(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void tail_s0_s1(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): when 0x08862004 says so, +73 cleared, y (+20) its floor (+132) and 0x0886469C; else
 * 0x08861848 (0x20 frame). */
static void land_if_62004_at(Cpu *c, uint32_t b0, uint32_t b_else, uint32_t b_land) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = b0; f_08862004(c);
    if (c->r[2] != 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        *B(c->r[16] + 73) = 0;
        ARG(0) <<= 16;
        *W(c->r[16] + 20) = ARG(0);
        ARG(0) = c->r[16];
        c->r[31] = b_land; f_0886469C(c);
    } else {
        ARG(0) = c->r[16];
        c->r[31] = b_else; f_08861848(c);
    }
    frame_s0_out(c);
}

/* (fighter): its count at +82 one down; when below zero, +6 = 3, +10 = 0xFF, +82 = 14, +0x339 = 2 and +78 cleared. */
static void count_82_then_6_3_leaf(Cpu *c) {
    c->r[5] = (uint32_t)S16(ARG(0) + 82) - 1;
    c->r[6] = c->r[5] << 16;
    *H(ARG(0) + 82) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)((int32_t)c->r[6] >> 16);
    int running = (int32_t)c->r[5] >= 0;
    c->r[5] = 3;
    if (running) return;
    c->r[6] = 0xFF;
    *B(ARG(0) + 6) = 3;
    c->r[5] = 0xE;
    *B(ARG(0) + 10) = 0xFF;
    *H(ARG(0) + 82) = 0xE;
    c->r[5] = 2;
    c->r[6] = ARG(0) + 0x334;
    *B(c->r[6] + 5) = 2;
    *B(ARG(0) + 78) = 0;
}

/* (fighter): +7 one up, +262 = 1, its count at +254 one down unless +80 is set, +696 and +235 cleared,
 * then 0x088616EC (fighter, k) (0x20 frame). Two copies. */
static void up_count_254_then(Cpu *c, uint32_t k, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 7) + 1u;
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    c->r[5] = (uint32_t)S8(ARG(0) + 80);
    c->r[6] = 1;
    *W(c->r[29] + 16) = c->r[31];
    *B(ARG(0) + 262) = 1;
    if (c->r[5] == 0) {
        c->r[5] = (uint32_t)S8(ARG(0) + 254) - 1;
        *B(ARG(0) + 254) = (uint8_t)c->r[5];
    }
    *B(ARG(0) + 696) = 0;
    *B(ARG(0) + 235) = 0;
    c->r[5] = k;
    c->r[31] = back; f_088616EC(c);
    frame_out_tails444(c);
}

SFA_FUNC(089BDD4C, land_if_62004_h) { land_if_62004_at(c, 0x089BDD60u, 0x089BDD70u, 0x089BDD8Cu); }

SFA_FUNC(088F6714, count_82_then_6_3) { count_82_then_6_3_leaf(c); }

SFA_FUNC(08907AC8, up_count_254_1b) { up_count_254_then(c, 0x1B, 0x08907B08u); }

/* (fighter): step 3, +696 = 1; the half-word at 0x08B03F98 = 0xE (0x34 when bit 7 of +386 is set),
 * then 0x088616EC (fighter, it) (0x20 frame). */
SFA_FUNC(0891112C, step_3_with_3f98) {
    c->r[29] -= 0x20;
    ARG(1) = 3;
    ARG(2) = 1;
    *B(ARG(0) + 7) = 3;
    *B(ARG(0) + 696) = 1;
    ARG(2) = 0xE;
    ARG(1) = 0x08B00000u;
    *H(0x08B03F98u) = 0xE;
    ARG(2) = (uint32_t)S8(ARG(0) + 386);
    *W(c->r[29] + 16) = c->r[31];
    ARG(2) &= 0x80;
    int clear = ARG(2) == 0;
    ARG(2) = 0x34;
    if (!clear) *H(0x08B03F98u) = 0x34;
    ARG(1) = *H(0x08B03F98u);
    f_088616EC(c);
    frame_out_tails444(c);
}

/* (fighter, x): 0x0886A2F4 (fighter, 0); then, unless its owner's (+92) +73 is set, 0x0886AE58 (fighter,
 * owner, x); 0 when it is (s0, s1 kept, 0x20 frame). */
SFA_FUNC(0886B0AC, a2f4_then_ae58) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    c->r[16] = ARG(1);
    c->r[17] = ARG(0);
    *W(c->r[29] + 24) = c->r[31];
    c->r[5] = 0;
    f_0886A2F4(c);
    ARG(0) = *W(c->r[17] + 92);
    c->r[5] = (uint32_t)S8(ARG(0) + 73);
    int set = c->r[5] != 0;
    c->r[2] = 0;
    if (!set) {
        c->r[5] = ARG(0);
        ARG(0) = c->r[17];
        c->r[6] = c->r[16];
        f_0886AE58(c);
    }
    tail_s0_s1(c);
}



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886469C(Cpu *c);
void f_0886AE04(Cpu *c);
void f_0886B144(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_0887DD30(Cpu *c);
void f_088D3EC0(Cpu *c);

static void frame_out_tails445(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails445(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): its count at +0x52 (a byte) one down; when below zero, +7 one up, +0x53 = -1 and x speed
 * (+96) 0xA0000, +104 cleared. */
static void count_52_then_dash_leaf(Cpu *c) {
    c->r[5] = ARG(0) + 0x52;
    c->r[6] = (uint32_t)S8(c->r[5]) - 1;
    c->r[7] = c->r[6] << 24;
    *B(c->r[5]) = (uint8_t)c->r[6];
    c->r[6] = (uint32_t)((int32_t)c->r[7] >> 24);
    if ((int32_t)c->r[6] >= 0) return;
    c->r[6] = *B(ARG(0) + 7) + 1u;
    c->r[7] = 0xFFFFFFFFu;
    *B(ARG(0) + 7) = (uint8_t)c->r[6];
    c->r[5] += 1;
    *B(c->r[5]) = 0xFF;
    c->r[5] = 0xA0000;
    *W(ARG(0) + 96) = 0xA0000;
    *W(ARG(0) + 104) = 0;
}

/* (fighter): step 1 and 0x088616EC (fighter, 0x22); or step 2 and 0x26 when 0x0886AE04 (fighter, 0x58)
 * says so (0x20 frame). */
SFA_FUNC(0892E704, ae04_58_by_step) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 1;
    *B(c->r[16] + 7) = 1;
    ARG(0) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 0x58;
    f_0886AE04(c);
    int no = c->r[2] == 0;
    ARG(0) = 0x22;
    if (!no) { ARG(0) = 2; *B(c->r[16] + 7) = 2; ARG(0) = 0x26; }
    c->r[5] = ARG(0);
    ARG(0) = c->r[16];
    f_088616EC(c);
    frame_s0_out_tails445(c);
}

SFA_FUNC(089B0054, count_52_then_dash_b) { count_52_then_dash_leaf(c); }

/* (fighter): 0x088D3EC0; when its +77 is set, 0x0887DD30 (fighter, 0x6A), +77 cleared and 0x0886B144
 * (fighter, 0x44); then 0x0886469C when +75 is below zero (0x20 frame). */
SFA_FUNC(089BDA50, d3ec0_dd30_b144_then_469c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    int clear = ARG(0) == 0;
    ARG(0) = c->r[16];
    if (!clear) {
        c->r[5] = 0x6A;
        f_0887DD30(c);
        *B(c->r[16] + 77) = 0;
        ARG(0) = c->r[16]; c->r[5] = 0x44; f_0886B144(c);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) { ARG(0) = c->r[16]; f_0886469C(c); }
    frame_s0_out_tails445(c);
}

/* (fighter): when bit 7 of its +75 is set, steps 1, 1, 2, 0 with +698, +541, +539 cleared (nothing
 * called); else 0x08861848 (0x20 frame). */
SFA_FUNC(0885D614, steps_1_1_2_0_by_75_high) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) &= 0x80;
    int clear = ARG(1) == 0;
    ARG(1) = 1;
    if (clear) { f_08861848(c); frame_out_tails445(c); return; }
    *B(ARG(0) + 4) = 1;
    ARG(2) = 2;
    *B(ARG(0) + 5) = 1;
    *B(ARG(0) + 6) = 2;
    *B(ARG(0) + 7) = 0;
    *B(ARG(0) + 698) = 0;
    *B(ARG(0) + 541) = 0;
    *B(ARG(0) + 539) = 0;
    frame_out_tails445(c);
}

/* (fighter): 0x08861848 then 0x0886DDCC; when its +77 is 4, +7 one up first and 0x0886B144 (fighter,
 * 0x5F) after (0x20 frame). */
SFA_FUNC(089081DC, f61848_ddcc_if_77_4) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    c->r[5] = 4;
    if (ARG(0) == c->r[5]) {
        c->r[5] = *B(c->r[16] + 7) + 1u;
        ARG(0) = c->r[16];
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        f_0886DDCC(c);
        ARG(0) = c->r[16]; c->r[5] = 0x5F; f_0886B144(c);
    } else {
        ARG(0) = c->r[16]; f_0886DDCC(c);
    }
    frame_s0_out_tails445(c);
}



void f_08861848(Cpu *c);
void f_0886E3CC(Cpu *c);

static void frame_s0_out_tails446(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): when its +77 is above zero, +7 one up, +82 = n, +108 = x (+18) and 0x0886E3CC (fighter,
 * a, b); then 0x08861848 (0x20 frame). Three copies. */
static void if_77_keep_x_e3cc_at(Cpu *c, uint32_t n, uint32_t a, uint32_t b, uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] > 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = n;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = (uint32_t)S16(c->r[16] + 18);
        *H(c->r[16] + 82) = (uint16_t)n;
        *W(c->r[16] + 108) = ARG(0);
        ARG(0) = c->r[16]; c->r[5] = a; c->r[6] = b; c->r[31] = b1; f_0886E3CC(c);
    }
    ARG(0) = c->r[16]; c->r[31] = b2; f_08861848(c);
    frame_s0_out_tails446(c);
}

SFA_FUNC(08924E94, if_77_keep_x_e3cc_8) { if_77_keep_x_e3cc_at(c, 8, 9, 4, 0x08924ED8u, 0x08924EE0u); }

SFA_FUNC(08924FA0, if_77_keep_x_e3cc_10) { if_77_keep_x_e3cc_at(c, 0x10, 9, 4, 0x08924FE4u, 0x08924FECu); }

SFA_FUNC(08924FFC, if_77_keep_x_e3cc_18) { if_77_keep_x_e3cc_at(c, 0x18, 0xA, 8, 0x08925040u, 0x08925048u); }



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886469C(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_0886DEC8(Cpu *c);

static void frame_out_tails447(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails447(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x0886469C when bit 7 of its +75 is set; else, when its +77 is set, x (+16) 0x20000 its
 * way (+11), then 0x08861848 (0x20 frame). Two copies. */
static void by_75_469c_or_step_x_at(Cpu *c, uint32_t b_469c, uint32_t b_61848) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)c->r[5] < 0) { c->r[31] = b_469c; f_0886469C(c); frame_out_tails447(c); return; }
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    if (c->r[5] != 0) {
        c->r[6] = *B(ARG(0) + 11);
        c->r[5] = c->r[6] == 0 ? 0xFFFE0000u : 0x20000u;
        c->r[6] = *W(ARG(0) + 16);
        c->r[5] = c->r[6] + c->r[5];
        *W(ARG(0) + 16) = c->r[5];
    }
    c->r[31] = b_61848; f_08861848(c);
    frame_out_tails447(c);
}

/* (obj): one step of its flight (x +16 by +96, y +20 by +100, sped by +104 and +108); v0 = 1 once y
 * (+22) is not past its floor (+132), else 0. */
static void fly_step_until_floor_at(Cpu *c) {
    c->r[5] = *W(ARG(0) + 16);
    c->r[6] = *W(ARG(0) + 96);
    c->r[7] = *W(ARG(0) + 20);
    c->r[8] = *W(ARG(0) + 100);
    c->r[9] = *W(ARG(0) + 104);
    c->r[5] += c->r[6];
    *W(ARG(0) + 16) = c->r[5];
    c->r[5] = c->r[7] + c->r[8];
    c->r[6] += c->r[9];
    *W(ARG(0) + 20) = c->r[5];
    *W(ARG(0) + 96) = c->r[6];
    c->r[5] = *W(ARG(0) + 108);
    c->r[6] = (uint32_t)S16(ARG(0) + 132);
    c->r[5] = c->r[8] + c->r[5];
    c->r[7] = (uint32_t)S16(ARG(0) + 22);
    *W(ARG(0) + 100) = c->r[5];
    c->r[2] = 0;
    ARG(0) = (int32_t)c->r[6] < (int32_t)c->r[7];
    if (ARG(0) == 0) c->r[2] = 1;
}

/* (fighter): x (+16) by +96; once it reaches the target x (the word at +t), it is set there, the step
 * byte +s = 2, +82 = 15 and 0x088616EC (fighter, 0x2A) (0x20 frame). Two copies. */
static void slide_to_target_at(Cpu *c, int t, int s, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 16);
    c->r[7] = *W(ARG(0) + 96);
    c->r[5] += c->r[7];
    *W(ARG(0) + 16) = c->r[5];
    c->r[6] = 0;
    c->r[5] = *W(ARG(0) + t);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)c->r[7] < 0) c->r[6] = 0xFFFFFFFFu;
    c->r[7] = *W(ARG(0) + 16);
    c->r[7] = c->r[5] - c->r[7];
    c->r[6] ^= c->r[7];
    int before = (int32_t)c->r[6] >= 0;
    c->r[6] = 2;
    if (!before) {
        *B(ARG(0) + s) = 2;
        c->r[6] = 0xF;
        *W(ARG(0) + 16) = c->r[5];
        *H(ARG(0) + 82) = 0xF;
        c->r[5] = 0x2A; c->r[31] = back; f_088616EC(c);
    }
    frame_out_tails447(c);
}

SFA_FUNC(088F6BE8, by_75_469c_or_step_x_20000_b) { by_75_469c_or_step_x_at(c, 0x088F6C40u, 0x088F6C2Cu); }

/* (fighter): +7 = 6, 0x088616EC (fighter, 0x23) and 0x0886DEC8 when its +193 is set; else +7 = 2,
 * 0x088616EC (fighter, 0x22) and 0x0886DDCC (0x20 frame). */
SFA_FUNC(089083F0, by_193_16ec_22_or_23) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 193);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = 2;
        *B(c->r[16] + 7) = 2;
        ARG(0) = c->r[16]; c->r[5] = 0x22; f_088616EC(c);
        ARG(0) = c->r[16]; f_0886DDCC(c);
    } else {
        ARG(0) = 6;
        *B(c->r[16] + 7) = 6;
        ARG(0) = c->r[16]; c->r[5] = 0x23; f_088616EC(c);
        ARG(0) = c->r[16]; f_0886DEC8(c);
    }
    frame_s0_out_tails447(c);
}

SFA_FUNC(0892F294, fly_step_until_floor) { fly_step_until_floor_at(c); }

SFA_FUNC(088F62C8, slide_to_104_step_7) { slide_to_target_at(c, 104, 7, 0x088F631Cu); }

SFA_FUNC(088F66B4, slide_to_108_step_6) { slide_to_target_at(c, 108, 6, 0x088F6708u); }



void f_08822EAC(Cpu *c);
void f_08861848(Cpu *c);

static void frame_s0_out_tails448(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): +5 one up, +100 = -0x4C000, +108 = 0x3000, +96 / +104 = -0x8000 / 0x2000 when its +139 is set
 * (else 0x8000 / -0x2000), +82 = 0x7F22. */
SFA_FUNC(089006F8, next_toss_by_139) {
    ARG(1) = *B(ARG(0) + 5) + 1u;
    ARG(2) = 0xFFFB0000u;
    *B(ARG(0) + 5) = (uint8_t)ARG(1);
    ARG(1) = ARG(2) + 0x4000;
    *W(ARG(0) + 100) = ARG(1);
    ARG(2) = 0x3000;
    ARG(1) = (uint32_t)S8(ARG(0) + 139);
    *W(ARG(0) + 108) = 0x3000;
    if (ARG(1) != 0) { ARG(1) = 0xFFFF8000u; ARG(2) = 0x2000; }
    else { ARG(1) = 0x8000; ARG(2) = 0xFFFFE000u; }
    *W(ARG(0) + 96) = ARG(1);
    *W(ARG(0) + 104) = ARG(2);
    *H(ARG(0) + 82) = 0x7F22;
}

/* (fighter): when its +77 is set, +77 cleared, +7 one up and a new object 0x08822EAC (0x74, 0) owned by
 * it with +100 = 3, +108 = 0x7B; then 0x08861848 (0x20 frame). */
SFA_FUNC(0892518C, if_77_spawn_74) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 77) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = 0x74;
        c->r[5] = 0; f_08822EAC(c);
        ARG(0) = c->r[2];
        c->r[5] = 3;
        if (ARG(0) != 0) {
            *W(ARG(0) + 88) = c->r[16];
            c->r[6] = 0x7B;
            *W(ARG(0) + 100) = 3;
            *W(ARG(0) + 108) = 0x7B;
        }
    }
    ARG(0) = c->r[16]; f_08861848(c);
    frame_s0_out_tails448(c);
}



void f_0886163C(Cpu *c);
void f_08861848(Cpu *c);
void f_0886B68C(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_08908C04(Cpu *c);

static void frame_out_tails449(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails449(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): its count at +82 one down; once it is below zero, step 5, +82 = 120, its place (+18, +22)
 * kept at +0x334 and 0x0886163C (fighter, 0x15); else 0x08861848 (0x20 frame). */
SFA_FUNC(088F6458, count_82_keep_place_163c) {
    c->r[29] -= 0x20;
    ARG(2) = (uint32_t)S16(ARG(0) + 82) - 1;
    ARG(3) = ARG(2) << 16;
    ARG(1) = (uint32_t)((int32_t)ARG(3) >> 16);
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = (uint16_t)ARG(2);
    if ((int32_t)ARG(1) >= 0) { f_08861848(c); frame_out_tails449(c); return; }
    ARG(1) = 5;
    *B(ARG(0) + 7) = 5;
    ARG(2) = 0x78;
    ARG(1) = (uint32_t)S16(ARG(0) + 18);
    *H(ARG(0) + 82) = 0x78;
    ARG(2) = ARG(0) + 0x334;
    *H(ARG(2)) = (uint16_t)ARG(1);
    ARG(1) = (uint32_t)S16(ARG(0) + 22);
    *H(ARG(2) + 2) = (uint16_t)ARG(1);
    ARG(1) = 0x15; f_0886163C(c);
    frame_out_tails449(c);
}

/* (fighter): 0x08908C04; once y (+22) is not past its floor (+132), +7 one up, it lands there (+73, +20
 * cleared) and 0x0886B68C (fighter, 0x61); then 0x0886DDCC (0x20 frame). */
SFA_FUNC(089084F4, f8c04_land_b68c_61) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08908C04(c);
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
        ARG(0) = c->r[16]; c->r[5] = 0x61; f_0886B68C(c);
    }
    ARG(0) = c->r[16]; f_0886DDCC(c);
    frame_s0_out_tails449(c);
}

/* (fighter): its count at +82 one down, x (+18) shaken about +108 by the half-word for the count's low
 * two bits at 0x08A6A364; at zero, x back to +108, +7 one up and pushed (+96 -0x20000, +104 0x5C00). */
SFA_FUNC(08924EF0, shake_82_then_push_a364) {
    ARG(2) = (uint32_t)S16(ARG(0) + 82);
    ARG(1) = *W(ARG(0) + 108);
    ARG(2) -= 1;
    ARG(3) = ARG(2) & 3;
    c->r[8] = 0x08A70000u;
    ARG(3) += ARG(3);
    c->r[8] = 0x08A6A364u;
    *H(ARG(0) + 82) = (uint16_t)ARG(2);
    ARG(2) = ARG(3) + c->r[8];
    ARG(2) = (uint32_t)S16(ARG(2));
    ARG(3) = (uint32_t)S16(ARG(0) + 82);
    ARG(2) = ARG(1) + ARG(2);
    *H(ARG(0) + 18) = (uint16_t)ARG(2);
    if (ARG(3) != 0) return;
    ARG(2) = *B(ARG(0) + 7);
    *H(ARG(0) + 18) = (uint16_t)ARG(1);
    ARG(1) = ARG(2) + 1;
    *B(ARG(0) + 7) = (uint8_t)ARG(1);

    *W(ARG(0) + 96) = 0xFFFE0000u;
    *W(ARG(0) + 104) = 0x5C00;
}



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08862004(Cpu *c);
void f_0886B144(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_088D2DBC(Cpu *c);
void f_088D35D0(Cpu *c);
void f_088D36D0(Cpu *c);
void f_088D3960(Cpu *c);
void f_088D3EC0(Cpu *c);

static void frame_s0_out_tails450(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x088D3EC0, 0x08862004 and 0x088D35D0; when that answers 1, +73 cleared, +7 one up,
 * 0x088616EC (fighter, k), 0x088D2DBC, 0x088D36D0 and 0x088D3960 (fighter, 0, 0) (0x20 frame). Three
 * copies. */
static void d35d0_1_up_landing_at(Cpu *c, uint32_t k, uint32_t b1, uint32_t b2, uint32_t b3, uint32_t b4, uint32_t b5, uint32_t b6, uint32_t b7) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = b1; f_088D3EC0(c);
    ARG(0) = c->r[16]; c->r[31] = b2; f_08862004(c);
    ARG(0) = c->r[16]; c->r[31] = b3; f_088D35D0(c);
    ARG(0) = 1;
    if (c->r[2] == 1) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 73) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; c->r[5] = k; c->r[31] = b4; f_088616EC(c);
        ARG(0) = c->r[16]; c->r[31] = b5; f_088D2DBC(c);
        ARG(0) = c->r[16]; c->r[31] = b6; f_088D36D0(c);
        ARG(0) = c->r[16]; c->r[5] = 0; c->r[6] = 0; c->r[31] = b7; f_088D3960(c);
    }
    frame_s0_out_tails450(c);
}

SFA_FUNC(089BDC8C, d35d0_1_up_landing_4b) { d35d0_1_up_landing_at(c, 0x4B, 0x089BDCA0u, 0x089BDCA8u, 0x089BDCB0u, 0x089BDCD8u, 0x089BDCE0u, 0x089BDCE8u, 0x089BDCF8u); }

/* (obj): one step of its flight (x +16 by +96 sped by +104, y +20 by +100 sped by +108); the high byte
 * of +82 one down, and its step (+4) one up once that is below zero. */
SFA_FUNC(08900878, fly_step_count_82_high) {
    ARG(1) = *W(ARG(0) + 16);
    ARG(2) = *W(ARG(0) + 96);
    ARG(3) = *W(ARG(0) + 104);
    ARG(1) += ARG(2);
    c->r[8] = *W(ARG(0) + 20);
    *W(ARG(0) + 16) = ARG(1);
    ARG(1) = ARG(2) + ARG(3);
    ARG(2) = *W(ARG(0) + 100);
    *W(ARG(0) + 96) = ARG(1);
    ARG(1) = *W(ARG(0) + 108);
    ARG(3) = (uint32_t)S16(ARG(0) + 82);
    c->r[8] += ARG(2);
    *W(ARG(0) + 20) = c->r[8];
    ARG(1) = ARG(2) + ARG(1);
    ARG(2) = ARG(3) - 0x100;
    *W(ARG(0) + 100) = ARG(1);
    *H(ARG(0) + 82) = (uint16_t)ARG(2);
    ARG(1) = (uint32_t)S16(ARG(0) + 82);
    if ((int32_t)ARG(1) >= 0) return;
    ARG(1) = *B(ARG(0) + 4) + 1u;
    *B(ARG(0) + 4) = (uint8_t)ARG(1);
}

/* (fighter): when its +77 is set, +7 one up, its owner's (+92) +698 = 1, 0x0886B144 (fighter, 0x5F) and
 * +262 cleared; then 0x08861848 and 0x0886DDCC (0x20 frame). */
SFA_FUNC(08910A50, if_77_owner_698_b144_5f) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = (uint32_t)S8(c->r[16] + 77);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = *W(c->r[16] + 92);
    if (c->r[5] != 0) {
        c->r[5] = *B(c->r[16] + 7);
        c->r[6] = 1;
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        *B(ARG(0) + 698) = 1;
        ARG(0) = c->r[16]; c->r[5] = 0x5F; f_0886B144(c);
        *B(c->r[16] + 262) = 0;
        ARG(0) = c->r[16]; f_08861848(c);
        ARG(0) = c->r[16]; f_0886DDCC(c);
    } else {
        ARG(0) = c->r[16]; f_08861848(c);
        ARG(0) = c->r[16]; f_0886DDCC(c);
    }
    frame_s0_out_tails450(c);
}



void f_08821424(Cpu *c);
void f_088219B0(Cpu *c);

static void frame_s0_out_tails451(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): its step (+4) one up while the round's +42 is set or bit 7 of its +75 is set; else 0x088219B0
 * and 0x08821424 (0x20 frame). Two copies. */
static void by_round_42_75_next_at(Cpu *c, uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(0x092E1228u + 42);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 75);
        if ((int32_t)ARG(0) >= 0) {
            ARG(0) = c->r[16]; c->r[31] = b1; f_088219B0(c);
            ARG(0) = c->r[16]; c->r[31] = b2; f_08821424(c);
            frame_s0_out_tails451(c);
            return;
        }
    }
    ARG(0) = *B(c->r[16] + 4) + 1u;
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    frame_s0_out_tails451(c);
}

SFA_FUNC(0892908C, by_round_42_75_next) { by_round_42_75_next_at(c, 0x089290D0u, 0x089290D8u); }

SFA_FUNC(0892F41C, by_round_42_75_next_b) { by_round_42_75_next_at(c, 0x0892F460u, 0x0892F468u); }



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_0887C614(Cpu *c);
void f_08913018(Cpu *c);
void f_089376A8(Cpu *c);

static void frame_s0_out_tails452(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): when its +77 is 2, +7 one up, in the air (+73 = 1) and its speeds set (+96 -0x30000, +104
 * 0, +100 0x40000, +108 -0xE000); then 0x08861848 and 0x0886DDCC (0x20 frame). */
SFA_FUNC(089080F0, if_77_2_jump_ddcc) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    c->r[6] = 2;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 2) {
        ARG(0) = *B(c->r[16] + 7) + 1u;
        c->r[5] = 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 73) = 1;
        ARG(0) = 0xFFFD0000u;
        *W(c->r[16] + 96) = ARG(0);
        *W(c->r[16] + 104) = 0;
        ARG(0) = 0x40000;
        *W(c->r[16] + 100) = ARG(0);
        ARG(0) = 0xFFFF2000u;
        *W(c->r[16] + 108) = ARG(0);
    }
    ARG(0) = c->r[16]; f_08861848(c);
    ARG(0) = c->r[16]; f_0886DDCC(c);
    frame_s0_out_tails452(c);
}

/* (fighter): 0x08913018; once y (+22) is below its floor (+132), +7 one up, it lands (y +20 the floor,
 * +73 and +262 cleared), 0x0887C614 and 0x088616EC (fighter, 0xB); else 0x08861848 (0x20 frame). */
SFA_FUNC(08910B18, f3018_land_c614_16ec_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08913018(c);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (int32_t)c->r[5] < (int32_t)ARG(0);
    if (c->r[5] == 0) { ARG(0) = c->r[16]; f_08861848(c); frame_s0_out_tails452(c); return; }
    c->r[5] = *B(c->r[16] + 7);
    ARG(0) <<= 16;
    c->r[5] += 1;
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    *W(c->r[16] + 20) = ARG(0);
    *B(c->r[16] + 73) = 0;
    *B(c->r[16] + 262) = 0;
    ARG(0) = c->r[16]; f_0887C614(c);
    ARG(0) = c->r[16]; c->r[5] = 0xB; f_088616EC(c);
    frame_s0_out_tails452(c);
}

/* (fighter): 0x089376A8; once y (+22) is below its floor (+132), it lands there (+20, +73, +262
 * cleared), +7 one up, 0x0887C614 and 0x088616EC (fighter, 0x1F); else 0x08861848 (0x20 frame). */
SFA_FUNC(089386A0, f76a8_land_c614_16ec_1f) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_089376A8(c);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (int32_t)c->r[5] < (int32_t)ARG(0);
    if (c->r[5] == 0) { ARG(0) = c->r[16]; f_08861848(c); frame_s0_out_tails452(c); return; }
    c->r[5] = *B(c->r[16] + 7);
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    ARG(0) = c->r[5] + 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 73) = 0;
    *H(c->r[16] + 20) = 0;
    *B(c->r[16] + 262) = 0;
    ARG(0) = c->r[16]; f_0887C614(c);
    ARG(0) = c->r[16]; c->r[5] = 0x1F; f_088616EC(c);
    frame_s0_out_tails452(c);
}



void f_08861848(Cpu *c);
void f_0887C614(Cpu *c);
void f_08908BD8(Cpu *c);

static void frame_s0_out_tails453(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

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
    frame_s0_out_tails453(c);
}

SFA_FUNC(08907FF8, bd8_land_c614_unless_77_2) { bd8_land_c614_unless_77_2_at(c, 0x0890800Cu, 0x08908048u, 0x08908060u); }

SFA_FUNC(089086D8, bd8_land_c614_unless_77_2_b) { bd8_land_c614_unless_77_2_at(c, 0x089086ECu, 0x08908728u, 0x08908740u); }

/* (obj): at its owner's (+88) place moved by the pair of half-words at 0x08A6A620 for the owner's
 * record's (+296) +8 (x the other way when the owner faces right). */
SFA_FUNC(08928EEC, at_owner_by_record_8) {
    c->r[8] = *W(ARG(0) + 88);
    ARG(1) = *W(c->r[8] + 296);
    ARG(1) = *B(ARG(1) + 8);
    c->r[9] = *B(c->r[8] + 11);
    ARG(1) = (uint32_t)(int32_t)(int16_t)(ARG(1) << 1);
    ARG(2) = ARG(1) + ARG(1);
    ARG(1) = 0x08A6A620u;
    ARG(3) = (uint32_t)S16(c->r[8] + 18);
    ARG(2) += ARG(1);
    ARG(1) = (uint32_t)S16(ARG(2));
    ARG(1) = c->r[9] != 0 ? ARG(3) - ARG(1) : ARG(3) + ARG(1);
    *H(ARG(0) + 18) = (uint16_t)ARG(1);
    ARG(1) = (uint32_t)S16(c->r[8] + 22);
    ARG(2) = (uint32_t)S16(ARG(2) + 2);
    ARG(1) += ARG(2);
    *H(ARG(0) + 22) = (uint16_t)ARG(1);
}



void f_08862004(Cpu *c);

static void tail_s0_s1_tails454(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): 0x08862004; then once its owner (+92) is within 55 of it (x +18), +7 one up, +82 = 16 and
 * +605 = 16 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(0899E19C, f2004_near_owner_up_82_605) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 92); f_08862004(c);
    c->r[6] = (uint32_t)S16(c->r[16] + 18);
    c->r[5] = (uint32_t)S16(c->r[17] + 18);
    ARG(0) = c->r[6] - c->r[5];
    c->r[6] = c->r[5] - c->r[6];
    if ((int32_t)ARG(0) >= 0) c->r[6] = (int32_t)ARG(0) < 56;
    else c->r[6] = (int32_t)c->r[6] < 56;
    if (c->r[6] != 0) {
        ARG(0) = *B(c->r[16] + 7) + 1u;
        c->r[5] = 0x10;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *H(c->r[16] + 82) = 0x10;
        *B(c->r[16] + 605) = 0x10;
    }
    tail_s0_s1_tails454(c);
}



void f_0882E138(Cpu *c);
void f_08861848(Cpu *c);
void f_08862004(Cpu *c);
void f_08864888(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_0886E3CC(Cpu *c);
void f_0887DD30(Cpu *c);
void f_08908BD8(Cpu *c);

static void frame_s0_out_tails455(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails455(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter, obj): its count at +82 one down; once below zero, step 3, 0x0882E138, the obj shown (+1),
 * +10 = 0xFF, +82 = 0x3E and +825 cleared (s0, s1 kept, 0x20 frame). */
SFA_FUNC(088F6328, count_82_step_3_e138_show) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S16(ARG(0) + 82);
    *W(c->r[29] + 20) = c->r[17];
    c->r[6] -= 1;
    c->r[17] = ARG(0);
    c->r[7] = c->r[6] << 16;
    *H(ARG(0) + 82) = (uint16_t)c->r[6];
    ARG(0) = (uint32_t)((int32_t)c->r[7] >> 16);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = c->r[5];
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = 3;
        *B(c->r[17] + 7) = 3;
        ARG(0) = c->r[17]; f_0882E138(c);
        ARG(0) = 1;
        *B(c->r[16] + 1) = 1;
        ARG(0) = 0xFF;
        c->r[5] = 0x3E;
        *B(c->r[17] + 10) = 0xFF;
        *H(c->r[17] + 82) = 0x3E;
        ARG(0) = c->r[17] + 0x334;
        *B(ARG(0) + 5) = 0;
    }
    tail_s0_s1_tails455(c);
}

/* (fighter): its count at +825 one up, kept below 4; at zero, 0x0887DD30 (fighter, 0x68 when bit 3 of
 * its +82 is set, else 0x6A) and 0x0886E3CC (its owner (+92), 9, 4) (0x20 frame). */
SFA_FUNC(088F6958, count_825_dd30_e3cc) {
    c->r[29] -= 0x20;
    c->r[5] = ARG(0) + 0x334;
    c->r[6] = (uint32_t)S8(c->r[5] + 5) + 1;
    *B(c->r[5] + 5) = (uint8_t)c->r[6];
    c->r[6] = (uint32_t)S8(c->r[5] + 5);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[6] & 3;
    *B(c->r[5] + 5) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)S8(c->r[5] + 5);
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) == 0) {
        c->r[5] = (uint32_t)S16(c->r[16] + 82) & 8;
        ARG(0) = 0x6A;
        if (c->r[5] != 0) ARG(0) = 0x68;
        c->r[5] = ARG(0) & 0xFFFF;
        ARG(0) = c->r[16]; f_0887DD30(c);
        ARG(0) = *W(c->r[16] + 92); c->r[5] = 9; c->r[6] = 4; f_0886E3CC(c);
    }
    frame_s0_out_tails455(c);
}

/* (obj): step (+4) one up, its owner's (+88) +656 = 0x29, +9 = 3, +139 from the owner's +337, its
 * picture from the owner's (+12 one less, +13 three more, +15, +38), +24 = 3, +14 = 2, +84 = 0x14C and
 * +148 = 3. */
SFA_FUNC(08900610, picture_from_owner_14c) {
    ARG(1) = *B(ARG(0) + 4);
    ARG(2) = *W(ARG(0) + 88);
    ARG(1) += 1;
    *B(ARG(0) + 4) = (uint8_t)ARG(1);
    ARG(1) = 0x29;
    *B(ARG(2) + 656) = 0x29;
    ARG(1) = 3;
    *B(ARG(0) + 9) = 3;
    ARG(3) = (uint32_t)S8(ARG(2) + 337);
    *B(ARG(0) + 139) = (uint8_t)ARG(3);
    ARG(3) = (uint32_t)S8(ARG(2) + 12);
    ARG(3) -= 1;
    *B(ARG(0) + 12) = (uint8_t)ARG(3);
    ARG(3) = *B(ARG(2) + 13) + 3u;
    *B(ARG(0) + 13) = (uint8_t)ARG(3);
    *H(ARG(0) + 24) = 3;
    *B(ARG(0) + 14) = 2;
    ARG(1) = *B(ARG(2) + 15);
    *B(ARG(0) + 15) = (uint8_t)ARG(1);
    ARG(1) = (uint32_t)S16(ARG(2) + 38);
    *H(ARG(0) + 38) = (uint16_t)ARG(1);
    *H(ARG(0) + 84) = 0x14C;
    *W(ARG(0) + 148) = 3;
}

/* (fighter): 0x08908BD8; once y (+22) is not past its floor (+132), it lands there (+20, +73 cleared)
 * and +7 one up; then 0x08861848 unless its +77 is 3, and 0x0886DDCC (0x20 frame). */
SFA_FUNC(08908160, bd8_land_unless_77_3_ddcc) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08908BD8(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    c->r[6] = ARG(0) & 0xFFFF;
    c->r[5] = (int32_t)c->r[6] < (int32_t)c->r[5];
    if (c->r[5] == 0) {
        c->r[5] = *B(c->r[16] + 7);
        c->r[6] = 0;
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        *B(c->r[16] + 73) = 0;
        ARG(0) = 0;
        *H(c->r[16] + 20) = 0;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    c->r[5] = 3;
    if (ARG(0) != 3) { ARG(0) = c->r[16]; f_08861848(c); }
    ARG(0) = c->r[16]; f_0886DDCC(c);
    frame_s0_out_tails455(c);
}

/* (fighter): 0x08862004; when it says so and y (+22) is no more than 20 above its floor (+132), +20,
 * +235 and +73 cleared and 0x08864888; else 0x08861848 (0x20 frame). */
SFA_FUNC(0894305C, f2004_near_floor_4888) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08862004(c);
    if (c->r[2] == 0) { ARG(0) = c->r[16]; f_08861848(c); frame_s0_out_tails455(c); return; }
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    c->r[6] = ARG(0) - 20;
    c->r[5] = (int32_t)c->r[6] < (int32_t)c->r[5];
    int high = c->r[5] != 0;
    ARG(0) <<= 16;
    if (high) { ARG(0) = c->r[16]; f_08861848(c); frame_s0_out_tails455(c); return; }
    *H(c->r[16] + 20) = (uint16_t)ARG(0);
    *B(c->r[16] + 235) = 0;
    *B(c->r[16] + 73) = 0;
    ARG(0) = c->r[16]; f_08864888(c);
    frame_s0_out_tails455(c);
}



void f_0886163C(Cpu *c);
void f_08861848(Cpu *c);
void f_08862004(Cpu *c);
void f_0886B144(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_0886DEC8(Cpu *c);
void f_0886E3CC(Cpu *c);
void f_089B298C(Cpu *c);
void f_089B2A18(Cpu *c);

static void frame_s0_out_tails456(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails456(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): 0x08861848 and 0x08862004; when it says so, +7 one up, +73 and +16 cleared, x (+18) 0x2E0
 * when its +337 is set (else 0x220), it lands (y +20 its floor +132) and 0x0886163C (fighter, 0x11)
 * (0x20 frame). */
SFA_FUNC(0899E2D4, f2004_land_place_163c_11) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    ARG(0) = c->r[16]; f_08862004(c);
    if (c->r[2] != 0) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 73) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = (uint32_t)S8(c->r[16] + 337);
        *H(c->r[16] + 16) = 0;
        ARG(0) = ARG(0) != 0 ? 0x2E0 : 0x220;
        *H(c->r[16] + 18) = (uint16_t)ARG(0);
        c->r[5] = (uint32_t)S16(c->r[16] + 132);
        ARG(0) = c->r[16];
        c->r[5] <<= 16;
        *W(c->r[16] + 20) = c->r[5];
        c->r[5] = 0x11; f_0886163C(c);
    }
    frame_s0_out_tails456(c);
}

/* (obj): 0x089B2A18 and 0x089B298C; once x (+18) is 0x30..0x150 past its +108, +7 one up and +104 =
 * -0xA000 (0x20 frame). */
SFA_FUNC(089B00A0, a18_98c_until_past_108) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_089B2A18(c);
    ARG(0) = c->r[16]; f_089B298C(c);
    ARG(0) = c->r[16] + 0x6C;
    c->r[5] = (uint32_t)S16(c->r[16] + 18);
    ARG(0) = *H(ARG(0));
    ARG(0) = (uint32_t)(int32_t)(int16_t)(c->r[5] - ARG(0));
    ARG(0) = (uint32_t)(int32_t)(int16_t)(ARG(0) - 0x30) & 0xFFFF;
    ARG(0) = (int32_t)ARG(0) < 289;
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7) + 1u;
        c->r[5] = 0xFFFF0000u;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = 0xFFFF6000u;
        *W(c->r[16] + 104) = 0xFFFF6000u;
    }
    frame_s0_out_tails456(c);
}

/* (fighter): 0x08861848; then when its +77 is set, +7 one up, in the air (+73 = 1), its speeds set (+96
 * -0x20000, +104 0, +100 0x60000, +108 -0x6000), 0x0886DDCC and 0x0886B144 (fighter, 0x5E); else
 * 0x0886DEC8 (0x20 frame). */
SFA_FUNC(08907F70, f61848_if_77_hop_b144_5e) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) { ARG(0) = c->r[16]; f_0886DEC8(c); frame_s0_out_tails456(c); return; }
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = 1;
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 73) = 1;
    ARG(0) = 0xFFFE0000u;
    *W(c->r[16] + 96) = 0xFFFE0000u;
    *W(c->r[16] + 104) = 0;
    ARG(0) = 0x60000;
    c->r[5] = 0xFFFFA000u;
    *W(c->r[16] + 100) = 0x60000;
    *W(c->r[16] + 108) = 0xFFFFA000u;
    ARG(0) = c->r[16]; f_0886DDCC(c);
    ARG(0) = c->r[16]; c->r[5] = 0x5E; f_0886B144(c);
    frame_s0_out_tails456(c);
}

/* (fighter): 0x08861848; then when bit 7 of its +77 is set, +7 one up, 0x0886B144 (fighter, 0x60) and
 * 0x0886E3CC (fighter, the byte at 0x08A53755, 4) and (its owner (+92), the byte at 0x08A53757, 4);
 * else 0x0886DDCC (s0, s1 kept, 0x20 frame). */
SFA_FUNC(08908560, f61848_by_77_neg_b144_two_e3cc) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if ((int32_t)ARG(0) >= 0) { ARG(0) = c->r[16]; f_0886DDCC(c); tail_s0_s1_tails456(c); return; }
    c->r[5] = *B(c->r[16] + 7) + 1u;
    ARG(0) = c->r[16];
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    c->r[5] = 0x60; f_0886B144(c);
    ARG(0) = 0x08A50000u;
    c->r[17] = ARG(0) + 0x3754;
    c->r[5] = *B(c->r[17] + 1);
    ARG(0) = c->r[16];
    c->r[6] = 4; f_0886E3CC(c);
    ARG(0) = *W(c->r[16] + 92);
    c->r[5] = *B(c->r[17] + 3);
    c->r[6] = 4; f_0886E3CC(c);
    tail_s0_s1_tails456(c);
}



void f_088215C4(Cpu *c);
void f_0882196C(Cpu *c);
void f_088219B0(Cpu *c);
void f_08981AE4(Cpu *c);

static void tail_s0_s1_tails457(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj): 0x08981AE4; once y (+22) is above its owner's (+92) floor (+132), +5 cleared, y +20 the floor,
 * 0x0882196C (obj, the word at 0x08A90F6C) and 0x088215C4; else 0x088219B0 and 0x088215C4 (s0, s1
 * kept, 0x20 frame). */
SFA_FUNC(08981840, f1ae4_to_owner_floor_196c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 92); f_08981AE4(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 22);
    c->r[5] = (uint32_t)S16(c->r[17] + 132);
    ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (ARG(0) != 0) {
        *B(c->r[16] + 5) = 0;
        ARG(0) = (uint32_t)S16(c->r[17] + 132);
        c->r[5] = 0x08A90000u;
        ARG(0) <<= 16;
        *W(c->r[16] + 20) = ARG(0);
        ARG(0) = c->r[5] + 0xCF0;
        c->r[5] = *W(ARG(0) + 636);
        ARG(0) = c->r[16]; f_0882196C(c);
        ARG(0) = c->r[16]; f_088215C4(c);
    } else {
        ARG(0) = c->r[16]; f_088219B0(c);
        ARG(0) = c->r[16]; f_088215C4(c);
    }
    tail_s0_s1_tails457(c);
}



void f_08861674(Cpu *c);
void f_08861848(Cpu *c);
void f_08863A50(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0887C614(Cpu *c);
void f_089049E4(Cpu *c);

static void frame_s0_out_tails458(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): step 3, +235 = 1, +192 = 2, 0x08863A50, 0x0886CA2C (fighter, +194) and 0x08861674
 * (fighter, +194 + 0x18 when its +78 is set or 0x12, 3 more when its +193 is set) (0x20 frame). Two
 * copies. */
static void step_3_192_3a50_ca2c_1674_at(Cpu *c, const uint32_t *b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 3;
    c->r[5] = 1;
    *B(c->r[16] + 7) = 3;
    ARG(0) = 2;
    *B(c->r[16] + 235) = 1;
    *B(c->r[16] + 192) = 2;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = b[0]; f_08863A50(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; c->r[31] = b[1]; f_0886CA2C(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 78);
    ARG(0) = 0x18;
    if (c->r[5] == 0) ARG(0) = 0x12;
    c->r[6] = (uint32_t)S8(c->r[16] + 193);
    c->r[5] = ARG(0);
    if (c->r[6] != 0) c->r[5] = (ARG(0) + 3) & 0xFFFF;
    c->r[6] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16];
    c->r[5] = (c->r[5] + c->r[6]) & 0xFFFF; c->r[31] = b[2]; f_08861674(c);
    frame_s0_out_tails458(c);
}

SFA_FUNC(08925B18, step_3_192_3a50_ca2c_1674_b) {
    static const uint32_t b[3] = { 0x08925B48u, 0x08925B54u, 0x08925B8Cu };
    step_3_192_3a50_ca2c_1674_at(c, b);
}

/* (fighter): +696 cleared, 0x089049E4; when it answers below zero and the fighter is down to its floor
 * (+132), step 4, y (+22) the floor and +20 cleared, +73 cleared, turned round when its +194 is 2,
 * 0x0887C614 and 0x08861674 (fighter, 0x22); otherwise 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(089015B0, f49e4_land_c614_1674_22) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    *B(c->r[16] + 696) = 0; f_089049E4(c);
    if ((int32_t)c->r[2] < 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
        int above = c->r[5] != 0;
        c->r[5] = 4;
        if (!above) {
            *B(c->r[16] + 7) = 4;
            *H(c->r[16] + 22) = (uint16_t)ARG(0);
            *H(c->r[16] + 20) = 0;
            ARG(0) = (uint32_t)S8(c->r[16] + 194);
            c->r[5] = 2;
            *B(c->r[16] + 73) = 0;
            if (ARG(0) == 2) {
                ARG(0) = *B(c->r[16] + 11) ^ 1;
                *B(c->r[16] + 11) = (uint8_t)ARG(0);
            }
            ARG(0) = c->r[16]; f_0887C614(c);
            ARG(0) = c->r[16]; c->r[5] = 0x22; f_08861674(c);
            frame_s0_out_tails458(c);
            return;
        }
    }
    ARG(0) = c->r[16]; f_08861848(c);
    frame_s0_out_tails458(c);
}



void f_08821424(Cpu *c);
void f_088219B0(Cpu *c);
void f_08861724(Cpu *c);
void f_08861848(Cpu *c);
void f_08862004(Cpu *c);
void f_0886E3CC(Cpu *c);
void f_0887C56C(Cpu *c);

static void frame_s0_out_tails459(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): while its +127 matches its owner's (+88) +338, its count at +82 one down; once bit 7 of the
 * count shows (it ran out), +82 cleared and +4 one up when bit 7 of its +75 is set, else 0x088219B0 and
 * 0x08821424; when they differ +4 one up (s0 kept, 0x20 frame). */
SFA_FUNC(08981970, count_82_by_owner_338) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 88);
    c->r[6] = (uint32_t)S8(ARG(0) + 127);
    c->r[5] = (uint32_t)S8(c->r[5] + 338);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[6] != c->r[5]) {
        ARG(0) = *B(c->r[16] + 4) + 1u;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
        frame_s0_out_tails459(c);
        return;
    }
    ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
    *H(c->r[16] + 82) = (uint16_t)ARG(0);
    ARG(0) &= 0x80;
    if (ARG(0) != 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 75) & 0x80;
        *H(c->r[16] + 82) = 0;
        if (ARG(0) != 0) {
            ARG(0) = *B(c->r[16] + 4) + 1u;
            *B(c->r[16] + 4) = (uint8_t)ARG(0);
        } else {
            ARG(0) = c->r[16]; f_088219B0(c);
            ARG(0) = c->r[16]; f_08821424(c);
        }
    }
    frame_s0_out_tails459(c);
}

/* (fighter): 0x08861848; then when its +77 is set, +7 one up, its speeds set (+96 0xC0000 and +104 0
 * its way, +11; +100 0x60000, +108 -0x4000) and in the air (+73 = 1) (s0 kept, 0x20 frame). */
SFA_FUNC(0899E11C, f1848_if_77_leap_c0000) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 0xC0000;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *W(c->r[16] + 96) = 0xC0000;
        *W(c->r[16] + 104) = 0;
        ARG(0) = 0x60000;
        *W(c->r[16] + 100) = 0x60000;
        c->r[5] = 0xFFFFC000u;
        ARG(0) = *B(c->r[16] + 11);
        *W(c->r[16] + 108) = 0xFFFFC000u;
        if (ARG(0) == 0) {
            ARG(0) = *W(c->r[16] + 96);
            c->r[5] = *W(c->r[16] + 104);
            ARG(0) = 0 - ARG(0);
            *W(c->r[16] + 96) = ARG(0);
            ARG(0) = 0 - c->r[5];
            *W(c->r[16] + 104) = ARG(0);
        }
        ARG(0) = 1;
        *B(c->r[16] + 73) = 1;
    }
    frame_s0_out_tails459(c);
}

/* (fighter): 0x08862004; when it says so, +116 = 1, step 3, it lands (y +20 its floor +132, +73
 * cleared), 0x08861724 (fighter, 0x2C), 0x0887C56C and, unless its +702 is set, 0x0886E3CC (fighter, 9,
 * 8); otherwise 0x08861848 while its +816 is set, else step 1 (s0 kept, 0x20 frame). */
SFA_FUNC(0885D890, f2004_land_1724_2c_c56c_e3cc) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08862004(c);
    int no = c->r[2] == 0;
    ARG(0) = 1;
    if (no) {
        ARG(0) = *W(c->r[16] + 816);
        int none = ARG(0) == 0;
        ARG(0) = 1;
        if (none) *B(c->r[16] + 7) = 1;
        else { ARG(0) = c->r[16]; f_08861848(c); }
        frame_s0_out_tails459(c);
        return;
    }
    c->r[6] = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = 3;
    *B(c->r[16] + 116) = 1;
    *B(c->r[16] + 7) = 3;
    *B(c->r[16] + 73) = 0;
    ARG(0) = c->r[6] << 16;
    *W(c->r[16] + 20) = ARG(0);
    ARG(0) = c->r[16];
    c->r[5] = 0x2C; f_08861724(c);
    ARG(0) = c->r[16]; f_0887C56C(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 702);
    int set = ARG(0) != 0;
    ARG(0) = c->r[16];
    if (!set) { c->r[5] = 9; c->r[6] = 8; f_0886E3CC(c); }
    frame_s0_out_tails459(c);
}



void f_08821424(Cpu *c);
void f_08821A64(Cpu *c);
void f_08861848(Cpu *c);

static void frame_out_tails460(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails460(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): x (+16) by +96 and +96 by +104; once it passes its target x (+100, by the sign of +96), step
 * 6 (+6), x the target, +82 = 0x3E and its x, y (+18, +22) kept at +0x334; else 0x08861848 (0x20
 * frame). */
SFA_FUNC(088F6820, slide_to_100_mark_334) {
    c->r[29] -= 0x20;
    ARG(1) = *W(ARG(0) + 16);
    ARG(2) = *W(ARG(0) + 96);
    ARG(3) = *W(ARG(0) + 104);
    ARG(1) += ARG(2);
    *W(ARG(0) + 16) = ARG(1);
    ARG(3) = ARG(2) + ARG(3);
    *W(ARG(0) + 96) = ARG(3);
    ARG(2) = 1;
    ARG(1) = *W(ARG(0) + 100);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)ARG(3) < 0) ARG(2) = 0xFFFFFFFFu;
    ARG(3) = *W(ARG(0) + 16);
    ARG(3) = ARG(1) - ARG(3);
    ARG(2) ^= ARG(3);
    int before = (int32_t)ARG(2) >= 0;
    ARG(2) = 6;
    if (before) { f_08861848(c); frame_out_tails460(c); return; }
    *B(ARG(0) + 6) = 6;
    ARG(3) = 0x3E;
    *W(ARG(0) + 16) = ARG(1);
    *H(ARG(0) + 82) = 0x3E;
    ARG(1) = (uint32_t)S16(ARG(0) + 18);
    ARG(2) = ARG(0) + 0x334;
    *H(ARG(2)) = (uint16_t)ARG(1);
    ARG(0) = (uint32_t)S16(ARG(0) + 22);
    *H(ARG(2) + 2) = (uint16_t)ARG(0);
    frame_out_tails460(c);
}

/* (fighter): +696 cleared and 0x08861848; then by its +77: above zero, in the air (+73 = 1); zero, step
 * 3, in the air, +696 cleared and its speeds set (+96 0x18000 when its +11 is clear, else -0x18000;
 * +100 0x78000, +104 0, +108 -0x6800) (s0 kept, 0x20 frame). */
SFA_FUNC(08901524, f1848_by_77_hop_18000) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    *B(c->r[16] + 696) = 0; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if ((int32_t)ARG(0) > 0) {
        ARG(0) = 1;
        *B(c->r[16] + 73) = 1;
        frame_s0_out_tails460(c);
        return;
    }
    int neg = ARG(0) != 0;
    ARG(0) = 3;
    if (neg) { frame_s0_out_tails460(c); return; }
    c->r[5] = 1;
    *B(c->r[16] + 7) = 3;
    *B(c->r[16] + 73) = 1;
    *B(c->r[16] + 696) = 0;
    *W(c->r[16] + 104) = 0;
    ARG(0) = 0x78000;
    c->r[5] = 0xFFFF9800u;
    *W(c->r[16] + 100) = 0x78000;
    *W(c->r[16] + 108) = 0xFFFF9800u;
    c->r[5] = *B(c->r[16] + 11);
    ARG(0) = c->r[5] == 0 ? 0x18000u : 0xFFFE8000u;
    *W(c->r[16] + 96) = ARG(0);
    frame_s0_out_tails460(c);
}

/* (obj): at its first step (+5), step 1, it sits on its owner (+88: x +18, y +22) and 0x08821A64 (obj,
 * the owner's script word at +416 -> +196), then 0x08821424; later, once bit 0 of the owner's +77 is
 * set, +5 cleared and +4 one up, else 0x08821424 (s0 kept, 0x20 frame). */
SFA_FUNC(08928CFC, on_owner_1a64_by_owner_77) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *B(c->r[16] + 5);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = *W(c->r[16] + 88);
    if (c->r[5] != 0) {
        ARG(0) = (uint32_t)S8(ARG(0) + 77) & 1;
        if (ARG(0) != 0) {
            ARG(0) = *B(c->r[16] + 4);
            *B(c->r[16] + 5) = 0;
            ARG(0) += 1;
            *B(c->r[16] + 4) = (uint8_t)ARG(0);
            frame_s0_out_tails460(c);
            return;
        }
    } else {
        c->r[5] = 1;
        *B(c->r[16] + 5) = 1;
        c->r[5] = (uint32_t)S16(ARG(0) + 18);
        *H(c->r[16] + 18) = (uint16_t)c->r[5];
        c->r[5] = (uint32_t)S16(ARG(0) + 22);
        *H(c->r[16] + 22) = (uint16_t)c->r[5];
        c->r[5] = *W(ARG(0) + 416);
        ARG(0) = c->r[16];
        c->r[5] = *W(c->r[5]);
        c->r[5] = *W(c->r[5] + 196); f_08821A64(c);
    }
    ARG(0) = c->r[16]; f_08821424(c);
    frame_s0_out_tails460(c);
}



void f_08821330(Cpu *c);
void f_0886163C(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08862004(Cpu *c);
void f_0886B68C(Cpu *c);
void f_0887C408(Cpu *c);
void f_088D2D54(Cpu *c);
void f_088D2D74(Cpu *c);
void f_088D2DBC(Cpu *c);
void f_088D35D0(Cpu *c);
void f_088D36D0(Cpu *c);
void f_088D3960(Cpu *c);
void f_088D3968(Cpu *c);
void f_088D3EC0(Cpu *c);

static void frame_s0_out_tails461(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails461(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): 0x088D3EC0, 0x08862004 and 0x088D35D0; when that answers 1, +7 one up, 0x088D36D0,
 * 0x088D2DBC, 0x088D3960 (fighter, 0, 0), 0x088616EC (fighter, 0x4A), 0x0886B68C (fighter, 0x69),
 * 0x088D3968 (fighter, -0x18, 0), 0x088D2D54 and 0x088D2D74 (owner +92) (s0, s1 kept, 0x20 frame). */
SFA_FUNC(089BDB44, f35d0_land_36d0_16ec_4a_b68c_69) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 92); f_088D3EC0(c);
    ARG(0) = c->r[16]; f_08862004(c);
    ARG(0) = c->r[16]; f_088D35D0(c);
    ARG(0) = 1;
    if (c->r[2] == ARG(0)) {
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5]; f_088D36D0(c);
        ARG(0) = c->r[16]; f_088D2DBC(c);
        ARG(0) = c->r[16]; c->r[5] = 0; c->r[6] = 0; f_088D3960(c);
        ARG(0) = c->r[16]; c->r[5] = 0x4A; f_088616EC(c);
        ARG(0) = c->r[16]; c->r[5] = 0x69; f_0886B68C(c);
        ARG(0) = c->r[16]; c->r[5] = 0xFFFFFFE8u; c->r[6] = 0; f_088D3968(c);
        ARG(0) = c->r[16]; f_088D2D54(c);
        ARG(0) = c->r[17]; f_088D2D74(c);
    }
    tail_s0_s1_tails461(c);
}

/* (fighter): its count at +82 one down; once it runs below zero steps 1, 0, 0, 0, x (+18) 0x60 past the
 * x of 0x08821330's answer (0x120 when its +337 is set), +16 cleared and 0x0886163C (fighter, 0); until
 * then 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(089250A4, count_82_place_by_1330_163c_0) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S16(ARG(0) + 82);
    *W(c->r[29] + 16) = c->r[16];
    c->r[5] -= 1;
    c->r[16] = ARG(0);
    c->r[6] = c->r[5] << 16;
    *H(ARG(0) + 82) = (uint16_t)c->r[5];
    ARG(0) = (uint32_t)((int32_t)c->r[6] >> 16);
    *W(c->r[29] + 20) = c->r[31];
    int out = (int32_t)ARG(0) < 0;
    ARG(0) = 1;
    if (!out) { ARG(0) = c->r[16]; f_08861848(c); frame_s0_out_tails461(c); return; }
    *B(c->r[16] + 4) = 1;
    *B(c->r[16] + 5) = 0;
    *B(c->r[16] + 6) = 0;
    *B(c->r[16] + 7) = 0;
    ARG(0) = c->r[16]; f_08821330(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 337);
    ARG(0) = (uint32_t)S16(c->r[2] + 18);
    ARG(0) += c->r[5] != 0 ? 0x120 : 0x60;
    *H(c->r[16] + 18) = (uint16_t)ARG(0);
    *H(c->r[16] + 16) = 0;
    ARG(0) = c->r[16];
    c->r[5] = 0; f_0886163C(c);
    frame_s0_out_tails461(c);
}

/* (fighter): while its count at +82 is set, one down, and when it runs out bit +337 set in the byte at
 * 0x092E1233; once it is clear, its step (+7) one down and at zero 0x0887C408 (fighter, +2, the half at
 * 0x08A6AAF8); then 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(0892EA00, count_82_mark_or_count_7_c408) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S16(c->r[16] + 82);
    *W(c->r[29] + 20) = c->r[31];
    int zero = ARG(0) == 0;
    ARG(0) -= 1;
    if (!zero) {
        c->r[5] = ARG(0) << 16;
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
        ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
        if (ARG(0) == 0) {
            ARG(0) = (uint32_t)S8(c->r[16] + 337);
            c->r[5] = 1;
            ARG(0) = c->r[5] << (ARG(0) & 31);
            c->r[5] = 0x092E1228u;
            c->r[6] = (uint32_t)S8(c->r[5] + 11);
            ARG(0) = c->r[6] | ARG(0);
            *B(c->r[5] + 11) = (uint8_t)ARG(0);
        }
    } else {
        ARG(0) = *B(c->r[16] + 7);
        int none = ARG(0) == 0;
        ARG(0) -= 1;
        if (!none) {
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            ARG(0) &= 0xFF;
            int left = ARG(0) != 0;
            ARG(0) = 0x08A70000u;
            if (!left) {
                c->r[5] = *B(c->r[16] + 2);
                ARG(0) -= 0x5538;
                c->r[6] = *H(ARG(0) + 48);
                ARG(0) = c->r[16]; f_0887C408(c);
            }
        }
    }
    ARG(0) = c->r[16]; f_08861848(c);
    frame_s0_out_tails461(c);
}



void f_0886DDCC(Cpu *c);

static void frame_s0_out_tails462(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): the handler for its step (+7) from 0x08AAA22C when its +192 is 2, else from 0x08AAA214
 * (its +193 set) or 0x08AAA204, called with it; then 0x0886DDCC (s0 kept, 0x20 frame). */
SFA_FUNC(089BD63C, handler_by_7_192_193_ddcc) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = (uint32_t)S8(c->r[16] + 192);
    ARG(0) = *B(c->r[16] + 7);
    c->r[6] = 2;
    *W(c->r[29] + 20) = c->r[31];
    int two = c->r[5] == c->r[6];
    ARG(0) <<= 2;
    uint32_t back;
    if (two) {
        c->r[5] = 0x08AAA22Cu;
        back = 0x089BD6C0u;
    } else {
        c->r[5] = (uint32_t)S8(c->r[16] + 193);
        int set = c->r[5] != 0;
        c->r[5] = 0x08AB0000u;
        if (set) { c->r[5] -= 0x5DEC; back = 0x089BD6A0u; }
        else { c->r[5] -= 0x5DFC; back = 0x089BD684u; }
    }
    ARG(0) += c->r[5];
    c->r[5] = *W(ARG(0));
    ARG(0) = c->r[16]; c->r[31] = back; rt_call_indirect(c, c->r[5]);
    ARG(0) = c->r[16]; f_0886DDCC(c);
    frame_s0_out_tails462(c);
}



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886AE04(Cpu *c);
void f_0886B144(Cpu *c);
void f_0887C408(Cpu *c);
void f_0887DD30(Cpu *c);
void f_088D3EC0(Cpu *c);
void f_089B298C(Cpu *c);

static void frame_s0_out_tails463(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails463(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): when 0x0886AE04 (fighter, 0x68) says so, +7 one up, turned round (+11), its speeds set (+96
 * 0x40000, negated when it now faces right; +104 0, +100 0x40000, +108 -0x8000) and 0x088616EC (fighter,
 * 0x49); else step 5 and 0x088616EC (fighter, 0x47) (s0 kept, 0x20 frame). */
SFA_FUNC(089BDAAC, ae04_68_turn_hop_16ec_49) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 0x68; f_0886AE04(c);
    int yes = c->r[2] != 0;
    ARG(0) = 5;
    if (!yes) {
        *B(c->r[16] + 7) = 5;
        ARG(0) = c->r[16];
        c->r[5] = 0x47; f_088616EC(c);
        frame_s0_out_tails463(c);
        return;
    }
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = *B(c->r[16] + 11);
    ARG(0) += 1;
    c->r[5] ^= 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 11) = (uint8_t)c->r[5];
    ARG(0) = 0x40000;
    *W(c->r[16] + 96) = 0x40000;
    *W(c->r[16] + 104) = 0;
    *W(c->r[16] + 100) = 0x40000;
    c->r[5] = 0xFFFF8000u;
    ARG(0) = *B(c->r[16] + 11);
    *W(c->r[16] + 108) = 0xFFFF8000u;
    if (ARG(0) != 0) {
        ARG(0) = 0 - *W(c->r[16] + 96);
        *W(c->r[16] + 96) = ARG(0);
    }
    ARG(0) = c->r[16];
    c->r[5] = 0x49; f_088616EC(c);
    frame_s0_out_tails463(c);
}

/* (fighter): 0x088D3EC0; when its +77 is 1, +77 = -1 and 0x0886B144 (fighter, 0x68); then unless its +76
 * is set, +7 one up, in the air (+73 = 1) and its speeds set (+96 0x30000 its way, +11; +104 0, +100
 * 0x40000, +108 -0x6000) (s0, s1 kept, 0x20 frame). */
SFA_FUNC(089BDBF4, f3ec0_77_b144_68_leap) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    c->r[17] = 1;
    int one = ARG(0) == c->r[17];
    ARG(0) = 0xFFFFFFFFu;
    if (one) {
        *B(c->r[16] + 77) = 0xFF;
        ARG(0) = c->r[16];
        c->r[5] = 0x68; f_0886B144(c);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 76);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 73) = (uint8_t)c->r[17];
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *W(c->r[16] + 96) = 0x30000;
        *W(c->r[16] + 104) = 0;
        ARG(0) = 0x40000;
        *W(c->r[16] + 100) = 0x40000;
        c->r[5] = 0xFFFFA000u;
        ARG(0) = *B(c->r[16] + 11);
        *W(c->r[16] + 108) = 0xFFFFA000u;
        if (ARG(0) == 0) {
            ARG(0) = 0 - *W(c->r[16] + 96);
            *W(c->r[16] + 96) = ARG(0);
        }
    }
    tail_s0_s1_tails463(c);
}

/* (fighter): 0x08861848; a pending +76 (bit 7) cleared with 0x0887DD30 (fighter, 0x60) and (fighter,
 * 0x61) and 0x0887C408 (fighter, +337, 0x220); 0x089B298C; then +7 one up once x (+18) is within
 * 0x60..0x120 of its mark (+108) (s0 kept, 0x20 frame). */
SFA_FUNC(089B0118, f1848_76_dd30_pair_298c_by_mark) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 76);
    if ((int32_t)ARG(0) < 0) {
        *B(c->r[16] + 76) = 0;
        ARG(0) = c->r[16]; c->r[5] = 0x60; f_0887DD30(c);
        ARG(0) = c->r[16]; c->r[5] = 0x61; f_0887DD30(c);
        c->r[5] = (uint32_t)S8(c->r[16] + 337);
        ARG(0) = c->r[16];
        c->r[6] = 0x220; f_0887C408(c);
    }
    ARG(0) = c->r[16]; f_089B298C(c);
    ARG(0) = c->r[16] + 0x6C;
    c->r[5] = (uint32_t)S16(c->r[16] + 18);
    ARG(0) = *H(ARG(0));
    ARG(0) = c->r[5] - ARG(0);
    ARG(0) = (uint32_t)(int32_t)(int16_t)ARG(0);
    ARG(0) -= 0x60;
    ARG(0) = (uint32_t)(int32_t)(int16_t)ARG(0);
    ARG(0) &= 0xFFFF;
    ARG(0) = (int32_t)ARG(0) < 193;
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7) + 1u;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
    }
    frame_s0_out_tails463(c);
}



void f_08821330(Cpu *c);
void f_0886163C(Cpu *c);
void f_08861848(Cpu *c);
void f_0887C408(Cpu *c);
void f_0887C614(Cpu *c);
void f_089B2A64(Cpu *c);

static void frame_out_tails464(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails464(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): unless its +77 is set, +7 one up, in the air (+73 = 1), 0x0887C614 and its four speeds (+96,
 * +104, +100, +108) from the 16-byte record for its +78 at 0x08A7093C (+96 and +104 negated when its +11
 * is set); then 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(08938600, unless_77_c614_speeds_by_78) {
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
        *B(c->r[16] + 73) = 1;
        ARG(0) = c->r[16]; f_0887C614(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 78);
        c->r[5] = 0x08A7093Cu;
        ARG(0) <<= 4;
        ARG(0) += c->r[5];
        c->r[5] = *W(ARG(0));
        *W(c->r[16] + 96) = c->r[5];
        c->r[5] = *W(ARG(0) + 4);
        *W(c->r[16] + 104) = c->r[5];
        c->r[5] = *W(ARG(0) + 8);
        c->r[6] = *B(c->r[16] + 11);
        *W(c->r[16] + 100) = c->r[5];
        ARG(0) = *W(ARG(0) + 12);
        *W(c->r[16] + 108) = ARG(0);
        if (c->r[6] != 0) {
            ARG(0) = *W(c->r[16] + 96);
            c->r[5] = *W(c->r[16] + 104);
            ARG(0) = 0 - ARG(0);
            *W(c->r[16] + 96) = ARG(0);
            ARG(0) = 0 - c->r[5];
            *W(c->r[16] + 104) = ARG(0);
        }
    }
    ARG(0) = c->r[16]; f_08861848(c);
    frame_s0_out_tails464(c);
}

/* (fighter): +7 one up, x (+18) 0xA0 its +337 way, 0x089B2A64 (fighter, 2) and (fighter, 3), +82 = 0x20,
 * +108 the x of 0x08821330's answer, 0x0887C408 (fighter, +337, 0x207), +1 = 1 and 0x0886163C (fighter,
 * 0x40) (s0 kept, 0x20 frame). */
SFA_FUNC(089AFFAC, shift_a0_2a64_c408_207_163c_40) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = (uint32_t)S8(c->r[16] + 337);
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = (uint32_t)S16(c->r[16] + 18);
    ARG(0) += c->r[5] != 0 ? 0xA0u : 0xFFFFFF60u;
    *H(c->r[16] + 18) = (uint16_t)ARG(0);
    ARG(0) = c->r[16];
    c->r[5] = 2; f_089B2A64(c);
    ARG(0) = c->r[16];
    c->r[5] = 3; f_089B2A64(c);
    ARG(0) = 0x20;
    c->r[5] = c->r[16] + 0x52;
    *B(c->r[5]) = 0x20;
    ARG(0) = c->r[16]; f_08821330(c);
    ARG(0) = (uint32_t)S16(c->r[2] + 18);
    c->r[5] = c->r[16] + 0x6C;
    *H(c->r[5]) = (uint16_t)ARG(0);
    c->r[5] = (uint32_t)S8(c->r[16] + 337);
    ARG(0) = c->r[16];
    c->r[6] = 0x207; f_0887C408(c);
    ARG(0) = 1;
    *B(c->r[16] + 1) = 1;
    ARG(0) = c->r[16];
    c->r[5] = 0x40; f_0886163C(c);
    frame_s0_out_tails464(c);
}

/* (fighter): +82 two down and it shakes about its spot at +820 (+18, +22) by the byte pair for +82's low
 * four bits at 0x08A495D8; once +82 is zero +7 = 6, it is back on the spot, turns round (+11) and
 * 0x0886163C (fighter, 0xA); until then 0x08861848 (0x20 frame). */
SFA_FUNC(088F64C4, shake_about_334_163c_a) {
    c->r[29] -= 0x20;
    ARG(2) = ARG(0);
    ARG(0) = (uint32_t)S16(ARG(2) + 82) - 2;
    *H(ARG(2) + 82) = (uint16_t)ARG(0);
    ARG(3) = (uint32_t)S16(ARG(2) + 82);
    c->r[8] = 0x08A495D8u;
    ARG(1) = ARG(2) + 0x334;
    ARG(0) = (ARG(3) & 0xF) + c->r[8];
    c->r[9] = (uint32_t)S16(ARG(1) + 2);
    c->r[8] = c->r[9] + (uint32_t)S8(ARG(0) + 1);
    *H(ARG(2) + 22) = (uint16_t)c->r[8];
    c->r[8] = (uint32_t)S16(ARG(1));
    c->r[9] = (uint32_t)S8(ARG(0));
    ARG(0) = ARG(2);
    c->r[8] += c->r[9];
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(2) + 18) = (uint16_t)c->r[8];
    if (ARG(3) != 0) { f_08861848(c); frame_out_tails464(c); return; }
    *B(ARG(0) + 7) = 6;
    ARG(2) = (uint32_t)S16(ARG(1));
    ARG(3) = *B(ARG(0) + 11);
    *H(ARG(0) + 18) = (uint16_t)ARG(2);
    ARG(1) = (uint32_t)S16(ARG(1) + 2);
    ARG(2) = ARG(3) ^ 1;
    *H(ARG(0) + 22) = (uint16_t)ARG(1);
    *B(ARG(0) + 11) = (uint8_t)ARG(2);
    ARG(1) = 0xA; f_0886163C(c);
    frame_out_tails464(c);
}



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08862004(Cpu *c);
void f_08864888(Cpu *c);
void f_0886B144(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_0886DEC8(Cpu *c);
void f_0886E3CC(Cpu *c);

static void tail_s0_s1_tails465(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): 0x08861848; when its +77 is set, +7 one up, in the air (+73 = 1), its speeds set (+96
 * -0x20000, +104 0, +100 0x60000, +108 -0x6000), 0x0886DDCC, 0x0886B144 (fighter, 0x62) and 0x0886E3CC
 * (fighter, the byte at 0x08A53755, 4) and (its opponent (+92), the byte at 0x08A53757, 4); else
 * 0x0886DEC8 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(08908624, after_1848_by_77_leap_e3cc_pair) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0); f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) { ARG(0) = c->r[16]; f_0886DEC8(c); tail_s0_s1_tails465(c); return; }
    ARG(0) = *B(c->r[16] + 7) + 1u;
    c->r[5] = 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 73) = 1;
    *W(c->r[16] + 96) = 0xFFFE0000u;
    *W(c->r[16] + 104) = 0;
    ARG(0) = 0x60000;
    c->r[5] = 0xFFFFA000u;
    *W(c->r[16] + 100) = 0x60000;
    *W(c->r[16] + 108) = 0xFFFFA000u;
    ARG(0) = c->r[16]; f_0886DDCC(c);
    ARG(0) = c->r[16];
    c->r[5] = 0x62; f_0886B144(c);
    c->r[17] = 0x08A53754u;
    c->r[5] = *B(c->r[17] + 1);
    ARG(0) = c->r[16];
    c->r[6] = 4; f_0886E3CC(c);
    ARG(0) = *W(c->r[16] + 92);
    c->r[5] = *B(c->r[17] + 3);
    c->r[6] = 4; f_0886E3CC(c);
    tail_s0_s1_tails465(c);
}

/* (fighter, step): when 0x08862004 answers, +235, +20 and +73 cleared, 0x08864888 and at step 1, 0, 3, 2
 * (+4..+7) 0x088616EC (fighter, step); else 0x08861848 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(0894311C, by_2004_land_4888_16ec_at_1032) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = c->r[5] << 16;
    c->r[16] = ARG(0);
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = (uint32_t)((int32_t)c->r[17] >> 16); f_08862004(c);
    if (c->r[2] == 0) { ARG(0) = c->r[16]; f_08861848(c); tail_s0_s1_tails465(c); return; }
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    *B(c->r[16] + 235) = 0;
    ARG(0) <<= 16;
    *H(c->r[16] + 20) = (uint16_t)ARG(0);
    *B(c->r[16] + 73) = 0;
    ARG(0) = c->r[16]; f_08864888(c);
    ARG(0) = *B(c->r[16] + 4);
    c->r[5] = 1;
    if (ARG(0) == c->r[5]) {
        ARG(0) = *B(c->r[16] + 5);
        if (ARG(0) == 0) {
            ARG(0) = *B(c->r[16] + 6);
            c->r[5] = 3;
            if (ARG(0) == c->r[5]) {
                ARG(0) = *B(c->r[16] + 7);
                c->r[5] = 2;
                int two = ARG(0) == c->r[5];
                c->r[5] = c->r[17] & 0xFFFF;
                if (two) { ARG(0) = c->r[16]; f_088616EC(c); }
            }
        }
    }
    tail_s0_s1_tails465(c);
}



void f_08821330(Cpu *c);
void f_0886163C(Cpu *c);
void f_08861674(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0887C408(Cpu *c);
void f_0887CF24(Cpu *c);

static void frame_out_tails466(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails466(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): +82 two down and it shakes about its spot (+18, +22) by the byte pair for +82's low four
 * bits in the table; once +82 is zero step 1, 0, 0, 0 (+4..+7), it is back on the spot and 0x0886163C
 * (fighter, 0); until then 0x08861848 (0x20 frame). Three copies. */
static void shake_about_163c_0_at(Cpu *c, uint32_t spot, uint32_t table, const uint32_t *b) {
    c->r[29] -= 0x20;
    c->r[6] = ARG(0);
    ARG(0) = (uint32_t)S16(c->r[6] + 82) - 2;
    *H(c->r[6] + 82) = (uint16_t)ARG(0);
    c->r[7] = (uint32_t)S16(c->r[6] + 82);
    c->r[8] = table;
    c->r[5] = c->r[6] + spot;
    ARG(0) = (c->r[7] & 0xF) + c->r[8];
    c->r[9] = (uint32_t)S16(c->r[5] + 2);
    c->r[8] = c->r[9] + (uint32_t)S8(ARG(0) + 1);
    *H(c->r[6] + 22) = (uint16_t)c->r[8];
    c->r[8] = (uint32_t)S16(c->r[5]);
    c->r[9] = (uint32_t)S8(ARG(0));
    ARG(0) = c->r[6];
    c->r[8] += c->r[9];
    *W(c->r[29] + 16) = c->r[31];
    *H(c->r[6] + 18) = (uint16_t)c->r[8];
    if (c->r[7] != 0) { c->r[31] = b[0]; f_08861848(c); frame_out_tails466(c); return; }
    c->r[6] = ARG(0);
    ARG(0) = 1;
    *B(c->r[6] + 4) = 1;
    *B(c->r[6] + 5) = 0;
    *B(c->r[6] + 6) = 0;
    *B(c->r[6] + 7) = 0;
    c->r[7] = (uint32_t)S16(c->r[5]);
    ARG(0) = c->r[6];
    *H(c->r[6] + 18) = (uint16_t)c->r[7];
    c->r[7] = (uint32_t)S16(c->r[5] + 2);
    c->r[5] = 0;
    *H(c->r[6] + 22) = (uint16_t)c->r[7]; c->r[31] = b[1]; f_0886163C(c);
    frame_out_tails466(c);
}

/* (fighter): 0x08861848 while its +77 is set; else in the air (+73 = 1), y (+20) by +100, x (+16) by +96
 * and +100 by +108, and once y (+22) is down to its floor (+132) +7 = 3, it stands on it, +235 and +73
 * cleared and 0x08861674 (fighter, 0x20); until then 0x08861848 (0x20 frame). Two copies. */
static void arc_land_1674_20_at(Cpu *c, const uint32_t *b) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] != 0) { c->r[31] = b[0]; f_08861848(c); frame_out_tails466(c); return; }
    c->r[5] = *W(ARG(0) + 20);
    c->r[6] = *W(ARG(0) + 16);
    c->r[7] = *W(ARG(0) + 100);
    c->r[8] = 1;
    c->r[9] = *W(ARG(0) + 96);
    *B(ARG(0) + 73) = 1;
    c->r[5] += c->r[7];
    c->r[6] += c->r[9];
    *W(ARG(0) + 20) = c->r[5];
    *W(ARG(0) + 16) = c->r[6];
    c->r[6] = *W(ARG(0) + 108);
    c->r[5] = (uint32_t)S16(ARG(0) + 132);
    c->r[6] = c->r[7] + c->r[6];
    c->r[7] = (uint32_t)S16(ARG(0) + 22);
    *W(ARG(0) + 100) = c->r[6];
    c->r[6] = (int32_t)c->r[5] < (int32_t)c->r[7];
    int above = c->r[6] != 0;
    c->r[6] = 3;
    if (above) { c->r[31] = b[1]; f_08861848(c); frame_out_tails466(c); return; }
    *B(ARG(0) + 7) = 3;
    *H(ARG(0) + 22) = (uint16_t)c->r[5];
    c->r[5] = 0;
    *B(ARG(0) + 235) = 0;
    *B(ARG(0) + 73) = 0;
    *H(ARG(0) + 20) = 0;
    c->r[5] = 0x20; c->r[31] = b[2]; f_08861674(c);
    frame_out_tails466(c);
}

SFA_FUNC(088F68AC, shake_about_334_163c_0) {
    static const uint32_t b[2] = { 0x088F694Cu, 0x088F6938u };
    shake_about_163c_0_at(c, 0x334, 0x08A49604u, b);
}

SFA_FUNC(088F6DC0, arc_land_1674_20) {
    static const uint32_t b[3] = { 0x088F6E68u, 0x088F6E54u, 0x088F6E40u };
    arc_land_1674_20_at(c, b);
}

/* (obj): its opponent's (+92) +824 cleared, at the opponent's spot (+18, +22) 0x40 up, +5 = 2, the
 * opponent's facing (+11), speeds set (+96 -0x40000, +104 0x500, +100 0xA0000, +108 -0x10000), and with
 * its x within 193 of 0x08821330's answer's (as an unsigned half) +96 0x40000 and +104 -0x500 (s0 kept,
 * 0x20 frame). */
SFA_FUNC(0898179C, launch_from_opponent_by_1330) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *W(c->r[16] + 92);
    c->r[5] = ARG(0) + 0x334;
    *B(c->r[5] + 4) = 0;
    c->r[5] = (uint32_t)S16(ARG(0) + 18);
    *H(c->r[16] + 18) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)S16(ARG(0) + 22);
    *H(c->r[16] + 22) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    c->r[6] = 2;
    *B(c->r[16] + 5) = 2;
    c->r[5] += 0x40;
    *H(c->r[16] + 22) = (uint16_t)c->r[5];
    c->r[5] = *B(ARG(0) + 11);
    c->r[6] = 0xFFFC0000u;
    *B(c->r[16] + 11) = (uint8_t)c->r[5];
    c->r[5] = 0x500;
    *W(c->r[16] + 96) = 0xFFFC0000u;
    *W(c->r[16] + 104) = 0x500;
    *W(c->r[16] + 100) = 0xA0000;
    c->r[5] = 0xFFFF0000u;
    *W(c->r[29] + 20) = c->r[31];
    *W(c->r[16] + 108) = 0xFFFF0000u; f_08821330(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 18);
    c->r[5] = (uint32_t)S16(c->r[2] + 18);
    ARG(0) = (ARG(0) - c->r[5]) & 0xFFFF;
    ARG(0) = (int32_t)ARG(0) < 193;
    int near = ARG(0) != 0;
    ARG(0) = 0x40000;
    if (near) {
        c->r[5] = 0xFFFFFB00u;
        *W(c->r[16] + 96) = 0x40000;
        *W(c->r[16] + 104) = 0xFFFFFB00u;
    }
    frame_s0_out_tails466(c);
}

/* (obj): unless its opponent's (+92) +824 is set, at the opponent's spot (+820, +822), +5 = 2, the
 * opponent's facing (+11), speeds set (+96 -0x40000, +104 0x500, +100 0xA0000, +108 -0x10000), and with
 * its x less than 193 past 0x08821330's answer's (for the opponent) +96 0x40000 and +104 -0x500 (s0
 * kept, 0x20 frame). */
SFA_FUNC(089818C8, launch_from_opponent_spot_by_1330) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *W(c->r[16] + 92);
    ARG(0) = c->r[5] + 0x334;
    c->r[6] = (uint32_t)S8(ARG(0) + 4);
    *W(c->r[29] + 20) = c->r[31];
    if (c->r[6] != 0) { frame_s0_out_tails466(c); return; }
    c->r[6] = (uint32_t)S16(ARG(0));
    c->r[7] = 2;
    *H(c->r[16] + 18) = (uint16_t)c->r[6];
    ARG(0) = (uint32_t)S16(ARG(0) + 2);
    *B(c->r[16] + 5) = 2;
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    ARG(0) = *B(c->r[5] + 11);
    c->r[6] = 0xFFFC0000u;
    *B(c->r[16] + 11) = (uint8_t)ARG(0);
    ARG(0) = 0x500;
    *W(c->r[16] + 96) = 0xFFFC0000u;
    *W(c->r[16] + 104) = 0x500;
    ARG(0) = 0xA0000;
    *W(c->r[16] + 100) = 0xA0000;
    ARG(0) = 0xFFFF0000u;
    *W(c->r[16] + 108) = 0xFFFF0000u;
    ARG(0) = c->r[5]; f_08821330(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 18);
    c->r[5] = (uint32_t)S16(c->r[2] + 18);
    ARG(0) = (uint32_t)((int32_t)((ARG(0) - c->r[5]) << 16) >> 16);
    ARG(0) = (int32_t)ARG(0) < 193;
    int near = ARG(0) != 0;
    ARG(0) = 0x40000;
    if (near) {
        c->r[5] = 0xFFFFFB00u;
        *W(c->r[16] + 96) = 0x40000;
        *W(c->r[16] + 104) = 0xFFFFFB00u;
    }
    frame_s0_out_tails466(c);
}

/* (fighter): +6 and +1 = 1, +100 its x word (+16), +96 0x70000 facing right (else -0x70000), x (+18)
 * from the object at 0x092E88A0 (-0x30 facing right, else +0x1B0), +10 cleared, +108 that object's x +
 * 0xA0 (0xE0) in the high half, 0x0887CF24 (fighter, fighter + 10), 0x0887C408 (fighter, +337, 0x221)
 * and 0x088616EC (fighter, 0x29) (s0 kept, 0x20 frame). */
SFA_FUNC(088F6604, launch_from_88a0_cf24_c408_221) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 1;
    c->r[5] = *W(c->r[16] + 16);
    *B(c->r[16] + 6) = 1;
    *B(c->r[16] + 1) = 1;
    c->r[6] = *B(c->r[16] + 11);
    *W(c->r[16] + 100) = c->r[5];
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = 0x092E88A0u;
    if (c->r[6] != 0) {
        c->r[5] = 0x70000;
        *W(c->r[16] + 96) = 0x70000;
        c->r[5] = (uint32_t)S16(ARG(0) + 18) - 0x30;
        c->r[6] = 0xA0;
    } else {
        c->r[5] = 0xFFF90000u;
        *W(c->r[16] + 96) = 0xFFF90000u;
        c->r[5] = (uint32_t)S16(ARG(0) + 18) + 0x1B0;
        c->r[6] = 0xE0;
    }
    *H(c->r[16] + 18) = (uint16_t)c->r[5];
    ARG(0) = (uint32_t)S16(ARG(0) + 18);
    *B(c->r[16] + 10) = 0;
    ARG(0) = (ARG(0) + c->r[6]) << 16;
    *W(c->r[16] + 108) = ARG(0);
    c->r[5] = c->r[16] + 0xA;
    ARG(0) = c->r[16]; f_0887CF24(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 337);
    ARG(0) = c->r[16];
    c->r[6] = 0x221; f_0887C408(c);
    ARG(0) = c->r[16];
    c->r[5] = 0x29; f_088616EC(c);
    frame_s0_out_tails466(c);
}



void f_0882E1A0(Cpu *c);
void f_0886163C(Cpu *c);
void f_08861674(Cpu *c);
void f_08861848(Cpu *c);
void f_08862004(Cpu *c);
void f_08863A50(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0886E3CC(Cpu *c);
void f_0887C614(Cpu *c);
void f_0887DD30(Cpu *c);

static void frame_s0_out_tails467(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails467(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter, held): every fourth frame (+825) 0x0887DD30 (fighter, 0x68) and 0x0886E3CC (held, 9, 4) and
 * (fighter, 9, 4); +82 one down and below zero +7 = 4, 0x0882E1A0, +82 = 0x40 and 0x0886163C (fighter,
 * 0) (s0, s1 kept, 0x20 frame). Two copies. */
static void hold_tick_dd30_68_count_82_at(Cpu *c, const uint32_t *b) {
    c->r[29] -= 0x20;
    c->r[6] = ARG(0) + 0x334;
    c->r[7] = (uint32_t)S8(c->r[6] + 5) + 1;
    *B(c->r[6] + 5) = (uint8_t)c->r[7];
    c->r[7] = (uint32_t)S8(c->r[6] + 5);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = ARG(0);
    ARG(0) = c->r[7] & 3;
    c->r[7] = ARG(0) << 24;
    *B(c->r[6] + 5) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[7] >> 24);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = c->r[5];
    if (ARG(0) == 0) {
        ARG(0) = c->r[17];
        c->r[5] = 0x68; c->r[31] = b[0]; f_0887DD30(c);
        ARG(0) = c->r[16];
        c->r[5] = 9;
        c->r[6] = 4; c->r[31] = b[1]; f_0886E3CC(c);
        ARG(0) = c->r[17];
        c->r[5] = 9;
        c->r[6] = 4; c->r[31] = b[2]; f_0886E3CC(c);
    }
    ARG(0) = (uint32_t)S16(c->r[17] + 82) - 1;
    c->r[5] = ARG(0) << 16;
    *H(c->r[17] + 82) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
    int keep = (int32_t)ARG(0) >= 0;
    ARG(0) = 4;
    if (!keep) {
        *B(c->r[17] + 7) = 4;
        ARG(0) = c->r[17]; c->r[31] = b[3]; f_0882E1A0(c);
        ARG(0) = 0x40;
        *H(c->r[17] + 82) = 0x40;
        ARG(0) = c->r[17];
        c->r[5] = 0; c->r[31] = b[4]; f_0886163C(c);
    }
    tail_s0_s1_tails467(c);
}

/* (fighter): when 0x08862004 answers while falling (+100 negative), step 1, 0, 3, 2 (+4..+7), y on its
 * floor, +73 and +235 cleared, +573 = 1, 0x0887C614 and 0x0886163C (fighter, 0x11); otherwise once bit 7
 * of +75 is set step 1, 0, 3, 1 and +235 cleared, and 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(0885D7D8, by_2004_land_step_1032_163c_11) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); f_08862004(c);
    if (c->r[2] != 0) {
        ARG(0) = *W(c->r[16] + 100);
        int rising = (int32_t)ARG(0) >= 0;
        ARG(0) = 1;
        if (!rising) {
            *B(c->r[16] + 4) = 1;
            *B(c->r[16] + 5) = 0;
            ARG(0) = 3;
            c->r[5] = (uint32_t)S16(c->r[16] + 132);
            c->r[6] = 2;
            *B(c->r[16] + 6) = 3;
            *B(c->r[16] + 7) = 2;
            ARG(0) = c->r[5] << 16;
            *W(c->r[16] + 20) = ARG(0);
            *B(c->r[16] + 73) = 0;
            ARG(0) = 1;
            *B(c->r[16] + 235) = 0;
            *B(c->r[16] + 573) = 1;
            ARG(0) = c->r[16]; f_0887C614(c);
            ARG(0) = c->r[16];
            c->r[5] = 0x11; f_0886163C(c);
            frame_s0_out_tails467(c);
            return;
        }
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 75) & 0x80;
    int none = ARG(0) == 0;
    ARG(0) = 1;
    if (!none) {
        *B(c->r[16] + 4) = 1;
        c->r[5] = 3;
        *B(c->r[16] + 5) = 0;
        *B(c->r[16] + 6) = 3;
        *B(c->r[16] + 7) = 1;
        *B(c->r[16] + 235) = 0;
    }
    ARG(0) = c->r[16]; f_08861848(c);
    frame_s0_out_tails467(c);
}

SFA_FUNC(088F639C, hold_tick_dd30_68_count_82) {
    static const uint32_t b[5] = { 0x088F63E8u, 0x088F63F8u, 0x088F6408u, 0x088F6430u, 0x088F6444u };
    hold_tick_dd30_68_count_82_at(c, b);
}

/* (fighter): +7 = 3, +235 = 1, +192 = 2, 0x08863A50, 0x0886CA2C (fighter, +194), then 0x08861674
 * (fighter, +194 + 0x12 (0x18 with +78 set), + 3 more with +193 set), or at +194 = 2 with bit 2 of +290
 * set 0x0886CA2C (fighter, 2) and 0x08861674 (fighter, 0x1E) (s0, s1 kept, 0x20 frame). */
SFA_FUNC(08914BF4, step_3_ca2c_1674_by_290_4) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 3;
    c->r[5] = 1;
    *B(c->r[16] + 7) = 3;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 2;
    *B(c->r[16] + 235) = 1;
    *B(c->r[16] + 192) = 2;
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; f_08863A50(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; f_0886CA2C(c);
    c->r[6] = (uint32_t)S8(c->r[16] + 78);
    ARG(0) = c->r[6] != 0 ? 0x18u : 0x12u;
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    c->r[7] = (uint32_t)S8(c->r[16] + 193);
    c->r[6] = ARG(0);
    if (c->r[7] != 0) {
        c->r[6] = (ARG(0) + 3) & 0xFFFF;
        c->r[5] = c->r[6] + c->r[5];
    } else if (c->r[5] != c->r[17]) {
        c->r[5] = c->r[6] + c->r[5];
    } else {
        ARG(0) = *H(c->r[16] + 290) & 4;
        c->r[5] = c->r[6] + c->r[5];
        if (ARG(0) != 0) {
            ARG(0) = c->r[16];
            c->r[5] = 2; f_0886CA2C(c);
            ARG(0) = c->r[16];
            c->r[5] = 0x1E; f_08861674(c);
            tail_s0_s1_tails467(c);
            return;
        }
    }
    c->r[5] &= 0xFFFF;
    ARG(0) = c->r[16]; f_08861674(c);
    tail_s0_s1_tails467(c);
}



void f_08821330(Cpu *c);
void f_0886163C(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861724(Cpu *c);
void f_08861848(Cpu *c);
void f_0886A6D4(Cpu *c);
void f_0887C408(Cpu *c);

static void frame_out_tails468(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails468(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): +78 and +73 = -1, +100 = 0x10000, +104 cleared, +96 0x60000 with its +134 set (else
 * -0x60000); with +816 clear +108 = -0x6800, else +7 = 3, +82 = 0x10, +108 = -0x5800, 0x0887C408 (fighter,
 * +337, +414 + 0x205) and 0x08861724 (fighter, 0x2D) (s0 kept, 0x20 frame). */
SFA_FUNC(0885D6C4, knocked_by_816_c408_1724) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 0xFFFFFFFFu;
    *B(c->r[16] + 78) = 0xFF;
    c->r[6] = *W(c->r[16] + 816);
    *B(c->r[16] + 73) = 0xFF;
    ARG(0) = (uint32_t)S8(c->r[16] + 134);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 0x10000;
    if (c->r[6] == 0) {
        c->r[6] = 0xFFFF9800u;
        *W(c->r[16] + 100) = 0x10000;
        *W(c->r[16] + 108) = 0xFFFF9800u;
        *W(c->r[16] + 104) = 0;
        ARG(0) = ARG(0) != 0 ? 0x60000u : 0xFFFA0000u;
        *W(c->r[16] + 96) = ARG(0);
        frame_s0_out_tails468(c);
        return;
    }
    c->r[6] = 3;
    c->r[7] = 0x10;
    *B(c->r[16] + 7) = 3;
    *H(c->r[16] + 82) = 0x10;
    c->r[6] = 0xFFFFA800u;
    *W(c->r[16] + 100) = 0x10000;
    *W(c->r[16] + 108) = 0xFFFFA800u;
    *W(c->r[16] + 104) = 0;
    ARG(0) = ARG(0) != 0 ? 0x60000u : 0xFFFA0000u;
    *W(c->r[16] + 96) = ARG(0);
    c->r[5] = (uint32_t)S8(c->r[16] + 337);
    c->r[6] = (uint32_t)S8(c->r[16] + 414);
    ARG(0) = c->r[16];
    c->r[6] += 0x205; f_0887C408(c);
    ARG(0) = c->r[16];
    c->r[5] = 0x2D; f_08861724(c);
    frame_s0_out_tails468(c);
}

/* (fighter): 0x08861848 until bit 7 of its +75 is set; then when 0x0886A6D4 (fighter, 0x27) answers, +7
 * one up, it faces right (+11) when (with +373 set) it is past 0xC0 right of 0x08821330's answer, or
 * (with +373 clear and bits 0..1 of +362 set) bit 1 is clear, and 0x088616EC (fighter, 2); else +7 = 3
 * and 0x088616EC (fighter, 0x46) (s0 kept, 0x20 frame). */
SFA_FUNC(089BD71C, by_75_a6d4_27_face_16ec_2) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] >= 0) { ARG(0) = c->r[16]; f_08861848(c); frame_s0_out_tails468(c); return; }
    ARG(0) = c->r[16];
    c->r[5] = 0x27; f_0886A6D4(c);
    int got = c->r[2] != 0;
    ARG(0) = 3;
    if (!got) {
        *B(c->r[16] + 7) = 3;
        ARG(0) = c->r[16];
        c->r[5] = 0x46; f_088616EC(c);
        frame_s0_out_tails468(c);
        return;
    }
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = (uint32_t)S8(c->r[16] + 373);
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = c->r[16]; f_08821330(c);
        ARG(0) = (uint32_t)S16(c->r[2] + 18);
        c->r[5] = (uint32_t)S16(c->r[16] + 18);
        ARG(0) += 0xC0;
        ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
        int past = ARG(0) != 0;
        ARG(0) = 1;
        *B(c->r[16] + 11) = past ? 1 : 0;
    } else {
        ARG(0) = *H(c->r[16] + 362);
        c->r[5] = ARG(0) & 3;
        ARG(0) &= 2;
        if (c->r[5] != 0) {
            int clear = ARG(0) == 0;
            ARG(0) = 1;
            *B(c->r[16] + 11) = clear ? 1 : 0;
        }
    }
    ARG(0) = c->r[16];
    c->r[5] = 2; f_088616EC(c);
    frame_s0_out_tails468(c);
}

/* (fighter): +82 one down; at zero +7 one up, +100 cleared when rising, and +96 set to reach 0x2E0 (side
 * +337 set) or 0x220 from its x (+16) in the frames its fall (+100 by +108) takes to come down from y
 * (+20) to its floor (+132) (0 when none), then 0x0886163C (fighter, 0x31) (0x20 frame). */
SFA_FUNC(0899E20C, count_82_aim_fall_163c_31) {
    c->r[29] -= 0x20;
    ARG(2) = (uint32_t)S16(ARG(0) + 82) - 1;
    ARG(3) = ARG(2) << 16;
    ARG(1) = (uint32_t)((int32_t)ARG(3) >> 16);
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = (uint16_t)ARG(2);
    if (ARG(1) != 0) { frame_out_tails468(c); return; }
    ARG(1) = *B(ARG(0) + 7);
    ARG(2) = (uint32_t)S16(ARG(0) + 132);
    ARG(1) += 1;
    c->r[8] = *W(ARG(0) + 20);
    *B(ARG(0) + 7) = (uint8_t)ARG(1);
    ARG(1) = ARG(2) << 16;
    ARG(2) = *W(ARG(0) + 100);
    c->r[8] -= ARG(1);
    if ((int32_t)ARG(2) > 0) *W(ARG(0) + 100) = 0;
    ARG(3) = *W(ARG(0) + 100);
    ARG(1) = 0;
    ARG(2) = *W(ARG(0) + 108);
    for (;;) {
        if ((int32_t)c->r[8] <= 0) break;
        int up = (int32_t)ARG(2) >= 0;
        c->r[8] += ARG(3);
        if (up) break;
        ARG(3) += ARG(2);
        ARG(1) += 1;
    }
    if (ARG(1) == 0) {
        *W(ARG(0) + 96) = 0;
    } else {
        ARG(3) = (uint32_t)S8(ARG(0) + 337);
        ARG(2) = *W(ARG(0) + 16);
        ARG(3) = ARG(3) != 0 ? 0x2E00000u : 0x2200000u;
        ARG(2) = ARG(3) - ARG(2);
        DIV(c, ARG(2), ARG(1));
        ARG(1) = c->lo;
        *W(ARG(0) + 96) = ARG(1);
    }
    ARG(1) = 0x31; f_0886163C(c);
    frame_out_tails468(c);
}



void f_08861674(Cpu *c);
void f_08863114(Cpu *c);
void f_08867708(Cpu *c);
void f_08868640(Cpu *c);
void f_0886A264(Cpu *c);
void f_0886A2D8(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_088EED14(Cpu *c);
void f_088EED9C(Cpu *c);
void f_088EEEE4(Cpu *c);
void f_088EEF64(Cpu *c);
void f_088EF01C(Cpu *c);
void f_088EF0D8(Cpu *c);
void f_088EF288(Cpu *c);

static void tail_s0_s1_tails469(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* Four copies: 0x08867708 (s0, the fighter's input at +off, n); when it holds, the move (s0) and its
 * result; a0 back to s0 and a1 to the next input either way. */
static int input_7708_then_at(Cpu *c, uint32_t off, uint32_t n, void (*move)(Cpu *), uint32_t next,
                              const uint32_t *b) {
    c->r[5] = c->r[16] + off;
    ARG(0) = c->r[16];
    c->r[6] = n; c->r[31] = b[0]; f_08867708(c);
    c->r[5] = c->r[16] + next;
    if (c->r[2] == 0) return 0;
    ARG(0) = c->r[16]; c->r[31] = b[1]; move(c);
    if (c->r[2] != 0) return 1;
    c->r[5] = c->r[16] + next;
    return 0;
}

/* (tail, s0 a fighter): the specials tried in turn, each by its input then its move, until one starts:
 * 0x088EF01C (input +0x380, 0x11), 0x088EEF64 (+0x350, 1), 0x088EEEE4 (+0x358, 5), 0x088EF288 (+0x360,
 * 4), 0x088EF0D8 (0x08868640, +0x378, 0x22), 0x088EED9C (0x0886A264) and 0x088EED14 (0x0886A2D8); then
 * the caller's s0 and ra back and its 0x20 frame gone. */
SFA_FUNC(088EEB50, specials_tail_ef01c) {
    static const uint32_t b0[2] = { 0x088EEB60u, 0x088EEB70u }, b1[2] = { 0x088EEB88u, 0x088EEB98u };
    static const uint32_t b2[2] = { 0x088EEBB0u, 0x088EEBC0u }, b3[2] = { 0x088EEBD8u, 0x088EEBE8u };
    if (input_7708_then_at(c, 0x380, 0x11, f_088EF01C, 0x350, b0)) goto out;
    if (input_7708_then_at(c, 0x350, 1, f_088EEF64, 0x358, b1)) goto out;
    if (input_7708_then_at(c, 0x358, 5, f_088EEEE4, 0x360, b2)) goto out;
    if (input_7708_then_at(c, 0x360, 4, f_088EF288, 0x378, b3)) goto out;
    ARG(0) = c->r[16];
    c->r[6] = 0x22; f_08868640(c);
    if (c->r[2] != 0) {
        ARG(0) = c->r[16]; f_088EF0D8(c);
        if (c->r[2] != 0) goto out;
    }
    ARG(0) = c->r[16]; f_0886A264(c);
    if (c->r[2] != 0) {
        ARG(0) = c->r[16]; f_088EED9C(c);
        if (c->r[2] != 0) goto out;
    }
    ARG(0) = c->r[16]; f_0886A2D8(c);
    if (c->r[2] != 0) { ARG(0) = c->r[16]; f_088EED14(c); }
out:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): +7 one up, +11 = +697, +235 = 1, 0x08863114 and 0x0886CA2C (fighter, +194); then the move
 * 6 + +194 * 2 by 0x08861674, one more (the strong one) when +373 is set or +386 is not 1 and the side's
 * half at 0x08A6A386 is below +508, else when bit 0 of +290 is clear (s0, s1 kept, 0x20 frame). */
SFA_FUNC(08925884, start_move_6_by_290_508) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 1;
    *B(c->r[16] + 11) = (uint8_t)c->r[5];
    *B(c->r[16] + 235) = 1;
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; f_08863114(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; f_0886CA2C(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    uint32_t move = ((c->r[5] << 1) + 6) & 0xFFFF;
    int strong;
    if (S8(c->r[16] + 373) != 0 || S8(c->r[16] + 386) != 1) {
        c->r[5] = (uint32_t)S16(c->r[5] * 2 + 0x08A6A386u);
        c->r[6] = (uint32_t)S16(c->r[16] + 508);
        strong = (int32_t)c->r[5] < (int32_t)c->r[6];
    } else {
        c->r[6] = 0x08A70000u;
        strong = (*H(c->r[16] + 290) & 1) == 0;
    }
    if (strong) move = (move + 1) & 0xFFFF;
    c->r[5] = move;
    ARG(0) = c->r[16]; f_08861674(c);
    tail_s0_s1_tails469(c);
}



void f_0882196C(Cpu *c);

static void frame_out_tails470(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

/* (obj): one step on (+4) with +72 and +9 = 1, +12 = 1 and +13 = 0x19, its owner's (+88) +338 (+78),
 * +24, +14, +11, +38 and position; the up speed's half +100 (turned with facing) in the scratch half
 * 0x08B03FA0 is added to x and the word +108 to y; then 0x0882196C (obj, the word +24 of 0x08A6A780)
 * (0x20 frame). */
SFA_FUNC(0892F34C, place_by_owner_3fa0) {
    c->r[29] -= 0x20;
    ARG(2) = *W(ARG(0) + 88);
    ARG(3) = 1;
    *B(ARG(0) + 4) = (uint8_t)(*B(ARG(0) + 4) + 1);
    *B(ARG(0) + 72) = 1;
    *B(ARG(0) + 9) = 1;
    *B(ARG(0) + 78) = *B(ARG(2) + 338);
    *H(ARG(0) + 24) = *H(ARG(2) + 24);
    *B(ARG(0) + 12) = *B(ARG(2) + 12);
    *B(ARG(0) + 14) = *B(ARG(2) + 14);
    *B(ARG(0) + 11) = *B(ARG(2) + 11);
    *H(ARG(0) + 38) = *H(ARG(2) + 38);
    *H(ARG(0) + 18) = *H(ARG(2) + 18);
    ARG(1) = (uint32_t)S16(ARG(2) + 22);
    *B(ARG(0) + 12) = 1;
    *H(ARG(0) + 22) = (uint16_t)ARG(1);
    c->r[8] = 0x19;
    ARG(1) = *W(ARG(0) + 100);
    *B(ARG(0) + 13) = 0x19;
    ARG(2) = 0x08B00000u;
    *H(ARG(2) + 16288) = (uint16_t)ARG(1);
    ARG(3) = *B(ARG(0) + 11);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = (uint32_t)S16(ARG(2) + 16288);
    if (ARG(3) != 0) {
        *H(ARG(2) + 16288) = (uint16_t)(0 - ARG(1));
        ARG(1) = (uint32_t)S16(ARG(2) + 16288);
    }
    ARG(2) = (uint32_t)S16(ARG(0) + 18);
    ARG(3) = (uint32_t)S16(ARG(0) + 22);
    *H(ARG(0) + 18) = (uint16_t)(ARG(2) + ARG(1));
    ARG(2) = *W(ARG(0) + 108);
    ARG(1) = ARG(3) + ARG(2);
    *H(ARG(0) + 22) = (uint16_t)ARG(1);
    ARG(1) = *W(0x08A6A780u + 24);
    f_0882196C(c);
    frame_out_tails470(c);
}



void f_0882196C(Cpu *c);
void f_08861674(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08863114(Cpu *c);
void f_0886B68C(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_0886E3CC(Cpu *c);
void f_08912FEC(Cpu *c);

static void frame_out_tails471(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void tail_s0_s1_tails471(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* Two copies: the fighter (a0): +235 and +7 = 1, +11 = +697 and 0x08863114; side 1 with bit 1 of +290 dashes (+7 = 2,
 * 0x0886CA2C (fighter, 1), the move 0x1E); else 0x0886CA2C (fighter, +194) and the move +194 * 2, one
 * more when the side's half in the table is below +508 (with +373 set or +386 not positive), else when
 * bit 0 of +290 is clear, by 0x08861674 (s0, s1 kept, 0x20 frame). */
static void start_move_by_table_290_at(Cpu *c, uint32_t table, const uint32_t *b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 1;
    ARG(0) = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 235) = 1;
    *B(c->r[16] + 7) = 1;
    *B(c->r[16] + 11) = (uint8_t)ARG(0);
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = b[0]; f_08863114(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[5] = ARG(0);
    if (ARG(0) == c->r[17] && (*H(c->r[16] + 290) & 2) != 0) {
        *B(c->r[16] + 7) = 2;
        ARG(0) = c->r[16];
        c->r[5] = 1; c->r[31] = b[1]; f_0886CA2C(c);
        ARG(0) = c->r[16];
        c->r[5] = 0x1E; c->r[31] = b[2]; f_08861674(c);
        tail_s0_s1_tails471(c);
        return;
    }
    c->r[5] = ARG(0);
    ARG(0) = c->r[16]; c->r[31] = b[3]; f_0886CA2C(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[6] = (uint32_t)S8(c->r[16] + 373);
    c->r[5] = ARG(0) << 1;
    int strong;
    if (c->r[6] == 0 && (int32_t)S8(c->r[16] + 386) > 0) {
        c->r[6] = (uint32_t)S8(c->r[16] + 386);
        ARG(0) = *H(c->r[16] + 290) & 1;
        strong = ARG(0) == 0;
    } else {
        c->r[6] = (uint32_t)S16(c->r[16] + 508);
        ARG(0) = (int32_t)S16(ARG(0) * 2 + table) < (int32_t)c->r[6];
        strong = ARG(0) != 0;
    }
    if (strong) c->r[5] += 1;
    c->r[5] &= 0xFFFF;
    ARG(0) = c->r[16]; c->r[31] = b[4]; f_08861674(c);
    tail_s0_s1_tails471(c);
}

/* (fighter): the start with the halves at 0x08A49620. */
SFA_FUNC(088F6AF4, start_move_by_9620_290) {
    static const uint32_t b[5] = { 0x088F6B24u, 0x088F6B54u, 0x088F6B60u, 0x088F6B70u, 0x088F6BD4u };
    start_move_by_table_290_at(c, 0x08A49620u, b);
}

/* (fighter): while +77 is set 0x08861848 and 0x0886DDCC; else 0x08912FEC, and falling with y below the
 * floor +132 it lands: +7 one up, y the floor (+73 cleared), 0x0886E3CC (0xA, 0x14) for it and (9, 0xA)
 * for its opponent (+92), the shake (+35 of 0x092E1228 = 0x40), 0x0886B68C (fighter, 0x61), the move 9
 * and 0x0886DDCC; else 0x08861848 and 0x0886DDCC (s0, s1 kept, 0x20 frame). */
SFA_FUNC(0891093C, fall_land_shake_40) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(ARG(0) + 92);
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    uint32_t ra1 = 0x08910964u, ra2 = 0x0891096Cu;
    if (c->r[5] == 0) {
        ARG(0) = c->r[16]; f_08912FEC(c);
        ARG(0) = *W(c->r[16] + 100) & 0x80000000u;
        c->r[5] = 0x80000000u;
        ra1 = 0x08910A34u; ra2 = 0x08910A3Cu;
        if (ARG(0) != 0) {
            c->r[5] = (uint32_t)S16(c->r[16] + 22);
            ARG(0) = (uint32_t)S16(c->r[16] + 132);
            c->r[5] = (int32_t)c->r[5] < (int32_t)ARG(0);
            ra1 = 0x08910A1Cu; ra2 = 0x08910A24u;
            if (c->r[5] != 0) {
                c->r[5] = *B(c->r[16] + 7) + 1;
                ARG(0) <<= 16;
                *B(c->r[16] + 7) = (uint8_t)c->r[5];
                *W(c->r[16] + 20) = ARG(0);
                *B(c->r[16] + 73) = 0;
                ARG(0) = c->r[16];
                c->r[5] = 0xA;
                c->r[6] = 0x14; f_0886E3CC(c);
                ARG(0) = c->r[17];
                c->r[5] = 9;
                c->r[6] = 0xA; f_0886E3CC(c);
                *B(0x092E1228u + 35) = 0x40;
                ARG(0) = c->r[16];
                c->r[5] = 0x61; f_0886B68C(c);
                ARG(0) = c->r[16];
                c->r[5] = 9; f_088616EC(c);
                ARG(0) = c->r[16]; f_0886DDCC(c);
                tail_s0_s1_tails471(c);
                return;
            }
        }
    }
    ARG(0) = c->r[16]; c->r[31] = ra1; f_08861848(c);
    ARG(0) = c->r[16]; c->r[31] = ra2; f_0886DDCC(c);
    tail_s0_s1_tails471(c);
}

/* (obj): one step on (+4) with +72 and +9 = 1, +12 = 1 and +13 = 0x19, its owner's (+88) +338 (+78),
 * +24, +14, +11, +38, position, +86 and +164; the up speed's half +100 (turned with facing) in the scratch
 * half 0x08B03F9E is added to x and the word +108 to y; then 0x0882196C (obj, the word +72 of 0x08A679B8)
 * (0x20 frame). */
SFA_FUNC(08928FAC, place_by_owner_3f9e) {
    c->r[29] -= 0x20;
    ARG(3) = *W(ARG(0) + 88);
    ARG(2) = 1;
    *B(ARG(0) + 4) = (uint8_t)(*B(ARG(0) + 4) + 1);
    *B(ARG(0) + 72) = 1;
    *B(ARG(0) + 9) = 1;
    *B(ARG(0) + 78) = *B(ARG(3) + 338);
    *H(ARG(0) + 24) = *H(ARG(3) + 24);
    *B(ARG(0) + 12) = *B(ARG(3) + 12);
    *B(ARG(0) + 14) = *B(ARG(3) + 14);
    *B(ARG(0) + 11) = *B(ARG(3) + 11);
    *H(ARG(0) + 38) = *H(ARG(3) + 38);
    *H(ARG(0) + 18) = *H(ARG(3) + 18);
    ARG(1) = (uint32_t)S16(ARG(3) + 22);
    *B(ARG(0) + 12) = 1;
    *H(ARG(0) + 22) = (uint16_t)ARG(1);
    c->r[8] = 0x19;
    ARG(1) = *W(ARG(0) + 100);
    *B(ARG(0) + 13) = 0x19;
    ARG(2) = 0x08B00000u;
    *H(ARG(2) + 16286) = (uint16_t)ARG(1);
    c->r[8] = *B(ARG(0) + 11);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = (uint32_t)S16(ARG(2) + 16286);
    if (c->r[8] != 0) {
        *H(ARG(2) + 16286) = (uint16_t)(0 - ARG(1));
        ARG(1) = (uint32_t)S16(ARG(2) + 16286);
    }
    ARG(2) = (uint32_t)S16(ARG(0) + 18);
    c->r[8] = (uint32_t)S16(ARG(0) + 22);
    *H(ARG(0) + 18) = (uint16_t)(ARG(2) + ARG(1));
    ARG(2) = *W(ARG(0) + 108);
    *H(ARG(0) + 22) = (uint16_t)(c->r[8] + ARG(2));
    *H(ARG(0) + 86) = *H(ARG(3) + 86);
    ARG(2) = 0x08A60000u;
    ARG(1) = *W(ARG(3) + 164);
    *W(ARG(0) + 164) = ARG(1);
    ARG(1) = *W(0x08A679B8u + 72);
    f_0882196C(c);
    frame_out_tails471(c);
}



void f_08821368(Cpu *c);
void f_0886163C(Cpu *c);
void f_08861674(Cpu *c);
void f_08863114(Cpu *c);
void f_0886CA2C(Cpu *c);

static void tail_s0_s1_tails474(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* Two copies: (fighter): step 1 at +7, faces +697, +235 set and 0x08863114; by +194 with pad +290 bit 2:
 * 2 is a hop (step 3, airborne, +696 clear, 0x0886CA2C (2), speeds +96 0x18000 the facing way, +100
 * 0x78000, +104 0, +108 -0x5000, 16 up, step 0x1F), others step 2 (+696 clear, 0x0886CA2C (1), step
 * 0x1E); otherwise 0x0886CA2C (+194) and step +194 + 0xF. */
static void hop_or_step_at(Cpu *c, const uint32_t *b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 7) = 1;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 1;
    *B(c->r[16] + 11) = (uint8_t)c->r[5];
    *B(c->r[16] + 235) = 1;
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = b[0]; f_08863114(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[5] = ARG(0);
    if (ARG(0) == 0 || (*H(c->r[16] + 290) & 2) == 0) {
        c->r[5] = ARG(0);
        ARG(0) = c->r[16]; c->r[31] = b[1]; f_0886CA2C(c);
        c->r[5] = ((uint32_t)S8(c->r[16] + 194) + 0xF) & 0xFFFF;
        ARG(0) = c->r[16]; c->r[31] = b[2]; f_08861674(c);
    } else if (ARG(0) == 2) {
        *B(c->r[16] + 7) = 3;
        *B(c->r[16] + 73) = (uint8_t)c->r[17];
        *B(c->r[16] + 696) = 0;
        ARG(0) = c->r[16]; c->r[5] = 2;
        c->r[31] = b[3]; f_0886CA2C(c);
        *W(c->r[16] + 100) = 0x78000;
        *W(c->r[16] + 108) = 0xFFFFB000u;
        c->r[17] = *B(c->r[16] + 11) != 0 ? 0x18000 : 0xFFFE8000u;
        ARG(0) = (uint32_t)S16(c->r[16] + 22);
        *W(c->r[16] + 96) = c->r[17];
        *W(c->r[16] + 104) = 0;
        *H(c->r[16] + 22) = (uint16_t)(ARG(0) + 0x10);
        ARG(0) = c->r[16]; c->r[5] = 0x1F;
        c->r[31] = b[4]; f_08861674(c);
    } else {
        *B(c->r[16] + 7) = 2;
        *B(c->r[16] + 696) = 0;
        ARG(0) = c->r[16]; c->r[5] = 1;
        c->r[31] = b[5]; f_0886CA2C(c);
        ARG(0) = c->r[16]; c->r[5] = 0x1E;
        c->r[31] = b[6]; f_08861674(c);
    }
    tail_s0_s1_tails474(c);
}

/* (fighter): the hop or step. */
SFA_FUNC(089013E4, hop_or_step) {
    static const uint32_t b[7] = { 0x08901418u, 0x089014E0u, 0x089014F4u, 0x08901484u, 0x089014D0u,
                                   0x08901458u, 0x08901464u };
    hop_or_step_at(c, b);
}

/* (fighter, +92 the opponent): phase 3 with 60 at +82 and the CPU's next move: the +692 pick of
 * 0x08A6BC00, or against characters 0xB and 0x19 3 (a roll of 0x08A6BC08 with +61 of 0x092E1228), or
 * by the distance +112 (from 144 a 1 in 64 chance of 2) a roll & 31 of 0x08A6BBC0 (under 128) or
 * 0x08A6BBE0; then 0x0886163C with the move + 0x23 and step 60 for move 3. */
SFA_FUNC(0892E8D0, cpu_pick_move) {
    c->r[29] -= 0x20;
    *B(ARG(0) + 6) = 3;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = (uint32_t)S8(ARG(0) + 692) - 1;
    *H(ARG(0) + 82) = 0x3C;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[17] >= 0) {
        c->r[17] = (uint32_t)S8(c->r[17] + 0x08A6BC00u);
    } else {
        ARG(0) = (uint32_t)S8(*W(c->r[16] + 92) + 338);
        c->r[5] = 0x19;
        if (ARG(0) == 0xB || ARG(0) == c->r[5]) {
            c->r[17] = 3;
            if (S8(0x092E1228u + 61) != 0) {
                f_08821368(c);
                c->r[5] = 0x08A6BC08u;
                c->r[17] = (uint32_t)S8((c->r[2] & 0x1F) + c->r[5]);
            }
        } else {
            int two = 0;
            if (!((int32_t)S16(c->r[16] + 112) < 144)) {
                f_08821368(c);
                c->r[17] = 2;
                two = (c->r[2] & 0x3F) == 0;
            }
            if (!two) {
                f_08821368(c);
                c->r[17] = c->r[2] & 0x1F;
                c->r[17] = (uint32_t)S8(c->r[17] + ((int32_t)S16(c->r[16] + 112) < 128 ? 0x08A6BBC0u : 0x08A6BBE0u));
            }
        }
    }
    c->r[5] = (c->r[17] + 0x23) & 0xFFFF;
    ARG(0) = c->r[16]; f_0886163C(c);
    ARG(0) = 0x3C;
    if (c->r[17] == 3) *B(c->r[16] + 7) = 0x3C;
    tail_s0_s1_tails474(c);
}



void f_08861674(Cpu *c);
void f_08863114(Cpu *c);
void f_0886CA2C(Cpu *c);

static void tail_s0_s1_tails475(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* Two copies: (fighter): faces +697, step 1, +235 set, 0x08863114; at +194 1 with pad +290 bit 2 a hop (step 2,
 * 0x0886CA2C (1), +96 0x36000 the facing way, +100 0x40000, +108 -0x6000, 0x1F); otherwise 0x0886CA2C
 * (+194) and 0x08861674 with +194 * 2 + 6, one on (with +373 or +386 not above 0) when the +194 half of
 * the table is under +508, else when +290 bit 1 is clear, and 0xA read as 0x22 for a negative +386. */
static void attack_or_hop_at(Cpu *c, uint32_t table, const uint32_t *b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 1;
    ARG(0) = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 235) = 1;
    *B(c->r[16] + 7) = 1;
    *B(c->r[16] + 11) = (uint8_t)ARG(0);
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = b[0]; f_08863114(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[5] = ARG(0);
    if (ARG(0) == c->r[17] && (*H(c->r[16] + 290) & 2)) {
        *B(c->r[16] + 7) = 2;
        ARG(0) = c->r[16]; c->r[5] = 1;
        c->r[31] = b[1]; f_0886CA2C(c);
        ARG(0) = 0x36000;
        c->r[5] = *B(c->r[16] + 11);
        *W(c->r[16] + 96) = ARG(0);
        if (c->r[5] == 0) *W(c->r[16] + 96) = 0 - *W(c->r[16] + 96);
        *W(c->r[16] + 100) = 0x40000;
        *W(c->r[16] + 108) = 0xFFFFA000u;
        ARG(0) = c->r[16]; c->r[5] = 0x1F;
        c->r[31] = b[2]; f_08861674(c);
        tail_s0_s1_tails475(c);
        return;
    }
    c->r[5] = ARG(0);
    ARG(0) = c->r[16]; c->r[31] = b[3]; f_0886CA2C(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[7] = (uint32_t)S8(c->r[16] + 373);
    c->r[6] = (ARG(0) << 1) + 6;
    c->r[5] = (uint32_t)S8(c->r[16] + 386);
    if (c->r[7] != 0 || !((int32_t)c->r[5] > 0)) {
        c->r[7] = table;
        ARG(0) = (int32_t)(uint32_t)S16(ARG(0) + ARG(0) + c->r[7]) < (int32_t)(uint32_t)S16(c->r[16] + 508);
        if (ARG(0) != 0) c->r[6] += 1;
    } else {
        ARG(0) = *H(c->r[16] + 290) & 1;
        if (ARG(0) == 0) c->r[6] += 1;
    }
    if ((int32_t)c->r[5] < 0) {
        ARG(0) = 0xA;
        if (c->r[6] == ARG(0)) c->r[6] = 0x22;
    }
    c->r[5] = c->r[6] & 0xFFFF;
    ARG(0) = c->r[16]; c->r[31] = b[4]; f_08861674(c);
    tail_s0_s1_tails475(c);
}

/* (fighter): the attack or hop with its halves at 0x08A49638. */
SFA_FUNC(088F6C80, attack_or_hop_9638) {
    static const uint32_t b[5] = { 0x088F6CB0u, 0x088F6CE0u, 0x088F6D1Cu, 0x088F6D2Cu, 0x088F6DACu };
    attack_or_hop_at(c, 0x08A49638u, b);
}

/* (object, +88 the owner): moves (+16/+96/+104, +20/+100/+108) and counts +82 down in its low byte;
 * with bit 0x80 the high byte counts too, look 7, and once that runs out a fresh pass (+5 on, +82 marked
 * 0x7000) from (0x340, 0x90) going left (or from 0x170 turned round going right without +139) with the
 * owner's layer (-1), look +13 + 3, frame 0x14D and +148 3. */
SFA_FUNC(08900758, flyby_pass) {
    ARG(2) = *W(ARG(0) + 88);
    ARG(3) = *W(ARG(0) + 96);
    c->r[8] = *W(ARG(0) + 104);
    ARG(1) = *W(ARG(0) + 16) + ARG(3);
    c->r[9] = *W(ARG(0) + 20);
    *W(ARG(0) + 16) = ARG(1);
    ARG(1) = ARG(3) + c->r[8];
    ARG(3) = *W(ARG(0) + 100);
    c->r[8] = (uint32_t)S16(ARG(0) + 82);
    *W(ARG(0) + 96) = ARG(1);
    ARG(1) = *W(ARG(0) + 108);
    c->r[9] += ARG(3);
    c->r[8] -= 1;
    *W(ARG(0) + 20) = c->r[9];
    ARG(1) = ARG(3) + ARG(1);
    *H(ARG(0) + 82) = (uint16_t)c->r[8];
    *W(ARG(0) + 100) = ARG(1);
    ARG(1) = (uint32_t)S16(ARG(0) + 82);
    ARG(3) = ARG(1) & 0x80;
    ARG(1) &= 0xFF01;
    if (ARG(3) == 0) return;
    *H(ARG(0) + 82) = (uint16_t)ARG(1);
    ARG(1) = (uint32_t)S16(ARG(0) + 82);
    ARG(3) = 7;
    ARG(1) -= 0x100;
    *H(ARG(0) + 24) = 7;
    *H(ARG(0) + 82) = (uint16_t)ARG(1);
    ARG(1) = (uint32_t)S16(ARG(0) + 82);
    if ((int32_t)ARG(1) >= 0) return;
    ARG(3) = *B(ARG(0) + 5);
    *H(ARG(0) + 82) = (uint16_t)(ARG(1) & 0xFF);
    *B(ARG(0) + 5) = (uint8_t)(ARG(3) + 1);
    *H(ARG(0) + 82) = (uint16_t)((uint32_t)S16(ARG(0) + 82) | 0x7000);
    *H(ARG(0) + 18) = 0x340;
    *H(ARG(0) + 22) = 0x90;
    *W(ARG(0) + 96) = 0;
    *W(ARG(0) + 104) = 0xFFFFC000u;
    *W(ARG(0) + 100) = 0;
    *W(ARG(0) + 108) = 0xC00;
    if (S8(ARG(0) + 139) == 0) {
        *B(ARG(0) + 11) = (uint8_t)(*B(ARG(0) + 11) ^ 1);
        *H(ARG(0) + 18) = 0x170;
        *W(ARG(0) + 104) = 0x4000;
    }
    *B(ARG(0) + 12) = (uint8_t)((uint32_t)S8(ARG(2) + 12) - 1);
    *B(ARG(0) + 13) = (uint8_t)(*B(ARG(2) + 13) + 3);
    *H(ARG(0) + 24) = 3;
    *H(ARG(0) + 84) = 0x14D;
    *W(ARG(0) + 148) = 3;
}



void f_0885D6C4(Cpu *c);
void f_089083F0(Cpu *c);
void f_0894311C(Cpu *c);
void f_089BD63C(Cpu *c);

/* A call made inside a frame of its own: the frame (size bytes, ra kept at ra_at) opened, fn called
 * (returning to back) and the frame closed. */
static void framed_call(Cpu *c, uint32_t size, uint32_t ra_at, void (*fn)(Cpu *), uint32_t back) {
    c->r[29] -= size;
    *W(c->r[29] + ra_at) = c->r[31];
    c->r[31] = back; fn(c);
    c->r[31] = *W(c->r[29] + ra_at);
    c->r[29] += size;
}

/* A fighter step with a fixed move: fn (fighter, move) from a 0x20 frame. */
static void move_call(Cpu *c, uint32_t move, void (*fn)(Cpu *), uint32_t back) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = move; c->r[31] = back; fn(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* A step that counts its state byte (+at) on and runs fn (obj, the new count) from a 0x20 frame. */
static void bump_then(Cpu *c, uint32_t at, void (*fn)(Cpu *), uint32_t back) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + at);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] += 1;
    *B(ARG(0) + at) = (uint8_t)c->r[5];
    c->r[31] = back; fn(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): 0x0894311C with move 0x2B. */
SFA_FUNC(089430E4, land_move_2b) { move_call(c, 0x2B, f_0894311C, 0x089430F4u); }

/* (fighter): 0x0894311C with move 0x2C. */
SFA_FUNC(08943100, land_move_2c) { move_call(c, 0x2C, f_0894311C, 0x08943110u); }

/* (obj): 0x089BD63C (the handler by +7). */
SFA_FUNC(089BD6D8, handler_by_7) { framed_call(c, 0x20, 16, f_089BD63C, 0x089BD6E8u); }

/* (fighter): the knock-down state (+7) stepped on (0x0885D6C4). */
SFA_FUNC(0885D6A0, knocked_step) { bump_then(c, 7, f_0885D6C4, 0x0885D6B8u); }

/* (fighter): the state (+11) stepped on (0x089083F0). */
SFA_FUNC(089083CC, state11_step) { bump_then(c, 11, f_089083F0, 0x089083E4u); }



void f_0885D6C4(Cpu *c);
void f_08861848(Cpu *c);
void f_0887C408(Cpu *c);
void f_08925884(Cpu *c);
void f_08925954(Cpu *c);
void f_0898179C(Cpu *c);

/* By the object's state byte (+at, read signed or not into a1): zero runs first, else next (from a
 * 0x20 frame). */
static void by_state(Cpu *c, uint32_t at, int sgn, void (*first)(Cpu *), uint32_t b1,
                     void (*next)(Cpu *), uint32_t b2) {
    c->r[29] -= 0x20;
    c->r[5] = sgn ? (uint32_t)S8(ARG(0) + at) : *B(ARG(0) + at);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] == 0) { c->r[31] = b1; first(c); }
    else { c->r[31] = b2; next(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): first 0x08925884, then 0x08925954. */
SFA_FUNC(08925848, state7_5884_5954) { by_state(c, 7, 0, f_08925884, 0x08925864u, f_08925954, 0x08925878u); }

/* (obj): the owner's (+92) voice 0x225 for its character (+337), then 0x0898179C. */
SFA_FUNC(08981764, owner_voice_225) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *W(c->r[16] + 92);
    c->r[6] = 0x225;
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = (uint32_t)S8(ARG(0) + 337);
    f_0887C408(c);
    ARG(0) = c->r[16]; f_0898179C(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): knocked down (+7 1, 0x0885D6C4), or 0x08861848 once the owner is gone. */
SFA_FUNC(0885D92C, knocked_or_61848) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) &= 0x80;
    int live = ARG(1) == 0;
    ARG(1) = 1;
    if (live) { f_08861848(c); }
    else {
        *B(ARG(0) + 7) = (uint8_t)ARG(1);
        f_0885D6C4(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}



void f_088370D8(Cpu *c);
void f_0885D7D8(Cpu *c);
void f_0886163C(Cpu *c);
void f_08861724(Cpu *c);
void f_08861848(Cpu *c);
void f_08863E1C(Cpu *c);
void f_0886D440(Cpu *c);
void f_088F6958(Cpu *c);
void f_08908280(Cpu *c);
void f_08929154(Cpu *c);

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
        c->r[5] = 1; f_08863E1C(c);
        if (c->r[2] != 0) {
            ARG(0) = *B(c->r[16] + 7) + 1;
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
        }
    }
    ARG(0) = c->r[16]; f_0885D7D8(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): the state on, then move 0x2B / 0x2F. */
SFA_FUNC(08907BD4, step7_move_2b_a) { step7_move_2b(c, 0x08907BF4u, 0x08907BFCu, 0x08907C18u, 1); }

/* (fighter): 0x08908280 at +192 2, else its state handler (+7, 0x08A53B10). */
SFA_FUNC(08907D18, by_192_or_table) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 192);
    ARG(2) = 2;
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) == ARG(2)) { f_08908280(c); }
    else {
        ARG(1) = *B(ARG(0) + 7);
        ARG(2) = 0x08A53B10u;
        ARG(1) <<= 2;
        ARG(1) += ARG(2);
        ARG(1) = *W(ARG(1));
        rt_call_indirect(c, ARG(1));
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): 0x08929154; when it is clear the state (+7) steps on with +77 cleared; then 0x08861848
 * unless +77 is negative. */
SFA_FUNC(08924F50, check_9154_step7) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08929154(c);
    if (c->r[2] == 0) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 77) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if ((int32_t)ARG(0) >= 0) { ARG(0) = c->r[16]; f_08861848(c); }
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
    f_088F6958(c);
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
        c->r[5] = 0x2B; f_08861724(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_088370D8(Cpu *c);
void f_0886163C(Cpu *c);
void f_0886D440(Cpu *c);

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

/* (fighter): the state on, then move 0x2B / 0x2F. */
SFA_FUNC(089BD3F0, step7_2b_2f_q) { step7_2b_2f(c, 0x089BD410u, 0x089BD418u, 0x089BD430u, 0x089BD440u); }



void f_0882E208(Cpu *c);
void f_0882E264(Cpu *c);
void f_08861848(Cpu *c);
void f_088823E0(Cpu *c);
void f_088F6958(Cpu *c);

/* (fighter): 0x088F6958 and the countdown (+82); below 0 state 5 (+6) with a push of -0x100000 /
 * 0x10000 (mirrored when facing left, +11 clear). */
SFA_FUNC(088F67B4, countdown_push) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_088F6958(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
    c->r[5] = ARG(0) << 16;
    *H(c->r[16] + 82) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
    int wait = (int32_t)ARG(0) >= 0;
    ARG(0) = 5;
    if (!wait) {
        *B(c->r[16] + 6) = (uint8_t)ARG(0);
        ARG(0) = 0xFFF00000u;
        *W(c->r[16] + 96) = ARG(0);
        ARG(0) = 0x10000;
        c->r[5] = *B(c->r[16] + 11);
        *W(c->r[16] + 104) = ARG(0);
        if (c->r[5] == 0) {
            ARG(0) = 0x100000;
            *W(c->r[16] + 96) = ARG(0);
            ARG(0) = 0xFFFF0000u;
            *W(c->r[16] + 104) = ARG(0);
        }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): with +77 negative the state (+7) on, 0x0882E208, 0x0882E264 (0), +1 set, the
 * partner's (+92) +1 cleared and 0x088823E0 (fighter, -72, 0x28); then 0x08861848. */
SFA_FUNC(089251F4, by_77_e208) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(ARG(0) + 92);
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) {
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        f_0882E208(c);
        ARG(0) = 0; f_0882E264(c);
        ARG(0) = 1;
        *B(c->r[16] + 1) = (uint8_t)ARG(0);
        *B(c->r[17] + 1) = 0;
        ARG(0) = c->r[16];
        c->r[5] = 0xFFFFFFB8u;
        c->r[6] = 0x28; f_088823E0(c);
    }
    ARG(0) = c->r[16]; f_08861848(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}



void f_08861848(Cpu *c);
void f_088823E0(Cpu *c);
void f_089BD53C(Cpu *c);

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

SFA_FUNC(089BD450, out77_d53c) { out77_step(c, 0, 0x40, 0x089BD49Cu, 0, 0x40, 0x089BD4B4u, f_089BD53C, 0x089BD4BCu, 0x089BD4C4u); }


void f_0886163C(Cpu *c);
void f_08861848(Cpu *c);
void f_088823E0(Cpu *c);
void f_08908C24(Cpu *c);
void f_08929154(Cpu *c);
void f_0892919C(Cpu *c);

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
        ARG(0) = c->r[16]; f_088823E0(c);
        ARG(0) = c->r[16]; f_08908C24(c);
        ARG(0) = c->r[16]; f_08861848(c);
    } else { ARG(0) = c->r[16]; f_08861848(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x08929154 set stops it (+104 / +96); with 0x0892919C set and y below the floor the
 * state (+7) on, y at the floor (+20 word), grounded and move 0x11; else 0x08861848. */
SFA_FUNC(08925314, land_move11) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08929154(c);
    if (c->r[2] != 0) { *W(c->r[16] + 104) = 0; *W(c->r[16] + 96) = 0; }
    ARG(0) = c->r[16]; f_0892919C(c);
    if (c->r[2] == 0) { ARG(0) = c->r[16]; f_08861848(c); }
    else {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
        if (c->r[5] != 0) { ARG(0) = c->r[16]; f_08861848(c); }
        else {
            c->r[5] = *B(c->r[16] + 7);
            ARG(0) <<= 16;
            c->r[5] += 1;
            *B(c->r[16] + 7) = (uint8_t)c->r[5];
            *W(c->r[16] + 20) = ARG(0);
            *B(c->r[16] + 73) = 0;
            ARG(0) = c->r[16];
            c->r[5] = 0x11; f_0886163C(c);
        }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_0882196C(Cpu *c);
void f_0892F2EC(Cpu *c);

/* (obj): started from its parent (+88): the state (+4) on, layer 3 (+9), colours / position / look /
 * facing / floor copied, 0x0892F2EC and 0x0882196C (the 0x08A6A798 entry). */
SFA_FUNC(0892F144, copy_parent_l3) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 4);
    c->r[5] = *W(c->r[16] + 88);
    ARG(0) += 1;
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)S8(c->r[5] + 12); *B(c->r[16] + 12) = (uint8_t)ARG(0);
    ARG(0) = *B(c->r[5] + 13); *B(c->r[16] + 13) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)S16(c->r[5] + 18); *H(c->r[16] + 18) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)S16(c->r[5] + 22); *H(c->r[16] + 22) = (uint16_t)ARG(0);
    c->r[6] = 3;
    ARG(0) = *B(c->r[5] + 14);
    *B(c->r[16] + 9) = (uint8_t)c->r[6];
    *B(c->r[16] + 14) = (uint8_t)ARG(0);
    ARG(0) = *H(c->r[5] + 24); *H(c->r[16] + 24) = (uint16_t)ARG(0);
    c->r[6] = *B(c->r[5] + 11); *B(c->r[16] + 11) = (uint8_t)c->r[6];
    ARG(0) = c->r[16];
    c->r[5] = (uint32_t)S16(c->r[5] + 132);
    *W(c->r[29] + 20) = c->r[31];
    *H(c->r[16] + 132) = (uint16_t)c->r[5];
    f_0892F2EC(c);
    ARG(0) = 0x08A6A780u;
    c->r[5] = *W(ARG(0) + 24);
    ARG(0) = c->r[16]; f_0882196C(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_08928CC8(Cpu *c);

/* (obj): started from its parent (+88): the state (+4) on, layer 3, facing / colours (one shade up
 * with +3 set) / layers / look / box / character / +164 copied, +72 set; then 0x08928CC8. */
SFA_FUNC(08928C28, copy_parent_shade) {
    c->r[29] -= 0x20;
    ARG(1) = ARG(0);
    ARG(2) = *W(ARG(1) + 88);
    ARG(0) = *B(ARG(1) + 4) + 1;
    ARG(3) = 3;
    *B(ARG(1) + 4) = (uint8_t)ARG(0);
    *B(ARG(1) + 9) = (uint8_t)ARG(3);
    ARG(0) = *B(ARG(2) + 11);
    ARG(3) = *B(ARG(1) + 3);
    *B(ARG(1) + 11) = (uint8_t)ARG(0);
    c->r[8] = (uint32_t)S8(ARG(2) + 12);
    ARG(0) = ARG(1);
    *B(ARG(1) + 12) = (uint8_t)c->r[8];
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = *B(ARG(2) + 13);
    if (ARG(3) != 0) ARG(1) += 1;
    ARG(3) = ARG(0);
    *B(ARG(3) + 13) = (uint8_t)ARG(1);
    ARG(0) = *B(ARG(2) + 14);
    ARG(1) = 1;
    *B(ARG(3) + 14) = (uint8_t)ARG(0);
    *B(ARG(3) + 72) = (uint8_t)ARG(1);
    ARG(0) = *B(ARG(2) + 15); *B(ARG(3) + 15) = (uint8_t)ARG(0);
    ARG(0) = *H(ARG(2) + 24); *H(ARG(3) + 24) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)S16(ARG(2) + 38); *H(ARG(3) + 38) = (uint16_t)ARG(0);
    ARG(1) = *H(ARG(2) + 86);
    ARG(0) = ARG(3);
    *H(ARG(3) + 86) = (uint16_t)ARG(1);
    ARG(1) = *W(ARG(2) + 164);
    *W(ARG(3) + 164) = ARG(1);
    f_08928CC8(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}



void f_0882E228(Cpu *c);
void f_08861848(Cpu *c);
void f_0886E3CC(Cpu *c);
void f_0887DD30(Cpu *c);

/* (fighter): unless +77 is negative the state (+7) on, 0x0882E228, the owner's +1 set, 0x0887DD30
 * (0x14) keeping the owner, a hop (x 9 step -0.5, +100 7, y -0x6000, airborne) and 0x0886E3CC
 * (10, 8); then 0x08861848. */
SFA_FUNC(08925268, hop_dd30_14) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 24) = c->r[18];
    c->r[18] = *W(ARG(0) + 92);
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = c->r[18];
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 28) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] >= 0) {
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        f_0882E228(c);
        ARG(0) = 1;
        *B(c->r[18] + 1) = (uint8_t)ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = 0x14; f_0887DD30(c);
        *W(c->r[16] + 92) = c->r[17];
        ARG(0) = 0x90000;
        c->r[5] = 0xFFFF8000u;
        *W(c->r[16] + 96) = ARG(0);
        *W(c->r[16] + 104) = c->r[5];
        ARG(0) = 0x70000;
        c->r[5] = 0xFFFFA000u;
        *W(c->r[16] + 100) = ARG(0);
        ARG(0) = 1;
        *W(c->r[16] + 108) = c->r[5];
        *B(c->r[16] + 73) = (uint8_t)ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = 0xA; c->r[6] = 8; f_0886E3CC(c);
    }
    ARG(0) = c->r[16]; f_08861848(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}



void f_08821424(Cpu *c);
void f_088219B0(Cpu *c);
void f_0892F294(Cpu *c);

/* (obj): with 0x092E1252 set freed (state 2); step 0: once 0x0892F294 is set, step 1 at the floor
 * with +82 8, +74 set and 0x088219B0; step 1: the +82 timer then state 2; then 0x08821424. */
SFA_FUNC(0892F1D8, wait_land_free_b) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(0x092E1252u);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = 2;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
        goto done;
    }
    ARG(0) = *B(c->r[16] + 5);
    c->r[5] = 1;
    if (ARG(0) == 0) {
        ARG(0) = c->r[16]; f_0892F294(c);
        if (c->r[2] != 0) {
            ARG(0) = *B(c->r[16] + 5);
            c->r[5] = (uint32_t)S16(c->r[16] + 132);
            ARG(0) += 1;
            *B(c->r[16] + 5) = (uint8_t)ARG(0);
            ARG(0) = 8;
            *H(c->r[16] + 22) = (uint16_t)c->r[5];
            c->r[5] = 1;
            *H(c->r[16] + 82) = (uint16_t)ARG(0);
            *B(c->r[16] + 74) = (uint8_t)c->r[5];
            ARG(0) = c->r[16]; f_088219B0(c);
        }
    } else if (ARG(0) == c->r[5]) {
        ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
        c->r[5] = ARG(0) << 16;
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
        ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
        int wait = (int32_t)ARG(0) >= 0;
        ARG(0) = 2;
        if (!wait) *B(c->r[16] + 4) = (uint8_t)ARG(0);
    }
    ARG(0) = c->r[16]; f_08821424(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_088616EC(Cpu *c);
void f_0887C408(Cpu *c);
void f_0887CF24(Cpu *c);
void f_088F65B4(Cpu *c);

/* (fighter, other): with the same +373 state 7, +1 set and 0x088F65B4; else state 1, +1 set, +104
 * from x, facing from +337, a dash in from the screen edge (0x092E88B2 - 48 or + 0x1B0, x ±7), +10
 * cleared, 0x0887CF24 (+10), sound 0x221 and move 0x29. */
SFA_FUNC(088F61FC, dash_in_29) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[6] = (uint32_t)S8(c->r[16] + 373);
    c->r[7] = (uint32_t)S8(c->r[5] + 373);
    *W(c->r[29] + 20) = c->r[31];
    c->r[6] ^= c->r[7];
    int differ = c->r[6] != 0;
    ARG(0) = 1;
    if (!differ) {
        c->r[6] = 7;
        *B(c->r[16] + 7) = (uint8_t)c->r[6];
        *B(c->r[16] + 1) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; f_088F65B4(c);
    } else {
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        c->r[5] = *W(c->r[16] + 16);
        *B(c->r[16] + 1) = (uint8_t)ARG(0);
        ARG(0) = (uint32_t)S8(c->r[16] + 337);
        *W(c->r[16] + 104) = c->r[5];
        *B(c->r[16] + 11) = (uint8_t)ARG(0);
        c->r[5] = ARG(0) & 0xFF;
        ARG(0) = 0x092E88A0u;
        if (c->r[5] != 0) {
            c->r[5] = 0x70000;
            *W(c->r[16] + 96) = c->r[5];
            ARG(0) = (uint32_t)S16(ARG(0) + 18) + 0xFFFFFFD0u;
        } else {
            c->r[5] = 0xFFF90000u;
            *W(c->r[16] + 96) = c->r[5];
            ARG(0) = (uint32_t)S16(ARG(0) + 18) + 0x1B0;
        }
        *H(c->r[16] + 18) = (uint16_t)ARG(0);
        *B(c->r[16] + 10) = 0;
        c->r[5] = c->r[16] + 0xA;
        ARG(0) = c->r[16]; f_0887CF24(c);
        c->r[5] = (uint32_t)S8(c->r[16] + 337);
        ARG(0) = c->r[16];
        c->r[6] = 0x221; f_0887C408(c);
        ARG(0) = c->r[16];
        c->r[5] = 0x29; f_088616EC(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_0886B68C(Cpu *c);
void f_0886B880(Cpu *c);
void f_0886B954(Cpu *c);
void f_088D3EC0(Cpu *c);
void f_089BDA08(Cpu *c);
void f_089BD928(Cpu *c);

/* (obj): 0x088D3EC0; with +77 set it is cleared and 0x0886B68C (0x45 the first time, with +82 on,
 * else 0x46); then with the owner's +112 not positive the state (+7) on and this again; afterwards
 * 0x0886B880 and, with +82 set, the state on and 0x089BDA08 when the owner's +698 is clear (+76
 * cleared) or 0x0886B954 is set. */
SFA_FUNC(089BD928, hit_owner_da08) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 92);
    f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 82);
        *B(c->r[16] + 77) = 0;
        if (ARG(0) == 0) {
            ARG(0) += 1;
            *H(c->r[16] + 82) = (uint16_t)ARG(0);
            ARG(0) = c->r[16];
            c->r[5] = 0x45; f_0886B68C(c);
        } else {
            ARG(0) = c->r[16];
            c->r[5] = 0x46; f_0886B68C(c);
        }
        ARG(0) = (uint32_t)S16(c->r[17] + 112);
        if ((int32_t)ARG(0) <= 0) {
            c->r[5] = *B(c->r[16] + 7);
            ARG(0) = c->r[16];
            c->r[5] += 1;
            *B(c->r[16] + 7) = (uint8_t)c->r[5];
            f_089BD928(c);
        }
    }
    ARG(0) = c->r[16]; f_0886B880(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 82);
    if (ARG(0) != 0) {
        ARG(0) = (uint32_t)S8(c->r[17] + 698);
        int clear = ARG(0) == 0;
        ARG(0) = c->r[16];
        int go = 1;
        if (clear) *B(c->r[16] + 76) = 0;
        else {
            c->r[5] = c->r[17]; f_0886B954(c);
            go = c->r[2] != 0;
        }
        if (go) {
            c->r[5] = *B(c->r[16] + 7);
            ARG(0) = c->r[16];
            c->r[5] += 1;
            *B(c->r[16] + 7) = (uint8_t)c->r[5];
            f_089BDA08(c);
        }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}


void f_08821330(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886A6D4(Cpu *c);
void f_08907EBC(Cpu *c);
void f_08907EF8(Cpu *c);

/* (fighter): with +75 negative on 0x0886A6D4 (0x5E, 0x5F with +193 set) faced toward the 0x08821330
 * side (+373 set) or by +754 bit 0, then 0x08907EBC (or 0x08907EF8 with +193 set); failing that the
 * state (+7) on and move 0x1F; with +75 not negative 0x08861848. */
SFA_FUNC(08907D94, face_then_7ebc) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] >= 0) { ARG(0) = c->r[16]; f_08861848(c); goto done; }
    c->r[5] = (uint32_t)S8(c->r[16] + 193);
    ARG(0) = c->r[5] != 0 ? 0x5F : 0x5E;
    c->r[5] = ARG(0);
    ARG(0) = c->r[16]; f_0886A6D4(c);
    if (c->r[2] == 0) {
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 0x1F; f_088616EC(c);
        goto done;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 373);
    if (ARG(0) != 0) {
        ARG(0) = c->r[16]; f_08821330(c);
        ARG(0) = (uint32_t)S16(c->r[2] + 18) + 0xC0;
        c->r[5] = (uint32_t)S16(c->r[16] + 18);
        ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
        int behind = ARG(0) != 0;
        ARG(0) = 1;
        *B(c->r[16] + 11) = behind ? (uint8_t)ARG(0) : 0;
        ARG(0) = (uint32_t)S8(c->r[16] + 193);
        if (ARG(0) == 0) { ARG(0) = c->r[16]; f_08907EBC(c); }
        else { ARG(0) = c->r[16]; f_08907EF8(c); }
        goto done;
    }
    ARG(0) = *H(c->r[16] + 754);
    c->r[5] = (uint32_t)S8(c->r[16] + 193);
    ARG(0) &= 1;
    if (c->r[5] == 0) {
        if (ARG(0) != 0) {
            ARG(0) = *B(c->r[16] + 11) ^ 1;
            *B(c->r[16] + 11) = (uint8_t)ARG(0);
        }
        ARG(0) = c->r[16]; f_08907EBC(c);
    } else {
        if (ARG(0) == 0) {
            ARG(0) = *B(c->r[16] + 11) ^ 1;
            *B(c->r[16] + 11) = (uint8_t)ARG(0);
        }
        ARG(0) = c->r[16]; f_08907EF8(c);
    }
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_08821424(Cpu *c);
void f_0882196C(Cpu *c);
void f_088219B0(Cpu *c);
void f_08928EEC(Cpu *c);

/* (obj): step 0 turned round, 0x0882196C (0x08A67A10 word), 0x08821424 and 0x08928EEC; step 1 once
 * its parent's (+88) +77 is negative step 2 with y 0 .. -0x1800, then 0x08821424 and 0x08928EEC;
 * step 2 moved on y, and on the parent's +296 second byte step 3 with a launch (x 8 by facing, y
 * 10 .. -0x3800), then 0x08821424; later moved until 256 above its floor (then +4 on), 0x088219B0
 * and 0x08821424. */
SFA_FUNC(08928D8C, launch_steps) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 5);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = *W(c->r[16] + 88);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 11);
        c->r[5] = 1;
        *B(c->r[16] + 5) = (uint8_t)c->r[5];
        ARG(0) ^= 1;
        *B(c->r[16] + 11) = (uint8_t)ARG(0);
        ARG(0) = 0x08A679B8u;
        c->r[5] = *W(ARG(0) + 88);
        ARG(0) = c->r[16]; f_0882196C(c);
        ARG(0) = c->r[16]; f_08821424(c);
        ARG(0) = c->r[16]; f_08928EEC(c);
        goto done;
    }
    c->r[6] = 1;
    c->r[7] = ARG(0);
    if (ARG(0) == c->r[6]) {
        ARG(0) = (uint32_t)S8(c->r[5] + 77);
        int pos = (int32_t)ARG(0) >= 0;
        ARG(0) = 2;
        if (!pos) {
            *B(c->r[16] + 5) = (uint8_t)ARG(0);
            ARG(0) = 0xFFFFE800u;
            *W(c->r[16] + 100) = 0;
            *W(c->r[16] + 108) = ARG(0);
        }
        ARG(0) = c->r[16]; f_08821424(c);
        ARG(0) = c->r[16]; f_08928EEC(c);
        goto done;
    }
    c->r[6] = *W(c->r[16] + 100);
    ARG(0) = *W(c->r[16] + 108);
    c->r[9] = *W(c->r[16] + 20);
    ARG(0) = c->r[6] + ARG(0);
    c->r[8] = 2;
    {
        int later = c->r[7] != c->r[8];
        c->r[6] = c->r[9] + c->r[6];
        if (!later) {
            *W(c->r[16] + 20) = c->r[6];
            *W(c->r[16] + 100) = ARG(0);
            ARG(0) = *W(c->r[5] + 296);
            ARG(0) = *B(ARG(0) + 1);
            int go = ARG(0) != 0;
            ARG(0) = 3;
            if (go) {
                *B(c->r[16] + 5) = (uint8_t)ARG(0);
                c->r[5] = *B(c->r[16] + 11);
                ARG(0) = c->r[5] == 0 ? 0x80000 : 0xFFF80000u;
                *W(c->r[16] + 96) = ARG(0);
                *W(c->r[16] + 104) = 0;
                ARG(0) = 0xA0000;
                c->r[5] = 0xFFFFC800u;
                *W(c->r[16] + 100) = ARG(0);
                *W(c->r[16] + 108) = c->r[5];
            }
            ARG(0) = c->r[16]; f_08821424(c);
            goto done;
        }
    }
    c->r[5] = *W(c->r[16] + 16);
    c->r[7] = *W(c->r[16] + 96);
    *W(c->r[16] + 20) = c->r[6];
    c->r[5] += c->r[7];
    *W(c->r[16] + 16) = c->r[5];
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    *W(c->r[16] + 100) = ARG(0);
    ARG(0) = (int32_t)c->r[5] < 256;
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 4) + 1;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
    }
    ARG(0) = c->r[16]; f_088219B0(c);
    ARG(0) = c->r[16]; f_08821424(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_0886163C(Cpu *c);
void f_08861848(Cpu *c);
void f_088D3A30(Cpu *c);

/* (a): 0x08861848; a +76 cue (1 0x088D3A30 -0x3E/0x50, 2 -0x4E/0x4E) cleared; the +77 drift (bit
 * 7 flips +11 first): 1 the 0x37000/-0x5000 start (+77 2), 2 and 5 a step (+20 by +100, +100 by
 * +108; x 1 or -11), 3 x 1, 4 the 0x70000/-0x10000 start (+77 5), with +18 moved by x (negated
 * unless +11); in the air 0x0886163C (0x30) and +7 on. */
SFA_FUNC(0899DF78, drift_cue_steps) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = 0; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 76);
    c->r[5] = 1;
    if (ARG(0) != 0) {
        int one = ARG(0) == c->r[5];
        c->r[5] = 2;
        if (one) {
            ARG(0) = c->r[16];
            c->r[5] = 0xFFFFFFC2u;
            c->r[6] = 0x50; f_088D3A30(c);
        } else {
            int two = ARG(0) == c->r[5];
            ARG(0) = c->r[16];
            if (two) {
                c->r[5] = 0xFFFFFFB2u;
                c->r[6] = 0x4E; f_088D3A30(c);
            }
        }
        *B(c->r[16] + 76) = 0;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    c->r[5] = ARG(0) & 0x80;
    if (ARG(0) == 0) goto air;
    if (c->r[5] != 0) {
        c->r[5] = *B(c->r[16] + 11) ^ 1;
        c->r[6] = ARG(0) & 0xF;
        *B(c->r[16] + 11) = (uint8_t)c->r[5];
        *B(c->r[16] + 77) = (uint8_t)c->r[6];
        ARG(0) &= 0xF;
    }
    {
        int zero = ARG(0) == 0;
        ARG(0) -= 1;
        if (zero) goto air;
    }
    c->r[5] = ARG(0) < 5u;
    if (c->r[5] != 0) {
        switch (ARG(0)) {
        case 0:
            c->r[1] = 4;
            ARG(0) = 2;
            *B(c->r[16] + 77) = 2;
            ARG(0) = 0x37000;
            c->r[5] = 0xFFFFB000u;
            *W(c->r[16] + 100) = ARG(0);
            *W(c->r[16] + 108) = c->r[5];
            break;
        case 1:
        case 4:
            c->r[1] = ARG(0) == 1 ? 2 : 4;
            c->r[17] = ARG(0) == 1 ? 1 : 0xFFFFFFF5u;
            ARG(0) = *W(c->r[16] + 20);
            c->r[5] = *W(c->r[16] + 100);
            c->r[6] = *W(c->r[16] + 108);
            *W(c->r[16] + 20) = ARG(0) + c->r[5];
            ARG(0) = c->r[5] + c->r[6];
            *W(c->r[16] + 100) = ARG(0);
            break;
        case 2:
            c->r[1] = 3;
            c->r[17] = 1;
            break;
        default:
            c->r[1] = 4;
            ARG(0) = 5;
            *B(c->r[16] + 77) = 5;
            ARG(0) = 0x70000;
            *W(c->r[16] + 100) = ARG(0);
            ARG(0) = 0xFFFF0000u;
            *W(c->r[16] + 108) = ARG(0);
            break;
        }
    }
    ARG(0) = *B(c->r[16] + 11);
    {
        int right = ARG(0) != 0;
        ARG(0) = 0 - c->r[17];
        if (!right) c->r[17] = (uint32_t)((int32_t)(ARG(0) << 16) >> 16);
    }
    ARG(0) = (uint32_t)S16(c->r[16] + 18) + c->r[17];
    *H(c->r[16] + 18) = (uint16_t)ARG(0);
air:
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    {
        int ground = (int32_t)ARG(0) >= 0;
        ARG(0) = c->r[16];
        if (ground) goto out;
    }
    c->r[5] = 0x30; f_0886163C(c);
    ARG(0) = *B(c->r[16] + 7) + 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
out:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}



void f_0886163C(Cpu *c);
void f_088D3A30(Cpu *c);

static void t_call2(Cpu *c, uint32_t a, uint32_t b, void (*fn)(Cpu *), uint32_t back) {
    ARG(0) = a; c->r[5] = b; c->r[31] = back; fn(c);
}

static void t_call3(Cpu *c, uint32_t a, uint32_t b, uint32_t d, void (*fn)(Cpu *), uint32_t back) {
    ARG(0) = a; c->r[5] = b; c->r[6] = d; c->r[31] = back; fn(c);
}

/* The caller's 0x20 frame popped: s0 .. s(n-1) from +16 on, then ra. */
static void pop20(Cpu *c, int n) {
    for (int k = 0; k < n; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 16 + 4 * n);
    c->r[29] += 0x20;
}

/* The drift turn shared by two step tails: +76 cleared; a +77 with 0x80 flips the facing +11 and
 * keeps its low nibble. Returns the step (0 none). */
static int32_t drift_step(Cpu *c, uint32_t x) {
    *B(x + 76) = 0;
    int32_t v = S8(x + 77);
    if (v == 0) return 0;
    if (v & 0x80) {
        *B(x + 11) = (uint8_t)(*B(x + 11) ^ 1);
        *B(x + 77) = (uint8_t)(v & 0xF);
        v &= 0xF;
    }
    return v;
}

/* The drift's x move +18 by s1 (mirrored when the facing +11 is clear). */
static void drift_move(Cpu *c, uint32_t x) {
    if (*B(x + 11) == 0) c->r[17] = (uint32_t)(int32_t)(int16_t)(0 - c->r[17]);
    *H(x + 18) = (uint16_t)(S16(x + 18) + c->r[17]);
}

/* The drift's end: a hit flag +75 sets action `act` and steps on. */
static void drift_end(Cpu *c, uint32_t x, uint32_t act, uint32_t ra) {
    if (S8(x + 75) < 0) {
        t_call2(c, x, act, f_0886163C, ra);
        *B(x + 7) = (uint8_t)(*B(x + 7) + 1);
    }
    pop20(c, 2);
}

/* The y fall: +20 by the speed +100, the speed by +108. */
static void drift_fall(uint32_t x) {
    uint32_t v = *W(x + 100), a = *W(x + 108);
    *W(x + 20) = *W(x + 20) + v;
    *W(x + 100) = v + a;
}

/* Tail of the drift cue steps (a0 the cue kind: 2 pushes -0x4E, 0x4E): the drift steps 1..5
 * (2 a rise 0x37000 / -0x5000 and step 2, a fall with x 1, x 1, a rise 0x70000 / -0x10000 and
 * step 5, a fall with x -11). */
SFA_FUNC(0899DFC0, drift_cue_tail) {
    uint32_t x = c->r[16];
    if (ARG(0) == 2) t_call3(c, x, 0xFFFFFFB2u, 0x4E, f_088D3A30, 0x0899DFD8u);
    int32_t v = drift_step(c, x);
    if (v != 0) {
        uint32_t k = (uint32_t)v - 1;
        if (k < 5) {
            if (k == 1) { drift_fall(x); c->r[17] = 1; }
            else if (k == 2) c->r[17] = 1;
            else if (k == 3) {
                *B(x + 77) = 5;
                *W(x + 100) = 0x70000;
                *W(x + 108) = 0xFFFF0000u;
            } else if (k == 4) { drift_fall(x); c->r[17] = 0xFFFFFFF5u; }
            else {
                *B(x + 77) = 2;
                *W(x + 100) = 0x37000;
                *W(x + 108) = 0xFFFFB000u;
            }
        }
        drift_move(c, x);
    }
    drift_end(c, x, 0x30, 0x0899E0FCu);
}



void f_089083CC(Cpu *c);
void f_089083F0(Cpu *c);

/* One of two routines on x (a0) in a fresh 0x20 frame with ra at +16: `b` when take_b. */
static void ra20_pick(Cpu *c, int take_b, void (*a)(Cpu *), uint32_t ra_a, void (*b)(Cpu *), uint32_t ra_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[31];
    if (take_b) { c->r[31] = ra_b; b(c); }
    else { c->r[31] = ra_a; a(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (x): by x's +362 bits: 1 alone clears the facing +11 and runs 0x089083CC, else 0x089083F0. */
SFA_FUNC(08908384, bits362_pick) {
    ARG(1) = *H(ARG(0) + 362);
    ARG(2) = ARG(1) & 3;
    int alone = 0;
    if (ARG(2) != 0) {
        ARG(1) &= 2;
        *B(ARG(0) + 11) = 0;
        alone = ARG(1) == 0;
    } else ARG(1) &= 2;
    ra20_pick(c, !alone, f_089083CC, 0x089083ACu, f_089083F0, 0x089083C0u);
}



void f_0886163C(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886DC78(Cpu *c);
void f_0887E14C(Cpu *c);
void f_0899DF78(Cpu *c);

/* One of two routines on x (a0) in a fresh 0x20 frame with ra at +16: `b` when take_b. */
static void ra20_pick_tails540(Cpu *c, int take_b, void (*a)(Cpu *), uint32_t ra_a, void (*b)(Cpu *), uint32_t ra_b) {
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
    ra20_pick_tails540(c, done, f_08861848, ra_run, f_0886DC78, ra_land);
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

SFA_FUNC(089BD598, hit_action_48) { hit_action(c, 0x48, 0x089BD5C8u, 0x089BD5E8u, 0x089BD5F0u); }

SFA_FUNC(089BD4D4, timer82_land_v) { timer82_land(c, 0x089BD530u, 0x089BD4FCu); }

SFA_FUNC(0899DF10, step_on_32_shift) { step_on_action_shift(c, 0x32, f_0899DF78, 0x0899DF34u); }



void f_08821330(Cpu *c);
void f_088616EC(Cpu *c);
void f_0886AE04(Cpu *c);
void f_08908384(Cpu *c);
void f_089083CC(Cpu *c);
void f_089083F0(Cpu *c);

/* x kept in s0 in a fresh 0x20 frame (s0 +16, ra +20). */
static uint32_t frame_x_in_tails550(Cpu *c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    return c->r[16];
}

static void frame_x_out_tails550(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void call_x_tails550(Cpu *c, uint32_t x, void (*fn)(Cpu *), uint32_t back) { ARG(0) = x; c->r[31] = back; fn(c); }

/* (x): 0x0886AE04 (x, 0x62, or 0x60 with +193): none steps on with action 0x21; else on the 2P
 * side +373 the facing +11 cleared and 0x089083CC / 0x089083F0 by x's distance from the
 * 0x08821330 target (+0xC0); else 0x08908384. */
SFA_FUNC(089082B4, ae04_side_pick) {
    uint32_t x = frame_x_in_tails550(c);
    c->r[5] = (uint32_t)S8(x + 193);
    c->r[5] = c->r[5] == 0 ? 0x62 : 0x60;
    call_x_tails550(c, x, f_0886AE04, 0x089082E0u);
    if (c->r[2] == 0) {
        c->r[5] = *B(x + 7) + 1;
        *B(x + 7) = (uint8_t)c->r[5];
        c->r[5] = 0x21;
        call_x_tails550(c, x, f_088616EC, 0x08908310u);
    } else if (S8(x + 373) != 0) {
        call_x_tails550(c, x, f_08821330, 0x08908328u);
        *B(x + 11) = 0;
        int32_t tx = (int16_t)(S16(c->r[2] + 18) + 0xC0);
        c->r[5] = (uint32_t)S16(x + 18);
        if (tx < (int32_t)c->r[5]) call_x_tails550(c, x, f_089083CC, 0x08908354u);
        else call_x_tails550(c, x, f_089083F0, 0x08908364u);
    } else call_x_tails550(c, x, f_08908384, 0x08908374u);
    frame_x_out_tails550(c);
}



void f_08821330(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886A6D4(Cpu *c);
void f_089BD928(Cpu *c);

/* x kept in s0 in a fresh 0x20 frame (s0 +16, ra +20). */
static uint32_t frame_x_in_tails553(Cpu *c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    return c->r[16];
}

static void frame_x_out_tails553(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void call_x_tails553(Cpu *c, uint32_t x, void (*fn)(Cpu *), uint32_t back) { ARG(0) = x; c->r[31] = back; fn(c); }

/* (x): a hit (+75): without 0x0886A6D4 (0x44) step 5 and action 0x46; with it the step on, the
 * facing toward the 0x08821330 target (2P side +373) or by the pad +362, +240 0xB4, +82 0, action
 * 0x35 and 0x089BD928. No hit: 0x08861848. */
SFA_FUNC(089BD83C, hit_turn_action_35) {
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    uint32_t x = frame_x_in_tails553(c);
    if ((int32_t)c->r[5] >= 0) { call_x_tails553(c, x, f_08861848, 0x089BD85Cu); frame_x_out_tails553(c); return; }
    c->r[5] = 0x44;
    call_x_tails553(c, x, f_0886A6D4, 0x089BD870u);
    if (c->r[2] == 0) {
        *B(x + 7) = 5;
        c->r[5] = 0x46;
        call_x_tails553(c, x, f_088616EC, 0x089BD888u);
        frame_x_out_tails553(c);
        return;
    }
    uint32_t s = *B(x + 7);
    c->r[5] = (uint32_t)S8(x + 373);
    *B(x + 7) = (uint8_t)(s + 1);
    if (c->r[5] != 0) {
        call_x_tails553(c, x, f_08821330, 0x089BD8ACu);
        c->r[5] = (uint32_t)S16(x + 18);
        *B(x + 11) = (S16(c->r[2] + 18) + 0xC0) < (int32_t)c->r[5] ? 1 : 0;
    } else {
        uint32_t h = *H(x + 362);
        c->r[5] = h & 3;
        if (c->r[5] != 0) *B(x + 11) = (h & 2) == 0 ? 1 : 0;
    }
    *H(x + 240) = 0xB4;
    *H(x + 82) = 0;
    c->r[5] = 0x35;
    call_x_tails553(c, x, f_088616EC, 0x089BD910u);
    call_x_tails553(c, x, f_089BD928, 0x089BD918u);
    frame_x_out_tails553(c);
}



void f_08981764(Cpu *c);
void f_0898179C(Cpu *c);

static void call_x_tails554(Cpu *c, uint32_t x, void (*fn)(Cpu *), uint32_t back) { ARG(0) = x; c->r[31] = back; fn(c); }

/* (x): following the held one (+92): its +824 1 sets x's part 3; with its frame's +5 clear and in
 * its throw (+4 1, +5 0) at sub-step 7 or 8 the 0x0898179C hand-offs by its +236 (8, 0xA; 0xC,
 * 0xF); out of the throw 0x08981764. */
SFA_FUNC(08981668, throw_handoffs) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    uint32_t x = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(x + 92);
    uint32_t y = c->r[17];
    c->r[5] = (uint32_t)S8(y + 0x334 + 4);
    ARG(0) = 1;
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[31];
    if (c->r[5] == 1) { ARG(0) = 3; *B(x + 5) = 3; }
    else if (*B(*W(y + 296) + 5) == 0) {
        if (!(*B(y + 4) == 1 && *B(y + 5) == 0)) call_x_tails554(c, x, f_08981764, 0x089816D0u);
        else {
            uint32_t sub = *B(y + 6);
            c->r[5] = 7;
            c->r[18] = 8;
            if (sub == 7) {
                int32_t k = S8(y + 236);
                c->r[5] = 0xA;
                if (k == 8) { call_x_tails554(c, x, f_0898179C, 0x089816F8u); k = S8(y + 236); c->r[5] = 0xA; }
                if (k == 0xA) call_x_tails554(c, x, f_0898179C, 0x08981710u);
                sub = *B(y + 6);
            }
            if (sub == 8) {
                int32_t k = S8(y + 236);
                c->r[5] = 0xF;
                if (k == 0xC) { c->r[5] = 0xF; call_x_tails554(c, x, f_0898179C, 0x08981734u); k = S8(y + 236); c->r[5] = 0xF; }
                if (k == 0xF) call_x_tails554(c, x, f_0898179C, 0x0898174Cu);
            }
        }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}



void f_0886A2F4(Cpu *c);
void f_0886AE58(Cpu *c);

/* (fighter, a1): the opponent picked (0x0886A2F4, 2), then the throw-allowed check (fighter, opponent,
   a1). */
SFA_FUNC(0886B100, throw_allowed_2) {
    gaddr o = ARG(0), x = ARG(1);
    uint32_t s0 = c->r[16], s1 = c->r[17], ra = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = s0; *W(c->r[29] + 20) = s1;
    c->r[16] = x; c->r[17] = o;
    *W(c->r[29] + 24) = ra;
    ARG(0) = o; ARG(1) = 2; f_0886A2F4(c);
    ARG(0) = o; ARG(1) = *W(o + 92); ARG(2) = x; f_0886AE58(c);
    c->r[16] = s0; c->r[17] = s1; c->r[31] = ra; c->r[29] += 0x20;
}


#define NONE 0xFFFFFFFFu
#define PLAIN(check, b1, start, b2) { check, NONE, NONE, b1, start, NONE, b2 }
#define INPUT(check, off, code, b1, start, b2) { check, off, code, b1, start, NONE, b2 }
#define COUNT(t) ((int)(sizeof(t) / sizeof((t)[0])))

void f_08867708(Cpu *c);
void f_08868640(Cpu *c);
void f_08868A34(Cpu *c);
void f_08869D9C(Cpu *c);
void f_08869EB0(Cpu *c);
void f_0886A1E4(Cpu *c);
void f_0886A264(Cpu *c);
void f_0886A2D8(Cpu *c);
void f_088EEC60(Cpu *c);
void f_088EED14(Cpu *c);
void f_088EED9C(Cpu *c);
void f_088EEEE4(Cpu *c);
void f_088EEF64(Cpu *c);
void f_088EF01C(Cpu *c);
void f_088EF0D8(Cpu *c);
void f_088EF15C(Cpu *c);
void f_088EF1F8(Cpu *c);
void f_088EF288(Cpu *c);
void f_088EF33C(Cpu *c);
void f_08925D8C(Cpu *c);
void f_08925E40(Cpu *c);
void f_08925ED0(Cpu *c);
void f_08925F6C(Cpu *c);
void f_08926100(Cpu *c);
void f_08926198(Cpu *c);
void f_08926250(Cpu *c);
void f_0892630C(Cpu *c);
void f_08926390(Cpu *c);
void f_08926430(Cpu *c);
void f_089264D0(Cpu *c);
void f_0894339C(Cpu *c);
void f_089434B8(Cpu *c);
void f_08943550(Cpu *c);
void f_089435D8(Cpu *c);
void f_08943644(Cpu *c);
void f_089436B0(Cpu *c);
void f_0894371C(Cpu *c);
void f_08943780(Cpu *c);
void f_089437E4(Cpu *c);
void f_08943948(Cpu *c);

/* One step: `check` (fighter, fighter + off, code), where NONE leaves that argument as it was, and
   the move's `start` (fighter, arg) when it passes. */
typedef struct {
    void (*check)(Cpu *);
    uint32_t off, code, back_check;
    void (*start)(Cpu *);
    uint32_t arg, back_start;
} Check;

/* The steps in order; returns 1 as soon as a start returns nonzero. */
static int run_inputs319(Cpu *c, gaddr o, const Check *t, int n) {
    for (int i = 0; i < n; i++) {
        if (t[i].off != NONE) ARG(1) = o + t[i].off;
        ARG(0) = o;
        if (t[i].code != NONE) ARG(2) = t[i].code;
        c->r[31] = t[i].back_check;
        t[i].check(c);
        if (c->r[2] == 0) continue;
        ARG(0) = o;
        if (t[i].arg != NONE) ARG(1) = t[i].arg;
        c->r[31] = t[i].back_start;
        t[i].start(c);
        if (c->r[2] != 0) return 1;
    }
    return 0;
}

static void enter(Cpu *c, gaddr o, uint32_t sv[2]) {
    sv[0] = c->r[16]; sv[1] = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = sv[0]; *W(c->r[29] + 20) = sv[1];
    c->r[16] = o;
}

static void leave(Cpu *c, const uint32_t sv[2]) { c->r[16] = sv[0]; c->r[31] = sv[1]; c->r[29] += 0x20; }

/* (fighter): three of the inputs come in another order while +251 is set. */
SFA_FUNC(088EEA20, move_inputs_eea20) {
    static const Check first[] = {
        PLAIN(f_0886A1E4, 0x088EEA34u, f_088EEC60, 0x088EEA44u),
        INPUT(f_08867708, 0x370, 0x1B, 0x088EEA5Cu, f_088EF1F8, 0x088EEA6Cu),
        INPUT(f_08867708, 0x368, 0x1C, 0x088EEA84u, f_088EF15C, 0x088EEA94u),
        INPUT(f_08867708, 0x388, 0x18, 0x088EEAACu, f_088EF33C, 0x088EEABCu),
    };
    static const Check free_order[] = {
        INPUT(f_08867708, 0x358, 0x5, 0x088EEAE0u, f_088EEEE4, 0x088EEAF0u),
        INPUT(f_08867708, 0x380, 0x11, 0x088EEB08u, f_088EF01C, 0x088EEB18u),
        INPUT(f_08867708, 0x350, 0x1, 0x088EEB30u, f_088EEF64, 0x088EEB40u),
    };
    static const Check held_order[] = {
        INPUT(f_08867708, 0x380, 0x11, 0x088EEB60u, f_088EF01C, 0x088EEB70u),
        INPUT(f_08867708, 0x350, 0x1, 0x088EEB88u, f_088EEF64, 0x088EEB98u),
        INPUT(f_08867708, 0x358, 0x5, 0x088EEBB0u, f_088EEEE4, 0x088EEBC0u),
    };
    static const Check last[] = {
        INPUT(f_08867708, 0x360, 0x4, 0x088EEBD8u, f_088EF288, 0x088EEBE8u),
        INPUT(f_08868640, 0x378, 0x22, 0x088EEC00u, f_088EF0D8, 0x088EEC10u),
        PLAIN(f_0886A264, 0x088EEC20u, f_088EED9C, 0x088EEC30u),
        PLAIN(f_0886A2D8, 0x088EEC40u, f_088EED14, 0x088EEC50u),
    };
    gaddr o = ARG(0);
    uint32_t sv[2];
    enter(c, o, sv);
    if (!run_inputs319(c, o, first, COUNT(first))) {
        int ended = S8(o + 251) == 0 ? run_inputs319(c, o, free_order, COUNT(free_order))
                                     : run_inputs319(c, o, held_order, COUNT(held_order));
        if (!ended) run_inputs319(c, o, last, COUNT(last));
    }
    leave(c, sv);
}

/* (fighter): the input 0x28 starts 0x08943644 and ends the chain whatever that says; after it one
   input is 5 or, for a choice below 0, 9. */
SFA_FUNC(089431D8, move_inputs_431d8) {
    static const Check first[] = {
        PLAIN(f_0886A1E4, 0x089431ECu, f_0894339C, 0x089431FCu),
        INPUT(f_08868A34, 0x368, 0x27, 0x08943214u, f_089434B8, 0x08943224u),
        INPUT(f_08867708, 0x370, 0x18, 0x0894323Cu, f_08943550, 0x0894324Cu),
        INPUT(f_08868A34, 0x360, 0x26, 0x08943264u, f_089435D8, 0x08943274u),
    };
    static const Check others[] = { INPUT(f_08867708, 0x350, 0x5, 0x089432D0u, f_089436B0, 0x089432E0u) };
    static const Check below[] = { INPUT(f_08867708, 0x350, 0x9, 0x089432FCu, f_089436B0, 0x0894330Cu) };
    static const Check last[] = {
        PLAIN(f_0886A264, 0x0894331Cu, f_089437E4, 0x0894332Cu),
        PLAIN(f_08869D9C, 0x0894333Cu, f_0894371C, 0x0894334Cu),
        PLAIN(f_08869EB0, 0x0894335Cu, f_08943780, 0x0894336Cu),
        PLAIN(f_0886A2D8, 0x0894337Cu, f_08943948, 0x0894338Cu),
    };
    gaddr o = ARG(0);
    uint32_t sv[2];
    enter(c, o, sv);
    if (!run_inputs319(c, o, first, COUNT(first))) {
        ARG(1) = o + 0x358; ARG(0) = o; ARG(2) = 0x28;
        f_08868A34(c);
        if (c->r[2] != 0) {
            ARG(0) = o;
            f_08943644(c);
        } else {
            int ended = S8(o + 386) < 0 ? run_inputs319(c, o, below, 1) : run_inputs319(c, o, others, 1);
            if (!ended) run_inputs319(c, o, last, COUNT(last));
        }
    }
    leave(c, sv);
}

/* (fighter): one input is 6 or, for a choice below 0, 0x10. */
SFA_FUNC(08925B9C, move_inputs_25b9c) {
    static const Check first[] = {
        PLAIN(f_0886A1E4, 0x08925BB0u, f_08925D8C, 0x08925BC0u),
        INPUT(f_08867708, 0x370, 0x18, 0x08925BD8u, f_08926430, 0x08925BE8u),
        INPUT(f_08867708, 0x378, 0x1C, 0x08925C00u, f_089264D0, 0x08925C10u),
        INPUT(f_08867708, 0x380, 0x1B, 0x08925C28u, f_08926390, 0x08925C38u),
        INPUT(f_08867708, 0x368, 0x5, 0x08925C50u, f_08926100, 0x08925C60u),
    };
    static const Check others[] = { INPUT(f_08867708, 0x360, 0x6, 0x08925C84u, f_0892630C, 0x08925C94u) };
    static const Check below[] = { INPUT(f_08867708, 0x360, 0x10, 0x08925CB4u, f_0892630C, 0x08925CC4u) };
    static const Check last[] = {
        INPUT(f_08867708, 0x350, 0x1, 0x08925CDCu, f_08926198, 0x08925CECu),
        INPUT(f_08867708, 0x358, 0x2, 0x08925D04u, f_08926250, 0x08925D14u),
        PLAIN(f_0886A264, 0x08925D24u, f_08925F6C, 0x08925D34u),
        INPUT(f_08868640, 0x388, 0x22, 0x08925D4Cu, f_08925E40, 0x08925D5Cu),
        PLAIN(f_0886A2D8, 0x08925D6Cu, f_08925ED0, 0x08925D7Cu),
    };
    gaddr o = ARG(0);
    uint32_t sv[2];
    enter(c, o, sv);
    if (!run_inputs319(c, o, first, COUNT(first))) {
        int ended = S8(o + 386) < 0 ? run_inputs319(c, o, below, 1) : run_inputs319(c, o, others, 1);
        if (!ended) run_inputs319(c, o, last, COUNT(last));
    }
    leave(c, sv);
}



void f_08867708(Cpu *c);
void f_08868220(Cpu *c);
void f_08869C88(Cpu *c);
void f_08869E20(Cpu *c);
void f_0886A1E4(Cpu *c);
void f_0886A264(Cpu *c);
void f_0886A2D8(Cpu *c);
void f_08934F70(Cpu *c);
void f_08934FCC(Cpu *c);
void f_08935064(Cpu *c);
void f_089350E4(Cpu *c);
void f_089351BC(Cpu *c);
void f_089351EC(Cpu *c);
void f_089352B4(Cpu *c);
void f_0893537C(Cpu *c);
void f_08935430(Cpu *c);
void f_089354E4(Cpu *c);
void f_08935598(Cpu *c);
void f_08935630(Cpu *c);
void f_08935768(Cpu *c);
void f_08935818(Cpu *c);

/* The same, for a character whose starts answer the other way round (0 when the move started),
   and three of whose starts take a number. A choice below 0 leaves two of the steps out. */
typedef struct {
    void (*check)(Cpu *);
    uint32_t off, code, back_check;
    void (*start)(Cpu *);
    uint32_t arg, back_start;
} CheckArg;

/* The steps in order; returns 1 as soon as a start returns 0. */
static int run_until_zero(Cpu *c, gaddr o, const CheckArg *t, int n) {
    for (int i = 0; i < n; i++) {
        if (t[i].off != NONE) ARG(1) = o + t[i].off;
        ARG(0) = o;
        if (t[i].code != NONE) ARG(2) = t[i].code;
        c->r[31] = t[i].back_check;
        t[i].check(c);
        if (c->r[2] == 0) continue;
        ARG(0) = o;
        if (t[i].arg != NONE) ARG(1) = t[i].arg;
        c->r[31] = t[i].back_start;
        t[i].start(c);
        if (c->r[2] == 0) return 1;
    }
    return 0;
}

SFA_FUNC(08934D48, move_inputs_34d48) {
    static const CheckArg first[] = {
        { f_0886A1E4, NONE, NONE, 0x08934D5Cu, f_08935818, NONE, 0x08934D6Cu },
        { f_08867708, 0x378, 0x1C, 0x08934D84u, f_08935430, NONE, 0x08934D94u },
        { f_08867708, 0x370, 0x1D, 0x08934DACu, f_0893537C, NONE, 0x08934DBCu },
        { f_08867708, 0x368, 0x18, 0x08934DD4u, f_089354E4, NONE, 0x08934DE4u },
        { f_08867708, 0x350, 0x6, 0x08934DFCu, f_08934F70, NONE, 0x08934E0Cu },
        { f_08867708, 0x358, 0x4, 0x08934E24u, f_08934FCC, 1, 0x08934E38u },
        { f_08867708, 0x380, 0x1, 0x08934E50u, f_08935598, 7, 0x08934E64u },
        { f_08867708, 0x388, 0x3, 0x08934E7Cu, f_08935598, 0xC, 0x08934E8Cu },
        { f_08869C88, NONE, NONE, 0x08934E9Cu, f_08935064, NONE, 0x08934EACu },
        { f_08869E20, NONE, NONE, 0x08934EBCu, f_089350E4, NONE, 0x08934ECCu },
    };
    static const CheckArg others[] = {
        { f_089351BC, NONE, NONE, 0x08934EE8u, f_089351EC, NONE, 0x08934EF8u },
        { f_08868220, 0x360, 0x20, 0x08934F10u, f_089352B4, NONE, 0x08934F20u },
    };
    static const CheckArg last[] = {
        { f_0886A264, NONE, NONE, 0x08934F30u, f_08935630, NONE, 0x08934F40u },
        { f_0886A2D8, NONE, NONE, 0x08934F50u, f_08935768, NONE, 0x08934F60u },
    };
    gaddr o = ARG(0);
    uint32_t s0 = c->r[16], ra = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = s0; *W(c->r[29] + 20) = ra;
    c->r[16] = o;
    if (!run_until_zero(c, o, first, 10)) {
        int ended = S8(o + 386) < 0 ? 0 : run_until_zero(c, o, others, 2);
        if (!ended) run_until_zero(c, o, last, 2);
    }
    c->r[16] = s0; c->r[31] = ra; c->r[29] += 0x20;
}


void f_08861848(Cpu *c);
void f_08864740(Cpu *c);
void f_0886DB2C(Cpu *c);

static void call1(Cpu *c, gaddr o, void (*fn)(Cpu *), uint32_t back) { ARG(0) = o; c->r[31] = back; fn(c); }

static void enter_crouch166(Cpu *c, gaddr o, uint32_t sv[2]) {
    sv[0] = c->r[16]; sv[1] = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = sv[0]; *W(c->r[29] + 20) = sv[1];
    c->r[16] = o;
}

static void leave_crouch166(Cpu *c, const uint32_t sv[2]) { c->r[16] = sv[0]; c->r[31] = sv[1]; c->r[29] += 0x20; }

static int ended(gaddr o) { return S8(o + 75) < 0; }

/* (fighter): ended: crouching; else 0x0886DB2C and ticked. */
static void crouch_or_db2c(Cpu *c, uint32_t b1, uint32_t b2, uint32_t b3) {
    gaddr o = ARG(0); uint32_t sv[2];
    enter_crouch166(c, o, sv);
    if (ended(o)) call1(c, o, f_08864740, b1);
    else { call1(c, o, f_0886DB2C, b2); call1(c, o, f_08861848, b3); }
    leave_crouch166(c, sv);
}

SFA_FUNC(08910B90, move_crouch80_or_db2c_0b90) { crouch_or_db2c(c, 0x08910BB8u, 0x08910BC8u, 0x08910BD0u); }



void f_08861848(Cpu *c);
void f_08984DF4(Cpu *c);
void f_08987118(Cpu *c);
void f_08987404(Cpu *c);

static void call1_crouch167(Cpu *c, gaddr o, void (*fn)(Cpu *), uint32_t back) { ARG(0) = o; c->r[31] = back; fn(c); }

static void enter_crouch167(Cpu *c, gaddr o, uint32_t sv[2]) {
    sv[0] = c->r[16]; sv[1] = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = sv[0]; *W(c->r[29] + 20) = sv[1];
    c->r[16] = o;
}

static void leave_crouch167(Cpu *c, const uint32_t sv[2]) { c->r[16] = sv[0]; c->r[31] = sv[1]; c->r[29] += 0x20; }

/* (fighter): 0x08987118, 0x08987404; more than 32 up ticked, else the jump back (0x08984DF4). */
SFA_FUNC(08984D98, move_air_or_jump_back) {
    gaddr o = ARG(0); uint32_t sv[2];
    enter_crouch167(c, o, sv);
    call1_crouch167(c, o, f_08987118, 0x08984DACu);
    call1_crouch167(c, o, f_08987404, 0x08984DB4u);
    if (S16(o + 132) - 0x20 < S16(o + 22)) call1_crouch167(c, o, f_08861848, 0x08984DD4u);
    else call1_crouch167(c, o, f_08984DF4, 0x08984DE4u);
    leave_crouch167(c, sv);
}


void f_088616EC(Cpu *c);
void f_088D2D14(Cpu *c);

static void call1_moves148(Cpu *c, gaddr o, void (*fn)(Cpu *), uint32_t back) { ARG(0) = o; c->r[31] = back; fn(c); }

static void call2(Cpu *c, gaddr o, uint32_t n, void (*fn)(Cpu *), uint32_t back) {
    ARG(0) = o; ARG(1) = n; c->r[31] = back; fn(c);
}

static void enter_moves148(Cpu *c, gaddr o, uint32_t sv[2]) {
    sv[0] = c->r[16]; sv[1] = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = sv[0]; *W(c->r[29] + 20) = sv[1];
    c->r[16] = o;
}

static void leave_moves148(Cpu *c, const uint32_t sv[2]) { c->r[16] = sv[0]; c->r[31] = sv[1]; c->r[29] += 0x20; }

/* (fighter): step 3, a push (+104 = 1/2, away from the facing +11), move 0x3F (list 1) and cue 0x30. */
SFA_FUNC(089BD30C, move_push_3f) {
    gaddr o = ARG(0);
    uint32_t sv[2];
    *B(o + 7) = 3;
    uint32_t f = *B(o + 11);
    *W(o + 104) = 0x8000;
    enter_moves148(c, o, sv);
    if (f == 0) *W(o + 104) = 0u - *W(o + 104);
    call2(c, o, 0x3F, f_088616EC, 0x089BD34Cu);
    call1_moves148(c, o, f_088D2D14, 0x089BD354u);
    leave_moves148(c, sv);
}



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_088FABB8(Cpu *c);

static void bump(gaddr a) { *B(a) = (uint8_t)(*B(a) + 1); }

static void call1_moves178(Cpu *c, gaddr o, void (*fn)(Cpu *), uint32_t back) { ARG(0) = o; c->r[31] = back; fn(c); }

static void call2_moves178(Cpu *c, gaddr o, uint32_t n, void (*fn)(Cpu *), uint32_t back) {
    ARG(0) = o; ARG(1) = n; c->r[31] = back; fn(c);
}

static void frame_in(Cpu *c, uint32_t *ra) { *ra = c->r[31]; c->r[29] -= 0x20; *W(c->r[29] + 16) = *ra; }

static void frame_out_moves178(Cpu *c, uint32_t ra) { c->r[31] = ra; c->r[29] += 0x20; }

/* (fighter): slides by +96 toward its facing (+96 by +104); once that turns +7 steps on, +262 cleared,
   +74 = 1 and move 0x35; else ticked until a frame flag, then 0x088FABB8. */
SFA_FUNC(088FAB1C, move_slide_35) {
    gaddr o = ARG(0); uint32_t ra;
    frame_in(c, &ra);
    uint32_t x = *W(o + 16), v = *W(o + 96);
    *W(o + 16) = *B(o + 11) != 0 ? x + v : x - v;
    uint32_t nv = v + *W(o + 104);
    *W(o + 96) = nv;
    if ((int32_t)nv < 0) {
        bump(o + 7);
        *B(o + 262) = 0; *B(o + 74) = 1;
        call2_moves178(c, o, 0x35, f_088616EC, 0x088FAB78u);
    } else if (S8(o + 77) == 0) call1_moves178(c, o, f_08861848, 0x088FAB98u);
    else call1_moves178(c, o, f_088FABB8, 0x088FABACu);
    frame_out_moves178(c, ra);
}



void f_08861848(Cpu *c);
void f_0886469C(Cpu *c);
void f_0886A530(Cpu *c);

static void call1_round157(Cpu *c, gaddr o, void (*fn)(Cpu *), uint32_t back) { ARG(0) = o; c->r[31] = back; fn(c); }

static void enter_round157(Cpu *c, gaddr o, uint32_t sv[2]) {
    sv[0] = c->r[16]; sv[1] = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = sv[0]; *W(c->r[29] + 20) = sv[1];
    c->r[16] = o;
}

static void leave_round157(Cpu *c, const uint32_t sv[2]) { c->r[16] = sv[0]; c->r[31] = sv[1]; c->r[29] += 0x20; }

static int ended_round157(gaddr o) { return S8(o + 75) < 0; }

/* Ended: 0x0886A530 and standing; else ticked. */
static void end_a530(Cpu *c, uint32_t b1, uint32_t b2, uint32_t b3) {
    gaddr o = ARG(0); uint32_t sv[2];
    enter_round157(c, o, sv);
    if (ended_round157(o)) { call1_round157(c, o, f_0886A530, b1); call1_round157(c, o, f_0886469C, b2); }
    else call1_round157(c, o, f_08861848, b3);
    leave_round157(c, sv);
}

SFA_FUNC(08907A4C, move_end_a530_round_7a4c) { end_a530(c, 0x08907A6Cu, 0x08907A74u, 0x08907A84u); }



void f_0899939C(Cpu *c);
void f_089993E4(Cpu *c);

/* (object): moved by its facing (0x0899939C), then falls by +100 (0x089993E4); the answer is the fall's. */
SFA_FUNC(08999370, move_then_fall) {
    gaddr o = ARG(0), s16 = c->r[16];
    c->r[29] -= 0x20;
    c->r[16] = o;
    f_0899939C(c);
    c->r[4] = o;
    f_089993E4(c);
    c->r[29] += 0x20;
    c->r[16] = s16;
}



SFA_FUNC(0885D66C, step_0885D66C) { run_step(c, *B(ARG(0) + 7), 0x08A192B4u, 5, 0x0885D694u); }

SFA_FUNC(088FDAC4, step_088FDAC4) { run_step(c, (uint32_t)S8(ARG(0) + 236), 0x08A4B984u, 5, 0x088FDAECu); }

SFA_FUNC(08900680, step_08900680) { run_step(c, *B(ARG(0) + 5), 0x08A4BC40u, 5, 0x089006A8u); }

SFA_FUNC(08907A94, step_08907A94) { run_step(c, *B(ARG(0) + 7), 0x08A53AF4u, 5, 0x08907ABCu); }

SFA_FUNC(08907B14, step_08907B14) { run_step(c, *B(ARG(0) + 7), 0x08A53AFCu, 5, 0x08907B3Cu); }

SFA_FUNC(08907BA0, step_08907BA0) { run_step(c, *B(ARG(0) + 7), 0x08A53B04u, 5, 0x08907BC8u); }

SFA_FUNC(08908280, step_08908280) { run_step(c, *B(ARG(0) + 7), 0x08A53B3Cu, 5, 0x089082A8u); }

SFA_FUNC(08928BF4, step_08928BF4) { run_step(c, *B(ARG(0) + 4), 0x08A6A600u, 5, 0x08928C1Cu); }

SFA_FUNC(08928CC8, step_08928CC8) { run_step(c, *B(ARG(0) + 3), 0x08A6A610u, 5, 0x08928CF0u); }

SFA_FUNC(08928F78, step_08928F78) { run_step(c, *B(ARG(0) + 4), 0x08A6A62Cu, 5, 0x08928FA0u); }

SFA_FUNC(0892E830, step_0892E830) { run_step(c, *B(ARG(0) + 6), 0x08A6BF44u, 5, 0x0892E858u); }

SFA_FUNC(0892F110, step_0892F110) { run_step(c, *B(ARG(0) + 4), 0x08A6BF88u, 5, 0x0892F138u); }

SFA_FUNC(0892F318, step_0892F318) { run_step(c, *B(ARG(0) + 4), 0x08A6BF98u, 5, 0x0892F340u); }

SFA_FUNC(089BD3BC, step_089BD3BC) { run_step(c, *B(ARG(0) + 7), 0x08AAA1F0u, 5, 0x089BD3E4u); }

SFA_FUNC(089BD564, step_089BD564) { run_step(c, *B(ARG(0) + 7), 0x08AAA1FCu, 5, 0x089BD58Cu); }



/* (fighter): +0x358, +0x360 and +0x370 cleared. */
SFA_FUNC(088FDA68, clear_358_360_370) {
    gaddr f = ARG(0);
    *W(f + 0x358) = 0; *W(f + 0x360) = 0; *W(f + 0x370) = 0;
}

