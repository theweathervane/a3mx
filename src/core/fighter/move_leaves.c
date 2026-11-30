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
