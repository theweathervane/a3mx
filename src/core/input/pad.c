/* Reading the controller, once a frame.
 *
 * The PSP has one pad. The game reads it here, keeps a raw copy, and folds the analogue stick into the
 * d-pad: past ±64 from centre counts as a direction, unless the opposite direction is already held,
 * and not at all while HOME or the HOLD switch is on. Any direction added that way also tells the power
 * manager the player is active. The result then goes through 0x088E3660 (not decompiled yet) and is
 * what the rest of the game reads as this frame's buttons.
 *
 * In this port the extra players' pads are fed in later, per player slot (src/extensions/hooks.c on
 * 0x0880509C), so this function stays the PSP's single-pad read.
 */
#include "../decomp.h"
#include "../frames.h"
#include "../psp_os.h"
#include "buttons.h"

GUEST_STRUCT_SIZE(SceCtrlData, 16);

#define PAD_SAMPLE     0x08AD8FD0u   /* SceCtrlData read this frame */
#define PAD_BUTTONS    0x08AD8FE0u   /* the buttons the game uses: d-pad with the stick folded in */
#define PAD_RAW_COPY   0x08E75900u   /* the buttons as read, before the stick is folded in */
#define STICK_DEADZONE 64

void f_088E3660(Cpu *c);             /* buttons -> buttons (not decompiled yet) */

static uint32_t filter_buttons(Cpu *c, uint32_t buttons) {
    ARG(0) = buttons;
    f_088E3660(c);
    return RESULT;
}

static uint32_t read_pad(Cpu *c) {
    os_ctrl_read_buffer_positive(c, PAD_SAMPLE, 1);
    const SceCtrlData *sample = guest_ptr(PAD_SAMPLE);
    uint32_t *buttons = guest_ptr(PAD_BUTTONS);
    uint32_t raw = sample->buttons;
    *buttons = raw;
    *(uint32_t *)guest_ptr(PAD_RAW_COPY) = raw;

    int up = 0, down = 0, left = 0, right = 0;
    if (!(raw & (BTN_HOME | BTN_HOLD))) {
        int x = sample->lx - 128, y = sample->ly - 128;
        up = y < -STICK_DEADZONE;
        down = y > STICK_DEADZONE;
        left = x < -STICK_DEADZONE;
        right = x > STICK_DEADZONE;
    }
    int moved = 0;
    if (up && !(*buttons & BTN_DOWN))     { *buttons |= BTN_UP;    moved = 1; }
    if (down && !(*buttons & BTN_UP))     { *buttons |= BTN_DOWN;  moved = 1; }
    if (left && !(*buttons & BTN_RIGHT))  { *buttons |= BTN_LEFT;  moved = 1; }
    if (right && !(*buttons & BTN_LEFT))  { *buttons |= BTN_RIGHT; moved = 1; }
    if (moved) os_power_tick(c, 0);

    *buttons = filter_buttons(c, *buttons);
    return *buttons;
}

/* u32 pad_read(void): once a frame */
SFA_FUNC(088051BC, game_pad_read) { RETURN(read_pad(c)); }

#include "../guest_mem.h"

/* ---- a pad's buttons and their repeat ---- */

#define BUTTON_MASKS   0x08A02DF4u   /* sixteen words: a button is held when the input has any bit of its mask */
#define P_READ         0             /* u16: 1 once read */
#define P_HELD         4
#define P_WAS_HELD     8
#define P_PRESSED      12
#define P_RELEASED     16
#define P_FIRED        20            /* pressed, or held past its repeat */
#define P_COUNTS       24            /* u8 by button */
#define P_FIRST_WAIT   40            /* u8 */
#define P_REPEAT_WAIT  41            /* u8 */

void f_08804EB0(Cpu *c);   /* (pad): read the plain way */

/* (pad, input): a pad's buttons for this frame. With no input only the plain read. Else the last held
   buttons kept; with input kind 1 the sixteen buttons read through their masks, pressed and released
   found; otherwise the plain read. Then the repeat: a pressed button fires and waits its first wait, a
   held one counts down and fires again every repeat wait. */
SFA_FUNC(08804F50, pad_read) {
    gaddr pad = ARG(0), in = ARG(1);
    if (*H(in + 2) == 0) { ARG(0) = pad; f_08804EB0(c); return; }
    uint32_t prev = *W(pad + P_HELD);
    *W(pad + P_HELD) = 0;
    *W(pad + P_WAS_HELD) = prev;
    uint32_t held, pressed;
    if (*H(in + 2) == 1) {
        *H(pad + P_READ) = 1;
        held = *W(pad + P_HELD);
        for (int n = 15; n >= 0; n--)
            if (*W(in + 4) & *W(BUTTON_MASKS + 4u * (uint32_t)n)) { held |= 1u << n; *W(pad + P_HELD) = held; }
        pressed = held & ~prev;
        *W(pad + P_PRESSED) = pressed;
        *W(pad + P_RELEASED) = prev & ~held;
    } else {
        ARG(0) = pad; f_08804EB0(c);
        held = *W(pad + P_HELD);
        pressed = *W(pad + P_PRESSED);
    }
    uint8_t wait = *B(pad + P_FIRST_WAIT), every = *B(pad + P_REPEAT_WAIT);
    uint32_t fire = 0;
    *W(pad + P_FIRED) = 0;
    for (int n = 0; n < 16; n++) {
        uint32_t bit = 1u << n;
        if (pressed & bit) { *B(pad + P_COUNTS + n) = wait; fire |= bit; }
        else if (held & bit) {
            uint8_t v = (uint8_t)(*B(pad + P_COUNTS + n) - 1u);
            *B(pad + P_COUNTS + n) = v;
            if (v == 0) { *B(pad + P_COUNTS + n) = every; fire |= bit; }
        }
    }
    *W(pad + P_FIRED) = fire;
}

