/* The objects of a fight's intro (the pieces that slide in and out before "FIGHT"): their routines'
 * steps. BATTLE + 44 counts the intro's stages; the objects move in x at their speed (+96, with +104
 * the acceleration) until they pass a place, then settle on their goal (+112) and step on.
 */
#include "step.h"

#define GAME   0x08E75910u
#define BATTLE 0x092E1228u
#define BT_INTRO 44

#include "../guest_mem.h"

void f_088215C4(Cpu *c);   /* object_draw */
void f_0882196C(Cpu *c);   /* object_set_animation */
void f_08822E74(Cpu *c);   /* object_make_8 */

static void next_step(gaddr o)    { *B(o + 4) = (uint8_t)(*B(o + 4) + 1); }
static void next_substep(gaddr o) { *B(o + 5) = (uint8_t)(*B(o + 5) + 1); }
static void settle(gaddr o)       { next_substep(o); *H(o + 18) = (uint16_t)S16(o + 112); }
static void draw(Cpu *c, gaddr o) { c->r[29] -= 0x20; c->r[4] = o; f_088215C4(c); c->r[29] += 0x20; }

/* x by its speed; with `accelerate`, the speed by its acceleration first. Answers the speed and the x. */
static uint32_t move_x(gaddr o, int accelerate, uint32_t *speed) {
    uint32_t v = *W(o + 96);
    if (accelerate) { v += *W(o + 104); *W(o + 96) = v; }
    *W(o + 16) += v;
    *speed = v;
    return *W(o + 16);
}
/* Past `place` in the direction of travel. */
static int passed(uint32_t v, uint32_t x, uint32_t place) { return (int32_t)(v ^ (x - place)) >= 0; }

/* ---- the routines: each object kind's step, giving way to a halt ---- */

SFA_FUNC(08854CD0, intro_routine_a) { run_step_or_halt(c, ARG(0), 0x08A16D40u, 0x08854D00u); }
SFA_FUNC(08854F94, intro_routine_b) { run_step_or_halt(c, ARG(0), 0x08A16D64u, 0x08854FC4u); }
SFA_FUNC(08855EEC, intro_routine_c) { run_step_or_halt(c, ARG(0), 0x08A16E58u, 0x08855F1Cu); }
SFA_FUNC(08856168, intro_routine_d) { run_step_or_halt(c, ARG(0), 0x08A16E78u, 0x08856198u); }
SFA_FUNC(08856364, intro_routine_e) { run_step_or_halt(c, ARG(0), 0x08A16E94u, 0x08856394u); }
SFA_FUNC(08856520, intro_routine_f) { run_step_or_halt(c, ARG(0), 0x08A16EB4u, 0x08856550u); }
SFA_FUNC(08857364, intro_routine_g) { run_step_or_halt(c, ARG(0), 0x08A16FACu, 0x08857394u); }

/* An object owned by another: its step's handler (0x08A17110) with the owner, unless BATTLE + 36 hides
   the fight's objects. */
SFA_FUNC(08857AC8, owned_object_routine) {
    if (S8(BATTLE + 36) != 0) return;
    run_step_with(c, *B(ARG(0) + 4), 0x08A17110u, *W(ARG(0) + 88), 0x08857B08u);
}

/* ---- moving ---- */

/* Accelerating, until past x 192: the next substep. */
SFA_FUNC(08856058, intro_accelerate_past_192) {
    uint32_t v, x = move_x(ARG(0), 1, &v);
    if (passed(v, x, 0xC00000)) next_substep(ARG(0));
}

/* Accelerating, until out of x 56 to 328: settles on its goal. */
SFA_FUNC(0885609C, intro_accelerate_out_of_56_328) {
    uint32_t v, x = move_x(ARG(0), 1, &v);
    if (x - 0x380000 >= 0x1100000u) settle(ARG(0));
}

/* Until out of x 40 to 520: the next step. */
SFA_FUNC(0885612C, intro_move_out_of_40_520) {
    uint32_t v, x = move_x(ARG(0), 0, &v);
    if (x - 0x280000 >= 0x1E00000u) next_step(ARG(0));
}

/* Until within x 144 to 224: settles on its goal. Drawn. */
SFA_FUNC(088562CC, intro_move_into_144_224) {
    uint32_t v, x = move_x(ARG(0), 0, &v);
    if (x - 0x900000 <= 0x500000u) settle(ARG(0));
    draw(c, ARG(0));
}

/* Until past x 96: the next substep. Drawn. */
SFA_FUNC(0885757C, intro_move_past_96) {
    uint32_t v, x = move_x(ARG(0), 0, &v);
    if (passed(v, x, 0x600000)) next_substep(ARG(0));
    draw(c, ARG(0));
}

