/* OPTION MODE: the mode's own task (0x088B5F48, started by the MODE MENU's dispatch), its menu's
 * pictures, GAME OPTION, BUTTON CONFIG and the pause menu's BUTTON CONFIG (scenarios option_tour,
 * option_tour_original and pause_config). Its context is GAME + 2 (0x08E75912): + 0 the screen's state
 * (the table at 0x08A37A04), + 1 the menu's cursor (the submenus by cursor, 0x08A37A48), + 5 a submenu
 * is shown, + 6 in a submenu. exsetting.c, screensetting.c and widescreen.c hook the functions they
 * change (tools/data/hooks.txt); those stay translated until they are decompiled here and their hooks
 * become wrapped extensions.
 *
 * SYS (0x08A058A0) holds the options as the save keeps them; OPTION MODE edits them there and
 * 0x088B8DFC copies them into the game state.
 */
#include "../decomp.h"
#include "../frames.h"

#include "../guest_mem.h"
#include "../select/slot_tables.h"

#define GAME          0x08E75910u
#define OPT           0x08E75912u   /* GAME + 2: + 0 state, + 1 cursor */
#define SYS           0x08A058A0u
#define PADS          0x08E75BA0u   /* 44 bytes each: + 4 repeat, + 12 newly pressed */
#define TIMER         0x08B02E0Cu   /* + 1 SAVE / LOAD's place, + 2 the held direction's repeat count */
#define OPT_STATES    0x08A37A04u   /* the task's states by OPT + 0, called with SYS */
#define OPT_SUBMENUS  0x08A37A48u   /* each frame's submenu by the cursor */
#define OBJECTS       0x09512770u   /* 32 objects, 0xC0 bytes: + 0 in use, + 2 kind */
#define OBJ_COUNT     32
#define OBJ_SIZE      0xC0u
#define KIND_PICTURE  0x93          /* BUTTON CONFIG's pictures */
#define UNLOCKS       0x095176F3u   /* s8: how far the game has been played (more pictures past 12 / 24) */
#define CONFIG_PADS   0x095176F9u   /* s8: 4 or more: the per-player CONFIG buttons */
#define PAD_CONFIRM   0x8080u
#define SOUND_MOVE    0x38
#define SOUND_OK      0x39

void rt_call_indirect(Cpu *c, uint32_t addr);
void f_088054F0(Cpu *c);   /* task.c: wait for frames */
void f_0887C4CC(Cpu *c);   /* sound effect (0, id, volume) */
void f_08887AFC(Cpu *c); void f_08837690(Cpu *c); void f_0880B6CC(Cpu *c); void f_088D2B5C(Cpu *c);   /* each frame's drawing */
void f_088155C0(Cpu *c);
void f_089E0BF4(Cpu *c);   /* (SYS + 84, SYS + 86): the screen's place, as far as is known */
void f_089E40B4(Cpu *c);   /* (SCREEN SIZE: 0 NORMAL, 1 WIDE) */
void f_0880A39C(Cpu *c); void f_08822934(Cpu *c); void f_08823304(Cpu *c); void f_088D2B54(Cpu *c);
void f_08823338(Cpu *c);   /* objects: make one (kind, type); 0 if there is no room */
void f_08822EAC(Cpu *c);   /* objects: create (kind, type); 0 if no room */
void f_08817834(Cpu *c);   /* save task (a, b) */
void f_08815478(Cpu *c);
void f_089E3E00(Cpu *c); void f_089E32CC(Cpu *c);   /* memory stick: start a check, its state (-1 busy) */
void f_088231C8(Cpu *c);   /* (object): remove */
void f_088B81FC(Cpu *c); void f_088B6108(Cpu *c); void f_088B7270(Cpu *c); void f_088B8078(Cpu *c);
void f_088B7D08(Cpu *c); void f_088B8DFC(Cpu *c);   /* below */

static int confirm_pressed(void) { return ((*W(PADS + 12) | *W(PADS + 56)) & PAD_CONFIRM) != 0; }
static void sound(Cpu *c, uint32_t id) { CALL3(f_0887C4CC, 0, id, 0xC0); }

/* The task (0x088B5F48): each frame the sound flags, the state's function, the drawing, wait */
static void option_task(Cpu *c) {
    for (;;) {
        CALL1(f_088B81FC, 0);
        gaddr fn = *W(OPT_STATES + (uint32_t)(S8(OPT) * 4));
        ARG(0) = SYS; ARG(1) = fn;
        rt_call_indirect(c, fn);
        CALL0(f_08887AFC);
        CALL0(f_08837690);
        CALL0(f_0880B6CC);
        CALL0(f_088D2B5C);
        CALL1(f_088054F0, 1);
    }
}

/* SAVE / LOAD's place in its list (0x088B6108, TIMER + 1) from the save's state (+ 118, + 48) */
static void save_place(gaddr state) {
    int8_t a = S8(state + 118);
    int8_t v;
    if (a == 1) v = 1;
    else if (a == 2) v = 2;
    else if (a == 0 && S8(state + 48) == 0) v = 0;
    else v = (int8_t)(S8(state + 48) + 2);
    *B(TIMER + 1) = (uint8_t)v;
}

/* A value goes round 0 - max with left / right (0x088B7D08: pad, value, max): pressed moves it at
   once (and waits 20 frames), held repeats it every 6 */
static int32_t value_by_pad(Cpu *c, gaddr pad, int32_t v, int32_t max) {
    gaddr frame = c->r[29];                    /* the original copies the pad's 11 words to its stack */
    for (uint32_t k = 0; k < 11; k++) *W(frame + 60 + 4 * k) = *W(pad + 4 * k);
    max = (int16_t)max;
    uint32_t pressed = *W(pad + 12), repeat = *W(pad + 4);
    int dir = 0, wait = 0x14;
    if (pressed & 2) dir = -1;
    else if (pressed & 1) dir = 1;
    else if (repeat & 3) {
        int8_t left = (int8_t)(*B(TIMER + 2) - 1);
        *B(TIMER + 2) = (uint8_t)left;
        if (left >= 0) return v;
        dir = (repeat & 2) ? -1 : 1;
        wait = 6;
    } else return v;
    sound(c, SOUND_MOVE);
    *B(TIMER + 2) = (uint8_t)wait;
    v += dir;
    if (dir < 0 && v < 0) v = max;
    if (dir > 0 && max < v) v = 0;
    return v;
}

/* WALLPAPER (0x088B7064: SYS, + 510, 0 - 7) by player 1's then player 2's pad */
static void sound_value(Cpu *c, gaddr obj) {
    *B(obj + 510) = (uint8_t)CALL3(f_088B7D08, PADS, *B(obj + 510), 7);
    *B(obj + 510) = (uint8_t)CALL3(f_088B7D08, PADS + 0x2C, *B(obj + 510), 7);
    f_088155C0(c);
}

/* The screen from the options (0x088B70C0: SYS + 84 / + 86, then SCREEN SIZE at + 88) */
static void apply_screen(Cpu *c) {
    CALL2(f_089E0BF4, (uint32_t)(int32_t)S16(SYS + 84), (uint32_t)(int32_t)S16(SYS + 86));
    CALL1(f_089E40B4, (uint32_t)(int32_t)S16(SYS + 88));
}

/* Back to the menu from a submenu (0x088B7270): clear the screen and the objects, make the menu's again
   (the CONFIG pads' with 4 or more pads, the items and their frame), then the cursor's item's */
static void submenu_close(Cpu *c) {
    CALL0(f_0880A39C);
    CALL0(f_08822934);
    CALL0(f_08823304);
    CALL0(f_088D2B54);
    for (uint32_t i = 0; i < 5; i++)
        if (S8(CONFIG_PADS) >= 4) CALL2(f_08823338, 0xC, (i + 0xF) & 0xFF);
    static const uint8_t made[][2] = { { 6, 0x10 }, { 6, 0x11 }, { 6, 0x12 }, { 6, 0x13 }, { 6, 0x14 }, { 0xC, 0xD } };
    for (int k = 0; k < 6; k++)
        if (CALL2(f_08823338, made[k][0], made[k][1]) == 0) return;
    CALL1(f_088B8078, (uint32_t)(int32_t)S8(OPT + 1) & 0xFFFF);
}

/* A submenu waits for confirm, then closes (0x088B7364: saving its changes, 0x08817834 (1, 0)) */
static void submenu_confirm_save(Cpu *c) {
    if (!confirm_pressed()) return;
    sound(c, SOUND_OK);
    CALL2(f_08817834, 1, 0);
    CALL0(f_088B7270);
}

/* ... the same with the options copied into the game state, SAVE / LOAD's place and the players'
   present bit set again (0x088B73B8) */
static void submenu_confirm_apply(Cpu *c, gaddr a0, gaddr a1) {
    if (!confirm_pressed()) return;
    sound(c, SOUND_OK);
    CALL2(f_08817834, 0, 0);
    CALL0(f_088B8DFC);
    CALL2(f_088B6108, a0, a1);
    *B(GAME + 53) = (uint8_t)(1u << (*B(SYS + 511) & 31));
    CALL0(f_088B7270);
    CALL0(f_08815478);
}

/* Confirm checks the memory stick (0x088B745C), a frame at a time until it answers */
static void stick_check(Cpu *c) {
    if (!confirm_pressed()) return;
    CALL0(f_089E3E00);
    do CALL1(f_088054F0, 1); while ((int32_t)CALL0(f_089E32CC) == -1);
}

/* Each frame's submenu by the cursor (0x088B7538) */
static void submenu_frame(Cpu *c) {
    gaddr fn = *W(OPT_SUBMENUS + (uint32_t)(S8(OPT + 1) * 4));
    ARG(0) = fn; ARG(1) = OPT_SUBMENUS;
    rt_call_indirect(c, fn);
}

/* The menu's objects for cursor `item` (0x088B8078): 0 BUTTON CONFIG's pictures (30 of them once
   UNLOCKS reaches 24), 1 the extra pictures (7 more under 12), 2 / 3 their bars */
static void item_objects(Cpu *c, uint32_t item) {
    item &= 0xFFFF;
    int32_t n = (int32_t)item;
    if (n == 0) {
        if (S8(UNLOCKS) >= 24)
            for (uint32_t i = 0; i < 30; i++) CALL2(f_08822EAC, KIND_PICTURE, i & 0xFF);
        CALL2(f_08823338, 0xC, 4);
    } else if (n == 1) {
        if (S8(UNLOCKS) >= 12)
            for (uint32_t i = 0; i < 7; i++) CALL2(f_08822EAC, KIND_PICTURE, (i + 0x24) & 0xFF);
        if (CALL2(f_08822EAC, KIND_PICTURE, 0x1E) != 0) CALL2(f_08823338, 0xC, 7);
    } else if (n == 2) CALL2(f_08823338, 0xC, 0xA);
    else if (n == 3) CALL2(f_08823338, 0xC, 0x14);
}

/* Remove every picture object (0x088B8188) */
static void remove_pictures(Cpu *c) {
    for (uint32_t i = 0; i < OBJ_COUNT; i++) {
        gaddr o = OBJECTS + i * OBJ_SIZE;
        if (*B(o) != 0 && *B(o + 2) == KIND_PICTURE) CALL1(f_088231C8, o);
    }
}

/* The options' flags (0x088B81FC): + 96 a button setting differs from the default (three players'
   six buttons at + 0, 20 bytes apart); unless `quiet`, + 97 SYS + 84 or + 86 set (as far as is known, the screen's place), + 98 WIDE (SYS + 88);
   then SCREEN SIZE again */
static void option_flags(Cpu *c, int8_t quiet) {
    int8_t changed = 0;
    for (uint32_t j = 0; j < 3; j++)
        for (uint32_t k = 0; k < 6; k++)
            if (*H(SYS + j * 20 + k * 2) != k) changed = (int8_t)(changed + 1);
    *B(SYS + 96) = changed ? 1 : 0;
    int16_t size = S16(SYS + 88);
    if (!quiet) {
        int16_t x = S16(SYS + 84);
        if (x != 0 || S16(SYS + 86) != 0) *B(SYS + 97) = 1;
        if (x == 0 && S16(SYS + 86) == 0) *B(SYS + 97) = 0;
        *B(SYS + 98) = size ? 1 : 0;
    }
    ARG(1) = SYS;
    CALL1(f_089E40B4, (uint32_t)(int32_t)size);
}

/* The options into the game state (0x088B8DFC) */
static void options_to_game(void) {
    static const uint16_t from[] = { 60, 61, 62, 63, 64, 66, 67, 68, 69, 70, 71, 516 };
    static const uint16_t to[]   = { 45, 47, 76, 77, 46, 116, 48, 118, 119, 120, 123, 156 };
    for (int k = 0; k < 12; k++) *B(GAME + to[k]) = *B(SYS + from[k]);
    *B(GAME + 188) = *B(SYS + 509);
    *B(GAME + 187) = *B(SYS + 508);
}

/* ---- the menu's pictures (the screen objects OPTION MODE sets up; r4 the object) ---- */
#define P_STEP      128    /* u8: the step table's index */
#define P_KIND      92     /* u8: which picture */
#define P_SHOWN     93     /* u8: drawn */
#define P_X         6      /* s16 */
#define P_Y         10     /* s16 */
#define P_U         12     /* s16: the texture's place and size: + 12 / + 24, + 14 / + 26 */
#define P_V         24
#define P_W         14
#define P_H         26
#define P_ALPHA     136    /* u8 */
#define P_PULSE     98     /* u16: 0x088BAC18's brightness */
#define P_PULSE_T   94     /* s16: its counter, 0 - 100 */
#define P_TINT_A    36     /* u8 [4] each: the corners' colours */
#define P_TINT_B    42
#define P_TINT_C    48
#define MENU_STEPS      0x08A37CB0u   /* 0x088BA238's step table */
#define MENU_SCALE      0x08A37CC0u   /* double: the menu's pictures' size */
#define ITEM_PLACES     0x08A37DBAu   /* s16 [2] by item: x, y */
#define ITEM_FRAMES     0x08A37C60u   /* 16 bytes by item: 0x088BEAD8's frame */
#define SUB_STEPS       0x08A3B0B8u   /* 0x088BE7DC's step table */
#define SUB_FRAMES      0x08A3B028u   /* 16 bytes by kind */
#define SUB_PLACES      0x08A3B0D0u   /* s16 [2] by kind - 1 */
#define SUB_SCALE       0x08A3B0C8u   /* double */
#define SAVE_STATE      0x092E1228u   /* + 79 s8: the save screen's choice */

void f_088233BC(Cpu *c);   /* (object): restart its step */
void f_089FB928(Cpu *c);   /* soft float: int to double (v0, v1) */
void f_089FB6A8(Cpu *c);   /* soft float: double * double */
void f_089FBA04(Cpu *c);   /* soft float: double to int */
void f_088BA3F0(Cpu *c); void f_088BADEC(Cpu *c); void f_088BA538(Cpu *c);   /* not reached yet */
void f_088BA82C(Cpu *c); void f_088BA8F4(Cpu *c); void f_088BA974(Cpu *c); void f_088BAA90(Cpu *c); void f_088BAB44(Cpu *c);
void f_088BA4A8(Cpu *c); void f_088BA5F8(Cpu *c); void f_088BAC84(Cpu *c); void f_088BAF94(Cpu *c);
void f_088BE970(Cpu *c); void f_088BEA0C(Cpu *c); void f_088BEAD8(Cpu *c); void f_088BEB1C(Cpu *c);
void f_088BEC7C(Cpu *c); void f_088BED50(Cpu *c);

static void fill4(gaddr at, uint8_t v) { for (int j = 3; j >= 0; j--) *B(at + (uint32_t)j) = v; }
static void tints(gaddr t, uint8_t a, uint8_t b, uint8_t cc) { fill4(t + P_TINT_A, a); fill4(t + P_TINT_B, b); fill4(t + P_TINT_C, cc); }
static void step_up(gaddr t) { *B(t + P_STEP) = (uint8_t)(*B(t + P_STEP) + 1); }

/* The picture's step by its table (0x088BA238 / 0x088BE7DC) */
static void run_step(Cpu *c, gaddr table) {
    gaddr fn = *W(table + (uint32_t)*B(ARG(0) + P_STEP) * 4);
    ARG(1) = fn;
    rt_call_indirect(c, fn);
}

/* An s16 field times a double, through the game's soft float (exact rounding as the original): the
   conversions, then the product, then back */
typedef struct { uint32_t lo, hi; } Double;
static Double to_double(Cpu *c, int16_t v) { CALL1(f_089FB928, (uint32_t)(int32_t)v); return (Double){ RESULT, c->r[3] }; }
static uint16_t times(Cpu *c, Double v, gaddr k) {
    CALL4(f_089FB6A8, v.lo, v.hi, *W(k), *W(k + 4));
    return (uint16_t)CALL2(f_089FBA04, RESULT, c->r[3]);
}
static void scale(Cpu *c, gaddr t, uint32_t field, gaddr k) { *H(t + field) = times(c, to_double(c, S16(t + field)), k); }

/* A frame from a 16-byte table entry (0x088BEAD8): size, texture, + 60 its sheet */
static void set_frame(gaddr t, gaddr f) {
    *H(t + P_U) = 0;
    *H(t + P_V) = 0;
    *H(t + P_W) = *H(f);
    *H(t + P_H) = *H(f + 2);
    *W(t + 60) = *W(f + 4);
    *H(t + 64) = *H(f + 8);
    *H(t + 76) = *H(f + 10);
    *H(t + 66) = *H(f + 12);
    *H(t + 78) = *H(f + 14);
}

/* The menu's pictures start (0x088BA26C) by kind; the items (15 - 19) at the menu's size */
static void menu_picture_start(Cpu *c, gaddr t) {
    int32_t k = *B(t + P_KIND);
    if (k == 4) CALL1(f_088BA3F0, t);
    else if (k >= 5 && k < 9) CALL1(f_088BADEC, t);
    else if (k >= 9 && k < 11) CALL1(f_088BAF94, t);
    else if (k == 13) CALL1(f_088BA4A8, t);
    else if (k == 14) CALL1(f_088BA538, t);
    else if (k >= 15 && k < 20) {
        CALL1(f_088BAC84, t);
        scale(c, t, P_U, MENU_SCALE);
        scale(c, t, P_W, MENU_SCALE);
        scale(c, t, P_X, MENU_SCALE);
    } else if (k == 20) CALL1(f_088BA5F8, t);
}

/* ... and each frame (0x088BA6CC); 14 waits for the submenu to close */
static void menu_picture_run(Cpu *c, gaddr t) {
    int32_t k = *B(t + P_KIND);
    if (k == 4) CALL1(f_088BA8F4, t);
    else if (k >= 5 && k < 9) CALL1(f_088BA974, t);
    else if (k >= 9 && k < 13) CALL1(f_088BAA90, t);
    else if (k == 14) { if (S8(OPT + 6) == 0) step_up(t); }
    else if (k >= 15 && k < 20) {
        CALL1(f_088BA82C, t);
        scale(c, t, P_U, MENU_SCALE);
        scale(c, t, P_W, MENU_SCALE);
    } else if (k == 20) CALL1(f_088BAB44, t);
}

/* Kind 13 (0x088BA4A8): the wide band behind the menu */
static void band_start(gaddr t) {
    step_up(t);
    *B(t + P_SHOWN) = 1; *B(t + 89) = 1; *B(t + 88) = 0;
    *B(t + 55) = 7;
    *H(t + P_X) = 0; *H(t + P_Y) = 9;
    *H(t + P_V) = 0; *H(t + P_U) = 0;
    *H(t + P_W) = 0x280; *H(t + P_H) = 0x20;
    *B(t + 56) = 1;
    *B(t + P_ALPHA) = 0xC0;
    tints(t, 0x76, 0x76, 0xBC);
}

/* The common start of kinds 9 / 10 / 20: shown while submenu `shown_in` is up, pulse reset */
static void framed_start(gaddr t, int8_t shown_in) {
    step_up(t);
    *B(t + P_SHOWN) = S8(OPT + 5) == shown_in ? 1 : 0;
    *B(t + 55) = 6; *B(t + 56) = 0; *B(t + 1) = 0; *B(t + 3) = 0;
    *B(t + P_ALPHA) = 0xFF;
    *H(t + P_U) = 0; *H(t + P_V) = 0;
    *H(t + P_PULSE) = 0xFF;
}

/* Kind 20 (0x088BA5F8), with submenu 4 */
static void kind20_start(gaddr t) {
    framed_start(t, 4);
    if (*B(t + P_KIND) == 20) {
        *B(t + 55) = 7;
        *B(t + P_ALPHA) = 0x7F;
        *H(t + P_X) = 0x7C; *H(t + P_Y) = 0xB6;
        tints(t, 0, 0xFF, 0);
        *H(t + P_W) = 0x80; *H(t + P_H) = 0x12;
    }
    *H(t + P_PULSE_T) = 0;
}

/* Kinds 9 / 10 (0x088BAF94), with submenu 3 */
static void kind9_start(gaddr t) {
    framed_start(t, 3);
    uint32_t k = *B(t + P_KIND);
    *H(t + P_PULSE_T) = 0;
    if (k == 9) {
        *B(t + P_ALPHA) = 0x7F;
        *H(t + P_X) = 0x66; *H(t + P_Y) = 0xB6;
        tints(t, 0, 0, 0);
        *H(t + P_W) = 0xB4; *H(t + P_H) = 0x70;
    } else if (k == 10) {
        *B(t + 55) = 7;
        *B(t + P_ALPHA) = 0x7F;
        *H(t + P_X) = 0x66; *H(t + P_Y) = 0xB1;
        tints(t, 0, 0xFF, 0);
        *H(t + P_W) = 0xA8; *H(t + P_H) = 0x12;
    }
}

/* The menu's items (kinds 15 - 19, 0x088BAC84): place and frame by item; the cursor's one bright and
   bigger */
static void item_start(gaddr t) {
    step_up(t);
    int32_t item = (int32_t)*B(t + P_KIND) - 15;
    *B(t + P_SHOWN) = S8(OPT + 5) == 0 ? 1 : 0;
    *B(t + 55) = 7; *B(t + 56) = 1; *B(t + 1) = 1; *B(t + 3) = 0;
    *B(t + 89) = 1; *B(t + 54) = 0x12; *B(t + 88) = 1;
    gaddr place = ITEM_PLACES + (uint32_t)(item * 4);
    *H(t + P_X) = *H(place);
    *H(t + P_Y) = *H(place + 2);
    *B(t + P_ALPHA) = 0xFF;
    set_frame(t, ITEM_FRAMES + (uint32_t)(item * 16));
    uint8_t v;
    if (S8(OPT + 1) == item) {
        *B(t + 56) = 0;
        *H(t + P_U) = (uint16_t)-4; *H(t + P_V) = (uint16_t)-4;
        *H(t + P_W) = 0xC8; *H(t + P_H) = 0x48;
        v = 0xFF;
    } else {
        *B(t + P_ALPHA) = 0x80;
        *H(t + P_U) = 0; *H(t + P_V) = 0;
        *H(t + P_W) = 0xC0; *H(t + P_H) = 0x40;
        v = 0x80;
    }
    tints(t, v, v, v);
    *B(t + 138) = 1;
}

/* The pulse (0x088BAC18): alpha 0x40 + half the brightness, which falls for 50 frames and rises for
   50 */
static void pulse(gaddr t) {
    uint16_t v = *H(t + P_PULSE);
    *B(t + P_ALPHA) = (uint8_t)(((v & 0xFF) >> 1) + 0x40);
    int16_t n = S16(t + P_PULSE_T);
    if (n < 50) *H(t + P_PULSE) = (uint16_t)(v - 5);
    else if (n > 50) *H(t + P_PULSE) = (uint16_t)(v + 5);
    n = (int16_t)(n + 1);
    *H(t + P_PULSE_T) = (uint16_t)(n > 100 ? 0 : n);
}

/* A submenu's pictures start (0x088BE810): the title (kind 0) or a line, at the submenu's size */
static void sub_picture_start(Cpu *c, gaddr t) {
    step_up(t);
    CALL1(f_088BEB1C, t);
    if (*B(t + P_KIND) == 0) CALL1(f_088BE970, t);
    else CALL1(f_088BEA0C, t);
    Double u = to_double(c, S16(t + P_U)), w = to_double(c, S16(t + P_W)), x = to_double(c, S16(t + P_X));
    *H(t + P_U) = times(c, u, SUB_SCALE);
    *H(t + P_W) = times(c, w, SUB_SCALE);
    *H(t + P_X) = times(c, x, SUB_SCALE);
}

static void sub_common(gaddr t) { *B(t + 54) = 0x12; *B(t + 88) = 1; *B(t + 55) = 7; }
static void sub_finish(gaddr t) { *B(t + 56) = 2; *B(t + P_ALPHA) = 0xC0; tints(t, 0x80, 0x80, 0x80); }

/* The title (0x088BE970) */
static void sub_title(Cpu *c, gaddr t) {
    sub_common(t);
    CALL2(f_088BEAD8, t, SUB_FRAMES);
    *H(t + P_X) = 0x100; *H(t + P_Y) = 0x180;
    sub_finish(t);
}

/* A line (0x088BEA0C) by kind */
static void sub_line(Cpu *c, gaddr t) {
    sub_common(t);
    uint32_t k = *B(t + P_KIND);
    CALL2(f_088BEAD8, t, SUB_FRAMES + k * 16);
    gaddr place = SUB_PLACES + (k - 1) * 4;
    *H(t + P_X) = *H(place);
    *H(t + P_Y) = (uint16_t)(*H(place + 2) - 0x20);
    sub_finish(t);
}

/* Shown, full colour (0x088BEB1C) */
static void sub_shown(gaddr t) {
    *B(t + P_SHOWN) = 1; *B(t + 3) = 0; *B(t + 89) = 1; *B(t + 137) = 1;
    *B(t + P_ALPHA) = 0xFF;
    tints(t, 0xFF, 0xFF, 0xFF);
    *B(t + 138) = 1;
}

/* The save screen's two choices (0x088BEB74): the chosen one bright and bigger */
static void choice_place(gaddr t, int chosen, uint16_t big, uint16_t big_h, uint16_t small, uint16_t small_h) {
    if (chosen) {
        *H(t + P_V) = (uint16_t)-4; *H(t + P_U) = (uint16_t)-4;
        *H(t + P_W) = big; *H(t + P_H) = big_h;
        *B(t + P_ALPHA) = 0xFF; tints(t, 0xFF, 0xFF, 0xFF);
        *B(t + 56) = 1;
    } else {
        *H(t + P_V) = 0; *H(t + P_U) = 0;
        *H(t + P_W) = small; *H(t + P_H) = small_h;
        *B(t + P_ALPHA) = 0xC0; tints(t, 0x80, 0x80, 0x80);
        *B(t + 56) = 2;
    }
}
/* 0x088BEC7C: kind 0, chosen when the choice is 0 */
static void choice_first(gaddr t) { choice_place(t, S8(SAVE_STATE + 79) == 0, 0x88, 0x28, 0x80, 0x20); }
/* 0x088BED50: the others, chosen when the choice is their kind */
static void choice_other(gaddr t) { choice_place(t, S8(SAVE_STATE + 79) == (int32_t)*B(t + P_KIND), 0x78, 0x78, 0x70, 0x70); }

static void choice_run(Cpu *c, gaddr t) {
    if (*B(t + P_KIND) == 0) CALL1(f_088BEC7C, t);
    else CALL1(f_088BED50, t);
    Double u = to_double(c, S16(t + P_U)), w = to_double(c, S16(t + P_W));
    *B(t + P_SHOWN) = 1;
    *H(t + P_U) = times(c, u, SUB_SCALE);
    *H(t + P_W) = times(c, w, SUB_SCALE);
}

/* ---- GAME OPTION (state 2; each row's handler gets (SYS, GAME)) ---- */
void f_0880AA74(Cpu *c);   /* fade.c: fade out */
void f_0880A6CC(Cpu *c);   /* text: queue (string, 1, x, y, colour) */
void f_089E6898(Cpu *c);   /* (music volume) */
void f_089E688C(Cpu *c);   /* (effects volume) */
#define TEXT_ROW      0xA           /* text colours: a row, the row under the cursor */
#define TEXT_CURSOR   0xB
#define GO_LABELS     0x089FF990u   /* the rows' names (12) */
#define GO_TIMES      0x08A379C0u   /* text by GAME + 47 (3, no limit, is a picture) */
#define GO_ROUNDS     0x08A379D0u   /* by GAME + 76 */
#define GO_SPEEDS     0x08A379DCu   /* by TIMER + 1 */
#define GO_GAUGES     0x08A37AE4u   /* by GAME + 119 */
#define GO_SELECTS    0x08A37AECu   /* by SYS + 516 */
#define GO_SIDES      0x08A37B34u   /* by SYS + 511 */
#define GO_VOLUMES    0x08A37AF4u   /* by GAME + 187 / + 188 */

/* A row's value by both players' pads (0x088B7D08 with player 1's pad, then player 2's) */
static int8_t pads_value(Cpu *c, gaddr at, int8_t v, int32_t max) {
    *B(at) = (uint8_t)CALL3(f_088B7D08, PADS, (uint32_t)(int32_t)v, (uint32_t)max);
    *B(at) = (uint8_t)CALL3(f_088B7D08, PADS + 0x2C, (uint32_t)(int32_t)S8(at), (uint32_t)max);
    return S8(at);
}
/* The plain rows: a GAME field 0 - max, copied to SYS (0x088B6318 DIFFICULTY 45 → 60, 0x088B6384 TIME
   47 → 61, 0x088B63F0 ROUNDS 76 → 62, 0x088B65B4 S.C. GAUGE 119 → 69) */
static void row_plain(Cpu *c, gaddr sys, gaddr game, uint32_t field, int32_t max, uint32_t to) {
    *B(sys + to) = (uint8_t)pads_value(c, game + field, S8(game + field), max);
}
/* DAMAGE (0x088B645C): 46 → SYS + 66, GAME + 116, SYS + 64 */
static void row_damage(Cpu *c, gaddr sys, gaddr game) {
    int8_t v = pads_value(c, game + 46, S8(game + 46), 3);
    *B(sys + 66) = (uint8_t)v; *B(game + 116) = (uint8_t)v; *B(sys + 64) = (uint8_t)v;
}
/* SPEED (0x088B64D0): one list (TIMER + 1, 0 - 9) for GAME + 118 (0 normal, 1 / 2 the TURBO kinds) and
   GAME + 48 (FREE's speed, list place - 2) */
static void row_speed(Cpu *c, gaddr sys, gaddr game) {
    int8_t v = pads_value(c, TIMER + 1, S8(TIMER + 1), 9);
    if (v == 0) { *B(game + 118) = 0; *B(game + 48) = 0; }
    else if (v == 1 || v == 2) { *B(game + 118) = (uint8_t)v; *B(game + 48) = 0; }
    else { *B(game + 118) = 0; *B(game + 48) = (uint8_t)(S8(TIMER + 1) - 2); }
    *B(sys + 67) = *B(game + 48);
    *B(sys + 68) = *B(game + 118);
}
/* MODE SELECT (0x088B6678, SYS + 516) and PLAYER SIDE (0x088B6620, SYS + 511, read unsigned) */
static void row_select(Cpu *c, gaddr sys) { pads_value(c, sys + 516, S8(sys + 516), 1); }
static void row_side(Cpu *c, gaddr sys) {
    *B(sys + 511) = (uint8_t)CALL3(f_088B7D08, PADS, *B(sys + 511), 1);
    *B(sys + 511) = (uint8_t)CALL3(f_088B7D08, PADS + 0x2C, *B(sys + 511), 1);
}
/* BGM / S.E. VOLUME (0x088B66D0 / 0x088B6744): GAME + 187 / + 188, 0 - 15, to SYS + 508 / + 509, heard
   at once */
static void row_volume(Cpu *c, gaddr sys, gaddr game, int music) {
    uint32_t field = music ? 187 : 188;
    int8_t v = pads_value(c, game + field, S8(game + field), 15);
    *B(sys + (music ? 508 : 509)) = (uint8_t)v;
    CALL1(music ? f_089E6898 : f_089E688C, (uint32_t)(int32_t)S8(game + field));
}
/* DEFAULT (0x088B67B8): on confirm, every row back to the game's defaults, into SYS too */
static void row_default(Cpu *c, gaddr sys, gaddr game) {
    if (!confirm_pressed()) return;
    sound(c, SOUND_OK);
    *B(game + 45) = 3; *B(game + 47) = 2; *B(game + 76) = 1; *B(game + 77) = 1; *B(game + 46) = 1;
    *B(game + 116) = 1; *B(game + 48) = 0; *B(game + 118) = 2; *B(game + 119) = 1;
    *B(sys + 516) = 0; *B(sys + 511) = 0;
    *B(game + 187) = 15; *B(game + 188) = 15;
    *B(TIMER + 1) = 2;
    static const uint16_t from[] = { 45, 47, 76, 77, 46, 116, 48, 118, 119, 123, 187, 188 };
    static const uint16_t to[]   = { 60, 61, 62, 63, 64, 66, 67, 68, 69, 71, 508, 509 };
    for (int k = 0; k < 12; k++) *B(sys + to[k]) = *B(game + from[k]);
    CALL1(f_089E6898, (uint32_t)(int32_t)S8(game + 187));
    CALL1(f_089E688C, (uint32_t)(int32_t)S8(game + 188));
}
/* EXIT (0x088B68D0): confirm closes the submenu (OPT + 2 = 1) */
static void row_exit(Cpu *c) {
    if (!confirm_pressed()) return;
    sound(c, SOUND_OK);
    *B(OPT + 2) = 1;
}
/* State 7 (0x088B62CC): leave OPTION MODE: fade out, the sound, clear, next state */
static void option_leave(Cpu *c) {
    CALL0(f_0880AA74);
    sound(c, SOUND_OK);
    CALL0(f_0880A39C);
    *B(OPT) = (uint8_t)(S8(OPT) + 1);
}

/* GAME OPTION's text (0x088B8894): the twelve names, the cursor's row (OPT + 7) brighter, then the
   values drawn as text (the stars, numbers and TIME's no-limit are pictures) */
static void go_text(Cpu *c) {
    static const uint16_t labels[12] = { 0x990, 0x99C, 0x9A4, 0x9AC, 0x9B4, 0x9BC, 0x9C8, 0x9D4, 0x9E0, 0x9EC, 0x8A4, 0x9F8 };
    static const uint8_t ys[12] = { 0x20, 0x2F, 0x3E, 0x4D, 0x5C, 0x6B, 0x7A, 0x8A, 0x99, 0xA8, 0xB7, 0xC6 };
    int8_t cur = S8(OPT + 7);
    for (int r = 0; r < 12; r++)
        CALL5(f_0880A6CC, 0x089FF000u + labels[r], 1, 0x30, ys[r], cur == r ? TEXT_CURSOR : TEXT_ROW);
    int8_t time = S8(GAME + 47);
    if (time != 3) CALL5(f_0880A6CC, *W(GO_TIMES + (uint32_t)(time * 4)), 1, 0xA0, 0x2F, TEXT_CURSOR);
    CALL5(f_0880A6CC, *W(GO_ROUNDS + (uint32_t)(S8(GAME + 76) * 4)), 1, 0xA0, 0x3E, TEXT_CURSOR);
    CALL5(f_0880A6CC, *W(GO_SPEEDS + (uint32_t)(S8(TIMER + 1) * 4)), 1, 0xA0, 0x5C, TEXT_CURSOR);
    CALL5(f_0880A6CC, *W(GO_GAUGES + (uint32_t)(S8(GAME + 119) * 4)), 1, 0xA0, 0x6B, TEXT_CURSOR);
    CALL5(f_0880A6CC, *W(GO_SELECTS + (uint32_t)(S8(SYS + 516) * 4)), 1, 0xA0, 0x7A, TEXT_CURSOR);
    CALL5(f_0880A6CC, *W(GO_SIDES + (uint32_t)*B(SYS + 511) * 4), 1, 0xA0, 0x8A, TEXT_CURSOR);
    CALL5(f_0880A6CC, *W(GO_VOLUMES + (uint32_t)(S8(GAME + 187) * 4)), 1, 0xA0, 0x99, TEXT_CURSOR);
    CALL5(f_0880A6CC, *W(GO_VOLUMES + (uint32_t)(S8(GAME + 188) * 4)), 1, 0xA0, 0xA8, TEXT_CURSOR);
}

/* ---- GAME OPTION's frame and the way back ---- */
void f_088051A0(Cpu *c);   /* (player side) */
void f_088B8188(Cpu *c);   /* below: remove the pictures */
void f_0880ABD4(Cpu *c); void f_08815644(Cpu *c);
void f_088325DC(Cpu *c);   /* (GAME, BATTLE): the next screen */
#define GO_ROWS       0x08A37AB4u   /* the twelve rows' handlers, called (SYS, GAME) */
#define GO_TITLE      0x089FF944u
#define BATTLE        0x092E1228u
#define PAD_UP        0x8
#define PAD_DOWN      0x4
#define PAD_CANCEL    0x100
#define SOUND_BACK    0x2F

static uint32_t pads_pressed(void) { return *W(PADS + 12) | *W(PADS + 56); }
static uint32_t pads_repeat(void)  { return *W(PADS + 4) | *W(PADS + 48); }

/* The cursor one row up or down through `rows`, wrapping; `wait` frames before a held key repeats */
static void cursor_step(Cpu *c, gaddr at, int dir, int8_t rows, uint8_t wait) {
    sound(c, SOUND_MOVE);
    int8_t v = (int8_t)(S8(at) + dir);
    *B(TIMER + 2) = wait;
    *B(at) = (uint8_t)v;
    if (dir < 0 && v < 0) *B(at) = (uint8_t)(rows - 1);
    if (dir > 0 && v >= rows) *B(at) = 0;
}
/* The same, held: counts TIMER + 2 down first */
static void cursor_held(Cpu *c, gaddr at, int dir, int8_t rows) {
    int8_t left = (int8_t)(*B(TIMER + 2) - 1);
    *B(TIMER + 2) = (uint8_t)left;
    if (left >= 0) return;
    cursor_step(c, at, dir, rows, 6);
}

/* GAME OPTION, each frame (0x088B82E4: SYS, GAME). OPT + 2: 0 the rows (after 5 frames), up / down
   move OPT + 7, cancel closes, else the row's handler; 1 closing: the player side's pads, back to the
   menu; anything else resets */
