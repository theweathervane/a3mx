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

/* (): the intro's owner (kind 0, type 2) with its two pieces for the mode (the second pair in modes 6
   and 7 and Free Battle's TEAM); in a set match only with BATTLE + 5 or in mode 6. */
#define INTRO_PIECES   0x08A16DF8u   /* two pairs of types */
#define B_SET_MATCH_RB 16
#define B_5_RB         5
#define B_159_RB       159
SFA_FUNC(08855BD8, intro_owner_by_stage) {
    ARG(0) = 0; ARG(1) = 2; f_08822E74(c);
    gaddr owner = c->r[2];
    if (owner == 0) return;
    *B(owner) = 1;
    int32_t mode = S8(GAME + 114);
    if (S8(BATTLE + B_SET_MATCH_RB) != 0 && S8(BATTLE + B_5_RB) == 0 && mode != 6) return;
    gaddr pair = INTRO_PIECES;
    if (mode == 7 || mode == 6 || (mode == 0x10 && S8(BATTLE + B_159_RB) == 2)) pair += 2;
    for (int i = 0; i < 2; i++) { ARG(0) = owner; ARG(1) = (uint32_t)S8(pair + (uint32_t)i) & 0xFF; ARG(2) = 0; f_08855D44(c); }
}

/* ---- a screen's banner by kind ---- */

#define BANNER_ON      0x09525E00u   /* u8: a banner is shown; its object at +4 */
#define BANNER_KIND    0x09358C4Eu   /* u16: the kind last asked for */
#define BANNER_WAYS    0x08A01D20u   /* the way by kind (below 19), as PSP code addresses */
#define G_93           93
#define G_94           94

void f_08823338(Cpu *c);   /* (kind, type): a list-3 object */
void f_088233BC(Cpu *c);   /* (object): a list-3 object freed */

static gaddr banner_make(Cpu *c, uint32_t type) { ARG(0) = 0xD; ARG(1) = type; f_08823338(c); return c->r[2]; }

/* (kind): the banner shown before freed and the kind kept; by the kind's way: no banner (GAME +93 / +94
   cleared), a banner of type kind + 0x10, the same behind one of type 0x17, the banner and +93 / +94
   cleared, or only +93 cleared. Kinds 19 and up clear +93. */
SFA_FUNC(089E0324, banner_by_kind) {
    int32_t kind = (int16_t)ARG(0);
    if (*B(BANNER_ON) != 0) {
        *B(BANNER_ON) = 0;
        ARG(0) = *W(BANNER_ON + 4); f_088233BC(c);
    }
    *H(BANNER_KIND) = (uint16_t)kind;
    if ((uint32_t)kind >= 0x13u) { *B(GAME + G_93) = 0; return; }
    uint32_t way = *W(BANNER_WAYS + (uint32_t)kind * 4);
    uint32_t type = ((uint32_t)kind + 0x10) & 0xFF;
    switch (way) {
    case 0x089E0388u:   /* none */
        *B(BANNER_ON) = 0; *B(GAME + G_93) = 0; *B(GAME + G_94) = 0;
        break;
    case 0x089E03A0u:   /* the banner */
        *B(BANNER_ON) = 1;
        *W(BANNER_ON + 4) = banner_make(c, type);
        break;
    case 0x089E03C4u:   /* type 0x17 kept, the banner over it */
        *B(BANNER_ON) = 1;
        *W(BANNER_ON + 4) = banner_make(c, 0x17);
        banner_make(c, type);
        break;
    case 0x089E03F8u:   /* the banner, +93 / +94 cleared */
        *B(BANNER_ON) = 1;
        *W(BANNER_ON + 4) = banner_make(c, type);
        *B(GAME + G_93) = 0; *B(GAME + G_94) = 0;
        break;
    case 0x089E042Cu:   /* +93 cleared */
        *B(GAME + G_93) = 0;
        break;
    default: rt_bad_jump(c, way, 0x089E037Cu); return;
    }
}

/* ---- a banner's fade by kind ---- */