/* Until out of x 56 to 136: settles on its goal. Drawn. */
SFA_FUNC(088575C8, intro_move_out_of_56_136) {
    uint32_t v, x = move_x(ARG(0), 0, &v);
    if (x - 0x380000 >= 0x500000u) settle(ARG(0));
    draw(c, ARG(0));
}

/* Down by 24 a frame; at y 288 the intro moves to stage 3 and the object steps on. */
SFA_FUNC(08854F54, intro_drop_to_288) {
    gaddr o = ARG(0);
    int32_t y = (int32_t)(*W(o + 20) + 0x180000);
    *W(o + 20) = (uint32_t)y;
    if (y < 0x1200000) return;
    *B(BATTLE + BT_INTRO) = 3;
    next_step(o);
}

/* ---- waiting ---- */

/* Counts the timer (+82) down; when it has run out, the next substep / the next step. */
static int timer_ran_out(gaddr o) {
    int16_t t = S16(o + 82);
    *H(o + 82) = (uint16_t)(t - 1);
    return t == 0;
}
SFA_FUNC(088550C0, intro_wait_then_substep) { if (timer_ran_out(ARG(0))) next_substep(ARG(0)); }
SFA_FUNC(08856684, intro_wait_then_step)    { if (timer_ran_out(ARG(0))) next_step(ARG(0)); }

/* Drawn; the next step once the intro is at stage 2. */
SFA_FUNC(08856324, intro_draw_until_stage_2) {
    if (S8(BATTLE + BT_INTRO) >= 2) next_step(ARG(0));
    draw(c, ARG(0));
}

/* Drawn while +139 counts down; when it runs out, or at once when the fighter's +769 is set, its part
   (+7) goes to 4 with +119 and +127 = 0x15. */
SFA_FUNC(0885806C, owned_draw_until_139) {
    gaddr o = ARG(0);
    int done = S8(ARG(1) + 769) != 0;
    if (!done) {
        int8_t left = (int8_t)(S8(o + 139) - 1);
        *B(o + 139) = (uint8_t)left;
        done = left < 0;
    }
    if (done) { *B(o + 7) = 4; *B(o + 127) = 0x15; *B(o + 119) = 0x15; }
    draw(c, o);
}

/* ---- setting up ---- */

/* (owner, type): a new object of kind 1 from the pool of 8, owned by `owner`; answers it, or 0. */
SFA_FUNC(08855D44, intro_make_owned) {
    gaddr owner = ARG(0), saved = c->r[16];
    c->r[16] = owner;
    ARG(0) = 1; ARG(1) = ARG(1) & 0xFF;
    f_08822E74(c);
    gaddr o = c->r[2];
    if (o != 0) { *B(o) = 1; *W(o + 88) = owner; }
    c->r[16] = saved;
}

/* (object, layer, x, y) */
SFA_FUNC(08855D80, intro_place) {
    gaddr o = ARG(0);
    *B(o + 9) = (uint8_t)ARG(1);
    *B(o + 14) = 0; *H(o + 24) = 7; *W(o + 148) = 0; *H(o + 86) = 6; *W(o + 164) = 1;
    *B(o + 11) = 0; *B(o + 13) = 0; *B(o + 12) = 0;
    *H(o + 18) = (uint16_t)ARG(2); *H(o + 22) = (uint16_t)ARG(3);
}

static void set_animation(Cpu *c, gaddr entry) {
    c->r[29] -= 0x20;
    c->r[5] = entry;
    f_0882196C(c);
    c->r[29] += 0x20;
}
SFA_FUNC(08858418, owned_set_animation) {
    gaddr o = ARG(0);
    *W(o + 148) = 6;
    *W(o + 156) = 0x08A16FF8u;
    set_animation(c, *W(0x08A170C8u + (uint32_t)(int16_t)ARG(1) * 4u));
}
SFA_FUNC(08858B00, set_animation_17568) { set_animation(c, *W(0x08A17568u + (uint32_t)(int16_t)ARG(1) * 4u)); }

/* Falls (y by its speed, the speed by its acceleration) to y 128: there it stops with the timer at 32,
   the intro moves to stage 1 and the object steps on. */
SFA_FUNC(08854E78, intro_fall_to_128) {
    gaddr o = ARG(0);
    uint32_t v = *W(o + 100) + *W(o + 108);
    *W(o + 100) = v;
    *W(o + 20) += v;
    if ((int32_t)*W(o + 20) < 0x800000) return;
    next_substep(o);
    *H(o + 22) = 0x80; *H(o + 82) = 0x20;
    *B(BATTLE + BT_INTRO) = 1;
}