static void go_frame(Cpu *c, gaddr sys, gaddr game) {
    CALL5(f_0880A6CC, GO_TITLE, 2, 0x68, 5, TEXT_CURSOR);
    int8_t sub = S8(OPT + 2);
    if (sub == 0) {
        int8_t t = (int8_t)(S8(TIMER) + 1);
        *B(TIMER) = (uint8_t)t;
        if (t < 5) return;
        *B(TIMER) = 5;
        uint32_t pressed = pads_pressed();
        if (pressed & PAD_UP) cursor_step(c, OPT + 7, -1, 12, 0x14);
        else if (pressed & PAD_DOWN) cursor_step(c, OPT + 7, 1, 12, 0x14);
        else {
            uint32_t held = pads_repeat();
            if (held & PAD_UP) cursor_held(c, OPT + 7, -1, 12);
            else if (held & PAD_DOWN) cursor_held(c, OPT + 7, 1, 12);
            else if (pressed & PAD_CANCEL) { sound(c, SOUND_BACK); *B(OPT + 2) = (uint8_t)(S8(OPT + 2) + 1); }
            else {
                gaddr fn = *W(GO_ROWS + (uint32_t)(S8(OPT + 7) * 4));
                ARG(0) = sys; ARG(1) = game;
                rt_call_indirect(c, fn);
            }
        }
    } else if (sub == 1) {
        CALL1(f_088051A0, *B(sys + 511));
        *B(game + 53) = (uint8_t)(1u << (*B(sys + 511) & 31));
        uint32_t held = *W(PADS + 4) | *W(PADS + 48);
        if (*B(sys + 511) != 0) *W(PADS + 48) = held; else *W(PADS + 4) = held;
        *B(OPT + 2) = (uint8_t)(sub + 1);
        CALL0(f_088B8188);
        CALL0(f_0880A39C);
        *B(OPT + 6) = 0;
    } else {
        *B(OPT + 2) = 0;
        *B(OPT + 7) = 0;
    }
}

/* State 2 (0x088B74C4): once GAME + 93 is clear, OPTION MODE's 26 bytes cleared and on to the next
   screen */
static void option_done(Cpu *c) {
    if (S8(GAME + 93) != 0) return;
    CALL0(f_0880ABD4);
    for (uint32_t i = 0; i < 26; i++) *B(OPT + i) = 0;
    CALL0(f_08815644);
    CALL2(f_088325DC, GAME, BATTLE);
}

/* ---- BUTTON CONFIG (state 4): OPT + 3 the row (0 - 6 buttons, 7 COMMAND, 8 TYPE, 9 RAPID, 10 DEFAULT,
   11 EXIT), OPT + 8 the players who changed something since (bit by player); each player's settings at
   SYS + 20 x player: six buttons (u16) and more, + 16 COMMAND, + 17 TYPE, + 18 RAPID ---- */
void f_088B7EC0(Cpu *c);   /* the menu cursor (pad, cursor, last row): hooked by exsetting.c */
void f_088B6A58(Cpu *c); void f_088B6B7C(Cpu *c); void f_088B6CA0(Cpu *c); void f_088B6D10(Cpu *c);
void f_088B6EB4(Cpu *c); void f_088B6F84(Cpu *c);
void f_0880A7B0(Cpu *c); void f_0880A7F4(Cpu *c);   /* a button's picture (button, x, y) */
#define BC_TITLE      0x089FF854u
#define BC_DEFAULTS   0x08A37A24u   /* u16 [8]: the buttons' defaults */
#define BC_COMMANDS   0x08A37A5Cu   /* text by + 16 */
#define BC_TYPES      0x08A37A68u   /* by + 17 */
#define BC_RAPIDS     0x08A37A70u   /* by + 18 */
#define BC_ACTIONS    0x08A37B44u   /* text by a button's action (15 on; lower ones are pictures) */
#define BC_ROWS       12
#define BC_DEFAULT    10
#define BC_EXIT       11
#define PAD_SIZE      0x2Cu

/* BUTTON CONFIG, each frame (0x088B6924: SYS, -): any key clears the player's changed bit; OPT + 2:
   0 both players' input (after 5 frames), 1 closing, anything else resets */
static void button_config(Cpu *c, gaddr sys, uint32_t a1) {
    if (*W(PADS + 12) != 0 && (S8(OPT + 8) & 1)) *B(OPT + 8) = (uint8_t)(S8(OPT + 8) ^ 1);
    if (*W(PADS + 56) != 0 && (S8(OPT + 8) & 2)) *B(OPT + 8) = (uint8_t)(S8(OPT + 8) ^ 2);
    CALL5(f_0880A6CC, BC_TITLE, 2, 0x58, 5, TEXT_CURSOR);
    int8_t sub = S8(OPT + 2);
    if (sub == 0) {
        int8_t t = (int8_t)(S8(TIMER) + 1);
        *B(TIMER) = (uint8_t)t;
        if (t < 5) return;
        *B(TIMER) = 5;
        CALL2(f_088B6A58, sys, a1);
        CALL2(f_088B6B7C, sys, a1);
    } else if (sub == 1) {
        *B(OPT + 2) = 2;
        CALL0(f_088B8188);
        CALL0(f_0880A39C);
        *B(TIMER) = 0;
        *B(OPT + 12) = 0; *B(OPT + 11) = 0; *B(OPT + 6) = 0;
    } else {
        *B(OPT + 4) = 0; *B(OPT + 3) = 0; *B(OPT + 2) = 0;
    }
}

/* One player's input (0x088B6A58 player 1, 0x088B6B7C player 2): up / down the rows, left / right the
   row's value, confirm DEFAULT or EXIT, cancel closes */
static void button_config_player(Cpu *c, gaddr sys, uint32_t player) {
    gaddr pad = PADS + player * PAD_SIZE;
    uint32_t keys = *W(pad + 12) | *W(pad + 4);
    if (keys & 0xC) CALL2(f_088B6CA0, sys, player);
    else if (keys & 3) CALL3(f_088B6D10, sys, player, *B(OPT + 9 + player));
    uint32_t pressed = *W(pad + 12);
    if (pressed & PAD_CONFIRM) {
        int8_t row = S8(OPT + 3);
        if (row == BC_DEFAULT) { sound(c, SOUND_OK); CALL3(f_088B6F84, sys, player, 0); }
        else if (row == BC_EXIT) { sound(c, SOUND_OK); *B(OPT + 2) = (uint8_t)(S8(OPT + 2) + 1); }
    } else if (pressed & PAD_CANCEL) {
        sound(c, SOUND_BACK);
        *B(OPT + 2) = (uint8_t)(S8(OPT + 2) + 1);
    }
}

/* The row by the player's pad (0x088B6CA0) */
static void button_config_row(Cpu *c, uint32_t player) {
    *B(OPT + 3) = (uint8_t)CALL3(f_088B7EC0, PADS + (player & 0xFF ? PAD_SIZE : 0), (uint32_t)(int32_t)S8(OPT + 3), BC_ROWS - 1);
}

/* The row's value by the player's pad (0x088B6D10): a button's action, or COMMAND (0 - 2), TYPE, RAPID
   (0 - 1). The original hands a copy of the pad on its stack frame to the value functions. */
static void button_config_value(Cpu *c, gaddr sys, uint32_t player) {
    player &= 0xFF;
    gaddr copy = c->r[29] + 16;
    for (uint32_t k = 0; k < 11; k++) *W(copy + 4 * k) = *W(PADS + (player ? PAD_SIZE : 0) + 4 * k);
    int8_t row = S8(OPT + 3);
    gaddr base = sys + player * 20;
    if (row < 7) CALL4(f_088B6EB4, copy, sys, player, (uint32_t)(int32_t)row);
    else if (row == 7) *B(base + 16) = (uint8_t)CALL3(f_088B7D08, copy, (uint32_t)(int32_t)S8(base + 16), 2);
    else if (row == 8) *B(base + 17) = (uint8_t)CALL3(f_088B7D08, copy, (uint32_t)(int32_t)S8(base + 17), 1);
    else if (row == 9) *B(base + 18) = (uint8_t)CALL3(f_088B7D08, copy, (uint32_t)(int32_t)S8(base + 18), 1);
}

/* A button's action (0x088B6EB4: pad, SYS, player, button): 0 - 0x37, written only when it changes */
static void button_config_action(Cpu *c, gaddr pad, gaddr sys, uint32_t player, uint32_t button) {
    gaddr copy = c->r[29] + 60;
    for (uint32_t k = 0; k < 11; k++) *W(copy + 4 * k) = *W(pad + 4 * k);
    gaddr at = sys + (player & 0xFF) * 20 + (uint32_t)((int16_t)button * 2);
    int16_t old = S16(at);
    uint32_t v = CALL3(f_088B7D08, copy, (uint32_t)(int32_t)old, 0x37);
    if ((int16_t)v != old) *H(at) = (uint16_t)v;
}

/* DEFAULT (0x088B6F84: SYS, player, keep): the buttons back to the defaults, and unless `keep` the
   other settings too (and SYS + 72's bit); the player's changed bit set */
static void button_config_default(gaddr sys, uint32_t player, uint32_t keep) {
    player &= 0xFF;
    gaddr base = sys + player * 20;
    uint32_t bit = 1u << (player & 31);
    for (uint32_t k = 0; k < 8; k++) *H(base + 2 * k) = *H(BC_DEFAULTS + 2 * k);
    if ((keep & 0xFF) == 0) {
        *B(sys + 72) = (uint8_t)((uint32_t)(int32_t)S8(sys + 72) | bit);
        *B(base + 16) = 1; *B(base + 17) = 1; *B(base + 18) = 0;
    }
    *B(OPT + 8) = (uint8_t)((uint32_t)(int32_t)S8(OPT + 8) | bit);
}

/* BUTTON CONFIG's text (0x088B7578): the button pictures, the present player's COMMAND / TYPE / RAPID,
   the last five rows' names (the cursor's brighter), and the actions shown as text */
static void button_config_text(Cpu *c) {
    uint32_t cur = (uint32_t)(int32_t)S8(OPT + 3) & 0xFF;
    uint32_t player = (S8(GAME + 53) & 1) ? 0 : 1;
    CALL3(f_0880A7B0, 2, 0x68, 0x18);
    CALL3(f_0880A7B0, 1, 0x68, 0x28);
    CALL3(f_0880A7B0, 8, 0x6C, 0x38);
    CALL3(f_0880A7B0, 3, 0x68, 0x48);
    CALL3(f_0880A7B0, 0, 0x68, 0x58);
    CALL3(f_0880A7B0, 9, 0x6C, 0x68);
    CALL3(f_0880A7F4, 0, 0x68, 0x78);
    gaddr base = SYS + player * 20;
    CALL5(f_0880A6CC, *W(BC_COMMANDS + (uint32_t)(S8(base + 16) * 4)), 1, 0xB0, 0x88, TEXT_CURSOR);
    CALL5(f_0880A6CC, *W(BC_TYPES + (uint32_t)(S8(base + 17) * 4)), 1, 0xB0, 0x98, TEXT_CURSOR);
    CALL5(f_0880A6CC, *W(BC_RAPIDS + (uint32_t)(S8(base + 18) * 4)), 1, 0xB0, 0xA8, TEXT_CURSOR);
    static const uint16_t labels[5] = { 0x88C, 0x894, 0x89C, 0x8A4, 0x8AC };
    for (uint32_t r = 0; r < 5; r++)
        CALL5(f_0880A6CC, 0x089FF000u + labels[r], 1, 0x68, 0x88 + 0x10 * r, cur == 7 + r ? TEXT_CURSOR : TEXT_ROW);
    for (uint32_t i = 0; i < 7; i++) {
        uint32_t v = *H(base + 2 * i);
        if ((int32_t)v >= 15) CALL5(f_0880A6CC, *W(BC_ACTIONS + v * 4), 1, 0xB0, 16 * i + 0x18, TEXT_CURSOR);
    }
}

/* ---- more of the menu's pictures ---- */
#define BC_CURSOR_P1  0x08A37D40u   /* s16 [2] by player 1's BUTTON CONFIG row (OPT + 9): x, y */
#define BC_CURSOR_P2  0x08A37D48u   /* ... player 2's (OPT + 10) */
#define BC_BAR_P1     0x08A37D50u   /* by OPT + 3 */
#define BC_BAR_P2     0x08A37D80u   /* by OPT + 4 */
void f_088BABFC(Cpu *c); void f_088BAC18(Cpu *c);

/* Kind 4 (0x088BA3F0): GAME OPTION's bar, shown with submenu 1 */
static void kind4_start(gaddr t) {
    step_up(t);
    *B(t + P_SHOWN) = S8(OPT + 5) == 1 ? 1 : 0;
    *B(t + 55) = 6; *B(t + 56) = 0; *B(t + 1) = 0; *B(t + 3) = 0;
    *H(t + P_X) = 0x2E; *H(t + P_Y) = 0xD7;
    *B(t + P_ALPHA) = 0xFF;
    tints(t, 0, 0xFF, 0);
    *H(t + P_U) = (uint16_t)-2; *H(t + P_V) = 0;
    *H(t + P_W) = 0x128; *H(t + P_H) = 0x10;
    *H(t + P_PULSE) = 0xFF;
    *H(t + P_PULSE_T) = 0;
}

/* Kinds 5 - 8 (0x088BADEC): BUTTON CONFIG's cursors (5 / 6, one per player) and bars (7 / 8) */
static void kind5_start(gaddr t) {
    step_up(t);
    *B(t + P_SHOWN) = 1;
    *B(t + 55) = 6; *B(t + 56) = 0; *B(t + 1) = 0; *B(t + 3) = 0;
    *B(t + P_ALPHA) = 0xFF;
    *H(t + P_U) = 0; *H(t + P_V) = 0;
    *H(t + P_PULSE) = 0xFF;
    uint32_t k = *B(t + P_KIND);
    *H(t + P_PULSE_T) = 0;
    if (k == 5) { *H(t + P_X) = 0x1E; *H(t + P_Y) = 0xD0; tints(t, 0xFF, 0, 0); *H(t + P_W) = 0x38; }
    else if (k == 6) { *H(t + P_X) = 0xAC; *H(t + P_Y) = 0xD0; tints(t, 0, 0xFF, 0); *H(t + P_W) = 0x38; }
    else if (k == 7) { tints(t, 0, 0xFF, 0); *H(t + P_W) = 0xB0; }
    else if (k == 8) { tints(t, 0, 0xFF, 0xFF); *H(t + P_W) = 0x8A; }
    else return;
    *H(t + P_H) = 0x10;
}

/* ... each frame (0x088BA974): placed by the players' rows, the pulse, started again once the submenu
   has closed */
static void kind5_run(Cpu *c, gaddr t) {
    uint32_t k = *B(t + P_KIND);
    gaddr place = 0;
    if (k == 5) place = BC_CURSOR_P1 + *B(OPT + 9) * 4u;
    else if (k == 6) place = BC_CURSOR_P2 + *B(OPT + 10) * 4u;
    if (place) { *H(t + P_X) = *H(place); *H(t + P_Y) = *H(place + 2); }
    place = 0;
    if (k == 7) place = BC_BAR_P1 + (uint32_t)(S8(OPT + 3) * 4);
    else if (k == 8) place = BC_BAR_P2 + (uint32_t)(S8(OPT + 4) * 4);
    if (place) { *H(t + P_X) = *H(place); *H(t + P_Y) = *H(place + 2); }
    CALL1(f_088BAC18, t);
    if (S8(OPT + 6) == 0) CALL1(f_088BABFC, t);
}

/* ---- BUTTON CONFIG's pictures (object kind 0x93): + 3 the picture, + 4 the step (table 0x08A380EC) ---- */
void f_0882196C(Cpu *c);   /* (object, animation) */
#define PIC_STEPS     0x08A380ECu
#define PIC_KINDS     0x08A37DD0u   /* 8 bytes by picture: + 0 animation, + 2 x, + 4 y, + 6 layer */
#define PIC_ANIMS     0x08A38010u   /* animations by number */

static void picture_step(Cpu *c) {
    gaddr fn = *W(PIC_STEPS + *B(ARG(0) + 4) * 4u);
    ARG(1) = fn;
    rt_call_indirect(c, fn);
}

/* A picture starts (0x088BB104): placed from its entry; 0 - 35 their animation (some start hidden),
   36 - 42 the present player's button (an action under 15 has a picture, and hides the object), 43 on
   their animation */
static void picture_start(Cpu *c, gaddr o) {
    *B(o + 4) = (uint8_t)(*B(o + 4) + 1);
    *B(o + 1) = 1;
    *W(o + 148) = 7; *H(o + 86) = 0x18; *W(o + 164) = 1;
    *B(o + 13) = 0; *B(o + 12) = 0; *H(o + 38) = 0; *B(o + 14) = 0; *B(o + 11) = 0;
    *H(o + 24) = 7;
    uint32_t kind = *B(o + 3);
    gaddr e = PIC_KINDS + kind * 8;
    *B(o + 9) = *B(e + 6);
    *H(o + 18) = (uint16_t)S16(e + 2);
    *H(o + 22) = (uint16_t)S16(e + 4);
    static const uint64_t hidden = (1ull << 0) | (1ull << 9) | (1ull << 18) | (1ull << 23) | (1ull << 28) | (0x3Full << 30);
    if (kind < 36 && (hidden >> kind) & 1) *B(o + 1) = 0;
    if (kind >= 36 && kind < 43) {
        uint32_t player = (S8(GAME + 53) & 1) ? 0 : 1;
        int16_t action = S16(SYS + player * 20 + kind * 2 - 72);
        if (action < 15) {
            CALL2(f_0882196C, o, *W(PIC_ANIMS + (uint32_t)(action * 4)));
            *B(o + 1) = 0;
        }
    } else CALL2(f_0882196C, o, *W(PIC_ANIMS + *B(e) * 4u));
}

/* ---- the pause menu's BUTTON CONFIG (in a fight) ---- */
void f_088B9F50(Cpu *c); void f_088B9EA8(Cpu *c); void f_088B95E0(Cpu *c); void f_088B9B30(Cpu *c);
void f_088B8FC4(Cpu *c); void f_088B90E4(Cpu *c); void f_088B9208(Cpu *c);   /* players 1 - 3' input: hooked by exsetting.c */
void f_088B9790(Cpu *c);   /* its drawing: hooked by exsetting.c */
void f_08822B88(Cpu *c); void f_08848630(Cpu *c);
void f_088231F4(Cpu *c);   /* objects: remove (object) */
void f_08822EE4(Cpu *c);   /* objects: create (kind, type) */
#define PAUSE_MENU    0x08A37B40u   /* u32: the pause menu's state (+ 3 its step, + 10) */
#define PAUSE_STEPS   0x08A37C24u   /* the pause BUTTON CONFIG's steps by that + 3 */
#define PAUSE_PICTURES 0x08A37C40u  /* u32: ... */
#define PB            0x08B02E1Cu   /* + 0 sub-state, + 2 frames since open, + 3 the held key's repeat,
                                       + 4 the player shown, + 6 a frame counter (s16) */
#define PB_CFG        0x08B02E24u   /* + 1, + 2, + 3 who pressed a key (bit by player), + 4 whose
                                       settings, + 5 open */
#define OBJECTS_16    0x09513F70u   /* 16 objects, 0xC0 bytes: + 0 in use, + 2 kind */
#define EFFECTS       0x092E2B88u   /* 32, 0x94 bytes: + 90 in use, + 91 kind, + 92 type */

static void sound6(Cpu *c, uint32_t id) { CALL3(f_0887C4CC, 6, id, 0xC0); }

/* The pause's value / row by a pad copy (0x088B9B30 left / right, 0x088B9CEC up / down: pad, value,
   max): pressed moves it (and waits 20), held repeats every 6 (PB + 3), wrapping 0 - max */
static int32_t pause_value(Cpu *c, gaddr pad, int32_t v, int32_t max, uint32_t less, uint32_t more) {
    gaddr copy = c->r[29] + 60;
    for (uint32_t k = 0; k < 11; k++) *W(copy + 4 * k) = *W(pad + 4 * k);
    uint32_t pressed = *W(copy + 12), held = *W(copy + 4);
    int dir;
    if (pressed & less) dir = -1;
    else if (pressed & more) dir = 1;
    else {
        if (held & less) dir = -1;
        else if (held & more) dir = 1;
        else return v;
        int8_t left = (int8_t)(*B(PB + 3) - 1);
        *B(PB + 3) = (uint8_t)left;
        if (left >= 0) return v;
        sound6(c, SOUND_MOVE);
        v += dir;
        *B(PB + 3) = 6;
        goto wrap;
    }
    sound6(c, SOUND_MOVE);
    *B(PB + 3) = 0x14;
    v += dir;
wrap:
    if (dir < 0 && v < 0) v = max;
    if (dir > 0 && max < v) v = 0;
    return v;
}

/* A player's row value (0x088B93BC: SYS, player 0 - 2, rows by player): as BUTTON CONFIG's, through
   0x088B9B30 */
static void pause_config_value(Cpu *c, gaddr sys, uint32_t player, gaddr rows) {
    player &= 0xFF;
    if (player > 2) return;
    gaddr copy = c->r[29] + 16;
    for (uint32_t k = 0; k < 11; k++) *W(copy + 4 * k) = *W(PADS + player * PAD_SIZE + 4 * k);
    int8_t row = S8(rows + player);
    gaddr base = sys + player * 20;
    if (row < 7) CALL4(f_088B95E0, copy, sys, player, (uint32_t)(int32_t)row);
    else if (row == 7) *B(base + 16) = (uint8_t)CALL3(f_088B9B30, copy, (uint32_t)(int32_t)S8(base + 16), 2);
    else if (row == 8) *B(base + 17) = (uint8_t)CALL3(f_088B9B30, copy, (uint32_t)(int32_t)S8(base + 17), 1);
    else if (row == 9) *B(base + 18) = (uint8_t)CALL3(f_088B9B30, copy, (uint32_t)(int32_t)S8(base + 18), 1);
}

/* A button's action (0x088B95E0), as 0x088B6EB4 through 0x088B9B30 */
static void pause_config_action(Cpu *c, gaddr pad, gaddr sys, uint32_t player, uint32_t button) {
    gaddr copy = c->r[29] + 60;
    for (uint32_t k = 0; k < 11; k++) *W(copy + 4 * k) = *W(pad + 4 * k);
    gaddr at = sys + (player & 0xFF) * 20 + (uint32_t)((int16_t)button * 2);
    int16_t old = S16(at);
    uint32_t v = CALL3(f_088B9B30, copy, (uint32_t)(int32_t)old, 0x37);
    if ((int16_t)v != old) *H(at) = (uint16_t)v;
}

/* Remove the objects of a kind (0x088B9F50: kind); kind 1 also restarts the effects of kind 3, types
   2 / 3 */
static void remove_kind(Cpu *c, int16_t kind) {
    for (uint32_t i = 0; i < 16; i++) {
        gaddr o = OBJECTS_16 + i * OBJ_SIZE;
        if (*B(o) != 0 && *B(o + 2) == (uint32_t)(int32_t)kind) CALL1(f_088231F4, o);
    }
    if (kind != 1) return;
    for (uint32_t i = 0; i < 32; i++) {
        gaddr e = EFFECTS + i * 0x94;
        if (*B(e + 90) == 0 || *B(e + 91) != 3) continue;
        uint32_t type = *B(e + 92);
        if (type == 2 || type == 3) CALL1(f_088233BC, e);
    }
}

/* The shown player's pictures (0x088B9EA8): the old ones removed, the panel (3, 5) and, once UNLOCKS
   reaches 8, eight button pictures */
static void pause_config_pictures(Cpu *c) {
    CALL1(f_088B9F50, 0);
    gaddr o = CALL2(f_08823338, 3, 5);
    if (o) { *W(o + 124) = PB_CFG; *H(o + 102) = (uint16_t)(int16_t)S8(PB_CFG + 4); }
    for (uint32_t i = 0; i < 8; i++)
        if (S8(UNLOCKS) >= 8) {
            gaddr p = CALL2(f_08822EE4, 0, (i + (uint32_t)(S8(PB_CFG + 4) * 8)) & 0xFF);
            *W(p + 88) = PB_CFG;
        }
}

/* The pause BUTTON CONFIG, each frame (0x088BA028: SYS, PB): keys clear their player's bit; PB + 0:
   0 (after 5 frames) the shown player's pictures when it changes and that player's input, 1 closing,
   else back to the pause menu; then the drawing */
static void pause_config(Cpu *c, gaddr sys, gaddr st) {
    for (uint32_t pl = 0; pl < 3; pl++)
        if (*W(PADS + pl * PAD_SIZE + 12) != 0 && (S8(PB_CFG + 3) & (1 << pl)))
            *B(PB_CFG + 3) = (uint8_t)(S8(PB_CFG + 3) ^ (1 << pl));
    CALL5(f_0880A6CC, 0x089FFCFCu, 2, 0x54, 5, TEXT_CURSOR);
    int8_t sub = S8(st);
    if (sub == 0) {
        *B(PB_CFG + 5) = 1;
        int8_t t = (int8_t)(S8(st + 2) + 1);
        *B(st + 2) = (uint8_t)t;
        if (t < 5) return;
        *B(st + 2) = 5;
        if (S8(st + 4) != S8(PB_CFG + 4)) CALL0(f_088B9EA8);
        *B(st + 4) = *B(PB_CFG + 4);
        int8_t pl = S8(PB_CFG + 4);
        if (pl == 0) CALL3(f_088B8FC4, sys, GAME, st);
        else if (pl == 1) CALL3(f_088B90E4, sys, GAME, st);
        else if (pl == 2) CALL3(f_088B9208, sys, GAME, st);
    } else if (sub == 1) {
        *B(st) = 2;
        CALL0(f_0880A39C);
        *B(st + 2) = 0;
        *B(PB_CFG + 5) = 0;
    } else {
        gaddr menu = *W(PAUSE_MENU);
        *B(menu + 3) = (uint8_t)(*B(menu + 3) + 1);
        *B(PB_CFG + 2) = 0; *B(PB_CFG + 1) = 0; *B(PB_CFG) = 0;
        *B(st) = 0;
    }
    CALL2(f_088B9790, sys, st);
    *H(st + 6) = (uint16_t)(S16(st + 6) + 1);
}

/* The pause's BUTTON CONFIG step (0x088B8E80): the flags (quiet), then its step by the pause menu's */
static void pause_config_step(Cpu *c) {
    CALL1(f_088B81FC, 1);
    gaddr fn = *W(PAUSE_STEPS + *B(*W(PAUSE_MENU) + 3) * 4u);
    ARG(0) = SYS; ARG(1) = PB;
    rt_call_indirect(c, fn);
}

/* Leaving the pause's BUTTON CONFIG (0x088B9728): outside GAME + 114 = 2 back to the pause menu (its
   + 0 = 1, + 10 = 2), else its pictures removed and on */
static void pause_config_leave(Cpu *c) {
    if (S8(GAME + 114) != 2) {
        CALL0(f_08822B88);
        gaddr p = *W(PAUSE_PICTURES);
        *B(p) = 1; *B(p + 10) = 2;
        return;
    }
    CALL1(f_088B9F50, 0);
    CALL0(f_08848630);
}

/* ---- the functions the extensions wrap (exsetting.c, screensetting.c, widescreen.c) ---- */
void f_08815478(Cpu *c); void f_088D2B54(Cpu *c); void f_088215C4(Cpu *c);
void f_088B7538(Cpu *c); void f_088B700C(Cpu *c); void f_088B7064(Cpu *c);
void f_088B932C(Cpu *c);   /* the pause BUTTON CONFIG's row up / down (not reached) */
void f_088B93BC(Cpu *c);   /* ... left / right (above) */
void f_088B96B0(Cpu *c);   /* ... its DEFAULT (not reached) */
#define MENU_ITEMS    0x08A37A10u   /* each item's submenu (OPT_STATES + 3 on): GAME OPTION, BUTTON CONFIG,
                                       SCREEN SETTING, SAVE/LOAD, EXIT */
#define SL_ROWS_FN    0x08A37A34u   /* SAVE/LOAD's rows: SAVE, LOAD, DELETE, AUTO SAVE, EXIT */
#define MENU_TITLE    0x089FF848u
#define SS_TITLE      0x089FF8ECu
#define SS_SIZES      0x08A37A78u   /* text by SYS + 88 (SCREEN SIZE) */
#define SS_WALLPAPERS 0x08A37A80u   /* by SYS + 510 */
#define SL_TITLE      0x089FF938u
#define SL_AUTO       0x08A37AACu   /* ON / OFF by SYS + 79 (AUTO SAVE) */
#define PB_COMMANDS   0x08A37C44u
#define PB_TYPES      0x08A37C50u
#define PB_RAPIDS     0x08A37C58u
#define GO_BAR_Y      0x08A37D28u   /* s16 by GAME OPTION's row */
#define SS_BAR_Y      0x08A37DA8u
#define SL_BAR_Y      0x08A37DB0u

/* A row or value by a pad, repeated while held (0x088B7EC0 the menus' cursor, 0x088B9B30 / 0x088B9CEC
   the pause's): `less` / `more` keys move it by one and wrap 0 - max; pressed waits 20 frames, held
   repeats every 6 (`counter`). The original copies the pad onto its frame first. */
static int32_t repeat_value(Cpu *c, gaddr pad, int32_t v, int32_t max, uint32_t less, uint32_t more,
                            uint32_t channel, gaddr counter) {
    gaddr copy = c->r[29] + 60;
    for (uint32_t k = 0; k < 11; k++) *W(copy + 4 * k) = *W(pad + 4 * k);
    uint32_t pressed = *W(copy + 12), held = *W(copy + 4);
    int dir;
    if (pressed & less) dir = -1;
    else if (pressed & more) dir = 1;
    else {
        if (held & less) dir = -1;
        else if (held & more) dir = 1;
        else return v;
        int8_t left = (int8_t)(*B(counter) - 1);
        *B(counter) = (uint8_t)left;
        if (left >= 0) return v;
        CALL3(f_0887C4CC, channel, SOUND_MOVE, 0xC0);
        v += dir;
        *B(counter) = 6;
        goto wrap;
    }
    CALL3(f_0887C4CC, channel, SOUND_MOVE, 0xC0);
    *B(counter) = 0x14;
    v += dir;
wrap:
    if (dir < 0 && v < 0) v = max;
    if (dir > 0 && max < v) v = 0;
    return v;
}

/* The menu's objects (the five items and their frame): 0 if one couldn't be made */
static int menu_objects(Cpu *c) {
    static const uint8_t made[][2] = { { 6, 0x10 }, { 6, 0x11 }, { 6, 0x12 }, { 6, 0x13 }, { 6, 0x14 }, { 0xC, 0xD } };
    for (int k = 0; k < 6; k++)
        if (CALL2(f_08823338, made[k][0], made[k][1]) == 0) return 0;
    return 1;
}

/* State 0 (0x088B5FB8: SYS): OPTION MODE starts: its bytes and the timers cleared, SAVE / LOAD's place,
   the CONFIG pads' objects (5 or more pads), the menu's objects */
static void option_start(Cpu *c, gaddr sys) {
    CALL0(f_08815478);
    for (uint32_t i = 0; i < 26; i++) *B(OPT + i) = 0;
    for (uint32_t i = 0; i < 16; i++) *B(TIMER + i) = 0;
    *B(OPT) = (uint8_t)(S8(OPT) + 1);
    *B(TIMER + 2) = 6;
    CALL2(f_088B6108, sys, GAME);
    for (uint32_t i = 0; i < 5; i++)
        if (S8(CONFIG_PADS) >= 5) CALL2(f_08823338, 0xC, (i + 0xF) & 0xFF);
    if (menu_objects(c)) CALL0(f_088D2B54);
}

/* State 1 (0x088B6164: SYS): the menu, or the open submenu (OPT + 6) and its frame. On the menu the
   cursor moves by both pads (the return addresses are the original's: exsetting.c's wrapper on
   0x088B7EC0 tells the menu's calls by them), confirm opens the item, cancel leaves */
static void option_menu(Cpu *c, gaddr sys) {
    if (S8(OPT + 6) != 0) {
        *B(OPT + 5) = (uint8_t)(S8(OPT + 1) + 1);
        gaddr fn = *W(MENU_ITEMS + (uint32_t)(S8(OPT + 1) * 4));
        ARG(0) = sys; ARG(1) = GAME;
        rt_call_indirect(c, fn);
        CALL0(f_088B7538);
        return;
    }
    *B(OPT + 5) = 0;
    CALL5(f_0880A6CC, MENU_TITLE, 2, 0x68, 5, TEXT_CURSOR);
    c->r[31] = 0x088B61FCu;
    *B(OPT + 1) = (uint8_t)CALL3(f_088B7EC0, PADS, (uint32_t)(int32_t)S8(OPT + 1), 4);
    c->r[31] = 0x088B6210u;
    uint32_t v = CALL3(f_088B7EC0, PADS + PAD_SIZE, (uint32_t)(int32_t)S8(OPT + 1), 4);
    uint32_t pressed = pads_pressed();
    *B(OPT + 1) = (uint8_t)v;
    if (pressed & PAD_CONFIRM) {
        if (S8(OPT + 6) == 0) sound(c, SOUND_OK);
        CALL0(f_0880A39C);
        *B(OPT + 7) = 0;
        *B(OPT + 6) = 1;
        *B(TIMER + 2) = 0x14;
        CALL1(f_088B8078, (uint32_t)(int32_t)S8(OPT + 1) & 0xFFFF);
    } else if (pressed & PAD_CANCEL) {
        CALL0(f_0880AA74);
        sound(c, SOUND_BACK);
        CALL0(f_0880A39C);
        *B(OPT) = (uint8_t)(S8(OPT) + 1);
    }
}

/* SCREEN SIZE (0x088B700C: SYS): SYS + 88, 0 NORMAL / 1 WIDE, by both pads */
static void screen_size(Cpu *c, gaddr sys) {
    *H(sys + 88) = (uint16_t)CALL3(f_088B7D08, PADS, (uint32_t)(int32_t)S16(sys + 88), 1);
    *H(sys + 88) = (uint16_t)CALL3(f_088B7D08, PADS + PAD_SIZE, (uint32_t)(int32_t)S16(sys + 88), 1);
}

/* SAVE/LOAD, each frame (0x088B70F8: SYS, -): the row (OPT + 7) by both pads, its handler (0x08A37A34),
   then cancel, or confirm on EXIT, closes */
static void save_load(Cpu *c, gaddr sys, uint32_t a1) {
    c->r[31] = 0x088B7144u;
    *B(OPT + 7) = (uint8_t)CALL3(f_088B7EC0, PADS, (uint32_t)(int32_t)S8(OPT + 7), 4);
    c->r[31] = 0x088B7158u;
    *B(OPT + 7) = (uint8_t)CALL3(f_088B7EC0, PADS + PAD_SIZE, (uint32_t)(int32_t)S8(OPT + 7), 4);
    gaddr fn = *W(SL_ROWS_FN + (uint32_t)(S8(OPT + 7) * 4));
    ARG(0) = sys; ARG(1) = a1;
    rt_call_indirect(c, fn);
    if (pads_pressed() & PAD_CANCEL) {
        sound(c, SOUND_BACK);
        CALL0(f_0880A39C);
        *B(OPT + 7) = 0; *B(OPT + 6) = 0;
    }
    if ((pads_pressed() & PAD_CONFIRM) && S8(OPT + 7) == 4) {
        sound(c, SOUND_OK);
        CALL0(f_0880A39C);
        *B(OPT + 7) = 0; *B(OPT + 6) = 0;
    }
}

/* SCREEN SETTING's text (0x088B78DC): four rows (the cursor's brighter), SCREEN SIZE and WALLPAPER */
static void screen_text(Cpu *c) {
    uint32_t cur = (uint32_t)(int32_t)S8(OPT + 7) & 0xFF;
    CALL5(f_0880A6CC, SS_TITLE, 2, 0x50, 5, TEXT_CURSOR);
    static const uint16_t labels[4] = { 0x8FC, 0x908, 0x8A4, 0x8AC };
    for (uint32_t r = 0; r < 4; r++)
        CALL5(f_0880A6CC, 0x089FF000u + labels[r], 1, 0x6C, 0x40 + 0x18 * r, cur == r ? TEXT_CURSOR : TEXT_ROW);
    CALL5(f_0880A6CC, *W(SS_SIZES + (uint32_t)(S16(SYS + 88) * 4)), 1, 0xDC, 0x40, TEXT_CURSOR);
    CALL5(f_0880A6CC, *W(SS_WALLPAPERS + *B(SYS + 510) * 4u), 1, 0xDC, 0x58, TEXT_CURSOR);
}

/* SAVE/LOAD's text (0x088B7AE8): five rows, the title, AUTO SAVE's ON / OFF */
static void save_load_text(Cpu *c) {
    uint32_t cur = (uint32_t)(int32_t)S8(OPT + 7) & 0xFF;
    static const uint16_t labels[5] = { 0x914, 0x91C, 0x924, 0x92C, 0x8AC };
    for (uint32_t r = 0; r < 5; r++)
        CALL5(f_0880A6CC, 0x089FF000u + labels[r], 1, 0x80, 0x38 + 0x18 * r, cur == r ? TEXT_CURSOR : TEXT_ROW);
    CALL5(f_0880A6CC, SL_TITLE, 2, 0x78, 5, TEXT_CURSOR);
    CALL5(f_0880A6CC, *W(SL_AUTO + (uint32_t)(S8(SYS + 79) * 4)), 1, 0xE0, 0x80, TEXT_CURSOR);
}

/* SCREEN SETTING, each frame (0x088B85BC: SYS, GAME): as GAME OPTION's frame, with four rows: SCREEN
   SIZE, WALLPAPER, DEFAULT (SYS + 84 / + 86 0, WALLPAPER 0, WIDE), EXIT */
