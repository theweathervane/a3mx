/* A bar's row of icons, shown one by one (the icons themselves are filled by bar_icons_fill in
 * hud/bar_numbers.c).
 *
 * Its steps: set up and placed beside its owner's side, then the icons come in every fourth frame,
 * then it signals the screen (GAME + 20 bit 5) and waits for the screen to move on. While the
 * screen is being skipped (BATTLE + 81) the whole row is shown at once.
 *
 * Offsets stay numbers until something shows what they are.
 */
#include "../decomp.h"
#include "../guest_mem.h"

void f_0889F31C(Cpu *c);
void f_0889F35C(Cpu *c);   /* (bar): the icons filled; answers how many are still to show */
void f_0889CFE8(Cpu *c);   /* (bar, 0): an object's set-up */
void f_088988FC(Cpu *c);   /* (fighter, 16): its side */
void f_0889FB94(Cpu *c);   /* (bar): its y */
void f_0882196C(Cpu *c);   /* (object, animation): starts an animation */

#define GAME          0x08E75910u
#define G_SIGNALS     20            /* s16: bit 5 the row is full; the high byte 3: the screen moves on */
#define BATTLE        0x092E1228u
#define B_ICONS       72            /* s16: the last icon of the row */
#define B_SKIPPING    81

#define R_STATE       4
#define R_STEP        5
#define R_X           18            /* s16 */
#define R_Y           22            /* s16 */
#define R_SHOWN       82            /* s16: how many icons it shows */
#define R_86          86
#define R_OWNER       92
#define R_TIMER       112           /* s16 */
#define R_148         148           /* a word */

#define SIDE_X        0x08A2B180u   /* s16 by side */
#define ICON_ROW      0x08A282C6u   /* the row drawn: six bytes an icon, the picture at +4 */
#define ICON_BLANK    0x1EF
#define ROW_ANIMATION 0x08A28410u

/* (bar, more): the row at its end: every icon shown, and `more` past them. */
SFA_FUNC(0889F31C, icon_row_end) {
    gaddr bar = ARG(0);
    *B(bar + R_STEP) = 1; *B(bar + R_STATE) = 1;
    *H(bar + R_SHOWN) = (uint16_t)((int16_t)ARG(1) + S16(BATTLE + B_ICONS));
    CALL1(f_0889F35C, bar);
}

/* (bar): the first step: set up, placed by the owner's side, all ten icons blanked (their top bit
   kept), filled, and its animation started. After that: the end while skipping, or the next state
   once the screen moves on. */
SFA_FUNC(0889F0DC, icon_row_start) {
    gaddr bar = ARG(0);
    if (*B(bar + R_STEP) == 0) {
        CALL2(f_0889CFE8, bar, 0);
        *B(bar + R_STEP) = (uint8_t)(*B(bar + R_STEP) + 1);
        *W(bar + R_148) = 2;
        *H(bar + R_86) = 8;
        *H(bar + R_TIMER) = 0x10;
        *H(bar + R_X) = (uint16_t)S16(SIDE_X + CALL2(f_088988FC, *W(bar + R_OWNER), 0x10) * 2);
        *H(bar + R_Y) = (uint16_t)CALL1(f_0889FB94, bar);
        for (uint32_t i = 0; i < 10; i++) {
            gaddr icon = ICON_ROW + i * 6;
            *H(icon + 4) = (uint16_t)((*H(icon + 4) & 0x8000) | ICON_BLANK);
        }
        CALL1(f_0889F35C, bar);
        CALL2(f_0882196C, bar, *W(ROW_ANIMATION));
    } else if (S8(BATTLE + B_SKIPPING) != 0) {
        CALL2(f_0889F31C, bar, 2);
    } else if ((S16(GAME + G_SIGNALS) & 0xFF00) == 0x300) {
        *B(bar + R_STEP) = 0;
        *B(bar + R_STATE) = (uint8_t)(*B(bar + R_STATE) + 1);
    }
}

/* (bar): every fourth frame one more icon shows (up to the whole row); when none are left to show,
   the next step and the signal to the screen. */