SFA_FUNC(08856578, intro_setup_08856578) {
    gaddr o = ARG(0);
    next_step(o);
    *B(o + 14) = 0; *H(o + 24) = 7; *B(o + 11) = 0; *B(o + 13) = 0; *B(o + 12) = 0;
    *W(o + 148) = 1; *H(o + 86) = 6; *W(o + 164) = 1;
    set_animation(c, *W(0x08A16B0Cu));
}

/* Rises with a growing speed (y by the speed, the speed by 2.0) while above y 128; at 128 or less it
   stops there for 16 frames, the intro moves to stage 4 and the object steps on. Drawn. */
SFA_FUNC(088550E8, intro_settle_at_128) {
    gaddr o = ARG(0);
    uint32_t v = *W(o + 100) + 0x20000;
    *W(o + 100) = v;
    *W(o + 20) += v;
    if ((int32_t)*W(o + 20) <= 0x800000) {
        next_substep(o);
        *H(o + 22) = 0x80; *H(o + 82) = 0x10;
        *B(BATTLE + BT_INTRO) = 4;
    }
    draw(c, o);
}

/* Bounces: while the timer runs, y is the low byte of the table 0x08A16D88's word for the frames left;
   then it rests at 128 for 16 frames and steps on. Drawn. */
SFA_FUNC(0885515C, intro_bounce) {
    gaddr o = ARG(0);
    int16_t left = (int16_t)(S16(o + 82) - 1);
    *H(o + 82) = (uint16_t)left;
    *H(o + 22) = (uint16_t)(S16(0x08A16D88u + (uint32_t)(left * 2)) & 0xFF);
    if (left == 0) { next_substep(o); *H(o + 82) = 0x10; *H(o + 22) = 0x80; }
    draw(c, o);
}

void f_08823338(Cpu *c);   /* object_make_list_3 (pool.c) */

/* Drawn while the timer runs; when it has run out the object steps on, the intro moves to stage 5 and a
   third-list object of kind 5 is made, pointing back at this one (+124). */
SFA_FUNC(088551D0, intro_wait_then_stage_5) {
    gaddr o = ARG(0), saved = c->r[16];
    c->r[29] -= 0x20;
    c->r[16] = o;
    if (!timer_ran_out(o)) { c->r[4] = o; f_088215C4(c); }
    else {
        next_substep(o);
        *B(BATTLE + BT_INTRO) = 5;
        c->r[4] = 5; c->r[5] = 0;
        f_08823338(c);
        if (c->r[2] != 0) *W(c->r[2] + 124) = o;
    }
    c->r[29] += 0x20;
    c->r[16] = saved;
}

/* ---- 0.70.0 ---- */

void f_08855D80(Cpu *c);   /* intro_object_setup (object, layer, x, y) */
void f_08821368(Cpu *c);   /* a random number */

SFA_FUNC(08854FEC, intro_setup_08854FEC) {
    gaddr o = ARG(0), saved = c->r[16];
    c->r[16] = o;
    ARG(1) = 0; ARG(2) = 0xC0; ARG(3) = 0x110;
    f_08855D80(c);
    *W(o + 148) = 0xB;
    *W(o + 156) = 0x08A16962u;
    *B(o + 4) = (uint8_t)(*B(o + 4) + 1);
    *B(o + 7) = 0xE; *B(o + 79) = 1; *H(o + 82) = 3;
    *W(o + 100) = 0xFFE00000u;
    ARG(0) = o; ARG(1) = *W(0x08A16A90u + 40);
    f_0882196C(c);
    ARG(0) = o; f_088215C4(c);
    c->r[16] = saved;
}

/* Comes in from the left at 32 a frame to x 168, or (BATTLE + 63 clear) from x 472 leftwards to 88. */
SFA_FUNC(088563BC, intro_setup_from_a_side) {
    gaddr o = ARG(0), saved = c->r[16];
    c->r[16] = o;
    ARG(1) = 3; ARG(2) = 0xFFFFFF28u; ARG(3) = 0x69;
    f_08855D80(c);
    *B(o + 4) = (uint8_t)(*B(o + 4) + 1);
    *W(o + 96) = 0x200000; *H(o + 112) = 0xA8;
    if (S8(BATTLE + 63) == 0) { *H(o + 18) = 0x1D8; *W(o + 96) = 0xFFE00000u; *H(o + 112) = 0x58; }
    ARG(0) = o; ARG(1) = *W(0x08A16A90u + 4);
    f_0882196C(c);
    c->r[16] = saved;
}

/* Two objects of kind 2 made, one for each side: at x 64 moving right with BATTLE + 136, at x 320
   moving left with BATTLE + 140. */