static void screen_frame(Cpu *c, gaddr sys, gaddr game) {
    int8_t sub = S8(OPT + 2);
    if (sub == 0) {
        int8_t t = (int8_t)(S8(TIMER) + 1);
        *B(TIMER) = (uint8_t)t;
        if (t < 5) return;
        *B(TIMER) = 5;
        uint32_t pressed = pads_pressed();
        if (pressed & PAD_UP) cursor_step(c, OPT + 7, -1, 4, 0x14);
        else if (pressed & PAD_DOWN) cursor_step(c, OPT + 7, 1, 4, 0x14);
        else {
            uint32_t held = pads_repeat();
            if (held & PAD_UP) cursor_held(c, OPT + 7, -1, 4);
            else if (held & PAD_DOWN) cursor_held(c, OPT + 7, 1, 4);
            else if (pressed & PAD_CANCEL) { sound(c, SOUND_BACK); *B(OPT + 2) = (uint8_t)(S8(OPT + 2) + 1); }
            else {
                int8_t row = S8(OPT + 7);
                if (row == 0) CALL2(f_088B700C, sys, game);
                else if (row == 1) CALL2(f_088B7064, sys, game);
                else if (row == 2) {
                    if (pressed & PAD_CONFIRM) {
                        sound(c, SOUND_OK);
                        *H(sys + 86) = 0; *H(sys + 84) = 0; *B(sys + 510) = 0; *H(sys + 88) = 1;
                    }
                } else if (row == 3) {
                    if (pressed & PAD_CONFIRM) { sound(c, SOUND_OK); *B(OPT + 2) = (uint8_t)(S8(OPT + 2) + 1); }
                }
            }
        }
    } else if (sub == 1) {
        *B(OPT + 2) = 2;
        CALL0(f_088B8188);
        CALL0(f_0880A39C);
        *B(OPT + 6) = 0;
    } else {
        *B(OPT + 2) = 0;
        *B(OPT + 7) = 0;
    }
}

/* The pause's BUTTON CONFIG opens (0x088B8ED0: -, PB): its bytes cleared, the bar (3, 6), whose
   settings by who paused (GAME + 89's bits; the first only if the bar was made), the pictures */
static void pause_config_open(Cpu *c, gaddr st) {
    *B(0x0950FF40u + 10) = 3;
    gaddr menu = *W(PAUSE_MENU);
    *B(menu + 3) = (uint8_t)(*B(menu + 3) + 1);
    for (uint32_t i = 0; i < 8; i++) *B(PB + i) = 0;
    for (uint32_t i = 0; i < 6; i++) *B(PB_CFG + i) = 0;
    gaddr bar = CALL2(f_08823338, 3, 6);
    int8_t who = S8(GAME + 89);
    if (bar && (who & 1)) *B(PB_CFG + 4) = 0;
    if (who & 2) *B(PB_CFG + 4) = 1;
    if (who & 4) *B(PB_CFG + 4) = 2;
    *B(st + 4) = *B(PB_CFG + 4);
    CALL0(f_088B9EA8);
}

/* A player's input in the pause's BUTTON CONFIG (0x088B8FC4 / 90E4 / 9208: SYS, GAME, PB) */
static void pause_config_input(Cpu *c, gaddr sys, gaddr st, uint32_t player) {
    gaddr pad = PADS + player * PAD_SIZE;
    uint32_t keys = *W(pad + 12) | *W(pad + 4);
    if (keys & 0xC) CALL3(f_088B932C, sys, player, PB_CFG);
    else if (keys & 3) CALL3(f_088B93BC, sys, player, PB_CFG);
    uint32_t pressed = *W(pad + 12);
    if (pressed & 0x80) {
        int8_t row = S8(PB_CFG + player);
        if (row == BC_DEFAULT) { sound6(c, SOUND_OK); CALL2(f_088B96B0, sys, player); }
        else if (row == BC_EXIT) { sound6(c, SOUND_OK); CALL0(f_0880A39C); *B(st) = (uint8_t)(S8(st) + 1); }
    } else if (pressed & PAD_CANCEL) {
        sound6(c, SOUND_BACK);
        *B(st) = (uint8_t)(S8(st) + 1);
    }
}

/* The pause's BUTTON CONFIG drawing (0x088B9790: SYS): as BUTTON CONFIG's text, for the player whose
   settings they are (the cursor is the first player's row for player 1, the second's for the others) */
static void pause_config_text(Cpu *c, gaddr sys) {
    uint32_t cur = (uint32_t)(int32_t)(S8(PB_CFG + 4) == 0 ? S8(PB_CFG) : S8(PB_CFG + 1)) & 0xFF;
    CALL3(f_0880A7B0, 8, 0x6C, 0x38);
    CALL3(f_0880A7B0, 9, 0x6C, 0x68);
    CALL3(f_0880A7B0, 2, 0x68, 0x18);
    CALL3(f_0880A7B0, 1, 0x68, 0x28);
    CALL3(f_0880A7B0, 3, 0x68, 0x48);
    CALL3(f_0880A7B0, 0, 0x68, 0x58);
    CALL3(f_0880A7F4, 0, 0x68, 0x78);
    CALL5(f_0880A6CC, *W(PB_COMMANDS + (uint32_t)(S8(sys + (uint32_t)(S8(PB_CFG + 4) * 20) + 16) * 4)), 1, 0xB0, 0x88, TEXT_CURSOR);
    CALL5(f_0880A6CC, *W(PB_TYPES + (uint32_t)(S8(sys + (uint32_t)(S8(PB_CFG + 4) * 20) + 17) * 4)), 1, 0xB0, 0x98, TEXT_CURSOR);
    CALL5(f_0880A6CC, *W(PB_RAPIDS + (uint32_t)(S8(sys + (uint32_t)(S8(PB_CFG + 4) * 20) + 18) * 4)), 1, 0xB0, 0xA8, TEXT_CURSOR);
    static const uint16_t labels[5] = { 0xCD4, 0xCDC, 0xCE4, 0xCEC, 0xCF4 };
    for (uint32_t r = 0; r < 5; r++)
        CALL5(f_0880A6CC, 0x089FF000u + labels[r], 1, 0x68, 0x88 + 0x10 * r, cur == 7 + r ? TEXT_CURSOR : TEXT_ROW);
    gaddr base = sys + (uint32_t)(S8(PB_CFG + 4) * 20);
    for (uint32_t i = 0; i < 7; i++) {
        uint32_t v = *H(base + 2 * i);
        if ((int32_t)v >= 15) CALL5(f_0880A6CC, *W(BC_ACTIONS + v * 4), 1, 0xB0, 16 * i + 0x18, TEXT_CURSOR);
    }
}

/* The menu's items, each frame (0x088BA82C, kinds 15 - 19): the cursor's bright and bigger; shown on
   the menu */
static void item_run(gaddr t) {
    int32_t item = (int32_t)*B(t + P_KIND) - 15;
    uint8_t v;
    if (S8(OPT + 1) == item) {
        *B(t + 56) = 0;
        *B(t + P_ALPHA) = 0xFF;
        *H(t + P_U) = (uint16_t)-4; *H(t + P_V) = (uint16_t)-4;
        *H(t + P_W) = 0xC8; *H(t + P_H) = 0x48;
        v = 0xFF;
    } else {
        *B(t + 56) = 1;
        *B(t + P_ALPHA) = 0x80;
        *H(t + P_U) = 0; *H(t + P_V) = 0;
        *H(t + P_W) = 0xC0; *H(t + P_H) = 0x40;
        v = 0x80;
    }
    tints(t, v, v, v);
    *B(t + P_SHOWN) = S8(OPT + 5) == 0 ? 1 : 0;
}

/* GAME OPTION's bar, each frame (0x088BA8F4, kind 4): the pulse, on the cursor's row, shown with
   submenu 1, started again once it closes */
static void kind4_run(Cpu *c, gaddr t) {
    CALL1(f_088BAC18, t);
    *H(t + P_Y) = *H(GO_BAR_Y + (uint32_t)(S8(OPT + 7) * 2));
    *B(t + P_SHOWN) = S8(OPT + 5) == 1 ? 1 : 0;
    if (S8(OPT + 6) == 0) CALL1(f_088BABFC, t);
}

/* SCREEN SETTING's bar (0x088BAA90, kinds 9 / 10) and SAVE/LOAD's (0x088BAB44, kind 20): the bar (10 /
   20) on the row, the pulse while OPT + 11 is clear; shown with submenu 3 / 4 */
static void bar_run(Cpu *c, gaddr t, uint32_t bar_kind, gaddr ys, int8_t submenu) {
    if (*B(t + P_KIND) == bar_kind) {
        *H(t + P_Y) = *H(ys + (uint32_t)(S8(OPT + 7) * 2));
        if (S8(OPT + 11) == 0) { *H(t + P_H) = 0x12; CALL1(f_088BAC18, t); }
    }
    *B(t + P_SHOWN) = S8(OPT + 5) == submenu ? 1 : 0;
    if (S8(OPT + 6) == 0) CALL1(f_088BABFC, t);
}

/* BUTTON CONFIG's pictures, each frame (0x088BB268): which show: 1 - 8 DIFFICULTY's stars, 19 - 22
   DAMAGE's, 29 TIME's no-limit, 36 - 42 the buttons' (an action with a picture; its animation set
   again on the cursor's row or while a player's bit is up); then drawn */
static void picture_run(Cpu *c, gaddr o) {
    int32_t kind = *B(o + 3);
    uint8_t shown;
    if (kind >= 36 && kind < 43) {
        uint32_t player = (S8(GAME + 53) & 1) ? 0 : 1;
        int16_t action = S16(SYS + player * 20 + (uint32_t)kind * 2 - 72);
        if (action >= 15) shown = 0;
        else {
            if (kind - 36 == S8(OPT + 3) || (S8(OPT + 8) & 7))
                CALL2(f_0882196C, o, *W(PIC_ANIMS + (uint32_t)(action * 4)));
            shown = 1;
        }
    } else if (kind > 0 && kind < 9) shown = (S8(GAME + 45) + 1 < kind) ? 0 : 1;
    else if (kind >= 19 && kind < 23) shown = (S8(GAME + 46) + 0x13 < kind) ? 0 : 1;
    else if (kind == 29) shown = S8(GAME + 47) == 3 ? 1 : 0;
    else if (kind == 28 || kind == 30 || kind == 0 || kind == 9 || kind == 18 || kind == 23) shown = 0;
    else shown = 1;
    *B(o + 1) = shown;
    if (*B(o + 1)) CALL1(f_088215C4, o);
}

#define FRAME(size, call) do { c->r[29] -= (size); call; c->r[29] += (size); } while (0)
SFA_FUNC(088B5F48, game_option_task)            { FRAME(0x20, option_task(c)); }
SFA_FUNC(088B6108, game_option_save_place)      { save_place(ARG(1)); }
SFA_FUNC(088B7064, game_option_sound_value)     { FRAME(0x20, sound_value(c, ARG(0))); }
SFA_FUNC(088B70C0, game_option_screen_apply)    { FRAME(0x20, apply_screen(c)); }
SFA_FUNC(088B7270, game_option_submenu_close)   { FRAME(0x20, submenu_close(c)); }
SFA_FUNC(088B7364, game_option_confirm_save)    { FRAME(0x20, submenu_confirm_save(c)); }
SFA_FUNC(088B73B8, game_option_confirm_apply)   { FRAME(0x20, submenu_confirm_apply(c, ARG(0), ARG(1))); }
SFA_FUNC(088B745C, game_option_stick_check)     { FRAME(0x20, stick_check(c)); }
SFA_FUNC(088B7538, game_option_submenu_frame)   { FRAME(0x10, submenu_frame(c)); }
SFA_FUNC(088B7D08, game_option_value_by_pad)    { int32_t v; FRAME(0x80, v = value_by_pad(c, ARG(0), (int32_t)ARG(1), (int32_t)ARG(2))); RETURN((uint32_t)v); }
SFA_FUNC(088B8078, game_option_item_objects)    { FRAME(0x20, item_objects(c, ARG(0))); }
SFA_FUNC(088B8188, game_option_remove_pictures) { FRAME(0x20, remove_pictures(c)); }
SFA_FUNC(088B81FC, game_option_flags)           { FRAME(0x20, option_flags(c, (int8_t)ARG(0))); }
SFA_FUNC(088B8DFC, game_option_to_game)         { options_to_game(); }
SFA_FUNC(088BA238, game_option_menu_step)       { FRAME(0x20, run_step(c, MENU_STEPS)); }
SFA_FUNC(088BA26C, game_option_menu_start)      { FRAME(0x20, menu_picture_start(c, ARG(0))); }
SFA_FUNC(088BA4A8, game_option_band_start)      { band_start(ARG(0)); }
SFA_FUNC(088BA5F8, game_option_kind20_start)    { kind20_start(ARG(0)); }
SFA_FUNC(088BA6CC, game_option_menu_run)        { FRAME(0x20, menu_picture_run(c, ARG(0))); }
SFA_FUNC(088BABFC, game_option_restart)         { FRAME(0x20, (c->r[31] = 0x088BAC0C, f_088233BC(c))); }
SFA_FUNC(088BAC18, game_option_pulse)           { pulse(ARG(0)); }
SFA_FUNC(088BAC84, game_option_item_start)      { item_start(ARG(0)); }
SFA_FUNC(088BAF94, game_option_kind9_start)     { kind9_start(ARG(0)); }
SFA_FUNC_WRAPPED(088BE7DC, game_option_sub_step, translations_survival_square) { FRAME(0x20, run_step(c, SUB_STEPS)); }
SFA_FUNC(088BE810, game_option_sub_start)       { FRAME(0x40, sub_picture_start(c, ARG(0))); }
SFA_FUNC(088BE970, game_option_sub_title)       { FRAME(0x20, sub_title(c, ARG(0))); }
SFA_FUNC(088BEA0C, game_option_sub_line)        { FRAME(0x20, sub_line(c, ARG(0))); }
SFA_FUNC(088BEAD8, game_option_set_frame)       { set_frame(ARG(0), ARG(1)); }
SFA_FUNC(088BEB1C, game_option_sub_shown)       { sub_shown(ARG(0)); }
SFA_FUNC(088BEB74, game_option_choice_run)      { FRAME(0x30, choice_run(c, ARG(0))); }
SFA_FUNC(088BEC7C, game_option_choice_first)    { choice_first(ARG(0)); }
SFA_FUNC(088BED50, game_option_choice_other)    { choice_other(ARG(0)); }
SFA_FUNC(088B62CC, game_option_leave)           { FRAME(0x20, option_leave(c)); }
SFA_FUNC(088B6318, game_option_row_difficulty)  { FRAME(0x20, row_plain(c, ARG(0), ARG(1), 45, 7, 60)); }
SFA_FUNC(088B6384, game_option_row_time)        { FRAME(0x20, row_plain(c, ARG(0), ARG(1), 47, 3, 61)); }
SFA_FUNC(088B63F0, game_option_row_rounds)      { FRAME(0x20, row_plain(c, ARG(0), ARG(1), 76, 2, 62)); }
SFA_FUNC(088B645C, game_option_row_damage)      { FRAME(0x20, row_damage(c, ARG(0), ARG(1))); }
SFA_FUNC(088B64D0, game_option_row_speed)       { FRAME(0x30, row_speed(c, ARG(0), ARG(1))); }
SFA_FUNC(088B65B4, game_option_row_gauge)       { FRAME(0x20, row_plain(c, ARG(0), ARG(1), 119, 1, 69)); }
SFA_FUNC(088B6620, game_option_row_side)        { FRAME(0x20, row_side(c, ARG(0))); }
SFA_FUNC(088B6678, game_option_row_select)      { FRAME(0x20, row_select(c, ARG(0))); }
SFA_FUNC(088B66D0, game_option_row_music)       { FRAME(0x20, row_volume(c, ARG(0), ARG(1), 1)); }
SFA_FUNC(088B6744, game_option_row_effects)     { FRAME(0x20, row_volume(c, ARG(0), ARG(1), 0)); }
SFA_FUNC_WRAPPED(088B67B8, game_option_row_default, exsetting_game_option_default) { FRAME(0x20, row_default(c, ARG(0), ARG(1))); }
SFA_FUNC(088B68D0, game_option_row_exit)        { FRAME(0x20, row_exit(c)); }
/* gameoption.c: drawn through the menus' one layout (menulist.c), on this very grid, on two pages */
SFA_FUNC_WRAPPED(088B8894, game_option_text, gameoption_text) { FRAME(0x60, go_text(c)); }
SFA_FUNC(088B74C4, game_option_done)            { FRAME(0x20, option_done(c)); }
SFA_FUNC(088B81F4, game_option_nothing)         { }
SFA_FUNC_WRAPPED(088B82E4, game_option_frame, gameoption_frame) { FRAME(0x40, go_frame(c, ARG(0), ARG(1))); }   /* gameoption.c: two pages */
SFA_FUNC(088B6924, game_option_buttons)         { FRAME(0x30, button_config(c, ARG(0), ARG(1))); }
SFA_FUNC(088B6A58, game_option_buttons_p1)      { FRAME(0x20, button_config_player(c, ARG(0), 0)); }
SFA_FUNC(088B6B7C, game_option_buttons_p2)      { FRAME(0x20, button_config_player(c, ARG(0), 1)); }
SFA_FUNC(088B6CA0, game_option_buttons_row)     { FRAME(0x20, button_config_row(c, ARG(1))); }
SFA_FUNC(088B6D10, game_option_buttons_value)   { FRAME(0x50, button_config_value(c, ARG(0), ARG(1))); }
SFA_FUNC(088B6EB4, game_option_buttons_action)  { FRAME(0x80, button_config_action(c, ARG(0), ARG(1), ARG(2), ARG(3))); }
SFA_FUNC(088B6F84, game_option_buttons_default) { button_config_default(ARG(0), ARG(1), ARG(2)); }
SFA_FUNC(088B7578, game_option_buttons_text)    { FRAME(0x50, button_config_text(c)); }
SFA_FUNC(088BA3F0, game_option_kind4_start)     { kind4_start(ARG(0)); }
SFA_FUNC(088BA974, game_option_kind5_run)       { FRAME(0x20, kind5_run(c, ARG(0))); }
SFA_FUNC(088BADEC, game_option_kind5_start)     { kind5_start(ARG(0)); }
SFA_FUNC(088BB0D0, game_option_picture_step)    { FRAME(0x20, picture_step(c)); }
SFA_FUNC(088BB104, game_option_picture_start)   { FRAME(0x20, picture_start(c, ARG(0))); }
SFA_FUNC(088B8E80, game_pause_config_step)      { FRAME(0x20, pause_config_step(c)); }
SFA_FUNC(088B93BC, game_pause_config_value)     { FRAME(0x50, pause_config_value(c, ARG(0), ARG(1), ARG(2))); }
SFA_FUNC(088B95E0, game_pause_config_action)    { FRAME(0x80, pause_config_action(c, ARG(0), ARG(1), ARG(2), ARG(3))); }
SFA_FUNC(088B9728, game_pause_config_leave)     { FRAME(0x20, pause_config_leave(c)); }
SFA_FUNC(088B9B30, game_pause_value_lr)         { int32_t v; FRAME(0x80, v = pause_value(c, ARG(0), (int32_t)ARG(1), (int16_t)ARG(2), 2, 1)); RETURN((uint32_t)v); }
SFA_FUNC(088B9CEC, game_pause_value_ud)         { int32_t v; FRAME(0x80, v = pause_value(c, ARG(0), (int32_t)ARG(1), (int8_t)ARG(2), 8, 4)); RETURN((uint32_t)v); }
SFA_FUNC(088B9EA8, game_pause_config_pictures)  { FRAME(0x20, pause_config_pictures(c)); }
SFA_FUNC(088B9F50, game_option_remove_kind)     { FRAME(0x30, remove_kind(c, (int16_t)ARG(0))); }
SFA_FUNC(088BA028, game_pause_config)           { FRAME(0x40, pause_config(c, ARG(0), ARG(1))); }

/* Wrapped by the extensions: see exsetting.c, screensetting.c and widescreen.c */
SFA_FUNC_WRAPPED(088B5FB8, game_option_start, exsetting_option_start)        { FRAME(0x20, option_start(c, ARG(0))); }
SFA_FUNC_WRAPPED(088B6164, game_option_menu, exsetting_option_menu)          { FRAME(0x30, option_menu(c, ARG(0))); }
SFA_FUNC_WRAPPED(088B700C, game_option_screen_size, widescreen_screen_size)  { FRAME(0x20, screen_size(c, ARG(0))); }
SFA_FUNC_WRAPPED(088B70F8, game_option_save_load, exsetting_save_load)       { FRAME(0x30, save_load(c, ARG(0), ARG(1))); }
SFA_FUNC_WRAPPED(088B78DC, game_option_screen_text, screensetting_text)      { FRAME(0x50, screen_text(c)); }
SFA_FUNC_WRAPPED(088B7AE8, game_option_save_load_text, exsetting_save_load_text) { FRAME(0x50, save_load_text(c)); }
SFA_FUNC_WRAPPED(088B7EC0, game_option_cursor, exsetting_menu_cursor)        { int32_t v; FRAME(0x80, v = repeat_value(c, ARG(0), (int32_t)ARG(1), (int8_t)ARG(2), PAD_UP, PAD_DOWN, 0, TIMER + 2)); RETURN((uint32_t)v); }
SFA_FUNC_WRAPPED(088B85BC, game_option_screen, screensetting_frame)          { FRAME(0x20, screen_frame(c, ARG(0), ARG(1))); }
SFA_FUNC_WRAPPED(088B8ED0, game_pause_config_open, exsetting_pause_open)     { FRAME(0x20, pause_config_open(c, ARG(1))); }
SFA_FUNC_WRAPPED(088B8FC4, game_pause_config_p1, exsetting_pause_input_1)    { FRAME(0x20, pause_config_input(c, ARG(0), ARG(2), 0)); }
SFA_FUNC_WRAPPED(088B90E4, game_pause_config_p2, exsetting_pause_input_2)    { FRAME(0x20, pause_config_input(c, ARG(0), ARG(2), 1)); }
SFA_FUNC_WRAPPED(088B9208, game_pause_config_p3, exsetting_pause_input_3)    { FRAME(0x20, pause_config_input(c, ARG(0), ARG(2), 2)); }
SFA_FUNC_WRAPPED(088B9790, game_pause_config_text, exsetting_pause_text)     { FRAME(0x50, pause_config_text(c, ARG(0))); }
SFA_FUNC_WRAPPED(088BA82C, game_option_item_run, exsetting_option_button)    { item_run(ARG(0)); }
SFA_FUNC_WRAPPED(088BA8F4, game_option_kind4_run, exsetting_green_bar)       { FRAME(0x20, kind4_run(c, ARG(0))); }
SFA_FUNC_WRAPPED(088BAA90, game_option_kind9_run, screensetting_bar)         { FRAME(0x20, bar_run(c, ARG(0), 10, SS_BAR_Y, 3)); }
SFA_FUNC_WRAPPED(088BAB44, game_option_kind20_run, exsetting_save_load_bar)  { FRAME(0x20, bar_run(c, ARG(0), 20, SL_BAR_Y, 4)); }
SFA_FUNC_WRAPPED(088BB268, game_option_picture_run, exsetting_attack_picture) { FRAME(0x20, picture_run(c, ARG(0))); }

/* ---- an options page that steps two values --------------------------------------------------------- */


void f_088CD120(Cpu *c);   /* (pad, value, top): the value stepped by left / right */
void f_0887C4CC(Cpu *c);   /* (0, n, 0xC0): a sound */
void f_0880A39C(Cpu *c);
void f_0880AA74(Cpu *c);   /* (0x100) */
void rt_call_indirect(Cpu *c, uint32_t addr);

#define PAGE_STEPS     0x08A3C684u   /* by GAME + 6 */
#define REPEAT_DELAY   0x08B02E76u   /* u8 */

/* (arg): once GAME + 4 is set, the page's step by GAME + 6 (with the argument); else both players' pads
   step GAME + 6 through 0 - 4; back (0x8080) leaves (sound 0x39, 0x0880A39C, GAME + 4 set, a repeat
   delay of 20), confirm (0x100) 0x0880AA74, sound 0x2F, 0x0880A39C and GAME + 2 counted. */
SFA_FUNC(088CC798, options_page_two) {
    uint32_t arg = ARG(0);
    if (*H(GAME + 4) != 0) {
        uint32_t step = *W(PAGE_STEPS + ((uint32_t)*H(GAME + 6) << 2));
        ARG(0) = arg; ARG(2) = step;
        rt_call_indirect(c, step);
        return;
    }
    *H(GAME + 6) = (uint16_t)CALL3(f_088CD120, pad_at(0), *H(GAME + 6), 4);
    *H(GAME + 6) = (uint16_t)CALL3(f_088CD120, pad_at(1), *H(GAME + 6), 4);
    uint32_t keys = *W(pad_at(0) + 12) | *W(pad_at(1) + 12);
    if (keys & 0x8080) {
        CALL3(f_0887C4CC, 0, 0x39, 0xC0);
        f_0880A39C(c);
        *H(GAME + 4) = 1;
        *B(REPEAT_DELAY) = 0x14;
    } else if (keys & 0x100) {
        CALL1(f_0880AA74, 0x100);
        CALL3(f_0887C4CC, 0, 0x2F, 0xC0);
        f_0880A39C(c);
        *H(GAME + 2) = (uint16_t)(*H(GAME + 2) + 1);
    }
}

/* ---- a value stepped by left / right with a repeat --------------------------------------------- */

void f_0887C4CC(Cpu *c);   /* (0, n, volume): a sound */

#define VALUE_REPEAT   (0x08B02E70u + 6)   /* s8: frames until a held direction steps again */
#define PAD_HELD_BITS  4             /* the pad's held word */
#define PAD_NEW_BITS   12            /* the pad's newly pressed word */

static void cursor_sound(Cpu *c) { ARG(0) = 0; ARG(1) = 0x38; ARG(2) = 0xC0; f_0887C4CC(c); }

/* (pad, value, top): a press of left / right steps the value down / up, wrapping between 0 and top,
   with the cursor's sound and a repeat wait of 20; held, it steps every 6 frames once that wait runs
   out. Gives the value. */
SFA_FUNC(088CD120, menu_value_repeat) {
    gaddr pad = ARG(0);
    int32_t value = (int32_t)ARG(1), top = (int8_t)(ARG(2) & 0xFF);
    frame_alloc(c, 0x80);   /* the PSP code keeps a copy of the pad here */
    for (int k = 0; k < 11; k++) *W(frame_at(c, 60) + 4 * k) = *W(pad + 4 * k);
    uint32_t pressed = *W(frame_at(c, 60) + PAD_NEW_BITS), held = *W(frame_at(c, 60) + PAD_HELD_BITS);
    int step = 0;
    if (pressed & 2) { step = -1; *B(VALUE_REPEAT) = 0x14; }
    else if (pressed & 1) { step = 1; *B(VALUE_REPEAT) = 0x14; }
    else if (held & 3) {
        int8_t left = (int8_t)(S8(VALUE_REPEAT) - 1);
        *B(VALUE_REPEAT) = (uint8_t)left;
        if (left < 0) { step = (held & 2) ? -1 : 1; *B(VALUE_REPEAT) = 6; }
    }
    if (step != 0) {
        cursor_sound(c);
        value += step;
        if (value < 0) value = top;
        if (top < value) value = 0;
    }
    frame_free(c, 0x80);
    RETURN((uint32_t)value);
}


void f_0880A39C(Cpu *c);
void f_0880AA74(Cpu *c);
void f_0882324C(Cpu *c);

/* (obj): when either pad word at 0x08E75BAC / 0x08E75BD8 has 0x100, the object's byte at `at`
   becomes 2 (a1 left 2 either way). */
static void on_button_100(Cpu *c, uint32_t at) {
    ARG(2) = *W(0x08E75BA0u + 12);
    ARG(1) = (ARG(2) | *W(0x08E75BA0u + 56)) & 0x100u;
    int pressed = ARG(1) != 0;
    ARG(1) = 2;
    if (pressed) *B(ARG(0) + at) = 2;
}

/* (obj): its +84 from the byte pair at `pair`: the first when its +3 is 1; otherwise the second,
   and +18 = 0x138. Two copies. */
static void obj_84_by_3(Cpu *c, gaddr pair) {
    ARG(2) = *B(ARG(0) + 3);
    ARG(3) = 1;
    ARG(1) = pair;
    if (ARG(2) == 1) {
        ARG(1) = *B(pair + 1);
        *H(ARG(0) + 84) = (uint16_t)ARG(1);
        return;
    }
    ARG(1) = *B(pair + 2);
    ARG(2) = 0x138;
    *H(ARG(0) + 84) = (uint16_t)ARG(1);
    *H(ARG(0) + 18) = 0x138;
}

/* (a0, rec): the rec's +48 cleared when it is a0, then 0x0882324C (0x20 frame). */
SFA_FUNC(088BEF48, forget_48_then_2324c) {
    frame_ra_in(c);
    ARG(2) = *W(ARG(1) + 48);
    if (ARG(2) == ARG(0)) *W(ARG(1) + 48) = 0;
    call(c, f_0882324C, 0x088BEF64u);
    frame_out(c);
}

SFA_FUNC(088C0730, on_button_100_a) { on_button_100(c, 4); }

SFA_FUNC(088C1B4C, on_button_100_b) { on_button_100(c, 4); }

SFA_FUNC(088C39F0, on_button_100_c) { on_button_100(c, 4); }

/* (rec): the choice kept at 0x08A05894 is forgotten (-1) when it is the rec's +7 + 2 * its +8. */
SFA_FUNC(088CCEBC, forget_choice_5894) {
    ARG(1) = *W(0x08A05894u);
    if ((int32_t)ARG(1) < 0) return;
    ARG(3) = (uint32_t)S8(ARG(0) + 8) << 1;
    ARG(0) = (uint32_t)S8(ARG(0) + 7) + ARG(3);
    int same = ARG(1) == ARG(0);
    if (same) *W(0x08A05894u) = 0xFFFFFFFFu;
}

/* 0x0880AA74 and 0x0880A39C, then the half-word at 0x08E75912 one up (0x10 frame, the return
   address at +0). */
SFA_FUNC(088CD0E8, fade_fill_then_count_5912) {
    frame_ra_in_at(c, 0x10, 0);
    call(c, f_0880AA74, 0x088CD0F8u);
    call(c, f_0880A39C, 0x088CD100u);
    ARG(0) = 0x08E75910u;
    ARG(1) = *H(0x08E75910u + 2) + 1u;
    *H(0x08E75910u + 2) = (uint16_t)ARG(1);
    frame_out_at(c, 0x10, 0);
}

/* (obj, other): placed beside the other: facing as it faces (+11), at its +18 plus the offset the
   object's +78 picks at 0x08A3B0F8 (turned round when facing). */
SFA_FUNC(088BEF10, obj_beside_other) {
    ARG(3) = 0x08A3B0F8u;
    ARG(2) = (uint32_t)S8((uint32_t)S8(ARG(0) + 78) + 0x08A3B0F8u);
    ARG(3) = *B(ARG(1) + 11);
    *B(ARG(0) + 11) = (uint8_t)ARG(3);
    ARG(3) = *B(ARG(0) + 11);
    if (ARG(3) != 0) ARG(2) = 0u - ARG(2);
    ARG(1) = (uint32_t)S16(ARG(1) + 18) + ARG(2);
    *H(ARG(0) + 18) = (uint16_t)ARG(1);
}

SFA_FUNC(088C055C, obj_84_by_3_b47e) { obj_84_by_3(c, 0x08A3B47Eu); }

SFA_FUNC(088C1970, obj_84_by_3_b862) { obj_84_by_3(c, 0x08A3B862u); }

/* (obj): its step one up and the eight half-words at 0x08B02E3C cleared. */
SFA_FUNC(088C13D8, obj_next_step_clear_2e3c) {
    ARG(2) = 0x08B00000u;
    ARG(1) = *B(ARG(0) + 4) + 1u;
    *B(ARG(0) + 4) = (uint8_t)ARG(1);
    ARG(0) = 0x08B02E3Cu;
    for (int i = 7; i >= 0; i--) *H(0x08B02E3Cu + 2u * (uint32_t)i) = 0;
}



void f_08823338(Cpu *c);

/* The end of a routine with s0 kept (0x20 frame): 0x08823338 (12, 10) when a0 is below 3, (12, 20)
   when it is 3. */