/* ---- the pads reset ---- */

#define PAD_RECORDS    0x08E75BA0u   /* three, 0x2C apart */
#define PAD_WORD       0x08AD8FE0u

void f_08804EB0(Cpu *c);   /* (record): cleared */
void f_08804EA4(Cpu *c);   /* (record, first, then): its repeat */

/* The three pad records reset with their repeat at 0x18 / 6, and PAD_WORD cleared. */
SFA_FUNC(08804ECC, pads_reset) {
    for (uint32_t k = 0; k < 3; k++) {
        gaddr r = PAD_RECORDS + 0x2C * k;
        ARG(0) = r; f_08804EB0(c);
        ARG(0) = r; ARG(1) = 0x18; ARG(2) = 6; f_08804EA4(c);
    }
    *W(PAD_WORD) = 0;
}


/* (buttons): whether button 0x4000 is held, kept in the byte at 0x08AD8FE4. */
SFA_FUNC(08805180, buttons_note_4000) {
    uint32_t held = (ARG(0) & 0x4000u) != 0;

    *B(0x08AD8FE4u) = (uint8_t)held;
}



void f_08804F50(Cpu *c);
void f_088D7F18(Cpu *c);
void f_088E3550(Cpu *c);

/* The frame's input records (0x08E75C28, 8 bytes each: slot, present, buttons) for the three
 * player slots, each handed to the input processor 0x08804F50 (the state 0x08E75BA0 + 0x2C
 * slot): the local pad 0x08AD8FE0 to the slot 0x08AD8FE4 names, nothing to the others; skipped
 * offline (0x088D7F18 0) while 0x088E3550 says the frame is not to run. hooks.c feeds pads 2 and
 * 3 into the other slots. A 0x30 frame keeping s0..s3 and ra. */
SFA_FUNC_WRAPPED(0880509C, input_records, hooks_input_records) {
    gaddr sp = frame_alloc(c, 0x30);
    *W(sp + 16) = get_s(c, 0);
    *W(sp + 20) = get_s(c, 1);
    *W(sp + 24) = get_s(c, 2);
    *W(sp + 28) = get_s(c, 3);
    *W(sp + 32) = c->r[31];
    call(c, f_088D7F18, 0x088050BCu);
    set_s(c, 3, 0x08E70000u);
    if (RESULT == 0) {
        call(c, f_088E3550, 0x088050CCu);
        if (RESULT != 0) goto out;
        set_s(c, 3, 0x08E70000u);
    }
    set_s(c, 3, 0x08E75C28u);
    ARG(1) = get_s(c, 3);
    set_s(c, 2, 1);
    *H(ARG(1)) = 0;
    *H(ARG(1) + 2) = 1;
    set_s(c, 1, 0x08AE0000u);
    ARG(2) = *B(0x08AD8FE4u);
    ARG(0) = 0;
    set_s(c, 0, 0x08E75BA0u);
    if (ARG(2) == 0) ARG(0) = *W(0x08AD8FE0u);
    *W(ARG(1) + 4) = ARG(0);
    ARG(0) = get_s(c, 0); call(c, f_08804F50, 0x08805118u);
    ARG(1) = get_s(c, 3) + 8;
    *H(ARG(1)) = 1;
    *H(ARG(1) + 2) = 1;
    ARG(2) = *B(0x08AD8FE4u);
    ARG(3) = 1;
    ARG(0) = 0;
    if (ARG(2) == ARG(3)) ARG(0) = *W(0x08AD8FE0u);
    *W(ARG(1) + 4) = ARG(0);
    ARG(0) = get_s(c, 0) + 0x2C; call(c, f_08804F50, 0x08805148u);
    ARG(1) = get_s(c, 3) + 0x10;
    ARG(0) = 2;
    *H(ARG(1)) = 2;
    *H(ARG(1) + 2) = 1;
    *W(ARG(1) + 4) = 0;
    ARG(0) = get_s(c, 0) + 0x58; call(c, f_08804F50, 0x08805164u);
out:
    set_s(c, 0, *W(sp + 16));
    set_s(c, 1, *W(sp + 20));
    set_s(c, 2, *W(sp + 24));
    set_s(c, 3, *W(sp + 28));
    c->r[31] = *W(sp + 32);
    frame_free(c, 0x30);
}



/* (v): the byte at 0x08AD8FE4 = v != 0. */
SFA_FUNC(088051A0, set_08AD8FE4_flag) { *B(0x08AD8FE4u) = ARG(0) != 0; }

