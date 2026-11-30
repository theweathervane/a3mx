/* The round-start banner: it follows the round number, says it, and slides in.
 *
 * Offsets stay numbers until something shows what they are.
 */
#include "../decomp.h"
#include "../guest_mem.h"

void f_0887C4CC(Cpu *c);   /* (0, n, 0xC0): a voice */
void f_0882196C(Cpu *c);   /* (object, picture) */
void f_088215C4(Cpu *c);   /* (object): drawn */

#define GAME           0x08E75910u
#define BATTLE         0x092E1228u   /* +92 the fighter whose round number it follows */
#define F_ROUND        348           /* u16: the round number */
#define B_ROUND        78            /* s8: the round it shows */
#define B_TIMER        82            /* s16: the slide */
#define BANNER_PICTURES (0x08A299FCu + 36)
#define SLIDE_HEIGHTS  0x08A24AD4u   /* s16 by the slide's frame */

/* (banner): unless the game is idle (GAME + 69 negative or + 42 clear: then its next state), it follows
   the round number: a new one restarts it (the slide at 16 frames, the voice 0x126 + the round, its
   picture), then the slide runs and it is drawn. */
SFA_FUNC(08880F70, round_banner) {
    gaddr banner = ARG(0), fighter = *W(BATTLE + 92);
    if (S8(GAME + 69) < 0 || S8(GAME + 42) == 0) { *B(banner + 4) = (uint8_t)(*B(banner + 4) + 1); return; }
    if (*H(fighter + F_ROUND) != (uint32_t)S8(banner + B_ROUND)) {
        *B(banner + 5) = 0;
        *B(banner + B_ROUND) = (uint8_t)*H(fighter + F_ROUND);
        *H(banner + B_TIMER) = 0x10;
        ARG(0) = 0; ARG(1) = *H(fighter + F_ROUND) + 0x126; ARG(2) = 0xC0; f_0887C4CC(c);
        ARG(0) = banner; ARG(1) = *W(BANNER_PICTURES) + ((uint32_t)*H(fighter + F_ROUND) << 3); f_0882196C(c);
    }
    if (*B(banner + 5) == 0) {
        uint32_t t = (uint32_t)S16(banner + B_TIMER) - 1;
        *H(banner + B_TIMER) = (uint16_t)t;
        if ((int16_t)t == 0) *B(banner + 5) = 1;
        *H(banner + 22) = (uint16_t)S16(SLIDE_HEIGHTS + (uint32_t)(S16(banner + B_TIMER) * 2));
    }
    ARG(0) = banner; f_088215C4(c);
}

/* ---- a falling banner ------------------------------------------------------------------------------ */

void f_08855D80(Cpu *c);   /* (banner, 3, x, y) */
void f_088D5E44(Cpu *c);   /* (): 1 in a network session */
void f_088E9EB0(Cpu *c);   /* (battle): the local player's value */

#define BANNER_ANIMS   0x08A16A90u

/* (banner): 0x08855D80 (3, 0x1E4, 0x98), the next state, +11 and +123 cleared, +148 = 0xB, its cells
   0x08A16962, +7 = 0xF, +79 = 3 (4 in a session where the local player's value is negative), falling
   1.0 a frame for 0x12C frames, its animation (BANNER_ANIMS + 92) and drawn. */
SFA_FUNC(088552C0, banner_fall_start) {
    gaddr banner = ARG(0);
    CALL4(f_08855D80, banner, 3, 0x1E4, 0x98);
    *B(banner + 11) = 0;
    *B(banner + 4) = (uint8_t)(*B(banner + 4) + 1);
    *B(banner + 123) = 0;
    *W(banner + 148) = 0xB;
    *W(banner + 156) = 0x08A16962u;
    *B(banner + 7) = 0xF;
    *B(banner + 79) = 3;
    *W(banner + 96) = 0xFFF00000u;
    *H(banner + B_TIMER) = 0x12C;
    ARG(0) = 0xFFF00000u; ARG(1) = 0x12C; f_088D5E44(c);
    if (c->r[2] != 0 && (int32_t)CALL1(f_088E9EB0, BATTLE) < 0) *B(banner + 79) = 4;
    CALL2(f_0882196C, banner, *W(BANNER_ANIMS + 92));
    CALL1(f_088215C4, banner);
}

/* ---- the menu's countdown voice -------------------------------------------------------------------- */

void f_0887C4CC(Cpu *c);   /* (0, n, 0xC0): a sound */

#define COUNT_VOICES_1 0x08A16E0Au   /* u16 by the frame's bits 0 - 1 */
#define COUNT_VOICES   0x08A16DFCu   /* u16 by +79 (2 - 8) */