SFA_FUNC(0889F254, icon_row_fill) {
    gaddr bar = ARG(0);
    if (S8(BATTLE + B_SKIPPING) != 0) { CALL2(f_0889F31C, bar, 0); return; }
    int16_t left = (int16_t)(S16(bar + R_TIMER) - 1);
    *H(bar + R_TIMER) = (uint16_t)left;
    if (left == 0) {
        *H(bar + R_TIMER) = 4;
        *H(bar + R_SHOWN) = (uint16_t)(S16(bar + R_SHOWN) + 1);
        int16_t all = (int16_t)(S16(BATTLE + B_ICONS) + 1);
        if (all < S16(bar + R_SHOWN)) *H(bar + R_SHOWN) = (uint16_t)all;
    }
    if (CALL1(f_0889F35C, bar) == 0) {
        *B(bar + R_STEP) = (uint8_t)(*B(bar + R_STEP) + 1);
        *H(GAME + G_SIGNALS) = (uint16_t)(S16(GAME + G_SIGNALS) | 0x20);
    }
}

/* ---- a picture by slot ---- */

#define SLOT_OWNER     88            /* the object's owner */
#define SLOT_PICTURES  0x08A3CC78u   /* the animations by picture */
#define SLOT_WANTED    0x08A058A0u   /* s16: slot * 20 + wanted * 2, the picture it names */

void f_088D0BA8(Cpu *c);   /* (out, slot): the slot's eight halfwords */
void f_0882196C(Cpu *c);   /* (object, animation) */
void f_088215C4(Cpu *c);   /* (object): drawn */

/* (object, slot, first, wanted): the owner's record for the slot read; its entry at +3 - first, under 15,
   picks the picture: with the owner's +3 bit for the slot, that place's picture (6 and up show 14); else
   at the wanted place the picture the table names, when under 15. Drawn unless it stopped there. The
   record lives on the stack, as the PSP code keeps it. */
SFA_FUNC(088D0C08, picture_by_slot) {
    gaddr o = ARG(0);
    uint32_t slot = ARG(1) & 0xFF, first = ARG(2) & 0xFF, wanted = ARG(3) & 0xFF;
    c->r[29] -= 0x40;
    gaddr own = *W(o + SLOT_OWNER), record = c->r[29] + 0x10;
    ARG(0) = record; ARG(1) = slot; f_088D0BA8(c);
    uint32_t place = *B(o + 3) - first;
    int draw = 0;
    if (*H(record + place * 2) < 15) {
        if ((uint32_t)(int32_t)S8(own + 3) & (1u << (slot & 31))) {
            int32_t pic = (int16_t)place;
            if (pic >= 6) pic = 0xE;
            ARG(0) = o; ARG(1) = *W(SLOT_PICTURES + (uint32_t)pic * 4); f_0882196C(c);
            draw = 1;
        } else if (place != wanted) draw = 1;
        else {
            int32_t pic = (int16_t)*H(SLOT_WANTED + slot * 20 + wanted * 2);
            if (pic < 15) {
                ARG(0) = o; ARG(1) = *W(SLOT_PICTURES + (uint32_t)pic * 4); f_0882196C(c);
                draw = 1;
            }
        }
    }
    if (draw) { ARG(0) = o; f_088215C4(c); }
    c->r[29] += 0x40;
}

/* ---- picture objects by type ---- */

#define PICTURE_TYPES  0x08A3CB40u   /* 8 bytes a type: picture, -, x (s16), y (s16), layer */
#define OPTIONS_KIND   0x0950FF4Au   /* u8 */

void f_088B9F50(Cpu *c);   /* (kind): taken off the options */

/* The slot a picture type names: types 1 - 7 slot 0, 9 - 15 slot 1, 17 - 23 slot 2; -1 for the rest. */
static int slot_of_type(int32_t type) {
    if (type > 0 && type < 8) return 0;
    if (type >= 9 && type < 16) return 1;
    if (type >= 17 && type < 24) return 2;
    return -1;
}

/* (object): its slot's picture (picture_by_slot, with the owner's byte for it) for types that name a
   slot, types 24 / 25 just drawn; then, unless the options' kind is 3, kind 0 taken off the options. */