SFA_FUNC(088B80B0, tail_23338_by_a0) {
    ARG(1) = (int32_t)ARG(0) < 3;
    int below3 = ARG(1) != 0;
    ARG(0) = (int32_t)ARG(0) < 4;
    if (below3) {
        ARG(0) = 12; ARG(1) = 10;
        call(c, f_08823338, 0x088B8168u);
    } else {
        int below4 = ARG(0) != 0;
        ARG(0) = 12;
        if (below4) { ARG(1) = 0x14; call(c, f_08823338, 0x088B8178u); }
    }
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



/* (byte): where it is in a zero-ended byte list, or -1. Three lists. */
static void find_in_list(Cpu *c, uint32_t list) {
    ARG(1) = list;
    ARG(2) = ARG(0) & 0xFF;
    ARG(0) = *B(list);
    RETURN(0);
    while (ARG(0) != 0) {
        if (ARG(0) == ARG(2)) return;
        c->r[2] += 1;
        ARG(0) = *B(RESULT + list);
    }
    RETURN(0xFFFFFFFFu);
}

SFA_FUNC(088C02F8, find_in_b39c) { find_in_list(c, 0x08A3B39Cu); }

SFA_FUNC(088C170C, find_in_b64c) { find_in_list(c, 0x08A3B64Cu); }

SFA_FUNC(088C34E0, find_in_c0a4) { find_in_list(c, 0x08A3C0A4u); }



void f_088B90E4(Cpu *c);
void f_088B9790(Cpu *c);

/* The end of a routine (s0..s5 kept, 0x40 frame): 0x088B90E4 (s0, s2, s1), 0x088B9790 (s0, s1), then
 * s1's +6 one up. */
SFA_FUNC(088BA19C, tail_90e4_9790) {
    ARG(0) = c->r[16]; ARG(1) = c->r[18]; ARG(2) = c->r[17];
    call(c, f_088B90E4, 0x088BA1ACu);
    ARG(0) = c->r[16]; ARG(1) = c->r[17];
    call(c, f_088B9790, 0x088BA208u);
    ARG(0) = (uint32_t)S16(c->r[17] + 6) + 1;
    *H(c->r[17] + 6) = (uint16_t)ARG(0);
    for (int k = 0; k < 6; k++) c->r[16 + k] = *W(c->r[29] + 32 + 4 * k);
    c->r[31] = *W(c->r[29] + 56);
    c->r[29] += 0x40;
}

/* (obj): the next step, and the twelve half-words at 0x08B02E4C cleared. */
SFA_FUNC(088C319C, next_clear_2e4c) {
    ARG(1) = *B(ARG(0) + 4) + 1u;
    ARG(2) = 0x08B00000u;
    *B(ARG(0) + 4) = (uint8_t)ARG(1);
    ARG(0) = 0x08B02E4Cu;
    for (int o = 22; o >= 0; o -= 2) *H(0x08B02E4Cu + o) = 0;
}



void f_08816EC4(Cpu *c);
void f_088B7D08(Cpu *c);

/* (obj, n): for n below 2, its +84 from the bytes at 0x08A3B481 (kind +3 is 1) or 0x08A3B482 (then x
 * +18 = 0x138 too). */
SFA_FUNC(088C0548, obj_84_by_kind) {
    ARG(1) = (int32_t)ARG(1) < 2;
    if (ARG(1) == 0) return;
    ARG(2) = *B(ARG(0) + 3);
    ARG(3) = 1;
    ARG(1) = 0x08A3B47Eu;
    if (ARG(2) == ARG(3)) {
        ARG(1) = *B(0x08A3B47Eu + 3) & 0xFF;
        *H(ARG(0) + 84) = (uint16_t)ARG(1);
        return;
    }
    ARG(1) = *B(0x08A3B47Eu + 4) & 0xFF;
    *H(ARG(0) + 84) = (uint16_t)ARG(1);
    *H(ARG(0) + 18) = 0x138;
}

/* (obj, n): as 0x088C0548, with the bytes at 0x08A3B865 / 0x08A3B866. */
SFA_FUNC(088C195C, obj_84_by_kind_b) {
    ARG(1) = (int32_t)ARG(1) < 2;
    if (ARG(1) == 0) return;
    ARG(2) = *B(ARG(0) + 3);
    ARG(3) = 1;
    ARG(1) = 0x08A3B862u;
    if (ARG(2) == ARG(3)) {
        ARG(1) = *B(0x08A3B862u + 3) & 0xFF;
        *H(ARG(0) + 84) = (uint16_t)ARG(1);
        return;
    }
    ARG(1) = *B(0x08A3B862u + 4) & 0xFF;
    *H(ARG(0) + 84) = (uint16_t)ARG(1);
    *H(ARG(0) + 18) = 0x138;
}

/* (obj): its +79 stepped by 0x088B7D08 through the lists at 0x08E75BA0 and 0x08E75BCC (+79, 1), then
 * 0x08816EC4 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(088B7214, step_79_twice_then_6ec4) {
    frame_alloc(c, 0x20);
    frame_keep_s(c, 16, 0);
    gaddr s0 = set_s(c, 0, ARG(0));
    ARG(0) = 0x08E70000u;
    frame_keep_s(c, 20, 1);
    gaddr s1 = set_s(c, 1, 0x08E75BA0u);
    ARG(1) = (uint32_t)S8(s0 + 79);
    ARG(0) = s1;
    frame_keep_ra(c, 24);
    ARG(2) = 1;
    call(c, f_088B7D08, 0x088B7240u);
    *B(s0 + 79) = (uint8_t)RESULT;
    ARG(1) = (uint32_t)S8(s0 + 79);
    ARG(0) = s1 + 0x2C;
    ARG(2) = 1;
    call(c, f_088B7D08, 0x088B7254u);
    *B(s0 + 79) = (uint8_t)RESULT;
    call(c, f_08816EC4, 0x088B725Cu);
    tail_s0_s1(c);
}



void f_0880A39C(Cpu *c);
void f_08821424(Cpu *c);
void f_08823304(Cpu *c);
void f_08823338(Cpu *c);
void f_0887C4CC(Cpu *c);

/* The +123 of the record at 0x092E88A0 cleared and 0x08823304 on it; the byte at 0x08E75916 = 4,
 * 0x0887C4CC (0, 0x39, 0xC0), 0x0880A39C, then the byte at 0x08E75912 one up (0x20 frame). */
SFA_FUNC(088BF7F0, reset_88a0_c4cc_39) {
    frame_open(c, 0x20, 16, 1, 20);
    ARG(0) = 0x092E88A0u;
    *B(ARG(0) + 123) = 0;
    call(c, f_08823304, 0x088BF80Cu);
    ARG(1) = 0x08E75910u;
    ARG(0) = 4;
    gaddr s0 = set_s(c, 0, ARG(1) + 2);
    *B(s0 + 4) = 4;
    ARG(0) = 0;
    ARG(1) = 0x39;
    ARG(2) = 0xC0; call(c, f_0887C4CC, 0x088BF830u);
    call(c, f_0880A39C, 0x088BF838u);
    ARG(0) = (uint32_t)S8(s0) + 1;
    *B(s0) = (uint8_t)ARG(0);
    frame_close(c, 0x20, 16, 1, 20);
}

/* (obj): the handler the table at 0x08A3C53C holds for its step (+4), called; then 0x08821424 while
 * the step is below 2; +1 = 1 (0x20 frame). */
SFA_FUNC(088C35D0, step_c53c_then_1424) {
    gaddr o = frame_x_in(c);
    ARG(0) = *B(o + 4);
    ARG(1) = 0x08A3C53Cu;
    ARG(1) = *W((ARG(0) << 2) + ARG(1));
    ARG(0) = o; rt_call_indirect(c, ARG(1));
    ARG(0) = *B(o + 4);
    ARG(0) = (int32_t)ARG(0) < 2;
    int low = ARG(0) != 0;
    ARG(0) = 1;
    if (low) { ARG(0) = o; call(c, f_08821424, 0x088C3618u); ARG(0) = 1; }
    *B(o + 1) = 1;
    frame_s0_out(c);
}

/* Objects 0x08823338 (6, 0x1C), then (0x15, 0) .. (0x15, 7) (0x20 frame). */
SFA_FUNC(088BF908, objects_6_1c_and_15) {
    frame_alloc(c, 0x20);
    ARG(0) = 6;
    frame_keep_ra(c, 16);
    ARG(1) = 0x1C; call(c, f_08823338, 0x088BF91Cu);
    for (uint32_t k = 0; k < 8; k++) {
        ARG(0) = 0x15; ARG(1) = k;
        call(c, f_08823338, 0x088BF928u + 12u * k);
    }
    frame_out(c);
}



void f_0880AEA8(Cpu *c);

/* (obj): step (+4) one up, the eight half-words at 0x08B02E2C cleared, then 0x0880AEA8 (0, the word at
 * 0x092D9E48, 0, 0, 0x10) (0x30 frame). */
SFA_FUNC(088BFF94, next_clear_2e2c_aea8) {
    frame_ra_in_at(c, 0x30, 32);
    ARG(1) = *B(ARG(0) + 4) + 1u;
    ARG(2) = 0x08B00000u;
    *B(ARG(0) + 4) = (uint8_t)ARG(1);
    ARG(0) = 0x08B02E2Cu;
    for (int o = 14; o >= 2; o -= 2) *H(ARG(0) + o) = 0;
    ARG(0) = 0x092E0000u;
    *H(ARG(2) + 11820) = 0;
    ARG(0) = 0x092D9E00u;
    ARG(1) = *W(ARG(0) + 72);
    ARG(0) = 0;
    ARG(2) = 0;
    ARG(3) = 0;
    ARG(4) = 0x10; call(c, f_0880AEA8, 0x088BFFF0u);
    frame_out_at(c, 0x30, 32);
}



void f_088B90E4(Cpu *c);
void f_088B9208(Cpu *c);
void f_088B9790(Cpu *c);

/* The end of a routine with s0..s5 kept in a 0x40 frame: 0x088B90E4 (s0, s2, s1) when s5 is below 2,
 * 0x088B9208 (s0, s2, s1) when it is 2; then 0x088B9790 (s0, s1) and s1's +6 one up. */
SFA_FUNC(088BA16C, tail_by_s5_9790) {
    ARG(0) = (int32_t)c->r[21] < 2;
    int low = ARG(0) != 0;
    ARG(0) = c->r[16];
    if (low) {
        ARG(1) = c->r[18]; ARG(2) = c->r[17]; call(c, f_088B90E4, 0x088BA1ACu);
        ARG(0) = c->r[16];
    } else {
        ARG(0) = (int32_t)c->r[21] < 3;
        int high = ARG(0) == 0;
        ARG(0) = c->r[16];
        if (!high) {
            ARG(1) = c->r[18]; ARG(2) = c->r[17]; call(c, f_088B9208, 0x088BA194u);
            ARG(0) = c->r[16];
        }
    }
    ARG(1) = c->r[17]; call(c, f_088B9790, 0x088BA208u);
    ARG(0) = (uint32_t)S16(c->r[17] + 6) + 1;
    *H(c->r[17] + 6) = (uint16_t)ARG(0);
    for (int k = 0; k < 6; k++) c->r[16 + k] = *W(c->r[29] + 32 + 4 * k);
    c->r[31] = *W(c->r[29] + 56);
    c->r[29] += 0x40;
}



/* (rec, k): entry k (20 bytes) filled with the eight half-words at 0x08A37C30, bit k set in its +72
 * and in the byte at 0x08B02E27, and the entry's +16, +17 = 1 and +18 cleared. */
SFA_FUNC(088B96B0, fill_entry_k_7c30) {
    uint32_t t0 = get_reg(c, R_T0), t1 = get_reg(c, R_T1), t2 = get_reg(c, R_T2);
    t1 = set_reg(c, R_T1, ARG(1) & 0xFF);
    t0 = set_reg(c, R_T0, t1 << 4);
    ARG(1) = t1 << 2;
    t0 = set_reg(c, R_T0, t0 + (ARG(1)));
    ARG(2) = 0x08A37C30u;
    ARG(1) = ARG(0) + t0;
    ARG(3) = 0;
    do {
        t2 = set_reg(c, R_T2, *H(ARG(2)));
        ARG(3) += 1;
        *H(ARG(1)) = (uint16_t)t2;
        ARG(2) += 2;
        t2 = set_reg(c, R_T2, (int32_t)ARG(3) < 8);
        ARG(1) += 2;
    } while (t2 != 0);
    ARG(1) = (uint32_t)S8(ARG(0) + 72);
    ARG(2) = 1;
    ARG(3) = ARG(2) << (t1 & 31);
    ARG(1) |= ARG(3);
    *B(ARG(0) + 72) = (uint8_t)ARG(1);
    ARG(1) = 0x08B02E24u;
    t1 = set_reg(c, R_T1, (uint32_t)S8(ARG(1) + 3));
    ARG(0) += t0;
    ARG(3) = t1 | ARG(3);
    *B(ARG(1) + 3) = (uint8_t)ARG(3);
    *B(ARG(0) + 16) = 1;
    *B(ARG(0) + 17) = 1;
    *B(ARG(0) + 18) = 0;
}


void f_0880A6CC(Cpu *c);

/* The end of a routine with s0..s7 kept in a 0x50 frame: 0x0880A6CC (s0, 1, 0x80, 0x98, 10), (0x089FF938,
 * 2, 0x78, 5, 0xB) and (the word for s7's +79 at 0x08A37AAC, 1, 0xE0, 0x80, 0xB). */
SFA_FUNC(088B7C7C, tail_three_a6cc) {
    ARG(0) = c->r[16];
    ARG(1) = 1;
    ARG(2) = 0x80;
    ARG(3) = 0x98;
    ARG(4) = 0xA; call(c, f_0880A6CC, 0x088B7C94u);
    ARG(1) = 2;
    ARG(2) = 0x78;
    ARG(3) = 5;
    c->r[8] = 0xB;
    ARG(0) = 0x089FF938u; call(c, f_0880A6CC, 0x088B7CB0u);
    ARG(0) = (uint32_t)S8(c->r[23] + 79);
    ARG(1) = 0x08A37AACu;
    ARG(0) <<= 2;
    ARG(0) += ARG(1);
    ARG(0) = *W(ARG(0));
    ARG(1) = 1;
    ARG(2) = 0xE0;
    ARG(3) = 0x80;
    ARG(4) = 0xB; call(c, f_0880A6CC, 0x088B7CDCu);
    for (int k = 0; k < 8; k++) c->r[16 + k] = *W(c->r[29] + 32 + 4 * k);
    c->r[31] = *W(c->r[29] + 64);
    c->r[29] += 0x50;
}



void f_08823304(Cpu *c);
void f_08823338(Cpu *c);

/* (): 0x08823304, 0x08823338 (0xF, k) for each of the four whose byte at 0x095176F9 is 4 or more, then
 * 0x08823338 (6, k) for k 0x10..0x14 and 0x19 while each answers (s0, s1 kept, 0x20 frame). */
SFA_FUNC(088BF854, objects_by_76f9_and_6_run) {
    frame_alloc(c, 0x20);
    frame_keep_s(c, 16, 0);
    frame_keep_s(c, 20, 1);
    frame_keep_ra(c, 24);
    call(c, f_08823304, 0x088BF86Cu);
    gaddr s1 = set_s(c, 1, 0);
    gaddr s0 = set_s(c, 0, 0x09510000u);
    int more;
    do {
        ARG(0) = (uint32_t)S8(s0 + 30457);
        ARG(0) = (int32_t)ARG(0) < 4;
        int low = ARG(0) != 0;
        ARG(1) = s1 & 0xFF;
        if (!low) { ARG(0) = 0xF; call(c, f_08823338, 0x088BF88Cu); }
        s1 = set_s(c, 1, s1 + (1));
        ARG(0) = (int32_t)s1 < 4;
        more = ARG(0) != 0;
        ARG(0) = 6;
    } while (more);
    static const uint32_t kinds[6] = { 0x10, 0x11, 0x12, 0x13, 0x14, 0x19 };
    static const uint32_t backs[6] = { 0x088BF8A4u, 0x088BF8B4u, 0x088BF8C4u, 0x088BF8D4u,
                                       0x088BF8E4u, 0x088BF8F4u };
    for (int k = 0; k < 6; k++) {
        ARG(1) = kinds[k]; call(c, f_08823338, backs[k]);
        if (k == 5) break;
        int no = RESULT == 0;
        ARG(0) = 6;
        if (no) break;
    }
    tail_s0_s1(c);
}



void f_0880A6CC(Cpu *c);

/* (the tail of a menu draw, s6 its text, fp its list, s0 the offset into it): 0x0880A6CC (s6, 1, 0x68,
 * 0xC8, 0xA), then for seven rows the text for each list half from 15 up at 0x08A37B44 drawn by
 * 0x0880A6CC (that, 1, 0xB0, 0x18 + 0x10 * row, 0xB); then the caller's s0..s7, fp and ra back and its
 * 0x50 frame gone. */
SFA_FUNC(088B783C, menu_rows_7b44_tail) {
    ARG(0) = c->r[22];
    ARG(1) = 1;
    ARG(2) = 0x68;
    ARG(3) = 0xC8;
    ARG(4) = 0xA; call(c, f_0880A6CC, 0x088B7854u);
    c->r[30] += c->r[16];
    c->r[17] = 0x08A37B44u;
    c->r[16] = 0;
    ARG(0) = *H(c->r[30]);
    for (;;) {
        ARG(1) = (int32_t)ARG(0) < 15;
        c->r[30] += 2;
        if (ARG(1) == 0) {
            ARG(0) = *W((ARG(0) << 2) + c->r[17]);
            ARG(3) = (c->r[16] << 4) + 0x18;
            ARG(1) = 1;
            ARG(2) = 0xB0;
            ARG(4) = 0xB; call(c, f_0880A6CC, 0x088B7898u);
        }
        c->r[16] = (c->r[16] + 1) & 0xFF;
        ARG(0) = (int32_t)c->r[16] < 7;
        if (ARG(0) == 0) break;
        ARG(0) = *H(c->r[30]);
    }
    for (int k = 0; k < 8; k++) c->r[16 + k] = *W(c->r[29] + 36 + 4 * k);
    c->r[30] = *W(c->r[29] + 68);
    c->r[31] = *W(c->r[29] + 72);
    c->r[29] += 0x50;
}


void f_0880AEA8(Cpu *c);

/* (obj): +9, +14 and +11 cleared, +4 one up, +12 = -1, +24 = 7, +13 = 0x11, at x 0x140 and y the half for
 * its kind (+3) at 0x08A3C472 (less 21 entries below kind 27, 27 from there), +86 = 0x12, +148 = 3, +164
 * cleared and 0x0880AEA8 (0, the word at 0x092D9E48 + 0x200, 0, 0x11, 0x14) (0x30 frame). */
SFA_FUNC(088C3E68, setup_by_kind_c472_aea8) {
    frame_ra_in_at(c, 0x30, 32);
    ARG(1) = *B(ARG(0) + 4);
    *B(ARG(0) + 9) = 0;
    ARG(1) += 1;
    *B(ARG(0) + 4) = (uint8_t)ARG(1);
    ARG(1) = 0xFFFFFFFFu;
    *B(ARG(0) + 14) = 0;
    ARG(2) = 7;
    *B(ARG(0) + 12) = 0xFF;
    *H(ARG(0) + 24) = 7;
    *B(ARG(0) + 11) = 0;
    ARG(1) = 0x11;
    ARG(2) = *B(ARG(0) + 3);
    ARG(3) = 0x140;
    *B(ARG(0) + 13) = 0x11;
    *H(ARG(0) + 18) = 0x140;
    ARG(3) = 0x08A3C472u;
    ARG(1) = ARG(2) + ARG(2);
    ARG(2) = (int32_t)ARG(2) < 27;
    ARG(1) += ARG(3);
    ARG(1) = (uint32_t)S16(ARG(1) + (ARG(2) != 0 ? 0xFFFFFFD6u : 0xFFFFFFCAu));
    *H(ARG(0) + 22) = (uint16_t)ARG(1);
    ARG(1) = 0x12;
    ARG(2) = 3;
    *H(ARG(0) + 86) = 0x12;
    *W(ARG(0) + 148) = 3;
    *W(ARG(0) + 164) = 0;
    ARG(0) = 0x092D9E00u;
    ARG(1) = *W(ARG(0) + 72) + 0x200;
    ARG(0) = 0;
    ARG(2) = 0;
    ARG(3) = 0x11;
    ARG(4) = 0x14; call(c, f_0880AEA8, 0x088C3F10u);
    frame_out_at(c, 0x30, 32);
}



void f_0880A6CC(Cpu *c);
void f_0880AEA8(Cpu *c);

/* (obj): +38, +15, +11, +14 and +9 cleared, +4 one up, +12 = -1, +13 = 1, +24 = 7, +84 the byte and x
 * (+18) the half for its kind (+3) in the two tables, y (+22) 0xD0, +86 = 0x12, +148 = 3, +164 cleared and
 * 0x0880AEA8 (0, the word at 0x092D9E48, 0, 0, 0x10) (0x30 frame). Two copies. */
static void setup_by_kind_aea8_at(Cpu *c, uint32_t bytes, uint32_t halves, uint32_t ra) {
    c->r[29] -= 0x30;
    ARG(1) = *B(ARG(0) + 4);
    *H(ARG(0) + 38) = 0;
    ARG(1) += 1;
    *B(ARG(0) + 4) = (uint8_t)ARG(1);
    *B(ARG(0) + 15) = 0;
    *B(ARG(0) + 11) = 0;
    *B(ARG(0) + 14) = 0;
    ARG(1) = 0xFFFFFFFFu;
    *B(ARG(0) + 9) = 0;
    ARG(2) = 1;
    *B(ARG(0) + 12) = 0xFF;
    *B(ARG(0) + 13) = 1;
    ARG(1) = 7;
    ARG(2) = *B(ARG(0) + 3);
    *H(ARG(0) + 24) = 7;
    ARG(1) = bytes;
    ARG(1) = *B(ARG(2) + ARG(1)) & 0xFF;
    *H(ARG(0) + 84) = (uint16_t)ARG(1);
    ARG(2) += ARG(2);
    ARG(1) = halves;
    ARG(1) = (uint32_t)S16(ARG(2) + ARG(1));
    ARG(2) = 0xD0;
    *H(ARG(0) + 18) = (uint16_t)ARG(1);
    ARG(1) = 0x12;
    *H(ARG(0) + 22) = 0xD0;
    ARG(2) = 3;
    *H(ARG(0) + 86) = 0x12;
    *W(ARG(0) + 148) = 3;
    *W(ARG(0) + 164) = 0;
    ARG(0) = 0x092D9E00u;
    ARG(1) = *W(ARG(0) + 72);
    ARG(0) = 0;
    ARG(2) = 0;
    ARG(3) = 0;
    *W(c->r[29] + 32) = c->r[31];
    ARG(4) = 0x10; c->r[31] = ra; f_0880AEA8(c);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

/* (the tail of a menu draw; s0 and s1 two texts, s6 a pick, s7 the settings): 0x0880A6CC (s1, 1, 0x80,
 * 0x80, 0xA), (s0, 1, 0x80, 0x98, 0xB at pick 4 else 0xA), (0x089FF938, 2, 0x78, 5, 0xB) and (the text
 * for the settings' +79 at 0x08A37AAC, 1, 0xE0, 0x80, 0xB); then the caller's s0..s7 and ra back and its
 * 0x50 frame gone. */
SFA_FUNC(088B7C38, menu_tail_texts_7aac) {
    ARG(0) = c->r[17];
    ARG(1) = 1;
    ARG(2) = 0x80;
    ARG(3) = 0x80;
    ARG(4) = 0xA; call(c, f_0880A6CC, 0x088B7C50u);
    ARG(0) = 4;
    int four = c->r[22] == ARG(0);
    ARG(0) = c->r[16];
    ARG(1) = 1;
    ARG(2) = 0x80;
    ARG(3) = 0x98;
    if (four) { ARG(4) = 0xB; call(c, f_0880A6CC, 0x088B7C74u); }
    else { ARG(4) = 0xA; call(c, f_0880A6CC, 0x088B7C94u); }
    ARG(1) = 2;
    ARG(2) = 0x78;
    ARG(3) = 5;
    c->r[8] = 0xB;
    ARG(0) = 0x089FF938u; call(c, f_0880A6CC, 0x088B7CB0u);
    ARG(0) = (uint32_t)S8(c->r[23] + 79);
    ARG(1) = 0x08A37AACu;
    ARG(0) = *W((ARG(0) << 2) + ARG(1));
    ARG(1) = 1;
    ARG(2) = 0xE0;
    ARG(3) = 0x80;
    ARG(4) = 0xB; call(c, f_0880A6CC, 0x088B7CDCu);
    for (int k = 0; k < 8; k++) c->r[16 + k] = *W(c->r[29] + 32 + 4 * k);
    c->r[31] = *W(c->r[29] + 64);
    c->r[29] += 0x50;
}

SFA_FUNC(088C0440, setup_by_kind_b47e_aea8) { setup_by_kind_aea8_at(c, 0x08A3B47Eu, 0x08A3B478u, 0x088C04F0u); }

SFA_FUNC(088C1854, setup_by_kind_b862_aea8) { setup_by_kind_aea8_at(c, 0x08A3B862u, 0x08A3B870u, 0x088C1904u); }



/* (obj): step 2 (+4) while bit 8 of either side's settings word (0x08E75BAC, 0x08E75BD8) is set; else by
 * the menu half at the word slot + 8 (0 or 1), +84 the byte for it in the table (for kind +3 = 1 at
 * entry 1 or 3, else at 2 or 4 with x (+18) 0x138) (leaf). Two copies. */
static void menu_pick_by_slot_at(Cpu *c, uint32_t slot, uint32_t table) {
    ARG(2) = *W(0x08E75BACu);
    ARG(1) = *W(0x08E75BD8u);
    ARG(1) = ARG(2) | ARG(1);
    ARG(1) &= 0x100;
    int busy = ARG(1) != 0;
    ARG(1) = 0x08B00000u;
    if (busy) { ARG(1) = 2; *B(ARG(0) + 4) = 2; return; }
    ARG(1) = (uint32_t)S16(slot + 8);
    int32_t n = (int32_t)ARG(1);
    uint32_t base;
    if (n > 0) {
        ARG(1) = n < 2;
        if (ARG(1) == 0) return;
        base = 3;
    } else {
        if (n < 0) return;
        base = 1;
    }
    ARG(2) = *B(ARG(0) + 3);
    ARG(3) = 1;
    ARG(1) = table;
    if (ARG(2) == ARG(3)) {
        ARG(1) = *B(ARG(1) + base) & 0xFF;
        *H(ARG(0) + 84) = (uint16_t)ARG(1);
    } else {
        ARG(1) = *B(ARG(1) + base + 1);
        ARG(2) = 0x138;
        ARG(1) &= 0xFF;
        *H(ARG(0) + 84) = (uint16_t)ARG(1);
        *H(ARG(0) + 18) = 0x138;
    }
}

SFA_FUNC(088C04FC, menu_pick_by_slot_2e2c) { menu_pick_by_slot_at(c, 0x08B02E2Cu, 0x08A3B47Eu); }

SFA_FUNC(088C1910, menu_pick_by_slot_2e3c) { menu_pick_by_slot_at(c, 0x08B02E3Cu, 0x08A3B862u); }

/* (obj): +128 one up, +93 and +56 = 1, +88 cleared, +55 = 7, +6 and +10 from row +96 of 0x08A37CC8
 * (two halves) and +12, +24, +14 and +26 from row +96 of 0x08A37CE8 (four halves), +136 = 0x80, +36..+39
 * and +42..+45 = 0xFF and +48..+51 cleared. */
SFA_FUNC(088BA538, quad_7cc8_7ce8_full_fade) {
    *B(ARG(0) + 128) = (uint8_t)(*B(ARG(0) + 128) + 1);
    ARG(2) = 1;
    ARG(1) = (uint32_t)S16(ARG(0) + 96);
    *B(ARG(0) + 93) = 1;
    *B(ARG(0) + 88) = 0;
    *B(ARG(0) + 55) = 7;
    uint32_t p = ARG(1) * 4 + 0x08A37CC8u;
    *H(ARG(0) + 6) = *H(p);
    *H(ARG(0) + 10) = *H(p + 2);
    uint32_t q = ARG(1) * 8 + 0x08A37CE8u;
    *H(ARG(0) + 12) = *H(q);
    *H(ARG(0) + 24) = *H(q + 2);
    ARG(3) = *H(q + 4);
    *H(ARG(0) + 14) = (uint16_t)ARG(3);
    *B(ARG(0) + 56) = 1;
    *H(ARG(0) + 26) = *H(q + 6);
    c->r[8] = 0x80;
    *B(ARG(0) + 136) = 0x80;
    for (int k = 0; k < 4; k++) {
        *B(ARG(0) + 36 + k) = 0xFF;
        *B(ARG(0) + 42 + k) = 0xFF;
        *B(ARG(0) + 48 + k) = 0;
    }
    ARG(1) = 0xFF;
}

/* (obj): the player picked (+92 against +3 of 0x08E75910) is lit: +56 cleared, +136 = 0xFF, the box
 * (-4, -4) to (0xC8, 0x48) and every fade byte 0xFF; the other +56 = 1, +136 = 0x80, (0, 0) to (0xC0,
 * 0x40) and fades 0x80. +93 = 1 while +6 of 0x08E75910 is clear. */
SFA_FUNC(088BFCE8, lit_by_pick_5913) {
    ARG(2) = 0x08E75912u;
    ARG(1) = *B(ARG(0) + 92);
    ARG(3) = (uint32_t)S8(ARG(2) + 1);
    if (ARG(3) == ARG(1)) {
        *B(ARG(0) + 56) = 0;
        *B(ARG(0) + 136) = 0xFF;
        *H(ARG(0) + 12) = 0xFFFC;
        *H(ARG(0) + 24) = 0xFFFC;
        *H(ARG(0) + 14) = 0xC8;
        *H(ARG(0) + 26) = 0x48;
        ARG(3) = 0xC8; c->r[8] = 0x48; ARG(1) = 0xFF;
    } else {
        *B(ARG(0) + 56) = 1;
        *B(ARG(0) + 136) = 0x80;
        *H(ARG(0) + 12) = 0;
        *H(ARG(0) + 24) = 0;
        *H(ARG(0) + 14) = 0xC0;
        *H(ARG(0) + 26) = 0x40;
        ARG(3) = 0xC0; c->r[8] = 0x40; ARG(1) = 0x80;
    }
    for (int k = 0; k < 4; k++) {
        *B(ARG(0) + 36 + k) = (uint8_t)ARG(1);
        *B(ARG(0) + 42 + k) = (uint8_t)ARG(1);
        *B(ARG(0) + 48 + k) = (uint8_t)ARG(1);
    }
    int lit = S8(ARG(2) + 4) != 0;
    ARG(1) = 1;
    *B(ARG(0) + 93) = lit ? 0 : 1;
}



void f_0880A6CC(Cpu *c);

static void a6cc_at(Cpu *c, uint32_t s, uint32_t a1, uint32_t x, uint32_t y, uint32_t layer, uint32_t ra) {
    ARG(0) = s;
    ARG(1) = a1;
    ARG(2) = x;
    ARG(3) = y;
    c->r[8] = layer;
    c->r[31] = ra; f_0880A6CC(c);
}

/* (tail, s5 and s6 two texts, s2 the cursor, s0 a row offset, fp the half list): s5 at (0x68, 0xB8),
 * s6 at (0x68, 0xC8) lit (layer 0xB) with the cursor at 0xB, then for each of seven halves from fp + s0
 * of at least 15 its text from 0x08A37B44 at (0xB0, 0x18 + 0x10 a row), all by 0x0880A6CC; then the
 * caller's s0..s7, fp and ra back and its 0x50 frame gone. */
SFA_FUNC(088B77F8, draw_list_7b44_tail) {
    a6cc_at(c, c->r[21], 1, 0x68, 0xB8, 0xA, 0x088B7810u);
    ARG(0) = 0xB;
    int lit = c->r[18] == ARG(0);
    a6cc_at(c, c->r[22], 1, 0x68, 0xC8, lit ? 0xB : 0xA, lit ? 0x088B7834u : 0x088B7854u);
    c->r[30] += c->r[16];
    c->r[17] = 0x08A37B44u;
    c->r[16] = 0;
    ARG(0) = *H(c->r[30]);
    for (;;) {
        ARG(1) = (int32_t)ARG(0) < 15;
        c->r[30] += 2;
        if (ARG(1) == 0) {
            ARG(3) = (c->r[16] << 4) + 0x18;
            a6cc_at(c, *W((ARG(0) << 2) + c->r[17]), 1, 0xB0, ARG(3), 0xB, 0x088B7898u);
        }
        c->r[16] = (c->r[16] + 1) & 0xFF;
        ARG(0) = (int32_t)c->r[16] < 7;
        if (ARG(0) == 0) break;
        ARG(0) = *H(c->r[30]);
    }
    for (int k = 0; k < 8; k++) c->r[16 + k] = *W(c->r[29] + 36 + 4 * k);
    c->r[30] = *W(c->r[29] + 68);
    c->r[31] = *W(c->r[29] + 72);
    c->r[29] += 0x50;
}

/* (tail, s0 the menu, s1 the cursor, s5 and s6 two texts, s7 a word list): s5 at (0x6C, 0x70), s6 at
 * (0x6C, 0x88) lit (layer 0xB) with the cursor at 3, the menu's +88 entry of s7 at (0xDC, 0x40) and its
 * +510 entry of 0x08A37A80 at (0xDC, 0x58), all by 0x0880A6CC; then the caller's s0..s7 and ra back and
 * its 0x50 frame gone. */
SFA_FUNC(088B7A04, draw_menu_values_7a80_tail) {
    a6cc_at(c, c->r[21], 1, 0x6C, 0x70, 0xA, 0x088B7A1Cu);
    ARG(0) = 3;
    int lit = c->r[17] == ARG(0);
    a6cc_at(c, c->r[22], 1, 0x6C, 0x88, lit ? 0xB : 0xA, lit ? 0x088B7A40u : 0x088B7A68u);
    ARG(0) = (uint32_t)S16(c->r[16] + 88) << 2;
    c->r[22] = *W(ARG(0) + c->r[23]);
    a6cc_at(c, c->r[22], 1, 0xDC, 0x40, 0xB, 0x088B7A90u);
    ARG(0) = *W(((uint32_t)*B(c->r[16] + 510) << 2) + 0x08A37A80u);
    ARG(1) = 0x08A37A80u;
    a6cc_at(c, ARG(0), 1, 0xDC, 0x58, 0xB, 0x088B7ABCu);
    for (int k = 0; k < 8; k++) c->r[16 + k] = *W(c->r[29] + 32 + 4 * k);
    c->r[31] = *W(c->r[29] + 64);
    c->r[29] += 0x50;
}



void f_0881CE4C(Cpu *c);
void f_08823338(Cpu *c);
void f_088D2B54(Cpu *c);

/* (no arguments): the 27 bytes from 0x08E75912 and two at 0x08B02E2A cleared, the first set to 1; the
 * object 0xF for each of the four slots while +0x76F9 of 0x09510000 is at least 4 (0x08823338 (0xF, n)),
 * then the objects 6.0x10..0x14 and 6.0x19, and with all of them 0x0881CE4C (0, 1) and 0x088D2B54 (s0, s1
 * kept, 0x20 frame). */
SFA_FUNC(088BEFE4, reset_menu_spawn_3338) {
    frame_alloc(c, 0x20);
    ARG(0) = 0x08E75912u;
    frame_keep_s(c, 16, 0);
    ARG(1) = ARG(0);
    gaddr s0 = set_s(c, 0, 0);
    frame_keep_s(c, 20, 1);
    frame_keep_ra(c, 24);
    do {
        *B(ARG(1)) = 0;
        s0 = set_s(c, 0, s0 + (1));
        ARG(2) = s0 < 0x1Bu;
        ARG(1) += 1;
    } while (ARG(2) != 0);
    ARG(1) = 0x08B02E2Au;
    s0 = set_s(c, 0, 0);
    do {
        *B(ARG(1)) = 0;
        s0 = set_s(c, 0, s0 + (1));
        ARG(2) = s0 < 2u;
        ARG(1) += 1;
    } while (ARG(2) != 0);
    ARG(1) = (uint32_t)S8(ARG(0)) + 1;
    s0 = set_s(c, 0, 0);
    *B(ARG(0)) = (uint8_t)ARG(1);
    gaddr s1 = set_s(c, 1, 0x09510000u);
    do {
        ARG(0) = (uint32_t)S8(s1 + 30457);
        ARG(0) = (int32_t)ARG(0) < 4;
        ARG(1) = s0 & 0xFF;
        if (ARG(0) == 0) { ARG(0) = 0xF; call(c, f_08823338, 0x088BF068u); }
        s0 = set_s(c, 0, s0 + (1));
        ARG(0) = (int32_t)s0 < 4;
        int more = ARG(0) != 0;
        ARG(0) = 6;
        if (!more) break;
    } while (1);
    static const uint32_t kinds[6] = { 0x10, 0x11, 0x12, 0x13, 0x14, 0x19 };
    static const uint32_t ras[6] = { 0x088BF080u, 0x088BF090u, 0x088BF0A0u, 0x088BF0B0u, 0x088BF0C0u, 0x088BF0D0u };
    for (int k = 0; k < 6; k++) {
        ARG(1) = kinds[k]; call(c, f_08823338, ras[k]);
        int none = RESULT == 0;
        ARG(0) = k < 5 ? 6 : 0;
        if (none) { tail_s0_s1(c); return; }
    }
    ARG(1) = 1; call(c, f_0881CE4C, 0x088BF0E0u);
    call(c, f_088D2B54, 0x088BF0E8u);
    tail_s0_s1(c);
}

/* (obj): for the looks +3 of 5..12 the jump table at 0x089FFE70 (0x089FFE90 with +8 of 0x08B02E3C set)
 * gives +13 and +84 = the half +4 (+6) of 0x08B02E3C + the look + 0xC1 or 0xBD; then +84 wraps down by
 * 0x26 from 236. */
SFA_FUNC(088C2928, label_by_look_2e3c) {
    ARG(2) = 0x08B02E3Cu;
    ARG(3) = (uint32_t)S16(ARG(2) + 8);
    ARG(1) = *B(ARG(0) + 3);
    int second = ARG(3) != 0;
    ARG(3) = ARG(1) - 5;
    if (set_reg(c, R_T0, ARG(3) < 8u) == 0) {
        ARG(1) = *H(ARG(0) + 84);
    } else {
        ARG(3) <<= 2;
        uint32_t target = set_reg(c, R_AT, *W(0x08A00000u + ARG(3) + (second ? 0xFFFFFE90u : 0xFFFFFE70u)));
        uint32_t half = second ? 6 : 4;
        uint32_t add;
        switch (target) {
        case 0x088C2964u: if (second) goto bad; ARG(3) = 5; add = 0xC1; break;
        case 0x088C2980u: if (second) goto bad; ARG(3) = 1; add = 0xBD; break;
        case 0x088C29C4u: if (!second) goto bad; ARG(3) = 2; add = 0xC1; break;
        case 0x088C29E0u: if (!second) goto bad; ARG(3) = 7; add = 0xBD; break;
        default:
        bad:
            rt_bad_jump(c, target, second ? 0x088C29BCu : 0x088C295Cu);
            return;
        }
        *B(ARG(0) + 13) = (uint8_t)ARG(3);
        ARG(2) = (uint32_t)S16(ARG(2) + half);
        ARG(1) = ARG(2) + ARG(1) + add;
        *H(ARG(0) + 84) = (uint16_t)ARG(1);
        ARG(1) = *H(ARG(0) + 84);
    }
    ARG(2) = (int32_t)ARG(1) < 236;
    ARG(1) -= 0x26;
    if (ARG(2) == 0) *H(ARG(0) + 84) = (uint16_t)ARG(1);
}



void f_0880A6CC(Cpu *c);
void f_0880AEA8(Cpu *c);
void f_0887C4CC(Cpu *c);

/* Three copies: (pad, cursor, last): the pad's 11 words kept at +60 of a 0x80 frame; button 2 moves the
 * cursor down (to last below 0) and button 1 up (to 0 past last), each with sound 0x38 (0x0887C4CC) and
 * the half at +2 of the given word set to 0x14; the cursor back in r2. */
static void menu_cursor_at(Cpu *c, uint32_t timer, const uint32_t *b) {
    c->r[29] -= 0x80;
    *W(c->r[29] + 108) = c->r[17];
    c->r[17] = (uint32_t)((int32_t)(ARG(2) << 24) >> 24);
    for (int k = 0; k < 11; k++) *W(c->r[29] + 60 + 4 * k) = *W(ARG(0) + 4 * k);
    ARG(0) = *W(c->r[29] + 72);
    *W(c->r[29] + 104) = c->r[16];
    *W(c->r[29] + 112) = c->r[31];
    c->r[16] = ARG(1);
    if (ARG(0) & 2) {
        ARG(0) = 0; ARG(1) = 0x38; ARG(2) = 0xC0;
        c->r[31] = b[0]; f_0887C4CC(c);
        ARG(1) = timer; ARG(0) = 0x14;
        c->r[16] -= 1;
        *H(ARG(1) + 2) = (uint16_t)ARG(0);
        if ((int32_t)c->r[16] < 0) c->r[16] = c->r[17];
    } else if (ARG(0) & 1) {
        ARG(0) = 0; ARG(1) = 0x38; ARG(2) = 0xC0;
        c->r[31] = b[1]; f_0887C4CC(c);
        ARG(1) = timer; ARG(0) = 0x14;
        c->r[16] += 1;
        *H(ARG(1) + 2) = (uint16_t)ARG(0);
        ARG(0) = (int32_t)c->r[17] < (int32_t)c->r[16];
        if (ARG(0) != 0) c->r[16] = 0;
    } else {
        ARG(0) = 0;
    }
    RETURN(c->r[16]);
    c->r[16] = *W(c->r[29] + 104);
    c->r[17] = *W(c->r[29] + 108);
    c->r[31] = *W(c->r[29] + 112);
    c->r[29] += 0x80;
}

/* Two copies: (object): set up the cursor marker by its look +3 (3: 0xB8 at (0xA0, 0xD0); 4: 0xB9 at (0xA0, 0x40);
 * the given look: 0xB7 at (2, 0xCC); others 0xB7 at (0x174, 0xCC) facing left), +86 0x12, +148 3, then 0x0880AEA8
 * with +72 of 0x092D9E00 (0x30 frame). */
static void cursor_marker_at(Cpu *c, uint32_t left_look, uint32_t ra) {
    c->r[29] -= 0x30;
    ARG(1) = *B(ARG(0) + 4) + 1;
    *H(ARG(0) + 38) = 0;
    *B(ARG(0) + 4) = (uint8_t)ARG(1);
    *B(ARG(0) + 15) = 0;
    *B(ARG(0) + 14) = 0;
    *B(ARG(0) + 9) = 0;
    *B(ARG(0) + 12) = 0xFF;
    ARG(3) = 1;
    *B(ARG(0) + 13) = 1;
    *H(ARG(0) + 24) = 7;
    ARG(2) = *B(ARG(0) + 3);
    ARG(1) = 3;
    *W(c->r[29] + 32) = c->r[31];
    *B(ARG(0) + 11) = 0;
    if (ARG(2) == 3) {
        *H(ARG(0) + 84) = 0xB8; *H(ARG(0) + 18) = 0xA0; *H(ARG(0) + 22) = 0xD0;
    } else if (ARG(2) == 4) {
        *H(ARG(0) + 84) = 0xB9; *H(ARG(0) + 18) = 0xA0; *H(ARG(0) + 22) = 0x40;
    } else if (ARG(2) == left_look) {
        *H(ARG(0) + 84) = 0xB7; *H(ARG(0) + 22) = 0xCC; *H(ARG(0) + 18) = 2;
    } else {
        *H(ARG(0) + 84) = 0xB7; *H(ARG(0) + 22) = 0xCC; *H(ARG(0) + 18) = 0x174;
        *B(ARG(0) + 11) = (uint8_t)ARG(3);
    }
    *H(ARG(0) + 86) = 0x12;
    *W(ARG(0) + 148) = ARG(1);
    *W(ARG(0) + 164) = 0;
    ARG(1) = *W(0x092D9E00u + 72);
    ARG(0) = 0; ARG(2) = 0; ARG(3) = 0; c->r[8] = 0x10;
    c->r[31] = ra; f_0880AEA8(c);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

/* (tail, s0/s1/s2 the texts, s6 the line, s7 the state): the three menu lines (s2, s1, s0 at y 0x68,
 * 0x80, 0x98) by 0x0880A6CC, lit (0xB) for the line s6 (3 or 4), then 0x089FF938 at (0x78, 5) and the
 * state's +79 text of 0x08A37AAC at (0xE0, 0x80); then s0..s7 and ra back from +32 and the 0x50 frame
 * gone. */
SFA_FUNC(088B7BF4, menu_three_lines_tail) {
    ARG(0) = c->r[18]; ARG(1) = 1; ARG(2) = 0x80; ARG(3) = 0x68; c->r[8] = 0xA;
    call(c, f_0880A6CC, 0x088B7C0Cu);
    ARG(0) = c->r[17]; ARG(1) = 1; ARG(2) = 0x80; ARG(3) = 0x80;
    if (c->r[22] == 3) { c->r[8] = 0xB; }
    else { c->r[8] = 0xA; }
    call(c, f_0880A6CC, 0x088B7CB0u);
    ARG(0) = c->r[16]; ARG(1) = 1; ARG(2) = 0x80; ARG(3) = 0x98;
    if (c->r[22] == 4) { c->r[8] = 0xB; }
    else { c->r[8] = 0xA; }
    call(c, f_0880A6CC, 0x088B7CDCu);
    ARG(0) = 0x089FF938u; ARG(1) = 2; ARG(2) = 0x78; ARG(3) = 5; c->r[8] = 0xB;
    f_0880A6CC(c);
    ARG(0) = *W(((uint32_t)S8(c->r[23] + 79) << 2) + 0x08A37AACu);
    ARG(1) = 1; ARG(2) = 0xE0; ARG(3) = 0x80; c->r[8] = 0xB;
    f_0880A6CC(c);
    for (int k = 0; k < 8; k++) c->r[16 + k] = *W(c->r[29] + 32 + 4 * k);
    c->r[31] = *W(c->r[29] + 64);
    c->r[29] += 0x50;
}

/* (tail, s6/s7 the texts, s1 the line, s2 the slot, s4 the rows): the two lines (s6, s7 at x 0x68, y 0xB8
 * and 0xC8; s7 lit when s1 is 11), then the slot's (+4) 20-byte row of seven halves: each from 15 up
 * drawn by its text of 0x08A37B44 at (0xB0, 0x18 + 16 per entry); then s0..s7, fp and ra back from +32
 * and the 0x50 frame gone. */
SFA_FUNC(088B9A30, menu_two_lines_seven_tail) {
    ARG(0) = c->r[22]; ARG(1) = 1; ARG(2) = 0x68; ARG(3) = 0xB8; c->r[8] = 0xA;
    call(c, f_0880A6CC, 0x088B9A48u);
    ARG(0) = c->r[23]; ARG(1) = 1; ARG(2) = 0x68; ARG(3) = 0xC8;
    if (c->r[17] == 11) { c->r[8] = 0xB; }
    else { c->r[8] = 0xA; }
    call(c, f_0880A6CC, 0x088B9AECu);
    ARG(0) = (uint32_t)S8(c->r[18] + 4);
    ARG(1) = ARG(0) << 4;
    ARG(0) <<= 2;
    c->r[16] = c->r[20] + ARG(1) + ARG(0);
    c->r[18] = 0x08A37B44u;
    c->r[17] = 0;
    do {
        ARG(0) = *H(c->r[16]);
        ARG(1) = (int32_t)ARG(0) < 15;
        c->r[16] += 2;
        if (ARG(1) == 0) {
            ARG(0) = *W((ARG(0) << 2) + c->r[18]);
            ARG(3) = (c->r[17] << 4) + 0x18;
            ARG(1) = 1; ARG(2) = 0xB0; c->r[8] = 0xB;
            f_0880A6CC(c);
        }
        c->r[17] = (c->r[17] + 1) & 0xFF;
        ARG(0) = (int32_t)c->r[17] < 7;
    } while (ARG(0) != 0);
    for (int k = 0; k < 8; k++) c->r[16 + k] = *W(c->r[29] + 32 + 4 * k);
    c->r[30] = *W(c->r[29] + 64);
    c->r[31] = *W(c->r[29] + 68);
    c->r[29] += 0x50;
}

/* (pad, cursor, last): the menu cursor, its timer at 0x08B02E2C. */
SFA_FUNC(088C01F4, menu_cursor_2e2c) {
    static const uint32_t b[2] = { 0x088C0284u, 0x088C02BCu };
    menu_cursor_at(c, 0x08B02E2Cu, b);
}

/* (pad, cursor, last): the same with its timer at 0x08B02E3C. */
SFA_FUNC(088C1608, menu_cursor_2e3c) {
    static const uint32_t b[2] = { 0x088C1698u, 0x088C16D0u };
    menu_cursor_at(c, 0x08B02E3Cu, b);
}

/* (pad, cursor, last): the same with its timer at 0x08B02E4C. */
SFA_FUNC(088C33DC, menu_cursor_2e4c) {
    static const uint32_t b[2] = { 0x088C346Cu, 0x088C34A4u };
    menu_cursor_at(c, 0x08B02E4Cu, b);
}

/* (object): the cursor marker, at the left edge for look 0x15. */
SFA_FUNC(088C062C, cursor_marker_setup_15) {
    cursor_marker_at(c, 0x15, 0x088C0724u);
}

/* (object): the same at the left edge for look 0x19. */
SFA_FUNC(088C38EC, cursor_marker_setup_19) {
    cursor_marker_at(c, 0x19, 0x088C39E4u);
}



void f_0880AEA8(Cpu *c);

/* (object): the same as 0x088C062C (batch 473): the cursor marker by its look +3, 0xB9 at (0x94, -)
 * set first and kept for look 4. */
SFA_FUNC(088C1A40, cursor_marker_setup_b9) {
    frame_ra_in_at(c, 0x30, 32);
    ARG(1) = *B(ARG(0) + 4) + 1;
    *H(ARG(0) + 38) = 0;
    *B(ARG(0) + 4) = (uint8_t)ARG(1);
    *B(ARG(0) + 11) = 0;
    *B(ARG(0) + 15) = 0;
    *B(ARG(0) + 14) = 0;
    *B(ARG(0) + 9) = 0;
    ARG(3) = 1;
    *B(ARG(0) + 12) = 0xFF;
    *B(ARG(0) + 13) = 1;
    *H(ARG(0) + 24) = 7;
    *H(ARG(0) + 84) = 0xB9;
    *H(ARG(0) + 18) = 0x94;
    ARG(2) = *B(ARG(0) + 3);
    ARG(1) = 3;
    if (ARG(2) == 3) {
        *H(ARG(0) + 84) = 0xB8; *H(ARG(0) + 18) = 0xA0; *H(ARG(0) + 22) = 0xD0;
    } else if (ARG(2) == 4) {
        *H(ARG(0) + 18) = 0xA0; *H(ARG(0) + 22) = 0x40;
    } else if (ARG(2) == 0x15) {
        *H(ARG(0) + 84) = 0xB7; *H(ARG(0) + 22) = 0xCC; *H(ARG(0) + 18) = 2;
    } else {
        *H(ARG(0) + 84) = 0xB7; *H(ARG(0) + 22) = 0xCC; *H(ARG(0) + 18) = 0x174;
        *B(ARG(0) + 11) = (uint8_t)ARG(3);
    }
    *H(ARG(0) + 86) = 0x12;
    *W(ARG(0) + 148) = ARG(1);
    *W(ARG(0) + 164) = 0;
    ARG(1) = *W(0x092D9E00u + 72);
    ARG(0) = 0; ARG(2) = 0; ARG(3) = 0; c->r[8] = 0x10;
    call(c, f_0880AEA8, 0x088C1B40u);
    frame_out_at(c, 0x30, 32);
}

/* (obj): for the looks +3 of 5..12 the jump table at 0x089FFDF8 gives +13 and +84 = the half +4 / +6 (by
 * the side +8) of 0x08B02E2C + the look less 5 or 9, wrapped by 38, + 0xC6; other looks and sides are
 * just the look + 0xC6. */
SFA_FUNC(088C08D4, label_by_look_2e2c) {
    ARG(2) = *B(ARG(0) + 3);
    ARG(1) = ARG(2) - 5;
    ARG(3) = ARG(1) < 8u;
    uint32_t t0 = set_reg(c, R_T0, ARG(1));
    if (ARG(3) != 0) {
        ARG(1) = 0x08B02E2Cu;
        t0 = set_reg(c, R_T0, t0 << 2);
        uint32_t target = set_reg(c, R_AT, *W(0x08A00000u + t0 - 520));
        ARG(3) = (uint32_t)S16(ARG(1) + 8);
        uint32_t less;
        switch (target) {
        case 0x088C0908u: less = 5; break;
        case 0x088C0984u: less = 9; break;
        default:
            rt_bad_jump(c, target, 0x088C0900u);
            return;
        }
        set_reg(c, R_T0, 1);
        if (ARG(3) == 0 || ARG(3) == 1) {
            int second = ARG(3) != 0;
            ARG(3) = less == 5 ? (second ? 2 : 5) : (second ? 7 : 1);
            *B(ARG(0) + 13) = (uint8_t)ARG(3);
            ARG(1) = (uint32_t)S16(ARG(1) + (second ? 6 : 4)) + ARG(2);
            ARG(2) = (ARG(1) - less) & 0xFF;
            ARG(1) = (int32_t)ARG(2) < 38;
            if (ARG(1) == 0) ARG(2) = (ARG(2) - 38) & 0xFF;
        } else {
        }
    }
    ARG(1) = ARG(2) + 0xC6;
    *H(ARG(0) + 84) = (uint16_t)ARG(1);
}



void f_0880A6CC(Cpu *c);

/* (tail, s3..s6 the four texts, s2 the line, s7 the third line's number, s0 the row offset, fp the
 * rows): the four lines (x 0x68, y 0x98..0xC8; lit (0xB) for lines 9, s7 and 0xB), then the row of seven
 * halves at fp + s0: each from 15 up drawn by its text of 0x08A37B44 at (0xB0, 0x18 + 16 per entry);
 * then s0..s7, fp and ra back from +36 and the 0x50 frame gone. */
SFA_FUNC(088B7778, menu_four_lines_seven_tail) {
    ARG(0) = c->r[19]; ARG(1) = 1; ARG(2) = 0x68; ARG(3) = 0x98; c->r[8] = 0xA;
    call(c, f_0880A6CC, 0x088B7790u);
    ARG(0) = c->r[20]; ARG(1) = 1; ARG(2) = 0x68; ARG(3) = 0xA8;
    if (c->r[18] == 9) { c->r[8] = 0xB; }
    else { c->r[8] = 0xA; }
    call(c, f_0880A6CC, 0x088B7898u);
    ARG(0) = c->r[21]; ARG(1) = 1; ARG(2) = 0x68; ARG(3) = 0xB8;
    if (c->r[18] == c->r[23]) { c->r[8] = 0xB; }
    else { c->r[8] = 0xA; }
    f_0880A6CC(c);
    ARG(0) = c->r[22]; ARG(1) = 1; ARG(2) = 0x68; ARG(3) = 0xC8;
    if (c->r[18] == 0xB) { c->r[8] = 0xB; }
    else { c->r[8] = 0xA; }
    f_0880A6CC(c);
    c->r[30] += c->r[16];
    c->r[17] = 0x08A37B44u;
    c->r[16] = 0;
    do {
        ARG(0) = *H(c->r[30]);
        ARG(1) = (int32_t)ARG(0) < 15;
        c->r[30] += 2;
        if (ARG(1) == 0) {
            ARG(0) = *W((ARG(0) << 2) + c->r[17]);
            ARG(3) = (c->r[16] << 4) + 0x18;
            ARG(1) = 1; ARG(2) = 0xB0; c->r[8] = 0xB;
            f_0880A6CC(c);
        }
        c->r[16] = (c->r[16] + 1) & 0xFF;
        ARG(0) = (int32_t)c->r[16] < 7;
    } while (ARG(0) != 0);
    for (int k = 0; k < 8; k++) c->r[16 + k] = *W(c->r[29] + 36 + 4 * k);
    c->r[30] = *W(c->r[29] + 68);
    c->r[31] = *W(c->r[29] + 72);
    c->r[29] += 0x50;
}

/* (marker): for cursor 0..3 (+20 of 0x08B02E4C) its frame +84 from the bytes of 0x08A3C482 (two per
 * cursor, the second for look +3 1) and x +18 from 0x08A3C49C (+2 for look 1, else +4; 0x20 less for
 * cursor 3 look 1); other cursors leave it. */
SFA_FUNC(088C3734, marker_by_cursor) {
    ARG(1) = (uint32_t)S16(0x08B02E4Cu + 20);
    ARG(2) = (int32_t)ARG(1) < 2;
    int32_t k = (int32_t)ARG(1);
    ARG(2) = k < 3;
    if (k < 0) return;
    if (k > 3) { ARG(1) = 0; return; }
    ARG(2) = 0x08A3C482u;
    ARG(1) = 0x08A3C49Cu;
    int one = *B(ARG(0) + 3) == 1;

    *H(ARG(0) + 84) = (uint16_t)(*B(ARG(2) + 1 + 2 * (uint32_t)k + (one ? 1 : 0)) & 0xFF);
    ARG(1) = (uint32_t)S16(ARG(1) + (one ? 2 : 4));
    if (one && k == 3) ARG(1) -= 0x20;
    *H(ARG(0) + 18) = (uint16_t)ARG(1);
}



void f_0880A6CC(Cpu *c);

/* (window): the next step (+128), shown (layer 7, frame 0x12) with its place from the +92 pair of
 * 0x08A3B178 and size/scroll from its 16-byte row of 0x08A3B120; the current one (+3 of 0x08E75910)
 * bright (0xFF, slightly bigger, +56 clear), the others dim (0x80, +136 0x80); +138 set. */
SFA_FUNC(088BFDD8, menu_window_by_92) {
    *B(ARG(0) + 128) = (uint8_t)(*B(ARG(0) + 128) + 1);
    ARG(2) = 1;
    *B(ARG(0) + 93) = 1;
    *B(ARG(0) + 55) = 7;
    *B(ARG(0) + 56) = 1;
    *B(ARG(0) + 1) = 1;
    ARG(1) = *B(ARG(0) + 92);
    *B(ARG(0) + 3) = 0;
    *B(ARG(0) + 89) = 1;
    *B(ARG(0) + 54) = 0x12;
    *B(ARG(0) + 88) = 1;
    ARG(2) = (ARG(1) << 2) + 0x08A3B178u;
    *H(ARG(0) + 6) = *H(ARG(2));
    *H(ARG(0) + 10) = *H(ARG(2) + 2);
    *B(ARG(0) + 136) = 0xFF;
    ARG(2) = (ARG(1) << 4) + 0x08A3B120u;
    *H(ARG(0) + 12) = 0;
    *H(ARG(0) + 24) = 0;
    *H(ARG(0) + 14) = *H(ARG(2));
    *H(ARG(0) + 26) = *H(ARG(2) + 2);
    *W(ARG(0) + 60) = *W(ARG(2) + 4);
    *H(ARG(0) + 64) = *H(ARG(2) + 8);
    *H(ARG(0) + 76) = *H(ARG(2) + 10);
    *H(ARG(0) + 66) = *H(ARG(2) + 12);
    ARG(3) = *H(ARG(2) + 14);
    *H(ARG(0) + 78) = (uint16_t)ARG(3);
    c->r[8] = 0x08E70000u;
    ARG(3) = 0x08E75910u;
    ARG(2) = (uint32_t)S8(ARG(3) + 2 + 1);
    if (ARG(2) == ARG(1)) {
        *B(ARG(0) + 56) = 0;
        *H(ARG(0) + 12) = 0xFFFC;
        *H(ARG(0) + 24) = 0xFFFC;
        *H(ARG(0) + 14) = 0xC8;
        *H(ARG(0) + 26) = 0x48;
        ARG(1) = 0xFF;
    } else {
        *B(ARG(0) + 136) = 0x80;
        *H(ARG(0) + 12) = 0;
        *H(ARG(0) + 24) = 0;
        *H(ARG(0) + 14) = 0xC0;
        *H(ARG(0) + 26) = 0x40;
        ARG(1) = 0x80;
    }
    for (int k = 0; k < 4; k++) {
        *B(ARG(0) + 36 + k) = (uint8_t)ARG(1);
        *B(ARG(0) + 42 + k) = (uint8_t)ARG(1);
        *B(ARG(0) + 48 + k) = (uint8_t)ARG(1);
    }
    ARG(2) = 1;
    *B(ARG(0) + 138) = 1;
}

/* (tail, s3, s5..s7 the texts, s1 the line, fp the third line's number, s2 the slot, s4 the rows): the
 * four lines (x 0x68, y 0x98..0xC8; lit for lines 9, fp and 0xB), then the slot's (+4) 20-byte row of
 * seven halves: each from 15 up drawn by its text of 0x08A37B44 at (0xB0, 0x18 + 16 per entry); then
 * s0..s7, fp and ra back from +32 and the 0x50 frame gone. */
SFA_FUNC(088B99B0, menu_four_lines_seven_tail_b) {
    ARG(0) = c->r[19]; ARG(1) = 1; ARG(2) = 0x68; ARG(3) = 0x98; c->r[8] = 0xA;
    call(c, f_0880A6CC, 0x088B99C8u);
    ARG(0) = c->r[21]; ARG(1) = 1; ARG(2) = 0x68; ARG(3) = 0xA8;
    if (c->r[17] == 9) { c->r[8] = 0xB; }
    else { c->r[8] = 0xA; }
    call(c, f_0880A6CC, 0x088B9AECu);
    ARG(0) = c->r[22]; ARG(1) = 1; ARG(2) = 0x68; ARG(3) = 0xB8;
    if (c->r[17] == c->r[30]) { c->r[8] = 0xB; }
    else { c->r[8] = 0xA; }
    f_0880A6CC(c);
    ARG(0) = c->r[23]; ARG(1) = 1; ARG(2) = 0x68; ARG(3) = 0xC8;
    if (c->r[17] == 0xB) { c->r[8] = 0xB; }
    else { c->r[8] = 0xA; }
    f_0880A6CC(c);
    ARG(0) = (uint32_t)S8(c->r[18] + 4);
    ARG(1) = ARG(0) << 4;
    ARG(0) <<= 2;
    c->r[16] = c->r[20] + ARG(1) + ARG(0);
    c->r[18] = 0x08A37B44u;
    c->r[17] = 0;
    do {
        ARG(0) = *H(c->r[16]);
        ARG(1) = (int32_t)ARG(0) < 15;
        c->r[16] += 2;
        if (ARG(1) == 0) {
            ARG(0) = *W((ARG(0) << 2) + c->r[18]);
            ARG(3) = (c->r[17] << 4) + 0x18;
            ARG(1) = 1; ARG(2) = 0xB0; c->r[8] = 0xB;
            f_0880A6CC(c);
        }
        c->r[17] = (c->r[17] + 1) & 0xFF;
        ARG(0) = (int32_t)c->r[17] < 7;
    } while (ARG(0) != 0);
    for (int k = 0; k < 8; k++) c->r[16 + k] = *W(c->r[29] + 32 + 4 * k);
    c->r[30] = *W(c->r[29] + 64);
    c->r[31] = *W(c->r[29] + 68);
    c->r[29] += 0x50;
}



void f_0880A6CC(Cpu *c);
void f_0887C4CC(Cpu *c);
void f_088B8C08(Cpu *c);
void f_088B99B0(Cpu *c);
void f_088B8C08(Cpu *c);

/* (pad, index, last): r2 the index moved by the pad (copied to the frame), wrapping 0..last: a press
 * up (8) / down (4) one back / on (sound 0x38, the repeat timer, the half at timer, 20), a hold (+4
 * word) the same each time the timer runs out (then 6) (s0..s2 and ra kept at +104, 0x80 frame); ra
 * the four sound calls' returns (press back / on, hold back / on). */
static void index_by_pad_repeat_h(Cpu *c, gaddr timer, const uint32_t ra[4]) {
    c->r[29] -= 0x80;
    *W(c->r[29] + 108) = c->r[17];
    c->r[17] = ARG(2) << 24;
    for (int k = 0; k < 11; k++) *W(c->r[29] + 60 + 4 * k) = *W(ARG(0) + 4 * (uint32_t)k);
    ARG(0) = *W(c->r[29] + 72);
    c->r[17] = (uint32_t)((int32_t)c->r[17] >> 24);
    ARG(2) = ARG(0) & 8;
    *W(c->r[29] + 104) = c->r[16];
    *W(c->r[29] + 112) = c->r[18];
    *W(c->r[29] + 116) = c->r[31];
    c->r[16] = ARG(1);
    if (ARG(2) != 0) {
        ARG(0) = 0; ARG(1) = 0x38; ARG(2) = 0xC0;
        c->r[31] = ra[0]; f_0887C4CC(c);
        ARG(0) = 0x14;
        ARG(1) = 0x08B00000u;
        c->r[16] -= 1;
        *H(timer) = 0x14;
        if ((int32_t)c->r[16] < 0) c->r[16] = c->r[17];
    } else if ((ARG(0) & 4) != 0) {
        ARG(0) = 0; ARG(1) = 0x38; ARG(2) = 0xC0;
        c->r[31] = ra[1]; f_0887C4CC(c);
        ARG(0) = 0x14;
        ARG(1) = 0x08B00000u;
        c->r[16] += 1;
        *H(timer) = 0x14;
        ARG(0) = (int32_t)c->r[17] < (int32_t)c->r[16];
        if (ARG(0) != 0) c->r[16] = 0;
    } else {
        ARG(0) = *W(c->r[29] + 64);
        ARG(1) = ARG(0) & 8;
        int back = ARG(1) != 0;
        ARG(0) &= 4;
        if (back || ARG(0) != 0) {
            c->r[18] = 0x08B00000u;
            ARG(0) = (uint32_t)S16(timer) - 1;
            ARG(1) = ARG(0) << 16;
            *H(timer) = (uint16_t)ARG(0);
            ARG(0) = (uint32_t)((int32_t)ARG(1) >> 16);
            int due = (int32_t)ARG(0) < 0;
            ARG(0) = 0;
            if (due) {
                ARG(1) = 0x38; ARG(2) = 0xC0;
                c->r[31] = back ? ra[2] : ra[3]; f_0887C4CC(c);
                ARG(0) = 6;
                if (back) {
                    c->r[16] -= 1;
                    *H(timer) = 6;
                    if ((int32_t)c->r[16] < 0) c->r[16] = c->r[17];
                } else {
                    c->r[16] += 1;
                    *H(timer) = 6;
                    ARG(0) = (int32_t)c->r[17] < (int32_t)c->r[16];
                    if (ARG(0) != 0) c->r[16] = 0;
                }
            }
        } else {
            c->r[18] = 0x08B00000u;
        }
    }
    RETURN(c->r[16]);
    c->r[16] = *W(c->r[29] + 104);
    c->r[17] = *W(c->r[29] + 108);
    c->r[18] = *W(c->r[29] + 112);
    c->r[31] = *W(c->r[29] + 116);
    c->r[29] += 0x80;
}

/* The character slot for 0x088C0B70: (the cursor half + look - base) wrapped by 38, its 20-byte row
 * of 0x08A05AA8 at col. */
static uint32_t slot_char(Cpu *c, gaddr cursor, uint32_t base, uint32_t col) {
    ARG(1) = (uint32_t)S16(cursor);
    ARG(3) = 0x08A00000u;
    ARG(1) = (ARG(1) + ARG(2) - base) & 0xFF;
    c->r[8] = (int32_t)ARG(1) < 38;
    ARG(2) = ARG(3) + 0x5AA8;
    if (c->r[8] == 0) ARG(1) = (ARG(1) - 38) & 0xFF;
    ARG(3) = ARG(1) << 4;
    ARG(1) = ARG(3) + (ARG(1) << 2) + ARG(2);
    return (uint32_t)S8(ARG(1) + col) & 0xFF;
}

/* (pad, index, last): as index_by_pad_repeat_h with a byte timer at timer (as 0x0883DB08, batch
 * 476). */
static void index_by_pad_repeat_b(Cpu *c, gaddr timer, const uint32_t ra[4]) {
    c->r[29] -= 0x80;
    *W(c->r[29] + 108) = c->r[17];
    c->r[17] = ARG(2) << 24;
    for (int k = 0; k < 11; k++) *W(c->r[29] + 60 + 4 * k) = *W(ARG(0) + 4 * (uint32_t)k);
    ARG(0) = *W(c->r[29] + 72);
    c->r[17] = (uint32_t)((int32_t)c->r[17] >> 24);
    ARG(2) = ARG(0) & 8;
    *W(c->r[29] + 104) = c->r[16];
    *W(c->r[29] + 112) = c->r[18];
    *W(c->r[29] + 116) = c->r[31];
    c->r[16] = ARG(1);
    if (ARG(2) != 0) {
        ARG(0) = 0; ARG(1) = 0x38; ARG(2) = 0xC0;
        c->r[31] = ra[0]; f_0887C4CC(c);
        ARG(1) = timer - 6;
        ARG(0) = 0x14;
        c->r[16] -= 1;
        *B(timer) = 0x14;
        if ((int32_t)c->r[16] < 0) c->r[16] = c->r[17];
    } else if ((ARG(0) & 4) != 0) {
        ARG(0) = 0; ARG(1) = 0x38; ARG(2) = 0xC0;
        c->r[31] = ra[1]; f_0887C4CC(c);
        ARG(1) = timer - 6;
        ARG(0) = 0x14;
        c->r[16] += 1;
        *B(timer) = 0x14;
        ARG(0) = (int32_t)c->r[17] < (int32_t)c->r[16];
        if (ARG(0) != 0) c->r[16] = 0;
    } else {
        ARG(0) = *W(c->r[29] + 64);
        ARG(1) = ARG(0) & 8;
        int back = ARG(1) != 0;
        ARG(0) &= 4;
        c->r[18] = 0x08B00000u;
        if (back || ARG(0) != 0) {
            c->r[18] = timer - 6;
            ARG(0) = (uint32_t)S8(timer) - 1;
            ARG(1) = ARG(0) << 24;
            *B(timer) = (uint8_t)ARG(0);
            ARG(0) = (uint32_t)((int32_t)ARG(1) >> 24);
            int due = (int32_t)ARG(0) < 0;
            ARG(0) = 0;
            if (due) {
                ARG(1) = 0x38; ARG(2) = 0xC0;
                c->r[31] = back ? ra[2] : ra[3]; f_0887C4CC(c);
                ARG(0) = 6;
                if (back) {
                    c->r[16] -= 1;
                    *B(timer) = 6;
                    if ((int32_t)c->r[16] < 0) c->r[16] = c->r[17];
                } else {
                    c->r[16] += 1;
                    *B(timer) = 6;
                    ARG(0) = (int32_t)c->r[17] < (int32_t)c->r[16];
                    if (ARG(0) != 0) c->r[16] = 0;
                }
            }
        }
    }
    RETURN(c->r[16]);
    c->r[16] = *W(c->r[29] + 104);
    c->r[17] = *W(c->r[29] + 108);
    c->r[18] = *W(c->r[29] + 112);
    c->r[31] = *W(c->r[29] + 116);
    c->r[29] += 0x80;
}

/* The four-lines menu's end from its third line (as 0x088B99B0, batch 476, from 0x088B99CC). */
static void four_lines_from_third(Cpu *c) {
    ARG(0) = c->r[21]; ARG(1) = 1; ARG(2) = 0x68; ARG(3) = 0xA8;
    if (c->r[17] == 9) { c->r[8] = 0xB; }
    else { c->r[8] = 0xA; }
    f_0880A6CC(c);
    ARG(0) = c->r[22]; ARG(1) = 1; ARG(2) = 0x68; ARG(3) = 0xB8;
    if (c->r[17] == c->r[30]) { c->r[8] = 0xB; }
    else { c->r[8] = 0xA; }
    f_0880A6CC(c);
    ARG(0) = c->r[23]; ARG(1) = 1; ARG(2) = 0x68; ARG(3) = 0xC8;
    if (c->r[17] == 0xB) { c->r[8] = 0xB; }
    else { c->r[8] = 0xA; }
    f_0880A6CC(c);
    ARG(0) = (uint32_t)S8(c->r[18] + 4);
    ARG(1) = ARG(0) << 4;
    ARG(0) <<= 2;
    c->r[16] = c->r[20] + ARG(1) + ARG(0);
    c->r[18] = 0x08A37B44u;
    c->r[17] = 0;
    do {
        ARG(0) = *H(c->r[16]);
        ARG(1) = (int32_t)ARG(0) < 15;
        c->r[16] += 2;
        if (ARG(1) == 0) {
            ARG(0) = *W((ARG(0) << 2) + c->r[18]);
            ARG(3) = (c->r[17] << 4) + 0x18;
            ARG(1) = 1; ARG(2) = 0xB0; c->r[8] = 0xB;
            f_0880A6CC(c);
        }
        c->r[17] = (c->r[17] + 1) & 0xFF;
        ARG(0) = (int32_t)c->r[17] < 7;
    } while (ARG(0) != 0);
    for (int k = 0; k < 8; k++) c->r[16 + k] = *W(c->r[29] + 32 + 4 * k);
    c->r[30] = *W(c->r[29] + 64);
    c->r[31] = *W(c->r[29] + 68);
    c->r[29] += 0x50;
}

/* The stats page from its second label (0x088B8C08 after its first). */
static void stats_page_from_second(Cpu *c) {
    ARG(0) = 0xB;
    int lit = c->r[18] == ARG(0);
    ARG(0) = *W(c->r[29] + 48); ARG(1) = 1; ARG(2) = 0x30; ARG(3) = 0xC6; c->r[8] = lit ? 0xB : 0xA;
    c->r[31] = lit ? 0x088B8C44u : 0x088B8C60u; f_0880A6CC(c);
    ARG(0) = (uint32_t)S8(c->r[21] + 47);
    ARG(1) = 0x08A30000u;
    if (ARG(0) != c->r[16]) {
        ARG(0) = *W((ARG(0) << 2) + 0x08A379C0u);
        ARG(1) = 1; ARG(2) = 0xA0; ARG(3) = 0x2F; c->r[8] = 0xB;
        f_0880A6CC(c);
    }
    static const struct { uint32_t table; uint8_t y; uint32_t back; } T[4] = {
        { 0x08A379D0u, 0x3E, 0x088B8CBCu }, { 0x08A379DCu, 0x5C, 0x088B8CF0u },
        { 0x08A37AE4u, 0x6B, 0x088B8D1Cu }, { 0x08A37AECu, 0x7A, 0x088B8D50u } };
    for (int k = 0; k < 4; k++) {
        if (k == 0) ARG(0) = (uint32_t)S8(c->r[21] + 76);
        else if (k == 1) ARG(0) = (uint32_t)S8(0x08B02E0Cu + 1);
        else if (k == 2) ARG(0) = (uint32_t)S8(c->r[21] + 119);
        else { c->r[16] = 0x08A058A0u; ARG(0) = (uint32_t)S8(c->r[16] + 516); }
        ARG(0) = *W((ARG(0) << 2) + T[k].table);
        ARG(1) = 1; ARG(2) = 0xA0; ARG(3) = T[k].y; c->r[8] = 0xB;
        c->r[31] = T[k].back; f_0880A6CC(c);
    }
    ARG(0) = *W(((uint32_t)*B(c->r[16] + 511) << 2) + 0x08A37B34u);
    ARG(1) = 1; ARG(2) = 0xA0; ARG(3) = 0x8A; c->r[8] = 0xB;
    f_0880A6CC(c);
    c->r[16] = 0x08A37AF4u;
    ARG(0) = *W(((uint32_t)S8(c->r[21] + 187) << 2) + c->r[16]);
    ARG(1) = 1; ARG(2) = 0xA0; ARG(3) = 0x99; c->r[8] = 0xB;
    f_0880A6CC(c);
    ARG(0) = *W(((uint32_t)S8(c->r[21] + 188) << 2) + c->r[16]);
    ARG(1) = 1; ARG(2) = 0xA0; ARG(3) = 0xA8; c->r[8] = 0xB;
    f_0880A6CC(c);
    for (int k = 0; k < 8; k++) c->r[16 + k] = *W(c->r[29] + 52 + 4 * k);
    c->r[30] = *W(c->r[29] + 84);
    c->r[31] = *W(c->r[29] + 88);
    c->r[29] += 0x60;
}

/* The stats page's labels from line k (the label at +32 + 4 * line of the frame, at y 0x8A + 15 *
 * line, lit for menu line 7 + line), then the rest from the fifth (as 0x088B8C08). */
static void stats_labels_from(Cpu *c, int k) {
    static const uint32_t lit_ra[4] = { 0x088B8B34u, 0x088B8B78u, 0x088B8BBCu, 0x088B8C00u };
    static const uint32_t dim_ra[4] = { 0x088B8B54u, 0x088B8B98u, 0x088B8BDCu, 0x088B8C20u };
    for (int j = k; j < 4; j++) {
        ARG(0) = 7 + (uint32_t)j;
        int lit = c->r[18] == ARG(0);
        ARG(0) = *W(c->r[29] + 32 + 4 * (uint32_t)j);
        ARG(1) = 1; ARG(2) = 0x30; ARG(3) = 0x8A + 15 * (uint32_t)j; c->r[8] = lit ? 0xB : 0xA;
        c->r[31] = lit ? lit_ra[j] : dim_ra[j]; f_0880A6CC(c);
    }
    stats_page_from_second(c);
}

SFA_FUNC(088BF988, index_by_pad_repeat_2e2a) {
    static const uint32_t ra[4] = { 0x088BFA1Cu, 0x088BFA50u, 0x088BFAB0u, 0x088BFAF8u };
    index_by_pad_repeat_h(c, 0x08B02E2Au, ra);
}

/* The same with the timer half at 0x08B02E2E. */
SFA_FUNC(088C003C, index_by_pad_repeat_2e2e) {
    static const uint32_t ra[4] = { 0x088C00D0u, 0x088C0108u, 0x088C0170u, 0x088C01BCu };
    index_by_pad_repeat_h(c, 0x08B02E2Eu, ra);
}

/* The same with the timer half at 0x08B02E3E. */
SFA_FUNC(088C1450, index_by_pad_repeat_2e3e) {
    static const uint32_t ra[4] = { 0x088C14E4u, 0x088C151Cu, 0x088C1584u, 0x088C15D0u };
    index_by_pad_repeat_h(c, 0x08B02E3Eu, ra);
}

/* (portrait): looks 13..20 (+3) show the character under the select cursor (0x08B02E2C: +8 the side,
 * +4 / +6 its cursors) through the 0x089FFE18 table (13.. / 17.. bases); its +84 frame (0x08ACCC60 +
 * 0x80) and +11 facing (0x08ACCC8A) by it. */
SFA_FUNC(088C0B70, portrait_by_cursor) {
    uint32_t at = get_reg(c, R_AT), t0 = get_reg(c, R_T0);
    ARG(2) = *B(ARG(0) + 3);
    ARG(1) = ARG(2) - 13;
    ARG(3) = ARG(1) < 8u;
    t0 = set_reg(c, R_T0, ARG(1));
    if (ARG(3) != 0) {
        ARG(1) = 0x08B02E2Cu;
        t0 = set_reg(c, R_T0, t0 << 2);
        at = set_reg(c, R_AT, *W(0x08A00000u + t0 - 488));
        uint32_t t = at;
        ARG(3) = (uint32_t)S16(ARG(1) + 8);
        switch (t) {
        case 0x088C0BA4u:
            if (ARG(3) == 0) ARG(1) = slot_char(c, 0x08B02E30u, 13, 768);
            else if (ARG(3) == 1) ARG(1) = slot_char(c, 0x08B02E32u, 13, 4568);
            else t0 = set_reg(c, R_T0, 1);
            break;
        case 0x088C0C3Cu:
            if (ARG(3) == 0) ARG(1) = slot_char(c, 0x08B02E30u, 17, 8);
            else if (ARG(3) == 1) ARG(1) = slot_char(c, 0x08B02E32u, 17, 1528);
            else t0 = set_reg(c, R_T0, 1);
            break;
        default:
            rt_bad_jump(c, t, 0x088C0B9Cu);
            return;
        }
    }
    ARG(2) = 0x08AD0000u;
    ARG(2) = *B(ARG(1) + 0x08ACCC60u);
    ARG(2) += 0x80;
    *H(ARG(0) + 84) = (uint16_t)ARG(2);
    ARG(2) = 0x08ACCC8Au;
    ARG(1) = *B(ARG(1) + ARG(2));
    *B(ARG(0) + 11) = (uint8_t)ARG(1);
}

/* The same with the timer half at 0x08B02E4E. */
SFA_FUNC(088C3224, index_by_pad_repeat_2e4e) {
    static const uint32_t ra[4] = { 0x088C32B8u, 0x088C32F0u, 0x088C3358u, 0x088C33A4u };
    index_by_pad_repeat_h(c, 0x08B02E4Eu, ra);
}

/* The same with the byte timer at 0x08B02E76. */
SFA_FUNC(088CD2D8, index_by_pad_repeat_2e76) {
    static const uint32_t ra[4] = { 0x088CD36Cu, 0x088CD3A4u, 0x088CD40Cu, 0x088CD458u };
    index_by_pad_repeat_b(c, 0x08B02E76u, ra);
}

/* (tail): the menu's five lines from y 0x88: s0's line dim, then s3's lit for line 8 (else
 * 0x088B99B0 draws it and the rest) and the rest as 0x088B99B0 from its third line. */
SFA_FUNC(088B996C, menu_five_lines_tail) {
    ARG(0) = c->r[16]; ARG(1) = 1; ARG(2) = 0x68; ARG(3) = 0x88; c->r[8] = 0xA;
    call(c, f_0880A6CC, 0x088B9984u);
    ARG(0) = 8;
    if (c->r[17] != ARG(0)) {
        ARG(0) = c->r[19];
        f_088B99B0(c);
        return;
    }
    ARG(0) = c->r[19]; ARG(1) = 1; ARG(2) = 0x68; ARG(3) = 0x98; c->r[8] = 0xB;
    call(c, f_0880A6CC, 0x088B99A8u);
    ARG(0) = 9;
    four_lines_from_third(c);
}

/* (tail, s5 the fighter, s2 the line, s0 the 'none' look, the two texts at +44 / +48 of the frame):
 * the stats page: its two labels (the second lit on line 0xB) and the fighter's values (+47 unless
 * none, +76, +1 of 0x08B02E0C, +119, +516 / +511 of 0x08A058A0, +187, +188) from their text tables
 * (0x08A379C0..0x08A37B34) at x 0xA0; then s0..s7, fp and ra back from +52 and the 0x60 frame gone. */
SFA_FUNC(088B8C08, stats_page_tail) {
    ARG(0) = *W(c->r[29] + 44); ARG(1) = 1; ARG(2) = 0x30; ARG(3) = 0xB7; c->r[8] = 0xA;
    call(c, f_0880A6CC, 0x088B8C20u);
    stats_page_from_second(c);
}

/* (tail): the stats page from its first label (+40 of the frame) dim, the second (+44) lit for line
 * 0xA (else 0x088B8C08 draws it and the rest), then the rest as 0x088B8C08. */
SFA_FUNC(088B8BC4, stats_page_tail_a) {
    ARG(0) = *W(c->r[29] + 40); ARG(1) = 1; ARG(2) = 0x30; ARG(3) = 0xA8; c->r[8] = 0xA;
    call(c, f_0880A6CC, 0x088B8BDCu);
    ARG(0) = 0xA;
    if (c->r[18] != ARG(0)) {
        ARG(0) = *W(c->r[29] + 44);
        f_088B8C08(c);
        return;
    }
    ARG(0) = *W(c->r[29] + 44); ARG(1) = 1; ARG(2) = 0x30; ARG(3) = 0xB7; c->r[8] = 0xB;
    call(c, f_0880A6CC, 0x088B8C00u);
    stats_page_from_second(c);
}

/* (tail): the stats page from its first label (+32 of the frame, line 7 never lit). */
SFA_FUNC(088B8B3C, stats_page_tail_c) {
    ARG(0) = *W(c->r[29] + 32); ARG(1) = 1; ARG(2) = 0x30; ARG(3) = 0x8A; c->r[8] = 0xA;
    call(c, f_0880A6CC, 0x088B8B54u);
    stats_labels_from(c, 1);
}

/* (tail): the stats page from its second label (+36 of the frame) dim. */
SFA_FUNC(088B8B80, stats_page_tail_b) {
    ARG(0) = *W(c->r[29] + 36); ARG(1) = 1; ARG(2) = 0x30; ARG(3) = 0x99; c->r[8] = 0xA;
    call(c, f_0880A6CC, 0x088B8B98u);
    stats_labels_from(c, 2);
}

/* (tail): the stats page from its heading (fp) dim and the first label (+32 of the frame, lit for
 * line 7). */
SFA_FUNC(088B8AF8, stats_page_tail_d) {
    ARG(0) = c->r[30]; ARG(1) = 1; ARG(2) = 0x30; ARG(3) = 0x7A; c->r[8] = 0xA;
    call(c, f_0880A6CC, 0x088B8B10u);
    stats_labels_from(c, 0);
}



void f_0880A6CC(Cpu *c);
void f_088B89E8(Cpu *c);
void f_088B8A2C(Cpu *c);
void f_088B8A70(Cpu *c);
void f_088B8AB4(Cpu *c);
void f_088B8AF8(Cpu *c);
void f_088B8B3C(Cpu *c);
void f_088B89E8(Cpu *c); void f_088B8A2C(Cpu *c); void f_088B8A70(Cpu *c); void f_088B8AB4(Cpu *c);

/* One of the stats page's upper lines (x 0x30 at y), lit or dim. */
static void stats_line(Cpu *c, uint32_t text, uint32_t y, int lit, uint32_t back) {
    ARG(0) = text; ARG(1) = 1; ARG(2) = 0x30; ARG(3) = y; c->r[8] = lit ? 0xB : 0xA;
    c->r[31] = back; f_0880A6CC(c);
}

/* (tail): the stats page from its fifth line (s7, y 0x6B) dim; the heading (fp) lit for line 6 with
 * the rest dim (0x088B8B3C), else 0x088B8AF8. */
SFA_FUNC(088B8AB4, stats_page_from_line5) {
    stats_line(c, c->r[23], 0x6B, 0, 0x088B8ACCu);
    ARG(0) = 6;
    if (c->r[18] != ARG(0)) { ARG(0) = c->r[30]; f_088B8AF8(c); return; }
    stats_line(c, c->r[30], 0x7A, 1, 0x088B8AF0u);
    ARG(0) = 7;
    f_088B8B3C(c);
}

/* (tail): the stats page from its fourth line (s6, y 0x5C) dim; the fifth lit for line 5 (then
 * 0x088B8AF8), else 0x088B8AB4. */
SFA_FUNC(088B8A70, stats_page_from_line4) {
    stats_line(c, c->r[22], 0x5C, 0, 0x088B8A88u);
    ARG(0) = 5;
    if (c->r[18] != ARG(0)) { ARG(0) = c->r[23]; f_088B8AB4(c); return; }
    stats_line(c, c->r[23], 0x6B, 1, 0x088B8AACu);
    ARG(0) = 6;
    f_088B8AF8(c);
}

/* (tail): the stats page from its third line (s4, y 0x4D) dim; the fourth lit for line 4 (then
 * 0x088B8AB4), else 0x088B8A70. */
SFA_FUNC(088B8A2C, stats_page_from_line3) {
    stats_line(c, c->r[20], 0x4D, 0, 0x088B8A44u);
    ARG(0) = 4;
    if (c->r[18] != ARG(0)) { ARG(0) = c->r[22]; f_088B8A70(c); return; }
    stats_line(c, c->r[22], 0x5C, 1, 0x088B8A68u);
    ARG(0) = 5;
    f_088B8AB4(c);
}

/* (tail): the stats page from its second line (s3, y 0x3E) dim, s0 3 (the 'none' look); the third lit
 * for line 3 (then 0x088B8A70), else 0x088B8A2C. */
SFA_FUNC(088B89E8, stats_page_from_line2) {
    stats_line(c, c->r[19], 0x3E, 0, 0x088B8A00u);
    c->r[16] = 3;
    if (c->r[18] != c->r[16]) { ARG(0) = c->r[20]; f_088B8A2C(c); return; }
    stats_line(c, c->r[20], 0x4D, 1, 0x088B8A24u);
    ARG(0) = 4;
    f_088B8A70(c);
}

/* (tail): the stats page from its title (s0, y 0x2F) dim; the second line lit for line 2 (then s0 3
 * and 0x088B8A2C), else 0x088B89E8. */
SFA_FUNC(088B89A4, stats_page_from_title) {
    stats_line(c, c->r[16], 0x2F, 0, 0x088B89BCu);
    ARG(0) = 2;
    if (c->r[18] != ARG(0)) { ARG(0) = c->r[19]; f_088B89E8(c); return; }
    stats_line(c, c->r[19], 0x3E, 1, 0x088B89E0u);
    c->r[16] = 3;
    f_088B8A2C(c);
}



void f_0887C4CC(Cpu *c);

/* The grid cursor's move sound (0x0887C4CC (0, 0x38, 0xC0)). */
static void grid_beep(Cpu *c, uint32_t back) {
    ARG(0) = 0; ARG(1) = 0x38; ARG(2) = 0xC0;
    c->r[31] = back; f_0887C4CC(c);
}

/* A grid axis stepped back, wrapping below 0 to last. */
static void grid_back(Cpu *c, uint32_t at, uint32_t last) {
    ARG(0) = (uint32_t)S8(at) - 1;
    ARG(1) = ARG(0) << 24;
    *B(at) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)ARG(1) >> 24);
    int wrap = (int32_t)ARG(0) < 0;
    ARG(0) = last;
    if (wrap) *B(at) = (uint8_t)ARG(0);
}

/* A grid axis stepped on, wrapping at n to 0. */
static void grid_on(Cpu *c, uint32_t at, int32_t n) {
    ARG(0) = (uint32_t)S8(at) + 1;
    ARG(1) = ARG(0) << 24;
    *B(at) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)ARG(1) >> 24);
    ARG(0) = (int32_t)ARG(0) < n;
    if (ARG(0) == 0) *B(at) = 0;
}

