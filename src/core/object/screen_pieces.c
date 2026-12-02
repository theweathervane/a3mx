/* Pieces of the screens around a fight: their set-ups by type, copies of another piece, pieces that
 * move and turn round or bounce at a target, and the ISM name box.
 *
 * An object here: +3 its type, +4 / +5 its step and substep, +9 / +11 / +12 / +13 / +14 / +15 how it is
 * drawn (+11 the facing), +18 / +22 its place (the whole pixels of +16 / +20), +24 / +26 its size, +28
 * its frame, +78 a number given at its making, +86 a draw setting and +148 its kind.
 */
#include "step.h"
#include "../guest_mem.h"

#define GAME           0x08E75910u
#define G_FRAME_16     16            /* s16: its low byte goes to +32 of a piece set up */
#define G_SCREEN_BITS  22            /* s16: the high byte a bit for each piece type that is done */

#define O_TYPE         3
#define O_STEP         4
#define O_SUBSTEP      5
#define O_BITS         6
#define O_FACING       11
#define O_X            16            /* a word, 16.16; the whole pixels at +18 */
#define O_Y            20            /* a word, 16.16; the whole pixels at +22 */
#define O_FRAME        28
#define O_32           32
#define O_KEPT         44            /* the piece it made */
#define O_COUNT_73     73            /* s8 */
#define O_NUMBER       78            /* s8 */
#define O_COUNT_79     79
#define O_DRAW         86            /* s16 */
#define O_OWNER        88
#define O_TARGET       92            /* s16 x, s16 y */
#define O_SPEED        96            /* s16 x, s16 y */
#define O_ACCEL        100           /* s16 x, s16 y */
#define O_MOVES        104           /* s8 x, s8 y: the axis moves */
#define O_FLIPPED      106           /* s8 x, s8 y: the speed's sign turned round */
#define O_KIND         148
#define O_164          164
#define O_171          171

#define SCREEN_FLAG    0x09525DE3u   /* s8 */
#define TYPE_PLACES    0x08A2EA10u   /* 10 bytes by type: x, y, +100, animation, +14 (u16 each) */
#define TYPE_ANIMS     0x08A2E988u
#define COPY_13        0x08A2E198u   /* s16 by number */
#define COPY_SPEEDS    0x08A2E190u   /* s16 by number */
#define B0_ANIMATION   0x08A29A00u

void f_0882196C(Cpu *c);   /* (object, animation) */
void f_08881D9C(Cpu *c);   /* (object, kind, x, y): set up at a place */
void f_088BD334(Cpu *c);   /* (record, n, 0xF0): its five kind-0x23 pieces */
void f_088B098C(Cpu *c); void f_088B09B8(Cpu *c); void f_088B48F0(Cpu *c); void f_088B4ABC(Cpu *c);
void f_08822F54(Cpu *c);   /* (kind, type): a piece made */

static void set_animation(Cpu *c, gaddr o, gaddr animation) { ARG(0) = o; ARG(1) = animation; f_0882196C(c); }
static void next_step(gaddr o) { *B(o + O_STEP) = (uint8_t)(*B(o + O_STEP) + 1); }
static uint16_t frame_16(void) { return (uint16_t)(S16(GAME + G_FRAME_16) & 0xFF); }

/* (object): the swap (0x088B098C / 0x088B48F0), then the counters' tick (0x088B09B8 / 0x088B4ABC). */
static void swap_then_tick(Cpu *c, GuestFunc swap, GuestFunc tick) {
    gaddr o = ARG(0);
    swap(c);
    ARG(0) = o; tick(c);
}
SFA_FUNC(088B0960, swap_then_tick_a) { swap_then_tick(c, f_088B098C, f_088B09B8); }
SFA_FUNC(088B48C4, swap_then_tick_b) { swap_then_tick(c, f_088B48F0, f_088B4ABC); }

/* (record): +6 counts on, +16 = 0xF0, and its five kind-0x23 pieces (0x088BD334). */
SFA_FUNC(088BC044, next_6_make_five) {
    gaddr record = ARG(0);
    uint32_t n = (uint32_t)*H(record + 6) + 1;
    *H(record + 6) = (uint16_t)n;
    *H(record + 16) = 0xF0;
    ARG(1) = n; ARG(2) = 0xF0;
    f_088BD334(c);
}

/* (object): the next step; set up as kind 0 at (0xB0, 0x88) with its animation. */
SFA_FUNC(088813EC, setup_b0_88) {
    gaddr o = ARG(0);
    next_step(o);
    ARG(1) = 0; ARG(2) = 0xB0; ARG(3) = 0x88;
    f_08881D9C(c);
    set_animation(c, o, *W(B0_ANIMATION));
}

/* One axis's move: the speed changes by its acceleration and the place moves by it (turned round
   with `flipped`); gives the speed it moved by. */
static int16_t axis_move(gaddr o, int axis, int flipped) {
    gaddr speed = o + O_SPEED + axis * 2;
    int16_t v = (int16_t)(S16(speed) + S16(speed + 4));
    *H(speed) = (uint16_t)v;
    if (flipped) v = (int16_t)-v;
    *W(o + O_X + axis * 4) += (uint32_t)(int32_t)v << 8;
    return v;
}

/* (object): moving on the axes that move for +73 frames; then the next substep, +79 = 2, and each
   moving axis turns round: a speed going the negative way reversed (not flipped), a positive one kept
   with its acceleration reversed (flipped); the acceleration doubles either way. */
SFA_FUNC(088B5578, move_then_turn) {
    gaddr o = ARG(0);
    for (int axis = 0; axis < 2; axis++)
        if (S8(o + O_MOVES + axis) != 0) axis_move(o, axis, 0);
    int8_t left = (int8_t)(S8(o + O_COUNT_73) - 1);
    *B(o + O_COUNT_73) = (uint8_t)left;
    if (left != 0) return;
    *B(o + O_SUBSTEP) = (uint8_t)(*B(o + O_SUBSTEP) + 1);
    *B(o + O_COUNT_79) = 2;
    for (int axis = 0; axis < 2; axis++) {
        if (S8(o + O_MOVES + axis) == 0) continue;
        gaddr speed = o + O_SPEED + axis * 2;
        int16_t v = S16(speed), accel = S16(speed + 4);
        if (v == 0) continue;
        if (v > 0) {
            *H(speed + 4) = (uint16_t)(int16_t)((int16_t)-accel * 2);
            *B(o + O_FLIPPED + axis) = 0xFF;
        } else {
            *H(speed) = (uint16_t)(int16_t)-v;
            *H(speed + 4) = (uint16_t)(int16_t)(accel * 2);
            *B(o + O_FLIPPED + axis) = 0;
        }
    }
}

/* (object): as move_then_turn's moves, flipped as +106 / +107 say; an axis going the negative way that
   reaches its target stops there, turns its speed round and sets its bit in +6. With any bit set, +6
   clears and +79 counts down; at 0 the next substep and the type's bit in GAME + 22's high byte. */
SFA_FUNC(088B56E4, bounce_at_target) {
    gaddr o = ARG(0);
    for (int axis = 0; axis < 2; axis++) {
        if (S8(o + O_MOVES + axis) == 0) continue;
        int16_t v = axis_move(o, axis, S8(o + O_FLIPPED + axis) != 0);
        gaddr speed = o + O_SPEED + axis * 2, place = o + O_X + axis * 4;
        if (S16(speed) >= 0) continue;
        int16_t target = S16(o + O_TARGET + axis * 2);
        int16_t short_by = (int16_t)(S16(place + 2) - target);
        if (short_by != 0 && (int16_t)(short_by ^ v) < 0) continue;
        *H(place + 2) = (uint16_t)target;
        *H(place) = 0;
        *H(speed) = (uint16_t)(-S16(speed));
        *B(o + O_BITS) = (uint8_t)(*B(o + O_BITS) | (1 << axis));
    }
    if (*B(o + O_BITS) == 0) return;
    *B(o + O_BITS) = 0;
    uint8_t left = (uint8_t)(*B(o + O_COUNT_79) - 1);
    *B(o + O_COUNT_79) = left;
    if (left != 0) return;
    *B(o + O_SUBSTEP) = (uint8_t)(*B(o + O_SUBSTEP) + 1);
    uint32_t bit = (1u << (*B(o + O_TYPE) & 31)) << 8, now = (uint32_t)(int32_t)S16(GAME + G_SCREEN_BITS);
    if ((now & 0xFF00 & bit) == 0) *H(GAME + G_SCREEN_BITS) = (uint16_t)(now | bit);
}

/* (object): the next step; by type: its kind, draw setting and +164 (types 0 - 3 and 8: 7 / 0x13 / 1;
   4 - 6 and 9: 0 / 0xC / 0; 7: 0 / 0x14 / 1), +160 = 0x7F under 4, +12 / +13 (8: 1 / 0; 4 and 5:
   0xFF / 0x20); its place, +100, +14 and animation from the type's entry. */
SFA_FUNC(088AED5C, setup_by_type_ea10) {
    gaddr o = ARG(0);
    next_step(o);
    uint32_t type = *B(o + O_TYPE);
    if (type < 4) *B(o + 160) = 0x7F;
    if (type < 10) {
        static const uint8_t KIND[10] = { 0, 0, 0, 0, 1, 1, 1, 2, 0, 1 };
        switch (KIND[type]) {
        case 0: *W(o + O_KIND) = 7; *H(o + O_DRAW) = 0x13; *W(o + O_164) = 1; break;
        case 1: *W(o + O_KIND) = 0; *H(o + O_DRAW) = 0xC;  *W(o + O_164) = 0; break;
        default: *W(o + O_KIND) = 0; *H(o + O_DRAW) = 0x14; *W(o + O_164) = 1; break;
        }
    }
    *H(o + O_32) = frame_16();
    *B(o + O_NUMBER) = 0;
    *H(o + 38) = 0;
    *B(o + 15) = 0; *B(o + 13) = 0; *B(o + 12) = 0; *B(o + O_FACING) = 0; *B(o + 9) = 0;
    *H(o + 26) = 1;
    *H(o + 24) = 5;
    if (type == 8) { *B(o + 12) = 1; *B(o + 13) = 0; }
    else if (type == 4 || type == 5) { *B(o + 12) = 0xFF; *B(o + 13) = 0x20; }
    gaddr entry = TYPE_PLACES + type * 10;
    *H(o + O_X + 2) = *H(entry);
    *H(o + O_Y + 2) = *H(entry + 2);
    *W(o + O_ACCEL) = *H(entry + 4);
    *B(o + 14) = (uint8_t)*H(entry + 8);
    set_animation(c, o, *W(TYPE_ANIMS + (uint32_t)*H(entry + 6) * 4));
}

/* (object, source): once GAME + 10's low byte is set, the next step, and it copies the source's kind,
   facing, place, size and frame with +9 = 3, +12 = 0xFF, +75 = 0x40, and +13 / its x speed by its
   number; +171 by GAME + 22's high byte (0, 1, 2, 7: 1) unless the screen flag; with neither, a
   kind-0x23 piece of type number + 6 is made and kept at +44 (its owner this one). */
SFA_FUNC(088AE5A8, copy_source_make_23) {
    gaddr o = ARG(0), source = ARG(1);
    if ((*H(GAME + 10) & 0xFF) == 0) return;
    next_step(o);
    *H(o + O_32) = frame_16();
    *W(o + O_KIND) = *W(source + O_KIND);
    *H(o + O_DRAW) = *H(source + O_DRAW);
    *B(o + 9) = 3;
    *W(o + O_164) = *W(source + O_164);
    *B(o + O_FACING) = *B(source + O_FACING);
    *B(o + 12) = 0xFF;
    *B(o + 14) = *B(source + 14);
    *B(o + 15) = *B(source + 15);
    *H(o + O_X + 2) = (uint16_t)S16(source + O_X + 2);
    *H(o + O_Y + 2) = (uint16_t)S16(source + O_Y + 2);
    *H(o + 24) = *H(source + 24);
    *H(o + 26) = *H(source + 26);
    *H(o + 38) = 0;
    *W(o + O_FRAME) = *W(source + O_FRAME);
    *B(o + 75) = 0x40;
    int32_t number = S8(o + O_NUMBER);
    *B(o + 13) = (uint8_t)(*B(o + 13) + S16(COPY_13 + (uint32_t)(number * 2)) + 3);
    *W(o + O_SPEED) = (uint32_t)(int32_t)S16(COPY_SPEEDS + (uint32_t)(number * 2));
    int32_t done = (S16(GAME + G_SCREEN_BITS) & 0xFF00) >> 8;
    int flag = S8(SCREEN_FLAG) != 0;
    *B(o + O_171) = !flag && (done == 0 || done == 1 || done == 2 || done == 7);
    if (flag || done != 0) return;
    ARG(0) = 0x23; ARG(1) = (uint32_t)(number + 6) & 0xFF;
    f_08822F54(c);
    gaddr made = c->r[2];
    if (made == 0) return;
    *B(made) = 1;
    *W(made + O_OWNER) = o;
    *W(o + O_KEPT) = made;
}

/* The box's colour: four bytes each at +36, +42 and +48. */
static void box_colours(gaddr o, uint8_t a, uint8_t b, uint8_t d) {
    for (int k = 0; k < 4; k++) { *B(o + 36 + k) = a; *B(o + 42 + k) = b; *B(o + 48 + k) = d; }
}

#define NB_OWNER       124
#define NB_KIND        92            /* 0 the name box, 1 - 3 a tinted strip */
#define SHOWN_TABLE    0x09525DE8u   /* the ranking table shown: +8 its character */
#define PLAIN_BOXES    0x08ACCD54u   /* by character: 1 the box sits on its owner */

/* (object): +128 on, shown (+93), +55 = 7, +3 its owner's +14, +136 = 0x80, at its owner's place. Kind
   0: 0xBB right and 0x60 up unless the shown character's box is plain, a 0x120 x 0x7E white box. Kinds
   1 / 2 / 3: a 0x60 x 0x10 strip in red, green or blue tints. */
SFA_FUNC_WRAPPED(088BDBB8, setup_name_box, i_ism_display_name_box) {
    gaddr o = ARG(0), owner = *W(o + NB_OWNER);
    *B(o + 128) = (uint8_t)(*B(o + 128) + 1);
    *B(o + 93) = 1;
    *B(o + 55) = 7;
    *B(o + 2) = 0;
    *B(o + 3) = *B(owner + 14);
    *B(o + 136) = 0x80;
    uint32_t kind = *B(o + NB_KIND);
    int32_t x = S16(owner + 18);
    if (kind == 0) {
        int plain = *B(PLAIN_BOXES + (uint32_t)(int32_t)S8(*W(SHOWN_TABLE) + 8)) == 1;
        *H(o + 6) = (uint16_t)(plain ? x : x + 0xBB);
        *H(o + 10) = (uint16_t)(S16(owner + 22) - (plain ? 0 : 0x60));
        *B(o + 56) = 3;
        *H(o + 12) = 0xFF70;
        *H(o + 24) = 0x4F;
        *H(o + 14) = 0x120;
        *H(o + 26) = 0x7E;
        box_colours(o, 0xFF, 0xFF, 0xFF);
        return;
    }
    *H(o + 6) = (uint16_t)x;
    *H(o + 10) = (uint16_t)S16(owner + 22);
    *B(o + 56) = 0;
    *H(o + 12) = 0;
    *H(o + 24) = 0;
    *H(o + 14) = 0x60;
    *H(o + 26) = 0x10;
    if (kind == 1) box_colours(o, 0xE0, 0x50, 0);
    else if (kind == 2) box_colours(o, 0x50, 0xE0, 0);
    else if (kind == 3) box_colours(o, 0x50, 0x50, 0xE0);
}

#define PART_ANIMS     0x08A302F8u   /* by type */
#define PART_PLACES    0x08A30330u   /* s16 x, s16 y by type */

/* (part, parent): the next step; kind, draw setting, +164, facing and +171 the parent's; how it is
   drawn by type (5: 1 / 1; 6, 7: 1 / 0x60; 8, 9: 1 / 2; 3: -1 / 1; others the parent's); +14, +15,
   size and +38 the parent's, +75 = 0x40, the type's animation and place (types 5 - 9 the parent's). */
SFA_FUNC(088B1ED0, part_from_parent) {
    gaddr o = ARG(0), parent = ARG(1);
    next_step(o);
    *W(o + O_KIND) = *W(parent + O_KIND);
    *H(o + O_DRAW) = *H(parent + O_DRAW);
    *W(o + O_164) = *W(parent + O_164);
    *B(o + 9) = 0;
    *B(o + O_FACING) = *B(parent + O_FACING);
    *B(o + O_171) = (uint8_t)S8(parent + O_171);
    uint32_t type = *B(o + O_TYPE);
    switch (type) {
    case 5: *B(o + 12) = 1; *B(o + 13) = 1; break;
    case 6: case 7: *B(o + 12) = 1; *B(o + 13) = 0x60; break;
    case 8: case 9: *B(o + 12) = 1; *B(o + 13) = 2; break;
    case 3: *B(o + 12) = 0xFF; *B(o + 13) = 1; ARG(3) = 1; break;
    default: *B(o + 12) = (uint8_t)S8(parent + 12); *B(o + 13) = *B(parent + 13); break;
    }
    *B(o + 14) = *B(parent + 14);
    *B(o + 15) = *B(parent + 15);
    *H(o + 24) = *H(parent + 24);
    *H(o + 26) = *H(parent + 26);
    *H(o + 38) = (uint16_t)S16(parent + 38);
    *B(o + 75) = 0x40;
    ARG(0) = o; ARG(1) = *W(PART_ANIMS + type * 4); ARG(2) = 0x40;
    f_0882196C(c);
    type = *B(o + O_TYPE);
    gaddr place = PART_PLACES + type * 4;
    *H(o + O_X + 2) = (uint16_t)S16(place);
    *H(o + O_Y + 2) = (uint16_t)S16(place + 2);
    if (type >= 5 && type < 10) {
        *H(o + O_X + 2) = (uint16_t)S16(parent + O_X + 2);
        *H(o + O_Y + 2) = (uint16_t)S16(parent + O_Y + 2);
    }
}

void f_088B4F2C(Cpu *c);   /* (object): moved and wrapped */
void f_088988FC(Cpu *c);   /* (fighter): its display side */
void f_08887D20(Cpu *c);   /* (panel, ...): its step by type */

/* (object): moved and wrapped; +82 counts down, at 0 the next substep. */
SFA_FUNC(088B4D88, move_then_count_82) {
    gaddr o = ARG(0);
    f_088B4F2C(c);
    int16_t left = (int16_t)(S16(o + 82) - 1);
    *H(o + 82) = (uint16_t)left;
    if (left == 0) *B(o + O_SUBSTEP) = (uint8_t)(*B(o + O_SUBSTEP) + 1);
}

#define PANEL_SIZES    0x08A25B6Cu   /* types 2 / 3: four s16 each */
#define P_KIND_92      92
#define P_OWNER        124

/* (panel): its next step (+128), shown (+93), +55 = 7, +3 = 0, +140 = 0xF, then by type: 0 and 1
   picture 0x1C / 0x1B and their sizes; 2 / 3 picture 0x1E with their sizes (+140 = 0xB); 4 picture
   0x1B coming in from its owner's side of the screen (x 0x240 moving -0x18 a frame, or -0xC0 moving
   0x18; y 0x40 / 0xC0 moving up / down by the owner being the computer), its colours 1; then its step
   by type (which takes what the PSP code leaves in a1 - a3). */
SFA_FUNC(08887EE8, panel_by_type) {
    gaddr o = ARG(0);
    *B(o + 128) = (uint8_t)(*B(o + 128) + 1);
    *B(o + 93) = 1;
    *B(o + 55) = 7;
    *B(o + 3) = 0;
    uint32_t type = *B(o + P_KIND_92);
    *B(o + 140) = 0xF;
    switch (type) {
    case 0:
        *B(o + 56) = 0; *B(o + 2) = 0x1C; *W(o + 4) = 0x00C00000u;
        *H(o + 12) = 0xFF40; *H(o + 24) = 0x20; *H(o + 14) = 0x180;
        ARG(1) = 0x180;
        break;
    case 1:
        *B(o + 136) = 0x80; *B(o + 56) = 6; *B(o + 2) = 0x1B; *W(o + 4) = 0x00C00000u;
        *H(o + 12) = 0xFF60; *H(o + 24) = 0x28; *H(o + 14) = 0x140; *H(o + 26) = 0x38;
        ARG(1) = 0x140; ARG(2) = 2;
        break;
    case 2: case 3: {
        gaddr sizes = PANEL_SIZES + (type & 1) * 8;
        *B(o + 56) = 6; *B(o + 2) = 0x1E;
        *H(o + 12) = (uint16_t)S16(sizes); *H(o + 14) = (uint16_t)S16(sizes + 2);
        *H(o + 24) = (uint16_t)S16(sizes + 4); *H(o + 26) = (uint16_t)S16(sizes + 6);
        *B(o + 140) = 0xB;
        ARG(1) = 0xB; ARG(2) = 0x1E;
        break;
    }
    case 4: {
        *B(o + 136) = 0x80; *B(o + 56) = 1; *B(o + 1) = 0;
        gaddr owner = *W(o + P_OWNER);
        *B(o + 2) = 0x1B;
        *H(o + 98) = 0xF;
        ARG(0) = owner; ARG(1) = 0x1B; ARG(2) = owner; f_088988FC(c);
        if (c->r[2] == 0) { *H(o + 6) = 0xFF40; *W(o + 104) = 0x18; }
        else { *H(o + 6) = 0x240; *W(o + 104) = 0xFFFFFFE8u; ARG(3) = 0xFFFFFFE8u; }
        if (S8(*W(o + P_OWNER) + 373) == 0) { *H(o + 10) = 0xC0; *W(o + 108) = 8; ARG(2) = 8; }
        else { *H(o + 10) = 0x40; *W(o + 108) = 0xFFFFFFF8u; ARG(2) = 0xFFFFFFF8u; }
        *H(o + 12) = 0xFF40; *H(o + 24) = 0x20; *H(o + 14) = 0x180; *H(o + 26) = 0x30;
        for (int i = 0; i < 4; i++) { *B(o + 36 + i) = 1; *B(o + 42 + i) = 1; *B(o + 48 + i) = 1; }
        ARG(1) = 0x180;
        break;
    }
    default:
        ARG(1) = 0x80; ARG(2) = 4;
        break;
    }
    ARG(0) = o; f_08887D20(c);
}

#define ROW_X          0x08A37390u   /* s16 by type */

void f_088B54FC(Cpu *c);   /* (object): +0x5C - +0x7F cleared */
void f_088B4578(Cpu *c);   /* (object): its trail filled with its place */
void f_088B544C(Cpu *c);   /* (object): its animation by type */
void f_088215C4(Cpu *c);   /* (object): drawn */

/* (particle): cleared, the next step; picture by its number (colour -1 with one), x by type at y 0x80,
   its trail filled, its animation, drawn. */
SFA_FUNC(088B4014, particle_row_start) {
    gaddr o = ARG(0);
    f_088B54FC(c);
    next_step(o);
    *W(o + O_KIND) = 0;
    int32_t number = S8(o + O_NUMBER);
    *H(o + O_DRAW) = 0xA;
    *B(o + 12) = number != 0 ? 0xFF : 0;
    *B(o + 13) = (uint8_t)number;
    *B(o + 9) = (uint8_t)number;
    *H(o + 36) = 0; *H(o + 38) = 0; *H(o + O_Y) = 0; *H(o + O_X) = 0;
    *B(o + 15) = 0; *B(o + 14) = 0; *B(o + O_FACING) = 0;
    *B(o + O_COUNT_73) = 8;
    *H(o + 24) = 5;
    *H(o + O_X + 2) = (uint16_t)S16(ROW_X + (uint32_t)*B(o + O_TYPE) * 2);
    *H(o + O_Y + 2) = 0x80;
    ARG(0) = o; f_088B4578(c);
    ARG(0) = o; f_088B544C(c);
    ARG(0) = o; f_088215C4(c);
}

#define POOL_4_FREE_SP 0x095176F3u   /* s8 */
#define G_10_SP        10            /* u16: the high byte counts on +3 */

void f_08822EAC(Cpu *c);   /* (kind, type): an object made */

static gaddr in_use(Cpu *c, uint32_t kind, uint32_t type, uint8_t b10, uint8_t b78) {
    ARG(0) = kind; ARG(1) = type; f_08822EAC(c);
    gaddr made = c->r[2];
    *B(made) = 1; *B(made + 10) = b10; *B(made + 78) = b78;
    return made;
}

/* (object): +3 counts GAME + 10's high byte (then cleared); with four free in pool 4, four kind-0x7D
   pieces (types 4 - 7); GAME + 22's low byte 0xF. */
SFA_FUNC(088B3A84, make_four_7d) {
    gaddr o = ARG(0);
    if (*H(GAME + G_10_SP) & 0xFF00) {
        *B(o + O_TYPE) = (uint8_t)(*B(o + O_TYPE) + 1);
        *H(GAME + G_10_SP) = (uint16_t)(*H(GAME + G_10_SP) & 0xFF);
    }
    if (S8(POOL_4_FREE_SP) >= 4)
        for (uint32_t type = 4; type <= 7; type++) in_use(c, 0x7D, type, 3, 0);
    *H(GAME + G_SCREEN_BITS) = (uint16_t)((S16(GAME + G_SCREEN_BITS) & 0xFF00) | 0xF);
}

/* (kind, type): four pieces (numbers 3, 2, 1, 0), each owned by the next. */
SFA_FUNC(088B3258, make_chain_of_four) {
    uint32_t kind = (uint32_t)(int32_t)(int16_t)ARG(0) & 0xFF, type = (uint32_t)(int32_t)(int16_t)ARG(1) & 0xFF;
    gaddr made[4];
    for (int i = 0; i < 4; i++) made[i] = in_use(c, kind, type, 2, (uint8_t)(3 - i));
    *W(made[2] + O_OWNER) = made[3];
    *W(made[1] + O_OWNER) = made[2];
    *W(made[0] + O_OWNER) = made[1];
}

/* ---- more pieces' steps (several callees take what is left in a1 - a3, so those are set as the PSP
   code leaves them) ---- */

void f_08821AA8(Cpu *c);   /* (object): its next frame */
void f_089CEFC8(Cpu *c);   /* (object): bounces by its owner */
void f_088B4C74(Cpu *c);   /* (object): its particle started */
void f_088AADD8(Cpu *c);   /* (object): the next entry of 0x08B02810 */
void f_088AE240(Cpu *c);   /* (object): drawn until +16 changes */
void f_088B4FD4(Cpu *c);   /* (object): wrapped */
void f_088BD1D4(Cpu *c);   /* (object): the 0x23 pair made */
void f_088BD268(Cpu *c);   /* (object): dropped to its routine's y */
void f_089E3364(Cpu *c);   /* (value): by its low four bits */
void f_088B4514(Cpu *c);   /* (object): its trail's point */
void f_088ABD4C(Cpu *c);   /* (list, n, i): whether its kind's objects moved */
void f_088B5334(Cpu *c);   /* (object, ...): the particles started */

#define TRAIL_STEPS    0x08A37398u   /* by substep */
#define PARTICLES      0x08B0285Cu   /* 66 of 16 bytes */
#define PARTICLE_PLACES 0x08B02C7Cu  /* 66 of 6 bytes */
#define PARTICLE_TABLE 0x08A3709Eu
#define PARTICLE_ANIMS 0x08A37310u
#define PARTICLE_COUNT 66
#define SELECT_TABLE   0x092E3E98u   /* the particles' table */

/* (object): bounces by its owner, then its next frame. */
SFA_FUNC(089CFFC4, bounce_then_next_frame) {
    gaddr o = ARG(0);
    f_089CEFC8(c);
    ARG(0) = o; f_08821AA8(c);
}

/* (object): +73 counts down; at 0 its particle starts. */
SFA_FUNC(088B4C40, count_73_then_particle) {
    gaddr o = ARG(0);
    uint32_t left = (uint32_t)(S8(o + O_COUNT_73) - 1);
    *B(o + O_COUNT_73) = (uint8_t)left;
    ARG(2) = left; ARG(3) = left << 24; ARG(1) = (uint32_t)(int32_t)(int8_t)left;
    if (ARG(1) == 0) f_088B4C74(c);
}

/* (object): +9 on, drawn as 0x2A / 4 / 0, then the next entry of 0x08B02810. */
SFA_FUNC(088AAD0C, entry_2810_restart) {
    gaddr o = ARG(0);
    *B(o + 9) = (uint8_t)(*B(o + 9) + 1);
    *B(o + 13) = 0x2A; *B(o + 14) = 4; *B(o + 15) = 0;
    ARG(1) = 4; ARG(2) = 0x2A;
    f_088AADD8(c);
}

/* (object, leader): x moves by its speed, y and facing the leader's; then drawn until +16 changes. */
SFA_FUNC(088ADEF0, follow_y_and_draw) {
    gaddr o = ARG(0), leader = ARG(1);
    uint32_t speed = *W(o + O_SPEED);
    *H(o + O_X + 2) = (uint16_t)((uint32_t)(int32_t)S16(o + O_X + 2) + speed);
    uint32_t y = (uint32_t)(int32_t)S16(leader + O_Y + 2);
    *H(o + O_Y + 2) = (uint16_t)y;
    uint32_t facing = *B(leader + O_FACING);
    *B(o + O_FACING) = (uint8_t)facing;
    ARG(1) = facing; ARG(2) = y; ARG(3) = speed;
    f_088AE240(c);
}

/* (object): moved by its speeds (8.8, x into +16, y into +108), then wrapped. */
SFA_FUNC(088B4F2C, move_then_wrap) {
    gaddr o = ARG(0);
    uint32_t dx = (uint32_t)(int32_t)S16(o + O_SPEED) << 8;
    uint32_t x = *W(o + O_X) + dx, y_was = *W(o + 108);
    *W(o + O_X) = x;
    uint32_t y = y_was + ((uint32_t)(int32_t)S16(o + O_SPEED + 2) << 8);
    *W(o + 108) = y;
    ARG(1) = y; ARG(2) = x; ARG(3) = dx; c->r[8] = y_was;
    f_088B4FD4(c);
}

/* (object): substep 0 makes the 0x23 pair, 1 drops it to its routine's y; then drawn. */
SFA_FUNC(088BD180, pair_23_step_then_draw) {
    gaddr o = ARG(0);
    uint32_t substep = *B(o + O_SUBSTEP);
    ARG(1) = 1;
    if (substep == 0) { ARG(0) = o; f_088BD1D4(c); }
    else if (substep == 1) { ARG(0) = o; f_088BD268(c); }
    ARG(0) = o; f_088215C4(c);
}

/* (object, value): while the value's +2 is under +119 it animates and is drawn; otherwise step 2. */
SFA_FUNC(089CF6A8, animate_while_under_119) {
    gaddr o = ARG(0);
    ARG(2) = *B(o + 119);
    ARG(1) = (int32_t)S16(ARG(1) + 2) < (int32_t)ARG(2);
    if (!ARG(1)) { *B(o + O_STEP) = 2; return; }
    ARG(0) = o; f_08821AA8(c);
    ARG(0) = o; f_088215C4(c);
}

/* (object): the value for +28 by its low four bits (0 none; 2 the one at +1484; otherwise +28). */
SFA_FUNC(089E3400, value_of_28) {
    gaddr o = ARG(0);
    int32_t v = (int32_t)*W(o + O_FRAME);
    ARG(1) = (uint32_t)v; ARG(2) = 2;
    if (v == 0) { RETURN(0); return; }
    ARG(0) = v == 2 ? *W(o + 1484) : (uint32_t)v;
    f_089E3364(c);
}

/* (object): its step by substep, its trail's point, and drawn while the substep is under 5. The
   steps may read the object from s0. */
SFA_FUNC(088B40E0, step_trail_draw) {
    gaddr o = ARG(0);
    uint32_t s0 = c->r[16];
    c->r[16] = o;
    gaddr step = *W(TRAIL_STEPS + (uint32_t)*B(o + O_SUBSTEP) * 4);
    ARG(1) = step; ARG(0) = o;
    rt_call_indirect(c, step);
    ARG(0) = o; f_088B4514(c);
    if ((int32_t)*B(o + O_SUBSTEP) < 5) { ARG(0) = o; f_088215C4(c); }
    c->r[16] = s0;
}

/* (object): +80 / +78 set; each of +21's three bits not yet set is set once its kind's objects have
   moved; with all three, +17 on. */
SFA_FUNC(088ABC3C, three_kinds_moved) {
    gaddr o = ARG(0);
    static const struct { gaddr list; uint32_t n; } KINDS[3] = {
        { 0x08B027C8u, 0x140 }, { 0x08B027F8u, 0x1A0 }, { 0x08B02828u, 0x280 } };
    *B(o + 80) = 1; *B(o + 78) = 1;
    for (uint32_t i = 0; i < 3; i++) {
        uint32_t bit = 1u << i;
        if (*B(o + 21) & bit) continue;
        ARG(0) = KINDS[i].list; ARG(1) = KINDS[i].n; ARG(2) = i;
        f_088ABD4C(c);
        if ((int32_t)c->r[2] > 0 && !(*B(o + 21) & bit)) *B(o + 21) = (uint8_t)(*B(o + 21) | bit);
    }
    if (*B(o + 21) == 7) *B(o + 17) = (uint8_t)(*B(o + 17) + 1);
}

/* (object): the 66 particles cleared and given their places from the table (kept for the select
   screen), the object set up (kind 0x7D's place, its animation) and the particles started. */
SFA_FUNC(088B5074, particles_setup) {
    gaddr o = ARG(0);
    f_088B54FC(c);
    uint32_t last = 0;
    for (uint32_t k = 0; k < PARTICLE_COUNT; k++) {
        gaddr particle = PARTICLES + k * 16, place = PARTICLE_PLACES + k * 6, from = PARTICLE_TABLE + k * 6;
        for (uint32_t i = 0; i < 16; i++) *B(particle + i) = 0;
        *H(place) = *H(from); *H(place + 2) = *H(from + 2);
        last = *H(from + 4);
        *H(place + 4) = (uint16_t)last;
    }
    next_step(o);
    *W(o + O_KIND) = 1; *H(o + O_DRAW) = 10;
    *W(SELECT_TABLE) = PARTICLE_TABLE;
    *B(o + 9) = 3; *H(o + 38) = 0;
    *B(o + 15) = 0; *B(o + 14) = 0; *B(o + O_FACING) = 0;
    *B(o + 12) = 0xFF; *B(o + 13) = 1;
    *H(o + 24) = 7; *H(o + 26) = 3; *H(o + 82) = 0x10;
    *H(o + O_X + 2) = 0xB8; *H(o + O_Y + 2) = 0x7D;
    gaddr end = PARTICLES + PARTICLE_COUNT * 16;
    ARG(0) = o; ARG(1) = 0x7D; ARG(2) = 7; ARG(3) = end;
    c->r[8] = PARTICLE_COUNT; c->r[9] = 0; c->r[10] = end; c->r[11] = last;
    f_088B5334(c);
    set_animation(c, o, *W(PARTICLE_ANIMS + 8));
}

/* ---- pieces placed by their owners, by tables or by the screen ---- */

void f_0880E434(Cpu *c);   /* (place, shape, alpha): a shape drawn */
void f_088BAC18(Cpu *c);   /* (object): the option pulse */
void f_08823338(Cpu *c);   /* (kind, type): one from the third list */

#define SCREEN_KINDS   0x08ACCD54u   /* by the shown table's character: 1 the plain screen */
#define SHOWN_TABLE_SP 0x09525DE8u   /* +8 its character */
#define SIDE_RECORDS   0x09519588u   /* 0x354 bytes by side */
#define SIDE_RECORD_SIZE 0x354
#define TYPE_PLACES_B  0x08A2FBC0u   /* (x, y, x speed) s16 by type, 8 bytes */
#define NUMBER_ANIMS   0x08A2FA28u   /* by number */
#define WAVE           0x08A24B6Cu   /* s8 by the wait */
#define CAMERA_LAYER_0 0x092E8800u   /* +16 / +20 its place, +132 / +136 its speeds */
#define ENTRY_SCREEN_ANIM 0x08A3C87Cu
#define ENTRY_PANEL_ANIM 0x08A3C8C8u
#define OPTION_ROWS_Y  0x08A3CAF6u   /* s16 by the option row */
#define OPTION_ROW     0x08A05898u   /* a word */
#define ENTRY_PICTURES 0x08ACCB10u   /* by character: + 0x51 */
#define SCREEN_STEPS   0x08AB6688u   /* by substep */
#define STEPS_C6EC     0x08A2C6ECu   /* by +9 */

static int plain_screen(void) { return *B(SCREEN_KINDS + (uint32_t)(int32_t)S8(*W(SHOWN_TABLE_SP) + 8)) == 1; }

/* (object): moved by its speeds (8.8, x into +16, y into +108), the speeds by their accelerations,
   then wrapped. */
SFA_FUNC(088B4F70, move_96_wrap_108) {
    gaddr o = ARG(0), speed = o + O_SPEED;
    *W(o + O_X) += (uint32_t)(int32_t)S16(speed) << 8;
    *H(speed) = (uint16_t)(S16(speed) + S16(speed + 4));
    *W(o + 108) += (uint32_t)(int32_t)S16(speed + 2) << 8;
    *H(speed + 2) = (uint16_t)(S16(speed + 2) + S16(speed + 6));
    ARG(1) = speed;
    f_088B4FD4(c);
}

/* (object): at its owner's (+124) place; the name box (number 0) 0xBB right and 0x60 up unless the
   screen is the plain one. */
SFA_FUNC(088BDB2C, place_at_parent_124) {
    gaddr o = ARG(0), owner = *W(o + 124);
    int32_t x = S16(owner + O_X + 2);
    int moved = *B(o + 92) == 0 && !plain_screen();
    *H(o + 6) = (uint16_t)(moved ? x + 0xBB : x);
    *H(o + 10) = (uint16_t)(S16(owner + O_Y + 2) - (moved ? 0x60 : 0));
}

/* (object): its wait counts down (the next substep at 0); y 0x8C (type 10) or 0x74 plus a quarter of
   the wait + 3. */
SFA_FUNC(08856DA4, count_82_set_y) {
    gaddr o = ARG(0);
    int32_t left = (int16_t)(S16(o + 82) - 1);
    *H(o + 82) = (uint16_t)left;
    if (left == 0) *B(o + O_SUBSTEP) = (uint8_t)(*B(o + O_SUBSTEP) + 1);
    int32_t quarter = (int16_t)(((int32_t)(int16_t)(left + 3)) >> 2);
    *H(o + O_Y + 2) = (uint16_t)(int16_t)(quarter + (*B(o + O_TYPE) == 10 ? 0x8C : 0x74));
}

/* (object): its wait counts down (the next substep at 0); y 0x80 plus (or, with +10, minus) the wave
   by the wait; drawn. */
SFA_FUNC(08881644, count_82_wave_y) {
    gaddr o = ARG(0);
    int32_t left = (int16_t)(S16(o + 82) - 1);
    *H(o + 82) = (uint16_t)left;
    if (left == 0) *B(o + O_SUBSTEP) = (uint8_t)(*B(o + O_SUBSTEP) + 1);
    int32_t wave = S8(WAVE + (uint32_t)(int32_t)S16(o + 82));
    *H(o + O_Y + 2) = (uint16_t)(*B(o + 10) == 0 ? wave + 0x80 : 0x80 - wave);
    f_088215C4(c);
}

/* (object): the next substep; place and x speed by type, the animation by number. */
SFA_FUNC(088B0C94, place_by_3_anim_by_78) {
    gaddr o = ARG(0);
    *B(o + O_SUBSTEP) = (uint8_t)(*B(o + O_SUBSTEP) + 1);
    gaddr place = TYPE_PLACES_B + (uint32_t)(int32_t)(int16_t)(*B(o + O_TYPE) << 2) * 2;
    *H(o + O_X + 2) = (uint16_t)S16(place);
    *H(o + O_Y + 2) = (uint16_t)S16(place + 2);
    *W(o + O_SPEED) = (uint32_t)(int32_t)S16(place + 4);
    uint32_t at = (uint32_t)(int32_t)S8(o + O_NUMBER) << 2;
    ARG(2) = 0x08A30000u; ARG(3) = at;
    set_animation(c, o, *W(NUMBER_ANIMS + at));
}

/* (object): +6 counts the frames while +10 is positive; when +10's low byte runs out (or +10 is 0)
   the first camera layer moves by its speeds. */
SFA_FUNC(088BC070, count_then_scroll) {
    gaddr o = ARG(0);
    uint16_t count = *H(o + 10);
    if ((int16_t)count > 0) *H(o + 6) = (uint16_t)(*H(o + 6) + 1);
    if (count != 0) {
        uint8_t left = (uint8_t)(*B(o + 10) - 1);
        *B(o + 10) = left;
        if (left != 0) return;
        *H(o + 10) = 0;
    }
    *W(CAMERA_LAYER_0 + 16) += *W(CAMERA_LAYER_0 + 132);
    *W(CAMERA_LAYER_0 + 20) += *W(CAMERA_LAYER_0 + 136);
}

/* (object): at its owner's place, (0x1B, 0x50) on the plain screen, (-0xA0, 0xB0) otherwise; drawn. */
SFA_FUNC(088BC740, place_by_screen_kind) {
    gaddr o = ARG(0), owner = *W(o + O_OWNER);
    int plain = plain_screen();
    *H(o + O_X + 2) = (uint16_t)(S16(owner + O_X + 2) + (plain ? 0x1B : -0xA0));
    *H(o + O_Y + 2) = (uint16_t)(S16(owner + O_Y + 2) + (plain ? 0x50 : 0xB0));
    f_088215C4(c);
}

/* The ENTRY screen's pieces: the next step, set up plainly at (x, y) with `animation`. */
static void entry_piece(Cpu *c, gaddr o, uint8_t b12, uint8_t b13, uint16_t x, uint16_t y, gaddr animation, uint32_t a2) {
    next_step(o);
    *W(o + O_KIND) = 0; *H(o + O_DRAW) = 0x12; *W(o + O_164) = 0;
    *B(o + 13) = b13; *B(o + 12) = b12; *H(o + 38) = 0;
    *B(o + 14) = 0; *B(o + O_FACING) = 0; *B(o + 9) = 0;
    *H(o + 24) = 6;
    *H(o + O_X + 2) = x; *H(o + O_Y + 2) = y;
    ARG(2) = a2;
    set_animation(c, o, *W(animation));
}

/* (object): set up at (0xC0, 0x70). */
SFA_FUNC(088CED2C, setup_c0_70) { entry_piece(c, ARG(0), 0, 0, 0xC0, 0x70, ENTRY_SCREEN_ANIM, 0x70); }

/* (object): set up at (0xC0, 0x48), picture 0xD. */
SFA_FUNC(088CEE04, setup_c0_48) { entry_piece(c, ARG(0), 1, 0xD, 0xC0, 0x48, ENTRY_PANEL_ANIM, 0xC0); }

/* (object): y by the option row; shown with the option pulse while the screen runs its first step. */
SFA_FUNC(088CFBFC, option_y_pulse) {
    gaddr o = ARG(0);
    *B(o + 93) = 0;
    *H(o + 10) = (uint16_t)S16(OPTION_ROWS_Y + *W(OPTION_ROW) * 2);
    if (*H(GAME + 4) == 0 || *H(GAME + 6) != 0) return;
    ARG(0) = o; f_088BAC18(c);
    *B(o + 93) = 1;
}

/* (object): while its owner is shown, at its place (+0x4C, -16), with its picture by the side record's
   character when that is in use. */
SFA_FUNC(088D0738, place_by_side_record) {
    gaddr o = ARG(0), owner = *W(o + O_OWNER);
    if (*B(owner + 1) == 0) return;
    int64_t at = (int64_t)S8(owner + O_NUMBER) * SIDE_RECORD_SIZE;
    c->lo = (uint32_t)at; c->hi = (uint32_t)(at >> 32);
    gaddr record = SIDE_RECORDS + (uint32_t)at;
    if (S8(record) != 0) *H(o + 84) = (uint16_t)(*B(ENTRY_PICTURES + (uint32_t)(int32_t)S8(record + 1)) + 0x51);
    *H(o + O_X + 2) = (uint16_t)(S16(owner + O_X + 2) + 0x4C);
    *H(o + O_Y + 2) = (uint16_t)(S16(owner + O_Y + 2) - 16);
}

/* (place, record): three shapes from three times the record's +3, 0x80 apart from (0, -16), alpha 7. */
SFA_FUNC(0880D5B4, three_shapes) {
    gaddr place = ARG(0);
    uint32_t shape = (uint32_t)*B(ARG(1) + 3) * 3;
    *H(place) = 0;
    *H(place + 2) = 0xFFF0;
    for (uint32_t i = 0; i < 3; i++, shape++) {
        ARG(0) = place; ARG(1) = shape; ARG(2) = 7;
        f_0880E434(c);
        *H(place) = (uint16_t)(S16(place) + 0x80);
    }
}

/* (object): the first time two pieces (kind 7, types 9 and 10), or nothing more this frame when one
   can't be made; then its step by +9. The steps may read the object from s0. */
SFA_FUNC(088AB0A4, make_9_10_then_step) {
    gaddr o = ARG(0);
    if (*B(o + 92) == 0) {
        for (uint32_t type = 9; type < 11; type++) {
            ARG(0) = 7; ARG(1) = type; f_08823338(c);
            if (c->r[2] == 0) return;
        }
        *B(o + 92) = 1;
    }
    uint32_t s0 = c->r[16];
    c->r[16] = o;
    gaddr step = *W(STEPS_C6EC + (uint32_t)*B(o + 9) * 4);
    ARG(0) = o; ARG(1) = step;
    rt_call_indirect(c, step);
    c->r[16] = s0;
}

/* (object): number 2 moves up by 8 to 240, number 3 down by 8 to 80; +128 on once GAME + 16's low
   byte is no longer +94. */
SFA_FUNC(088B265C, slide_until_16_changes) {
    gaddr o = ARG(0);
    uint32_t number = *B(o + 92);
    int32_t y = S16(o + 10);
    if (number == 2 && y >= 241) *H(o + 10) = (uint16_t)(y - 8);
    else if (number == 3 && y < 80) *H(o + 10) = (uint16_t)(y + 8);
    if ((S16(GAME + G_FRAME_16) & 0xFF) != S16(o + 94)) *B(o + 128) = (uint8_t)(*B(o + 128) + 1);
}

/* (object): unless +72 is negative, at the point four back in its owner's trail ring (+0x70, +36 the
   head); +72 = 1 once the slot two after that is empty. */
SFA_FUNC(088B4498, follow_trail) {
    gaddr o = ARG(0);
    if (S8(o + 72) < 0) return;
    gaddr owner = *W(o + O_OWNER), ring = owner + 0x70;
    uint32_t i = (uint32_t)(int32_t)(int16_t)(S16(owner + 36) - 4) & 0xF;
    *H(o + O_X + 2) = (uint16_t)S16(ring + i * 2);
    *H(o + O_Y + 2) = (uint16_t)S16(ring + i * 2 + 2);
    uint32_t j = (uint32_t)(int32_t)(int16_t)(i + 2) & 0xF;
    if (S16(ring + j * 2) == -1) *B(o + 72) = 1;
}

/* (object): +0x70 - +0x7F, +0x5C - +0x5F and +0x60 - +0x6B cleared. */
SFA_FUNC(088B54FC, clear_5c_7f) {
    gaddr o = ARG(0);
    for (uint32_t i = 0; i < 16; i++) *B(o + 0x70 + i) = 0;
    for (uint32_t i = 0; i < 4; i++) *B(o + 0x5C + i) = 0;
    for (uint32_t i = 0; i < 12; i++) *B(o + 0x60 + i) = 0;
}

/* (object): the next step; a copy of its owner 0xB0 left and 12 down, picture - 2, +84 = 0x27. */
SFA_FUNC(088BCCF4, copy_parent_left) {
    gaddr o = ARG(0), owner = *W(o + O_OWNER);
    next_step(o);
    *B(o + 9) = 1;
    *H(o + 24) = *H(owner + 24);
    *B(o + 14) = *B(owner + 14);
    *B(o + O_FACING) = *B(owner + O_FACING);
    *H(o + O_X + 2) = (uint16_t)(S16(owner + O_X + 2) - 0xB0);
    *H(o + O_Y + 2) = (uint16_t)(S16(owner + O_Y + 2) + 0xC);
    *B(o + 12) = (uint8_t)S8(owner + 12);
    *H(o + O_DRAW) = 0x16;
    *B(o + 13) = (uint8_t)(*B(owner + 13) - 2);
    *W(o + O_164) = 1;
    *H(o + 84) = 0x27;
    *W(o + O_KIND) = 3;
}

/* (object, value): while the value's +2 is under the object's +119, its step by substep with (object,
   value) and drawn; otherwise step 2. The steps may read the object from s0. */
SFA_FUNC(089D3174, step_while_under_119) {
    gaddr o = ARG(0), value = ARG(1);
    if (S16(value + 2) >= (int32_t)*B(o + 119)) { *B(o + O_STEP) = 2; ARG(0) = 2; return; }
    uint32_t s0 = c->r[16];
    c->r[16] = o;
    gaddr step = *W(SCREEN_STEPS + (uint32_t)*B(o + O_SUBSTEP) * 4);
    ARG(0) = o; ARG(1) = value; ARG(2) = step;
    rt_call_indirect(c, step);
    ARG(0) = o; f_088215C4(c);
    c->r[16] = s0;
}

/* ---- the 0x08B02810 entries, the options' pieces and the particle field ---- */

#define ENTRY_XY       0x08B02810u   /* two words: x, y (16.16) */
#define ENTRY_XY_2     0x08B027B0u
#define ENTRY_PLACES   0x08A2C6C4u   /* six (x, y) s16 */
#define CAMERA_LAYER_2 0x092E8940u
#define OPTION_Y_BY_13 0x08A3CAF2u   /* s16 by the owner's +13 */
#define MODE_ANIMS     0x08A3C87Cu   /* +36 by GAME + 6 */
#define BESIDE_ANIM    0x08A3C8B8u
#define PARTICLE_SPEEDS 0x08A37628u  /* eleven s16 */
#define PARTICLE_SPINS 0x08A3763Eu   /* 66 s16 */
#define G_CHOSEN_11    11

void f_088AB1D8(Cpu *c);   /* (object, n): the entries set from n */
void f_088AC37C(Cpu *c);   /* (object): +88 run to 21 */
void f_08821330(Cpu *c);   /* (object): its routine's entry */

/* (object): +80 set, the third camera layer's +122 = 2, and the entry place from +15 of the six
   (round again), +15 moving on. */
SFA_FUNC(088AADD8, next_2810_entry) {
    gaddr o = ARG(0);
    *B(o + 80) = 1;
    if (*B(o + 15) >= 6) *B(o + 15) = 0;
    *B(CAMERA_LAYER_2 + 122) = 2;
    gaddr place = ENTRY_PLACES + (uint32_t)*B(o + 15) * 4;
    *W(ENTRY_XY) = (uint32_t)(int32_t)S16(place) << 16;
    *W(ENTRY_XY + 4) = (uint32_t)(int32_t)S16(place + 2) << 16;
    *B(o + 15) = (uint8_t)(*B(o + 15) + 1);
}

/* (object): +13 counts down: at 0 GAME + 22 bit 4, +9 on and entry 8; under 8 GAME + 22 bit 2 and the
   entry flashing 0 / 8; otherwise entry 0. */
SFA_FUNC(088AB150, flash_13_entry) {
    gaddr o = ARG(0);
    uint8_t left = (uint8_t)(*B(o + 13) - 1);
    *B(o + 13) = left;
    uint32_t entry = 0;
    if (left == 0) {
        *H(GAME + G_SCREEN_BITS) = (uint16_t)(S16(GAME + G_SCREEN_BITS) | 4);
        *B(o + 9) = (uint8_t)(*B(o + 9) + 1);
        entry = 8;
    }
    if (*B(o + 13) < 8) {
        *H(GAME + G_SCREEN_BITS) = (uint16_t)(S16(GAME + G_SCREEN_BITS) | 2);
        entry = ((uint32_t)*B(o + 13) & 1) << 3;
    }
    ARG(1) = entry;
    f_088AB1D8(c);
}

/* (object): each time +88 has run to 21: +13 on to 3 with +12 = 0xB0 and GAME + 22's low byte 0xF;
   at 3 +9 = 4. Then +9 counts down. */
SFA_FUNC(088AC210, count_13_to_3) {
    gaddr o = ARG(0);
    f_088AC37C(c);
    if (c->r[2] != 0) return;
    uint32_t n = *B(o + 13);
    if (n != 3) {
        *B(o + 13) = (uint8_t)(n + 1);
        *B(o + 12) = 0xB0;
        *H(GAME + G_SCREEN_BITS) = (uint16_t)((S16(GAME + G_SCREEN_BITS) & 0xFF00) | 0xF);
    } else *B(o + 9) = 4;
    *B(o + 9) = (uint8_t)(*B(o + 9) - 1);
}

/* (object): y by its owner's +13 unless +94; shown on screen 2 when the owner's +2 is 1, or screen 3
   when its +1 is 1. */
SFA_FUNC(088CFB7C, option_y_show_by_mode) {
    gaddr o = ARG(0), owner = *W(o + 124);
    if (S16(o + 94) == 0) *H(o + 10) = (uint16_t)S16(OPTION_Y_BY_13 + (uint32_t)(int32_t)S8(owner + 13) * 2);
    *B(o + 93) = 0;
    uint32_t screen = *H(GAME + 6);
    if ((screen == 2 && S8(owner + 2) == 1) || (screen == 3 && S8(owner + 1) == 1)) *B(o + 93) = 1;
}

/* (object): on screen 2, the option pulse and shown while the screen runs; +136 cleared when its
   owner's +1 is 2. */
SFA_FUNC(088CF880, option_pulse_mode_2) {
    gaddr o = ARG(0), owner = *W(o + 124);
    *B(o + 93) = 0;
    if (*H(GAME + 6) != 2) return;
    ARG(0) = o; f_088BAC18(c);
    *B(o + 93) = *H(GAME + 4) != 0 ? 1 : 0;
    if (S8(owner + 1) == 2) *B(o + 136) = 0;
}

/* (object): while +78 has bit 2 and it moves (+100 or +108), y held at +114 once it gets there (from
   either side by +100's sign) and bit 2 cleared; 0 while still on its way. */
SFA_FUNC(089CF0A4, stop_at_114) {
    gaddr o = ARG(0);
    int32_t flags = S8(o + O_NUMBER);
    if ((flags & 2) == 0) { RETURN(1); return; }
    uint32_t speed = *W(o + O_ACCEL);
    if ((speed | *W(o + 108)) != 0) {
        int32_t y = S16(o + O_Y + 2), stop = S16(o + 114);
        if ((int32_t)speed < 0) { y = (int16_t)(-y); stop = (int16_t)(-stop); }
        if (y < stop) { RETURN(0); return; }
        *H(o + O_Y + 2) = (uint16_t)S16(o + 114);
    }
    *B(o + O_NUMBER) = (uint8_t)(flags & ~2);
    RETURN(1);
}

/* An options piece: the next step, set up plainly at (x, y) with `animation` (+38 kept). */
static void option_piece(Cpu *c, gaddr o, uint8_t b13, uint16_t x, uint16_t y, gaddr animation) {
    next_step(o);
    *W(o + O_KIND) = 0; *H(o + O_DRAW) = 0x12; *W(o + O_164) = 0;
    *B(o + 12) = 1; *B(o + 13) = b13; *H(o + 24) = 6;
    *B(o + 9) = 0; *B(o + 14) = 0; *B(o + O_FACING) = 0;
    *H(o + O_X + 2) = x; *H(o + O_Y + 2) = y;
    set_animation(c, o, *W(animation));
}

/* (object): hidden, set up at (0, 0) as picture 0xD with the animation for the screen. */
SFA_FUNC(088CE97C, setup_by_mode_hidden) {
    gaddr o = ARG(0);
    *B(o + 1) = 0;
    ARG(2) = MODE_ANIMS;
    option_piece(c, o, 0xD, 0, 0, (uint32_t)*H(GAME + 6) * 4 + MODE_ANIMS + 36);
}

/* (object): shown, set up as picture 0xE at its owner's place + (0x72, -8). */
SFA_FUNC(088CEA34, setup_beside_parent_e) {
    gaddr o = ARG(0), owner = *W(o + O_OWNER);
    *B(o + 1) = 1;
    ARG(2) = 0x08A40000u; ARG(3) = 0xE;
    option_piece(c, o, 0xE, (uint16_t)(S16(owner + O_X + 2) + 0x72), (uint16_t)(S16(owner + O_Y + 2) - 8), BESIDE_ANIM);
}

/* (object): shown, the next step, set up as picture 3 with the picture of its owner's side record. */
SFA_FUNC(088D06B0, setup_by_side_record) {
    gaddr o = ARG(0);
    int64_t at = (int64_t)S8(*W(o + O_OWNER) + O_NUMBER) * SIDE_RECORD_SIZE;
    c->lo = (uint32_t)at; c->hi = (uint32_t)(at >> 32);
    gaddr record = SIDE_RECORDS + (uint32_t)at;
    next_step(o);
    *B(o + 1) = 1; *B(o + 14) = 0; *B(o + 9) = 0; *H(o + 24) = 6; *B(o + O_FACING) = 0;
    *B(o + 12) = 1; *B(o + 13) = 3; *H(o + O_DRAW) = 0x12; *W(o + O_KIND) = 3;
    *H(o + 84) = (uint16_t)(*B(ENTRY_PICTURES + (uint32_t)(int32_t)S8(record + 1)) + 0x51);
}

/* (): the particle field's 66 entries: +6 from the eleven speeds in turn, +14 from the spins, both
   x 32. */
SFA_FUNC(088B5334, particles_start) {
    for (uint32_t k = 0; k < PARTICLE_COUNT; k++) {
        gaddr particle = PARTICLES + k * 16;
        *H(particle + 6) = (uint16_t)(S16(PARTICLE_SPEEDS + (k % 11) * 2) << 5);
        *H(particle + 14) = (uint16_t)(S16(PARTICLE_SPINS + k * 2) << 5);
    }
}

/* (object): +13 flips with +121; once y reaches its routine entry's y + 0x30 it stops there, the next
   substep, GAME + 11 = 1 and +13 = 0xB. */
SFA_FUNC(088BD268, drop_to_routine_y) {
    gaddr o = ARG(0);
    if (S8(o + 121) != 0) *B(o + 13) = (uint8_t)(*B(o + 13) ^ 1);
    ARG(0) = o; f_08821330(c);
    uint32_t y = (uint32_t)(S16(c->r[2] + O_Y + 2) + 0x30);
    if ((int16_t)y < S16(o + O_Y + 2)) return;
    *H(o + O_Y + 2) = (uint16_t)y;
    *B(o + O_SUBSTEP) = (uint8_t)(*B(o + O_SUBSTEP) + 1);
    *B(GAME + G_CHOSEN_11) = 1;
    *B(o + 13) = 0xB;
}

/* ---- more screen pieces: panels, set-ups and entries ---- */

#define STEPS_C6B8     0x08A2C6B8u   /* by +9 */
#define SCROLL_A       0x08B027C8u   /* two words */
#define SCROLL_C       0x08B02828u
#define START_ANIMS    0x08A3AE50u   /* by +73 */
#define SCREEN_14_ANIMS 0x08A38470u  /* +4 by the shown table's +14 */
#define SCREEN_14_DRAW 0x08A38208u
#define SCREEN_PAIRS   0x08A2C62Cu   /* (s8, s8) by +2 */
#define SCREEN_14_BY_2 0x08A2C63Cu   /* s8 by +2 */
#define SCREEN_WORD    0x0951CE52u   /* s16 */
#define PIECE_F0_DRAW  0x08A2FA88u
#define PIECE_F0_ANIM  0x08A2FB78u
#define STEPS_CA7C     0x08A3CA7Cu   /* by +92 */
#define OPTIONS_OFF    0x09525881u   /* s8 */

void f_088219B0(Cpu *c);   /* (object): animated */
void f_0888AC70(Cpu *c);   /* (panel): its step by +92 */

/* Four bytes each of the box colours. */
static void colours3(gaddr o, uint8_t a, uint8_t b, uint8_t d) {
    for (int k = 0; k < 4; k++) { *B(o + 36 + k) = a; *B(o + 42 + k) = b; *B(o + 48 + k) = d; }
}

/* (object): the first time three pieces (kind 7, types 9, 10 and 12), or nothing more this frame when
   one can't be made; then its step by +9. The steps may read the object from s0. */
SFA_FUNC(088AAC80, make_9_10_12_then_step) {
    gaddr o = ARG(0);
    if (*B(o + 92) == 0) {
        static const uint8_t TYPES[3] = { 9, 10, 12 };
        for (int i = 0; i < 3; i++) {
            ARG(0) = 7; ARG(1) = TYPES[i]; f_08823338(c);
            if (c->r[2] == 0) return;
        }
        *B(o + 92) = 1;
        ARG(0) = 1;
    }
    uint32_t s0 = c->r[16];
    c->r[16] = o;
    gaddr step = *W(STEPS_C6B8 + (uint32_t)*B(o + 9) * 4);
    ARG(0) = o; ARG(1) = step;
    rt_call_indirect(c, step);
    c->r[16] = s0;
}

/* (object): +75 counts down; at 0 +17 on and the first and third camera layers start scrolling, +64 =
   0, +70 = 0x100, +56 = 0x30. */
SFA_FUNC(088ABB18, count_75_start_scroll) {
    gaddr o = ARG(0);
    int8_t left = (int8_t)(S8(o + 75) - 1);
    *B(o + 75) = (uint8_t)left;
    if (left != 0) return;
    *B(o + 17) = (uint8_t)(*B(o + 17) + 1);
    *B(CAMERA_LAYER_0 + 122) = 4;
    *W(SCROLL_A) = 0; *W(SCROLL_A + 4) = 0xFF000000u;
    *B(CAMERA_LAYER_2 + 122) = 2;
    *W(SCROLL_C) = 0; *W(SCROLL_C + 4) = 0xFE000000u;
    *H(o + 64) = 0; *H(o + 70) = 0x100; *W(o + 56) = 0x30;
}

/* A panel's common set-up: its next step (+128), shown, blend `mode` / `blend`, its place (two
   words). */
static void panel_at(gaddr o, uint8_t mode, uint8_t blend, uint32_t x, uint32_t y) {
    *B(o + 128) = (uint8_t)(*B(o + 128) + 1);
    *B(o + 93) = 1; *B(o + 55) = mode; *B(o + 56) = blend;
    *B(o + 1) = 0; *B(o + 3) = 0;
    *W(o + 4) = x; *W(o + 8) = y;
}

/* (panel): a white panel 0x180 x 0xF0 over the screen. */
SFA_FUNC(088B5AA0, panel_white_full) {
    gaddr o = ARG(0);
    panel_at(o, 7, 0, 0, 0xFF0000);
    *B(o + 136) = 0xFF;
    colours3(o, 0xFF, 0xFF, 0xFF);
    *H(o + 12) = 0; *H(o + 24) = 0; *H(o + 14) = 0x180; *H(o + 26) = 0xF0;
    *H(o + 98) = 0;
}

/* (panel): +94 from GAME + 16's low byte; a black panel 0x180 x 0x40 at y `at`. */
static void panel_black(gaddr o, uint32_t at) {
    *H(o + 94) = (uint16_t)(S16(GAME + G_FRAME_16) & 0xFF);
    panel_at(o, 5, 1, 0, at);
    colours3(o, 0, 0, 0);
    *H(o + 12) = 0; *H(o + 24) = 0; *H(o + 14) = 0x180; *H(o + 26) = 0x40;
}
SFA_FUNC(088B2204, panel_black_108) { panel_black(ARG(0), 0x1080000); }
SFA_FUNC(088B2298, panel_black_38)  { panel_black(ARG(0), 0x380000); }

/* (panel): a strip at (x, y), w x 0x18, alpha `alpha`, coloured; then its step by +92. */
static void strip(gaddr o, uint8_t alpha, uint16_t x, uint16_t y, uint16_t w, uint8_t g) {
    *B(o + 55) = 7; *B(o + 56) = 0; *B(o + 2) = 0;
    *B(o + 136) = alpha;
    *H(o + 6) = x; *H(o + 10) = y;
    *H(o + 12) = 0; *H(o + 24) = 0; *H(o + 14) = w; *H(o + 26) = 0x18;
    colours3(o, 0, g, 0xFF);
}

/* (panel): a black strip 0x180 x 0x18 at y 0xE0 (number 0) or 0x20; then its step. */
SFA_FUNC(0888AB48, panel_black_strip) {
    gaddr o = ARG(0);
    strip(o, 0xA0, 0, *B(o + 92) == 0 ? 0xE0 : 0x20, 0x180, 0);
    ARG(1) = 0xFF; ARG(2) = 0x18;
    f_0888AC70(c);
}

/* (panel): a 0xB0 x 0x18 strip at (0x68, 0xB8); then its step. */
SFA_FUNC(0888ABDC, panel_strip_68_b8) {
    gaddr o = ARG(0);
    strip(o, 0xF0, 0x68, 0xB8, 0xB0, 8);
    *B(o + 131) = 0;
    ARG(1) = 8; ARG(2) = 0xFF;
    f_0888AC70(c);
}

/* (object): at its owner's place + (0xA0, 0x14); once GAME + 10 is positive the next substep with its
   start animation by +73; otherwise animated. */
SFA_FUNC(088BCA0C, beside_parent_start_on_10) {
    gaddr o = ARG(0), owner = *W(o + O_OWNER);
    *H(o + O_X + 2) = (uint16_t)(S16(owner + O_X + 2) + 0xA0);
    *H(o + O_Y + 2) = (uint16_t)(S16(owner + O_Y + 2) + 0x14);
    uint32_t substep = *B(o + O_SUBSTEP);
    if (substep == 0 && S16(GAME + G_10_SP) > 0) {
        *B(o + O_SUBSTEP) = 1;
        ARG(2) = START_ANIMS;
        set_animation(c, o, *W(START_ANIMS + (uint32_t)(int32_t)S8(o + O_COUNT_73) * 4));
        return;
    }
    ARG(1) = substep;
    f_088219B0(c);
}

/* (object): the next step, set up as picture 0x14 with its draw state and the animation for the shown
   table's +14. */
SFA_FUNC(088BCB9C, setup_by_screen_14) {
    gaddr o = ARG(0);
    *B(o + 12) = 1; *B(o + 13) = 0x14;
    next_step(o);
    *B(o + 9) = 3; *H(o + 24) = 7; *B(o + 14) = 0; *B(o + O_FACING) = 0;
    *W(o + 156) = SCREEN_14_DRAW;
    *H(o + O_DRAW) = 0x16; *W(o + O_164) = 1; *W(o + O_KIND) = 6;
    gaddr at = SCREEN_14_ANIMS + (uint32_t)(int32_t)S8(*W(SHOWN_TABLE_SP) + 14) * 4;
    ARG(2) = SCREEN_14_ANIMS;
    set_animation(c, o, *W(at + 4));
}

/* (object): GAME + 22's high byte its +2 and low byte from its pair, the screen word from the pair's
   other byte, +14 by +2. */
SFA_FUNC(088AA398, set_22_by_2) {
    gaddr o = ARG(0);
    int32_t n = S16(o + 2);
    *H(GAME + G_SCREEN_BITS) = 0;
    *H(GAME + G_SCREEN_BITS) = (uint16_t)(S16(GAME + G_SCREEN_BITS) & 0xFF);
    *H(GAME + G_SCREEN_BITS) = (uint16_t)(S16(GAME + G_SCREEN_BITS) | (n << 8));
    *B(o + 14) = (uint8_t)S8(SCREEN_14_BY_2 + (uint32_t)n);
    gaddr pair = SCREEN_PAIRS + (uint32_t)(int32_t)(int16_t)(n << 1);
    int32_t word = S8(pair);
    *H(GAME + G_SCREEN_BITS) = (uint16_t)(S16(GAME + G_SCREEN_BITS) & 0xFF00);
    *H(SCREEN_WORD) = (uint16_t)word;
    *H(GAME + G_SCREEN_BITS) = (uint16_t)(S16(GAME + G_SCREEN_BITS) | S8(pair + 1));
}

/* (object): +13 counts down: at 0 +9 on, +80 / +79 cleared and GAME + 22's low byte 0x20; meanwhile
   +14 counts down from 4, at 0 the next entry. */
SFA_FUNC(088AAD44, count_13_14_entries) {
    gaddr o = ARG(0);
    uint8_t left = (uint8_t)(*B(o + 13) - 1);
    *B(o + 13) = left;
    if (left == 0) {
        *B(o + 80) = 0;
        *B(o + 9) = (uint8_t)(*B(o + 9) + 1);
        *H(GAME + G_SCREEN_BITS) = (uint16_t)((S16(GAME + G_SCREEN_BITS) & 0xFF00) | 0x20);
        *B(o + 79) = 0;
        return;
    }
    int8_t wait = (int8_t)(S8(o + 14) - 1);
    *B(o + 14) = (uint8_t)wait;
    if (wait != 0) return;
    *B(o + 14) = 4;
    ARG(1) = 4;
    f_088AADD8(c);
}

/* (object): the next step; set up at (0, 0xF0), picture 0x20, with its draw state and animation. */
SFA_FUNC(088B1078, setup_0_f0_pic_20) {
    gaddr o = ARG(0);
    next_step(o);
    *W(o + O_KIND) = 6; *H(o + O_DRAW) = 0xC; *W(o + O_164) = 0;
    *W(o + 156) = PIECE_F0_DRAW;
    *H(o + 38) = 0; *B(o + 15) = 0; *B(o + 14) = 0; *B(o + O_FACING) = 0;
    *H(o + 82) = 0;
    *B(o + 12) = 0xFF; *B(o + 13) = 0x20;
    *H(o + 24) = 1; *H(o + 26) = 2;
    *H(o + O_X + 2) = 0; *H(o + O_Y + 2) = 0xF0;
    ARG(2) = 1; ARG(3) = 6;
    set_animation(c, o, *W(PIECE_F0_ANIM));
}

/* (object): +82 counts down to its move (substep 1): x by its speed, the speed by +104, until x passes
   +132 from the side +98 heads (then held there, substep 2). */
SFA_FUNC(088BC868, wait_then_fall_to_132) {
    gaddr o = ARG(0);
    uint32_t substep = *B(o + O_SUBSTEP);
    if (substep == 0) {
        int32_t left = (int16_t)(S16(o + 82) - 1);
        *H(o + 82) = (uint16_t)left;
        if (left < 0) { *B(o + O_SUBSTEP) = 1; substep = 1; }
    }
    if (substep != 1) return;
    uint32_t speed = *W(o + O_SPEED);
    *W(o + O_X) += speed;
    *W(o + O_SPEED) = speed + *W(o + 104);
    int32_t stop = S16(o + 132), x = S16(o + O_X + 2);
    if ((int16_t)((uint32_t)(stop - x) ^ (uint32_t)(int32_t)S16(o + 98)) < 0) {
        *B(o + O_SUBSTEP) = 2;
        *H(o + O_X + 2) = (uint16_t)stop;
    }
}

/* (object): the next substep; two kind-0x23 pieces (types 2 and 5) owned by it, the first with a piece
   (kind 11) beside it; then the drop. */
SFA_FUNC(088BD1D4, make_23_pair_then_drop) {
    gaddr o = ARG(0);
    *B(o + O_SUBSTEP) = (uint8_t)(*B(o + O_SUBSTEP) + 1);
    ARG(0) = 0x23; ARG(1) = 2; f_08822EAC(c);
    gaddr first = c->r[2];
    if (first != 0) {
        *W(first + O_OWNER) = o;
        ARG(0) = 0xB; ARG(1) = 0; f_08823338(c);
        gaddr beside = c->r[2];
        if (beside != 0) { *W(beside + 124) = first; *W(first + 92) = beside; }
        ARG(0) = 0x23; ARG(1) = 5; f_08822EAC(c);
        if (c->r[2] != 0) *W(c->r[2] + O_OWNER) = o;
    }
    ARG(0) = o; f_088BD268(c);
}

/* (object): its step by number (not 4 or 6); numbers 4 and 6 shown on screen 2 while the screen runs,
   never while the options are off. */
SFA_FUNC(088CF598, step_or_show_4_6) {
    gaddr o = ARG(0);
    uint32_t number = *B(o + 92);
    if (number == 4 || number == 6) {
        *B(o + 93) = 0;
        if (*H(GAME + 6) == 2) *B(o + 93) = *H(GAME + 4) != 0 ? 1 : 0;
        if (S8(OPTIONS_OFF) != 0) *B(o + 93) = 0;
        return;
    }
    gaddr step = *W(STEPS_CA7C + number * 4);
    ARG(1) = step; ARG(2) = STEPS_CA7C;
    rt_call_indirect(c, step);
}

/* ---- more pieces ---- */

#define PLACES_5880    0x08A13312u   /* (x, y) by 0x09525880 */
#define PICTURES_5880  0x08A132E8u   /* s16 by 0x09525880 */
#define CHOICE_5880    0x09525880u   /* s8 */
#define SHOWN_3C69     0x09523C69u   /* s8 */
#define PIECE_40_ANIM  0x08A2FFECu
#define KIND_0_ANIMS   0x08A299FCu   /* +8 by +10 */
#define SCREEN_PICS_17 0x08ACCB3Au   /* by character: + 0x34 */

void f_08881D9C(Cpu *c);   /* (object, kind, x, y): set up at a place */

/* (n): a value by n's low four bits; 0 for n = 0. */
SFA_FUNC(089E3364, value_by_low_4) {
    static const uint32_t VALUES[12] = { 0xFFFF0000u, 0xFFFFFF01u, 0xFFFFFF40u, 0xFFFFFF04u, 0xFFFFFF0Bu,
                                         0xFFFFFF40u, 0xFFFFFF41u, 0xFFFFFF05u, 0xFFFFFF00u, 0xFFFF0000u,
                                         0xFFFF0000u, 0xFFFF0000u };
    uint32_t n = ARG(0), low = n & 0xF;
    ARG(0) = low;
    if (n == 0) { RETURN(0); return; }
    if (low >= 12) { RETURN(0xFFFF0000u); return; }
    ARG(0) = low << 2;
    RETURN(VALUES[low]);
}

/* (object): the next step, at its owner's place, (0x1B, 0x50) on the plain screen, (-0xA0, 0xB0)
   otherwise; picture 0 of the owner's set, draw setting 0x17. */
SFA_FUNC(088BC6A4, setup_by_screen_kind) {
    gaddr o = ARG(0), owner = *W(o + O_OWNER);
    next_step(o);
    *B(o + 9) = 1; *B(o + 12) = 0; *B(o + 14) = *B(owner + 14); *B(o + 13) = 0; *H(o + 24) = 7;
    int plain = plain_screen();
    *H(o + O_X + 2) = (uint16_t)(S16(owner + O_X + 2) + (plain ? 0x1B : -0xA0));
    *H(o + O_Y + 2) = (uint16_t)(S16(owner + O_Y + 2) + (plain ? 0x50 : 0xB0));
    *H(o + O_DRAW) = 0x17; *H(o + 84) = 0; *W(o + O_KIND) = 3;
}

/* (object): its picture and place by the choice, unless +76: then 0x200 across, or picture 8 at
   (0xC0, 0x80) while 0x09523C69 is set. */
SFA_FUNC(08846BBC, place_by_5880) {
    gaddr o = ARG(0);
    if (S8(o + 76) == 0) {
        uint32_t i = (uint32_t)(int32_t)S8(CHOICE_5880);
        *H(o + 84) = (uint16_t)S16(PICTURES_5880 + i * 2);
        *H(o + O_X + 2) = (uint16_t)S16(PLACES_5880 + i * 4);
        *H(o + O_Y + 2) = (uint16_t)S16(PLACES_5880 + i * 4 + 2);
    } else if (S8(SHOWN_3C69) == 0) *H(o + O_X + 2) = 0x200;
    else { *H(o + 84) = 8; *H(o + O_X + 2) = 0xC0; *H(o + O_Y + 2) = 0x80; }
}

/* (object): +32 from GAME + 16's low byte; the next step, set up at (0xC0, 0x40) with its animation. */
SFA_FUNC(088B14D8, setup_c0_40_by_16) {
    gaddr o = ARG(0);
    *H(o + O_32) = frame_16();
    next_step(o);
    *W(o + O_KIND) = 7; *H(o + O_DRAW) = 0x13; *W(o + O_164) = 1;
    *H(o + 38) = 0; *B(o + 15) = 0; *B(o + O_FACING) = 0; *W(o + O_ACCEL) = 0;
    *B(o + 9) = 1; *B(o + 14) = 3; *H(o + 24) = 3; *H(o + 26) = 3; *B(o + 12) = 0; *B(o + 13) = 0;
    *H(o + O_X + 2) = 0xC0; *H(o + O_Y + 2) = 0x40;
    ARG(2) = 0x40;
    set_animation(c, o, *W(PIECE_40_ANIM));
}

/* (object): the next step once GAME + 22 has its type's bit; otherwise it follows the trail and, at
   GAME + 20 = 4, sets its bit in GAME + 10's high byte. */
SFA_FUNC(088B4230, follow_until_22_bit) {
    gaddr o = ARG(0);
    if ((S16(GAME + G_SCREEN_BITS) & 0xFF) & (1u << (*B(o + O_TYPE) & 31))) { next_step(o); return; }
    ARG(0) = o; f_088B4498(c);
    if (S16(GAME + 20) != 4) return;
    uint32_t now = *H(GAME + G_10_SP), bit = (1u << (*B(o + O_TYPE) & 31)) << 8;
    if ((now & 0xFF00 & bit) == 0) *H(GAME + G_10_SP) = (uint16_t)(now | bit);
}

/* (object): moves until x reaches +104 from the side its speed heads; then held there, the next
   substep and GAME + 10 gets its number's bit. */
SFA_FUNC(088B4DD4, move_to_104) {
    gaddr o = ARG(0);
    f_088B4F70(c);
    int32_t d = (int16_t)(S16(o + O_X + 2) - S16(o + 104));
    if (d != 0 && (int16_t)((uint32_t)d ^ (uint32_t)(int32_t)S16(o + O_SPEED)) < 0) return;
    *B(o + O_SUBSTEP) = (uint8_t)(*B(o + O_SUBSTEP) + 1);
    *H(o + O_X + 2) = (uint16_t)S16(o + 104);
    *H(GAME + G_10_SP) = (uint16_t)(*H(GAME + G_10_SP) | (1u << ((uint32_t)(int32_t)(int16_t)S8(o + O_NUMBER) & 31)));
}

/* (object): the next step; set up as kind 0 at (0xC0, y) with a wait of 32 and a piece (kind 1, type
   +10 + 2) at its place, and its animation by +10. */
SFA_FUNC(088814A0, setup_with_list_3) {
    gaddr o = ARG(0);
    int32_t y = S16(o + O_Y + 2);
    next_step(o);
    ARG(0) = o; ARG(1) = 0; ARG(2) = 0xC0; ARG(3) = (uint32_t)y; f_08881D9C(c);
    *H(o + 82) = 0x20;
    *W(o + O_OWNER) = 0;
    ARG(0) = 1; ARG(1) = (uint32_t)(*B(o + 10) + 2) & 0xFF; f_08823338(c);
    gaddr piece = c->r[2];
    if (piece != 0) {
        *W(piece + 4) = *W(o + O_X);
        *W(piece + 108) = 0;
        *W(piece + 8) = *W(o + O_Y);
        *W(o + O_OWNER) = piece;
    }
    set_animation(c, o, *W(KIND_0_ANIMS + (uint32_t)*B(o + 10) * 4 + 8));
}

/* (object): shown, the next step, picture 0x17 beside its owner (+0x70, -10), with the shown table's
   character for the owner's +10. */
SFA_FUNC(088BD99C, setup_beside_parent_17) {
    gaddr o = ARG(0), owner = *W(o + O_OWNER);
    next_step(o);
    *B(o + 1) = 1; *B(o + 14) = *B(owner + 14); *B(o + O_FACING) = 0; *H(o + 24) = *H(owner + 24);
    *B(o + 12) = 1; *B(o + 13) = 0x17;
    *H(o + O_X + 2) = (uint16_t)(S16(owner + O_X + 2) + 0x70);
    *H(o + O_Y + 2) = (uint16_t)(S16(owner + O_Y + 2) - 10);
    *H(o + O_DRAW) = 0x16; *W(o + O_164) = 1;
    int32_t character = S8(*W(SHOWN_TABLE_SP) + (uint32_t)*B(owner + 10) * 20 + 8);
    *H(o + 84) = (uint16_t)(*B(SCREEN_PICS_17 + (uint32_t)character) + 0x34);
    *W(o + O_KIND) = 3;
}

/* (object): the next step; a panel (kind 13, type +11) at its place and size (+112, +114); with +11 it
   points back, without it a second (type 4) covers the screen's bottom and step 2. */
SFA_FUNC(089D9C04, make_13_panel) {
    gaddr o = ARG(0);
    next_step(o);
    ARG(0) = 0xD; ARG(1) = *B(o + 11); f_08823338(c);
    gaddr panel = c->r[2];
    *H(panel + 6) = (uint16_t)S16(o + O_X + 2);
    *H(panel + 10) = (uint16_t)S16(o + O_Y + 2);
    *H(panel + 14) = (uint16_t)S16(o + 112);
    *H(panel + 26) = (uint16_t)S16(o + 114);
    if (*B(o + 11) != 0) { *W(panel + 124) = o; return; }
    ARG(0) = 0xD; ARG(1) = 4; f_08823338(c);
    gaddr bottom = c->r[2];
    *H(bottom + 6) = 0; *H(bottom + 10) = 0xF0; *H(bottom + 12) = 0; *H(bottom + 24) = 0;
    *H(bottom + 14) = 0x180; *H(bottom + 26) = 1;
    *B(o + O_STEP) = 2;
}

/* (object): x by its speed (x 256), the next step past 0x1C8; with +75 set the next animation by
   number (six back with +75's bit 7). Animated. */
SFA_FUNC(088B0D08, move_and_next_anim) {
    gaddr o = ARG(0);
    *W(o + O_X) += *W(o + O_SPEED) << 8;
    if ((int16_t)(S16(o + O_X + 2) + 0x48) >= 529) next_step(o);
    int32_t ended = S8(o + 75);
    if (ended != 0) {
        if (ended & 0x80) *B(o + O_NUMBER) = (uint8_t)(S8(o + O_NUMBER) - 6);
        *B(o + O_NUMBER) = (uint8_t)(S8(o + O_NUMBER) + 1);
        set_animation(c, o, *W(NUMBER_ANIMS + (uint32_t)(int32_t)S8(o + O_NUMBER) * 4));
    }
    ARG(0) = o; f_088219B0(c);
}

/* ---- colours from the palette, entries restarted, a drop and three kinds made ---- */

#define PALETTES_SP    0x092DF980u   /* 15-bit colours, 16 a palette */
#define ENTRY_27E0     0x08B027E0u
#define ENTRIES_C628   0x08A2C628u   /* u16 by GAME + 22's low byte */
#define STEPS_C618     0x08A2C618u   /* by +9 */
#define PAIRS_770C     0x08A3770Cu   /* (a, b) words by type x 4 + the choice x 2 */
#define ANIMS_72A4     0x08A372A4u
#define CHOICE_2E08    0x08B02E08u   /* s8 */

/* (object): its colours from its palette's colour +140; while +108 moves it, +8 by +108 until it
   passes 0xF00000, then back to +116. */
SFA_FUNC(08887D54, colour_from_palette) {
    gaddr o = ARG(0);
    uint32_t colour = *H(PALETTES_SP + ((uint32_t)*B(o + 2) * 16 + *B(o + 140)) * 2);
    colours3(o, (uint8_t)((colour & 0x7C00) >> 7), (uint8_t)((colour & 0x3E0) >> 2), (uint8_t)((colour & 0x1F) << 3));
    uint32_t speed = *W(o + 108);
    if (speed == 0) return;
    uint32_t at = *W(o + 8) + speed;
    *W(o + 8) = at;
    if ((int32_t)(at - 0x200000u) <= 0xD00000) { *W(o + 108) = 0; *W(o + 8) = *W(o + 116); }
}

/* (object): +13 counts down; at 0 +9 on, GAME + 10's low byte 2, and the 0x08B027E0 entry restarted for
   GAME + 22 (+4 = 0x300); +76 cleared, +77 the screen word's high byte. */
SFA_FUNC(088AA2BC, count_13_restart_27e0) {
    gaddr o = ARG(0);
    uint8_t left = (uint8_t)(*B(o + 13) - 1);
    *B(o + 13) = left;
    if (left != 0) return;
    *B(o + 9) = (uint8_t)(*B(o + 9) + 1);
    *H(GAME + G_10_SP) = (uint16_t)((*H(GAME + G_10_SP) & 0xFF00) | 2);
    *H(ENTRY_27E0 + 18) = 0; *H(ENTRY_27E0 + 16) = 0; *W(ENTRY_27E0 + 4) = 0; *W(ENTRY_27E0) = 0;
    *W(ENTRY_27E0) = *H(ENTRIES_C628 + ((uint32_t)(int32_t)S16(GAME + G_SCREEN_BITS) & 0xFF) * 2);
    *W(ENTRY_27E0 + 4) = 0x300;
    *B(o + 76) = 0;
    *B(o + 77) = (uint8_t)((*H(SCREEN_WORD) & 0xFF00) >> 8);
}

/* (object): once it is 0xD8 below its routine entry, substep 2 and a kind-0x23 piece (type 11) with
   +10 counting down (its type 10 until the last); with +121 substep 1 instead, GAME + 10 = 0xFF78 and a
   wait of 48. */
SFA_FUNC(088BCFC0, drop_make_23) {
    gaddr o = ARG(0);
    f_08821330(c);
    int32_t bottom = (int32_t)(((uint32_t)S16(c->r[2] + O_Y + 2) + 0xD8) & 0xFFFF);
    if (bottom < (int32_t)((uint32_t)S16(o + O_Y + 2) & 0xFFFF)) return;
    *B(o + O_SUBSTEP) = 2;
    ARG(0) = 0x23; ARG(1) = 0xB; f_08822EAC(c);
    gaddr made = c->r[2];
    if (made == 0) return;
    uint8_t left = (uint8_t)(*B(o + 10) - 1);
    *B(o + 10) = left;
    if (left != 0) *B(made + O_TYPE) = 10;
    *B(made + 10) = *B(o + 10);
    if (S8(o + 121) == 0) return;
    *B(o + O_SUBSTEP) = 1;
    *H(GAME + G_10_SP) = 0xFF78;
    *H(o + 82) = 0x30;
}

/* (object): the animation for its type and the choice, from the pairs; +26 = 1 when the pair's first
   is set, else 3. */
SFA_FUNC(088B544C, anim_by_3_and_2e08) {
    gaddr o = ARG(0);
    int32_t i = (int16_t)((int16_t)((int32_t)(int16_t)*B(o + O_TYPE) << 2) + S8(CHOICE_2E08) * 2);
    gaddr pair = PAIRS_770C + (uint32_t)i * 4;
    int32_t a = (int16_t)*W(pair), b = (int16_t)*W(pair + 4);
    *H(o + 26) = a != 0 ? 1 : 3;
    ARG(2) = a != 0 ? 1 : 3; ARG(3) = ANIMS_72A4;
    set_animation(c, o, *W(ANIMS_72A4 + (uint32_t)b * 4));
}

/* (object): while GAME + 16's high byte is clear, the first time four pieces (kind 7, types 2, 3, 8
   and 11), or nothing more this frame when one can't be made; then its step by +9. The steps may read
   the object from s0. */
SFA_FUNC(088AA184, make_2_3_8_11_then_step) {
    gaddr o = ARG(0);
    if ((S16(GAME + G_FRAME_16) & 0xFF00) == 0 && *B(o + 92) == 0) {
        static const uint8_t TYPES[4] = { 2, 3, 8, 11 };
        for (int i = 0; i < 4; i++) {
            ARG(0) = 7; ARG(1) = TYPES[i]; f_08823338(c);
            if (c->r[2] == 0) return;
        }
        *B(o + 92) = 1;
    }
    uint32_t s0 = c->r[16];
    c->r[16] = o;
    gaddr step = *W(STEPS_C618 + (uint32_t)*B(o + 9) * 4);
    ARG(0) = o; ARG(1) = step;
    rt_call_indirect(c, step);
    c->r[16] = s0;
}

/* ---- particles, panels and pieces placed by tables ---- */

#define PAIRS_F314     0x08A2F314u   /* (a, b) words by type x 4 + the choice x 2 */
#define ANIMS_F168     0x08A2F168u
#define ANIMS_F210     0x08A2F210u
#define CHOICE_2848    0x08B02848u   /* u8 */
#define PLACES_FBE0    0x08A2FBE0u   /* (y, +104) s16 by number */
#define PIECE_F0_ANIM_B 0x08A2FB7Cu
#define PANEL_XS_52B8  0x08A352B8u   /* a word by GAME + 22's high byte */
#define MOTIONS_73C0   0x08A373C0u   /* four words by type x 16 + +38 */
#define PANELS_F440    0x08A3F440u   /* 16 bytes by number */
#define PANEL_PLACES_F4A0 0x08A3F4A0u
#define PULSE_YS       0x08A26B6Au   /* s16 by GAME + 10 */

void f_08846BBC(Cpu *c);   /* place_by_5880 */
void f_089CF0A4(Cpu *c);   /* stop_at_114 */
void f_088B53F4(Cpu *c);   /* (object): placed from 0x08A376C2 */
void f_088EAC84(Cpu *c);   /* (panel, description, 7): set up from it */

/* (object): shown, the next step, set up as picture 0x11 and placed by the choice. */
SFA_FUNC(08846B58, setup_11_place_by_5880) {
    gaddr o = ARG(0);
    next_step(o);
    *B(o + 1) = 1; *B(o + 14) = 0; *B(o + 9) = 0; *B(o + 12) = 1; *B(o + 13) = 0x11; *B(o + O_FACING) = 0;
    *H(o + 24) = 7; *H(o + O_DRAW) = 0x1C; *W(o + O_KIND) = 3; *W(o + O_164) = 0;
    ARG(1) = 3; ARG(2) = 0x1C;
    f_08846BBC(c);
}

/* (object): y by its speed until it stops at +114; then the next substep, its speed from +96 and +88
   the negative. Its frame steps on. */
SFA_FUNC(089D32D4, fall_to_114_then_bounce) {
    gaddr o = ARG(0);
    uint32_t speed = *W(o + O_ACCEL);
    *W(o + O_Y) += speed;
    ARG(1) = *W(o + O_Y); ARG(2) = speed;
    f_089CF0A4(c);
    if (S8(o + O_NUMBER) == 0) {
        *B(o + O_SUBSTEP) = (uint8_t)(*B(o + O_SUBSTEP) + 1);
        uint32_t bounce = *W(o + O_SPEED);
        *W(o + O_ACCEL) = bounce;
        *W(o + O_OWNER) = 0u - bounce;
    }
    ARG(0) = o; f_08821AA8(c);
}

/* (particle): cleared, the next step, set up as kind `kind` (+15 cleared with `clear_15`), GAME + 22's
   bit 0 set (`set_22`), placed and animated (its waits cleared after, `clear_after`). */
static void particle_start(Cpu *c, uint8_t kind, int clear_15, int set_22, int clear_after) {
    gaddr o = ARG(0);
    f_088B54FC(c);
    next_step(o);
    *W(o + O_KIND) = 0; *H(o + O_DRAW) = 0xA; *B(o + 9) = kind; *H(o + 38) = 0;
    if (clear_15) *B(o + 15) = 0;
    *B(o + 14) = 0; *B(o + 13) = 0; *B(o + 12) = 0; *B(o + O_FACING) = 0;
    *H(o + 24) = 7;
    if (set_22 && ((S16(GAME + G_SCREEN_BITS) & 0xFF) & 1) == 0) *H(GAME + G_SCREEN_BITS) = (uint16_t)(S16(GAME + G_SCREEN_BITS) | 1);
    ARG(0) = o; f_088B53F4(c);
    ARG(0) = o; f_088B544C(c);
    if (clear_after) { *H(o + 82) = 0; *H(o + 34) = 0; *H(o + O_32) = 0; }
}
SFA_FUNC(088B4618, particle_start_a) { particle_start(c, 3, 1, 0, 0); }
SFA_FUNC(088B47B8, particle_start_b) { particle_start(c, 3, 1, 0, 1); }
SFA_FUNC(088B3E84, particle_start_c) { particle_start(c, 1, 0, 1, 0); }

/* (object): the animation for its type and the choice from the pairs (the second table, with +26 = 1,
   when the pair's first is set). */
SFA_FUNC(088B0AA8, anim_by_3_and_2848) {
    gaddr o = ARG(0);
    int32_t i = (int16_t)((int16_t)((int32_t)(int16_t)*B(o + O_TYPE) << 2) + *B(CHOICE_2848) * 2);
    gaddr pair = PAIRS_F314 + (uint32_t)i * 4;
    int32_t a = (int16_t)*W(pair), b = (int16_t)*W(pair + 4);
    gaddr anims = a != 0 ? ANIMS_F210 : ANIMS_F168;
    *H(o + 26) = a != 0 ? 1 : 3;
    ARG(2) = anims;
    set_animation(c, o, *W((uint32_t)b * 4 + anims));
}

/* (object): the next step; set up at x 0xF0 with y and +104 by number, and its animation. */
SFA_FUNC(088B0DE4, setup_f0_by_78) {
    gaddr o = ARG(0);
    next_step(o);
    *W(o + O_KIND) = 0xE; *H(o + O_DRAW) = 0x1B; *W(o + O_164) = 0;
    *W(o + 156) = PIECE_F0_DRAW;
    *B(o + 12) = 1; *W(o + O_SPEED) = 0; *B(o + 13) = 0; *H(o + 38) = 0;
    *B(o + 15) = 0; *B(o + 14) = 0; *B(o + O_FACING) = 0; *B(o + 9) = 0;
    *H(o + 24) = 3; *H(o + 26) = 1;
    *H(o + O_X + 2) = 0xF0;
    gaddr place = PLACES_FBE0 + (uint32_t)(int32_t)S8(o + O_NUMBER) * 4;
    *H(o + O_Y + 2) = (uint16_t)S16(place);
    *W(o + 104) = (uint32_t)(int32_t)S16(place + 2);
    ARG(2) = 0x08A30000u;
    set_animation(c, o, *W(PIECE_F0_ANIM_B));
}

/* (panel): +94 from GAME + 16's low byte; a 0x80 x 0xF0 panel (0x50, 0x50, 0x60) with x by GAME + 22's
   high byte. */
SFA_FUNC(088B2544, panel_80_by_22) {
    gaddr o = ARG(0);
    *H(o + 94) = (uint16_t)(S16(GAME + G_FRAME_16) & 0xFF);
    *B(o + 128) = (uint8_t)(*B(o + 128) + 1);
    *H(o + 98) = 0;
    *B(o + 55) = 7; *B(o + 56) = 1; *B(o + 1) = 1; *B(o + 3) = 0;
    *W(o + 4) = *W(PANEL_XS_52B8 + ((uint32_t)(S16(GAME + G_SCREEN_BITS) & 0xFF00) >> 8) * 4);
    *W(o + 8) = 0xF00000;
    colours3(o, 0x50, 0x50, 0x60);
    *H(o + 12) = 0; *H(o + 24) = 0; *H(o + 14) = 0x80; *H(o + 26) = 0xF0;
}

/* (particle): +73 counts down; at 0 the next substep and its motion by type and +38 (its axes moving
   while their accelerations are set). */
SFA_FUNC(088B4174, particle_motion) {
    gaddr o = ARG(0);
    int8_t left = (int8_t)(S8(o + O_COUNT_73) - 1);
    *B(o + O_COUNT_73) = (uint8_t)left;
    if (left != 0) return;
    gaddr speed = o + O_SPEED;
    *B(o + O_SUBSTEP) = (uint8_t)(*B(o + O_SUBSTEP) + 1);
    *H(speed) = 0; *H(speed + 2) = 0;
    gaddr motion = MOTIONS_73C0 + ((uint32_t)*B(o + O_TYPE) * 16 + (uint32_t)(int32_t)S16(o + 38)) * 4;
    *H(o + 0x5C) = (uint16_t)*W(motion); *H(o + 0x5E) = (uint16_t)*W(motion + 4);
    *H(speed + 4) = (uint16_t)*W(motion + 8); *H(speed + 6) = (uint16_t)*W(motion + 12);
    *B(o + O_MOVES) = S16(speed + 4) != 0 ? 0xFF : 0;
    *B(o + O_MOVES + 1) = S16(speed + 6) != 0 ? 0xFF : 0;
}

/* (panel): set up from its number's description, placed by number, grey. */
SFA_FUNC(088EAD20, panel_by_92) {
    gaddr o = ARG(0);
    *B(o + 54) = 0x12; *B(o + 88) = 1; *B(o + 55) = 7;
    ARG(0) = o; ARG(1) = PANELS_F440 + (uint32_t)*B(o + 92) * 16; ARG(2) = 7; f_088EAC84(c);
    gaddr place = PANEL_PLACES_F4A0 + (uint32_t)*B(o + 92) * 4;
    *H(o + 6) = *H(place); *H(o + 10) = *H(place + 2);
    *B(o + 56) = 2; *B(o + 136) = 0xC0;
    colours3(o, 0x80, 0x80, 0x80);
}

/* (object): y by GAME + 10; its green pulses between 8 and 0x80 by 4, the direction in +131. */
SFA_FUNC(0888AE14, pulse_green) {
    gaddr o = ARG(0);
    *H(o + 10) = (uint16_t)S16(PULSE_YS + (uint32_t)*H(GAME + G_10_SP) * 2);
    uint32_t down = *B(o + 131), green = *B(o + 42);
    if (down != 0) {
        green -= 4;
        if ((int32_t)green >= 8) *B(o + 42) = (uint8_t)green;
        else { *B(o + 131) = (uint8_t)(down ^ 1); *B(o + 42) = 8; }
    } else {
        green += 4;
        if ((int32_t)green < 129) *B(o + 42) = (uint8_t)green;
        else { *B(o + 131) = (uint8_t)(down ^ 1); *B(o + 42) = 0x80; }
    }
    uint8_t g = *B(o + 42);
    *B(o + 45) = g; *B(o + 44) = g; *B(o + 43) = g;
}

/* ---- pieces started, set up and counted ---- */

#define PARTICLE_STARTS 0x08A37554u  /* 16 bytes by number */
#define PLACES_FBFC    0x08A2FBFCu   /* (x, y, +104) u16 by +10 */
#define RECORD_ANIMS   0x08A3ADA8u   /* by +73 */
#define KIND_COUNTS    0x08B0274Cu   /* +18 / +22 / +23 the three kinds' counts */
#define STEPS_6234     0x08AB6234u   /* by type */

void f_088B0A50(Cpu *c);   /* (piece): placed from 0x08A2F2CC */
void f_088B4EBC(Cpu *c);   /* (object): its picture by +108 */

/* (piece): the next step, set up (kind its number, or 3), placed and given its picture (its waits
   cleared after, `clear_after`). */
static void piece_start(Cpu *c, int kind_by_number, int clear_15, int clear_after) {
    gaddr o = ARG(0);
    next_step(o);
    *W(o + O_KIND) = 0; *H(o + O_DRAW) = 0xC; *W(o + O_164) = 0;
    *B(o + 9) = kind_by_number ? (uint8_t)S8(o + O_NUMBER) : 3;
    *H(o + 38) = 0;
    if (clear_15) *B(o + 15) = 0;
    *B(o + 14) = 0; *B(o + 13) = 0; *B(o + 12) = 0; *B(o + O_FACING) = 0;
    *H(o + 24) = 5;
    ARG(0) = o; f_088B0A50(c);
    ARG(0) = o; f_088B0AA8(c);
    if (clear_after) { *H(o + 82) = 0; *H(o + 34) = 0; *H(o + O_32) = 0; }
}
SFA_FUNC(088B03C0, piece_start_by_78) { piece_start(c, 1, 0, 0); }
SFA_FUNC(088B0590, piece_start_3)     { piece_start(c, 0, 1, 0); }
SFA_FUNC(088B0840, piece_start_3_b)   { piece_start(c, 0, 1, 1); }

/* (object, value): types 0x17, 0x23 and 0x2F always run their step with (object, value); the others
   only while the value's +2 is under +119, else step 2. */
SFA_FUNC(089CD714, step_by_kind_or_119) {
    gaddr o = ARG(0), value = ARG(1);
    uint32_t type = *B(o + O_TYPE);
    int32_t limit = (int16_t)*B(o + 119);
    if (type == 0x17 || type == 0x23 || type == 0x2F || S16(value + 2) < limit) {
        gaddr step = *W(STEPS_6234 + type * 4);
        ARG(0) = o; ARG(1) = value; ARG(2) = step; ARG(3) = value;
        rt_call_indirect(c, step);
        return;
    }
    *B(o + O_STEP) = 2;
    ARG(0) = 2; ARG(3) = value;
}

/* (particle): the next step; its start by number (place +32 / +34, speeds and accelerations, +104,
   wait), x 0 and +108's top from +34; its picture by +108. */
SFA_FUNC(088B4C74, particle_start_by_78) {
    gaddr o = ARG(0), speed = o + O_SPEED;
    next_step(o);
    *B(o + O_SUBSTEP) = 0;
    *H(o + O_X) = 0;
    *W(o + 108) &= 0xFFFF0000u;
    gaddr start = PARTICLE_STARTS + (uint32_t)(int32_t)(int16_t)(S8(o + O_NUMBER) << 3) * 2;
    *H(o + O_32) = (uint16_t)S16(start); *H(o + 34) = (uint16_t)S16(start + 2);
    *H(speed) = (uint16_t)S16(start + 4); *H(speed + 4) = (uint16_t)S16(start + 6);
    *H(speed + 2) = (uint16_t)S16(start + 8); *H(speed + 6) = (uint16_t)S16(start + 10);
    *H(speed + 8) = (uint16_t)S16(start + 12);
    uint32_t low = *W(o + 108) & 0xFFFF;
    *H(o + 82) = (uint16_t)S16(start + 14);
    *H(o + O_X + 2) = (uint16_t)S16(o + O_32);
    *W(o + 108) = low;
    *W(o + 108) = low | ((uint32_t)(int32_t)S16(o + 34) << 16);
    f_088B4EBC(c);
}

/* (object): the next step; set up by +10 (place and +104) with its animation. */
SFA_FUNC(088B0F28, setup_by_10) {
    gaddr o = ARG(0);
    next_step(o);
    *W(o + O_KIND) = 0xE; *H(o + O_DRAW) = 0x1B; *W(o + O_164) = 0;
    *W(o + 156) = PIECE_F0_DRAW;
    *B(o + 12) = 1; *W(o + O_SPEED) = 0; *B(o + 13) = 0; *H(o + 38) = 0; *B(o + 15) = 0;
    uint32_t n = *B(o + 10);
    *B(o + 14) = 0; *B(o + O_FACING) = 0; *B(o + 9) = 0;
    *H(o + 24) = 3; *H(o + 26) = 1;
    gaddr place = PLACES_FBFC + n * 6;
    *H(o + O_X + 2) = *H(place); *H(o + O_Y + 2) = *H(place + 2);
    *W(o + 104) = *H(place + 4);
    ARG(2) = n * 4;
    set_animation(c, o, *W(PIECE_F0_ANIM + n * 4 + 8));
}

/* (object): the next step; a copy of its owner 0xA0 right and 0x14 down, picture 0xD; +73 / +78 the
   shown table's +8 / +9, +10 = (+14 mod 3) - 1, and the animation by +73. */
SFA_FUNC(088BC944, copy_parent_by_record) {
    gaddr o = ARG(0), owner = *W(o + O_OWNER);
    next_step(o);
    *B(o + 9) = 0; *H(o + 24) = *H(owner + 24); *B(o + 14) = *B(owner + 14);
    *B(o + O_FACING) = *B(owner + O_FACING);
    *B(o + 12) = 0xFF; *B(o + 13) = 0xD;
    *H(o + O_X + 2) = (uint16_t)(S16(owner + O_X + 2) + 0xA0);
    *H(o + O_Y + 2) = (uint16_t)(S16(owner + O_Y + 2) + 0x14);
    *H(o + O_DRAW) = 0x17; *W(o + O_KIND) = 0;
    *B(o + O_COUNT_73) = (uint8_t)S8(*W(SHOWN_TABLE_SP) + 8);
    *B(o + O_NUMBER) = (uint8_t)S8(*W(SHOWN_TABLE_SP) + 9);
    DIV(c, (uint32_t)(int32_t)S8(*W(SHOWN_TABLE_SP) + 14), 3);
    *B(o + 10) = (uint8_t)(c->hi - 1);
    ARG(2) = c->hi - 1; ARG(3) = 3;
    set_animation(c, o, *W(RECORD_ANIMS + (uint32_t)(int32_t)S8(o + O_COUNT_73) * 4));
}

/* (object, -, kind): x by +10 (x 256), +10 by +14; then its kind's count up by one: 1 once it reaches
   9, 15 and 14 for kinds 0, 1 and 2 (0 for other kinds). */
SFA_FUNC(088ABD4C, move_and_count_kind) {
    gaddr o = ARG(0);
    uint32_t kind = ARG(2) & 0xFF;
    int32_t speed = S16(o + 10);
    *W(o + 4) += (uint32_t)speed << 8;
    *H(o + 10) = (uint16_t)(speed + S16(o + 14));
    static const struct { uint8_t at, need; } COUNTS[3] = { { 18, 9 }, { 22, 15 }, { 23, 14 } };
    if (kind > 2) { RETURN(0); return; }
    uint8_t n = (uint8_t)(*B(KIND_COUNTS + COUNTS[kind].at) + 1);
    *B(KIND_COUNTS + COUNTS[kind].at) = n;
    RETURN((int32_t)n >= (int32_t)COUNTS[kind].need);
}

/* ---- the ending's pieces started, a particle's wait, pictures by type, options placed ---- */

#define START_STEPS_6158 0x08AB6158u /* by type */
#define PARTICLE_WAITS 0x08A37548u   /* s8 by number */
#define PARTICLES_TABLE_B 0x08A36F60u
#define OPTION_XS      0x08A3CAC0u   /* u16 by the owner's +7 */
#define OPTION_YS      0x08A3CAC4u   /* u16 by the owner's +8 */

void f_089CEF38(Cpu *c);   /* (object, 0): its speeds x 256 */
void f_089CD714(Cpu *c);   /* step_by_kind_or_119 */

/* (object, value): once the value's +2 reaches +118, the next step, its speeds scaled, its start step
   by type and the step by type. The steps may read the value and object from s0 / s1. */
SFA_FUNC(089CD29C, start_at_118) {
    gaddr o = ARG(0), value = ARG(1);
    if (S16(value + 2) < (int32_t)*B(o + 118)) return;
    uint32_t s[2] = { c->r[16], c->r[17] };
    c->r[16] = value; c->r[17] = o;
    next_step(o);
    *B(o + 14) = 0; *H(o + 38) = 0;
    ARG(0) = o; ARG(1) = 0; f_089CEF38(c);
    gaddr step = *W(START_STEPS_6158 + (uint32_t)*B(o + O_TYPE) * 4);
    ARG(0) = o; ARG(1) = step;
    rt_call_indirect(c, step);
    ARG(0) = o; ARG(1) = value; f_089CD714(c);
    c->r[16] = s[0]; c->r[17] = s[1];
}

/* (particle): cleared, the next substep, set up (the particles' table the second one), its wait by
   number; started at once when there is none. */
SFA_FUNC(088B4B84, particle_wait_by_78) {
    gaddr o = ARG(0);
    f_088B54FC(c);
    *B(o + O_SUBSTEP) = (uint8_t)(*B(o + O_SUBSTEP) + 1);
    *W(o + O_KIND) = 1; *H(o + O_DRAW) = 0xA;
    *W(SELECT_TABLE) = PARTICLES_TABLE_B;
    *B(o + 9) = 1;
    *B(o + 15) = 0; *B(o + 14) = 0; *B(o + 13) = 0; *B(o + 12) = 0; *B(o + O_FACING) = 0;
    *H(o + 24) = 7; *H(o + 26) = 3; *H(o + 34) = 0;
    *B(o + O_COUNT_79) = 0;
    *B(o + O_COUNT_73) = (uint8_t)S8(PARTICLE_WAITS + (uint32_t)(int32_t)S8(o + O_NUMBER));
    if (S8(o + O_COUNT_73) == 0) { ARG(0) = o; f_088B4C74(c); }
}

/* (object): the next step, set up as one of four pictures by type (0 - 1 and 4, 2, 3). */
SFA_FUNC(08847CF8, setup_picture_by_kind) {
    gaddr o = ARG(0);
    next_step(o);
    *B(o + 9) = 0; *H(o + 24) = 7; *B(o + 14) = 0; *B(o + O_FACING) = 0; *B(o + 12) = 1;
    uint32_t type = *B(o + O_TYPE);
    if ((int32_t)type < 2 || type == 4) { *B(o + 13) = 0xD; *H(o + O_DRAW) = 0x12; *H(o + 84) = 0x14; }
    else if (type == 2) { *B(o + 13) = 0xF; *H(o + O_DRAW) = 0x21; *H(o + 84) = 0x58; }
    else if (type == 3) { *B(o + 13) = 0x11; *H(o + O_DRAW) = 0x1C; *H(o + 84) = 8; }
    *W(o + O_KIND) = 3;
}

/* (object): the option pulse, its place by its owner's +7 / +8; shown on screens 1 and 3 while the
   screen runs, on screen 2 when the owner's +1 is 2. */
SFA_FUNC(088CF7A4, option_place_by_mode) {
    gaddr o = ARG(0), owner = *W(o + 124);
    f_088BAC18(c);
    *H(o + 6) = *H(OPTION_XS + (uint32_t)(int32_t)S8(owner + 7) * 2);
    *H(o + 10) = *H(OPTION_YS + (uint32_t)(int32_t)S8(owner + 8) * 2);
    uint32_t screen = *H(GAME + 6);
    if (screen >= 5) return;
    if (screen == 1 || screen == 3) *B(o + 93) = *H(GAME + 4) != 0 ? 1 : 0;
    else if (screen == 2) *B(o + 93) = S8(owner + 1) == 2 ? 1 : 0;
    else *B(o + 93) = 0;
}

/* (panel): in three parts (+129): moving by +104 for +98 frames, then at 0xC0; waiting for BATTLE + 18
   to be 0 (11 frames set); then moving by +108 for them and +128 = 2. Shown each frame. */
SFA_FUNC(08887E00, slide_wait_slide) {
    gaddr o = ARG(0);
    uint32_t part = *B(o + 129);
    if (part == 0) {
        *H(o + 6) = (uint16_t)(S16(o + 6) + *W(o + 104));
        uint16_t left = (uint16_t)(*H(o + 98) - 1);
        *H(o + 98) = left;
        if (left & 0x8000) { *B(o + 129) = 1; *H(o + 6) = 0xC0; }
    } else if (part == 1) {
        if (S16(0x092E1228u + 18) == 0) { *B(o + 129) = 2; *H(o + 98) = 0xB; }
    } else {
        *H(o + 10) = (uint16_t)(S16(o + 10) + *W(o + 108));
        uint16_t left = (uint16_t)(*H(o + 98) - 1);
        *H(o + 98) = left;
        if (left & 0x8000) *B(o + 128) = 2;
    }
    *B(o + 93) = 1;
}


void f_08821AA8(Cpu *c);
void f_089DA5DC(Cpu *c);

/* (obj): its +5 one up when the test passes, then 0x08821AA8 (0x20 frame): landed (+75 below
   zero), +77 clear, or +77 set. */
static void up_5_then_21aa8(Cpu *c, int pass, uint32_t back) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[31];
    if (pass) {
        c->r[5] = *B(ARG(0) + 5) + 1u;
        *B(ARG(0) + 5) = (uint8_t)c->r[5];
    }
    c->r[31] = back; f_08821AA8(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): the handler its step picks from `table`, called with (obj, 0x09358BE0) (0x20 frame; the
   handler left in a2). Two copies. */
static void step_with_8be0(Cpu *c, gaddr table, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[6] = *W((*B(ARG(0) + 4) << 2) + table);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = 0x09358BE0u;
    c->r[31] = back; rt_call_indirect(c, c->r[6]);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj, other): its +5 one up unless the other's +2 is below the object's +120. Two copies. */
static void up_5_unless_below_120(Cpu *c) {
    c->r[6] = *B(ARG(0) + 120);
    c->r[5] = (int32_t)S16(ARG(1) + 2) < (int32_t)c->r[6];
    if (c->r[5] != 0) return;
    c->r[5] = *B(ARG(0) + 5) + 1u;
    *B(ARG(0) + 5) = (uint8_t)c->r[5];
}

/* (obj): its +5 (or +4, left in a2) one up, then f on it, in a 0x20 frame. */
SFA_FUNC(089D2454, obj_5_up_then_21aa8) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = *B(ARG(0) + 5) + 1u;
    *B(ARG(0) + 5) = (uint8_t)ARG(1);
    f_08821AA8(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(089D9F20, obj_4_up_then_da5dc) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[31];
    ARG(2) = *B(ARG(0) + 4) + 1u;
    *B(ARG(0) + 4) = (uint8_t)ARG(2);
    f_089DA5DC(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* The end of a routine with s0, s1 kept (0x20 frame): s0's +93 cleared when a0 is below 3. */
SFA_FUNC(088CF9E0, tail_clear_93_below_3) {
    ARG(0) = (int32_t)ARG(0) < 3;
    if (ARG(0) != 0) *B(c->r[16] + 93) = 0;
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj): its +112 timer one down; while it has not reached zero, its +129 goes one up and the
   timer is set back to 2 (as the original has it). */
SFA_FUNC(08888310, obj_timer_112) {
    ARG(1) = *W(ARG(0) + 112) - 1u;
    *W(ARG(0) + 112) = ARG(1);
    if (ARG(1) == 0) return;
    ARG(1) = *B(ARG(0) + 129) + 1u;
    *B(ARG(0) + 129) = (uint8_t)ARG(1);
    *W(ARG(0) + 112) = 2;
}

/* (obj): its +112 timer one down; once it goes below zero, its +129 goes one up and the timer
   restarts at 0x20. */
SFA_FUNC(08888414, obj_timer_112_wrap) {
    ARG(1) = *W(ARG(0) + 112) - 1u;
    *W(ARG(0) + 112) = ARG(1);
    if ((int32_t)ARG(1) >= 0) return;
    ARG(1) = *B(ARG(0) + 129) + 1u;
    *B(ARG(0) + 129) = (uint8_t)ARG(1);
    *W(ARG(0) + 112) = 0x20;
}

/* The end of a routine with s0, s1 kept (0x20 frame): s0's +93 is 1 when s1's +12 is set, else 0. */
SFA_FUNC(088CF9F4, tail_93_from_12) {
    ARG(0) = (uint32_t)S8(c->r[17] + 12);
    int set = ARG(0) != 0;
    ARG(0) = 1;
    *B(c->r[16] + 93) = set ? 1 : 0;
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj): its +5 one up, +121 cleared, +132 takes +22, then 0x08821AA8 (0x20 frame). */
SFA_FUNC(089D2A08, obj_5_up_keep_22_then_21aa8) {
    c->r[29] -= 0x20;
    ARG(1) = *B(ARG(0) + 5) + 1u;
    ARG(2) = (uint32_t)S16(ARG(0) + 22);
    *B(ARG(0) + 5) = (uint8_t)ARG(1);
    *B(ARG(0) + 121) = 0;
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 132) = (uint16_t)ARG(2);
    f_08821AA8(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): its +82 count one down; below zero, +5 and +22 are cleared. */
SFA_FUNC(089D49D8, count_82_down_reset) {
    ARG(1) = (uint32_t)S16(ARG(0) + 82) - 1u;
    ARG(2) = ARG(1) << 16;
    *H(ARG(0) + 82) = (uint16_t)ARG(1);
    ARG(1) = (uint32_t)((int32_t)ARG(2) >> 16);
    if ((int32_t)ARG(1) >= 0) return;
    *B(ARG(0) + 5) = 0;
    *H(ARG(0) + 22) = 0;
}

/* (obj): its step one up and +82 = its +73 - 1, then 0x089DA5DC (0x20 frame). */
SFA_FUNC(089D9E50, obj_next_step_82_from_73) {
    c->r[29] -= 0x20;
    ARG(2) = *B(ARG(0) + 4) + 1u;
    ARG(3) = (uint32_t)S8(ARG(0) + 73);
    *B(ARG(0) + 4) = (uint8_t)ARG(2);
    ARG(2) = ARG(3) - 1u;
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = (uint16_t)ARG(2);
    f_089DA5DC(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(089CFF3C, up_5_if_landed_then_21aa8) {
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    up_5_then_21aa8(c, (int32_t)ARG(1) < 0, 0x089CFF64u);
}

SFA_FUNC(089D188C, up_5_unless_77_then_21aa8_a) {
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    up_5_then_21aa8(c, ARG(1) == 0, 0x089D18B4u);
}

SFA_FUNC(089D3418, up_5_if_77_then_21aa8) {
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    up_5_then_21aa8(c, ARG(1) != 0, 0x089D3440u);
}

/* (obj): its +5 one up and +88 set to minus its +100, then 0x08821AA8 (0x20 frame; a2 left at
   obj + 0x58). */
SFA_FUNC(089D0478, obj_5_up_negate_100_then_21aa8) {
    c->r[29] -= 0x20;
    ARG(2) = *W(ARG(0) + 100);
    *B(ARG(0) + 5) = (uint8_t)(*B(ARG(0) + 5) + 1u);
    ARG(1) = 0u - ARG(2);
    ARG(2) = ARG(0) + 0x58;
    *W(c->r[29] + 16) = c->r[31];
    *W(ARG(2)) = ARG(1);
    f_08821AA8(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(089CF124, step_with_8be0_6310) { step_with_8be0(c, 0x08AB6310u, 0x089CF150u); }

SFA_FUNC(089CFE58, up_5_unless_below_120_a) { up_5_unless_below_120(c); }

/* (obj): landed (+75 below zero), its +82 cleared and +5 one up; then 0x08821AA8 (0x20 frame). */
SFA_FUNC(089D4B30, landed_up_5_then_21aa8) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)ARG(1) < 0) {
        ARG(1) = *B(ARG(0) + 5);
        *H(ARG(0) + 82) = 0;
        ARG(1) += 1;
        *B(ARG(0) + 5) = (uint8_t)ARG(1);
    }
    f_08821AA8(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): its step one up, +82 = its +73 - 1, +83 cleared, then 0x089DA5DC (0x20 frame; a3 left at
   obj + 0x52). */
SFA_FUNC(089D9E80, obj_next_step_82_from_73_b) {
    c->r[29] -= 0x20;
    ARG(2) = *B(ARG(0) + 4) + 1u;
    ARG(3) = (uint32_t)S8(ARG(0) + 73);
    *B(ARG(0) + 4) = (uint8_t)ARG(2);
    ARG(2) = ARG(3) - 1u;
    ARG(3) = ARG(0) + 0x52;
    *B(ARG(3)) = (uint8_t)ARG(2);
    *W(c->r[29] + 16) = c->r[31];
    *B(ARG(3) + 1) = 0;
    f_089DA5DC(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}



void f_0882196C(Cpu *c);
void f_08821AA8(Cpu *c);
void f_089D8C40(Cpu *c);
void f_089E11C8(Cpu *c);

/* (obj, other): its +5 one up unless the other's +2 is below the object's +80; then `f` (0x20
   frame). */
static void up_5_unless_below_80_then(Cpu *c, GuestFn f, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S16(ARG(1) + 2);
    c->r[6] = (uint32_t)S8(ARG(0) + 80);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
    if (c->r[5] == 0) {
        c->r[5] = *B(ARG(0) + 5) + 1u;
        *B(ARG(0) + 5) = (uint8_t)c->r[5];
    }
    c->r[31] = back; f(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): landed (+75 below zero), its +5 one up and 0x089D8C40 (obj, n); otherwise 0x08821AA8 (0x20
   frame). */
static void landed_up_5_then_d8c40(Cpu *c, uint32_t n, uint32_t back_land, uint32_t back_air) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)c->r[5] < 0) {
        c->r[6] = *B(ARG(0) + 5) + 1u;
        ARG(1) = n;
        *B(ARG(0) + 5) = (uint8_t)c->r[6];
        c->r[31] = back_land; f_089D8C40(c);
    } else {
        c->r[31] = back_air; f_08821AA8(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj, other): unless the other's +2 is below the object's +120, its +5 one up and +78 = mark. */
static void up_5_mark_78_unless_below_120(Cpu *c, uint32_t mark) {
    c->r[6] = *B(ARG(0) + 120);
    c->r[5] = (int32_t)S16(ARG(1) + 2) < (int32_t)c->r[6];
    if (c->r[5] != 0) return;
    c->r[5] = *B(ARG(0) + 5) + 1u;
    c->r[6] = mark;
    *B(ARG(0) + 5) = (uint8_t)c->r[5];
    *B(ARG(0) + 78) = (uint8_t)mark;
}

/* (obj): +86 = 5, then 0x0882196C on (obj, word +116 of the table the word at 0x09358CF8 points to)
   (0x20 frame). */
SFA_FUNC(089CD3C4, set_86_then_1196c_from_8cf8) {
    c->r[29] -= 0x20;
    ARG(1) = 5;
    *H(ARG(0) + 86) = 5;
    ARG(1) = *B(ARG(0) + 116);
    ARG(2) = *W(0x09358BE0u + 280);
    ARG(1) = ARG(2) + (ARG(1) << 2);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = *W(ARG(1));
    f_0882196C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(089D12DC, up_5_unless_below_80_then_21aa8) { up_5_unless_below_80_then(c, f_08821AA8, 0x089D130Cu); }

/* (obj): speeds +96 = 0x40000, +104 = 0, +100 = 0x5C000, +108 = -0x5800, then 0x089D8C40 (obj,
   0x13) (0x20 frame). */
SFA_FUNC(089D2D18, launch_then_d8c40) {
    c->r[29] -= 0x20;
    *W(ARG(0) + 96) = 0x40000;
    *W(ARG(0) + 104) = 0;
    ARG(1) = 0x5C000; ARG(2) = 0xFFFFA800u;
    *W(ARG(0) + 100) = 0x5C000;
    *W(ARG(0) + 108) = 0xFFFFA800u;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = 0x13;
    f_089D8C40(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): with its +77 set, its +5 one up and +78 = 1; then 0x08821AA8 (0x20 frame). */
SFA_FUNC(089D3740, up_5_mark_78_if_77) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) != 0) {
        ARG(1) = *B(ARG(0) + 5) + 1u;
        ARG(2) = 1;
        *B(ARG(0) + 5) = (uint8_t)ARG(1);
        *B(ARG(0) + 78) = 1;
    }
    f_08821AA8(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): its +127 count one down; below zero its +5 goes one up and +132 takes +22. */
SFA_FUNC(089D3948, count_127_then_up_5) {
    ARG(1) = (uint32_t)S8(ARG(0) + 127) - 1u;
    ARG(2) = ARG(1) << 24;
    *B(ARG(0) + 127) = (uint8_t)ARG(1);
    ARG(1) = (uint32_t)((int32_t)ARG(2) >> 24);
    if ((int32_t)ARG(1) >= 0) return;
    ARG(1) = *B(ARG(0) + 5) + 1u;
    ARG(2) = (uint32_t)S16(ARG(0) + 22);
    *B(ARG(0) + 5) = (uint8_t)ARG(1);
    *H(ARG(0) + 132) = (uint16_t)ARG(2);
}

/* (obj): with its +77 set, its +5 one up and +100 = 0x10000; then 0x08821AA8 (0x20 frame). */
SFA_FUNC(089D4224, up_5_rise_if_77) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) != 0) {
        ARG(1) = *B(ARG(0) + 5) + 1u;
        ARG(2) = 0x10000;
        *B(ARG(0) + 5) = (uint8_t)ARG(1);
        *W(ARG(0) + 100) = 0x10000;
    }
    f_08821AA8(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (rec): bytes +36..+39 = 0x50, +42..+45 = 0xE0, +48..+51 cleared. */
SFA_FUNC(088BDD30, rec_fill_50_e0_0) {
    gaddr r = ARG(0);
    ARG(1) = 0x50; ARG(2) = 0xE0;
    for (int i = 3; i >= 0; i--) *B(r + 36 + (uint32_t)i) = 0x50;
    for (int i = 3; i >= 0; i--) *B(r + 42 + (uint32_t)i) = 0xE0;
    for (int i = 3; i >= 0; i--) *B(r + 48 + (uint32_t)i) = 0;
}

SFA_FUNC(089CF9D0, landed_up_5_d8c40_18_a) { landed_up_5_then_d8c40(c, 0x18, 0x089CF9F8u, 0x089CFA0Cu); }

SFA_FUNC(089D0914, landed_up_5_d8c40_19) { landed_up_5_then_d8c40(c, 0x19, 0x089D093Cu, 0x089D0950u); }

SFA_FUNC(089D0E34, landed_up_5_d8c40_1f) { landed_up_5_then_d8c40(c, 0x1F, 0x089D0E5Cu, 0x089D0E70u); }

SFA_FUNC(089D1EAC, landed_up_5_d8c40_18_b) { landed_up_5_then_d8c40(c, 0x18, 0x089D1ED4u, 0x089D1EE8u); }

SFA_FUNC(089D1FCC, landed_up_5_d8c40_1d) { landed_up_5_then_d8c40(c, 0x1D, 0x089D1FF4u, 0x089D2008u); }

SFA_FUNC(089D286C, landed_up_5_d8c40_18_c) { landed_up_5_then_d8c40(c, 0x18, 0x089D2894u, 0x089D28A8u); }

SFA_FUNC(089D3FE8, landed_up_5_d8c40_0_a) { landed_up_5_then_d8c40(c, 0, 0x089D4010u, 0x089D4024u); }

SFA_FUNC(089D4410, landed_up_5_d8c40_0_b) { landed_up_5_then_d8c40(c, 0, 0x089D4438u, 0x089D444Cu); }

SFA_FUNC(089D4AE8, landed_up_5_d8c40_b) { landed_up_5_then_d8c40(c, 0xB, 0x089D4B10u, 0x089D4B24u); }

SFA_FUNC(089CFB44, up_5_mark_78_1) { up_5_mark_78_unless_below_120(c, 1); }

SFA_FUNC(089D05EC, up_5_mark_78_2_a) { up_5_mark_78_unless_below_120(c, 2); }

SFA_FUNC(089D1B48, up_5_mark_78_2_b) { up_5_mark_78_unless_below_120(c, 2); }

/* (obj): with its +77 set, its +5 one up, +77 cleared and +74 = 4; then 0x08821AA8 (0x20 frame). */
SFA_FUNC(089D265C, done_77_up_5_74) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) != 0) {
        ARG(1) = *B(ARG(0) + 5) + 1u;
        ARG(2) = 4;
        *B(ARG(0) + 5) = (uint8_t)ARG(1);
        *B(ARG(0) + 77) = 0;
        *B(ARG(0) + 74) = 4;
    }
    f_08821AA8(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* The end of a routine with s0, s1 kept (0x20 frame): when s1 is 0x29, 0x089E11C8 (s0 + 0x20,
   0x08ACC460, 16); then the word at 0x092E0980 set to 1. */
SFA_FUNC(089DA29C, tail_e11c8_29_then_0980) {
    int copy = c->r[17] == 0x29;
    ARG(0) = 1;
    if (copy) {
        ARG(1) = 0x08ACC460u;
        ARG(0) = c->r[16] + 0x20;
        ARG(2) = 0x10;
        f_089E11C8(c);
        ARG(0) = 1;
    }
    ARG(1) = 0x092E0000u;
    *W(0x092E0980u) = ARG(0);
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}



void f_08821044(Cpu *c);
void f_08821AA8(Cpu *c);

static void frame_out(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }
static void frame_s0_out(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): its angle at +10 turned by its +108 (the other way when +104 is below zero), kept in 0..0x3FF. */
SFA_FUNC(0888845C, obj_turn_10) {
    ARG(2) = *W(ARG(0) + 104);
    ARG(1) = *W(ARG(0) + 108);
    if ((int32_t)ARG(2) < 0) ARG(1) = 0 - ARG(1);
    ARG(1) = (uint32_t)(int32_t)(int16_t)ARG(1);
    ARG(2) = (uint32_t)S16(ARG(0) + 10);
    ARG(1) = (uint32_t)(int32_t)(int16_t)(ARG(1) + ARG(2)) & 0x3FFu;
    *H(ARG(0) + 10) = (uint16_t)ARG(1);
}

/* (obj): when +75 is below zero, +5 one up and +88 = -(+100); then 0x08821AA8 (0x20 frame). */
SFA_FUNC(089CFE8C, next_and_88_from_100) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)ARG(1) < 0) {
        ARG(1) = *B(ARG(0) + 5) + 1u;
        ARG(2) = *W(ARG(0) + 100);
        *B(ARG(0) + 5) = (uint8_t)ARG(1);
        ARG(1) = 0 - ARG(2);
        ARG(2) = ARG(0) + 0x58;
        *W(ARG(2)) = ARG(1);
    }
    f_08821AA8(c);
    frame_out(c);
}

/* (obj): 0x08821044, then 0x08821AA8 while its y (+22) is below 256, else step 2 (0x20 frame). */
SFA_FUNC(089D0528, f1044_then_aa8_or_2) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08821044(c);
    ARG(0) = (int32_t)S16(c->r[16] + 22) < 256;
    int low = ARG(0) != 0;
    ARG(0) = 2;
    if (low) { ARG(0) = c->r[16]; f_08821AA8(c); }
    else *B(c->r[16] + 4) = 2;
    frame_s0_out(c);
}

/* (obj): its three colours (+36..+39, +42..+45, +48..+51) 0xC0, +136 = 0x80 and +56 cleared. */
SFA_FUNC(088CFB30, obj_colours_c0) {
    ARG(1) = 0xC0;
    static const uint8_t at[] = { 39, 38, 37, 36, 45, 44, 43, 42, 51, 50, 49, 48 };
    for (unsigned k = 0; k < sizeof at; k++) *B(ARG(0) + at[k]) = 0xC0;
    ARG(2) = 0x80;
    *B(ARG(0) + 136) = 0x80;
    *B(ARG(0) + 56) = 0;
}



void f_0880AEA8(Cpu *c);
void f_08821044(Cpu *c);
void f_08821424(Cpu *c);
void f_088215C4(Cpu *c);
void f_08821AA8(Cpu *c);
void f_089D8C40(Cpu *c);
void f_089DA5DC(Cpu *c);
void f_089DC074(Cpu *c);

static void frame_out_tails444(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails444(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj, rec): unless the rec's +2 is below the obj's +o, +5 one up and 0x089D8C40 (obj, 0); else
 * 0x08821AA8 (0x20 frame). Four copies. */
static void reached_or_8c40(Cpu *c, int o, uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S16(ARG(1) + 2);
    c->r[6] = (uint32_t)S8(ARG(0) + o);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
    if (c->r[5] != 0) { c->r[31] = b2; f_08821AA8(c); frame_out_tails444(c); return; }
    c->r[6] = *B(ARG(0) + 5) + 1u;
    c->r[5] = 0;
    *B(ARG(0) + 5) = (uint8_t)c->r[6];
    c->r[31] = b1; f_089D8C40(c);
    frame_out_tails444(c);
}

/* (obj): the routine for its step (+4) from the table, then 0x0880AEA8 (2, 0x08ACCCB4, 0, 3, 1) (0x30 frame). */
static void steps_then_aea8(Cpu *c, uint32_t table, uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x30;
    c->r[6] = table;
    c->r[5] = *W(((uint32_t)*B(ARG(0) + 4) << 2) + table);
    *W(c->r[29] + 32) = c->r[31];
    c->r[31] = b1; rt_call_indirect(c, c->r[5]);
    ARG(0) = 2; c->r[6] = 0; c->r[7] = 3; c->r[8] = 1;
    c->r[5] = 0x08ACCCB4u;
    c->r[31] = b2; f_0880AEA8(c);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

/* (obj): when +75 is below zero, +5 = n, +100 from +88 and 0x089D8C40 (obj, k); else 0x08821AA8 (0x20 frame). */
static void set_5_then_8c40_by_75(Cpu *c, uint32_t n, uint32_t k, uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    int ahead = (int32_t)c->r[5] >= 0;
    c->r[5] = ARG(0);
    if (ahead) { c->r[31] = b2; f_08821AA8(c); frame_out_tails444(c); return; }
    ARG(0) = n;
    *B(c->r[5] + 5) = (uint8_t)n;
    ARG(0) = c->r[5] + 0x58;
    c->r[6] = *W(ARG(0));
    ARG(0) = c->r[5];
    *W(c->r[5] + 100) = c->r[6];
    c->r[5] = k;
    c->r[31] = b1; f_089D8C40(c);
    frame_out_tails444(c);
}

/* (obj, x): the next step, 0x089DC074 (obj, its +116), then 0x089DA5DC (obj, x) (s0, s1 kept, 0x20 frame). */
static void next_c074_a5dc(Cpu *c, uint32_t back) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 4);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = ARG(1);
    ARG(0) += 1;
    c->r[5] = *B(c->r[16] + 116);
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = back; f_089DC074(c);
    ARG(0) = c->r[16]; c->r[5] = c->r[17]; c->r[31] = back + 0xC; f_089DA5DC(c);
    tail_s0_s1(c);
}

/* (obj): when +75 is below zero, +5 one up, its floor (+132) its y (+22) and 0x089D8C40 (obj, 0x1A);
 * else 0x08821AA8 (0x20 frame). */
SFA_FUNC(089D00D0, floor_then_8c40_by_75) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)ARG(1) >= 0) { f_08821AA8(c); frame_out_tails444(c); return; }
    ARG(1) = *B(ARG(0) + 5) + 1u;
    ARG(2) = (uint32_t)S16(ARG(0) + 22);
    *B(ARG(0) + 5) = (uint8_t)ARG(1);
    *H(ARG(0) + 132) = (uint16_t)ARG(2);
    ARG(1) = 0x1A;
    f_089D8C40(c);
    frame_out_tails444(c);
}

/* (obj): 0x08821044, then 0x08821AA8 while its floor (+132) is below its y (+22), else step 2 (0x20 frame). */
SFA_FUNC(089D0120, f1044_aa8_or_2_by_floor) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08821044(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
    int below = ARG(0) != 0;
    ARG(0) = 2;
    if (below) { ARG(0) = c->r[16]; f_08821AA8(c); }
    else *B(c->r[16] + 4) = 2;
    frame_s0_out_tails444(c);
}

/* (obj, rec): unless the rec's +2 is below the obj's +120, +5 one up and 0x089D8C40 (obj, 0) (0x20 frame). */
SFA_FUNC(089D1394, unless_below_120_8c40) {
    c->r[29] -= 0x20;
    ARG(2) = *B(ARG(0) + 120);
    ARG(1) = (uint32_t)S16(ARG(1) + 2);
    ARG(1) = (int32_t)ARG(1) < (int32_t)ARG(2);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) == 0) {
        ARG(2) = *B(ARG(0) + 5) + 1u;
        ARG(1) = 0;
        *B(ARG(0) + 5) = (uint8_t)ARG(2);
        f_089D8C40(c);
    }
    frame_out_tails444(c);
}

/* (obj, rec): unless the rec's +2 is below the obj's +120, +5 one up; then 0x08821AA8 (0x20 frame). */
SFA_FUNC(089D15CC, unless_below_120_up) {
    c->r[29] -= 0x20;
    ARG(2) = *B(ARG(0) + 120);
    ARG(1) = (uint32_t)S16(ARG(1) + 2);
    ARG(1) = (int32_t)ARG(1) < (int32_t)ARG(2);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) == 0) {
        ARG(1) = *B(ARG(0) + 5) + 1u;
        *B(ARG(0) + 5) = (uint8_t)ARG(1);
    }
    f_08821AA8(c);
    frame_out_tails444(c);
}

/* (obj): when bit 1 of its +77 is set, +5 one up, +123 = -1 and +127 = 4; then 0x08821AA8 (0x20 frame). */
SFA_FUNC(089D37C8, if_77_bit1_up) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) &= 2;
    if (ARG(1) != 0) {
        ARG(1) = *B(ARG(0) + 5) + 1u;
        ARG(2) = 0xFFFFFFFFu;
        *B(ARG(0) + 5) = (uint8_t)ARG(1);
        ARG(1) = 4;
        *B(ARG(0) + 123) = 0xFF;
        *B(ARG(0) + 127) = 4;
    }
    f_08821AA8(c);
    frame_out_tails444(c);
}

SFA_FUNC(089D3ED4, reached_80_8c40_a) { reached_or_8c40(c, 80, 0x089D3F04u, 0x089D3F18u); }

SFA_FUNC(08847AE8, steps_then_aea8_b) { steps_then_aea8(c, 0x08A133D0u, 0x08847B10u, 0x08847B2Cu); }

/* (obj, rec): when its +119 is set and the rec's +2 has reached it, its step one up; then 0x088215C4 (0x20 frame). */
SFA_FUNC(089CF2E0, step_when_reached_119) {
    c->r[29] -= 0x20;
    ARG(2) = *B(ARG(0) + 119);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(2) != 0) {
        ARG(1) = (uint32_t)S16(ARG(1) + 2);
        ARG(1) = (int32_t)ARG(1) < (int32_t)ARG(2);
        if (ARG(1) == 0) {
            ARG(1) = *B(ARG(0) + 4) + 1u;
            *B(ARG(0) + 4) = (uint8_t)ARG(1);
        }
    }
    f_088215C4(c);
    frame_out_tails444(c);
}

/* (obj, rec): when the rec's +2 has reached the obj's +80, +5 one up and +78 = 1 (nothing called);
 * else 0x08821AA8 (0x20 frame). */
SFA_FUNC(089D095C, reached_80_up_78) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S16(ARG(1) + 2);
    ARG(2) = (uint32_t)S8(ARG(0) + 80);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = (int32_t)ARG(1) < (int32_t)ARG(2);
    if (ARG(1) != 0) { f_08821AA8(c); frame_out_tails444(c); return; }
    ARG(1) = *B(ARG(0) + 5) + 1u;
    ARG(2) = 1;
    *B(ARG(0) + 5) = (uint8_t)ARG(1);
    *B(ARG(0) + 78) = 1;
    frame_out_tails444(c);
}

/* (obj): when +75 is below zero, +5 one up and 0x089D8C40 (obj, its +138); else 0x08821AA8 (0x20 frame). */
SFA_FUNC(089D14F0, up_8c40_138_by_75) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)ARG(1) >= 0) { f_08821AA8(c); frame_out_tails444(c); return; }
    ARG(1) = *B(ARG(0) + 5) + 1u;
    ARG(2) = (uint32_t)S8(ARG(0) + 138) << 24;
    *B(ARG(0) + 5) = (uint8_t)ARG(1);
    ARG(1) = (uint32_t)((int32_t)ARG(2) >> 24) & 0xFFFF;
    f_089D8C40(c);
    frame_out_tails444(c);
}

/* (obj, rec): x (+16) moved by +96; +5 one up when the rec's +2 has reached its +80; then 0x08821AA8 (0x20 frame). */
SFA_FUNC(089D1614, move_x_up_when_reached) {
    c->r[29] -= 0x20;
    ARG(2) = *W(ARG(0) + 16);
    ARG(3) = *W(ARG(0) + 96);
    c->r[8] = (uint32_t)S8(ARG(0) + 80);
    ARG(2) += ARG(3);
    *W(ARG(0) + 16) = ARG(2);
    ARG(1) = (uint32_t)S16(ARG(1) + 2);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = (int32_t)ARG(1) < (int32_t)c->r[8];
    if (ARG(1) == 0) {
        ARG(1) = *B(ARG(0) + 5) + 1u;
        *B(ARG(0) + 5) = (uint8_t)ARG(1);
    }
    f_08821AA8(c);
    frame_out_tails444(c);
}

SFA_FUNC(089D1930, set_5_1_then_8c40) { set_5_then_8c40_by_75(c, 1, 0x1F, 0x089D1964u, 0x089D1978u); }

SFA_FUNC(089D34F8, set_5_2_then_8c40) { set_5_then_8c40_by_75(c, 2, 0x1C, 0x089D352Cu, 0x089D3540u); }

/* (obj): when its owner's (+88) +123 is set, +5 one up, +127 = 4 and 0x089D8C40 (obj, 0); else
 * 0x08821AA8 (0x20 frame). */
SFA_FUNC(089D38F4, up_8c40_by_owner_123) {
    c->r[29] -= 0x20;
    ARG(1) = *W(ARG(0) + 88);
    ARG(1) = (uint32_t)S8(ARG(1) + 123);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) == 0) { f_08821AA8(c); frame_out_tails444(c); return; }
    ARG(1) = *B(ARG(0) + 5) + 1u;
    ARG(2) = 4;
    *B(ARG(0) + 5) = (uint8_t)ARG(1);
    *B(ARG(0) + 127) = 4;
    ARG(1) = 0;
    f_089D8C40(c);
    frame_out_tails444(c);
}

SFA_FUNC(089DA0B8, next_c074_a5dc_a) { next_c074_a5dc(c, 0x089DA0E8u); }

/* (obj): the routine for its step (+4) from the table at 0x08A13368, then 0x08821424 when its +1 is set (0x20 frame). */
SFA_FUNC(08846C5C, steps_3368_then_1424) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = 0x08A13368u;
    ARG(0) = ((uint32_t)*B(c->r[16] + 4) << 2) + c->r[5];
    c->r[5] = *W(ARG(0));
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16];
    rt_call_indirect(c, c->r[5]);
    ARG(0) = *B(c->r[16] + 1);
    if (ARG(0) != 0) { ARG(0) = c->r[16]; f_08821424(c); }
    frame_s0_out_tails444(c);
}

/* (obj): the next step and its set-up: +9, +11, +14 cleared, +24 = 6, +12 = 1, +13 = 0x12, +86 = 0x1D,
 * +84 = 0xCC, +148 = 3. */
SFA_FUNC(08846CB0, obj_next_setup_1d) {
    ARG(1) = *B(ARG(0) + 4) + 1u;
    *B(ARG(0) + 4) = (uint8_t)ARG(1);
    *B(ARG(0) + 9) = 0;
    *H(ARG(0) + 24) = 6;
    *B(ARG(0) + 14) = 0;
    *B(ARG(0) + 11) = 0;
    *B(ARG(0) + 12) = 1;
    *B(ARG(0) + 13) = 0x12;
    *H(ARG(0) + 86) = 0x1D;
    *H(ARG(0) + 84) = 0xCC;
    *W(ARG(0) + 148) = 3;
}



void f_08821AA8(Cpu *c);
void f_089D8C40(Cpu *c);
void f_089DA5DC(Cpu *c);
void f_089DBF60(Cpu *c);
void f_089DC074(Cpu *c);

static void frame_out_tails445(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails445(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails445(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj): the routine for its step (+4) from the table, then its +1 cleared when the byte at 0x09525881
 * is set (0x20 frame). Two copies. */
static void steps_then_clear_1_by_5881(Cpu *c, uint32_t table, uint32_t back) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = table;
    ARG(0) = ((uint32_t)*B(c->r[16] + 4) << 2) + table;
    c->r[5] = *W(ARG(0));
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16];
    c->r[31] = back; rt_call_indirect(c, c->r[5]);
    ARG(0) = (uint32_t)S8(0x09525881u);
    if (ARG(0) != 0) *B(c->r[16] + 1) = 0;
    frame_s0_out_tails445(c);
}

/* (obj, x): the next step, 0x089DBF60, 0x089DC074 (obj, its +116), then 0x089DA5DC (obj, x) (s0, s1
 * kept, 0x20 frame). Two copies. */
static void next_bf60_c074_a5dc(Cpu *c, uint32_t b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 4);
    *W(c->r[29] + 20) = c->r[17];
    ARG(0) += 1;
    c->r[17] = ARG(1);
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = b; f_089DBF60(c);
    c->r[5] = *B(c->r[16] + 116);
    ARG(0) = c->r[16]; c->r[31] = b + 0xC; f_089DC074(c);
    ARG(0) = c->r[16]; c->r[5] = c->r[17]; c->r[31] = b + 0x18; f_089DA5DC(c);
    tail_s0_s1_tails445(c);
}

SFA_FUNC(088CEB10, steps_ca14_clear_1) { steps_then_clear_1_by_5881(c, 0x08A3CA14u, 0x088CEB40u); }

/* (obj): x (+16) moved by +96; once it is off the 4:3 picture (+18 + 0x40 past 512), step 2; else
 * 0x08821AA8 (0x20 frame). */
SFA_FUNC(089CFA74, move_x_until_off) {
    c->r[29] -= 0x20;
    ARG(1) = *W(ARG(0) + 16) + *W(ARG(0) + 96);
    ARG(2) = *W(ARG(0) + 96);
    *W(ARG(0) + 16) = ARG(1);
    ARG(1) = ((uint32_t)S16(ARG(0) + 18) + 0x40) & 0xFFFF;
    ARG(1) = (int32_t)ARG(1) < 513;
    *W(c->r[29] + 16) = c->r[31];
    int off = ARG(1) == 0;
    ARG(1) = 2;
    if (off) { *B(ARG(0) + 4) = 2; frame_out_tails445(c); return; }
    f_08821AA8(c);
    frame_out_tails445(c);
}

/* (obj): x (+16) moved by +96; once it is off the 4:3 picture, +5 one up; then 0x08821AA8 (0x20 frame). */
SFA_FUNC(089D1C54, move_x_up_when_off) {
    c->r[29] -= 0x20;
    ARG(1) = *W(ARG(0) + 16) + *W(ARG(0) + 96);
    ARG(2) = *W(ARG(0) + 96);
    *W(ARG(0) + 16) = ARG(1);
    ARG(1) = ((uint32_t)S16(ARG(0) + 18) + 0x40) & 0xFFFF;
    ARG(1) = (int32_t)ARG(1) < 513;
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) == 0) {
        ARG(1) = *B(ARG(0) + 5) + 1u;
        *B(ARG(0) + 5) = (uint8_t)ARG(1);
    }
    f_08821AA8(c);
    frame_out_tails445(c);
}

/* (obj, rec): unless the rec's +2 is below the obj's +120, +5 one up and +78 = 3; then 0x08821AA8 (0x20 frame). */
SFA_FUNC(089D2090, unless_below_120_up_78_3) {
    c->r[29] -= 0x20;
    ARG(2) = *B(ARG(0) + 120);
    ARG(1) = (uint32_t)S16(ARG(1) + 2);
    ARG(1) = (int32_t)ARG(1) < (int32_t)ARG(2);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) == 0) {
        ARG(1) = *B(ARG(0) + 5) + 1u;
        ARG(2) = 3;
        *B(ARG(0) + 5) = (uint8_t)ARG(1);
        *B(ARG(0) + 78) = 3;
    }
    f_08821AA8(c);
    frame_out_tails445(c);
}

/* (obj, rec): when the rec's +2 has reached the obj's +80, +5 one up, +96 from +100 and 0x089D8C40
 * (obj, 0x1D); else 0x08821AA8 (0x20 frame). */
SFA_FUNC(089D3078, reached_80_96_8c40) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S16(ARG(1) + 2);
    ARG(2) = (uint32_t)S8(ARG(0) + 80);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = (int32_t)ARG(1) < (int32_t)ARG(2);
    if (ARG(1) != 0) { f_08821AA8(c); frame_out_tails445(c); return; }
    ARG(1) = *B(ARG(0) + 5) + 1u;
    ARG(2) = *W(ARG(0) + 100);
    *B(ARG(0) + 5) = (uint8_t)ARG(1);
    *W(ARG(0) + 96) = ARG(2);
    ARG(1) = 0x1D;
    f_089D8C40(c);
    frame_out_tails445(c);
}

/* (obj, rec): when the rec's +2 has reached the obj's +136, +5 one up, +96 from +100 and 0x089D8C40
 * (obj, 0); else 0x08821AA8 (0x20 frame). */
SFA_FUNC(089D4030, reached_136_96_8c40) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S16(ARG(1) + 2);
    ARG(2) = (uint32_t)S8(ARG(0) + 136);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = (int32_t)ARG(1) < (int32_t)ARG(2);
    if (ARG(1) != 0) { f_08821AA8(c); frame_out_tails445(c); return; }
    ARG(1) = *B(ARG(0) + 5) + 1u;
    ARG(2) = *W(ARG(0) + 100);
    *B(ARG(0) + 5) = (uint8_t)ARG(1);
    *W(ARG(0) + 96) = ARG(2);
    ARG(1) = 0;
    f_089D8C40(c);
    frame_out_tails445(c);
}

SFA_FUNC(089D9D90, next_bf60_c074_a5dc_a) { next_bf60_c074_a5dc(c, 0x089D9DBCu); }



void f_08821044(Cpu *c);
void f_08821368(Cpu *c);
void f_08821AA8(Cpu *c);
void f_089D8C40(Cpu *c);

static void frame_out_tails446(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails446(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj, rec): when the rec's +2 has reached the obj's +80, +5 one up, turned round (+11) and
 * 0x089D8C40 (obj, k); else 0x08821AA8 (0x20 frame). */
static void reached_80_turn_at(Cpu *c, uint32_t k, uint32_t b_call, uint32_t b_else) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S16(ARG(1) + 2);
    c->r[6] = (uint32_t)S8(ARG(0) + 80);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
    if (c->r[5] != 0) { c->r[31] = b_else; f_08821AA8(c); frame_out_tails446(c); return; }
    c->r[5] = *B(ARG(0) + 5) + 1u;
    c->r[6] = *B(ARG(0) + 11);
    *B(ARG(0) + 5) = (uint8_t)c->r[5];
    c->r[5] = c->r[6] ^ 1;
    *B(ARG(0) + 11) = (uint8_t)c->r[5];
    c->r[5] = k;
    c->r[31] = b_call; f_089D8C40(c);
    frame_out_tails446(c);
}

/* (obj, rec): when the rec's +2 has reached the obj's +120, +5 one up and 0x089D8C40 (obj, 0); else
 * 0x08821AA8 (0x20 frame). */
static void reached_120_8c40_0_at(Cpu *c, uint32_t b_call, uint32_t b_else) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 120);
    c->r[5] = (uint32_t)S16(ARG(1) + 2);
    c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] != 0) { c->r[31] = b_else; f_08821AA8(c); frame_out_tails446(c); return; }
    c->r[6] = *B(ARG(0) + 5) + 1u;
    c->r[5] = 0;
    *B(ARG(0) + 5) = (uint8_t)c->r[6];
    c->r[31] = b_call; f_089D8C40(c);
    frame_out_tails446(c);
}

/* (obj, rec): when the rec's +2 has reached the obj's +120, +123 cleared, +5 one up and 0x089D8C40
 * (obj, k); else 0x08821AA8 (0x20 frame). Two copies. */
static void reached_120_clear_123_at(Cpu *c, uint32_t k, uint32_t b_call, uint32_t b_else) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 120);
    c->r[5] = (uint32_t)S16(ARG(1) + 2);
    c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] != 0) { c->r[31] = b_else; f_08821AA8(c); frame_out_tails446(c); return; }
    c->r[5] = *B(ARG(0) + 5);
    *B(ARG(0) + 123) = 0;
    c->r[5] += 1;
    *B(ARG(0) + 5) = (uint8_t)c->r[5];
    c->r[5] = k;
    c->r[31] = b_call; f_089D8C40(c);
    frame_out_tails446(c);
}

/* (obj): x (+16) moved by +96; once its x (+18) reaches +112 (from either side), it is set there and
 * +5 one up. */
SFA_FUNC(089CF330, move_x_to_112) {
    ARG(2) = *W(ARG(0) + 16);
    ARG(3) = *W(ARG(0) + 96);
    ARG(1) = (uint32_t)S16(ARG(0) + 112);
    ARG(2) += ARG(3);
    *W(ARG(0) + 16) = ARG(2);
    int left = (int32_t)ARG(3) < 0;
    ARG(2) = (uint32_t)S16(ARG(0) + 18);
    if (left) ARG(2) = (int32_t)ARG(1) < (int32_t)ARG(2);
    else ARG(2) = (int32_t)ARG(2) < (int32_t)ARG(1);
    if (ARG(2) != 0) return;
    ARG(2) = *B(ARG(0) + 5);
    *H(ARG(0) + 18) = (uint16_t)ARG(1);
    ARG(1) = ARG(2) + 1;
    *B(ARG(0) + 5) = (uint8_t)ARG(1);
}

SFA_FUNC(089CFA18, reached_80_turn_8c40) { reached_80_turn_at(c, 0x1E, 0x089CFA54u, 0x089CFA68u); }

SFA_FUNC(089D0E7C, reached_80_turn_8c40_20) { reached_80_turn_at(c, 0x20, 0x089D0EB8u, 0x089D0ECCu); }

/* (obj): 0x08821044; step 2 once its x (+18) is off the stretch -64..448, else 0x08821AA8 (0x20 frame). */
SFA_FUNC(089CFD70, f1044_until_off_x) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08821044(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 18) + 0x40;
    ARG(0) = ((uint32_t)((int32_t)(ARG(0) << 16) >> 16)) & 0xFFFF;
    ARG(0) = (int32_t)ARG(0) < 513;
    int in = ARG(0) != 0;
    ARG(0) = 2;
    if (!in) *B(c->r[16] + 4) = 2;
    else { ARG(0) = c->r[16]; f_08821AA8(c); }
    frame_s0_out_tails446(c);
}

/* (obj, rec): when the rec's +2 has reached the obj's +136, +5 one up, placed at (+112, +114), +9 = 2
 * and 0x089D8C40 (obj, 0x19) (0x20 frame). */
SFA_FUNC(089CFF70, reached_136_place_8c40) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S16(ARG(1) + 2);
    ARG(2) = (uint32_t)S8(ARG(0) + 136);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = (int32_t)ARG(1) < (int32_t)ARG(2);
    if (ARG(1) == 0) {
        ARG(1) = *B(ARG(0) + 5) + 1u;
        ARG(2) = (uint32_t)S16(ARG(0) + 112);
        *B(ARG(0) + 5) = (uint8_t)ARG(1);
        ARG(1) = (uint32_t)S16(ARG(0) + 114);
        *H(ARG(0) + 18) = (uint16_t)ARG(2);
        ARG(2) = 2;
        *H(ARG(0) + 22) = (uint16_t)ARG(1);
        *B(ARG(0) + 9) = 2;
        ARG(1) = 0x19;
        f_089D8C40(c);
    }
    frame_out_tails446(c);
}

/* (obj): when its +76 is set, +5 one up, +74 = 4, +96 from +104, +112 from +114, +78 = 1; then
 * 0x08821AA8 (0x20 frame). */
SFA_FUNC(089D100C, if_76_speed_from_104) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 76);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) != 0) {
        ARG(1) = *B(ARG(0) + 5) + 1u;
        ARG(2) = 4;
        *B(ARG(0) + 5) = (uint8_t)ARG(1);
        ARG(1) = *W(ARG(0) + 104);
        *B(ARG(0) + 74) = 4;
        ARG(2) = (uint32_t)S16(ARG(0) + 114);
        *W(ARG(0) + 96) = ARG(1);
        ARG(1) = 1;
        *H(ARG(0) + 112) = (uint16_t)ARG(2);
        *B(ARG(0) + 78) = 1;
    }
    f_08821AA8(c);
    frame_out_tails446(c);
}

/* (obj): when bit 7 of its +75 is set, its +82 goes round 0..3 and 0x089D8C40 (obj, 0x1B + +82);
 * else 0x08821AA8 (0x20 frame). */
SFA_FUNC(089D1744, round_82_8c40) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)ARG(1) >= 0) { f_08821AA8(c); frame_out_tails446(c); return; }
    ARG(1) = (uint32_t)S16(ARG(0) + 82) + 1;
    *H(ARG(0) + 82) = (uint16_t)ARG(1);
    ARG(1) = (uint32_t)S16(ARG(0) + 82) & 3;
    *H(ARG(0) + 82) = (uint16_t)ARG(1);
    ARG(1) = ((uint32_t)S16(ARG(0) + 82) + 0x1B) & 0xFFFF;
    f_089D8C40(c);
    frame_out_tails446(c);
}

/* (obj): when its owner's (+88) +123 is set, +5 one up, +92 = -+96 and 0x089D8C40 (obj, 0x11); else
 * 0x08821AA8 (0x20 frame). */
SFA_FUNC(089D3C4C, by_owner_123_back_8c40) {
    c->r[29] -= 0x20;
    ARG(1) = *W(ARG(0) + 88);
    ARG(1) = (uint32_t)S8(ARG(1) + 123);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) == 0) { f_08821AA8(c); frame_out_tails446(c); return; }
    ARG(1) = *B(ARG(0) + 5) + 1u;
    ARG(2) = *W(ARG(0) + 96);
    *B(ARG(0) + 5) = (uint8_t)ARG(1);
    ARG(1) = 0 - ARG(2);
    ARG(2) = ARG(0) + 0x58;
    *W(ARG(2) + 4) = ARG(1);
    ARG(1) = 0x11;
    f_089D8C40(c);
    frame_out_tails446(c);
}

/* (obj): when its +77 is set, +5 one up, +132 from y (+22), +98 from +112, x (+18) 40 back; then
 * 0x08821AA8 (0x20 frame). */
SFA_FUNC(089D4164, if_77_keep_y_x_back_40) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) != 0) {
        ARG(1) = *B(ARG(0) + 5) + 1u;
        ARG(2) = (uint32_t)S16(ARG(0) + 22);
        *B(ARG(0) + 5) = (uint8_t)ARG(1);
        ARG(1) = (uint32_t)S16(ARG(0) + 112);
        *H(ARG(0) + 132) = (uint16_t)ARG(2);
        ARG(2) = ARG(0) + 0x60;
        *H(ARG(2) + 2) = (uint16_t)ARG(1);
        ARG(1) = (uint32_t)S16(ARG(0) + 18) - 40;
        *H(ARG(0) + 18) = (uint16_t)ARG(1);
    }
    f_08821AA8(c);
    frame_out_tails446(c);
}

SFA_FUNC(089D36E4, reached_120_8c40_0) { reached_120_8c40_0_at(c, 0x089D3720u, 0x089D3734u); }

/* (obj): shown (+1) only while the +58 of the 0x354-byte record for its +78 at 0x09524AF0 is set, then
 * at its owner's (+88) place moved by (0xF6, 0x15). */
SFA_FUNC(08846CFC, shown_by_record_78) {
    ARG(1) = (uint32_t)S8(ARG(0) + 78);
    ARG(2) = 0x354;
    { int64_t m = (int64_t)(int32_t)ARG(1) * (int32_t)ARG(2); c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32); }
    ARG(2) = 0x09524AF0u;
    ARG(1) = *W(ARG(0) + 88);
    *B(ARG(0) + 1) = 0;
    ARG(3) = c->lo;
    ARG(2) = ARG(3) + ARG(2);
    ARG(2) = (uint32_t)S8(ARG(2) + 58);
    int off = ARG(2) == 0;
    ARG(2) = 1;
    if (off) return;
    *B(ARG(0) + 1) = 1;
    ARG(2) = (uint32_t)S16(ARG(1) + 18) + 0xF6;
    *H(ARG(0) + 18) = (uint16_t)ARG(2);
    ARG(1) = (uint32_t)S16(ARG(1) + 22) + 0x15;
    *H(ARG(0) + 22) = (uint16_t)ARG(1);
}

/* (obj, rec): when the rec's +2 has reached the obj's +80, +5 one up, +112 from +114, +78 = 1 and
 * 0x089D8C40 (obj, 0x1B); else 0x08821AA8 (0x20 frame). */
SFA_FUNC(089CFBE8, reached_80_8c40_1b) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S16(ARG(1) + 2);
    ARG(2) = (uint32_t)S8(ARG(0) + 80);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = (int32_t)ARG(1) < (int32_t)ARG(2);
    if (ARG(1) != 0) { f_08821AA8(c); frame_out_tails446(c); return; }
    ARG(1) = *B(ARG(0) + 5) + 1u;
    ARG(2) = (uint32_t)S16(ARG(0) + 114);
    *B(ARG(0) + 5) = (uint8_t)ARG(1);
    ARG(1) = 1;
    *H(ARG(0) + 112) = (uint16_t)ARG(2);
    *B(ARG(0) + 78) = 1;
    ARG(1) = 0x1B;
    f_089D8C40(c);
    frame_out_tails446(c);
}

/* (obj, rec): when the rec's +2 has reached the obj's +120, +5 one up, +82 = 0x40 and +13 from +138;
 * then 0x08821AA8 (0x20 frame). */
SFA_FUNC(089D1208, reached_120_82_40) {
    c->r[29] -= 0x20;
    ARG(2) = *B(ARG(0) + 120);
    ARG(1) = (uint32_t)S16(ARG(1) + 2);
    ARG(1) = (int32_t)ARG(1) < (int32_t)ARG(2);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) == 0) {
        ARG(1) = *B(ARG(0) + 5) + 1u;
        ARG(2) = 0x40;
        *B(ARG(0) + 5) = (uint8_t)ARG(1);
        ARG(1) = (uint32_t)S8(ARG(0) + 138);
        *H(ARG(0) + 82) = 0x40;
        *B(ARG(0) + 13) = (uint8_t)ARG(1);
    }
    f_08821AA8(c);
    frame_out_tails446(c);
}

SFA_FUNC(089D21D0, reached_120_clear_123_8c40_0) { reached_120_clear_123_at(c, 0, 0x089D2210u, 0x089D2224u); }

/* (obj): x (+16) by +96 its way (+11), +96 slowed by +104 and both cleared once it is below zero; then
 * 0x08821AA8 (0x20 frame). */
SFA_FUNC(089D2358, slide_slowing_1aa8) {
    c->r[29] -= 0x20;
    ARG(3) = *B(ARG(0) + 11);
    ARG(2) = *W(ARG(0) + 16);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = *W(ARG(0) + 96);
    ARG(2) = ARG(3) != 0 ? ARG(2) + ARG(1) : ARG(2) - ARG(1);
    *W(ARG(0) + 16) = ARG(2);
    ARG(2) = *W(ARG(0) + 104);
    ARG(1) += ARG(2);
    *W(ARG(0) + 96) = ARG(1);
    if ((int32_t)ARG(1) < 0) { *W(ARG(0) + 104) = 0; *W(ARG(0) + 96) = 0; }
    f_08821AA8(c);
    frame_out_tails446(c);
}

/* (obj): when its +77 is set, +5 one up, +77, +82 and +123 cleared, +96 from +104, +112 from +114 and
 * +78 = 1; then 0x08821AA8 (0x20 frame). */
SFA_FUNC(089D3F24, if_77_next_96_from_104) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) != 0) {
        ARG(1) = *B(ARG(0) + 5) + 1u;
        ARG(2) = *W(ARG(0) + 104);
        *B(ARG(0) + 5) = (uint8_t)ARG(1);
        *B(ARG(0) + 77) = 0;
        *W(ARG(0) + 96) = ARG(2);
        ARG(1) = (uint32_t)S16(ARG(0) + 114);
        *H(ARG(0) + 82) = 0;
        *B(ARG(0) + 123) = 0;
        ARG(2) = 1;
        *H(ARG(0) + 112) = (uint16_t)ARG(1);
        *B(ARG(0) + 78) = 1;
    }
    f_08821AA8(c);
    frame_out_tails446(c);
}

/* (obj, rec): x (+16) by +96; when the rec's +2 has reached the obj's +80, +5 one up and 0x089D8C40
 * (obj, 0); else 0x08821AA8 (0x20 frame). */
SFA_FUNC(089D4104, slide_reached_80_8c40_0) {
    c->r[29] -= 0x20;
    ARG(2) = *W(ARG(0) + 16);
    ARG(3) = *W(ARG(0) + 96);
    c->r[8] = (uint32_t)S8(ARG(0) + 80);
    ARG(2) += ARG(3);
    *W(ARG(0) + 16) = ARG(2);
    ARG(1) = (uint32_t)S16(ARG(1) + 2);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = (int32_t)ARG(1) < (int32_t)c->r[8];
    if (ARG(1) != 0) { f_08821AA8(c); frame_out_tails446(c); return; }
    ARG(2) = *B(ARG(0) + 5) + 1u;
    ARG(1) = 0;
    *B(ARG(0) + 5) = (uint8_t)ARG(2);
    f_089D8C40(c);
    frame_out_tails446(c);
}

/* (obj, rec): when the rec's +2 has reached the obj's +120, +5 one up and +82 = 0x60; else 0x08821AA8
 * (0x20 frame). */
SFA_FUNC(089D4348, reached_120_82_60) {
    c->r[29] -= 0x20;
    ARG(2) = *B(ARG(0) + 120);
    ARG(1) = (uint32_t)S16(ARG(1) + 2);
    ARG(1) = (int32_t)ARG(1) < (int32_t)ARG(2);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) != 0) { f_08821AA8(c); frame_out_tails446(c); return; }
    ARG(1) = *B(ARG(0) + 5) + 1u;
    ARG(2) = 0x60;
    *B(ARG(0) + 5) = (uint8_t)ARG(1);
    *H(ARG(0) + 82) = 0x60;
    frame_out_tails446(c);
}

/* (obj): y (+20) by +100; once y (+22) is 256 or more, +5 one up and +82 = 0x08821368's answer & 0x1F
 * (s0 kept at 0, 0x10 frame; the new +5 is left in a0). */
SFA_FUNC(089D4980, fall_to_256_random_82) {
    c->r[29] -= 0x10;
    c->r[5] = *W(ARG(0) + 20);
    c->r[6] = *W(ARG(0) + 100);
    c->r[5] += c->r[6];
    *W(ARG(0) + 20) = c->r[5];
    c->r[5] = (uint32_t)S16(ARG(0) + 22);
    *W(c->r[29]) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (int32_t)c->r[5] < 256;
    *W(c->r[29] + 4) = c->r[31];
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 5) + 1u;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
        f_08821368(c);
        ARG(0) = c->r[2] & 0x1F;
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
    }
    c->r[16] = *W(c->r[29]);
    c->r[31] = *W(c->r[29] + 4);
    c->r[29] += 0x10;
}



void f_088215C4(Cpu *c);
void f_08821AA8(Cpu *c);
void f_089CEFC8(Cpu *c);
void f_089D8C40(Cpu *c);

static void frame_out_tails447(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails447(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails447(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj, rec): when the rec's +2 has reached the obj's +120, +5 one up, the byte or half-word field set
 * and 0x089D8C40 (obj, k); else 0x08821AA8 (0x20 frame). */
static void reached_120_set_8c40_at(Cpu *c, int half, int o, uint32_t v, uint32_t k, uint32_t b_call, uint32_t b_else) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 120);
    c->r[5] = (uint32_t)S16(c->r[5] + 2);
    c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] != 0) { c->r[31] = b_else; f_08821AA8(c); frame_out_tails447(c); return; }
    c->r[5] = *B(ARG(0) + 5);
    c->r[6] = v;
    c->r[5] += 1;
    *B(ARG(0) + 5) = (uint8_t)c->r[5];
    if (half) *H(ARG(0) + o) = (uint16_t)v; else *B(ARG(0) + o) = (uint8_t)v;
    c->r[5] = k;
    c->r[31] = b_call; f_089D8C40(c);
    frame_out_tails447(c);
}

/* (obj, rec): when the rec's +2 has reached the obj's +120, +5 one up and +82 = 0x28; then 0x08821AA8
 * and 0x088215C4 (0x20 frame). */
SFA_FUNC(089D032C, reached_120_82_28_1aa8_15c4) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 120);
    c->r[5] = (uint32_t)S16(c->r[5] + 2);
    c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = *B(c->r[16] + 5);
        c->r[5] = 0x28;
        ARG(0) += 1;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
        *H(c->r[16] + 82) = 0x28;
    }
    ARG(0) = c->r[16]; f_08821AA8(c);
    ARG(0) = c->r[16]; f_088215C4(c);
    frame_s0_out_tails447(c);
}

SFA_FUNC(089D16E0, reached_120_82_1_8c40_1b) { reached_120_set_8c40_at(c, 1, 82, 1, 0x1B, 0x089D1724u, 0x089D1738u); }

SFA_FUNC(089D1A00, reached_120_78_2_8c40_0) { reached_120_set_8c40_at(c, 0, 78, 2, 0, 0x089D1A44u, 0x089D1A58u); }

/* (obj, rec): 0x089CEFC8 (obj, rec); when the rec's +2 has reached the obj's +80, +5 one up and +96 =
 * 0x20000; then 0x08821AA8 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(089D1BF4, efc8_reached_80_speed_20000) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = c->r[5];
    f_089CEFC8(c);
    ARG(0) = (uint32_t)S16(c->r[17] + 2);
    c->r[5] = (uint32_t)S8(c->r[16] + 80);
    ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 5);
        c->r[5] = 0x20000;
        ARG(0) += 1;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
        *W(c->r[16] + 96) = 0x20000;
    }
    ARG(0) = c->r[16]; f_08821AA8(c);
    tail_s0_s1_tails447(c);
}

/* (obj): x (+16) by +96; when its +123 is set, +5 one up, its speeds set (+96 0xC0000, +100 -0x8000)
 * and 0x089D8C40 (obj, 0); else 0x08821AA8 (0x20 frame). */
SFA_FUNC(089D22F4, slide_if_123_8c40_0) {
    c->r[29] -= 0x20;
    ARG(1) = *W(ARG(0) + 16);
    ARG(2) = *W(ARG(0) + 96);
    ARG(3) = (uint32_t)S8(ARG(0) + 123);
    ARG(1) += ARG(2);
    *W(c->r[29] + 16) = c->r[31];
    *W(ARG(0) + 16) = ARG(1);
    if (ARG(3) == 0) { f_08821AA8(c); frame_out_tails447(c); return; }
    ARG(1) = *B(ARG(0) + 5);
    ARG(2) = 0xC0000;
    ARG(1) += 1;
    *B(ARG(0) + 5) = (uint8_t)ARG(1);
    ARG(1) = 0xFFFF8000u;
    *W(ARG(0) + 96) = 0xC0000;
    *W(ARG(0) + 100) = 0xFFFF8000u;
    ARG(1) = 0;
    f_089D8C40(c);
    frame_out_tails447(c);
}

/* (obj, rec): when the rec's +2 has reached the obj's +80, +5 one up, turned round (+11), +96 from +104
 * and 0x089D8C40 (obj, 0); else 0x08821AA8 (0x20 frame). */
SFA_FUNC(089D3D8C, reached_80_turn_96_8c40_0) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S16(ARG(1) + 2);
    ARG(2) = (uint32_t)S8(ARG(0) + 80);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = (int32_t)ARG(1) < (int32_t)ARG(2);
    if (ARG(1) != 0) { f_08821AA8(c); frame_out_tails447(c); return; }
    ARG(1) = *B(ARG(0) + 5);
    ARG(2) = *B(ARG(0) + 11);
    ARG(1) += 1;
    *B(ARG(0) + 5) = (uint8_t)ARG(1);
    ARG(1) = ARG(2) ^ 1;
    ARG(2) = *W(ARG(0) + 104);
    *B(ARG(0) + 11) = (uint8_t)ARG(1);
    *W(ARG(0) + 96) = ARG(2);
    ARG(1) = 0;
    f_089D8C40(c);
    frame_out_tails447(c);
}

/* (obj): x (+16) by +96, +96 sped by +104; step 2 once its x (+18) is off the stretch -176..560, else
 * 0x08821AA8 (0x20 frame). */
SFA_FUNC(089D4724, slide_until_off_x) {
    c->r[29] -= 0x20;
    ARG(1) = *W(ARG(0) + 16);
    ARG(2) = *W(ARG(0) + 96);
    ARG(3) = *W(ARG(0) + 104);
    ARG(1) += ARG(2);
    *W(ARG(0) + 16) = ARG(1);
    ARG(1) = ((uint32_t)S16(ARG(0) + 18) + 0xB0) & 0xFFFF;
    ARG(2) += ARG(3);
    ARG(1) = (int32_t)ARG(1) < 737;
    *W(c->r[29] + 16) = c->r[31];
    *W(ARG(0) + 96) = ARG(2);
    if (ARG(1) != 0) { f_08821AA8(c); frame_out_tails447(c); return; }
    ARG(1) = 2;
    *B(ARG(0) + 4) = 2;
    frame_out_tails447(c);
}

/* (obj): its +141 one up; its +10 moved against the way of +104 by the signed byte for +141 in the table
 * at 0x08A25BB4, and at a zero there +129 one up and +112 = 32. */
SFA_FUNC(088883B4, wave_10_by_141) {
    ARG(1) = *B(ARG(0) + 141) + 1u;
    ARG(2) = 0x08A20000u;
    *B(ARG(0) + 141) = (uint8_t)ARG(1);
    ARG(1) = *B(ARG(0) + 141);
    ARG(2) = 0x08A25BB4u;
    ARG(1) += ARG(2);
    ARG(2) = (uint32_t)S8(ARG(1));
    ARG(1) = (uint32_t)S16(ARG(0) + 10);
    if (ARG(2) == 0) {
        ARG(3) = *B(ARG(0) + 129) + 1u;
        *B(ARG(0) + 129) = (uint8_t)ARG(3);
        *W(ARG(0) + 112) = 0x20;
    }
    ARG(3) = *W(ARG(0) + 104);
    ARG(1) = (int32_t)ARG(3) >= 0 ? ARG(1) - ARG(2) : ARG(1) + ARG(2);
    *H(ARG(0) + 10) = (uint16_t)ARG(1);
}

/* (obj): +13 flipped while its +121 is set; x (+16) by +96; its count at +82 one down, and at zero +5
 * one up and +13 = 0xB. */
SFA_FUNC(088BD06C, blink_slide_count_82) {
    ARG(1) = (uint32_t)S8(ARG(0) + 121);
    if (ARG(1) != 0) {
        ARG(1) = *B(ARG(0) + 13) ^ 1;
        *B(ARG(0) + 13) = (uint8_t)ARG(1);
    }
    ARG(1) = *W(ARG(0) + 16);
    ARG(2) = *W(ARG(0) + 96);
    ARG(3) = (uint32_t)S16(ARG(0) + 82);
    ARG(1) += ARG(2);
    ARG(2) = ARG(3) - 1;
    *W(ARG(0) + 16) = ARG(1);
    ARG(1) = (uint32_t)((int32_t)(ARG(2) << 16) >> 16);
    *H(ARG(0) + 82) = (uint16_t)ARG(2);
    if (ARG(1) != 0) return;
    ARG(1) = *B(ARG(0) + 5) + 1u;
    *B(ARG(0) + 5) = (uint8_t)ARG(1);
    *B(ARG(0) + 13) = 0xB;
}



void f_088215C4(Cpu *c);
void f_08821AA8(Cpu *c);
void f_089D8C40(Cpu *c);
void f_089DA5DC(Cpu *c);
void f_089DBF60(Cpu *c);
void f_089DC074(Cpu *c);

static void frame_out_tails448(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails448(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails448(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj, rec): when the rec's +2 has reached the obj's +120, +5 one up, turned round (+11) and
 * 0x089D8C40 (obj, k); else 0x08821AA8 (0x20 frame). Two copies. */
static void reached_120_turn_8c40_at(Cpu *c, uint32_t k, uint32_t b_call, uint32_t b_else) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 120);
    c->r[5] = (uint32_t)S16(c->r[5] + 2);
    c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] != 0) { c->r[31] = b_else; f_08821AA8(c); frame_out_tails448(c); return; }
    c->r[5] = *B(ARG(0) + 5);
    c->r[6] = *B(ARG(0) + 11);
    c->r[5] += 1;
    *B(ARG(0) + 5) = (uint8_t)c->r[5];
    c->r[5] = c->r[6] ^ 1;
    *B(ARG(0) + 11) = (uint8_t)c->r[5];
    c->r[5] = k; c->r[31] = b_call; f_089D8C40(c);
    frame_out_tails448(c);
}

SFA_FUNC(089CF968, reached_120_turn_8c40_1f) { reached_120_turn_8c40_at(c, 0x1F, 0x089CF9B0u, 0x089CF9C4u); }

SFA_FUNC(089D0DCC, reached_120_turn_8c40_21) { reached_120_turn_8c40_at(c, 0x21, 0x089D0E14u, 0x089D0E28u); }

/* (obj): its count at +82 one down; step 2 once it is below zero, else on even counts 0x08821AA8 and
 * 0x088215C4 (0x20 frame). */
SFA_FUNC(089D0CE8, count_82_blink_1aa8) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S16(ARG(0) + 82) - 1;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[6] = c->r[5] << 16;
    *H(ARG(0) + 82) = (uint16_t)c->r[5];
    ARG(0) = (uint32_t)((int32_t)c->r[6] >> 16);
    *W(c->r[29] + 20) = c->r[31];
    int neg = (int32_t)ARG(0) < 0;
    ARG(0) = 2;
    if (neg) { *B(c->r[16] + 4) = 2; frame_s0_out_tails448(c); return; }
    ARG(0) = (uint32_t)S16(c->r[16] + 82) & 1;
    if (ARG(0) == 0) {
        ARG(0) = c->r[16]; f_08821AA8(c);
        ARG(0) = c->r[16]; f_088215C4(c);
    }
    frame_s0_out_tails448(c);
}

/* (obj, rec): when the rec's +2 has reached the obj's +120, +5 one up, +88 from +100, +132 from y (+22)
 * and 0x089D8C40 (obj, 0x1A) (0x20 frame). */
SFA_FUNC(089D33B8, reached_120_keep_8c40_1a) {
    c->r[29] -= 0x20;
    ARG(2) = *B(ARG(0) + 120);
    ARG(1) = (uint32_t)S16(ARG(1) + 2);
    ARG(1) = (int32_t)ARG(1) < (int32_t)ARG(2);
    *W(c->r[29] + 16) = c->r[31];
    int below = ARG(1) != 0;
    ARG(1) = ARG(0);
    if (!below) {
        ARG(0) = *B(ARG(1) + 5);
        ARG(2) = *W(ARG(1) + 100);
        ARG(0) += 1;
        *B(ARG(1) + 5) = (uint8_t)ARG(0);
        ARG(0) = ARG(1) + 0x58;
        *W(ARG(0)) = ARG(2);
        ARG(2) = (uint32_t)S16(ARG(1) + 22);
        ARG(0) = ARG(1);
        *H(ARG(1) + 132) = (uint16_t)ARG(2);
        ARG(1) = 0x1A; f_089D8C40(c);
    }
    frame_out_tails448(c);
}

SFA_FUNC(089D4A80, reached_120_turn_8c40_0) { reached_120_turn_8c40_at(c, 0, 0x089D4AC8u, 0x089D4ADCu); }

/* (obj): while its count at +127 is set, one down (and nothing more while it stays set); then +5 one up
 * and 0x089D8C40 (obj, 0) when bit 7 of its +75 is set, else 0x08821AA8 (0x20 frame). */
SFA_FUNC(089D3810, count_127_by_75_8c40) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 127);
    *W(c->r[29] + 16) = c->r[31];
    int zero = ARG(1) == 0;
    ARG(1) -= 1;
    if (!zero) {
        ARG(2) = ARG(1) << 24;
        *B(ARG(0) + 127) = (uint8_t)ARG(1);
        ARG(1) = (uint32_t)((int32_t)ARG(2) >> 24);
        if (ARG(1) != 0) { frame_out_tails448(c); return; }
    }
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    if ((int32_t)ARG(1) >= 0) { f_08821AA8(c); frame_out_tails448(c); return; }
    ARG(2) = *B(ARG(0) + 5) + 1u;
    ARG(1) = 0;
    *B(ARG(0) + 5) = (uint8_t)ARG(2);
    f_089D8C40(c);
    frame_out_tails448(c);
}

/* (obj, rec): when the rec's +2 has reached the obj's +120, +5 one up and 0x089D8C40 (obj, +138); else
 * 0x08821AA8 (0x20 frame). */
SFA_FUNC(089D44D4, reached_120_8c40_by_138) {
    c->r[29] -= 0x20;
    ARG(2) = *B(ARG(0) + 120);
    ARG(1) = (uint32_t)S16(ARG(1) + 2);
    ARG(1) = (int32_t)ARG(1) < (int32_t)ARG(2);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) != 0) { f_08821AA8(c); frame_out_tails448(c); return; }
    ARG(1) = *B(ARG(0) + 5) + 1u;
    ARG(2) = (uint32_t)S8(ARG(0) + 138) << 24;
    *B(ARG(0) + 5) = (uint8_t)ARG(1);
    ARG(1) = (uint32_t)((int32_t)ARG(2) >> 24) & 0xFFFF;
    f_089D8C40(c);
    frame_out_tails448(c);
}

/* (obj, k): step (+4) one up, 0x089DBF60, +92 = -+104, 0x089DC074 (obj, +116), then 0x089DA5DC (obj,
 * k) (s0, s1 kept, 0x20 frame). */
SFA_FUNC(089D9DE8, up_bf60_c074_a5dc) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 4);
    *W(c->r[29] + 20) = c->r[17];
    ARG(0) += 1;
    c->r[17] = c->r[5];
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; f_089DBF60(c);
    ARG(0) = *W(c->r[16] + 104);
    c->r[5] = c->r[16] + 0x58;
    ARG(0) = 0 - ARG(0);
    *W(c->r[5] + 4) = ARG(0);
    c->r[5] = *B(c->r[16] + 116);
    ARG(0) = c->r[16]; f_089DC074(c);
    ARG(0) = c->r[16]; c->r[5] = c->r[17]; f_089DA5DC(c);
    tail_s0_s1_tails448(c);
}



void f_08821044(Cpu *c);
void f_088215C4(Cpu *c);
void f_08821AA8(Cpu *c);
void f_089CEFC8(Cpu *c);
void f_089CF0A4(Cpu *c);
void f_089D8C40(Cpu *c);

static void frame_out_tails450(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails450(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails450(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj): 0x08821044; once y (+22) is not past its floor (+132) (compared as half-words), y the floor,
 * +5 one up and 0x089D8C40 (obj, 0); else 0x08821AA8 (0x20 frame). Three copies. */
static void f1044_land_8c40_0_at(Cpu *c, uint32_t b1, uint32_t b2, uint32_t b_else) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = b1; f_08821044(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    c->r[6] = ARG(0) & 0xFFFF;
    c->r[5] &= 0xFFFF;
    c->r[5] = (int32_t)c->r[6] < (int32_t)c->r[5];
    if (c->r[5] != 0) { ARG(0) = c->r[16]; c->r[31] = b_else; f_08821AA8(c); frame_s0_out_tails450(c); return; }
    c->r[5] = *B(c->r[16] + 5);
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    ARG(0) = c->r[5] + 1;
    *B(c->r[16] + 5) = (uint8_t)ARG(0);
    ARG(0) = c->r[16]; c->r[5] = 0; c->r[31] = b2; f_089D8C40(c);
    frame_s0_out_tails450(c);
}

/* (obj, rec): 0x089CEFC8 (obj, rec); when the rec's +2 has reached the obj's +80, +5 one up and
 * 0x089D8C40 (obj, 0x1B), else 0x08821AA8 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(089CFED0, efc8_reached_80_8c40_1b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = c->r[5];
    f_089CEFC8(c);
    ARG(0) = (uint32_t)S16(c->r[17] + 2);
    c->r[5] = (uint32_t)S8(c->r[16] + 80);
    ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (ARG(0) != 0) { ARG(0) = c->r[16]; f_08821AA8(c); }
    else {
        c->r[5] = *B(c->r[16] + 5);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 5) = (uint8_t)c->r[5];
        c->r[5] = 0x1B; f_089D8C40(c);
    }
    tail_s0_s1_tails450(c);
}

/* (obj, rec): when the rec's +2 has reached the obj's +120, +5 one up and +82 from +80; then 0x08821AA8
 * and 0x088215C4 (0x20 frame). */
SFA_FUNC(089D0ADC, reached_120_82_from_80) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 120);
    c->r[5] = (uint32_t)S16(c->r[5] + 2);
    c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = *B(c->r[16] + 5);
        c->r[5] = (uint32_t)S8(c->r[16] + 80) << 24;
        ARG(0) += 1;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
        ARG(0) = (uint32_t)((int32_t)c->r[5] >> 24);
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
    }
    ARG(0) = c->r[16]; f_08821AA8(c);
    ARG(0) = c->r[16]; f_088215C4(c);
    frame_s0_out_tails450(c);
}

SFA_FUNC(089D3A5C, f1044_land_8c40_0) { f1044_land_8c40_0_at(c, 0x089D3A70u, 0x089D3AA8u, 0x089D3AB8u); }

SFA_FUNC(089D41B8, f1044_land_8c40_0_b) { f1044_land_8c40_0_at(c, 0x089D41CCu, 0x089D4204u, 0x089D4214u); }

SFA_FUNC(089D4260, f1044_land_8c40_0_c) { f1044_land_8c40_0_at(c, 0x089D4274u, 0x089D42ACu, 0x089D42BCu); }

/* (obj): 0x08821044; once y (+22) is not past its floor (+132) (as half-words), y the floor, +5 one up
 * and 0x08821AA8; before that 0x08821AA8 only while its +77 is clear (0x20 frame). */
SFA_FUNC(089D18C0, f1044_land_or_1aa8_by_77) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08821044(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    c->r[6] = ARG(0) & 0xFFFF;
    c->r[5] &= 0xFFFF;
    c->r[5] = (int32_t)c->r[6] < (int32_t)c->r[5];
    if (c->r[5] == 0) {
        c->r[5] = *B(c->r[16] + 5);
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        ARG(0) = c->r[5] + 1;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; f_08821AA8(c);
    } else {
        ARG(0) = (uint32_t)S8(c->r[16] + 77);
        if (ARG(0) == 0) { ARG(0) = c->r[16]; f_08821AA8(c); }
    }
    frame_s0_out_tails450(c);
}

/* (obj): y (+20) by +100 and 0x089CF0A4; unless its +78 is set, +5 one up, +100 from +96 and +88 =
 * -+96; then 0x08821AA8 (0x20 frame). */
SFA_FUNC(089D1A64, fall_f0a4_unless_78) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *W(c->r[16] + 20);
    c->r[6] = *W(c->r[16] + 100);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] += c->r[6];
    *W(c->r[16] + 20) = c->r[5];
    f_089CF0A4(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 78);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 5);
        c->r[5] = *W(c->r[16] + 96);
        ARG(0) += 1;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
        *W(c->r[16] + 100) = c->r[5];
        ARG(0) = 0 - c->r[5];
        c->r[5] = c->r[16] + 0x58;
        *W(c->r[5]) = ARG(0);
    }
    ARG(0) = c->r[16]; f_08821AA8(c);
    frame_s0_out_tails450(c);
}

/* (obj, rec): when the rec's +2 has reached the obj's +120, +5 one up, +132 from y (+22), +127 and +121
 * cleared and 0x089D8C40 (obj, 0x1A); else 0x08821AA8 (0x20 frame). */
SFA_FUNC(089D2580, reached_120_8c40_1a_b) {
    c->r[29] -= 0x20;
    ARG(2) = *B(ARG(0) + 120);
    ARG(1) = (uint32_t)S16(ARG(1) + 2);
    ARG(1) = (int32_t)ARG(1) < (int32_t)ARG(2);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) != 0) { f_08821AA8(c); frame_out_tails450(c); return; }
    ARG(1) = *B(ARG(0) + 5);
    ARG(2) = (uint32_t)S16(ARG(0) + 22);
    ARG(1) += 1;
    *B(ARG(0) + 5) = (uint8_t)ARG(1);
    *H(ARG(0) + 132) = (uint16_t)ARG(2);
    *B(ARG(0) + 127) = 0;
    *B(ARG(0) + 121) = 0;
    ARG(1) = 0x1A; f_089D8C40(c);
    frame_out_tails450(c);
}

/* (obj, rec): x (+16) by +96; when the rec's +2 has reached the obj's +80, +5 one up, turned round
 * (+11) and 0x089D8C40 (obj, 0); else 0x08821AA8 (0x20 frame). */
SFA_FUNC(089D43A4, slide_reached_80_turn_8c40) {
    c->r[29] -= 0x20;
    ARG(2) = *W(ARG(0) + 16);
    ARG(3) = *W(ARG(0) + 96);
    c->r[8] = (uint32_t)S8(ARG(0) + 80);
    ARG(2) += ARG(3);
    *W(ARG(0) + 16) = ARG(2);
    ARG(1) = (uint32_t)S16(ARG(1) + 2);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = (int32_t)ARG(1) < (int32_t)c->r[8];
    if (ARG(1) != 0) { f_08821AA8(c); frame_out_tails450(c); return; }
    ARG(1) = *B(ARG(0) + 5);
    ARG(2) = *B(ARG(0) + 11);
    ARG(1) += 1;
    *B(ARG(0) + 5) = (uint8_t)ARG(1);
    ARG(1) = ARG(2) ^ 1;
    *B(ARG(0) + 11) = (uint8_t)ARG(1);
    ARG(1) = 0; f_089D8C40(c);
    frame_out_tails450(c);
}



void f_08821044(Cpu *c);
void f_088215C4(Cpu *c);
void f_08821AA8(Cpu *c);
void f_089CF0A4(Cpu *c);
void f_089D8C40(Cpu *c);
void f_089DA5DC(Cpu *c);
void f_089DC074(Cpu *c);

static void frame_out_tails451(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails451(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails451(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj): its count at +82 one down; once below zero its step (+4) = 2; otherwise it blinks (+1 flipped)
 * and, while shown, 0x08821AA8 and 0x088215C4 (0x20 frame). */
SFA_FUNC(089D038C, count_82_blink_aa8) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S16(ARG(0) + 82) - 1;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[6] = c->r[5] << 16;
    *H(ARG(0) + 82) = (uint16_t)c->r[5];
    ARG(0) = (uint32_t)((int32_t)c->r[6] >> 16);
    *W(c->r[29] + 20) = c->r[31];
    int done = (int32_t)ARG(0) < 0;
    ARG(0) = 2;
    if (done) { *B(c->r[16] + 4) = 2; frame_s0_out_tails451(c); return; }
    ARG(0) = *B(c->r[16] + 1) ^ 1u;
    *B(c->r[16] + 1) = (uint8_t)ARG(0);
    ARG(0) = *B(c->r[16] + 1);
    if (ARG(0) != 0) {
        ARG(0) = c->r[16]; f_08821AA8(c);
        ARG(0) = c->r[16]; f_088215C4(c);
    }
    frame_s0_out_tails451(c);
}

/* (obj, rec): 0x08821AA8 while the rec's +2 is below its +120; then +5 one up, its floor (+132) its y
 * (+22), +88 from +100 and 0x089D8C40 (obj, 0x1F) (0x20 frame). */
SFA_FUNC(089D181C, wait_120_then_8c40_1f) {
    c->r[29] -= 0x20;
    ARG(2) = *B(ARG(0) + 120);
    ARG(1) = (uint32_t)S16(ARG(1) + 2);
    ARG(1) = (int32_t)ARG(1) < (int32_t)ARG(2);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) != 0) { f_08821AA8(c); frame_out_tails451(c); return; }
    ARG(1) = *B(ARG(0) + 5) + 1u;
    ARG(2) = (uint32_t)S16(ARG(0) + 22);
    *B(ARG(0) + 5) = (uint8_t)ARG(1);
    ARG(1) = *W(ARG(0) + 100);
    *H(ARG(0) + 132) = (uint16_t)ARG(2);
    ARG(2) = ARG(0) + 0x58;
    *W(ARG(2)) = ARG(1);
    ARG(1) = 0x1F; f_089D8C40(c);
    frame_out_tails451(c);
}

/* (obj): 0x08821044 and 0x089CF0A4; while its +78 is clear, +5 one up, +82 = 0x100 and its speeds set
 * (+100 0x6000, +108 -0x200, +88 -0x6000); then 0x08821AA8 (0x20 frame). */
SFA_FUNC(089D1B84, f1044_f0a4_set_speeds_aa8) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08821044(c);
    ARG(0) = c->r[16]; f_089CF0A4(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 78);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 5) + 1u;
        c->r[5] = 0x100;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
        ARG(0) = 0x6000;
        *H(c->r[16] + 82) = 0x100;
        c->r[5] = 0xFFFFFE00u;
        *W(c->r[16] + 100) = 0x6000;
        *W(c->r[16] + 108) = 0xFFFFFE00u;
        ARG(0) = 0xFFFFA000u;
        c->r[5] = c->r[16] + 0x58;
        *W(c->r[5]) = ARG(0);
    }
    ARG(0) = c->r[16]; f_08821AA8(c);
    frame_s0_out_tails451(c);
}

/* (obj): x (+16) by +96; once x (+18) reaches +112 its way (+11), +5 one up and 0x089D8C40 (obj, 0x1B);
 * else 0x08821AA8 (0x20 frame). */
SFA_FUNC(089D25EC, slide_to_112_8c40_1b) {
    c->r[29] -= 0x20;
    ARG(1) = *W(ARG(0) + 16);
    ARG(2) = *W(ARG(0) + 96);
    ARG(3) = *B(ARG(0) + 11);
    ARG(1) += ARG(2);
    *W(ARG(0) + 16) = ARG(1);
    ARG(2) = (uint32_t)S16(ARG(0) + 112);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = (uint32_t)S16(ARG(0) + 18);
    if (ARG(3) != 0) ARG(2) = (int32_t)ARG(1) < (int32_t)ARG(2);
    else ARG(2) = (int32_t)ARG(2) < (int32_t)ARG(1);
    if (ARG(2) != 0) { f_08821AA8(c); frame_out_tails451(c); return; }
    ARG(2) = *B(ARG(0) + 5) + 1u;
    ARG(1) = 0x1B;
    *B(ARG(0) + 5) = (uint8_t)ARG(2);
    f_089D8C40(c);
    frame_out_tails451(c);
}

/* (obj): 0x08821044; once y (+22) is not past its floor (+132) (as half-words), it lands there (+20
 * cleared), +5 one up and 0x089D8C40 (obj, 0x13); else 0x08821AA8 (0x20 frame). */
SFA_FUNC(089D2BAC, f1044_land_8c40_13) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08821044(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    c->r[6] = ARG(0) & 0xFFFF;
    c->r[5] &= 0xFFFF;
    c->r[5] = (int32_t)c->r[6] < (int32_t)c->r[5];
    if (c->r[5] == 0) {
        c->r[5] = *B(c->r[16] + 5);
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        ARG(0) = c->r[5] + 1;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
        *H(c->r[16] + 20) = 0;
        ARG(0) = c->r[16]; c->r[5] = 0x13; f_089D8C40(c);
    } else {
        ARG(0) = c->r[16]; f_08821AA8(c);
    }
    frame_s0_out_tails451(c);
}

/* (obj): 0x08821044; once y (+22) is not past its floor (+132) (as half-words), +5 one up, +82 = 3 and
 * 0x089D8C40 (obj, 0); else 0x08821AA8 (0x20 frame). */
SFA_FUNC(089D3980, f1044_floor_8c40_0) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08821044(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132) & 0xFFFF;
    c->r[5] = (uint32_t)S16(c->r[16] + 22) & 0xFFFF;
    ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 5) + 1u;
        c->r[5] = 3;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
        *H(c->r[16] + 82) = 3;
        ARG(0) = c->r[16]; c->r[5] = 0; f_089D8C40(c);
    } else {
        ARG(0) = c->r[16]; f_08821AA8(c);
    }
    frame_s0_out_tails451(c);
}

/* (obj, k): step (+4) one up, +38 and +14 cleared, at (0xC0, 0x20), 0x089DC074 (obj, its +116), then
 * 0x089DA5DC (obj, k) (s0, s1 kept, 0x20 frame). */
SFA_FUNC(089DA108, place_c0_20_c074_a5dc) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 4) + 1u;
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    *H(c->r[16] + 38) = 0;
    ARG(0) = 0xC0;
    *B(c->r[16] + 14) = 0;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = c->r[5];
    *H(c->r[16] + 18) = 0xC0;
    c->r[5] = 0x20;
    c->r[6] = *B(c->r[16] + 116);
    *H(c->r[16] + 22) = 0x20;
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; c->r[5] = c->r[6]; f_089DC074(c);
    ARG(0) = c->r[16]; c->r[5] = c->r[17]; f_089DA5DC(c);
    tail_s0_s1_tails451(c);
}



void f_08821044(Cpu *c);
void f_088215C4(Cpu *c);
void f_08821AA8(Cpu *c);
void f_088B53F4(Cpu *c);
void f_088B544C(Cpu *c);
void f_088BAC18(Cpu *c);
void f_089D8C40(Cpu *c);

static void frame_out_tails453(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails453(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails453(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj): 0x08821044; once y (+22) is not past its floor (+132) (as half-words), it lands there (+20
 * cleared), +5 one up and 0x089D8C40 (obj, k), else 0x08821AA8; then 0x088215C4 (0x20 frame). Three
 * copies. */
static void f1044_land_8c40_15c4_at(Cpu *c, uint32_t k, const uint32_t *b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = b[0]; f_08821044(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    c->r[6] = ARG(0) & 0xFFFF;
    c->r[5] &= 0xFFFF;
    c->r[5] = (int32_t)c->r[6] < (int32_t)c->r[5];
    if (c->r[5] == 0) {
        c->r[5] = *B(c->r[16] + 5);
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        ARG(0) = c->r[5] + 1;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
        *H(c->r[16] + 20) = 0;
        ARG(0) = c->r[16]; c->r[5] = k; c->r[31] = b[1]; f_089D8C40(c);
    } else {
        ARG(0) = c->r[16]; c->r[31] = b[2]; f_08821AA8(c);
    }
    ARG(0) = c->r[16]; c->r[31] = b[3]; f_088215C4(c);
    frame_s0_out_tails453(c);
}

/* (obj, rec): 0x08821AA8 while the rec's +2 is below its +80; then +5 one up, it turns round (+11
 * flipped, +96 negated when it now faces left) and 0x089D8C40 (obj, 0x20) (0x20 frame). */
SFA_FUNC(089D0788, wait_80_turn_8c40_20) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S16(ARG(1) + 2);
    ARG(2) = (uint32_t)S8(ARG(0) + 80);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = (int32_t)ARG(1) < (int32_t)ARG(2);
    if (ARG(1) != 0) { f_08821AA8(c); frame_out_tails453(c); return; }
    ARG(1) = *B(ARG(0) + 5) + 1u;
    ARG(2) = *B(ARG(0) + 11) ^ 1u;
    *B(ARG(0) + 5) = (uint8_t)ARG(1);
    *B(ARG(0) + 11) = (uint8_t)ARG(2);
    ARG(1) = *B(ARG(0) + 11);
    if (ARG(1) == 0) {
        ARG(1) = 0 - *W(ARG(0) + 96);
        *W(ARG(0) + 96) = ARG(1);
    }
    ARG(1) = 0x20; f_089D8C40(c);
    frame_out_tails453(c);
}

/* (obj, rec): 0x08821AA8 while the rec's +2 is below its +120; then +5 one up, +83 = 4, +82 = 1 and
 * 0x089D8C40 (obj, 0) (0x20 frame). */
SFA_FUNC(089D4804, wait_120_then_82_8c40_0) {
    c->r[29] -= 0x20;
    ARG(2) = *B(ARG(0) + 120);
    ARG(1) = (uint32_t)S16(ARG(1) + 2);
    ARG(1) = (int32_t)ARG(1) < (int32_t)ARG(2);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) != 0) { f_08821AA8(c); frame_out_tails453(c); return; }
    ARG(1) = *B(ARG(0) + 5) + 1u;
    ARG(2) = ARG(0) + 0x52;
    *B(ARG(0) + 5) = (uint8_t)ARG(1);
    ARG(1) = 4;
    ARG(3) = ARG(2) + 1;
    *B(ARG(3)) = 4;
    ARG(1) = 1;
    *B(ARG(2)) = 1;
    ARG(1) = 0; f_089D8C40(c);
    frame_out_tails453(c);
}

SFA_FUNC(089D2C74, f1044_land_8c40_13_15c4) {
    static const uint32_t b[4] = { 0x089D2C88u, 0x089D2CC4u, 0x089D2CD4u, 0x089D2CDCu };
    f1044_land_8c40_15c4_at(c, 0x13, b);
}

/* (obj): step (+4) one up and its picture set (+148 cleared, +86 = 10, +9 = 3, +38 and +11..+15
 * cleared, +24 = 7), then 0x088B53F4 and 0x088B544C (0x20 frame). */
SFA_FUNC(088B46D4, set_picture_a_53f4_544c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 4) + 1u;
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    ARG(0) = 0xA;
    *W(c->r[16] + 148) = 0;
    c->r[6] = 3;
    *H(c->r[16] + 86) = 0xA;
    c->r[5] = 0;
    *B(c->r[16] + 9) = 3;
    *H(c->r[16] + 38) = 0;
    for (int k = 15; k >= 12; k--) *B(c->r[16] + k) = 0;
    ARG(0) = 7;
    *B(c->r[16] + 11) = 0;
    *H(c->r[16] + 24) = 7;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; f_088B53F4(c);
    ARG(0) = c->r[16]; f_088B544C(c);
    frame_s0_out_tails453(c);
}

/* (obj): 0x088BAC18; +6 the half-word for its record's (+124) +13 at 0x08A3CAD4; then, unless the
 * half-word at 0x08E75916 is 3, +136 = 0xFF when the record's +12 is set (s0, s1 kept, 0x20 frame). */
SFA_FUNC(088CFA24, ac18_6_by_record_13) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 124); f_088BAC18(c);
    ARG(0) = (uint32_t)S8(c->r[17] + 13);
    c->r[5] = 0x08A3CAD4u;
    ARG(0) = ARG(0) + ARG(0) + c->r[5];
    ARG(0) = *H(ARG(0));
    c->r[5] = 0x08E70000u;
    *H(c->r[16] + 6) = (uint16_t)ARG(0);
    ARG(0) = c->r[5] + 0x5910;
    ARG(0) = *H(ARG(0) + 6);
    c->r[5] = 3;
    if (ARG(0) != 3) {
        ARG(0) = (uint32_t)S8(c->r[17] + 12);
        int clear = ARG(0) == 0;
        ARG(0) = 0xFF;
        if (!clear) *B(c->r[16] + 136) = 0xFF;
    }
    tail_s0_s1_tails453(c);
}



void f_08821AA8(Cpu *c);
void f_089D8C40(Cpu *c);

static void frame_out_tails454(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

/* (obj): +78 the mask of which of +80, +136, +137, +138 are set (bits 0..3), each copied to +139..+142. */
SFA_FUNC(089CD408, mask_78_from_80_136_138) {
    ARG(1) = (uint32_t)S8(ARG(0) + 80);
    *B(ARG(0) + 78) = 0;
    *B(ARG(0) + 139) = (uint8_t)ARG(1);
    if (ARG(1) != 0) { ARG(1) = (uint32_t)S8(ARG(0) + 78) | 1; *B(ARG(0) + 78) = (uint8_t)ARG(1); }
    static const uint8_t src[3] = { 136, 137, 138 };
    for (int i = 0; i < 3; i++) {
        ARG(1) = (uint32_t)S8(ARG(0) + src[i]);
        *B(ARG(0) + 140 + i) = (uint8_t)ARG(1);
        if (ARG(1) != 0) { ARG(1) = (uint32_t)S8(ARG(0) + 78) | (2u << i); *B(ARG(0) + 78) = (uint8_t)ARG(1); }
    }
}

/* (obj, rec): 0x08821AA8 while the rec's +2 is below its +136; then +5 one up, +78 = 1, its speeds set
 * (+96 -0x80000, +104 0x800, +108 and +100 0), x (+18) 0x1D0 and 0x089D8C40 (obj, 6) (0x20 frame). */
SFA_FUNC(089D1CA4, wait_136_slide_in_8c40_6) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S16(ARG(1) + 2);
    ARG(2) = (uint32_t)S8(ARG(0) + 136);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = (int32_t)ARG(1) < (int32_t)ARG(2);
    if (ARG(1) != 0) { f_08821AA8(c); frame_out_tails454(c); return; }
    ARG(1) = *B(ARG(0) + 5) + 1u;
    ARG(2) = 1;
    *B(ARG(0) + 5) = (uint8_t)ARG(1);
    *B(ARG(0) + 78) = 1;
    ARG(1) = 0xFFF80000u;
    ARG(2) = 0x800;
    *W(ARG(0) + 96) = 0xFFF80000u;
    *W(ARG(0) + 104) = 0x800;
    *W(ARG(0) + 108) = 0;
    ARG(1) = 0x1D0;
    *W(ARG(0) + 100) = 0;
    *H(ARG(0) + 18) = 0x1D0;
    ARG(1) = 6; f_089D8C40(c);
    frame_out_tails454(c);
}



void f_088B53F4(Cpu *c);
void f_088B544C(Cpu *c);
void f_088B54FC(Cpu *c);

static void tail_s0_s1_tails455(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj): its count at +112 one down; once below zero, +108 the half-word for its +141 at 0x08A25B80,
 * +141 one up and +112 the byte for the old +141 at 0x08A25B88; when that is below zero too, +129 one
 * up, +141 cleared and +112 = 3. */
SFA_FUNC(0888829C, count_112_next_by_5b80) {
    ARG(1) = *W(ARG(0) + 112) - 1;
    *W(ARG(0) + 112) = ARG(1);
    if ((int32_t)ARG(1) >= 0) return;
    ARG(1) = *B(ARG(0) + 141);
    ARG(2) = 0x08A25B80u;
    ARG(1) = ARG(1) + ARG(1) + ARG(2);
    ARG(2) = ARG(0) + 1;
    ARG(1) = (uint32_t)S16(ARG(1));
    ARG(3) = *B(ARG(2) + 140);
    *W(ARG(0) + 108) = ARG(1);
    ARG(1) = ARG(3) + 1;
    *B(ARG(2) + 140) = (uint8_t)ARG(1);
    ARG(1) = 0x08A25B88u;
    ARG(1) = ARG(3) + ARG(1);
    ARG(1) = (uint32_t)S8(ARG(1));
    *W(ARG(0) + 112) = ARG(1);
    if ((int32_t)ARG(1) >= 0) return;
    ARG(1) = *B(ARG(0) + 129) + 1u;
    *B(ARG(0) + 129) = (uint8_t)ARG(1);
    *B(ARG(0) + 141) = 0;
    *W(ARG(0) + 112) = 3;
}

/* (obj): 0x088B54FC, step (+4) one up and its picture set (+148 cleared, +86 = 10, +9 from its +78,
 * +38 and +11..+14 cleared, +24 = 7), then 0x088B53F4 and 0x088B544C (s0, s1 kept, 0x20 frame). */
SFA_FUNC(088B3F5C, f54fc_set_picture_53f4_544c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = 0; f_088B54FC(c);
    ARG(0) = *B(c->r[16] + 4) + 1u;
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    *W(c->r[16] + 148) = 0;
    c->r[5] = 0xA;
    ARG(0) = (uint32_t)S8(c->r[16] + 78);
    *H(c->r[16] + 86) = 0xA;
    *B(c->r[16] + 9) = (uint8_t)ARG(0);
    *H(c->r[16] + 38) = 0;
    for (int k = 14; k >= 12; k--) *B(c->r[16] + k) = 0;
    ARG(0) = 7;
    *B(c->r[16] + 11) = 0;
    *H(c->r[16] + 24) = 7;
    ARG(0) = c->r[16]; f_088B53F4(c);
    ARG(0) = c->r[16]; f_088B544C(c);
    tail_s0_s1_tails455(c);
}



void f_08821AA8(Cpu *c);
void f_08823338(Cpu *c);
void f_089D8C40(Cpu *c);

static void frame_out_tails456(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails456(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj, rec): its step (+4) = 2 once the rec's +2 reaches its +119; until then the handler a table
 * holds for its +5, called with (obj, rec) (0x20 frame). Three copies. */
static void until_119_step_5_at(Cpu *c, uint32_t table, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 119);
    c->r[7] = c->r[5];
    c->r[5] = (uint32_t)S16(c->r[7] + 2);
    c->r[6] = (int32_t)c->r[5] < (int32_t)c->r[6];
    c->r[5] = ARG(0);
    *W(c->r[29] + 16) = c->r[31];
    ARG(0) = c->r[7];
    if (c->r[6] == 0) { ARG(0) = 2; *B(c->r[5] + 4) = 2; frame_out_tails456(c); return; }
    c->r[6] = ARG(0);
    ARG(0) = *B(c->r[5] + 5);
    c->r[7] = table;
    ARG(0) = (ARG(0) << 2) + c->r[7];
    c->r[7] = *W(ARG(0));
    ARG(0) = c->r[5];
    c->r[5] = c->r[6]; c->r[31] = back; rt_call_indirect(c, c->r[7]);
    frame_out_tails456(c);
}

/* (obj): +82 cleared; when its +117 is set, a new object 0x08823338 (0xD, 4) owned by it (+124) with
 * +6 cleared, +28 from its +137, +10 its y (+22) + 0x100, +14 = 0x180 and +26 = 16 (0x20 frame). */
SFA_FUNC(089CD34C, by_117_spawn_d_4) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 117);
    *H(ARG(0) + 82) = 0;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = 0xD;
        c->r[5] = 4; f_08823338(c);
        ARG(0) = c->r[2];
        if (ARG(0) != 0) {
            c->r[5] = (uint32_t)S8(c->r[16] + 137);
            *H(ARG(0) + 6) = 0;
            *H(ARG(0) + 28) = (uint16_t)c->r[5];
            c->r[5] = (uint32_t)S16(c->r[16] + 22);
            c->r[6] = 0x180;
            c->r[5] += 0x100;
            *H(ARG(0) + 10) = (uint16_t)c->r[5];
            c->r[5] = 0x10;
            *H(ARG(0) + 14) = 0x180;
            *H(ARG(0) + 26) = 0x10;
            *W(ARG(0) + 124) = c->r[16];
        }
    }
    frame_s0_out_tails456(c);
}

SFA_FUNC(089D0A64, until_119_step_5_6554) { until_119_step_5_at(c, 0x08AB6554u, 0x089D0ABCu); }

/* (obj): it blinks between pictures +137 and +138 (+13) by bit 1 of its count at +82; the count one
 * down, and at zero +5 one up, +13 from +137 and 0x089D8C40 (obj, 0); else 0x08821AA8 (0x20 frame). */
SFA_FUNC(089D1260, blink_13_count_82_8c40) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S16(ARG(0) + 82);
    *W(c->r[29] + 16) = c->r[31];
    ARG(2) = ARG(1) & 2;
    ARG(2) = ARG(2) != 0 ? (uint32_t)S8(ARG(0) + 138) : (uint32_t)S8(ARG(0) + 137);
    *B(ARG(0) + 13) = (uint8_t)ARG(2);
    ARG(1) -= 1;
    ARG(2) = ARG(1) << 16;
    *H(ARG(0) + 82) = (uint16_t)ARG(1);
    ARG(1) = (uint32_t)((int32_t)ARG(2) >> 16);
    if (ARG(1) != 0) { f_08821AA8(c); frame_out_tails456(c); return; }
    ARG(1) = *B(ARG(0) + 5) + 1u;
    ARG(2) = (uint32_t)S8(ARG(0) + 137);
    *B(ARG(0) + 5) = (uint8_t)ARG(1);
    *B(ARG(0) + 13) = (uint8_t)ARG(2);
    ARG(1) = 0; f_089D8C40(c);
    frame_out_tails456(c);
}

/* (obj): y (+20) by +100 and +100 by +108; once y (+22) is not past its floor (+132) (as half-words), y
 * set to it, +5 one up and 0x08821AA8; otherwise 0x08821AA8 unless its +77 is set (0x20 frame). */
SFA_FUNC(089D27F0, fall_to_floor_aa8) {
    c->r[29] -= 0x20;
    ARG(1) = *W(ARG(0) + 20);
    ARG(2) = *W(ARG(0) + 100);
    ARG(3) = *W(ARG(0) + 108);
    ARG(1) += ARG(2);
    *W(ARG(0) + 20) = ARG(1);
    ARG(1) = (uint32_t)S16(ARG(0) + 132);
    ARG(2) += ARG(3);
    ARG(3) = (uint32_t)S16(ARG(0) + 22);
    *W(ARG(0) + 100) = ARG(2);
    ARG(2) = ARG(1) & 0xFFFF;
    ARG(3) &= 0xFFFF;
    ARG(2) = (int32_t)ARG(2) < (int32_t)ARG(3);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(2) != 0) {
        ARG(1) = (uint32_t)S8(ARG(0) + 77);
        if (ARG(1) == 0) { f_08821AA8(c); }
        frame_out_tails456(c);
        return;
    }
    ARG(2) = *B(ARG(0) + 5);
    *H(ARG(0) + 22) = (uint16_t)ARG(1);
    ARG(1) = ARG(2) + 1;
    *B(ARG(0) + 5) = (uint8_t)ARG(1); f_08821AA8(c);
    frame_out_tails456(c);
}

/* (obj): x (+16) by +96; once x (+18) reaches its bound (+114 facing right, +112 facing left), it is set
 * there, +5 one up and it turns round (+11 flipped, +96 negated); then 0x08821AA8 (0x20 frame). */
SFA_FUNC(089D2E2C, pace_between_112_114) {
    c->r[29] -= 0x20;
    ARG(1) = *W(ARG(0) + 16);
    ARG(3) = *W(ARG(0) + 96);
    ARG(2) = *B(ARG(0) + 11);
    ARG(1) += ARG(3);
    *W(ARG(0) + 16) = ARG(1);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = (uint32_t)S16(ARG(0) + 18);
    if (ARG(2) != 0) {
        c->r[8] = (uint32_t)S16(ARG(0) + 114);
        ARG(1) = (int32_t)ARG(1) < (int32_t)c->r[8];
    } else {
        c->r[8] = (uint32_t)S16(ARG(0) + 112);
        ARG(1) = (int32_t)c->r[8] < (int32_t)ARG(1);
    }
    if (ARG(1) == 0) {
        ARG(1) = *B(ARG(0) + 5);
        ARG(2) ^= 1;
        ARG(1) += 1;
        *B(ARG(0) + 5) = (uint8_t)ARG(1);
        *H(ARG(0) + 18) = (uint16_t)c->r[8];
        ARG(1) = 0 - ARG(3);
        *B(ARG(0) + 11) = (uint8_t)ARG(2);
        *W(ARG(0) + 96) = ARG(1);
    }
    f_08821AA8(c);
    frame_out_tails456(c);
}



void f_08821AA8(Cpu *c);
void f_089CEFC8(Cpu *c);
void f_089CF0A4(Cpu *c);
void f_089D8C40(Cpu *c);

static void frame_out_tails457(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails457(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails457(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj): x (+16) by +96; once x (+18) reaches its bound (+114 facing right, +112 facing left), it is
 * set there, +5 one up, it turns round (+11 flipped) and 0x089D8C40 (obj, k); else 0x08821AA8 (0x20
 * frame). Two copies. */
static void pace_to_bound_8c40_at(Cpu *c, uint32_t k, uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 16);
    c->r[7] = *W(ARG(0) + 96);
    c->r[6] = *B(ARG(0) + 11);
    c->r[5] += c->r[7];
    *W(ARG(0) + 16) = c->r[5];
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = (uint32_t)S16(ARG(0) + 18);
    if (c->r[6] != 0) {
        c->r[7] = (uint32_t)S16(ARG(0) + 114);
        c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[7];
    } else {
        c->r[7] = (uint32_t)S16(ARG(0) + 112);
        c->r[5] = (int32_t)c->r[7] < (int32_t)c->r[5];
    }
    if (c->r[5] != 0) { c->r[31] = b2; f_08821AA8(c); frame_out_tails457(c); return; }
    c->r[5] = *B(ARG(0) + 5);
    c->r[6] ^= 1;
    c->r[5] += 1;
    *B(ARG(0) + 5) = (uint8_t)c->r[5];
    *H(ARG(0) + 18) = (uint16_t)c->r[7];
    *B(ARG(0) + 11) = (uint8_t)c->r[6];
    c->r[5] = k; c->r[31] = b1; f_089D8C40(c);
    frame_out_tails457(c);
}

/* (obj, rec): 0x089CEFC8; once the rec's +2 reaches its +120, +5 one up, +100 = +112 << 8 and +108 =
 * +114 << 8; then 0x08821AA8 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(089D04AC, efc8_at_120_speeds_from_112) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = c->r[5]; f_089CEFC8(c);
    ARG(0) = *B(c->r[16] + 120);
    c->r[5] = (uint32_t)S16(c->r[17] + 2);
    ARG(0) = (int32_t)c->r[5] < (int32_t)ARG(0);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 5);
        c->r[5] = (uint32_t)S16(c->r[16] + 112);
        ARG(0) += 1;
        c->r[6] = (uint32_t)S16(c->r[16] + 114);
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
        ARG(0) = c->r[5] << 8;
        *W(c->r[16] + 100) = ARG(0);
        ARG(0) = c->r[6] << 8;
        *W(c->r[16] + 108) = ARG(0);
    }
    ARG(0) = c->r[16]; f_08821AA8(c);
    tail_s0_s1_tails457(c);
}

/* (obj): y (+20) by +100 and 0x089CF0A4; unless its +78 is set, +5 one up and its speeds swap round
 * (+100 from +96, +108 from +104, +96 and +104 cleared, +88 the negated new +100); then 0x08821AA8
 * (0x20 frame). */
SFA_FUNC(089D0628, rise_f0a4_swap_speeds) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *W(c->r[16] + 20);
    c->r[6] = *W(c->r[16] + 100);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] += c->r[6];
    *W(c->r[16] + 20) = c->r[5]; f_089CF0A4(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 78);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 5);
        c->r[5] = *W(c->r[16] + 96);
        ARG(0) += 1;
        *W(c->r[16] + 100) = c->r[5];
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
        ARG(0) = *W(c->r[16] + 104);
        c->r[5] = *W(c->r[16] + 100);
        *W(c->r[16] + 108) = ARG(0);
        *W(c->r[16] + 104) = 0;
        ARG(0) = 0 - c->r[5];
        *W(c->r[16] + 96) = 0;
        c->r[5] = c->r[16] + 0x58;
        *W(c->r[5]) = ARG(0);
    }
    ARG(0) = c->r[16]; f_08821AA8(c);
    frame_s0_out_tails457(c);
}

SFA_FUNC(089D2EA0, pace_to_bound_8c40_1f) { pace_to_bound_8c40_at(c, 0x1F, 0x089D2F00u, 0x089D2F14u); }

SFA_FUNC(089D2FF8, pace_to_bound_8c40_1c) { pace_to_bound_8c40_at(c, 0x1C, 0x089D3058u, 0x089D306Cu); }

/* (obj): its count at +83 one down; once below zero it restarts at 4, +82 one up and 0x089D8C40 (obj,
 * 0); else 0x08821AA8 (0x20 frame). */
SFA_FUNC(089D4878, count_83_flip_82_8c40) {
    c->r[29] -= 0x20;
    ARG(2) = ARG(0) + 0x52;
    ARG(1) = ARG(2) + 1;
    ARG(3) = (uint32_t)S8(ARG(1)) - 1;
    c->r[8] = ARG(3) << 24;
    *B(ARG(1)) = (uint8_t)ARG(3);
    ARG(3) = (uint32_t)((int32_t)c->r[8] >> 24);
    *W(c->r[29] + 16) = c->r[31];
    int run = (int32_t)ARG(3) >= 0;
    ARG(3) = 4;
    if (run) { f_08821AA8(c); frame_out_tails457(c); return; }
    *B(ARG(1)) = 4;
    ARG(1) = (uint32_t)S8(ARG(2)) + 1;
    *B(ARG(2)) = (uint8_t)ARG(1);
    ARG(1) = *B(ARG(2)) & 1;
    if (ARG(1) != 0) { ARG(1) = 0; f_089D8C40(c); }
    else { ARG(1) = 0; f_089D8C40(c); }
    frame_out_tails457(c);
}



void f_08821AA8(Cpu *c);

static void frame_out_tails458(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

/* (obj): once +96 is below zero, +5 one up; until then y (+20) by +100, +100 by +108, x (+16) by +96 its
 * way (+11) and +96 by +104; then 0x08821AA8 (0x20 frame). */
SFA_FUNC(089D2774, drift_until_96_back) {
    c->r[29] -= 0x20;
    ARG(1) = *W(ARG(0) + 96);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)ARG(1) < 0) {
        ARG(1) = *B(ARG(0) + 5) + 1u;
        *B(ARG(0) + 5) = (uint8_t)ARG(1);
    } else {
        ARG(2) = *W(ARG(0) + 20);
        ARG(3) = *W(ARG(0) + 100);
        c->r[8] = *W(ARG(0) + 108);
        ARG(2) += ARG(3);
        *W(ARG(0) + 20) = ARG(2);
        ARG(2) = ARG(3) + c->r[8];
        ARG(3) = *B(ARG(0) + 11);
        *W(ARG(0) + 100) = ARG(2);
        ARG(2) = *W(ARG(0) + 16);
        ARG(2) = ARG(3) != 0 ? ARG(2) + ARG(1) : ARG(2) - ARG(1);
        *W(ARG(0) + 16) = ARG(2);
        ARG(2) = *W(ARG(0) + 104);
        ARG(1) += ARG(2);
        *W(ARG(0) + 96) = ARG(1);
    }
    f_08821AA8(c);
    frame_out_tails458(c);
}



void f_08821044(Cpu *c);
void f_088215C4(Cpu *c);
void f_08821AA8(Cpu *c);
void f_089D8C40(Cpu *c);

static void frame_s0_out_tails459(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): 0x08821044; once y (+22) is down to its floor (+132, as unsigned halves), +5 one up, +82 =
 * 0x40 and 0x089D8C40 (obj, 0x2B, or 0x26 when its +73 is 0x1E); before that 0x08821AA8; then
 * 0x088215C4 (s0 kept, 0x20 frame). */
SFA_FUNC(089D0C5C, f1044_land_8c40_2b_or_26) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08821044(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132) & 0xFFFF;
    c->r[5] = (uint32_t)S16(c->r[16] + 22) & 0xFFFF;
    ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (ARG(0) != 0) {
        ARG(0) = c->r[16]; f_08821AA8(c);
    } else {
        ARG(0) = *B(c->r[16] + 5);
        c->r[5] = 0x40;
        ARG(0) += 1;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
        *H(c->r[16] + 82) = 0x40;
        c->r[5] = (uint32_t)S8(c->r[16] + 73);
        ARG(0) = 0x2B;
        c->r[6] = 0x1E;
        if (c->r[5] == c->r[6]) ARG(0) = 0x26;
        c->r[5] = ARG(0);
        ARG(0) = c->r[16]; f_089D8C40(c);
    }
    ARG(0) = c->r[16]; f_088215C4(c);
    frame_s0_out_tails459(c);
}



void f_088215C4(Cpu *c);
void f_08821AA8(Cpu *c);
void f_089D8C40(Cpu *c);

static void frame_out_tails460(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails460(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj, rec): once the rec's +2 reaches the obj's +120, +5 one up, it turns round (+11; +96 negated when
 * it now faces left) and 0x089D8C40 (obj, +138); before that 0x08821AA8 (0x20 frame). */
SFA_FUNC(089CFCE4, by_120_turn_8c40_138) {
    c->r[29] -= 0x20;
    ARG(2) = *B(ARG(0) + 120) & 0xFF;
    ARG(1) = (uint32_t)S16(ARG(1) + 2);
    ARG(2) <<= 16;
    ARG(2) = (uint32_t)((int32_t)ARG(2) >> 16);
    ARG(1) = (int32_t)ARG(1) < (int32_t)ARG(2);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) != 0) { f_08821AA8(c); frame_out_tails460(c); return; }
    ARG(1) = *B(ARG(0) + 5);
    ARG(2) = *B(ARG(0) + 11);
    ARG(1) += 1;
    ARG(2) ^= 1;
    *B(ARG(0) + 5) = (uint8_t)ARG(1);
    *B(ARG(0) + 11) = (uint8_t)ARG(2);
    ARG(1) = *B(ARG(0) + 11);
    if (ARG(1) == 0) {
        ARG(1) = 0 - *W(ARG(0) + 96);
        *W(ARG(0) + 96) = ARG(1);
    }
    ARG(1) = (uint32_t)S8(ARG(0) + 138);
    ARG(1) <<= 24;
    ARG(1) = (uint32_t)((int32_t)ARG(1) >> 24);
    ARG(1) &= 0xFFFF; f_089D8C40(c);
    frame_out_tails460(c);
}

/* (obj): its count at +82 one down; once it runs below zero +5 one up, its floor (+132) its y (+22),
 * +11 cleared and 0x089D8C40 (obj, 0x29, or 0x24 when its +73 is 0x1E); before that 0x08821AA8; then
 * 0x088215C4 (s0 kept, 0x20 frame). */
SFA_FUNC(089D0B44, count_82_floor_8c40_29_or_24) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S16(ARG(0) + 82);
    *W(c->r[29] + 16) = c->r[16];
    c->r[5] -= 1;
    c->r[16] = ARG(0);
    c->r[6] = c->r[5] << 16;
    *H(ARG(0) + 82) = (uint16_t)c->r[5];
    ARG(0) = (uint32_t)((int32_t)c->r[6] >> 16);
    *W(c->r[29] + 20) = c->r[31];
    if ((int32_t)ARG(0) >= 0) {
        ARG(0) = c->r[16]; f_08821AA8(c);
    } else {
        ARG(0) = *B(c->r[16] + 5);
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        ARG(0) += 1;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
        *H(c->r[16] + 132) = (uint16_t)c->r[5];
        *B(c->r[16] + 11) = 0;
        c->r[5] = (uint32_t)S8(c->r[16] + 73);
        ARG(0) = 0x29;
        c->r[6] = 0x1E;
        if (c->r[5] == c->r[6]) ARG(0) = 0x24;
        c->r[5] = ARG(0);
        ARG(0) = c->r[16]; f_089D8C40(c);
    }
    ARG(0) = c->r[16]; f_088215C4(c);
    frame_s0_out_tails460(c);
}



void f_08821AA8(Cpu *c);
void f_089D8C40(Cpu *c);

static void frame_s0_out_tails461(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): once it is within 48 of its owner (+88, x +18), +5 one up, the owner's +123 = -1, 0x089D8C40
 * (obj, 0) and +82 cleared; before that 0x08821AA8 (s0 kept, 0x20 frame). */
SFA_FUNC(089D2478, near_owner_8c40_0) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *W(c->r[16] + 88);
    ARG(0) = (uint32_t)S16(c->r[16] + 18);
    c->r[6] = (uint32_t)S16(c->r[5] + 18);
    ARG(0) -= c->r[6];
    ARG(0) <<= 16;
    ARG(0) = (uint32_t)((int32_t)ARG(0) >> 16);
    *W(c->r[29] + 20) = c->r[31];
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = 0 - ARG(0);
        ARG(0) <<= 16;
        ARG(0) = (uint32_t)((int32_t)ARG(0) >> 16);
    }
    ARG(0) &= 0xFFFF;
    ARG(0) = (int32_t)ARG(0) < 49;
    if (ARG(0) == 0) { ARG(0) = c->r[16]; f_08821AA8(c); frame_s0_out_tails461(c); return; }
    ARG(0) = *B(c->r[16] + 5);
    c->r[6] = 0xFFFFFFFFu;
    ARG(0) += 1;
    *B(c->r[16] + 5) = (uint8_t)ARG(0);
    *B(c->r[5] + 123) = 0xFF;
    ARG(0) = c->r[16];
    c->r[5] = 0; f_089D8C40(c);
    *H(c->r[16] + 82) = 0;
    frame_s0_out_tails461(c);
}

/* (entry): +6 and +10 from the pair of halves for its +94 at 0x08A3CADA, +93 = 1 when the record for +94
 * at 0x09519588 (0x354 apart) is set and its +58 is clear, and +93 cleared again when its info's (+124)
 * +13 is 1 and +12 set (leaf). */
SFA_FUNC(088CFAA4, entry_by_94_93) {
    ARG(1) = (uint32_t)S16(ARG(0) + 94);
    ARG(2) = 0x08A40000u;
    ARG(3) = ARG(1) << 1;
    ARG(3) += ARG(3);
    ARG(2) -= 0x3526;
    ARG(3) += ARG(2);
    ARG(2) = *W(ARG(0) + 124);
    c->r[8] = *H(ARG(3));
    c->r[9] = 0x354;
    *H(ARG(0) + 6) = (uint16_t)c->r[8];
    { int64_t m = (int64_t)(int32_t)ARG(1) * (int32_t)c->r[9]; c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32); }
    ARG(1) = *H(ARG(3) + 2);
    *B(ARG(0) + 93) = 0;
    *H(ARG(0) + 10) = (uint16_t)ARG(1);
    ARG(1) = 0x09519588u;
    ARG(3) = c->lo;
    ARG(1) = ARG(3) + ARG(1);
    ARG(3) = (uint32_t)S8(ARG(1));
    if (ARG(3) != 0) {
        ARG(1) = (uint32_t)S8(ARG(1) + 58);
        int set = ARG(1) != 0;
        ARG(1) = 1;
        if (!set) *B(ARG(0) + 93) = 1;
    }
    ARG(1) = (uint32_t)S8(ARG(2) + 13);
    ARG(3) = 1;
    if (ARG(1) != ARG(3)) return;
    ARG(1) = (uint32_t)S8(ARG(2) + 12);
    if (ARG(1) == 0) return;
    *B(ARG(0) + 93) = 0;
}



void f_088215C4(Cpu *c);
void f_08821AA8(Cpu *c);
void f_088231C8(Cpu *c);
void f_089D8C40(Cpu *c);

static void frame_out_tails462(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails462(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj, rec): once the rec's +2 reaches the obj's +119, +4 = 2; before that the handler for its +5 at
 * 0x08AB64DC called with (obj, rec), +13 up by its +76 (+76 cleared) and 0x088215C4 (s0 kept, 0x20
 * frame). */
SFA_FUNC(089CFDC8, by_119_handler_64dc_13_by_76) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 119) & 0xFF;
    c->r[7] = (uint32_t)S16(c->r[5] + 2);
    c->r[6] <<= 16;
    c->r[6] = (uint32_t)((int32_t)c->r[6] >> 16);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[6] = (int32_t)c->r[7] < (int32_t)c->r[6];
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[5];
    if (c->r[6] == 0) {
        ARG(0) = 2;
        *B(c->r[16] + 4) = 2;
        frame_s0_out_tails462(c);
        return;
    }
    c->r[5] = ARG(0);
    ARG(0) = *B(c->r[16] + 5);
    c->r[6] = 0x08AB64DCu;
    ARG(0) <<= 2;
    ARG(0) += c->r[6];
    c->r[6] = *W(ARG(0));
    ARG(0) = c->r[16]; rt_call_indirect(c, c->r[6]);
    ARG(0) = *B(c->r[16] + 13);
    c->r[5] = (uint32_t)S8(c->r[16] + 76);
    *B(c->r[16] + 76) = 0;
    ARG(0) += c->r[5];
    *B(c->r[16] + 13) = (uint8_t)ARG(0);
    ARG(0) = c->r[16]; f_088215C4(c);
    frame_s0_out_tails462(c);
}

/* (obj, rec): once the rec's +2 reaches the obj's +120, +5 one up and 0x089D8C40 (obj, 2), or with the
 * byte at 0x092E1235 set +5 up by two and 0x089D8C40 (obj, +138); then 0x08821AA8 (s0 kept, 0x20
 * frame). */
SFA_FUNC(089D1458, by_120_8c40_by_1235) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 120) & 0xFF;
    c->r[5] = (uint32_t)S16(c->r[5] + 2);
    c->r[6] <<= 16;
    c->r[6] = (uint32_t)((int32_t)c->r[6] >> 16);
    c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = *B(c->r[16] + 5);
        c->r[5] = 0x092E0000u;
        ARG(0) += 1;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
        ARG(0) = c->r[5] + 0x1228;
        ARG(0) = (uint32_t)S8(ARG(0) + 13);
        int set = ARG(0) != 0;
        ARG(0) = c->r[16];
        if (!set) {
            c->r[5] = 2; f_089D8C40(c);
        } else {
            ARG(0) = *B(c->r[16] + 5);
            c->r[5] = (uint32_t)S8(c->r[16] + 138);
            ARG(0) += 1;
            c->r[5] <<= 24;
            *B(c->r[16] + 5) = (uint8_t)ARG(0);
            c->r[5] = (uint32_t)((int32_t)c->r[5] >> 24) & 0xFFFF;
            ARG(0) = c->r[16]; f_089D8C40(c);
        }
    }
    ARG(0) = c->r[16]; f_08821AA8(c);
    frame_s0_out_tails462(c);
}

/* (obj): +1 cleared; in mode 2 (the half at 0x08E75916) with the half at 0x08E75914 set and the record
 * for its +78 at 0x09524AF0 (0x354 apart) set, +1 = 1 and placed 0x120 right of and 0x1F above its owner
 * (+88); 0x088231C8 (obj) when the half at 0x08E75914 is clear (0x20 frame). */
SFA_FUNC(088CEC00, by_mode_place_120_or_31c8) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 78);
    ARG(2) = 0x354;
    { int64_t m = (int64_t)(int32_t)ARG(1) * (int32_t)ARG(2); c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32); }
    ARG(1) = 0x09520000u;
    c->r[8] = *W(ARG(0) + 88);
    ARG(2) = 0x08E70000u;
    ARG(3) = ARG(1) + 0x4AF0;
    *B(ARG(0) + 1) = 0;
    ARG(2) += 0x5910;
    ARG(1) = c->lo;
    c->r[9] = *H(ARG(2) + 6);
    ARG(3) = ARG(1) + ARG(3);
    c->r[10] = 2;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = *H(ARG(2) + 4);
    if (c->r[9] == c->r[10] && ARG(1) != 0) {
        ARG(3) = (uint32_t)S8(ARG(3));
        if (ARG(3) != 0) {
            ARG(1) = 1;
            *B(ARG(0) + 1) = 1;
            ARG(1) = (uint32_t)S16(c->r[8] + 18) + 0x120;
            *H(ARG(0) + 18) = (uint16_t)ARG(1);
            ARG(1) = (uint32_t)S16(c->r[8] + 22) - 0x1F;
            *H(ARG(0) + 22) = (uint16_t)ARG(1);
            ARG(1) = *H(ARG(2) + 4);
        }
    }
    if (ARG(1) == 0) { f_088231C8(c); }
    frame_out_tails462(c);
}



void f_08821044(Cpu *c);
void f_088215C4(Cpu *c);
void f_08821AA8(Cpu *c);
void f_089CEFC8(Cpu *c);
void f_089E11C8(Cpu *c);

static void frame_s0_out_tails464(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails464(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj, rec): once the rec's +2 reaches its +119, +4 = 2; before that +5 = 1 once the rec's +2 reaches
 * its +120, 0x08821AA8 from then on, and 0x088215C4 (s0 kept, 0x20 frame). */
SFA_FUNC(089CF7AC, by_119_120_1aa8_15c4) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[6] = *B(c->r[16] + 119);
    ARG(0) = (uint32_t)S16(c->r[5] + 2);
    c->r[5] = c->r[6] & 0xFF;
    c->r[5] <<= 16;
    c->r[5] = (uint32_t)((int32_t)c->r[5] >> 16);
    c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
    *W(c->r[29] + 20) = c->r[31];
    if (c->r[5] == 0) {
        ARG(0) = 2;
        *B(c->r[16] + 4) = 2;
        frame_s0_out_tails464(c);
        return;
    }
    c->r[5] = *B(c->r[16] + 5);
    if (c->r[5] == 0) {
        c->r[6] = *B(c->r[16] + 120) & 0xFF;
        c->r[6] <<= 16;
        c->r[6] = (uint32_t)((int32_t)c->r[6] >> 16);
        ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[6];
        int before = ARG(0) != 0;
        ARG(0) = c->r[5] + 1;
        if (before) { ARG(0) = c->r[16]; f_088215C4(c); frame_s0_out_tails464(c); return; }
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
    }
    ARG(0) = c->r[16]; f_08821AA8(c);
    ARG(0) = c->r[16]; f_088215C4(c);
    frame_s0_out_tails464(c);
}

/* (obj, rec): once the rec's +2 reaches its +119, +4 = 2; before that, at step 0 once the rec's +2
 * reaches its +120, +5 = 1 and +88 = -+100; then 0x089CEFC8, 0x08821AA8 and 0x088215C4 (s0 kept, 0x20
 * frame). */
SFA_FUNC(089CF84C, by_119_120_efc8_1aa8_15c4) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[6] = *B(c->r[16] + 119);
    ARG(0) = (uint32_t)S16(c->r[5] + 2);
    c->r[5] = c->r[6] & 0xFF;
    c->r[5] <<= 16;
    c->r[5] = (uint32_t)((int32_t)c->r[5] >> 16);
    c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
    *W(c->r[29] + 20) = c->r[31];
    if (c->r[5] == 0) {
        ARG(0) = 2;
        *B(c->r[16] + 4) = 2;
        frame_s0_out_tails464(c);
        return;
    }
    c->r[5] = *B(c->r[16] + 5);
    if (c->r[5] == 0) {
        c->r[6] = *B(c->r[16] + 120) & 0xFF;
        c->r[6] <<= 16;
        c->r[6] = (uint32_t)((int32_t)c->r[6] >> 16);
        ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[6];
        int before = ARG(0) != 0;
        ARG(0) = c->r[5] + 1;
        if (!before) {
            c->r[5] = *W(c->r[16] + 100);
            *B(c->r[16] + 5) = (uint8_t)ARG(0);
            ARG(0) = 0 - c->r[5];
            c->r[5] = c->r[16] + 0x58;
            *W(c->r[5]) = ARG(0);
        }
    }
    ARG(0) = c->r[16]; f_089CEFC8(c);
    ARG(0) = c->r[16]; f_08821AA8(c);
    ARG(0) = c->r[16]; f_088215C4(c);
    frame_s0_out_tails464(c);
}

/* (obj): while its owner (+88) is live (+1), placed by it: with its +3 set at (+0x30, -0x14) from the
 * owner, else at (+0xD8, -4) with +84 = 0x9D + the byte at 0x08ACCB8E for +1 of the owner's record for
 * +78 at 0x09524AF0 when that is set (leaf). */
SFA_FUNC(08847BF8, place_by_owner_record) {
    ARG(2) = *W(ARG(0) + 88);
    ARG(1) = *B(ARG(2) + 1);
    if (ARG(1) == 0) return;
    ARG(1) = *B(ARG(0) + 3);
    if (ARG(1) != 0) {
        ARG(1) = (uint32_t)S16(ARG(2) + 18) + 0x30;
        *H(ARG(0) + 18) = (uint16_t)ARG(1);
        ARG(1) = (uint32_t)S16(ARG(2) + 22) - 0x14;
        *H(ARG(0) + 22) = (uint16_t)ARG(1);
        return;
    }
    ARG(1) = (uint32_t)S8(ARG(2) + 78);
    ARG(3) = 0x354;
    { int64_t m = (int64_t)(int32_t)ARG(1) * (int32_t)ARG(3); c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32); }
    ARG(1) = 0x09524AF0u;
    ARG(3) = c->lo;
    ARG(1) = ARG(3) + ARG(1);
    ARG(3) = (uint32_t)S8(ARG(1));
    if (ARG(3) != 0) {
        ARG(1) = (uint32_t)S8(ARG(1) + 1);
        ARG(3) = 0x08ACCB8Eu;
        ARG(1) += ARG(3);
        ARG(1) = *B(ARG(1)) + 0x9D;
        *H(ARG(0) + 84) = (uint16_t)ARG(1);
    }
    ARG(1) = (uint32_t)S16(ARG(2) + 18) + 0xD8;
    *H(ARG(0) + 18) = (uint16_t)ARG(1);
    ARG(1) = (uint32_t)S16(ARG(2) + 22) - 4;
    *H(ARG(0) + 22) = (uint16_t)ARG(1);
}

/* (obj, timer): step 2 (+4) once the timer's count (+2) reaches the obj's +119; else at +5 clear, before
 * its +120 only 0x088215C4, from there +5 = 1; with +5 set, 0x08821044, 0x08821AA8 and 0x088215C4 (s0
 * kept, 0x20 frame). */
SFA_FUNC(089CF704, by_count_119_120_1044_1aa8_15c4) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[6] = *B(c->r[16] + 119);
    ARG(0) = (uint32_t)S16(c->r[5] + 2);
    c->r[5] = (uint32_t)((int32_t)((c->r[6] & 0xFF) << 16) >> 16);
    c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
    *W(c->r[29] + 20) = c->r[31];
    if (c->r[5] == 0) {
        ARG(0) = 2;
        *B(c->r[16] + 4) = 2;
        frame_s0_out_tails464(c);
        return;
    }
    c->r[5] = *B(c->r[16] + 5);
    if (c->r[5] == 0) {
        c->r[6] = (uint32_t)((int32_t)((*B(c->r[16] + 120) & 0xFF) << 16) >> 16);
        int before = (int32_t)ARG(0) < (int32_t)c->r[6];
        ARG(0) = c->r[5] + 1;
        if (before) {
            ARG(0) = c->r[16]; f_088215C4(c);
            frame_s0_out_tails464(c);
            return;
        }
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
    }
    ARG(0) = c->r[16]; f_08821044(c);
    ARG(0) = c->r[16]; f_08821AA8(c);
    ARG(0) = c->r[16]; f_088215C4(c);
    frame_s0_out_tails464(c);
}

/* (n): 0x089E11C8 (0x092DF980, the 0x20 bytes for n at 0x08ACBF00, 0x10), and for n 20 and 0x29 also
 * (0x092DF9A0, 0x08ACC440 or 0x08ACC460, 0x10); then the word at 0x092E0980 = 1 (s0, s1 kept, 0x20
 * frame). */
SFA_FUNC(089DA230, copy_palette_by_n_bf00) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = ARG(0) & 0xFFFF;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = 0x092DF980u;
    c->r[5] = (c->r[17] << 5) + 0x08ACBF00u;
    ARG(0) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[6] = 0x10; f_089E11C8(c);
    int32_t n = (int32_t)c->r[17];
    if (n == 20) {
        ARG(0) = c->r[16] + 0x20;
        c->r[6] = 0x10;
        c->r[5] = 0x08ACC440u; f_089E11C8(c);
    } else if (n == 0x29) {
        ARG(0) = c->r[16] + 0x20;
        c->r[6] = 0x10;
        c->r[5] = 0x08ACC460u; f_089E11C8(c);
    }
    ARG(0) = 1;
    c->r[5] = 0x092E0000u;
    *W(0x092E0980u) = 1;
    tail_s0_s1_tails464(c);
}



void f_088215C4(Cpu *c);
void f_0882196C(Cpu *c);
void f_08821AA8(Cpu *c);
void f_088BAC18(Cpu *c);

static void frame_out_tails465(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails465(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails465(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj): +4 one up, +1 = 1, +148 and +164 cleared, +86 = 0x12, +12 = 1, +13 = 0xE, +24 = 6, +9, +14 and
 * +11 cleared, 0x0882196C (obj, the script at 0x08A3C8B8) and placed 0x138 right of and 0x1F above its
 * owner (+88) (s0, s1 kept, 0x20 frame). */
SFA_FUNC(088CEB60, setup_c8b8_by_owner) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 4) + 1u;
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    c->r[5] = 1;
    c->r[17] = *W(c->r[16] + 88);
    *B(c->r[16] + 1) = 1;
    *W(c->r[16] + 148) = 0;
    *H(c->r[16] + 86) = 0x12;
    *W(c->r[16] + 164) = 0;
    *B(c->r[16] + 12) = 1;
    *B(c->r[16] + 13) = 0xE;
    *H(c->r[16] + 24) = 6;
    *B(c->r[16] + 9) = 0;
    *B(c->r[16] + 14) = 0;
    *B(c->r[16] + 11) = 0;
    c->r[5] = *W(0x08A3C8B8u);
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; f_0882196C(c);
    ARG(0) = (uint32_t)S16(c->r[17] + 18) + 0x138;
    *H(c->r[16] + 18) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)S16(c->r[17] + 22) - 0x1F;
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    tail_s0_s1_tails465(c);
}

/* (effect): 0x088BAC18; at the halves for its owner's (+124) +7 and +8 at 0x08A3CACA and 0x08A3CACE (+6,
 * +10); +93 cleared at the owner's +13 = 2, and at +13 0 or 1 set to whether the owner's +12 is set
 * (s0, s1 kept, 0x20 frame). */
SFA_FUNC(088CF96C, place_by_owner_caca_93) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 124); f_088BAC18(c);
    ARG(0) = (uint32_t)S8(c->r[17] + 7);
    c->r[5] = 0x08A3CACAu;
    ARG(0) = *H(ARG(0) + ARG(0) + c->r[5]);
    *H(c->r[16] + 6) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)S8(c->r[17] + 8);
    c->r[5] = 0x08A3CACEu;
    ARG(0) = *H(ARG(0) + ARG(0) + c->r[5]);
    *H(c->r[16] + 10) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)S8(c->r[17] + 13);
    c->r[5] = (int32_t)ARG(0) < 2;
    if (c->r[5] == 0) {
        ARG(0) = (int32_t)ARG(0) < 3;
        if (ARG(0) != 0) *B(c->r[16] + 93) = 0;
    } else if ((int32_t)ARG(0) >= 0) {
        ARG(0) = (uint32_t)S8(c->r[17] + 12);
        int none = ARG(0) == 0;
        ARG(0) = 1;
        *B(c->r[16] + 93) = none ? 0 : 1;
    }
    tail_s0_s1_tails465(c);
}

/* (obj, owner): +4 one up, +82 = 6, +96 shifted up 8 bits and 0x0882196C (obj, the script for its +116:
 * from the owner's +280 list with bit 7 set, else (with +86 = 0xB, +148 = 0, +164 = 1) from the 8-byte
 * entries at the word at 0x08A27A50) (0x20 frame). */
SFA_FUNC(089CF178, start_by_116_script) {
    c->r[29] -= 0x20;
    ARG(2) = *B(ARG(0) + 4);
    ARG(3) = ARG(1);
    ARG(1) = ARG(2) + 1;
    ARG(2) = *W(ARG(0) + 96);
    c->r[8] = 6;
    *B(ARG(0) + 4) = (uint8_t)ARG(1);
    *H(ARG(0) + 82) = 6;
    ARG(1) = ARG(2) << 8;
    ARG(2) = *B(ARG(0) + 116);
    *W(ARG(0) + 96) = ARG(1);
    ARG(1) = ARG(0);
    c->r[8] = ARG(2) & 0x80;
    *W(c->r[29] + 16) = c->r[31];
    ARG(0) = ARG(3);
    if (c->r[8] != 0) {
        ARG(0) = *W(ARG(0) + 280);
        ARG(2) <<= 2;
        ARG(0) += ARG(2);
        ARG(2) = *W(ARG(0));
        ARG(0) = ARG(1);
        ARG(1) = ARG(2); f_0882196C(c);
        frame_out_tails465(c);
        return;
    }
    *H(ARG(1) + 86) = 0xB;
    ARG(0) = 1;
    *W(ARG(1) + 148) = 0;
    *W(ARG(1) + 164) = 1;
    ARG(0) = *W(0x08A27A50u);
    ARG(2) <<= 3;
    ARG(2) = ARG(0) + ARG(2);
    ARG(0) = ARG(1);
    ARG(1) = ARG(2); f_0882196C(c);
    frame_out_tails465(c);
}

/* (obj, timer): step 2 (+4) once the timer's count (+2) reaches its +119; before that x (+16) by +96,
 * and once x (+18) goes outside its +112..+114 it is put back at that edge, turns round (+11) and +96
 * turns round; then 0x08821AA8 and 0x088215C4 (s0 kept, 0x20 frame). */
SFA_FUNC(089D30D0, pace_112_114_by_count_119) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 119);
    c->r[6] &= 0xFF;
    c->r[5] = (uint32_t)S16(c->r[5] + 2);
    c->r[6] = (uint32_t)((int32_t)(c->r[6] << 16) >> 16);
    c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = 2;
        *B(c->r[16] + 4) = 2;
        frame_s0_out_tails465(c);
        return;
    }
    ARG(0) = *W(c->r[16] + 16);
    c->r[7] = *W(c->r[16] + 96);
    c->r[6] = *B(c->r[16] + 11);
    ARG(0) += c->r[7];
    *W(c->r[16] + 16) = ARG(0);
    ARG(0) = (uint32_t)S16(c->r[16] + 18);
    if (c->r[6] != 0) {
        c->r[5] = (uint32_t)S16(c->r[16] + 114);
        ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
    } else {
        c->r[5] = (uint32_t)S16(c->r[16] + 112);
        ARG(0) = (int32_t)c->r[5] < (int32_t)ARG(0);
    }
    int inside = ARG(0) != 0;
    ARG(0) = c->r[6] ^ 1;
    if (!inside) {
        *H(c->r[16] + 18) = (uint16_t)c->r[5];
        c->r[5] = 0 - c->r[7];
        *B(c->r[16] + 11) = (uint8_t)ARG(0);
        *W(c->r[16] + 96) = c->r[5];
    }
    ARG(0) = c->r[16]; f_08821AA8(c);
    ARG(0) = c->r[16]; f_088215C4(c);
    frame_s0_out_tails465(c);
}



void f_08821044(Cpu *c);
void f_08821AA8(Cpu *c);
void f_089D8C40(Cpu *c);

static void frame_s0_out_tails466(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): 0x08821044; it turns round (+11, +96) once x (+18) leaves its +112..+114; once y (+22) is down
 * to its floor (+132, as unsigned halves) it stands on it, +5 one up and 0x089D8C40 (obj, 0x1B); before
 * that 0x08821AA8 (s0 kept, 0x20 frame). */
SFA_FUNC(089D344C, pace_land_8c40_1b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); f_08821044(c);
    c->r[6] = *B(c->r[16] + 11);
    c->r[5] = (uint32_t)S16(c->r[16] + 18);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    if (c->r[6] != 0) {
        c->r[7] = (uint32_t)S16(c->r[16] + 114);
        c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[7];
    } else {
        c->r[7] = (uint32_t)S16(c->r[16] + 112);
        c->r[5] = (int32_t)c->r[7] < (int32_t)c->r[5];
    }
    if (c->r[5] == 0) {
        c->r[5] = *W(c->r[16] + 96);
        c->r[6] ^= 1;
        *B(c->r[16] + 11) = (uint8_t)c->r[6];
        c->r[5] = 0 - c->r[5];
        *W(c->r[16] + 96) = c->r[5];
    }
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    c->r[6] = ARG(0) & 0xFFFF;
    c->r[5] &= 0xFFFF;
    c->r[5] = (int32_t)c->r[6] < (int32_t)c->r[5];
    if (c->r[5] != 0) { ARG(0) = c->r[16]; f_08821AA8(c); frame_s0_out_tails466(c); return; }
    c->r[5] = *B(c->r[16] + 5);
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    ARG(0) = c->r[5] + 1;
    *B(c->r[16] + 5) = (uint8_t)ARG(0);
    *H(c->r[16] + 20) = 0;
    ARG(0) = c->r[16];
    c->r[5] = 0x1B; f_089D8C40(c);
    frame_s0_out_tails466(c);
}



/* (effect): +128 one up, +93 = 1, kind 7 (+55), +56, +1, +3 and +131 cleared, +136 = 0x80, at x 0xD8 (+6)
 * and y 0xD2 less its +92 * 32 (0x10 more up at +92 = 4), +12 and +24 cleared, +14 = 0x9C, +26 = 0x18 and
 * the bytes +36..+39, +42..+45 and +48..+51 = 0xC0 (leaf). */
SFA_FUNC(0888B09C, effect_7_row_by_92) {
    ARG(1) = *B(ARG(0) + 128) + 1u;
    ARG(2) = 1;
    *B(ARG(0) + 128) = (uint8_t)ARG(1);
    ARG(1) = 7;
    *B(ARG(0) + 93) = 1;
    *B(ARG(0) + 55) = 7;
    *B(ARG(0) + 56) = 0;
    *B(ARG(0) + 1) = 0;
    ARG(1) = *B(ARG(0) + 92);
    ARG(2) = 0x80;
    *B(ARG(0) + 3) = 0;
    ARG(3) = 0xD8;
    *B(ARG(0) + 136) = 0x80;
    *H(ARG(0) + 6) = 0xD8;
    ARG(2) = ARG(1) << 5;
    ARG(3) = 0xD2;
    ARG(2) = ARG(3) - ARG(2);
    *H(ARG(0) + 10) = (uint16_t)ARG(2);
    ARG(2) = 4;
    int four = ARG(1) == ARG(2);
    ARG(1) = 0x9C;
    if (four) {
        ARG(1) = (uint32_t)S16(ARG(0) + 10) - 0x10;
        *H(ARG(0) + 10) = (uint16_t)ARG(1);
        ARG(1) = 0x9C;
    }
    *H(ARG(0) + 12) = 0;
    *H(ARG(0) + 14) = 0x9C;
    ARG(1) = 0x18;
    *H(ARG(0) + 24) = 0;
    *H(ARG(0) + 26) = 0x18;
    ARG(1) = 0xC0;
    *B(ARG(0) + 131) = 0;
    for (int k = 3; k >= 0; k--) *B(ARG(0) + 36 + k) = 0xC0;
    for (int k = 3; k >= 0; k--) *B(ARG(0) + 42 + k) = 0xC0;
    for (int k = 3; k >= 0; k--) *B(ARG(0) + 48 + k) = 0xC0;
}



void f_08821AA8(Cpu *c);
void f_089D8C40(Cpu *c);

static void frame_s0_out_tails469(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (effect): +14 = 2 for kind (+3) 0, then +4 one up, +1 = 1, +14, +9 and +11 cleared, +24 = 5, +12 = 1,
 * +13 = 3, +86 = 0x1D, +148 = 3, +84 the byte for its +32 at 0x08ACCB8E + 0x9D, and placed from its owner
 * (+88) 0xD8 right and 4 above (kind 0), else 0x30 right and 0x14 above (leaf). */
SFA_FUNC(08847B38, effect_by_kind_cb8e_at_owner) {
    ARG(1) = *B(ARG(0) + 3);
    ARG(2) = *W(ARG(0) + 88);
    if (ARG(1) == 0) {
        ARG(3) = 2;
        *B(ARG(0) + 14) = 2;
    } else {
        *B(ARG(0) + 14) = 0;
    }
    ARG(3) = *B(ARG(0) + 4) + 1u;
    c->r[8] = 1;
    *B(ARG(0) + 4) = (uint8_t)ARG(3);
    *B(ARG(0) + 1) = 1;
    ARG(3) = ARG(1);
    *B(ARG(0) + 14) = 0;
    ARG(1) = 5;
    *B(ARG(0) + 9) = 0;
    *H(ARG(0) + 24) = 5;
    ARG(1) = 1;
    *B(ARG(0) + 11) = 0;
    c->r[8] = 3;
    *B(ARG(0) + 12) = 1;
    ARG(1) = 0x1D;
    *B(ARG(0) + 13) = 3;
    *H(ARG(0) + 86) = 0x1D;
    c->r[8] = 3;
    ARG(1) = (uint32_t)S16(ARG(0) + 32);
    *W(ARG(0) + 148) = 3;
    c->r[8] = 0x08ACCB8Eu;
    ARG(1) = *B(ARG(1) + c->r[8]) + 0x9Du;
    *H(ARG(0) + 84) = (uint16_t)ARG(1);
    ARG(1) = (uint32_t)S16(ARG(2) + 18);
    if (ARG(3) != 0) {
        ARG(1) += 0x30;
        *H(ARG(0) + 18) = (uint16_t)ARG(1);
        ARG(1) = (uint32_t)S16(ARG(2) + 22) - 0x14;
        *H(ARG(0) + 22) = (uint16_t)ARG(1);
    } else {
        ARG(1) += 0xD8;
        *H(ARG(0) + 18) = (uint16_t)ARG(1);
        ARG(1) = (uint32_t)S16(ARG(2) + 22) - 4;
        *H(ARG(0) + 22) = (uint16_t)ARG(1);
    }
}

/* (obj): 0x08821AA8; with bit 1 of its +77 set the bit cleared and +74 = 4; with bit 2 set x (+18) moved
 * by its +76 its way (+11); then with +123 set +5 two up, +96 = 0xC0000, +100 = -0x8000 and 0x089D8C40
 * (obj, 0), else with bit 3 of +77 set +5 one up (s0 kept, 0x20 frame). */
SFA_FUNC(089D2230, by_77_bits_nudge_8c40) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); f_08821AA8(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    c->r[5] = ARG(0) & 2;
    int b1 = c->r[5] != 0;
    c->r[5] = ARG(0) & 4;
    if (b1) {
        ARG(0) &= 0xFD;
        *B(c->r[16] + 77) = (uint8_t)ARG(0);
        ARG(0) = 4;
        *B(c->r[16] + 74) = 4;
        ARG(0) = (uint32_t)S8(c->r[16] + 77);
        c->r[5] = ARG(0) & 4;
    }
    if (c->r[5] != 0) {
        c->r[7] = *B(c->r[16] + 11);
        c->r[6] = (uint32_t)S16(c->r[16] + 18);
        c->r[5] = (uint32_t)S8(c->r[16] + 76);
        c->r[5] = c->r[7] != 0 ? c->r[6] + c->r[5] : c->r[6] - c->r[5];
        *H(c->r[16] + 18) = (uint16_t)c->r[5];
    }
    c->r[5] = (uint32_t)S8(c->r[16] + 123);
    ARG(0) &= 8;
    if (c->r[5] != 0) {
        ARG(0) = *B(c->r[16] + 5);
        c->r[5] = 0xC0000;
        ARG(0) += 2;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
        ARG(0) = 0xFFFF8000u;
        *W(c->r[16] + 96) = 0xC0000;
        *W(c->r[16] + 100) = 0xFFFF8000u;
        ARG(0) = c->r[16];
        c->r[5] = 0; f_089D8C40(c);
    } else if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 5) + 1u;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
    }
    frame_s0_out_tails469(c);
}



void f_089DA5DC(Cpu *c);

static void frame_out_tails472(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

/* (obj): one step on (+4), +0x52 = +73 - 1 and +0x53 cleared; its speed (+96, +100), position (+18,
 * +22) and target (+112, +114) split into high (& 0xFF00 >> 4) and low (& 0xFF) halves in the table at
 * 0x08B0431C (position first, then target, then speed); then 0x089DA5DC (0x20 frame). */
SFA_FUNC(089D9CA8, split_pos_431c_a5dc) {
    c->r[29] -= 0x20;
    ARG(3) = (uint32_t)S8(ARG(0) + 73);
    *B(ARG(0) + 4) = (uint8_t)(*B(ARG(0) + 4) + 1);
    ARG(2) = ARG(3) - 1;
    ARG(3) = ARG(0) + 0x52;
    *B(ARG(3)) = (uint8_t)ARG(2);
    *B(ARG(3) + 1) = 0;
    ARG(3) = 0x08B00000u;
    c->r[8] = ARG(3) + 0x431C;
    ARG(2) = *W(ARG(0) + 96);
    *H(c->r[8] + 16) = (uint16_t)((int32_t)(ARG(2) & 0xFF00) >> 4);
    *H(c->r[8] + 18) = (uint16_t)(*W(ARG(0) + 96) & 0xFF);
    ARG(2) = *W(ARG(0) + 100);
    *H(c->r[8] + 20) = (uint16_t)((int32_t)(ARG(2) & 0xFF00) >> 4);
    *H(c->r[8] + 22) = (uint16_t)(*W(ARG(0) + 100) & 0xFF);
    static const uint32_t src[4] = { 18, 22, 112, 114 };
    for (int k = 0; k < 4; k++) {
        ARG(2) = (uint32_t)S16(ARG(0) + src[k]);
        *H(c->r[8] + 4 * k) = (uint16_t)((int32_t)(ARG(2) & 0xFF00) >> 4);
        ARG(2) = (uint32_t)S16(ARG(0) + src[k]) & 0xFF;
        *H(c->r[8] + 4 * k + 2) = (uint16_t)ARG(2);
    }
    *W(c->r[29] + 16) = c->r[31];
    f_089DA5DC(c);
    frame_out_tails472(c);
}



void f_088233BC(Cpu *c);

static void frame_out_tails474(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

/* a * b into lo/hi, the low word back. */
static uint32_t mul_lo(Cpu *c, uint32_t a, uint32_t b) {
    int64_t m = (int64_t)(int32_t)a * (int32_t)b;
    c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
    return c->lo;
}

/* (bar): +93 clear; in mode 2 of 0x08E75910 (+6) its colours by the slot +94 (1: white over 0x40 on
 * black, others black over 0x20 on white) and +93 set while the game runs (+4) with the slot's flag in
 * 0x09524AF0; +93 cleared again by +22657 of 0x09520000; 0x088233BC while it does not run. */
SFA_FUNC(088CF630, bar_colours_by_slot) {
    c->r[29] -= 0x20;
    ARG(3) = (uint32_t)S16(ARG(0) + 94);
    c->r[10] = mul_lo(c, ARG(3), 0x354);
    ARG(1) = 0x08E75910u;
    *B(ARG(0) + 93) = 0;
    c->r[9] = *H(ARG(1) + 6);
    c->r[8] = 2;
    *W(c->r[29] + 16) = c->r[31];
    ARG(2) = c->r[10] + 0x09524AF0u;
    if (c->r[9] == c->r[8]) {
        uint32_t top = ARG(3) == 1 ? 0xFF : 0, mid = ARG(3) == 1 ? 0x40 : 0x20, low = ARG(3) == 1 ? 0 : 0xFF;
        for (int k = 0; k < 4; k++) {
            *B(ARG(0) + 36 + k) = (uint8_t)top;
            *B(ARG(0) + 42 + k) = (uint8_t)mid;
            *B(ARG(0) + 48 + k) = (uint8_t)low;
        }
        c->r[8] = mid;
        ARG(3) = *H(ARG(1) + 4);
        if (ARG(3) != 0 && S8(ARG(2)) != 0) *B(ARG(0) + 93) = 1;
    }
    ARG(2) = (uint32_t)S8(0x09520000u + 22657);
    if (ARG(2) != 0) *B(ARG(0) + 93) = 0;
    ARG(1) = *H(ARG(1) + 4);
    if (ARG(1) == 0) { f_088233BC(c); }
    frame_out_tails474(c);
}



void f_0880A6CC(Cpu *c);

/* (window): the next step (+128), set up shown on layer 7 at (0x10, or 0x140 with +92 and +104 -1)
 * size 0x180 by 0x50, its first bounce (+112 from 0x08A25B88, +108 from 0x08A25B80, +141 on) and the
 * colours of palette entry +2 (0x1E) of 0x092DF980 split into its rows. */
SFA_FUNC(08888140, bounce_window_setup) {
    *B(ARG(0) + 128) = (uint8_t)(*B(ARG(0) + 128) + 1);
    *B(ARG(0) + 56) = 7;
    *B(ARG(0)) = 0;
    *B(ARG(0) + 3) = 0;
    *B(ARG(0) + 93) = 1;
    *B(ARG(0) + 55) = 7;
    *B(ARG(0) + 90) = 1;
    *B(ARG(0) + 140) = 1;
    *H(ARG(0) + 6) = 0;
    if (*B(ARG(0) + 92) != 0) {
        *H(ARG(0) + 10) = 0x140;
        *W(ARG(0) + 104) = 0xFFFFFFFFu;
    } else {
        *H(ARG(0) + 10) = 0x10;
        *W(ARG(0) + 104) = 0;
    }
    *B(ARG(0) + 141) = 0;
    ARG(1) = (uint32_t)S8(*B(ARG(0) + 141) + 0x08A25B88u);
    ARG(2) = ARG(0) + 1;
    ARG(3) = *B(ARG(2) + 140);
    *W(ARG(0) + 112) = ARG(1);
    ARG(1) = ARG(3) + ARG(3);
    *B(ARG(2) + 140) = (uint8_t)(ARG(3) + 1);
    ARG(1) = (uint32_t)S16(ARG(1) + 0x08A25B80u);
    *B(ARG(0) + 2) = 0x1E;
    *W(ARG(0) + 108) = ARG(1);
    *H(ARG(0) + 12) = 0;
    *H(ARG(0) + 24) = 0;
    *H(ARG(0) + 14) = 0x180;
    *H(ARG(0) + 26) = 0x50;
    ARG(1) = *H(((uint32_t)*B(ARG(0) + 2) << 5) + 0x092DF980u + 30);
    ARG(2) = (uint32_t)((int32_t)(ARG(1) & 0x7C00) >> 7);
    ARG(3) = (uint32_t)((int32_t)(ARG(1) & 0x3E0) >> 2);
    ARG(1) = (ARG(1) & 0x1F) << 3;
    for (int k = 0; k < 4; k++) {
        *B(ARG(0) + 36 + k) = (uint8_t)ARG(2);
        *B(ARG(0) + 42 + k) = (uint8_t)ARG(3);
        *B(ARG(0) + 48 + k) = (uint8_t)ARG(1);
    }
}

/* (window): the five option texts (0x089FEF98, 0x089FEFA4, 0x089FEFC0, 0x089FEFB0, 0x089FEFB8), +10 the
 * cursor row from 0x08A26B70 by +8 of 0x08E75910, and its green (+42) pulsing between 8 and 0x80 by 4
 * (+131 the direction) into +43..+45 (s0 and ra kept at +32, 0x30 frame). */
SFA_FUNC(0888AED4, options_texts_pulse) {
    static const uint32_t txt[5] = { 0x089FEF98u, 0x089FEFA4u, 0x089FEFC0u, 0x089FEFB0u, 0x089FEFB8u };
    static const uint8_t x[5] = { 0x78, 0x78, 0x80, 0xA0, 0xA0 }, y[5] = { 0x14, 0x44, 0x64, 0x84, 0xA4 };
    static const uint8_t col[5] = { 3, 9, 9, 9, 9 };
    static const uint32_t ra[5] = { 0x0888AF00u, 0x0888AF1Cu, 0x0888AF38u, 0x0888AF54u, 0x0888AF70u };
    c->r[29] -= 0x30;
    *W(c->r[29] + 32) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 36) = c->r[31];
    for (int k = 0; k < 5; k++) {
        ARG(0) = txt[k]; c->r[5] = 2; c->r[6] = x[k]; c->r[7] = y[k]; c->r[8] = col[k];
        c->r[31] = ra[k]; f_0880A6CC(c);
    }
    ARG(0) = (uint32_t)S16(*H(0x08E75910u + 8) * 2 + 0x08A26B70u);
    c->r[5] = *B(c->r[16] + 131);
    *H(c->r[16] + 10) = (uint16_t)ARG(0);
    ARG(0) = *B(c->r[16] + 42);
    if (c->r[5] != 0) {
        ARG(0) -= 4;
        c->r[6] = (int32_t)ARG(0) < 8;
        if (c->r[6] == 0) *B(c->r[16] + 42) = (uint8_t)ARG(0);
        else { *B(c->r[16] + 131) = (uint8_t)(c->r[5] ^ 1); c->r[5] = 8; *B(c->r[16] + 42) = 8; }
    } else {
        ARG(0) += 4;
        c->r[6] = (int32_t)ARG(0) < 129;
        if (c->r[6] != 0) *B(c->r[16] + 42) = (uint8_t)ARG(0);
        else { *B(c->r[16] + 131) = (uint8_t)(c->r[5] ^ 1); c->r[5] = 0x80; *B(c->r[16] + 42) = 0x80; }
    }
    ARG(0) = *B(c->r[16] + 42);
    *B(c->r[16] + 45) = (uint8_t)ARG(0);
    *B(c->r[16] + 44) = (uint8_t)ARG(0);
    *B(c->r[16] + 43) = (uint8_t)ARG(0);
    c->r[16] = *W(c->r[29] + 32);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}



#define ARROW_LOOKS 0x08A13378u
#define ARROW_POS   0x08A1338Au

/* (arrow, +88 its menu): hidden (+1 0) unless the menu's page (+1) and line (+2, +12) give it a look
 * (+84) and place (+18 / +22): page 3 lines 0 / 1 (by the side's record, 0x08A133AE + 3 * +5) / 2, page
 * 4 by its +12 (-2 / -1 / 0 / 1); with +76 the page 3 / 4 return arrow; a set +12 then places it from
 * 0x08A1338A (8 lower for line 1). */
SFA_FUNC(08846D50, menu_arrow_place) {
    ARG(2) = *W(ARG(0) + 88);
    *B(ARG(0) + 1) = 0;
    c->r[9] = (uint32_t)S8(ARG(0) + 76);
    ARG(1) = 0;
    ARG(3) = (uint32_t)S8(ARG(2) + 1);
    c->r[8] = 3;
    if (c->r[9] == 0) {
        if (ARG(3) == c->r[8]) {
            *B(ARG(0) + 1) = 1;
            ARG(3) = (uint32_t)S8(ARG(2) + 2);
            if (!((int32_t)ARG(3) < 2)) {
                if (ARG(3) == c->r[8]) *H(ARG(0) + 84) = (uint16_t)S16(ARROW_LOOKS + 14);
                ARG(3) = 0x08A10000u;
            } else if ((int32_t)ARG(3) >= 0) {
                c->r[8] = ARG(3);
                ARG(3) = 0x08A10000u;
                if ((int32_t)c->r[8] > 0) {
                    c->r[8] = (uint32_t)S8(ARG(2) + 5);
                    c->r[8] = (uint32_t)S8(c->r[8] * 3 + 0x08A133AEu);
                    c->r[9] = 0x354;
                    { int64_t m = (int64_t)(int32_t)c->r[8] * (int32_t)c->r[9]; c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32); }
                    c->r[9] = c->lo;
                    c->r[8] = (uint32_t)S8(c->r[9] + 0x09517E38u);
                    ARG(3) = ARROW_LOOKS;
                    if (c->r[8] != 0) {
                        ARG(3) = (uint32_t)S16(ARROW_LOOKS + 4);
                        *H(ARG(0) + 84) = (uint16_t)ARG(3);
                    } else {
                        ARG(3) = (uint32_t)S16(ARROW_LOOKS + 2);
                        c->r[8] = 0x30;
                        *H(ARG(0) + 84) = (uint16_t)ARG(3);
                        *H(ARG(0) + 22) = 0x30;
                    }
                } else {
                    ARG(3) = (uint32_t)S16(ARROW_LOOKS);
                    *H(ARG(0) + 84) = (uint16_t)ARG(3);
                }
            } else {
                c->r[8] = ARG(3);
            }
        } else {
            c->r[8] = 4;
            int page4 = ARG(3) == c->r[8];
            ARG(3) = 1;
            if (page4) {
                *B(ARG(0) + 1) = 1;
                ARG(3) = (uint32_t)S8(ARG(2) + 12);
                c->r[8] = (int32_t)ARG(3) < -2;
                if ((int32_t)ARG(3) < 0) {
                    int far = c->r[8] != 0;
                    c->r[8] = (int32_t)ARG(3) < -1;
                    if (!far) {
                        ARG(3) = ARROW_LOOKS;
                        ARG(3) = (uint32_t)S16(ARROW_LOOKS + (c->r[8] != 0 ? 16 : 10));
                        *H(ARG(0) + 84) = (uint16_t)ARG(3);
                    }
                } else {
                    int zero = (int32_t)ARG(3) <= 0;
                    ARG(3) = (int32_t)ARG(3) < 2;
                    if (zero) {
                        ARG(3) = (uint32_t)S16(ARROW_LOOKS + 12);
                        c->r[8] = 0x08A10000u;
                        *H(ARG(0) + 84) = (uint16_t)ARG(3);
                        ARG(3) = ARROW_POS;
                        c->r[8] = (uint32_t)S16(ARROW_POS + 24);
                        *H(ARG(0) + 18) = (uint16_t)c->r[8];
                        ARG(3) = (uint32_t)S16(ARROW_POS + 26);
                        *H(ARG(0) + 22) = (uint16_t)ARG(3);
                    } else if (ARG(3) != 0) {
                        ARG(3) = (uint32_t)S16(ARROW_LOOKS + 8);
                        ARG(1) = 8;
                        *H(ARG(0) + 84) = (uint16_t)ARG(3);
                    }
                }
            }
        }
        ARG(2) = (uint32_t)S8(ARG(2) + 12);
        if (ARG(2) != 0) {
            ARG(3) = (uint32_t)S16(ARROW_POS);
            *H(ARG(0) + 18) = (uint16_t)ARG(3);
            ARG(2) = (uint32_t)S16(ARROW_POS + 2);
            ARG(1) = ARG(2) + ARG(1);
            *H(ARG(0) + 22) = (uint16_t)ARG(1);
        } else {
            ARG(2) = 0x08A10000u;
        }
        return;
    }
    ARG(1) = 4;
    if (ARG(3) == c->r[8]) {
        ARG(1) = (uint32_t)S8(ARG(2) + 2);
        int on = (int32_t)ARG(1) > 0;
        ARG(1) = 4;
        if (on) {
            *B(ARG(0) + 1) = 1;
            ARG(1) = (uint32_t)S16(ARROW_LOOKS + 6);
            *H(ARG(0) + 84) = (uint16_t)ARG(1);
            ARG(3) = (uint32_t)S16(ARROW_POS + 12);
            *H(ARG(0) + 18) = (uint16_t)ARG(3);
            ARG(1) = (uint32_t)S16(ARROW_POS + 14) + 0x50;
            *H(ARG(0) + 22) = (uint16_t)ARG(1);
            ARG(3) = (uint32_t)S8(ARG(2) + 1);
            ARG(1) = 4;
        }
    }
    if (ARG(3) != ARG(1)) return;
    ARG(1) = (uint32_t)S8(ARG(2) + 2);
    ARG(3) = 1;
    if (ARG(1) != ARG(3)) return;
    ARG(1) = (uint32_t)S8(ARG(2) + 12);
    ARG(2) = 0xFFFFFFFFu;
    int back = ARG(1) == ARG(2);
    ARG(1) = 1;
    if (!back) return;
    *B(ARG(0) + 1) = 1;
    ARG(1) = (uint32_t)S16(ARROW_LOOKS + 6);
    *H(ARG(0) + 84) = (uint16_t)ARG(1);
    ARG(2) = (uint32_t)S16(ARROW_POS + 12);
    *H(ARG(0) + 18) = (uint16_t)ARG(2);
    ARG(1) = (uint32_t)S16(ARROW_POS + 14) + 0x50;
    *H(ARG(0) + 22) = (uint16_t)ARG(1);
}


/* (window, +92 its slot): the current slot's (+1 of 0x09524A28) window glows: its three colours step
 * 4 down to 0x80 or up to 0xC0 (+131 the way, the first colour's step from +48), +136 0x80 and +56 1;
 * the others sit dim (0x40, +136 0xA0, +56 9). */
SFA_FUNC(0888B170, slot_window_glow) {
    static const uint8_t at[12] = { 39, 38, 37, 36, 45, 44, 43, 42, 51, 50, 49, 48 };
    ARG(2) = 0x09524A28u;
    ARG(1) = *B(ARG(0) + 92);
    ARG(2) = *B(ARG(2) + 1);
    if (ARG(2) != ARG(1)) {
        ARG(1) = 0x40;
        for (int k = 0; k < 12; k++) *B(ARG(0) + at[k]) = 0x40;
        ARG(2) = 0xA0;
        ARG(1) = 9;
        *B(ARG(0) + 136) = 0xA0;
        *B(ARG(0) + 56) = 9;
        return;
    }
    ARG(3) = *B(ARG(0) + 48);
    c->r[8] = *B(ARG(0) + 131);
    ARG(2) = ARG(3) - 4;
    ARG(1) = 0x80;
    static const uint8_t ord[12] = { 36, 37, 38, 39, 42, 43, 44, 45, 48, 49, 50, 51 };
    if (c->r[8] == 0) {
        ARG(3) = (int32_t)ARG(2) < 128;
        if (ARG(3) != 0) {
            ARG(2) = c->r[8] ^ 1;
            *B(ARG(0) + 131) = (uint8_t)ARG(2);
            for (int k = 0; k < 12; k++) *B(ARG(0) + at[k]) = 0x80;
        } else {
            for (int k = 0; k < 12; k++) {
                if (ord[k] == 48) { *B(ARG(0) + 48) = (uint8_t)ARG(2); continue; }
                *B(ARG(0) + ord[k]) = (uint8_t)(*B(ARG(0) + ord[k]) - 4);
            }
        }
    } else {
        ARG(2) = (int32_t)ARG(2) < 193;
        int up = ARG(2) != 0;
        ARG(2) = c->r[8] ^ 1;
        if (!up) {
            ARG(3) = 0xC0;
            *B(ARG(0) + 131) = (uint8_t)ARG(2);
            for (int k = 0; k < 12; k++) *B(ARG(0) + at[k]) = 0xC0;
        } else {
            for (int k = 0; k < 12; k++) {
                if (ord[k] == 48) { *B(ARG(0) + 48) = (uint8_t)(ARG(3) + 4); continue; }
                *B(ARG(0) + ord[k]) = (uint8_t)(*B(ARG(0) + ord[k]) + 4);
            }
        }
    }
    ARG(2) = 1;
    *B(ARG(0) + 136) = (uint8_t)ARG(1);
    *B(ARG(0) + 56) = 1;
}



void f_08821368(Cpu *c);
void f_088215C4(Cpu *c);
void f_0882196C(Cpu *c);
void f_088219B0(Cpu *c);
void f_088231C8(Cpu *c);

/* A random 0..3 entry of one of the stack's halfword tables (at sp + t), by 0x08821368. */
static uint32_t flier_pick(Cpu *c, uint32_t t) {
    ARG(0) = c->r[2] & 3;
    ARG(0) += ARG(0);
    ARG(0) = c->r[29] + ARG(0);
    return (uint32_t)S16(ARG(0) + t);
}

/* (flier, +3 its kind): a background flier. Step 0 waits a random 0..63 frames (+82) on its look
 * (0x08A37968 + 48's list by kind), then sets it up: layer +9 3 / 2 / 2 by kind, a random rise
 * (-0x2000..-0x5000 at +96), fall (+100, 0xA00..0xD00) and pull (+108, 0x100..0x160), and starts it
 * 200 + 0..31 left of the camera (0x092E88A0's +18) at 24 - 0..31 moving right for even kinds, or
 * 480 + 0..31 right at 24 + 0..31 moving left for odd ones. Step 1 moves it (paused while 0x092E1228's
 * +37 or +52 is set) until it passes 0x200 right / 0x80 left of the camera or drops to y 337, then it
 * is freed (0x088231C8) (s0..s2 and ra kept at +44, 0x40 frame). */
SFA_FUNC(088B5BB0, background_flier) {
    static const uint16_t rise[4] = { 0xE000, 0xD000, 0xC000, 0xB000 };
    static const uint16_t fall[4] = { 0xA00, 0xB00, 0xC00, 0xD00 };
    static const uint16_t pull[4] = { 0x100, 0x120, 0x140, 0x160 };
    c->r[29] -= 0x40;
    *W(c->r[29] + 44) = c->r[16];
    c->r[16] = ARG(0);
    for (int i = 0; i < 4; i++) {
        *H(c->r[29] + 16 + 2 * i) = rise[i];
        *H(c->r[29] + 24 + 2 * i) = fall[i];
        *H(c->r[29] + 32 + 2 * i) = pull[i];
    }
    ARG(0) = 3; c->r[5] = 2;
    *B(c->r[29] + 40) = (uint8_t)ARG(0);
    *B(c->r[29] + 41) = (uint8_t)c->r[5];
    ARG(0) = *B(c->r[16] + 4);
    *W(c->r[29] + 48) = c->r[17];
    *W(c->r[29] + 52) = c->r[18];
    *W(c->r[29] + 56) = c->r[31];
    *B(c->r[29] + 42) = (uint8_t)c->r[5];
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 5);
        c->r[17] = 0x08A37968u;
        if (ARG(0) == 0) {
            ARG(0) = 1;
            *B(c->r[16] + 5) = (uint8_t)ARG(0);
            f_08821368(c);
            ARG(0) = *B(c->r[16] + 3);
            c->r[5] = c->r[2] & 0x3F;
            ARG(0) <<= 2;
            *H(c->r[16] + 82) = (uint16_t)c->r[5];
            c->r[17] = *W(ARG(0) + c->r[17] + 48);
        } else if (ARG(0) == 1) {
            c->r[5] = 1;
            c->r[18] = *B(c->r[16] + 3);
            ARG(0) = (uint32_t)S16(c->r[16] + 82);
            c->r[18] = (c->r[18] << 2) + c->r[17];
            if (ARG(0) == 0) { ARG(0) = 2; *B(c->r[16] + 5) = (uint8_t)ARG(0); }
            else { ARG(0) -= 1; *H(c->r[16] + 82) = (uint16_t)ARG(0); }
            c->r[17] = *W(c->r[18] + 48);
        } else {
            c->r[5] = 1;
            c->r[18] = *B(c->r[16] + 3);
            *B(c->r[16] + 15) = (uint8_t)c->r[5];
            ARG(0) = (uint32_t)((int32_t)c->r[18] >> 1);
            *B(c->r[16] + 4) = (uint8_t)c->r[5];
            ARG(0) = c->r[29] + ARG(0);
            *B(c->r[16] + 5) = 0;
            ARG(0) = (uint32_t)S8(ARG(0) + 40);
            *B(c->r[16] + 78) = 0;
            *B(c->r[16] + 9) = (uint8_t)ARG(0);
            ARG(0) = 2;
            *B(c->r[16] + 11) = 0;
            *B(c->r[16] + 14) = (uint8_t)ARG(0);
            ARG(0) = 7;
            *H(c->r[16] + 26) = 0;
            c->r[6] = 4;
            *H(c->r[16] + 24) = (uint16_t)ARG(0);
            ARG(0) = 4;
            *H(c->r[16] + 38) = (uint16_t)c->r[6];
            c->r[6] = 7;
            *H(c->r[16] + 86) = (uint16_t)ARG(0);
            *W(c->r[16] + 148) = c->r[6];
            *W(c->r[16] + 164) = c->r[5];
            f_08821368(c);
            *W(c->r[16] + 100) = flier_pick(c, 24);
            f_08821368(c);
            ARG(0) = flier_pick(c, 32);
            c->r[5] = *B(c->r[16] + 3);
            c->r[6] = 0x092F0000u;
            *W(c->r[16] + 108) = ARG(0);
            c->r[18] = 0x092E88A0u;
            ARG(0) = c->r[5] & 1;
            c->r[18] = (uint32_t)S16(c->r[18] + 18);
            if (ARG(0) == 0) {
                f_08821368(c);
                ARG(0) = c->r[18] - (c->r[2] & 0x1F) - 200;
                *H(c->r[16] + 18) = (uint16_t)ARG(0);
                f_08821368(c);
                ARG(0) = c->r[2] & 0x1F;
                c->r[5] = 0x18;
                ARG(0) = c->r[5] - ARG(0);
                *H(c->r[16] + 22) = (uint16_t)ARG(0);
                f_08821368(c);
                ARG(0) = flier_pick(c, 16);
                c->r[5] = *B(c->r[16] + 3);
                *W(c->r[16] + 96) = ARG(0);
                c->r[6] = 0x200;
            } else {
                f_08821368(c);
                ARG(0) = c->r[18] + (c->r[2] & 0x1F) + 0x1E0;
                *H(c->r[16] + 18) = (uint16_t)ARG(0);
                f_08821368(c);
                ARG(0) = (c->r[2] & 0x1F) + 0x18;
                *H(c->r[16] + 22) = (uint16_t)ARG(0);
                f_08821368(c);
                ARG(0) = flier_pick(c, 16);
                c->r[5] = *B(c->r[16] + 3);
                ARG(0) = 0 - ARG(0);
                *W(c->r[16] + 96) = ARG(0);
                c->r[6] = 0xFFFFFE00u;
            }
            ARG(0) = c->r[5] << 2;
            *W(c->r[16] + 104) = c->r[6];
            c->r[17] = *W(ARG(0) + c->r[17] + 48);
        }
        ARG(0) = c->r[16]; c->r[5] = c->r[17];
        f_0882196C(c);
        goto out;
    }
    c->r[5] = 1;
    if (ARG(0) != c->r[5]) {
        c->r[5] = 0x092E0000u;
        ARG(0) = c->r[16]; f_088231C8(c);
        goto out;
    }
    c->r[5] = 0x092E1228u;
    c->r[6] = (uint32_t)S8(c->r[5] + 37);
    c->r[5] = (uint32_t)S8(c->r[5] + 52);
    c->r[5] = c->r[6] | c->r[5];
    if (c->r[5] == 0) {
        c->r[5] = *W(c->r[16] + 16);
        c->r[6] = *W(c->r[16] + 96);
        c->r[7] = *W(c->r[16] + 104);
        c->r[5] += c->r[6];
        c->r[8] = *W(c->r[16] + 20);
        *W(c->r[16] + 16) = c->r[5];
        c->r[5] = c->r[6] + c->r[7];
        c->r[6] = *W(c->r[16] + 100);
        *W(c->r[16] + 96) = c->r[5];
        c->r[5] = *W(c->r[16] + 108);
        c->r[7] = c->r[8] + c->r[6];
        *W(c->r[16] + 20) = c->r[7];
        c->r[5] = c->r[6] + c->r[5];
        c->r[8] = *B(c->r[16] + 3);
        *W(c->r[16] + 100) = c->r[5];
        c->r[5] = (uint32_t)S16(0x092E88A0u + 18);
        c->r[7] = c->r[8] & 1;
        c->r[6] = (uint32_t)S16(c->r[16] + 18);
        int gone;
        if (c->r[7] == 0) {
            c->r[5] += 0x200;
            c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
        } else {
            c->r[5] -= 0x80;
            c->r[5] = (int32_t)c->r[6] < (int32_t)c->r[5];
        }
        gone = c->r[5] != 0;
        if (!gone) {
            c->r[5] = (uint32_t)S16(c->r[16] + 22);
            c->r[5] = (int32_t)c->r[5] < 337;
            gone = c->r[5] == 0;
        }
        if (gone) { ARG(0) += 1; *B(c->r[16] + 4) = (uint8_t)ARG(0); }
        ARG(0) = c->r[16]; f_088219B0(c);
    }
    ARG(0) = c->r[16]; f_088215C4(c);
out:
    c->r[16] = *W(c->r[29] + 44);
    c->r[17] = *W(c->r[29] + 48);
    c->r[18] = *W(c->r[29] + 52);
    c->r[31] = *W(c->r[29] + 56);
    c->r[29] += 0x40;
}



void f_089D8D40(Cpu *c);

/* (effect): the effect placed on its parent's (+88) frame (0x089D8D40). */
SFA_FUNC(089D3638, effect_on_parent) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = *W(ARG(0) + 88);
    f_089D8D40(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}



void f_088215C4(Cpu *c);
void f_08821AA8(Cpu *c);
void f_089CEF6C(Cpu *c);
void f_089CF330(Cpu *c);

/* Two steps on the same object (s0 kept at +16, ra at +20, 0x20 frame). */
static void two_steps(Cpu *c, void (*f1)(Cpu *), uint32_t b1, void (*f2)(Cpu *), uint32_t b2) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = b1; f1(c);
    ARG(0) = c->r[16]; c->r[31] = b2; f2(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): 0x089CF330 then drawn (0x088215C4). */
SFA_FUNC(089CF2B4, step_f330_draw) { two_steps(c, f_089CF330, 0x089CF2C8u, f_088215C4, 0x089CF2D0u); }

/* (obj): 0x089CEF6C then 0x08821AA8. */
SFA_FUNC(089D1DA8, step_ef6c_then_1aa8) { two_steps(c, f_089CEF6C, 0x089D1DBCu, f_08821AA8, 0x089D1DC4u); }



void f_08821044(Cpu *c);
void f_08821AA8(Cpu *c);
void f_089CF024(Cpu *c);
void f_089CF0A4(Cpu *c);
void f_089D8BF8(Cpu *c);
void f_089D8C40(Cpu *c);
void f_089D8EF4(Cpu *c);

/* (obj): 0x08821044, 0x089CF024 and 0x089CF0A4, the state (+5) on unless +78, then 0x08821AA8. */
SFA_FUNC(089D4C50, steps_step5_1aa8) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08821044(c);
    ARG(0) = c->r[16]; f_089CF024(c);
    ARG(0) = c->r[16]; f_089CF0A4(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 78);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 5) + 1;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
    }
    ARG(0) = c->r[16]; f_08821AA8(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): x (+16) moved by its speed (+96), 0x089CF024, then the state (+5) on unless +78. */
SFA_FUNC(089D377C, move_cf024_step5) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *W(c->r[16] + 16);
    c->r[6] = *W(c->r[16] + 96);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] += c->r[6];
    *W(c->r[16] + 16) = c->r[5];
    f_089CF024(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 78);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 5) + 1;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj, arg): the countdown (+82); below 0 0x089D8EF4 (obj, arg); then 0x08821AA8. */
SFA_FUNC(089D4B68, countdown_8ef4) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S16(ARG(0) + 82) - 1;
    c->r[7] = c->r[6] << 16;
    *H(ARG(0) + 82) = (uint16_t)c->r[6];
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[6] = (uint32_t)((int32_t)c->r[7] >> 16);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[5];
    if ((int32_t)c->r[6] < 0) {
        c->r[5] = ARG(0);
        ARG(0) = c->r[16]; f_089D8EF4(c);
    }
    ARG(0) = c->r[16]; f_08821AA8(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): once the owner is gone (+75 negative) the state (+5) on, 0x089D8BF8 and 0x089D8C40 (obj,
 * 0x13); else 0x08821AA8. */
SFA_FUNC(089D2C1C, gone_8bf8_8c40) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) {
        c->r[5] = *B(c->r[16] + 5);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 5) = (uint8_t)c->r[5];
        f_089D8BF8(c);
        ARG(0) = c->r[16];
        c->r[5] = 0x13; f_089D8C40(c);
    } else { ARG(0) = c->r[16]; f_08821AA8(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_08821AA8(Cpu *c);
void f_089CF024(Cpu *c);
void f_089D8C40(Cpu *c);
void f_089D97C0(Cpu *c);
void f_089DA5DC(Cpu *c);
void f_089DBF60(Cpu *c);
void f_089DC0A8(Cpu *c);

/* x (+16) moved by the speed (+96), 0x089CF024, then without +78 the state (+5) on and 0x089D8C40
 * (obj, look), else 0x08821AA8. */
static void move_cf024_look(Cpu *c, uint32_t look, uint32_t b1, uint32_t b2, uint32_t b3) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *W(c->r[16] + 16);
    c->r[6] = *W(c->r[16] + 96);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] += c->r[6];
    *W(c->r[16] + 16) = c->r[5];
    c->r[31] = b1; f_089CF024(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 78);
    if (ARG(0) == 0) {
        c->r[5] = *B(c->r[16] + 5);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 5) = (uint8_t)c->r[5];
        c->r[5] = look; c->r[31] = b2; f_089D8C40(c);
    } else { ARG(0) = c->r[16]; c->r[31] = b3; f_08821AA8(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): moved, then look 0x1A. */
SFA_FUNC(089CFB80, move_look_1a) { move_cf024_look(c, 0x1A, 0x089CFBA4u, 0x089CFBC8u, 0x089CFBD8u); }

/* (obj): moved, then look 0x18. */
SFA_FUNC(089D01F0, move_look_18_a) { move_cf024_look(c, 0x18, 0x089D0214u, 0x089D0238u, 0x089D0248u); }

/* (obj): moved, then look 0x1F. */
SFA_FUNC(089D0720, move_look_1f) { move_cf024_look(c, 0x1F, 0x089D0744u, 0x089D0768u, 0x089D0778u); }

/* (obj): moved, then look 0x18 (a second kind). */
SFA_FUNC(089D09AC, move_look_18_b) { move_cf024_look(c, 0x18, 0x089D09D0u, 0x089D09F4u, 0x089D0A04u); }

/* (obj): moved, then look 0x18. */
SFA_FUNC(089D0F54, move_look_18_c) { move_cf024_look(c, 0x18, 0x089D0F78u, 0x089D0F9Cu, 0x089D0FACu); }

/* (obj): moved; without +78 the state (+5) on, +123 -1 and 0x089D97C0 (obj, 7, +138). */
SFA_FUNC(089D3B6C, move_step5_97c0) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *W(c->r[16] + 16);
    c->r[6] = *W(c->r[16] + 96);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] += c->r[6];
    *W(c->r[16] + 16) = c->r[5];
    f_089CF024(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 78);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 5);
        c->r[5] = 0xFFFFFFFFu;
        ARG(0) += 1;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
        c->r[6] = (uint32_t)S8(c->r[16] + 138);
        *B(c->r[16] + 123) = (uint8_t)c->r[5];
        ARG(0) = c->r[16];
        c->r[5] = 7; f_089D97C0(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): moved, then look 0. */
SFA_FUNC(089D3D24, move_look_0_a) { move_cf024_look(c, 0, 0x089D3D48u, 0x089D3D6Cu, 0x089D3D7Cu); }

/* (obj): moved, then look 0. */
SFA_FUNC(089D3E6C, move_look_0_b) { move_cf024_look(c, 0, 0x089D3E90u, 0x089D3EB4u, 0x089D3EC4u); }

/* (obj, arg): the state (+4) on, 0x089DBF60, 0x089DC0A8 (obj, 0), +82 7 / +83 0 and 0x089DA5DC
 * (obj, arg). */
SFA_FUNC(089D9EB8, step4_bf60_a5dc) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 4);
    *W(c->r[29] + 20) = c->r[17];
    ARG(0) += 1;
    c->r[17] = c->r[5];
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; f_089DBF60(c);
    ARG(0) = c->r[16];
    c->r[5] = 0; f_089DC0A8(c);
    ARG(0) = 7;
    c->r[5] = c->r[16] + 0x52;
    *B(c->r[5]) = (uint8_t)ARG(0);
    *B(c->r[5] + 1) = 0;
    ARG(0) = c->r[16];
    c->r[5] = c->r[17]; f_089DA5DC(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}



void f_08821044(Cpu *c);
void f_08821AA8(Cpu *c);
void f_089CEF6C(Cpu *c);
void f_089CF024(Cpu *c);
void f_089CF0A4(Cpu *c);
void f_089D8BF8(Cpu *c);
void f_089D8C40(Cpu *c);
void f_089D9864(Cpu *c);

/* 0x08821044, 0x089CF024 and 0x089CF0A4; without +78 the state (+5) on and 0x089D8C40 (obj, the
 * look byte at +at), else 0x08821AA8. */
static void steps_look_by(Cpu *c, uint32_t at, uint32_t b1, uint32_t b2, uint32_t b3, uint32_t b4, uint32_t b5) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = b1; f_08821044(c);
    ARG(0) = c->r[16]; c->r[31] = b2; f_089CF024(c);
    ARG(0) = c->r[16]; c->r[31] = b3; f_089CF0A4(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 78);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 5);
        c->r[5] = (uint32_t)S8(c->r[16] + at);
        ARG(0) += 1;
        c->r[5] <<= 24;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
        c->r[5] = (uint32_t)((int32_t)c->r[5] >> 24) & 0xFFFF;
        ARG(0) = c->r[16]; c->r[31] = b4; f_089D8C40(c);
    } else { ARG(0) = c->r[16]; c->r[31] = b5; f_08821AA8(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* The effect's frame (+121) from its animation (+28's +8 entry, 12 bytes each, of 0x09358BE0's
 * +276 list) byte +1; on a change to non-zero 0x089D9864 (obj, frame + delta, +138). */
static void anim_frame_9864(Cpu *c, uint32_t delta, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 28);
    c->r[5] = *H(c->r[5] + 8);
    c->r[6] = 0x09358BE0u;
    c->r[7] = c->r[5] + c->r[5];
    c->r[6] = *W(c->r[6] + 276);
    c->r[5] += c->r[7];
    c->r[5] <<= 2;
    c->r[5] = c->r[6] + c->r[5];
    c->r[6] = (uint32_t)S8(ARG(0) + 121);
    c->r[5] = *B(c->r[5] + 1);
    c->r[6] &= 0xFF;
    *W(c->r[29] + 16) = c->r[31];
    int same = c->r[5] == c->r[6];
    c->r[6] = c->r[5] << 24;
    if (!same) {
        *B(ARG(0) + 121) = (uint8_t)c->r[5];
        c->r[5] = (uint32_t)((int32_t)c->r[6] >> 24);
        if (c->r[5] != 0) {
            c->r[5] = (uint32_t)S8(ARG(0) + 121);
            c->r[6] = (uint32_t)S8(ARG(0) + 138);
            c->r[5] += delta;
            c->r[31] = back; f_089D9864(c);
        }
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): steps, then the look from +138. */
SFA_FUNC(089D20E0, steps_look_138) { steps_look_by(c, 138, 0x089D20F4u, 0x089D20FCu, 0x089D2104u, 0x089D2134u, 0x089D2144u); }

/* (obj): the countdown (+82); below 0 the state (+5) on, 0x089D8BF8 and 0x089D8C40 (obj, 0), else
 * 0x08821AA8. */
SFA_FUNC(089D39F0, countdown_8bf8_8c40) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S16(ARG(0) + 82) - 1;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[6] = c->r[5] << 16;
    *H(ARG(0) + 82) = (uint16_t)c->r[5];
    ARG(0) = (uint32_t)((int32_t)c->r[6] >> 16);
    *W(c->r[29] + 20) = c->r[31];
    if ((int32_t)ARG(0) < 0) {
        c->r[5] = *B(c->r[16] + 5);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 5) = (uint8_t)c->r[5];
        f_089D8BF8(c);
        ARG(0) = c->r[16];
        c->r[5] = 0; f_089D8C40(c);
    } else { ARG(0) = c->r[16]; f_08821AA8(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj, counter): 0x089CEF6C; once the counter's +2 reaches its +80 the state (+5) on with +96 /
 * +104 from +100 / +108; then 0x08821AA8. */
SFA_FUNC(089D46BC, ef6c_count_step5) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = c->r[5];
    f_089CEF6C(c);
    ARG(0) = (uint32_t)S16(c->r[17] + 2);
    c->r[5] = (uint32_t)S8(c->r[16] + 80);
    ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 5);
        c->r[5] = *W(c->r[16] + 100);
        ARG(0) += 1;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
        ARG(0) = *W(c->r[16] + 108);
        *W(c->r[16] + 96) = c->r[5];
        *W(c->r[16] + 104) = ARG(0);
    }
    ARG(0) = c->r[16]; f_08821AA8(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (effect): its frame, 0x089D9864 with frame - 60. */
SFA_FUNC(089D28B4, anim_frame_minus60) { anim_frame_9864(c, 0xFFFFFFC4u, 0x089D2914u); }

/* (effect): its frame, 0x089D9864 with frame - 56. */
SFA_FUNC(089D2920, anim_frame_minus56) { anim_frame_9864(c, 0xFFFFFFC8u, 0x089D2980u); }

/* (obj): with +78 moved (+16 by +96) and 0x089CF024; with +77 the state (+5) on and the facing (+11)
 * flipped; then 0x08821AA8. */
SFA_FUNC(089D3F7C, move_flip_1aa8) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 78);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        c->r[5] = *W(c->r[16] + 16);
        c->r[6] = *W(c->r[16] + 96);
        ARG(0) = c->r[16];
        c->r[5] += c->r[6];
        *W(c->r[16] + 16) = c->r[5];
        f_089CF024(c);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 5);
        c->r[5] = *B(c->r[16] + 11);
        ARG(0) += 1;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
        ARG(0) = c->r[5] ^ 1;
        *B(c->r[16] + 11) = (uint8_t)ARG(0);
    }
    ARG(0) = c->r[16]; f_08821AA8(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_0888845C(Cpu *c);

/* (obj): its timer (+112) counted down; while it lasts 0x0888845C, at the end step +129 on with
 * +141 / +140 / +6 reset and +10 0x50 (0x100 with +92). */
SFA_FUNC(0888833C, timer112_step) {
    c->r[29] -= 0x20;
    ARG(2) = *W(ARG(0) + 112) - 1;
    *W(c->r[29] + 16) = c->r[31];
    *W(ARG(0) + 112) = ARG(2);
    if ((int32_t)ARG(2) >= 0) { f_0888845C(c); }
    else {
        ARG(1) = *B(ARG(0) + 129) + 1;
        ARG(2) = 1;
        *B(ARG(0) + 129) = (uint8_t)ARG(1);
        *B(ARG(0) + 141) = 0;
        *B(ARG(0) + 140) = (uint8_t)ARG(2);
        ARG(1) = *B(ARG(0) + 92);
        *H(ARG(0) + 6) = 0;
        ARG(1) = ARG(1) != 0 ? 0x100 : 0x50;
        *H(ARG(0) + 10) = (uint16_t)ARG(1);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}



void f_088215C4(Cpu *c);
void f_08821AA8(Cpu *c);
void f_089CEF6C(Cpu *c);
void f_089D1394(Cpu *c);
void f_089D3C4C(Cpu *c);
void f_089D44D4(Cpu *c);

/* Until the counter's +2 reaches the object's +119: by its +5 first (zero) or next with (obj,
 * counter), then drawn; once reached step 2 (+4). */
static void until_count(Cpu *c, void (*first)(Cpu *), uint32_t b1, void (*next)(Cpu *), uint32_t b2,
                        uint32_t b3) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 119) & 0xFF;
    c->r[7] = (uint32_t)S16(c->r[5] + 2);
    c->r[6] = (uint32_t)((int32_t)(c->r[6] << 16) >> 16);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[6] = (int32_t)c->r[7] < (int32_t)c->r[6];
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[5];
    if (c->r[6] != 0) {
        c->r[5] = *B(c->r[16] + 5);
        int on = c->r[5] != 0;
        c->r[5] = ARG(0);
        ARG(0) = c->r[16];
        if (on) { c->r[31] = b2; next(c); }
        else { c->r[31] = b1; first(c); }
        ARG(0) = c->r[16]; c->r[31] = b3; f_088215C4(c);
    } else {
        ARG(0) = 2;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj, counter): until the count, 0x089D1394 then 0x08821AA8. */
SFA_FUNC(089D1318, until_count_1394) { until_count(c, f_089D1394, 0x089D135Cu, f_08821AA8, 0x089D136Cu, 0x089D1374u); }

/* (obj, counter): until the count, 0x089D3C4C then 0x089CEF6C. */
SFA_FUNC(089D3BD0, until_count_3c4c) { until_count(c, f_089D3C4C, 0x089D3C14u, f_089CEF6C, 0x089D3C24u, 0x089D3C2Cu); }

/* (obj, counter): until the count, 0x089D44D4 then 0x08821AA8. */
SFA_FUNC(089D4458, until_count_44d4) { until_count(c, f_089D44D4, 0x089D449Cu, f_08821AA8, 0x089D44ACu, 0x089D44B4u); }


void f_08821044(Cpu *c);
void f_088215C4(Cpu *c);
void f_08821AA8(Cpu *c);
void f_089CF024(Cpu *c);
void f_089CFCE4(Cpu *c);
void f_089CFD70(Cpu *c);
void f_089D032C(Cpu *c);
void f_089D038C(Cpu *c);
void f_089D15CC(Cpu *c);
void f_089D1614(Cpu *c);
void f_089D16E0(Cpu *c);
void f_089D1744(Cpu *c);
void f_089D44D4(Cpu *c);
void f_089D4804(Cpu *c);
void f_089D4878(Cpu *c);
void f_089D4980(Cpu *c);
void f_089D49D8(Cpu *c);
void f_089D8BF8(Cpu *c);
void f_089D8C40(Cpu *c);
void f_089D8EEC(Cpu *c);
void f_089D97C0(Cpu *c);

static void until_count_tails491(Cpu *c, void (*first)(Cpu *), uint32_t b1, void (*next)(Cpu *), uint32_t b2,
                        uint32_t b3) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 119) & 0xFF;
    c->r[7] = (uint32_t)S16(c->r[5] + 2);
    c->r[6] = (uint32_t)((int32_t)(c->r[6] << 16) >> 16);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[6] = (int32_t)c->r[7] < (int32_t)c->r[6];
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[5];
    if (c->r[6] != 0) {
        c->r[5] = *B(c->r[16] + 5);
        int on = c->r[5] != 0;
        c->r[5] = ARG(0);
        ARG(0) = c->r[16];
        if (on) { c->r[31] = b2; next(c); }
        else { c->r[31] = b1; first(c); }
        ARG(0) = c->r[16]; c->r[31] = b3; f_088215C4(c);
    } else {
        ARG(0) = 2;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj, counter): until the count, the step's (+5) handler from the table (obj, counter), then mid
 * and 0x088215C4; then the state (+4) 2. */
static void until_table(Cpu *c, uint32_t table, uint32_t bi, void (*mid)(Cpu *), uint32_t bm,
                        uint32_t be) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 119) & 0xFF;
    c->r[7] = (uint32_t)S16(c->r[5] + 2);
    c->r[6] = (uint32_t)((int32_t)(c->r[6] << 16) >> 16);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[6] = (int32_t)c->r[7] < (int32_t)c->r[6];
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[5];
    if (c->r[6] != 0) {
        c->r[5] = ARG(0);
        ARG(0) = (*B(c->r[16] + 5) << 2) + table;
        c->r[6] = table;
        c->r[6] = *W(ARG(0));
        ARG(0) = c->r[16]; c->r[31] = bi; rt_call_indirect(c, c->r[6]);
        ARG(0) = c->r[16]; c->r[31] = bm; mid(c);
        ARG(0) = c->r[16]; c->r[31] = be; f_088215C4(c);
    } else {
        ARG(0) = 2;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj, counter): until the count, a at step 0 or b at step 1 (obj, counter), then 0x088215C4;
 * then the state (+4) 2. */
static void until_step2(Cpu *c, void (*a)(Cpu *), uint32_t ba, void (*b)(Cpu *), uint32_t bb,
                        uint32_t be) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 119) & 0xFF;
    c->r[7] = (uint32_t)S16(c->r[5] + 2);
    c->r[6] = (uint32_t)((int32_t)(c->r[6] << 16) >> 16);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[6] = (int32_t)c->r[7] < (int32_t)c->r[6];
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[5];
    if (c->r[6] != 0) {
        c->r[5] = *B(c->r[16] + 5);
        c->r[6] = 1;
        if (c->r[5] == 0) { c->r[5] = ARG(0); ARG(0) = c->r[16]; c->r[31] = ba; a(c); }
        else {
            int one = c->r[5] == c->r[6];
            c->r[5] = ARG(0);
            if (one) { ARG(0) = c->r[16]; c->r[31] = bb; b(c); }
        }
        ARG(0) = c->r[16]; c->r[31] = be; f_088215C4(c);
    } else {
        ARG(0) = 2;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

SFA_FUNC(089CFC64, until_count_fce4) { until_count_tails491(c, f_089CFCE4, 0x089CFCACu, f_089CFD70, 0x089CFCBCu, 0x089CFCC4u); }

/* (obj, counter): until the count 0x089D032C (or 0x089D038C once started) on (obj, counter); then
 * the state (+4) 2. */
SFA_FUNC(089D02A8, until_count_032c) {
    c->r[29] -= 0x20;
    ARG(2) = *B(ARG(0) + 119) & 0xFF;
    ARG(3) = ARG(1);
    ARG(1) = (uint32_t)S16(ARG(3) + 2);
    ARG(2) = (uint32_t)((int32_t)(ARG(2) << 16) >> 16);
    ARG(2) = (int32_t)ARG(1) < (int32_t)ARG(2);
    ARG(1) = ARG(0);
    *W(c->r[29] + 16) = c->r[31];
    ARG(0) = ARG(3);
    if (ARG(2) != 0) {
        ARG(2) = *B(ARG(1) + 5);
        int on = ARG(2) != 0;
        ARG(2) = ARG(0);
        ARG(0) = ARG(1);
        ARG(1) = ARG(2);
        if (on) { f_089D038C(c); }
        else { f_089D032C(c); }
    } else {
        ARG(0) = 2;
        *B(ARG(1) + 4) = (uint8_t)ARG(0);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): x (+16) moved by its speed, 0x089CF024; on the ground (+78 clear) the step (+5) on,
 * 0x089D97C0 (0xC), +121 cleared, +82 2 and 0x089D8C40 (0x1C); else 0x08821AA8. */
SFA_FUNC(089D1060, move_land_8c40) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *W(c->r[16] + 16);
    c->r[6] = *W(c->r[16] + 96);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] += c->r[6];
    *W(c->r[16] + 16) = c->r[5];
    f_089CF024(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 78);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 5);
        c->r[6] = (uint32_t)S8(c->r[16] + 138);
        ARG(0) += 1;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = 0xC; f_089D97C0(c);
        ARG(0) = 2;
        *B(c->r[16] + 121) = 0;
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = 0x1C; f_089D8C40(c);
    } else { ARG(0) = c->r[16]; f_08821AA8(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

SFA_FUNC(089D1660, until_count_16e0) { until_count_tails491(c, f_089D16E0, 0x089D16A8u, f_089D1744, 0x089D16B8u, 0x089D16C0u); }

/* (obj, counter): until the count, 0x089D44D4 then (once started 0x08821044 and 0x08821AA8)
 * 0x088215C4; then the state (+4) 2. */
SFA_FUNC(089D453C, until_count_44d4_453c) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 119) & 0xFF;
    c->r[7] = (uint32_t)S16(c->r[5] + 2);
    c->r[6] = (uint32_t)((int32_t)(c->r[6] << 16) >> 16);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[6] = (int32_t)c->r[7] < (int32_t)c->r[6];
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[5];
    if (c->r[6] != 0) {
        c->r[5] = *B(c->r[16] + 5);
        int on = c->r[5] != 0;
        c->r[5] = ARG(0);
        ARG(0) = c->r[16];
        if (on) {
            f_08821044(c);
            ARG(0) = c->r[16]; f_08821AA8(c);
        } else { f_089D44D4(c); }
        ARG(0) = c->r[16]; f_088215C4(c);
    } else {
        ARG(0) = 2;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

SFA_FUNC(089D4784, until_count_4804) { until_count_tails491(c, f_089D4804, 0x089D47CCu, f_089D4878, 0x089D47DCu, 0x089D47E4u); }

SFA_FUNC(089D4900, until_count_4980) { until_count_tails491(c, f_089D4980, 0x089D4948u, f_089D49D8, 0x089D4958u, 0x089D4960u); }

SFA_FUNC(089CFFF0, until_table_64f4) { until_table(c, 0x08AB64F4u, 0x089D0044u, f_089D8EEC, 0x089D004Cu, 0x089D0054u); }

SFA_FUNC(089D016C, until_table_6500) { until_table(c, 0x08AB6500u, 0x089D01C0u, f_089D8EEC, 0x089D01C8u, 0x089D01D0u); }

/* (obj): 0x08821044; on landing (the floor not above y) the step (+5) on, 0x089D8BF8 and
 * 0x089D8C40 (0x2A, or 0x25 at +73 30); else 0x08821AA8; then 0x088215C4. */
SFA_FUNC(089D0BD0, land_8c40) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08821044(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132) & 0xFFFF;
    c->r[5] = (uint32_t)S16(c->r[16] + 22) & 0xFFFF;
    ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (ARG(0) == 0) {
        c->r[5] = *B(c->r[16] + 5);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 5) = (uint8_t)c->r[5];
        f_089D8BF8(c);
        c->r[5] = (uint32_t)S8(c->r[16] + 73);
        ARG(0) = 0x2A;
        c->r[6] = 0x1E;
        if (c->r[5] == c->r[6]) ARG(0) = 0x25;
        c->r[5] = ARG(0);
        ARG(0) = c->r[16]; f_089D8C40(c);
    } else { ARG(0) = c->r[16]; f_08821AA8(c); }
    ARG(0) = c->r[16]; f_088215C4(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

SFA_FUNC(089D1544, until_step2_15cc) { until_step2(c, f_089D15CC, 0x089D158Cu, f_089D1614, 0x089D15A4u, 0x089D15ACu); }

/* (obj): moved (x by its speed, the speed by +104), 0x089CF024; on the ground (+78 clear) the step
 * (+5) on with speed -2, step 0.5 and +92 2.0; then 0x08821AA8. */
SFA_FUNC(089D463C, move_bounce) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *W(c->r[16] + 16);
    c->r[5] = *W(c->r[16] + 96);
    c->r[6] = *W(c->r[16] + 104);
    ARG(0) += c->r[5];
    *W(c->r[16] + 16) = ARG(0);
    ARG(0) = c->r[5] + c->r[6];
    *W(c->r[16] + 96) = ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; f_089CF024(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 78);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 5);
        c->r[5] = 0xFFFE0000u;
        ARG(0) += 1;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
        ARG(0) = 0x8000;
        *W(c->r[16] + 96) = c->r[5];
        *W(c->r[16] + 104) = ARG(0);
        ARG(0) = c->r[16] + 0x58;
        c->r[5] = 0x20000;
        *W(ARG(0) + 4) = c->r[5];
    }
    ARG(0) = c->r[16]; f_08821AA8(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_08821044(Cpu *c);
void f_08821AA8(Cpu *c);
void f_089CF024(Cpu *c);

/* (obj): 0x08821044; the step (+104) dropped once falling slower than -2; 0x089CF024; on the
 * ground (+78 clear) the step (+5) on with speed 1, step -0.5 and +92 -1.0; then 0x08821AA8. */
SFA_FUNC(089D1D1C, move_bounce_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08821044(c);
    ARG(0) = *W(c->r[16] + 104);
    if (ARG(0) != 0) {
        ARG(0) = *W(c->r[16] + 96);
        c->r[5] = 0xFFFE0000u;
        ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
        if (ARG(0) == 0) *W(c->r[16] + 104) = 0;
    }
    ARG(0) = c->r[16]; f_089CF024(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 78);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 5);
        c->r[5] = 0x10000;
        ARG(0) += 1;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
        ARG(0) = 0xFFFF8000u;
        *W(c->r[16] + 96) = c->r[5];
        *W(c->r[16] + 104) = ARG(0);
        ARG(0) = c->r[16] + 0x58;
        c->r[5] = 0xFFFF0000u;
        *W(ARG(0) + 4) = c->r[5];
    }
    ARG(0) = c->r[16]; f_08821AA8(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_08821044(Cpu *c);
void f_088215C4(Cpu *c);
void f_08821AA8(Cpu *c);
void f_089D2454(Cpu *c);
void f_089D2478(Cpu *c);
void f_089D2D18(Cpu *c);

/* (obj, counter): until the count, step 0 0x089D2454, steps 1 and 2 0x089D2478 (obj, counter); then
 * 0x088215C4; at the count the state (+4) 2. */
SFA_FUNC(089D23B0, until_step3_2454) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 119) & 0xFF;
    c->r[7] = (uint32_t)S16(c->r[5] + 2);
    c->r[6] = (uint32_t)((int32_t)(c->r[6] << 16) >> 16);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[6] = (int32_t)c->r[7] < (int32_t)c->r[6];
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[5];
    if (c->r[6] != 0) {
        c->r[5] = *B(c->r[16] + 5);
        c->r[6] = 1;
        if (c->r[5] == 0) { c->r[5] = ARG(0); ARG(0) = c->r[16]; f_089D2454(c); }
        else {
            int one = c->r[5] == c->r[6];
            c->r[6] = 2;
            if (one) { c->r[5] = ARG(0); ARG(0) = c->r[16]; f_089D2478(c); }
            else {
                int two = c->r[5] == c->r[6];
                c->r[5] = ARG(0);
                if (two) { ARG(0) = c->r[16]; f_089D2478(c); }
            }
        }
        ARG(0) = c->r[16]; f_088215C4(c);
    } else {
        ARG(0) = 2;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): 0x08821044; falling (+100 negative) steps it on (+5); else its parent's animation frame
 * entry (0x09358BE0 +276 table) picks a new +121, with 0x089D2D18 on change; then 0x08821AA8. */
SFA_FUNC(089D2B0C, frame_pick_2d18) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08821044(c);
    ARG(0) = *W(c->r[16] + 100);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = *B(c->r[16] + 5) + 1;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
    } else {
        ARG(0) = *W(c->r[16] + 88);
        c->r[5] = 0x09358BE0u;
        ARG(0) = *W(ARG(0) + 28);
        ARG(0) = *H(ARG(0) + 8);
        c->r[5] = *W(c->r[5] + 276);
        c->r[6] = ARG(0) + ARG(0);
        ARG(0) += c->r[6];
        ARG(0) <<= 2;
        ARG(0) = c->r[5] + ARG(0);
        ARG(0) = *B(ARG(0) + 1);
        if (ARG(0) != 0) {
            c->r[5] = (uint32_t)S8(c->r[16] + 121) & 0xFF;
            if (ARG(0) != c->r[5]) {
                *B(c->r[16] + 121) = (uint8_t)ARG(0);
                ARG(0) = c->r[16]; f_089D2D18(c);
                goto done;
            }
        }
    }
    ARG(0) = c->r[16]; f_08821AA8(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_08821AA8(Cpu *c);
void f_089D8C40(Cpu *c);
void f_089D97C0(Cpu *c);

/* (obj): with +75 negative the step (+5) on by 2 and 0x089D8C40 (0x19); else its animation frame
 * entry (0x09358BE0 +276 table) with +1 set steps it on and 0x089D97C0 (0xD); then 0x08821AA8. */
SFA_FUNC(089D0878, hit_or_frame_97c0) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) {
        c->r[5] = *B(c->r[16] + 5);
        ARG(0) = c->r[16];
        c->r[5] += 2;
        *B(c->r[16] + 5) = (uint8_t)c->r[5];
        c->r[5] = 0x19; f_089D8C40(c);
    } else {
        ARG(0) = *W(c->r[16] + 28);
        c->r[5] = 0x09358BE0u;
        ARG(0) = *H(ARG(0) + 8);
        c->r[6] = ARG(0) + ARG(0);
        c->r[5] = *W(c->r[5] + 276);
        ARG(0) += c->r[6];
        ARG(0) <<= 2;
        ARG(0) = c->r[5] + ARG(0);
        ARG(0) = *B(ARG(0) + 1);
        if (ARG(0) != 0) {
            ARG(0) = *B(c->r[16] + 5);
            c->r[6] = (uint32_t)S8(c->r[16] + 138);
            ARG(0) += 1;
            *B(c->r[16] + 5) = (uint8_t)ARG(0);
            ARG(0) = c->r[16];
            c->r[5] = 0xD; f_089D97C0(c);
        }
        ARG(0) = c->r[16]; f_08821AA8(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_089CCEC0(Cpu *c);
void f_089DA230(Cpu *c);
void f_089DA5DC(Cpu *c);
void f_089DBF60(Cpu *c);
void f_089DC0A8(Cpu *c);

/* (obj, arg): the state (+4) on, 0x089DBF60, +88 from -+100, 0x089DA230 and 0x089DC0A8 (+24) by
 * 0x092E125B, +171 from the first side's, 0x089CCEC0 for character 0x29, then 0x089DA5DC (obj,
 * arg). */
SFA_FUNC(089DA174, setup_side_a5dc) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = ARG(0);
    ARG(0) = *B(c->r[17] + 4);
    *W(c->r[29] + 16) = c->r[16];
    ARG(0) += 1;
    c->r[16] = c->r[5];
    *B(c->r[17] + 4) = (uint8_t)ARG(0);
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[31];
    ARG(0) = c->r[17]; f_089DBF60(c);
    ARG(0) = *W(c->r[17] + 100);
    c->r[5] = c->r[17] + 0x58;
    ARG(0) = 0 - ARG(0);
    *W(c->r[5]) = ARG(0);
    c->r[18] = 0x092E1228u;
    ARG(0) = (uint32_t)S8(c->r[18] + 51) & 0xFFFF;
    f_089DA230(c);
    c->r[5] = (uint32_t)S8(c->r[18] + 51);
    ARG(0) = c->r[17];
    c->r[5] = (c->r[5] + 0x18) & 0xFFFF;
    f_089DC0A8(c);
    ARG(0) = 0x092E3EA0u;
    c->r[5] = (uint32_t)S8(ARG(0) + 171);
    *B(c->r[17] + 171) = (uint8_t)c->r[5];
    ARG(0) = (uint32_t)S8(ARG(0) + 338);
    c->r[6] = 0x29;
    int other = ARG(0) != c->r[6];
    ARG(0) = c->r[17];
    if (!other) { f_089CCEC0(c); ARG(0) = c->r[17]; }
    c->r[5] = c->r[16]; f_089DA5DC(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}



void f_08821AA8(Cpu *c);
void f_089D2D18(Cpu *c);
void f_089D8C40(Cpu *c);

/* (obj): its parent's animation frame entry (0x09358BE0 +276 table) giving a new non-zero +121: with
 * the +300 table's +13 at 13 the step (+5) on and 0x089D2D18, else 0x089D8C40 (0x11, or 0xE with
 * bit 1); otherwise 0x08821AA8. */
SFA_FUNC(089D2A38, parent_frame_pick) {
    c->r[29] -= 0x20;
    ARG(1) = *W(ARG(0) + 88);
    ARG(1) = *W(ARG(1) + 28);
    ARG(1) = *H(ARG(1) + 8);
    ARG(2) = 0x09358BE0u;
    c->r[8] = ARG(1) + ARG(1);
    ARG(3) = *W(ARG(2) + 276);
    ARG(1) += c->r[8];
    ARG(1) <<= 2;
    ARG(1) = ARG(3) + ARG(1);
    ARG(1) = *B(ARG(1) + 1);
    *W(c->r[29] + 16) = c->r[31];
    int skip = ARG(1) == 0;
    if (!skip) {
        ARG(3) = (uint32_t)S8(ARG(0) + 121) & 0xFF;
        skip = ARG(1) == ARG(3);
    }
    if (skip) { f_08821AA8(c); }
    else {
        *B(ARG(0) + 121) = (uint8_t)ARG(1);
        ARG(1) = *W(ARG(2) + 300);
        ARG(2) = (uint32_t)S8(ARG(0) + 121);
        ARG(3) = (ARG(2) << 5) + 0xFFFFF880u;
        ARG(1) += ARG(3);
        ARG(1) = *B(ARG(1) + 13);
        ARG(3) = 0xD;
        int thirteen = ARG(1) == ARG(3);
        ARG(1) = ARG(2) & 2;
        if (thirteen) {
            ARG(2) = *B(ARG(0) + 5) + 1;
            *B(ARG(0) + 5) = (uint8_t)ARG(2);
            f_089D2D18(c);
        } else if (ARG(1) == 0) { ARG(1) = 0x11; f_089D8C40(c); }
        else { ARG(1) = 0xE; f_089D8C40(c); }
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}



void f_08822EAC(Cpu *c);
void f_089DA3E0(Cpu *c);

/* One 089D9F44 copy: 0x08822EAC (0x4F, 0x14) and on a slot the owner (s1) copied in: +88, the
 * +73/+118/+119/+116/+12/+13/+9 bytes, +137 the mark, +138 0, then +86/+148/+164 (5, +148, 1 when
 * the owner's +137 is clear). Returns 0 with a0 the owner when none was free. */
static int copy_spawn(Cpu *c, uint32_t ra, int mark) {
    ARG(0) = 0x4F;
    c->r[5] = 0x14; c->r[31] = ra; f_08822EAC(c);
    ARG(0) = c->r[2];
    if (ARG(0) == 0) { ARG(0) = c->r[17]; return 0; }
    uint32_t o = ARG(0), s = c->r[17];
    *W(o + 88) = s;
    *B(o + 73) = *B(s + 73);
    *B(o + 118) = *B(s + 118);
    *B(o + 119) = *B(s + 119);
    *B(o + 116) = *B(s + 116);
    *B(o + 12) = *B(s + 12);
    if (mark) c->r[6] = 1;
    *B(o + 13) = *B(s + 13);
    c->r[5] = *B(s + 9);
    if (mark) { *B(o + 137) = 1; *B(o + 9) = (uint8_t)c->r[5]; *B(o + 138) = 0; }
    else { *B(o + 138) = 0; *B(o + 9) = (uint8_t)c->r[5]; *B(o + 137) = 0; }
    c->r[5] = (uint32_t)S8(s + 137);
    if (c->r[5] == 0) {
        *H(o + 86) = 5;
        c->r[5] = *W(s + 148);
        c->r[6] = 1;
        *W(o + 148) = c->r[5];
        *W(o + 164) = 1;
    } else {
        c->r[5] = *H(s + 86);
        *H(o + 86) = (uint16_t)c->r[5];
        c->r[5] = *W(s + 148);
        *W(o + 148) = c->r[5];
        c->r[5] = *W(s + 164);
        *W(o + 164) = c->r[5];
    }
    return 1;
}

/* (a, b): with +138 clear two copies (the second marked +137 1); always 0x089DA3E0 (a, b). */
SFA_FUNC(089D9F44, spawn_twin_copies) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S8(ARG(0) + 138);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = ARG(0);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = c->r[5];
    if (c->r[6] == 0 && copy_spawn(c, 0x089D9F70u, 0)) copy_spawn(c, 0x089DA008u, 1);
    ARG(0) = c->r[17];
    c->r[5] = c->r[16]; f_089DA3E0(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}


void f_0880A6CC(Cpu *c);
void f_088212F4(Cpu *c);
void f_08846714(Cpu *c);

/* The 08847670 two-digit write: the BCD value (r[rv]) to dst as a tens digit (blank from
 * 0x08A13262 while leading, else from 0x08A13258) and the units digit (0x08A13258), with the
 * registers the original's loop leaves (shift r[rshift], leading flag r[rflag]). Leaves a0 at the
 * last byte and a1 the units digit. */
static void bcd_two_digits(Cpu *c, uint32_t dst, int rv, int rsh, int rd, int rnext, int rf,
                           int rshift, int rflag) {
    c->r[5] = (c->r[rv] & 0xF) + c->r[18];
    ARG(0) = dst;
    c->r[rsh] = c->r[rv] >> (c->r[rshift] & 31);
    do {
        c->r[rd] = (c->r[rsh] & 0xFF) & 0xF;
        c->r[rf] = c->r[rd] & 0xFF;
        c->r[rnext] = ARG(0) + 1;
        if (c->r[rf] != 0) c->r[rflag] = 0;
        c->r[rd] = *B(c->r[rd] + (c->r[rflag] == 0 ? c->r[18] : c->r[19]));
        *B(ARG(0)) = (uint8_t)c->r[rd];
        ARG(0) = c->r[rnext];
        c->r[rshift] = (c->r[rshift] - 4) & 0xFFFF;
        c->r[rsh] = c->r[rv] >> (c->r[rshift] & 31);
    } while (c->r[rshift] != 0);
    c->r[5] = *B(c->r[5]);
}

/* The 08847670 label: 0x0880A6CC (text, a1, x, y, 9) and its +3 5. */
static void card_text(Cpu *c, uint32_t text, uint32_t a1, uint32_t x, uint32_t y, uint32_t ra) {
    c->r[6] = x;
    *B(ARG(0)) = (uint8_t)c->r[5];
    ARG(0) = text;
    c->r[5] = a1;
    c->r[7] = y;
    c->r[8] = 9; c->r[31] = ra; f_0880A6CC(c);
    *B(c->r[2] + 3) = (uint8_t)c->r[23];
}

/* (a, with owner +88 o): the record card under a at y 0xEC - a's +22: the two 0x0880A6CC
 * headings (0x089FEAA0, 0x089FEAC0) and the side's record (o's +11: the 0x09358528/0x0935887C
 * block, else the side's +784) as two-digit BCD texts (0x088212F4) at 0x08A13246..: the level
 * (+4 + 1), the 0x08846714 value of +24, and +5..+7 + 1. */
SFA_FUNC(08847670, record_card_draw) {
    c->r[29] -= 0x60;
    *W(c->r[29] + 80) = c->r[30];
    c->r[30] = ARG(0);
    ARG(0) = *W(c->r[30] + 88);
    *W(c->r[29] + 64) = c->r[20];
    c->r[5] = (uint32_t)S8(ARG(0) + 11);
    c->r[20] = 0x08A13246u;
    ARG(0) = 0x08E75910u;
    c->r[6] = c->r[20] + 3;
    ARG(0) = (uint32_t)S8(ARG(0) + 53);
    c->r[7] = c->r[20] + 6;
    *W(c->r[29] + 32) = c->r[6];
    *W(c->r[29] + 56) = c->r[18];
    *W(c->r[29] + 60) = c->r[19];
    c->r[8] = c->r[20] + 9;
    *W(c->r[29] + 36) = c->r[7];
    *W(c->r[29] + 76) = c->r[23];
    c->r[6] = c->r[20] + 0xC;
    *W(c->r[29] + 40) = c->r[8];
    c->r[23] = 5;
    ARG(0) &= 0x1;
    c->r[19] = 0x08A13262u;
    c->r[18] = 0x08A13258u;
    *W(c->r[29] + 48) = c->r[16];
    *W(c->r[29] + 52) = c->r[17];
    *W(c->r[29] + 68) = c->r[21];
    *W(c->r[29] + 72) = c->r[22];
    *W(c->r[29] + 84) = c->r[31];
    *W(c->r[29] + 44) = c->r[6];
    if (c->r[5] == 0) c->r[22] = *W((ARG(0) != 0 ? 0x092E3EA0u : 0x092E4338u) + 784);
    else c->r[22] = 0x09358410u + (ARG(0) != 0 ? 0x118 : 0x46C);
    ARG(0) = (uint32_t)S16(c->r[30] + 22);
    c->r[5] = 0xEC;
    ARG(0) = c->r[5] - ARG(0);
    c->r[16] = ARG(0) & 0xFFFF;
    c->r[30] = (uint32_t)(int32_t)(int16_t)(c->r[16] - 3);
    c->r[6] = 0x4F;
    c->r[5] = 1;
    c->r[7] = c->r[30];
    c->r[8] = 4;
    ARG(0) = 0x089FEAA0u; f_0880A6CC(c);
    c->r[21] = (uint32_t)(int32_t)(int16_t)(c->r[16] - 4);
    *B(c->r[2] + 3) = (uint8_t)c->r[23];
    c->r[6] = 0x84;
    c->r[5] = 2;
    c->r[7] = c->r[21];
    c->r[8] = 4;
    ARG(0) = 0x089FEAC0u; f_0880A6CC(c);
    *B(c->r[2] + 3) = (uint8_t)c->r[23];
    ARG(0) = *B(c->r[22] + 4);
    c->r[17] = 1;
    c->r[16] = 4;
    ARG(0) += 1; f_088212F4(c);
    c->r[6] = c->r[2];
    bcd_two_digits(c, c->r[20], 6, 7, 8, 7, 9, 16, 17);
    card_text(c, c->r[20], 2, 0xA6, c->r[21], 0x08847830u);
    ARG(0) = *W(c->r[22] + 24);
    c->r[17] = 1;
    c->r[16] = 4; f_08846714(c);
    ARG(0) = c->r[2]; f_088212F4(c);
    c->r[8] = *W(c->r[29] + 32);
    c->r[21] = c->r[2];
    bcd_two_digits(c, c->r[8], 21, 6, 7, 6, 9, 16, 17);
    card_text(c, c->r[8], 1, 0x140, c->r[30], 0x088478D4u);
    {
        static const uint32_t ra_n[2] = { 0x088478ECu, 0x0884798Cu };
        static const uint32_t ra_t[2] = { 0x08847974u, 0x08847A14u };
        static const uint16_t xx[2] = { 0xD8, 0xF8 };
        for (int i = 0; i < 2; i++) {
            ARG(0) = *B(c->r[22] + 5 + i);
            c->r[17] = 1;
            c->r[16] = 4;
            ARG(0) += 1; c->r[31] = ra_n[i]; f_088212F4(c);
            c->r[9] = *W(c->r[29] + 36 + 4 * i);
            c->r[6] = c->r[2];
            bcd_two_digits(c, c->r[9], 6, 7, 8, 7, 10, 16, 17);
            card_text(c, c->r[9], 1, xx[i], c->r[30], ra_t[i]);
        }
    }
    ARG(0) = *B(c->r[22] + 7);
    c->r[16] = 1;
    c->r[17] = 4;
    ARG(0) += 1; f_088212F4(c);
    c->r[8] = *W(c->r[29] + 44);
    c->r[22] = c->r[2];
    bcd_two_digits(c, c->r[8], 22, 6, 6, 7, 9, 17, 16);
    card_text(c, c->r[8], 1, 0x118, c->r[30], 0x08847AB4u);
    c->r[16] = *W(c->r[29] + 48);
    c->r[17] = *W(c->r[29] + 52);
    c->r[18] = *W(c->r[29] + 56);
    c->r[19] = *W(c->r[29] + 60);
    c->r[20] = *W(c->r[29] + 64);
    c->r[21] = *W(c->r[29] + 68);
    c->r[22] = *W(c->r[29] + 72);
    c->r[23] = *W(c->r[29] + 76);
    c->r[30] = *W(c->r[29] + 80);
    c->r[31] = *W(c->r[29] + 84);
    c->r[29] += 0x60;
}


/* Tail: the product of the two words at s1's +1488 entry returned; s0..s2 and ra restored. */
SFA_FUNC(089E3500, entry_size_product) {
    uint32_t p = *W(c->r[17] + 1488);
    int64_t m = (int64_t)(int32_t)*W(p + 4) * (int32_t)*W(p);
    c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
    c->r[2] = c->lo;
    for (int k = 0; k < 3; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}



void f_08821AA8(Cpu *c);
void f_089D2920(Cpu *c);

/* A call to fn(a0) in a fresh 0x20 frame keeping s0 (= x) at +16 and ra at +20, then the
 * follow-up `then`(x). */
static void keep_x_call2(Cpu *c, void (*fn)(Cpu *), uint32_t back, void (*then)(Cpu *), uint32_t back2) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = back; fn(c);
    ARG(0) = c->r[16];
    c->r[31] = back2; then(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

SFA_FUNC(089D1160, d2920_then_21aa8) { keep_x_call2(c, f_089D2920, 0x089D1174u, f_08821AA8, 0x089D117Cu); }



void f_08821AA8(Cpu *c);
void f_089CF2B4(Cpu *c);
void f_089D28B4(Cpu *c);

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

/* (x, p): unless p's +2 is under x's +118 limit (0 for none), x's part +5 on and 0x089CF2B4
 * (x, p). */
SFA_FUNC(089CF254, limit118_next) {
    uint32_t x = ARG(0), p = ARG(1);
    c->r[29] -= 0x20;
    ARG(2) = *B(x + 118);
    *W(c->r[29] + 16) = c->r[31];
    int32_t lim = (int32_t)ARG(2);
    if (lim == 0 || !(S16(p + 2) < lim)) {
        *B(x + 5) = (uint8_t)(*B(x + 5) + 1);
        ARG(0) = x; ARG(1) = p; ARG(2) = p;
        f_089CF2B4(c);
    } else { }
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



void f_089E3500(Cpu *c);

/* Tail (s0 the wanted size, s1 the entry): the entry's size product (0x089E3500) when its +48 is
 * s0 and its +28 clear, else -1; s0..s2 and ra restored. */
SFA_FUNC(089E34E8, entry_size_or_none) {
    c->r[2] = 0xFFFFFFFFu;
    if (*W(c->r[17] + 48) == c->r[16] && *W(c->r[17] + 28) == 0) { f_089E3500(c); return; }
    for (int k = 0; k < 3; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}



void f_08821AA8(Cpu *c);
void f_089D3638(Cpu *c);

/* One of two routines on x (a0) in a fresh 0x20 frame with ra at +16: `b` when take_b. */
static void ra20_pick(Cpu *c, int take_b, void (*a)(Cpu *), uint32_t ra_a, void (*b)(Cpu *), uint32_t ra_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[31];
    if (take_b) { c->r[31] = ra_b; b(c); }
    else { c->r[31] = ra_a; a(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (x, p): p's +2 under x's +120 limit runs 0x08821AA8 (x); else the part +5 on and the next
 * routine (x, p). */
static void limit120_next(Cpu *c, void (*next)(Cpu *), uint32_t ra_next, uint32_t ra_wait) {
    uint32_t x = ARG(0), p = c->r[5];
    int under = S16(p + 2) < (int32_t)*B(x + 120);
    ARG(0) = p; c->r[5] = x;
    if (under) { ARG(0) = x; ra20_pick(c, 0, f_08821AA8, ra_wait, f_08821AA8, ra_wait); return; }
    *B(x + 5) = (uint8_t)(*B(x + 5) + 1);
    ARG(0) = x; c->r[5] = p; c->r[6] = p;
    ra20_pick(c, 0, next, ra_next, next, ra_next);
}

SFA_FUNC(089D35CC, limit120_d3638) { limit120_next(c, f_089D3638, 0x089D3618u, 0x089D362Cu); }



void f_088215C4(Cpu *c);
void f_08821AA8(Cpu *c);
void f_089D28B4(Cpu *c);
void f_089D2920(Cpu *c);
void f_089D35CC(Cpu *c);
void f_089D3638(Cpu *c);
void f_089D8C40(Cpu *c);

/* x kept in s0 in a fresh 0x20 frame (s0 +16, ra +20). */
static uint32_t frame_x_in_tails544(Cpu *c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    return c->r[16];
}

static void frame_x_out_tails544(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void call_x_tails544(Cpu *c, uint32_t x, void (*fn)(Cpu *), uint32_t back) { ARG(0) = x; c->r[31] = back; fn(c); }

/* (x): 0x08821AA8, 0x089D2920, the facing +11 from +76's low bit (flipped); a +77 counts the +82
 * down (cleared), at 0 the part +5 on and 0x089D8C40 (0x1D). */
SFA_FUNC(089D10E4, flag77_count82_part) {
    uint32_t x = frame_x_in_tails544(c);
    call_x_tails544(c, x, f_08821AA8, 0x089D10F8u);
    call_x_tails544(c, x, f_089D2920, 0x089D1100u);
    c->r[5] = (uint32_t)S8(x + 77);
    *B(x + 11) = (uint8_t)((S8(x + 76) & 1) ^ 1);
    if (c->r[5] != 0) {
        int32_t t = S16(x + 82) - 1;
        *B(x + 77) = 0;
        *H(x + 82) = (uint16_t)t;
        if ((int16_t)t == 0) {
            *B(x + 5) = (uint8_t)(*B(x + 5) + 1);
            c->r[5] = 0x1D;
            call_x_tails544(c, x, f_089D8C40, 0x089D1150u);
        }
    }
    frame_x_out_tails544(c);
}

/* (x): the +127 wait; at 0 0x08821AA8 and 0x089D28B4, and without a +77 the part +5 on with the
 * speeds 0x30000 / -0x8000 / 0x90000 / -0x6000. */
SFA_FUNC(089D26F8, wait127_launch) {
    uint32_t x = frame_x_in_tails544(c);
    int32_t w = S8(x + 127);
    if (w != 0) *B(x + 127) = (uint8_t)(w - 1);
    else {
        call_x_tails544(c, x, f_08821AA8, 0x089D2724u);
        call_x_tails544(c, x, f_089D28B4, 0x089D272Cu);
        if (S8(x + 77) == 0) {
            *B(x + 5) = (uint8_t)(*B(x + 5) + 1);
            *W(x + 96) = 0x30000;
            *W(x + 104) = 0xFFFF8000u;
            *W(x + 100) = 0x90000;
            *W(x + 108) = 0xFFFFA000u;
        }
    }
    frame_x_out_tails544(c);
}

/* (x, p): p's +2 at x's +119 limit or more ends it (+4 2); under it 0x089D3638 (part set) or
 * 0x089D35CC (x, p), then 0x088215C4. */
SFA_FUNC(089D354C, limit119_parts) {
    uint32_t x = ARG(0), p = ARG(1);
    int under = S16(p + 2) < (int32_t)*B(x + 119);
    frame_x_in_tails544(c);
    ARG(0) = p;
    if (!under) { *B(x + 4) = 2; frame_x_out_tails544(c); return; }
    ARG(1) = p;
    if (*B(x + 5) != 0) call_x_tails544(c, x, f_089D3638, 0x089D35A4u);
    else call_x_tails544(c, x, f_089D35CC, 0x089D3594u);
    call_x_tails544(c, x, f_088215C4, 0x089D35ACu);
    frame_x_out_tails544(c);
}



void f_088215C4(Cpu *c);
void f_089CFB44(Cpu *c);
void f_089D36D0(Cpu *c);
void f_089D3B6C(Cpu *c);
void f_089D4C50(Cpu *c);

/* x kept in s0 in a fresh 0x20 frame (s0 +16, ra +20). */
static uint32_t frame_x_in_tails547(Cpu *c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    return c->r[16];
}

static void frame_x_out_tails547(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void call_x_tails547(Cpu *c, uint32_t x, void (*fn)(Cpu *), uint32_t back) { ARG(0) = x; c->r[31] = back; fn(c); }

/* (x, p): p's +2 at x's +119 limit or more ends it (+4 2); under it the part 0 0x089D36D0, 1
 * 0x089CFB44, 2 0x089D3B6C (x, p), then 0x088215C4. */
SFA_FUNC(089D3AC8, limit119_parts_d) {
    uint32_t x = ARG(0), p = c->r[5];
    int under = S16(p + 2) < (int32_t)*B(x + 119);
    frame_x_in_tails547(c);
    ARG(0) = p;
    if (!under) { *B(x + 4) = 2; frame_x_out_tails547(c); return; }
    uint32_t part = *B(x + 5);
    c->r[5] = p;
    if (part == 0) call_x_tails547(c, x, f_089D36D0, 0x089D3B10u);
    else if (part == 1) call_x_tails547(c, x, f_089CFB44, 0x089D3B2Cu);
    else if (part == 2) call_x_tails547(c, x, f_089D3B6C, 0x089D3B44u);
    call_x_tails547(c, x, f_088215C4, 0x089D3B4Cu);
    frame_x_out_tails547(c);
}

/* (x, p): p's +2 at x's +119 limit or more ends it (+4 2); under it the part 0 moves on with
 * +78 3, part 1 runs 0x089D4C50 (x, p), others end it; then 0x088215C4. */
SFA_FUNC(089D4BB8, limit119_parts_e) {
    uint32_t x = ARG(0), p = c->r[5];
    int under = S16(p + 2) < (int32_t)*B(x + 119);
    frame_x_in_tails547(c);
    ARG(0) = p;
    if (!under) { *B(x + 4) = 2; frame_x_out_tails547(c); return; }
    uint32_t part = *B(x + 5);
    if (part == 0) {
        *B(x + 5) = 1;
        c->r[5] = 3;
        *B(x + 78) = 3;
    } else {
        c->r[5] = p;
        if (part == 1) call_x_tails547(c, x, f_089D4C50, 0x089D4C18u);
        else *B(x + 4) = 2;
    }
    call_x_tails547(c, x, f_088215C4, 0x089D4C30u);
    frame_x_out_tails547(c);
}



void f_088054F0(Cpu *c);
void f_089E32CC(Cpu *c);
void f_089E34E8(Cpu *c);

/* The load wait's test (s2 the -1 it compares against): while 0x089E32CC says it runs, a frame
 * (0x088054F0 (1)) and poll again; then on at 0x089E34E8. */
SFA_FUNC(089E34E0, load_wait_test) {
    while (c->r[2] == c->r[18]) {
        ARG(0) = 1; f_088054F0(c);
        f_089E32CC(c);
    }
    f_089E34E8(c);
}



void f_088054F0(Cpu *c);
void f_089E31E0(Cpu *c);
void f_089E32CC(Cpu *c);
void f_089E34E0(Cpu *c);
void f_089F3470(Cpu *c);
void hle_sceUtilitySavedataInitStart(Cpu *c);

/* The save data dialog's start (mode 8, the 20-byte buffer 0x08D64DDC cleared and linked at
 * +1488 of the parameters 0x08D64DF0 from 0x089E31E0), then the wait for it (0x089E34E0). A
 * 0x20 frame keeping s0..s2 that the wait pops. */
SFA_FUNC(089E347C, savedata_dialog_start) {
    c->r[29] -= 0x20;
    uint32_t sp = c->r[29];
    *W(sp + 24) = c->r[18];
    const uint32_t buf = 0x08D64DDCu, prm = 0x08D64DF0u;
    c->r[18] = buf;
    ARG(0) = buf; c->r[5] = 0;
    *W(sp + 16) = c->r[16];
    *W(sp + 20) = c->r[17];
    *W(sp + 28) = c->r[31];
    c->r[6] = 0x14;
    f_089F3470(c);
    c->r[17] = prm;
    ARG(0) = prm; f_089E31E0(c);
    c->r[16] = 8;
    *W(prm + 48) = 8;
    *W(prm + 1488) = c->r[18];
    ARG(0) = prm; hle_sceUtilitySavedataInitStart(c);
    c->r[18] = 0xFFFFFFFFu;
    ARG(0) = 1; f_088054F0(c);
    f_089E32CC(c);
    f_089E34E0(c);
}



void f_0880A6CC(Cpu *c);
void f_088212F4(Cpu *c);
void f_08846714(Cpu *c);

/* The number writer's digit loop as 0x08846F8C has it (see 0x08844E60's: the same, with the
 * characters read unsigned): from the top digit of r[v] (s0 the shift, r[s] already r[v] >> 4)
 * down to the second-last, each digit's character into r[d] on, s2's blank until a non-zero
 * digit has come (s1 cleared), then s3's digits. */
static void digits_u(Cpu *c, int v, int d, int s, int t, int f, int n) {
    do {
        c->r[t] = c->r[s] & 0xF;
        c->r[f] = c->r[t];
        c->r[n] = c->r[d] + 1;
        if (c->r[f] != 0) c->r[17] = 0;
        c->r[t] = *B(c->r[t] + (c->r[17] == 0 ? c->r[18] : c->r[19]));
        *B(c->r[d]) = (uint8_t)c->r[t];
        c->r[d] = c->r[n];
        c->r[16] = (c->r[16] - 4) & 0xFFFF;
        c->r[s] = c->r[v] >> (c->r[16] & 31);
    } while (c->r[16] != 0);
}

/* x +78 times 18, the fighter's row in each text buffer, with r[tmp] left as the original's. */
static uint32_t row_of(Cpu *c, uint32_t x, int tmp) {
    uint32_t n = (uint32_t)S8(x + 78);
    c->r[tmp] = n << 4;
    c->r[tmp] = n + c->r[tmp];
    return n + c->r[tmp];
}

/* A record byte (+off, plus 1) as digits (0x088212F4) into the buffer at sp + slot, drawn at
 * s7 + dx. */
static void count_u(Cpu *c, uint32_t x, uint32_t off, uint32_t slot, uint32_t dx,
                    uint32_t back1, uint32_t back2) {
    uint32_t sp = c->r[29];
    ARG(0) = *W(sp + 44);
    c->r[17] = 1;
    ARG(0) = *B(ARG(0) + off);
    c->r[16] = 4;
    ARG(0) += 1;
    c->r[31] = back1; f_088212F4(c);
    c->r[5] = c->r[2];
    ARG(0) = row_of(c, x, 7);
    c->r[6] = *W(sp + slot);
    ARG(0) += c->r[6];
    c->r[30] = (c->r[5] & 0xF) + c->r[18];
    c->r[6] = c->r[5] >> (c->r[16] & 31);
    digits_u(c, 5, 4, 6, 7, 8, 6);
    c->r[5] = *B(c->r[30]);
    c->r[6] = *W(sp + slot);
    *B(ARG(0)) = (uint8_t)c->r[5];
    ARG(0) = row_of(c, x, 7) + c->r[6];
    c->r[5] = c->r[23] + dx;
    c->r[6] = (uint32_t)(int32_t)(int16_t)c->r[5];
    c->r[5] = 1; c->r[7] = c->r[20]; c->r[8] = 9;
    c->r[31] = back2; f_0880A6CC(c);
    *B(c->r[2] + 3) = (uint8_t)c->r[21];
}

/* (x): the other record panel, as 0x08844E60 with its own texts (0x089FEA98 title, 0x089FEAA0
 * / 0x089FEAC0 labels, 0x089FEAC4 "no record"), number table 0x08A133C3 and buffers
 * 0x08A131C8.. (blank 0x08A13262, digits 0x08A13258), the time through 0x08846714 and kind 5
 * texts; x 2 to the left. A 0x70 frame keeping s0..s7, fp and ra. */
SFA_FUNC(08846F8C, record_panel_draw_b) {
    c->r[29] -= 0x70;
    uint32_t sp = c->r[29];
    uint32_t x = ARG(0);
    c->r[5] = (uint32_t)S8(x + 78);
    c->r[6] = 0x354;
    {
        int64_t m = (int64_t)(int32_t)c->r[5] * 0x354;
        c->lo = (uint32_t)m; c->hi = (uint32_t)((uint64_t)m >> 32);
    }
    c->r[6] = 0x09524AF0u;
    *W(sp + 68) = c->r[16];
    *W(sp + 76) = c->r[18];
    c->r[7] = c->lo;
    *W(sp + 80) = c->r[19];
    *W(sp + 84) = c->r[20];
    c->r[16] = *W(x + 88);
    c->r[6] = c->r[7] + 0x09524AF0u;
    *W(sp + 88) = c->r[21];
    *W(sp + 92) = c->r[22];
    c->r[21] = 5;
    *W(sp + 44) = c->r[6];
    c->r[20] = 0x08A131C8u;    /* the number buffers */
    c->r[19] = 0x08A13262u;    /* blank */
    c->r[18] = 0x08A13258u;    /* digits */
    c->r[22] = x;
    *W(sp + 72) = c->r[17];
    *W(sp + 96) = c->r[23];
    *W(sp + 100) = c->r[30];
    *W(sp + 104) = c->r[31];
    if (c->r[5] == 0) c->r[21] = 3;
    /* the title */
    *W(sp + 60) = c->r[19];
    c->r[5] = 0x092E88A0u;
    ARG(0) = (uint32_t)S16(x + 22);
    c->r[6] = (uint32_t)S16(0x092E88B2u);
    c->r[5] = (uint32_t)S16(0x092E88B6u);
    c->r[6] += 0x70;
    ARG(0) = c->r[5] - ARG(0);
    c->r[30] = ARG(0) + 0xF0;
    c->r[19] = c->r[6] & 0xFFFF;
    ARG(0) = c->r[19] + 0x3D;
    c->r[30] &= 0xFFFF;
    c->r[23] = ARG(0) << 16;
    ARG(0) = c->r[30] - 6;
    c->r[6] = (uint32_t)((int32_t)c->r[23] >> 16);
    c->r[23] = (uint32_t)(int32_t)(int16_t)ARG(0);
    ARG(0) <<= 16;
    c->r[21] &= 0xFF;
    c->r[5] = 1;
    *W(sp + 64) = c->r[6];
    c->r[7] = c->r[23]; c->r[8] = c->r[21];
    ARG(0) = 0x089FEA98u;
    f_0880A6CC(c);
    *B(c->r[2] + 3) = 5;
    /* the fighter's number */
    ARG(0) = (uint32_t)S8(c->r[16] + 5) + (uint32_t)S8(x + 78) + 0x08A133C3u;
    c->r[5] = 0x08A133C3u;
    c->r[17] = 1;
    c->r[16] = 4;
    ARG(0) = (uint32_t)S8(ARG(0));
    f_088212F4(c);
    ARG(0) = c->r[2];
    c->r[6] = row_of(c, x, 6) + c->r[20];
    c->r[9] = c->r[19];
    c->r[5] = (ARG(0) & 0xF) + c->r[18];
    c->r[10] = c->r[23];
    c->r[19] = *W(sp + 60);
    c->r[23] = *W(sp + 64);
    c->r[7] = ARG(0) >> (c->r[16] & 31);
    digits_u(c, 4, 6, 7, 8, 11, 7);
    ARG(0) = *B(c->r[5]);
    *W(sp + 40) = c->r[10];
    *B(c->r[6]) = (uint8_t)ARG(0);
    *W(sp + 32) = c->r[9];
    ARG(0) = row_of(c, x, 5) + c->r[20];
    c->r[5] = c->r[9] + 0x57;
    c->r[6] = (uint32_t)(int32_t)(int16_t)c->r[5];
    c->r[5] = 1; c->r[7] = c->r[10]; c->r[8] = 9;
    f_0880A6CC(c);
    ARG(0) = 5;
    c->r[5] = *W(sp + 44);
    *B(c->r[2] + 3) = 5;
    c->r[5] = (uint32_t)S8(c->r[5]);
    if (c->r[5] == 0) {
        /* no record */
        c->r[5] = *W(sp + 32);
        c->r[16] = ARG(0);
        c->r[6] = (uint32_t)(int32_t)(int16_t)(c->r[5] + 0xB8);
        c->r[7] = *W(sp + 40);
        c->r[5] = 2; c->r[8] = c->r[21];
        ARG(0) = 0x089FEAC4u;
        f_0880A6CC(c);
        *B(c->r[2] + 3) = (uint8_t)c->r[16];
        goto out;
    }
    /* the record's labels */
    *W(sp + 64) = c->r[19];
    c->r[19] = c->r[20];
    c->r[7] = *W(sp + 40);
    c->r[5] = 1; c->r[6] = c->r[23]; c->r[8] = c->r[21];
    ARG(0) = 0x089FEAA0u;
    f_0880A6CC(c);
    ARG(0) = *W(sp + 32) + 0x74;
    c->r[5] = c->r[30] - 7;
    c->r[6] = ARG(0) << 16;
    c->r[20] = (uint32_t)(int32_t)(int16_t)c->r[5];
    c->r[16] = 5;
    *B(c->r[2] + 3) = 5;
    c->r[6] = (uint32_t)((int32_t)c->r[6] >> 16);
    c->r[5] = 2; c->r[7] = c->r[20]; c->r[8] = c->r[21];
    ARG(0) = 0x089FEAC0u;
    f_0880A6CC(c);
    *B(c->r[2] + 3) = (uint8_t)c->r[16];
    /* +4 */
    ARG(0) = *W(sp + 44);
    c->r[17] = 1;
    ARG(0) = *B(ARG(0) + 4);
    c->r[16] = 4;
    ARG(0) += 1;
    f_088212F4(c);
    ARG(0) = (uint32_t)S8(x + 78);
    c->r[7] = c->r[19] + 6;
    c->r[5] = ARG(0) << 4;
    c->r[8] = c->r[19] + 9;
    *W(sp + 36) = c->r[7];
    c->r[5] = ARG(0) + c->r[5];
    c->r[9] = c->r[19] + 0xC;
    *W(sp + 48) = c->r[8];
    c->r[6] = c->r[2];
    ARG(0) = ARG(0) + c->r[5];
    c->r[7] = c->r[19] + 0xF;
    *W(sp + 52) = c->r[9];
    c->r[5] = c->r[19] + 3;
    c->r[30] = c->r[6] & 0xF;
    *W(sp + 56) = c->r[7];
    ARG(0) += c->r[5];
    c->r[30] += c->r[18];
    c->r[19] = *W(sp + 64);
    c->r[7] = c->r[6] >> (c->r[16] & 31);
    digits_u(c, 6, 4, 7, 8, 9, 7);
    c->r[6] = *B(c->r[30]);
    c->r[23] = *W(sp + 32);
    *B(ARG(0)) = (uint8_t)c->r[6];
    c->r[6] = c->r[23] + 0x96;
    ARG(0) = row_of(c, x, 7) + c->r[5];
    c->r[6] = (uint32_t)(int32_t)(int16_t)c->r[6];
    c->r[5] = 2; c->r[7] = c->r[20]; c->r[8] = 9;
    f_0880A6CC(c);
    c->r[21] = 5;
    *B(c->r[2] + 3) = 5;
    /* the time, +24 */
    ARG(0) = *W(sp + 44);
    c->r[17] = 1;
    ARG(0) = *W(ARG(0) + 24);
    c->r[16] = 4;
    f_08846714(c);
    ARG(0) = c->r[2];
    f_088212F4(c);
    ARG(0) = (uint32_t)S8(x + 78);
    c->r[20] = c->r[2];
    c->r[5] = ARG(0) << 4;
    c->r[7] = *W(sp + 36);
    c->r[5] = ARG(0) + c->r[5];
    ARG(0) = ARG(0) + c->r[5];
    c->r[30] = (c->r[20] & 0xF) + c->r[18];
    ARG(0) += c->r[7];
    c->r[5] = c->r[20] >> (c->r[16] & 31);
    digits_u(c, 20, 4, 5, 6, 8, 5);
    c->r[5] = *B(c->r[30]);
    *B(ARG(0)) = (uint8_t)c->r[5];
    c->r[5] = c->r[23] + 0x12E;
    ARG(0) = row_of(c, x, 6);
    c->r[20] = *W(sp + 40);
    ARG(0) += c->r[7];
    c->r[6] = (uint32_t)(int32_t)(int16_t)c->r[5];
    c->r[5] = 1; c->r[7] = c->r[20]; c->r[8] = 9;
    f_0880A6CC(c);
    *B(c->r[2] + 3) = (uint8_t)c->r[21];
    /* +5 and +6 */
    count_u(c, x, 5, 48, 0xC6, 0x088473BCu, 0x08847470u);
    count_u(c, x, 6, 52, 0xE6, 0x0884748Cu, 0x08847540u);
    /* +7 */
    ARG(0) = *W(sp + 44);
    c->r[17] = 1;
    ARG(0) = *B(ARG(0) + 7);
    c->r[16] = 4;
    ARG(0) += 1;
    f_088212F4(c);
    c->r[5] = c->r[2];
    ARG(0) = row_of(c, x, 6);
    c->r[8] = *W(sp + 56);
    ARG(0) += c->r[8];
    c->r[30] = (c->r[5] & 0xF) + c->r[18];
    c->r[6] = c->r[5] >> (c->r[16] & 31);
    digits_u(c, 5, 4, 6, 6, 9, 7);
    c->r[5] = *B(c->r[30]);
    *B(ARG(0)) = (uint8_t)c->r[5];
    c->r[5] = c->r[23] + 0x106;
    ARG(0) = row_of(c, x, 6) + c->r[8];
    c->r[6] = (uint32_t)(int32_t)(int16_t)c->r[5];
    c->r[5] = 1; c->r[7] = c->r[20]; c->r[8] = 9;
    f_0880A6CC(c);
    *B(c->r[2] + 3) = (uint8_t)c->r[21];
out:
    c->r[16] = *W(sp + 68);
    c->r[17] = *W(sp + 72);
    c->r[18] = *W(sp + 76);
    c->r[19] = *W(sp + 80);
    c->r[20] = *W(sp + 84);
    c->r[21] = *W(sp + 88);
    c->r[22] = *W(sp + 92);
    c->r[23] = *W(sp + 96);
    c->r[30] = *W(sp + 100);
    c->r[31] = *W(sp + 104);
    c->r[29] += 0x70;
}


/* (object): moving towards its target (+92, +94) at speeds +96 / +98 changing by +100 / +102, on the axes
   +104 / +105 switch on; an axis that reaches or passes it sets its bit in +6 and clears its fraction. Then
   with any bit set, +5 moves on, +6 = 0, +73 = 2 and the bit for +3 is set in GAME + 10's low byte. */
SFA_FUNC(088B42D0, move_to_target) {
    gaddr o = ARG(0);
    for (int axis = 0; axis < 2; axis++) {
        if (S8(o + 104 + axis) == 0) continue;
        gaddr sp = o + 96 + axis * 2;
        *H(sp) = (uint16_t)(S16(sp) + S16(sp + 4));
        int32_t v = S16(sp);
        *W(o + 16 + axis * 4) += (uint32_t)v << 8;
        int16_t diff = (int16_t)(S16(o + 18 + axis * 4) - S16(o + 92 + axis * 2));
        if (diff != 0 && (int16_t)(diff ^ v) < 0) continue;
        uint8_t bits = *B(o + 6), bit = (uint8_t)(1 << axis);
        if ((bits & bit) == 0) { *B(o + 6) = (uint8_t)(bits | bit); *H(o + 16 + axis * 4) = 0; }
    }
    if (*B(o + 6) == 0) return;
    *B(o + 5) = (uint8_t)(*B(o + 5) + 1);
    *B(o + 6) = 0;
    *B(o + 73) = 2;
    uint32_t bit = 1u << (*B(o + 3) & 31), now = *H(GAME + 10);
    if (((now & 0xFF) & bit) == 0) *H(GAME + 10) = (uint16_t)(now | bit);
}



void f_08821424(Cpu *c);
void f_088231C8(Cpu *c);
void f_088BAC18(Cpu *c);

/* (object): while its parent (+88) lives, its step (+4) from the table and drawn if on screen;
   otherwise freed. */
static void step_while_parent(Cpu *c, gaddr table, int clear_92) {
    gaddr o = ARG(0), s16 = c->r[16], p = *W(o + 88);
    c->r[29] -= 0x20;
    c->r[16] = o;
    if (*B(p) == 0) {
        if (clear_92) *W(o + 92) = 0;
        c->r[4] = o; c->r[5] = p;
        f_088231C8(c);
    } else {
        gaddr fn = *W(table + (uint32_t)*B(o + 4) * 4);
        c->r[4] = o; c->r[5] = fn;
        rt_call_indirect(c, fn);
        c->r[4] = o;
        f_08821424(c);
    }
    c->r[29] += 0x20;
    c->r[16] = s16;
}

/* (object): the trail. +36 moves on by two (in sixteen); unless +72 is negative, the point (+18, +22)
   goes into the ring at +112, and a set +72 marks the slot after it empty (0xFFFF) and becomes -1. */
SFA_FUNC(088B4514, trail_record_point) {
    gaddr o = ARG(0), ring = o + 0x70;
    uint32_t n = ((uint32_t)*H(o + 36) + 2) & 0xF;
    if (S8(o + 72) >= 0) {
        gaddr s = ring + n * 2;
        *H(s) = (uint16_t)S16(o + 18);
        *H(s + 2) = (uint16_t)S16(o + 22);
        if (S8(o + 72) != 0) {
            *H(ring + ((n + 2) & 0xF) * 2) = 0xFFFF;
            *B(o + 72) = 0xFF;
        }
    }
    *H(o + 36) = (uint16_t)n;
}

/* (object): shown (+93) while its parent (+124) has +1; then white, no added colour, at the parent's
   place (+6, +10 from +18, +22). */
SFA_FUNC(088CF908, show_with_parent_124) {
    gaddr o = ARG(0), p = *W(o + 124);
    *B(o + 93) = 0;
    if (*B(p + 1) == 0) return;
    *B(o + 93) = 1;
    for (int k = 36; k <= 39; k++) *B(o + k) = 0xFF;
    for (int k = 42; k <= 45; k++) *B(o + k) = 0xFF;
    for (int k = 48; k <= 51; k++) *B(o + k) = 0;
    *H(o + 6) = (uint16_t)S16(p + 18);
    *H(o + 10) = (uint16_t)S16(p + 22);
}

SFA_FUNC(088BCC8C, step_while_parent_b) { step_while_parent(c, 0x08A3AF58u, 0); }

/* (object): the option pulse, +6 from 0x08A3CA60 by GAME +6, and +136 = 0xFF while GAME +4 is set
   (not in mode 4). */
SFA_FUNC(088CF73C, option_pulse_set_6) {
    gaddr o = ARG(0), s16 = c->r[16];
    c->r[29] -= 0x20;
    c->r[16] = o;
    f_088BAC18(c);
    *H(o + 6) = *H(0x08A3CA60u + (uint32_t)*H(GAME + 6) * 2);
    if (*H(GAME + 6) != 4 && *H(GAME + 4) != 0) *B(o + 136) = 0xFF;
    c->r[29] += 0x20;
    c->r[16] = s16;
}

/* (object): the top half of +108 kept within 0 - 155. */
SFA_FUNC(088B4FD4, wrap_108_156) {
    gaddr o = ARG(0);
    uint32_t w = *W(o + 108);
    int32_t v = (int16_t)(w >> 16);
    while (v < 0) v = (int16_t)(v + 156);
    while (v >= 156) v = (int16_t)(v - 156);
    *W(o + 108) = (w & 0xFFFF) | ((uint32_t)v << 16);
}



void f_08821AA8(Cpu *c);
void f_089D8C40(Cpu *c);

/* The 0x20 frame these routines keep (the return address at +16, s0 at +16 / ra at +20 when s0 is kept). */
static void frame_out_shapes442(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

/* (obj, rec): when the rec's +h has reached the obj's +o (a byte, signed when s8), the obj's +fld
 * one up and f1 (obj, k); otherwise f2 (obj). */
static void reached_or(Cpu *c, int s8, int o, int h, int fld, uint32_t k,
                       GuestFn f1, uint32_t b1, GuestFn f2, uint32_t b2) {
    c->r[29] -= 0x20;
    c->r[6] = s8 ? (uint32_t)S8(ARG(0) + o) : *B(ARG(0) + o);
    c->r[5] = (uint32_t)S16(ARG(1) + h);
    c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] != 0) { c->r[31] = b2; f2(c); frame_out_shapes442(c); return; }
    c->r[6] = *B(ARG(0) + fld) + 1u;
    c->r[5] = k;
    *B(ARG(0) + fld) = (uint8_t)c->r[6];
    c->r[31] = b1; f1(c);
    frame_out_shapes442(c);
}

/* half_below_or_step_call */
SFA_FUNC(089D0074, reached_089D0074) { reached_or(c, 0, 120, 2, 5, 0x19u, f_089D8C40, 0x089D00B0u, f_08821AA8, 0x089D00C4u); }

SFA_FUNC(089D1E50, reached_089D1E50) { reached_or(c, 0, 120, 2, 5, 0x1Au, f_089D8C40, 0x089D1E8Cu, f_08821AA8, 0x089D1EA0u); }

SFA_FUNC(089D1F70, reached_089D1F70) { reached_or(c, 0, 120, 2, 5, 0x1Cu, f_089D8C40, 0x089D1FACu, f_08821AA8, 0x089D1FC0u); }

SFA_FUNC(089D2DD0, reached_089D2DD0) { reached_or(c, 0, 120, 2, 5, 0x1Eu, f_089D8C40, 0x089D2E0Cu, f_08821AA8, 0x089D2E20u); }

SFA_FUNC(089D2F9C, reached_089D2F9C) { reached_or(c, 0, 120, 2, 5, 0x1Du, f_089D8C40, 0x089D2FD8u, f_08821AA8, 0x089D2FECu); }

/* s8_below_or_step_call */
SFA_FUNC(089D0258, reached_089D0258) { reached_or(c, 1, 80, 2, 5, 0x1Bu, f_089D8C40, 0x089D0288u, f_08821AA8, 0x089D029Cu); }

SFA_FUNC(089D0A14, reached_089D0A14) { reached_or(c, 1, 136, 2, 5, 0x19u, f_089D8C40, 0x089D0A44u, f_08821AA8, 0x089D0A58u); }

SFA_FUNC(089D0FBC, reached_089D0FBC) { reached_or(c, 1, 80, 2, 5, 0x1Bu, f_089D8C40, 0x089D0FECu, f_08821AA8, 0x089D1000u); }



void f_088219B0(Cpu *c);
void f_0888BB24(Cpu *c);
void f_088AB1D8(Cpu *c);

/* (object): when GAME + 20 is 4, the bottom text (0x0888BB24, all three lines); then the step by +3. */
static void bottom_text_then_step(Cpu *c, gaddr table) {
    gaddr o = ARG(0), s16 = c->r[16];
    c->r[29] -= 0x20;
    c->r[16] = o;
    c->r[5] = 4; c->r[6] = (uint32_t)(int32_t)S16(GAME + 20);
    if (S16(GAME + 20) == 4) {
        c->r[4] = 0;
        f_0888BB24(c);
    }
    uint32_t fn = *W(table + (uint32_t)*B(o + 3) * 4);
    c->r[4] = o; c->r[5] = fn;
    rt_call_indirect(c, fn);
    c->r[29] += 0x20;
    c->r[16] = s16;
}

/* (object): +9 moves on, +13 = 0x2E, and 0x088AB1D8 with entry 0. */
SFA_FUNC(088AB120, next_9_set_27b0) {
    gaddr o = ARG(0);
    *B(o + 9) = (uint8_t)(*B(o + 9) + 1);
    *B(o + 13) = 0x2E;
    c->r[29] -= 0x20;
    c->r[5] = 0; c->r[6] = 0x2E;
    f_088AB1D8(c);
    c->r[29] += 0x20;
}

/* (object): the step by +5 from 0x08A24B5C; afterwards, if it still follows one (+88), that one's +10
   takes this one's y (+22). The one it followed before the step is the one written. */
SFA_FUNC(08881544, step_by_5_4b5c_follow) {
    gaddr o = ARG(0), s16 = c->r[16], s17 = c->r[17];
    uint32_t fn = *W(0x08A24B5Cu + (uint32_t)*B(o + 5) * 4);
    gaddr was = *W(o + 88);
    c->r[29] -= 0x20;
    c->r[16] = o; c->r[17] = was;
    c->r[5] = fn;
    rt_call_indirect(c, fn);
    if (*W(o + 88) != 0) *H(was + 10) = (uint16_t)S16(o + 22);
    c->r[29] += 0x20;
    c->r[16] = s16; c->r[17] = s17;
}

SFA_FUNC(088B3348, bottom_text_step_6f24) { bottom_text_then_step(c, 0x08A36F24u); }

/* (object): shown (+1) while the 0x354-byte record by +78 has its first byte set, at its owner's
   (+88) place, 0x72 right and 8 up. */
SFA_FUNC(088CEABC, show_by_record_78) {
    gaddr o = ARG(0);
    int64_t m = (int64_t)S8(o + 78) * 0x354;
    c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
    gaddr w = *W(o + 88);
    *B(o + 1) = 0;
    if (S8(0x09519588u + c->lo) == 0) return;
    *B(o + 1) = 1;
    *H(o + 18) = (uint16_t)(S16(w + 18) + 0x72);
    *H(o + 22) = (uint16_t)(S16(w + 22) - 8);
}

/* (object): its place from the table at 0x08A376C2 by +3 and the signed byte at 0x08B02E08. */
SFA_FUNC(088B53F4, place_from_76c2) {
    gaddr o = ARG(0);
    int16_t i = (int16_t)((int16_t)(*B(o + 3) * 4) + (int32_t)S8(0x08B02E08u) * 2);
    gaddr p = 0x08A376C2u + (uint32_t)((int32_t)i * 2);
    *H(o + 18) = (uint16_t)S16(p);
    *H(o + 22) = (uint16_t)S16(p + 2);
}

/* (object): +98 counts up; from 5, the colours +36 - +39 = 0xFF, +42 - +45 / +48 - +51 = 0, and +128
   moves on (each frame after). */
SFA_FUNC(088B5B2C, count_98_then_white) {
    gaddr o = ARG(0);
    uint32_t n = *H(o + 98);
    if ((int32_t)n >= 5) {
        for (int k = 36; k <= 39; k++) *B(o + k) = 0xFF;
        for (int k = 42; k <= 45; k++) *B(o + k) = 0;
        for (int k = 48; k <= 51; k++) *B(o + k) = 0;
        *B(o + 128) = (uint8_t)(*B(o + 128) + 1);
    }
    *H(o + 98) = (uint16_t)(n + 1);
}

/* (object): x (+18) moves by +98; while it is negative, the limit +76:+77 (a big-endian u16) is added.
   Then animated. */
SFA_FUNC(088BCC2C, move_98_wrap_left) {
    gaddr o = ARG(0);
    int16_t step = S16(o + 98);
    uint32_t sum = (uint32_t)((int32_t)S16(o + 18) + step);
    *H(o + 18) = (uint16_t)sum;
    int32_t x = S16(o + 18);
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)x; c->r[6] = sum; c->r[7] = (uint32_t)(int32_t)step;
    if (x < 0) {
        int8_t lo76 = S8(o + 76), lo77 = S8(o + 77);
        *B(c->r[29] + 17) = (uint8_t)lo76;
        *B(c->r[29] + 16) = (uint8_t)lo77;
        uint32_t lim = *H(c->r[29] + 16);
        *H(o + 18) = (uint16_t)((uint32_t)x + lim);
        c->r[5] = (uint32_t)x + lim; c->r[6] = lim; c->r[7] = (uint32_t)(int32_t)lo77;
    }
    f_088219B0(c);
    c->r[29] += 0x20;
}

/* (object): while GAME + 22's high byte is 0, +38 grows by 4; under 16, +5 = 0 and +73 = 2; from 16, +5
   moves on and +72 = 1. */
SFA_FUNC(088B4424, grow_38_by_4) {
    gaddr o = ARG(0);
    if (((S16(GAME + 22) & 0xFF00) >> 8) != 0) return;
    *H(o + 38) = (uint16_t)(S16(o + 38) + 4);
    if (S16(o + 38) < 16) { *B(o + 5) = 0; *B(o + 73) = 2; return; }
    *B(o + 5) = (uint8_t)(*B(o + 5) + 1);
    *B(o + 72) = 1;
}



SFA_FUNC(0888810C, step_0888810C) { run_step(c, *B(ARG(0) + 128), 0x08A25B8Cu, 5, 0x08888134u); }

SFA_FUNC(08888268, step_08888268) { run_step(c, *B(ARG(0) + 129), 0x08A25B9Cu, 5, 0x08888290u); }

SFA_FUNC(0888B034, step_0888B034) { run_step(c, *B(ARG(0) + 92), 0x08A26B78u, 5, 0x0888B05Cu); }

SFA_FUNC(0888B068, step_0888B068) { run_step(c, *B(ARG(0) + 128), 0x08A26B8Cu, 5, 0x0888B090u); }

SFA_FUNC(088B3F28, step_088B3F28) { run_step(c, *B(ARG(0) + 4), 0x08A37370u, 5, 0x088B3F50u); }

SFA_FUNC(088B46A0, step_088B46A0) { run_step(c, *B(ARG(0) + 4), 0x08A374E0u, 5, 0x088B46C8u); }

SFA_FUNC(089CF220, step_089CF220) { run_step(c, *B(ARG(0) + 5), 0x08AB6320u, 6, 0x089CF248u); }



/* ---------------------------------------------------------------- counters */
static void inc8(gaddr a) { *B(a) = (uint8_t)(*B(a) + 1); }

/* (object): +128 counted on. */
SFA_FUNC(08887EBC, count_128_a) { inc8(ARG(0) + 128); }

SFA_FUNC(088B5B84, count_128_c) { inc8(ARG(0) + 128); }

/* The word at 0x08B0282C = 0xFD000000. */
SFA_FUNC(088AA368, set_08B0282C) { *W(0x08B02828u + 4) = 0xFD000000u; }

/* (object): +24 = 7, +9 = 1. */
SFA_FUNC(088B4484, set_24_7_9_1) { gaddr o = ARG(0); *H(o + 24) = 7; *B(o + 9) = 1; }



#define WRAP20(back, fn) wrap(c, 0x20, 16, back, fn)

void f_088215C4(Cpu *c);
void f_088231C8(Cpu *c);
void f_088233BC(Cpu *c);
void f_088AA398(Cpu *c);
void f_089CEF04(Cpu *c);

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

/* (object): at its owner's (+88) place moved by (0x50, 0x10) / (0x70, -10). */
static void at_owner(gaddr o, int dx, int dy) {
    gaddr w = *W(o + 88);
    *H(o + 18) = (uint16_t)(S16(w + 18) + dx);
    *H(o + 22) = (uint16_t)(S16(w + 22) + dy);
}

SFA_FUNC(088B53BC, call_088231C8_k) { WRAP20(0x088B53CCu, f_088231C8); }

/* 0x088233BC */
SFA_FUNC(08887ECC, call_088233BC_a) { WRAP20(0x08887EDCu, f_088233BC); }

SFA_FUNC(088B5B94, call_088233BC_e) { WRAP20(0x088B5BA4u, f_088233BC); }

/* 0x088215C4 (object_draw) */
SFA_FUNC(0888143C, draw_a) { WRAP20(0x0888144Cu, f_088215C4); }

SFA_FUNC(088816B8, draw_b) { WRAP20(0x088816C8u, f_088215C4); }

SFA_FUNC(088AA37C, call_088AA398) { WRAP20(0x088AA38Cu, f_088AA398); }

/* (object): +93 cleared, then 0x088233BC. */
SFA_FUNC(088BDB9C, clear_93_then_088233BC) { *B(ARG(0) + 93) = 0; WRAP20(0x088BDBACu, f_088233BC); }

/* (object): 0x089CEF04 (object, its +116). */
SFA_FUNC(089CD330, call_089CEF04_116) { ARG(1) = *B(ARG(0) + 116); WRAP20(0x089CD340u, f_089CEF04); }

SFA_FUNC(088BDA40, at_owner_70_m10) { at_owner(ARG(0), 0x70, -10); }