#define FADE_WAYS      0x08A01930u   /* the way by kind - 16 (below 20), as PSP code addresses */
#define O_KIND_92      92            /* u8 */
#define O_SHADE_136    136           /* u8: 0 clear, 0xFF solid */
#define O_SHOWN_93     93
#define O_WATCHED_124  124           /* what it waits on: gone once its first byte is 0 */

/* The fade's end: GAME +93 cleared, +94 set. */
static void fade_done(void) { *B(GAME + G_93) = 0; *B(GAME + G_94) = 1; }
static void banner_gone(Cpu *c, gaddr o) { *B(o + O_SHOWN_93) = 0; ARG(0) = o; f_088233BC(c); }

/* (banner): its fade by kind: up by 8 to solid, up by 8 to half (and gone when the banner shown is kind
   0x1F), down by 8 to clear, down by 8 ending the banner, or up by 6 to solid (gone once what it waits
   on is); each ends the fade at its limit. Gone whenever no banner is shown (except the last way). */
SFA_FUNC(089DDCD4, banner_fade_step) {
    gaddr o = ARG(0);
    uint32_t k = (uint32_t)(int32_t)(int8_t)(*B(o + O_KIND_92) - 16);
    if (k < 0x14u) {
        uint32_t way = *W(FADE_WAYS + k * 4);
        uint32_t v = *B(o + O_SHADE_136);
        switch (way) {
        case 0x089DDD20u:   /* up to solid */
            if (v == 0xFF) fade_done();
            else *B(o + O_SHADE_136) = (uint8_t)((int32_t)v < 248 ? v + 8 : 0xFF);
            break;
        case 0x089DDD5Cu:   /* up to half */
            if (v != 0x80) *B(o + O_SHADE_136) = (uint8_t)(v + 8);
            if (*B(*W(BANNER_ON + 4) + O_KIND_92) == 0x1F) { ARG(0) = o; f_088233BC(c); }
            break;
        case 0x089DDD9Cu:   /* down to clear */
            if (v == 0) fade_done();
            else *B(o + O_SHADE_136) = (uint8_t)(v - 8);
            break;
        case 0x089DDDC0u:   /* down to clear, ending the banner */
            if (v == 0) { fade_done(); *B(BANNER_ON) = 0; }
            else *B(o + O_SHADE_136) = (uint8_t)((int32_t)v < 8 ? 0 : v - 8);
            break;
        case 0x089DDDFCu: { /* up by 6 while what it waits on lasts */
            if (v == 0xFF) fade_done();
            else *B(o + O_SHADE_136) = (uint8_t)((int32_t)v < 248 ? v + 6 : 0xFF);
            gaddr watched = *W(o + O_WATCHED_124);
            if (watched == 0 || *B(watched) == 0) banner_gone(c, o);
            return;
        }
        case 0x089DDE64u: break;
        default: rt_bad_jump(c, way, 0x089DDD18u); return;
        }
    }
    if (*B(BANNER_ON) == 0) banner_gone(c, o);
}

void f_089DDA68(Cpu *c);   /* (object): a panel by type */
void f_089DDB68(Cpu *c);   /* (object): turned away, then freed with its parent */
void f_089DDBD0(Cpu *c);   /* (object): a row's start by +92 */

/* (object): by its kind (below 16 or not) and whether it has started (+128): a panel, then turning
   away; or a banner's start, then its fade. */
SFA_FUNC(089DD9F0, row_object_step) {
    gaddr o = ARG(0);
    uint32_t started = *B(o + 128);
    ARG(1) = started;
    if (*B(o + O_KIND_92) < 16) { if (started == 0) f_089DDA68(c); else f_089DDB68(c); }
    else { if (started == 0) f_089DDBD0(c); else f_089DDCD4(c); }
}

/* ---- the intro banner ---- */

#define BANNER_COLOURS 0x08A16B34u   /* u8 by stage: its palette (from 0x63C) */
#define INTRO_BANNER_ANIMS 0x08A16A90u

void f_088969BC(Cpu *c);   /* (palette, slot, count) */
void f_08855D80(Cpu *c);   /* (object, kind, x, y): placed for the intro */