static void voice(Cpu *c, uint32_t n) { ARG(0) = 0; ARG(1) = n; ARG(2) = 0xC0; f_0887C4CC(c); }

/* (item): its wait (+7) runs down; when it runs out the voice by +79: 0 the announcer (0x10C with the
   battle's +63, else 0x100 + the frame's bits 0 - 2), 1 by the frame's bits 0 - 1, 2 - 8 its own. */
SFA_FUNC(08855DBC, menu_countdown_voice) {
    gaddr item = ARG(0);
    uint32_t wait = *B(item + 7);
    if (wait == 0) return;
    *B(item + 7) = (uint8_t)(wait - 1);
    if (((wait - 1) & 0xFF) != 0) return;
    uint32_t kind = *B(item + 79);
    if (kind == 0) voice(c, S8(BATTLE + 63) != 0 ? 0x10C : (*B(GAME + 32) & 7) + 0x100);
    else if (kind == 1) voice(c, *H(COUNT_VOICES_1 + ((*B(GAME + 32) & 3) << 1)));
    else if (kind < 9) voice(c, *H(COUNT_VOICES + kind + kind - 4));
}

/* ---- pieces that wait on the battle's state ---- */

#define B_STATE        44            /* s8: 2 the fight runs, 6 ... */
#define B_83           83

void f_08855934(Cpu *c);   /* (object, 6, state): moved unless the battle is in state 6 */
void f_08823338(Cpu *c);   /* (kind, type): one from the third list */
void f_088215C4(Cpu *c);   /* (object): drawn */

/* (object): moves until the battle's state 6; then the next step, x 0xC0, and a piece (kind 5, type
   11) owned by it. */
SFA_FUNC(088558C0, move_until_battle_6) {
    gaddr o = ARG(0);
    if (S8(BATTLE + B_STATE) != 6) {
        ARG(0) = o; ARG(1) = 6; ARG(2) = (uint32_t)(int32_t)S8(BATTLE + B_STATE);
        f_08855934(c);
        return;
    }
    *B(o + 4) = (uint8_t)(*B(o + 4) + 1);
    *H(o + 18) = 0xC0;
    ARG(0) = 5; ARG(1) = 0xB; f_08823338(c);
    if (c->r[2] != 0) *W(c->r[2] + 124) = o;
    ARG(0) = c->r[2];
}

/* (object): its wait counts down; at 0 the next part, the battle's state 2, and the wait 60 again (120,
   with +7 = 15 and +79 = 5, when BATTLE + 83 is set). Drawn. */
SFA_FUNC(088557FC, count_82_battle_2) {
    gaddr o = ARG(0);
    int32_t left = (int16_t)(S16(o + B_TIMER) - 1);
    if (left == 0) {
        *B(o + 6) = (uint8_t)(*B(o + 6) + 1);
        *B(BATTLE + B_STATE) = 2;
        if (S8(BATTLE + B_83) != 0) { *B(o + 7) = 15; *B(o + 79) = 5; left = 0x3C; }
        left = (int16_t)(left + 0x3C);
    }
    *H(o + B_TIMER) = (uint16_t)left;
    f_088215C4(c);
}

/* ---- the intro's pieces ---- */

#define INTRO_DRAW     0x08A16962u
#define COME_IN_ANIM   0x08A16B10u

void f_08821424(Cpu *c);   /* (object): drawn if on the screen */
void f_08855D80(Cpu *c);   /* (object, layer, x, y): placed */

/* (object): its wait counts down and it is drawn if on the screen; past 0 the next substep, the
   battle's state 6 and a piece (kind 5, type 1) owned by it. */
SFA_FUNC(08855470, count_82_battle_6) {
    gaddr o = ARG(0);
    int32_t left = (int16_t)(S16(o + B_TIMER) - 1);
    *H(o + B_TIMER) = (uint16_t)left;
    if (left >= 0) { ARG(0) = o; f_08821424(c); return; }
    *B(o + 5) = (uint8_t)(*B(o + 5) + 1);
    *B(BATTLE + B_STATE) = 6;
    ARG(0) = 5; ARG(1) = 1; f_08823338(c);
    if (c->r[2] != 0) *W(c->r[2] + 124) = o;
    ARG(0) = c->r[2];
}

/* (object): placed, the next step and it starts moving in: a wait of 16, +112, both speeds, its draw
   state and animation. */