/* A press: the sound, the repeat delay (0x08B02E70's +6) set to 20 and the axis stepped. */
static void grid_press(Cpu *c, uint32_t back) {
    grid_beep(c, back);
    ARG(1) = 0x08B02E70u;
    ARG(0) = 0x14;
    *B(ARG(1) + 6) = (uint8_t)ARG(0);
}

/* A hold: the repeat delay counted down; when it runs out the sound, the delay set to 6 and 1
 * returned for the axis to step. */
static int grid_hold(Cpu *c, uint32_t back) {
    c->r[17] = 0x08B02E70u;
    ARG(0) = (uint32_t)S8(c->r[17] + 6) - 1;
    ARG(1) = ARG(0) << 24;
    *B(c->r[17] + 6) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)ARG(1) >> 24);
    int wait = (int32_t)ARG(0) >= 0;
    ARG(0) = 0;
    if (wait) return 0;
    ARG(1) = 0x38; ARG(2) = 0xC0;
    c->r[31] = back; f_0887C4CC(c);
    ARG(0) = 6;
    *B(c->r[17] + 6) = (uint8_t)ARG(0);
    return 1;
}

/* (pad, grid): the 2 x 3 grid cursor: the pad's 44 bytes kept at +60 (+72 the presses, +64 the held
 * buttons); up / down (2 / 1) step the row (+7, 0..1) and right / left (8 / 4) the column (+8, 0..2),
 * a press at once and a hold after the repeat delay; one move a frame, in that order (s0, s1 and ra
 * kept at +104, 0x80 frame). */