/* (banner): the stage's palette into slot 0x1E, placed (kind 1 at 0xC0, -0x3E), set up (+148 0xB, its
   pieces at +156, part 0x1E), its animation (2, or 0x1A with BATTLE +63), and drawn. */
SFA_FUNC(08854D28, intro_banner) {
    gaddr o = ARG(0);
    ARG(0) = *B(BANNER_COLOURS + (uint32_t)(int32_t)S16(BATTLE)) + 0x63Cu; ARG(1) = 0x1E; ARG(2) = 1; f_088969BC(c);
    ARG(0) = o; ARG(1) = 1; ARG(2) = 0xC0; ARG(3) = 0xFFFFFFC2u; f_08855D80(c);
    *W(o + 148) = 0xB;
    *W(o + 156) = INTRO_DRAW;
    *B(o + 4) = (uint8_t)(*B(o + 4) + 1);
    *H(o + 82) = 0;
    *B(o + 11) = 0;
    *B(o + 7) = 0x1E;
    *B(o + 79) = 0;
    ARG(0) = o; ARG(1) = *W(INTRO_BANNER_ANIMS + (S8(BATTLE + 63) != 0 ? 0x1A : 2) * 4); f_0882196C(c);
    ARG(0) = o; f_088215C4(c);
}

/* ---- the intro's second banner ---- */

void f_08823338(Cpu *c);   /* (kind, type): a list-3 object */
void f_08821424(Cpu *c);   /* (object): drawn if on screen */

/* (banner): the intro's second banner: placed (kind 4 at 0xC0, 0x80), the stage's palette into slot
   0x1E, BATTLE +44 cleared, set up (part 0x1E, 0xB4 frames); in a fight already going its animation
   0x13; else with BATTLE +76 0x12; else it rests (part 0xF, layer 7) with a list-5 piece of type 0xA
   pointing back at it. */
SFA_FUNC(088555BC, intro_banner_2) {
    gaddr o = ARG(0);
    ARG(0) = o; ARG(1) = 4; ARG(2) = 0xC0; ARG(3) = 0x80; f_08855D80(c);
    ARG(0) = *B(BANNER_COLOURS + (uint32_t)(int32_t)S16(BATTLE)) + 0x654u; ARG(1) = 0x1E; ARG(2) = 1; f_088969BC(c);
    *B(BATTLE + 44) = 0;
    *B(o + 4) = (uint8_t)(*B(o + 4) + 1);
    *B(o + 5) = 2;
    *H(o + 82) = 0xB4;
    *B(o + 7) = 0x1E;
    *B(o + 79) = 8;
    *W(o + 148) = 0xB;
    *W(o + 156) = INTRO_DRAW;
    uint32_t k;
    if (S8(BATTLE + 13) != 0) k = 0x13;
    else {
        *B(o + 5) = 1; *B(o + 79) = 7;
        if (S8(BATTLE + 76) != 0) k = 0x12;
        else {
            *B(o + 5) = 0; *B(o + 7) = 0xF; *B(o + 9) = 7; *H(o + 82) = 0x12; *B(o + 79) = 2;
            ARG(0) = 5; ARG(1) = 0xA; f_08823338(c);
            if (c->r[2] != 0) *W(c->r[2] + 124) = o;
            return;
        }
    }
    ARG(0) = o; ARG(1) = *W(INTRO_BANNER_ANIMS + k * 4); f_0882196C(c);
    ARG(0) = o; f_08821424(c);
}


/* (object): from battle state 7 on, +4 moves on. Before it, +96 is added to +16 and grows by 0x10000;
   +4 moves on once +16 reaches 0x1800000. */
SFA_FUNC(08856AA0, fall_faster_until_1800000) {
    gaddr o = ARG(0);
    if (S8(BATTLE + 44) >= 7) { *B(o + 4) = (uint8_t)(*B(o + 4) + 1); return; }
    uint32_t v = *W(o + 96), y = v + *W(o + 16);
    *W(o + 16) = y;
    *W(o + 96) = v + 0x10000;
    if ((int32_t)y >= 0x1800000) *B(o + 4) = (uint8_t)(*B(o + 4) + 1);
}

