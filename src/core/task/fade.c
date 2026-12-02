/* Screen fades: small tasks (task slot 3) that step a fade level once a frame until it is complete,
 * then end. A screen starts one and watches FADE_RUNNING go back to 0.
 *
 *   fade in / out by a float level (0 .. 1, 1/16 a frame): 0x0880AB04 up, 0x0880AC18 down; the level
 *     is drawn as a full-screen colour (set with 0x089E0BD8: black)
 *   fade by an alpha (0 .. 255, 15 a frame): 0x0880AD60 up, 0x0880ADF0 down: not decompiled yet, as
 *     no test scenario reaches them (their starters, 0x0880ACE8 / 0x0880AD24, have no known caller)
 *
 * FADE_TASK is set while a fade task holds slot 3, so a second request is ignored.
 */
#include "../decomp.h"
#include "../frames.h"
#include "task.h"
#include <string.h>

#define GAME           0x08E75910u
#define FADE_RUNNING   (GAME + 0x5C)   /* s8: -1 while a fade steps; the fade sets 0 when complete (others may stop it early) */
#define FADE_TASK      (GAME + 0x5D)   /* s8: -1 while a fade task holds slot 3 */
#define FADE_UPDATED   0x08E75B9Au     /* u16: set to 1 each step */
#define FADE_LEVEL     0x08E75B9Cu     /* float: 0 clear .. 1 full colour */
#define FADE_SLOT      3
#define FADE_STEP      (1.0f / 16)

#define FADE_SETTING   0x08E75C5Cu     /* u32: 1 once 0x0880AA54 has set the two below */
#define FADE_SETTING_A 0x08E75C60u
#define FADE_SETTING_B 0x08E75C64u

#include "../guest_mem.h"
static inline int8_t fade_running(void) { return (int8_t)*B(FADE_RUNNING); }
static inline float level(void) { float f; memcpy(&f, guest_ptr(FADE_LEVEL), 4); return f; }
static inline void set_level(float f) { memcpy(guest_ptr(FADE_LEVEL), &f, 4); }

void f_089E0BD8(Cpu *c);   /* graphics: the fade colour (0xAABBGGRR) */
void f_088D7F28(Cpu *c);   /* non-zero: no fade now (network) */
void f_088054F0(Cpu *c);   /* task.c: wait for frames */
void f_08805530(Cpu *c);   /* task.c: the task ends */
void f_088054C8(Cpu *c);   /* task.c: start a task */

/* The fade task is done: its slot is free again. */
static void fade_task_end(Cpu *c) {
    *B(FADE_TASK) = 0;
    CALL0(f_08805530);
}

/* Fades to the colour: the level goes up from 0 to 1. */
static void fade_level_up(Cpu *c) {
    *B(FADE_RUNNING) = 0xFF;
    set_level(0.0f);
    CALL1(f_089E0BD8, 0xFF000000u);
    if (fade_running() != 0) {
        float f = level();
        do {
            set_level(f + FADE_STEP);
            if (level() <= 1.0f) {
                *H(FADE_UPDATED) = 1;
            } else {
                *B(FADE_RUNNING) = 0;
                set_level(1.0f);
                *H(FADE_UPDATED) = 1;
            }
            CALL1(f_088054F0, 1);
            f = level();
        } while (fade_running() != 0);
    }
    fade_task_end(c);
}

/* Fades from the colour: the level goes down from 1 to 0. */
static void fade_level_down(Cpu *c) {
    *B(FADE_RUNNING) = 0xFF;
    set_level(1.0f);
    CALL1(f_089E0BD8, 0xFF000000u);
    if (fade_running() != 0) {
        float f = level();
        do {
            set_level(f - FADE_STEP);
            if (!(level() < 0.0f)) {
                *H(FADE_UPDATED) = 1;
            } else {
                set_level(0.0f);
                *B(FADE_RUNNING) = 0;
                *H(FADE_UPDATED) = 1;
            }
            CALL1(f_088054F0, 1);
            f = level();
        } while (fade_running() != 0);
    }
    fade_task_end(c);
}