SFA_FUNC(088CD490, grid_cursor) {
    uint32_t s0;
    frame_alloc(c, 0x80);
    ARG(2) = *W(ARG(0));
    ARG(3) = *W(ARG(0) + 4);
    set_reg(c, R_T0, *W(ARG(0) + 12));
    set_reg(c, R_T1, *W(ARG(0) + 8));
    *W(frame_at(c, 60)) = ARG(2);
    *W(frame_at(c, 64)) = ARG(3);
    ARG(2) = *W(ARG(0) + 16);
    *W(frame_at(c, 72)) = get_reg(c, R_T0);
    *W(frame_at(c, 68)) = get_reg(c, R_T1);
    ARG(3) = *W(ARG(0) + 20);
    set_reg(c, R_T0, *W(ARG(0) + 24));
    *W(frame_at(c, 76)) = ARG(2);
    ARG(2) = *W(ARG(0) + 28);
    *W(frame_at(c, 80)) = ARG(3);
    ARG(3) = *W(ARG(0) + 32);
    *W(frame_at(c, 84)) = get_reg(c, R_T0);
    set_reg(c, R_T0, *W(ARG(0) + 36));
    *W(frame_at(c, 88)) = ARG(2);
    ARG(2) = *W(ARG(0) + 40);
    *W(frame_at(c, 92)) = ARG(3);
    ARG(0) = *W(frame_at(c, 72));
    *W(frame_at(c, 96)) = get_reg(c, R_T0);
    *W(frame_at(c, 100)) = ARG(2);
    frame_keep_s(c, 104, 0);
    frame_keep_s(c, 108, 1);
    frame_keep_ra(c, 112);
    s0 = ARG(1);
    uint32_t row = s0 + 7, col = s0 + 8;
    ARG(2) = ARG(0) & 2;
    if (ARG(2) != 0) { grid_press(c, 0x088CD518u); grid_back(c, row, 1); goto out; }
    ARG(1) = ARG(0) & 1;
    if (ARG(1) != 0) { grid_press(c, 0x088CD568u); grid_on(c, row, 2); goto out; }
    ARG(1) = *W(frame_at(c, 64));
    ARG(2) = ARG(1) & 2;
    int held2 = ARG(2) != 0;
    ARG(2) = ARG(1) & 1;
    if (held2) { if (grid_hold(c, 0x088CD5DCu)) grid_back(c, row, 1); goto out; }
    int held1 = ARG(2) != 0;
    ARG(2) = ARG(0) & 8;
    if (held1) { if (grid_hold(c, 0x088CD640u)) grid_on(c, row, 2); goto out; }
    ARG(0) &= 4;
    if (ARG(2) != 0) { grid_press(c, 0x088CD688u); grid_back(c, col, 2); goto out; }
    int press4 = ARG(0) != 0;
    ARG(0) = ARG(1) & 8;
    if (press4) { grid_press(c, 0x088CD6D4u); grid_on(c, col, 3); goto out; }
    int held8 = ARG(0) != 0;
    ARG(0) = ARG(1) & 4;
    if (held8) { if (grid_hold(c, 0x088CD744u)) grid_back(c, col, 2); goto out; }
    int held4 = ARG(0) != 0;
    set_s(c, 1, 0x08B00000u);
    if (held4 && grid_hold(c, 0x088CD7A4u)) grid_on(c, col, 3);
out:
    frame_take_s(c, 104, 0);
    frame_take_s(c, 108, 1);
    frame_take_ra(c, 112);
    frame_free(c, 0x80);
}



void f_0880ABD4(Cpu *c);
void f_08814574(Cpu *c);
void f_088325DC(Cpu *c);
void f_088C08D4(Cpu *c);
void f_088C0B70(Cpu *c);
void f_088C2928(Cpu *c);
void f_088C3734(Cpu *c);

/* By the pads (0x08E75BA0's +12 | +56, bit 0x100): pressed sets the screen's step (+4) to 2, else
 * fn runs (a1 2). */
static void unless_start(Cpu *c, void (*fn)(Cpu *), uint32_t back) {
    c->r[29] -= 0x20;
    ARG(1) = 0x08E75BA0u;
    ARG(2) = *W(ARG(1) + 12);
    ARG(1) = *W(ARG(1) + 56);
    ARG(1) = (ARG(2) | ARG(1)) & 0x100;
    *W(c->r[29] + 16) = c->r[31];
    int pressed = ARG(1) != 0;
    ARG(1) = 2;
    if (pressed) *B(ARG(0) + 4) = (uint8_t)ARG(1);
    else { c->r[31] = back; fn(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (screen): leaves on 0x100, else 0x088C08D4. */
SFA_FUNC(088C0888, unless_start_08d4) { unless_start(c, f_088C08D4, 0x088C08C8u); }

/* (screen): leaves on 0x100, else 0x088C0B70. */
SFA_FUNC(088C0B24, unless_start_0b70) { unless_start(c, f_088C0B70, 0x088C0B64u); }

/* (screen): leaves on 0x100, else 0x088C2928. */
SFA_FUNC(088C1CA4, unless_start_2928) { unless_start(c, f_088C2928, 0x088C1CE4u); }

/* (screen): leaves on 0x100, else 0x088C3734. */
SFA_FUNC(088C36E8, unless_start_3734) { unless_start(c, f_088C3734, 0x088C3728u); }

/* (): unless 0x08E75910's +93 is set: slots 29..13 freed, 0x0880ABD4, and back to the mode menu. */
SFA_FUNC(088CC8A4, leave_unless_93) {
    frame_alloc(c, 0x20);
    frame_keep_s(c, 16, 0);
    gaddr s0 = set_s(c, 0, 0x08E75910u);
    ARG(0) = (uint32_t)S8(s0 + 93);
    frame_keep_ra(c, 20);
    if (ARG(0) == 0) {
        call(c, f_08814574, 0x088CC8CCu);
        call(c, f_0880ABD4, 0x088CC8D4u);
        ARG(1) = 0x092E1228u;
        ARG(0) = s0;
        call(c, f_088325DC, 0x088CC8E4u);
    }
    frame_take_s(c, 16, 0);
    frame_take_ra(c, 20);
    frame_free(c, 0x20);
}



void f_088054F0(Cpu *c);
void f_0880B6CC(Cpu *c);
void f_08819144(Cpu *c);
void f_088325DC(Cpu *c);
void f_08837690(Cpu *c);
void f_08886E18(Cpu *c);
void f_08887AFC(Cpu *c);
void f_088D2B5C(Cpu *c);

/* (): a screen's endless frame loop: its page handler (0x08E75912 into 0x08A3B100), the shared
 * passes, the end of frame, 0x08819144, 0x088D2B5C and the wait for the next frame (0x088054F0
 * (1)). It never returns. */
SFA_FUNC(088BEF70, screen_loop) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[31];
    ARG(0) = 0x08E70000u;
    for (;;) {
        ARG(0) += 0x5910;
        ARG(0) += 2;
        ARG(0) = (uint32_t)S8(ARG(0));
        ARG(1) = 0x08A3B100u;
        ARG(0) <<= 2;
        ARG(0) += ARG(1);
        ARG(0) = *W(ARG(0));
        rt_call_indirect(c, ARG(0));
        call(c, f_08886E18, 0x088BEFACu);
        call(c, f_08887AFC, 0x088BEFB4u);
        call(c, f_08837690, 0x088BEFBCu);
        call(c, f_0880B6CC, 0x088BEFC4u);
        call(c, f_08819144, 0x088BEFCCu);
        call(c, f_088D2B5C, 0x088BEFD4u);
        ARG(0) = 1; call(c, f_088054F0, 0x088BEFDCu);
        ARG(0) = 0x08E70000u;
    }
}

/* (): unless 0x08E75910's +93 is set, its 27 bytes from +2 cleared and back to the mode menu. */
SFA_FUNC(088BF254, clear_and_to_menu) {
    frame_ra_in(c);
    ARG(1) = 0x08E75910u;
    ARG(0) = (uint32_t)S8(ARG(1) + 93);
    int busy = ARG(0) != 0;
    ARG(0) = ARG(1) + 2;
    if (!busy) {
        ARG(2) = 0;
        do {
            ARG(2) = (ARG(2) + 1) << 24;
            *B(ARG(0)) = 0;
            ARG(2) = (uint32_t)((int32_t)ARG(2) >> 24);
            ARG(3) = ARG(2) < 0x1Bu;
            ARG(0) += 1;
        } while (ARG(3) != 0);
        ARG(0) = 0x092E0000u;
        ARG(2) = 0x092E1228u;
        ARG(0) = ARG(1);
        ARG(1) = ARG(2);
        call(c, f_088325DC, 0x088BF2A4u);
    }
    frame_out(c);
}



void f_088C9F94(Cpu *c);
void f_088CA240(Cpu *c);
void f_088CA4EC(Cpu *c);
void f_088CA798(Cpu *c);
void f_088CAA44(Cpu *c);
void f_088CAD58(Cpu *c);
void f_088CB06C(Cpu *c);
void f_088CB380(Cpu *c);

/* By the round's step (0x08B02E60, 0..3): a, b, cc or d; any other step does nothing. */
static void by_step4(Cpu *c, void (*a)(Cpu *), uint32_t ba, void (*b)(Cpu *), uint32_t bb,
                     void (*cc)(Cpu *), uint32_t bc, void (*d)(Cpu *), uint32_t bd) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S16(0x08B02E60u);
    *W(c->r[29] + 16) = c->r[31];
    int32_t s = (int32_t)ARG(1);
    ARG(2) = s < 2;
    if (ARG(2) != 0) {
        ARG(2) = s < 3;
        if (s == 0) { c->r[31] = ba; a(c); }
        else if (s > 0) { c->r[31] = bb; b(c); }
    } else {
        ARG(2) = s < 3;
        ARG(1) = s < 4;
        if (ARG(2) != 0) { c->r[31] = bc; cc(c); }
        else if (ARG(1) != 0) { c->r[31] = bd; d(c); }
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(088C3B94, by_step_9f94) { by_step4(c, f_088C9F94, 0x088C3BCCu, f_088CA240, 0x088C3BF8u, f_088CA4EC, 0x088C3C0Cu, f_088CA798, 0x088C3C20u); }

SFA_FUNC(088C3D9C, by_step_aa44) { by_step4(c, f_088CAA44, 0x088C3DD4u, f_088CAD58, 0x088C3E00u, f_088CB06C, 0x088C3E14u, f_088CB380, 0x088C3E28u); }



void f_08817834(Cpu *c);
void f_08822934(Cpu *c);
void f_08823304(Cpu *c);
void f_088CD7E4(Cpu *c);

/* (tail, a0 the step, s0 the screen): below 2 the step (+1) on and 0x08817834 (0, 1, or 4 with
 * 0x08A05898 set); at 2 0x08822934, 0x08823304, 0x088CD7E4 and the screen reset; s0..s2 and ra
 * restored from the 0x20 frame. */
SFA_FUNC(088CC928, screen_step_tail) {
    ARG(1) = (int32_t)ARG(0) < 2;
    if (ARG(1) != 0) {
        ARG(0) += 1;
        *B(c->r[16] + 1) = (uint8_t)ARG(0);
        ARG(0) = *W(0x08A05898u);
        int set = ARG(0) != 0;
        ARG(0) = 0;
        if (set) { ARG(1) = 4; call(c, f_08817834, 0x088CCA20u); }
        else { ARG(1) = 1; call(c, f_08817834, 0x088CCA10u); }
    } else {
        ARG(0) = (int32_t)ARG(0) < 3;
        if (ARG(0) != 0) {
            call(c, f_08822934, 0x088CCA30u);
            call(c, f_08823304, 0x088CCA38u);
            call(c, f_088CD7E4, 0x088CCA40u);
            ARG(0) = 0x08E75910u;
            *H(ARG(0) + 4) = 0;
            *B(c->r[16] + 1) = 0;
            *B(c->r[16] + 9) = 0;
        }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}



void f_088BFCE8(Cpu *c);
void f_089FB6A8(Cpu *c);
void f_089FB928(Cpu *c);
void f_089FBA04(Cpu *c);

/* (obj): below +92 4, 0x088BFCE8 and both +12 and +14 scaled by the double at 0x08A3B170. */
SFA_FUNC(088BFC3C, scale_12_14) {
    uint32_t s3;
    uint32_t s2;
    frame_alloc(c, 0x20);
    ARG(1) = *B(ARG(0) + 92);
    frame_keep_s(c, 16, 0);
    set_s(c, 0, ARG(0));
    ARG(0) = (int32_t)ARG(1) < 4;
    frame_keep_s(c, 20, 2);
    frame_keep_s(c, 24, 3);
    frame_keep_ra(c, 28);
    if (ARG(0) != 0) {
        ARG(0) = get_s(c, 0); call(c, f_088BFCE8, 0x088BFC6Cu);
        ARG(0) = (uint32_t)S16(get_s(c, 0) + 12); call(c, f_089FB928, 0x088BFC74u);
        s3 = *W(0x08A3B174u);
        s2 = *W(0x08A3B170u);
        ARG(1) = get_reg(c, R_V1); ARG(3) = s3; ARG(2) = s2;
        ARG(0) = RESULT; call(c, f_089FB6A8, 0x088BFC94u);
        ARG(1) = get_reg(c, R_V1);
        ARG(0) = RESULT; call(c, f_089FBA04, 0x088BFCA0u);
        ARG(0) = (uint32_t)S16(get_s(c, 0) + 14);
        *H(get_s(c, 0) + 12) = (uint16_t)RESULT;
        call(c, f_089FB928, 0x088BFCACu);
        ARG(1) = get_reg(c, R_V1); ARG(3) = s3; ARG(2) = s2;
        ARG(0) = RESULT; call(c, f_089FB6A8, 0x088BFCC0u);
        ARG(1) = get_reg(c, R_V1);
        ARG(0) = RESULT; call(c, f_089FBA04, 0x088BFCCCu);
        *H(get_s(c, 0) + 14) = (uint16_t)RESULT;
    }
    frame_take_s(c, 16, 0);
    frame_take_s(c, 20, 2);
    frame_take_s(c, 24, 3);
    frame_take_ra(c, 28);
    frame_free(c, 0x20);
}



void f_088C02F8(Cpu *c);
void f_088C170C(Cpu *c);
void f_088C34E0(Cpu *c);

/* (dst, src): each character of the src text mapped through fn into the table (a space where it
 * has none). */
static void text_map(Cpu *c, void (*fn)(Cpu *), uint32_t bf, uint32_t table) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = ARG(0);
    ARG(0) = (uint32_t)S8(ARG(1));
    *W(c->r[29] + 32) = c->r[20];
    c->r[20] = 0;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[19];
    *W(c->r[29] + 36) = c->r[31];
    c->r[16] = ARG(1);
    if (ARG(0) != 0) {
        c->r[19] = table;
        c->r[18] = 0x20;
        do {
            ARG(0) &= 0xFF; c->r[31] = bf; fn(c);
            ARG(1) = (uint32_t)((int32_t)(RESULT << 16) >> 16);
            int none = (int32_t)ARG(1) < 0;
            ARG(0) = c->r[17] + 1;
            if (!none) {
                ARG(1) += c->r[19];
                ARG(1) = *B(ARG(1));
                *B(c->r[17]) = (uint8_t)ARG(1);
            } else *B(c->r[17]) = (uint8_t)c->r[18];
            c->r[17] = ARG(0);
            ARG(0) = c->r[20] + 1;
            c->r[20] = (uint32_t)((int32_t)(ARG(0) << 16) >> 16);
            ARG(0) = c->r[16] + c->r[20];
            ARG(0) = (uint32_t)S8(ARG(0));
        } while (ARG(0) != 0);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[19] = *W(c->r[29] + 28);
    c->r[20] = *W(c->r[29] + 32);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}

SFA_FUNC(088C033C, text_map_b39c) { text_map(c, f_088C02F8, 0x088C0380u, 0x08A3B39Cu); }

SFA_FUNC(088C1750, text_map_b64c) { text_map(c, f_088C170C, 0x088C1794u, 0x08A3B64Cu); }

SFA_FUNC(088C3524, text_map_c0a4) { text_map(c, f_088C34E0, 0x088C3568u, 0x08A3C0A4u); }



void f_0880AEA8(Cpu *c);
void f_088BFDD8(Cpu *c);
void f_088C3734(Cpu *c);
void f_089FB6A8(Cpu *c);
void f_089FB928(Cpu *c);
void f_089FBA04(Cpu *c);

/* (obj): below +92 4, 0x088BFDD8 and +12, +14 and +6 scaled by the double at 0x08A3B170. */
SFA_FUNC(088BFB64, scale_12_14_6) {
    uint32_t s3;
    uint32_t s2;
    frame_alloc(c, 0x20);
    ARG(1) = *B(ARG(0) + 92);
    frame_keep_s(c, 16, 0);
    set_s(c, 0, ARG(0));
    ARG(0) = (int32_t)ARG(1) < 4;
    frame_keep_s(c, 20, 2);
    frame_keep_s(c, 24, 3);
    frame_keep_ra(c, 28);
    if (ARG(0) != 0) {
        ARG(0) = get_s(c, 0); call(c, f_088BFDD8, 0x088BFB94u);
        ARG(0) = (uint32_t)S16(get_s(c, 0) + 12); call(c, f_089FB928, 0x088BFB9Cu);
        s3 = *W(0x08A3B174u);
        s2 = *W(0x08A3B170u);
        ARG(1) = get_reg(c, R_V1); ARG(3) = s3; ARG(2) = s2;
        ARG(0) = RESULT; call(c, f_089FB6A8, 0x088BFBBCu);
        ARG(1) = get_reg(c, R_V1);
        ARG(0) = RESULT; call(c, f_089FBA04, 0x088BFBC8u);
        ARG(0) = (uint32_t)S16(get_s(c, 0) + 14);
        *H(get_s(c, 0) + 12) = (uint16_t)RESULT;
        call(c, f_089FB928, 0x088BFBD4u);
        ARG(1) = get_reg(c, R_V1); ARG(3) = s3; ARG(2) = s2;
        ARG(0) = RESULT; call(c, f_089FB6A8, 0x088BFBE8u);
        ARG(1) = get_reg(c, R_V1);
        ARG(0) = RESULT; call(c, f_089FBA04, 0x088BFBF4u);
        ARG(0) = (uint32_t)S16(get_s(c, 0) + 6);
        *H(get_s(c, 0) + 14) = (uint16_t)RESULT;
        call(c, f_089FB928, 0x088BFC00u);
        ARG(1) = get_reg(c, R_V1); ARG(3) = s3; ARG(2) = s2;
        ARG(0) = RESULT; call(c, f_089FB6A8, 0x088BFC14u);
        ARG(1) = get_reg(c, R_V1);
        ARG(0) = RESULT; call(c, f_089FBA04, 0x088BFC20u);
        *H(get_s(c, 0) + 6) = (uint16_t)RESULT;
    }
    frame_take_s(c, 16, 0);
    frame_take_s(c, 20, 2);
    frame_take_s(c, 24, 3);
    frame_take_ra(c, 28);
    frame_free(c, 0x20);
}

/* (obj): the state (+4) on, layer 0 with look 7 and colours (-1, 4), 0x088C3734, x from the
 * 0x08A3C49C table by +3, y 0xD0, +86 0x12, +148 3, +164 cleared and 0x0880AEA8 (0, 0x092D9E48, 0,
 * 0, 0x10). */
SFA_FUNC(088C3630, setup_by_3_aea8) {
    frame_alloc(c, 0x30);
    frame_keep_s(c, 32, 0);
    gaddr s0 = set_s(c, 0, ARG(0));
    ARG(0) = *B(s0 + 4);
    *H(s0 + 38) = 0;
    ARG(0) += 1;
    *B(s0 + 4) = (uint8_t)ARG(0);
    *B(s0 + 11) = 0;
    *B(s0 + 15) = 0;
    *B(s0 + 14) = 0;
    ARG(0) = 0xFFFFFFFFu;
    *B(s0 + 9) = 0;
    ARG(1) = 4;
    *B(s0 + 12) = (uint8_t)ARG(0);
    ARG(0) = 7;
    *B(s0 + 13) = (uint8_t)ARG(1);
    *H(s0 + 24) = (uint16_t)ARG(0);
    frame_keep_ra(c, 36);
    ARG(0) = s0; call(c, f_088C3734, 0x088C3680u);
    ARG(0) = *B(s0 + 3);
    ARG(1) = 0x08A3C49Cu;
    ARG(0) += ARG(0);
    ARG(0) += ARG(1);
    ARG(0) = (uint32_t)S16(ARG(0));
    ARG(1) = 0xD0;
    *H(s0 + 18) = (uint16_t)ARG(0);
    ARG(0) = 0x12;
    *H(s0 + 22) = (uint16_t)ARG(1);
    ARG(1) = 3;
    *H(s0 + 86) = (uint16_t)ARG(0);
    *W(s0 + 148) = ARG(1);
    ARG(0) = 0x092E0000u;
    *W(s0 + 164) = 0;
    ARG(0) += 0xFFFF9E00u;
    ARG(1) = *W(ARG(0) + 72);
    ARG(0) = 0; ARG(2) = 0; ARG(3) = 0;
    ARG(4) = 0x10; call(c, f_0880AEA8, 0x088C36D8u);
    frame_take_s(c, 32, 0);
    frame_take_ra(c, 36);
    frame_free(c, 0x30);
}



void f_0880AEA8(Cpu *c);
void f_088C0B70(Cpu *c);

/* (obj): the state (+4) on, layer 0 with look 7 and colours (-1, 0x11), 0x088C0B70, x 0x158 (0xA0
 * from +3 17), y from the 0x08A3B446 table by +3, +86 0x12, +148 3, +164 cleared and 0x0880AEA8 (0,
 * 0x092D9E48 + 0x200, 0, 0x11, 0x14). */
SFA_FUNC(088C0A58, setup_by_3_aea8_b) {
    frame_alloc(c, 0x30);
    frame_keep_s(c, 32, 0);
    gaddr s0 = set_s(c, 0, ARG(0));
    ARG(0) = *B(s0 + 4);
    *H(s0 + 38) = 0;
    ARG(0) += 1;
    *B(s0 + 4) = (uint8_t)ARG(0);
    *B(s0 + 15) = 0;
    *B(s0 + 14) = 0;
    ARG(0) = 0xFFFFFFFFu;
    *B(s0 + 9) = 0;
    ARG(1) = 0x11;
    *B(s0 + 12) = (uint8_t)ARG(0);
    ARG(0) = 7;
    *B(s0 + 13) = (uint8_t)ARG(1);
    *H(s0 + 24) = (uint16_t)ARG(0);
    frame_keep_ra(c, 36);
    ARG(0) = s0; call(c, f_088C0B70, 0x088C0AA4u);
    ARG(1) = 0x158;
    ARG(0) = *B(s0 + 3);
    *H(s0 + 18) = (uint16_t)ARG(1);
    ARG(1) = (int32_t)ARG(0) < 17;
    int low = ARG(1) != 0;
    ARG(1) = 0x08A40000u;
    if (!low) {
        ARG(1) = 0xA0;
        *H(s0 + 18) = (uint16_t)ARG(1);
        ARG(1) = 0x08A40000u;
    }
    ARG(0) += ARG(0);
    ARG(1) += 0xFFFFB460u;
    ARG(0) += ARG(1);
    ARG(0) = (uint32_t)S16(ARG(0) - 26);
    ARG(1) = 0x12;
    *H(s0 + 22) = (uint16_t)ARG(0);
    ARG(0) = 3;
    *H(s0 + 86) = (uint16_t)ARG(1);
    *W(s0 + 148) = ARG(0);
    ARG(0) = 0x092E0000u;
    *W(s0 + 164) = 0;
    ARG(0) += 0xFFFF9E00u;
    ARG(1) = *W(ARG(0) + 72);
    ARG(0) = 0;
    ARG(1) += 0x200;
    ARG(2) = 0; ARG(3) = 0x11;
    ARG(4) = 0x14; call(c, f_0880AEA8, 0x088C0B14u);
    frame_take_s(c, 32, 0);
    frame_take_ra(c, 36);
    frame_free(c, 0x30);
}



void f_0880AEA8(Cpu *c);
void f_088C08D4(Cpu *c);
void f_088C2928(Cpu *c);

/* The 088C07B4/088C1BD0 setup: the step (+4) on, flags cleared, +12 -1, +24 7, +18 0xC8 and +13 5
 * (0x10 and 1 from kind 9), +22 from the table by kind, fn, +86 0x12, +148 3, +164 0 and 0x0880AEA8
 * (0, 0x092D9E48 word, 0, 0, 0x10). */
static void kind_tab_setup(Cpu *c, uint32_t tab, void (*fn)(Cpu *), uint32_t ra1, uint32_t ra2) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 32) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 4);
    *H(c->r[16] + 38) = 0;
    ARG(0) += 1;
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    *B(c->r[16] + 15) = 0;
    *B(c->r[16] + 14) = 0;
    ARG(0) = 0xFFFFFFFFu;
    *B(c->r[16] + 9) = 0;
    ARG(1) = 7;
    *B(c->r[16] + 12) = (uint8_t)ARG(0);
    *H(c->r[16] + 24) = (uint16_t)ARG(1);
    ARG(0) = 0xC8;
    *B(c->r[16] + 11) = 0;
    *H(c->r[16] + 18) = (uint16_t)ARG(0);
    ARG(1) = 5;
    ARG(0) = *B(c->r[16] + 3);
    *B(c->r[16] + 13) = (uint8_t)ARG(1);
    ARG(1) = (int32_t)ARG(0) < 9;
    *W(c->r[29] + 36) = c->r[31];
    if (ARG(1) == 0) {
        ARG(1) = 0x10;
        ARG(2) = 1;
        *H(c->r[16] + 18) = (uint16_t)ARG(1);
        *B(c->r[16] + 13) = (uint8_t)ARG(2);
    }
    ARG(0) += ARG(0);
    ARG(1) = tab;
    ARG(0) += ARG(1);
    ARG(1) = (uint32_t)S16(ARG(0) - 10);
    ARG(0) = c->r[16];
    *H(c->r[16] + 22) = (uint16_t)ARG(1);
    c->r[31] = ra1; fn(c);
    ARG(0) = 0x12;
    ARG(1) = 3;
    *H(c->r[16] + 86) = (uint16_t)ARG(0);
    *W(c->r[16] + 148) = ARG(1);
    *W(c->r[16] + 164) = 0;
    ARG(0) = 0x092D9E00u;
    ARG(1) = *W(ARG(0) + 72);
    ARG(0) = 0;
    ARG(2) = 0;
    ARG(3) = 0;
    ARG(4) = 0x10; c->r[31] = ra2; f_0880AEA8(c);
    c->r[16] = *W(c->r[29] + 32);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}

SFA_FUNC(088C07B4, kind_tab_setup_a) { kind_tab_setup(c, 0x08A3B450u, f_088C08D4, 0x088C0844u, 0x088C0878u); }

SFA_FUNC(088C1BD0, kind_tab_setup_b) { kind_tab_setup(c, 0x08A3B842u, f_088C2928, 0x088C1C60u, 0x088C1C94u); }



void f_088BEF10(Cpu *c);
void f_088BEF48(Cpu *c);

/* (obj): with its parent (+88) gone 0x088BEF48; else +1 set and 0x088BEF10, the first time (+4
 * clear) the step on, +24/+14 from the parent, then at the parent's floor with +86 5, +148 3, +84
 * from the 0x08A3B0F0 table by +78, +160 0xC0 and +161..+163 cleared. */
SFA_FUNC(088BEE30, follow_parent_ef10) {
    frame_alloc(c, 0x20);
    frame_keep_s(c, 20, 1);
    gaddr s1 = set_s(c, 1, *W(ARG(0) + 88));
    frame_keep_s(c, 16, 0);
    gaddr s0 = set_s(c, 0, ARG(0));
    ARG(0) = *B(s1);
    frame_keep_ra(c, 24);
    {
        int live = ARG(0) != 0;
        ARG(0) = s0;
        if (!live) { ARG(1) = s1; call(c, f_088BEF48, 0x088BEE5Cu); goto done; }
    }
    ARG(1) = *B(s0 + 4);
    {
        int later = ARG(1) != 0;
        ARG(0) = 1;
        if (later) {
            *B(s0 + 1) = (uint8_t)ARG(0);
            ARG(0) = s0;
            ARG(1) = s1; call(c, f_088BEF10, 0x088BEEFCu);
            goto done;
        }
    }
    ARG(1) += 1;
    *B(s0 + 4) = (uint8_t)ARG(1);
    *B(s0 + 1) = (uint8_t)ARG(0);
    ARG(1) = *H(s1 + 24);
    ARG(0) = s0;
    *H(s0 + 24) = (uint16_t)ARG(1);
    ARG(2) = *B(s1 + 14);
    ARG(1) = s1;
    *B(s0 + 14) = (uint8_t)ARG(2); call(c, f_088BEF10, 0x088BEE98u);
    ARG(0) = (uint32_t)S16(s1 + 132);
    *B(s0 + 12) = 0;
    *H(s0 + 22) = (uint16_t)ARG(0);
    *B(s0 + 13) = 0;
    ARG(0) = 5;
    ARG(1) = (uint32_t)S8(s0 + 78);
    *H(s0 + 86) = (uint16_t)ARG(0);
    ARG(0) = ARG(1) + ARG(1);
    ARG(1) = 0x08A3B0F0u;
    ARG(2) = 3;
    *W(s0 + 148) = ARG(2);
    ARG(0) += ARG(1);
    ARG(0) = *H(ARG(0));
    ARG(1) = 0xC0;
    *H(s0 + 84) = (uint16_t)ARG(0);
    *B(s0 + 160) = (uint8_t)ARG(1);
    *B(s0 + 163) = 0;
    *B(s0 + 162) = 0;
    *B(s0 + 161) = 0;
done:
    frame_take_s(c, 16, 0);
    frame_take_s(c, 20, 1);
    frame_take_ra(c, 24);
    frame_free(c, 0x20);
}



void f_0880A39C(Cpu *c);
void f_0880A6CC(Cpu *c);
void f_0880A87C(Cpu *c);
void f_0881781C(Cpu *c);
void f_08817834(Cpu *c);
void f_0882222C(Cpu *c);
void f_08822444(Cpu *c);
void f_08822934(Cpu *c);
void f_08823304(Cpu *c);
void f_0887C4CC(Cpu *c);
void f_088BF988(Cpu *c);
void f_088CD2D8(Cpu *c);
void f_088CD7E4(Cpu *c);

/* (): the 0x08E75912 option screen: +66 0x20; with its +5 set the 0x08A3B10C handler by +1;
 * else the frame (0x0880A6CC), the cursor stepped on both pads (0x088BF988, 0..3), and on a
 * confirm 0x0887C4CC (0x39) the first time, 0x0880A39C, +5 set, 0x08B02E2A 20 and unless on item
 * 3 0x08823304 and 0x0880A87C; on cancel 0x0887C4CC (0x2F), 0x0880A39C and +0 on. */
SFA_FUNC(088BF0FC, option_screen_step) {
    gaddr s2 = get_s(c, 2);
    gaddr s1 = get_s(c, 1);
    gaddr s0 = get_s(c, 0);
    frame_alloc(c, 0x30);
    ARG(1) = 0x08E75910u;
    ARG(0) = 0x20;
    frame_keep_s(c, 36, 1);
    s1 = set_s(c, 1, ARG(1) + 2);
    *B(ARG(1) + 66) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)S8(s1 + 5);
    frame_keep_s(c, 32, 0);
    frame_keep_s(c, 40, 2);
    frame_keep_ra(c, 44);
    {
        int open = ARG(0) != 0;
        ARG(0) = 0x08A00000u;
        if (open) {
            ARG(0) = (uint32_t)S8(s1 + 1);
            ARG(1) = 0x08A3B10Cu;
            ARG(0) = (ARG(0) << 2) + ARG(1);
            ARG(0) = *W(ARG(0));
            rt_call_indirect(c, ARG(0));
            goto done;
        }
    }
    *B(s1 + 4) = 0;
    ARG(1) = 2;
    ARG(2) = 0x58;
    ARG(3) = 5;
    c->r[8] = 0xB;
    ARG(0) = 0x089FFDB8u; call(c, f_0880A6CC, 0x088BF174u);
    s2 = set_s(c, 2, 0x08E75BA0u);
    ARG(1) = (uint32_t)S8(s1 + 1);
    s0 = set_s(c, 0, 3);
    ARG(0) = s2;
    ARG(2) = 3; call(c, f_088BF988, 0x088BF190u);
    *B(s1 + 1) = (uint8_t)RESULT;
    ARG(1) = (uint32_t)S8(s1 + 1);
    ARG(0) = s2 + 0x2C;
    ARG(2) = 3; call(c, f_088BF988, 0x088BF1A4u);
    ARG(0) = *W(s2 + 12) | *W(s2 + 56);
    ARG(1) = ARG(0) & 0x80;
    *B(s1 + 1) = (uint8_t)RESULT;
    if (ARG(1) != 0) {
        ARG(0) = (uint32_t)S8(s1 + 5);
        int was = ARG(0) != 0;
        ARG(0) = 0;
        if (!was) { ARG(1) = 0x39; ARG(2) = 0xC0; call(c, f_0887C4CC, 0x088BF1D4u); }
        call(c, f_0880A39C, 0x088BF1DCu);
        ARG(0) = 1;
        *B(s1 + 5) = (uint8_t)ARG(0);
        ARG(1) = 0x14;
        ARG(0) = 0x08B00000u;
        ARG(2) = (uint32_t)S8(s1 + 1);
        *H(ARG(0) + 11818) = (uint16_t)ARG(1);
        if (ARG(2) == s0) goto done;
        call(c, f_08823304, 0x088BF200u);
        call(c, f_0880A87C, 0x088BF208u);
        goto done;
    }
    ARG(0) &= 0x100;
    {
        int none = ARG(0) == 0;
        ARG(0) = 0;
        if (none) goto done;
    }
    ARG(1) = 0x2F; ARG(2) = 0xC0; call(c, f_0887C4CC, 0x088BF228u);
    call(c, f_0880A39C, 0x088BF230u);
    ARG(0) = (uint32_t)S8(s1) + 1;
    *B(s1) = (uint8_t)ARG(0);
done:
    frame_take_s(c, 32, 0);
    frame_take_s(c, 36, 1);
    frame_take_s(c, 40, 2);
    frame_take_ra(c, 44);
    frame_free(c, 0x30);
}