/* (object): when 0x09525E00 is set it is cleared, +98 set, and +110 changed: 0 and 15 to 15, 2 and 10
   to 10 (the table at 0x08A01D70). */
SFA_FUNC(089E044C, flag_5E00_change_110) {
    gaddr o = ARG(0);
    if (*B(0x09525E00u) == 0) return;
    *B(0x09525E00u) = 0;
    *B(o + 98) = 1;
    int32_t v = S16(o + 110);
    if (v < 0 || v >= 16) return;
    if (v == 0 || v == 15) *H(o + 110) = 15;
    else if (v == 2 || v == 10) *H(o + 110) = 10;
}


#include "../object/step.h"

void f_088215C4(Cpu *c);
void f_088219B0(Cpu *c);
void f_08855DBC(Cpu *c);

static void call1(Cpu *c, gaddr o, void (*fn)(Cpu *), uint32_t back) { ARG(0) = o; c->r[31] = back; fn(c); }

static void enter(Cpu *c, gaddr o, uint32_t sv[2]) {
    sv[0] = c->r[16]; sv[1] = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = sv[0]; *W(c->r[29] + 20) = sv[1];
    c->r[16] = o;
}

static void leave(Cpu *c, const uint32_t sv[2]) { c->r[16] = sv[0]; c->r[31] = sv[1]; c->r[29] += 0x20; }

/* The step `tab` [index] with ARG0 = o (ARG1 holds the step's address, as the original leaves it). */
static void table_step(Cpu *c, gaddr o, gaddr tab, uint32_t index, uint32_t back) {
    uint32_t fn = *W(tab + (index << 2));
    ARG(0) = o; ARG(1) = fn;
    c->r[31] = back; rt_call_indirect(c, fn);
}

/* (menu item): its step from 0x08A16D50 by +5, then 0x088219B0, the countdown voice (0x08855DBC) and
   0x088215C4. */
SFA_FUNC(08854E00, menu_item_step) {
    gaddr o = ARG(0); uint32_t sv[2];
    enter(c, o, sv);
    table_step(c, o, 0x08A16D50u, *B(o + 5), 0x08854E30u);
    call1(c, o, f_088219B0, 0x08854E38u);
    call1(c, o, f_08855DBC, 0x08854E40u);
    call1(c, o, f_088215C4, 0x08854E48u);
    leave(c, sv);
}


void f_08855934(Cpu *c);

/* (object): +82 counts down; at 0 (before the count), +6 moves on and BATTLE + 44 = 4. Then moved (0x08855934). */
SFA_FUNC(08855874, count_82_then_move) {
    gaddr o = ARG(0);
    int16_t t = S16(o + 82);
    *H(o + 82) = (uint16_t)(t - 1);
    c->r[7] = (uint32_t)(int32_t)t - 1;
    if (t != 0) { c->r[5] = o + 82; c->r[6] = (uint32_t)(int32_t)t; }
    else {
        *B(o + 6) = (uint8_t)(*B(o + 6) + 1);
        *B(BATTLE + 44) = 4;
        c->r[5] = BATTLE; c->r[6] = 4;
    }
    c->r[29] -= 0x20;
    f_08855934(c);
    c->r[29] += 0x20;
}



/* ---------------------------------------------------------------- counters */
static void inc8(gaddr a) { *B(a) = (uint8_t)(*B(a) + 1); }

/* (object): +4 on, +5 = 0 ... and the like: a step's first moves. */
SFA_FUNC(088554F0, step_on_5_speed) { gaddr o = ARG(0); inc8(o + 5); *W(o + 96) = 0xFFF00000u; }



/* (object): +5 on, speed +100 = 0x140000, +108 = -1.0. */
SFA_FUNC(08854E58, step_on_5_rise) {
    gaddr o = ARG(0);
    *B(o + 5) = (uint8_t)(*B(o + 5) + 1);
    *W(o + 100) = 0x140000u;
    *W(o + 108) = 0xFFFF0000u;
}