/* Starts `fade` in slot 3 unless a fade task is already there. */
static void start_fade(gaddr fade) {
    if ((int8_t)*B(FADE_TASK) != 0) return;
    *B(FADE_TASK) = 0xFF;
    COVERAGE(088054C8);
    Task *t = task_slot(FADE_SLOT);
    t->entry = fade;
    t->state = TASK_START;
}

/* Starts a fade to the colour, unless the network says not now; returns what it said. */
static uint32_t start_fade_level_up(Cpu *c) {
    uint32_t busy = CALL0(f_088D7F28);
    if (busy == 0) start_fade(0x0880AB04);
    return busy;
}

/* ---------------------------------------------------------------- adapters (frames as the originals') */
#define FRAME(size, call) do { c->r[29] -= (size); call; c->r[29] += (size); } while (0)
/* fade tasks (entries started by the functions below) */
SFA_FUNC(0880AB04, game_fade_level_up)   { FRAME(0x30, fade_level_up(c)); }
SFA_FUNC(0880AC18, game_fade_level_down) { FRAME(0x30, fade_level_down(c)); }
/* int start_fade_out(void): v0 is the network check's answer, as the original leaves it */
SFA_FUNC(0880AA74, game_start_fade_out)  { uint32_t r; FRAME(0x20, r = start_fade_level_up(c)); RETURN(r); }
/* void start_fade_in(void) (v0 left as it was) */
SFA_FUNC(0880ABD4, game_start_fade_in)   { start_fade(0x0880AC18); }
/* void fade_setting(a, b) */
SFA_FUNC(0880AA54, game_fade_setting)    { *W(FADE_SETTING_A) = ARG(0); *W(FADE_SETTING_B) = ARG(1); *W(FADE_SETTING) = 1; }

void f_089E0BA8(Cpu *c);   /* graphics: the fade level (float, in $f12) */
void f_0880B74C(Cpu *c);   /* the frame's next routine */

/* The frame's fade: when a fade step left FADE_UPDATED set it is taken and the graphics get the level;
   then the frame's next routine. */
SFA_FUNC(08804E68, frame_fade_apply) {
    ARG(1) = (uint32_t)S16(FADE_UPDATED);
    if (ARG(1) != 0) {
        *H(FADE_UPDATED) = 0;
        c->f[12] = *W(FADE_LEVEL);
        f_089E0BA8(c);
    }
    f_0880B74C(c);
}


void f_088054C8(Cpu *c);

/* Unless the byte at 0x08E7596D is set, it becomes -1 and task 3 starts at `routine` (0x088054C8)
   (0x20 frame). Two routines. */
