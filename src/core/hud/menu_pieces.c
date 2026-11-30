/* The pieces of a menu screen: each one's start, step and frame by its kind (+92), with its places
 * divided by the scale the game keeps for that.
 *
 * A piece: +6 / +10 its place, +12 / +14 / +24 / +26 its size and offsets, +36 - +51 its corner
 * colours, +54 / +55 its look, +56 its state, +88 / +93 / +138 flags, +128 its frame count, +136 its
 * shade. Kinds below 15 are small pieces, 15 - 28 the screen's parts, 29 - 35 the choices.
 * Written by reading the translations; checked against them by the snapshot test.
 */
#include "../object/step.h"
#include "../guest_mem.h"

#define GAME           0x08E75910u
#define G_CHOSEN       194           /* s8 of GAME: the chosen choice's kind */
#define PIECE_SCALE    0x08A268F0u   /* a double: every place is divided by it */
#define CHOICE_PICTURES 0x08A264C0u  /* 16 bytes by kind */
#define CHOICE_PLACES  0x08A26934u   /* x, y (u16) by kind - 29 */
#define FIRST_CHOICE   29

void f_08889FC0(Cpu *c); void f_08889968(Cpu *c); void f_08889BA8(Cpu *c); void f_08889C88(Cpu *c);
void f_08889CC8(Cpu *c); void f_08889D64(Cpu *c); void f_08889E00(Cpu *c); void f_08889E80(Cpu *c);
void f_08889F7C(Cpu *c);   /* (piece, picture) */
void f_0888A224(Cpu *c); void f_0888A1B0(Cpu *c); void f_0888A1EC(Cpu *c);
void f_089FB928(Cpu *c);   /* soft float: int to double (v0, v1) */
void f_089FB6A8(Cpu *c);   /* soft float: double (a0, a1) by double (a2, a3) */
void f_089FBA04(Cpu *c);   /* soft float: double to int */

/* The corner colours' bytes. */
static const uint8_t SHADES[12] = { 51, 50, 49, 48, 45, 44, 43, 42, 39, 38, 37, 36 };

/* A piece's s16 at `at` divided by PIECE_SCALE through the soft-float routines, put back. */
static void scaled(Cpu *c, gaddr o, uint32_t at) {
    ARG(0) = (uint32_t)S16(o + at); f_089FB928(c);
    ARG(0) = c->r[2]; ARG(1) = c->r[3]; ARG(2) = *W(PIECE_SCALE); ARG(3) = *W(PIECE_SCALE + 4); f_089FB6A8(c);
    ARG(0) = c->r[2]; ARG(1) = c->r[3]; f_089FBA04(c);
    *H(o + at) = (uint16_t)c->r[2];
}

/* (piece): a choice's look by whether it is the chosen one: full bright, a little larger and in state
   1; or dimmer in state 2. */
SFA_FUNC(08889AD0, choice_look) {
    gaddr o = ARG(0);
    int chosen = (uint32_t)S8(GAME + G_CHOSEN) == *B(o + 92);
    uint8_t shade = chosen ? 0xFF : 0x80;
    *H(o + 24) = chosen ? 0xFFFC : 0;
    *H(o + 12) = chosen ? 0xFFFC : 0;
    *H(o + 14) = chosen ? 0xB8 : 0xB0;
    *H(o + 26) = chosen ? 0x48 : 0x40;
    *B(o + 136) = chosen ? 0xFF : 0xC0;
    for (int i = 0; i < 12; i++) *B(o + SHADES[i]) = shade;
    *B(o + 56) = chosen ? 1 : 2;
}

/* (piece): the long bar's start: 0x290 by 0x28 at (0, 9), its three colours, state 1. */
SFA_FUNC(08889EF8, bar_piece_start) {
    gaddr o = ARG(0);
    *B(o + 88) = 0;
    *B(o + 55) = 7;
    *H(o + 6) = 0;
    *H(o + 10) = 9;
    *H(o + 12) = 0;
    *H(o + 24) = 0x12;
    *H(o + 14) = 0x290;
    *H(o + 26) = 0x28;
    *B(o + 56) = 1;
    *B(o + 136) = 0xC0;
    for (int i = 36; i < 40; i++) *B(o + i) = 0x76;
    for (int i = 42; i < 46; i++) *B(o + i) = 0x76;
    for (int i = 48; i < 52; i++) *B(o + i) = 0xBC;
    *B(o + 93) = 1;
}

/* (piece): a choice's start: its picture and its place (16 higher) by its kind, and its look. */
SFA_FUNC(08889A28, choice_piece_start) {
    gaddr o = ARG(0);
    *B(o + 54) = 0x12;
    *B(o + 88) = 1;
    *B(o + 55) = 7;
    ARG(0) = o; ARG(1) = CHOICE_PICTURES + ((uint32_t)*B(o + 92) << 4); f_08889F7C(c);
    gaddr place = CHOICE_PLACES + (((uint32_t)*B(o + 92) - FIRST_CHOICE) << 2);
    *H(o + 6) = *H(place);
    *B(o + 56) = 2;
    *H(o + 10) = (uint16_t)(*H(place + 2) - 0x10);
    ARG(0) = o; f_08889AD0(c);
    *B(o + 138) = 1;
    *B(o + 93) = 1;
}

/* (piece): a step: +93 set; the small pieces and the choices have their routine or look run and +12
   and +14 scaled; kinds 17 - 20 and 21 - 24 have their own routines. */
SFA_FUNC(0888A010, menu_piece_step) {
    gaddr o = ARG(0);
    uint32_t kind = *B(o + 92);
    *B(o + 93) = 1;
    int scale = 0;
    ARG(0) = o;
    if (kind < 15) { f_0888A224(c); scale = 1; }
    else if (kind >= 17 && kind < 21) f_0888A1B0(c);
    else if (kind >= 21 && kind < 25) f_0888A1EC(c);
    else if (kind >= FIRST_CHOICE && kind < 36) { f_08889AD0(c); scale = 1; }
    if (scale) { scaled(c, o, 12); scaled(c, o, 14); }
}

/* (piece): a frame: its count on, 0x08889FC0, then its own routine by kind (36 and above have none and
   +93 is cleared); +12, +14 and +6 then scaled. */
SFA_FUNC(088895C4, menu_piece_frame) {
    gaddr o = ARG(0);
    ARG(1) = *B(o + 128) + 1u;
    *B(o + 128) = (uint8_t)ARG(1);
    f_08889FC0(c);
    uint32_t kind = *B(o + 92);
    GuestFunc own = 0;
    if (kind < 15) own = f_08889968;
    else if (kind == 15 || kind == 0x1A) own = f_08889BA8;
    else if (kind == 0x10) own = f_08889C88;
    else if (kind < 21) own = f_08889CC8;
    else if (kind < 25) own = f_08889D64;
    else if (kind == 0x19) own = f_08889E00;
    else if (kind == 0x1B) own = f_08889E80;
    else if (kind == 0x1C) own = f_08889EF8;
    else if (kind < 36) own = f_08889A28;
    else *B(o + 93) = 0;
    if (own != 0) { ARG(0) = o; own(c); }
    scaled(c, o, 12);
    scaled(c, o, 14);
    scaled(c, o, 6);
}