SFA_FUNC(088D0D64, picture_by_type_slot) {
    gaddr o = ARG(0);
    int32_t type = *B(o + 3);
    int slot = slot_of_type(type);
    if (slot >= 0) {
        ARG(0) = o; ARG(1) = (uint32_t)slot; ARG(2) = (uint32_t)slot * 8 + 1;
        ARG(3) = *B(*W(o + SLOT_OWNER) + slot);
        f_088D0C08(c);
    } else if (type == 0x18 || type == 0x19) {
        ARG(0) = o; f_088215C4(c);
    }
    if (*B(OPTIONS_KIND) != 3) { ARG(0) = 0; f_088B9F50(c); }
}

/* (object): a picture object's start: running, its layer and place by type; types 0 / 8 / 16 / 24 / 25
   show the type's own picture, the others their slot's (when under 15). */
SFA_FUNC(088D09A8, picture_object_start) {
    gaddr o = ARG(0);
    *B(o + 4) = (uint8_t)(*B(o + 4) + 1);
    *W(o + 148) = 7; *H(o + 86) = 0x18; *W(o + 164) = 1;
    *B(o + 13) = 0; *B(o + 12) = 0; *H(o + 38) = 0; *B(o + 14) = 0; *B(o + 11) = 0;
    int32_t type = *B(o + 3);
    *H(o + 24) = 7; *B(o + 168) = 1; *B(o + 72) = 1;
    gaddr e = PICTURE_TYPES + (uint32_t)type * 8;
    *B(o + 9) = *B(e + 6);
    *H(o + 18) = *H(e + 2);
    *H(o + 22) = *H(e + 4);
    int32_t pic = -1;
    int slot = slot_of_type(type);
    if (slot < 0) { if (type == 0 || type == 8 || type == 16 || type == 24 || type == 25) pic = *B(e); }
    else {
        int16_t v = S16(SLOT_WANTED + (uint32_t)slot * 20 + (uint32_t)(type - (slot * 8 + 1)) * 2);
        if (v < 15) pic = v;
    }
    if (pic >= 0) { ARG(0) = o; ARG(1) = *W(SLOT_PICTURES + (uint32_t)pic * 4); f_0882196C(c); }
    *H(o + 82) = 0;
    *B(o + 1) = 0; *B(o + 5) = 0;
}


void f_0882196C(Cpu *c);

static void frame_s0_out(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* The end of a set-up with the object in s0 (0x20 frame): for a0 from 17 to 23, when the half-word
 * a0 - 17 in a1's table at +0x28 is below 15, 0x0882196C (it, that word at 0x08A3CC78); then +82,
 * +1 and +5 cleared. */
SFA_FUNC(088D0B40, tail_picture_by_index) {
    c->r[6] = (int32_t)ARG(0) < 17;
    int low = c->r[6] != 0;
    c->r[6] = (int32_t)ARG(0) < 24;
    if (!low) {
        int in = c->r[6] != 0;
        c->r[5] += 0x28;
        if (in) {
            ARG(0) += ARG(0);
            ARG(0) = c->r[5] + ARG(0);
            ARG(0) = *H(ARG(0) - 34);
            c->r[5] = (uint32_t)((int32_t)(ARG(0) << 16) >> 16);
            ARG(0) = (int32_t)c->r[5] < 15;
            int ok = ARG(0) != 0;
            ARG(0) = c->r[5] << 2;
            if (ok) {
                c->r[5] = 0x08A3CC78u;
                ARG(0) += c->r[5];
                c->r[5] = *W(ARG(0));
                ARG(0) = c->r[16]; f_0882196C(c);
            }
        }
    }
    *H(c->r[16] + 82) = 0;
    *B(c->r[16] + 1) = 0;
    *B(c->r[16] + 5) = 0;
    frame_s0_out(c);
}


void f_088215C4(Cpu *c);

static void frame_out(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

/* (obj): while its +78 is below 2, every 4th frame (+82 counting to 4) its picture index +84 goes round
 * 0..5; then 0x088215C4 (0x20 frame). */
SFA_FUNC(088D1034, anim_84_every_4) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 78);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = (int32_t)ARG(1) < 2;
    if (ARG(1) != 0) {
        ARG(1) = (uint32_t)S16(ARG(0) + 82);
        ARG(2) = 4;
        ARG(1) += 1;
        ARG(3) = ARG(1) << 16;
        *H(ARG(0) + 82) = (uint16_t)ARG(1);
        ARG(1) = (uint32_t)((int32_t)ARG(3) >> 16);
        if (ARG(1) == 4) {
            ARG(1) = *H(ARG(0) + 84) + 1u;
            ARG(2) = ARG(1) & 0xFFFF;
            *H(ARG(0) + 84) = (uint16_t)ARG(1);
            ARG(1) = (int32_t)ARG(2) < 6;
            if (ARG(1) == 0) *H(ARG(0) + 84) = 0;
            *H(ARG(0) + 82) = 0;
        }
    }
    f_088215C4(c);
    frame_out(c);
}