/* (screen): by its step (+1): 0 the 0x08A05898 choice stepped on both pads (0x088CD2D8, 1) and on
 * confirm 0x0887C4CC (0x39), the step on, 0x0882222C, 0x08822444 and 0x0881781C, on cancel
 * 0x0887C4CC (0x2F) and 0x08E75914 / step cleared; 1 on with 0x08817834 (0, 1 or 4 by the choice);
 * 2 0x08822934, 0x08823304, 0x088CD7E4 and cleared. ENTRY MODE's LOAD: with Enhanced saves the choice
 * is not asked, the World Tour data is loaded at once (saves_entry_load_choice, src/extensions/saves.c). */
SFA_FUNC_WRAPPED(088CC8F4, choice_screen_steps, saves_entry_load_choice) {
    gaddr s2 = get_s(c, 2);
    gaddr s1 = get_s(c, 1);
    gaddr s0 = get_s(c, 0);
    frame_alloc(c, 0x20);
    frame_keep_s(c, 16, 0);
    s0 = set_s(c, 0, ARG(0));
    ARG(0) = (uint32_t)S8(s0 + 1);
    frame_keep_s(c, 20, 1);
    frame_keep_s(c, 24, 2);
    frame_keep_ra(c, 28);
    ARG(1) = (int32_t)ARG(0) < 2;
    if ((int32_t)ARG(0) > 0) {
        if (ARG(1) != 0) {
            ARG(0) += 1;
            *B(s0 + 1) = (uint8_t)ARG(0);
            ARG(0) = *W(0x08A00000u + 22680);
            int two = ARG(0) != 0;
            ARG(0) = 0;
            ARG(1) = two ? 4 : 1;
            call(c, f_08817834, two ? 0x088CCA20u : 0x088CCA10u);
            goto done;
        }
        ARG(0) = (int32_t)ARG(0) < 3;
        if (ARG(0) == 0) goto done;
        call(c, f_08822934, 0x088CCA30u);
        call(c, f_08823304, 0x088CCA38u);
        call(c, f_088CD7E4, 0x088CCA40u);
        ARG(0) = 0x08E75910u;
        *H(ARG(0) + 4) = 0;
        *B(s0 + 1) = 0;
        *B(s0 + 9) = 0;
        goto done;
    }
    if ((int32_t)ARG(0) < 0) goto done;
    ARG(0) = 0x08E70000u;
    s1 = set_s(c, 1, 0x08A00000u);
    s2 = set_s(c, 2, ARG(0) + 0x5BA0);
    ARG(1) = *W(s1 + 22680);
    ARG(0) = s2;
    ARG(2) = 1; call(c, f_088CD2D8, 0x088CC960u);
    *W(s1 + 22680) = RESULT;
    ARG(0) = s2 + 0x2C;
    ARG(1) = RESULT;
    ARG(2) = 1; call(c, f_088CD2D8, 0x088CC974u);
    ARG(0) = *W(s2 + 12) | *W(s2 + 56);
    ARG(1) = ARG(0) & 0x80;
    *W(s1 + 22680) = RESULT;
    if (ARG(1) != 0) {
        ARG(0) = 0;
        ARG(1) = 0x39; ARG(2) = 0xC0; call(c, f_0887C4CC, 0x088CC99Cu);
        ARG(0) = (uint32_t)S8(s0 + 1) + 1;
        *B(s0 + 1) = (uint8_t)ARG(0); call(c, f_0882222C, 0x088CC9ACu);
        call(c, f_08822444, 0x088CC9B4u);
        call(c, f_0881781C, 0x088CC9BCu);
        goto done;
    }
    ARG(0) &= 0x100;
    {
        int none = ARG(0) == 0;
        ARG(0) = 0;
        if (none) goto done;
    }
    ARG(1) = 0x2F; ARG(2) = 0xC0; call(c, f_0887C4CC, 0x088CC9DCu);
    ARG(0) = 0x08E75910u;
    *H(ARG(0) + 4) = 0;
    *B(s0 + 1) = 0;
done:
    frame_take_s(c, 16, 0);
    frame_take_s(c, 20, 1);
    frame_take_s(c, 24, 2);
    frame_take_ra(c, 28);
    frame_free(c, 0x20);
}



void f_0880A39C(Cpu *c);
void f_08822EAC(Cpu *c);
void f_0887C4CC(Cpu *c);
void f_088BF854(Cpu *c);
void f_088BF908(Cpu *c);

/* The 088BF2B0/088BF450 option page: 0x08E75916 set to `page`; on cancel 0x0887C4CC (0x2F),
 * 0x0880A39C, +7/+4 cleared and 0x088BF854; the first time (+4) 0x088BF908 and the 23 0x08822EAC
 * (kind, 22..0) rows. */
static void option_page_rows(Cpu *c, uint32_t base, uint32_t page, uint32_t kind) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = 0x08E75910u;
    ARG(1) = 0x08E75BA0u;
    ARG(2) = *W(ARG(1) + 12);
    ARG(0) = page;
    c->r[16] += 2;
    ARG(1) = *W(ARG(1) + 56);
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    ARG(0) = (ARG(2) | ARG(1)) & 0x100;
    *W(c->r[29] + 20) = c->r[31];
    {
        int cancel = ARG(0) != 0;
        ARG(0) = 0;
        if (cancel) {
            ARG(1) = 0x2F; ARG(2) = 0xC0; c->r[31] = base + 0x4C; f_0887C4CC(c);
            c->r[31] = base + 0x54; f_0880A39C(c);
            *B(c->r[16] + 5) = 0;
            *B(c->r[16] + 2) = 0; c->r[31] = base + 0x60; f_088BF854(c);
            goto done;
        }
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 2);
    {
        int open = ARG(0) != 0;
        ARG(0) += 1;
        if (open) goto done;
    }
    *B(c->r[16] + 2) = (uint8_t)ARG(0); c->r[31] = base + 0x7C; f_088BF908(c);
    for (uint32_t i = 0; i <= 0x16; i++) {
        ARG(0) = kind;
        ARG(1) = 0x16 - i; c->r[31] = base + 0x88 + 12 * i; f_08822EAC(c);
    }
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

SFA_FUNC(088BF2B0, option_page_1) { option_page_rows(c, 0x088BF2B0u, 1, 0x94); }

SFA_FUNC(088BF450, option_page_2) { option_page_rows(c, 0x088BF450u, 2, 0x95); }



void f_0880A39C(Cpu *c);
void f_08822EAC(Cpu *c);
void f_0887C4CC(Cpu *c);
void f_088BF854(Cpu *c);
void f_088BF908(Cpu *c);

/* (): 0x08E75912's +4 3; on a 0x100 press 0x0887C4CC (0x2F), 0x0880A39C, +5/+2 cleared and
 * 0x088BF854; else the first time (+2 0 to 1) 0x088BF908 and 0x08822EAC (0x96, n) for the 31 rows. */
SFA_FUNC(088BF5F0, menu_rows_open) {
    frame_alloc(c, 0x20);
    ARG(1) = 0x08E70000u;
    frame_keep_s(c, 16, 0);
    ARG(1) = 0x08E75BA0u;
    ARG(2) = *W(ARG(1) + 12);
    ARG(0) = 3;
    gaddr s0 = set_s(c, 0, 0x08E75912u);
    ARG(1) = *W(ARG(1) + 56);
    *B(s0 + 4) = 3;
    ARG(0) = (ARG(2) | ARG(1)) & 0x100;
    frame_keep_ra(c, 20);
    {
        int none = ARG(0) == 0;
        ARG(0) = 0;
        if (!none) {
            ARG(1) = 0x2F;
            ARG(2) = 0xC0; call(c, f_0887C4CC, 0x088BF63Cu);
            call(c, f_0880A39C, 0x088BF644u);
            *B(s0 + 5) = 0;
            *B(s0 + 2) = 0;
            call(c, f_088BF854, 0x088BF650u);
            goto out;
        }
    }
    ARG(0) = (uint32_t)S8(s0 + 2);
    {
        int shown = ARG(0) != 0;
        ARG(0) += 1;
        if (shown) goto out;
    }
    *B(s0 + 2) = (uint8_t)ARG(0);
    call(c, f_088BF908, 0x088BF66Cu);
    {
        static const uint8_t rows[] = { 0x1A, 0x19, 0x1E, 0x1D, 0x1C, 0x1B, 0x18, 0x17, 0x16, 0x15, 0x14,
                                        0x13, 0x12, 0x11, 0x10, 0x0F, 0x0E, 0x0D, 0x0C, 0x0B, 0x0A, 0x09,
                                        0x08, 0x07, 0x06, 0x05, 0x04, 0x03, 0x02, 0x01, 0x00 };
        for (unsigned i = 0; i < sizeof rows; i++) {
            ARG(0) = 0x96;
            ARG(1) = rows[i]; call(c, f_08822EAC, 0x088BF678u + 12 * i);
        }
    }
out:
    frame_take_s(c, 16, 0);
    frame_take_ra(c, 20);
    frame_free(c, 0x20);
}



void f_0887C4CC(Cpu *c);
void f_088CCEBC(Cpu *c);
void f_088CD2D8(Cpu *c);
void f_088CD490(Cpu *c);

/* The 088CCEF0 record: the 0x354-byte 0x09519588 slot (+7 + 2 +8). */
static uint32_t edit_record(Cpu *c) {
    ARG(0) = (uint32_t)S8(c->r[16] + 8);
    ARG(1) = (uint32_t)S8(c->r[16] + 7);
    ARG(0) = ARG(1) + (ARG(0) << 1);
    ARG(1) = 0x354;
    int64_t m = (int64_t)(int32_t)ARG(0) * (int32_t)ARG(1);
    c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
    return c->lo;
}

/* (a): by +1: 0 both pads' 0x088CD490; a confirm (0x39) to 2 on an empty record, else on with
 * +13 1; a cancel (0x2F) 0x08E75914 and +1 cleared; 1 (first frame +2 clear) the yes/no pick
 * 0x088CD2D8 into +13 for both pads, a confirm ends (+1 0) on yes or counts +2, a cancel ends;
 * 2 0x088CCEBC, the record cleared, 0x08E75914, +1 and +2 cleared. */
SFA_FUNC(088CCEF0, record_erase_steps) {
    gaddr s1 = get_s(c, 1);
    gaddr s0 = get_s(c, 0);
    frame_alloc(c, 0x20);
    frame_keep_s(c, 16, 0);
    s0 = set_s(c, 0, ARG(0));
    ARG(0) = (uint32_t)S8(s0 + 1);
    frame_keep_s(c, 20, 1);
    frame_keep_ra(c, 24);
    ARG(1) = 1;
    if (ARG(0) == 0) {
        s1 = set_s(c, 1, 0x08E75BA0u);
        ARG(0) = s1;
        ARG(1) = s0; call(c, f_088CD490, 0x088CCF24u);
        ARG(0) = s1 + 0x2C;
        ARG(1) = s0; call(c, f_088CD490, 0x088CCF30u);
        ARG(0) = *W(s1 + 12) | *W(s1 + 56);
        ARG(1) = ARG(0) & 0x80;
        ARG(0) &= 0x100;
        if (ARG(1) != 0) {
            ARG(0) = 0;
            ARG(1) = 0x39;
            ARG(2) = 0xC0; call(c, f_0887C4CC, 0x088CCF58u);
            ARG(1) = edit_record(c);
            ARG(0) = (uint32_t)S8(ARG(1) + 0x09519588u);
            int used = ARG(0) != 0;
            ARG(0) = 2;
            if (!used) { *B(s0 + 1) = 2; goto out; }
            ARG(0) = (uint32_t)S8(s0 + 1) + 1;
            ARG(1) = 1;
            *B(s0 + 1) = (uint8_t)ARG(0);
            *B(s0 + 13) = 1;
            goto out;
        }
        {
            int none = ARG(0) == 0;
            ARG(0) = 0;
            if (none) goto out;
        }
        ARG(1) = 0x2F;
        ARG(2) = 0xC0; call(c, f_0887C4CC, 0x088CCFC0u);
        ARG(0) = 0x08E75910u;
        *H(ARG(0) + 4) = 0;
        *B(s0 + 1) = 0;
        goto out;
    }
    {
        int other = ARG(0) != ARG(1);
        ARG(1) = 2;
        if (other) {
            if (ARG(0) != ARG(1)) goto out;
            ARG(0) = s0; call(c, f_088CCEBC, 0x088CD080u);
            ARG(2) = edit_record(c);
            ARG(1) = ARG(2) + 0x09519588u;
            for (ARG(0) = 0; ARG(0) < 0x354; ARG(0)++) *B(ARG(1) + ARG(0)) = 0;
            ARG(1) += 0x354;
            ARG(2) = 0;
            ARG(0) = 0x08E75910u;
            *H(ARG(0) + 4) = 0;
            *B(s0 + 1) = 0;
            *B(s0 + 2) = 0;
            goto out;
        }
    }
    ARG(1) = (uint32_t)S8(s0 + 2);
    {
        int later = ARG(1) != 0;
        ARG(0) += 1;
        if (later) { *B(s0 + 1) = (uint8_t)ARG(0); goto out; }
    }
    s1 = set_s(c, 1, 0x08E75BA0u);
    ARG(1) = (uint32_t)S8(s0 + 13);
    ARG(0) = s1;
    ARG(2) = 1; call(c, f_088CD2D8, 0x088CD000u);
    *B(s0 + 13) = (uint8_t)RESULT;
    ARG(1) = (uint32_t)S8(s0 + 13);
    ARG(0) = s1 + 0x2C;
    ARG(2) = 1; call(c, f_088CD2D8, 0x088CD014u);
    *B(s0 + 13) = (uint8_t)RESULT;
    ARG(0) = *W(s1 + 12) | *W(s1 + 56);
    ARG(1) = ARG(0) & 0x80;
    ARG(0) &= 0x100;
    if (ARG(1) != 0) {
        ARG(0) = (uint32_t)S8(s0 + 13);
        if (ARG(0) != 0) {
            *B(s0 + 1) = 0;
            *B(s0 + 2) = 0;
        } else {
            ARG(0) = (uint32_t)S8(s0 + 2) + 1;
            *B(s0 + 2) = (uint8_t)ARG(0);
        }
        goto out;
    }
    if (ARG(0) != 0) {
        *B(s0 + 1) = 0;
        *B(s0 + 2) = 0;
    }
out:
    frame_take_s(c, 16, 0);
    frame_take_s(c, 20, 1);
    frame_take_ra(c, 24);
    frame_free(c, 0x20);
}



void f_0880A6CC(Cpu *c);
void f_0887C4CC(Cpu *c);
void f_088CD2D8(Cpu *c);

/* A 0x354-byte record copy as the 088CCC6C loop does it (a1 the target, a2 the source), with
 * its registers at the end. */
static void record_copy_354(Cpu *c) {
    for (uint32_t k = 0; k < 0x354; k += 4) *W(ARG(1) + k) = *W(ARG(2) + k);
    c->r[9] = 0x350;
    c->r[10] = 0;
    c->r[3] = ARG(1) + 0x350;
    c->r[11] = ARG(2) + 0x350;
    RETURN(*W(c->r[11]));
}

/* (a): the record list page: the 0x08A00084 / 0x08A00094 title (by 0x08A05898), the cursor +9
 * by both pads' 0x088CD2D8 (6 or 5 rows), the three records from +9 (the 0x08A3C650 rows of
 * 0x09517E38, or 0x08A3C665 of 0x0951A980) copied to 0x09524AF0; a confirm with 0x09524E44 set
 * (0x39) +1 on, a cancel (0x2F) 0x08E75914 and +1 cleared. */
SFA_FUNC(088CCC6C, record_list_page) {
    uint32_t t0 = get_reg(c, R_T0), t1 = get_reg(c, R_T1), t2 = get_reg(c, R_T2), t4 = get_reg(c, R_T4), t5 = get_reg(c, R_T5);
    frame_alloc(c, 0x40);
    frame_keep_s(c, 36, 1);
    frame_keep_s(c, 40, 2);
    gaddr s1 = set_s(c, 1, 0x08A00000u);
    frame_keep_s(c, 48, 4);
    ARG(1) = *W(s1 + 22680);
    gaddr s2 = set_s(c, 2, 0x08E75BA0u);
    frame_keep_s(c, 44, 3);
    gaddr s3 = set_s(c, 3, s2 + 0x2C);
    gaddr s4 = set_s(c, 4, 0x09524AF0u);
    frame_keep_s(c, 32, 0);
    frame_keep_ra(c, 52);
    gaddr s0 = set_s(c, 0, ARG(0));
    {
        int alt = ARG(1) != 0;
        uint32_t rows = alt ? 5 : 6;
        uint32_t base = alt ? 0x088CCD10u : 0x088CCCC8u;
        ARG(0) = alt ? 0x08A00094u : 0x08A00084u;
        ARG(1) = 2;
        ARG(2) = alt ? 0x60 : 0x48;
        ARG(3) = 5;
        t0 = set_reg(c, R_T0, 0xB); call(c, f_0880A6CC, base);
        t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1); t2 = get_reg(c, R_T2); t4 = get_reg(c, R_T4); t5 = get_reg(c, R_T5);
        ARG(1) = (uint32_t)S8(s0 + 9);
        ARG(0) = s2;
        ARG(2) = rows; call(c, f_088CD2D8, base + 0x10);
        t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1); t2 = get_reg(c, R_T2); t4 = get_reg(c, R_T4); t5 = get_reg(c, R_T5);
        *B(s0 + 9) = (uint8_t)RESULT;
        ARG(1) = (uint32_t)S8(s0 + 9);
        ARG(0) = s3;
        ARG(2) = rows; call(c, f_088CD2D8, base + 0x24);
        t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1); t2 = get_reg(c, R_T2); t4 = get_reg(c, R_T4); t5 = get_reg(c, R_T5);
        *B(s0 + 9) = (uint8_t)RESULT;
    }
    ARG(3) = 0x08A3C650u;
    t0 = set_reg(c, R_T0, 0x09517E38u);
    t4 = set_reg(c, R_T4, 0x08A3C665u);
    t5 = set_reg(c, R_T5, 0x0951A980u);
    ARG(0) = 0;
    ARG(1) = s4;
    for (;;) {
        ARG(2) = (uint32_t)S8(s0 + 9);
        t1 = set_reg(c, R_T1, *W(s1 + 22680));
        t2 = set_reg(c, R_T2, ARG(2) + ARG(2));
        ARG(2) = ARG(2) + t2 + ARG(0);
        int alt = t1 != 0;
        ARG(2) = (uint32_t)S8(ARG(2) + (alt ? t4 : ARG(3)));
        t1 = set_reg(c, R_T1, 0x354);
        {
            int64_t m = (int64_t)(int32_t)ARG(2) * (int32_t)t1;
            c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
        }
        ARG(2) = c->lo + (alt ? t5 : t0);
        record_copy_354(c);
        t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1); t2 = get_reg(c, R_T2); t4 = get_reg(c, R_T4); t5 = get_reg(c, R_T5);
        ARG(0) += 1;
        ARG(2) = (int32_t)ARG(0) < 3;
        ARG(1) += 0x354;
        if (ARG(2) == 0) break;
    }
    ARG(0) = *W(s2 + 12);
    s2 = set_s(c, 2, *W(s2 + 56));
    s2 = set_s(c, 2, ARG(0) | s2);
    ARG(0) = s2 & 0x80;
    {
        int confirm = ARG(0) != 0;
        ARG(0) = s2 & 0x100;
        if (confirm) {
            ARG(0) = (uint32_t)S8(s4 + 852);
            int empty = ARG(0) == 0;
            ARG(0) = 0;
            if (empty) goto out;
            ARG(1) = 0x39;
            ARG(2) = 0xC0; call(c, f_0887C4CC, 0x088CCE68u);
            t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1); t2 = get_reg(c, R_T2); t4 = get_reg(c, R_T4); t5 = get_reg(c, R_T5);
            ARG(0) = (uint32_t)S8(s0 + 1) + 1;
            *B(s0 + 1) = (uint8_t)ARG(0);
            goto out;
        }
    }
    {
        int none = ARG(0) == 0;
        ARG(0) = 0;
        if (none) goto out;
    }
    ARG(1) = 0x2F;
    ARG(2) = 0xC0; call(c, f_0887C4CC, 0x088CCE8Cu);
    t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1); t2 = get_reg(c, R_T2); t4 = get_reg(c, R_T4); t5 = get_reg(c, R_T5);
    ARG(0) = 0x08E75910u;
    *H(ARG(0) + 4) = 0;
    *B(s0 + 1) = 0;
out:
    frame_take_s(c, 32, 0);
    frame_take_s(c, 36, 1);
    frame_take_s(c, 40, 2);
    frame_take_s(c, 44, 3);
    frame_take_s(c, 48, 4);
    frame_take_ra(c, 52);
    frame_free(c, 0x40);
}



void f_088C3B94(Cpu *c);
void f_088C3D9C(Cpu *c);

/* (x): with the pads' 0x100 (0x08E75BA0 +12 | +56) x's +4 is 2, else the next routine. */
static void pad_100_or(Cpu *c, void (*fn)(Cpu *), uint32_t back) {
    ARG(2) = *W(0x08E75BA0u + 12);
    ARG(1) = (ARG(2) | *W(0x08E75BA0u + 56)) & 0x100;
    int none = ARG(1) == 0;
    ARG(1) = 2;
    if (!none) {
        c->r[29] -= 0x20;
        *W(c->r[29] + 16) = c->r[31];
        *B(ARG(0) + 4) = 2;
        c->r[31] = *W(c->r[29] + 16);
        c->r[29] += 0x20;
        return;
    }
    ra20_pick(c, 0, fn, back, fn, back);
}

SFA_FUNC(088C3B48, pad_100_or_c3b94) { pad_100_or(c, f_088C3B94, 0x088C3B88u); }

SFA_FUNC(088C3D50, pad_100_or_c3d9c) { pad_100_or(c, f_088C3D9C, 0x088C3D90u); }



void f_0880AEA8(Cpu *c);
void f_088C3D9C(Cpu *c);

/* (x): a title object's start: +4 on, +38 / +15 / +14 / +9 cleared, +12 -1, +13 0x11, +24 7, x
 * +18 0x158 (0xA0 for a kind +3 of 17 or more), 0x088C3D9C, y +22 from the 0x08A3C458 table by
 * +3, +86 0x12, +148 3, +164 0, then 0x0880AEA8 (0, the 0x092D9E00 +72 word + 0x200, 0, 0x11,
 * 0x14). A 0x30 frame. */
SFA_FUNC(088C3C84, title_object_start) {
    frame_alloc(c, 0x30);
    frame_keep_s(c, 32, 0);
    set_s(c, 0, ARG(0));
    uint32_t x = get_s(c, 0);
    uint32_t p = *B(x + 4);
    *H(x + 38) = 0;
    *B(x + 4) = (uint8_t)(p + 1);
    *B(x + 15) = 0;
    *B(x + 14) = 0;
    *B(x + 9) = 0;
    *B(x + 12) = 0xFF;
    *B(x + 13) = 0x11;
    *H(x + 24) = 7;
    ARG(1) = 0x158;
    *H(x + 18) = 0x158;
    frame_keep_ra(c, 36);
    ARG(0) = x; call(c, f_088C3D9C, 0x088C3CD8u);
    uint32_t k = *B(x + 3);
    if (!((int32_t)k < 17)) { ARG(1) = 0xA0; *H(x + 18) = 0xA0; }
    *H(x + 22) = (uint16_t)S16(0x08A3C472u + 2 * k - 26);
    *H(x + 86) = 0x12;
    *W(x + 148) = 3;
    *W(x + 164) = 0;
    ARG(0) = 0;
    ARG(1) = *W(0x092D9E00u + 72) + 0x200;
    ARG(2) = 0; ARG(3) = 0x11; c->r[8] = 0x14;
    call(c, f_0880AEA8, 0x088C3D40u);
    frame_take_s(c, 32, 0);
    frame_take_ra(c, 36);
    frame_free(c, 0x30);
}



void f_0880AEA8(Cpu *c);
void f_088C3B94(Cpu *c);

/* (x): a title object's start: +4 on, +38 / +11 / +15 / +14 / +9 cleared, +12 -1, +24 7, x +18
 * 0xC8 and +13 5 (0x10 and 1 for a kind +3 of 9 or more), y +22 from the 0x08A3C458 table by +3
 * (0x088C3B94 with it), +86 0x12, +148 3, +164 0, then 0x0880AEA8 (0, the 0x092D9E00 +72 word,
 * 0, 0, 0x10). A 0x30 frame. */
SFA_FUNC(088C3A74, title_object_start_b) {
    frame_alloc(c, 0x30);
    frame_keep_s(c, 32, 0);
    set_s(c, 0, ARG(0));
    uint32_t x = get_s(c, 0);
    uint32_t p = *B(x + 4);
    *H(x + 38) = 0;
    *B(x + 4) = (uint8_t)(p + 1);
    *B(x + 11) = 0;
    *B(x + 15) = 0;
    *B(x + 14) = 0;
    *B(x + 9) = 0;
    *B(x + 12) = 0xFF;
    *H(x + 24) = 7;
    *H(x + 18) = 0xC8;
    uint32_t k = *B(x + 3);
    *B(x + 13) = 5;
    frame_keep_ra(c, 36);
    if (!((int32_t)k < 9)) {
        ARG(2) = 1;
        *H(x + 18) = 0x10;
        *B(x + 13) = 1;
    }
    ARG(1) = (uint32_t)S16(0x08A3C462u + 2 * k - 10);
    *H(x + 22) = (uint16_t)ARG(1);
    ARG(0) = x; call(c, f_088C3B94, 0x088C3B04u);
    *H(x + 86) = 0x12;
    *W(x + 148) = 3;
    *W(x + 164) = 0;
    ARG(0) = 0;
    ARG(1) = *W(0x092D9E00u + 72);
    ARG(2) = 0; ARG(3) = 0; c->r[8] = 0x10;
    call(c, f_0880AEA8, 0x088C3B38u);
    frame_take_s(c, 32, 0);
    frame_take_ra(c, 36);
    frame_free(c, 0x30);
}



void f_0882222C(Cpu *c);
void f_08822934(Cpu *c);
void f_08823304(Cpu *c);
void f_0883C730(Cpu *c);
void f_0883C880(Cpu *c);
void f_0887C4CC(Cpu *c);
void f_088CD490(Cpu *c);
void f_088CD7E4(Cpu *c);
void f_089E0B64(Cpu *c);

/* (m): the gallery's page select by +1. 0 reads both pads (0x088CD490): a 0x80 press opens the
 * entry +7 + 2 * +8 when its record (0x09519588, 0x354 each) is unlocked (sound 0x39, +1 on),
 * else refuses (sound 0x2F, +1 0); a 0x100 press backs out (sound 0x2F, the 0x08E75910 +4
 * cleared). 1 opens the page (+2: the 0x092E88A0 flag cleared, 0x08E75910 +124 1, screen
 * 0x0883C730 (0x80 + entry)), then runs the continue prompt until done (0x08822934, 0x08823304,
 * 0x0882222C, from black, +124 0), else 0x088CD7E4 closes it (+1 / +2 0). A 0x20 frame keeping
 * s0 / s1. */
SFA_FUNC(088CCA6C, gallery_page_select) {
    gaddr sp = frame_alloc(c, 0x20);
    *W(sp + 16) = get_s(c, 0);
    uint32_t m = ARG(0);
    set_s(c, 0, m);
    int32_t st = S8(m + 1);
    ARG(0) = (uint32_t)st;
    *W(sp + 20) = get_s(c, 1);
    *W(sp + 24) = c->r[31];
    ARG(1) = (uint32_t)st;
    const uint32_t pads = 0x08E75BA0u, G = 0x08E75910u;
    if (st == 0) {
        set_s(c, 1, pads);
        ARG(0) = pads; ARG(1) = m; call(c, f_088CD490, 0x088CCAA0u);
        ARG(0) = pads + 0x2C; ARG(1) = m; call(c, f_088CD490, 0x088CCAACu);
        uint32_t press = *W(pads + 12) | *W(pads + 56);
        ARG(1) = press & 0x80;
        ARG(0) = press & 0x100;
        if (ARG(1) != 0) {
            int32_t k = S8(m + 7) + (S8(m + 8) << 1);
            int64_t pr = (int64_t)k * 0x354;
            c->lo = (uint32_t)pr; c->hi = (uint32_t)((uint64_t)pr >> 32);
            ARG(1) = c->lo;
            ARG(0) = (uint32_t)S8(c->lo + 0x09519588u);
            if (ARG(0) != 0) {
                ARG(1) = (uint32_t)S8(m + 1) + 1;
                ARG(0) = 0;
                *B(m + 1) = (uint8_t)ARG(1);
                ARG(1) = 0x39; ARG(2) = 0xC0;
                call(c, f_0887C4CC, 0x088CCB14u);
            } else {
                *B(m + 1) = 0;
                ARG(0) = 0; ARG(1) = 0x2F; ARG(2) = 0xC0;
                call(c, f_0887C4CC, 0x088CCB2Cu);
            }
        } else {
            uint32_t back = ARG(0);
            ARG(0) = 0;
            if (back != 0) {
                ARG(1) = 0x2F; ARG(2) = 0xC0;
                call(c, f_0887C4CC, 0x088CCB48u);
                ARG(0) = G;
                *H(G + 4) = 0;
                *B(m + 1) = 0;
            }
        }
        goto out;
    }
    ARG(0) = 1;
    if (st != 1) goto out;
    ARG(1) = (uint32_t)S8(m + 2);
    if (ARG(1) == 0) {
        *B(m + 2) = 1;
        *B(0x092E88A0u + 123) = 0;
        ARG(1) = 1;
        *B(G + 124) = 1;
        ARG(1) = (uint32_t)S8(m + 7);
        ARG(0) = ARG(1) + ((uint32_t)S8(m + 8) << 1) + 0x80;
        call(c, f_0883C730, 0x088CCBB0u);
        goto out;
    }
    set_s(c, 1, 0x08E70000u);
    if (ARG(1) == 1) {
        set_s(c, 1, G);
        ARG(0) = G; ARG(1) = 0x092E1228u;
        call(c, f_0883C880, 0x088CCBD4u);
        if (RESULT != 0) {
            ARG(0) = (uint32_t)S8(m + 2) + 1;
            *B(m + 2) = (uint8_t)ARG(0);
            call(c, f_08822934, 0x088CCBECu);
            call(c, f_08823304, 0x088CCBF4u);
            call(c, f_0882222C, 0x088CCBFCu);
            ARG(0) = 0xFF000000u; ARG(1) = 0xFF000000u; ARG(2) = 0xFF000000u;
            call(c, f_089E0B64, 0x088CCC0Cu);
            *B(G + 124) = 0;
        }
    } else {
        call(c, f_088CD7E4, 0x088CCC1Cu);
        *B(m + 2) = 0;
        *B(m + 1) = 0;
    }
out:
    set_s(c, 0, *W(sp + 16));
    set_s(c, 1, *W(sp + 20));
    c->r[31] = *W(sp + 24);
    frame_free(c, 0x20);
}


void f_088C2A14(Cpu *c);

/* (x): a 0x100 press on either pad sets +4 to 2, else 0x088C2A14 runs. */
SFA_FUNC(088C1E14, press_or_run_2a14) {
    frame_ra_in(c);
    const uint32_t pads = 0x08E75BA0u;
    ARG(2) = *W(pads + 12);
    ARG(1) = (ARG(2) | *W(pads + 56)) & 0x100;
    uint32_t press = ARG(1);
    ARG(1) = 2;
    if (press != 0) *B(ARG(0) + 4) = 2;
    else { call(c, f_088C2A14, 0x088C1E54u); }
    frame_out(c);
}



void f_0880AEA8(Cpu *c);
void f_088C2A14(Cpu *c);

/* (x): a summoned piece starts: +4 on, +38 / +15 / +14 / +9 0, +12 -1, +13 0x11, +24 7;
 * 0x088C2A14; its x +18 0x158 (0xA0 from the 17th on), y +22 from the 0x08A3B838 table by
 * +3, +86 0x12, +148 3, +164 0; and its sprite panel (0x0880AEA8: the 0x092D9E00 +72 base
 * + 0x200, 0x11 by 0x14). A 0x30 frame keeping s0. */