static void intro_start(Cpu *c, uint32_t layer, uint32_t x, uint32_t y, uint16_t at112, uint32_t speed, uint32_t animation) {
    gaddr o = ARG(0);
    ARG(1) = layer; ARG(2) = x; ARG(3) = y;
    f_08855D80(c);
    *B(o + 4) = (uint8_t)(*B(o + 4) + 1);
    *H(o + B_TIMER) = 0x10;
    *H(o + 112) = at112;
    *W(o + 100) = speed; *W(o + 96) = speed;
    *W(o + 148) = 0xB;
    *W(o + 156) = INTRO_DRAW;
    ARG(0) = o; ARG(1) = *W(BANNER_ANIMS + animation); f_0882196C(c);
}
SFA_FUNC(08856C60, intro_start_left)  { intro_start(c, 4, 0x9A, 0x160, 0x8C, 0xFFF00000u, 60); }
SFA_FUNC(088572E4, intro_start_right) { intro_start(c, 5, 0xE6, 0xFFFFFFA0u, 0x74, 0x00100000u, 64); }

/* (object): its wait counts down; at 0 the next part, and it comes in from x -0x60 at 1.5 with its
   animation, drawn. */
SFA_FUNC(08855774, count_82_come_in) {
    gaddr o = ARG(0);
    int32_t left = (int16_t)(S16(o + B_TIMER) - 1);
    *H(o + B_TIMER) = (uint16_t)left;
    if (left != 0) return;
    *B(o + 6) = (uint8_t)(*B(o + 6) + 1);
    *W(o + 148) = 1;
    *H(o + B_TIMER) = 0x79;
    *H(o + 18) = 0xFFA0;
    *W(o + 96) = 0x18000;
    ARG(0) = o; ARG(1) = *W(COME_IN_ANIM); f_0882196C(c);
    ARG(0) = o; f_088215C4(c);
}

/* ---- the intro's owner ---- */

#define B_13_RB        13
#define B_76_RB        76

void f_08822E74(Cpu *c);   /* (kind, type): an object made (list 8) */
void f_08855D44(Cpu *c);   /* (owner, type, 1): an intro piece owned by it */

/* (): the intro's owner (kind 0, type 3) with its pieces 10 and 11 (unless BATTLE + 13) and 12 (with
   BATTLE + 83); none while BATTLE + 76. */
SFA_FUNC(08855CB0, intro_owner_and_parts) {
    ARG(0) = 0; ARG(1) = 3; f_08822E74(c);
    gaddr owner = c->r[2];
    if (owner == 0) return;
    *B(owner) = 1;
    if (S8(BATTLE + B_76_RB) != 0) return;
    if (S8(BATTLE + B_13_RB) == 0)
        for (uint32_t type = 0xA; type <= 0xB; type++) { ARG(0) = owner; ARG(1) = type; ARG(2) = 1; f_08855D44(c); }
    if (S8(BATTLE + B_83) != 0) { ARG(0) = owner; ARG(1) = 0xC; ARG(2) = 1; f_08855D44(c); }
}

/* (object): set once the battle is in state 5, or its wait runs out; then the next step at state 6,
   drawn meanwhile. */
SFA_FUNC(0885777C, wait_battle_5_draw) {
    gaddr o = ARG(0);
    if (S8(BATTLE + B_STATE) == 5) *B(o + 5) = 1;
    if (*B(o + 5) == 0) {
        int32_t left = (int16_t)(S16(o + B_TIMER) - 1);
        *H(o + B_TIMER) = (uint16_t)left;
        if (left == 0) *B(o + 5) = 1;
        return;
    }
    if (S8(BATTLE + B_STATE) == 6) { *B(o + 4) = (uint8_t)(*B(o + 4) + 1); return; }
    ARG(1) = (uint32_t)(int32_t)S8(BATTLE + B_STATE); ARG(2) = 6;
    f_088215C4(c);
}

/* (object): drawn until the battle's state 6; then the next substep, a wait of 4, x speed 16.0 and its
   +73 pieces (kind 5, types 2 on) owned by it. */
SFA_FUNC(088569F0, at_battle_6_make_parts) {
    gaddr o = ARG(0);
    if (S8(BATTLE + B_STATE) != 6) { ARG(1) = 6; ARG(2) = (uint32_t)(int32_t)S8(BATTLE + B_STATE); f_088215C4(c); return; }
    *B(o + 5) = (uint8_t)(*B(o + 5) + 1);
    *H(o + B_TIMER) = 4;
    *W(o + 96) = 0x100000;
    for (uint32_t i = 0; (int32_t)i < S8(o + 73); i = (i + 1) & 0xFF) {
        ARG(0) = 5; ARG(1) = (i + 2) & 0xFF; f_08823338(c);
        if (c->r[2] != 0) *W(c->r[2] + 124) = o;
    }
}