SFA_FUNC(08857A3C, intro_make_pair) {
    gaddr saved = c->r[16];
    ARG(0) = 2; ARG(1) = 0;
    f_08822E74(c);
    gaddr o = c->r[2];
    if (o != 0) {
        c->r[16] = BATTLE;
        *W(o + 88) = *W(BATTLE + 136); *H(o + 18) = 0x40; *W(o + 96) = 0x100000; *B(o + 9) = 0;
        ARG(0) = 2; ARG(1) = 1;
        f_08822E74(c);
        o = c->r[2];
        if (o != 0) { *W(o + 88) = *W(BATTLE + 140); *H(o + 18) = 0x140; *W(o + 96) = 0xFFF00000u; *B(o + 9) = 1; }
    }
    c->r[16] = saved;
}

void f_08855D44(Cpu *c);

/* The intro's first object made (its routine table 0x08A166D8 at 0x092E3E98), with its four parts
   started by 0x08855D44; GAME + 20 = 0x100. */
SFA_FUNC(08855AA4, intro_make_first) {
    gaddr saved = c->r[16];
    *W(0x092E3E98u) = 0x08A166D8u;
    ARG(0) = 0; ARG(1) = 0;
    f_08822E74(c);
    gaddr o = c->r[2];
    c->r[16] = o;
    if (o != 0) {
        *B(o) = 1;
        ARG(0) = o; ARG(1) = 0; ARG(2) = 1; f_08855D44(c);
        ARG(0) = o; ARG(1) = 1; ARG(2) = 0; f_08855D44(c);
        ARG(0) = o; ARG(1) = 2; ARG(2) = 0; f_08855D44(c);
        *H(GAME + 20) = 0x100;
        ARG(0) = o; ARG(1) = 0xD; ARG(2) = 0; f_08855D44(c);
    }
    c->r[16] = saved;
}

/* Two parts of the intro's first object (0x08855D44 with 4): one from x -384 moving right at 40, the
   other from x 384 moving left. */
SFA_FUNC(08855B3C, intro_make_crossing_pair) {
    gaddr s16 = c->r[16], s17 = c->r[17];
    ARG(0) = 0; ARG(1) = 1;
    f_08822E74(c);
    gaddr o = c->r[2];
    c->r[16] = o; c->r[17] = 1;
    if (o != 0) {
        *B(o) = 1;
        ARG(0) = o; ARG(1) = 4; ARG(2) = 0; f_08855D44(c);
        gaddr p = c->r[2];
        *B(p + 9) = 1; *H(p + 18) = 0xFE80; *H(p + 22) = 0x9A; *W(p + 96) = 0x280000;
        ARG(0) = o; ARG(1) = 4; ARG(2) = 0; f_08855D44(c);
        p = c->r[2];
        *B(p + 9) = 2; *H(p + 18) = 0x180; *H(p + 22) = 0x67; *W(p + 96) = 0xFFD80000u;
    }
    c->r[16] = s16; c->r[17] = s17;
}

/* Set up with nine s16 from 0x08A16FF8 into +112 on (the list kept in +156) and its animation. */
SFA_FUNC(08857B14, intro_setup_08857B14) {
    gaddr o = ARG(0);
    *B(o + 10) = 0;
    *B(o + 4) = (uint8_t)(*B(o + 4) + 1);
    *B(o + 141) = 0; *B(o + 11) = 0; *B(o + 14) = 0;
    *H(o + 24) = 7; *H(o + 22) = 0xB7; *H(o + 86) = 5; *W(o + 148) = 6;
    *B(o + 12) = 1; *B(o + 13) = 0x16;
    for (uint32_t i = 0; i < 9; i++) *H(o + 0x70 + i * 2) = *H(0x08A16FF8u + i * 2);
    *W(o + 156) = 0x08A16FF8u;
    set_animation(c, *W(0x08A170C8u));
}

/* Comes in from the left (from x 435, the animation 9) or, with BATTLE + 63 clear, from x -51 to the
   right with the animation 4 + BATTLE + 2. */
SFA_FUNC(08855F44, intro_setup_by_side_b) {
    gaddr o = ARG(0), saved = c->r[16];
    c->r[16] = o;
    ARG(1) = 0; ARG(2) = 0x1B3; ARG(3) = 0x80;
    f_08855D80(c);
    *B(o + 4) = (uint8_t)(*B(o + 4) + 1);
    *W(o + 96) = 0xFFD80000u; *W(o + 104) = 0x20000; *H(o + 112) = 0x38;
    *W(o + 148) = 0xB; *W(o + 156) = 0x08A16962u;
    uint32_t n = 9;
    if (S8(BATTLE + 63) == 0) {
        *H(o + 18) = 0xFFCD; *W(o + 96) = 0x280000; *W(o + 104) = 0xFFFE0000u; *H(o + 112) = 0x148;
        n = (uint32_t)(S16(BATTLE + 2) + 4) & 0xFFFF;
    }
    ARG(0) = o; ARG(1) = *W(0x08A16A90u + n * 4u);
    f_0882196C(c);
    c->r[16] = saved;
}