SFA_FUNC(088C1D48, piece_start) {
    frame_alloc(c, 0x30);
    frame_keep_s(c, 32, 0);
    uint32_t x = ARG(0);
    ARG(0) = (uint32_t)*B(x + 4) + 1;
    *H(x + 38) = 0;
    *B(x + 4) = (uint8_t)ARG(0);
    *B(x + 15) = 0;
    *B(x + 14) = 0;
    *B(x + 9) = 0;
    ARG(1) = 0x11;
    *B(x + 12) = 0xFF;
    ARG(0) = 7;
    *B(x + 13) = 0x11;
    *H(x + 24) = 7;
    frame_keep_ra(c, 36);
    ARG(0) = x; call(c, f_088C2A14, 0x088C1D94u);
    ARG(1) = 0x158;
    uint32_t n = *B(x + 3);
    ARG(0) = n;
    *H(x + 18) = 0x158;
    ARG(1) = (int32_t)n < 17;
    if (ARG(1) == 0) { ARG(1) = 0xA0; *H(x + 18) = 0xA0; }
    ARG(1) = 0x08A3B852u;
    ARG(0) = (uint32_t)S16((n << 1) + 0x08A3B852u - 26);
    ARG(1) = 0x12;
    *H(x + 22) = (uint16_t)ARG(0);
    ARG(0) = 3;
    *H(x + 86) = 0x12;
    *W(x + 148) = 3;
    ARG(0) = 0x092E0000u;
    *W(x + 164) = 0;
    ARG(0) = 0x092D9E00u;
    ARG(1) = *W(0x092D9E00u + 72) + 0x200;
    ARG(0) = 0; ARG(2) = 0; ARG(3) = 0x11; c->r[8] = 0x14;
    call(c, f_0880AEA8, 0x088C1E04u);
    frame_take_ra(c, 36);
    frame_free(c, 0x30);
}



/* The cursor lists the pick uses, one per row (by the piece's index & 3). */
static const uint32_t PICK_LISTS[4] = { 0x08A3B67Cu, 0x08A3B6CEu, 0x08A3B71Eu, 0x08A3B76Eu };

/* The piece's cell from the cursor (t1 already twice it, t0 the cursor block): the row's
 * list entry picks a 20-byte cell (0x08A05AA8 + col), whose byte indexes the 0x08ACCC60
 * table for +84 (+ 0x80); the cursor at t0 + pos picks again for the 0x08ACCC8A table into
 * +11. Register for register as the original's eight unrolled cases. */
static void cell_pick(Cpu *c, uint32_t x, uint32_t pos, uint32_t list, uint32_t col) {
    c->r[10] = list;
    c->r[9] += c->r[10];
    c->r[9] = (uint32_t)S16(c->r[9]);
    c->r[11] = c->r[9] << 4;
    c->r[9] <<= 2;
    c->r[9] = c->r[11] + c->r[9];
    c->r[9] += ARG(3);
    c->r[9] = (uint32_t)S8(c->r[9] + col);
    ARG(2) = c->r[9] + ARG(2);
    ARG(2) = (uint32_t)*B(ARG(2)) + 0x80;
    *H(x + 84) = (uint16_t)ARG(2);
    ARG(2) = (uint32_t)S16(c->r[8] + pos);
    ARG(2) += ARG(2);
    ARG(2) += c->r[10];
    ARG(2) = (uint32_t)S16(ARG(2));
    c->r[8] = ARG(2) << 4;
    ARG(2) <<= 2;
    ARG(2) = c->r[8] + ARG(2);
    ARG(2) += ARG(3);
    ARG(2) = (uint32_t)S8(ARG(2) + col);
    ARG(1) = ARG(2) + ARG(1);
    ARG(1) = *B(ARG(1));
    *B(x + 11) = (uint8_t)ARG(1);
}

/* (x): a summoned piece's look from the cursors (x +3 its index, 13..20 the pieces; the
 * cursor block 0x08B02E3C: +8 the page, +4 / +6 the page's cursor). By the 0x089FFEB0 /
 * 0x089FFED0 jump tables: the piece's row list and the page's cell table (0x08A06690 /
 * 0x08A06398 for page 0, 0x08A06F78 / 0x08A06988 for page 1, the first for indexes 0..3). */
SFA_FUNC(088C2A14, piece_look) {
    uint32_t t0 = get_reg(c, R_T0), t1 = get_reg(c, R_T1), t2 = get_reg(c, R_T2);
    uint32_t x = ARG(0);
    t0 = set_reg(c, R_T0, 0x08B02E3Cu);
    ARG(1) = *B(x + 3);
    ARG(2) = (uint32_t)S16(t0 + 8);
    ARG(1) += 0xFFFFFFF3u;                        /* the piece's index */
    uint32_t i = ARG(1);
    if (ARG(2) == 0) {
        ARG(2) = i < 8;
        if (ARG(2) == 0) return;
        t1 = set_reg(c, R_T1, (uint32_t)S16(t0 + 4));
        t2 = set_reg(c, R_T2, i);
        ARG(3) = 0x08A05AA8u;
        ARG(2) = 0x08ACCC60u;
        t1 = set_reg(c, R_T1, t1 + t1);
        t2 = set_reg(c, R_T2, t2 << 2);
        set_reg(c, R_AT, *W(0x089FFEB0u + t2));     /* the original's jump table */
        ARG(1) = 0x08ACCC8Au;
        cell_pick(c, x, 4, PICK_LISTS[i & 3], i < 4 ? 3048 : 2288);
        t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1); t2 = get_reg(c, R_T2);
    } else {
        ARG(2) = i < 8;
        t2 = set_reg(c, R_T2, i);
        if (ARG(2) == 0) return;
        t1 = set_reg(c, R_T1, (uint32_t)S16(t0 + 6));
        ARG(3) = 0x08A05AA8u;
        ARG(2) = 0x08ACCC60u;
        ARG(1) = 0x08ACCC8Au;
        t2 = set_reg(c, R_T2, t2 << 2);
        set_reg(c, R_AT, *W(0x089FFED0u + t2));     /* the original's jump table */
        t1 = set_reg(c, R_T1, t1 + t1);
        cell_pick(c, x, 6, PICK_LISTS[i & 3], i < 4 ? 5328 : 3808);
    }
}


void f_0880A6CC(Cpu *c);
void f_0880A7B0(Cpu *c);
void f_088C003C(Cpu *c);
void f_088C01F4(Cpu *c);
void f_088C033C(Cpu *c);

/* The record screen's digit loop, register for register: the eight hex digits of s4 from the
 * top (t1 the shift, 28 at the start, a0 already s4 >> 28) into s0 on, t0 set while leading
 * zeroes are blank (the 0x08A3B392 blanks, then the 0x08A3B388 digits), a1 the digit, a3 the
 * next place. The last digit is left to the caller. */
static void record_digits(Cpu *c) {
    do {
        ARG(0) = ARG(0) & 0xF;
        ARG(1) = ARG(0);
        ARG(3) = c->r[16] + 1;
        if (ARG(1) != 0) c->r[8] = 0;
        ARG(0) = (uint32_t)S8(ARG(0) + (c->r[8] == 0 ? c->r[22] : c->r[23]));
        *B(c->r[16]) = (uint8_t)ARG(0);
        c->r[16] = ARG(3);
        c->r[9] = (c->r[9] - 4) & 0xFFFF;
        ARG(0) = c->r[20] >> (c->r[9] & 31);
    } while (c->r[9] != 0);
}

/* One record row's texts (s5 the row, fp the record): its name (the sp + names entry, 8 bytes
 * a row: string, font, x, y, colour), its title (0x088C033C from the sp + titles table, 20 a
 * record) and its number (s1 the row's place, the colour as given). */
static void record_row(Cpu *c, uint32_t names, uint32_t bufs, uint32_t t1, uint32_t t2,
                       uint32_t colour, int own_y, uint32_t ra1, uint32_t ra2, uint32_t ra3) {
    uint32_t sp = c->r[29];
    ARG(1) = *W(sp + names);
    ARG(2) = *W(sp + bufs);
    ARG(0) += ARG(1);
    ARG(1) = ARG(3) + ARG(2);
    ARG(2) = (uint32_t)S16(ARG(0));
    ARG(3) = (uint32_t)S16(ARG(0) + 2);
    c->r[8] = (uint32_t)S16(ARG(0) + 4);
    c->r[9] = (uint32_t)S16(ARG(0) + 6);
    ARG(0) = ARG(1); ARG(1) = ARG(2); ARG(2) = ARG(3); ARG(3) = c->r[8]; c->r[8] = c->r[9];
    c->r[31] = ra1; f_0880A6CC(c);
    ARG(0) = *W(sp + t1);
    ARG(1) = *W(sp + t2);
    c->r[18] += ARG(0);
    ARG(1) = c->r[19] + ARG(1);
    ARG(0) = c->r[18]; c->r[31] = ra2; f_088C033C(c);
    if (own_y) {
        ARG(3) = (uint32_t)S16(c->r[17]);
        ARG(2) = (uint32_t)S16(0x08A3B44Cu);
    } else {
        ARG(0) = *W(sp + 44);
        ARG(3) = (uint32_t)S16(c->r[17]);
        ARG(2) = (uint32_t)S16(ARG(0) + 2);
    }
    ARG(0) = c->r[18]; ARG(1) = 1; c->r[8] = colour;
    c->r[31] = ra3; f_0880A6CC(c);
    ARG(3) = *W(sp + 32);
    ARG(3) = (uint32_t)S16(ARG(3) + 8);
}

/* (x): the records screen (two pads 0x08E75BA0 / 0x08E75BCC; the cursor block 0x08B02E2C:
 * +8 the mode, +4 / +6 its two lists' first rows). Either pad's bit 0x100 leaves (x +4 3).
 * Its titles and frame, the mode and row moves (0x088C01F4 / 0x088C003C, 37 rows), then for
 * both pages the four rows shown: the record's eight-digit value (hex, leading blanks) into
 * the row's buffer, its name, title (0x088C033C) and place. The mode's footer last. A 0xA0
 * frame keeping s0..s7, fp and ra, the screen's tables on it (sp + 40..112). */
SFA_FUNC(088C0D00, records_screen) {
    gaddr sp = frame_alloc(c, 0xA0);
    *W(sp + 116) = get_s(c, 0);
    set_s(c, 0, 0x08E75BA0u);
    ARG(1) = (*W(get_s(c, 0) + 12) | *W(get_s(c, 0) + 56)) & 0x100;
    *W(sp + 120) = get_s(c, 1);
    *W(sp + 124) = get_s(c, 2);
    *W(sp + 128) = get_s(c, 3);
    *W(sp + 132) = get_s(c, 4);
    *W(sp + 136) = get_s(c, 5);
    *W(sp + 140) = get_s(c, 6);
    *W(sp + 144) = get_s(c, 7);
    *W(sp + 148) = get_reg(c, R_S8);
    *W(sp + 152) = return_address(c);
    {
        int leave = ARG(1) != 0;
        ARG(1) = 3;
        if (leave) { *B(ARG(0) + 4) = 3; goto out; }
    }
    ARG(0) = 0x089FFDC8u; ARG(1) = 2; ARG(2) = 0x28; ARG(3) = 0x10; ARG(4) = 0xB;
    call(c, f_0880A6CC, 0x088C0D70u);
    set_s(c, 3, 1);
    ARG(0) = 0x089FFDDCu; ARG(1) = 1; ARG(2) = 0x7A; ARG(3) = 0xC0; ARG(4) = 0xB;
    call(c, f_0880A6CC, 0x088C0D90u);
    ARG(0) = 0; ARG(1) = 0xAA; ARG(2) = 0xC0;
    call(c, f_0880A7B0, 0x088C0DA0u);
    /* the mode (left / right on either pad) */
    set_s(c, 2, 0x08B02E2Cu);
    ARG(1) = (uint32_t)S16(get_s(c, 2) + 8);
    ARG(0) = get_s(c, 0); ARG(2) = 1;
    call(c, f_088C01F4, 0x088C0DB8u);
    *H(get_s(c, 2) + 8) = (uint16_t)RESULT;
    set_s(c, 1, get_s(c, 0) + 0x2C);
    ARG(1) = (uint32_t)S16(get_s(c, 2) + 8);
    ARG(0) = get_s(c, 1); ARG(2) = 1;
    call(c, f_088C01F4, 0x088C0DD0u);
    *H(get_s(c, 2) + 8) = (uint16_t)RESULT;
    ARG(3) = (uint32_t)S16(get_s(c, 2) + 8);
    /* the mode's first row (up / down on either pad) */
    *W(sp + 32) = get_s(c, 2);
    if (ARG(3) == 0 || ARG(3) == get_s(c, 3)) {
        uint32_t at = ARG(3) == 0 ? 4 : 6;
        uint32_t ra1 = ARG(3) == 0 ? 0x088C0DF4u : 0x088C0E30u;
        uint32_t ra2 = ARG(3) == 0 ? 0x088C0E08u : 0x088C0E44u;
        ARG(1) = (uint32_t)S16(get_s(c, 2) + at);
        ARG(0) = get_s(c, 0); ARG(2) = 0x25;
        call(c, f_088C003C, ra1);
        *H(get_s(c, 2) + at) = (uint16_t)RESULT;
        ARG(1) = (uint32_t)S16(get_s(c, 2) + at);
        ARG(0) = get_s(c, 1); ARG(2) = 0x25;
        call(c, f_088C003C, ra2);
        *H(get_s(c, 2) + at) = (uint16_t)RESULT;
        ARG(3) = (uint32_t)S16(get_s(c, 2) + 8);
    }
    /* the screen's tables */
    *H(sp + 36) = 0;
    *W(sp + 40) = 0x08A05AA8u;
    *W(sp + 64) = 0x08A3B188u;
    *W(sp + 60) = 0x08A3B1E8u;
    *W(sp + 56) = 0x08A3B248u;
    *W(sp + 52) = 0x08A3B2A8u;
    *W(sp + 112) = 0x08A3B3CCu;
    *W(sp + 108) = 0x08A3B308u;
    *W(sp + 104) = 0x08A05AACu;
    *W(sp + 48) = 0x08A3B470u;
    *W(sp + 100) = 0x08A3B3ECu;
    *W(sp + 96) = 0x08A3B328u;
    *W(sp + 92) = 0x08A05DA4u;
    *W(sp + 44) = 0x08A3B44Cu;
    *W(sp + 88) = 0x08A3B40Cu;
    *W(sp + 84) = 0x08A3B348u;
    *W(sp + 80) = 0x08A0609Cu;
    *W(sp + 76) = 0x08A3B42Cu;
    *W(sp + 68) = 0x08A06C7Cu;
    *W(sp + 72) = 0x08A3B368u;
    ARG(0) = 0x08A06C7Cu; ARG(1) = 0x08A3B368u; ARG(2) = 0x08A3B42Cu;
    set_s(c, 7, 0x08A3B392u);
    set_s(c, 6, 0x08A3B388u);
    do {
        set_s(c, 5, 0);
        do {
            /* the row's record: fp = (first row + row) mod 38 */
            ARG(0) = *W(sp + 32);
            set_reg(c, R_T0, *H(sp + 36));
            set_reg(c, R_T2, 1);
            set_reg(c, R_T3, *W(sp + 40));
            if (ARG(3) == 0 || ARG(3) == get_reg(c, R_T2)) {
                ARG(0) = (uint32_t)S16(ARG(0) + (ARG(3) == 0 ? 4 : 6));
                set_reg(c, R_S8, (ARG(0) + get_s(c, 5)) & 0xFF);
                ARG(0) = (int32_t)get_reg(c, R_S8) < 38;
            } else ARG(0) = (int32_t)get_reg(c, R_S8) < 38;
            if (ARG(0) == 0) set_reg(c, R_S8, (get_reg(c, R_S8) - 38) & 0xFF);
            set_reg(c, R_T1, 0x1C);
            if (ARG(3) == 0 || ARG(3) == get_reg(c, R_T2)) {
                /* its value from the mode's and page's table, its buffer the row's */
                ARG(0) = (get_reg(c, R_S8) << 4) + (get_reg(c, R_S8) << 2);
                ARG(1) = get_s(c, 5) + get_s(c, 5);
                set_s(c, 0, get_s(c, 5) + ARG(1));
                ARG(0) += get_reg(c, R_T3);
                set_s(c, 0, get_s(c, 0) << (2));
                static const uint32_t val_off[2][2] = { { 0, 760 }, { 1520, 4560 } };
                static const uint32_t buf_slot[2][2] = { { 64, 60 }, { 56, 52 } };
                int mode = ARG(3) != 0, page = get_reg(c, R_T0) != 0;
                ARG(1) = *W(sp + buf_slot[mode][page]);
                set_s(c, 4, *W(ARG(0) + val_off[mode][page]));
                set_s(c, 0, get_s(c, 0) + (ARG(1)));
            } else ARG(0) = get_reg(c, R_S8) << 4;
            set_reg(c, R_T0, get_reg(c, R_T2));
            ARG(0) = get_s(c, 4) >> (get_reg(c, R_T1) & 31);
            record_digits(c);
            ARG(0) = (uint32_t)S8((get_s(c, 4) & 0xF) + get_s(c, 6));
            ARG(1) = *W(sp + 32);
            *B(ARG(3)) = (uint8_t)ARG(0);
            ARG(3) = (uint32_t)S16(ARG(1) + 8);
            set_reg(c, R_T0, *H(sp + 36));
            set_s(c, 0, get_s(c, 0) + (1));
            set_reg(c, R_T1, *W(sp + 48));
            if (ARG(3) == 0 || ARG(3) == 1) {
                int mode = ARG(3) != 0;
                if (mode) ARG(0) = 1;
                set_s(c, 3, get_reg(c, R_S8) << 4);
                ARG(0) = get_reg(c, R_S8) << 2;
                ARG(1) = get_s(c, 5) + get_s(c, 5);
                set_s(c, 3, get_s(c, 3) + (ARG(0)));
                ARG(3) = get_s(c, 5) + ARG(1);
                set_s(c, 1, get_s(c, 5) + get_s(c, 5));
                ARG(3) <<= 2;
                ARG(0) = get_s(c, 5) << 3;
                set_s(c, 2, get_s(c, 5) << 2);
                set_s(c, 1, get_s(c, 1) + (get_reg(c, R_T1)));
                if (!mode) {
                    if (get_reg(c, R_T0) == 0) record_row(c, 112, 64, 108, 104, 1, 1, 0x088C10F4u, 0x088C110Cu, 0x088C1128u);
                    else record_row(c, 100, 60, 96, 92, 4, 0, 0x088C116Cu, 0x088C1184u, 0x088C11A0u);
                } else {
                    if (get_reg(c, R_T0) == 0) record_row(c, 88, 56, 84, 80, 6, 1, 0x088C1218u, 0x088C1230u, 0x088C124Cu);
                    else record_row(c, 76, 52, 72, 68, 3, 0, 0x088C1290u, 0x088C12A8u, 0x088C12C4u);
                }
            } else {
                ARG(0) = 1;
                set_s(c, 3, get_reg(c, R_S8) << 4);
            }
            set_s(c, 5, (get_s(c, 5) + 1) & 0xFFFF);
            ARG(0) = (int32_t)get_s(c, 5) < 4;
            set_reg(c, R_T0, *H(sp + 36));
        } while (ARG(0) != 0);
        ARG(0) = (get_reg(c, R_T0) + 1) & 0xFFFF;
        ARG(1) = (int32_t)ARG(0) < 2;
        *H(sp + 36) = (uint16_t)ARG(0);
    } while (ARG(1) != 0);
    /* the mode's footer */
    ARG(0) = 1;
    if (ARG(3) == 0 || ARG(3) == ARG(0)) {
        ARG(0) = ARG(3) == 0 ? 0x089FFDF0u : 0x089FFDF4u;
        ARG(1) = 2; ARG(2) = 0x130; set_reg(c, R_T0, 9);
        uint32_t ra = ARG(3) == 0 ? 0x088C1318u : 0x088C1340u;
        ARG(3) = 0xC0;
        call(c, f_0880A6CC, ra);
    } else ARG(0) = 0x08A00000u;
out:
    set_s(c, 0, *W(sp + 116));
    set_s(c, 1, *W(sp + 120));
    set_s(c, 2, *W(sp + 124));
    set_s(c, 3, *W(sp + 128));
    set_s(c, 4, *W(sp + 132));
    set_s(c, 5, *W(sp + 136));
    set_s(c, 6, *W(sp + 140));
    set_s(c, 7, *W(sp + 144));
    set_reg(c, R_S8, *W(sp + 148));
    set_return_address(c, *W(sp + 152));
    frame_free(c, 0xA0);
}


#define CUR 0x08B02E3Cu   /* the cursor block: +8 the mode, +4 / +6 the modes' first rows */

void f_0880A6CC(Cpu *c);
void f_0880A7B0(Cpu *c);
void f_088C1450(Cpu *c);
void f_088C1608(Cpu *c);
void f_088C1750(Cpu *c);

static const uint32_t RA_A[8] = { 0x088C20F8u, 0x088C2118u, 0x088C2148u, 0x088C2164u, 0x088C2194u, 0x088C21ACu, 0x088C21DCu, 0x088C21F4u };

static const uint32_t RA_B[8] = { 0x088C2308u, 0x088C232Cu, 0x088C235Cu, 0x088C2374u, 0x088C23A4u, 0x088C23BCu, 0x088C23ECu, 0x088C2404u };

static const uint32_t RA_C[8] = { 0x088C25BCu, 0x088C25DCu, 0x088C260Cu, 0x088C2628u, 0x088C2658u, 0x088C2670u, 0x088C26A0u, 0x088C26B8u };

static const uint32_t RA_D[8] = { 0x088C27E0u, 0x088C2804u, 0x088C2834u, 0x088C284Cu, 0x088C287Cu, 0x088C2894u, 0x088C28C4u, 0x088C28DCu };

enum { TR_START, TR_AT_MODE1, TR_AT_MODE0 };

/* A page's four rows of three-digit values (hex, leading zeroes blank) as the original's
 * first three pages run it: the record for (first row + row) through the s7 list, its value
 * at s6 + 20 record + off, written into the row's buffer (r[buf] + 8 row) and drawn at the
 * r[text] rects (0x0880A6CC). s3 / s1 the digit and blank tables, t2 the leading flag, t1
 * the shift, a1 the next place. */
static void value_rows(Cpu *c, uint32_t cur, uint32_t off, int buf, int text, uint32_t ra) {
    c->r[18] = 0;
    do {
        ARG(0) += c->r[18];
        ARG(0) += ARG(0);
        ARG(0) += c->r[23];
        ARG(0) = (uint32_t)S16(ARG(0));
        ARG(3) = c->r[18] << 3;
        ARG(1) = ARG(0) << 4;
        ARG(0) <<= 2;
        ARG(0) = ARG(1) + ARG(0) + c->r[22];
        c->r[8] = (uint32_t)S16(ARG(0) + off);
        ARG(0) = ARG(3) + c->r[buf];
        c->r[10] = 1;
        c->r[9] = 8;
        ARG(2) = ARG(0);
        ARG(1) = c->r[8] >> (c->r[9] & 31);
        for (;;) {
            c->r[11] = ARG(1) & 0xF;
            RETURN(c->r[11]);
            ARG(1) = ARG(2) + 1;
            if (RESULT != 0) c->r[10] = 0;
            c->r[11] = (uint32_t)S8(c->r[11] + (c->r[10] == 0 ? c->r[16] : c->r[17]));
            *B(ARG(2)) = (uint8_t)c->r[11];
            ARG(2) = ARG(1);
            c->r[9] = (c->r[9] - 4) & 0xFFFF;
            if (c->r[9] == 0) break;
            ARG(1) = c->r[8] >> (c->r[9] & 31);
        }
        ARG(2) = (uint32_t)S8((c->r[8] & 0xF) + c->r[16]);
        ARG(3) += c->r[text];
        *B(ARG(1)) = (uint8_t)ARG(2);
        ARG(1) = (uint32_t)S16(ARG(3));
        ARG(2) = (uint32_t)S16(ARG(3) + 2);
        c->r[8] = (uint32_t)S16(ARG(3) + 6);
        ARG(3) = (uint32_t)S16(ARG(3) + 4);
        c->r[31] = ra; f_0880A6CC(c);
        c->r[18] = (c->r[18] + 1) & 0xFFFF;
        ARG(1) = (int32_t)c->r[18] < 4;
        ARG(0) = (uint32_t)S16(c->r[19] + cur);
    } while (ARG(1) != 0);
}

/* The four rows' names on a left page (0x088C1750 copies the record's name from s6 +
 * nameoff, 20 a record, into the buffers at buf2.., drawn at x 0x08A3B83E, the 0x08A3B868 y
 * column): the first row's record by the s7 list, the others by their own lists (sp + 44 /
 * 40 / 36). r[rr] the row's buffer, r[ry] the y column. */
static void name_rows_left(Cpu *c, uint32_t cur, uint32_t nameoff, uint32_t buf2, uint32_t col,
                           int rr, int ry, const uint32_t ra[8]) {
    uint32_t sp = c->r[29];
    ARG(0) += ARG(0);
    ARG(0) += c->r[23];
    ARG(0) = (uint32_t)S16(ARG(0));
    c->r[18] = c->r[22] + nameoff;
    ARG(1) = (ARG(0) << 4) + (ARG(0) << 2) + c->r[18];
    c->r[20] = buf2;
    ARG(0) = c->r[20]; c->r[31] = ra[0]; f_088C1750(c);
    c->r[21] = 0x08A40000u;
    ARG(2) = (uint32_t)S16(0x08A3B83Eu);
    ARG(3) = (uint32_t)S16(0x08A3B868u);
    ARG(0) = c->r[20]; ARG(1) = 1; c->r[8] = col;
    c->r[31] = ra[1]; f_0880A6CC(c);
    static const uint32_t lists[3] = { 44, 40, 36 };
    for (int i = 1; i <= 3; i++) {
        ARG(0) = (uint32_t)S16(c->r[19] + cur);
        ARG(1) = *W(sp + lists[i - 1]);
        ARG(0) = ARG(0) + ARG(0) + ARG(1);
        ARG(1) = (uint32_t)S16(ARG(0));
        int row = rr;
        if (i < 3) c->r[rr] = c->r[20] + 4 * (uint32_t)i;
        else { c->r[20] += 0xC; row = 20; }
        ARG(2) = ARG(1) << 4;
        ARG(1) <<= 2;
        ARG(1) = ARG(2) + ARG(1);
        ARG(0) = c->r[row];
        ARG(1) += c->r[18];
        c->r[31] = ra[2 * i]; f_088C1750(c);
        if (i == 1) c->r[ry] = *W(sp + 32);
        ARG(2) = (uint32_t)S16(c->r[21] - 18370);
        ARG(3) = (uint32_t)S16(c->r[ry] + 2 * (uint32_t)i);
        ARG(0) = c->r[row]; ARG(1) = 1; c->r[8] = col;
        c->r[31] = ra[2 * i + 1]; f_0880A6CC(c);
    }
}

/* The same on a right page (x 0x08A3B840; s0 the name base, s1 the buffers, s4 the row's
 * buffer, s5 the y column 0x08A3B868), then the screen's footer text. */
static void name_rows_right(Cpu *c, uint32_t cur, uint32_t nameoff, uint32_t buf2, uint32_t col,
                            const uint32_t ra[8], uint32_t footer, uint32_t fra) {
    uint32_t sp = c->r[29];
    ARG(0) += ARG(0);
    ARG(0) += c->r[23];
    ARG(0) = (uint32_t)S16(ARG(0));
    c->r[16] = c->r[22] + nameoff;
    ARG(1) = (ARG(0) << 4) + (ARG(0) << 2) + c->r[16];
    c->r[17] = buf2;
    ARG(0) = c->r[17]; c->r[31] = ra[0]; f_088C1750(c);
    c->r[18] = 0x08A3B83Eu;
    ARG(2) = (uint32_t)S16(c->r[18] + 2);
    ARG(3) = (uint32_t)S16(0x08A3B868u);
    ARG(0) = c->r[17]; ARG(1) = 1; c->r[8] = col;
    c->r[31] = ra[1]; f_0880A6CC(c);
    static const uint32_t lists[3] = { 44, 40, 36 };
    for (int i = 1; i <= 3; i++) {
        ARG(0) = (uint32_t)S16(c->r[19] + cur);
        ARG(1) = *W(sp + lists[i - 1]);
        ARG(0) = ARG(0) + ARG(0) + ARG(1);
        ARG(1) = (uint32_t)S16(ARG(0));
        int row = 20;
        if (i < 3) c->r[20] = c->r[17] + 4 * (uint32_t)i;
        else { c->r[17] += 0xC; row = 17; }
        ARG(2) = ARG(1) << 4;
        ARG(1) <<= 2;
        ARG(1) = ARG(2) + ARG(1);
        ARG(0) = c->r[row];
        ARG(1) += c->r[16];
        c->r[31] = ra[2 * i]; f_088C1750(c);
        ARG(2) = (uint32_t)S16(c->r[18] + 2);
        ARG(3) = (uint32_t)S16(c->r[21] + 2 * (uint32_t)i);
        ARG(0) = c->r[row]; ARG(1) = 1; c->r[8] = col;
        c->r[31] = ra[2 * i + 1]; f_0880A6CC(c);
    }
    ARG(0) = footer; ARG(1) = 2; ARG(2) = 0x130; ARG(3) = 0xC0; c->r[8] = 9;
    c->r[31] = fra; f_0880A6CC(c);
}

/* the mode's first row moved by either pad (0x088C1450, 37 rows), then the screen's tables */
static void mode_setup(Cpu *c, uint32_t cur, uint32_t ra1, uint32_t ra2) {
    uint32_t sp = c->r[29];
    ARG(0) = c->r[21]; ARG(2) = 0x25;
    c->r[31] = ra1; f_088C1450(c);
    *H(c->r[19] + cur) = (uint16_t)RESULT;
    ARG(1) = (uint32_t)S16(c->r[19] + cur);
    ARG(0) = c->r[16]; ARG(2) = 0x25;
    c->r[31] = ra2; f_088C1450(c);
    *H(c->r[19] + cur) = (uint16_t)RESULT;
    *W(sp + 44) = 0x08A3B6CEu;
    *W(sp + 32) = 0x08A3B868u;
    *W(sp + 40) = 0x08A3B71Eu;
    *W(sp + 36) = 0x08A3B76Eu;
    ARG(1) = 0x08A3B76Eu;
    ARG(2) = 0x08A3B868u;
    ARG(0) = (uint32_t)S16(c->r[19] + cur);
    c->r[17] = 0x08A3B642u;   /* blank */
    c->r[16] = 0x08A3B638u;   /* digits */
    c->r[23] = 0x08A3B67Cu;   /* the first row's list */
    c->r[22] = 0x08A05AA8u;   /* the records */
    c->r[18] = 0;
}

/* (x): the time records screen, as the records screen 0x088C0D00 with three-digit values:
 * either pad's 0x100 leaves (x +4 3); the titles, the mode (0x088C1608), and for the mode
 * (0 / 1) its first row and both pages (values at records +2292 / +3052 or +3812 / +5332,
 * names at +2284 / +3044 or +3804 / +5324) and the mode's footer. A 0x60 frame keeping
 * s0..s7, fp and ra; two more entries where the original branches in for each mode. */
static void time_records_run(Cpu *c, int entry) {
    uint32_t sp;
    if (entry == TR_AT_MODE1) { sp = c->r[29]; ARG(0) = (int32_t)ARG(0) < 2; goto mode_pick; }
    if (entry == TR_AT_MODE0) { sp = c->r[29]; ARG(1) = (uint32_t)S16(c->r[19] + 4); goto mode0; }
    c->r[29] -= 0x60;
    sp = c->r[29];
    *W(sp + 76) = c->r[21];
    c->r[21] = 0x08E75BA0u;
    ARG(1) = (*W(c->r[21] + 12) | *W(c->r[21] + 56)) & 0x100;
    *W(sp + 56) = c->r[16];
    *W(sp + 60) = c->r[17];
    *W(sp + 64) = c->r[18];
    *W(sp + 68) = c->r[19];
    *W(sp + 72) = c->r[20];
    *W(sp + 80) = c->r[22];
    *W(sp + 84) = c->r[23];
    *W(sp + 88) = c->r[30];
    *W(sp + 92) = c->r[31];
    {
        int leave = ARG(1) != 0;
        ARG(1) = 3;
        if (leave) { *B(ARG(0) + 4) = 3; goto out; }
    }
    ARG(0) = 0x089FFE38u; ARG(1) = 2; ARG(2) = 0x20; ARG(3) = 0x10; c->r[8] = 0xB;
    f_0880A6CC(c);
    ARG(0) = 0x089FFE50u; ARG(1) = 1; ARG(2) = 0x7A; ARG(3) = 0xC0; c->r[8] = 0xB;
    f_0880A6CC(c);
    ARG(0) = 0; ARG(1) = 0xAA; ARG(2) = 0xC0;
    f_0880A7B0(c);
    c->r[19] = CUR;
    ARG(1) = (uint32_t)S16(CUR + 8);
    ARG(0) = c->r[21]; ARG(2) = 1;
    f_088C1608(c);
    *H(CUR + 8) = (uint16_t)RESULT;
    c->r[16] = c->r[21] + 0x2C;
    ARG(1) = (uint32_t)S16(CUR + 8);
    ARG(0) = c->r[16]; ARG(2) = 1;
    f_088C1608(c);
    *H(CUR + 8) = (uint16_t)RESULT;
    ARG(0) = (uint32_t)S16(CUR + 8);
    if ((int32_t)ARG(0) > 0) {
        ARG(0) = (int32_t)ARG(0) < 2;
        goto mode_pick;
    }
    if ((int32_t)ARG(0) < 0) goto out;
    ARG(1) = (uint32_t)S16(CUR + 4);
mode0:
    mode_setup(c, 4, 0x088C1F70u, 0x088C1F84u);
    c->r[21] = 0x08A3B538u;
    c->r[20] = 0x08A3B7BEu;
    c->r[30] = 0x08A3B558u;
    value_rows(c, 4, 2292, 21, 20, 0x088C20ACu);
    *W(sp + 48) = c->r[23];
    *W(sp + 52) = c->r[22];
    name_rows_left(c, 4, 0x8EC, 0x08A3B5B8u, 1, 23, 22, RA_A);
    ARG(0) = (uint32_t)S16(c->r[19] + 4);
    c->r[21] = c->r[22];
    c->r[20] = 0x08A3B7DEu;
    c->r[23] = *W(sp + 48);
    c->r[22] = *W(sp + 52);
    value_rows(c, 4, 3052, 30, 20, 0x088C22C4u);
    name_rows_right(c, 4, 0xBE4, 0x08A3B5D8u, 4, RA_B, 0x089FFE64u, 0x088C2420u);
    goto out;
mode_pick:
    if (ARG(0) == 0) goto out;
    ARG(1) = (uint32_t)S16(c->r[19] + 6);
    mode_setup(c, 6, 0x088C2434u, 0x088C2448u);
    c->r[21] = 0x08A3B578u;
    c->r[20] = 0x08A3B7FEu;
    c->r[30] = 0x08A3B598u;
    value_rows(c, 6, 3812, 21, 20, 0x088C2570u);
    *W(sp + 48) = c->r[16];
    *W(sp + 52) = c->r[30];
    name_rows_left(c, 6, 0xEDC, 0x08A3B5F8u, 6, 30, 16, RA_C);
    ARG(0) = (uint32_t)S16(c->r[19] + 6);
    c->r[21] = c->r[16];
    c->r[20] = 0x08A3B81Eu;
    c->r[30] = *W(sp + 52);
    c->r[18] = 0;
    c->r[16] = *W(sp + 48);
    /* the second page's values, as the original runs this last one */
    do {
        ARG(0) += c->r[18];
        ARG(0) += ARG(0);
        ARG(0) += c->r[23];
        ARG(1) = (uint32_t)S16(ARG(0));
        ARG(0) = 1;
        ARG(2) = (ARG(1) << 4) + (ARG(1) << 2);
        ARG(3) = c->r[18] << 3;
        ARG(2) += c->r[22];
        c->r[10] = ARG(3) + c->r[30];
        ARG(1) = 8;
        ARG(2) = (uint32_t)S16(ARG(2) + 5332);
        c->r[8] = c->r[10];
        c->r[9] = ARG(2) >> (ARG(1) & 31);
        for (;;) {
            c->r[11] = c->r[9] & 0xF;
            RETURN(c->r[11]);
            c->r[9] = c->r[8] + 1;
            if (RESULT != 0) ARG(0) = 0;
            c->r[11] = (uint32_t)S8(c->r[11] + (ARG(0) == 0 ? c->r[16] : c->r[17]));
            *B(c->r[8]) = (uint8_t)c->r[11];
            c->r[8] = c->r[9];
            ARG(1) = (ARG(1) - 4) & 0xFFFF;
            if (ARG(1) == 0) break;
            c->r[9] = ARG(2) >> (ARG(1) & 31);
        }
        ARG(0) = (uint32_t)S8((ARG(2) & 0xF) + c->r[16]);
        ARG(1) = ARG(3) + c->r[20];
        *B(c->r[9]) = (uint8_t)ARG(0);
        ARG(2) = (uint32_t)S16(ARG(1));
        ARG(3) = (uint32_t)S16(ARG(1) + 2);
        c->r[8] = (uint32_t)S16(ARG(1) + 4);
        c->r[9] = (uint32_t)S16(ARG(1) + 6);
        ARG(1) = ARG(2); ARG(2) = ARG(3); ARG(3) = c->r[8];
        ARG(0) = c->r[10]; c->r[8] = c->r[9];
        f_0880A6CC(c);
        c->r[18] = (c->r[18] + 1) & 0xFFFF;
        ARG(1) = (int32_t)c->r[18] < 4;
        ARG(0) = (uint32_t)S16(c->r[19] + 6);
    } while (ARG(1) != 0);
    name_rows_right(c, 6, 0x14CC, 0x08A3B618u, 3, RA_D, 0x089FFE68u, 0x088C28F8u);
out:
    c->r[16] = *W(sp + 56);
    c->r[17] = *W(sp + 60);
    c->r[18] = *W(sp + 64);
    c->r[19] = *W(sp + 68);
    c->r[20] = *W(sp + 72);
    c->r[21] = *W(sp + 76);
    c->r[22] = *W(sp + 80);
    c->r[23] = *W(sp + 84);
    c->r[30] = *W(sp + 88);
    c->r[31] = *W(sp + 92);
    c->r[29] += 0x60;
}

SFA_FUNC(088C1E60, time_records_screen) { time_records_run(c, TR_START); }

/* Where the original branches in: the mode test (a0 the mode), and mode 0's rows. */
SFA_FUNC(088C1F4C, time_records_at_mode1) { time_records_run(c, TR_AT_MODE1); }

SFA_FUNC(088C1F60, time_records_at_mode0) { time_records_run(c, TR_AT_MODE0); }