void f_088215C4(Cpu *c);
void f_088B9F50(Cpu *c);
void f_088D0C08(Cpu *c);

static void frame_out_tails452(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

/* The end of a routine in a 0x20 frame (a0 an object, a1 a count, a2 a record): 0x088D0C08 (a0, 2,
 * 0x11, the record's +2) for counts 17..23, 0x088215C4 (a0) for 24 and 25; then 0x088B9F50 (0) unless
 * the byte at 0x0950FF4A is 3. */
SFA_FUNC(088D0DD4, tail_by_count_0c08_or_15c4) {
    ARG(3) = (int32_t)ARG(1) < 17;
    int low = ARG(3) != 0;
    ARG(3) = (int32_t)ARG(1) < 24;
    int show = 0;
    if (!low && ARG(3) != 0) {
        ARG(3) = (uint32_t)S8(ARG(2) + 2) & 0xFF;
        ARG(1) = 2;
        ARG(2) = 0x11; f_088D0C08(c);
    } else {
        ARG(2) = 0x18;
        int is18 = ARG(1) == 0x18;
        ARG(2) = 0x19;
        if (is18) show = 1;
        else {
            int other = ARG(1) != 0x19;
            ARG(1) = 0x09510000u;
            show = !other;
        }
        if (show) { f_088215C4(c); }
    }
    ARG(1) = 0x09510000u - 0xC0;
    ARG(1) = *B(ARG(1) + 10);
    ARG(0) = 3;
    if (ARG(1) != 3) { ARG(0) = 0; f_088B9F50(c); }
    frame_out_tails452(c);
}



/* (obj): +4 one up, +1 = 1, +148 = 10, +164, +13, +12, +38, +14, +11, +9 cleared, +24 = 7, +72 and +168
 * = 1, +84 the half for its +78 at 0x08A3CD58, x (+18) the half for it at 0x08A3D2B0 and y (+22) = 0x30
 * (leaf). */
SFA_FUNC(088D12E0, start_label_by_78) {
    ARG(1) = *B(ARG(0) + 4);
    ARG(3) = 1;
    ARG(1) += 1;
    *B(ARG(0) + 4) = (uint8_t)ARG(1);
    ARG(1) = 0xA;
    *B(ARG(0) + 1) = 1;
    *W(ARG(0) + 148) = 0xA;
    ARG(2) = 0;
    *W(ARG(0) + 164) = 0;
    *B(ARG(0) + 13) = 0;
    ARG(1) = 0;
    *B(ARG(0) + 12) = 0;
    *H(ARG(0) + 38) = 0;
    *B(ARG(0) + 14) = 0;
    *B(ARG(0) + 11) = 0;
    *B(ARG(0) + 9) = 0;
    ARG(2) = 7;
    ARG(3) = (uint32_t)S8(ARG(0) + 78);
    ARG(1) = 1;
    *H(ARG(0) + 24) = 7;
    *B(ARG(0) + 72) = 1;
    *B(ARG(0) + 168) = 1;
    ARG(2) = 0x08A3CD58u;
    ARG(1) = ARG(3) + ARG(3);
    ARG(2) = ARG(1) + ARG(2);
    ARG(2) = (uint32_t)S16(ARG(2));
    ARG(3) = 0x08A40000u;
    *H(ARG(0) + 84) = (uint16_t)ARG(2);
    ARG(2) = ARG(3) - 0x2D50;
    ARG(1) += ARG(2);
    ARG(1) = *H(ARG(1));
    *H(ARG(0) + 18) = (uint16_t)ARG(1);
    *H(ARG(0) + 22) = 0x30;
}



/* (effect): +4 one up, +1 = 1, +148 = 0xA, +164, +13, +12, +38, +14, +11, +9 and +82 cleared, +24 = 7, +72
 * and +168 = 1, and by its +76: 0 at (0x40, 0x80) with +84 = 6, 1 at (0x140, 0x80) with +84 = 0xC
 * (leaf). */
SFA_FUNC(088D13C8, effect_setup_by_76) {
    ARG(1) = *B(ARG(0) + 4) + 1u;
    *B(ARG(0) + 4) = (uint8_t)ARG(1);
    ARG(1) = 0xA;
    *B(ARG(0) + 1) = 1;
    *W(ARG(0) + 148) = 0xA;
    ARG(2) = 0;
    *W(ARG(0) + 164) = 0;
    *B(ARG(0) + 13) = 0;
    ARG(1) = 0;
    *B(ARG(0) + 12) = 0;
    *H(ARG(0) + 38) = 0;
    *B(ARG(0) + 14) = 0;
    *B(ARG(0) + 11) = 0;
    *B(ARG(0) + 9) = 0;
    ARG(2) = 1;
    *H(ARG(0) + 24) = 7;
    *B(ARG(0) + 72) = 1;
    ARG(1) = (uint32_t)S8(ARG(0) + 76);
    *B(ARG(0) + 168) = 1;
    if (ARG(1) == 0) {
        ARG(1) = 6;
        ARG(2) = 0x40;
        *H(ARG(0) + 84) = 6;
        ARG(1) = 0x80;
        *H(ARG(0) + 18) = 0x40;
        *H(ARG(0) + 22) = 0x80;
    } else {
        int one = ARG(1) == ARG(2);
        if (one) {
            *H(ARG(0) + 84) = 0xC;
            *H(ARG(0) + 18) = 0x140;
            *H(ARG(0) + 22) = 0x80;
        }
    }
    *H(ARG(0) + 82) = 0;
}



void f_088215C4(Cpu *c);
void f_0882196C(Cpu *c);

static void frame_out_tails467(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

/* (the tail of an object step; a0 an index, a1 its half list, s0 the obj): for indexes 9..15 (list +2
 * from +0x14) and 17..23 (from +0x28), a list half below 15 runs 0x0882196C (obj, the script for it at
 * 0x08A3CC78); then +82, +1 and +5 cleared and the caller's s0 and ra back with its 0x20 frame gone. */
SFA_FUNC(088D0AE4, step_tail_by_index_cc78) {
    int32_t n = (int32_t)ARG(0);
    c->r[6] = n < 9;
    int low = c->r[6] != 0;
    c->r[6] = n < 17;
    int group = 0;
    if (!low) {
        c->r[6] = n < 16;
        if (c->r[6] != 0) group = 1;
        else c->r[6] = n < 17;
    }
    if (group == 0) {
        int below17 = c->r[6] != 0;
        c->r[6] = n < 24;
        if (!below17) {
            int top = c->r[6] == 0;
            c->r[5] += 0x28;
            if (!top) group = 2;
        }
    }
    if (group == 1) c->r[5] += 0x14;
    if (group != 0) {
        ARG(0) = ARG(0) + ARG(0);
        ARG(0) = c->r[5] + ARG(0);
        ARG(0) = *H(ARG(0) + (group == 1 ? 0xFFFFFFEEu : 0xFFFFFFDEu));
        c->r[5] = (uint32_t)((int32_t)(ARG(0) << 16) >> 16);
        ARG(0) = (int32_t)c->r[5] < 15;
        int ok = ARG(0) != 0;
        ARG(0) = c->r[5] << 2;
        if (ok) {
            c->r[5] = 0x08A3CC78u;
            ARG(0) += c->r[5];
            c->r[5] = *W(ARG(0));
            ARG(0) = c->r[16];
            c->r[31] = group == 1 ? 0x088D0B38u : 0x088D0B8Cu; f_0882196C(c);
        }
    }
    *H(c->r[16] + 82) = 0;
    *B(c->r[16] + 1) = 0;
    *B(c->r[16] + 5) = 0;
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (effect): +4 one up, +1, +9, +72 and +168 = 1, +148 = 0xA, +164, +13, +12, +38, +14 and +82 cleared,
 * +24 = 7, +84 the half for its +78 at 0x08A3CD50, +11 = 2 for +78 = 1 (else 0), at the point pair for
 * +78 at 0x08A3D270 (leaf). */
SFA_FUNC(088D0F88, effect_setup_by_78_cd50) {
    ARG(1) = *B(ARG(0) + 4) + 1u;
    ARG(3) = 1;
    *B(ARG(0) + 4) = (uint8_t)ARG(1);
    ARG(1) = 0xA;
    *B(ARG(0) + 1) = 1;
    *W(ARG(0) + 148) = 0xA;
    *W(ARG(0) + 164) = 0;
    ARG(2) = 0;
    *B(ARG(0) + 9) = 1;
    *B(ARG(0) + 13) = 0;
    ARG(1) = 0;
    *B(ARG(0) + 12) = 0;
    *H(ARG(0) + 38) = 0;
    *B(ARG(0) + 14) = 0;
    *B(ARG(0) + 11) = 0;
    ARG(2) = 7;
    ARG(1) = (uint32_t)S8(ARG(0) + 78);
    ARG(3) = 1;
    *H(ARG(0) + 24) = 7;
    c->r[8] = 0x08A3CD50u;
    *B(ARG(0) + 72) = 1;
    ARG(2) = ARG(1) + ARG(1);
    *B(ARG(0) + 168) = 1;
    ARG(2) = (uint32_t)S16(ARG(2) + c->r[8]);
    *B(ARG(0) + 11) = 0;
    *H(ARG(0) + 84) = (uint16_t)ARG(2);
    if (ARG(1) == ARG(3)) {
        ARG(2) = 2;
        *B(ARG(0) + 11) = 2;
    }
    ARG(1) <<= 1;
    ARG(2) = 0x08A3D270u;
    ARG(1) += ARG(1);
    ARG(1) += ARG(2);
    ARG(2) = *H(ARG(1));
    *H(ARG(0) + 18) = (uint16_t)ARG(2);
    ARG(1) = *H(ARG(1) + 2);
    *H(ARG(0) + 82) = 0;
    *H(ARG(0) + 22) = (uint16_t)ARG(1);
}

/* (effect): it animates (+84) every fourth frame (+82): with +76 = 0 through 6..11 (back to 6), with
 * +76 = 1 through 12..17 (back to 12); then 0x088215C4 (0x20 frame). */
SFA_FUNC(088D1468, animate_84_by_76) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 76);
    *W(c->r[29] + 16) = c->r[31];
    ARG(2) = 1;
    uint32_t top = 0, back = 0;
    if (ARG(1) == 0) { top = 12; back = 6; }
    else if (ARG(1) == ARG(2)) { top = 18; back = 0xC; }
    if (top != 0) {
        ARG(1) = (uint32_t)S16(ARG(0) + 82) + 1;
        ARG(2) = 4;
        ARG(3) = ARG(1) << 16;
        *H(ARG(0) + 82) = (uint16_t)ARG(1);
        ARG(1) = (uint32_t)((int32_t)ARG(3) >> 16);
        if (ARG(1) == ARG(2)) {
            ARG(1) = *H(ARG(0) + 84) + 1u;
            ARG(2) = ARG(1) & 0xFFFF;
            *H(ARG(0) + 84) = (uint16_t)ARG(1);
            ARG(1) = (int32_t)ARG(2) < (int32_t)top;
            int under = ARG(1) != 0;
            ARG(1) = back;
            if (!under) *H(ARG(0) + 84) = (uint16_t)back;
            *H(ARG(0) + 82) = 0;
        }
    }
    f_088215C4(c);
    frame_out_tails467(c);
}



static void frame_out_tails470(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

/* (obj): unless at step +3 = 3, +86 = 0x1E, 0x1F or 0x20 by the state (0, 1 or 2, +1984 of the word
 * table 0x09358410) of the slot picked from 0x08A3D23A by the round's +56 and the +337 of the fighter
 * +76 from 0x08A17F88; then the handler for +3 from the list at 0x08A3D24C (0x20 frame). */
SFA_FUNC(088D0E84, slot_state_86_then_d24c) {
    c->r[29] -= 0x20;
    ARG(1) = *B(ARG(0) + 3);
    ARG(2) = 3;
    *W(c->r[29] + 16) = c->r[31];
    int three = ARG(1) == ARG(2);
    ARG(2) = 0x08A40000u;
    if (!three) {
        ARG(2) = *W(((uint32_t)S8(ARG(0) + 76) << 2) + 0x08A17F88u);
        ARG(3) = (uint32_t)S16(0x092E1228u + 56) << 2;
        ARG(2) = (uint32_t)S8(ARG(2) + 337);
        ARG(2) = (uint32_t)S8(ARG(3) + ARG(2) + 0x08A3D23Au);
        ARG(3) = (ARG(2) << 2) + 0x09358410u;
        ARG(2) = *W(ARG(3) + 1984);
        c->r[8] = 1;
        if (ARG(2) == 0) {
            *H(ARG(0) + 86) = 0x1E;
            ARG(2) = *W(ARG(3) + 1984);
        }
        if (ARG(2) == c->r[8]) {
            *H(ARG(0) + 86) = 0x1F;
            ARG(2) = *W(ARG(3) + 1984);
        }
        ARG(3) = 2;
        int two = ARG(2) == ARG(3);
        ARG(2) = 0x08A40000u;
        if (two) *H(ARG(0) + 86) = 0x20;
    }
    ARG(1) = *W((ARG(1) << 2) + 0x08A3D24Cu);
    ARG(2) = 0x08A3D24Cu;
    rt_call_indirect(c, ARG(1));
    frame_out_tails470(c);
}



void f_088215C4(Cpu *c);
void f_088356E8(Cpu *c);

/* (obj): 0x088356E8 (0x09510000) gives a row; +18/+22 from the 0x08A3D290 pair by +78; +84 from the
 * 0x08A3CF70 table (row * 17 + the 0x08A3CEC8 entry by row and 0x0950FF44 by +78, less 6), followed
 * once when bit 7 is set, plus 0x18; then 0x088215C4. */
SFA_FUNC(088D11D8, row_table_84) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 0x09510000u;
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = 0x0950FF40u; f_088356E8(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 78);
    c->r[6] = ARG(0) << 1;
    c->r[6] += c->r[6];
    c->r[5] = c->r[6] + 0x08A3D290u;
    c->r[6] = *H(c->r[5]);
    *H(c->r[16] + 18) = (uint16_t)c->r[6];
    c->r[5] = *H(c->r[5] + 2);
    c->r[6] = 0x08A40000u;
    *H(c->r[16] + 22) = (uint16_t)c->r[5];
    c->r[7] = c->r[2] << 2;
    c->r[5] = c->r[7] + 0x08A3CEC8u;
    c->r[6] = *B(c->r[17] + 4);
    c->r[5] = *W(c->r[5]);
    c->r[6] <<= 2;
    c->r[5] += c->r[6];
    ARG(0) = c->r[5] + ARG(0);
    ARG(0) = (uint32_t)S8(ARG(0));
    c->r[5] = c->r[2] << 4;
    ARG(0) = (ARG(0) - 6) & 0xFF;
    c->r[5] = c->r[2] + c->r[5];
    c->r[6] = c->r[5] + ARG(0);
    ARG(0) = 0x08A3CF70u;
    c->r[6] += ARG(0);
    c->r[6] = *B(c->r[6]);
    c->r[7] = c->r[6] & 0x80;
    if (c->r[7] != 0) {
        c->r[6] &= 0x7F;
        c->r[5] += c->r[6];
        ARG(0) = c->r[5] + ARG(0);
        c->r[6] = *B(ARG(0));
    }
    ARG(0) = c->r[6] + 0x18;
    *H(c->r[16] + 84) = (uint16_t)ARG(0);
    ARG(0) = c->r[16]; f_088215C4(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}



void f_088356E8(Cpu *c);

/* (obj): 0x088356E8 (0x09510000) gives a row; the step (+4) on, +1 set, +148 10, flags cleared,
 * +24 7, +72/+168 set and +84 from the 0x08A3CF70 table as in 0x088D11D8. */
SFA_FUNC(088D10D4, row_table_init) {
    c->r[29] -= 0x10;
    *W(c->r[29]) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 4) = c->r[17];
    ARG(0) = 0x09510000u;
    c->r[17] = 0;
    *W(c->r[29] + 8) = c->r[18];
    *W(c->r[29] + 12) = c->r[31];
    c->r[18] = 0x0950FF40u; f_088356E8(c);
    ARG(0) = *B(c->r[16] + 4) + 1;
    c->r[5] = 1;
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    ARG(0) = 0xA;
    *B(c->r[16] + 1) = (uint8_t)c->r[5];
    *W(c->r[16] + 148) = ARG(0);
    *W(c->r[16] + 164) = 0;
    *B(c->r[16] + 13) = (uint8_t)c->r[17];
    ARG(0) = 0;
    *B(c->r[16] + 12) = (uint8_t)c->r[17];
    *H(c->r[16] + 38) = 0;
    *B(c->r[16] + 14) = 0;
    *B(c->r[16] + 11) = 0;
    c->r[5] = 7;
    *B(c->r[16] + 9) = 0;
    ARG(0) = 1;
    *H(c->r[16] + 24) = (uint16_t)c->r[5];
    *B(c->r[16] + 72) = (uint8_t)ARG(0);
    *B(c->r[16] + 168) = (uint8_t)ARG(0);
    ARG(0) = (c->r[2] << 2) + 0x08A3CEC8u;
    c->r[5] = *B(c->r[18] + 4);
    ARG(0) = *W(ARG(0));
    c->r[5] <<= 2;
    c->r[6] = (uint32_t)S8(c->r[16] + 78);
    ARG(0) += c->r[5];
    ARG(0) += c->r[6];
    ARG(0) = (uint32_t)S8(ARG(0));
    c->r[5] = c->r[2] << 4;
    ARG(0) = (ARG(0) - 6) & 0xFF;
    c->r[5] = c->r[2] + c->r[5];
    c->r[6] = c->r[5] + ARG(0);
    ARG(0) = 0x08A3CF70u;
    c->r[6] += ARG(0);
    c->r[6] = *B(c->r[6]);
    c->r[7] = c->r[6] & 0x80;
    if (c->r[7] != 0) {
        c->r[6] &= 0x7F;
        c->r[5] += c->r[6];
        ARG(0) = c->r[5] + ARG(0);
        c->r[6] = *B(ARG(0));
    }
    ARG(0) = c->r[6] + 0x18;
    *H(c->r[16] + 84) = (uint16_t)ARG(0);
    c->r[16] = *W(c->r[29]);
    c->r[17] = *W(c->r[29] + 4);
    c->r[18] = *W(c->r[29] + 8);
    c->r[31] = *W(c->r[29] + 12);
    c->r[29] += 0x10;
}


#include "../object/step.h"

SFA_FUNC(088D0F54, step_088D0F54) { run_step(c, *B(ARG(0) + 4), 0x08A3D260u, 5, 0x088D0F7Cu); }

SFA_FUNC(088D10A0, step_088D10A0) { run_step(c, *B(ARG(0) + 4), 0x08A3D280u, 5, 0x088D10C8u); }

SFA_FUNC(088D12AC, step_088D12AC) { run_step(c, *B(ARG(0) + 4), 0x08A3D2A0u, 5, 0x088D12D4u); }

SFA_FUNC(088D1394, step_088D1394) { run_step(c, *B(ARG(0) + 4), 0x08A3D2B8u, 5, 0x088D13BCu); }