/* Comes in from x -240 (or, with BATTLE + 63, from x 608 leftwards), with animation 0 or 14 at random. */
SFA_FUNC(088561C0, intro_setup_by_side_c) {
    gaddr o = ARG(0), s16 = c->r[16], s17 = c->r[17];
    c->r[16] = o;
    ARG(1) = 2; ARG(2) = 0xFFFFFF10u; ARG(3) = 0x98;
    f_08855D80(c);
    *B(o + 4) = (uint8_t)(*B(o + 4) + 1);
    *W(o + 96) = 0x200000; *H(o + 112) = 0x90;
    if (S8(BATTLE + 63) != 0) { *H(o + 18) = 0x260; *W(o + 96) = 0xFFE00000u; *H(o + 112) = 0xE0; }
    c->r[17] = 0;
    f_08821368(c);
    if (c->r[2] & 1) c->r[17] = 0xE;
    ARG(0) = o; ARG(1) = *W(0x08A16A90u + c->r[17] * 4u);
    f_0882196C(c);
    c->r[16] = s16; c->r[17] = s17;
}

/* The pictures of three numbers in the first object's animation (0x08A166D8): the high byte of
   GAME + 20 by the table 0x08A16FBC, and its low byte × 100 / 60 as two digits from 0x08A16FC0. */
SFA_FUNC(08857464, intro_show_numbers) {
    uint32_t v = (uint16_t)S16(GAME + 20);
    uint32_t percent = (uint32_t)(int32_t)(((v & 0xFF) * 100u) & 0xFFFF) / 60u & 0xFFFF;
    *H(0x08A166E2u) = *H(0x08A16FBCu + (v >> 8) * 2u);
    uint32_t tens = percent / 10u, units = percent % 10u;
    *H(0x08A166E8u) = *H(0x08A16FC0u + tens * 2u);
    *H(0x08A166EEu) = *H(0x08A16FC0u + units * 2u);
    c->lo = tens; c->hi = units;
}

/* ---- 0.73.0 ---- */

void f_08821424(Cpu *c);   /* object_draw_if_on_screen */
void f_08857464(Cpu *c);   /* intro_show_numbers */

static void draw_if_on_screen(Cpu *c, gaddr o) { c->r[29] -= 0x20; c->r[4] = o; f_08821424(c); c->r[29] += 0x20; }

/* Moves in x by +96: the next substep once it passes x 128; drawn while on the screen. */
SFA_FUNC(0885647C, move_x_past_128) {
    gaddr o = ARG(0);
    uint32_t v = *W(o + 96), x = v + *W(o + 16);
    *W(o + 16) = x;
    if (passed(v, x, 0x800000)) next_substep(o);
    draw_if_on_screen(c, o);
}

/* Moves in x by +96: within 88 - 168 the next substep, set to its place (+112); drawn while on the
   screen. */
SFA_FUNC(088564C8, move_x_into_88_168) {
    gaddr o = ARG(0);
    uint32_t x = *W(o + 96) + *W(o + 16);
    *W(o + 16) = x;
    if (!(0x500000u < x - 0x580000u)) { next_substep(o); *H(o + 18) = (uint16_t)S16(o + 112); }
    draw_if_on_screen(c, o);
}

/* Shows the numbers and is drawn until the intro reaches stage 2, then the next step. */
SFA_FUNC(08857620, intro_numbers_until_stage_2) {
    gaddr o = ARG(0), saved = c->r[16];
    if (S8(BATTLE + BT_INTRO) >= 2) { next_step(o); return; }
    c->r[16] = o;
    ARG(0) = o; f_08857464(c);
    ARG(0) = o; f_088215C4(c);
    c->r[16] = saved;
}

/* From x 440 leftwards to 56, or (BATTLE + 63) from x -248 rightwards to 136; the numbers shown, and
   animation 0x08A16B0C + 8. */
SFA_FUNC(088573BC, intro_setup_numbers) {
    gaddr o = ARG(0), saved = c->r[16];
    c->r[16] = o;
    ARG(1) = 5; ARG(2) = 0x1B8; ARG(3) = 0x66;
    f_08855D80(c);
    *B(o + 4) = (uint8_t)(*B(o + 4) + 1);
    *W(o + 96) = 0xFFE00000u; *H(o + 112) = 0x38; *W(o + 148) = 1; *H(o + 86) = 6; *W(o + 164) = 1;
    if (S8(BATTLE + 63) != 0) { *H(o + 18) = 0xFF08; *W(o + 96) = 0x200000; *H(o + 112) = 0x88; }
    ARG(0) = o; f_08857464(c);
    ARG(0) = o; ARG(1) = *W(0x08A16B0Cu + 8);
    f_0882196C(c);
    c->r[16] = saved;
}

