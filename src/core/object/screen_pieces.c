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
