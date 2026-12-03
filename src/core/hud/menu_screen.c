/* A menu screen's pieces: its start with the list-0x7D objects, and its cursor moving (the sound
 * object and the three tickers' new speeds), an overlay's step and a child object's step.
 *
 * Offsets stay numbers until something shows what they are.
 */
#include "../decomp.h"
#include "../frames.h"
#include "../guest_mem.h"
#include "../select/slot_tables.h"

void f_088AC360(Cpu *c);   /* (menu): whether the cursor moved */
void f_08822F1C(Cpu *c);   /* (list, type): an object made */

#define TICKER_1       0x08B027C8u   /* +10, +14: its speeds */
#define TICKER_2       0x08B027F8u
#define TICKER_3       0x08B02828u

/* (menu): when the cursor moved, an object of list 0x7F type 3 in use, +80 = 1, +17 counts on, +21
   cleared and the three tickers' speeds set. */
SFA_FUNC(088ABBA4, menu_cursor_moved) {
    gaddr menu = ARG(0);
    f_088AC360(c);
    if (RESULT == 0) return;
    ARG(0) = 0x7F; ARG(1) = 3; f_08822F1C(c);
    gaddr made = RESULT;
    if (made != 0) *B(made) = 1;
    *B(menu + 80) = 1;
    *B(menu + 17) = (uint8_t)(*B(menu + 17) + 1);
    *B(menu + 21) = 0;
    *H(TICKER_1 + 10) = 0x2D2D; *H(TICKER_1 + 14) = 0xFD2E;
    *H(TICKER_2 + 10) = 0x12D2; *H(TICKER_2 + 14) = 0xFED3;
    *H(TICKER_3 + 10) = 0x2D2D; *H(TICKER_3 + 14) = 0xFD2E;
}

void f_088B3D94(Cpu *c);   /* (screen) */
void f_088B3258(Cpu *c);   /* (list, n): an object of the list */
void f_08822EAC(Cpu *c);   /* (list, n): an object made */
void f_088B3C34(Cpu *c);   /* (screen): its eleven palettes */

#define GAME           0x08E75910u
#define SCREEN_LEVEL   0x095176F3u   /* s8: at 20 or more, the screen's extra objects */

/* (screen): counted on, 0x088B3D94, +3, +8 .. +10 and GAME + 10 cleared; with SCREEN_LEVEL at 20 or
   more the list-0x7D objects 0 - 3 and 4 - 7 (those in use, +10 = 2, +78 cleared); then its eleven
   palettes. */
SFA_FUNC(088B3144, menu_screen_start_7d_2) {
    gaddr screen = ARG(0);
    *B(screen + 2) = (uint8_t)(*B(screen + 2) + 1);
    f_088B3D94(c);
    *B(screen + 3) = 0;
    *H(GAME + 10) = 0;
    *B(screen + 10) = 0; *B(screen + 9) = 0; *B(screen + 8) = 0;
    if (S8(SCREEN_LEVEL) >= 20) {
        for (uint32_t i = 0; i < 4; i++) { ARG(0) = 0x7D; ARG(1) = i; f_088B3258(c); }
        for (uint32_t i = 4; i < 8; i++) {
            ARG(0) = 0x7D; ARG(1) = i; f_08822EAC(c);
            gaddr made = RESULT;
            *B(made) = 1; *B(made + 10) = 2; *B(made + 78) = 0;
        }
    }
    ARG(0) = screen; f_088B3C34(c);
}

void rt_call_indirect(Cpu *c, uint32_t addr);
void f_088B118C(Cpu *c);   /* (overlay) */
void f_088BDB9C(Cpu *c);   /* (object): with no parent */

#define OVERLAY_STEPS  0x08A2FBB8u   /* by +5 */
#define CHILD_STEPS    0x08A3AFD8u   /* by +128 */

/* (overlay): its step by +5, +100 cleared (set first while GAME + 16's high byte is 0), then
   0x088B118C. */
SFA_FUNC(088B0C20, menu_overlay_step) {
    gaddr overlay = ARG(0);
    gaddr step = *W(OVERLAY_STEPS + ((uint32_t)*B(overlay + 5) << 2));
    ARG(1) = step;
    rt_call_indirect(c, step);
    if ((((int32_t)S16(GAME + 16) & 0xFF00) >> 8) == 0) *W(overlay + 100) = 1;
    if (*W(overlay + 100) != 0) *W(overlay + 100) = 0;
    ARG(0) = overlay; f_088B118C(c);
}

/* (object): its step by +128 while GAME + 4 is set, its parent (+124) points back at it (+92) and the
   parent is on its way; else, without that, 0x088BDB9C. */
SFA_FUNC(088BDAB8, child_object_step) {
    gaddr object = ARG(0), parent = *W(object + 124);
    ARG(1) = parent;
    if (*H(GAME + 4) == 0 || *W(parent + 92) != object) { f_088BDB9C(c); return; }
    if (*B(parent + 4) == 0) return;
    gaddr step = *W(CHILD_STEPS + ((uint32_t)*B(object + 128) << 2));
    ARG(1) = step;
    rt_call_indirect(c, step);
}

void f_088B3040(Cpu *c); void f_088B30A8(Cpu *c); void f_088B3110(Cpu *c); void f_088B3698(Cpu *c);
void f_08887AFC(Cpu *c); void f_08837690(Cpu *c); void f_0880B6CC(Cpu *c); void f_088B3DCC(Cpu *c);
void f_0881EE84(Cpu *c); void f_0881A040(Cpu *c);

#define G_FRAMES       14            /* s16 */
#define SCREEN_OWN     0x09525DE3u   /* s8: the screen's own steps */
#define SCREEN_MENU    0x08B0284Cu   /* s16 at +0: not negative while it shows */

/* The screen's frame: counted, its own steps (0x088B30A8, with SCREEN_OWN set) or the other ones
   (0x088B3040), then while the menu shows 0x088B3698 or 0x088B3110 with it; then the frame's common
   work (0x08887AFC, 0x08837690, 0x0880B6CC, 0x088B3DCC with the menu, 0x0881EE84, 0x0881A040). */
SFA_FUNC(088B2F2C, mode_frame_284c) {
    uint32_t back = c->r[31];   /* the caller's return address comes back as the PSP code leaves it */
    *H(GAME + G_FRAMES) = (uint16_t)(S16(GAME + G_FRAMES) + 1);
    int32_t own = S8(SCREEN_OWN);
    ARG(0) = (uint32_t)own;
    if (own != 0) {
        f_088B30A8(c);
        if (S16(SCREEN_MENU) >= 0) { ARG(0) = SCREEN_MENU; f_088B3698(c); }
    } else {
        f_088B3040(c);
        if (S16(SCREEN_MENU) >= 0) { ARG(0) = SCREEN_MENU; f_088B3110(c); }
    }
    f_08887AFC(c);
    f_08837690(c);
    f_0880B6CC(c);
    ARG(0) = SCREEN_MENU; f_088B3DCC(c);
    f_0881EE84(c);
    f_0881A040(c);
    c->r[31] = back;
}

void f_088AC488(Cpu *c);   /* (0, 4, 0, 1) */
void f_08821424(Cpu *c);   /* (object): drawn */
void f_088BD8B0(Cpu *c); void f_088BD918(Cpu *c); void f_088BDA8C(Cpu *c);

/* (overlay): hidden (+1 cleared); while GAME + 16's high byte is set, 0x088AC488 (0, 4, 0, 1), drawn
   and 0x092E22E0 = 1. */
SFA_FUNC(088B118C, menu_overlay) {
    gaddr overlay = ARG(0);
    *B(overlay + 1) = 0;
    if ((((int32_t)S16(GAME + 16) & 0xFF00) >> 8) == 0) return;
    ARG(0) = 0; ARG(1) = 4; ARG(2) = 0; ARG(3) = 1; f_088AC488(c);
    ARG(0) = overlay; f_08821424(c);
    *W(0x092E22E0u) = 1;
}

/* (object): while its owner is in use and points back at it (+104): 0x088BD8B0 on its first step,
   else 0x088BD918; otherwise 0x088BDA8C. */
SFA_FUNC(088BD844, owned_object_step) {
    gaddr object = ARG(0), owner = *W(object + 88);
    if (*B(owner) != 0 && *W(owner + 104) == object) {
        if (*B(object + 4) == 0) f_088BD8B0(c);
        else f_088BD918(c);
    } else f_088BDA8C(c);
}

void f_0887C4CC(Cpu *c);   /* (0, n, 0xC0): a sound */

#define PADS           0x08E75BA0u   /* +12 and +56: the buttons pressed on the two pads */
#define MENU_CURSOR    (0x09523C60u + 9)   /* s8: 1 right, -1 left */

static void menu_sound(Cpu *c, uint32_t n) { ARG(0) = 0; ARG(1) = n; ARG(2) = 0xC0; f_0887C4CC(c); }

/* (menu): the pads: right / left set the cursor to 1 / -1 (with sound 0x38 when it changes); confirm
   (0x100) gives -1 with sound 0x2F, back (0x8080) the cursor with sound 0x39 (both clearing it); else
   0. */
SFA_FUNC(0888BBB4, menu_pad_lr) {
    uint32_t pressed = *W(PADS + 12) | *W(PADS + 56);
    if (pressed & 8) { if (S8(MENU_CURSOR) != 1) { menu_sound(c, 0x38); *B(MENU_CURSOR) = 1; } }
    else if (pressed & 4) { if (S8(MENU_CURSOR) != -1) { menu_sound(c, 0x38); *B(MENU_CURSOR) = 0xFF; } }
    uint32_t answer = 0;
    if (pressed & 0x100) { menu_sound(c, 0x2F); *B(MENU_CURSOR) = 0; answer = 0xFFFFFFFFu; }
    else if (pressed & 0x8080) { menu_sound(c, 0x39); answer = (uint32_t)S8(MENU_CURSOR); *B(MENU_CURSOR) = 0; }
    RETURN(answer);
}

/* ---- two screen objects ------------------------------------------------------------------------ */

void f_0880AEA8(Cpu *c);   /* (0, colours, 0, slot, n): a palette slot set */
void rt_call_indirect(Cpu *c, uint32_t addr);

/* The screen objects' common set-up: +9 and +11 .. +14 cleared, +24 = 7, colour 0x1C, +148 = 3, +164
   cleared, then palette list 28's colours into slot 0 (5 lines). */
static void screen_object_setup(Cpu *c, gaddr object) {
    *B(object + 12) = 0; *B(object + 14) = 0; *B(object + 9) = 0;
    *H(object + 24) = 7;
    *B(object + 11) = 0;
    *H(object + 86) = 0x1C;
    *W(object + 148) = 3;
    *W(object + 164) = 0;
    CALL5(f_0880AEA8, 0, *W(list_palettes_at(28)), 0, 0, 5);
}

/* (object): the next state, at (0xC0, 0x78; 0xB8 with +10 set), picture +84 by +10 (8, 0x25, 0x2C,
   then 0x25), and the common set-up. */
SFA_FUNC(088455D0, screen_object_start) {
    gaddr object = ARG(0);
    *B(object + 4) = (uint8_t)(*B(object + 4) + 1);
    *H(object + 18) = 0xC0;
    uint32_t v = *B(object + 10);
    *H(object + 22) = v != 0 ? 0xB8 : 0x78;
    *H(object + 84) = v == 0 ? 8 : v == 2 ? 0x2C : 0x25;
    *B(object + 13) = 0;
    screen_object_setup(c, object);
}

/* (object): its kind picks its state (0x08A07898), place (0x08A07860) and picture (+84, 0x08A078A6);
   the common set-up; then its step (0x08A078B4 by its state). */
SFA_FUNC(08818D28, screen_object_from_tables) {
    gaddr object = ARG(0);
    uint32_t kind = *B(object + 3);
    *B(object + 4) = *B(0x08A07898u + kind);
    *H(object + 18) = *H(0x08A07860u + 4 * kind);
    *H(object + 22) = *H(0x08A07860u + 4 * kind + 2);
    *B(object + 9) = 0;
    *H(object + 84) = *B(0x08A078A6u + kind);
    *B(object + 13) = 0;
    screen_object_setup(c, object);
    uint32_t step = *W(0x08A078B4u + 4 * *B(object + 4));
    ARG(1) = step; ARG(0) = object;
    rt_call_indirect(c, step);
}

/* (screen): counted on, +8 .. +10 cleared, 0x088B3D94, +3 and GAME + 10 cleared; with SCREEN_LEVEL at
   11 or more (unsigned) ten objects of list 0x7D, kind 9, in use, their +78 counting down from 10;
   then its eleven palettes. */
SFA_FUNC(088B36CC, menu_screen_start_7d) {
    gaddr screen = ARG(0);
    *B(screen + 2) = (uint8_t)(*B(screen + 2) + 1);
    *B(screen + 10) = 0;
    *B(screen + 9) = 0;
    *B(screen + 8) = 0;
    f_088B3D94(c);
    *B(screen + 3) = 0;
    *H(GAME + 10) = 0;
    if ((uint32_t)S8(SCREEN_LEVEL) >= 0xBu) {
        for (uint32_t k = 0xA; k != 0; k--) {
            ARG(0) = 0x7D; ARG(1) = 9; f_08822EAC(c);
            gaddr made = RESULT;
            *B(made + 78) = (uint8_t)k;
            *B(made) = 1;
        }
    }
    ARG(0) = screen; f_088B3C34(c);
}

void f_08823338(Cpu *c);   /* (kind, n): a sound asked for */

#define MENU_STEPS     0x08A2C730u   /* by +17 */

/* (menu): with a press (GAME + 16's high byte), 0x088AC488 (0, 4, 0, 1) and palette list 0x08A34D18
   (2, .., 0, 0x20, 0x10), and a waiting move (+96 at +95) needs the sound 7 / 0xD to go on (+95 on);
   without a press +96 catches up with +95. Then its step by +17. */
SFA_FUNC(088AB6BC, menu_step_sound) {
    gaddr menu = ARG(0);
    int32_t press = (int32_t)((uint32_t)S16(GAME + 16) & 0xFF00) >> 8;
    if (press == 0) *B(menu + 96) = *B(menu + 95);
    else {
        ARG(0) = 0; ARG(1) = 4; ARG(2) = 0; ARG(3) = 1; f_088AC488(c);
        CALL5(f_0880AEA8, 2, 0x08A34D18u, 0, 0x20, 0x10);
        if (*B(menu + 96) == *B(menu + 95)) {
            ARG(0) = 7; ARG(1) = 0xD; f_08823338(c);
            if (RESULT == 0) return;
            *B(menu + 95) = (uint8_t)(*B(menu + 95) + 1);
        }
    }
    uint32_t step = *W(MENU_STEPS + 4 * *B(menu + 17));
    ARG(0) = menu;
    rt_call_indirect(c, step);
}

/* ---- a menu's own thread ---------------------------------------------------------------------- */

void f_088CC690(Cpu *c);   /* the menu's clean-up */
void f_0880A6CC(Cpu *c);   /* (text, 2, x, y, n): a text drawn */
void f_088379B8(Cpu *c); void f_0883771C(Cpu *c);
void f_088054F0(Cpu *c);   /* (n): a frame passes */

#define THREAD_MENU    0x08B02E70u   /* +1: 1 while it closes */
#define THREAD_STEPS   0x08A3C678u   /* by GAME + 2 */

/* A menu's own thread, for ever: the step by GAME + 2 with the menu's state; then with the state's +1
   set in game mode 1 the clean-up, and otherwise the screen's four parts, with the text 0x08A00078
   first unless it is game mode 2 with +1 set; then 0x0880B6CC and a frame's wait. It does not return. */
SFA_FUNC(088CC5A4, menu_thread) {
    for (;;) {
        uint32_t step = *W(THREAD_STEPS + ((uint32_t)*H(GAME + 2) << 2));
        ARG(0) = THREAD_MENU;
        rt_call_indirect(c, step);
        if (*H(GAME + 6) == 1 && S8(THREAD_MENU + 1) == 1) f_088CC690(c);
        else {
            if (!(*H(GAME + 6) == 2 && S8(THREAD_MENU + 1) == 1)) CALL5(f_0880A6CC, 0x08A00078u, 2, 0x70, 5, 0xB);
            f_08837690(c);
            f_0883771C(c);
            f_08887AFC(c);
            f_088379B8(c);
        }
        f_0880B6CC(c);
        ARG(0) = 1; f_088054F0(c);
    }
}

/* ---- a menu screen's frame ------------------------------------------------------------------------- */

void f_088219B0(Cpu *c);   /* (object): animated */
void f_088B01A0(Cpu *c);   /* (screen): it reacts */

#define G_MENU_KEYS    22            /* GAME + 22, s16: its low byte the menu's keys */

static uint32_t menu_keys(void) { return (uint32_t)S16(GAME + G_MENU_KEYS) & 0xFF; }

/* (screen): its palette (1, 0x08A30718, 0, 0x1F, 1); screen 9 animated; screens 8, 9 and 6 react
   (0x088B01A0) to keys 1, 2 and 4; keys 3 move screen 8 on (+4), keys 7 screen 9. */
SFA_FUNC(088B0084, menu_screen_frame) {
    gaddr screen = ARG(0);
    CALL5(f_0880AEA8, 1, 0x08A30718u, 0, 0x1F, 1);
    if (*B(screen + 3) == 9) { ARG(0) = screen; f_088219B0(c); }
    uint32_t kind = *B(screen + 3), keys = menu_keys();
    if ((kind == 8 && (keys & 1)) || (kind == 9 && (keys & 2)) || (kind == 6 && (keys & 4))) {
        ARG(0) = screen; f_088B01A0(c);
    }
    if (menu_keys() == 3 && *B(screen + 3) == 8) *B(screen + 4) = (uint8_t)(*B(screen + 4) + 1);
    if (menu_keys() == 7 && *B(screen + 3) == 9) *B(screen + 4) = (uint8_t)(*B(screen + 4) + 1);
}

/* ---- a grid menu ----------------------------------------------------------------------------------- */

void f_0882C384(Cpu *c); void f_0882C410(Cpu *c); void f_0882C4D0(Cpu *c); void f_0882C558(Cpu *c);
void f_08887AFC(Cpu *c); void f_0880B6CC(Cpu *c); void f_088D2B5C(Cpu *c);

#define GRID_WAIT      0x08B01F35u   /* s8: frames before a held direction repeats */
#define PAD_SIZE       0x2C          /* a pad's record: +4 held, +12 pressed */
#define X_SIDE         53            /* s8: bit 0 the first pad */
#define Y_FIGHT_KIND   56            /* u16 */
#define Y_MODE         79            /* s8 */

/* (x, y): a grid menu on the pad x's +53 names. A direction just pressed moves the cursor (left, up,
   right, down: 0x0882C384, 0x0882C410, 0x0882C4D0, 0x0882C558 with y) and waits 0x14 frames before
   repeating; one held repeats every 6. A confirm (0x8080) moves x on (+4) with sound 0x39 and, by y's
   mode, keeps the fight's kind: 3 for modes 4 and 5, the side (1 or 2) for mode 6; 0x100 clears the
   mode and moves on too. Then its text and the three things every menu frame does. */
SFA_FUNC(0882C0A4, grid_menu) {
    static GuestFunc const move[4] = { f_0882C384, f_0882C410, f_0882C4D0, f_0882C558 };
    static const uint32_t dir[4] = { 4, 1, 8, 2 };
    gaddr x = ARG(0), y = ARG(1);
    gaddr pad = PADS + ((S8(x + X_SIDE) & 1) ? 0 : PAD_SIZE);
    int i;
    for (i = 0; i < 4; i++)
        if (*W(pad + 12) & dir[i]) { *B(GRID_WAIT) = 0x14; CALL1(move[i], y); break; }
    if (i == 4)
        for (i = 0; i < 4; i++) {
            if (!(*W(pad + 4) & dir[i])) continue;
            int8_t left = (int8_t)(S8(GRID_WAIT) - 1);
            *B(GRID_WAIT) = (uint8_t)left;
            if (left < 0) { *B(GRID_WAIT) = 6; CALL1(move[i], y); }
            break;
        }
    uint32_t buttons = *W(pad + 12);
    if (buttons & 0x8080) {
        *H(x + 4) = (uint16_t)(*H(x + 4) + 1);
        menu_sound(c, 0x39);
        int32_t mode = S8(y + Y_MODE), side = S8(x + X_SIDE);
        if (mode == 5 || mode == 4) *H(y + Y_FIGHT_KIND) = 3;
        else if (mode == 6) {
            if (side & 1) *H(y + Y_FIGHT_KIND) = 1;
            else if (side & 2) *H(y + Y_FIGHT_KIND) = 2;
        }
    } else if (buttons & 0x100) {
        *B(y + Y_MODE) = 0;
        *H(x + 4) = (uint16_t)(*H(x + 4) + 1);
        menu_sound(c, 0x39);
    }
    CALL5(f_0880A6CC, 0x089FE0D0u, 2, 0x58, 5, 0xB);
    f_08887AFC(c); f_0880B6CC(c); f_088D2B5C(c);
}

/* ---- a menu item's press --------------------------------------------------------------------------- */

#define G_PRESS        16            /* GAME + 16, s16: its low byte the press */
#define G_PRESSED      10            /* GAME + 10, u16: its high byte the items pressed */
#define ITEM_NUMBER    13
#define SCREEN_OBJECTS_122 { 0x092E8800u, 0x092E88A0u, 0x092E8940u }   /* three screen objects' +122 */

/* (item): once the press reaches its number + 0x36 it is counted (+9) and marked in GAME + 10; item 3
   sets palette 0x08A310B8; the others move (+68 = -0x20) and ask for sound 7 / 0x10 (items 0 and 1);
   item 2 asks for 7 / 0x11 and, when it plays, sets the three screen objects' +122 (3, 1, 2) and asks
   for 0x1D. */
SFA_FUNC(088AC0E8, menu_item_press) {
    gaddr item = ARG(0);
    uint32_t k = *B(item + ITEM_NUMBER);
    if (((uint32_t)S16(GAME + G_PRESS) & 0xFF) < k + 0x36) return;
    *B(item + 9) = (uint8_t)(*B(item + 9) + 1);
    uint32_t pressed = *H(GAME + G_PRESSED);
    if (((pressed & 0xFF00) & (k << 8)) == 0) *H(GAME + G_PRESSED) = (uint16_t)(pressed | (k << 8));
    if (k == 3) { CALL5(f_0880AEA8, 2, 0x08A310B8u, 0, 1, 1); return; }
    *H(item + 68) = (uint16_t)-0x20;
    if (*B(item + ITEM_NUMBER) < 2 && CALL2(f_08823338, 7, 0x10) == 0) return;
    if (*B(item + ITEM_NUMBER) != 2) return;
    if (CALL2(f_08823338, 7, 0x11) == 0) return;
    static const uint32_t objects[3] = SCREEN_OBJECTS_122;
    static const uint8_t value[3] = { 3, 1, 2 };
    for (int i = 0; i < 3; i++) *B(objects[i] + 122) = value[i];
    CALL2(f_08823338, 0x1D, 0);
}

/* ---- the select background's start ----------------------------------------------------------------- */

void f_088AE2E8(Cpu *c);   /* (background): its set-up */
void f_0882196C(Cpu *c);   /* (object, animation) */

#define G_MENU_PAGE    22            /* GAME + 22, s16: low byte its facing, high byte the page */
#define BG_LOOK        0x0951CE52u   /* u16: its high byte the look */
#define BG_ANIMS_OWN   0x08A2DCF0u   /* by page, with the screen's own steps */
#define BG_ANIMS       0x08A2DD50u

/* (background): the next state, +32 the press, +148, +164, +38 and +12 .. +15 cleared, colour 0xC, +9 =
   2, +24 = 5, facing the other way from GAME + 22's low byte; its set-up, +78 the look, and its page's
   animation. */
SFA_FUNC(088ADD54, select_background_begin) {
    gaddr bg = ARG(0);
    *B(bg + 4) = (uint8_t)(*B(bg + 4) + 1);
    *H(bg + 32) = (uint16_t)((uint32_t)S16(GAME + G_PRESS) & 0xFF);
    *W(bg + 148) = 0; *W(bg + 164) = 0; *H(bg + 38) = 0;
    *H(bg + 86) = 0xC;
    *B(bg + 9) = 2;
    *B(bg + 12) = 0; *B(bg + 13) = 0; *B(bg + 14) = 0; *B(bg + 15) = 0;
    *H(bg + 24) = 5;
    *B(bg + 11) = (uint8_t)((int8_t)((uint32_t)S16(GAME + G_MENU_PAGE) & 0xFF) ^ 1);
    CALL1(f_088AE2E8, bg);
    *B(bg + 78) = (uint8_t)(*H(BG_LOOK) >> 8);
    uint32_t page = (uint32_t)((int32_t)((uint32_t)S16(GAME + G_MENU_PAGE) & 0xFF00) >> 8) << 2;
    CALL2(f_0882196C, bg, *W((S8(SCREEN_OWN) != 0 ? BG_ANIMS_OWN : BG_ANIMS) + page));
}

/* ---- a menu overlay's moves, an owned object's step ------------------------------------------------ */

void f_088B118C(Cpu *c);   /* (overlay, was): its frame */
void f_088BD99C(Cpu *c); void f_088BDA40(Cpu *c); void f_088BDA60(Cpu *c);

/* (overlay): moved by dy; its +100 (set while GAME + 16's high byte is 0) taken and cleared; then its
   frame with what +100 was. */
static void overlay_step(Cpu *c, int dy) {
    gaddr overlay = ARG(0);
    if (dy != 0) *H(overlay + 18) = (uint16_t)(S16(overlay + 18) + dy);
    if ((((int32_t)S16(GAME + G_PRESS) & 0xFF00) >> 8) == 0) *W(overlay + 100) = 1;
    uint32_t was = *W(overlay + 100);
    if (was != 0) *W(overlay + 100) = 0;
    ARG(1) = was; f_088B118C(c);
}
SFA_FUNC(088B110C, menu_overlay_still) { overlay_step(c, 0); }
SFA_FUNC(088B0EA0, menu_overlay_up)    { overlay_step(c, -1); }
SFA_FUNC(088B0FF0, menu_overlay_down)  { overlay_step(c, 1); }

/* (object): while its owner is live and points back at it (+108): 0x088BD99C in state 0, else
   0x088BDA40; otherwise 0x088BDA60. */
SFA_FUNC(088BD930, owned_object_step_2) {
    gaddr object = ARG(0), owner = *W(object + 88);
    if (*B(owner) != 0 && *W(owner + 108) == object) {
        if (*B(object + 4) == 0) f_088BD99C(c); else f_088BDA40(c);
    } else f_088BDA60(c);
}

/* ---- an options row (the pause menu's FILTER row is built on it) ----------------------------------- */

void f_08834FF0(Cpu *c);   /* (menu, b, row, 0): the row drawn */

#define ROW_CHOICE     8             /* 0 - 2 */
#define ROW_KEPT       9
#define ROW_READY      10            /* 2 once it may start */

/* (menu, b, row): a row not yet started waits for +10 = 2 (then started and drawn); else the pad of
   the first player in the menu's +89 bits: back (0x8000) or confirm (0x80; the choice kept at +9, +8 1
   for choice 2, else 0) move the row on with sound 0x39; right (8) and left (4) cycle the choice
   through 0 - 2 with sound 0x38. Drawn, except after a confirm. */
SFA_FUNC_WRAPPED(08834AC8, menu_options_row, pausefilter_options_row) {   /* the pause menu's FILTER row (extensions/pausefilter.c) */
    gaddr menu = ARG(0), b = ARG(1), row = ARG(2);
    int draw = 1;
    if (*B(row + 1) == 0) {
        if (*B(row + ROW_READY) != 2) return;
        *B(row + 1) = 1;
    } else {
        int32_t players = S8(menu + 89);
        uint32_t pad = 0;
        while (pad < PAD_SLOTS && !(players & (1 << pad))) pad++;
        uint32_t keys = *W(pad_at(pad) + 12);
        if (keys & 0x8000) {
            *B(row + 1) = 0; *B(row) = (uint8_t)(*B(row) + 1); *B(row + ROW_CHOICE) = 0; *B(row + ROW_KEPT) = 0;
            CALL3(f_0887C4CC, 6, 0x39, 0xC0);
        } else if (keys & 0x80) {
            uint32_t choice = *B(row + ROW_CHOICE);
            *B(row) = (uint8_t)(*B(row) + 1); *B(row + 1) = 0; *B(row + ROW_KEPT) = (uint8_t)choice;
            *B(row + ROW_CHOICE) = choice == 2 ? 1 : 0;
            CALL3(f_0887C4CC, 6, 0x39, 0xC0);
            draw = 0;
        } else if (keys & 8) {
            CALL3(f_0887C4CC, 6, 0x38, 0xC0);
            uint32_t choice = *B(row + ROW_CHOICE);
            *B(row + ROW_CHOICE) = (uint8_t)(choice != 0 ? choice - 1 : 2);
        } else if (keys & 4) {
            CALL3(f_0887C4CC, 6, 0x38, 0xC0);
            uint32_t choice = (*B(row + ROW_CHOICE) + 1u) & 0xFF;
            *B(row + ROW_CHOICE) = (uint8_t)(choice == 3 ? 0 : choice);
        }
    }
    if (draw) CALL4(f_08834FF0, menu, b, row, 0);
}

/* ---- a screen's eleven palettes -------------------------------------------------------------------- */

/* The menu screen's palettes: 0x08A35330 and its next four rows into lines 1, 2, 3, 4, 8;
   0x08A36EB0 / 0x08A36ED0 into 5 / 9; 0x08A363D0, 0x08A36A90, 0x08A36B10, 0x08A36C30 into 0, 0, 1, 0
   (all list 2); then 0x08A35038 into 0x10 (list 0). */
SFA_FUNC(088B3C34, screen_eleven_palettes) {
    static const uint32_t from[12] = { 0x08A35330u, 0x08A353B0u, 0x08A35430u, 0x08A354B0u, 0x08A35530u,
        0x08A36EB0u, 0x08A36ED0u, 0x08A363D0u, 0x08A36A90u, 0x08A36B10u, 0x08A36C30u, 0x08A35038u };
    static const uint32_t line[12] = { 1, 2, 3, 4, 8, 5, 9, 0, 0, 1, 0, 0x10 };
    for (int i = 0; i < 12; i++) CALL5(f_0880AEA8, i == 11 ? 0 : 2, from[i], 0, line[i], 1);
}

/* ---- a screen's all-items-pressed check ------------------------------------------------------------ */

#define G_ROUNDS_20    20            /* GAME + 20, s16 */

/* (screen): with all four items pressed (GAME + 10's high byte 0xF) it moves on (+3), GAME + 22's low
   byte 0xF and three palettes (0x08A35330, +0x1E0, +0x260 into lines 1, 4, 8); else a fourth item's
   sound (8) clears the presses' low byte, a full GAME + 22 high byte counts GAME + 20 on, and at 4 its
   +8 .. +10 are set with sound 0x1D. */
SFA_FUNC(088B349C, screen_all_pressed) {
    gaddr screen = ARG(0);
    uint32_t pressed = *H(GAME + G_PRESSED);
    if ((pressed & 0xFF00) == 0xF00) {
        *B(screen + 3) = (uint8_t)(*B(screen + 3) + 1);
        *H(GAME + G_MENU_PAGE) = (uint16_t)((S16(GAME + G_MENU_PAGE) & 0xFF00) | 0xF);
        static const uint32_t at[3] = { 0, 0x1E0, 0x260 }, line[3] = { 1, 4, 8 };
        for (int i = 0; i < 3; i++) CALL5(f_0880AEA8, 2, 0x08A35330u + at[i], 0, line[i], 1);
        return;
    }
    if ((pressed & 0xFF) == 0xF) {
        CALL2(f_08823338, 8, 0);
        *H(GAME + G_PRESSED) = (uint16_t)(*H(GAME + G_PRESSED) & 0xFF00);
    }
    int32_t page = S16(GAME + G_MENU_PAGE);
    if (((uint32_t)page & 0xFF00) == 0xF00) {
        *H(GAME + G_ROUNDS_20) = (uint16_t)(S16(GAME + G_ROUNDS_20) + 1);
        *H(GAME + G_MENU_PAGE) = (uint16_t)(page & 0xFF);
    }
    if (S16(GAME + G_ROUNDS_20) == 4) {
        *B(screen + 10) = 1; *B(screen + 9) = 1; *B(screen + 8) = 1;
        CALL2(f_08823338, 0x1D, 0);
    }
}

/* (screen): the next part (+3), then seven palettes: 0x08A35390, 0x08A36430, 0x08A36AF0, 0x08A36B70,
   0x08A36C90, 0x08A35410, 0x08A35490 into lines 1, 0, 0, 1, 0, 2, 3 (list 2). */
static void screen_seven_palettes(Cpu *c) {
    gaddr screen = ARG(0);
    *B(screen + 3) = (uint8_t)(*B(screen + 3) + 1);
    static const uint32_t from[7] = { 0x08A35390u, 0x08A36430u, 0x08A36AF0u, 0x08A36B70u, 0x08A36C90u, 0x08A35410u, 0x08A35490u };
    static const uint32_t line[7] = { 1, 0, 0, 1, 0, 2, 3 };
    for (int k = 0; k < 7; k++) CALL5(f_0880AEA8, 2, from[k], 0, line[k], 1);
}
SFA_FUNC(088B33A4, screen_palettes_1) { screen_seven_palettes(c); }
SFA_FUNC(088B37C8, screen_palettes_2) { screen_seven_palettes(c); }

/* ---- a menu's reset -------------------------------------------------------------------------------- */

void f_088AC3A8(Cpu *c);   /* (menu) */
void f_08822EAC(Cpu *c);   /* (list, kind): an object made */

#define MENU_CURSORS   { 0x08B02810u, 0x08B027E0u, 0x08B027B0u }   /* the three cursors */

/* (menu): +8 counted, 0x088AC3A8, its three cursors (+0, +4, +16, +18) and +9 cleared, the presses
   cleared and GAME + 22's low byte 0xC0; with the screen's extra objects (SCREEN_LEVEL 2 or more) an
   object of list 0x34 (8) and one of list 0x36 (7, +78 set), both shown; then three palettes
   (0x08A2C128 and 0x08A2C148 into line 0, 0x08A30378 into 0x1F; list 1). */
SFA_FUNC(088AB29C, menu_reset) {
    gaddr menu = ARG(0);
    *B(menu + 8) = (uint8_t)(*B(menu + 8) + 1);
    CALL1(f_088AC3A8, menu);
    static const uint32_t cursors[3] = MENU_CURSORS;
    for (int i = 0; i < 3; i++) { *H(cursors[i] + 18) = 0; *H(cursors[i] + 16) = 0; }
    *B(menu + 9) = 0;
    for (int i = 0; i < 3; i++) { *W(cursors[i] + 4) = 0; *W(cursors[i]) = 0; }
    *H(GAME + G_PRESSED) = 0;
    *H(GAME + G_MENU_PAGE) = (uint16_t)((S16(GAME + G_MENU_PAGE) & 0xFF00) | 0xC0);
    if (S8(SCREEN_LEVEL) >= 2) {
        ARG(0) = 0x34; ARG(1) = 8; f_08822EAC(c);
        *B(RESULT) = 1;
        ARG(0) = 0x36; ARG(1) = 7; f_08822EAC(c);
        *B(RESULT) = 1;
        *B(RESULT + 78) = 1;
    }
    CALL5(f_0880AEA8, 1, 0x08A2C128u, 0, 0, 1);
    CALL5(f_0880AEA8, 1, 0x08A2C148u, 0, 0, 1);
    CALL5(f_0880AEA8, 1, 0x08A30378u, 0, 0x1F, 1);
}

/* ---- the pause menu's frame, a menu's frame with repeating directions ------------------------------ */

void f_08834FA4(Cpu *c);   /* (a, b, menu): the pause ends */
void f_088B8E80(Cpu *c);
void f_088325DC(Cpu *c);   /* (a, b): the way out */
void f_0882DD5C(Cpu *c); void f_08809BE4(Cpu *c); void f_08809FE8(Cpu *c); void f_088099D4(Cpu *c);
void f_088884C8(Cpu *c); void f_088891CC(Cpu *c);

/* Set while the pause's YES leaves the mode through 0x088325DC: preview.c takes that way back to the
   screen its fight came from (the original told it by this call's return address, 0x08834EB4). */
int pause_menu_yes;

#define MENU_FF60      0x0950FF60u   /* +0 started, +1 its step, +5, +23 */
#define MENU_FF60_STEPS 0x08A1379Cu
#define MENU_FF60_KEPT (0x08B00000u + 9800)
#define REPEAT_PAD_1   0x08A137C4u   /* the direction group and its count, for pad 1 */
#define REPEAT_PAD_2   0x08A137C6u
#define MENU_OBJECTS   0x092E2B88u   /* 32 objects of 0x94 bytes */

/* The pause menu's choice taken back: its row back one, +1 cleared, +8 from +9, drawn without its
   cursor. */
static void pause_back(Cpu *c, gaddr a, gaddr b, gaddr menu) {
    *B(menu) = (uint8_t)(*B(menu) - 1);
    *B(menu + 1) = 0;
    *B(menu + ROW_CHOICE) = *B(menu + ROW_KEPT);
    CALL4(f_08834FF0, a, b, menu, 0);
}

/* (a, b, menu): the pause menu's frame, on the pad that paused (the first in a's +89 bits). By +9: 0
   the pause ends; 1 0x088B8E80 (the pad's +40) and +8 set unless the row is 2; else the menu: its first
   frame only marks +1; then 0x100 takes the choice back (sound 0x2F), 0x8080 chooses (sound 0x39: the
   second entry takes it back, the first leaves), right and left move the cursor between the two
   (sound 0x38); drawn with its cursor. */
SFA_FUNC(08834D00, pause_menu_frame) {
    gaddr a = ARG(0), b = ARG(1), menu = ARG(2);
    uint32_t players = (uint32_t)(int32_t)S8(a + 89), state = *B(menu + ROW_KEPT);
    uint32_t pad = 0;
    while (pad < PAD_SLOTS && !(players & (1u << pad))) pad++;
    gaddr at = pad_at(pad);
    ARG(1) = *W(at + 36); ARG(3) = *W(at + 28); ARG(4) = *W(at + 32);
    if (state == 0) { CALL3(f_08834FA4, a, b, menu); return; }
    if (state == 1) {
        ARG(0) = *W(at + 40); ARG(2) = state; f_088B8E80(c);
        if (*B(menu) != 2) *B(menu + ROW_CHOICE) = 1;
        return;
    }
    if (*B(menu + 1) == 0) *B(menu + 1) = 1;
    else {
        uint32_t keys = *W(at + 12);
        if (keys & 0x100) { CALL3(f_0887C4CC, 6, 0x2F, 0xC0); pause_back(c, a, b, menu); return; }
        if (keys & 0x8080) {
            CALL3(f_0887C4CC, 6, 0x39, 0xC0);
            if (*B(menu + ROW_CHOICE) == 1) { pause_back(c, a, b, menu); return; }
            pause_menu_yes = 1;
            CALL2(f_088325DC, a, b);
            pause_menu_yes = 0;
        } else if (keys & 8) {
            CALL3(f_0887C4CC, 6, 0x38, 0xC0);
            uint32_t choice = *B(menu + ROW_CHOICE);
            *B(menu + ROW_CHOICE) = choice != 0 ? (uint8_t)(choice - 1) : 1;
        } else if (keys & 4) {
            CALL3(f_0887C4CC, 6, 0x38, 0xC0);
            uint32_t choice = ((uint32_t)*B(menu + ROW_CHOICE) + 1) & 0xFF;
            *B(menu + ROW_CHOICE) = (uint8_t)(choice == 2 ? 0 : choice);
        }
    }
    CALL4(f_08834FF0, a, b, menu, 1);
}

/* A held direction repeats: the first frame of a group (down / up 1, left / right 2) waits 0x14
   frames, then it counts as pressed again every seventh; the group kept at `repeat`, the count at
   repeat + 1. */
static uint32_t held_repeats(uint32_t pressed, uint32_t held, gaddr repeat) {
    uint32_t bits = held & 0xC, group = 1;
    if (bits == 0) { bits = held & 3; group = 2; }
    if (bits == 0) { *B(repeat) = 0; return pressed; }
    if ((uint32_t)(int32_t)S8(repeat) != group) { *B(repeat + 1) = 0x14; *B(repeat) = (uint8_t)group; return pressed; }
    int8_t left = (int8_t)(S8(repeat + 1) - 1);
    *B(repeat + 1) = (uint8_t)left;
    if (left >= 0) return pressed;
    *B(repeat + 1) = 6;
    return (pressed | bits) & 0xFFFF;
}

/* A menu's frame (MENU_FF60). The first time it is marked; when sound 3 / 4 is asked for the pause is
   set up (0x0882DD5C, tempo 0x1E, 0x08809FE8, the callback tables reset), else GAME + 89 and + 90
   cleared; its +5 kept. Afterwards the pad of the side GAME + 53 names, its directions repeating,
   goes to its step. Then of the 32 menu objects, those of kind 3 run 0x088884C8 and those of kind 4
   at +92 = 3 run 0x088891CC. */
SFA_FUNC(088480EC, menu_frame_ff60) {
    if (*B(MENU_FF60) == 0) {
        *B(MENU_FF60) = 1;
        *B(MENU_FF60 + 23) = 0;
        if (CALL2(f_08823338, 3, 4) != 0) {
            f_0882DD5C(c);
            CALL1(f_08809BE4, 0x1E);
            f_08809FE8(c);
            f_088099D4(c);
        } else { *B(GAME + 89) = 0; *B(GAME + 90) = 0; }
        *W(MENU_FF60_KEPT) = *B(MENU_FF60 + 5);
    } else {
        uint32_t first = S8(GAME + 53) & 1;
        gaddr pad = pad_at(first ? 0 : 1);
        uint32_t pressed = held_repeats(*W(pad + 12) & 0xFFFF, *W(pad + 4), first ? REPEAT_PAD_1 : REPEAT_PAD_2);
        uint32_t step = *W(MENU_FF60_STEPS + ((uint32_t)*B(MENU_FF60 + 1) << 2));
        ARG(2) = step; ARG(0) = MENU_FF60; ARG(1) = pressed;
        rt_call_indirect(c, step);
    }
    for (uint32_t i = 0; i < 32; i++) {
        gaddr object = MENU_OBJECTS + 0x94 * i;
        if (*B(object + 90) == 0) continue;
        if (*B(object + 91) == 3) CALL1(f_088884C8, object);
        if (*B(object + 91) == 4 && *B(object + 92) == 3) CALL1(f_088891CC, object);
    }
}

/* (menu): +8 counted, 0x088AC3A8, its cursors cleared (the first's +0 / +4 too: +4 = 0xFB000000), +9
   cleared, +80 set, the third layer's +122 = 2, the presses cleared, GAME + 22's low byte 0x1F and GAME
   + 20 bit 8 flipped; with SCREEN_LEVEL 6 or more six objects of list 0x34 (0 - 5) shown; then three
   palettes (0x08A2C148 and 0x08A2C168 into line 0, 0x08A2C188 into 0x1E; list 1). */
SFA_FUNC(088AAADC, menu_reset_2) {
    gaddr menu = ARG(0);
    *B(menu + 8) = (uint8_t)(*B(menu + 8) + 1);
    CALL1(f_088AC3A8, menu);
    static const uint32_t cursors[3] = MENU_CURSORS;
    for (int i = 0; i < 3; i++) { *H(cursors[i] + 18) = 0; *H(cursors[i] + 16) = 0; }
    for (int i = 1; i < 3; i++) { *W(cursors[i] + 4) = 0; *W(cursors[i]) = 0; }
    *B(menu + 9) = 0;
    *H(GAME + G_PRESSED) = 0;
    *B(menu + 80) = 1;
    *B(0x092E8940u + 122) = 2;
    *W(cursors[0]) = 0;
    *W(cursors[0] + 4) = 0xFB000000u;
    *H(GAME + G_MENU_PAGE) = (uint16_t)((S16(GAME + G_MENU_PAGE) & 0xFF00) | 0x1F);
    *H(GAME + G_ROUNDS_20) = (uint16_t)(S16(GAME + G_ROUNDS_20) ^ 0x100);
    if (S8(SCREEN_LEVEL) >= 6)
        for (uint32_t i = 0; i < 6; i++) { ARG(0) = 0x34; ARG(1) = i; f_08822EAC(c); *B(RESULT) = 1; }
    CALL5(f_0880AEA8, 1, 0x08A2C148u, 0, 0, 1);
    CALL5(f_0880AEA8, 1, 0x08A2C168u, 0, 0, 1);
    CALL5(f_0880AEA8, 1, 0x08A2C188u, 0, 0x1E, 1);
}

void f_088A507C(Cpu *c);   /* (): the menu pad's buttons */
void f_088A21C4(Cpu *c);   /* (menu): 1 on a confirm */
void f_088A4E90(Cpu *c);   /* (n, 10) */

/* (menu, -, value): on a confirm or a button (bits 4 - 9) it moves on (+5 counted, +82 = 10, 0x088A4E90);
   on left or right (bits 3 / 2) the value cycles through 0 - 2 with sound 0x38. */
SFA_FUNC(088A26CC, menu_cycle_3) {
    gaddr menu = ARG(0), value = ARG(2);
    f_088A507C(c);
    uint32_t buttons = RESULT;
    uint32_t confirm = CALL1(f_088A21C4, menu);
    if (confirm != 0 || (buttons & 0x3F0) != 0) {
        uint32_t n = (uint32_t)*B(menu + 5) + 1;
        *B(menu + 5) = (uint8_t)n;
        *H(menu + 82) = 0xA;
        CALL2(f_088A4E90, n, 0xA);
    } else if (buttons & 0xC) {
        int32_t v = S8(value);
        uint32_t next = (buttons & 8) ? (v != 0 ? (uint32_t)(v - 1) & 0xFFFF : 2) : (v < 2 ? (uint32_t)(v + 1) & 0xFFFF : 0);
        *B(value) = (uint8_t)next;
        menu_sound(c, 0x38);
    }
}

/* ---- a menu cursor's start ------------------------------------------------------------------------- */

#define CURSOR_STEPS   0x08A2E138u   /* 8 bytes by row: four halves */
#define CURSOR_XS_OWN  0x08A2E118u   /* s16 by page, with the screen's own steps */
#define CURSOR_XS      0x08A2E128u
#define SCREEN_TABLE   0x092E3E98u

/* (cursor): once the presses' low byte is 2: the next state, +32 the press, +148 = 1, colour 0xC, +164,
   +9, +11, +14, +15 and +38 cleared, +24 / +26 = 5 / 1, +12 = 1, +13 its row (+78) + 7, its speeds' halves
   ORed from its row's steps, the screen's table by the screen's own steps, x by the page, y 0x106 (row 0)
   or -7, palette 0x08A31798 into line 7 (two), and its page's animation (+64). */
SFA_FUNC(088ADFB4, menu_cursor_start) {
    gaddr cursor = ARG(0);
    if ((*H(GAME + G_PRESSED) & 0xFF) != 2) return;
    int own = S8(SCREEN_OWN) != 0;
    *B(cursor + 4) = (uint8_t)(*B(cursor + 4) + 1);
    *H(cursor + 32) = (uint16_t)((uint32_t)S16(GAME + G_PRESS) & 0xFF);
    *W(cursor + 148) = 1;
    *H(cursor + 86) = 0xC;
    *W(cursor + 164) = 0;
    *W(SCREEN_TABLE) = own ? 0x08A2DDB0u : 0x08A2DF30u;
    int32_t row = S8(cursor + 78);
    uint32_t vy = *W(cursor + 100), ay = *W(cursor + 108);
    *H(cursor + 38) = 0;
    *B(cursor + 14) = 0; *B(cursor + 15) = 0; *B(cursor + 11) = 0; *B(cursor + 9) = 0;
    *H(cursor + 24) = 5; *H(cursor + 26) = 1;
    *B(cursor + 13) = (uint8_t)(row + 7);
    *B(cursor + 12) = 1;
    gaddr steps = CURSOR_STEPS + 8 * (uint32_t)row;
    vy |= (uint32_t)S16(steps); ay |= (uint32_t)S16(steps + 2);
    *W(cursor + 100) = vy | ((uint32_t)S16(steps + 4) << 16);
    *W(cursor + 108) = ay | ((uint32_t)S16(steps + 6) << 16);
    uint32_t page = (uint32_t)((int32_t)((uint32_t)S16(GAME + G_MENU_PAGE) & 0xFF00) >> 8);
    *H(cursor + 18) = (uint16_t)S16((S8(SCREEN_OWN) != 0 ? CURSOR_XS_OWN : CURSOR_XS) + 2 * page);
    *H(cursor + 22) = row != 0 ? (uint16_t)-7 : 0x106;
    CALL5(f_0880AEA8, 1, 0x08A31798u, 0, 7, 2);
    uint32_t at = (uint32_t)((int32_t)((uint32_t)S16(GAME + G_MENU_PAGE) & 0xFF00) >> 8) << 2;
    CALL2(f_0882196C, cursor, *W((S8(SCREEN_OWN) != 0 ? BG_ANIMS_OWN : BG_ANIMS) + at + 64));
}

/* ---- a menu's reset with eight objects, a select portrait's start ---------------------------------- */

void f_0881CD20(Cpu *c);   /* (1) */

#define PORTRAIT_PLACES 0x08A2E1A0u  /* (x, side) s16 pairs by page */
#define PORTRAIT_CHARS  0x08A2E1C0u  /* s8 by page */
#define CHAR_PALETTES   0x08A35058u  /* a palette by character */

/* (menu): +8 counted, 0x088AC3A8, the cursors' +16 / +18, +9, +78 .. +80 and the presses cleared,
   0x0881CD20 (1); with SCREEN_LEVEL 8 or more eight objects of list 0x37 (0 - 7: shown, +10 set, +78
   cleared); six palettes (0x08A34FF8 into line 1, 0x08A31138 / 0x08A311B8 / 0x08A31238 / 0x08A312B8 into
   2 / 3 / 4 / 8, list 2; 0x08A35038 into 9, list 0) and sound 7 / 0x10. */
SFA_FUNC(088ACBB4, menu_reset_5) {
    gaddr menu = ARG(0);
    uint32_t back = c->r[31];   /* the caller's return address comes back as the PSP code leaves it */
    *B(menu + 8) = (uint8_t)(*B(menu + 8) + 1);
    CALL1(f_088AC3A8, menu);
    static const uint32_t cursors[3] = MENU_CURSORS;
    for (int i = 0; i < 3; i++) { *H(cursors[i] + 18) = 0; *H(cursors[i] + 16) = 0; }
    *B(menu + 9) = 0;
    *H(GAME + G_PRESSED) = 0;
    *B(menu + 80) = 0; *B(menu + 79) = 0; *B(menu + 78) = 0;
    CALL1(f_0881CD20, 1);
    if (S8(SCREEN_LEVEL) >= 8)
        for (uint32_t i = 0; i < 8; i++) {
            ARG(0) = 0x37; ARG(1) = i; f_08822EAC(c);
            gaddr object = RESULT;
            *B(object) = 1; *B(object + 10) = 1; *B(object + 78) = 0;
        }
    static const uint32_t from[5] = { 0x08A34FF8u, 0x08A31138u, 0x08A311B8u, 0x08A31238u, 0x08A312B8u };
    static const uint32_t line[5] = { 1, 2, 3, 4, 8 };
    for (int i = 0; i < 5; i++) CALL5(f_0880AEA8, 2, from[i], 0, line[i], 1);
    CALL5(f_0880AEA8, 0, 0x08A35038u, 0, 9, 1);
    CALL2(f_08823338, 7, 0x10);
    c->r[31] = back;
}

/* (portrait): once the presses' low byte is 2: the next state, +32 the press, +148 cleared, colour 0x14,
   +164 = 1, +9 / +11 / +14 / +15 / +38 cleared, +12 = -1, +13 = 0x20, +24 / +26 = 7 / 1; x and facing by
   the page, y 0x70, its page's animation (+32) and its character's palette (with the screen's own steps
   from CHAR_PALETTES; else a few named ones by character, the others as numbers) into line 0x20 (four,
   list 1). */
SFA_FUNC(088AE73C, portrait_start) {
    gaddr portrait = ARG(0);
    if ((*H(GAME + G_PRESSED) & 0xFF) != 2) return;
    *B(portrait + 4) = (uint8_t)(*B(portrait + 4) + 1);
    *H(portrait + 32) = (uint16_t)((uint32_t)S16(GAME + G_PRESS) & 0xFF);
    *W(portrait + 148) = 0;
    *H(portrait + 86) = 0x14;
    *W(portrait + 164) = 1;
    *B(portrait + 15) = 0; *B(portrait + 11) = 0; *B(portrait + 9) = 0;
    *B(portrait + 12) = 0xFF; *B(portrait + 13) = 0x20; *B(portrait + 14) = 0;
    uint32_t page = (uint32_t)((int32_t)((uint32_t)S16(GAME + G_MENU_PAGE) & 0xFF00) >> 8);
    gaddr place = PORTRAIT_PLACES + 4 * page;
    *H(portrait + 18) = (uint16_t)S16(place);
    *H(portrait + 22) = 0x70;
    *B(portrait + 11) = (uint8_t)S16(place + 2);
    *H(portrait + 24) = 7; *H(portrait + 26) = 1; *H(portrait + 38) = 0;
    int32_t who = S8(PORTRAIT_CHARS + page);
    uint32_t from;
    if (S8(SCREEN_OWN) != 0) {
        from = *W(CHAR_PALETTES + ((uint32_t)who << 2));
        CALL2(f_0882196C, portrait, *W(BG_ANIMS_OWN + (page << 2) + 32));
    } else {
        uint32_t j = (uint32_t)(who - 1);
        if (j < 0x1D) {
            static const int16_t named[29] = { 164, -1, -1, -1, -1, 112, -1, 104, -1, -1, 48, -1, -1, -1,
                -1, -1, -1, -1, -1, -1, -1, 128, -1, 136, 132, 156, 152, 140, 160 };
            from = named[j] >= 0 ? *W(CHAR_PALETTES + (uint32_t)named[j]) : j << 2;
        } else from = j;
        CALL2(f_0882196C, portrait, *W(BG_ANIMS + (page << 2) + 32));
    }
    CALL5(f_0880AEA8, 1, from, 0, 0x20, 4);
}

/* ---- two more menus' resets with their objects and palettes -------------------------------------- */

void f_088AA37C(Cpu *c);

/* The menu's step counted, 0x088AC3A8, and its cursors' +16 / +18 and +9 cleared. */
static void menu_reset_begin(Cpu *c, gaddr menu) {
    *B(menu + 8) = (uint8_t)(*B(menu + 8) + 1);
    CALL1(f_088AC3A8, menu);
}
static void cursors_home(void) {
    static const uint32_t cursors[3] = MENU_CURSORS;
    for (int i = 0; i < 3; i++) { *H(cursors[i] + 18) = 0; *H(cursors[i] + 16) = 0; }
}
static gaddr menu_object(Cpu *c, uint32_t list, uint32_t kind) {
    ARG(0) = list; ARG(1) = kind; f_08822EAC(c);
    gaddr object = RESULT;
    *B(object) = 1;
    return object;
}

/* (menu): reset: +78 .. +80, the cursors, +9 and the presses cleared, 0x088AA37C; with SCREEN_LEVEL
   8 or more eight objects of list 0x32 (kinds 6, 7, 7, four 5s and 0; the 7s +78 = 0 / 1, the 5s 0 - 3,
   all five and the last tied to the last); then the palette 0x08A31798 into line 7 (two, list 1). */
SFA_FUNC(088A9FD4, menu_reset_3) {
    gaddr menu = ARG(0);
    uint32_t back = c->r[31];   /* the caller's return address comes back as the PSP code leaves it */
    menu_reset_begin(c, menu);
    *B(menu + 80) = 0; *B(menu + 79) = 0; *B(menu + 78) = 0;
    cursors_home();
    *B(menu + 9) = 0;
    *H(GAME + G_PRESSED) = 0;
    CALL1(f_088AA37C, menu);
    if (S8(SCREEN_LEVEL) >= 8) {
        menu_object(c, 0x32, 6);
        for (uint8_t k = 0; k < 2; k++) *B(menu_object(c, 0x32, 7) + 78) = k;
        gaddr fives[4];
        for (uint8_t k = 0; k < 4; k++) { fives[k] = menu_object(c, 0x32, 5); *B(fives[k] + 78) = k; }
        gaddr last = menu_object(c, 0x32, 0);
        *W(last + 88) = last;
        for (int k = 0; k < 4; k++) *W(fives[k] + 88) = last;
    }
    CALL5(f_0880AEA8, 1, 0x08A31798u, 0, 7, 2);
    c->r[31] = back;
}

/* (menu): reset: the cursors (and their +0 / +4) and +9 cleared, the presses cleared and GAME + 22's
   low byte 1; with SCREEN_LEVEL 6 or more objects 6 / 7 / 9 of list 0x34 and 6 / 8 / 9 of list 0x36
   (+10 = 1 / 2 / 3); then five palettes (list 1, one line each). */
SFA_FUNC(088AAED8, menu_reset_4) {
    gaddr menu = ARG(0);
    uint32_t back = c->r[31];   /* the caller's return address comes back as the PSP code leaves it */
    menu_reset_begin(c, menu);
    cursors_home();
    *B(menu + 9) = 0;
    static const uint32_t cursors[3] = MENU_CURSORS;
    for (int i = 0; i < 3; i++) { *W(cursors[i] + 4) = 0; *W(cursors[i]) = 0; }
    *H(GAME + G_PRESSED) = 0;
    *H(GAME + 22) = (uint16_t)((S16(GAME + 22) & 0xFF00) | 1);
    if (S8(SCREEN_LEVEL) >= 6) {
        menu_object(c, 0x34, 6); menu_object(c, 0x34, 7); menu_object(c, 0x34, 9);
        static const uint32_t kinds[3] = { 6, 8, 9 };
        for (uint8_t k = 0; k < 3; k++) *B(menu_object(c, 0x36, kinds[k]) + 10) = (uint8_t)(k + 1);
    }
    static const uint32_t from[5] = { 0x08A2C0E8u, 0x08A2C108u, 0x08A30358u, 0x08A2C148u, 0x08A30378u };
    static const uint32_t line[5] = { 5, 6, 0xF, 0, 0x1F };
    for (int i = 0; i < 5; i++) CALL5(f_0880AEA8, 1, from[i], 0, line[i], 1);
    c->r[31] = back;
}

/* ---- a menu page's reset with its list-0x7E objects ---------------------------------------------- */

void f_08822F1C(Cpu *c);   /* (list, kind): an object made */
void f_088AC3EC(Cpu *c);

#define PAGE_CURSORS   { 0x08B02828u, 0x08B027F8u, 0x08B027C8u }
#define PAGE_LEVEL     0x095176F5u   /* s8: at 11 or more, the page's objects */
#define PAGE_ORDER     0x04030F10u   /* four bytes the 3s take in turn, turning round */

static gaddr page_object(Cpu *c, uint32_t kind) { ARG(0) = 0x7E; ARG(1) = kind; f_08822F1C(c); return RESULT; }

/* (page): counted (+16), 0x088AC3EC, its cursors (and their +0 / +4), +17, +78 .. +80 and GAME + 8
   cleared, +76 set; with PAGE_LEVEL 11 or more objects of list 0x7E: a 5, a 0 and a 1 (+78 = 0 / 6, or
   0xC / 0x12 with +6 set), three 2s (+78 = 2 .. 0) and four 3s (+10 = 3 .. 0, +78 .. +81 the order's
   bytes, turning round), all shown; +77 = 4 and two palettes (0x08A32BF8 into 0, 0x08A32A38 into
   0x1E). */
SFA_FUNC(088AB4B8, menu_page_reset) {
    gaddr page = ARG(0);
    uint32_t back = c->r[31];   /* the caller's return address comes back as the PSP code leaves it */
    *B(page + 16) = (uint8_t)(*B(page + 16) + 1);
    CALL1(f_088AC3EC, page);
    static const uint32_t cursors[3] = PAGE_CURSORS;
    for (int i = 0; i < 3; i++) { *H(cursors[i] + 18) = 0; *H(cursors[i] + 16) = 0; *W(cursors[i] + 4) = 0; *W(cursors[i]) = 0; }
    *B(page + 80) = 0; *B(page + 79) = 0; *B(page + 78) = 0;
    *B(page + 17) = 0;
    *H(GAME + 8) = 0;
    *B(page + 76) = 1;
    if (S8(PAGE_LEVEL) >= 11) {
        int second = *H(page + 6) != 0;
        *B(page_object(c, 5)) = 1;
        gaddr zero = page_object(c, 0);
        *B(zero) = 1; *B(zero + 78) = second ? 0xC : 0;
        gaddr one = page_object(c, 1);
        *B(one + 78) = second ? 0x12 : 6; *B(one) = 1;
        for (int32_t j = 2; j >= 0; j--) { gaddr two = page_object(c, 2); *B(two + 78) = (uint8_t)j; *B(two) = 1; }
        uint32_t order = PAGE_ORDER;
        for (int32_t j = 3; j >= 0; j--) {
            gaddr three = page_object(c, 3);
            *B(three + 10) = (uint8_t)j; *B(three) = 1;
            *B(three + 78) = (uint8_t)(order >> 24); *B(three + 79) = (uint8_t)(order >> 16);
            *B(three + 80) = (uint8_t)(order >> 8); *B(three + 81) = (uint8_t)order;
            order = ((order & 0xFF) << 24) + (uint32_t)((int32_t)order >> 8);
        }
    }
    *B(page + 77) = 4;
    CALL5(f_0880AEA8, 1, 0x08A32BF8u, 0, 0, 1);
    CALL5(f_0880AEA8, 1, 0x08A32A38u, 0, 0x1E, 1);
    c->r[31] = back;
}

/* ---- a menu item's frame -------------------------------------------------------------------------- */

void f_08821424(Cpu *c);   /* (object): drawn */

#define MENU_STATE     (GAME + 22)   /* s16: its low byte the menu's state */
#define MENU_PRESS     (GAME + 16)   /* s16: its high byte a press under way, its low byte the press */
#define ITEM_FLASH     0x08A34F38u

static uint32_t menu_state(void) { return (uint32_t)S16(MENU_STATE) & 0xFF; }
static int press_under_way(void) { return ((uint32_t)S16(MENU_PRESS) & 0xFF00) != 0; }

/* (item): off for now (+1); kinds 4 / 5 flash their palette (six lines into 0x20) while no press is
   under way; it slides by its y step and animates, unless kind 8 in state 8; kinds 0 - 3 are drawn
   outside state 0x20, kind 4 outside it and kind 5 in it, all while no press is under way; kinds 6 / 7
   / 9 are drawn in states with bit 1 / 4 / 2, kind 8 always (in a state with bit 2 the arrow moves:
   +77 = 1 to (0xC0, 0x80), 2 to (0xD8, 0xF0)); kind 6 in state 3, kind 9 in state 7 and any item whose
   press is not the menu's move on (+4). */
SFA_FUNC(088AEECC, menu_item_frame) {
    gaddr item = ARG(0);
    *B(item + 1) = 0;
    uint32_t kind = *B(item + 3);
    if (!press_under_way() && (kind == 4 || kind == 5)) {
        ARG(0) = 1; ARG(1) = ITEM_FLASH; ARG(2) = 0; ARG(3) = 0x20; ARG(4) = 6; f_0880AEA8(c);
        kind = *B(item + 3);
    }
    if (!(kind == 8 && menu_state() == 8)) {
        *W(item + 20) += *W(item + 100) << 8;
        ARG(0) = item; f_088219B0(c);
        kind = *B(item + 3);
    }
    if ((int32_t)kind < 6) {
        int hidden = kind == 4 ? menu_state() == 0x20 : kind == 5 ? menu_state() != 0x20 : (int32_t)kind < 4 && menu_state() == 0x20;
        if (!hidden && !press_under_way()) { ARG(0) = item; f_08821424(c); }
    } else {
        int shown = (kind == 6 && (menu_state() & 1)) || (kind == 7 && (menu_state() & 4))
                 || (kind == 9 && (menu_state() & 2)) || kind == 8;
        if (shown) {
            if (menu_state() & 2) {
                int32_t arrow = S8(item + 77);
                if (arrow == 1) { *H(item + 86) = 0xC; *W(item + 164) = 0; *H(item + 18) = 0xC0; *H(item + 22) = 0x80; }
                if (arrow == 2) { *H(item + 86) = 0x14; *W(item + 164) = 1; *H(item + 18) = 0xD8; *H(item + 22) = 0xF0; }
            }
            if (!press_under_way()) { ARG(0) = item; f_08821424(c); }
        }
    }
    if (menu_state() == 3 && *B(item + 3) == 6) *B(item + 4) = (uint8_t)(*B(item + 4) + 1);
    if (menu_state() == 7 && *B(item + 3) == 9) *B(item + 4) = (uint8_t)(*B(item + 4) + 1);
    if (((uint32_t)S16(MENU_PRESS) & 0xFF) != (uint32_t)S16(item + 32)) *B(item + 4) = (uint8_t)(*B(item + 4) + 1);
}

/* ---- a menu screen's countdown -------------------------------------------------------------------- */

void f_08822934(Cpu *c);

#define COUNTDOWN_PALETTES 0x08A35330u

/* (screen): state 0 counts +5 down: at 9 sound 8 / 1, at 5 the presses cleared and 0x08822934, at 2
   (with SCREEN_LEVEL 5 or more) on to state 1 with four objects of list 0x7D (0 - 3, +10 = 3) and a
   fifth (0xA), sound 0x1D. State 1 waits for a press, then moves on (+3, GAME + 20 = 4, +8 .. +10 set)
   and loads three palettes (+0 / +0x1E0 / +0x260 into 1 / 4 / 8). */
SFA_FUNC(088B38F8, menu_screen_countdown) {
    gaddr screen = ARG(0);
    uint32_t back = c->r[31];   /* the caller's return address comes back as the PSP code leaves it */
    uint32_t state = *B(screen + 4);
    if (state == 0) {
        int32_t count = S8(screen + 5);
        if (count == 9) { CALL2(f_08823338, 8, 1); count = S8(screen + 5); }
        else if (count == 5) { *H(GAME + G_PRESSED) = 0; CALL1(f_08822934, GAME); count = S8(screen + 5); }
        else if (count == 2 && S8(SCREEN_LEVEL) >= 5) {
            *B(screen + 4) = (uint8_t)(state + 1);
            for (uint32_t i = 0; i < 4; i++) {
                ARG(0) = 0x7D; ARG(1) = i; f_08822EAC(c);
                gaddr object = RESULT;
                *B(object) = 1; *B(object + 10) = 3; *B(object + 78) = 0;
            }
            ARG(0) = 0x7D; ARG(1) = 0xA; f_08822EAC(c);
            *B(RESULT) = 1;
            CALL2(f_08823338, 0x1D, 0);
            count = S8(screen + 5);
        }
        *B(screen + 5) = (uint8_t)(count - 1);
    } else if ((*H(GAME + G_PRESSED) & 0xFF00) != 0) {
        *B(screen + 3) = (uint8_t)(*B(screen + 3) + 1);
        *H(GAME + 20) = 4;
        *B(screen + 10) = 1; *B(screen + 9) = 1; *B(screen + 8) = 1;
        static const uint32_t at[3] = { 0, 0x1E0, 0x260 }, line[3] = { 1, 4, 8 };
        for (int i = 0; i < 3; i++) CALL5(f_0880AEA8, 2, COUNTDOWN_PALETTES + at[i], 0, line[i], 1);
    }
    c->r[31] = back;
}

/* ---- the menu cursor's step ---------------------------------------------------------------------- */

void rt_call_indirect(Cpu *c, uint32_t addr);
void f_08855DBC(Cpu *c);   /* (cursor): the countdown voice */

#define PAUSE_CURSOR_STEPS 0x08A16DB8u   /* a step by +5 */
#define BATTLE_MENU_44 (0x092E1228u + 44)   /* s8: the menu showing */

/* (cursor): in menu 5 a fresh one (+123 cleared) starts at x 112 with a wait of 16 in step 1; its step
   from the table; parked out of sight once +79 is 4; then the countdown voice. */
SFA_FUNC(08855384, menu_cursor_step) {
    gaddr cursor = ARG(0);
    if (S8(BATTLE_MENU_44) == 5 && S8(cursor + 123) == 0) {
        *B(cursor + 123) = 0xFF; *W(cursor + 16) = 0x700000; *H(cursor + 82) = 0x10; *B(cursor + 5) = 1;
    }
    uint32_t step = *W(PAUSE_CURSOR_STEPS + ((uint32_t)*B(cursor + 5) << 2));
    ARG(0) = cursor; ARG(1) = step; rt_call_indirect(c, step);
    if (*B(cursor + 79) == 4) { *W(cursor + 20) = 0xFFF0000u; *B(cursor + 1) = 0; }
    ARG(0) = cursor; f_08855DBC(c);
}

/* ---- a select screen's background ------------------------------------------------------------- */

void f_08822F54(Cpu *c);   /* (list, kind): an object made */

#define BG_TABLE_B     0x09525DE3u   /* s8: which table */
#define BG_PLACES_A    0x08A2E150u   /* (x, y) by page, the second table's */
#define BG_PLACES_B    0x08A2E170u
#define BG_PALETTES_A  0x08A2DB30u   /* by page */
#define BG_PALETTES_B  0x08A2DB50u

static uint32_t menu_page(void) { return (uint32_t)((int32_t)((uint32_t)S16(GAME + 22) & 0xFF00) >> 8); }
static void bg_palette(Cpu *c, gaddr colours, uint32_t line, uint32_t lines) {
    ARG(0) = 1; ARG(1) = colours; ARG(2) = 0; ARG(3) = line; ARG(4) = lines; f_0880AEA8(c);
}

/* A piece of list 0x23 shown, tied to the background and kept at its `keep`. */
static void bg_piece(Cpu *c, gaddr background, uint32_t kind, uint32_t keep) {
    ARG(0) = 0x23; ARG(1) = kind; f_08822F54(c);
    gaddr piece = RESULT;
    if (piece != 0) { *B(piece) = 1; *W(piece + 88) = background; *W(background + keep) = piece; }
}

/* (background): its place and palette (five lines into 0) by the page and table; for the first table's
   page 0 also its +0xA0 colours into line 0x60, and +171 set on pages 0 / 1 / 2 / 7 (else cleared);
   then its pieces: second table page 3 kind 0, page 6 kinds 1 / 2; first table pages 3 / 4 / 0 kinds
   3 / 4 / 5. */
SFA_FUNC(088AE2E8, select_background_start) {
    gaddr background = ARG(0);
    int second = S8(BG_TABLE_B) != 0;
    gaddr place = (second ? BG_PLACES_A : BG_PLACES_B) + 4 * menu_page();
    *H(background + 18) = (uint16_t)S16(place);
    *H(background + 22) = (uint16_t)S16(place + 2);
    bg_palette(c, *W((second ? BG_PALETTES_A : BG_PALETTES_B) + (menu_page() << 2)), 0, 5);
    if (S8(BG_TABLE_B) != 0) *B(background + 171) = 0;
    else {
        if (menu_page() == 0) bg_palette(c, *W(BG_PALETTES_B) + 0xA0, 0x60, 1);
        uint32_t page = menu_page();
        *B(background + 171) = S8(BG_TABLE_B) == 0 && (page == 0 || page == 1 || page == 2 || page == 7) ? 1 : 0;
    }
    uint32_t page = menu_page();
    if (S8(BG_TABLE_B) != 0) {
        if (page == 3) bg_piece(c, background, 0, 40);
        else if (page == 6) { bg_piece(c, background, 1, 40); bg_piece(c, background, 2, 44); }
    } else if (page == 3) bg_piece(c, background, 3, 44);
    else if (page == 4) bg_piece(c, background, 4, 44);
    else if (page == 0) bg_piece(c, background, 5, 44);
}

/* ---- the pause menu's texts ---- */

#define G_PAUSED_SIDES 89            /* s8: bits 0 - 2, the sides that paused */
#define PAUSE_TITLES   { 0x089FE360u, 0x089FE36Cu, 0x089FE378u }   /* by the first side paused */
#define PAUSE_ROWS     0x08A0F96Cu   /* four rows of 12 bytes: text, font, -, x (s16), y (s16) */
#define PAUSE_QUESTION 0x08A0F960u   /* its byte 9 set to 0x9C */
#define PAUSE_YES      0x089FE384u
#define PAUSE_NO       0x089FE388u
#define LIT            3
#define UNLIT          9

void f_0880A6CC(Cpu *c);   /* (text, font, x, y, colour): a text */

static void pause_text(Cpu *c, uint32_t text, uint32_t font, uint32_t x, uint32_t y, uint32_t colour) {
    ARG(0) = text; ARG(1) = font; ARG(2) = x; ARG(3) = y; c->r[8] = colour;
    f_0880A6CC(c);
}

/* (game, -, record, confirm): the pause menu's texts: the title by the first side paused, then the four
   rows with the chosen one (+8) lit; or, to confirm, the question and its two answers, the chosen one
   lit. Wrapped by pausefilter.c: the pause menu's FILTER row (the shaders feature). */
SFA_FUNC_WRAPPED(08834FF0, pause_menu_texts, screensetting_pause_texts) {
    static const uint32_t TITLES[3] = PAUSE_TITLES;
    gaddr g = ARG(0), rec = ARG(2);
    uint32_t confirm = ARG(3);
    uint32_t sides = (uint32_t)(int32_t)S8(g + G_PAUSED_SIDES), first = 0;
    while (!(sides & (1u << first)) && ++first < 3) {}
    pause_text(c, TITLES[first < 3 ? first : 2], 3, 0x90, 0x58, 2);
    if (confirm == 0) {
        for (uint32_t row = 0; row < 4; row++) {
            gaddr p = PAUSE_ROWS + row * 12;
            if (*W(p) == 0) continue;
            c->r[9] = (uint32_t)(int32_t)S16(p + 8);   /* as the PSP code leaves it */
            pause_text(c, *W(p), *B(p + 4), (uint32_t)(int32_t)S16(p + 6), (uint32_t)(int32_t)S16(p + 8),
                       row == *B(rec + 8) ? LIT : UNLIT);
        }
    } else {
        *B(PAUSE_QUESTION + 9) = 0x9C;
        pause_text(c, PAUSE_QUESTION, 3, 0x84, 0x68, UNLIT);
        pause_text(c, PAUSE_YES, 3, 0xAE, 0x78, *B(rec + 8) != 0 ? UNLIT : LIT);
        pause_text(c, PAUSE_NO, 3, 0xB4, 0x88, *B(rec + 8) != 0 ? LIT : UNLIT);
    }
}

/* ---- a text record taken; the pause menu's values ---- */

#define TEXTS          0x092DF840u   /* ten 24-byte text records */
#define PAUSE_PADS     0x08E75BA0u   /* 44 bytes a pad */
void f_088B9CEC(Cpu *c);   /* game_pause_value_ud */

/* (kind, x, y, word, byte): the first free of the ten text records: in use, +6 / +10 = x /
   y, +12 = kind, +16 = word, +20 = byte. 0 when all are in use. */
SFA_FUNC(0880A740, text_record_take) {
    uint8_t kind = (uint8_t)ARG(0), b = (uint8_t)c->r[8];
    int16_t x = (int16_t)ARG(1), y = (int16_t)ARG(2);
    uint32_t word = ARG(3);
    gaddr p = TEXTS;
    for (uint32_t i = 0; i < 10; i++, p += 0x18) {
        if (*B(p) != 0) continue;
        *B(p + 1) = 1; *B(p) = 1;
        *H(p + 6) = (uint16_t)x;
        *H(p + 10) = (uint16_t)y;
        *B(p + 12) = kind;
        *B(p + 20) = b;
        *W(p + 16) = word;
        RETURN(p);
        return;
    }
    RETURN(0);
}

/* (-, which, values): the pause value `which` (0 - 2) moved by the pad (game_pause_value_ud, one of 11)
   from that pad's record. */
SFA_FUNC(088B932C, pause_values) {
    gaddr v = ARG(2);
    uint32_t which = ARG(1) & 0xFF;
    if (which <= 2) {
        ARG(0) = PAUSE_PADS + which * 0x2C;
        ARG(1) = (uint32_t)(int32_t)S8(v + which);
        ARG(2) = 0xB;
        f_088B9CEC(c);
        *B(v + which) = (uint8_t)RESULT;
    }
}

/* ---- a cursor on a grid four wide ---- */

#define GRID_CURSOR    0x08B01F34u   /* s8 */
#define GRID_BYTES     0x08A0E778u   /* by place */

void f_0887C4CC(Cpu *c);   /* (0, sound, 0xC0): a sound */

/* (object): the cursor moves on a grid four wide: on (back three from a row's end, back one from 10),
   or back (on three from a row's start, on one from 9); below 8 a sound. The object's +79 the byte
   for the place. */
static void cursor_move(Cpu *c, int forward) {
    gaddr o = ARG(0);
    int32_t v = S8(GRID_CURSOR), col = v % 4;
    if (forward) v = col == 3 ? v - 3 : v == 10 ? v - 1 : v + 1;
    else v = col == 0 ? v + 3 : v == 9 ? v + 1 : v - 1;
    *B(GRID_CURSOR) = (uint8_t)v;
    if (S8(GRID_CURSOR) < 8) { ARG(0) = 0; ARG(1) = 0x38; ARG(2) = 0xC0; f_0887C4CC(c); }
    *B(o + 79) = *B(GRID_BYTES + (uint32_t)(int32_t)S8(GRID_CURSOR));
}
SFA_FUNC(0882C410, cursor_next) { cursor_move(c, 1); }
SFA_FUNC(0882C558, cursor_prev) { cursor_move(c, 0); }

/* ---- the ticker's palette cycle ---- */

#define TICKER_COLOURS     0x08A30718u   /* 28 palettes of 32 bytes, with the screen's own steps */
#define TICKER_COLOURS_OWN 0x08A30A98u

void f_0880AEA8(Cpu *c);   /* (1, colours, 0, 0x20, 1): a palette loaded */
void f_088B1D10(Cpu *c);   /* (object) */

/* (object): with the screen showing (GAME +16's high byte), the next of 28 palettes into slot 0x20; from
   GAME +16's low byte 24 on it moves on; then 0x088B1D10. */
SFA_FUNC(088B1C3C, ticker_palette) {
    gaddr o = ARG(0);
    if ((((uint32_t)(int32_t)S16(GAME + G_PRESS) & 0xFF00) >> 8) != 0) {
        ARG(0) = 1;
        ARG(1) = (S8(SCREEN_OWN) != 0 ? TICKER_COLOURS : TICKER_COLOURS_OWN) + ((uint32_t)*B(o + 10) << 5);
        ARG(2) = 0; ARG(3) = 0x20; c->r[8] = 1;
        f_0880AEA8(c);
        uint32_t n = *B(o + 10) + 1u;
        *B(o + 10) = (uint8_t)n;
        if ((int32_t)(n & 0xFF) >= 28) *B(o + 10) = 0;
    }
    if (((uint32_t)(int32_t)S16(GAME + G_PRESS) & 0xFF) >= 24) *B(o + 4) = (uint8_t)(*B(o + 4) + 1);
    ARG(0) = o; f_088B1D10(c);
}

/* ---- the ticker's picture ---- */

#define TICKER_LAYER   0x092E8940u   /* +22: at -0xB20 the ticker is in place */
#define TICKER_INDEX   0x08A2EDDCu   /* s8 by +96 */
#define TICKER_COLOURS_8 0x08A35100u  /* by index, with the screen's own steps */
#define TICKER_COLOURS_8_PLAIN 0x08A35180u
#define TICKER_PICTURES 0x08A2EBA0u   /* by +96, with the screen's own steps */
#define TICKER_PICTURES_PLAIN 0x08A2ED04u

void f_088B01A0(Cpu *c);   /* (object) */

/* (object): with GAME +10 set, the ticker in place and +100 still 0: eight palettes into slot 0x20 and
   the picture for +96, +100 on; then 0x088B01A0. */
SFA_FUNC(088AFB30, ticker_picture) {
    gaddr o = ARG(0);
    if (*H(GAME + 10) != 0 && S16(TICKER_LAYER + 22) == -0xB20 && *W(o + 100) == 0) {
        uint32_t k = (uint32_t)(int32_t)S8(TICKER_INDEX + *W(o + 96)) << 2;
        int own = S8(SCREEN_OWN) != 0;
        ARG(0) = 1; ARG(1) = *W((own ? TICKER_COLOURS_8 : TICKER_COLOURS_8_PLAIN) + k); ARG(2) = 0; ARG(3) = 0x20; c->r[8] = 8;
        f_0880AEA8(c);
        ARG(0) = o; ARG(1) = *W((own ? TICKER_PICTURES : TICKER_PICTURES_PLAIN) + (*W(o + 96) << 2)); f_0882196C(c);
        *W(o + 100) += 1;
    }
    ARG(0) = o; f_088B01A0(c);
}

/* ---- a menu's set-up ---- */

#define MENU_COLOURS   0x08A31898u
#define MENU_COLOURS_2 0x08A32BD8u
#define MENU_COLOURS_3 0x08A32A18u
#define BG_LOOK_MS     0x0951CE52u   /* u16: its high byte's bits 1 - 2 */

void f_088AC3A8(Cpu *c);   /* (n): the menu's page */
void f_088AA84C(Cpu *c);   /* () */
void f_08822EAC(Cpu *c);   /* (kind, type): an object from the pool of 32 */

static void menu_palette(Cpu *c, uint32_t colours, uint32_t slot, uint32_t count) {
    ARG(0) = 1; ARG(1) = colours; ARG(2) = 0; ARG(3) = slot; ARG(4) = count; f_0880AEA8(c);
}

/* (menu): a menu's set-up: +8 on (its page), the three cursors reset, +9 and GAME +10 cleared, GAME +22
   from +94 with the look's bits; from 7 free in the pool, six objects of kind 0x33 (types 0 - 2, side 0
   then 1) and one of 0x36 (type 3); 0x088AA84C; the menu's palettes into slots 0, 2 and 0x1F. */
SFA_FUNC(088AA4AC, menu_setup) {
    static const gaddr CURSORS[3] = MENU_CURSORS;
    gaddr o = ARG(0);
    uint32_t page = *B(o + 8) + 1u;
    *B(o + 8) = (uint8_t)page;
    ARG(0) = page; f_088AC3A8(c);
    for (int i = 0; i < 3; i++) { *H(CURSORS[i] + 18) = 0; *H(CURSORS[i] + 16) = 0; }
    *W(CURSORS[0] + 4) = 0; *B(o + 9) = 0; *W(CURSORS[0]) = 0;
    *W(CURSORS[1] + 4) = 0; *W(CURSORS[1]) = 0;
    *W(CURSORS[2] + 4) = 0; *W(CURSORS[2]) = 0;
    *H(GAME + 10) = 0;
    int32_t look = (int8_t)((*H(BG_LOOK_MS) & 0xFF00) >> 8);
    *H(GAME + 22) = (uint16_t)((uint32_t)*B(o + 94) | ((uint32_t)((look & 6) >> 1) << 8));
    if (S8(SCREEN_LEVEL) >= 7)
        for (uint32_t n = 0; n < 7; n++) {
            ARG(0) = n == 6 ? 0x36 : 0x33; ARG(1) = n == 6 ? 3 : n % 3; f_08822EAC(c);
            *B(RESULT) = 1;
            *B(RESULT + 78) = n < 3 ? 0 : 1;
        }
    else ARG(0) = 0x33;
    f_088AA84C(c);
    menu_palette(c, MENU_COLOURS, 0, 2);
    menu_palette(c, MENU_COLOURS_2, 2, 1);
    menu_palette(c, MENU_COLOURS_3, 0x1F, 1);
}

/* ---- the pause menu's cursor pulse ---- */

#define PAUSE_MENU     0x0950FF40u   /* +0 the kind, +8 the row, +10 the state */
#define CURSOR_ROWS    0x08A261BCu   /* two s16 by row */
#define CUR_STARTED    129
#define CUR_RISING     131

void f_08888EE4(Cpu *c);   /* (cursor): with no menu */

/* (cursor): with no menu its own step. Until started it waits for state 2. Then its shades pulse by 2
   a frame between 0x40 and 0xA0 (three copies each); in state 3 it hides, else it shows at its row's
   height (the first half for kind 1). Wrapped by pausefilter.c: on the pause menu's FILTER row the bar
   goes by its own row. */
SFA_FUNC_WRAPPED(088889A0, cursor_pulse, screensetting_pause_cursor) {
    gaddr o = ARG(0);
    if (*B(PAUSE_MENU + 10) == 0) { f_08888EE4(c); return; }
    if (*B(o + CUR_STARTED) == 0) { if (*B(PAUSE_MENU + 10) == 2) *B(o + CUR_STARTED) = 1; return; }
    uint8_t rising = *B(o + CUR_RISING);
    if (rising == 0) {
        int32_t v = (int32_t)*B(o + 48) - 2;
        if (v < 64) { *B(o + CUR_RISING) = 1; *B(o + 42) = 0x40; *B(o + 48) = 0x40; }
        else { *B(o + 48) = (uint8_t)v; *B(o + 42) = (uint8_t)(*B(o + 42) - 2); }
    } else {
        int32_t v = (int32_t)*B(o + 48) + 2;
        if (v < 161) { *B(o + 48) = (uint8_t)v; *B(o + 42) = (uint8_t)(*B(o + 42) + 2); }
        else { *B(o + CUR_RISING) = (uint8_t)(rising ^ 1); *B(o + 42) = 0xA0; *B(o + 48) = 0xA0; }
    }
    uint8_t a = *B(o + 42), b = *B(o + 48);
    *B(o + 45) = a; *B(o + 44) = a; *B(o + 43) = a;
    *B(o + 51) = b; *B(o + 50) = b; *B(o + 49) = b;
    if (*B(PAUSE_MENU + 10) == 3) { *B(o + 93) = 0; return; }
    *B(o + 93) = 1;
    gaddr row = CURSOR_ROWS + 2u * *B(PAUSE_MENU + 8);
    *H(o + 10) = (uint16_t)(*B(PAUSE_MENU) == 1 ? S16(row) : S16(row + 2));
}

/* ---- the main menu's set-up and title ---- */

#define MAIN_COLOURS   0x08A31758u
#define MAIN_COLOURS_2 0x08A329D8u
#define TITLE_FLASH    0x08A321F8u   /* four palettes of 32 bytes */
#define TITLE_COLOURS  0x08A34158u   /* 32 palettes */
#define TITLE_ANIMS_OWN 0x08A2EBA0u  /* +72: by the page and a random bit */
#define TITLE_ANIMS    0x08A2ED04u
#define LAYER_2_LOOK   (0x092E8940u + 122)

void f_08821368(Cpu *c);   /* (): a random number */

/* (menu): the main menu's set-up: +8 on (its page), +84 / +88 cleared, the three cursors reset (the
   first's +4 0xF4E00000), +9 / +12 / +78 / +79 and GAME +10 cleared, +80 set, the second layer's look 2;
   from two free in the pool, a list-0x31 object and a list-0x36 one (its +78 the look's high byte);
   +13 the look's high byte; the menu's palettes into slots 1 (two) and 0x1F. */
SFA_FUNC(088A9BF0, main_menu_setup) {
    static const gaddr CURSORS[3] = MENU_CURSORS;
    gaddr o = ARG(0);
    uint32_t page = *B(o + 8) + 1u;
    *B(o + 8) = (uint8_t)page;
    *W(o + 88) = 0; *W(o + 84) = 0;
    ARG(0) = page; f_088AC3A8(c);
    for (int i = 0; i < 3; i++) { *H(CURSORS[i] + 18) = 0; *H(CURSORS[i] + 16) = 0; }
    *W(CURSORS[0] + 4) = 0; *W(CURSORS[0]) = 0;
    *W(CURSORS[1] + 4) = 0; *W(CURSORS[1]) = 0;
    *B(o + 79) = 0; *B(o + 78) = 0; *B(o + 9) = 0;
    *H(GAME + 10) = 0;
    *B(o + 80) = 1;
    *B(LAYER_2_LOOK) = 2;
    *W(CURSORS[0]) = 0;
    *W(CURSORS[0] + 4) = 0xF4E00000u;
    *B(o + 12) = 0;
    if (S8(SCREEN_LEVEL) >= 2) {
        ARG(0) = 0x31; ARG(1) = 0; f_08822EAC(c); *B(RESULT) = 1;
        ARG(0) = 0x36; ARG(1) = 0; f_08822EAC(c); *B(RESULT) = 1;
        *B(RESULT + 78) = (uint8_t)(*H(BG_LOOK_MS) >> 8);
    }
    *B(o + 13) = (uint8_t)(*H(BG_LOOK_MS) >> 8);
    menu_palette(c, MAIN_COLOURS, 1, 2);
    menu_palette(c, MAIN_COLOURS_2, 0x1F, 1);
}

/* (title): the main menu's title: it counts frames; its height by the row (0xC8 / 0x80 / 0x38); on page 0
   its palette flashes (four steps into slot 0x20); on page 2 the 32 palettes and its animation by the
   page and a random bit; then 0x088B01A0, and from frame 24 it moves on. */
SFA_FUNC(088AFD14, main_menu_title) {
    gaddr o = ARG(0);
    *H(o + 82) = (uint16_t)(S16(o + 82) + 1);
    uint32_t row = *H(GAME + 10) & 0xFF;
    if (row == 0) *H(o + 22) = 0xC8;
    else if (row == 1) *H(o + 22) = 0x80;
    else if (row == 2) *H(o + 22) = 0x38;
    int32_t page = ((int32_t)S16(GAME + 22) & 0xFF00) >> 8;
    if (page == 0) menu_palette(c, TITLE_FLASH + (((uint32_t)(int32_t)S16(o + 82) & 3) << 5), 0x20, 1);
    else if (page == 2) {
        menu_palette(c, TITLE_COLOURS, 0x20, 0x20);
        f_08821368(c);
        uint32_t k = (uint32_t)((((int32_t)S16(GAME + 22) & 0xFF00) >> 8) + (int32_t)(RESULT & 2)) << 2;
        ARG(0) = o; ARG(1) = *W((S8(SCREEN_OWN) != 0 ? TITLE_ANIMS_OWN : TITLE_ANIMS) + k + 72); f_0882196C(c);
    }
    ARG(0) = o; f_088B01A0(c);
    if (S16(o + 82) >= 24) *B(o + 4) = (uint8_t)(*B(o + 4) + 1);
}

/* ---- a mode screen's cursors reset ---- */

#define MODE_COLOURS_T 0x08A32BD8u   /* +0x40 + 32 x +2, and +0xA0 */

/* (screen): +8 on (its page), the three cursors reset (the first's +4 0x2000000), +9 and GAME +10
   cleared; with 4 free in the pool, four objects of kind 0x35 (types 3, 4, 5 and +2); then its
   palettes into slots 0 and 0x1F. */
SFA_FUNC(088ABE98, mode_tickers_reset) {
    static const gaddr CURSORS[3] = MENU_CURSORS;
    gaddr o = ARG(0);
    uint32_t page = *B(o + 8) + 1u;
    *B(o + 8) = (uint8_t)page;
    ARG(0) = page; f_088AC3A8(c);
    for (int i = 0; i < 3; i++) { *H(CURSORS[i] + 18) = 0; *H(CURSORS[i] + 16) = 0; }
    *W(CURSORS[0]) = 0;
    *B(o + 9) = 0;
    *W(CURSORS[1] + 4) = 0; *W(CURSORS[1]) = 0;
    *W(CURSORS[2] + 4) = 0; *W(CURSORS[2]) = 0;
    *H(GAME + 10) = 0;
    *W(CURSORS[0] + 4) = 0x2000000u;
    if (S8(SCREEN_LEVEL) >= 4) {
        for (uint32_t i = 0; i < 4; i++) {   /* the fourth's type read only once the first three are made */
            ARG(0) = 0x35; ARG(1) = i < 3 ? 3 + i : *H(o + 2) & 0xFF; f_08822EAC(c); *B(RESULT) = 1;
        }
    }
    menu_palette(c, MODE_COLOURS_T + ((uint32_t)*H(o + 2) << 5) + 0x40, 0, 1);
    menu_palette(c, MODE_COLOURS_T + 0xA0, 0x1F, 1);
}

/* ---- a ticker's start ---- */

#define TICKER_START_COLOURS_OWN 0x08A317D8u
#define TICKER_START_COLOURS     0x08A34C58u

void f_088B1AB4(Cpu *c);   /* (object, 1) */

/* (object): a ticker's start: running, set up, 0x088B1AB4, its six palettes (by the screen's own
   steps) and a random wait of 1 - 32 in +82's high byte. */
SFA_FUNC(088B15F4, ticker_start) {
    gaddr o = ARG(0);
    *B(o + 4) = (uint8_t)(*B(o + 4) + 1);
    *W(o + 148) = 0;
    *H(o + 86) = 0xC;
    *W(o + 164) = 0;
    *H(o + 38) = 0;
    *B(o + 15) = 0; *B(o + 14) = 0; *B(o + 11) = 0; *B(o + 9) = 0;
    *W(o + 100) = 0;
    *B(o + 12) = 1; *B(o + 13) = 0;
    *H(o + 24) = 5;
    *H(o + 36) = 0;
    ARG(0) = o; ARG(1) = 1; f_088B1AB4(c);
    menu_palette(c, S8(SCREEN_OWN) != 0 ? TICKER_START_COLOURS_OWN : TICKER_START_COLOURS, 0, 6);
    f_08821368(c);
    uint32_t wait = (RESULT & 0x1F) + 1;
    *H(o + 82) = (uint16_t)(((uint32_t)(int32_t)S16(o + 82) & 0xFF) | (wait << 8));
}

/* ---- a mode screen's set-up by mode, and a menu icon ---- */

#define MODE_PANELS_OWN   0x08A35100u   /* eight palettes by mode, with the screen's own steps */
#define MODE_PANELS_PLAIN 0x08A35180u
#define MODE_SHARED       0x08A31718u
#define MODE_EDGE         0x08A30398u
#define ICON_BOXES        0x08A2E5C8u   /* 4 bytes by place: left, top */
#define ICON_ANIMS        (0x08A2E550u + 0x4C)   /* u32: 8 bytes by +10 */

void f_088A9AD8(Cpu *c);   /* (4, 4) */
void f_08823338(Cpu *c);   /* (kind, type): a list-3 object */
void f_08821424(Cpu *c);   /* (object): drawn if on screen */

static void menu_palette_2(Cpu *c, uint32_t colours, uint32_t slot, uint32_t count) {
    ARG(0) = 2; ARG(1) = colours; ARG(2) = 0; ARG(3) = slot; ARG(4) = count; f_0880AEA8(c);
}

/* (screen): a mode screen's set-up: +8 on (its page), the cursors reset (the second at 0x400000, the
   first at 0x6800000), +9 / +76 and GAME +10 cleared, +77 the mode, 0x088A9AD8; from two free in the
   pool, a list-0x36 type-2 object (+78 by the mode), two list-7 ones (types 6 and 7; none made ends
   the set-up here) and a list-0x36 type-5 one; then the mode's eight palettes into slot 0x20 and the
   shared ones into slots 1 and 0x1F (set 2). */
SFA_FUNC(088AC974, mode_screen_by_mode) {
    static const gaddr CURSORS[3] = MENU_CURSORS;
    gaddr o = ARG(0);
    uint32_t page = *B(o + 8) + 1u;
    *B(o + 8) = (uint8_t)page;
    ARG(0) = page; f_088AC3A8(c);
    for (int i = 0; i < 3; i++) { *H(CURSORS[i] + 18) = 0; *H(CURSORS[i] + 16) = 0; }
    *B(o + 9) = 0;
    *W(CURSORS[0] + 4) = 0; *W(CURSORS[1] + 4) = 0; *W(CURSORS[2] + 4) = 0; *W(CURSORS[2]) = 0;
    *H(GAME + 10) = 0;
    *W(CURSORS[1]) = 0x400000;
    *W(CURSORS[0]) = 0x6800000;
    *B(o + 77) = (uint8_t)((*H(BG_LOOK_MS) & 0xFF00) >> 8);
    *B(o + 76) = 0;
    ARG(0) = 4; ARG(1) = 4; f_088A9AD8(c);
    if (S8(SCREEN_LEVEL) >= 2) {
        ARG(0) = 0x36; ARG(1) = 2; f_08822EAC(c);
        gaddr n = RESULT;
        *B(n) = 1;
        switch (*B(o + 77)) {
        case 5: *B(n + 78) = 7; break;
        case 6: *B(n + 78) = 8; break;
        case 8: *B(n + 78) = 4; break;
        case 11: *B(n + 78) = 6; break;
        case 14: *B(n + 78) = 9; break;
        case 17: *B(n + 78) = 5; break;
        }
        for (uint32_t type = 6; type < 8; type++) {
            ARG(0) = 7; ARG(1) = type; f_08823338(c);
            if (RESULT == 0) return;
        }
        ARG(0) = 0x36; ARG(1) = 5; f_08822EAC(c);
        *B(RESULT) = 1;
    }
    uint32_t k4 = (uint32_t)(*B(o + 77) & 0x1F) << 2;
    menu_palette_2(c, *W((S8(SCREEN_OWN) != 0 ? MODE_PANELS_OWN : MODE_PANELS_PLAIN) + k4), 0x20, 8);
    menu_palette_2(c, MODE_SHARED, 1, 2);
    menu_palette_2(c, MODE_EDGE, 0x1F, 1);
}

/* (icon): a menu icon (+3 its place): under the cursor it is bright, jitters by a random step inside
   its box (6 either side, turned at the edges) and plays its animation; else dim; its shade by +78;
   the menu's palettes; drawn while the screen shows, else it moves on; it counts frames and from 24
   moves on. */
SFA_FUNC(088AEAA4, menu_icon) {
    gaddr o = ARG(0);
    *B(o + 160) = 0x68;
    int32_t dx = 0, dy = 0;
    uint32_t shade = 0x101;
    if ((*H(GAME + 10) & 0xFF) == *B(o + 3)) {
        *B(o + 160) = 0xFF;
        f_08821368(c);
        int32_t v = (int16_t)(RESULT & 0xFF);
        dx = (int16_t)((v & 7) - 4);
        dy = dx;
        ARG(0) = o; ARG(1) = *W(ICON_ANIMS) + ((uint32_t)*B(o + 10) << 3); f_0882196C(c);
        shade = 0x100;
    }
    gaddr box = ICON_BOXES + ((uint32_t)*B(o + 3) << 2);
    int32_t x = S16(o + 18), y = S16(o + 22);
    if (S8(o + 78) != 0) shade = 0x102;
    *B(o + 12) = (uint8_t)((shade & 0xFF00) >> 8);
    *B(o + 13) = (uint8_t)(shade & 0xFF);
    int32_t left = *H(box), top = *H(box + 2);
    if (left + 6 < x && dx > 0) dx = (int16_t)~dx;
    if (x < left - 6 && dx < 0) dx = (int16_t)~dx;
    if (top + 6 < y && dy > 0) dy = (int16_t)~dy;
    if (y < top - 6 && dy < 0) dy = (int16_t)~dy;
    *H(o + 18) = (uint16_t)(x + dx);
    *H(o + 22) = (uint16_t)(y + dy);
    *B(o + 1) = 0;
    menu_palette(c, MENU_COLOURS, 0, 2);
    menu_palette(c, MENU_COLOURS_2, 2, 1);
    if ((((int32_t)S16(GAME + 16) & 0xFF00) >> 8) == 0) { ARG(0) = o; f_08821424(c); }
    else *B(o + 4) = (uint8_t)(*B(o + 4) + 1);
    *H(o + 82) = (uint16_t)(S16(o + 82) + 1);
    if (S16(o + 82) >= 24) *B(o + 4) = (uint8_t)(*B(o + 4) + 1);
}

/* ---- the option and mode screens: their palettes, then their step by kind ---- */

#define OPTION_COLOURS 0x08A13128u   /* five palettes */
#define OPTION_EXTRA   0x08ACCD34u   /* kind 6's slot 0x12 */
#define OPTION_STEPS   0x08A1326Cu   /* by +3 */
#define MODE_SCREEN_COLOURS 0x08A3C6A8u
#define MODE_SCREEN_STEPS   0x08A3C8CCu   /* by +3 */
#define MENU_SHARED_3  0x08ACCCB4u   /* +0x20 on: three palettes */

void f_088D5E44(Cpu *c);   /* (): 1 in a network battle */
void f_088215C4(Cpu *c);   /* (object): drawn */

static void palette_set_2(Cpu *c, uint32_t colours, uint32_t slot) { ARG(0) = 2; ARG(1) = colours; ARG(2) = 0; ARG(3) = slot; ARG(4) = 1; f_0880AEA8(c); }

/* A menu's eight palettes: five from `base` into slots 0, 1, 2, 0xD and 0xE, and the three shared ones
   into slots 0xF - 0x11. */
static void menu_eight_palettes(Cpu *c, gaddr base) {
    static const uint8_t SLOTS[5] = { 0, 1, 2, 0xD, 0xE };
    for (uint32_t k = 0; k < 5; k++) palette_set_2(c, base + 0x20u * k, SLOTS[k]);
    for (uint32_t k = 0; k < 3; k++) palette_set_2(c, MENU_SHARED_3 + 0x20u * (k + 1), 0xF + k);
}

/* A screen's step by its kind, called as the PSP code calls it: (screen, step), s0 the screen. */
static void screen_step_by_kind(Cpu *c, gaddr o, gaddr steps) {
    gaddr step = *W(steps + (uint32_t)*B(o + 3) * 4);
    uint32_t back = c->r[31], s16 = c->r[16];
    c->r[29] -= 0x30;
    c->r[16] = o;
    ARG(0) = o; ARG(1) = step;
    rt_call_indirect(c, step);
    c->r[29] += 0x30;
    c->r[16] = s16; c->r[31] = back;
}

/* (screen): OPTION MODE's screen: its palettes (kind 6 one more into slot 0x12), then its step by kind. */
SFA_FUNC(0884644C, option_screen) {
    gaddr o = ARG(0);
    menu_eight_palettes(c, OPTION_COLOURS);
    if (*B(o + 3) == 6) palette_set_2(c, OPTION_EXTRA, 0x12);
    screen_step_by_kind(c, o, OPTION_STEPS);
}

/* (screen): a mode screen: its palettes for kinds under 19, 0x088D5E44, its step by kind, and drawn
   while shown. */
SFA_FUNC(088CDFE0, mode_screen) {
    gaddr o = ARG(0);
    if (*B(o + 3) < 19) menu_eight_palettes(c, MODE_SCREEN_COLOURS);
    f_088D5E44(c);
    screen_step_by_kind(c, o, MODE_SCREEN_STEPS);
    if (*B(o + 1) != 0) { ARG(0) = o; f_088215C4(c); }
}

/* ---- an ENTRY panel ---- */

#define ENTRY_RECORDS  0x09519588u   /* 0x354 bytes each: +0 in use, +1 its look */
#define ENTRY_PLACES   0x08A3C9DCu   /* x, y by entry */
#define ENTRY_LOOKS    0x08ACCC0Cu   /* u8 by look: the picture from 0x2B */
#define ENTRY_COLOURS  0x08ACC480u   /* 32 bytes by look */

/* (panel): shown while its ENTRY record is in use: placed, its picture by the record's look, and the
   look's palette into slot 7 + the entry. */
SFA_FUNC(088CE89C, entry_panel) {
    gaddr o = ARG(0);
    int32_t k = S8(o + 78);
    int64_t m = (int64_t)k * 0x354;
    c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
    gaddr e = ENTRY_RECORDS + c->lo;
    *B(o + 1) = 0;
    if (S8(e) == 0) return;
    *B(o + 1) = 1;
    gaddr t = ENTRY_PLACES + (uint32_t)k * 4;
    *H(o + 18) = *H(t);
    *H(o + 22) = *H(t + 2);
    *H(o + 84) = (uint16_t)(*B(ENTRY_LOOKS + (uint32_t)(int32_t)S8(e + 1)) + 0x2B);
    palette_set_2(c, ENTRY_COLOURS + ((uint32_t)(int32_t)S8(e + 1) << 5), (uint32_t)(k + 7));
}

/* ---- cycled colours and palettes, the ticker's move ---- */

#define CYCLE_COLOURS  0x092EEDC0u   /* u16 colours */
#define CYCLE_TO       0x092E0160u
#define CYCLE_DIRTY    0x092E0980u   /* u32: the palettes changed */
#define CYCLE_PALETTES 0x08A30398u   /* 32 bytes each */

void f_089E11C8(Cpu *c);   /* (to, from, count): colours copied */
void f_088B01A0(Cpu *c); void f_088B1B00(Cpu *c); void f_088B1D10(Cpu *c);
void f_08821368(Cpu *c);   /* (): a random number */

/* (object): every third frame (+82) 16 colours from CYCLE_COLOURS + 2 x +32 (stepping by 16 and back
   to 0 at 48) into CYCLE_TO, marked changed. */
SFA_FUNC(088AD7CC, cycle_colours) {
    gaddr o = ARG(0);
    int16_t n = (int16_t)(S16(o + 82) + 1);
    *H(o + 82) = (uint16_t)n;
    if (n != 3) return;
    *H(o + 82) = 0;
    *H(o + 32) = (uint16_t)(S16(o + 32) + 0x10);
    ARG(0) = CYCLE_TO; ARG(1) = CYCLE_COLOURS + (uint32_t)(int32_t)S16(o + 32) * 2; ARG(2) = 0x10; f_089E11C8(c);
    *W(CYCLE_DIRTY) = 1;
    if (S16(o + 32) >= 48) *H(o + 32) = 0;
}

/* (object): palette +10 (cycling 0 - 27) into slot 0x1F (set 0 with GAME +93, else 1); then
   0x088B01A0. */
SFA_FUNC(088AFFE0, cycle_palette_1F) {
    gaddr o = ARG(0);
    ARG(0) = S8(GAME + 93) != 0 ? 0 : 1; ARG(1) = CYCLE_PALETTES + ((uint32_t)*B(o + 10) << 5); ARG(2) = 0; ARG(3) = 0x1F; c->r[8] = 1;
    f_0880AEA8(c);
    *B(o + 10) = (uint8_t)(*B(o + 10) + 1);
    if (*B(o + 10) >= 28) *B(o + 10) = 0;
    ARG(0) = o; f_088B01A0(c);
}

/* (ticker): x moved by +96; past 640 it stops (+5) and +82's high byte becomes a random 0 - 15; while
   GAME +16's low byte is under 24, its palettes (0x088B1B00) and 0x088B1D10. */
SFA_FUNC(088B1810, ticker_move) {
    gaddr o = ARG(0);
    *H(o + 18) = (uint16_t)(S16(o + 18) + *W(o + 96));
    if (S16(o + 18) >= 641) {
        *B(o + 5) = 0;
        ARG(0) = 0; f_08821368(c);
        *H(o + 82) = (uint16_t)(((uint32_t)(int32_t)S16(o + 82) & 0xFF) | ((RESULT & 0xF) << 8));
    }
    if (((uint32_t)(int32_t)S16(GAME + 16) & 0xFF) < 24) {
        ARG(0) = o; f_088B1B00(c);
        ARG(0) = o; f_088B1D10(c);
    }
}

/* ---- the mode's title panel ---- */

#define MODE_TITLES    0x08A37790u   /* u8 by mode */
#define TITLE_PALETTES (0x092D9E00u + 72)   /* u32: list 18's palettes */

void f_08821424(Cpu *c);   /* (object) */

/* (panel): the mode's title panel set up: on a step, its picture 0x18 + the mode's title at (0xC0,
   0x24), drawn as kind 0x12; one palette into slot 0; then 0x08821424. */
SFA_FUNC(088B58D8, mode_title_panel) {
    gaddr o = ARG(0);
    *B(o + 9) = 0;
    *B(o + 4) = (uint8_t)(*B(o + 4) + 1);
    *B(o + 14) = 0; *B(o + 12) = 1; *B(o + 13) = 0;
    *H(o + 24) = 7;
    *B(o + 11) = 0;
    *H(o + 84) = (uint16_t)(*B(MODE_TITLES + (uint32_t)(int32_t)S8(GAME + 114)) + 0x18);
    *H(o + 18) = 0xC0; *H(o + 22) = 0x24;
    *B(o + 1) = 0;
    *H(o + 86) = 0x12;
    *W(o + 148) = 3;
    *W(o + 164) = 0;
    *B(o + 169) = 1;
    *B(o + 10) = 0;
    ARG(0) = 0; ARG(1) = *W(TITLE_PALETTES); ARG(2) = 0; ARG(3) = 0; ARG(4) = 1; f_0880AEA8(c);
    ARG(0) = o; f_08821424(c);
}

/* ---- the pause menu's panel, and the ticker's step ---- */

#define PAUSE_RECORD   0x0950FF40u   /* +10 its state */

void f_08888EE4(Cpu *c);
void f_08823220(Cpu *c);   /* (object): gone */
void f_088B18A4(Cpu *c); void f_088B19F0(Cpu *c); void f_088B1AD0(Cpu *c);

/* (panel): the pause menu's panel: with the record's state clear, 0x08888EE4; else until +129 is set it
   grows (+14 by 10 to 160, +26 half of it), then +129 is set and the state becomes 2; once set, +93
   says whether the state is not 3. */
SFA_FUNC_WRAPPED(088888E8, grow_14_to_160, pausefilter_panel) {   /* the pause menu's panel (extensions/pausefilter.c) */
    gaddr o = ARG(0);
    uint8_t state = *B(PAUSE_RECORD + 10);
    if (state == 0) { ARG(1) = PAUSE_RECORD; f_08888EE4(c); return; }
    uint8_t grown = *B(o + 129);
    if (grown != 0) { *B(o + 93) = state != 3; return; }
    int16_t width = S16(o + 14);
    if (width >= 160) { *B(o + 129) = (uint8_t)(grown + 1); *B(PAUSE_RECORD + 10) = 2; return; }
    *H(o + 14) = (uint16_t)(width + 10);
    *H(o + 26) = (uint16_t)(S16(o + 14) * 5 / 10);
}

/* (ticker): from GAME +16's low byte 20 on, gone; otherwise +82's high byte counts down, and at 0 it
   starts again (+5 on and its five set-ups). */
SFA_FUNC(088B174C, ticker_step) {
    gaddr o = ARG(0);
    if (((uint32_t)(int32_t)S16(GAME + 16) & 0xFF) >= 20) { ARG(0) = o; f_08823220(c); return; }
    int16_t n = (int16_t)((int16_t)(S16(o + 82) >> 8) - 1);
    if (n == 0) {
        *B(o + 5) = (uint8_t)(*B(o + 5) + 1);
        static const GuestFunc AGAIN[5] = { f_088B18A4, f_088B19F0, f_088B1AD0, f_088B1B00, f_088B1D10 };
        for (int i = 0; i < 5; i++) { ARG(0) = o; AGAIN[i](c); }
    }
    *H(o + 82) = (uint16_t)(((uint32_t)(int32_t)S16(o + 82) & 0xFF) | ((uint32_t)(int32_t)n << 8));
}

/* ---- the pause panel by mode, the six title palettes, a mode screen's set-up ---- */

#define TITLE_SET_A    0x08A317D8u
#define TITLE_SET_B    0x08A34C58u
#define TITLE_SET_FLAG 0x09525DE3u   /* s8 */
#define MODE_PALETTES  0x08A35058u   /* u32 by mode (low 5 bits) */
#define MODE_SCREEN_MODE 0x0951CE52u /* u16: its high byte the mode */

void f_088A9AD8(Cpu *c); void f_088AC3A8(Cpu *c);

/* (object): 0x08888EE4 in mode 2 when the pause record says 1, and again unless its state is 3. */
SFA_FUNC(08888E70, run_by_mode_2) {
    gaddr o = ARG(0);
    if (S8(GAME + 114) == 2 && *B(PAUSE_RECORD) == 1) { ARG(0) = o; f_08888EE4(c); }
    if (*B(PAUSE_RECORD + 10) != 3) { ARG(0) = o; f_08888EE4(c); }
}

/* With GAME +17 set: six palettes into slots 0 on, from TITLE_SET_A while its flag is set, else
   TITLE_SET_B. */
SFA_FUNC(088B1B00, palettes_by_game_17) {
    if (((uint32_t)(int32_t)S16(GAME + 16) & 0xFF00) == 0) return;
    ARG(0) = 1; ARG(1) = S8(TITLE_SET_FLAG) != 0 ? TITLE_SET_A : TITLE_SET_B; ARG(2) = 0; ARG(3) = 0; c->r[8] = 6;
    f_0880AEA8(c);
}

/* +78 of the mode's list-0x36 object by the mode. */
static void mode_kind(gaddr n, uint32_t mode) {
    switch (mode) {
    case 5: *B(n + 78) = 7; break;
    case 6: *B(n + 78) = 8; break;
    case 8: *B(n + 78) = 4; break;
    case 11: *B(n + 78) = 6; break;
    case 14: *B(n + 78) = 9; break;
    case 17: *B(n + 78) = 5; break;
    default: break;
    }
}

/* The mode's 4 palettes with the title flag clear: a word of MODE_PALETTES for the listed modes; any
   other mode passes 1 (0 past mode 29), as the PSP code leaves it. */
static uint32_t mode_palettes(uint32_t mode) {
    static const struct { uint8_t mode, off; } ROWS[] = {
        { 1, 92 }, { 6, 112 }, { 8, 104 }, { 11, 48 }, { 22, 124 }, { 24, 132 }, { 25, 84 }, { 26, 140 },
        { 27, 136 }, { 28, 120 }, { 29, 128 },
    };
    if (mode - 1u >= 0x1Du) return 0;
    for (unsigned k = 0; k < sizeof ROWS / sizeof ROWS[0]; k++)
        if (ROWS[k].mode == mode) return *W(MODE_PALETTES + ROWS[k].off);
    return 1;
}

static void mode_palette_into(Cpu *c, uint32_t from, uint32_t slot, uint32_t count) {
    ARG(0) = 2; ARG(1) = from; ARG(2) = 0; ARG(3) = slot; ARG(4) = count; f_0880AEA8(c);
}

/* (screen): a mode screen's set-up: +8 on and 0x088AC3A8 with it, the tickers reset, +9 / +76 / +84
   and GAME +10 cleared, +80 = 1, +77 the mode, 0x088A9AD8 (0, 4); with two players or more two
   list-0x36 objects (type 1 with its kind by the mode, and 4); two list-7 pieces (types 4, 5; none
   free ends the set-up there); the mode's 4 palettes into slot 0x20, then two into slot 1 and one into
   slot 0x1F. */
SFA_FUNC(088AC654, mode_screen_by_mode_2) {
    gaddr o = ARG(0);
    uint32_t step = *B(o + 8) + 1u;
    *B(o + 8) = (uint8_t)step;
    ARG(0) = step; f_088AC3A8(c);
    *H(0x08B02810u + 18) = 0; *H(0x08B02810u + 16) = 0;
    *H(0x08B027E0u + 18) = 0; *H(0x08B027E0u + 16) = 0;
    *H(0x08B027B0u + 18) = 0; *H(0x08B027B0u + 16) = 0;
    *W(0x08B02810u) = 0; *W(0x08B02814u) = 0;
    *W(0x08B027E0u) = 0; *W(0x08B027E4u) = 0;
    *W(0x08B027B4u) = 0; *W(0x08B027B0u) = 0;
    *B(o + 9) = 0;
    *H(GAME + 10) = 0;
    *W(o + 84) = 0;
    *B(o + 80) = 1;
    *B(0x092E8940u + 122) = 2;
    *W(0x08B02810u) = 0;
    *W(0x08B02814u) = 0xFD000000u;
    *B(o + 77) = (uint8_t)((*H(MODE_SCREEN_MODE) & 0xFF00) >> 8);
    *B(o + 76) = 0;
    ARG(0) = 0; ARG(1) = 4; f_088A9AD8(c);
    if (S8(0x095176F3u) >= 2) {
        ARG(0) = 0x36; ARG(1) = 1; f_08822EAC(c);
        *B(RESULT) = 1;
        mode_kind(RESULT, *B(o + 77));
        ARG(0) = 0x36; ARG(1) = 4; f_08822EAC(c);
        *B(RESULT) = 1;
    }
    for (uint32_t type = 4; type < 6; type++) {
        ARG(0) = 7; ARG(1) = type; f_08823338(c);
        if (RESULT == 0) return;
    }
    uint32_t mode = *B(o + 77);
    mode_palette_into(c, S8(TITLE_SET_FLAG) != 0 ? *W(MODE_PALETTES + ((mode & 0x1F) << 2)) : mode_palettes(mode), 0x20, 4);
    mode_palette_into(c, 0x08A316D8u, 1, 2);
    mode_palette_into(c, 0x08A30718u, 0x1F, 1);
}


/* (bits): how many bits are set (a0 left shifted down 32 times, a1 = 32, a2 = 0). Two copies. */
static void count_bits(Cpu *c) {
    uint32_t n = 0;
    for (int i = 0; i < 32; i++) { n += ARG(0) & 1; ARG(0) = (uint32_t)((int32_t)ARG(0) >> 1); }
    RETURN(n); ARG(1) = 32; ARG(2) = 0;
}

/* The bytes at 0x0950FF61..63 cleared and the one at 0x0950FF40 set to 1. */
SFA_FUNC(08848630, flags_ff60_reset) {
    *B(0x0950FF61u) = 0; *B(0x0950FF62u) = 0; *B(0x0950FF63u) = 0;
    *B(0x0950FF40u) = 1;
}

SFA_FUNC(08846714, count_bits_b) { count_bits(c); }

/* (byte, bit): 0 when the bit is clear, otherwise 2 when the byte's top bit is set, else 1. */
SFA_FUNC(088483BC, bit_with_top) {
    ARG(0) &= 0xFF;
    ARG(1) = ((uint32_t)((int32_t)ARG(0) >> ((ARG(1) & 0xFF) & 31))) & 1;
    RETURN(0);
    if (ARG(1) == 0) return;
    RETURN(1);
    ARG(0) &= 0x80;
    if (ARG(0) != 0) RETURN(2);
}

/* (obj): its +128 one up unless the byte at 0x0950FF4A is 3. */
SFA_FUNC(08888B0C, obj_128_up_unless_ff4a) {
    ARG(2) = *B(0x0950FF40u + 10);
    ARG(1) = 3;
    if (ARG(2) == 3) return;
    ARG(1) = *B(ARG(0) + 128) + 1u;
    *B(ARG(0) + 128) = (uint8_t)ARG(1);
}

/* (a0, a1, rec): the handler the table at 0x08A0F99C holds for the rec's +1, called (0x20 frame). */
SFA_FUNC(08835210, step_by_rec_1_f99c) {
    frame_ra_in(c);
    c->r[8] = 0x08A0F99Cu;
    ARG(3) = *W(0x08A0F99Cu + *B(ARG(2) + 1) * 4u);
    rt_call_indirect(c, ARG(3));
    frame_out(c);
}



/* (obj): its +84 = 2 x +3 - 16, plus 0x1D when that is the byte at 0x09523C63 (its low bit left
 * out), else plus 0x1E. */
SFA_FUNC(08818E78, obj_84_from_3) {
    ARG(2) = 0x09523C60u;
    ARG(1) = (uint32_t)*B(ARG(0) + 3) * 2 - 16;
    ARG(2) = (uint32_t)S8(0x09523C63u);
    ARG(1) = (uint32_t)(int32_t)(int8_t)ARG(1);
    ARG(2) &= 0xFE;
    ARG(1) += ARG(2) != ARG(1) ? 0x1E : 0x1D;
    *H(ARG(0) + 84) = (uint16_t)ARG(1);
}

/* (obj): its +84 = 0x1C when the byte at 0x09523C70 + its +3 is clear; else 0x1A when the byte at
 * 0x09523C63 is its +3, 0x1B when not. */
SFA_FUNC(08818E08, obj_84_by_3c70) {
    ARG(2) = 0x09523C60u;
    ARG(1) = *B(ARG(0) + 3);
    ARG(3) = (uint32_t)S8(ARG(2) + 0x10 + ARG(1));
    if (ARG(3) == 0) { ARG(1) = 0x1C; *H(ARG(0) + 84) = 0x1C; return; }
    ARG(2) = (uint32_t)S8(0x09523C63u);
    ARG(1) = ARG(2) != ARG(1) ? 0x1B : 0x1A;
    *H(ARG(0) + 84) = (uint16_t)ARG(1);
}

/* (kind, n): the bit 1 << n for kind 1, with 0x80 for kind 2; 0 for any other kind. */
SFA_FUNC(088483EC, kind_bit) {
    ARG(2) = ARG(1);
    ARG(1) = ARG(0) & 0xFF;
    ARG(0) = ARG(2) & 0xFF;
    RETURN(0);
    if ((int32_t)ARG(1) <= 0) return;
    ARG(2) = (int32_t)ARG(1) < 2;
    ARG(1) = (int32_t)ARG(1) < 3;
    if (ARG(2) != 0) {
        ARG(1) = 1;
        RETURN((1u << (ARG(0) & 31)) & 0xFF);
        return;
    }
    int none = ARG(1) == 0;
    if (none) return;
    ARG(0) = 1u << (ARG(0) & 31);
    RETURN((ARG(0) | 0x80) & 0xFF);
}



void f_0880AEA8(Cpu *c);
void f_08821424(Cpu *c);
void f_08848654(Cpu *c);
void f_0887C4CC(Cpu *c);

/* (obj): the routine for its step (+4) from the table, then 0x0880AEA8 (2, 0x08ACCCB4, 0, 3, 1) (0x30 frame). */
static void steps_then_aea8(Cpu *c, uint32_t table, uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x30;
    ARG(2) = table;
    ARG(1) = *W(((uint32_t)*B(ARG(0) + 4) << 2) + table);
    *W(c->r[29] + 32) = c->r[31];
    c->r[31] = b1; rt_call_indirect(c, ARG(1));
    ARG(0) = 2; ARG(2) = 0; ARG(3) = 3; c->r[8] = 1;
    ARG(1) = 0x08ACCCB4u;
    c->r[31] = b2; f_0880AEA8(c);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

SFA_FUNC(088456E4, steps_then_aea8_a) { steps_then_aea8(c, 0x08A13050u, 0x0884570Cu, 0x08845728u); }

/* (obj): the routine for its step (+4) from the table at 0x08A13288, then 0x08821424 when its +1 is set (0x20 frame). */
SFA_FUNC(0884658C, steps_3288_then_1424) {
    gaddr o = frame_x_in(c);
    ARG(1) = 0x08A13288u;
    ARG(0) = ((uint32_t)*B(o + 4) << 2) + ARG(1);
    ARG(1) = *W(ARG(0));
    ARG(0) = o;
    rt_call_indirect(c, ARG(1));
    ARG(0) = *B(o + 1);
    if (ARG(0) != 0) { ARG(0) = o; call(c, f_08821424, 0x088465D0u); }
    frame_s0_out(c);
}

/* The end of a routine with the object in s0 (s0, s1 kept, 0x20 frame): for a1 3, its +1 = 9, +2, +3,
 * +22 cleared and 0x0887C4CC (6, 0x39, 0xC0); then 0x08848654 (0x08A134E8, 9). */
SFA_FUNC(08848BB0, tail_by_3_then_8654) {
    ARG(0) = 3;
    int other = ARG(1) != ARG(0);
    ARG(0) = 0x08A10000u;
    if (!other) {
        ARG(0) = 9;
        *B(c->r[16] + 1) = 9;
        *B(c->r[16] + 2) = 0;
        *B(c->r[16] + 3) = 0;
        *B(c->r[16] + 22) = 0;
        ARG(0) = 6; ARG(1) = 0x39; ARG(2) = 0xC0;
        call(c, f_0887C4CC, 0x08848BE0u);
    }
    ARG(1) = 9;
    ARG(0) = 0x08A134E8u;
    call(c, f_08848654, 0x08848BF0u);
    tail_s0_s1(c);
}



void f_0880A6CC(Cpu *c);
void f_0880AEA8(Cpu *c);

/* (rec, _, k): 0x0880A6CC (the word for +6 + k in the table at 0x08A13420, +4, +0, +2, +5) (0x30 frame). */
SFA_FUNC(088486CC, a6cc_by_rec) {
    uint32_t t0 = get_reg(c, R_T0), t1 = get_reg(c, R_T1);
    frame_ra_in_at(c, 0x30, 32);
    t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1);
    ARG(1) = *B(ARG(0) + 6);
    ARG(2) &= 0xFF;
    ARG(1) += ARG(2);
    ARG(2) = 0x08A13420u;
    ARG(1) = *W((ARG(1) << 2) + ARG(2));
    ARG(2) = *B(ARG(0) + 4);
    ARG(3) = (uint32_t)S16(ARG(0));
    t0 = set_reg(c, R_T0, (uint32_t)S16(ARG(0) + 2));
    t1 = set_reg(c, R_T1, *B(ARG(0) + 5));
    ARG(0) = ARG(1);
    ARG(1) = ARG(2);
    ARG(2) = ARG(3);
    ARG(3) = t0;
    t0 = set_reg(c, R_T0, t1);
    call(c, f_0880A6CC, 0x0884871Cu);
    frame_out_at(c, 0x30, 32);
}

/* (obj): shown (+1 = 1) at its owner's (+88) place moved by (-0xB0, 9), then 0x0880AEA8 (2, the 32-byte
 * record for its +32 at 0x08ACC480, 0, 7, 1) (0x30 frame). */
SFA_FUNC(08846AB0, on_owner_aea8_by_32) {
    frame_ra_in_at(c, 0x30, 32);
    ARG(1) = *W(ARG(0) + 88);
    ARG(2) = 1;
    *B(ARG(0) + 1) = 1;
    ARG(2) = (uint32_t)S16(ARG(1) + 18);
    ARG(3) = (uint32_t)S16(ARG(0) + 32);
    ARG(2) -= 0xB0;
    *H(ARG(0) + 18) = (uint16_t)ARG(2);
    ARG(1) = (uint32_t)S16(ARG(1) + 22) + 9;
    *H(ARG(0) + 22) = (uint16_t)ARG(1);
    ARG(0) = 0x08AD0000u;
    ARG(2) = ARG(3) << 5;
    ARG(1) = ARG(2) + 0x08ACC480u;
    ARG(0) = 2;
    ARG(2) = 0;
    ARG(3) = 7;
    c->r[8] = 1;
    call(c, f_0880AEA8, 0x08846B04u);
    frame_out_at(c, 0x30, 32);
}



/* (obj): every frame +136 takes the low byte of +98, and +98 eases 3 down while +94 is below 85 and 3 up
 * from 86 on; +94 counts 0..170. Only while +102 is clear. */
SFA_FUNC(08845D74, sway_98_by_94) {
    ARG(1) = (uint32_t)S16(ARG(0) + 102);
    if (ARG(1) != 0) return;
    ARG(2) = *H(ARG(0) + 98);
    ARG(1) = (uint32_t)S16(ARG(0) + 94);
    ARG(3) = ARG(2) & 0xFF;
    *B(ARG(0) + 136) = (uint8_t)ARG(3);
    ARG(3) = (int32_t)ARG(1) < 85;
    int down = ARG(3) != 0;
    ARG(3) = (int32_t)ARG(1) < 86;
    if (down) {
        ARG(2) -= 3;
        *H(ARG(0) + 98) = (uint16_t)ARG(2);
    } else {
        ARG(2) += 3;
        if (ARG(3) == 0) *H(ARG(0) + 98) = (uint16_t)ARG(2);
    }
    ARG(1) += 1;
    ARG(2) = ARG(1) << 16;
    *H(ARG(0) + 94) = (uint16_t)ARG(1);
    ARG(1) = (uint32_t)((int32_t)ARG(2) >> 16);
    ARG(1) = (int32_t)ARG(1) < 171;
    if (ARG(1) == 0) *H(ARG(0) + 94) = 0;
}

/* (obj): step (+4) one up and set up: shown (+1 = 1), +148 = 3, +86 = 0x1D, +164 = 0, +24 = 5, +9 = 3,
 * +13, +12, +38, +11, +14 cleared, +84 = 0xCD. */
SFA_FUNC(08846948, next_set_up_84_cd) {
    ARG(1) = *B(ARG(0) + 4);
    ARG(1) += 1;
    *B(ARG(0) + 4) = (uint8_t)ARG(1);
    *B(ARG(0) + 1) = 1;
    *W(ARG(0) + 148) = 3;
    *H(ARG(0) + 86) = 0x1D;
    *W(ARG(0) + 164) = 0;
    *H(ARG(0) + 24) = 5;
    *B(ARG(0) + 9) = 3;
    *B(ARG(0) + 13) = 0;
    *B(ARG(0) + 12) = 0;
    *H(ARG(0) + 38) = 0;
    *B(ARG(0) + 11) = 0;
    *B(ARG(0) + 14) = 0;
    *H(ARG(0) + 84) = 0xCD;
}



/* (obj): step (+4) one up and set up: shown (+1 = 1), +148 = 3, +86 = 0x1D, +164 = 0, +24 = 5, +9 = 3,
 * +13, +12, +38, +11 cleared, +14 = 2, +84 = 0xCE. */
SFA_FUNC(088466B0, next_set_up_84_ce) {
    ARG(1) = *B(ARG(0) + 4);
    ARG(1) += 1;
    *B(ARG(0) + 4) = (uint8_t)ARG(1);
    *B(ARG(0) + 1) = 1;
    *W(ARG(0) + 148) = 3;
    *H(ARG(0) + 86) = 0x1D;
    *W(ARG(0) + 164) = 0;
    *H(ARG(0) + 24) = 5;
    *B(ARG(0) + 9) = 3;
    *B(ARG(0) + 13) = 0;
    *B(ARG(0) + 12) = 0;
    *H(ARG(0) + 38) = 0;
    *B(ARG(0) + 11) = 0;
    *B(ARG(0) + 14) = 2;
    *H(ARG(0) + 84) = 0xCE;
}



/* (obj): +93 = whether the object at +124 is shown (+1); when it is, +36..+39 cleared, +42..+45 = 0xFF,
 * +48..+51 = 0x40 and +6, +10 from its x (+18) and y (+22). */
SFA_FUNC(08845EA8, follow_124_when_shown) {
    ARG(1) = *W(ARG(0) + 124);
    *B(ARG(0) + 93) = 0;
    ARG(2) = *B(ARG(1) + 1);
    int off = ARG(2) == 0;
    ARG(2) = 1;
    if (off) return;
    *B(ARG(0) + 93) = 1;
    for (int k = 39; k >= 36; k--) *B(ARG(0) + k) = 0;
    ARG(2) = 0xFF;
    for (int k = 45; k >= 42; k--) *B(ARG(0) + k) = 0xFF;
    ARG(3) = 0x40;
    for (int k = 51; k >= 48; k--) *B(ARG(0) + k) = 0x40;
    ARG(2) = (uint32_t)S16(ARG(1) + 18);
    *H(ARG(0) + 6) = (uint16_t)ARG(2);
    ARG(1) = (uint32_t)S16(ARG(1) + 22);
    *H(ARG(0) + 10) = (uint16_t)ARG(1);
}



/* (fighter, rec): the rec's +56 and +154 set by its +159: 5 gives (2, 1) when the fighter's +53 is 2
 * or (1, 0) when it is 1; 4 and 3 give (3, 0); 1 gives (0, 0); else nothing. */
SFA_FUNC(0882C81C, set_56_154_by_159) {
    ARG(2) = (uint32_t)S8(ARG(1) + 159);
    int five = ARG(2) == 5;
    if (five) {
        ARG(2) = (uint32_t)S8(ARG(0) + 53);
        int other = ARG(2) != 2;
        if (!other) { *H(ARG(1) + 56) = 2; *B(ARG(1) + 154) = 1; return; }
        if (ARG(2) != 1) return;
        *H(ARG(1) + 56) = 1;
        *B(ARG(1) + 154) = 0;
        return;
    }
    int four = ARG(2) == 4;
    if (four) { *H(ARG(1) + 56) = 3; *B(ARG(1) + 154) = 0; return; }
    if (ARG(2) == 3) { *H(ARG(1) + 56) = 3; *B(ARG(1) + 154) = 0; return; }
    if (ARG(2) != 1) return;
    *H(ARG(1) + 56) = 0;
    *B(ARG(1) + 154) = 0;
}



void f_08821424(Cpu *c);

/* (obj): the handler a table holds for its step (+4), called; then 0x08821424 while its player's
 * record (+78, 0x354 bytes each from 0x09524AF0) is in use (s0, s1 kept, 0x20 frame). Two copies. */
static void step_4_show_by_player_at(Cpu *c, uint32_t table, uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16]; *W(c->r[29] + 20) = c->r[17]; *W(c->r[29] + 24) = c->r[31];
    gaddr obj = ARG(0);
    c->r[16] = obj;
    c->r[17] = 0x09524AF0u + (uint32_t)((int32_t)S8(obj + 78) * 0x354);   /* its player's record */
    uint32_t handler = *W(table + ((uint32_t)*B(obj + 4) << 2));
    ARG(0) = obj; c->r[31] = b1; rt_call_indirect(c, handler);
    if (S8(c->r[17]) != 0) { ARG(0) = obj; c->r[31] = b2; f_08821424(c); }
    tail_s0_s1(c);
}

/* (rec, x): +4..+22 cleared (all but +12), x's +15 and +81 cleared, +72 and +69 cleared, +43 = 1, and
 * +41, +57 from its +53 when that is 2 or 1. */
SFA_FUNC(0882C7A8, reset_rec_by_53) {
    static const uint8_t offs[9] = { 22, 20, 18, 16, 14, 10, 8, 6, 4 };
    for (int k = 0; k < 9; k++) *H(ARG(0) + offs[k]) = 0;
    *B(ARG(1) + 15) = 0;
    *B(ARG(1) + 81) = 0;
    *B(ARG(0) + 72) = 0;
    *B(ARG(0) + 69) = 0;
    ARG(3) = 1;
    ARG(2) = (uint32_t)S8(ARG(0) + 53);
    ARG(1) = 2;
    *B(ARG(0) + 43) = 1;
    if (ARG(2) == 2) {
        *B(ARG(0) + 53) = 2;
        *B(ARG(0) + 41) = 2;
        *B(ARG(0) + 57) = 2;
        return;
    }
    if (ARG(2) != 1) return;
    *B(ARG(0) + 53) = 1;
    *B(ARG(0) + 41) = 1;
    *B(ARG(0) + 57) = 1;
}

SFA_FUNC(08846740, step_4_show_by_player_b) { step_4_show_by_player_at(c, 0x08A132A8u, 0x08846790u, 0x088467A4u); }



/* (obj): while its owner (+88) is shown (+1), it sits 0xD8 right of and 0x28 below the owner, with
 * picture +84 = 0x28 + the byte at 0x08ACCB64 for the owner's player's (+78) +1 when that player
 * record (0x354 bytes each from 0x09524AF0) is in use. */
SFA_FUNC(088457D4, beside_owner_by_player) {
    ARG(2) = *W(ARG(0) + 88);
    ARG(1) = *B(ARG(2) + 1);
    if (ARG(1) == 0) return;
    ARG(1) = (uint32_t)S8(ARG(2) + 78);
    ARG(3) = 0x354;
    { int64_t m = (int64_t)(int32_t)ARG(1) * (int32_t)ARG(3); c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32); }
    ARG(1) = 0x09524AF0u;
    ARG(3) = c->lo;
    ARG(1) = ARG(3) + ARG(1);
    ARG(3) = (uint32_t)S8(ARG(1));
    if (ARG(3) != 0) {
        ARG(1) = (uint32_t)S8(ARG(1) + 1);
        ARG(3) = 0x08ACCB64u;
        ARG(1) += ARG(3);
        ARG(1) = *B(ARG(1)) + 0x28u;
        *H(ARG(0) + 84) = (uint16_t)ARG(1);
    }
    ARG(1) = (uint32_t)S16(ARG(2) + 18) + 0xD8;
    *H(ARG(0) + 18) = (uint16_t)ARG(1);
    ARG(1) = (uint32_t)S16(ARG(2) + 22) + 0x28;
    *H(ARG(0) + 22) = (uint16_t)ARG(1);
}



void f_08848654(Cpu *c);
void f_0887C4CC(Cpu *c);

/* The end of a routine with s0, s1 kept in a 0x20 frame (s0 a menu record, s1 the buttons): on 0x80 or
 * 0x8000, +1..+3 set (4, 0, 0 when its +3 is clear, else cleared) and 0x0887C4CC (6, 0x39, 0xC0); then
 * 0x08848654 (0x08A13570, 3) and the byte at 0x08A1356D = 0x9C. */
SFA_FUNC(08848578, tail_menu_back_8654) {
    ARG(0) = c->r[17] & 0x80;
    int hit = ARG(0) != 0;
    ARG(0) = c->r[17] & 0x8000;
    if (!hit) hit = ARG(0) != 0;
    if (hit) {
        ARG(0) = *B(c->r[16] + 3);
        int clear = ARG(0) == 0;
        ARG(0) = 4;
        *B(c->r[16] + 1) = clear ? 4 : 0;
        *B(c->r[16] + 2) = 0;
        *B(c->r[16] + 3) = 0;
        ARG(0) = 6;
        ARG(1) = 0x39;
        ARG(2) = 0xC0; call(c, f_0887C4CC, 0x088485C4u);
    }
    ARG(0) = 0x08A10000u;
    ARG(1) = 3;
    ARG(0) += 0x3570; call(c, f_08848654, 0x088485D4u);
    ARG(1) = 0x08A13560u;
    ARG(0) = 0x9C;
    *B(ARG(1) + 13) = 0x9C;
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* The end of a routine with s0, s1 kept in a 0x20 frame (s0 a menu record, a1 the choice): choice 7
 * sets +1..+3 to 6, 0, 1 and choice 3 sets them to 9, 0, 0 (+22 cleared), each with 0x0887C4CC (6,
 * 0x39, 0xC0); then 0x08848654 (0x08A134E8, 9). */
SFA_FUNC(08848B78, tail_menu_choice_8654) {
    ARG(0) = 7;
    int seven = ARG(1) == 7;
    ARG(0) = 3;
    if (seven) {
        ARG(0) = 6;
        *B(c->r[16] + 1) = 6;
        ARG(0) = 1;
        *B(c->r[16] + 2) = 0;
        *B(c->r[16] + 3) = 1;
        ARG(0) = 6;
        ARG(1) = 0x39;
        ARG(2) = 0xC0; call(c, f_0887C4CC, 0x08848BA8u);
    } else {
        int three = ARG(1) == 3;
        ARG(0) = 0x08A10000u;
        if (three) {
            ARG(0) = 9;
            *B(c->r[16] + 1) = 9;
            *B(c->r[16] + 2) = 0;
            *B(c->r[16] + 3) = 0;
            *B(c->r[16] + 22) = 0;
            ARG(0) = 6;
            ARG(1) = 0x39;
            ARG(2) = 0xC0; call(c, f_0887C4CC, 0x08848BE0u);
        }
    }
    ARG(0) = 0x08A10000u;
    ARG(1) = 9;
    ARG(0) += 0x34E8; call(c, f_08848654, 0x08848BF0u);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}



/* (menu): +128 one up, +93 = 1, +55 = mode, +56, +1, +3, +12, +24 and the rows at +36, +42, +48 cleared,
 * +98 = 0xFF, +136 = 0x80, +14 = 0x60 and +26 = 0x10 (leaf). Two copies. */
static void menu_reset_rows_at(Cpu *c, uint32_t mode) {
    ARG(1) = *B(ARG(0) + 128) + 1u;
    ARG(2) = 1;
    *B(ARG(0) + 128) = (uint8_t)ARG(1);
    ARG(1) = mode;
    *B(ARG(0) + 93) = 1;
    *B(ARG(0) + 55) = (uint8_t)mode;
    *B(ARG(0) + 56) = 0;
    *B(ARG(0) + 1) = 0;
    *B(ARG(0) + 3) = 0;
    *H(ARG(0) + 12) = 0;
    *H(ARG(0) + 24) = 0;
    for (int k = 0; k < 4; k++) {
        *B(ARG(0) + 36 + k) = 0;
        *B(ARG(0) + 42 + k) = 0;
        *B(ARG(0) + 48 + k) = 0;
    }
    ARG(1) = 0xFF;
    ARG(2) = 0x80;
    *H(ARG(0) + 98) = 0xFF;
    ARG(1) = 0x60;
    *B(ARG(0) + 136) = 0x80;
    ARG(2) = 0x10;
    *H(ARG(0) + 14) = 0x60;
    *H(ARG(0) + 26) = 0x10;
}

SFA_FUNC(088458B0, menu_reset_rows_6) { menu_reset_rows_at(c, 6); }

SFA_FUNC(08845BEC, menu_reset_rows_5) { menu_reset_rows_at(c, 5); }

/* (obj): +4 one up, +14, +9, +1, +11 cleared, +12 = 1, +13 = 0x11, +24 = 7, +86 = 0x1C, +148 = 3, +164
 * cleared, and placed at (0xC0, 0x38) with +84 = 0x27, or (0xC0, 0x2C) with +84 = 8 when its +76 is set
 * (leaf). */
SFA_FUNC(088465E0, place_menu_obj_by_76) {
    ARG(1) = *B(ARG(0) + 4);
    *B(ARG(0) + 14) = 0;
    ARG(1) += 1;
    *B(ARG(0) + 4) = (uint8_t)ARG(1);
    *B(ARG(0) + 9) = 0;
    *B(ARG(0) + 1) = 0;
    ARG(2) = 0x11;
    *B(ARG(0) + 12) = 1;
    *B(ARG(0) + 13) = 0x11;
    *B(ARG(0) + 11) = 0;
    ARG(2) = 0x1C;
    *H(ARG(0) + 24) = 7;
    *H(ARG(0) + 86) = 0x1C;
    *W(ARG(0) + 148) = 3;
    ARG(2) = (uint32_t)S8(ARG(0) + 76);
    *W(ARG(0) + 164) = 0;
    int set = ARG(2) != 0;
    *H(ARG(0) + 18) = 0xC0;
    if (set) {

        *H(ARG(0) + 22) = 0x2C;
        *H(ARG(0) + 84) = 8;
    } else {

        *H(ARG(0) + 22) = 0x38;
        *H(ARG(0) + 84) = 0x27;
    }
}



/* (menu): +128 one up, +93 = 1, +55 = 5, +56, +1, +3 cleared, +136 = 0x80, the rows at +36 and +48 set to
 * 0x80 and at +42 cleared, +12 and +24 cleared and +14, +26, +6, +10 set (leaf). Two copies. */
static void menu_rows_80_at(Cpu *c, uint32_t v14, uint32_t v26, uint32_t v6, uint32_t v10) {
    ARG(1) = *B(ARG(0) + 128) + 1u;
    ARG(2) = 1;
    *B(ARG(0) + 128) = (uint8_t)ARG(1);
    ARG(1) = 5;
    *B(ARG(0) + 93) = 1;
    *B(ARG(0) + 55) = 5;
    *B(ARG(0) + 56) = 0;
    *B(ARG(0) + 1) = 0;
    ARG(1) = 0x80;
    *B(ARG(0) + 3) = 0;
    *B(ARG(0) + 136) = 0x80;
    for (int k = 3; k >= 0; k--) *B(ARG(0) + 36 + k) = 0x80;
    for (int k = 3; k >= 0; k--) *B(ARG(0) + 42 + k) = 0;
    for (int k = 3; k >= 0; k--) *B(ARG(0) + 48 + k) = 0x80;
    *H(ARG(0) + 12) = 0;
    ARG(1) = v14;
    *H(ARG(0) + 24) = 0;
    ARG(2) = v26;
    *H(ARG(0) + 14) = (uint16_t)v14;
    ARG(1) = v6;
    *H(ARG(0) + 26) = (uint16_t)v26;
    ARG(2) = v10;
    *H(ARG(0) + 6) = (uint16_t)v6;
    *H(ARG(0) + 10) = (uint16_t)v10;
}

SFA_FUNC(08845F44, menu_rows_80_a) { menu_rows_80_at(c, 0x128, 0x28, 0x2C, 0x54); }

SFA_FUNC(0884600C, menu_rows_80_b) { menu_rows_80_at(c, 0x170, 0x40, 0x8, 0x50); }



void f_08821F9C(Cpu *c);
void f_0882E264(Cpu *c);

/* (effect): +128 one up, +93, +89, +137 and +56 = 1, +3 and +88 cleared, kind 6 (+55), at (0, 9) (+6,
 * +10), +12 and +24 cleared, +14 = 0x280, +26 = 0x20, +136 = 0xC0, the bytes +36..+39 and +42..+45 =
 * 0x76 and +48..+51 = 0xBC. */
SFA_FUNC(08845968, effect_6_76_bc) {
    ARG(1) = *B(ARG(0) + 128) + 1u;
    ARG(2) = 1;
    *B(ARG(0) + 128) = (uint8_t)ARG(1);
    *B(ARG(0) + 93) = 1;
    *B(ARG(0) + 3) = 0;
    *B(ARG(0) + 89) = 1;
    *B(ARG(0) + 137) = 1;
    *B(ARG(0) + 88) = 0;
    *B(ARG(0) + 55) = 6;
    *H(ARG(0) + 6) = 0;
    *H(ARG(0) + 10) = 9;
    *H(ARG(0) + 24) = 0;
    *H(ARG(0) + 12) = 0;
    ARG(3) = 0x20;
    *H(ARG(0) + 14) = 0x280;
    *H(ARG(0) + 26) = 0x20;
    *B(ARG(0) + 56) = 1;
    ARG(2) = 0x76;
    *B(ARG(0) + 136) = 0xC0;
    for (int k = 3; k >= 0; k--) *B(ARG(0) + 36 + k) = 0x76;
    for (int k = 3; k >= 0; k--) *B(ARG(0) + 42 + k) = 0x76;
    ARG(1) = 0xBC;
    for (int k = 3; k >= 0; k--) *B(ARG(0) + 48 + k) = 0xBC;
}

/* (effect): +128 one up, +93 = 1, kind 5 (+55), +56, +1 and +3 cleared, +12, +24 and the bytes +36..+39,
 * +42..+45, +48..+51 cleared, +98 = 0xFF, +136 = 0x80, +14 = 0x60, +26 = 0x10, and at the x (+18) and y
 * (+22) of its owner (+124) (+6, +10). */
SFA_FUNC(08845E10, effect_5_at_owner) {
    ARG(1) = *B(ARG(0) + 128) + 1u;
    ARG(2) = *W(ARG(0) + 124);
    *B(ARG(0) + 128) = (uint8_t)ARG(1);
    *B(ARG(0) + 93) = 1;
    *B(ARG(0) + 55) = 5;
    *B(ARG(0) + 56) = 0;
    *B(ARG(0) + 1) = 0;
    *B(ARG(0) + 3) = 0;
    *H(ARG(0) + 12) = 0;
    *H(ARG(0) + 24) = 0;
    for (int k = 3; k >= 0; k--) *B(ARG(0) + 36 + k) = 0;
    for (int k = 3; k >= 0; k--) *B(ARG(0) + 42 + k) = 0;
    for (int k = 3; k >= 0; k--) *B(ARG(0) + 48 + k) = 0;
    *H(ARG(0) + 98) = 0xFF;
    *B(ARG(0) + 136) = 0x80;
    *H(ARG(0) + 14) = 0x60;
    ARG(3) = 0x10;
    *H(ARG(0) + 26) = 0x10;
    *H(ARG(0) + 6) = *H(ARG(2) + 18);
    ARG(1) = (uint32_t)S16(ARG(2) + 22);
    *H(ARG(0) + 10) = (uint16_t)ARG(1);
}

/* (): the round's halves at 0x08E75910 (+0..+22) cleared, the bytes +15 and +81 at 0x092E1228 and +72,
 * +69, +89, +90, +57 of the round cleared, +43 = 1, +41 its +53, both fighters' +424 cleared, then
 * 0x08821F9C (the second fighter) and 0x0882E264 (0) (0x20 frame). */
SFA_FUNC(08848438, round_reset_1f9c_e264) {
    frame_ra_in(c);
    ARG(0) = 0x08E75910u;
    static const uint8_t hs[11] = { 22, 20, 18, 16, 10, 8, 6, 4, 14, 2, 0 };
    for (int k = 0; k < 11; k++) *H(ARG(0) + hs[k]) = 0;
    ARG(1) = 0x092E1228u;
    *B(ARG(1) + 15) = 0;
    *B(ARG(1) + 81) = 0;
    *B(ARG(0) + 72) = 0;
    *B(ARG(0) + 69) = 0;
    *B(ARG(0) + 43) = 1;
    *B(ARG(0) + 89) = 0;
    ARG(1) = (uint32_t)S8(ARG(0) + 53);
    *B(ARG(0) + 90) = 0;
    *B(ARG(0) + 57) = 0;
    *B(ARG(0) + 41) = (uint8_t)ARG(1);
    *H(0x092E3EA0u + 424) = 0;
    ARG(0) = 0x092E4338u;
    *H(ARG(0) + 424) = 0; call(c, f_08821F9C, 0x088484C4u);
    ARG(0) = 0; call(c, f_0882E264, 0x088484CCu);
    frame_out(c);
}



void f_0880AEA8(Cpu *c);

/* (effect): +4 one up, +1 = 1, +14, +9 and +11 cleared, +24 = 6, +12 = 1, +13 = 3, +86 = 0x21, +148 = 3,
 * +84 the byte at 0x08ACCB64 for the second byte of its owner's (+88) side block (+78, 0x354 bytes each
 * at 0x09524AF0) + 0x28, and placed 0xD8 right of and 0x28 below the owner (leaf). */
SFA_FUNC(08845734, effect_by_owner_side_cb64) {
    ARG(1) = *W(ARG(0) + 88);
    ARG(2) = 0x354;
    ARG(3) = (uint32_t)S8(ARG(1) + 78);
    c->r[8] = *B(ARG(0) + 4);
    { int64_t m = (int64_t)(int32_t)ARG(3) * (int32_t)ARG(2); c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32); }
    ARG(2) = c->r[8] + 1;
    *B(ARG(0) + 4) = (uint8_t)ARG(2);
    *B(ARG(0) + 1) = 1;
    *B(ARG(0) + 14) = 0;
    *B(ARG(0) + 9) = 0;
    *H(ARG(0) + 24) = 6;
    *B(ARG(0) + 11) = 0;
    *B(ARG(0) + 12) = 1;
    *B(ARG(0) + 13) = 3;
    *H(ARG(0) + 86) = 0x21;
    ARG(3) = 3;
    *W(ARG(0) + 148) = 3;
    ARG(2) = 0x09524AF0u;
    ARG(3) = c->lo;
    ARG(2) = ARG(3) + ARG(2);
    ARG(2) = (uint32_t)S8(ARG(2) + 1);
    ARG(3) = 0x08ACCB64u;
    ARG(2) = *B(ARG(2) + ARG(3)) + 0x28u;
    *H(ARG(0) + 84) = (uint16_t)ARG(2);
    ARG(2) = (uint32_t)S16(ARG(1) + 18) + 0xD8;
    *H(ARG(0) + 18) = (uint16_t)ARG(2);
    ARG(1) = (uint32_t)S16(ARG(1) + 22) + 0x28;
    *H(ARG(0) + 22) = (uint16_t)ARG(1);
}

/* (effect): with +94 clear y (+10) the half for its owner's (+124) +9 at 0x08A13124; +93 = 1 when the
 * owner's +1 and +2 are (3, 1), (3, 3), or (4, 1) with its +12 at -1, else cleared (leaf). */
SFA_FUNC(088461C0, effect_93_by_owner_state) {
    uint32_t t0 = get_reg(c, R_T0), t1 = get_reg(c, R_T1);
    ARG(3) = *W(ARG(0) + 124);
    ARG(2) = (uint32_t)S16(ARG(0) + 94);
    ARG(1) = 3;
    if (ARG(2) == 0) {
        ARG(2) = (uint32_t)S8(ARG(3) + 9);
        t0 = set_reg(c, R_T0, 0x08A13124u);
        ARG(2) = (uint32_t)S16(ARG(2) + ARG(2) + t0);
        *H(ARG(0) + 10) = (uint16_t)ARG(2);
    }
    *B(ARG(0) + 93) = 0;
    ARG(2) = (uint32_t)S8(ARG(3) + 1);
    if (ARG(2) == ARG(1)) {
        t0 = set_reg(c, R_T0, (uint32_t)S8(ARG(3) + 2));
        t1 = set_reg(c, R_T1, 1);
        if (t0 == t1) {
            ARG(2) = 1;
            *B(ARG(0) + 93) = 1;
            ARG(2) = (uint32_t)S8(ARG(3) + 1);
        }
    }
    if (ARG(2) != ARG(1)) {
        ARG(1) = 4;
    } else {
        t0 = set_reg(c, R_T0, (uint32_t)S8(ARG(3) + 2));
        int other = t0 != ARG(1);
        ARG(1) = 4;
        if (!other) {
            ARG(1) = 1;
            *B(ARG(0) + 93) = 1;
            ARG(2) = (uint32_t)S8(ARG(3) + 1);
            ARG(1) = 4;
        }
    }
    if (ARG(2) != ARG(1)) return;
    ARG(1) = (uint32_t)S8(ARG(3) + 2);
    ARG(2) = 1;
    if (ARG(1) != ARG(2)) return;
    ARG(1) = (uint32_t)S8(ARG(3) + 12);
    ARG(2) = 0xFFFFFFFFu;
    int other = ARG(1) != ARG(2);
    if (other) return;
    *B(ARG(0) + 93) = 1;
}

/* The same as 0x08844D18 with +86 = 0x1D, +24 = 5 and +84 from 0x08ACCBB8 + 0x77 (0x30 frame). */
SFA_FUNC(088467B8, effect_palette_by_32_aea8_b) {
    frame_ra_in_at(c, 0x30, 32);
    ARG(1) = *B(ARG(0) + 4) + 1u;
    ARG(2) = 1;
    *B(ARG(0) + 4) = (uint8_t)ARG(1);
    ARG(1) = 3;
    *B(ARG(0) + 1) = 1;
    ARG(2) = 0x1D;
    *W(ARG(0) + 148) = 3;
    *H(ARG(0) + 86) = 0x1D;
    ARG(1) = 5;
    *W(ARG(0) + 164) = 0;
    *H(ARG(0) + 24) = 5;
    *B(ARG(0) + 9) = 0;
    ARG(1) = 2;
    ARG(3) = (uint32_t)S8(ARG(0) + 78);
    *B(ARG(0) + 14) = 2;
    ARG(1) = 1;
    *B(ARG(0) + 11) = 0;
    *B(ARG(0) + 12) = 1;
    ARG(1) = (uint32_t)S16(ARG(0) + 32);
    ARG(3) += 4;
    ARG(2) = 0x08ACCBB8u;
    *B(ARG(0) + 13) = (uint8_t)ARG(3);
    ARG(2) = ARG(1) + ARG(2);
    ARG(2) = *B(ARG(2)) + 0x77u;
    *H(ARG(0) + 84) = (uint16_t)ARG(2);
    ARG(1) = (ARG(1) << 5) + 0x08ACC480u;
    ARG(0) = 2;
    ARG(2) = 0;
    ARG(4) = 1; call(c, f_0880AEA8, 0x08846850u);
    frame_out_at(c, 0x30, 32);
}

/* The same as 0x08844DBC with x 0x53 from the owner and +84 from 0x08ACCBB8 + 0x77 (0x30 frame). */
SFA_FUNC(0884685C, effect_by_side_block_aea8_b) {
    uint32_t t0 = get_reg(c, R_T0);
    frame_ra_in_at(c, 0x30, 32);
    t0 = get_reg(c, R_T0);
    ARG(2) = (uint32_t)S8(ARG(0) + 78);
    ARG(1) = 0x354;
    { int64_t m = (int64_t)(int32_t)ARG(2) * (int32_t)ARG(1); c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32); }
    ARG(1) = 0x09524AF0u;
    ARG(3) = *W(ARG(0) + 88);
    t0 = set_reg(c, R_T0, c->lo);
    *B(ARG(0) + 1) = 0;
    ARG(1) = t0 + ARG(1);
    t0 = set_reg(c, R_T0, (uint32_t)S8(ARG(1)));
    int none = t0 == 0;
    t0 = set_reg(c, R_T0, 1);
    if (!none) {
        *B(ARG(0) + 1) = 1;
        t0 = set_reg(c, R_T0, (uint32_t)S16(ARG(3) + 18) + 0x53);
        *H(ARG(0) + 18) = (uint16_t)t0;
        ARG(3) = (uint32_t)S16(ARG(3) + 22) + 9;
        t0 = set_reg(c, R_T0, 0x08AD0000u);
        *H(ARG(0) + 22) = (uint16_t)ARG(3);
        ARG(3) = (uint32_t)S8(ARG(1) + 1);
        t0 = set_reg(c, R_T0, 0x08ACCBB8u);
        ARG(3) = *B(ARG(3) + t0) + 0x77u;
        t0 = set_reg(c, R_T0, 0x08AD0000u);
        *H(ARG(0) + 84) = (uint16_t)ARG(3);
        ARG(0) = (uint32_t)S8(ARG(1) + 1);
        ARG(1) = 0x08ACC480u;
        ARG(0) <<= 5;
        ARG(1) = ARG(0) + ARG(1);
        ARG(3) = ARG(2) + 4;
        ARG(0) = 2;
        ARG(2) = 0;
        t0 = set_reg(c, R_T0, 1); call(c, f_0880AEA8, 0x088468F4u);
    }
    frame_out_at(c, 0x30, 32);
}



void f_088BAC18(Cpu *c);

/* The tail of a fighter's input check (s0 the fighter): the first of four moves that 0x08867708 finds
 * (fighter, its input slot, kind) and whose own check answers; then a fifth check after 0x0886A264 and
 * a sixth after 0x0886A2D8; then the caller's s0 and ra back and its 0x20 frame gone. Two copies. */
typedef struct {
    uint32_t off[4], kind[4];
    void (*try_[6])(Cpu *);
    uint32_t ra[12];
} InputTail;

/* (effect): with its side +102 (0x354-byte blocks at 0x09524AF0) nonzero, +136 = 0xB8 when the block's
 * +58 is set, else 0x50; with side 0, 0x088BAC18, +136 halved, then with +58 set +136 0x50 more and kind
 * 7, 7 (+55, +56), else 6, 4 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(08845B08, effect_136_by_side_58) {
    frame_s0_s1_save(c);
    gaddr o, p;
    ARG(1) = (uint32_t)S16(ARG(0) + 102);
    ARG(2) = 0x354;
    { int64_t m = (int64_t)(int32_t)ARG(1) * (int32_t)ARG(2); c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32); }
    ARG(2) = 0x09520000u;
    o = ARG(0);
    p = 0x09524AF0u;
    ARG(0) = c->lo;
    p = ARG(0) + p;
    if (ARG(1) != 0) {
        ARG(0) = (uint32_t)S8(p + 58);
        int none = ARG(0) == 0;
        ARG(0) = 0x50;
        if (!none) ARG(0) = 0xB8;
        *B(o + 136) = (uint8_t)ARG(0);
        tail_s0_s1(c); return;
    }
    ARG(0) = o; call(c, f_088BAC18, 0x08845B44u);
    ARG(0) = (uint32_t)*B(o + 136) >> 1;
    *B(o + 136) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)S8(p + 58);
    int none = ARG(0) == 0;
    ARG(0) = 6;
    if (!none) {
        ARG(0) = *B(o + 136) + 0x50u;
        ARG(1) = 7;
        *B(o + 136) = (uint8_t)ARG(0);
        *B(o + 55) = 7;
        *B(o + 56) = 7;
    } else {
        ARG(1) = 4;
        *B(o + 55) = 6;
        *B(o + 56) = 4;
    }
    tail_s0_s1(c);
}



/* (round side): the fighter for its +53 (1: 0x092E3EA0, 2: 0x092E4338; any other value is used as the
 * address itself, as the original does) reset for a new round: +356, +451, +374, +373, +424, +412,
 * +336 and +341 cleared, +426, +404 halves and +400, +352 words cleared, +338 its +448, +386 its +450,
 * +420 = 0x90, +340 = 2, and +373 = -1 when its +438 is 4 (leaf). */
SFA_FUNC(0882C6FC, reset_side_fighter) {
    ARG(1) = (uint32_t)S8(ARG(0) + 53);
    ARG(2) = 1;
    ARG(0) = 2;
    if (ARG(1) == ARG(2)) ARG(1) = 0x092E3EA0u;
    else if (ARG(1) == ARG(0)) ARG(1) = 0x092E4338u;
    ARG(2) = 0;
    *B(ARG(1) + 356) = 0;
    *B(ARG(1) + 451) = 0;
    *H(ARG(1) + 426) = 0;
    ARG(3) = 0;
    *B(ARG(1) + 374) = 0;
    *B(ARG(1) + 373) = 0;
    *H(ARG(1) + 404) = 0;
    ARG(3) = (uint32_t)S8(ARG(1) + 448);
    *W(ARG(1) + 400) = 0;
    *W(ARG(1) + 352) = 0;
    ARG(2) = (uint32_t)S8(ARG(1) + 450);
    *B(ARG(1) + 338) = (uint8_t)ARG(3);
    *B(ARG(1) + 386) = (uint8_t)ARG(2);
    *H(ARG(1) + 420) = 0x90;
    *H(ARG(1) + 424) = 0;
    *B(ARG(1) + 412) = 0;
    *B(ARG(1) + 336) = 0;
    *B(ARG(1) + 340) = 2;
    ARG(0) = (uint32_t)S8(ARG(1) + 438);
    ARG(2) = 4;
    *B(ARG(1) + 341) = 0;
    if (ARG(0) == ARG(2)) {
        *B(ARG(1) + 373) = 0xFF;
    }
}



void f_0880AEA8(Cpu *c);

/* (effect): +4 one up, +1 = 1, +148 = 3, +86 = 0x1D, +164, +9, +14 and +11 cleared, +24 = 5, +12 = 1, +13 =
 * 7, placed 0xB0 left of and 9 below its owner (+88), +84 the byte for its +32 at 0x08ACCBB8 + 0x77 and
 * 0x0880AEA8 (2, the 0x20 bytes for +32 at 0x08ACC480, 0, its +78 + 4, 1) (0x30 frame). */
SFA_FUNC(088469F0, effect_palette_by_owner_32) {
    frame_ra_in_at(c, 0x30, 32);
    ARG(1) = *B(ARG(0) + 4);
    ARG(2) = *W(ARG(0) + 88);
    ARG(1) += 1;
    ARG(3) = 1;
    *B(ARG(0) + 4) = (uint8_t)ARG(1);
    ARG(1) = 3;
    *B(ARG(0) + 1) = 1;
    ARG(3) = 0x1D;
    *W(ARG(0) + 148) = 3;
    *H(ARG(0) + 86) = 0x1D;
    ARG(1) = 5;
    *W(ARG(0) + 164) = 0;
    *H(ARG(0) + 24) = 5;
    *B(ARG(0) + 9) = 0;
    *B(ARG(0) + 14) = 0;
    ARG(1) = 1;
    *B(ARG(0) + 11) = 0;
    ARG(3) = 7;
    *B(ARG(0) + 12) = 1;
    *B(ARG(0) + 13) = 7;
    ARG(1) = (uint32_t)S16(ARG(2) + 18);
    ARG(3) = (uint32_t)S16(ARG(0) + 32);
    ARG(1) -= 0xB0;
    *H(ARG(0) + 18) = (uint16_t)ARG(1);
    ARG(1) = (uint32_t)S16(ARG(2) + 22) + 9;
    ARG(2) = 0x08AD0000u;
    *H(ARG(0) + 22) = (uint16_t)ARG(1);
    ARG(1) = 0x08ACCBB8u;
    ARG(1) = *B(ARG(3) + ARG(1)) + 0x77u;
    *H(ARG(0) + 84) = (uint16_t)ARG(1);
    ARG(2) = ARG(3) << 5;
    ARG(1) = 0x08ACC480u;
    ARG(3) = (uint32_t)S8(ARG(0) + 78);
    ARG(1) = ARG(2) + ARG(1);
    ARG(3) += 4;
    ARG(0) = 2;
    ARG(2) = 0;
    ARG(4) = 1; call(c, f_0880AEA8, 0x08846AA4u);
    frame_out_at(c, 0x30, 32);
}



void f_08848654(Cpu *c);
void f_0887C4CC(Cpu *c);

/* (obj): +128 one up, +93 = 1, +3, +1, +12, +24 and every fade byte cleared, +55 and +56 = 7, +136 =
 * 0x50, the box from (9, entry +102 of the halves at 0x08A130B4) to (0x170, 0x1B); entry 0 instead has
 * +136 = 0x80, +98 = 0xFF, +94 cleared, +55 = 6 and +56 = 4. */
SFA_FUNC(08845A3C, panel_box_30b4) {
    *B(ARG(0) + 128) = (uint8_t)(*B(ARG(0) + 128) + 1);
    ARG(2) = 1;
    *B(ARG(0) + 93) = 1;
    *B(ARG(0) + 3) = 0;
    *B(ARG(0) + 1) = 0;
    *H(ARG(0) + 12) = 0;
    *H(ARG(0) + 24) = 0;
    for (int k = 0; k < 4; k++) {
        *B(ARG(0) + 36 + k) = 0;
        *B(ARG(0) + 42 + k) = 0;
        *B(ARG(0) + 48 + k) = 0;
    }
    *B(ARG(0) + 55) = 7;
    *B(ARG(0) + 56) = 7;
    ARG(1) = (uint32_t)S16(ARG(0) + 102);
    *B(ARG(0) + 136) = 0x50;
    *H(ARG(0) + 6) = 9;
    ARG(2) = *H(ARG(1) * 2 + 0x08A130B4u);
    *H(ARG(0) + 10) = (uint16_t)ARG(2);
    ARG(3) = 0x170;
    *H(ARG(0) + 14) = 0x170;
    ARG(2) = 0x1B;
    *H(ARG(0) + 26) = 0x1B;
    if (ARG(1) == 0) {
        *B(ARG(0) + 136) = 0x80;
        *H(ARG(0) + 98) = 0xFF;
        *H(ARG(0) + 94) = 0;
        ARG(1) = 6;
        ARG(2) = 4;
        *B(ARG(0) + 55) = 6;
        *B(ARG(0) + 56) = 4;
    }
}

/* (obj): +128 one up, +93 = 1, +3, +1, +12, +24 and every fade byte cleared, +55 = 6, +56 = 7, +136 =
 * 0x50, the box from (8, entry +102 of the halves at 0x08A130DC less 0x2C) to (0x170, 0x1B); entry 0
 * instead has +136 = 0x80, +55 = 5, +98 = 0xFF, +56 = 1 and +94 cleared. */
SFA_FUNC(08845CA4, panel_box_30dc) {
    *B(ARG(0) + 128) = (uint8_t)(*B(ARG(0) + 128) + 1);
    ARG(1) = 1;
    *B(ARG(0) + 93) = 1;
    *B(ARG(0) + 3) = 0;
    *B(ARG(0) + 1) = 0;
    *H(ARG(0) + 12) = 0;
    *H(ARG(0) + 24) = 0;
    for (int k = 0; k < 4; k++) {
        *B(ARG(0) + 36 + k) = 0;
        *B(ARG(0) + 42 + k) = 0;
        *B(ARG(0) + 48 + k) = 0;
    }
    *B(ARG(0) + 55) = 6;
    *B(ARG(0) + 56) = 7;
    ARG(3) = (uint32_t)S16(ARG(0) + 102);
    *B(ARG(0) + 136) = 0x50;
    *H(ARG(0) + 6) = 8;
    ARG(2) = *H(ARG(3) * 2 + 0x08A130DCu) - 0x2C;
    *H(ARG(0) + 10) = (uint16_t)ARG(2);
    c->r[8] = 0x170;
    *H(ARG(0) + 14) = 0x170;
    ARG(2) = 0x1B;
    *H(ARG(0) + 26) = 0x1B;
    if (ARG(3) == 0) {
        *B(ARG(0) + 136) = 0x80;
        ARG(3) = 5;
        *B(ARG(0) + 55) = 5;
        ARG(2) = 0xFF;
        *H(ARG(0) + 98) = 0xFF;
        *B(ARG(0) + 56) = 1;
        *H(ARG(0) + 94) = 0;
    }
}

/* (tail, s0 the object, a0 a choice, a1 the state): state 1 gives +23 = 1 and look 5.0.0, the choice
 * look 3.0.0, 7 look 6.0.1 and 3 look 9.0.0 with +22 cleared, each with the sound 0x0887C4CC (6, 0x39,
 * 0xC0); then 0x08848654 (0x08A134E8, 9) and the caller's s0, s1 and ra back and its 0x20 frame gone. */
SFA_FUNC(08848B0C, look_by_state_c4cc_tail) {
    ARG(2) = 1;
    int hit = 1;
    if (ARG(1) == ARG(2)) {
        *B(c->r[16] + 23) = 1;
        *B(c->r[16] + 1) = 5;
        *B(c->r[16] + 2) = 0;
        *B(c->r[16] + 3) = 0;
    } else if (ARG(1) == ARG(0)) {
        *B(c->r[16] + 1) = 3;
        *B(c->r[16] + 2) = 0;
        *B(c->r[16] + 3) = 0;
    } else if (ARG(1) == 7) {
        *B(c->r[16] + 1) = 6;
        *B(c->r[16] + 2) = 0;
        *B(c->r[16] + 3) = 1;
    } else if (ARG(1) == 3) {
        *B(c->r[16] + 1) = 9;
        *B(c->r[16] + 2) = 0;
        *B(c->r[16] + 3) = 0;
        *B(c->r[16] + 22) = 0;
    } else {
        hit = 0;
    }
    if (hit) {
        uint32_t ra = ARG(1) == 1 ? 0x08848B40u : ARG(1) == ARG(0) ? 0x08848B70u
                    : ARG(1) == 7 ? 0x08848BA8u : 0x08848BE0u;
        ARG(0) = 6;
        ARG(1) = 0x39;
        ARG(2) = 0xC0; call(c, f_0887C4CC, ra);
    }
    ARG(0) = 0x08A134E8u;
    ARG(1) = 9; call(c, f_08848654, 0x08848BF0u);
    tail_s0_s1(c);
}



void f_08848654(Cpu *c);
void f_0887C4CC(Cpu *c);

/* Two copies: the object (a0): +93 cleared; with its target's (+124) +1 set +93 = 1, the box at the target plus (dx, dy)
 * and the fades 0xFF / 0xFF / 0 with the first two rows 0x40 and none (+94 = 0) or 0, 0x20 and 0xFF. */
static void highlight_target_124_at(Cpu *c, uint32_t dx, uint32_t dy) {
    ARG(2) = *W(ARG(0) + 124);
    *B(ARG(0) + 93) = 0;
    ARG(1) = *B(ARG(2) + 1);
    ARG(3) = 1;
    if (ARG(1) == 0) return;
    ARG(1) = 0xFF;
    *B(ARG(0) + 93) = 1;
    for (int k = 0; k < 4; k++) {
        *B(ARG(0) + 36 + k) = 0xFF;
        *B(ARG(0) + 42 + k) = 0xFF;
        *B(ARG(0) + 48 + k) = 0;
    }
    ARG(3) = (uint32_t)S16(ARG(0) + 94);
    if (ARG(3) == 0) {
        for (int k = 0; k < 4; k++) {
            *B(ARG(0) + 42 + k) = 0x40;
            *B(ARG(0) + 48 + k) = 0;
        }
    } else {
        ARG(3) = 0x20;
        for (int k = 0; k < 4; k++) {
            *B(ARG(0) + 36 + k) = 0;
            *B(ARG(0) + 42 + k) = 0x20;
            *B(ARG(0) + 48 + k) = 0xFF;
        }
    }
    ARG(1) = (uint32_t)S16(ARG(2) + 18) + dx;
    *H(ARG(0) + 6) = (uint16_t)ARG(1);
    ARG(1) = (uint32_t)S16(ARG(2) + 22) + dy;
    *H(ARG(0) + 10) = (uint16_t)ARG(1);
}

/* (obj, buttons): left / right (0xC) flip +3 with the sound 0x38; 0x100 resets the look (+1..+3) with
 * the sound 0x2F; 0x80 or 0x8000 picks (look 4.0.0 from +3 = 0, else 0.0.0) with the sound 0x39, all by
 * 0x0887C4CC (6, _, 0xC0); then 0x08848654 (0x08A13570, 3) and +13 of 0x08A13560 = 0x9C (s0, s1 kept,
 * 0x20 frame). */
SFA_FUNC(0884850C, toggle_by_buttons_c4cc) {
    frame_alloc(c, 0x20);
    frame_keep_s(c, 20, 1);
    set_s(c, 1, ARG(1) & 0xFFFF);
    ARG(1) = get_s(c, 1) & 0xC;
    frame_keep_s(c, 16, 0);
    frame_keep_ra(c, 24);
    set_s(c, 0, ARG(0));
    if (ARG(1) != 0) {
        ARG(1) = *B(get_s(c, 0) + 3) ^ 1;
        ARG(0) = 6;
        *B(get_s(c, 0) + 3) = (uint8_t)ARG(1);
        ARG(1) = 0x38;
        ARG(2) = 0xC0; call(c, f_0887C4CC, 0x08848548u);
    }
    ARG(0) = get_s(c, 1) & 0x100;
    if (ARG(0) != 0) {
        *B(get_s(c, 0) + 1) = 0;
        *B(get_s(c, 0) + 2) = 0;
        *B(get_s(c, 0) + 3) = 0;
        ARG(0) = 6;
        ARG(1) = 0x2F;
        ARG(2) = 0xC0; call(c, f_0887C4CC, 0x08848570u);
    } else {
        ARG(0) = get_s(c, 1) & 0x80;
        int pick = ARG(0) != 0;
        ARG(0) = get_s(c, 1) & 0x8000;
        if (!pick) pick = ARG(0) != 0;
        if (pick) {
            ARG(0) = *B(get_s(c, 0) + 3);
            int zero = ARG(0) == 0;
            ARG(0) = 4;
            *B(get_s(c, 0) + 1) = zero ? 4 : 0;
            *B(get_s(c, 0) + 2) = 0;
            *B(get_s(c, 0) + 3) = 0;
            ARG(0) = 6;
            ARG(1) = 0x39;
            ARG(2) = 0xC0; call(c, f_0887C4CC, 0x088485C4u);
        }
    }
    ARG(0) = 0x08A13570u;
    ARG(1) = 3; call(c, f_08848654, 0x088485D4u);
    ARG(1) = 0x08A13560u;
    ARG(0) = 0x9C;
    *B(ARG(1) + 13) = 0x9C;
    tail_s0_s1(c);
}

/* (obj): its target highlighted with the box at (0xA1, 0x3C) from it. */
SFA_FUNC(0884629C, highlight_target_124) {
    highlight_target_124_at(c, 0xA1, 0x3C);
}

/* (obj): its target highlighted with the box at (0xA0, 0x10) from it. */
SFA_FUNC(08846374, highlight_target_124_b) {
    highlight_target_124_at(c, 0xA0, 0x10);
}



void f_08834FF0(Cpu *c);
void f_0887C4CC(Cpu *c);

/* (tail, s0 the menu, s1 and s2 for its draw, a0 the buttons): 0x80 confirms (+0 one up, +1 cleared, +9
 * the choice +8, +8 then 1 when it was 2, else 0) with the sound 0x39 and returns; 8 moves +8 down and 4
 * up (wrapping in 0..2) with the sound 0x38; then 0x08834FF0 (s2, s1, menu, 0); then the caller's s0..s2
 * and ra back and its 0x50 frame gone. */
SFA_FUNC(08834C00, menu_three_choices_tail) {
    uint32_t keys = ARG(0);
    ARG(1) = keys & 0x80;
    int ok = ARG(1) != 0;
    ARG(1) = keys & 8;
    if (ok) {
        *B(c->r[16]) = (uint8_t)(*B(c->r[16]) + 1);
        ARG(1) = *B(c->r[16] + 8);
        *B(c->r[16] + 1) = 0;
        ARG(0) = 2;
        *B(c->r[16] + 9) = (uint8_t)ARG(1);
        if (ARG(1) == ARG(0)) { ARG(0) = 1; *B(c->r[16] + 8) = 1; }
        else *B(c->r[16] + 8) = 0;
        ARG(0) = 6;
        ARG(1) = 0x39;
        ARG(2) = 0xC0; call(c, f_0887C4CC, 0x08834C4Cu);
    } else {
        int up = ARG(1) != 0;
        ARG(0) = keys & 4;
        if (up) {
            ARG(0) = 6;
            ARG(1) = 0x38;
            ARG(2) = 0xC0; call(c, f_0887C4CC, 0x08834C7Cu);
            ARG(0) = *B(c->r[16] + 8);
            if (ARG(0) != 0) { ARG(0) -= 1; *B(c->r[16] + 8) = (uint8_t)ARG(0); }
            else { ARG(0) = 2; *B(c->r[16] + 8) = 2; }
        } else if (ARG(0) != 0) {
            ARG(0) = 6;
            ARG(1) = 0x38;
            ARG(2) = 0xC0; call(c, f_0887C4CC, 0x08834CB4u);
            ARG(0) = *B(c->r[16] + 8) + 1;
            ARG(1) = 3;
            *B(c->r[16] + 8) = (uint8_t)ARG(0);
            ARG(0) &= 0xFF;
            if (ARG(0) == ARG(1)) *B(c->r[16] + 8) = 0;
        }
        ARG(0) = c->r[18];
        ARG(1) = c->r[17];
        ARG(2) = c->r[16];
        ARG(3) = 0; call(c, f_08834FF0, 0x08834CE8u);
    }
    c->r[16] = *W(c->r[29] + 60);
    c->r[17] = *W(c->r[29] + 64);
    c->r[18] = *W(c->r[29] + 68);
    c->r[31] = *W(c->r[29] + 72);
    c->r[29] += 0x50;
}

/* (obj): +128 one up, +93, +56, +1, +3, +12 and +24 cleared, +55 = 7, +136 = 0x80; with +94 clear the
 * box (0xA8, 0x8C)-(0x30, 0x10) and fades 0x76 / 0x76 / 0xBC, else (0x98, 0x98)-(0x50, 0x38) and 0x80 /
 * 0 / 0x80. */
SFA_FUNC(088460D4, panel_box_by_94) {
    *B(ARG(0) + 128) = (uint8_t)(*B(ARG(0) + 128) + 1);
    *B(ARG(0) + 93) = 0;
    *B(ARG(0) + 55) = 7;
    *B(ARG(0) + 56) = 0;
    *B(ARG(0) + 1) = 0;
    ARG(1) = 0x80;
    *B(ARG(0) + 3) = 0;
    *B(ARG(0) + 136) = 0x80;
    *H(ARG(0) + 12) = 0;
    ARG(2) = (uint32_t)S16(ARG(0) + 94);
    *H(ARG(0) + 24) = 0;
    if (ARG(2) == 0) {
        for (int k = 0; k < 4; k++) {
            *B(ARG(0) + 36 + k) = 0x76;
            *B(ARG(0) + 42 + k) = 0x76;
            *B(ARG(0) + 48 + k) = 0xBC;
        }
        *H(ARG(0) + 14) = 0x30;
        *H(ARG(0) + 26) = 0x10;
        *H(ARG(0) + 6) = 0xA8;
        *H(ARG(0) + 10) = 0x8C;
        ARG(1) = 0xA8;
        ARG(2) = 0x8C;
        return;
    }
    for (int k = 0; k < 4; k++) {
        *B(ARG(0) + 36 + k) = 0x80;
        *B(ARG(0) + 42 + k) = 0;
        *B(ARG(0) + 48 + k) = 0x80;
    }
    *H(ARG(0) + 14) = 0x50;
    *H(ARG(0) + 26) = 0x38;
    *H(ARG(0) + 6) = 0x98;
    *H(ARG(0) + 10) = 0x98;
    ARG(1) = 0x38;
    ARG(2) = 0x98;
}



void f_0880A6CC(Cpu *c);
void f_08848654(Cpu *c);
void f_0887C4CC(Cpu *c);

/* (tail, a0 a choice, a1 the picked item, s0 the menu): the menu's next page (+1) for items 4 (2, +22
 * clear, +27 from +48 of 0x08E75910), 1 (5, +23 set), a0 (3), 7 (6, +3 set) and 3 (9, +22 clear), each
 * with sound 0x39 (0x0887C4CC); then 0x08848654 (0x08A134E8, 9) and s0, s1 and ra back from +16 and the
 * 0x20 frame gone. */
SFA_FUNC(08848AC4, menu_pick_tail) {
    static const uint32_t ra[5] = { 0x08848B04u, 0x08848B40u, 0x08848B70u, 0x08848BA8u, 0x08848BE0u };
    int k = -1;
    if (ARG(1) == 4) k = 0;
    else if (ARG(1) == 1) k = 1;
    else if (ARG(1) == ARG(0)) k = 2;
    else if (ARG(1) == 7) k = 3;
    else if (ARG(1) == 3) k = 4;
    ARG(2) = 1;
    if (k >= 0) {
        static const uint8_t page[5] = { 2, 5, 3, 6, 9 };
        *B(c->r[16] + 1) = page[k];
        *B(c->r[16] + 2) = 0;
        *B(c->r[16] + 3) = k == 3 ? 1 : 0;
        if (k == 0 || k == 4) *B(c->r[16] + 22) = 0;
        if (k == 0) *B(c->r[16] + 27) = (uint8_t)S8(0x08E75910u + 48);
        if (k == 1) *B(c->r[16] + 23) = 1;
        ARG(0) = 6; ARG(1) = 0x39; ARG(2) = 0xC0;
        call(c, f_0887C4CC, ra[k]);
    }
    ARG(0) = 0x08A134E8u; ARG(1) = 9;
    call(c, f_08848654, 0x08848BF0u);
    tail_s0_s1(c);
}

/* (tail, a0 the step, s0 the menu, s1 the state, s2 the line): line 1 moves the +45 setting by the step
 * (wrapped to -7..7 after +8) with sound 0x38; then 0x08848654 (0x08A13690, 7) and the four values
 * 0x08A137CC (+20 bit 1), 0x08A137D4 (+45), 0x08A137F4 (+46) and 0x08A13804 (the menu's +27) drawn at
 * (0xB0, 0x40 / 0x60 / 0x70 / 0x80); then s0..s2 and ra back from +32 and the 0x30 frame gone. */
SFA_FUNC(08849624, options_values_tail) {
    if (c->r[18] == 1) {
        *B(c->r[17] + 45) = (uint8_t)((uint32_t)S8(c->r[17] + 45) + ARG(0));
        *B(c->r[17] + 45) = (uint8_t)((uint32_t)S8(c->r[17] + 45) + 8);
        ARG(0) = (uint32_t)S8(c->r[17] + 45);
        ARG(0) = (int32_t)ARG(0) >= 0 ? ARG(0) & 7 : 0 - ((0 - ARG(0)) & 7);
        *B(c->r[17] + 45) = (uint8_t)ARG(0);
        ARG(0) = 6; ARG(1) = 0x38; ARG(2) = 0xC0;
        call(c, f_0887C4CC, 0x08849678u);
    }
    ARG(0) = 0x08A13690u; ARG(1) = 7;
    call(c, f_08848654, 0x08849688u);
    static const uint32_t ra[4] = { 0x088496B8u, 0x088496E4u, 0x08849710u, 0x0884973Cu };
    static const uint32_t tab[4] = { 0x08A137CCu, 0x08A137D4u, 0x08A137F4u, 0x08A13804u };
    static const uint8_t row[4] = { 0x40, 0x60, 0x70, 0x80 };
    for (int k = 0; k < 4; k++) {
        uint32_t v = k == 0 ? (*B(c->r[16] + 20) & 1)
                   : k == 1 ? (uint32_t)S8(c->r[17] + 45)
                   : k == 2 ? (uint32_t)S8(c->r[17] + 46)
                   : (uint32_t)S8(c->r[16] + 27);
        ARG(0) = *W((v << 2) + tab[k]);
        ARG(1) = 3; ARG(2) = 0xB0; ARG(3) = row[k]; c->r[8] = 3;
        call(c, f_0880A6CC, ra[k]);
    }
    c->r[16] = *W(c->r[29] + 32);
    c->r[17] = *W(c->r[29] + 36);
    c->r[18] = *W(c->r[29] + 40);
    c->r[31] = *W(c->r[29] + 44);
    c->r[29] += 0x30;
}



void f_0880A6CC(Cpu *c);
void f_08848654(Cpu *c);
void f_0887C4CC(Cpu *c);

/* The same as the end of 0x08849624 (batch 474): 0x08848654 (0x08A13690, 7) and the four values
 * 0x08A137CC (+20 bit 1), 0x08A137D4 (+45), 0x08A137F4 (+46) and 0x08A13804 (the menu's +27) drawn at
 * (0xB0, 0x40 / 0x60 / 0x70 / 0x80); then s0..s2 and ra back from +32 and the 0x30 frame gone. */
static void options_values_draw(Cpu *c) {
    static const uint32_t ra[4] = { 0x088496B8u, 0x088496E4u, 0x08849710u, 0x0884973Cu };
    static const uint32_t tab[4] = { 0x08A137CCu, 0x08A137D4u, 0x08A137F4u, 0x08A13804u };
    static const uint8_t row[4] = { 0x40, 0x60, 0x70, 0x80 };
    ARG(0) = 0x08A13690u; ARG(1) = 7;
    f_08848654(c);
    for (int k = 0; k < 4; k++) {
        uint32_t v = k == 0 ? (*B(c->r[16] + 20) & 1)
                   : k == 1 ? (uint32_t)S8(c->r[17] + 45)
                   : k == 2 ? (uint32_t)S8(c->r[17] + 46)
                   : (uint32_t)S8(c->r[16] + 27);
        ARG(0) = *W((v << 2) + tab[k]);
        ARG(1) = 3; ARG(2) = 0xB0; ARG(3) = row[k]; c->r[8] = 3;
        c->r[31] = ra[k]; f_0880A6CC(c);
    }
    c->r[16] = *W(c->r[29] + 32);
    c->r[17] = *W(c->r[29] + 36);
    c->r[18] = *W(c->r[29] + 40);
    c->r[31] = *W(c->r[29] + 44);
    c->r[29] += 0x30;
}

/* (tail, s0 the menu, s1 the state, s2 the line): line 4 resets the options (+20 bit 1 off, +45 3,
 * +46/+116 1, +48/+118/+27 0, sound 0x39, then +48 and +27 from the menu's +28 and +22 of 0x092E1228
 * from 0x08A13824); then the values drawn as 0x08849624 does. */
SFA_FUNC(08849488, options_reset_tail) {
    ARG(0) = 4;
    if (c->r[18] == ARG(0)) {
        *B(c->r[16] + 20) = (uint8_t)(*B(c->r[16] + 20) & 0xFE);
        *B(c->r[17] + 45) = 3;
        *B(c->r[17] + 116) = 1;
        *B(c->r[17] + 46) = 1;
        *B(c->r[17] + 48) = 0;
        *B(c->r[17] + 118) = 0;
        *B(c->r[16] + 27) = 0;
        ARG(0) = 6; ARG(1) = 0x39; ARG(2) = 0xC0;
        call(c, f_0887C4CC, 0x088494D4u);
        ARG(0) = (uint32_t)S8(c->r[16] + 28);
        *B(c->r[17] + 48) = (uint8_t)ARG(0);
        *B(c->r[16] + 27) = (uint8_t)ARG(0);
        *B(0x092E1228u + 22) = *B((uint32_t)S8(c->r[17] + 48) + 0x08A13824u);
    }
    options_values_draw(c);
}



void f_0880A6CC(Cpu *c);
void f_08822B88(Cpu *c);
void f_08848654(Cpu *c);
void f_0887C4CC(Cpu *c);
void f_088489A4(Cpu *c); void f_08848A2C(Cpu *c); void f_08849564(Cpu *c);

/* The options menu's end: 0x08848654 (0x08A13690, 7) and the four values drawn (0x08A137CC /
 * 0x08A137D4 / 0x08A137F4 / 0x08A13804 by +20 of s0, +45 / +46 of s1 and +27 of s0); then s0..s2 and ra
 * back from +32 and the 0x30 frame gone. */
static void options_menu_draw(Cpu *c) {
    ARG(0) = 0x08A13690u; ARG(1) = 7;
    f_08848654(c);
    ARG(0) = *W(((*B(c->r[16] + 20) & 1) << 2) + 0x08A137CCu);
    ARG(1) = 3; ARG(2) = 0xB0; ARG(3) = 0x40; c->r[8] = 3;
    f_0880A6CC(c);
    ARG(0) = *W(((uint32_t)S8(c->r[17] + 45) << 2) + 0x08A137D4u);
    ARG(1) = 3; ARG(2) = 0xB0; ARG(3) = 0x60; c->r[8] = 3;
    f_0880A6CC(c);
    ARG(0) = *W(((uint32_t)S8(c->r[17] + 46) << 2) + 0x08A137F4u);
    ARG(1) = 3; ARG(2) = 0xB0; ARG(3) = 0x70; c->r[8] = 3;
    f_0880A6CC(c);
    ARG(0) = *W(((uint32_t)S8(c->r[16] + 27) << 2) + 0x08A13804u);
    ARG(1) = 3; ARG(2) = 0xB0; ARG(3) = 0x80; c->r[8] = 3;
    f_0880A6CC(c);
    c->r[16] = *W(c->r[29] + 32);
    c->r[17] = *W(c->r[29] + 36);
    c->r[18] = *W(c->r[29] + 40);
    c->r[31] = *W(c->r[29] + 44);
    c->r[29] += 0x30;
}

/* (): r2 the character of the chosen side: the sides of 0x08A17F88 without +373 sorted by their +775
 * slot (0, 1, 2), the slot picked by +5 of 0x0950FF40 in mode 0xD of 0x08E75910 (+114), else by the
 * lowest of bits 1, 2, 4 of its +89 (side 0 otherwise); its +338. */
SFA_FUNC(088356E8, chosen_side_character) {
    uint32_t v1 = get_reg(c, R_V1), t0 = get_reg(c, R_T0), t1 = get_reg(c, R_T1), t2 = get_reg(c, R_T2), t3 = get_reg(c, R_T3), t4 = get_reg(c, R_T4), t5 = get_reg(c, R_T5), t6 = get_reg(c, R_T6);
    ARG(0) = 0x08A17F88u;
    t3 = set_reg(c, R_T3, 0x08E75910u);
    t0 = set_reg(c, R_T0, 0); ARG(3) = 0; ARG(2) = 0; ARG(1) = 0;
    t5 = set_reg(c, R_T5, 0);
    t2 = set_reg(c, R_T2, 1);
    t1 = set_reg(c, R_T1, 2);
    t4 = set_reg(c, R_T4, ARG(0));
    RETURN((uint32_t)S8(t3 + 114));
    do {
        v1 = set_reg(c, R_V1, *W(t4));
        t6 = set_reg(c, R_T6, (uint32_t)S8(v1 + 373));
        if ((int32_t)t6 <= 0) {
            v1 = set_reg(c, R_V1, (uint32_t)S8(v1 + 775));
            if (v1 == 0) ARG(3) = (uint32_t)(int32_t)(int8_t)t5;
            if (v1 == t2) ARG(2) = (uint32_t)(int32_t)(int8_t)t5;
            if (v1 == t1) ARG(1) = (uint32_t)(int32_t)(int8_t)t5;
        }
        t5 = set_reg(c, R_T5, t5 + 1);
        v1 = set_reg(c, R_V1, (int32_t)t5 < 4);
        t4 = set_reg(c, R_T4, t4 + 4);
    } while (v1 != 0);
    v1 = set_reg(c, R_V1, 0xD);
    if (RESULT == v1) {
        t3 = set_reg(c, R_T3, *B(0x0950FF40u + 5));
        if (t3 == 0) t0 = set_reg(c, R_T0, ARG(3));
        else if (t3 == t2) t0 = set_reg(c, R_T0, ARG(2));
        else if (t3 == t1) t0 = set_reg(c, R_T0, ARG(1));
    } else {
        t3 = set_reg(c, R_T3, (uint32_t)S8(t3 + 89));
        t1 = set_reg(c, R_T1, t3 & 1);
        if (t1 != 0) t0 = set_reg(c, R_T0, ARG(3));
        else {
            ARG(3) = t3 & 2;
            if (ARG(3) != 0) t0 = set_reg(c, R_T0, ARG(2));
            else {
                ARG(2) = t3 & 4;
                if (ARG(2) != 0) t0 = set_reg(c, R_T0, ARG(1));
            }
        }
    }
    ARG(1) = t0 << 2;
    ARG(0) = *W(ARG(1) + ARG(0));
    RETURN((uint32_t)S8(ARG(0) + 338));
}

/* (tail, a0 a choice, a1 the picked item, s0 the menu): item 8 is 0x08822B88 with +10 of 0x0950FF40
 * set and page 8; others as 0x08848AC4 (batch 473): pages for items 4 (2, +22 clear, +27 from +48 of
 * 0x08E75910), 1 (5, +23 set), a0 (3), 7 (6, +3 set) and 3 (9, +22 clear), each with sound 0x39; then
 * 0x08848654 (0x08A134E8, 9) and s0, s1 and ra back from +16 and the 0x20 frame gone. */
SFA_FUNC(08848A78, menu_pick_tail_8) {
    static const uint32_t ra[6] = { 0x08848ABCu, 0x08848B04u, 0x08848B40u, 0x08848B70u, 0x08848BA8u, 0x08848BE0u };
    static const uint8_t page[6] = { 8, 2, 5, 3, 6, 9 };
    int k = -1;
    if (ARG(1) == 8) {
        call(c, f_08822B88, 0x08848A8Cu);
        *B(0x0950FF40u + 10) = 1;
        k = 0;
    } else if (ARG(1) == 4) k = 1;
    else if (ARG(1) == 1) k = 2;
    else if (ARG(1) == ARG(0)) k = 3;
    else if (ARG(1) == 7) k = 4;
    else if (ARG(1) == 3) k = 5;
    ARG(2) = 1;
    if (k >= 0) {
        *B(c->r[16] + 1) = page[k];
        *B(c->r[16] + 2) = 0;
        *B(c->r[16] + 3) = k == 4 ? 1 : 0;
        if (k == 1 || k == 5) *B(c->r[16] + 22) = 0;
        if (k == 1) *B(c->r[16] + 27) = (uint8_t)S8(0x08E75910u + 48);
        if (k == 2) *B(c->r[16] + 23) = 1;
        ARG(0) = 6; ARG(1) = 0x39; ARG(2) = 0xC0;
        call(c, f_0887C4CC, ra[k]);
    }
    ARG(0) = 0x08A134E8u; ARG(1) = 9;
    call(c, f_08848654, 0x08848BF0u);
    tail_s0_s1(c);
}

/* (tail, r5 the chosen item, a0 the menu's own item, s0 the menu): the item's page (+1, +2 / +3
 * clear): 5 -> 7 and 8 -> 8 (both after 0x08822B88, +10 of 0x0950FF40 set), 4 -> 2 (+22 clear, +27
 * from +48 of 0x08E75910), 1 -> 5 (+23 set), its own -> 3, 7 -> 6 (+3 1), 3 -> 9 (+22 clear), each with
 * sound 0x39; then 0x08848654 (0x08A134E8, 9) (s0, s1 and ra kept at +16). */
SFA_FUNC(08848A2C, menu_item_page_tail) {
    ARG(2) = 5;
    uint32_t back = 0;
    if (ARG(1) == ARG(2)) {
        ARG(2) = 8;
        call(c, f_08822B88, 0x08848A40u);
        *B(0x0950FF40u + 10) = 1;
        *B(c->r[16] + 1) = 7; *B(c->r[16] + 2) = 0; *B(c->r[16] + 3) = 0;
        back = 0x08848A70u;
    } else if (ARG(1) == 8) {
        ARG(2) = 4;
        call(c, f_08822B88, 0x08848A8Cu);
        *B(0x0950FF40u + 10) = 1;
        *B(c->r[16] + 1) = 8; *B(c->r[16] + 2) = 0; *B(c->r[16] + 3) = 0;
        back = 0x08848ABCu;
    } else if (ARG(1) == 4) {
        *B(c->r[16] + 1) = 2; *B(c->r[16] + 2) = 0; *B(c->r[16] + 3) = 0;
        *B(c->r[16] + 22) = 0;
        ARG(1) = (uint32_t)S8(0x08E75910u + 48);
        *B(c->r[16] + 27) = (uint8_t)ARG(1);
        back = 0x08848B04u;
    } else if (ARG(1) == 1) {
        *B(c->r[16] + 23) = 1;
        *B(c->r[16] + 1) = 5; *B(c->r[16] + 2) = 0; *B(c->r[16] + 3) = 0;
        back = 0x08848B40u;
    } else if (ARG(1) == ARG(0)) {
        *B(c->r[16] + 1) = 3; *B(c->r[16] + 2) = 0; *B(c->r[16] + 3) = 0;
        back = 0x08848B70u;
    } else if (ARG(1) == 7) {
        *B(c->r[16] + 1) = 6; *B(c->r[16] + 2) = 0; *B(c->r[16] + 3) = 1;
        back = 0x08848BA8u;
    } else if (ARG(1) == 3) {
        *B(c->r[16] + 1) = 9; *B(c->r[16] + 2) = 0; *B(c->r[16] + 3) = 0;
        *B(c->r[16] + 22) = 0;
        back = 0x08848BE0u;
    }
    if (back != 0) {
        ARG(0) = 6; ARG(1) = 0x39; ARG(2) = 0xC0;
        call(c, f_0887C4CC, back);
    }
    ARG(0) = 0x08A134E8u; ARG(1) = 9;
    call(c, f_08848654, 0x08848BF0u);
    tail_s0_s1(c);
}

/* (tail, s1 the pad keys, s0 the menu): confirm (0x80 / 0x8000) by the menu's +21 mode: 0 page 5, 2
 * page 1 (+22 / +40 / +41 clear), others the item pages (0x08848A2C with 6); each with sound 0x39 and
 * 0x08848654 (0x08A134E8, 9) after (s0, s1 and ra back from +16). */
SFA_FUNC(088489A4, menu_confirm_tail) {
    if ((c->r[17] & 0x80) == 0 && (c->r[17] & 0x8000) == 0) {
        ARG(0) = 0x08A10000u;
    } else {
        ARG(1) = *B(c->r[16] + 21);
        ARG(0) = 6;
        if (ARG(1) == 0) {
            *B(c->r[16] + 1) = 5; *B(c->r[16] + 2) = 0; *B(c->r[16] + 3) = 0;
            ARG(0) = 6; ARG(1) = 0x39; ARG(2) = 0xC0;
            call(c, f_0887C4CC, 0x088489E4u);
        } else if (ARG(1) == 2) {
            *B(c->r[16] + 1) = 1; *B(c->r[16] + 2) = 0; *B(c->r[16] + 3) = 0;
            *B(c->r[16] + 22) = 0; *B(c->r[16] + 40) = 0; *B(c->r[16] + 41) = 0;
            ARG(0) = 6; ARG(1) = 0x39; ARG(2) = 0xC0;
            call(c, f_0887C4CC, 0x08848A24u);
        } else {
            f_08848A2C(c);
            return;
        }
    }
    ARG(0) = 0x08A134E8u; ARG(1) = 9;
    call(c, f_08848654, 0x08848BF0u);
    tail_s0_s1(c);
}

/* (tail, s0 the options menu, s1 0x08E75910, s2 the line, a0 the step +1 / -1): line 3 the CPU level
 * (+27, wrapping 0..7, +48 / +118 of the mode, +22 of 0x092E1228 from 0x08A13824), line 0 the +20
 * flag, line 1 the +45 setting (wrapping by 8), each with sound 0x38; then 0x08848654 (0x08A13690, 7)
 * and the four values drawn (0x08A137CC / 0x08A137D4 / 0x08A137F4 / 0x08A13804 by +20, +45, +46, +27)
 * (s0..s2 and ra back from +32, 0x30 frame). */
SFA_FUNC(08849564, options_line_change_tail) {
    ARG(1) = 3;
    if (c->r[18] == ARG(1)) {
        ARG(1) = (uint32_t)S8(c->r[16] + 27);
        ARG(2) = 0xFFFFFFFFu;
        ARG(0) = ARG(1) + ARG(0);
        *B(c->r[16] + 27) = (uint8_t)ARG(0);
        ARG(0) = (uint32_t)S8(c->r[16] + 27);
        ARG(1) = 8;
        if (ARG(0) == ARG(2)) {
            *B(c->r[16] + 27) = 7;
            ARG(0) = (uint32_t)S8(c->r[16] + 27);
        }
        if (ARG(0) == ARG(1)) {
            *B(c->r[16] + 27) = 0;
            ARG(0) = (uint32_t)S8(c->r[16] + 27);
        }
        *B(c->r[17] + 118) = 0;
        if (ARG(0) != 0) {
            ARG(0) = (uint32_t)S8(c->r[16] + 27);
            *B(c->r[17] + 48) = (uint8_t)ARG(0);
        } else {
            *B(c->r[17] + 48) = 0;
        }
        ARG(0) = 6; ARG(1) = 0x38; ARG(2) = 0xC0;
        call(c, f_0887C4CC, 0x088495D4u);
        ARG(0) = (uint32_t)S8(c->r[17] + 48);
        ARG(1) = 0x08A13824u;
        ARG(0) = *B(ARG(0) + ARG(1));
        ARG(1) = 0x092E1228u;
        *B(ARG(1) + 22) = (uint8_t)ARG(0);
    } else if (c->r[18] == 0) {
        ARG(1) = *B(c->r[16] + 20) ^ 1;
        *B(c->r[16] + 20) = (uint8_t)ARG(1);
        ARG(0) = 6; ARG(1) = 0x38; ARG(2) = 0xC0;
        call(c, f_0887C4CC, 0x0884961Cu);
    } else if (c->r[18] == 1) {
        ARG(1) = (uint32_t)S8(c->r[17] + 45);
        ARG(0) = ARG(1) + ARG(0);
        *B(c->r[17] + 45) = (uint8_t)ARG(0);
        ARG(0) = (uint32_t)S8(c->r[17] + 45) + 8;
        *B(c->r[17] + 45) = (uint8_t)ARG(0);
        ARG(0) = (uint32_t)S8(c->r[17] + 45);
        ARG(0) = (int32_t)ARG(0) >= 0 ? ARG(0) & 7 : 0 - ((0 - ARG(0)) & 7);
        *B(c->r[17] + 45) = (uint8_t)ARG(0);
        ARG(0) = 6; ARG(1) = 0x38; ARG(2) = 0xC0;
        call(c, f_0887C4CC, 0x08849678u);
    } else {
        ARG(1) = 1;
    }
    options_menu_draw(c);
}

/* (menu, keys): the main menu's cursor (+21, wrapping 0..7 by up 8 / down 4, sound 0x38), cancel
 * (0x100: page 5, sound 0x2F) or the confirm tail (0x088489A4); then 0x08848654 (0x08A134E8, 9) (s0,
 * s1 and ra kept at +16). */
SFA_FUNC(088488DC, main_menu_keys) {
    frame_alloc(c, 0x20);
    frame_keep_s(c, 20, 1);
    set_s(c, 1, ARG(1) & 0xFFFF);
    ARG(1) = get_s(c, 1) & 8;
    frame_keep_s(c, 16, 0);
    frame_keep_ra(c, 24);
    set_s(c, 0, ARG(0));
    if (ARG(1) != 0) {
        ARG(0) = *B(get_s(c, 0) + 21) - 1;
        ARG(1) = 0xFF;
        *B(get_s(c, 0) + 21) = (uint8_t)ARG(0);
        if ((ARG(0) & 0xFF) == ARG(1)) *B(get_s(c, 0) + 21) = 7;
        ARG(0) = 6; ARG(1) = 0x38; ARG(2) = 0xC0;
        call(c, f_0887C4CC, 0x08848930u);
    } else if ((get_s(c, 1) & 4) != 0) {
        ARG(0) = *B(get_s(c, 0) + 21) + 1;
        ARG(1) = 8;
        *B(get_s(c, 0) + 21) = (uint8_t)ARG(0);
        if ((ARG(0) & 0xFF) == ARG(1)) *B(get_s(c, 0) + 21) = 0;
        ARG(0) = 6; ARG(1) = 0x38; ARG(2) = 0xC0;
        call(c, f_0887C4CC, 0x08848970u);
    }
    if ((get_s(c, 1) & 0x100) == 0) {
        f_088489A4(c);
        return;
    }
    *B(get_s(c, 0) + 1) = 5; *B(get_s(c, 0) + 2) = 0; *B(get_s(c, 0) + 3) = 0;
    ARG(0) = 6; ARG(1) = 0x2F; ARG(2) = 0xC0;
    call(c, f_0887C4CC, 0x0884899Cu);
    ARG(0) = 0x08A134E8u; ARG(1) = 9;
    call(c, f_08848654, 0x08848BF0u);
    tail_s0_s1(c);
}

/* (tail, s2 the pad keys, s0 the options menu, s1 0x08E75910): confirm on line 5 leaves (page 0, sound
 * 0x39), on line 4 resets the options (+20 bit 1, +45 3, +116 / +46 1, the CPU level +48 / +27 from
 * +28, +22 of 0x092E1228 from 0x08A13824); left / right (2 / 1) step the line's value (line 2 the
 * +46 / +116 pair by 4, sound 0x38; others 0x08849564); then the menu's end. */
SFA_FUNC(08849440, options_menu_keys_tail) {
    if ((c->r[18] & 0x80) != 0 || (c->r[18] & 0x8000) != 0) {
        c->r[18] = *B(c->r[16] + 22);
        ARG(0) = 5;
        if (c->r[18] == ARG(0)) {
            *B(c->r[16] + 1) = 0; *B(c->r[16] + 2) = 0; *B(c->r[16] + 3) = 0;
            ARG(0) = 6; ARG(1) = 0x39; ARG(2) = 0xC0;
            call(c, f_0887C4CC, 0x08849480u);
        } else if (c->r[18] == 4) {
            ARG(0) = *B(c->r[16] + 20) & 0xFFFFFFFEu;
            ARG(1) = 0xFFFFFFFEu;
            *B(c->r[16] + 20) = (uint8_t)ARG(0);
            *B(c->r[17] + 45) = 3;
            *B(c->r[17] + 116) = 1;
            *B(c->r[17] + 46) = 1;
            *B(c->r[17] + 48) = 0;
            *B(c->r[17] + 118) = 0;
            *B(c->r[16] + 27) = 0;
            ARG(0) = 6; ARG(1) = 0x39; ARG(2) = 0xC0;
            call(c, f_0887C4CC, 0x088494D4u);
            ARG(0) = (uint32_t)S8(c->r[16] + 28);
            *B(c->r[17] + 48) = (uint8_t)ARG(0);
            *B(c->r[16] + 27) = (uint8_t)ARG(0);
            ARG(0) = (uint32_t)S8(c->r[17] + 48);
            ARG(1) = 0x08A13824u;
            ARG(0) = *B(ARG(0) + ARG(1));
            ARG(1) = 0x092E1228u;
            *B(ARG(1) + 22) = (uint8_t)ARG(0);
        } else {
            ARG(0) = 4;
        }
    } else if ((c->r[18] & 3) != 0) {
        ARG(1) = c->r[18] & 2;
        c->r[18] = *B(c->r[16] + 22);
        ARG(0) = ARG(1) != 0 ? 0xFFFFFFFFu : 1;
        ARG(1) = 2;
        if (c->r[18] != ARG(1)) {
            f_08849564(c);
            return;
        }
        ARG(1) = ((uint32_t)S8(c->r[17] + 46) + ARG(0)) & 3;
        ARG(2) = (uint32_t)S8(c->r[17] + 116);
        ARG(0) = (ARG(2) + ARG(0)) & 3;
        *B(c->r[17] + 46) = (uint8_t)ARG(1);
        *B(c->r[17] + 116) = (uint8_t)ARG(0);
        ARG(0) = 6; ARG(1) = 0x38; ARG(2) = 0xC0;
        call(c, f_0887C4CC, 0x0884955Cu);
    }
    options_menu_draw(c);
}



/* (window): the menu window placed by the page (+1 of 0x0950FF60): 0 / 1 / 2 / 6 / 9 shown (+93) at a
 * height from its table by the page's line (+21 / +22 / +3: 0x08A261C4 / 0x08A261D8 / 0x08A26200 /
 * 0x08A261FC / 0x08A261F0) with its width and size, others hidden; without +89 of 0x08E75910 +128 on. */
SFA_FUNC(08888B38, menu_window_by_page) {
    ARG(2) = 0x0950FF60u;
    ARG(3) = *B(ARG(2) + 1);
    ARG(1) = 0x08E75910u;
    static const struct { uint8_t page, line; uint16_t x, w; uint32_t table; } P[5] = {
        { 0, 21, 0x20, 0x124, 0x08A261C4u }, { 1, 22, 0x20, 0x140, 0x08A261D8u },
        { 2, 22, 0x20, 0xD8, 0x08A26200u }, { 6, 3, 0x40, 0x88, 0x08A261FCu },
        { 9, 22, 0x20, 0x120, 0x08A261F0u } };
    int k;
    for (k = 0; k < 5 && P[k].page != ARG(3); k++) {}
    if (k < 5) {
        ARG(3) = 1;
        c->r[8] = P[k].x;
        *B(ARG(0) + 93) = 1;
        *H(ARG(0) + 6) = P[k].x;
        ARG(2) = *B(ARG(2) + P[k].line);
        ARG(3) = P[k].table;
        ARG(2) = (uint32_t)S16(ARG(2) + ARG(2) + ARG(3));
        ARG(3) = P[k].w;
        *H(ARG(0) + 10) = (uint16_t)ARG(2);
        *H(ARG(0) + 14) = P[k].w;
    } else {
        ARG(3) = 1;
        c->r[8] = 9;
        *B(ARG(0) + 93) = 0;
    }
    ARG(2) = (uint32_t)S8(ARG(1) + 89);
    if (ARG(2) == 0) {
        ARG(1) = *B(ARG(0) + 128) + 1;
        *B(ARG(0) + 128) = (uint8_t)ARG(1);
    }
}



void f_0880A6CC(Cpu *c);
void f_08848654(Cpu *c);
void f_0887C4CC(Cpu *c);

/* A training menu sound (0x0887C4CC (6, id, 0xC0)). */
static void tmenu_sound(Cpu *c, uint32_t id, uint32_t back) {
    ARG(0) = 6; ARG(1) = id; ARG(2) = 0xC0;
    c->r[31] = back; f_0887C4CC(c);
}

/* The training menu's options cleared (+1..+3) for leaving. */
static void tmenu_clear(Cpu *c) {
    *B(c->r[16] + 1) = 0; *B(c->r[16] + 2) = 0; *B(c->r[16] + 3) = 0;
}

/* The dummy's action (0x092E1228's +22) from the action table at 0x08A13824 by 0x08E75910's +48. */
static void tmenu_set_action(Cpu *c) {
    ARG(0) = (uint32_t)S8(c->r[17] + 48);
    ARG(1) = 0x08A13824u;
    ARG(0) = *B(ARG(0) + ARG(1));
    ARG(1) = 0x092E1228u;
    *B(ARG(1) + 22) = (uint8_t)ARG(0);
}

/* (menu, presses): the training options menu: up / down (8 / 4) move the cursor (+22, 0..5, wrapping)
 * with a sound; 0x100 leaves; a confirm (0x80 / 0x8000) on row 5 leaves, on row 4 resets the options
 * (the dummy's +45 3, +116 / +46 1, action +48 / +118 / +27 cleared, then the action from +28); left /
 * right (2 / 1) change row 0's guard flag (+20 bit 0), row 1's speed (0x08E75910's +45, 0..7), row 2's
 * recovery (+46 / +116, 0..3) or row 3's action (+27, 0..7 with +48 / +118). Then the menu frame
 * (0x08848654 (0x08A13690, 7)) and the four rows' values drawn at x 0xB0 (s0..s2 and ra kept at +32,
 * 0x30 frame). */
SFA_FUNC(08849370, training_options) {
    frame_alloc(c, 0x30);
    frame_keep_s(c, 36, 1);
    frame_keep_s(c, 40, 2);
    set_s(c, 2, ARG(1) & 0xFFFF);
    set_s(c, 1, 0x08E75910u);
    ARG(1) = get_s(c, 2) & 8;
    frame_keep_s(c, 32, 0);
    frame_keep_ra(c, 44);
    set_s(c, 0, ARG(0));
    if (ARG(1) != 0) {
        ARG(0) = *B(get_s(c, 0) + 22) - 1;
        ARG(1) = 0xFF;
        *B(get_s(c, 0) + 22) = (uint8_t)ARG(0);
        ARG(0) &= 0xFF;
        if (ARG(0) == ARG(1)) { ARG(0) = 5; *B(get_s(c, 0) + 22) = (uint8_t)ARG(0); }
        ARG(0) = 6;
        ARG(1) = 0x38; ARG(2) = 0xC0;
        call(c, f_0887C4CC, 0x088493D0u);
        ARG(0) = get_s(c, 2) & 0x100;
    } else {
        ARG(0) = get_s(c, 2) & 4;
        int down = ARG(0) != 0;
        ARG(0) = get_s(c, 2) & 0x100;
        if (down) {
            ARG(0) = *B(get_s(c, 0) + 22) + 1;
            ARG(1) = 6;
            *B(get_s(c, 0) + 22) = (uint8_t)ARG(0);
            ARG(0) &= 0xFF;
            if (ARG(0) == ARG(1)) *B(get_s(c, 0) + 22) = 0;
            tmenu_sound(c, 0x38, 0x08849410u);
            ARG(0) = get_s(c, 2) & 0x100;
        }
    }
    if (ARG(0) != 0) {
        tmenu_clear(c);
        tmenu_sound(c, 0x2F, 0x08849438u);
        goto draw;
    }
    ARG(0) = get_s(c, 2) & 0x80;
    int ok = ARG(0) != 0;
    ARG(0) = get_s(c, 2) & 0x8000;
    if (ok || ARG(0) != 0) {
        set_s(c, 2, *B(get_s(c, 0) + 22));
        ARG(0) = 5;
        int leave = get_s(c, 2) == ARG(0);
        ARG(0) = 4;
        if (leave) {
            tmenu_clear(c);
            tmenu_sound(c, 0x39, 0x08849480u);
            goto draw;
        }
        int reset = get_s(c, 2) == ARG(0);
        ARG(0) = 0x08A10000u;
        if (!reset) goto draw;
        ARG(0) = *B(get_s(c, 0) + 20);
        ARG(1) = 0xFFFFFFFEu;
        ARG(0) &= ARG(1);
        *B(get_s(c, 0) + 20) = (uint8_t)ARG(0);
        ARG(0) = 3; ARG(1) = 1;
        *B(get_s(c, 1) + 45) = (uint8_t)ARG(0);
        *B(get_s(c, 1) + 116) = (uint8_t)ARG(1);
        *B(get_s(c, 1) + 46) = (uint8_t)ARG(1);
        *B(get_s(c, 1) + 48) = 0;
        *B(get_s(c, 1) + 118) = 0;
        *B(get_s(c, 0) + 27) = 0;
        tmenu_sound(c, 0x39, 0x088494D4u);
        ARG(0) = (uint32_t)S8(get_s(c, 0) + 28);
        ARG(1) = 0x08A10000u;
        *B(get_s(c, 1) + 48) = (uint8_t)ARG(0);
        *B(get_s(c, 0) + 27) = (uint8_t)ARG(0);
        tmenu_set_action(c);
        goto draw;
    }
    ARG(0) = get_s(c, 2) & 3;
    int lr = ARG(0) != 0;
    ARG(0) = 0x08A10000u;
    if (!lr) goto draw;
    ARG(1) = get_s(c, 2) & 2;
    ARG(0) = 1;
    set_s(c, 2, *B(get_s(c, 0) + 22));
    if (ARG(1) != 0) ARG(0) = 0xFFFFFFFFu;
    ARG(1) = 2;
    int row2 = get_s(c, 2) == ARG(1);
    ARG(1) = 3;
    if (row2) {
        ARG(1) = (uint32_t)S8(get_s(c, 1) + 46);
        ARG(2) = (uint32_t)S8(get_s(c, 1) + 116);
        ARG(1) = (ARG(1) + ARG(0)) & 3;
        ARG(0) = ARG(2) + ARG(0);
        *B(get_s(c, 1) + 46) = (uint8_t)ARG(1);
        ARG(0) &= 3;
        *B(get_s(c, 1) + 116) = (uint8_t)ARG(0);
        tmenu_sound(c, 0x38, 0x0884955Cu);
        goto draw;
    }
    if (get_s(c, 2) == ARG(1)) {
        ARG(1) = (uint32_t)S8(get_s(c, 0) + 27);
        ARG(2) = 0xFFFFFFFFu;
        ARG(0) = ARG(1) + ARG(0);
        *B(get_s(c, 0) + 27) = (uint8_t)ARG(0);
        ARG(0) = (uint32_t)S8(get_s(c, 0) + 27);
        ARG(1) = 8;
        if (ARG(0) == ARG(2)) { ARG(0) = 7; *B(get_s(c, 0) + 27) = (uint8_t)ARG(0); ARG(0) = (uint32_t)S8(get_s(c, 0) + 27); }
        if (ARG(0) == ARG(1)) { *B(get_s(c, 0) + 27) = 0; ARG(0) = (uint32_t)S8(get_s(c, 0) + 27); }
        *B(get_s(c, 1) + 118) = 0;
        if (ARG(0) != 0) {
            ARG(0) = (uint32_t)S8(get_s(c, 0) + 27);
            *B(get_s(c, 1) + 48) = (uint8_t)ARG(0);
        } else {
            *B(get_s(c, 1) + 48) = 0;
        }
        tmenu_sound(c, 0x38, 0x088495D4u);
        tmenu_set_action(c);
        goto draw;
    }
    ARG(1) = 1;
    if (get_s(c, 2) == 0) {
        ARG(1) = *B(get_s(c, 0) + 20) ^ 1;
        ARG(0) = 6;
        *B(get_s(c, 0) + 20) = (uint8_t)ARG(1);
        ARG(1) = 0x38; ARG(2) = 0xC0;
        call(c, f_0887C4CC, 0x0884961Cu);
        goto draw;
    }
    if (get_s(c, 2) != ARG(1)) { ARG(0) = 0x08A10000u; goto draw; }
    ARG(1) = (uint32_t)S8(get_s(c, 1) + 45);
    ARG(0) = ARG(1) + ARG(0);
    *B(get_s(c, 1) + 45) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)S8(get_s(c, 1) + 45) + 8;
    *B(get_s(c, 1) + 45) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)S8(get_s(c, 1) + 45);
    ARG(0) = (int32_t)ARG(0) >= 0 ? (ARG(0) & 7) : 0 - ((0 - ARG(0)) & 7);
    *B(get_s(c, 1) + 45) = (uint8_t)ARG(0);
    tmenu_sound(c, 0x38, 0x08849678u);
draw:
    ARG(0) = 0x08A13690u; ARG(1) = 7;
    call(c, f_08848654, 0x08849688u);
    ARG(0) = (*B(get_s(c, 0) + 20) & 1) << 2;
    ARG(1) = 0x08A137CCu;
    ARG(0) = *W(ARG(0) + ARG(1));
    ARG(1) = 3; ARG(2) = 0xB0; ARG(3) = 0x40; ARG(4) = 3;
    call(c, f_0880A6CC, 0x088496B8u);
    ARG(0) = (uint32_t)S8(get_s(c, 1) + 45) << 2;
    ARG(1) = 0x08A137D4u;
    ARG(0) = *W(ARG(0) + ARG(1));
    ARG(1) = 3; ARG(2) = 0xB0; ARG(3) = 0x60; ARG(4) = 3;
    call(c, f_0880A6CC, 0x088496E4u);
    ARG(0) = (uint32_t)S8(get_s(c, 1) + 46) << 2;
    ARG(1) = 0x08A137F4u;
    ARG(0) = *W(ARG(0) + ARG(1));
    ARG(1) = 3; ARG(2) = 0xB0; ARG(3) = 0x70; ARG(4) = 3;
    call(c, f_0880A6CC, 0x08849710u);
    ARG(0) = (uint32_t)S8(get_s(c, 0) + 27) << 2;
    ARG(1) = 0x08A13804u;
    ARG(0) = *W(ARG(0) + ARG(1));
    ARG(1) = 3; ARG(2) = 0xB0; ARG(3) = 0x80; ARG(4) = 3;
    call(c, f_0880A6CC, 0x0884973Cu);
    frame_take_s(c, 32, 0);
    frame_take_s(c, 36, 1);
    frame_take_s(c, 40, 2);
    frame_take_ra(c, 44);
    frame_free(c, 0x30);
}


void f_08809FC8(Cpu *c);
void f_0880AA74(Cpu *c);
void f_088325DC(Cpu *c);
void f_08835210(Cpu *c);

/* (): 0x08835210 (0x08E75910, 0x092E1228, 0x0950FF40). */
SFA_FUNC(088351E0, game_step_35210) {
    frame_ra_in(c);
    ARG(0) = 0x08E75910u;
    ARG(1) = 0x092E1228u;
    ARG(2) = 0x0950FF40u;
    call(c, f_08835210, 0x08835204u);
    frame_out(c);
}

/* (): the game's +47 from 0x09523C98 and back to the mode menu. */
SFA_FUNC(088484D8, mode_menu_with_3c98) {
    frame_ra_in(c);
    ARG(0) = 0x09520000u;
    ARG(1) = (uint32_t)S8(ARG(0) + 15512);
    ARG(0) = 0x08E75910u;
    *B(ARG(0) + 47) = (uint8_t)ARG(1);
    ARG(1) = 0x092E1228u;
    call(c, f_088325DC, 0x08848500u);
    frame_out(c);
}

/* (rec): 0x08809FC8 and 0x0880AA74, then the record's +2 / +4 set to 5 and +6 cleared. */
SFA_FUNC(0882D218, rec_reset_5) {
    gaddr s0 = get_s(c, 0);
    frame_alloc(c, 0x10);
    *W(frame_at(c, 0)) = s0;
    frame_keep_ra(c, 4);
    s0 = set_s(c, 0, ARG(0));
    call(c, f_08809FC8, 0x0882D22Cu);
    call(c, f_0880AA74, 0x0882D234u);
    ARG(0) = 5;
    *H(s0 + 2) = (uint16_t)ARG(0);
    *H(s0 + 4) = (uint16_t)ARG(0);
    *H(s0 + 6) = 0;
    s0 = set_s(c, 0, *W(frame_at(c, 0)));
    frame_take_ra(c, 4);
    frame_free(c, 0x10);
}



void f_0880B6CC(Cpu *c);

/* (screen, arg): unless +145 is set, its page handler (+4, table at 0x08A0F194) (screen, arg); then
 * the end of frame. */
SFA_FUNC(0882D288, screen_page_frame) {
    frame_ra_in(c);
    ARG(2) = ARG(1);
    ARG(3) = (uint32_t)S8(ARG(0) + 145);
    ARG(1) = ARG(0);
    ARG(0) = ARG(2);
    if (ARG(3) == 0) {
        ARG(2) = ARG(0);
        ARG(0) = *H(ARG(1) + 4) << 2;
        ARG(3) = 0x08A0F194u;
        ARG(0) += ARG(3);
        ARG(3) = *W(ARG(0));
        ARG(0) = ARG(1);
        ARG(1) = ARG(2);
        rt_call_indirect(c, ARG(3));
    }
    call(c, f_0880B6CC, 0x0882D2D4u);
    frame_out(c);
}



void f_08848630(Cpu *c);
void f_088B9F50(Cpu *c);

/* (_, _, state): in mode 2 (0x08E75910's +114) 0x088B9F50 (1) and 0x08848630; otherwise the
 * state set (+10 2, +0 1, +1 0) and 0x088B9F50 (1). */
SFA_FUNC(088354A8, state_or_mode2) {
    frame_ra_in(c);
    ARG(0) = 0x08E75910u;
    ARG(3) = (uint32_t)S8(ARG(0) + 114);
    ARG(1) = 2;
    int mode2 = ARG(3) == ARG(1);
    ARG(0) = ARG(2);
    if (mode2) {
        ARG(0) = 1; call(c, f_088B9F50, 0x088354F8u);
        call(c, f_08848630, 0x08835500u);
    } else {
        ARG(1) = 2; ARG(2) = 1;
        *B(ARG(0) + 10) = (uint8_t)ARG(1);
        *B(ARG(0)) = (uint8_t)ARG(2);
        *B(ARG(0) + 1) = 0;
        ARG(0) = 1; call(c, f_088B9F50, 0x088354E4u);
    }
    frame_out(c);
}



void f_08848654(Cpu *c);
void f_088486CC(Cpu *c);
void f_0884A158(Cpu *c);
void f_0887C4CC(Cpu *c);

/* (tail, a0 the choice, s0 the menu, s2 the row): at 3 the page (+4) 1 with +6 cleared, 0x0884A158
 * (0), +20's bit 3 cleared and sound 0x39; then the menu's texts (0x08A136E4, 0x08A1372C..) drawn;
 * s0..s3 and ra restored from the 0x30 frame. */
SFA_FUNC(08849AF4, menu_texts_tail) {
    ARG(1) = 3;
    int three = ARG(0) == ARG(1);
    ARG(0) = 0x08A10000u;
    if (three) {
        ARG(0) = 1;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
        *B(c->r[16] + 6) = 0;
        ARG(0) = 0; call(c, f_0884A158, 0x08849B14u);
        ARG(0) = *B(c->r[16] + 20);
        ARG(1) = 0xFFFFFFF7u;
        ARG(0) &= ARG(1);
        *B(c->r[16] + 20) = (uint8_t)ARG(0);
        ARG(0) = 6; ARG(1) = 0x39;
        ARG(2) = 0xC0; call(c, f_0887C4CC, 0x08849B34u);
        ARG(0) = 0x08A10000u;
    }
    ARG(1) = 6;
    ARG(0) += 0x36E4; call(c, f_08848654, 0x08849D58u);
    ARG(0) = 0x08A10000u;
    ARG(1) = *B(c->r[16] + 22);
    c->r[17] = ARG(0) + 0x372C;
    ARG(2) = *B(c->r[16] + 4);
    ARG(0) = c->r[17]; call(c, f_088486CC, 0x08849D70u);
    ARG(1) = *B(c->r[16] + 22);
    ARG(2) = *B(c->r[16] + 6);
    ARG(0) = c->r[17] + 8; call(c, f_088486CC, 0x08849D80u);
    ARG(0) = c->r[18] << 3;
    ARG(1) = c->r[17] + 0x10;
    ARG(0) += ARG(1);
    ARG(1) = *B(c->r[16] + 22);
    ARG(2) = *B(c->r[16] + 12); call(c, f_088486CC, 0x08849D98u);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[19] = *W(c->r[29] + 28);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}



void f_08848654(Cpu *c);
void f_088486CC(Cpu *c);
void f_0887C4CC(Cpu *c);

/* (tail, a0 the row, a1 / a3 the cursor values, s0 the menu, s2 the row): rows 0..2 step the value
 * (+6) by a0 (doubled at row 3), sound 0x38, then the menu's texts drawn; s0..s3 and ra restored
 * from the 0x30 frame. */
SFA_FUNC(08849CF0, menu_row_tail) {
    ARG(2) = (int32_t)ARG(2) < 3;
    int low = ARG(2) != 0;
    ARG(2) = 3;
    int skip_store = 0;
    if (low) {
        int diff = ARG(3) != ARG(1);
        ARG(0) = ARG(3) + ARG(0);
        if (!diff) *B(c->r[16] + 6) = (uint8_t)ARG(0);
        ARG(0) = 6;
    } else {
        if (ARG(3) == ARG(2)) ARG(0) += ARG(0);
        else if (ARG(3) != ARG(1)) { ARG(0) = 6; skip_store = 1; }
        else ARG(0) += ARG(0);
        if (!skip_store) {
            ARG(0) = ARG(3) + ARG(0);
            *B(c->r[16] + 6) = (uint8_t)ARG(0);
            ARG(0) = 6;
        }
    }
    ARG(1) = 0x38;
    ARG(2) = 0xC0; call(c, f_0887C4CC, 0x08849D48u);
    ARG(0) = 0x08A10000u;
    ARG(1) = 6;
    ARG(0) += 0x36E4; call(c, f_08848654, 0x08849D58u);
    ARG(0) = 0x08A10000u;
    ARG(1) = *B(c->r[16] + 22);
    c->r[17] = ARG(0) + 0x372C;
    ARG(2) = *B(c->r[16] + 4);
    ARG(0) = c->r[17]; call(c, f_088486CC, 0x08849D70u);
    ARG(1) = *B(c->r[16] + 22);
    ARG(2) = *B(c->r[16] + 6);
    ARG(0) = c->r[17] + 8; call(c, f_088486CC, 0x08849D80u);
    ARG(0) = c->r[18] << 3;
    ARG(1) = c->r[17] + 0x10;
    ARG(0) += ARG(1);
    ARG(1) = *B(c->r[16] + 22);
    ARG(2) = *B(c->r[16] + 12); call(c, f_088486CC, 0x08849D98u);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[19] = *W(c->r[29] + 28);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}



void f_0880B6CC(Cpu *c);
void f_0881DF10(Cpu *c);
void f_0882235C(Cpu *c);
void f_08823304(Cpu *c);
void f_08823338(Cpu *c);
void f_0882DD5C(Cpu *c);
void f_08837690(Cpu *c);
void f_0883771C(Cpu *c);
void f_088379B8(Cpu *c);
void f_08886E18(Cpu *c);
void f_08887AFC(Cpu *c);

/* (screen): 0x08823304, 0x0882235C, the page (+4) on with +22 1, two 0x08823338 (1, 0) sprites set
 * up (at 0xF0 / -0x10 with their speeds), then the frame's usual calls and the end of frame. */
SFA_FUNC(0882CA54, screen_two_sprites) {
    gaddr o = frame_x_in(c);
    call(c, f_08823304, 0x0882CA68u);
    call(c, f_0882235C, 0x0882CA70u);
    ARG(0) = *H(o + 4) + 1;
    ARG(1) = 1;
    *H(o + 4) = (uint16_t)ARG(0);
    *H(o + 22) = (uint16_t)ARG(1);
    ARG(0) = 1;
    ARG(1) = 0; call(c, f_08823338, 0x0882CA90u);
    ARG(0) = RESULT;
    ARG(1) = 0x00F00000u;
    if (ARG(0) != 0) {
        *W(ARG(0) + 8) = ARG(1);
        *W(ARG(0) + 108) = 0;
        ARG(2) = 0x38;
        *W(ARG(0) + 116) = ARG(1);
        *H(ARG(0) + 26) = (uint16_t)ARG(2);
    }
    ARG(0) = 1;
    ARG(1) = 0; call(c, f_08823338, 0x0882CABCu);
    ARG(0) = RESULT;
    ARG(1) = 0xFFF00000u;
    if (ARG(0) != 0) {
        *W(ARG(0) + 8) = ARG(1);
        ARG(1) = 0x30000;
        *W(ARG(0) + 108) = ARG(1);
        ARG(1) = 0x180000;
        ARG(2) = 0x30;
        *W(ARG(0) + 116) = ARG(1);
        *H(ARG(0) + 26) = (uint16_t)ARG(2);
    }
    call(c, f_0882DD5C, 0x0882CAECu);
    call(c, f_08837690, 0x0882CAF4u);
    call(c, f_088379B8, 0x0882CAFCu);
    call(c, f_0883771C, 0x0882CB04u);
    call(c, f_08886E18, 0x0882CB0Cu);
    call(c, f_08887AFC, 0x0882CB14u);
    call(c, f_0881DF10, 0x0882CB1Cu);
    call(c, f_0880B6CC, 0x0882CB24u);
    frame_s0_out(c);
}



void f_08848654(Cpu *c);
void f_088486CC(Cpu *c);
void f_0887C4CC(Cpu *c);

/* (tail, a1 the row, s0 the menu, s2 the row): the value (+6) 3 for rows below 3 (else 0); at 3 by
 * the page (+4): 1 value 2, 0 / 2 value 0; sound 0x38 and the menu's texts drawn; s0..s3 and ra
 * restored from the 0x30 frame. */
SFA_FUNC(08849C24, menu_row_tail_b) {
    ARG(0) = (int32_t)ARG(1) < 3;
    int low = ARG(0) != 0;
    ARG(0) = 3;
    if (low) *B(c->r[16] + 6) = (uint8_t)ARG(0);
    else *B(c->r[16] + 6) = 0;
    ARG(0) = *B(c->r[16] + 6);
    ARG(1) = 3;
    int three = ARG(0) == ARG(1);
    ARG(0) = 6;
    if (three) {
        ARG(0) = *B(c->r[16] + 4);
        ARG(1) = (int32_t)ARG(0) < 2;
        int clear = 0, set2 = 0;
        if (ARG(1) != 0) {
            int nonpos = (int32_t)ARG(0) <= 0;
            ARG(0) = 2;
            if (nonpos) clear = 1; else set2 = 1;
        } else {
            ARG(0) = (int32_t)ARG(0) < 3;
            int two = ARG(0) != 0;
            ARG(0) = 6;
            if (!two) clear = 1;
        }
        if (set2) *B(c->r[16] + 6) = (uint8_t)ARG(0);
        if (clear) *B(c->r[16] + 6) = 0;
        if (set2 || clear) ARG(0) = 6;
    }
    ARG(1) = 0x38;
    ARG(2) = 0xC0; call(c, f_0887C4CC, 0x08849C8Cu);
    ARG(0) = 0x08A10000u;
    ARG(1) = 6;
    ARG(0) += 0x36E4; call(c, f_08848654, 0x08849D58u);
    ARG(0) = 0x08A10000u;
    ARG(1) = *B(c->r[16] + 22);
    c->r[17] = ARG(0) + 0x372C;
    ARG(2) = *B(c->r[16] + 4);
    ARG(0) = c->r[17]; call(c, f_088486CC, 0x08849D70u);
    ARG(1) = *B(c->r[16] + 22);
    ARG(2) = *B(c->r[16] + 6);
    ARG(0) = c->r[17] + 8; call(c, f_088486CC, 0x08849D80u);
    ARG(0) = c->r[18] << 3;
    ARG(1) = c->r[17] + 0x10;
    ARG(0) += ARG(1);
    ARG(1) = *B(c->r[16] + 22);
    ARG(2) = *B(c->r[16] + 12); call(c, f_088486CC, 0x08849D98u);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[19] = *W(c->r[29] + 28);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}



void f_08809FC8(Cpu *c);
void f_0880A39C(Cpu *c);
void f_08812DDC(Cpu *c);
void f_08821F9C(Cpu *c);
void f_08823304(Cpu *c);
void f_088325DC(Cpu *c);
void f_0888CD8C(Cpu *c);

/* (a, b): 0x08823304, 0x0880A39C; with b's +79 set 0x0888CD8C (0x08A0F16C entry), 0x08812DDC (0x12),
 * a's +2 count on (+4 cleared), b's +105 from 0x08A058E1, a's +56 set and the flags cleared, then
 * 0x08821F9C; else 0x08809FC8 and 0x088325DC (a, b). */
SFA_FUNC(0882C614, round_start_or_c5dc) {
    gaddr s1 = get_s(c, 1);
    gaddr s0 = get_s(c, 0);
    frame_alloc(c, 0x20);
    frame_keep_s(c, 16, 0);
    s0 = set_s(c, 0, ARG(1));
    frame_keep_s(c, 20, 1);
    frame_keep_ra(c, 24);
    s1 = set_s(c, 1, ARG(0)); call(c, f_08823304, 0x0882C630u);
    call(c, f_0880A39C, 0x0882C638u);
    ARG(0) = (uint32_t)S8(s0 + 79);
    ARG(1) = 0x08A10000u;
    if (ARG(0) != 0) {
        ARG(1) = 0x08A0F16Cu;
        ARG(0) += ARG(1);
        ARG(0) = (uint32_t)S8(ARG(0)); call(c, f_0888CD8C, 0x0882C654u);
        ARG(0) = 0x12; call(c, f_08812DDC, 0x0882C65Cu);
        ARG(0) = *H(s1 + 2);
        *H(s1 + 4) = 0;
        ARG(0) += 1;
        *H(s1 + 2) = (uint16_t)ARG(0);
        ARG(0) = 0x08A058A0u;
        ARG(0) = (uint32_t)S8(ARG(0) + 65);
        ARG(1) = 1;
        *B(s0 + 105) = (uint8_t)ARG(0);
        *B(s1 + 56) = (uint8_t)ARG(1);
        *B(s0 + 59) = 0;
        *B(s0 + 45) = 0;
        *B(s0 + 36) = 0;
        *B(s1 + 125) = 0;
        *B(s0 + 15) = 0;
        *B(0x092E4C68u + 1) = 0;
        *B(0x092E47D0u + 1) = 0;
        *B(0x092E4338u + 1) = 0;
        ARG(0) = 0x092E3EA0u;
        *B(ARG(0) + 1) = 0;
        call(c, f_08821F9C, 0x0882C6CCu);
    } else {
        call(c, f_08809FC8, 0x0882C6DCu);
        ARG(0) = s1;
        ARG(1) = s0; call(c, f_088325DC, 0x0882C6E8u);
    }
    frame_take_s(c, 16, 0);
    frame_take_s(c, 20, 1);
    frame_take_ra(c, 24);
    frame_free(c, 0x20);
}



void f_08813770(Cpu *c);
void f_08814ED8(Cpu *c);
void f_08822EAC(Cpu *c);
void f_08823338(Cpu *c);
void f_0887C6E4(Cpu *c);
void f_088969BC(Cpu *c);
void f_089E11C8(Cpu *c);

/* (a, b): 0x08813770, 0x08814ED8, 0x0887C6E4 (0x132), b's +102 cleared, 0x089E11C8 (0x092DF980,
 * 0x092D9E20 word, 0x200), 0x088969BC (0x68D, 0, 4); +340/+341 cleared on the side by a's +53 (1 or
 * 2); the six 0x08823338 (6, ..) slots, two 0x08822EAC (0x98) children and a's +4 step on. */
SFA_FUNC(0882CD84, round_screen_setup) {
    gaddr s1 = get_s(c, 1);
    gaddr s0 = get_s(c, 0);
    frame_alloc(c, 0x20);
    frame_keep_s(c, 20, 1);
    s1 = set_s(c, 1, ARG(1));
    frame_keep_s(c, 16, 0);
    frame_keep_ra(c, 24);
    s0 = set_s(c, 0, ARG(0)); call(c, f_08813770, 0x0882CDA0u);
    call(c, f_08814ED8, 0x0882CDA8u);
    ARG(0) = 0x132; call(c, f_0887C6E4, 0x0882CDB0u);
    *H(s1 + 102) = 0;
    ARG(0) = 0x092D9E00u;
    ARG(1) = *W(ARG(0) + 32);
    ARG(2) = 0x200;
    ARG(0) = 0x092DF980u; call(c, f_089E11C8, 0x0882CDD0u);
    ARG(0) = 0x68D;
    ARG(1) = 0;
    ARG(2) = 4; call(c, f_088969BC, 0x0882CDE0u);
    ARG(0) = (uint32_t)S8(s0 + 53);
    ARG(1) = 1;
    {
        int one = ARG(0) == ARG(1);
        ARG(1) = 2;
        if (one) ARG(0) = 0x092E3EA0u;
        else if (ARG(0) == ARG(1)) ARG(0) = 0x092E4338u;
    }
    *B(ARG(0) + 341) = 0;
    *B(ARG(0) + 340) = 0;
    static const uint8_t slots[6] = { 0x10, 0x11, 0x12, 0x13, 0x14, 0x19 };
    for (int i = 0; i < 6; i++) {
        ARG(0) = 6;
        ARG(1) = slots[i]; call(c, f_08823338, 0x0882CE20u + 12u * (uint32_t)i);
    }
    ARG(0) = 0x98;
    ARG(1) = 7; call(c, f_08822EAC, 0x0882CE68u);
    ARG(0) = 0x98;
    ARG(1) = 1; call(c, f_08822EAC, 0x0882CE74u);
    ARG(0) = *H(s0 + 4) + 1;
    *H(s0 + 4) = (uint16_t)ARG(0);
    frame_take_s(c, 16, 0);
    frame_take_s(c, 20, 1);
    frame_take_ra(c, 24);
    frame_free(c, 0x20);
}



void f_08809FC8(Cpu *c);
void f_08822934(Cpu *c);
void f_08823304(Cpu *c);
void f_08828C40(Cpu *c);
void f_088325DC(Cpu *c);
void f_08836538(Cpu *c);
void f_088D5E44(Cpu *c);
void f_088D7F48(Cpu *c);
void f_088E3604(Cpu *c);

/* (a, b): on 0x088E3604 0x08822934 and 0x08823304; with a's +22 set 0x08809FC8 and 0x088D7F48 on
 * 0x088D5E44, else 0x088325DC (a, b); otherwise a's timers cleared and for mode 7 (+114)
 * 0x08828C40 (a, b) keeping b's +79, else +73 from +45, 0x08836538 and both 852-byte score
 * entries (0x09358528, 0x0935887C) cleared. */
SFA_FUNC(0882D4AC, mode_end_or_clear) {
    gaddr s2 = get_s(c, 2);
    gaddr s1 = get_s(c, 1);
    gaddr s0 = get_s(c, 0);
    frame_alloc(c, 0x20);
    frame_keep_s(c, 20, 1);
    s1 = set_s(c, 1, ARG(1));
    frame_keep_s(c, 16, 0);
    frame_keep_s(c, 24, 2);
    frame_keep_ra(c, 28);
    s0 = set_s(c, 0, ARG(0)); call(c, f_088E3604, 0x0882D4CCu);
    if (RESULT == 0) goto done;
    call(c, f_08822934, 0x0882D4DCu);
    call(c, f_08823304, 0x0882D4E4u);
    ARG(0) = (uint32_t)S16(s0 + 22);
    if (ARG(0) != 0) {
        call(c, f_08809FC8, 0x0882D4F8u);
        call(c, f_088D5E44, 0x0882D500u);
        int no = RESULT == 0;
        ARG(0) = s0;
        if (!no) { ARG(0) = s0; call(c, f_088D7F48, 0x0882D510u); }
        else { ARG(1) = s1; call(c, f_088325DC, 0x0882D520u); }
        goto done;
    }
    *H(s0 + 22) = 0;
    *H(s0 + 20) = 0;
    *H(s0 + 18) = 0;
    *H(s0 + 16) = 0;
    *H(s0 + 14) = 0;
    *H(s0 + 10) = 0;
    *H(s0 + 8) = 0;
    *H(s0 + 6) = 0;
    *H(s0 + 4) = 0;
    ARG(0) = (uint32_t)S8(s0 + 114);
    ARG(1) = 7;
    *H(s0 + 2) = 0;
    if (ARG(0) == ARG(1)) {
        *H(s0) = 0;
        s2 = set_s(c, 2, (uint32_t)S8(s1 + 79));
        ARG(0) = s0;
        ARG(1) = s1; call(c, f_08828C40, 0x0882D56Cu);
        *B(s1 + 79) = (uint8_t)s2;
        goto done;
    }
    ARG(0) = (uint32_t)S8(s0 + 45);
    *B(s0 + 73) = (uint8_t)ARG(0); call(c, f_08836538, 0x0882D580u);
    ARG(1) = 0x09358410u;
    s0 = set_s(c, 0, 0);
    ARG(0) = ARG(1) + 0x118;
    do {
        *B(ARG(0)) = 0;
        s0 = set_s(c, 0, s0 + (1));
        ARG(2) = s0 < 0x354u;
        ARG(0) += 1;
    } while (ARG(2) != 0);
    ARG(0) = ARG(1) + 0x46C;
    s0 = set_s(c, 0, 0);
    do {
        *B(ARG(0)) = 0;
        s0 = set_s(c, 0, s0 + (1));
        ARG(1) = s0 < 0x354u;
        ARG(0) += 1;
    } while (ARG(1) != 0);
done:
    frame_take_s(c, 16, 0);
    frame_take_s(c, 20, 1);
    frame_take_s(c, 24, 2);
    frame_take_ra(c, 28);
    frame_free(c, 0x20);
}



void f_0880A6CC(Cpu *c);
void f_0880B6CC(Cpu *c);
void f_08813770(Cpu *c);
void f_08814320(Cpu *c);
void f_08814ED8(Cpu *c);
void f_08821F9C(Cpu *c);
void f_08822934(Cpu *c);
void f_08823304(Cpu *c);
void f_08828C40(Cpu *c);
void f_0882C6FC(Cpu *c);
void f_0882C7A8(Cpu *c);
void f_0882C81C(Cpu *c);
void f_0882E0D0(Cpu *c);
void f_08837690(Cpu *c);
void f_0887C4CC(Cpu *c);
void f_08887AFC(Cpu *c);
void f_08891DF0(Cpu *c);
void f_08892A58(Cpu *c);
void f_088969BC(Cpu *c);
void f_089E11C8(Cpu *c);

/* The 0882C89C side reset: 0x0882C7A8 (a, b), 0x08821F9C, 0x0882C6FC, 0x0882C81C and the four
 * sides' +420/+422 cleared. */
static void round_sides_reset(Cpu *c, uint32_t ra) {
    ARG(0) = c->r[17];
    ARG(1) = c->r[16]; c->r[31] = ra; f_0882C7A8(c);
    c->r[31] = ra + 8; f_08821F9C(c);
    ARG(0) = c->r[17];
    ARG(1) = c->r[16]; c->r[31] = ra + 0x14; f_0882C6FC(c);
    ARG(0) = c->r[17];
    ARG(1) = c->r[16]; c->r[31] = ra + 0x20; f_0882C81C(c);
    static const uint32_t sides[4] = { 0x092E3EA0u, 0x092E4338u, 0x092E47D0u, 0x092E4C68u };
    for (int i = 0; i < 4; i++) {
        ARG(0) = sides[i];
        *H(ARG(0) + 420) = 0;
        *H(ARG(0) + 422) = 0;
    }
}

/* (a, b): 0x0882E0D0, 0x08813770, 0x08814320; by a's +22: 0 or 1 the round reset with +2 2 or 1;
 * 2 +0/+2 cleared, 0x0882C7A8, 0x08814ED8, 0x089E11C8 (0x092DF980, 0x092D9E20 word, 0x200),
 * 0x088969BC (0x68D, 0, 4) and 0x08828C40; always 0x08822934 and 0x08823304. */
SFA_FUNC(0882C89C, round_reset_steps) {
    gaddr s1 = get_s(c, 1);
    gaddr s0 = get_s(c, 0);
    frame_alloc(c, 0x20);
    frame_keep_s(c, 16, 0);
    s0 = set_s(c, 0, ARG(1));
    frame_keep_s(c, 20, 1);
    frame_keep_ra(c, 24);
    s1 = set_s(c, 1, ARG(0)); call(c, f_0882E0D0, 0x0882C8B8u);
    call(c, f_08813770, 0x0882C8C0u);
    call(c, f_08814320, 0x0882C8C8u);
    ARG(0) = (uint32_t)S16(s1 + 22);
    ARG(1) = (int32_t)ARG(0) < 2;
    if ((int32_t)ARG(0) > 0) {
        int one = ARG(1) != 0;
        ARG(0) = (int32_t)ARG(0) < 3;
        if (one) {
            ARG(0) = 1;
            *H(s1 + 2) = (uint16_t)ARG(0);
            round_sides_reset(c, 0x0882C97Cu);
        } else if (ARG(0) != 0) {
            *H(s1) = 0;
            *H(s1 + 2) = 0;
            ARG(0) = s1;
            ARG(1) = s0; call(c, f_0882C7A8, 0x0882C9F0u);
            call(c, f_08814ED8, 0x0882C9F8u);
            ARG(0) = 0x092D9E00u;
            ARG(1) = *W(ARG(0) + 32);
            ARG(2) = 0x200;
            ARG(0) = 0x092DF980u; call(c, f_089E11C8, 0x0882CA14u);
            ARG(0) = 0x68D;
            ARG(1) = 0;
            ARG(2) = 4; call(c, f_088969BC, 0x0882CA24u);
            ARG(0) = s1;
            ARG(1) = s0; call(c, f_08828C40, 0x0882CA30u);
        }
    } else {
        int neg = (int32_t)ARG(0) < 0;
        ARG(0) = 2;
        if (!neg) {
            *H(s1 + 2) = (uint16_t)ARG(0);
            round_sides_reset(c, 0x0882C8ECu);
        }
    }
    call(c, f_08822934, 0x0882CA38u);
    call(c, f_08823304, 0x0882CA40u);
    frame_take_s(c, 16, 0);
    frame_take_s(c, 20, 1);
    frame_take_ra(c, 24);
    frame_free(c, 0x20);
}

/* (a): the frame (0x0880A6CC); for the side by a's +53 (1 0x092E3EA0, 2 0x092E4338): with +340
 * clear 0x08892A58 steps it on, else 0x08891DF0; on a confirm the a's +4 step on (by 2 unless
 * +478 is 100), 0x0887C4CC (0x39) and the side's select state reset (+340 2); always 0x08837690,
 * 0x08887AFC and 0x0880B6CC. */
SFA_FUNC(0882CE94, side_select_reset) {
    gaddr s2 = get_s(c, 2);
    gaddr s1 = get_s(c, 1);
    gaddr s0 = get_s(c, 0);
    frame_alloc(c, 0x30);
    frame_keep_s(c, 32, 0);
    s0 = set_s(c, 0, ARG(0));
    frame_keep_s(c, 36, 1);
    s1 = set_s(c, 1, 2);
    ARG(1) = 2;
    ARG(2) = 0x38;
    ARG(3) = 5;
    c->r[8] = 0xB;
    frame_keep_s(c, 40, 2);
    frame_keep_ra(c, 44);
    ARG(0) = 0x089FE104u; call(c, f_0880A6CC, 0x0882CECCu);
    ARG(0) = 0x08E75BA0u;
    ARG(2) = *W(ARG(0) + 12);
    ARG(0) = *W(ARG(0) + 56);
    ARG(1) = (uint32_t)S8(s0 + 53);
    ARG(0) = ARG(2) | ARG(0);
    ARG(2) = 1;
    ARG(0) &= 0xFFFF;
    if (ARG(1) == ARG(2)) s2 = set_s(c, 2, 0x092E3EA0u);
    else if (ARG(1) == s1) s2 = set_s(c, 2, 0x092E4338u);
    ARG(1) = (uint32_t)S8(s2 + 340);
    {
        int active = ARG(1) != 0;
        ARG(0) &= 0x80;
        if (!active) {
            call(c, f_08892A58, 0x0882CF20u);
            if (RESULT == 0) { ARG(0) = s2; call(c, f_08891DF0, 0x0882CF40u); goto tail; }
            ARG(0) = (uint32_t)S8(s2 + 340) + 1;
            *B(s2 + 340) = (uint8_t)ARG(0);
            goto tail;
        }
    }
    if (ARG(0) == 0) goto tail;
    ARG(1) = *H(s2 + 478);
    ARG(2) = 0x64;
    ARG(0) = *H(s0 + 4);
    ARG(0) += ARG(1) != ARG(2) ? 2 : 1;
    *H(s0 + 4) = (uint16_t)ARG(0);
    ARG(0) = 0;
    ARG(1) = 0x39; ARG(2) = 0xC0; call(c, f_0887C4CC, 0x0882CF84u);
    *B(s2 + 432) = 0;
    *B(s2 + 431) = 0;
    *B(s2 + 428) = 0;
    *B(s2 + 385) = 0;
    *B(s2 + 430) = 0;
    *B(s2 + 356) = 0;
    ARG(0) = 0;
    *B(s2 + 451) = 0;
    *H(s2 + 426) = 0;
    ARG(1) = 0;
    *B(s2 + 374) = 0;
    *B(s2 + 373) = 0;
    *H(s2 + 404) = 0;
    ARG(1) = (uint32_t)S8(s2 + 448);
    *W(s2 + 400) = 0;
    *W(s2 + 352) = 0;
    ARG(0) = (uint32_t)S8(s2 + 450);
    *B(s2 + 338) = (uint8_t)ARG(1);
    ARG(1) = 0x90;
    *B(s2 + 386) = (uint8_t)ARG(0);
    *H(s2 + 420) = (uint16_t)ARG(1);
    *H(s2 + 424) = 0;
    *B(s2 + 412) = 0;
    *B(s2 + 336) = 0;
    *B(s2 + 340) = (uint8_t)s1;
    *B(s2 + 341) = 0;
tail:
    call(c, f_08837690, 0x0882D004u);
    call(c, f_08887AFC, 0x0882D00Cu);
    call(c, f_0880B6CC, 0x0882D014u);
    frame_take_s(c, 32, 0);
    frame_take_s(c, 36, 1);
    frame_take_s(c, 40, 2);
    frame_take_ra(c, 44);
    frame_free(c, 0x30);
}


void f_0880B6CC(Cpu *c);
void f_08822934(Cpu *c);
void f_08822EAC(Cpu *c);
void f_08823304(Cpu *c);
void f_08823338(Cpu *c);
void f_08837690(Cpu *c);
void f_0887C4CC(Cpu *c);
void f_08887AFC(Cpu *c);
void f_088E3ED8(Cpu *c);
void f_088E3F44(Cpu *c);
void f_088E3FD0(Cpu *c);
void f_088E40D8(Cpu *c);

/* (a): by the step +6: 0 0x088E3ED8 (0xFF), 0x08822934, 0x08823304, 0x08823338 (6, 0x10..0x14),
 * 0x08822EAC (0x9D, 0) and on; 1 once 0x088E3FD0 is done the four 0x088E40D8 rows, on a confirm
 * on with 0x0887C4CC (0x39); 2 on once 0x088E3F44 is done; 3 0x08822934, 0x08823304 and the
 * page +4 on; always 0x08837690, 0x08887AFC and 0x0880B6CC. */
SFA_FUNC(0882D02C, page_intro_steps) {
    frame_alloc(c, 0x30);
    frame_keep_s(c, 32, 0);
    gaddr s0 = set_s(c, 0, ARG(0));
    ARG(0) = *H(s0 + 6);
    frame_keep_ra(c, 36);
    ARG(1) = (int32_t)ARG(0) < 2;
    if (ARG(1) == 0) {
        ARG(1) = (int32_t)ARG(0) < 3;
        ARG(0) = (int32_t)ARG(0) < 4;
        if (ARG(1) != 0) {
            call(c, f_088E3F44, 0x0882D1B4u);
            ARG(0) = 1;
            if (RESULT != ARG(0)) goto tail;
            ARG(0) = *H(s0 + 6) + 1;
            *H(s0 + 6) = (uint16_t)ARG(0);
        } else if (ARG(0) != 0) {
            call(c, f_08822934, 0x0882D1D8u);
            call(c, f_08823304, 0x0882D1E0u);
            ARG(0) = *H(s0 + 4);
            *H(s0 + 6) = 0;
            ARG(0) += 1;
            *H(s0 + 4) = (uint16_t)ARG(0);
        }
        goto tail;
    }
    ARG(1) = (int32_t)ARG(0) < 3;
    if ((int32_t)ARG(0) < 0) goto tail;
    if ((int32_t)ARG(0) > 0) {
        call(c, f_088E3FD0, 0x0882D0ECu);
        ARG(0) = 1;
        {
            int done = RESULT == ARG(0);
            ARG(0) = 0x08A00000u;
            if (!done) goto tail;
        }
        static const uint16_t rows[4][3] = {
            { 0xE118, 0x38, 0x10 }, { 0xE12C, 0x48, 0x50 }, { 0xE13C, 0x48, 0x60 }, { 0xE14C, 0x38, 0x70 },
        };
        for (int i = 0; i < 4; i++) {
            ARG(0) = 0x089F0000u + rows[i][0];
            ARG(1) = 2;
            ARG(2) = rows[i][1];
            ARG(3) = rows[i][2];
            ARG(4) = 3; call(c, f_088E40D8, 0x0882D110u + 0x1C * i);
            ARG(0) = 0x08A00000u;
        }
        ARG(0) = 0x08E75BA0u;
        ARG(1) = *W(ARG(0) + 12);
        ARG(0) = *W(ARG(0) + 56);
        ARG(0) = ((ARG(1) | ARG(0)) & 0xFFFF) & 0x80;
        if (ARG(0) == 0) goto tail;
        ARG(1) = *H(s0 + 6);
        ARG(0) = 0;
        ARG(1) += 1;
        *H(s0 + 6) = (uint16_t)ARG(1);
        ARG(1) = 0x39;
        ARG(2) = 0xC0; call(c, f_0887C4CC, 0x0882D1A4u);
        goto tail;
    }
    ARG(0) = 0xFF; call(c, f_088E3ED8, 0x0882D064u);
    call(c, f_08822934, 0x0882D06Cu);
    call(c, f_08823304, 0x0882D074u);
    for (int i = 0; i < 5; i++) {
        ARG(0) = 6;
        ARG(1) = 0x10 + i; call(c, f_08823338, 0x0882D080u + 12 * i);
    }
    ARG(0) = 0x9D;
    ARG(1) = 0; call(c, f_08822EAC, 0x0882D0BCu);
    ARG(0) = *H(s0 + 6) + 1;
    *H(s0 + 6) = (uint16_t)ARG(0);
tail:
    call(c, f_08837690, 0x0882D1F8u);
    call(c, f_08887AFC, 0x0882D200u);
    call(c, f_0880B6CC, 0x0882D208u);
    frame_take_s(c, 32, 0);
    frame_take_ra(c, 36);
    frame_free(c, 0x30);
}



void f_088356E8(Cpu *c);
void f_0887C4CC(Cpu *c);

/* The 0883550C cue: 0x0887C4CC (6, 0x38, 0xC0). */
static void cursor_cue(Cpu *c, uint32_t ra) {
    ARG(0) = 6;
    ARG(1) = 0x38;
    ARG(2) = 0xC0; c->r[31] = ra; f_0887C4CC(c);
}

/* The 0883550C held-direction repeat: 0x08B01F4E counted down, at -1 back to 6 and the cue.
 * Returns nonzero when it fired. */
static int cursor_repeat(Cpu *c, uint32_t ra) {
    ARG(0) = 0x08B00000u;
    ARG(1) = (uint32_t)S16(ARG(0) + 8014) - 1;
    ARG(2) = ARG(1) << 16;
    *H(ARG(0) + 8014) = (uint16_t)ARG(1);
    ARG(1) = (uint32_t)((int32_t)ARG(2) >> 16);
    int wait = (int32_t)ARG(1) >= 0;
    ARG(1) = 6;
    if (wait) return 0;
    *H(ARG(0) + 8014) = 6;
    cursor_cue(c, ra);
    return 1;
}

/* (pad, cursor): the pad copied to the stack, the count from the 0x08A0F900 half by 0x088356E8
 * (less 5); a press of up/down (bits 3/2) moves the cursor with wrap (0x08B01F4E 0x14 and the
 * cue), a hold of them repeats through cursor_repeat. Returns the cursor. */
SFA_FUNC(0883550C, cursor_wrap_move) {
    gaddr s1 = get_s(c, 1);
    gaddr s0 = get_s(c, 0);
    frame_alloc(c, 0x80);
    {
        uint32_t w[11];
        for (int i = 0; i < 11; i++) w[i] = *W(ARG(0) + 4 * i);
        frame_keep_s(c, 108, 1);
        s1 = set_s(c, 1, ARG(1) & 0xFF);
        for (int i = 0; i < 11; i++) *W(frame_at(c, 60) + 4 * i) = w[i];
        ARG(2) = w[9];
        ARG(3) = w[7];
        ARG(1) = w[8];
        ARG(0) = w[10];
    }
    frame_keep_s(c, 104, 0);
    frame_keep_ra(c, 112);
    call(c, f_088356E8, 0x0883557Cu);
    ARG(1) = 0x08A0F900u;
    ARG(0) = RESULT + RESULT + ARG(1);
    ARG(1) = *H(ARG(0));
    ARG(0) = *W(frame_at(c, 72));
    ARG(1) += 0xFFFFFFFBu;
    s0 = set_s(c, 0, (uint32_t)((int32_t)(ARG(1) << 16) >> 16));
    ARG(1) = ARG(0) & 0x8;
    if (ARG(1) != 0) {
        ARG(0) = 0x14;
        ARG(1) = 0x08B00000u;
        *H(ARG(1) + 8014) = 0x14;
        cursor_cue(c, 0x088355C4u);
        s1 = set_s(c, 1, (s1 != 0 ? s1 - 1 : s0 - 1) & 0xFF);
        goto out;
    }
    ARG(0) &= 0x4;
    {
        int none = ARG(0) == 0;
        ARG(0) = 0x14;
        if (!none) {
            ARG(1) = 0x08B00000u;
            *H(ARG(1) + 8014) = 0x14;
            cursor_cue(c, 0x08835608u);
            s1 = set_s(c, 1, (s1 + 1) & 0xFF);
            if (s1 == s0) s1 = set_s(c, 1, 0);
            goto out;
        }
    }
    ARG(0) = *W(frame_at(c, 64));
    ARG(1) = ARG(0) & 0x8;
    ARG(0) &= 0x4;
    if (ARG(1) != 0) {
        if (cursor_repeat(c, 0x08835664u))
            s1 = set_s(c, 1, (s1 != 0 ? s1 - 1 : s0 - 1) & 0xFF);
        goto out;
    }
    {
        int none = ARG(0) == 0;
        ARG(0) = 0x08B00000u;
        if (none) goto out;
    }
    if (cursor_repeat(c, 0x088356BCu)) {
        s1 = set_s(c, 1, (s1 + 1) & 0xFF);
        if (s1 == s0) s1 = set_s(c, 1, 0);
    }
out:
    RETURN(s1);
    frame_take_s(c, 104, 0);
    frame_take_s(c, 108, 1);
    frame_take_ra(c, 112);
    frame_free(c, 0x80);
}



void f_08809FC8(Cpu *c);
void f_0880A6CC(Cpu *c);
void f_0880AA74(Cpu *c);
void f_0880B6CC(Cpu *c);
void f_0881DF10(Cpu *c);
void f_08837690(Cpu *c);
void f_0883771C(Cpu *c);
void f_088379B8(Cpu *c);
void f_0887C4CC(Cpu *c);
void f_08886E18(Cpu *c);
void f_08887AFC(Cpu *c);
void f_088E348C(Cpu *c);

/* One 0882CB34 row: 0x0880A6CC (text, 3, 0x90, y) lit (3) when the cursor +22 is this row, else
 * dim (9); then the cursor read back into s3. */
static void option_row_draw(Cpu *c, uint32_t text, uint32_t y, int lit, uint32_t ra_lit, uint32_t ra_dim) {
    ARG(0) = text;
    ARG(1) = 3;
    ARG(2) = 0x90;
    ARG(3) = y;
    ARG(4) = lit ? 3 : 9; c->r[31] = lit ? ra_lit : ra_dim; f_0880A6CC(c);
}

/* (a): up/down move the cursor +22 over three rows with wrap (0x0887C4CC 0x38), a confirm the
 * page +4 on (0x39); the three rows (0x089FE0E0/0x089FE0EC/0x089FE0F8 at 0x9D/0xAD/0xBD) and
 * 0x08837690, 0x088379B8, 0x0883771C, 0x08886E18, 0x08887AFC, 0x0881DF10, 0x0880B6CC. */
SFA_FUNC(0882CB34, three_row_menu) {
    frame_alloc(c, 0x40);
    frame_keep_s(c, 32, 0);
    gaddr s0 = set_s(c, 0, ARG(0));
    ARG(0) = 0x08E75BA0u;
    ARG(1) = *W(ARG(0) + 12);
    ARG(2) = *W(ARG(0) + 56);
    frame_keep_s(c, 40, 2);
    ARG(1) |= ARG(2);
    frame_keep_s(c, 44, 3);
    ARG(1) &= 0xFFFF;
    frame_keep_s(c, 36, 1);
    ARG(0) = 3;
    ARG(2) = ARG(1) & 0x8;
    gaddr s3 = set_s(c, 3, 0x089FE0E0u);
    gaddr s2 = set_s(c, 2, 0x089FE0ECu);
    frame_keep_ra(c, 48);
    gaddr s1 = set_s(c, 1, 0x089FE0F8u);
    if (ARG(2) != 0 || (ARG(2) = ARG(1) & 0x4) != 0) {
        int up = (ARG(1) & 0x8) != 0;
        if (up) {
            *H(s0 + 22) = (uint16_t)(S16(s0 + 22) - 1);
            *H(s0 + 22) = (uint16_t)(S16(s0 + 22) + 3);
        } else {
            *H(s0 + 22) = (uint16_t)(S16(s0 + 22) + 1);
        }
        ARG(1) = (uint32_t)S16(s0 + 22);
        DIV(c, ARG(1), ARG(0));
        ARG(0) = 0;
        ARG(1) = 0x38;
        ARG(2) = 0xC0;
        ARG(3) = c->hi;
        *H(s0 + 22) = (uint16_t)ARG(3); call(c, f_0887C4CC, up ? 0x0882CBC4u : 0x0882CC04u);
    } else {
        ARG(0) = ARG(1) & 0x80;
        if (ARG(0) != 0) {
            ARG(1) = *H(s0 + 4);
            ARG(0) = 0;
            ARG(1) += 1;
            *H(s0 + 4) = (uint16_t)ARG(1);
            ARG(1) = 0x39;
            ARG(2) = 0xC0; f_0887C4CC(c);
        }
    }
    ARG(0) = (uint32_t)S16(s0 + 22);
    option_row_draw(c, s3, 0x9D, ARG(0) == 0, 0x0882CC58u, 0x0882CC74u);
    s3 = set_s(c, 3, (uint32_t)S16(s0 + 22));
    option_row_draw(c, s2, 0xAD, s3 == 1, 0x0882CC9Cu, 0x0882CCB8u);
    s3 = set_s(c, 3, (uint32_t)S16(s0 + 22));
    option_row_draw(c, s1, 0xBD, s3 == 2, 0x0882CCE0u, 0x0882CCFCu);
    call(c, f_08837690, 0x0882CD04u);
    call(c, f_088379B8, 0x0882CD0Cu);
    call(c, f_0883771C, 0x0882CD14u);
    call(c, f_08886E18, 0x0882CD1Cu);
    call(c, f_08887AFC, 0x0882CD24u);
    call(c, f_0881DF10, 0x0882CD2Cu);
    call(c, f_0880B6CC, 0x0882CD34u);
    frame_take_s(c, 32, 0);
    frame_take_s(c, 36, 1);
    frame_take_s(c, 40, 2);
    frame_take_s(c, 44, 3);
    frame_take_ra(c, 48);
    frame_free(c, 0x40);
}

/* (a, b): on a confirm from the side 0x08B01F36 bit 0 names (its pad 0x08E75BA0 +12, else +56)
 * +20 cleared, 0x0887C4CC (0x39), that side's select state reset (as 0882CE94, +340 2), on
 * b's +79 4 the other side (by a's +53) ready (+404/+400 0, +340 1); a's +53/+41/+57 from
 * 0x08B01F36, 0x088E348C (a, 1), 0x08809FC8, 0x0880AA74 and the page 5/5/0; always 0x0880A6CC
 * (0x089FE0D0), 0x08837690 and 0x08887AFC. */
SFA_FUNC(0882D2E0, side_confirm_reset) {
    frame_alloc(c, 0x40);
    frame_keep_s(c, 36, 1);
    gaddr s1 = set_s(c, 1, 0x08B00000u);
    frame_keep_s(c, 32, 0);
    frame_keep_s(c, 44, 3);
    gaddr s0 = set_s(c, 0, ARG(0));
    gaddr s3 = set_s(c, 3, (uint32_t)S8(s1 + 7990) & 0x1);
    ARG(0) = 0x08E75BA0u;
    frame_keep_s(c, 40, 2);
    frame_keep_ra(c, 48);
    gaddr s2 = set_s(c, 2, ARG(1));
    ARG(0) = *W(ARG(0) + (s3 != 0 ? 12 : 56)) & 0xFFFF;
    ARG(0) &= 0x80;
    {
        int none = ARG(0) == 0;
        ARG(0) = 0x08A00000u;
        if (none) goto tail;
    }
    *H(s0 + 20) = 0;
    ARG(0) = 0;
    ARG(1) = 0x39;
    ARG(2) = 0xC0; call(c, f_0887C4CC, 0x0882D34Cu);
    ARG(0) = s3 != 0 ? 0x092E3EA0u : 0x092E4338u;
    *B(ARG(0) + 432) = 0;
    *B(ARG(0) + 431) = 0;
    *B(ARG(0) + 428) = 0;
    *B(ARG(0) + 385) = 0;
    *B(ARG(0) + 430) = 0;
    *B(ARG(0) + 356) = 0;
    *B(ARG(0) + 451) = 0;
    *H(ARG(0) + 426) = 0;
    *B(ARG(0) + 374) = 0;
    *B(ARG(0) + 373) = 0;
    *H(ARG(0) + 404) = 0;
    ARG(2) = (uint32_t)S8(ARG(0) + 448);
    *W(ARG(0) + 400) = 0;
    *W(ARG(0) + 352) = 0;
    ARG(1) = (uint32_t)S8(ARG(0) + 450);
    *B(ARG(0) + 338) = (uint8_t)ARG(2);
    ARG(2) = 0x90;
    *B(ARG(0) + 386) = (uint8_t)ARG(1);
    *H(ARG(0) + 420) = 0x90;
    *H(ARG(0) + 424) = 0;
    *B(ARG(0) + 412) = 0;
    ARG(1) = 2;
    *B(ARG(0) + 336) = 0;
    *B(ARG(0) + 340) = 2;
    *B(ARG(0) + 341) = 0;
    ARG(0) = (uint32_t)S8(s2 + 79);
    ARG(1) = 4;
    if (ARG(0) == ARG(1)) {
        ARG(0) = (uint32_t)S8(s0 + 53) & 0x1;
        ARG(0) = ARG(0) != 0 ? 0x092E4338u : 0x092E3EA0u;
        ARG(1) = 0;
        *H(ARG(0) + 404) = 0;
        ARG(2) = 1;
        *W(ARG(0) + 400) = 0;
        *B(ARG(0) + 340) = 1;
    }
    ARG(1) = (uint32_t)S8(s1 + 7990);
    ARG(0) = s0;
    *B(s0 + 53) = (uint8_t)ARG(1);
    *B(s0 + 41) = (uint8_t)ARG(1);
    *B(s0 + 57) = (uint8_t)ARG(1);
    ARG(1) = 1; call(c, f_088E348C, 0x0882D444u);
    call(c, f_08809FC8, 0x0882D44Cu);
    call(c, f_0880AA74, 0x0882D454u);
    ARG(0) = 5;
    *H(s0 + 2) = 5;
    *H(s0 + 4) = 5;
    *H(s0 + 6) = 0;
    ARG(0) = 0x08A00000u;
tail:
    ARG(1) = 2;
    ARG(2) = 0x58;
    ARG(3) = 5;
    c->r[8] = 0xB;
    ARG(0) = 0x089FE0D0u; call(c, f_0880A6CC, 0x0882D480u);
    call(c, f_08837690, 0x0882D488u);
    call(c, f_08887AFC, 0x0882D490u);
    frame_take_s(c, 32, 0);
    frame_take_s(c, 36, 1);
    frame_take_s(c, 40, 2);
    frame_take_s(c, 44, 3);
    frame_take_ra(c, 48);
    frame_free(c, 0x40);
}



void f_08809BC8(Cpu *c);
void f_08809FC8(Cpu *c);
void f_0880A004(Cpu *c);
void f_0880B6CC(Cpu *c);
void f_08819A20(Cpu *c);
void f_0881DF10(Cpu *c);
void f_0881F684(Cpu *c);
void f_08821F9C(Cpu *c);
void f_0882DB4C(Cpu *c);
void f_0882E0D0(Cpu *c);
void f_0882E264(Cpu *c);
void f_0884A264(Cpu *c);
void f_0884AE40(Cpu *c);
void f_0886469C(Cpu *c);
void f_0888D5B0(Cpu *c);

/* (a): the training/demo restart: the first frame +3 on unless 0x08E7596D; then 0x08E75969/A
 * cleared, the side by 0x08E75945 bit 0 reset by +9 (0x0884A264 0 or 1, +557/+555 cleared),
 * 0x0882DB4C, 0x0880A004, 0x08809BC8 (0x1E); for mode +5 5/6 (+23 clear) or +21 1, or 0x08B02648
 * not the mode and the mode 4 or 0: both fighters 0x0886469C and put back at 0x220/0x2E0 x 0x28,
 * the camera and the round state cleared, and the round restart calls. */
static void demo_round_restart_run(Cpu *c, int entry) {
    switch (entry) {
    case 0: break;
    case 1: goto e_088497F0;
    }
    c->r[29] -= 0x30;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[19];
    ARG(0) = *B(c->r[16] + 3);
    c->r[19] = 0x092E3EA0u;
    c->r[18] = 0x092E4338u;
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 32) = c->r[20];
    *W(c->r[29] + 36) = c->r[31];
    c->r[17] = 0x08E75910u;
    if (ARG(0) == 0) {
        ARG(1) = (uint32_t)S8(c->r[17] + 93);
        ARG(0) += 1;
        if (ARG(1) == 0) *B(c->r[16] + 3) = (uint8_t)ARG(0);
        goto out;
    }
    *B(c->r[17] + 89) = 0;
    ARG(0) = (uint32_t)S8(c->r[17] + 53);
    *B(c->r[17] + 90) = 0;
    ARG(1) = ARG(0) & 0x1;
    ARG(0) = *B(c->r[16] + 9);
    c->r[20] = ARG(1) != 0 ? c->r[18] : c->r[19];
    if (ARG(0) == 0 || (ARG(1) = 1, ARG(0) == ARG(1))) {
        ARG(1) = 1;
        ARG(0) = c->r[20];
        ARG(1) = 0; f_0884A264(c);
        *B(c->r[20] + 557) = 0;
    } else {
e_088497F0:;
        ARG(1) = 2;
        int two = ARG(0) == ARG(1);
        ARG(0) = c->r[20];
        if (two) { ARG(1) = 1; f_0884A264(c); }
        *B(c->r[20] + 557) = 0;
    }
    *B(c->r[20] + 555) = 0; f_0882DB4C(c);
    f_0880A004(c);
    ARG(0) = 0x1E; f_08809BC8(c);
    c->r[20] = *B(c->r[16] + 5);
    ARG(0) = 5;
    {
        int five = c->r[20] == ARG(0);
        ARG(0) = 6;
        if (five || c->r[20] == ARG(0)) {
            ARG(0) = *B(c->r[16] + 23);
            if (ARG(0) != 0) goto restart;
            else { ARG(0) = 0x08B00000u; goto mode; }
        } else {
            ARG(0) = *B(c->r[16] + 21);
            ARG(1) = 1;
            int one = ARG(0) == ARG(1);
            ARG(0) = 0x08B00000u;
            if (one) {
                ARG(0) = *B(c->r[16] + 23);
                if (ARG(0) != 0) goto restart;
                else { ARG(0) = 0x08B00000u; goto mode; }
            } else {
                goto mode;
            }
        }
    }
mode:
    ARG(0) = *W(ARG(0) + 9800);
    {
        int same = ARG(0) == c->r[20];
        ARG(0) = 4;
        if (same) goto out;
    }
    if (c->r[20] != ARG(0) && c->r[20] != 0) goto out;
restart:
    ARG(0) = c->r[19]; f_0886469C(c);
    ARG(0) = c->r[18]; f_0886469C(c);
    ARG(0) = 0x220;
    ARG(1) = 0x28;
    *H(c->r[19] + 18) = 0x220;
    ARG(0) = 1;
    *H(c->r[19] + 22) = 0x28;
    ARG(2) = 1;
    *B(c->r[19] + 11) = 1;
    *B(c->r[19] + 697) = 1;
    *B(c->r[19] + 590) = 0;
    ARG(0) = 0x2E0;
    *H(c->r[18] + 18) = 0x2E0;
    *H(c->r[18] + 22) = 0x28;
    *B(c->r[18] + 11) = 0;
    *B(c->r[18] + 697) = 0;
    *B(c->r[18] + 590) = 0;
    *H(c->r[17] + 22) = 0;
    *H(c->r[17] + 20) = 0;
    *H(c->r[17] + 18) = 0;
    ARG(0) = 0x092E88A0u;
    ARG(1) = (uint32_t)S16(ARG(0) + 10);
    ARG(2) = (uint32_t)S16(ARG(0) + 14);
    *H(ARG(0) + 34) = (uint16_t)ARG(1);
    *H(ARG(0) + 38) = (uint16_t)ARG(2);
    *H(ARG(0) + 18) = (uint16_t)ARG(1);
    *H(ARG(0) + 22) = (uint16_t)ARG(2);
    *H(c->r[17] + 10) = 0;
    *H(c->r[17] + 8) = 0;
    *H(c->r[17] + 6) = 0;
    ARG(0) = 0x092E1228u;
    *B(ARG(0) + 45) = 0;
    *H(c->r[16] + 36) = 0;
    *H(c->r[16] + 34) = 0;
    *H(c->r[16] + 32) = 0;
    *H(c->r[18] + 782) = 0;
    *H(c->r[16] + 30) = 0;
    *H(c->r[19] + 782) = 0;
    *B(c->r[18] + 357) = 0;
    *B(c->r[19] + 357) = 0;
    *B(c->r[16] + 40) = 0;
    *B(c->r[16] + 41) = 0; f_08821F9C(c);
    f_0881F684(c);
    f_0882E0D0(c);
    ARG(0) = 0; f_0882E264(c);
    f_0881DF10(c);
    f_0888D5B0(c);
    f_08819A20(c);
    f_0884AE40(c);
    f_0880B6CC(c);
    f_08809FC8(c);
out:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[19] = *W(c->r[29] + 28);
    c->r[20] = *W(c->r[29] + 32);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}

SFA_FUNC(08849754, demo_round_restart) { demo_round_restart_run(c, 0); }

/* Tails of 08849754, entered at their own points in its frame. */
SFA_FUNC(088497F0, demo_round_restart_tail) { demo_round_restart_run(c, 1); }



void f_08848654(Cpu *c);
void f_088486CC(Cpu *c);
void f_0884A158(Cpu *c);
void f_0887C4CC(Cpu *c);

/* The 08849998 cue: 0x0887C4CC (6, sound, 0xC0). */
static void tm_cue(Cpu *c, uint32_t sound, uint32_t ra) {
    ARG(0) = 6;
    ARG(1) = sound;
    ARG(2) = 0xC0; c->r[31] = ra; f_0887C4CC(c);
}

/* (a, pad): the training menu's settings page. Up/down move the row +22 over 0..4 with wrap;
 * cancel (0x100) leaves (+1..+3 cleared, 0x2F); a confirm (0x80/0x8000) on row 4 leaves (0x39),
 * on row 3 resets (+4 1, +6 0, 0x0884A158, +20 bit 3 off, 0x39); left/right change row 0's +4
 * (1..3 wrapping, which bends +6), row 1's +6 (0..5 skipping the value +4 rules out) and row 2's
 * +12 (0 to the 0x08A1382C limit of the side's +386); then the 0x08848654 title and the three
 * 0x088486CC value texts at 0x08A1372C. */
static void training_settings_page_run(Cpu *c, int entry) {
    switch (entry) {
    case 0: break;
    case 1: goto e_08849A44;
    case 2: ARG(0) = c->r[17] & 0x80; goto e_08849AAC;
    case 3: ARG(0) = c->r[17] & 0x3; goto e_08849B3C;
    case 4: ARG(2) = 1; goto e_08849C94;
    }
    c->r[29] -= 0x30;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = ARG(1) & 0xFFFF;
    ARG(1) = (uint32_t)S8(0x08E75910u + 53);
    *W(c->r[29] + 28) = c->r[19];
    c->r[19] = 6;
    ARG(1) &= 0x1;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 32) = c->r[31];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S8((ARG(1) != 0 ? 0x092E3EA0u : 0x092E4338u) + 386);
    c->r[18] = (ARG(0) + 1) & 0xFF;
    ARG(0) = c->r[17] & 0x8;
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 22);
        ARG(1) = 0xFF;
        ARG(0) -= 1;
        *B(c->r[16] + 22) = (uint8_t)ARG(0);
        ARG(0) &= 0xFF;
        int wrap = ARG(0) == ARG(1);
        ARG(0) = 6;
        if (wrap) { *B(c->r[16] + 22) = 4; ARG(0) = 6; }
        ARG(1) = 0x38;
        ARG(2) = 0xC0; f_0887C4CC(c);
        ARG(0) = c->r[17] & 0x100;
    } else {
e_08849A44:;
        ARG(0) = c->r[17] & 0x4;
        int down = ARG(0) != 0;
        ARG(0) = c->r[17] & 0x100;
        if (down) {
            ARG(0) = *B(c->r[16] + 22);
            ARG(1) = 5;
            ARG(0) += 1;
            *B(c->r[16] + 22) = (uint8_t)ARG(0);
            ARG(0) &= 0xFF;
            if (ARG(0) == ARG(1)) *B(c->r[16] + 22) = 0;
            tm_cue(c, 0x38, 0x08849A7Cu);
            ARG(0) = c->r[17] & 0x100;
        }
    }
    {
        int cancel = ARG(0) != 0;
        ARG(0) = c->r[17] & 0x80;
        if (cancel) {
            *B(c->r[16] + 1) = 0;
            *B(c->r[16] + 2) = 0;
            *B(c->r[16] + 3) = 0;
            tm_cue(c, 0x2F, 0x08849AA4u);
            ARG(0) = 0x08A10000u;
            goto texts;
        }
    }
    {
e_08849AAC:;
        int confirm = ARG(0) != 0;
        ARG(0) = c->r[17] & 0x8000;
        if (!confirm) {
            int other = ARG(0) != 0;
            ARG(0) = c->r[17] & 0x3;
            confirm = other;
        }
        if (confirm) {
            ARG(0) = *B(c->r[16] + 22);
            ARG(1) = 4;
            int four = ARG(0) == ARG(1);
            ARG(1) = 3;
            if (four) {
                *B(c->r[16] + 1) = 0;
                *B(c->r[16] + 2) = 0;
                *B(c->r[16] + 3) = 0;
                tm_cue(c, 0x39, 0x08849AECu);
                ARG(0) = 0x08A10000u;
                goto texts;
            }
            int three = ARG(0) == ARG(1);
            ARG(0) = 0x08A10000u;
            if (!three) goto texts;
            ARG(0) = 1;
            *B(c->r[16] + 4) = 1;
            *B(c->r[16] + 6) = 0;
            ARG(0) = 0; f_0884A158(c);
            ARG(0) = *B(c->r[16] + 20);
            ARG(1) = 0xFFFFFFF7u;
            ARG(0) &= ARG(1);
            *B(c->r[16] + 20) = (uint8_t)ARG(0);
            tm_cue(c, 0x39, 0x08849B34u);
            ARG(0) = 0x08A10000u;
            goto texts;
        }
    }
    {
e_08849B3C:;
        int none = ARG(0) == 0;
        ARG(0) = 0x08A10000u;
        if (none) goto texts;
    }
    ARG(2) = c->r[17] & 0x2;
    ARG(0) = 1;
    c->r[17] = *B(c->r[16] + 22);
    ARG(1) = 2;
    if (ARG(2) != 0) ARG(0) = 0xFFFFFFFFu;
    if (c->r[17] == ARG(1)) {
        ARG(1) = *B(c->r[16] + 12);
        ARG(2) = 0x08A10000u;
        ARG(0) = ARG(1) + ARG(0);
        *B(c->r[16] + 12) = (uint8_t)ARG(0);
        ARG(0) = ARG(2) + 0x382C;
        ARG(3) = *B(c->r[16] + 12);
        ARG(0) = c->r[18] + ARG(0);
        ARG(2) = 0xFF;
        ARG(1) = *B(ARG(0));
        if (ARG(3) == ARG(2)) {
            *B(c->r[16] + 12) = (uint8_t)ARG(1);
            ARG(1) = *B(ARG(0));
        }
        ARG(0) = *B(c->r[16] + 12);
        ARG(1) += 1;
        if (ARG(0) == ARG(1)) *B(c->r[16] + 12) = 0;
        tm_cue(c, 0x38, 0x08849BB8u);
        ARG(0) = 0x08A10000u;
        goto texts;
    }
    {
        int not0 = c->r[17] != 0;
        ARG(2) = 1;
        if (not0) goto row1;
    }
    ARG(2) = *B(c->r[16] + 4);
    ARG(0) = ARG(2) + ARG(0);
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    ARG(2) = *B(c->r[16] + 4);
    {
        int set = ARG(2) != 0;
        ARG(0) = *B(c->r[16] + 6);
        if (!set) {
            ARG(2) = 3;
            *B(c->r[16] + 4) = 3;
            ARG(2) = *B(c->r[16] + 4);
        }
    }
    ARG(3) = 4;
    {
        int four = ARG(2) == ARG(3);
        ARG(2) = 1;
        if (four) *B(c->r[16] + 4) = 1;
    }
    {
        int two = ARG(0) == ARG(1);
        ARG(1) = 3;
        if (two) {
            ARG(1) = *B(c->r[16] + 4);
            ARG(2) = (int32_t)ARG(1) < 2;
            if (ARG(2) == 0) {
                ARG(0) = (int32_t)ARG(1) < 3;
                int lt3 = ARG(0) != 0;
                ARG(0) = 3;
                if (lt3) {
                    *B(c->r[16] + 6) = 3;
                    ARG(0) = *B(c->r[16] + 6);
                } else {
                    *B(c->r[16] + 6) = 0;
                    ARG(0) = *B(c->r[16] + 6);
                }
                ARG(1) = 3;
            } else if ((int32_t)ARG(1) <= 0) {
                *B(c->r[16] + 6) = 0;
                ARG(0) = *B(c->r[16] + 6);
                ARG(1) = 3;
            } else {
                ARG(1) = 3;
            }
        }
    }
    {
        int three = ARG(0) == ARG(1);
        ARG(0) = 6;
        if (three) {
            ARG(0) = *B(c->r[16] + 4);
            ARG(1) = (int32_t)ARG(0) < 2;
            if (ARG(1) == 0) {
                ARG(0) = (int32_t)ARG(0) < 3;
                int lt3 = ARG(0) != 0;
                ARG(0) = 6;
                if (!lt3) { *B(c->r[16] + 6) = 0; ARG(0) = 6; }
            } else {
                int le0 = (int32_t)ARG(0) <= 0;
                ARG(0) = 2;
                if (le0) *B(c->r[16] + 6) = 0;
                else *B(c->r[16] + 6) = 2;
                ARG(0) = 6;
            }
        }
    }
    ARG(1) = 0x38;
    ARG(2) = 0xC0; f_0887C4CC(c);
    ARG(0) = 0x08A10000u;
    goto texts;
row1:
e_08849C94:;
    if (c->r[17] != ARG(2)) { ARG(0) = 0x08A10000u; goto texts; }
    ARG(2) = *B(c->r[16] + 6);
    c->r[8] = 0xFF;
    ARG(2) += ARG(0);
    *B(c->r[16] + 6) = (uint8_t)ARG(2);
    ARG(3) = *B(c->r[16] + 6);
    {
        int wrap = ARG(3) == c->r[8];
        ARG(2) = *B(c->r[16] + 4);
        if (wrap) {
            ARG(3) = 5;
            *B(c->r[16] + 6) = 5;
            ARG(3) = *B(c->r[16] + 6);
        }
    }
    {
        int six = ARG(3) == c->r[19];
        c->r[8] = (int32_t)ARG(2) < 2;
        if (six) {
            *B(c->r[16] + 6) = 0;
            ARG(3) = *B(c->r[16] + 6);
        }
    }
    if (c->r[8] == 0) {
        ARG(2) = (int32_t)ARG(2) < 3;
        int z = ARG(2) == 0;
        ARG(2) = 3;
        if (z) goto r1_skip;
        int ne = ARG(3) != ARG(1);
        ARG(0) = ARG(3) + ARG(0);
        if (!ne) *B(c->r[16] + 6) = (uint8_t)ARG(0);
        goto r1_cue;
    }
    {
        int le0 = (int32_t)ARG(2) <= 0;
        ARG(2) = 3;
        if (le0) goto r1_skip;
        ARG(1) = 3;
        int ne = ARG(3) != ARG(1);
        ARG(0) = ARG(3) + ARG(0);
        if (!ne) *B(c->r[16] + 6) = (uint8_t)ARG(0);
        goto r1_cue;
    }
r1_skip:
    if (ARG(3) == ARG(2)) {
        ARG(0) += ARG(0);
    } else if (ARG(3) != ARG(1)) {
        ARG(0) = 6;
        goto r1_sound;
    } else {
        ARG(0) += ARG(0);
    }
    ARG(0) = ARG(3) + ARG(0);
    *B(c->r[16] + 6) = (uint8_t)ARG(0);
r1_cue:
    ARG(0) = 6;
r1_sound:
    ARG(1) = 0x38;
    ARG(2) = 0xC0; f_0887C4CC(c);
    ARG(0) = 0x08A10000u;
texts:
    ARG(1) = 6;
    ARG(0) += 0x36E4; f_08848654(c);
    ARG(0) = 0x08A10000u;
    ARG(1) = *B(c->r[16] + 22);
    c->r[17] = ARG(0) + 0x372C;
    ARG(2) = *B(c->r[16] + 4);
    ARG(0) = c->r[17]; f_088486CC(c);
    ARG(1) = *B(c->r[16] + 22);
    ARG(2) = *B(c->r[16] + 6);
    ARG(0) = c->r[17] + 8; f_088486CC(c);
    ARG(0) = c->r[18] << 3;
    ARG(1) = c->r[17] + 0x10;
    ARG(0) += ARG(1);
    ARG(1) = *B(c->r[16] + 22);
    ARG(2) = *B(c->r[16] + 12); f_088486CC(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[19] = *W(c->r[29] + 28);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

SFA_FUNC(08849998, training_settings_page) { training_settings_page_run(c, 0); }

/* Tails of 08849998, entered at their own points in its frame. */
SFA_FUNC(08849A44, training_settings_tail_down) { training_settings_page_run(c, 1); }

SFA_FUNC(08849AAC, training_settings_tail_confirm) { training_settings_page_run(c, 2); }

SFA_FUNC(08849B3C, training_settings_tail_lr) { training_settings_page_run(c, 3); }

SFA_FUNC(08849C94, training_settings_tail_row1) { training_settings_page_run(c, 4); }



void f_088483BC(Cpu *c);
void f_088483EC(Cpu *c);
void f_08848654(Cpu *c);
void f_088486CC(Cpu *c);
void f_0884A158(Cpu *c);
void f_0887C4CC(Cpu *c);

/* 08848C04: the cursor cue 0x0887C4CC (6, sound, 0xC0). */
static void ts_cue(Cpu *c, uint32_t sound, uint32_t ra) {
    ARG(0) = 6;
    ARG(1) = sound;
    ARG(2) = 0xC0; c->r[31] = ra; f_0887C4CC(c);
}

/* 08848C04: a value byte stepped by s1 within 0..top (wrapping at 0xFF to top, at limit to 0),
 * then the cue. */
static void ts_wrap_step(Cpu *c, uint32_t off, uint32_t top, uint32_t limit_reg, int ff_reg, uint32_t ra) {
    ARG(0) = *B(c->r[16] + off) + c->r[17];
    c->r[ff_reg] = 0xFF;
    *B(c->r[16] + off) = (uint8_t)ARG(0);
    ARG(0) = *B(c->r[16] + off);
    int wrap = ARG(0) == c->r[ff_reg];
    ARG(0) = top;
    if (wrap) *B(c->r[16] + off) = (uint8_t)top;
    ARG(0) = *B(c->r[16] + off);
    if (ARG(0) == c->r[limit_reg]) *B(c->r[16] + off) = 0;
    ts_cue(c, 0x38, ra);
}

/* 08848C04: a per-character value (0x088483BC / 0x088483EC for the side s3) stepped by s1 over
 * its three choices. */
static void ts_char_step(Cpu *c, uint32_t off, uint32_t ra) {
    ARG(0) = *B(c->r[16] + off);
    ARG(1) = c->r[19]; c->r[31] = ra; f_088483BC(c);
    ARG(0) = (((RESULT + c->r[17]) & 0xFF) + 3) & 0xFF;
    DIV(c, ARG(0), c->r[22]);
    ARG(1) = c->r[19];
    ARG(0) = c->hi & 0xFF; c->r[31] = ra + 0x24; f_088483EC(c);
    *B(c->r[16] + off) = (uint8_t)RESULT;
    ts_cue(c, 0x38, ra + 0x38);
}

/* 08848C04: one value text 0x088486CC (text, the row +22, value). */
static void ts_text(Cpu *c, uint32_t text, uint32_t value, uint32_t ra) {
    ARG(1) = *B(c->r[16] + 22);
    ARG(2) = value;
    ARG(0) = text; c->r[31] = ra; f_088486CC(c);
}

/* 08848C04: one per-character value text (0x088483BC then 0x088486CC). */
static void ts_char_text(Cpu *c, uint32_t text, uint32_t off, uint32_t ra) {
    ARG(0) = *B(c->r[16] + off);
    c->r[17] = text;
    c->r[18] = *B(c->r[16] + 22);
    ARG(1) = c->r[19]; c->r[31] = ra; f_088483BC(c);
    ARG(0) = c->r[17];
    ARG(1) = c->r[18];
    ARG(2) = RESULT; c->r[31] = ra + 0x10; f_088486CC(c);
}

/* (a, pad): the training menu's main page (twelve rows at +22). Up/down move the row with wrap;
 * cancel leaves (+1..+3 cleared, +23 1, 0x2F); a confirm on row 11 leaves (0x39), on row 10
 * resets (+5 1, +7 0, 0x0884A158 1, the values cleared, +48 1); left/right change the row's
 * value: 0 the mode +5 (1..6, which bends +7), 1 +7 (0..5, skipping the value +5 rules out),
 * 2 +13 (to the 0x08A137C8 limit of the side's +386), 3/7 +9/+10 (0..2), 4 +48 (0..2), 5/8/9 the
 * per-character +14/+15/+16, 6 +8 (0..5); then the 0x08848654 title and the eleven value texts
 * at 0x08A13630. */
static void training_main_run(Cpu *c, int entry) {
    int ci = 0;
    switch (entry) {
    case 0: break;
    case 1: goto e_8CE4;
    case 2: ARG(0) = c->r[17] & 0x3; goto e_8DF0;
    case 3: goto e_8E88;
    case 4: ARG(2) = 1; goto e_8EF4;
    case 5: goto e_8F50;
    case 6: c->r[22] = 3; goto e_900C;
    case 7: ARG(1) = 7; goto e_905C;
    case 8: ARG(1) = 2; goto e_90AC;
    case 9: ARG(1) = 4; goto e_9110;
    default: ARG(1) = entry == 10 ? 5 : entry == 11 ? 8 : 9; ci = entry - 10; goto e_chars;
    }
    c->r[29] -= 0x30;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = ARG(1) & 0xFFFF;
    ARG(1) = (uint32_t)S8(0x08E75910u + 53);
    *W(c->r[29] + 32) = c->r[20];
    c->r[20] = 0x08A13630u;
    *W(c->r[29] + 36) = c->r[21];
    ARG(1) &= 0x1;
    c->r[21] = c->r[20] + 0x10;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[19];
    *W(c->r[29] + 40) = c->r[22];
    *W(c->r[29] + 44) = c->r[31];
    c->r[16] = ARG(0);
    ARG(0) = ARG(1) != 0 ? 0x092E4338u : 0x092E3EA0u;
    ARG(1) = (uint32_t)S8(ARG(0) + 386);
    c->r[19] = (uint32_t)S8(ARG(0) + 337);
    c->r[18] = (ARG(1) + 1) & 0xFF;
    ARG(0) = c->r[18] << 3;
    c->r[19] &= 0xFF;
    c->r[21] = ARG(0) + c->r[21];
    ARG(0) = c->r[17] & 0x8;
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 22);
        ARG(1) = 0xFF;
        ARG(0) -= 1;
        *B(c->r[16] + 22) = (uint8_t)ARG(0);
        ARG(0) &= 0xFF;
        int wrap = ARG(0) == ARG(1);
        ARG(0) = 6;
        if (wrap) { *B(c->r[16] + 22) = 0xB; ARG(0) = 6; }
        ARG(1) = 0x38;
        ARG(2) = 0xC0; f_0887C4CC(c);
        ARG(0) = c->r[17] & 0x100;
    } else {
    e_8CE4:
        ARG(0) = c->r[17] & 0x4;
        int down = ARG(0) != 0;
        ARG(0) = c->r[17] & 0x100;
        if (down) {
            ARG(0) = *B(c->r[16] + 22);
            ARG(1) = 0xC;
            ARG(0) += 1;
            *B(c->r[16] + 22) = (uint8_t)ARG(0);
            ARG(0) &= 0xFF;
            if (ARG(0) == ARG(1)) *B(c->r[16] + 22) = 0;
            ts_cue(c, 0x38, 0x08848D1Cu);
            ARG(0) = c->r[17] & 0x100;
        }
    }
    {
        int cancel = ARG(0) != 0;
        ARG(0) = c->r[17] & 0x80;
        if (cancel) {
            *B(c->r[16] + 1) = 0;
            *B(c->r[16] + 2) = 0;
            *B(c->r[16] + 3) = 0;
            ts_cue(c, 0x2F, 0x08848D44u);
            ARG(0) = 1;
            *B(c->r[16] + 23) = 1;
            ARG(0) = 0x08A10000u;
            goto texts;
        }
    }
    {
        int confirm = ARG(0) != 0;
        ARG(0) = c->r[17] & 0x8000;
        if (!confirm) {
            int other = ARG(0) != 0;
            ARG(0) = c->r[17] & 0x3;
            confirm = other;
        }
        if (confirm) {
            ARG(0) = *B(c->r[16] + 22);
            ARG(1) = 0xB;
            int eleven = ARG(0) == ARG(1);
            ARG(1) = 0xA;
            if (eleven) {
                *B(c->r[16] + 1) = 0;
                *B(c->r[16] + 2) = 0;
                ARG(0) = 1;
                *B(c->r[16] + 3) = 0;
                *B(c->r[16] + 23) = 1;
                ts_cue(c, 0x39, 0x08848D94u);
                ARG(0) = *B(c->r[16] + 22);
                ARG(1) = 0xA;
            }
            int ten = ARG(0) == ARG(1);
            ARG(0) = 0x08A10000u;
            if (!ten) goto texts;
            ARG(0) = 1;
            *B(c->r[16] + 5) = 1;
            *B(c->r[16] + 7) = 0;
            c->r[17] = 1;
            ARG(0) = 1; f_0884A158(c);
            *B(c->r[16] + 8) = 0;
            *B(c->r[16] + 9) = 0;
            *B(c->r[16] + 48) = (uint8_t)c->r[17];
            *B(c->r[16] + 16) = 0;
            *B(c->r[16] + 15) = 0;
            *B(c->r[16] + 14) = 0;
            *B(c->r[16] + 10) = 0;
            ts_cue(c, 0x39, 0x08848DE8u);
            ARG(0) = 0x08A10000u;
            goto texts;
        }
    }
e_8DF0:
    {
        int none = ARG(0) == 0;
        ARG(0) = 0x08A10000u;
        if (none) goto texts;
    }
    ARG(0) = c->r[17];
    ARG(2) = ARG(0) & 0x2;
    c->r[17] = 1;
    ARG(0) = *B(c->r[16] + 22);
    ARG(1) = 6;
    if (ARG(2) != 0) c->r[17] = 0xFFFFFFFFu;
    ARG(2) = 1;
    if (ARG(0) == 0) {
        ARG(1) = *B(c->r[16] + 5);
        ARG(0) = *B(c->r[16] + 7);
        ARG(1) += c->r[17];
        *B(c->r[16] + 5) = (uint8_t)ARG(1);
        ARG(1) = *B(c->r[16] + 5);
        {
            int set = ARG(1) != 0;
            c->r[17] = 3;
            if (!set) {
                ARG(1) = 6;
                *B(c->r[16] + 5) = 6;
                ARG(1) = *B(c->r[16] + 5);
            }
        }
        ARG(2) = 7;
        {
            int seven = ARG(1) == ARG(2);
            ARG(1) = 2;
            if (seven) { *B(c->r[16] + 5) = 1; ARG(1) = 2; }
        }
        if (ARG(0) == ARG(1)) {
            ARG(1) = *B(c->r[16] + 5);
            ARG(2) = (int32_t)ARG(1) < 2;
            if (ARG(2) == 0) {
            e_8E88:
                ARG(0) = (int32_t)ARG(1) < 3;
                int lt3 = ARG(0) != 0;
                ARG(0) = 3;
                if (lt3) {
                    *B(c->r[16] + 7) = 3;
                    ARG(0) = *B(c->r[16] + 7);
                } else {
                    *B(c->r[16] + 7) = 0;
                    ARG(0) = *B(c->r[16] + 7);
                }
            } else if ((int32_t)ARG(1) <= 0) {
                *B(c->r[16] + 7) = 0;
                ARG(0) = *B(c->r[16] + 7);
            }
        }
        {
            int three = ARG(0) == c->r[17];
            ARG(0) = 6;
            if (three) {
                ARG(0) = *B(c->r[16] + 5);
                ARG(1) = (int32_t)ARG(0) < 2;
                if (ARG(1) == 0) {
                    ARG(0) = (int32_t)ARG(0) < 3;
                    int lt3 = ARG(0) != 0;
                    ARG(0) = 6;
                    if (!lt3) { *B(c->r[16] + 7) = 0; ARG(0) = 6; }
                } else {
                    int le0 = (int32_t)ARG(0) <= 0;
                    ARG(0) = 2;
                    *B(c->r[16] + 7) = le0 ? 0 : 2;
                    ARG(0) = 6;
                }
            }
        }
        ARG(1) = 0x38;
        ARG(2) = 0xC0; f_0887C4CC(c);
        ARG(0) = 0x08A10000u;
        goto texts;
    }
e_8EF4:
    if (ARG(0) == ARG(2)) {
        ARG(0) = *B(c->r[16] + 7) + c->r[17];
        ARG(3) = 0xFF;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(2) = *B(c->r[16] + 7);
        {
            int wrap = ARG(2) == ARG(3);
            ARG(0) = *B(c->r[16] + 5);
            if (wrap) {
                ARG(2) = 5;
                *B(c->r[16] + 7) = 5;
                ARG(2) = *B(c->r[16] + 7);
            }
        }
        {
            int six = ARG(2) == ARG(1);
            ARG(1) = (int32_t)ARG(0) < 2;
            if (six) {
                *B(c->r[16] + 7) = 0;
                ARG(2) = *B(c->r[16] + 7);
            }
        }
        if (ARG(1) == 0) {
        e_8F50:
            ARG(0) = (int32_t)ARG(0) < 3;
            int z = ARG(0) == 0;
            ARG(0) = 3;
            if (z) goto r1_skip;
            ARG(0) = 2;
            int ne = ARG(2) != ARG(0);
            ARG(0) = 6;
            if (ne) goto r1_sound;
            ARG(0) = ARG(2) + c->r[17];
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            goto r1_cue;
        }
        {
            int le0 = (int32_t)ARG(0) <= 0;
            ARG(0) = 3;
            if (le0) goto r1_skip;
            ARG(0) = 3;
            int ne = ARG(2) != ARG(0);
            ARG(0) = 6;
            if (ne) goto r1_sound;
            ARG(0) = ARG(2) + c->r[17];
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            goto r1_cue;
        }
    r1_skip:
        {
            int eq = ARG(2) == ARG(0);
            ARG(0) = c->r[17] + c->r[17];
            if (!eq) {
                ARG(0) = 2;
                int ne = ARG(2) != ARG(0);
                ARG(0) = 6;
                if (ne) goto r1_sound;
                ARG(0) = c->r[17] + c->r[17];
            }
        }
        ARG(0) = ARG(2) + ARG(0);
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
    r1_cue:
        ARG(0) = 6;
    r1_sound:
        ARG(1) = 0x38;
        ARG(2) = 0xC0; f_0887C4CC(c);
        ARG(0) = 0x08A10000u;
        goto texts;
    }
    {
        int other = ARG(0) != ARG(1);
        c->r[22] = 3;
        if (!other) { ts_wrap_step(c, 8, 5, 5, 6, 0x08849004u); ARG(0) = 0x08A10000u; goto texts; }
    }
e_900C:
    {
        int other = ARG(0) != c->r[22];
        ARG(1) = 7;
        if (!other) { ts_wrap_step(c, 9, 2, 22, 5, 0x08849054u); ARG(0) = 0x08A10000u; goto texts; }
    }
e_905C:
    {
        int other = ARG(0) != ARG(1);
        ARG(1) = 2;
        if (!other) { ts_wrap_step(c, 10, 2, 22, 5, 0x088490A4u); ARG(0) = 0x08A10000u; goto texts; }
    }
e_90AC:
    {
        int other = ARG(0) != ARG(1);
        ARG(1) = 4;
        if (!other) {
            ARG(0) = *B(c->r[16] + 13) + c->r[17];
            ARG(1) = 0x08A10000u;
            *B(c->r[16] + 13) = (uint8_t)ARG(0);
            ARG(0) = 0x08A137C8u;
            ARG(2) = *B(c->r[16] + 13);
            c->r[18] += ARG(0);
            ARG(1) = 0xFF;
            ARG(0) = *B(c->r[18]);
            if (ARG(2) == ARG(1)) {
                *B(c->r[16] + 13) = (uint8_t)ARG(0);
                ARG(0) = *B(c->r[18]);
            }
            ARG(1) = *B(c->r[16] + 13);
            ARG(0) += 1;
            if (ARG(1) == ARG(0)) *B(c->r[16] + 13) = 0;
            ts_cue(c, 0x38, 0x08849108u);
            ARG(0) = 0x08A10000u;
            goto texts;
        }
    }
e_9110:
    {
        int other = ARG(0) != ARG(1);
        ARG(1) = 5;
        if (!other) {
            ARG(0) = (uint32_t)S8(c->r[16] + 48) & 0xFF;
            ARG(0) = (((ARG(0) + c->r[17]) & 0xFF) + 3) & 0xFF;
            DIV(c, ARG(0), c->r[22]);
            ARG(0) = 6;
            ARG(1) = 0x38;
            ARG(2) = 0xC0;
            ARG(3) = c->hi;
            *B(c->r[16] + 48) = (uint8_t)ARG(3); f_0887C4CC(c);
            ARG(0) = 0x08A10000u;
            goto texts;
        }
    }
    {
        static const struct { uint8_t row, off; uint32_t ra; } chars[3] = {
            { 5, 14, 0x08849170u }, { 8, 15, 0x088491C8u }, { 9, 16, 0x08849220u },
        };
    e_chars:
        for (int i = ci; i < 3; i++) {
            int other = ARG(0) != ARG(1);
            if (i < 2) ARG(1) = chars[i + 1].row;
            else if (other) ARG(0) = 0x08A10000u;
            if (!other) { ts_char_step(c, chars[i].off, chars[i].ra); ARG(0) = 0x08A10000u; goto texts; }
        }
        goto texts;
    }
texts:
    ARG(1) = 0xD;
    ARG(0) += 0x3594; f_08848654(c);
    ts_text(c, c->r[20], *B(c->r[16] + 5), 0x08849278u);
    ts_text(c, c->r[20] + 8, *B(c->r[16] + 7), 0x08849288u);
    ts_text(c, c->r[21], *B(c->r[16] + 13), 0x08849298u);
    ts_text(c, c->r[20] + 0x28, *B(c->r[16] + 9), 0x088492A8u);
    ts_text(c, c->r[20] + 0x30, (uint32_t)S8(c->r[16] + 48) & 0xFF, 0x088492BCu);
    ts_char_text(c, c->r[20] + 0x38, 14, 0x088492D0u);
    ts_text(c, c->r[20] + 0x40, *B(c->r[16] + 8), 0x088492F0u);
    ts_text(c, c->r[20] + 0x48, *B(c->r[16] + 10), 0x08849300u);
    ts_char_text(c, c->r[20] + 0x50, 15, 0x08849314u);
    ARG(0) = *B(c->r[16] + 16);
    c->r[17] = c->r[20] + 0x58;
    c->r[16] = *B(c->r[16] + 22);
    ARG(1) = c->r[19]; f_088483BC(c);
    ARG(0) = c->r[17];
    ARG(1) = c->r[16];
    ARG(2) = RESULT; f_088486CC(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[19] = *W(c->r[29] + 28);
    c->r[20] = *W(c->r[29] + 32);
    c->r[21] = *W(c->r[29] + 36);
    c->r[22] = *W(c->r[29] + 40);
    c->r[31] = *W(c->r[29] + 44);
    c->r[29] += 0x30;
}

SFA_FUNC(08848C04, training_main_page) { training_main_run(c, 0); }

/* Tails of 08848C04's training main page, entered at its checks in its 0x30 frame. */
SFA_FUNC(08848CE4, training_main_tail_down) { training_main_run(c, 1); }

SFA_FUNC(08848DF0, training_main_tail_lr) { training_main_run(c, 2); }

SFA_FUNC(08848E88, training_main_tail_mode) { training_main_run(c, 3); }

SFA_FUNC(08848EF4, training_main_tail_row1) { training_main_run(c, 4); }

SFA_FUNC(08848F50, training_main_tail_row1b) { training_main_run(c, 5); }

SFA_FUNC(0884900C, training_main_tail_row3) { training_main_run(c, 6); }

SFA_FUNC(0884905C, training_main_tail_row7) { training_main_run(c, 7); }

SFA_FUNC(088490AC, training_main_tail_row2) { training_main_run(c, 8); }

SFA_FUNC(08849110, training_main_tail_row4) { training_main_run(c, 9); }

SFA_FUNC(08849158, training_main_tail_row5) { training_main_run(c, 10); }

SFA_FUNC(088491B0, training_main_tail_row8) { training_main_run(c, 11); }

SFA_FUNC(08849208, training_main_tail_row9) { training_main_run(c, 12); }


void f_0880A6CC(Cpu *c);
void f_0880B6CC(Cpu *c);
void f_0881DF10(Cpu *c);
void f_0882C384(Cpu *c);
void f_0882C410(Cpu *c);
void f_0882C4D0(Cpu *c);
void f_0882C558(Cpu *c);
void f_08837690(Cpu *c);
void f_0883771C(Cpu *c);
void f_088379B8(Cpu *c);
void f_0887C4CC(Cpu *c);
void f_08886E18(Cpu *c);
void f_08887AFC(Cpu *c);
void f_088D2B5C(Cpu *c);

static void t_call0(Cpu *c, void (*fn)(Cpu *), uint32_t back) { c->r[31] = back; fn(c); }

static void t_call3(Cpu *c, uint32_t a, uint32_t b, uint32_t d, void (*fn)(Cpu *), uint32_t back) {
    ARG(0) = a; ARG(1) = b; ARG(2) = d; c->r[31] = back; fn(c);
}

/* The rest of 0882C0A4's grid menu from step `from` of its direction checks (0-3 the new
 * presses 4/1/8/2 with the pressed word in a1, 4-7 the held ones with the held word in a0), in
 * its 0x40 frame (x s0, y s1, the pad s2). */
static void grid_menu_rest(Cpu *c, int from) {
    static void (*const move[4])(Cpu *) = { f_0882C384, f_0882C410, f_0882C4D0, f_0882C558 };
    static const uint32_t bit[4] = { 4, 1, 8, 2 };
    static const uint32_t back_new[4] = { 0x0882C110u, 0x0882C138u, 0x0882C160u, 0x0882C184u };
    static const uint32_t back_held[4] = { 0x0882C1C8u, 0x0882C208u, 0x0882C248u, 0x0882C284u };
    const uint32_t wait = 0x08B01F35u;
    uint32_t x = c->r[16], y = c->r[17], pad = c->r[18];
    int done = 0;
    if (from < 4) {
        uint32_t pressed = ARG(1);
        for (int i = from; i < 4 && !done; i++) {
            if (pressed & bit[i]) {
                *B(wait) = 0x14;
                call1(c, y, move[i], back_new[i]);
                done = 1;
            }
        }
        from = 4;
        if (!done) ARG(0) = *W(pad + 4);
    }
    if (!done) {
        uint32_t held = ARG(0);
        for (int i = from - 4; i < 4; i++) {
            if (held & bit[i]) {
                int32_t t = S8(wait) - 1;
                *B(wait) = (uint8_t)t;
                if ((int8_t)t < 0) {
                    *B(wait) = 6;
                    call1(c, y, move[i], back_held[i]);
                }
                break;
            }
        }
    }
    uint32_t buttons = *W(pad + 12);
    c->r[18] = buttons;
    if (buttons & 0x8080) {
        *H(x + 4) = (uint16_t)(*H(x + 4) + 1);
        t_call3(c, 0, 0x39, 0xC0, f_0887C4CC, 0x0882C2B0u);
        int32_t mode = S8(y + 79);
        if (mode == (int32_t)c->r[19] || mode == 4) *H(y + 56) = 3;
        else if (mode == 6) {
            int32_t side = S8(x + 53);
            c->r[16] = (uint32_t)side;
            if (side & 1) *H(y + 56) = 1;
            else if (side & 2) *H(y + 56) = 2;
        }
    } else if (buttons & 0x100) {
        *B(y + 79) = 0;
        *H(x + 4) = (uint16_t)(*H(x + 4) + 1);
        t_call3(c, 0, 0x39, 0xC0, f_0887C4CC, 0x0882C334u);
    }
    ARG(1) = 2; ARG(2) = 0x58; ARG(3) = 5; c->r[8] = 0xB;
    call1(c, 0x089FE0D0u, f_0880A6CC, 0x0882C350u);
    t_call0(c, f_08887AFC, 0x0882C358u);
    t_call0(c, f_0880B6CC, 0x0882C360u);
    t_call0(c, f_088D2B5C, 0x0882C368u);
    for (int k = 0; k < 4; k++) c->r[16 + k] = *W(c->r[29] + 32 + 4 * k);
    c->r[31] = *W(c->r[29] + 48);
    c->r[29] += 0x40;
}

/* Tails of 0882C0A4's grid menu (entered from its direction checks). */
SFA_FUNC(0882C118, grid_menu_tail_new1) { grid_menu_rest(c, 1); }

SFA_FUNC(0882C140, grid_menu_tail_new8) { grid_menu_rest(c, 2); }

SFA_FUNC(0882C168, grid_menu_tail_new2) { grid_menu_rest(c, 3); }

SFA_FUNC(0882C1D0, grid_menu_tail_held1) { grid_menu_rest(c, 5); }

SFA_FUNC(0882C210, grid_menu_tail_held8) { grid_menu_rest(c, 6); }

SFA_FUNC(0882C250, grid_menu_tail_held2) { grid_menu_rest(c, 7); }

/* Tail of 0882CB34's three-row menu (a1 the pad word, after up/down): a confirm moves the page
 * +4 on (0x39); the three rows (s3/s2/s1 their texts) lit by the cursor +22, then the seven
 * calls of the frame; its 0x40 frame (s0..s3, ra) popped. */
SFA_FUNC(0882CC0C, three_row_menu_tail) {
    static const uint8_t y[3] = { 0x9D, 0xAD, 0xBD };
    static const uint32_t ra_lit[3] = { 0x0882CC58u, 0x0882CC9Cu, 0x0882CCE0u };
    static const uint32_t ra_dim[3] = { 0x0882CC74u, 0x0882CCB8u, 0x0882CCFCu };
    if (ARG(1) & 0x80) {
        *H(c->r[16] + 4) = (uint16_t)(*H(c->r[16] + 4) + 1);
        t_call3(c, 0, 0x39, 0xC0, f_0887C4CC, 0x0882CC34u);
    }
    uint32_t text[3] = { c->r[19], c->r[18], c->r[17] };
    for (int i = 0; i < 3; i++) {
        int lit = S16(c->r[16] + 22) == i;
        ARG(1) = 3; ARG(2) = 0x90; ARG(3) = y[i]; c->r[8] = lit ? 3 : 9;
        call1(c, text[i], f_0880A6CC, lit ? ra_lit[i] : ra_dim[i]);
        c->r[19] = (uint32_t)S16(c->r[16] + 22);
    }
    t_call0(c, f_08837690, 0x0882CD04u);
    t_call0(c, f_088379B8, 0x0882CD0Cu);
    t_call0(c, f_0883771C, 0x0882CD14u);
    t_call0(c, f_08886E18, 0x0882CD1Cu);
    t_call0(c, f_08887AFC, 0x0882CD24u);
    t_call0(c, f_0881DF10, 0x0882CD2Cu);
    t_call0(c, f_0880B6CC, 0x0882CD34u);
    for (int k = 0; k < 4; k++) c->r[16 + k] = *W(c->r[29] + 32 + 4 * k);
    c->r[31] = *W(c->r[29] + 48);
    c->r[29] += 0x40;
}



void f_088351E0(Cpu *c);

SFA_FUNC(08848614, call_351e0) { framed_call(c, 0x10, 0, f_088351E0, 0x08848624u); }



void f_0884A1EC(Cpu *c);

/* (): the training state at 0x0950FF60 (+18, +25, +30..+36) cleared, then 0x0884A1EC. */
SFA_FUNC(0884A07C, training_state_clear) {
    frame_ra_in_at(c, 0x10, 0);
    ARG(0) = 0x0950FF60u;
    *B(ARG(0) + 18) = 0;
    *B(ARG(0) + 25) = 0;
    *H(ARG(0) + 30) = 0;
    *H(ARG(0) + 32) = 0;
    *H(ARG(0) + 34) = 0;
    *H(ARG(0) + 36) = 0;
    call(c, f_0884A1EC, 0x0884A0A8u);
    frame_out_at(c, 0x10, 0);
}



void f_088354A8(Cpu *c);
void f_08835BA0(Cpu *c);

/* (a, b, m): a menu's next page: m's +1 on, +4..+6 cleared, +10 3; unless 0x08835BA0 (0) is
 * set, +1 2 and 0x088354A8 (a, b, m). */
SFA_FUNC(08835244, menu_page_next) {
    frame_alloc(c, 0x20);
    frame_keep_s(c, 16, 0);
    set_s(c, 0, ARG(2));
    uint32_t m = get_s(c, 0);
    ARG(2) = *B(m + 1);
    frame_keep_s(c, 24, 2);
    gaddr s2 = set_s(c, 2, ARG(0));
    *B(m + 1) = (uint8_t)(ARG(2) + 1);
    *B(m + 6) = 0;
    *B(m + 5) = 0;
    *B(m + 4) = 0;
    frame_keep_s(c, 20, 1);
    *B(m + 10) = 3;
    gaddr s1 = set_s(c, 1, ARG(1));
    frame_keep_ra(c, 28);
    ARG(0) = 0; call(c, f_08835BA0, 0x0883528Cu);
    ARG(0) = 2;
    if (RESULT == 0) {
        *B(m + 1) = 2;
        ARG(0) = s2; ARG(1) = s1; ARG(2) = m;
        call(c, f_088354A8, 0x088352A8u);
    }
    frame_take_s(c, 16, 0);
    frame_take_s(c, 20, 1);
    frame_take_s(c, 24, 2);
    frame_take_ra(c, 28);
    frame_free(c, 0x20);
}



void f_0880A6CC(Cpu *c);
void f_0880A7B0(Cpu *c);
void f_088354A8(Cpu *c);
void f_0883550C(Cpu *c);
void f_08835BA0(Cpu *c);
void f_08835E3C(Cpu *c);
void f_0887C4CC(Cpu *c);
void f_088B9F50(Cpu *c);

/* (round, list, menu): a round menu's step. With the 0x08E75910 +33 bit 0x40 the help text is
 * drawn (0x0880A6CC / 0x0880A7B0). Mode 13 (+114) runs 0x08835E3C and, when the cursor
 * (+5) moved from +6, plays the move (+4 0, 0x088B9F50 (1)) and, unless 0x08835BA0 (1) holds,
 * opens the page (+1 2, 0x088354A8); any player's 0x100 press steps +1 on. Else the first of
 * the round's +89 players (bits 0..2) works the menu with its 0x08E75BA0 pad block (44 bytes,
 * copied to the stack for 0x0883550C, the choice going to +4), and its 0x100 press confirms
 * (sound 0x2F, +1 on). A 0x60 frame keeping s0..s3. */
SFA_FUNC(088352C0, round_menu_step) {
    gaddr s3 = get_s(c, 3);
    gaddr s2 = get_s(c, 2);
    gaddr s1 = get_s(c, 1);
    gaddr s0 = get_s(c, 0);
    frame_alloc(c, 0x60);
    uint32_t sp = frame_at(c, 0);
    ARG(3) = *B(0x08E75910u + 33);
    *W(sp + 80) = s1;
    *W(sp + 84) = s2;
    uint32_t round = ARG(0), list = ARG(1), menu = ARG(2);
    s1 = set_s(c, 1, round);
    const uint32_t pads = 0x08E75BA0u;
    *W(sp + 88) = s3;
    ARG(0) = ARG(3) & 0x40;
    s3 = set_s(c, 3, list);
    s2 = set_s(c, 2, pads);
    *W(sp + 76) = s0;
    *W(sp + 92) = return_address(c);
    s0 = set_s(c, 0, menu);
    if (ARG(0) != 0) {
        ARG(0) = 0x089FE38Cu; ARG(1) = 1; ARG(2) = 0x68; ARG(3) = 0xCA; c->r[8] = 0xB;
        call(c, f_0880A6CC, 0x0883531Cu);
        ARG(0) = 0; ARG(1) = 0x98; ARG(2) = 0xCA;
        call(c, f_0880A7B0, 0x0883532Cu);
    }
    ARG(0) = (uint32_t)S8(round + 114);
    ARG(1) = 0xD;
    if (ARG(0) == 0xD) {
        call(c, f_08835E3C, 0x08835344u);
        ARG(0) = *B(menu + 6);
        ARG(1) = *B(menu + 5);
        if (ARG(0) != ARG(1)) {
            *B(menu + 4) = 0;
            ARG(0) = 1; call(c, f_088B9F50, 0x08835360u);
            ARG(0) = 1; call(c, f_08835BA0, 0x08835368u);
            ARG(0) = 2;
            if (RESULT == 0) {
                *B(menu + 1) = 2;
                ARG(0) = round; ARG(1) = list; ARG(2) = menu;
                call(c, f_088354A8, 0x08835384u);
            }
        }
        ARG(0) = *B(menu + 5);
        *B(menu + 6) = (uint8_t)ARG(0);
        ARG(1) = *W(pads + 56);
        ARG(2) = *W(pads + 100);
        ARG(0) = (*W(pads + 12) | ARG(1) | ARG(2)) & 0x100;
        if (ARG(0) != 0) *B(menu + 1) = (uint8_t)(*B(menu + 1) + 1);
        goto out;
    }
    uint32_t who = (uint32_t)S8(round + 89);
    s1 = set_s(c, 1, who);
    uint32_t i = 0;
    ARG(1) = *B(menu + 4);
    while (i < 3 && !(who & (1u << i))) i++;
    ARG(3) = i < 3 ? who & (1u << i) : 0;
    uint32_t e = pads + 44 * i;
    for (int k = 0; k < 11; k++) *W(sp + 32 + 4 * k) = *W(e + 4 * k);
    ARG(3) = *W(e + 28);
    c->r[8] = *W(e + 32);
    ARG(0) = sp + 32; ARG(2) = 0;
    call(c, f_0883550C, 0x08835460u);
    ARG(0) = *W(frame_at(c, 44)) & 0x100;
    *B(menu + 4) = (uint8_t)RESULT;
    if (ARG(0) != 0) {
        ARG(0) = 6; ARG(1) = 0x2F; ARG(2) = 0xC0;
        call(c, f_0887C4CC, 0x08835480u);
        ARG(0) = (uint32_t)*B(menu + 1) + 1;
        *B(menu + 1) = (uint8_t)ARG(0);
    }
out:
    s0 = set_s(c, 0, *W(sp + 76));
    s1 = set_s(c, 1, *W(sp + 80));
    s2 = set_s(c, 2, *W(sp + 84));
    s3 = set_s(c, 3, *W(sp + 88));
    set_return_address(c, *W(sp + 92));
    frame_free(c, 0x60);
}


void f_08888EE4(Cpu *c);

/* (o): the pause BUTTON CONFIG green bar (object kind 3 type 5), once a frame (o +124 its
 * context: +0..+2 the rows of its three groups, +4 the group, +5 its state; o +102 the group
 * shown, +98 the flash level, +94 its timer): placed on its group's row (the 0x08A2620C /
 * 0x08A2623C / 0x08A2626C row tables, 4 bytes a row: x, y), its alpha (+136) 0x40 + half the
 * flash, the flash going down for 50 frames and up for 50 (a 101-frame cycle); it goes
 * (0x08888EE4) in TRAINING once 0x0950FF40 is 1, when 0x0950FF4A is not 3, when its group is
 * not the context's, or when the context's state is 0. exsetting.c moves the bar onto its own
 * rows. A 0x20 frame keeping s0..s2 and ra. */
SFA_FUNC_WRAPPED(08888CC0, config_green_bar, exsetting_config_green_bar) {
    gaddr s2 = get_s(c, 2);
    gaddr s1 = get_s(c, 1);
    gaddr s0 = get_s(c, 0);
    uint32_t t0 = get_reg(c, R_T0), t1 = get_reg(c, R_T1), t2 = get_reg(c, R_T2);
    gaddr sp = frame_alloc(c, 0x20);
    t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1); t2 = get_reg(c, R_T2);
    *W(sp + 16) = s0;
    uint32_t o = ARG(0);
    s0 = set_s(c, 0, o);
    *W(sp + 20) = s1;
    s1 = set_s(c, 1, *W(o + 124));
    uint32_t ctx = get_s(c, 1);
    ARG(0) = (uint32_t)S8(ctx) << 1;
    ARG(1) = (uint32_t)S8(ctx + 1) << 1;
    ARG(2) = (uint32_t)S8(ctx + 2) << 1;
    ARG(3) = (uint32_t)S16(o + 102);
    t1 = set_reg(c, R_T1, *H(o + 98));
    t0 = set_reg(c, R_T0, 2);
    t2 = set_reg(c, R_T2, (uint32_t)S16(o + 94));
    *W(sp + 24) = s2;
    *W(sp + 28) = return_address(c);
    s2 = set_s(c, 2, 0x09510000u);
    /* on the group's row */
    if (ARG(3) == 0) {
        ARG(1) = 0x08A2620Cu;
        ARG(0) = ARG(0) + ARG(0) + ARG(1);
    } else {
        int one = ARG(3) == 1;
        ARG(0) = ARG(1) + ARG(1);
        if (one) { ARG(1) = 0x08A2623Cu; ARG(0) += ARG(1); }
        else {
            int two = ARG(3) == t0;
            ARG(0) = t1 & 0xFF;
            if (!two) goto alpha;
            ARG(1) = 0x08A2626Cu;
            ARG(0) = ARG(2) + ARG(2) + ARG(1);
        }
    }
    ARG(1) = *H(ARG(0));
    *H(o + 6) = (uint16_t)ARG(1);
    ARG(0) = *H(ARG(0) + 2);
    *H(o + 10) = (uint16_t)ARG(0);
    ARG(0) = t1 & 0xFF;
alpha:
    ARG(1) = (uint32_t)((int32_t)ARG(0) >> 1) >> 31;
    ARG(0) = (uint32_t)((int32_t)(ARG(0) + ARG(1)) >> 1) + 0x40;
    *B(o + 136) = (uint8_t)ARG(0);
    /* the flash: down for 50 frames, up for 50 */
    if ((int32_t)t2 < 50) {
        ARG(0) = t1 - 5;
        *H(o + 98) = (uint16_t)ARG(0);
    } else if ((int32_t)t2 >= 51) {
        ARG(0) = t1 + 5;
        *H(o + 98) = (uint16_t)ARG(0);
    }
    ARG(0) = t2 + 1;
    ARG(1) = ARG(0) << 16;
    *H(o + 94) = (uint16_t)ARG(0);
    ARG(0) = (int32_t)ARG(1) >> 16 < 101;
    if (ARG(0) == 0) *H(o + 94) = 0;
    /* when it goes */
    ARG(0) = (uint32_t)S8(0x08E75982u);
    {
        int training = ARG(0) == t0;
        ARG(0) = s2 - 192;
        if (training) {
            ARG(0) = *B(s2 - 192);
            ARG(1) = 1;
            int on = ARG(0) == ARG(1);
            ARG(0) = s2 - 192;
            if (on) {
                ARG(0) = o; call(c, f_08888EE4, 0x08888E10u);
                t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1); t2 = get_reg(c, R_T2);
                ARG(0) = s2 - 192;
            }
        }
    }
    ARG(0) = *B(ARG(0) + 10);
    ARG(1) = 3;
    if (ARG(0) != ARG(1)) { ARG(0) = o; call(c, f_08888EE4, 0x08888E2Cu); }
    t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1); t2 = get_reg(c, R_T2);
    ARG(0) = (uint32_t)S8(ctx + 4);
    ARG(1) = (uint32_t)S16(o + 102);
    if (ARG(0) != ARG(1)) { ARG(0) = o; call(c, f_08888EE4, 0x08888E44u); }
    t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1); t2 = get_reg(c, R_T2);
    ARG(0) = (uint32_t)S8(ctx + 5);
    if (ARG(0) == 0) { ARG(0) = o; call(c, f_08888EE4, 0x08888E58u); }
    t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1); t2 = get_reg(c, R_T2);
    s0 = set_s(c, 0, *W(sp + 16));
    s1 = set_s(c, 1, *W(sp + 20));
    s2 = set_s(c, 2, *W(sp + 24));
    set_return_address(c, *W(sp + 28));
    frame_free(c, 0x20);
    t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1); t2 = get_reg(c, R_T2);
}


void f_088BD44C(Cpu *c);

/* A call through a table of steps indexed by a byte: a0 the object, a1 the step, a2 the table. */
static void table_step(Cpu *c, gaddr o, gaddr table, uint32_t i) {
    gaddr fn = *W(table + i * 4);
    ARG(0) = o; ARG(1) = fn; ARG(2) = table;
    rt_call_indirect(c, fn);
}

/* (object): shown, +4 moves on, set up as its parent's (+88) copy (0x15 picture), and the animation
   0x088BD44C with the parent's +10. */
SFA_FUNC(088BD8B0, copy_parent_start_anim) {
    gaddr o = ARG(0), p = *W(o + 88);
    *B(o + 4) = (uint8_t)(*B(o + 4) + 1);
    *B(o + 1) = 1;
    *B(o + 14) = *B(p + 14);
    *B(o + 11) = 0;
    *H(o + 24) = *H(p + 24);
    *B(o + 12) = 1;
    *B(o + 13) = 0x15;
    *H(o + 18) = (uint16_t)S16(p + 18);
    *H(o + 22) = (uint16_t)S16(p + 22);
    c->r[29] -= 0x20;
    ARG(0) = o; ARG(1) = *B(p + 10); ARG(2) = p; ARG(3) = 1;
    f_088BD44C(c);
    c->r[29] += 0x20;
}

/* (object): its step (+4) from 0x08A3C93C; kinds 6 and 7 (+3) hidden while 0x09525881 is set. */
SFA_FUNC(088CE120, step_hide_6_7) {
    gaddr o = ARG(0), s16 = get_s(c, 0);
    c->r[29] -= 0x20;
    set_s(c, 0, o);
    table_step(c, o, 0x08A3C93Cu, *B(o + 4));
    uint32_t k = *B(o + 3);
    if ((k == 6 || k == 7) && S8(0x09525881u) != 0) *B(o + 1) = 0;
    c->r[29] += 0x20;
    set_s(c, 0, s16);
}



void f_0888BB24(Cpu *c);

/* (object): when GAME + 20 is 4, the bottom text (0x0888BB24, all three lines); then the step by +3. */
static void bottom_text_then_step(Cpu *c, gaddr table) {
    gaddr o = ARG(0), s16 = c->r[16];
    c->r[29] -= 0x20;
    c->r[16] = o;
    ARG(1) = 4; ARG(2) = (uint32_t)(int32_t)S16(GAME + 20);
    if (S16(GAME + 20) == 4) {
        ARG(0) = 0;
        f_0888BB24(c);
    }
    uint32_t fn = *W(table + (uint32_t)*B(o + 3) * 4);
    ARG(0) = o; ARG(1) = fn;
    rt_call_indirect(c, fn);
    c->r[29] += 0x20;
    c->r[16] = s16;
}

SFA_FUNC(088B376C, bottom_text_step_6f40) { bottom_text_then_step(c, 0x08A36F40u); }


#include "../object/step.h"

SFA_FUNC(0882CD50, step_0882CD50) { run_step(c, *H(ARG(0) + 4), 0x08A0F178u, 6, 0x0882CD78u); }

SFA_FUNC(0882D254, step_0882D254) { run_step(c, *H(ARG(0) + 4), 0x08A0F184u, 6, 0x0882D27Cu); }

SFA_FUNC(08845848, step_08845848) { run_step(c, *B(ARG(0) + 92), 0x08A13060u, 5, 0x08845870u); }

SFA_FUNC(0884587C, step_0884587C) { run_step(c, *B(ARG(0) + 128), 0x08A13084u, 5, 0x088458A4u); }

SFA_FUNC(08845934, step_08845934) { run_step(c, *B(ARG(0) + 128), 0x08A13094u, 5, 0x0884595Cu); }

SFA_FUNC(08845A08, step_08845A08) { run_step(c, *B(ARG(0) + 128), 0x08A130A4u, 5, 0x08845A30u); }

SFA_FUNC(08845BB8, step_08845BB8) { run_step(c, *B(ARG(0) + 128), 0x08A130BCu, 5, 0x08845BE0u); }

SFA_FUNC(08845C70, step_08845C70) { run_step(c, *B(ARG(0) + 128), 0x08A130CCu, 5, 0x08845C98u); }

SFA_FUNC(08845DDC, step_08845DDC) { run_step(c, *B(ARG(0) + 128), 0x08A130E4u, 5, 0x08845E04u); }

SFA_FUNC(08845F10, step_08845F10) { run_step(c, *B(ARG(0) + 128), 0x08A130F4u, 5, 0x08845F38u); }

SFA_FUNC(08845FD8, step_08845FD8) { run_step(c, *B(ARG(0) + 128), 0x08A13104u, 5, 0x08846000u); }

SFA_FUNC(088460A0, step_088460A0) { run_step(c, *B(ARG(0) + 128), 0x08A13114u, 5, 0x088460C8u); }



SFA_FUNC(088AB77C, count_17_b) { inc8(ARG(0) + 17); }

/* (object): at its owner's (+88) place (+18, +22). */
SFA_FUNC(088BD918, at_owner_place) {
    gaddr o = ARG(0), w = *W(o + 88);
    *H(o + 18) = (uint16_t)S16(w + 18);
    *H(o + 22) = (uint16_t)S16(w + 22);
}



#define WRAP20(back, fn) wrap(c, 0x20, 16, back, fn)

void f_08823220(Cpu *c);
void f_088233BC(Cpu *c);

SFA_FUNC(08888EE4, call_088233BC_b) { WRAP20(0x08888EF4u, f_088233BC); }

/* 0x08823220 */
SFA_FUNC(088B1154, call_08823220_a) { WRAP20(0x088B1164u, f_08823220); }

/* (object): +84 = the s8 at 0x09523C64. */
SFA_FUNC(08818E5C, take_09523C64) { *H(ARG(0) + 84) = (uint16_t)(int16_t)S8(0x09523C60u + 4); }



#define BATTLE 0x092E1228u

void f_0880A6CC(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_08848654(Cpu *c); void f_08848728(Cpu *c);

/* A digit as the letter the text uses: '0' to '9', then 'A' on. */
static uint32_t digit_char(uint32_t d) {
    d = (d + 0x30) & 0xFF;
    if ((int32_t)d >= 58) d = (d + 7) & 0xFF;
    return d;
}

/* (list, n): each of the n lines (12 bytes: +0 the text, 0 for none, +4 and +6 its place, +8
   and +10 two bytes more) is drawn. A 0x30 frame keeping s0..s2. */
SFA_FUNC(08848654, text_lines_draw) {
    uint32_t s0 = c->r[16], s1 = c->r[17], s2 = c->r[18], ra = c->r[31];
    gaddr sp = frame_alloc(c, 0x30);
    *W(sp + 40) = s2;
    c->r[18] = 0;
    *W(sp + 36) = s1;
    ARG(2) = 0 < (int32_t)ARG(1);
    c->r[17] = ARG(0);
    *W(sp + 32) = s0; *W(sp + 44) = ra;
    c->r[16] = ARG(1);
    while ((int32_t)c->r[18] < (int32_t)c->r[16]) {
        gaddr line = c->r[17];
        ARG(0) = *W(line);
        if (ARG(0) != 0) {
            ARG(1) = *H(line + 8) & 0xFF;
            ARG(2) = (uint32_t)S16(line + 4);
            ARG(3) = (uint32_t)S16(line + 6);
            c->r[8] = *H(line + 10) & 0xFF;
            call(c, f_0880A6CC, 0x088486A4u);
        }
        c->r[18]++;
        c->r[17] += 0xC;
    }
    c->r[16] = s0; c->r[17] = s1; c->r[18] = s2; c->r[31] = ra; frame_free(c, 0x30);
}

/* (to, value): the byte as three letters at `to`: hundreds (a space for none), tens, ones. */
SFA_FUNC(08848728, byte_to_text) {
    gaddr to = ARG(0);
    uint32_t v = ARG(1) & 0xFF;
    set_reg(c, R_T1, v);
    set_reg(c, R_T0, 100);
    DIV(c, v, 100);
    uint32_t d = digit_char(c->lo);
    set_reg(c, R_T2, 0x30);
    ARG(1) = 10;
    *B(to) = d == 0x30 ? 0x20 : (uint8_t)d;
    ARG(2) = to + 2;
    DIV(c, v, 100);
    uint32_t rest = c->hi & 0xFF;
    set_reg(c, R_T1, rest);
    DIV(c, rest, 10);
    d = digit_char(c->lo);
    set_reg(c, R_T0, (int32_t)((c->lo + 0x30) & 0xFF) < 58);
    DIV(c, rest, 10);
    *B(to + 1) = (uint8_t)d;
    uint32_t ones = c->hi & 0xFF;
    d = digit_char(ones);
    ARG(1) = (int32_t)((ones + 0x30) & 0xFF) < 58;
    ARG(3) = d;
    ARG(0) = to + 2;
    *B(to + 2) = (uint8_t)d;
}

/* (a, b, d): when a's +20 has bit 0, seven of the fighters' numbers are written into the six
   lines of text listed at 0x08A13754 (each 13 letters in, one more 9 letters into the last) and
   the lines drawn. A 0x30 frame keeping s0..s4. */
SFA_FUNC(088487E8, numbers_show) {
    gaddr a = ARG(0), b = ARG(1), d = ARG(2);
    uint32_t sv[5], ra = return_address(c);
    for (int i = 0; i < 5; i++) sv[i] = get_s(c, i);
    gaddr sp = frame_alloc(c, 0x30);
    *W(sp + 28) = sv[3];
    gaddr owner = set_s(c, 3, *W(d + 92));
    ARG(3) = *B(a + 20) & 1;
    *W(sp + 20) = sv[1]; *W(sp + 24) = sv[2];
    set_s(c, 2, a); set_s(c, 1, b);
    *W(sp + 16) = sv[0]; *W(sp + 32) = sv[4]; *W(sp + 36) = ra;
    set_s(c, 0, d);
    if (ARG(3) != 0) {
        gaddr lines = 0x08A13754u;
        set_s(c, 4, 0x08A10000u);
        ARG(0) = *W(lines) + 0xD; ARG(1) = (uint32_t)S16(a + 32) & 0xFF;
        call(c, f_08848728, 0x08848838u);
        set_s(c, 4, lines);
        ARG(0) = *W(lines + 12) + 0xD; ARG(1) = (uint32_t)S16(a + 34) & 0xFF;
        call(c, f_08848728, 0x08848850u);
        ARG(0) = *W(lines + 24) + 0xD; ARG(1) = (uint32_t)S16(b + 780) & 0xFF;
        call(c, f_08848728, 0x08848864u);
        ARG(0) = *W(lines + 36) + 0xD; ARG(1) = (uint32_t)S16(a + 30) & 0xFF;
        call(c, f_08848728, 0x08848878u);
        ARG(0) = *W(lines + 48) + 0xD; ARG(1) = (uint32_t)S8(d + 357) & 0xFF;
        call(c, f_08848728, 0x0884888Cu);
        ARG(0) = *W(lines + 60) + 9; ARG(1) = *B(owner + 700);
        call(c, f_08848728, 0x0884889Cu);
        ARG(0) = *W(lines + 60) + 0xD; ARG(1) = (uint32_t)S16(a + 36) & 0xFF;
        call(c, f_08848728, 0x088488B0u);
        ARG(0) = lines; ARG(1) = 6;
        call(c, f_08848654, 0x088488BCu);
    }
    for (int i = 0; i < 5; i++) set_s(c, i, sv[i]);
    set_return_address(c, ra); frame_free(c, 0x30);
}

/* (a, f, -, n): by the byte at a's +4 for the side n: 2 sets bit 2 of the fighter's +362, 3
   sets bit 3. */
SFA_FUNC(08849DB4, setting_to_flags) {
    gaddr f = ARG(1);
    ARG(2) = ARG(3) & 0xFF;
    ARG(0) = *B(ARG(0) + ARG(2) + 4);
    ARG(2) = 2;
    if (ARG(0) == 2) {
        ARG(0) = *H(f + 362) | 4u;
        *H(f + 362) = (uint16_t)ARG(0);
        return;
    }
    ARG(2) = 3;
    if (ARG(0) == 3) {
        ARG(0) = *H(f + 362) | 8u;
        *H(f + 362) = (uint16_t)ARG(0);
    }
}

/* (-, -, f): 1 when the fighter is character 0xE in state 1, step 8, with +7 set and +236 at
   6. */
SFA_FUNC(08849DF8, fighter_is_in_e_hold) {
    gaddr f = ARG(2);
    ARG(0) = (uint32_t)S8(f + 338);
    ARG(1) = 0xE;
    if (ARG(0) == 0xE) {
        ARG(0) = *B(f + 4);
        RETURN(1);
        if (ARG(0) == 1) {
            ARG(0) = *B(f + 5);
            ARG(1) = 8;
            if (ARG(0) == 8) {
                ARG(0) = *B(f + 7);
                if ((int32_t)ARG(0) > 0) {
                    ARG(0) = (uint32_t)S8(f + 236);
                    ARG(1) = 6;
                    if (ARG(0) == 6) return;
                }
            }
        }
    }
    RETURN(0);
}

/* (a, f): when a's +10 is set and the fighter is at step 3 with +82 above 0, the fighter's bit
   (by its side, +337) is set in a's +11. */
SFA_FUNC(08849E54, side_bit_set) {
    gaddr a = ARG(0), f = ARG(1);
    ARG(2) = *B(a + 10);
    if (ARG(2) == 0) return;
    ARG(2) = *B(f + 5);
    ARG(3) = 3;
    if (ARG(2) != 3) return;
    ARG(2) = (uint32_t)S16(f + 82);
    if ((int32_t)ARG(2) <= 0) return;
    ARG(1) = (uint32_t)S8(f + 337);
    ARG(2) = *B(a + 11);
    ARG(3) = 1;
    ARG(1) = ARG(2) | (1u << (ARG(1) & 31));
    *B(a + 11) = (uint8_t)ARG(1);
}

/* (a, f): the fighter's gauge (+366) held at the level a's setting asks for (its +12, or +13
   when the fighter's side is not among the game's +53; through the table for the fighter's
   style at 0x08A1385C; below 0 for no limit): a gauge at or above it is cut to it, and one
   below it is filled by the routine at 0x0886CA2C unless the battle's +14 is set. A 0x20
   frame. */
SFA_FUNC(08849E9C, gauge_hold_level) {
    uint32_t t0 = get_reg(c, R_T0), t1 = get_reg(c, R_T1);
    gaddr a = ARG(0), f = ARG(1);
    uint32_t ra = return_address(c);
    frame_alloc(c, 0x20);
    ARG(2) = 1u << ((uint32_t)S8(f + 337) & 31);
    t1 = set_reg(c, R_T1, (uint32_t)S8(f + 386) << 2);
    t0 = set_reg(c, R_T0, (uint32_t)S8(GAME + 53) & ARG(2));
    gaddr table = *W(0x08A13858u + t1 + 4);
    ARG(2) = table;
    ARG(3) = t0 != 0 ? 0 : 1;
    *W(frame_at(c, 16)) = ra;
    ARG(0) = (uint32_t)*B(a + ARG(3) + 12) * 2;
    int32_t level = S16(table + ARG(0));
    ARG(3) = (uint32_t)level;
    if (level >= 0) {
        ARG(0) = S16(f + 366) < level;
        if (ARG(0) == 0) {
            ARG(0) = 0x092E0000u;
            *H(f + 366) = (uint16_t)level;
        } else {
            ARG(0) = (uint32_t)S8(BATTLE + 14);
            if (ARG(0) == 0) {
                ARG(0) = f; ARG(1) = 1;
                call(c, f_0886CA2C, 0x08849F28u);
            }
        }
    }
    set_return_address(c, ra); frame_free(c, 0x20);
}


/* (a, f, g): g's +112 is set to 0x90. The record a follows the fighter f: while f's +112 is not
   0x90 a count of 0x78 frames is started (a's +25 and +26); it is started again while f's +272
   or +135 is set, and when it runs out f's +112 goes back to 0x90 and its +557 and +555 are
   cleared. Then four of a's numbers take f's when f's differ and are not 0: +30 from f's +126,
   +32 from +782, +34 from +778; and +36 from f's +701, only upwards while f's +702 is set. */
SFA_FUNC(08849F44, numbers_follow) {
    gaddr a = ARG(0), f = ARG(1), g = ARG(2);
    *H(g + 112) = 0x90;
    uint32_t counting = *B(a + 25);
    set_reg(c, R_T3, 0x90);
    int32_t n30 = S16(a + 30);
    if (counting == 0) {
        RETURN((uint32_t)S16(f + 112));
        if (RESULT != 0x90) {
            set_reg(c, R_T3, 0x78);
            *B(a + 25) = 1;
            *B(a + 26) = 0x78;
        }
    } else {
        uint32_t left = (*B(a + 26) - 1u) & 0xFF;
        *B(a + 26) = (uint8_t)left;
        if (left == 0) {
            *B(a + 25) = 0;
            *H(f + 112) = 0x90;
            *B(f + 557) = 0;
            *B(f + 555) = 0;
            n30 = S16(a + 30);
        } else {
            if (*W(f + 272) != 0) *B(a + 26) = 0x78;
            if (S8(f + 135) != 0) *B(a + 26) = 0x78;
        }
    }
    int32_t n32 = S16(a + 32), n34 = S16(a + 34), n36 = S16(a + 36);
    int32_t v = S8(f + 126);
    if (n30 != v && v != 0) *H(a + 30) = (uint16_t)v;
    set_reg(c, R_T1, (uint32_t)n32);
    v = S16(f + 782);
    if (n32 != v && v != 0) *H(a + 32) = (uint16_t)v;
    set_reg(c, R_T0, (uint32_t)n34);
    v = S16(f + 778);
    if (n34 != v && v != 0) *H(a + 34) = (uint16_t)v;
    ARG(3) = (uint32_t)S8(f + 702);
    uint32_t top = *B(f + 701);
    ARG(1) = top;
    if (ARG(3) != 0) {
        ARG(2) = n36 < (int32_t)top;
        if (n36 < (int32_t)top) *H(a + 36) = (uint16_t)top;
    } else {
        ARG(2) = (uint32_t)n36;
        if ((uint32_t)n36 != top) *H(a + 36) = (uint16_t)top;
    }
}