static void start_task_3_once(Cpu *c, gaddr routine, uint32_t back) {
    c->r[29] -= 0x20;
    ARG(0) = 0x08E75910u;
    ARG(1) = (uint32_t)S8(0x08E75910u + 93);
    *W(c->r[29] + 16) = c->r[31];
    int busy = ARG(1) != 0;
    ARG(1) = 0xFFFFFFFFu;
    if (!busy) {
        *B(0x08E75910u + 93) = 0xFF;
        ARG(0) = 3; ARG(1) = routine;
        c->r[31] = back; f_088054C8(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(0880ACE8, start_task_3_ad60) { start_task_3_once(c, 0x0880AD60u, 0x0880AD18u); }

SFA_FUNC(0880AD24, start_task_3_adf0) { start_task_3_once(c, 0x0880ADF0u, 0x0880AD54u); }


void f_088054F0(Cpu *c);
void f_089E0BD8(Cpu *c);

/* (): the screen fade reset: brightness 1.0 (0x08E75B9C), the fade colour black (0x089E0BD8),
 * 0x08E75B9A set and 0x088054F0 (1). */
SFA_FUNC(0880AAC4, fade_reset) {
    frame_ra_in(c);
    ARG(0) = 0x3F800000u;
    c->f[12] = ARG(0);
    ARG(0) = 0x08E70000u;
    *W(ARG(0) + 23452) = c->f[12];
    ARG(0) = 0xFF000000u; call(c, f_089E0BD8, 0x0880AAE4u);
    ARG(0) = 1;
    ARG(1) = 0x08E70000u;
    *H(ARG(1) + 23450) = (uint16_t)ARG(0);
    ARG(0) = 1; call(c, f_088054F0, 0x0880AAF8u);
    frame_out(c);
}



void f_088054F0(Cpu *c);
void f_08805530(Cpu *c);

/* The fade: 0x08E75C44 from 0xFF down by 15 a frame (0x088054F0 (1) each) while 0x08E7596C is set
 * (cleared at the end); then 0x08E7596D cleared and 0x08805530. */
SFA_FUNC(0880ADF0, fade_out_wait) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 0x08E75910u;
    ARG(0) = 0xFFFFFFFFu;
    *B(c->r[17] + 92) = (uint8_t)ARG(0);
    *W(c->r[29] + 16) = c->r[16];
    ARG(0) = 0xFF;
    c->r[16] = 0x08E70000u;
    *H(c->r[16] + 23620) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)S8(c->r[17] + 92);
    *W(c->r[29] + 24) = c->r[31];
    while (ARG(0) != 0) {
        ARG(0) = 1; call(c, f_088054F0, 0x0880AE30u);
        ARG(0) = (uint32_t)S16(c->r[16] + 23620) - 15;
        *H(c->r[16] + 23620) = (uint16_t)ARG(0);
        ARG(0) = (uint32_t)S16(c->r[16] + 23620);
        if ((int32_t)ARG(0) < 0) {
            *H(c->r[16] + 23620) = 0;
            *B(c->r[17] + 92) = 0;
        }
        ARG(0) = (uint32_t)S8(c->r[17] + 92);
    }
    *B(c->r[17] + 93) = 0;
    call(c, f_08805530, 0x0880AE64u);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}



void f_088054F0(Cpu *c);
void f_08805530(Cpu *c);

/* The fade in: 0x08E75C44 from 0 up by 15 a frame (0x088054F0 (1) each) to 0xFF while 0x08E7596C is
 * set (cleared at the end); then 0x08E7596D cleared and 0x08805530. */
SFA_FUNC(0880AD60, fade_in_wait) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 24) = c->r[18];
    c->r[18] = 0x08E75910u;
    ARG(0) = 0xFFFFFFFFu;
    *W(c->r[29] + 20) = c->r[17];
    *B(c->r[18] + 92) = (uint8_t)ARG(0);
    c->r[17] = 0x08E70000u;
    *H(c->r[17] + 23620) = 0;
    ARG(0) = (uint32_t)S8(c->r[18] + 92);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 28) = c->r[31];
    c->r[16] = 0xFF;
    while (ARG(0) != 0) {
        ARG(0) = 1; call(c, f_088054F0, 0x0880ADA0u);
        ARG(0) = (uint32_t)S16(c->r[17] + 23620) + 15;
        *H(c->r[17] + 23620) = (uint16_t)ARG(0);
        ARG(0) = (uint32_t)S16(c->r[17] + 23620);
        ARG(0) = (int32_t)ARG(0) < 255;
        if (ARG(0) == 0) {
            *H(c->r[17] + 23620) = (uint16_t)c->r[16];
            *B(c->r[18] + 92) = 0;
        }
        ARG(0) = (uint32_t)S8(c->r[18] + 92);
    }
    *B(c->r[18] + 93) = 0;
    call(c, f_08805530, 0x0880ADD8u);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}



/* (object, a, b): +40 = a, +41 = b. */
SFA_FUNC(08804EA4, set_40_41) { gaddr o = ARG(0); *B(o + 40) = (uint8_t)ARG(1); *B(o + 41) = (uint8_t)ARG(2); }

/* (record): its half-word +0 and words +4 - +20 cleared. */
SFA_FUNC(08804EB0, clear_0_to_20) {
    gaddr r = ARG(0);
    *H(r) = 0;
    for (int i = 4; i <= 20; i += 4) *W(r + i) = 0;
}