/* ---- 0.76.0 ---- */

void f_08858418(Cpu *c);   /* owned_set_animation */

/* (object, fighter): the next part (+7); +139 = 0x10, +140 = 3; x from the s16 table 0x08A17200 by +3
   and BATTLE + 7; +142 the fighter's +769; two 8-byte parts built at +0x78 (the first at (-24, -8),
   picture 0x216 + +142; the second at (-8, -8), picture 0x8235), +0x74 = 0x4000; animation 0xD;
   +148 = 5, +156 the parts; drawn. */
SFA_FUNC(08857E98, setup_parts_by_fighter) {
    gaddr o = ARG(0), f = ARG(1), s16 = c->r[16], s17 = c->r[17];
    c->r[16] = o;
    *B(o + 7) = (uint8_t)(*B(o + 7) + 1);
    *B(o + 139) = 0x10; *B(o + 140) = 3;
    *H(o + 18) = (uint16_t)S16(0x08A17200u + (uint32_t)(*B(o + 3) * 2 + S8(BATTLE + 7)) * 2u);
    gaddr parts = o + 0x70;
    c->r[17] = parts;
    *B(o + 142) = (uint8_t)S8(f + 769);
    *H(parts + 4) = 0x4000;
    gaddr p = parts + 8;
    *H(p) = 0xFFE8; *H(p + 2) = 0xFFF8; *H(p + 4) = (uint16_t)(S8(o + 142) + 0x216); *B(p + 6) = 1; *B(p + 7) = 0x15;
    p += 8;
    *H(p) = 0xFFF8; *H(p + 2) = 0xFFF8; *H(p + 4) = 0x8235; *B(p + 6) = 1; *B(p + 7) = 0x15;
    ARG(0) = o; ARG(1) = 0xD; f_08858418(c);
    *W(o + 148) = 5; *W(o + 156) = parts;
    ARG(0) = o; f_088215C4(c);
    c->r[16] = s16; c->r[17] = s17;
}

/* ---- 0.82.0 ---- */

void f_08821080(Cpu *c);   /* game_add_score_team (task/fight.c) */

/* (object): a count's reward. Its count (+142, up to 14) picks a kind-3 object from the s8 table
   0x08A172B0 (none when negative), made with +78 / +9 + 2 / +88 / +96 / +92 from it; then score for its
   owner (+88): the s16 at 0x08A172C0 (World Tour: 0x08A172E0) by the count, up to 15, plus 1,000 for
   each count past 15. */
SFA_FUNC(088585B0, count_reward) {
    gaddr o = ARG(0), saved = c->r[16];
    c->r[16] = o;
    int8_t k = S8(o + 142);
    int8_t kind = S8(0x08A172B0u + (uint32_t)(k < 14 ? k : 14));
    if (kind >= 0) {
        ARG(0) = 3; ARG(1) = (uint8_t)kind; f_08822E74(c);
        gaddr n = c->r[2];
        if (n != 0) {
            *B(n + 78) = *B(o + 3);
            *B(n + 9) = (uint8_t)(*B(o + 9) + 2);
            *W(n + 88) = o;
            *W(n + 96) = *W(o + 96);
            *W(n + 92) = *W(o + 88);
        }
    }
    int32_t count = S8(o + 142), extra = 0;
    gaddr owner = *W(o + 88);
    c->r[16] = owner;
    if (count >= 16) { extra = (count - 15) * 1000; count = 15; }
    gaddr table = S8(GAME + 114) == 3 ? 0x08A172E0u : 0x08A172C0u;
    ARG(0) = (uint32_t)(S16(table + (uint32_t)count * 2u) + extra); ARG(1) = owner;
    f_08821080(c);
    c->r[16] = saved;
}

/* ---- an intro object ---- */

void f_08858D38(Cpu *c); void f_088215C4(Cpu *c); void f_0882319C(Cpu *c);

/* (object): step 0 moves it by +96 and counts +82 down (below 0 on to step 1 and 0x08858D38), then
   draws it; step 1 ends it (0x0882319C) from the intro's stage 4 (BATTLE +44), else 0x08858D38 and
   drawn. */
SFA_FUNC(08858C5C, intro_object) {
    gaddr o = ARG(0);
    if (*B(o + 5) == 0) {
        *W(o + 16) += *W(o + 96);
        int16_t n = (int16_t)(S16(o + 82) - 1);
        *H(o + 82) = (uint16_t)n;
        if (n < 0) { *B(o + 5) = 1; ARG(0) = o; f_08858D38(c); }
        ARG(0) = o; f_088215C4(c);
    } else if (S8(0x092E1228u + 44) >= 4) { ARG(0) = o; f_0882319C(c); }
    else { ARG(0) = o; f_08858D38(c); ARG(0) = o; f_088215C4(c); }
}

/* ---- the intro's name plate ---- */

#define INTRO_PLATE_PIECES 0x08A177B0u

void f_08858D04(Cpu *c);   /* (object, picture, 5) */

/* (plate): the intro's name plate set up: on a step, at x 0x180 (side 1) or -0xA0, y 0xA8; its picture
   side x 16 + +3 (to 0x1F, or 0x20 - 0x3F with +3 bit 5); its pieces; then its step. */
SFA_FUNC(08858BA0, intro_name_plate) {
    gaddr o = ARG(0);
    *B(o + 12) = 0;
    *B(o + 4) = (uint8_t)(*B(o + 4) + 1);
    *B(o + 11) = 0;
    *B(o + 14) = 0;
    *H(o + 24) = 7;
    *H(o + 82) = 9;
    int32_t side = S8(o + 78);
    *H(o + 18) = (uint16_t)(side != 0 ? 0x180 : -0xA0);
    uint8_t which = *B(o + 3);
    uint32_t picture = (((uint32_t)side << 4) + which) & 0x1F;
    if (which & 0x20) picture = (uint32_t)(int32_t)(int16_t)(picture + 0x20);
    *H(o + 22) = 0xA8;
    *H(o + 86) = 5;
    *W(o + 148) = 5;
    *B(o + 12) = 0; *B(o + 13) = 0;
    ARG(0) = o; ARG(1) = picture; ARG(2) = 5; f_08858D04(c);
    *W(o + 156) = INTRO_PLATE_PIECES;
    ARG(0) = o; f_08858C5C(c);
}


void f_0882196C(Cpu *c);
void f_08855D80(Cpu *c);

static void tail_s0_s1(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj): 0x08855D80 (obj, 5, -0x90, 0x78), one step on (+4) with +148 and +164 = 1, +86 = 6 and +73 =
 * 4; the window halves at 0x08A1674E (from 0x08A16EF8 by the low bits of +3 of 0x095179D8) and four more
 * six bytes apart from 0x08A16EF0; then 0x0882196C (obj, the word +16 of 0x08A16B0C) (s0, s1 kept, 0x20
 * frame). */
SFA_FUNC(08856820, window_rows_6ef0) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    c->r[16] = ARG(0);
    c->r[17] = 0;
    ARG(1) = 5;
    ARG(2) = 0xFFFFFF70u;
    *W(c->r[29] + 24) = c->r[31];
    ARG(3) = 0x78; f_08855D80(c);
    *B(c->r[16] + 4) = (uint8_t)(*B(c->r[16] + 4) + 1);
    ARG(1) = 1;
    *W(c->r[16] + 148) = 1;
    *H(c->r[16] + 86) = 6;
    *W(c->r[16] + 164) = 1;
    ARG(0) = 4;
    *B(c->r[16] + 73) = 4;
    ARG(0) = (*B(0x095179D8u + 3) & 0xF) * 2 + 0x08A16EF8u;
    ARG(1) = 0x08A166D8u;
    ARG(0) = (uint32_t)S16(ARG(0));
    ARG(2) = ARG(1) + 0x72;
    *H(ARG(2) + 4) = (uint16_t)ARG(0);
    ARG(1) = ARG(2) + 6;
    ARG(2) = ARG(1);
    ARG(0) = 0x08A16EF0u;
    do {
        ARG(3) = (uint32_t)S16(c->r[17] * 2 + ARG(0));
        c->r[17] += 1;
        *H(ARG(1) + 4) = (uint16_t)ARG(3);
        ARG(1) = ARG(2) + 6;
        c->r[17] &= 0xFFFF;
        ARG(3) = (int32_t)c->r[17] < 4;
        ARG(2) = ARG(1);
    } while (ARG(3) != 0);
    ARG(1) = *W(0x08A16B0Cu + 16);
    ARG(0) = c->r[16]; f_0882196C(c);
    tail_s0_s1(c);
}



void f_0882196C(Cpu *c);
void f_088576EC(Cpu *c);

static void tail_s0_s1_tails473(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (object): set up the score readout (+82 23, look 7 at (0xF6, 0x78), 0x0882196C with +36 of
 * 0x08A16B0C), then the digits of 0x095179D8 (three by 10 and its half by 1000) written by 0x088576EC
 * from the +28 entry's 6-byte row of 0x08A166D8, the last one's flag (0x8000 at -2) set. */
SFA_FUNC(088566E0, score_readout_setup) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *B(c->r[16] + 4) = (uint8_t)(*B(c->r[16] + 4) + 1);
    *H(c->r[16] + 82) = 0x17;
    *B(c->r[16] + 78) = 3;
    *B(c->r[16] + 9) = 4;
    *B(c->r[16] + 14) = 0;
    *H(c->r[16] + 86) = 6;
    *W(c->r[16] + 164) = 1;
    *W(c->r[16] + 148) = 1;
    *B(c->r[16] + 13) = 0;
    *B(c->r[16] + 12) = 0;
    *H(c->r[16] + 24) = 7;
    *H(c->r[16] + 18) = 0xF6;
    *H(c->r[16] + 22) = 0x78;
    ARG(1) = *W(0x08A16B0Cu + 36);
    ARG(2) = 0x09510000u;
    ARG(0) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = 0x095179D8u;
    f_0882196C(c);
    ARG(0) = *H(*W(c->r[16] + 28) + 4);
    ARG(0) = ARG(0) * 6 + 0x08A166D8u;
    ARG(1) = *B(c->r[17]); ARG(2) = 0xA;
    f_088576EC(c);
    ARG(1) = *B(c->r[17] + 1); ARG(0) = c->r[2]; ARG(2) = 0xA;
    f_088576EC(c);
    ARG(1) = *B(c->r[17] + 2); ARG(0) = c->r[2]; ARG(2) = 0xA;
    f_088576EC(c);
    ARG(1) = *H(c->r[17] + 4); ARG(0) = c->r[2]; ARG(2) = 0x3E8;
    f_088576EC(c);
    ARG(0) = *H(c->r[2] - 2) | 0x8000;
    *H(c->r[2] - 2) = (uint16_t)ARG(0);
    tail_s0_s1_tails473(c);
}



/* (object): the step 0x08A16DA8[+4]; while GAME + 38 is set, +4 = 2 after it. */
SFA_FUNC(08855268, step_by_4_6da8) {
    gaddr o = ARG(0), s16 = c->r[16];
    uint32_t fn = *W(0x08A16DA8u + (uint32_t)*B(o + 4) * 4);
    c->r[16] = o;
    ARG(1) = fn;
    rt_call_indirect(c, fn);
    if (S8(GAME + 38) != 0) *B(o + 4) = 2;
    c->r[16] = s16;
}

/* (object): when BATTLE + 44 is 5, +5 = 2 and y (+18) = 0xF0; then the step 0x08A16F14[+5]. */
SFA_FUNC(08856908, step_by_5_6f14) {
    gaddr o = ARG(0);
    if (S8(BATTLE + 44) == 5) { *B(o + 5) = 2; *H(o + 18) = 0xF0; }
    uint32_t fn = *W(0x08A16F14u + (uint32_t)*B(o + 5) * 4);
    ARG(1) = fn; ARG(2) = 0x08A16F14u;
    rt_call_indirect(c, fn);
}



SFA_FUNC(088566AC, step_088566AC) { run_step(c, *B(ARG(0) + 4), 0x08A16ED0u, 5, 0x088566D4u); }

SFA_FUNC(088567EC, step_088567EC) { run_step(c, *B(ARG(0) + 4), 0x08A16EE0u, 5, 0x08856814u); }



#define WRAP20(back, fn) wrap(c, 0x20, 16, back, fn)

void f_088219B0(Cpu *c);

/* One call inside a frame of `frame` bytes with the return address kept at `slot` (+16 in a 0x20
   frame, +0 in a 0x10 one), as the original wrappers do; the callee gets every argument register as
   it came in, and `back` as its return address. */
static void wrap(Cpu *c, uint32_t frame, uint32_t slot, uint32_t back, void (*fn)(Cpu *)) {
    uint32_t ra = c->r[31];
    c->r[29] -= frame;
    *W(c->r[29] + slot) = ra;
    c->r[31] = back;
    fn(c);
    c->r[31] = ra;
    c->r[29] += frame;
}

/* 0x088219B0 (animate) */
SFA_FUNC(08858460, animate_a) { WRAP20(0x08858470u, f_088219B0); }

SFA_FUNC(08858B34, animate_b) { WRAP20(0x08858B44u, f_088219B0); }

/* (object): +4 on, BATTLE +44 (the intro's stage) = 6. */
SFA_FUNC(08855248, step_on_4_intro_6) {
    *B(ARG(0) + 4) = (uint8_t)(*B(ARG(0) + 4) + 1);
    *B(BATTLE + 44) = 6;
}

