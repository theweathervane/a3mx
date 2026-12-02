/* Small object steps: objects moved by their speeds, sliding, rising and swinging, counting down to
 * their next part, started with a kind, a place and an animation, stepped by type through their tables,
 * and drawn. Many are the intro's and the menus' pieces.
 * Written by reading the translations; checked with the snapshot test.
 */
#include "step.h"
#include "../guest_mem.h"

#define GAME           0x08E75910u
#define BATTLE         0x092E1228u

void rt_call_indirect(Cpu *c, uint32_t addr);
void f_08855D80(Cpu *c);   /* intro_place */
void f_08823338(Cpu *c);   /* object_make_list_3 */
void f_08821424(Cpu *c);   /* object_draw_if_on_screen */
void f_08881D9C(Cpu *c);   /* setup_kind_at */
void f_088215C4(Cpu *c);   /* object_draw */
void f_088219B0(Cpu *c);   /* object_animate */
void f_0882196C(Cpu *c);   /* object_set_animation */
void f_0884FEAC(Cpu *c);   /* move_by_96_100 */
void f_08880E74(Cpu *c);   /* move_down_wrapping */
void f_08821368(Cpu *c);   /* game_random */
void f_089CEFC8(Cpu *c);   /* bounce_by_88 */
void f_0889DB8C(Cpu *c);   /* place_kind */
void f_088231C8(Cpu *c);   /* object_free_32 */
void f_088214E8(Cpu *c);   /* object_draw_if_on_screen_margin */
void f_0887DF88(Cpu *c);   /* object_set_animation_n */
void f_08881F70(Cpu *c);   /* make_beside_15 */
void f_0887684C(Cpu *c);   /* fighter_set_frame */
void f_088768F0(Cpu *c);   /* fighter_next_frame */
void f_08961A6C(Cpu *c);   /* move_accelerating */
void f_08961778(Cpu *c);   /* step_08961778 */
void f_08961910(Cpu *c);   /* step_08961910 */

/* (object): +5 = 2 above 64 (+18); moved by its speeds, then animated. */
SFA_FUNC(0884FDC4, move_then_animate_64) {
    gaddr o = ARG(0);
    if (S16(o + 18) < 64) *B(o + 5) = 2;
    ARG(0) = o; f_0884FEAC(c);
    ARG(0) = o; f_088219B0(c);
}

/* (object): +20 moved by +100; at or above 0 its high half (+22) goes down by +77; then drawn. */
SFA_FUNC(0889D71C, rise_then_drop_by_77) {
    gaddr o = ARG(0);
    int32_t y = (int32_t)(*W(o + 20) + *W(o + 100));
    *W(o + 20) = (uint32_t)y;
    if (y <= 0) *H(o + 22) = (uint16_t)(S16(o + 22) + *B(o + 77));
    f_088215C4(c);
}

/* (object): +16 moved by +96 (back when +11, its facing, is 0), +96 by +104; once +96 is below 0 both
   stop (0) and the answer is 0, else +96. */
SFA_FUNC(0895E620, slow_to_stop) {
    gaddr o = ARG(0);
    uint32_t v = *W(o + 96);
    if (*B(o + 11) == 0) *W(o + 16) -= v; else *W(o + 16) += v;
    v += *W(o + 104);
    *W(o + 96) = v;
    if ((int32_t)v < 0) { *W(o + 96) = 0; *W(o + 104) = 0; RETURN(0); return; }
    RETURN(v);
}

/* (object): +16 moved by +96 (against facing as 0x0895E620), +20 by +100; both speeds grow by +104 /
   +108. Returns +100. */
SFA_FUNC(08961448, move_accelerating_facing) {
    gaddr o = ARG(0);
    uint32_t v = *W(o + 96);
    if (*B(o + 11) == 0) *W(o + 16) -= v; else *W(o + 16) += v;
    *W(o + 96) = v + *W(o + 104);
    uint32_t vy = *W(o + 100);
    *W(o + 20) += vy;
    vy += *W(o + 108);
    *W(o + 100) = vy;
    RETURN(vy);
}

/* (object): +100 grows by +108 until it reaches +88 (towards +108's sign); then it is +88, and +108
   and +88 turn round. */
SFA_FUNC(089DBEC0, swing_100) {
    gaddr o = ARG(0);
    int32_t acc = (int32_t)*W(o + 108);
    int32_t v = (int32_t)(*W(o + 100) + (uint32_t)acc);
    *W(o + 100) = (uint32_t)v;
    int32_t limit = (int32_t)*W(o + 88);
    int32_t a = v, b = limit;
    if (acc < 0) { a = -v; b = -limit; }
    if (a < b) return;
    *W(o + 100) = (uint32_t)limit;
    *W(o + 108) = (uint32_t)-acc;
    *W(o + 88) = (uint32_t)-limit;
}

/* (object): +18 up by 16, stopping at 160 with the next part (+5) and +82 = 16; then moved down
   (move_down_wrapping). */
SFA_FUNC(08880DDC, rise_to_160) {
    gaddr o = ARG(0);
    int16_t y = (int16_t)(S16(o + 18) - 16);
    if (y < 160) {
        *B(o + 5) = (uint8_t)(*B(o + 5) + 1);
        *H(o + 82) = 16;
        y = 0xA0;
    }
    *H(o + 18) = (uint16_t)y;
    f_08880E74(c);
}

/* +16 moved by +96 until it is below `limit`; there it stops, with the next part (+5) and +82 = 16;
   then moved down (move_down_wrapping). */
static void slide_left_to(Cpu *c, int32_t limit) {
    gaddr o = ARG(0);
    int32_t x = (int32_t)(*W(o + 16) + *W(o + 96));
    *W(o + 16) = (uint32_t)x;
    if (x < limit) {
        *W(o + 16) = (uint32_t)limit;
        *B(o + 5) = (uint8_t)(*B(o + 5) + 1);
        *W(o + 96) = 0;
        *H(o + 82) = 16;
    }
    f_08880E74(c);
}

SFA_FUNC(08881920, slide_left_to_88) { slide_left_to(c, 0x880000); }
SFA_FUNC(08881ACC, slide_left_to_78) { slide_left_to(c, 0x780000); }

/* (object): from intro stage 7 (BATTLE +44) the next step (+4); before it, +16 moved by +96 (which
   slows by one pixel a frame), the next step once +16 is left of -112. */
SFA_FUNC(08857254, slide_off_left) {
    gaddr o = ARG(0);
    if (!(S8(BATTLE + 44) < 7)) { *B(o + 4) = (uint8_t)(*B(o + 4) + 1); return; }
    uint32_t v = *W(o + 96);
    int32_t x = (int32_t)(v + *W(o + 16));
    *W(o + 96) = v - 0x10000;
    *W(o + 16) = (uint32_t)x;
    if (x < -112) *B(o + 4) = (uint8_t)(*B(o + 4) + 1);
}

/* (object): from intro stage 7 the next step (+4); before it, +82 counts down, the next part (+5) at 0. */
SFA_FUNC(08857200, count_82_until_stage_7) {
    gaddr o = ARG(0);
    if (!(S8(BATTLE + 44) < 7)) { *B(o + 4) = (uint8_t)(*B(o + 4) + 1); return; }
    int16_t n = (int16_t)(S16(o + 82) - 1);
    *H(o + 82) = (uint16_t)n;
    if (n == 0) *B(o + 5) = (uint8_t)(*B(o + 5) + 1);
}

/* (object): while +96 is not 0, it grows by +104 and moves +16, stopping (0) at 0xC00000 (192) when it
   gets there or past; then drawn. */
SFA_FUNC(0889D37C, slide_to_192) {
    gaddr o = ARG(0);
    uint32_t v = *W(o + 96);
    if (v != 0) {
        v += *W(o + 104);
        uint32_t x = v + *W(o + 16);
        *W(o + 16) = x;
        *W(o + 96) = v;
        if ((int32_t)(v ^ (x - 0xC00000u)) >= 0) { *W(o + 96) = 0; *W(o + 16) = 0xC00000; }
    }
    f_088215C4(c);
}

/* (object, table): +96 the next of 128 places in the table: +11 from its bytes (+1024), +28 from its
   words, +18 / +22 from its half-words (+512, +768). */
SFA_FUNC(0887CAF4, next_of_128) {
    gaddr o = ARG(0), t = ARG(1);
    uint32_t n = (*W(o + 96) + 1) & 0x7F;
    *W(o + 96) = n;
    *B(o + 11) = *B(t + n + 1024);
    *W(o + 28) = *W(t + n * 4);
    *H(o + 18) = (uint16_t)S16(t + n * 2 + 512);
    *H(o + 22) = (uint16_t)S16(t + n * 2 + 768);
}

/* +82 counts down, the next part (+5) at 0; +18 is the table's +82-th half-word. */
static void count_82_y_from(Cpu *c, gaddr table) {
    gaddr o = ARG(0);
    int16_t n = (int16_t)(S16(o + 82) - 1);
    *H(o + 82) = (uint16_t)n;
    if (n == 0) *B(o + 5) = (uint8_t)(*B(o + 5) + 1);
    *H(o + 18) = (uint16_t)S16(table + (uint32_t)(int32_t)S16(o + 82) * 2);
}

SFA_FUNC(08880E2C, count_82_y_from_24AA4) { count_82_y_from(c, 0x08A24AA4u); }
SFA_FUNC(08881978, count_82_y_from_24BA8) { count_82_y_from(c, 0x08A24BA8u); }
SFA_FUNC(08881B24, count_82_y_from_24BE4) { count_82_y_from(c, 0x08A24BE4u); }

/* (object): the next step (+4) unless GAME +69 is not negative and GAME +42 is set; then drawn. */
SFA_FUNC(08881768, step_unless_42_then_draw) {
    gaddr o = ARG(0);
    if (S8(GAME + 69) < 0 || S8(GAME + 42) == 0) *B(o + 4) = (uint8_t)(*B(o + 4) + 1);
    f_088215C4(c);
}

/* (object): animated; when +77 is set the next part (+5) and +13 one less. */
SFA_FUNC(08961958, animate_then_part_on_77) {
    gaddr o = ARG(0);
    ARG(0) = o; f_088219B0(c);
    if (S8(o + 77) != 0) {
        *B(o + 5) = (uint8_t)(*B(o + 5) + 1);
        *B(o + 13) = (uint8_t)(*B(o + 13) - 1);
    }
}

/* (object): placed for the intro (kind 6 at 0xC0, 0x80), the next step (+4), +73 and +82 cleared. */
SFA_FUNC(08856EB4, intro_place_6) {
    gaddr o = ARG(0);
    ARG(1) = 6; ARG(2) = 0xC0; ARG(3) = 0x80;
    f_08855D80(c);
    *B(o + 4) = (uint8_t)(*B(o + 4) + 1);
    *B(o + 73) = 0;
    *H(o + 82) = 0;
}

/* (object): the animation for its type (+3) and direction (+96 not negative) from 0x08A15488 /
   0x08A15388. */
SFA_FUNC(0884FB5C, animation_by_type_and_direction) {
    gaddr o = ARG(0);
    uint32_t i = *B(o + 3) * 2u + ((int32_t)*W(o + 96) >= 0);
    int32_t n = S8(0x08A15488u + i);
    ARG(2) = 0x08A15388u;
    ARG(1) = *W(0x08A15388u + (uint32_t)n * 4);
    f_0882196C(c);
}

/* (object): step 1, +86 = 4, the animation for its type (+3) from 0x08A165A8; drawn if on screen. */
SFA_FUNC(08853EE4, start_animation_by_type) {
    gaddr o = ARG(0);
    *B(o + 4) = 1;
    *H(o + 86) = 4;
    ARG(2) = 4;
    ARG(1) = *W(0x08A165A8u + *B(o + 3) * 4u);
    ARG(0) = o; f_0882196C(c);
    ARG(0) = o; f_08821424(c);
}

/* (object): the next step (+4), +100 = 1.0; set up at (0, 400) (y from +22), animation 0x08A299FC's first. */
SFA_FUNC(08880D10, start_at_400) {
    gaddr o = ARG(0);
    ARG(3) = (uint32_t)(int32_t)S16(o + 22);
    *B(o + 4) = (uint8_t)(*B(o + 4) + 1);
    *W(o + 100) = 0x10000;
    ARG(0) = o; ARG(1) = 0; ARG(2) = 0x190;
    f_08881D9C(c);
    ARG(1) = *W(0x08A299FCu);
    ARG(0) = o; f_0882196C(c);
}

/* (object): set up at (0, -200, 0x80), the next step (+4), +96 = 16.0, animation 0x08A299FC's fifth. */
SFA_FUNC(088810AC, start_at_minus_200) {
    gaddr o = ARG(0);
    ARG(1) = 0; ARG(2) = (uint32_t)-200; ARG(3) = 0x80;
    f_08881D9C(c);
    *B(o + 4) = (uint8_t)(*B(o + 4) + 1);
    *W(o + 96) = 0x100000;
    ARG(1) = *W(0x08A299FCu + 16);
    ARG(0) = o; f_0882196C(c);
}

/* (object, owner): a list-3 object of kind 13, type 6, with +10 / +14 = 0x100 / 0x180, +26 = 0x90 and
   the owner at +124. */
SFA_FUNC(089CD490, make_13_6) {
    gaddr owner = ARG(0);
    ARG(0) = 0xD; ARG(1) = 6;
    f_08823338(c);
    gaddr o = c->r[2];
    if (o != 0) {
        *H(o + 6) = 0;
        *H(o + 10) = 0x100;
        *H(o + 14) = 0x180;
        *H(o + 26) = 0x90;
        *W(o + 124) = owner;
    }
}

/* (object): +28 = the 8-byte frame +78 / 8 of the list at +96; +74 - +77 its first four bytes; +152
   cleared. */
SFA_FUNC(0884E518, frame_by_78) {
    gaddr o = ARG(0);
    gaddr p = *W(o + 96) + (uint32_t)((S8(o + 78) >> 3) << 3);
    *W(o + 28) = p;
    *B(o + 74) = *B(p);
    *B(o + 75) = *B(p + 1);
    *B(o + 76) = *B(p + 2);
    *B(o + 77) = *B(p + 3);

    *W(o + 152) = 0;
}

/* (object, kind, x, y): +9 = kind, +24 = 7, +86 = 8, +11 - +15 and +38 cleared, at (x, y). */
SFA_FUNC(0889DB8C, place_kind) {
    gaddr o = ARG(0);
    int16_t x = (int16_t)ARG(2), y = (int16_t)ARG(3);
    *B(o + 9) = (uint8_t)ARG(1);
    *H(o + 24) = 7;
    *B(o + 13) = 0; *B(o + 12) = 0;
    *H(o + 38) = 0;
    *B(o + 15) = 0; *B(o + 14) = 0; *B(o + 11) = 0;
    *W(o + 16) = (uint32_t)(int32_t)x << 16;
    *W(o + 20) = (uint32_t)(int32_t)y << 16;
    *H(o + 86) = 8;
}

/* Calls a handler from a table with a1 holding it, as an object's step does; `back` is where the
   original's call returns to. */
static void call_handler(Cpu *c, gaddr handler, uint32_t back) {
    uint32_t ra = c->r[31];
    ARG(1) = handler;
    c->r[31] = back;
    rt_call_indirect(c, handler);
    c->r[31] = ra;
}

/* (dst, n): eight half-words from the n-th 20-byte record at 0x08A058A0. */
SFA_FUNC(088D0BA8, copy_record_8) {
    gaddr d = ARG(0), s = 0x08A058A0u + (ARG(1) & 0xFF) * 20;
    for (uint32_t k = 0; k < 16; k += 2) *H(d + k) = *H(s + k);
    ARG(1) = *H(s + 14); ARG(2) = *H(s + 12);
}

/* (object): the first time (+5 from 0) +88 = -(+100), then bouncing (bounce_by_88); animated and drawn. */
SFA_FUNC(089CD960, bounce_then_draw) {
    gaddr o = ARG(0);
    uint8_t part = *B(o + 5);
    if (part == 0) {
        *B(o + 5) = 1;
        *W(o + 88) = 0u - *W(o + 100);
        ARG(1) = o + 88; ARG(0) = *W(o + 88);
    } else {
        ARG(0) = o; f_089CEFC8(c);
    }
    ARG(0) = o; f_088219B0(c);
    ARG(0) = o; f_088215C4(c);
}

/* (object): +20 moved by +100; while it is not negative +22 rises by +77, +74 = 1 and it is animated;
   drawn. */
SFA_FUNC(0889D5DC, rise_by_77_then_draw) {
    gaddr o = ARG(0);
    int32_t y = (int32_t)(*W(o + 20) + *W(o + 100));
    *W(o + 20) = (uint32_t)y;
    ARG(1) = (uint32_t)y;
    if (!(y < 0)) {
        *H(o + 22) = (uint16_t)(S16(o + 22) - *B(o + 77));
        *B(o + 74) = 1;
        ARG(1) = 1;
        ARG(0) = o; f_088219B0(c);
    }
    ARG(0) = o; f_088215C4(c);
}

/* (object): step 1, +15 = 1, +12 cleared, +86 = 4, the animation for its type (+3) from 0x08A165A8;
   drawn if on screen. */
SFA_FUNC(08853E34, start_animation_by_type_15) {
    gaddr o = ARG(0);
    *B(o + 15) = 1;
    *B(o + 4) = 1;
    *B(o + 12) = 0;
    *H(o + 86) = 4;
    ARG(1) = *W(0x08A165A8u + *B(o + 3) * 4u);
    ARG(0) = o; f_0882196C(c);
    ARG(0) = o; f_08821424(c);
}

/* (object): +18 = 0x20, or 0x120 for type (+3) not 0; from intro stage 4 (BATTLE +44) the next part
   (+7) with +127 / +119 = 21; drawn. */
SFA_FUNC(088580C4, place_until_stage_4) {
    gaddr o = ARG(0);
    *H(o + 18) = *B(o + 3) != 0 ? 0x120 : 0x20;
    ARG(1) = (uint32_t)(S8(BATTLE + 44) < 4);
    if (ARG(1) == 0) {
        *B(o + 7) = (uint8_t)(*B(o + 7) + 1);
        *B(o + 127) = 0x15;
        *B(o + 119) = 0x15;
        ARG(2) = 0x15;
    }
    f_088215C4(c);
}

/* (object): the next step (+4); set up as kind 3 at (0xC0, 0x78), +148 cleared, +86 = 13, +164 = 1,
   animation 0x08A24A50. */
SFA_FUNC(08881708, start_kind_3) {
    gaddr o = ARG(0);
    *B(o + 4) = (uint8_t)(*B(o + 4) + 1);
    ARG(1) = 3; ARG(2) = 0xC0; ARG(3) = 0x78;
    f_08881D9C(c);
    *W(o + 148) = 0;
    *H(o + 86) = 0xD;
    *W(o + 164) = 1;
    ARG(0) = o; ARG(1) = 0x08A24A50u;
    f_0882196C(c);
}

/* (object): placed as kind 0 at (8, -224), the next step (+4), +148 = 1, animation 0x08A29870's sixth,
   +100 = 1.0. */
SFA_FUNC(0889D9C4, start_from_above) {
    gaddr o = ARG(0);
    ARG(1) = 0; ARG(2) = 8; ARG(3) = (uint32_t)-224;
    f_0889DB8C(c);
    *B(o + 4) = (uint8_t)(*B(o + 4) + 1);
    *W(o + 148) = 1;
    ARG(0) = o; ARG(1) = *W(0x08A29870u + 20);
    f_0882196C(c);
    *W(o + 100) = 0x10000;
}

/* (object): +82 a random byte masked and offset by its type's pair (+3) at 0x08A154A0. */
SFA_FUNC(0884FC04, random_82_by_type) {
    gaddr o = ARG(0);
    f_08821368(c);
    gaddr t = 0x08A154A0u + *B(o + 3) * 4u;
    int16_t v = (int16_t)((int16_t)(c->r[2] & 0xFF) & S16(t));
    ARG(0) = (uint32_t)(v + S16(t + 2));
    *H(o + 82) = (uint16_t)ARG(0);
}

/* (object): at intro stage 2 (BATTLE +44) the next part (+5), +82 = 11, and a list-3 object kind 5
   type 7 with this one as its owner (+124). */
SFA_FUNC(08856FA4, make_5_7_at_stage_2) {
    gaddr o = ARG(0);
    ARG(2) = (uint32_t)(int32_t)S8(BATTLE + 44); ARG(1) = 2;
    if (ARG(2) == 2) {
        *B(o + 5) = (uint8_t)(*B(o + 5) + 1);
        *H(o + 82) = 0xB;
        ARG(0) = 5; ARG(1) = 7;
        f_08823338(c);
        if (c->r[2] != 0) *W(c->r[2] + 124) = o;
    }
}

/* (object): the next step (+4); a list-3 object kind 1 (+90 = 1, +8 from this one's +20, +108 cleared,
   +26 = 0x40); this one freed. */
SFA_FUNC(088817B0, make_1_then_free) {
    gaddr o = ARG(0);
    *B(o + 4) = (uint8_t)(*B(o + 4) + 1);
    ARG(0) = 1; ARG(1) = 0;
    f_08823338(c);
    gaddr n = c->r[2];
    ARG(0) = n; ARG(1) = 1;
    if (n != 0) {
        *B(n + 90) = 1;
        *W(n + 8) = *W(o + 20);
        *W(n + 108) = 0;
        *H(n + 26) = 0x40;
        ARG(1) = *W(o + 20); ARG(2) = 0x40;
    }
    ARG(0) = o; f_088231C8(c);
}

/* Set up at (0, 400) (y from +22), the next step (+4), +96 = -16.0, +100 = `vy`, the animation 0x08A299FC
   + `anim`. */
static void start_thrown(Cpu *c, uint32_t vy, uint32_t anim) {
    gaddr o = ARG(0);
    ARG(3) = (uint32_t)(int32_t)S16(o + 22);
    ARG(1) = 0; ARG(2) = 0x190;
    f_08881D9C(c);
    *B(o + 4) = (uint8_t)(*B(o + 4) + 1);
    *W(o + 96) = 0xFFF00000u;
    *W(o + 100) = vy;
    ARG(0) = o; ARG(1) = *W(0x08A299FCu + anim);
    f_0882196C(c);
}

SFA_FUNC(08881848, start_thrown_14000) { start_thrown(c, 0x14000, 28); }

SFA_FUNC(088819F4, start_thrown_18000) { start_thrown(c, 0x18000, 32); }

/* (fighter): +696 cleared; its step by +7 from 0x08A53884 when +193 is set, else from 0x08A53878. */
SFA_FUNC(08905BC4, step_by_193) {
    gaddr f = ARG(0);
    *B(f + 696) = 0;
    if (S8(f + 193) != 0) run_step(c, *B(f + 7), 0x08A53884u, 5, 0x08905BF8u);
    else run_step(c, *B(f + 7), 0x08A53878u, 5, 0x08905C1Cu);
}

/* (object): the next step (+4) while BATTLE +42 is set; else the step 0x08961778 for type 0, or
   0x08961910. */
SFA_FUNC(08961714, step_by_type_0) {
    gaddr o = ARG(0);
    if (S8(BATTLE + 42) != 0) *B(o + 4) = (uint8_t)(*B(o + 4) + 1);
    else if (*B(o + 3) == 0) f_08961778(c);
    else f_08961910(c);
}

/* (object): its step by +5 from 0x08A154C0 unless BATTLE +37 or +52 holds it; then drawn if within 0x58
   of the screen. */
SFA_FUNC(0884FCF4, step_then_draw_58) {
    gaddr o = ARG(0);
    if ((S8(BATTLE + 37) | S8(BATTLE + 52)) == 0) {
        ARG(0) = o;
        call_handler(c, *W(0x08A154C0u + *B(o + 5) * 4u), 0x0884FD40u);
    }
    ARG(0) = o; ARG(1) = 0x58;
    f_088214E8(c);
}

/* (object): its step by +3 from 0x08A15478 unless BATTLE +37 or +52 holds it; then drawn if within its
   +128 of the screen. */
SFA_FUNC(0884F8AC, step_by_type_then_draw) {
    gaddr o = ARG(0);
    if ((S8(BATTLE + 37) | S8(BATTLE + 52)) == 0) {
        ARG(0) = o;
        call_handler(c, *W(0x08A15478u + *B(o + 3) * 4u), 0x0884F8F8u);
    }
    ARG(0) = o; ARG(1) = (uint32_t)(int32_t)S16(o + 128);
    f_088214E8(c);
}

/* (object): step 2 while BATTLE +36 hides the fight's objects; else, for types (+3) other than 11 and
   12, its handler from 0x08A24490. */
SFA_FUNC(0887E984, step_by_type_unless_hidden) {
    gaddr o = ARG(0);
    if (S8(BATTLE + 36) == 0) { ARG(1) = 2; *B(o + 4) = 2; }
    else {
        uint32_t t = *B(o + 3);
        ARG(1) = t; ARG(2) = 0xC;
        if (t != 11 && t != 12) {
            ARG(2) = 0x08A24490u;
            call_handler(c, *W(0x08A24490u + t * 4), 0x0887E9D0u);
        }
    }
}

/* (object, n): animation 0x30 + 2n + a random one of the sixteen bytes at 0x08A24A3C. */
SFA_FUNC(08880B1C, random_animation) {
    gaddr o = ARG(0);
    int32_t n = (int16_t)ARG(1);
    f_08821368(c);
    int16_t a = (int16_t)(S8(0x08A24A3Cu + (c->r[2] & 0xF)) + n * 2 + 0x30);
    ARG(0) = o; ARG(1) = (uint16_t)a;
    f_0887DF88(c);
}

/* (object): +5 = 5, +16 = 12; its six 16-byte parts from +32 on (+1 = 1, +2 / +4 from 0x08A257E8). */
SFA_FUNC(08886590, six_parts) {
    gaddr o = ARG(0);
    *B(o + 5) = 5;
    *B(o + 16) = 0xC;
    for (uint32_t i = 0; i < 6; i++) {
        gaddr p = o + 0x20 + i * 16, t = 0x08A257E8u + i * 4;
        *B(p + 1) = 1;
        *H(p + 2) = (uint16_t)S16(t);
        *H(p + 4) = (uint16_t)S16(t + 2);
    }
}

/* (object): +82 counts down, past 0 the next part (+5) and 40 more; moved with growing speeds, animated
   and drawn. */
SFA_FUNC(0896181C, count_82_then_move) {
    gaddr o = ARG(0);
    int16_t n = (int16_t)(S16(o + 82) - 1);
    *H(o + 82) = (uint16_t)n;
    if (n < 0) {
        *B(o + 5) = (uint8_t)(*B(o + 5) + 1);
        *H(o + 82) = 0x28;
    }
    ARG(0) = o; f_08961A6C(c);
    ARG(0) = o; f_088219B0(c);
    ARG(0) = o; f_088215C4(c);
}

/* (fighter): unless +77 is set, on one frame in four (GAME +32 with its side +337), up to two objects
   made beside it (make_beside_15) while they can be. */
SFA_FUNC(0892F82C, make_beside_every_4) {
    gaddr f = ARG(0);
    if (S8(f + 77) == 0 && ((*B(GAME + 32) + (S8(f + 337) & 1)) & 3) == 0) {
        int32_t n = 1;
        do {
            ARG(0) = f;
            f_08881F70(c);
            n--;
        } while (c->r[2] != 0 && n >= 0);
    }
}

/* (fighter): the first time (+6 from 0) its frame 3, after that the next frame, with the next step (+4)
   once +75 is negative; drawn if on screen. */
SFA_FUNC(089A5550, frames_then_draw) {
    gaddr f = ARG(0);
    if (*B(f + 6) == 0) {
        *B(f + 6) = 1;
        ARG(0) = f; ARG(1) = 3;
        f_0887684C(c);
    } else {
        if (S8(f + 75) < 0) *B(f + 4) = (uint8_t)(*B(f + 4) + 1);
        ARG(0) = f; f_088768F0(c);
    }
    ARG(0) = f; f_08821424(c);
}

/* ---- more object steps ---- */

#include "../select/slot_tables.h"
#define POOL_7         0x09513F70u   /* 16 objects of 0xC0 */
void f_088219B0(Cpu *c);   /* object_animate */
void f_08821424(Cpu *c);   /* object_draw_if_on_screen */
void f_088214E8(Cpu *c);   /* object_draw_if_on_screen_margin */
void f_088215C4(Cpu *c);   /* object_draw */
void f_08821368(Cpu *c);   /* game_random */
void f_0896181C(Cpu *c);   /* count_82_then_move */
void f_08823338(Cpu *c);   /* object_make_list_3 */
void f_0882196C(Cpu *c);   /* object_set_animation */
void f_0884E518(Cpu *c);   /* frame_by_78 */
void f_0884E570(Cpu *c);   /* random_82 */
void f_08857678(Cpu *c);   /* fighter_by_layout_3 */
void f_088888B4(Cpu *c);   /* step_088888B4 */
void f_0889DB8C(Cpu *c);   /* place_kind */
void f_08961A6C(Cpu *c);   /* move_accelerating */

/* (object): the next step (+4) unless GAME +69 is not negative and GAME +42 is set; then its part
   (+5) from `table` and drawn. */
static void part_while_42(Cpu *c, gaddr table, uint32_t back) {
    gaddr o = ARG(0);
    if (S8(GAME + 69) < 0 || S8(GAME + 42) == 0) *B(o + 4) = (uint8_t)(*B(o + 4) + 1);
    else {
        ARG(0) = o;
        call_handler(c, *W(table + *B(o + 5) * 4u), back);
        ARG(0) = o; f_088215C4(c);
    }
}

SFA_FUNC(08880D68, part_while_42_24A98) { part_while_42(c, 0x08A24A98u, 0x08880DC4u); }

SFA_FUNC(088818AC, part_while_42_24B9C) { part_while_42(c, 0x08A24B9Cu, 0x08881908u); }

SFA_FUNC(08881A58, part_while_42_24BD8) { part_while_42(c, 0x08A24BD8u, 0x08881AB4u); }

/* (object): the next step (+4) while BATTLE +42 is set or once +75 is negative; else animated and drawn
   if on screen. */
SFA_FUNC(08908EDC, animate_until_75) {
    gaddr o = ARG(0);
    if (S8(BATTLE + 42) != 0 || S8(o + 75) < 0) *B(o + 4) = (uint8_t)(*B(o + 4) + 1);
    else {
        ARG(0) = o; f_088219B0(c);
        ARG(0) = o; f_08821424(c);
    }
}

/* (object): when the owner's (+88) +77 is set, the next part (+5): +82 = 19, thrown (2.0 forward,
   6.0 up, falling by 0.25); then counting down and moving (count_82_then_move). */
SFA_FUNC(089617AC, thrown_when_owner_77) {
    gaddr o = ARG(0);
    if (S8(*W(o + 88) + 77) != 0) {
        *B(o + 5) = (uint8_t)(*B(o + 5) + 1);
        *H(o + 82) = 0x13;
        *W(o + 96) = 0x20000;
        *W(o + 104) = 0;
        *W(o + 100) = 0x60000;
        *W(o + 108) = 0xFFFFC000u;
        ARG(2) = 0xFFFFC000u;
        if (*B(o + 11) != 0) *W(o + 96) = 0u - *W(o + 96);
        ARG(1) = *W(o + 96);
        f_0896181C(c);
    }
}

/* (object): +82 counts down; past 0 +78 steps round 32 places, +82 = 1 and +20 moves by the place's
   word at 0x08A85F14; animated. */
SFA_FUNC(089619E0, bob_by_78) {
    gaddr o = ARG(0);
    int16_t n = (int16_t)(S16(o + 82) - 1);
    *H(o + 82) = (uint16_t)n;
    if (n < 0) {
        *B(o + 78) = (uint8_t)((S8(o + 78) + 1) & 0x1F);
        *H(o + 82) = 1;
        ARG(3) = 0x08A85F14u;
        ARG(1) = *W(o + 20) + *W(0x08A85F14u + (uint32_t)S8(o + 78) * 4);
        *W(o + 20) = ARG(1);
    }
    f_088219B0(c);
}

/* (object): +82 counts down from where it is; at 0 the next part (+5), +82 = 11, at (0x70, 0xB1), and a
   list-3 object kind 5 type 7 with this one as its owner (+124). */
SFA_FUNC(08857114, make_5_7_after_82) {
    gaddr o = ARG(0);
    int16_t n = S16(o + 82);
    *H(o + 82) = (uint16_t)(n - 1);
    if (n == 0) {
        *B(o + 5) = (uint8_t)(*B(o + 5) + 1);
        *H(o + 82) = 0xB;
        *H(o + 18) = 0x70;
        *H(o + 22) = 0xB1;
        ARG(0) = 5; ARG(1) = 7;
        f_08823338(c);
        if (c->r[2] != 0) *W(c->r[2] + 124) = o;
    }
}

/* (object): at intro stage 6 (BATTLE +44) the next part (+5), +96 = -16.0, +82 = 3 and a list-3 object
   kind 5 type 9 with this one as its owner (+124); else drawn. */
SFA_FUNC(08857188, make_5_9_at_stage_6) {
    gaddr o = ARG(0);
    ARG(2) = (uint32_t)(int32_t)S8(BATTLE + 44); ARG(1) = 6;
    if (ARG(2) == 6) {
        *B(o + 5) = (uint8_t)(*B(o + 5) + 1);
        *W(o + 96) = 0xFFF00000u;
        *H(o + 82) = 3;
        ARG(0) = 5; ARG(1) = 9;
        f_08823338(c);
        ARG(0) = c->r[2];
        if (c->r[2] != 0) *W(c->r[2] + 124) = o;
    } else {
        ARG(0) = o; f_088215C4(c);
    }
}

/* (object, record): the next step (+4) once the record's +2 reaches +118: +11, +14, +38 cleared and
   the animation for +116 from the record's list (+280). */
SFA_FUNC(089CF3D8, next_animation_at_118) {
    gaddr o = ARG(0), r = ARG(1);
    int32_t limit = *B(o + 118);
    ARG(3) = r; ARG(1) = o; ARG(0) = r;
    ARG(2) = S16(r + 2) < limit;
    if (ARG(2) == 0) {
        *B(o + 4) = (uint8_t)(*B(o + 4) + 1);
        *B(o + 14) = 0;
        *H(o + 38) = 0;
        *B(o + 11) = 0;
        ARG(3) = 0;
        ARG(1) = *W(*W(r + 280) + *B(o + 116) * 4u);
        ARG(2) = ARG(1);
        ARG(0) = o;
        f_0882196C(c);
    }
}

/* (object): step 1, +15 = 1, +12 cleared, +78 = 8, the animation for its type (+3) from 0x08A150C8 with
   its list (+28) at +96; the frame for +78, +82 random, drawn if within 1 of the screen. */
SFA_FUNC(0884E3A4, start_with_frames) {
    gaddr o = ARG(0);
    *B(o + 15) = 1;
    *B(o + 4) = 1;
    *B(o + 12) = 0;
    *B(o + 78) = 8;
    ARG(0) = o; ARG(1) = *W(0x08A150C8u + *B(o + 3) * 4u);
    f_0882196C(c);
    *W(o + 96) = *W(o + 28);
    ARG(0) = o; ARG(1) = *W(o + 28);
    f_0884E518(c);
    ARG(0) = o; f_0884E570(c);
    ARG(0) = o; ARG(1) = 1;
    f_088214E8(c);
}

/* (owner, object): the object set from the owner: +121 / +122, +346 from +194, +80, +11 - +14, +38,
   +16 / +20; +347 / +255 / +112 cleared, +88 = the owner; the owner's +228 = the object and its count
   +536 one more. */
SFA_FUNC(088F84BC, object_from_owner) {
    gaddr s = ARG(0), d = ARG(1);
    *B(d + 122) = *B(s + 122);
    *B(d + 121) = *B(s + 121);
    *B(d + 346) = *B(s + 194);
    *B(d + 347) = 0;
    *B(d + 80) = *B(s + 80);
    *B(d + 255) = 0;
    *B(d + 14) = *B(s + 14);
    *B(d + 11) = *B(s + 11);
    *B(d + 12) = *B(s + 12);
    *B(d + 13) = *B(s + 13);
    *H(d + 38) = *H(s + 38);
    *W(d + 16) = *W(s + 16);
    *H(d + 112) = 0;
    *W(d + 20) = *W(s + 20);
    *W(d + 88) = s;
    *W(s + 228) = d;
    ARG(2) = *B(s + 536);
    ARG(1) = ARG(2) + 1;
    *B(s + 536) = (uint8_t)ARG(1);
}

/* (object): +18 from the owner (+88), step 1, +86 = 4; the animation for its type (+3) from 0x08A165A8,
   the second of the pair once the owner's +22 is from 65 down; drawn if on screen. */
SFA_FUNC(08853F3C, start_by_owner_height) {
    gaddr o = ARG(0), owner = *W(o + 88);
    *H(o + 18) = (uint16_t)S16(owner + 18);
    *B(o + 4) = 1;
    *H(o + 86) = 4;
    gaddr t = 0x08A165A8u + *B(o + 3) * 4u;
    ARG(2) = S16(owner + 22) < 65; ARG(3) = 1;
    ARG(1) = ARG(2) ? *W(t) : *W(t + 4);
    ARG(0) = o; f_0882196C(c);
    ARG(0) = o; f_08821424(c);
}

/* (object): +82 counts down; at 0, unless +73 is set, the next part (+5): +148 = 11, +156 = 0x08A16962,
   animation 0x08A16A90's eighteenth, drawn. */
SFA_FUNC(08857008, next_part_after_82) {
    gaddr o = ARG(0);
    int16_t n = (int16_t)(S16(o + 82) - 1);
    *H(o + 82) = (uint16_t)n;
    ARG(0) = (uint32_t)(int32_t)n;
    if (n == 0) {
        ARG(0) = (uint32_t)(int32_t)S8(o + 73);
        if (ARG(0) == 0) {
            *B(o + 5) = (uint8_t)(*B(o + 5) + 1);
            *W(o + 148) = 0xB;
            *W(o + 156) = 0x08A16962u;
            ARG(0) = o; ARG(1) = *W(0x08A16A90u + 68);
            f_0882196C(c);
            ARG(0) = o; f_088215C4(c);
        }
    }
}

/* (object): before intro stage 4 (BATTLE +44) drawn; from it the next part (+5), and when layout 3's
   fighter (fighter_by_layout_3) is not the CPU, part 3, +82 = 18 and a list-3 object kind 5 type 8
   with this one as its owner (+124); drawn when it is. */
SFA_FUNC(0885708C, make_5_8_at_stage_4) {
    gaddr o = ARG(0);
    int draw = 1;
    if (!(S8(BATTLE + 44) < 4)) {
        *B(o + 5) = (uint8_t)(*B(o + 5) + 1);
        ARG(0) = o;
        f_08857678(c);
        ARG(0) = 3;
        if (!(S8(c->r[2] + 373) > 0)) {
            draw = 0;
            *B(o + 5) = 3;
            *H(o + 82) = 0x12;
            ARG(0) = 5; ARG(1) = 8;
            f_08823338(c);
            ARG(0) = c->r[2];
            if (c->r[2] != 0) *W(c->r[2] + 124) = o;
        }
    }
    if (draw) { ARG(0) = o; f_088215C4(c); }
}

/* (object): placed at the owner's (+88) point for its type (+3) and the owner's frame kind (+296 -> +9),
   from the routine table's +40 list (4 further on with GAME +59 bit 0), mirrored with the owner's
   facing (+11); its own +11 the other way. */
SFA_FUNC(08880A30, place_at_owner_point) {
    gaddr o = ARG(0), owner = *W(o + 88);
    uint32_t i = ((*B(*W(owner + 296) + 9) & 0x1Fu) << 3) + *B(o + 3);
    if (S8(GAME + 59) & 1) i += 4;
    gaddr p = *W(*W(owner + 416) + 40) + i * 2;
    int32_t dx = S16(p);
    uint8_t face = *B(owner + 11);
    *B(o + 11) = face;
    if (face != 0) dx = -dx;
    *H(o + 18) = (uint16_t)(S16(owner + 18) + dx);
    ARG(1) = (uint32_t)(S16(owner + 22) + S16(p + 2));
    *H(o + 22) = (uint16_t)ARG(1);
    c->r[9] = *B(o + 11);
    ARG(3) = c->r[9] ^ 1;
    *B(o + 11) = (uint8_t)ARG(3);
}

/* (object): placed as kind 0 at (0x174, 0), the next step (+4), +148 = 1, one of the first two of
   0x08A29870 at random, +22 down by +77, +100 = -1.5. */
SFA_FUNC(0889D694, start_falling_random) {
    gaddr o = ARG(0);
    ARG(1) = 0; ARG(2) = 0x174; ARG(3) = 0;
    f_0889DB8C(c);
    *B(o + 4) = (uint8_t)(*B(o + 4) + 1);
    *W(o + 148) = 1;
    f_08821368(c);
    ARG(0) = o; ARG(1) = *W(0x08A29870u + (c->r[2] & 1) * 4);
    f_0882196C(c);
    *H(o + 22) = (uint16_t)(S16(o + 22) + *B(o + 77));
    *W(o + 100) = 0xFFFE8000u;
}

/* (object): a box's settings: +2 cleared, +55 = 7, +56 = 7, +136 = 0xA0, +6 = 0x70, +14 = 0xA0, +26 = 12,
   +12 / +24 cleared, the colour bytes +36 - +39 = 0, +42 - +45 and +48 - +51 = 0xA0; then its step. */
SFA_FUNC(088885D4, box_setup_a0) {
    gaddr o = ARG(0);
    *B(o + 55) = 7; *B(o + 56) = 7;
    *B(o + 2) = 0;
    *B(o + 136) = 0xA0;
    *H(o + 6) = 0x70;
    *H(o + 24) = 0; *H(o + 12) = 0;
    *H(o + 14) = 0xA0;
    *H(o + 26) = 0xC;
    for (uint32_t k = 36; k <= 39; k++) *B(o + k) = 0;
    for (uint32_t k = 42; k <= 45; k++) *B(o + k) = 0xA0;
    for (uint32_t k = 48; k <= 51; k++) *B(o + k) = 0xA0;
    ARG(1) = 0xA0; ARG(2) = 0xA0; ARG(3) = 0xC;
    f_088888B4(c);
}

/* (object): the same with +56 = 5, +10 = 0xA0, +14 / +26 cleared, colours 0x80 / 0x20 / 0x80. */
SFA_FUNC(08888548, box_setup_80) {
    gaddr o = ARG(0);
    *B(o + 55) = 7; *B(o + 56) = 5;
    *B(o + 2) = 0;
    *B(o + 136) = 0xA0;
    *H(o + 6) = 0x70;
    *H(o + 10) = 0xA0;
    *H(o + 14) = 0; *H(o + 12) = 0; *H(o + 26) = 0; *H(o + 24) = 0;
    for (uint32_t k = 36; k <= 39; k++) *B(o + k) = 0x80;
    for (uint32_t k = 42; k <= 45; k++) *B(o + k) = 0x20;
    for (uint32_t k = 48; k <= 51; k++) *B(o + k) = 0x80;
    ARG(1) = 0x80; ARG(2) = 0x20;
    f_088888B4(c);
}

/* (object): another box's settings: +93 / +89 / +137 / +56 = 1, +3 / +88 cleared, +55 = 7, +10 = 9,
   +14 = 0x280, +26 = 0x20, +6 / +12 / +24 cleared, +136 = 0xC0, colours 0x76 / 0x76 / 0xBC. */
SFA_FUNC(08888828, box_setup_76) {
    gaddr o = ARG(0);
    *B(o + 93) = 1; *B(o + 3) = 0; *B(o + 89) = 1; *B(o + 137) = 1; *B(o + 88) = 0;
    *B(o + 55) = 7;
    *H(o + 6) = 0; *H(o + 10) = 9; *H(o + 24) = 0; *H(o + 12) = 0;
    *H(o + 14) = 0x280; *H(o + 26) = 0x20;
    *B(o + 56) = 1;
    *B(o + 136) = 0xC0;
    for (uint32_t k = 36; k <= 39; k++) *B(o + k) = 0x76;
    for (uint32_t k = 42; k <= 45; k++) *B(o + k) = 0x76;
    for (uint32_t k = 48; k <= 51; k++) *B(o + k) = 0xBC;
    ARG(1) = 0x76; ARG(2) = 0xBC; ARG(3) = 0x20;
}

/* (): each object of pool 7 in use run by its kind's (+2) handler from 0x08A3CB30; GAME +66 counts
   the sixteen down as it goes. */
SFA_FUNC(088D08E8, pool_7_run) {
    uint32_t s[3] = { c->r[16], c->r[17], c->r[18] };
    *B(GAME + 66) = 0x10;
    gaddr o = POOL_7;
    for (;;) {
        if (*B(o) != 0) {
            uint32_t ra = c->r[31];
            gaddr h = *W(0x08A3CB30u + *B(o + 2) * 4u);
            ARG(0) = o; ARG(1) = h; c->r[31] = 0x088D0940u;
            rt_call_indirect(c, h);
            c->r[31] = ra;
        }
        int8_t n = (int8_t)(S8(GAME + 66) - 1);
        *B(GAME + 66) = (uint8_t)n;
        ARG(0) = (uint32_t)(int32_t)n;
        o += 0xC0;
        if (n == 0) break;
    }
}

/* (object): +82 counts down, past 0 the next step (+4); before it moved with growing speeds and
   animated, drawn on alternate frames by its owner's side (GAME +59 + owner +337). */
SFA_FUNC(08961884, move_then_flicker) {
    gaddr o = ARG(0), owner = *W(o + 88);
    int16_t n = (int16_t)(S16(o + 82) - 1);
    *H(o + 82) = (uint16_t)n;
    if (n < 0) *B(o + 4) = (uint8_t)(*B(o + 4) + 1);
    else {
        ARG(0) = o; f_08961A6C(c);
        ARG(0) = o; f_088219B0(c);
        ARG(0) = (uint32_t)(S8(GAME + 59) + S8(owner + 337)) & 1;
        if (ARG(0) == 0) { ARG(0) = o; f_088215C4(c); }
    }
}

/* (object, k): +16 / +20 at the camera's (0x092E88A0) scroll times k / 16 (x with 0x092E5F78 +112) plus
   its two offsets each (+112 / +120, +116 / +124). */
SFA_FUNC(0884FACC, place_by_camera) {
    gaddr o = ARG(0), cam = 0x092E88A0u;
    int32_t k = (int32_t)ARG(1);
    int32_t dx = (int32_t)(*W(cam + 8) - *W(cam + 32) + *W(0x092E5F78u + 112));
    int32_t m = (int32_t)((int64_t)k * dx);
    int32_t v = (m + (int32_t)((uint32_t)(m >> 4) >> 28)) >> 4;
    *W(o + 16) = (uint32_t)v + *W(o + 112) + *W(o + 120);
    int32_t dy = (int32_t)(*W(cam + 12) - *W(cam + 36));
    int64_t m2 = (int64_t)k * dy;
    c->lo = (uint32_t)m2; c->hi = (uint32_t)(m2 >> 32);
    int32_t lo = (int32_t)c->lo;
    int32_t w = (lo + (int32_t)((uint32_t)(lo >> 4) >> 28)) >> 4;
    ARG(1) = (uint32_t)w + *W(o + 116);
    ARG(2) = *W(o + 124);
    *W(o + 20) = ARG(1) + ARG(2);
    c->r[10] = (uint32_t)v; c->r[11] = (uint32_t)(m >> 4) >> 28;
}

/* (object): the next step (+4) unless GAME +69 is not negative and GAME +42 is set; then, while +96 is
   not 0, +16 moves by twice it, stopping (+96 = 0) at 0xB80000 (184); animated and drawn. */
SFA_FUNC(08881104, slide_to_184) {
    gaddr o = ARG(0);
    if (S8(GAME + 69) < 0 || S8(GAME + 42) == 0) *B(o + 4) = (uint8_t)(*B(o + 4) + 1);
    else {
        uint32_t v = *W(o + 96);
        if (v != 0) {
            int32_t x = (int32_t)(*W(o + 16) + v + v);
            *W(o + 16) = (uint32_t)x;
            ARG(0) = 0xB80000;
            if (!(x < 0xB80000)) { *W(o + 16) = 0xB80000; *W(o + 96) = 0; }
        }
        ARG(0) = o; f_088219B0(c);
        ARG(0) = o; f_088215C4(c);
    }
}

/* (object): +128 one more; a box's settings: +6 = 0xA0, +10 = 0x89, +14 = 0x40, +26 = 0x10, +12 / +24
   cleared, colours +36 - +45 = 0 and +48 - +51 = 0xC0, +1 / +3 / +56 cleared, +55 = 7, +136 = 0x80, +93 = 1. */
SFA_FUNC(0888A954, box_setup_c0) {
    gaddr o = ARG(0);
    *B(o + 128) = (uint8_t)(*B(o + 128) + 1);
    *H(o + 6) = 0xA0; *H(o + 10) = 0x89; *H(o + 14) = 0x40; *H(o + 26) = 0x10;
    for (uint32_t k = 36; k <= 39; k++) *B(o + k) = 0;
    for (uint32_t k = 42; k <= 45; k++) *B(o + k) = 0;
    for (uint32_t k = 48; k <= 51; k++) *B(o + k) = 0xC0;
    *H(o + 24) = 0; *H(o + 12) = 0;
    *B(o + 56) = 0; *B(o + 3) = 0; *B(o + 1) = 0;
    *B(o + 55) = 7; *B(o + 136) = 0x80; *B(o + 93) = 1;
    ARG(1) = 1; ARG(2) = 0x80;
}

/* ---- objects placed by the camera and bouncing at its edges ---- */

void f_0884FACC(Cpu *c);   /* place_by_camera */
void f_0884FC04(Cpu *c);   /* random_82_by_type */
void f_0884FB5C(Cpu *c);   /* animation_by_type_and_direction */
void f_0884FCF4(Cpu *c);   /* step_then_draw_58 */
void f_0882196C(Cpu *c);   /* object_set_animation */

/* (object): +82 counts down; at 0 +124's 0x10000 bit flips and +82 is random again; placed by the camera
   at 14 / 16. */
SFA_FUNC(0884F918, flip_then_place) {
    gaddr o = ARG(0);
    int16_t n = S16(o + 82);
    if (n != 0) *H(o + 82) = (uint16_t)(n - 1);
    else {
        *W(o + 124) ^= 0x10000;
        ARG(0) = o; f_0884FC04(c);
    }
    ARG(0) = o; ARG(1) = 0xE;
    f_0884FACC(c);
}

/* (object): +130 counts down; at 0 +120 moves by +96, which turns round (with its animation and +82
   again) once +122 reaches 481; placed by the camera at 14 / 16. */
SFA_FUNC(0884F97C, bounce_then_place) {
    gaddr o = ARG(0);
    ARG(1) = o + 0x60;
    int16_t n = S16(o + 130);
    if (n != 0) *H(o + 130) = (uint16_t)(n - 1);
    else {
        uint32_t x = *W(o + 120) + *W(o + 96);
        *W(o + 120) = x;
        ARG(2) = x & 0xFFFF0000u; ARG(3) = 0xFFFF0000u;
        if (!((int32_t)((x >> 16) & 0xFFFF) < 481)) {
            *W(o + 96) = 0u - *W(o + 96);
            ARG(0) = o; ARG(1) = *W(o + 96);
            f_0884FB5C(c);
            ARG(0) = o; f_0884FC04(c);
        }
    }
    ARG(0) = o; ARG(1) = 0xE;
    f_0884FACC(c);
}

/* (object): step 1, +15 = 1, its type (+3) from its facing (+11, then cleared), +12 cleared, animation
   0x08A15388's twelfth; then its step and drawing (step_then_draw_58). */
SFA_FUNC(0884FC9C, start_type_from_facing) {
    gaddr o = ARG(0);
    *B(o + 15) = 1;
    *B(o + 4) = 1;
    *B(o + 3) = *B(o + 11);
    *B(o + 12) = 0;
    *B(o + 11) = 0;
    ARG(0) = o; ARG(1) = *W(0x08A15388u + 44);
    f_0882196C(c);
    ARG(0) = o; f_0884FCF4(c);
}

/* (object): at intro stage 5 (BATTLE +44), unless +73 is set, part 5 at (0x70, 0xB1), +73 = -1, +148 =
   11, +156 = 0x08A16962, animation 0x08A16A90's eighteenth; then its part (+5) from 0x08A16F7C. */
SFA_FUNC(08856F00, part_5_at_stage_5) {
    gaddr o = ARG(0);
    ARG(2) = (uint32_t)(int32_t)S8(BATTLE + 44); ARG(1) = 5;
    if (ARG(2) == 5) {
        ARG(0) = 5;
        if (S8(o + 73) == 0) {
            *B(o + 5) = 5;
            *B(o + 73) = 0xFF;
            *H(o + 18) = 0x70;
            *H(o + 22) = 0xB1;
            *W(o + 148) = 0xB;
            *W(o + 156) = 0x08A16962u;
            ARG(0) = o; ARG(1) = *W(0x08A16A90u + 68);
            f_0882196C(c);
        }
    }
    gaddr h = *W(0x08A16F7Cu + *B(o + 5) * 4u);
    uint32_t ra = c->r[31];
    ARG(0) = o; ARG(1) = h; c->r[31] = 0x08856F94u;
    rt_call_indirect(c, h);
    c->r[31] = ra;
}

/* ---- a piece by its owner, cued once the owner lands ---- */

void f_08880A30(Cpu *c);   /* (object): placed at its owner's point */

/* (object): ended while BATTLE +42. Else by +5: 0 starts (a random animation, placed at its owner);
   1 placed and animated, with the cue 0x33 once its owner is on the ground (then 2); 2 animated to the
   end, then ended. Drawn. */
SFA_FUNC(08880938, object_880938) {
    gaddr o = ARG(0);
    if (S8(BATTLE + 42) != 0) { *B(o + 4) = 2; return; }
    uint32_t part = *B(o + 5);
    if (part == 0) {
        *B(o + 5) = 1;
        ARG(0) = o; ARG(1) = 0; f_08880B1C(c);
        ARG(0) = o; f_08880A30(c);
    } else if (part == 1) {
        if (S8(*W(o + 88) + 73) == 0) {
            *B(o + 5) = 2;
            ARG(0) = o; ARG(1) = 0x33; f_0887DF88(c);
        }
        ARG(0) = o; f_08880A30(c);
        ARG(0) = o; f_088219B0(c);
    } else if (S8(o + 75) < 0) *B(o + 4) = 2;
    else { ARG(0) = o; f_088219B0(c); }
    ARG(0) = o; f_088215C4(c);
}

/* ---- a copy of its owner ---- */

void f_089CCEC0(Cpu *c);   /* (object, colour) */
void f_08822EAC(Cpu *c);   /* (kind, type): an object from the pool of 32 */

/* (owner): an object copying the owner's place, facing, layers and look, its colour three on (four for
   character 0x29, then 0x089CCEC0). */
SFA_FUNC(08882634, make_copy_object) {
    gaddr o = ARG(0);
    ARG(0) = 0x40; ARG(1) = 0; f_08822EAC(c);
    gaddr n = c->r[2];
    if (n == 0) return;
    *W(n + 16) = *W(o + 16); *W(n + 20) = *W(o + 20);
    *B(n + 11) = *B(o + 11);
    *H(n + 24) = *H(o + 24); *H(n + 86) = *H(o + 86);
    *W(n + 164) = *W(o + 164);
    *B(n + 12) = *B(o + 12);
    *H(n + 38) = *H(o + 38);
    *W(n + 88) = o;
    *B(n + 14) = *B(o + 14);
    *B(n + 171) = *B(o + 171);
    uint32_t colour = *B(o + 13);
    if (S8(o + 338) == 0x29) {
        *B(n + 13) = (uint8_t)(colour + 4);
        ARG(0) = n; ARG(1) = colour + 4; f_089CCEC0(c);
    } else *B(n + 13) = (uint8_t)(colour + 3);
}

/* ---- an owner's mark, pairs and a few more pieces ---- */

#define OWNER_RECORDS  0x09524AF0u   /* 0x354 by +78: +58 the mark is shown */
#define MARKS_OFF      0x09525881u   /* s8 */
#define CUE_BY_82      0x08A24A00u   /* s8 by +82 */
#define POOL_7E        0x09512770u   /* 32 objects of 0xC0 */
#define FRAME_RECORDS_13 0x092E2B88u /* 32 records of 0x94: +90 live, +91 kind */

void f_08823220(Cpu *c);   /* (object): hidden */
void f_08880A04(Cpu *c);   /* (object): whether its owner is free */
void f_08880AB8(Cpu *c);   /* (object): placed by its frame */
void f_088415B8(Cpu *c);   /* (object): its step by +4 */
void f_08842690(Cpu *c);   /* (record): its step by +128 */
void f_08921850(Cpu *c);   /* (object): whether it lands */
void f_08921940(Cpu *c);   /* (object): landed */
void f_089218B8(Cpu *c);   /* (object, n): turned to another */
void f_08861848(Cpu *c);   /* (object): ticked */

/* (object): a mark beside its owner, shown on screen 2 with GAME +4 set and the owner's record's +58,
   0x2D right of the owner and 15 below; never while marks are off. With GAME +4 clear it is hidden. */
SFA_FUNC(08847E80, owner_mark) {
    gaddr o = ARG(0);
    gaddr own = *W(o + 88), rec = OWNER_RECORDS + (uint32_t)(S8(o + 78) * 0x354);
    *B(o + 1) = 0;
    if (*H(GAME + 6) == 2 && *H(GAME + 4) != 0 && S8(rec + 58) != 0) {
        *B(o + 1) = 1;
        *H(o + 18) = (uint16_t)(S16(own + 18) + 0x2D);
        *H(o + 22) = (uint16_t)(S16(own + 22) - 15);
    }
    if (S8(MARKS_OFF) != 0) *B(o + 1) = 0;
    if (*H(GAME + 4) == 0) f_08823220(c);
}

/* (object): ended once its owner is free. Before that, the first time the cue by +82 plus a quarter
   of +3, afterwards animated; then placed by its frame and drawn. */
SFA_FUNC(08880898, object_880898) {
    gaddr o = ARG(0);
    f_08880A04(c);
    if (c->r[2] != 0) { *B(o + 4) = 2; return; }
    if (*B(o + 5) == 0) {
        *B(o + 5) = 1;
        ARG(0) = o; ARG(1) = (uint32_t)(S8(CUE_BY_82 + (uint32_t)(int32_t)S16(o + 82)) + (*B(o + 3) >> 2)) & 0xFFFF; f_0887DF88(c);
    } else { ARG(0) = o; f_088219B0(c); }
    ARG(0) = o; f_08880AB8(c);
    ARG(0) = o; f_088215C4(c);
}

/* (): every live object of kind 0x7E stepped, then every live frame record of kind 0x13. */
SFA_FUNC(088CC690, clear_kinds_7e_13) {
    for (uint32_t i = 0; i < 32; i++) {
        gaddr at = POOL_7E + i * 0xC0;
        if (*B(at) != 0 && *B(at + 2) == 0x7E) { ARG(0) = at; f_088415B8(c); }
    }
    for (uint32_t i = 0; i < 32; i++) {
        gaddr at = FRAME_RECORDS_13 + i * 0x94;
        if (*B(at + 90) != 0 && *B(at + 91) == 0x13) { ARG(0) = at; f_08842690(c); }
    }
}

/* (owner): a pair of objects (8 / 1) at its height, 0x20 to either side, the second facing the other
   way; both take its +14 and it as their owner. */
SFA_FUNC(088F1E74, make_pair_f1e74) {
    gaddr o = ARG(0);
    for (uint32_t i = 0; i < 2; i++) {
        ARG(0) = 8; ARG(1) = 1; f_08822EAC(c);
        gaddr n = c->r[2];
        if (n == 0) break;
        *B(n + 12) = 0; *B(n + 13) = 0;
        *B(n + 11) = (uint8_t)i;
        *B(n + 14) = *B(o + 14);
        *H(n + 18) = (uint16_t)(S16(o + 18) + (i ? -0x20 : 0x20));
        *W(n + 88) = o;
        *H(n + 22) = *H(o + 22);
    }
}

/* (object): landed once it lands. Else on its way down, one time in sixteen it turns to one of three
   others (a fourth draw does nothing); otherwise ticked. */
SFA_FUNC(089216B4, object_9216b4) {
    gaddr o = ARG(0);
    f_08921850(c);
    if (c->r[2] != 0) { ARG(0) = o; f_08921940(c); return; }
    if ((int32_t)*W(o + 100) < 0) {
        ARG(0) = *W(o + 100); f_08821368(c);
        if ((c->r[2] & 0xF) == 0) {
            ARG(0) = 0; f_08821368(c);
            uint32_t v = c->r[2] & 3;
            if (v != 3) { ARG(0) = o; ARG(1) = v; f_089218B8(c); return; }
        }
    }
    ARG(0) = o; f_08861848(c);
}

/* (owner, vx, vy, time): an object of kind 0x1C / 4 for the owner, with its side and +164, the speeds
   (vx's bits turned over when the owner faces right) and the time. */
SFA_FUNC(0897B4FC, make_object_1c_4) {
    gaddr o = ARG(0);
    uint32_t vx = ARG(1), vy = ARG(2), time = ARG(3);
    ARG(0) = 0x1C; ARG(1) = 4; f_08822EAC(c);
    gaddr n = c->r[2];
    if (n == 0) return;
    *B(n) = 1; *B(n + 1) = 0; *B(n + 2) = 0x1C; *B(n + 3) = 4;
    *W(n + 88) = o;
    *H(n + 86) = (uint16_t)S8(o + 337);
    *W(n + 164) = *W(o + 164);
    if (*B(o + 11) != 0) vx = ~vx;
    *W(n + 96) = vx; *W(n + 100) = vy;
    *H(n + 82) = (uint16_t)time;
}

/* ---- pieces shown by their records, a state step that hides, a slot cleared ---- */

void f_08821368(Cpu *c);
void f_0882324C(Cpu *c);

/* A step handler called as the PSP code calls it: (subject, the handler) in a0 / a1, s0 the subject (the
   handlers read it there), behind a frame of its own that keeps the return address. */
static void step_call_obj(Cpu *c, uint32_t handler, gaddr subject, uint32_t s0) {
    uint32_t back = c->r[31], keep = c->r[16];
    c->r[29] -= 0x20;
    c->r[16] = s0;
    ARG(0) = subject; ARG(1) = handler;
    rt_call_indirect(c, handler);
    c->r[29] += 0x20;
    c->r[16] = keep; c->r[31] = back;
}

/* The state's handler (+4 into a table); the object's +1 is cleared afterwards while 0x09525881. */
static void state_step_hide(Cpu *c, gaddr table) {
    gaddr o = ARG(0);
    gaddr handler = *W(table + (uint32_t)*B(o + 4) * 4);
    step_call_obj(c, handler, o, o);
    if (S8(0x09525881u) != 0) *B(o + 1) = 0;
}

/* (object): shown (+1) only while its player's record (0x09524AF0, 0x354 each, by +78) has +58, then
   placed 246 / 65 from its owner (+88). No frame. */
SFA_FUNC(08847F90, show_by_record_at_owner) {
    gaddr o = ARG(0);
    gaddr rec = 0x09524AF0u + (uint32_t)(S8(o + 78) * 0x354);
    gaddr own = *W(o + 88);
    *B(o + 1) = 0;
    if (S8(rec + 58) == 0) return;
    *B(o + 1) = 1;
    *H(o + 18) = (uint16_t)(S16(own + 18) + 0xF6);
    *H(o + 22) = (uint16_t)(S16(own + 22) + 0x41);
}

/* (object): the same with the records at 0x09519588 and the place from the table 0x08A133F0 by +78,
   4 right and 4 up of it. No frame. */
SFA_FUNC(08847F2C, show_by_record_at_table) {
    gaddr o = ARG(0);
    int32_t k = S8(o + 78);
    gaddr rec = 0x09519588u + (uint32_t)(k * 0x354);
    *B(o + 1) = 0;
    if (S8(rec + 58) == 0) return;
    *B(o + 1) = 1;
    gaddr e = 0x08A133F0u + (uint32_t)(k << 2);
    *H(o + 18) = (uint16_t)(*H(e) + 4);
    *H(o + 22) = (uint16_t)(*H(e + 2) - 4);
}

/* (object): +0x82 (the object's +0x60 block's +34) from the table 0x08A15490 by a random 0..7, plus
   the random number's low six bits. A 0x10 frame keeping s0. */
SFA_FUNC(0884FBB0, random_82) {
    gaddr o = ARG(0);
    f_08821368(c);
    uint32_t r = c->r[2];
    *H(o + 0x60 + 34) = (uint16_t)S16(0x08A15490u + (r & 7) * 2);
    *H(o + 0x60 + 34) = (uint16_t)(S16(o + 0x60 + 34) + (int32_t)(r & 0x3F));
}

/* (object, owner): the object taken out of its owner's four places (+40 to +52, the first that holds
   it), then 0x0882324C with the same arguments. */
SFA_FUNC(0894CFD8, owner_slot_clear) {
    uint32_t o = ARG(0); gaddr own = ARG(1);
    uint32_t first = *W(own + 40);
    if (first == o) *W(own + 40) = 0;
    else if (*W(own + 44) == o) *W(own + 44) = 0;
    else if (*W(own + 48) == o) *W(own + 48) = 0;
    else if (*W(own + 52) == o) *W(own + 52) = 0;
    f_0882324C(c);
}

/* (piece): a piece's place and facing from its owner (+88): the owner's place plus the offsets its
   own number (+3) and the owner's frame (+296's +9, five bits) pick from the list +416's +44, turned
   by the owner's facing. No frame. */
SFA_FUNC(08880AB8, piece_place_by_frame) {
    gaddr o = ARG(0), own = *W(o + 88);
    uint32_t at = (((uint32_t)*B(*W(own + 296) + 9) & 0x1F) << 3) + *B(o + 3);
    gaddr e = *W(*W(own + 416) + 44) + at * 2;
    int32_t dx = S16(e);
    uint8_t facing = *B(own + 11);
    *B(o + 11) = facing;
    if (facing != 0) dx = -dx;
    *H(o + 18) = (uint16_t)(S16(own + 18) + dx);
    *H(o + 22) = (uint16_t)(S16(own + 22) + S16(e + 2));
}

SFA_FUNC(088D04EC, state_step_hide_3cb00) { state_step_hide(c, 0x08A3CB00u); }

SFA_FUNC(088D07AC, state_step_hide_3cb20) { state_step_hide(c, 0x08A3CB20u); }

/* ---- an object cleared, steps by state, requests sent ---- */

void f_0887E7AC(Cpu *c);

/* A request record filled (kind, the two values) and sent with 0x0887E7AC (the caller's first argument
   passed on). */
static void request_send(Cpu *c, gaddr rec, uint32_t kind) {
    *B(rec) = 0; *B(rec + 1) = 1;
    *H(rec + 4) = (uint16_t)ARG(1);
    *B(rec + 2) = (uint8_t)kind;
    *H(rec + 6) = (uint16_t)ARG(2);
    c->r[8] = rec;   /* as the PSP code leaves it */
    ARG(1) = rec; f_0887E7AC(c);
}

/* (object): +36 and +1 cleared. */
SFA_FUNC(088A0588, clear_36_1) { gaddr o = ARG(0); *H(o + 36) = 0; *B(o + 1) = 0; }

/* Step dispatchers: the handler for a step number from a table, with the caller's arguments. */
SFA_FUNC(088415B8, step_by_4_a12b00)   { run_step(c, *B(ARG(0) + 4), 0x08A12B00u, 5, 0x088415E0u); }

SFA_FUNC(08842690, step_by_128_a12cb0) { run_step(c, *B(ARG(0) + 128), 0x08A12CB0u, 5, 0x088426B8u); }

/* (x, a, b): the request 0x15 through the record at 0x08B026B4. */
SFA_FUNC(0887E4A0, request_15) { request_send(c, 0x08B026B4u, 0x15); }

/* (x, a, b): the request 0x4F through the record at 0x08B026CC. */
SFA_FUNC(0887E5A4, request_4f) { request_send(c, 0x08B026CCu, 0x4F); }

/* ---- a piece shaking its owner ---- */

#define SHAKES         0x08A1759Cu   /* s16 each */

void f_08858B34(Cpu *c);   /* (object) */

/* (object): ends once its fighter's +769 is set; step 0 moves it and shakes its owner by the shakes
   for +82 frames, then the next step with 0x33 frames and 0x08858B34; step 1 waits its frames and
   ends. Drawn while going. */
SFA_FUNC(088589FC, shake_owner) {
    gaddr o = ARG(0);
    if (S8(*W(o + 92) + 769) != 0) { ARG(0) = 3; *B(o + 4) = 3; return; }
    if (*B(o + 5) == 0) {
        *W(o + 16) += *W(o + 96);
        int32_t i = S16(o + 82);
        if (S8(o + 78) != 0) i = ((int32_t)*B(o + 3) << 4) + i + 0x10;
        gaddr owner = *W(o + 88);
        *H(owner + 18) = (uint16_t)(S16(owner + 18) + S16(SHAKES + (uint32_t)i * 2));
        int16_t n = (int16_t)(S16(o + 82) - 1);
        *H(o + 82) = (uint16_t)n;
        if (n < 0) {
            *B(o + 5) = (uint8_t)(*B(o + 5) + 1);
            *H(o + 82) = 0x33;
            ARG(0) = o; f_08858B34(c);
        }
    } else {
        int16_t n = (int16_t)(S16(o + 82) - 1);
        *H(o + 82) = (uint16_t)n;
        if (n < 0) { *B(o + 4) = 3; return; }
    }
    ARG(0) = o; f_088215C4(c);
}


void f_08821424(Cpu *c);
void f_088231C8(Cpu *c);
void f_0884FACC(Cpu *c);
void f_089CEF04(Cpu *c);

/* The end of a routine with the object in s0 and a count in a0: the count, one down, goes to the
   object's +82 (or, below, to +34 of the record in a1); then 0x0884FACC on the object with 14, and
   s0 and the return address are given back from the 0x20 frame. */
static void tail_count_down_then_e(Cpu *c, gaddr at, uint32_t back) {
    ARG(0) -= 1;
    *H(at) = (uint16_t)ARG(0);
    ARG(0) = c->r[16]; ARG(1) = 14;
    c->r[31] = back; f_0884FACC(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (bits): how many bits are set (a0 left shifted down 32 times, a1 = 32, a2 = 0). Two copies. */
static void count_bits(Cpu *c) {
    uint32_t n = 0;
    for (int i = 0; i < 32; i++) { n += ARG(0) & 1; ARG(0) = (uint32_t)((int32_t)ARG(0) >> 1); }
    c->r[2] = n; ARG(1) = 32; ARG(2) = 0;
}

/* (obj): the handler its byte at `at` picks from `table`, called with (obj, its owner +88) (0x20
   frame; a2 the owner, a3 the handler). Two kinds. */
static void step_with_owner(Cpu *c, uint32_t at, gaddr table, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[6] = *W(ARG(0) + 88);
    c->r[7] = *W((*B(ARG(0) + at) << 2) + table);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = c->r[6];
    c->r[31] = back; rt_call_indirect(c, c->r[7]);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): set up as a picture: +9, +12, +13 cleared, +24 = kind, +148 = 3, at (x, y) = (+18, +22),
   +84 = v. Seven copies. */
static void obj_picture(Cpu *c, uint32_t kind, uint32_t x, uint32_t y, uint32_t v) {
    gaddr o = ARG(0);
    *B(o + 9) = 0;
    *H(o + 24) = (uint16_t)kind;
    *B(o + 12) = 0;
    *B(o + 13) = 0;
    *W(o + 148) = 3;
    *H(o + 18) = (uint16_t)x;
    *H(o + 22) = (uint16_t)y;
    *H(o + 84) = (uint16_t)v;
    c->r[5] = y; c->r[6] = v;
}

SFA_FUNC(0884F958, tail_count_down_82) { tail_count_down_then_e(c, c->r[16] + 82, 0x0884F96Cu); }

SFA_FUNC(0884F9EC, tail_count_down_34) { tail_count_down_then_e(c, ARG(1) + 34, 0x0884FA00u); }

/* (obj): its velocity added in: +20 += +100, then +100 += +108 (the new +100 left in v0). */
SFA_FUNC(088839C8, obj_move_and_accelerate) {
    gaddr o = ARG(0);
    c->r[2] = *W(o + 100);
    ARG(2) = *W(o + 108);
    ARG(1) = *W(o + 20) + c->r[2];
    *W(o + 20) = ARG(1);
    c->r[2] += ARG(2);
    *W(o + 100) = c->r[2];
}

/* (obj): its step one up, +22 = 0x90 and +18 = 0x78. */
SFA_FUNC(08884078, obj_next_step_90_78) {
    gaddr o = ARG(0);
    *B(o + 4) = (uint8_t)(*B(o + 4) + 1u);
    *H(o + 22) = 0x90;
    *H(o + 18) = 0x78;
}

/* (a0, fighter): the fighter's +656 and the round state's (0x092E1228) +151 cleared, then
   0x088231C8 (0x20 frame). */
SFA_FUNC(08882B54, clear_656_151_then_231c8) {
    c->r[29] -= 0x20;
    *B(ARG(1) + 656) = 0;
    ARG(1) = 0x092E1228u;
    *W(c->r[29] + 16) = c->r[31];
    *B(0x092E1228u + 151) = 0;
    f_088231C8(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): +160 = 0x80, then 0x089CEF04 on (obj, its +116) (0x20 frame). */
SFA_FUNC(089CD510, set_160_then_cef04) {
    c->r[29] -= 0x20;
    ARG(2) = *B(ARG(0) + 116);
    *B(ARG(0) + 160) = 0x80;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = ARG(2);
    f_089CEF04(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): 0x08821424 on it unless its +3 is 0x10 (0x20 frame). */
SFA_FUNC(08841BB0, end_unless_3_is_10) {
    c->r[29] -= 0x20;
    ARG(1) = *B(ARG(0) + 3); ARG(2) = 0x10;
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) != 0x10) { f_08821424(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): its +93 is 1 when its +98 differs from the signed byte at 0x0951CE40, else 0. */
SFA_FUNC(08842E08, obj_93_differs) {
    ARG(1) = *H(ARG(0) + 98);
    ARG(2) = (uint32_t)S8(0x0951CE28u + 24);
    int differs = ARG(1) != ARG(2);
    *B(ARG(0) + 93) = differs ? 1 : 0;
}

SFA_FUNC(08844C74, count_bits_a) { count_bits(c); }

/* (obj, fighter): placed on the fighter: +18 its +18, +22 its +22 plus the height its +338 picks at
   0x08A793DC. */
SFA_FUNC(0894D070, obj_on_fighter_93dc) {
    ARG(2) = (uint32_t)S16(ARG(1) + 18);
    *H(ARG(0) + 18) = (uint16_t)ARG(2);
    ARG(2) = (uint32_t)S8(ARG(1) + 338) * 2u + 0x08A793DCu;
    ARG(1) = (uint32_t)S16(ARG(1) + 22);
    ARG(2) = (uint32_t)S16(ARG(2));
    ARG(1) += ARG(2);
    *H(ARG(0) + 22) = (uint16_t)ARG(1);
}

SFA_FUNC(088828FC, step_3_with_owner_50e8) { step_with_owner(c, 3, 0x08A250E8u, 0x08882928u); }

/* (obj): +16 moved by +96 the way bit 0 of its +11 faces (minus when clear), then +96 grows by
   +104 (left in v0). */
SFA_FUNC(08883994, obj_move_x_facing_b) {
    c->r[2] = *W(ARG(0) + 96);
    ARG(2) = *B(ARG(0) + 11) & 1;
    ARG(1) = ARG(2) == 0 ? 0u - c->r[2] : c->r[2];
    ARG(2) = *W(ARG(0) + 16);
    ARG(3) = *W(ARG(0) + 104);
    ARG(1) = ARG(2) + ARG(1);
    *W(ARG(0) + 16) = ARG(1);
    c->r[2] += ARG(3);
    *W(ARG(0) + 96) = c->r[2];
}

SFA_FUNC(088418AC, obj_picture_a) { obj_picture(c, 5, 0x2C, 0x71, 0x1E); }

SFA_FUNC(088418E4, obj_picture_b) { obj_picture(c, 7, 0xC5, 0x8A, 0x24); }

SFA_FUNC(0884191C, obj_picture_c) { obj_picture(c, 7, 0x173, 0x8A, 0x25); }

SFA_FUNC(08841A40, obj_picture_d) { obj_picture(c, 5, 0x11C, 0x94, 0x42); }

SFA_FUNC(08841AD4, obj_picture_e) { obj_picture(c, 7, 0x11C, 0x50, 0x27); }

SFA_FUNC(08841B0C, obj_picture_f) { obj_picture(c, 7, 0x82, 0xB4, 0x67); }

SFA_FUNC(08841B44, obj_picture_g) { obj_picture(c, 7, 0x92, 0xB4, 0x8000); }

/* (obj): its +22 takes the half-word the byte at 0x0951CE40 picks at 0x08A12BC4, then 0x08821424
   (0x20 frame). */
SFA_FUNC(08841BDC, obj_22_from_2bc4_then_end) {
    c->r[29] -= 0x20;
    ARG(2) = 0x08A12BC4u;
    ARG(1) = (uint32_t)S16((uint32_t)S8(0x0951CE28u + 24) * 2u + 0x08A12BC4u);
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 22) = (uint16_t)ARG(1);
    f_08821424(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): its +82 count one down; at zero its +108 turns round and the count restarts at 0x40. */
SFA_FUNC(088839E8, obj_bob_108) {
    ARG(1) = (uint32_t)S16(ARG(0) + 82) - 1u;
    ARG(2) = ARG(1) << 16;
    *H(ARG(0) + 82) = (uint16_t)ARG(1);
    ARG(1) = (uint32_t)((int32_t)ARG(2) >> 16);
    if (ARG(1) != 0) return;
    ARG(1) = 0u - *W(ARG(0) + 108);
    *W(ARG(0) + 108) = ARG(1);
    *H(ARG(0) + 82) = 0x40;
}

SFA_FUNC(08884A30, obj_picture_h) { obj_picture(c, 7, 0xC5, 0xC4, 0x24); }

SFA_FUNC(08884A68, obj_picture_i) { obj_picture(c, 7, 0x173, 0xC4, 0x25); }

SFA_FUNC(08884AA0, obj_picture_j) { obj_picture(c, 5, 0x11C, 0x9C, 0x42); }

SFA_FUNC(08884B34, obj_picture_k) { obj_picture(c, 5, 0x60, 0x48, 0x6D); }

SFA_FUNC(08884C20, obj_picture_l) { obj_picture(c, 7, 0xC5, 0x44, 0x24); }

SFA_FUNC(08884C58, obj_picture_m) { obj_picture(c, 7, 0x173, 0x44, 0x25); }



void f_0880AEA8(Cpu *c);
void f_08821424(Cpu *c);
void f_088215C4(Cpu *c);
void f_0882196C(Cpu *c);
void f_088219B0(Cpu *c);
void f_08822EAC(Cpu *c);
void f_08861674(Cpu *c);
void f_0886CA2C(Cpu *c);

/* (obj): set up as a picture as obj_picture in batch_tails439.c, but with +9 = 2. */
static void obj_picture_9(Cpu *c, uint32_t kind, uint32_t x, uint32_t y, uint32_t v) {
    gaddr o = ARG(0);
    *B(o + 9) = 2;
    *H(o + 24) = (uint16_t)kind;
    *B(o + 12) = 0;
    *B(o + 13) = 0;
    *W(o + 148) = 3;
    *H(o + 18) = (uint16_t)x;
    *H(o + 22) = (uint16_t)y;
    *H(o + 84) = (uint16_t)v;
    c->r[5] = y; c->r[6] = v;
}

/* (obj, n): its +78 = 5, then 0x0882196C on (obj, the 8-byte entry n of the list the word at
   0x08A768D4 points to) (0x20 frame). */
SFA_FUNC(0894D034, set_78_then_1196c_entry) {
    c->r[29] -= 0x20;
    ARG(2) = 5;
    *B(ARG(0) + 78) = 5;
    ARG(2) = *W(0x08A768A8u + 44);
    ARG(1) = (uint32_t)(int32_t)(int16_t)ARG(1) << 3;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = ARG(2) + ARG(1);
    f_0882196C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): 0x0886CA2C (fighter, 2), +7 = 2 and +235 cleared, then 0x08861674 (fighter, 0x22)
   (0x20 frame, s0). */
SFA_FUNC(0897B6EC, ca2c_step_2_then_61674) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    ARG(1) = 2;
    f_0886CA2C(c);
    ARG(0) = 2;
    *B(c->r[16] + 7) = 2;
    *B(c->r[16] + 235) = 0;
    ARG(0) = c->r[16]; ARG(1) = 0x22;
    f_08861674(c);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

SFA_FUNC(0884179C, obj_picture_9_a) { obj_picture_9(c, 5, 0x64, 0x2F, 0x21); }

SFA_FUNC(088417D8, obj_picture_9_b) { obj_picture_9(c, 5, 0x11C, 0xB0, 0x22); }

SFA_FUNC(08841814, obj_picture_9_c) { obj_picture_9(c, 5, 0x11C, 0x50, 0x26); }

/* (obj): 0x0880AEA8 (2, 0x08A12F20, 0, 15, 1), then 0x08821424 on it (0x30 frame, s0 at +32). */
SFA_FUNC(08844B88, aea8_then_end) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 32) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 2; ARG(1) = 0x08A12F20u; ARG(2) = 0; ARG(3) = 15; c->r[8] = 1;
    *W(c->r[29] + 36) = c->r[31];
    f_0880AEA8(c);
    ARG(0) = c->r[16];
    f_08821424(c);
    c->r[16] = *W(c->r[29] + 32); c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}

/* (obj): a new object of kind 0x41 (0x08822EAC with 0); if there is one, its +86 = 5 and its +88
   the caller (0x20 frame, s0). */
SFA_FUNC(0888288C, spawn_41_owned) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 0x41;
    *W(c->r[29] + 20) = c->r[31];
    ARG(1) = 0;
    f_08822EAC(c);
    ARG(0) = c->r[2];
    ARG(1) = 5;
    if (ARG(0) != 0) {
        *H(ARG(0) + 86) = 5;
        *W(ARG(0) + 88) = c->r[16];
    }
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj, n): a new object of kind 0x42 (with n as a byte); if there is one, its +1 cleared and its +88
   the caller (0x20 frame, s0). */
SFA_FUNC(08883818, spawn_42_owned) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(1) &= 0xFF;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = 0x42;
    f_08822EAC(c);
    ARG(0) = c->r[2];
    if (ARG(0) != 0) {
        *B(ARG(0) + 1) = 0;
        *W(ARG(0) + 88) = c->r[16];
    }
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

SFA_FUNC(08884960, obj_picture_9_d) { obj_picture_9(c, 5, 0x11C, 0x88, 0x6A); }

SFA_FUNC(0888499C, obj_picture_9_e) { obj_picture_9(c, 5, 0x60, 0x48, 0x26); }

SFA_FUNC(089CE4D8, landed_step_2_or_b0_c4_b) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) { ARG(0) = 2; *B(c->r[16] + 4) = 2; }
    else {
        f_088219B0(c);
        ARG(0) = c->r[16]; f_088215C4(c);
    }
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_08821424(Cpu *c);
void f_088215C4(Cpu *c);
void f_08823338(Cpu *c);
void f_08861848(Cpu *c);

static void frame_out(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }
static void frame_s0_out(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): its +128 one up and +3 cleared, then the routine for its kind (+92) from the table (0x20 frame). */
static void count_128_then_kind(Cpu *c, uint32_t table, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 128) + 1u;
    c->r[6] = *B(ARG(0) + 92);
    *B(ARG(0) + 128) = (uint8_t)c->r[5];
    c->r[5] = c->r[6] << 2;
    c->r[6] = table;
    *B(ARG(0) + 3) = 0;
    c->r[5] = *W(c->r[5] + c->r[6]);
    *W(c->r[29] + 16) = c->r[31];
    c->r[31] = back; rt_call_indirect(c, c->r[5]);
    frame_out(c);
}

/* The y of six screen records set to 0x180. Two copies. */
static void six_y_180(Cpu *c) {
    ARG(0) = 0x180;
    *H(0x0951FA8Au) = 0x180;
    *H(0x0951F9F2u) = 0x180;
    *H(0x0951F95Au) = 0x180;
    *H(0x092E8940u + 18) = 0x180;
    *H(0x092E88A0u + 18) = 0x180;
    c->r[5] = 0x092E8800u;
    *H(0x092E8800u + 18) = 0x180;
}

SFA_FUNC(088426C4, count_128_kind_a) { count_128_then_kind(c, 0x08A12CC0u, 0x088426FCu); }

/* (rec, fighter): rec +12 = 1 and +13 = 0x17 when the fighter's +112 is below +632 x +628, else 0x15. */
SFA_FUNC(0894D0A0, rec_by_fighter_reach) {
    ARG(2) = (uint32_t)S16(ARG(1) + 632);
    ARG(3) = (uint32_t)S8(ARG(1) + 628);
    c->r[8] = (uint32_t)S16(ARG(1) + 112);
    int64_t m = (int64_t)(int32_t)ARG(2) * (int32_t)ARG(3);
    c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
    ARG(2) = (int32_t)c->r[8] < (int32_t)c->lo;
    ARG(2) = ARG(2) != 0 ? 0x17 : 0x15;
    *B(ARG(0) + 12) = 1;
    *B(ARG(0) + 13) = (uint8_t)ARG(2);
}

SFA_FUNC(089CD66C, six_y_180_a) { six_y_180(c); }

SFA_FUNC(089CEB80, six_y_180_b) { six_y_180(c); }

/* The end of a routine with the object in s0 (0x20 frame): unless the record in a1 has its +2 below
 * the object's +120, +5 = a0 + 1 and +112 = -0x1000; then 0x088215C4. */
SFA_FUNC(089CE48C, tail_reached_120) {
    c->r[6] = *B(c->r[16] + 120);
    c->r[5] = (uint32_t)S16(ARG(1) + 2);
    c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
    ARG(0) += 1;
    if (c->r[5] == 0) {
        c->r[5] = 0xFFFFF000u;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
        *H(c->r[16] + 112) = 0xF000;
    }
    ARG(0) = c->r[16];
    f_088215C4(c);
    frame_s0_out(c);
}

/* (obj): at its first step (+5 clear), a new object (kind 0xD, 0x23) with it as owner (+124), and +5 one up (0x20 frame). */
SFA_FUNC(089CEBC0, first_spawn_d_23) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 5);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = 0xD;
        c->r[5] = 0x23;
        f_08823338(c);
        *W(c->r[2] + 124) = c->r[16];
        ARG(0) = *B(c->r[16] + 5) + 1u;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
    }
    frame_s0_out(c);
}

/* (obj): 0x08821424 when the game's +6 (0x08E75916) is set, its +8 is 2 and the byte at 0x09525DCF
 * is above zero (0x20 frame). */
SFA_FUNC(0888516C, f1424_if_round_2) {
    c->r[29] -= 0x20;
    ARG(1) = 0x08E75910u;
    ARG(2) = *H(0x08E75916u);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(2) != 0) {
        ARG(1) = *H(0x08E75918u);
        ARG(2) = 2;
        int other = ARG(1) != ARG(2);
        ARG(1) = 0x09520000u;
        if (!other) {
            ARG(1) = (uint32_t)S8(0x09525DCFu);
            if ((int32_t)ARG(1) > 0) { f_08821424(c); }
        }
    }
    frame_out(c);
}

/* (fighter): when its +77 is set, step 3 and x (+18) 24 its way (+11); then 0x08861848 (0x20 frame). */
SFA_FUNC(0892F9F4, if_77_step_3_shift) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    int clear = ARG(1) == 0;
    ARG(1) = 3;
    if (!clear) {
        ARG(2) = *B(ARG(0) + 11);
        *B(ARG(0) + 7) = 3;
        ARG(1) = (uint32_t)S16(ARG(0) + 18);
        ARG(1) += ARG(2) != 0 ? 0x18 : 0xFFFFFFE8u;
        *H(ARG(0) + 18) = (uint16_t)ARG(1);
    }
    f_08861848(c);
    frame_out(c);
}



void f_08821424(Cpu *c);

static void frame_out_tails444(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

/* (obj): 0x08821424 when the half-word at 0x0951CE2A is 2, the byte at 0x0951CE44 at least 7 and the
 * byte at 0x0951CE42 at least 2 (0x20 frame). */
SFA_FUNC(08841C18, f1424_if_ce28) {
    c->r[29] -= 0x20;
    ARG(1) = 0x0951CE28u;
    ARG(3) = *H(0x0951CE2Au);
    ARG(2) = 2;
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(3) == ARG(2)) {
        ARG(2) = (int32_t)S8(0x0951CE28u + 28) < 7;
        if (ARG(2) == 0) {
            ARG(1) = (int32_t)S8(0x0951CE28u + 26) < 2;
            if (ARG(1) == 0) { f_08821424(c); }
        }
    }
    frame_out_tails444(c);
}

/* (obj): 0x08821424 when the game's +6 (0x08E75916) is set, its +8 is 1 and the byte at 0x09525DCD
 * is at least 2 (0x20 frame). */
SFA_FUNC(08884CE0, f1424_if_round_1) {
    c->r[29] -= 0x20;
    ARG(1) = 0x08E75910u;
    ARG(2) = *H(0x08E75916u);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(2) != 0) {
        ARG(1) = *H(0x08E75918u);
        ARG(2) = 1;
        int other = ARG(1) != ARG(2);
        ARG(1) = 0x09520000u;
        if (!other) {
            ARG(1) = (int32_t)S8(0x09525DCDu) < 2;
            if (ARG(1) == 0) { f_08821424(c); }
        }
    }
    frame_out_tails444(c);
}

/* (obj): its three colours +161..+163 = 0xFF when the byte at 0x0951CE41 is set, else 0x80; then
 * 0x08821424 (0x20 frame). */
SFA_FUNC(08841D5C, colour_by_ce41) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(0x0951CE41u);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = ARG(1) != 0 ? 0xFF : 0x80;
    *B(ARG(0) + 163) = (uint8_t)ARG(1);
    *B(ARG(0) + 162) = (uint8_t)ARG(1);
    *B(ARG(0) + 161) = (uint8_t)ARG(1);
    f_08821424(c);
    frame_out_tails444(c);
}

/* (obj): +14 10 on and +26 6 on; once +14 reaches 160, +129 one up and they go back to 0x9A, 0x58. */
SFA_FUNC(08842FE8, obj_grow_14_26) {
    ARG(1) = (uint32_t)S16(ARG(0) + 14) + 10;
    ARG(2) = (uint32_t)S16(ARG(0) + 26);
    *H(ARG(0) + 14) = (uint16_t)ARG(1);
    ARG(1) = ARG(2) + 6;
    ARG(2) = (uint32_t)S16(ARG(0) + 14);
    *H(ARG(0) + 26) = (uint16_t)ARG(1);
    ARG(1) = (int32_t)ARG(2) < 160;
    if (ARG(1) != 0) return;
    ARG(1) = *B(ARG(0) + 129) + 1u;
    *B(ARG(0) + 129) = (uint8_t)ARG(1);
    *H(ARG(0) + 14) = 0x9A;
    *H(ARG(0) + 26) = 0x58;
}



void f_0880A6CC(Cpu *c);
void f_088215C4(Cpu *c);
void f_0882196C(Cpu *c);

static void frame_out_tails445(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

/* (obj): the next step, +14 and +11 cleared, +86 = 0x1D, +164 cleared, then the routine for its kind
 * (+3) from the table (0x20 frame). */
static void next_then_kind_table(Cpu *c, uint32_t table, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 4) + 1u;
    *B(ARG(0) + 14) = 0;
    *B(ARG(0) + 4) = (uint8_t)c->r[5];
    c->r[6] = *B(ARG(0) + 3);
    c->r[5] = 0x1D;
    *B(ARG(0) + 11) = 0;
    *H(ARG(0) + 86) = 0x1D;
    c->r[5] = c->r[6] << 2;
    c->r[6] = table;
    *W(ARG(0) + 164) = 0;
    c->r[5] = *W(c->r[5] + c->r[6]);
    *W(c->r[29] + 16) = c->r[31];
    c->r[31] = back; rt_call_indirect(c, c->r[5]);
    frame_out_tails445(c);
}

/* (obj): 0x0880A6CC (its +116-th five-byte name at 0x08A251B5, 1, 0x148, 0x58, 10), then 0x088215C4 (0x30 frame). */
SFA_FUNC(08883D88, name_51b5_then_15c4) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 32) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 116);
    c->r[6] = ARG(0) << 2;
    ARG(0) += c->r[6];
    c->r[6] = 0x08A251B5u;
    ARG(0) += c->r[6];
    c->r[5] = 1; c->r[6] = 0x148; c->r[7] = 0x58;
    *W(c->r[29] + 36) = c->r[31];
    c->r[8] = 0xA;
    f_0880A6CC(c);
    ARG(0) = c->r[16]; f_088215C4(c);
    c->r[16] = *W(c->r[29] + 32);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}

/* (obj): +86 = 11, +148 cleared, +164 = 1, then 0x0882196C (obj, the picture list (word at 0x08A27A50)
 * + 8 x (its +116, or 0x25 for 16)) (0x20 frame). */
SFA_FUNC(089CD6AC, picture_by_116) {
    c->r[29] -= 0x20;
    ARG(1) = 0xB;
    *H(ARG(0) + 86) = 0xB;
    ARG(1) = 1;
    *W(ARG(0) + 148) = 0;
    *W(ARG(0) + 164) = 1;
    ARG(2) = *W(0x08A27A50u);
    ARG(1) = *B(ARG(0) + 116);
    ARG(3) = 0x10;
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) == ARG(3)) ARG(1) = 0x25;
    ARG(1) = ARG(2) + (ARG(1) << 3);
    f_0882196C(c);
    frame_out_tails445(c);
}

SFA_FUNC(088415EC, next_then_kind_2b0c) { next_then_kind_table(c, 0x08A12B0Cu, 0x08841634u); }

/* (n): the n-th word of the first fighter's (0x092E3EA0) record's (+416) list (+152), or the second
 * fighter's (0x092E4338) when bit 0 of the game's +57 is clear. */
SFA_FUNC(08883B50, fighter_list_word) {
    ARG(1) = (uint32_t)S8(0x08E75949u) & 1;
    int clear = ARG(1) == 0;
    ARG(0) <<= 2;
    ARG(1) = clear ? 0x092E4338u : 0x092E3EA0u;
    ARG(1) = *W(ARG(1) + 416);
    ARG(1) = *W(ARG(1) + 152);
    c->r[2] = ARG(1) + ARG(0);
    c->r[2] = *W(c->r[2]);
}

SFA_FUNC(08884814, next_then_kind_52ac) { next_then_kind_table(c, 0x08A252ACu, 0x0888485Cu); }



void f_08821044(Cpu *c);
void f_08821330(Cpu *c);
void f_088215C4(Cpu *c);
void f_08861848(Cpu *c);
void f_0886469C(Cpu *c);

static void frame_out_tails446(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails446(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj): +9, +12, +13 cleared, +24 = 5, +148 = 3, placed (x +18, y +22) at the pair for its +82 in
 * the table given. Three copies. */
static void place_by_82_at(Cpu *c, uint32_t table) {
    c->r[5] = (uint32_t)S16(ARG(0) + 82);
    c->r[6] = 5;
    *B(ARG(0) + 9) = 0;
    *H(ARG(0) + 24) = 5;
    *B(ARG(0) + 12) = 0;
    c->r[6] = 3;
    *B(ARG(0) + 13) = 0;
    c->r[5] += c->r[5];
    *W(ARG(0) + 148) = 3;
    c->r[7] = table;
    c->r[6] = c->r[5] + c->r[5] + c->r[7];
    c->r[5] += 1;
    c->r[6] = *H(c->r[6]);
    c->r[5] += c->r[5];
    *H(ARG(0) + 18) = (uint16_t)c->r[6];
    c->r[5] = *H(c->r[5] + c->r[7]);
    *H(ARG(0) + 22) = (uint16_t)c->r[5];
}

/* (obj): 0x08821044; step 2 once it is off the 4:3 picture (x +18 past 416 or y +22 past 272), else
 * 0x088215C4 (0x20 frame). */
SFA_FUNC(089CDC50, f1044_until_off) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08821044(c);
    ARG(0) = (int32_t)S16(c->r[16] + 18) < 417;
    int in = ARG(0) != 0;
    ARG(0) = 2;
    if (in) {
        ARG(0) = (int32_t)S16(c->r[16] + 22) < 273;
        in = ARG(0) != 0;
        ARG(0) = 2;
    }
    if (!in) *B(c->r[16] + 4) = 2;
    else { ARG(0) = c->r[16]; f_088215C4(c); }
    frame_s0_out_tails446(c);
}

/* (obj): its speed +104 sped by +108; once it passes the limit +92 (either way), it is set there, the
 * pull +108 turned round and the limit turned round. */
SFA_FUNC(089DBF10, speed_104_bounce_92) {
    c->r[8] = *W(ARG(0) + 104);
    c->r[9] = *W(ARG(0) + 108);
    ARG(3) = ARG(0) + 0x58;
    c->r[8] += c->r[9];
    *W(ARG(0) + 104) = c->r[8];
    ARG(2) = *W(ARG(3) + 4);
    ARG(1) = ARG(2);
    if ((int32_t)c->r[9] < 0) { c->r[8] = 0 - c->r[8]; ARG(1) = 0 - ARG(2); }
    ARG(1) = (int32_t)c->r[8] < (int32_t)ARG(1);
    int below = ARG(1) != 0;
    ARG(1) = 0 - c->r[9];
    if (below) return;
    *W(ARG(0) + 104) = ARG(2);
    *W(ARG(0) + 108) = ARG(1);
    ARG(0) = 0 - *W(ARG(3) + 4);
    *W(ARG(3) + 4) = ARG(0);
}

/* (obj): +128 one up, +129, +0, +1, +3 cleared, +2 = 0x80, then the handler the table at 0x08A12D58
 * holds for its +92, called (0x20 frame). */
SFA_FUNC(08842E78, restart_by_92_2d58) {
    c->r[29] -= 0x20;
    ARG(1) = *B(ARG(0) + 128);
    *B(ARG(0) + 129) = 0;
    ARG(1) += 1;
    *B(ARG(0) + 128) = (uint8_t)ARG(1);
    *B(ARG(0)) = 0;
    ARG(2) = *B(ARG(0) + 92);
    ARG(1) = 0x80;
    *B(ARG(0) + 1) = 0;
    *B(ARG(0) + 2) = 0x80;
    ARG(1) = ARG(2) << 2;
    ARG(2) = 0x08A12D58u;
    *B(ARG(0) + 3) = 0;
    ARG(1) = *W(ARG(1) + ARG(2));
    *W(c->r[29] + 16) = c->r[31];
    rt_call_indirect(c, ARG(1));
    frame_out_tails446(c);
}

SFA_FUNC(08841A78, place_by_82_2b64) { place_by_82_at(c, 0x08A12B64u); }

SFA_FUNC(08884AD8, place_by_82_52e8) { place_by_82_at(c, 0x08A252E8u); }

SFA_FUNC(08884B6C, place_by_82_5300) { place_by_82_at(c, 0x08A25300u); }

/* (obj, dx): placed dx in front of (mirrored on 384 when facing left, +11 clear) the x of what
 * 0x08821330 answers, y (+22) its floor +132 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(08883910, place_by_1330) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = ARG(0);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = c->r[5];
    f_08821330(c);
    c->r[5] = *B(c->r[17] + 11);
    ARG(0) = c->r[2];
    if (c->r[5] == 0) { c->r[5] = 0x180; c->r[16] = 0x180 - c->r[16]; }
    ARG(0) = (uint32_t)S16(ARG(0) + 18);
    c->r[5] = (uint32_t)S16(c->r[17] + 132);
    ARG(0) = c->r[16] + ARG(0);
    *H(c->r[17] + 18) = (uint16_t)ARG(0);
    *H(c->r[17] + 22) = (uint16_t)c->r[5];
    tail_s0_s1(c);
}

/* (fighter): 0x0886469C when bit 7 of its +75 is set; else, when its +77 is set, x (+18) 2 its way
 * (+11), then 0x08861848 (0x20 frame). */
SFA_FUNC(0892FB00, by_75_469c_or_step_x_2) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)ARG(1) < 0) { f_0886469C(c); frame_out_tails446(c); return; }
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    if (ARG(1) != 0) {
        ARG(2) = (uint32_t)S16(ARG(0) + 18);
        ARG(3) = *B(ARG(0) + 11);
        ARG(1) = ARG(3) != 0 ? 2 : 0xFFFFFFFEu;
        ARG(1) = ARG(2) + ARG(1);
        *H(ARG(0) + 18) = (uint16_t)ARG(1);
    }
    f_08861848(c);
    frame_out_tails446(c);
}



void f_08821424(Cpu *c);
void f_0882196C(Cpu *c);
void f_088231C8(Cpu *c);
void f_08823338(Cpu *c);

static void frame_out_tails447(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails447(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): +9 = 2, +24 = k, +12 and +13 cleared, +148 = 6, +156 = w, placed at (x, y), then 0x0882196C
 * (obj, the word at pic) (0x20 frame). Two copies. */
static void set_up_at(Cpu *c, uint32_t k, uint32_t w, uint32_t x, uint32_t y, uint32_t pic, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[5] = 2;
    c->r[6] = k;
    *B(ARG(0) + 9) = 2;
    *H(ARG(0) + 24) = (uint16_t)k;
    *B(ARG(0) + 12) = 0;
    c->r[5] = 6;
    *B(ARG(0) + 13) = 0;
    *W(ARG(0) + 148) = 6;
    c->r[5] = w;
    c->r[6] = x;
    *W(ARG(0) + 156) = w;
    c->r[5] = y;
    *H(ARG(0) + 18) = (uint16_t)x;
    *H(ARG(0) + 22) = (uint16_t)y;
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = *W(pic);
    c->r[31] = back; f_0882196C(c);
    frame_out_tails447(c);
}

/* (obj): +9 and +13 cleared, +24 = 7, +12 = 1, +148 = 3, placed at (x, y), +84 the half-word at
 * 0x08ACCA14 for the byte +1 of the record the word at rec points to. Two copies. */
static void set_up_by_rec_at(Cpu *c, uint32_t rec, uint32_t x, uint32_t y) {
    c->r[5] = *W(rec);
    c->r[6] = 7;
    *B(ARG(0) + 9) = 0;
    c->r[7] = 1;
    *H(ARG(0) + 24) = 7;
    *B(ARG(0) + 12) = 1;
    c->r[6] = 3;
    *B(ARG(0) + 13) = 0;
    c->r[7] = x;
    *W(ARG(0) + 148) = 3;
    c->r[6] = y;
    *H(ARG(0) + 18) = (uint16_t)x;
    *H(ARG(0) + 22) = (uint16_t)y;
    c->r[5] = (uint32_t)S8(c->r[5] + 1);
    c->r[6] = 0x08ACCA14u;
    c->r[5] = *H(c->r[5] + c->r[5] + c->r[6]);
    *H(ARG(0) + 84) = (uint16_t)c->r[5];
}

/* (obj): +9, +12, +13 cleared, +24 = 5, +148 = 3, placed at (100, 47), +84 = 0x5C when the byte at
 * 0x08E75986 is 1, else 0x5D. */
SFA_FUNC(088419E4, set_up_at_100_47) {
    ARG(1) = 5;
    *B(ARG(0) + 9) = 0;
    *H(ARG(0) + 24) = 5;
    *B(ARG(0) + 12) = 0;
    ARG(1) = 3;
    *B(ARG(0) + 13) = 0;
    ARG(2) = 0x64;
    *W(ARG(0) + 148) = 3;
    *H(ARG(0) + 18) = 0x64;
    ARG(1) = 0x2F;
    ARG(2) = 0x08E70000u;
    *H(ARG(0) + 22) = 0x2F;
    ARG(2) = 0x08E75910u;
    ARG(2) = (uint32_t)S8(ARG(2) + 118);
    ARG(1) = ARG(2) == 1 ? 0x5C : 0x5D;
    *H(ARG(0) + 84) = (uint16_t)ARG(1);
}

SFA_FUNC(08841640, set_up_at_100_191) { set_up_at(c, 7, 0x08A12AD0u, 0x64, 0xBF, 0x08A12AF8u, 0x08841690u); }

SFA_FUNC(08884868, set_up_at_96_176) { set_up_at(c, 5, 0x08A25268u, 0x60, 0xB0, 0x08A25298u, 0x088848B8u); }

/* (obj): 0x08821424 when the half-words at 0x08E75916 and 0x08E75918 are set and 1, and 3 x +45 + +46
 * of the record at 0x09525DA0 is below 24 (0x20 frame). */
SFA_FUNC(08884D34, f1424_if_5916_and_count) {
    c->r[29] -= 0x20;
    ARG(1) = 0x08E75910u;
    ARG(2) = *H(ARG(1) + 6);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(2) != 0) {
        ARG(1) = *H(ARG(1) + 8);
        ARG(2) = 1;
        int one = ARG(1) == 1;
        ARG(1) = 0x09520000u;
        if (one) {
            ARG(1) = 0x09525DA0u;
            ARG(2) = (uint32_t)S8(ARG(1) + 45);
            ARG(1) = (uint32_t)S8(ARG(1) + 46);
            ARG(3) = ARG(2) + ARG(2);
            ARG(2) += ARG(3);
            ARG(1) = ARG(2) + ARG(1);
            ARG(1) = (int32_t)ARG(1) < 24;
            if (ARG(1) != 0) { f_08821424(c); }
        }
    }
    frame_out_tails447(c);
}

/* (obj): step (+4) one up and set up: shown (+1 = 1), +148 = 3, +86 = 0x12, +164 = 0, +12 = 1, +13 =
 * 0xE, +24 = 6, +9, +14, +11 cleared, +84 = 0x13. */
SFA_FUNC(088D07FC, next_set_up_84_13) {
    ARG(1) = *B(ARG(0) + 4) + 1u;
    *B(ARG(0) + 4) = (uint8_t)ARG(1);
    *B(ARG(0) + 1) = 1;
    *W(ARG(0) + 148) = 3;
    *H(ARG(0) + 86) = 0x12;
    *W(ARG(0) + 164) = 0;
    *B(ARG(0) + 12) = 1;
    *B(ARG(0) + 13) = 0xE;
    *H(ARG(0) + 24) = 6;
    *B(ARG(0) + 9) = 0;
    *B(ARG(0) + 14) = 0;
    *B(ARG(0) + 11) = 0;
    *H(ARG(0) + 84) = 0x13;
}

SFA_FUNC(0884173C, set_up_at_100_107) { set_up_at(c, 5, 0x08A12AD0u, 0x64, 0x6B, 0x08A12AFCu, 0x08841790u); }

SFA_FUNC(088849D8, set_up_at_16_204) { set_up_by_rec_at(c, 0x09525DA0u, 0x10, 0xCC); }

SFA_FUNC(08841850, set_up_at_20_220) { set_up_by_rec_at(c, 0x0951CE38u, 0x14, 0xDC); }

/* (obj): step (+4) one up; a new object 0x08823338 (1, 0) with +90 = 1, +8 from this one's +20, +108 = 0
 * and +26 = 0x60, when there is one; then 0x088231C8 on this one (0x20 frame). */
SFA_FUNC(08881B6C, next_new_3338_31c8) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *B(c->r[16] + 4) + 1u;
    ARG(0) = 1;
    *B(c->r[16] + 4) = (uint8_t)c->r[5];
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 0; f_08823338(c);
    ARG(0) = c->r[2];
    c->r[5] = 1;
    if (ARG(0) != 0) {
        *B(ARG(0) + 90) = 1;
        c->r[5] = *W(c->r[16] + 20);
        c->r[6] = 0x60;
        *W(ARG(0) + 8) = c->r[5];
        *W(ARG(0) + 108) = 0;
        *H(ARG(0) + 26) = 0x60;
    }
    ARG(0) = c->r[16]; f_088231C8(c);
    frame_s0_out_tails447(c);
}

/* (obj): +9, +12, +13 cleared, +24 = 5, +148 = 3; at (239, 29) with +84 = 0x6F when its +82 is 3, else
 * at (330, 29) with +84 = 0x70. */
SFA_FUNC(08884BC0, set_up_by_82_3) {
    *B(ARG(0) + 9) = 0;
    *B(ARG(0) + 12) = 0;
    *B(ARG(0) + 13) = 0;
    ARG(2) = (uint32_t)S16(ARG(0) + 82);
    *H(ARG(0) + 24) = 5;
    int three = ARG(2) == 3;
    ARG(2) = 0x70;
    if (three) { ARG(2) = 0x6F; ARG(3) = 0xEF; }
    else ARG(3) = 0x14A;
    *H(ARG(0) + 84) = (uint16_t)ARG(2);
    *H(ARG(0) + 18) = (uint16_t)ARG(3);
    *H(ARG(0) + 22) = 0x1D;
    *W(ARG(0) + 148) = 3;
}

/* (obj): +0 = 2, +136 = 1; when its list's (+296) +1 is clear, +136 = -1 and +116 cleared; else, when
 * the +14 of its +224 differs from +116, +0 = 1, and when its +123 is set +0 = 2, +123 cleared and +116
 * takes that +14. */
SFA_FUNC(08885874, follow_224_14) {
    *B(ARG(0)) = 2;
    ARG(1) = 1;
    ARG(3) = *W(ARG(0) + 296);
    *B(ARG(0) + 136) = 1;
    ARG(1) = *B(ARG(3) + 1);
    int set = ARG(1) != 0;
    ARG(1) = 0xFFFFFFFFu;
    if (!set) { *B(ARG(0) + 136) = 0xFF; *B(ARG(0) + 116) = 0; return; }
    ARG(1) = *W(ARG(0) + 224);
    ARG(3) = *B(ARG(0) + 116);
    c->r[8] = *B(ARG(1) + 14);
    int same = c->r[8] == ARG(3);
    if (same) return;
    c->r[8] = (uint32_t)S8(ARG(0) + 123);
    *B(ARG(0)) = 1;
    if (c->r[8] == 0) return;
    *B(ARG(0)) = 2;
    *B(ARG(0) + 123) = 0;
    ARG(1) = *B(ARG(1) + 14);
    *B(ARG(0) + 116) = (uint8_t)ARG(1);
}



void f_088215C4(Cpu *c);
void f_088219B0(Cpu *c);

static void frame_s0_out_tails448(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj, rec): at +5 = 0, once the rec's +2 has reached its +120, +5 = 1 and y (+22) from +114; then
 * 0x088219B0 and 0x088215C4 (0x20 frame). */
SFA_FUNC(089CD9BC, reached_120_y_114_then_two) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 5);
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) == 0) {
        c->r[6] = *B(c->r[16] + 120);
        c->r[5] = (uint32_t)S16(c->r[5] + 2);
        c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
        ARG(0) += 1;
        if (c->r[5] == 0) {
            c->r[5] = (uint32_t)S16(c->r[16] + 114);
            *B(c->r[16] + 5) = (uint8_t)ARG(0);
            *H(c->r[16] + 22) = (uint16_t)c->r[5];
        }
    }
    ARG(0) = c->r[16]; f_088219B0(c);
    ARG(0) = c->r[16]; f_088215C4(c);
    frame_s0_out_tails448(c);
}

/* (obj, rec): when the rec's +2 has reached the obj's +120, +5 one up, +96 and +104 scaled up by 256,
 * +108 and +100 cleared and +78 = 1. */
SFA_FUNC(089CF4CC, reached_120_scale_speeds) {
    ARG(2) = *B(ARG(0) + 120);
    ARG(1) = (uint32_t)S16(ARG(1) + 2);
    ARG(1) = (int32_t)ARG(1) < (int32_t)ARG(2);
    if (ARG(1) != 0) return;
    ARG(1) = *B(ARG(0) + 5);
    ARG(2) = *W(ARG(0) + 96);
    ARG(1) += 1;
    ARG(3) = *W(ARG(0) + 104);
    *B(ARG(0) + 5) = (uint8_t)ARG(1);
    ARG(1) = ARG(2) << 8;
    *W(ARG(0) + 96) = ARG(1);
    ARG(1) = ARG(3) << 8;
    *W(ARG(0) + 104) = ARG(1);
    *W(ARG(0) + 108) = 0;
    *W(ARG(0) + 100) = 0;
    *B(ARG(0) + 78) = 1;
}



/* (obj): step (+4) one up and set up: shown (+1 = 1), +148 = 3, +86 = 0x21, +164 = 0, +24 = 6, +9 = 3,
 * +13, +12, +38, +11 cleared, +14 = 2, +84 = 1. */
SFA_FUNC(08844C14, next_set_up_86_21) {
    ARG(1) = *B(ARG(0) + 4);
    ARG(1) += 1;
    *B(ARG(0) + 4) = (uint8_t)ARG(1);
    *B(ARG(0) + 1) = 1;
    *W(ARG(0) + 148) = 3;
    *H(ARG(0) + 86) = 0x21;
    *W(ARG(0) + 164) = 0;
    *H(ARG(0) + 24) = 6;
    *B(ARG(0) + 9) = 3;
    *B(ARG(0) + 13) = 0;
    *B(ARG(0) + 12) = 0;
    *H(ARG(0) + 38) = 0;
    *B(ARG(0) + 11) = 0;
    *B(ARG(0) + 14) = 2;
    *H(ARG(0) + 84) = 1;
}



static void tail_s0_s1_tails450(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* The end of a routine with the object in s0 and its owner in s1 (s0, s1 kept, 0x20 frame): +5 = a1 + 1
 * once a0 reaches the object's +120; the owner's +162 and +166 from the record at 0x092E88A0 (+18, +22),
 * and +10 and +314 from its +162. */
SFA_FUNC(089CE748, tail_follow_88a0) {
    c->r[6] = *B(c->r[16] + 120);
    ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[6];
    int below = ARG(0) != 0;
    ARG(0) = 0x092F0000u;
    if (!below) {
        ARG(0) = c->r[5] + 1;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
        ARG(0) = 0x092F0000u;
    }
    ARG(0) = 0x092E88A0u;
    c->r[5] = (uint32_t)S16(ARG(0) + 18);
    ARG(0) = (uint32_t)S16(ARG(0) + 22);
    *H(c->r[17] + 162) = (uint16_t)c->r[5];
    *H(c->r[17] + 166) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)S16(c->r[17] + 162);
    *H(c->r[17] + 10) = (uint16_t)ARG(0);
    *H(c->r[17] + 314) = (uint16_t)ARG(0);
    tail_s0_s1_tails450(c);
}



void f_08821368(Cpu *c);
void f_088215C4(Cpu *c);
void f_088219B0(Cpu *c);
void f_08861674(Cpu *c);
void f_0886CA2C(Cpu *c);

static void frame_s0_out_tails451(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x0886CA2C (fighter, +194); +7 = 3 when its +193 is set and +194 is 1; then 0x08861674
 * (fighter, +194 + 0xF when +193 is set, else + 0xC) (0x20 frame). */
SFA_FUNC(0897B680, ca2c_1674_by_193) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    f_0886CA2C(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 193);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    if (ARG(0) != 0) {
        c->r[6] = 1;
        int one = c->r[5] == 1;
        c->r[6] = ARG(0);
        if (one) { c->r[6] = 3; *B(c->r[16] + 7) = 3; c->r[6] = ARG(0); }
    } else c->r[6] = ARG(0);
    ARG(0) = (c->r[5] + 0xC) & 0xFFFF;
    if (c->r[6] != 0) ARG(0) = (c->r[5] + 0xF) & 0xFFFF;
    c->r[5] = ARG(0);
    ARG(0) = c->r[16]; f_08861674(c);
    frame_s0_out_tails451(c);
}

/* (obj, rec): while its +5 is clear, +5 = 1 once the rec's +2 is no less than its +119; after that,
 * 0x088219B0 and 0x088215C4 unless bit 7 of its +75 is set, which sets its step (+4) to 2 (0x20 frame). */
SFA_FUNC(089CDA24, wait_119_then_show_by_75) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 5);
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) == 0) {
        c->r[6] = *B(c->r[16] + 119);
        c->r[5] = (uint32_t)S16(c->r[5] + 2);
        c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
        ARG(0) += 1;
        if (c->r[5] == 0) *B(c->r[16] + 5) = (uint8_t)ARG(0);
    } else {
        ARG(0) = (uint32_t)S8(c->r[16] + 75);
        int shown = (int32_t)ARG(0) >= 0;
        ARG(0) = 2;
        if (shown) {
            ARG(0) = c->r[16]; f_088219B0(c);
            ARG(0) = c->r[16]; f_088215C4(c);
        } else *B(c->r[16] + 4) = 2;
    }
    frame_s0_out_tails451(c);
}

/* (obj): a jitter: when +96 is set, x (+18) by it and it is cleared; otherwise one time in 64 (by
 * 0x08821368) x one right and +96 = -1 to bring it back; then 0x088215C4 (0x20 frame). */
SFA_FUNC(089CE848, jitter_x_96) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *W(c->r[16] + 96);
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) != 0) {
        c->r[5] = (uint32_t)S16(c->r[16] + 18);
        *W(c->r[16] + 96) = 0;
        ARG(0) = c->r[5] + ARG(0);
        *H(c->r[16] + 18) = (uint16_t)ARG(0);
    } else {
        f_08821368(c);
        ARG(0) = c->r[2] & 0x3F;
        if (ARG(0) == 0) {
            ARG(0) = (uint32_t)S16(c->r[16] + 18);
            c->r[5] = 0xFFFFFFFFu;
            *W(c->r[16] + 96) = 0xFFFFFFFFu;
            ARG(0) += 1;
            *H(c->r[16] + 18) = (uint16_t)ARG(0);
        }
    }
    ARG(0) = c->r[16]; f_088215C4(c);
    frame_s0_out_tails451(c);
}



void f_08821424(Cpu *c);
void f_0886D678(Cpu *c);

static void frame_out_tails452(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails452(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): step (+4) one up and its picture set: +1 = 1, +148 = 3, +86 = 0x21, +164 cleared, +24 = 6,
 * +9, +14, +11 cleared, +12 = 1, +13 = 15, +84 = 0x57, at (0x38, 0x50). */
SFA_FUNC(08844B20, set_picture_57_at_38_50) {
    ARG(1) = *B(ARG(0) + 4) + 1u;
    *B(ARG(0) + 4) = (uint8_t)ARG(1);
    *B(ARG(0) + 1) = 1;
    *W(ARG(0) + 148) = 3;
    *H(ARG(0) + 86) = 0x21;
    *W(ARG(0) + 164) = 0;
    *H(ARG(0) + 24) = 6;
    *B(ARG(0) + 9) = 0;
    *B(ARG(0) + 14) = 0;
    *B(ARG(0) + 11) = 0;
    *B(ARG(0) + 12) = 1;
    *B(ARG(0) + 13) = 0xF;
    *H(ARG(0) + 84) = 0x57;
    *H(ARG(0) + 18) = 0x38;
    *H(ARG(0) + 22) = 0x50;
}

/* (obj): 0x08821424 when the half-word at 0x08E75916 is set, the one at 0x08E75918 is 2 and the
 * player record's (0x09525DA0) +47 is below (its +44 - 1, no less than 0) / 6, when that is above
 * zero (0x20 frame). */
SFA_FUNC(088851BC, show_by_record_44_47) {
    c->r[29] -= 0x20;
    ARG(1) = 0x08E75910u;
    ARG(2) = *H(ARG(1) + 6);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(2) != 0) {
        ARG(1) = *H(ARG(1) + 8);
        ARG(2) = 2;
        int other = ARG(1) != 2;
        ARG(2) = 0x09520000u;
        if (!other) {
            ARG(2) += 0x5DA0;
            ARG(1) = (uint32_t)S8(ARG(2) + 44) - 1;
            if ((int32_t)ARG(1) < 0) ARG(1) = 0;
            ARG(3) = 6;
            DIV(c, ARG(1), ARG(3));
            ARG(1) = c->lo;
            if ((int32_t)ARG(1) > 0) {
                ARG(2) = (uint32_t)S8(ARG(2) + 47);
                ARG(1) = (int32_t)ARG(2) < (int32_t)ARG(1);
                if (ARG(1) != 0) { f_08821424(c); }
            }
        }
    }
    frame_out_tails452(c);
}

/* (fighter): 0x0886D678; then when its +77 is set, +7 one up, +82 = 14 and its speeds set (+96
 * 0x70000, +104 -0x7000, the other way facing left) (0x20 frame). */
SFA_FUNC(0897B86C, d678_if_77_slide_70000) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_0886D678(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7) + 1u;
        c->r[5] = 0xE;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = *B(c->r[16] + 11);
        *H(c->r[16] + 82) = 0xE;
        if (ARG(0) != 0) {
            ARG(0) = 0x70000; c->r[5] = 0xFFFF9000u;
            *W(c->r[16] + 96) = 0x70000; *W(c->r[16] + 104) = 0xFFFF9000u;
        } else {
            ARG(0) = 0xFFF90000u; c->r[5] = 0x7000;
            *W(c->r[16] + 96) = 0xFFF90000u; *W(c->r[16] + 104) = 0x7000;
        }
    }
    frame_s0_out_tails452(c);
}



void f_08821424(Cpu *c);
void f_08861848(Cpu *c);
void f_0886469C(Cpu *c);

static void frame_out_tails453(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

/* (obj): its colour (+161..+163) 0x80 while the bytes at 0x08E75986 and 0x0951CE41 are both set, else
 * 0xFF; then 0x08821424 (0x20 frame). */
SFA_FUNC(08841CE8, colour_by_5986_ce41) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(0x08E75910u + 118);
    *W(c->r[29] + 16) = c->r[31];
    int set = ARG(1) != 0;
    ARG(1) = 0x09520000u;
    if (set) {
        ARG(1) -= 0x31D8;
        ARG(1) = (uint32_t)S8(ARG(1) + 25);
        set = ARG(1) != 0;
        ARG(1) = 0x80;
    }
    if (!set) ARG(1) = 0xFF;
    *B(ARG(0) + 163) = (uint8_t)ARG(1);
    *B(ARG(0) + 162) = (uint8_t)ARG(1);
    *B(ARG(0) + 161) = (uint8_t)ARG(1);
    f_08821424(c);
    frame_out_tails453(c);
}

/* (fighter): 0x0886469C when bit 7 of its +75 is set; else, unless its +77 is set, x (+16) by +96 its
 * way (+11) and +96 by +104 (both cleared once it is no longer above zero); then 0x08861848 (0x20
 * frame). */
SFA_FUNC(08905CD8, by_75_469c_or_slow_slide) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)ARG(1) < 0) { f_0886469C(c); frame_out_tails453(c); return; }
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    if (ARG(1) == 0) {
        ARG(2) = *W(ARG(0) + 96);
        ARG(3) = *B(ARG(0) + 11);
        ARG(1) = ARG(2);
        if (ARG(3) == 0) ARG(1) = 0 - ARG(2);
        ARG(3) = *W(ARG(0) + 16);
        c->r[8] = *W(ARG(0) + 104);
        ARG(1) = ARG(3) + ARG(1);
        *W(ARG(0) + 16) = ARG(1);
        ARG(1) = ARG(2) + c->r[8];
        *W(ARG(0) + 96) = ARG(1);
        if ((int32_t)ARG(1) <= 0) {
            *W(ARG(0) + 104) = 0;
            *W(ARG(0) + 96) = 0;
        }
    }
    f_08861848(c);
    frame_out_tails453(c);
}



void f_08821424(Cpu *c);
void f_08869FEC(Cpu *c);
void f_089E0324(Cpu *c);

static void frame_out_tails454(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails454(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails454(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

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
    tail_s0_s1_tails454(c);
}

/* (fighter): v0 = 1 when 0x08869FEC says so; else 1 when its buttons (+760 | +762) hold any of 0x70
 * above 0x20 with one of 0x30 among them, otherwise 0 (0x20 frame). */
SFA_FUNC(0897B72C, by_9fec_or_buttons_70) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08869FEC(c);
    if (c->r[2] != 0) { c->r[2] = 1; frame_s0_out_tails454(c); return; }
    ARG(0) = *H(c->r[16] + 760);
    c->r[5] = *H(c->r[16] + 762);
    ARG(0) |= c->r[5];
    c->r[16] = ARG(0) & 0xFFFF & 0x70;
    c->r[2] = 0;
    if (c->r[16] != 0) {
        ARG(0) = (int32_t)c->r[16] < 33;
        c->r[2] = 0;
        if (ARG(0) == 0) {
            c->r[2] = c->r[16] & 0x30;
            c->r[2] = 0 < c->r[2];
        }
    }
    frame_s0_out_tails454(c);
}

/* (obj): +5 one up; once it reaches 5, the byte at 0x08E7596D = 1, 0x089E0324 (0x12 when its +11 is set,
 * else 1) and its step (+4) = 2 (0x20 frame). */
SFA_FUNC(089CE654, count_5_then_e0324) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 5);
    *W(c->r[29] + 16) = c->r[16];
    c->r[5] += 1;
    c->r[16] = ARG(0);
    c->r[6] = c->r[5] & 0xFF;
    *B(ARG(0) + 5) = (uint8_t)c->r[5];
    ARG(0) = (int32_t)c->r[6] < 5;
    *W(c->r[29] + 20) = c->r[31];
    int early = ARG(0) != 0;
    c->r[5] = 0x08E70000u;
    if (!early) {
        ARG(0) = 1;
        c->r[5] += 0x5910;
        *B(c->r[5] + 93) = 1;
        ARG(0) = *B(c->r[16] + 11);
        if (ARG(0) != 0) { ARG(0) = 0x12; f_089E0324(c); }
        else { ARG(0) = 1; f_089E0324(c); }
        ARG(0) = 2;
        *B(c->r[16] + 4) = 2;
    }
    frame_s0_out_tails454(c);
}

/* (obj): 0x08821424 when the half-word at 0x0951CE2A is 2 and the record's 3 * +26 + +27 is below six
 * times ((+28 - 1) / 6), for +28 at least 7 (0x20 frame). */
SFA_FUNC(08841C6C, show_by_ce28_score) {
    c->r[29] -= 0x20;
    ARG(1) = 0x0951CE28u;
    ARG(3) = *H(ARG(1) + 2);
    ARG(2) = 2;
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(3) == 2) {
        ARG(2) = (uint32_t)S8(ARG(1) + 26);
        ARG(3) = (uint32_t)S8(ARG(1) + 27);
        c->r[8] = ARG(2) + ARG(2);
        ARG(2) += c->r[8];
        ARG(1) = (uint32_t)S8(ARG(1) + 28);
        ARG(2) += ARG(3);
        ARG(3) = (int32_t)ARG(1) < 7;
        ARG(1) -= 1;
        if (ARG(3) == 0) {
            ARG(3) = 6;
            DIV(c, ARG(1), ARG(3));
            ARG(1) = c->lo;
            ARG(3) = ARG(1) + ARG(1);
            ARG(1) += ARG(3);
            ARG(1) += ARG(1);
            ARG(1) = (int32_t)ARG(2) < (int32_t)ARG(1);
            if (ARG(1) != 0) { f_08821424(c); }
        }
    }
    frame_out_tails454(c);
}

SFA_FUNC(08844CA0, step_4_show_by_player) { step_4_show_by_player_at(c, 0x08A13000u, 0x08844CF0u, 0x08844D04u); }



void f_0887CA88(Cpu *c);
void f_0887CAF4(Cpu *c);

static void tail_s0_s1_tails455(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj, fighter): 0x0887CA88 and 0x0887CAF4 (obj, its answer); then +296 the 12-byte entry for its
 * +28's +8 in the fighter's (+416) +16 table, and +256 and +204 the word of +200's table for that
 * entry's first byte (s0, s1 kept, 0x20 frame). */
SFA_FUNC(088857FC, ca88_caf4_set_296_256) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = c->r[5]; f_0887CA88(c);
    ARG(0) = c->r[16]; c->r[5] = c->r[2]; f_0887CAF4(c);
    ARG(0) = *W(c->r[16] + 28);
    c->r[5] = *W(c->r[17] + 416);
    ARG(0) = *H(ARG(0) + 8);
    c->r[6] = ARG(0) + ARG(0);
    c->r[5] = *W(c->r[5] + 16);
    ARG(0) += c->r[6];
    ARG(0) <<= 2;
    ARG(0) = c->r[5] + ARG(0);
    *W(c->r[16] + 296) = ARG(0);
    ARG(0) = *B(ARG(0));
    c->r[5] = *W(c->r[16] + 200);
    ARG(0) = c->r[5] + (ARG(0) << 2);
    *W(c->r[16] + 256) = ARG(0);
    *W(c->r[16] + 204) = ARG(0);
    tail_s0_s1_tails455(c);
}



void f_08821044(Cpu *c);
void f_088215C4(Cpu *c);
void f_08861674(Cpu *c);
void f_08863A50(Cpu *c);
void f_0886CA2C(Cpu *c);

static void frame_out_tails456(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails456(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): first +5 = 1 and +82 = 0x100; after that 0x08821044 and its count at +82 one down, and once
 * below zero +82 = 0x100 and it is placed at (-0x40, 0x80); then 0x088215C4 (0x20 frame). */
SFA_FUNC(089CDB38, f1044_count_82_wrap) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 5);
    *W(c->r[29] + 20) = c->r[31];
    int later = ARG(0) != 0;
    ARG(0) += 1;
    if (!later) {
        c->r[5] = 0x100;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
        *H(c->r[16] + 82) = 0x100;
    } else {
        ARG(0) = c->r[16]; f_08821044(c);
        ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
        c->r[5] = ARG(0) << 16;
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
        ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
        int run = (int32_t)ARG(0) >= 0;
        ARG(0) = 0x100;
        if (!run) {
            *H(c->r[16] + 82) = 0x100;
            ARG(0) = 0xFFC00000u;
            *W(c->r[16] + 16) = 0xFFC00000u;
            ARG(0) = 0x800000;
            *W(c->r[16] + 20) = 0x800000;
        }
    }
    ARG(0) = c->r[16]; f_088215C4(c);
    frame_s0_out_tails456(c);
}

/* (obj): x (+16) and y (+20) by +96 and +100; its count at +82 one down, and at zero +82 = 0x20, x (+18)
 * 0x100 less and y (+22) 0x100 more; then 0x088215C4 (0x20 frame). */
SFA_FUNC(089CEA4C, move_count_82_jump_back) {
    c->r[29] -= 0x20;
    ARG(1) = *W(ARG(0) + 16);
    ARG(2) = *W(ARG(0) + 96);
    ARG(3) = *W(ARG(0) + 20);
    ARG(1) += ARG(2);
    ARG(2) = *W(ARG(0) + 100);
    c->r[8] = (uint32_t)S16(ARG(0) + 82);
    *W(ARG(0) + 16) = ARG(1);
    ARG(1) = ARG(3) + ARG(2);
    ARG(2) = c->r[8] - 1;
    *W(ARG(0) + 20) = ARG(1);
    ARG(1) = (uint32_t)(int32_t)(int16_t)ARG(2);
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = (uint16_t)ARG(2);
    if (ARG(1) == 0) {
        ARG(1) = (uint32_t)S16(ARG(0) + 18);
        ARG(2) = 0x20;
        ARG(3) = (uint32_t)S16(ARG(0) + 22);
        *H(ARG(0) + 82) = 0x20;
        ARG(1) -= 0x100;
        *H(ARG(0) + 18) = (uint16_t)ARG(1);
        ARG(1) = ARG(3) + 0x100;
        *H(ARG(0) + 22) = (uint16_t)ARG(1);
    }
    f_088215C4(c);
    frame_out_tails456(c);
}

/* (fighter): it moves (x +16 by +96, +96 by +104, y +20 by +100, +100 by +108); v0 = 1 once it is
 * falling (+100 below zero) and y (+22, 0x18 more when bit 7 of its +386 is set) is above its floor
 * (+132) (as half-words), else 0. */
SFA_FUNC(089217D4, move_check_falling_to_floor) {
    ARG(1) = *W(ARG(0) + 16);
    ARG(2) = *W(ARG(0) + 96);
    ARG(3) = *W(ARG(0) + 104);
    ARG(1) += ARG(2);
    c->r[8] = *W(ARG(0) + 20);
    *W(ARG(0) + 16) = ARG(1);
    ARG(1) = ARG(2) + ARG(3);
    ARG(2) = *W(ARG(0) + 100);
    *W(ARG(0) + 96) = ARG(1);
    ARG(1) = *W(ARG(0) + 108);
    ARG(3) = c->r[8] + ARG(2);
    *W(ARG(0) + 20) = ARG(3);
    ARG(1) = ARG(2) + ARG(1);
    *W(ARG(0) + 100) = ARG(1);
    if ((int32_t)ARG(1) >= 0) { c->r[2] = 0; return; }
    ARG(2) = (uint32_t)S8(ARG(0) + 386);
    ARG(1) = (uint32_t)S16(ARG(0) + 22);
    if ((int32_t)ARG(2) < 0) ARG(1) = (uint32_t)(int32_t)(int16_t)(ARG(1) + 0x18);
    ARG(0) = (uint32_t)S16(ARG(0) + 132) & 0xFFFF;
    ARG(1) &= 0xFFFF;
    ARG(0) = (int32_t)ARG(1) < (int32_t)ARG(0);
    c->r[2] = ARG(0) != 0 ? 1 : 0;
}

/* (fighter): step 3, +235 = 1, 0x08863A50, 0x0886CA2C (fighter, +194) and 0x08861674 (fighter, +194 +
 * 0x18 when its +78 is set or 0x12, 3 more when its +193 is set) (0x20 frame). */
SFA_FUNC(0892FC10, step_3_3a50_ca2c_1674_d) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 3;
    c->r[5] = 1;
    *B(c->r[16] + 7) = 3;
    *B(c->r[16] + 235) = 1;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; f_08863A50(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; f_0886CA2C(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 78);
    ARG(0) = 0x12;
    if (c->r[5] != 0) ARG(0) = 0x18;
    c->r[6] = (uint32_t)S8(c->r[16] + 193);
    c->r[5] = ARG(0);
    if (c->r[6] != 0) {
        ARG(0) += 3;
        c->r[5] = (uint32_t)(int32_t)(int16_t)ARG(0);
    }
    c->r[6] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16];
    c->r[5] = (c->r[5] + c->r[6]) & 0xFFFF; f_08861674(c);
    frame_s0_out_tails456(c);
}



void f_088215C4(Cpu *c);
void f_088888B4(Cpu *c);

static void frame_out_tails457(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails457(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj, rec): once the rec's +2 reaches its +119, its step (+4) one up; until then the handler a table
 * holds for its +5, called with (obj, rec), then fn (0x20 frame). Three copies. */
static void until_119_step_5_then_at(Cpu *c, uint32_t table, void (*fn)(Cpu *), uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 119);
    c->r[7] = (uint32_t)S16(c->r[5] + 2);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[6] = (int32_t)c->r[7] < (int32_t)c->r[6];
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[5];
    if (c->r[6] == 0) {
        ARG(0) = *B(c->r[16] + 4) + 1u;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
        frame_s0_out_tails457(c);
        return;
    }
    c->r[5] = ARG(0);
    ARG(0) = *B(c->r[16] + 5);
    c->r[6] = table;
    ARG(0) = (ARG(0) << 2) + c->r[6];
    c->r[6] = *W(ARG(0));
    ARG(0) = c->r[16]; c->r[31] = b1; rt_call_indirect(c, c->r[6]);
    ARG(0) = c->r[16]; c->r[31] = b2; fn(c);
    frame_s0_out_tails457(c);
}

/* (obj, rec): once the rec's +2 reaches its +119, the byte at 0x092E124D cleared and its step (+4) =
 * 2; before that, at +5 = 0 the byte set and +5 one up once the rec's +2 reaches its +120; later, the
 * word at 0x092E88DC 0x4000 less while the rec's +308 is clear. */
SFA_FUNC(089CED88, wait_119_120_flags_124d) {
    ARG(2) = (uint32_t)S16(ARG(1) + 2);
    ARG(3) = *B(ARG(0) + 119);
    ARG(3) = (int32_t)ARG(2) < (int32_t)ARG(3);
    if (ARG(3) == 0) {
        ARG(1) = 0x092E1228u;
        *B(ARG(1) + 37) = 0;
        ARG(1) = 2;
        *B(ARG(0) + 4) = 2;
        return;
    }
    ARG(3) = *B(ARG(0) + 5);
    if (ARG(3) != 0) {
        ARG(0) = *W(ARG(1) + 308);
        int set = ARG(0) != 0;
        ARG(0) = 0x092F0000u;
        if (set) return;
        ARG(0) -= 0x7760;
        ARG(1) = *W(ARG(0) + 60) - 0x4000;
        *W(ARG(0) + 60) = ARG(1);
        return;
    }
    ARG(1) = *B(ARG(0) + 120);
    ARG(1) = (int32_t)ARG(2) < (int32_t)ARG(1);
    int early = ARG(1) != 0;
    ARG(2) = 0x092E0000u;
    if (early) return;
    ARG(1) = 1;
    ARG(2) += 0x1228;
    *B(ARG(2) + 37) = 1;
    ARG(1) = *B(ARG(0) + 5) + 1u;
    *B(ARG(0) + 5) = (uint8_t)ARG(1);
}

SFA_FUNC(089CF450, until_119_step_5_633c_15c4) { until_119_step_5_then_at(c, 0x08AB633Cu, f_088215C4, 0x089CF4B4u, 0x089CF4BCu); }

/* (rec): +55 = 7, +56 = 10, +2 cleared, +136 = 0xA0, +12, +24, +14 cleared, +26 = 12, +36..+39 and
 * +48..+51 cleared, +42..+45 = 0xFF, then 0x088888B4 (0x20 frame). */
SFA_FUNC(088887AC, reset_rec_88b4) {
    c->r[29] -= 0x20;
    ARG(1) = 7;
    ARG(2) = 0xA;
    *B(ARG(0) + 55) = 7;
    *B(ARG(0) + 56) = 0xA;
    ARG(1) = 0xA0;
    *B(ARG(0) + 2) = 0;
    *B(ARG(0) + 136) = 0xA0;
    *H(ARG(0) + 12) = 0;
    *H(ARG(0) + 24) = 0;
    ARG(1) = 0xC;
    *H(ARG(0) + 14) = 0;
    *H(ARG(0) + 26) = 0xC;
    for (int k = 39; k >= 36; k--) *B(ARG(0) + k) = 0;
    ARG(1) = 0xFF;
    for (int k = 45; k >= 42; k--) *B(ARG(0) + k) = 0xFF;
    for (int k = 51; k >= 49; k--) *B(ARG(0) + k) = 0;
    *W(c->r[29] + 16) = c->r[31];
    *B(ARG(0) + 48) = 0; f_088888B4(c);
    frame_out_tails457(c);
}



void f_08822EAC(Cpu *c);

/* (owner, _, kind, b78): a new object 0x08822EAC (5) of the kind (+9) with the owner's +14, +18, +22,
 * +11 and +24, +78 = b78 and +12 cleared (s0..s2 kept, 0x20 frame). */
SFA_FUNC(0887E5E4, spawn_5_from_owner) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[18];
    c->r[16] = ARG(0);
    c->r[5] &= 0xFF;
    c->r[18] = c->r[6] & 0xFF;
    c->r[17] = c->r[7] & 0xFF;
    *W(c->r[29] + 28) = c->r[31];
    ARG(0) = 5; f_08822EAC(c);
    if (c->r[2] != 0) {
        ARG(0) = *B(c->r[16] + 14);
        *B(c->r[2] + 9) = (uint8_t)c->r[18];
        *B(c->r[2] + 14) = (uint8_t)ARG(0);
        *B(c->r[2] + 78) = (uint8_t)c->r[17];
        ARG(0) = (uint32_t)S16(c->r[16] + 18);
        *H(c->r[2] + 18) = (uint16_t)ARG(0);
        ARG(0) = (uint32_t)S16(c->r[16] + 22);
        *H(c->r[2] + 22) = (uint16_t)ARG(0);
        ARG(0) = *B(c->r[16] + 11);
        *B(c->r[2] + 11) = (uint8_t)ARG(0);
        ARG(0) = *H(c->r[16] + 24);
        *B(c->r[2] + 12) = 0;
        *H(c->r[2] + 24) = (uint16_t)ARG(0);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}



void f_0880A6CC(Cpu *c);

/* (menu): +93 = 1 and the three 4-byte rows at 0x08B0263C, 0x08B02640, 0x08B02644 copied to +36, +42,
 * +48 (leaf). */
SFA_FUNC(08843034, copy_three_rows_263c) {
    ARG(1) = 1;
    *B(ARG(0) + 93) = 1;
    ARG(1) = 0x08B00000u;
    ARG(2) = *B(ARG(1) + 9788);
    ARG(3) = 0x08B00000u;
    *B(ARG(0) + 36) = (uint8_t)ARG(2);
    ARG(2) = *B(ARG(3) + 9792);
    c->r[8] = 0x08B00000u;
    *B(ARG(0) + 42) = (uint8_t)ARG(2);
    ARG(2) = *B(c->r[8] + 9796);
    ARG(1) += 0x263C;
    *B(ARG(0) + 48) = (uint8_t)ARG(2);
    ARG(3) += 0x2640;
    c->r[8] += 0x2644;
    for (int k = 1; k < 4; k++) {
        ARG(2) = *B(ARG(1) + k);
        *B(ARG(0) + 36 + k) = (uint8_t)ARG(2);
        ARG(2) = *B(ARG(3) + k);
        *B(ARG(0) + 42 + k) = (uint8_t)ARG(2);
        ARG(2) = *B(c->r[8] + k);
        *B(ARG(0) + 48 + k) = (uint8_t)ARG(2);
    }
    ARG(2) = *B(c->r[8] + 2);
    ARG(1) = *B(c->r[8] + 3);
}

/* (obj): 0x0880A6CC (the word for its +3 at 0x08A2522C, 3, x +18, y +22, 3), then (0x089FEF28, 2, 0x60,
 * 0x20, 0xB), (0x089FEF38, 3, 0x60, 0x3C, 6) and (0x089FEF3C, 3, 0x108, 0x3C, 1) (0x30 frame). */
SFA_FUNC(08884098, draw_by_3_and_three_a6cc) {
    c->r[29] -= 0x30;
    ARG(1) = *B(ARG(0) + 3);
    ARG(2) = 0x08A25238u;
    ARG(1) <<= 2;
    ARG(1) += ARG(2);
    ARG(2) = (uint32_t)S16(ARG(0) + 18);
    ARG(3) = (uint32_t)S16(ARG(0) + 22);
    ARG(0) = *W(ARG(1) - 12);
    ARG(1) = 3;
    *W(c->r[29] + 32) = c->r[31];
    c->r[8] = 3; f_0880A6CC(c);
    ARG(1) = 2; ARG(2) = 0x60; ARG(3) = 0x20; c->r[8] = 0xB;
    ARG(0) = 0x089FEF28u; f_0880A6CC(c);
    ARG(1) = 3; ARG(2) = 0x60; ARG(3) = 0x3C; c->r[8] = 6;
    ARG(0) = 0x089FEF38u; f_0880A6CC(c);
    ARG(1) = 3; ARG(2) = 0x108; ARG(3) = 0x3C; c->r[8] = 1;
    ARG(0) = 0x089FEF3Cu; f_0880A6CC(c);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}



void f_088215C4(Cpu *c);
void f_088219B0(Cpu *c);
void f_0882324C(Cpu *c);
void f_08861848(Cpu *c);
void f_0886469C(Cpu *c);
void f_0897B4FC(Cpu *c);
void f_089CEFC8(Cpu *c);

static void frame_out_tails461(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails461(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): when its +77 is set, +77 cleared, the words at 0x08B03FB4 set to (0x11, 0x55, 0) and
 * 0x0897B4FC (fighter, 0x11, 0x55, 0); then when bit 7 of its +75 is set, facing (+11) from +697 and
 * 0x0886469C, else 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(0897B9AC, if_77_b4fc_by_75_469c) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        *B(c->r[16] + 77) = 0;
        ARG(0) = 0x11;
        c->r[5] = 0x08B00000u;
        *W(c->r[5] + 16308) = 0x11;
        c->r[6] = 0x55;
        ARG(0) = 0x08B00000u;
        *W(ARG(0) + 16312) = 0x55;
        *W(ARG(0) + 16316) = 0;
        c->r[5] = 0x11;
        c->r[6] = 0x55;
        ARG(0) = c->r[16];
        c->r[7] = 0; f_0897B4FC(c);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 75) & 0x80;
    if (ARG(0) != 0) {
        c->r[5] = (uint32_t)S8(c->r[16] + 697);
        ARG(0) = c->r[16];
        *B(c->r[16] + 11) = (uint8_t)c->r[5]; f_0886469C(c);
    } else {
        ARG(0) = c->r[16]; f_08861848(c);
    }
    frame_s0_out_tails461(c);
}

/* (obj, rec): at its first step (+5) and once the rec's +2 reaches its +120, step 1, +88 = -+100 and
 * 0x089CEFC8; later 0x089CEFC8 each time; then 0x088219B0 and 0x088215C4 (s0 kept, 0x20 frame). */
SFA_FUNC(089CE5AC, by_120_start_efc8_19b0) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 5);
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) != 0) {
        ARG(0) = c->r[16]; f_089CEFC8(c);
        ARG(0) = c->r[16]; f_088219B0(c);
    } else {
        c->r[6] = *B(c->r[16] + 120) & 0xFF;
        c->r[5] = (uint32_t)S16(c->r[5] + 2);
        c->r[6] <<= 16;
        c->r[6] = (uint32_t)((int32_t)c->r[6] >> 16);
        c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
        ARG(0) += 1;
        if (c->r[5] != 0) {
            ARG(0) = c->r[16]; f_088219B0(c);
        } else {
            c->r[5] = *W(c->r[16] + 100);
            *B(c->r[16] + 5) = (uint8_t)ARG(0);
            ARG(0) = 0 - c->r[5];
            c->r[5] = c->r[16] + 0x58;
            *W(c->r[5]) = ARG(0);
            ARG(0) = c->r[16]; f_089CEFC8(c);
            ARG(0) = c->r[16]; f_088219B0(c);
        }
    }
    ARG(0) = c->r[16]; f_088215C4(c);
    frame_s0_out_tails461(c);
}

/* (entry, info): +9, +12, +13 cleared, +24 = 5, +148 = 3; placed at (0x38, 0x2F) with +84 the half for
 * the byte at 0x08E75940 at 0x08A12B54, or with the byte at 0x08E75986 set at (0x10, 0x2F) with +84 =
 * 0x63 (it is 1) or 0x5C (leaf). */
SFA_FUNC(08841954, place_entry_by_5986) {
    ARG(1) = 5;
    *B(ARG(0) + 9) = 0;
    *H(ARG(0) + 24) = 5;
    *B(ARG(0) + 12) = 0;
    ARG(1) = 3;
    *B(ARG(0) + 13) = 0;
    ARG(2) = 0x08E75910u;
    *W(ARG(0) + 148) = 3;
    ARG(3) = (uint32_t)S8(ARG(2) + 118);
    ARG(1) = 0x2F;
    if (ARG(3) != 0) {
        *H(ARG(0) + 18) = 0x10;
        *H(ARG(0) + 22) = 0x2F;
        ARG(1) = (uint32_t)S8(ARG(2) + 118);
        ARG(2) = 1;
        int other = ARG(1) != ARG(2);
        ARG(1) = other ? 0x5C : 0x63;
        *H(ARG(0) + 84) = (uint16_t)ARG(1);
        return;
    }
    *H(ARG(0) + 18) = 0x38;
    *H(ARG(0) + 22) = 0x2F;
    ARG(1) = (uint32_t)S8(ARG(2) + 48);
    ARG(2) = 0x08A12B54u;
    ARG(1) += ARG(1);
    ARG(1) += ARG(2);
    ARG(1) = *H(ARG(1));
    *H(ARG(0) + 84) = (uint16_t)ARG(1);
}

/* (obj): +1 cleared; in mode 2 (the half at 0x08E75916) with the half at 0x08E75914 set and the record
 * for its +78 at 0x09524AF0 (0x354 apart) set, +1 = 1 and placed 0x58 right of its owner (+88);
 * 0x0882324C (obj) when the half at 0x08E75914 is clear (0x20 frame). */
SFA_FUNC(088D0854, by_mode_place_or_324c) {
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
            ARG(1) = (uint32_t)S16(c->r[8] + 18) + 0x58;
            *H(ARG(0) + 18) = (uint16_t)ARG(1);
            ARG(1) = (uint32_t)S16(c->r[8] + 22);
            *H(ARG(0) + 22) = (uint16_t)ARG(1);
            ARG(1) = *H(ARG(2) + 4);
        }
    }
    if (ARG(1) == 0) { f_0882324C(c); }
    frame_out_tails461(c);
}



void f_0880A6CC(Cpu *c);
void f_088215C4(Cpu *c);
void f_08861848(Cpu *c);
void f_08881F70(Cpu *c);

static void frame_out_tails462(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails462(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): x (+16) by +96, +96 by +104 and its count at +82 one down (below zero +7 one up and +74 = 1);
 * then 0x08881F70 when bits 0..1 of the byte at 0x08E7594B are set, and 0x08861848 (s0 kept, 0x20
 * frame). */
SFA_FUNC(0897B8DC, slide_count_82_1f70_1848) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *W(c->r[16] + 16);
    c->r[5] = *W(c->r[16] + 96);
    c->r[6] = *W(c->r[16] + 104);
    ARG(0) += c->r[5];
    c->r[7] = (uint32_t)S16(c->r[16] + 82);
    *W(c->r[16] + 16) = ARG(0);
    ARG(0) = c->r[5] + c->r[6];
    c->r[5] = c->r[7] - 1;
    *W(c->r[16] + 96) = ARG(0);
    ARG(0) = c->r[5] << 16;
    *H(c->r[16] + 82) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)((int32_t)ARG(0) >> 16);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = 0x08E75910u;
    if ((int32_t)c->r[5] < 0) {
        c->r[5] = *B(c->r[16] + 7);
        c->r[6] = 1;
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        *B(c->r[16] + 74) = 1;
    }
    ARG(0) = (uint32_t)S8(ARG(0) + 59) & 3;
    if (ARG(0) != 0) { ARG(0) = c->r[16]; f_08881F70(c); }
    ARG(0) = c->r[16]; f_08861848(c);
    frame_s0_out_tails462(c);
}

/* (obj, rec): at its first step (+5), once the rec's +2 reaches its +120, step 1, +82 its +13 and +13
 * its +138; at its second, once the rec's +2 reaches its +80, step 2 and +13 its +82; then 0x088215C4
 * (0x20 frame). */
SFA_FUNC(089CDD88, by_120_80_swap_13_82) {
    c->r[29] -= 0x20;
    ARG(2) = *B(ARG(0) + 5);
    *W(c->r[29] + 16) = c->r[31];
    int later = ARG(2) != 0;
    ARG(3) = 1;
    if (!later) {
        ARG(3) = *B(ARG(0) + 120) & 0xFF;
        ARG(1) = (uint32_t)S16(ARG(1) + 2);
        ARG(3) <<= 16;
        ARG(3) = (uint32_t)((int32_t)ARG(3) >> 16);
        ARG(1) = (int32_t)ARG(1) < (int32_t)ARG(3);
        if (ARG(1) == 0) {
            ARG(1) = *B(ARG(0) + 13);
            ARG(2) += 1;
            *B(ARG(0) + 5) = (uint8_t)ARG(2);
            ARG(1) &= 0xFF;
            ARG(2) = (uint32_t)S8(ARG(0) + 138);
            *H(ARG(0) + 82) = (uint16_t)ARG(1);
            *B(ARG(0) + 13) = (uint8_t)ARG(2);
        }
    } else if (ARG(2) == ARG(3)) {
        ARG(3) = (uint32_t)S8(ARG(0) + 80);
        ARG(1) = (uint32_t)S16(ARG(1) + 2);
        ARG(3) <<= 24;
        ARG(3) = (uint32_t)((int32_t)ARG(3) >> 24);
        ARG(1) = (int32_t)ARG(1) < (int32_t)ARG(3);
        int before = ARG(1) != 0;
        ARG(1) = ARG(2) + 1;
        if (!before) {
            ARG(2) = (uint32_t)S16(ARG(0) + 82);
            *B(ARG(0) + 5) = (uint8_t)ARG(1);
            *B(ARG(0) + 13) = (uint8_t)ARG(2);
        }
    }
    f_088215C4(c);
    frame_out_tails462(c);
}

/* (): five 0x0880A6CC lines: (0x089FEEE8, 0, 0xA8, 0x78, 10), (0x089FEEF4, 0, 0xA8, 0x90, 10),
 * (0x089FEEFC, 0, 0x148, 0x90, 10), (0x08A251A0, 1, 0x100, 0x70, 10), (0x08A251AB, 1, 0x108, 0x88, 10)
 * (0x30 frame). */
SFA_FUNC(08883E10, draw_five_a6cc_lines) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 32) = c->r[31];
    static const uint32_t s[5] = { 0x089FEEE8u, 0x089FEEF4u, 0x089FEEFCu, 0x08A251A0u, 0x08A251ABu };
    static const uint32_t m[5] = { 0, 0, 0, 1, 1 };
    static const uint32_t x[5] = { 0xA8, 0xA8, 0x148, 0x100, 0x108 };
    static const uint32_t y[5] = { 0x78, 0x90, 0x90, 0x70, 0x88 };
    static const uint32_t b[5] = { 0x08883E34u, 0x08883E50u, 0x08883E6Cu, 0x08883E88u, 0x08883EA4u };
    for (int k = 0; k < 5; k++) {
        ARG(1) = m[k];
        ARG(2) = x[k];
        ARG(3) = y[k];
        c->r[8] = 0xA;
        ARG(0) = s[k]; c->r[31] = b[k]; f_0880A6CC(c);
    }
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

/* (obj): +4 one up, +1 = 1, +14 = 2, +9 and +11 cleared, +24 = 6, +12 = 1, +13 = 3, +86 = 0x12, +84 =
 * 0x51 + the byte at 0x08ACCB10 for +1 of its owner's (+88) record for +78 at 0x09524AF0 (0x354 apart),
 * +148 = 3 (leaf). */
SFA_FUNC(088D053C, start_label_by_owner_record) {
    ARG(1) = *W(ARG(0) + 88);
    ARG(2) = 0x354;
    ARG(1) = (uint32_t)S8(ARG(1) + 78);
    ARG(3) = *B(ARG(0) + 4);
    { int64_t m = (int64_t)(int32_t)ARG(1) * (int32_t)ARG(2); c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32); }
    ARG(1) = ARG(3) + 1;
    ARG(2) = 1;
    *B(ARG(0) + 4) = (uint8_t)ARG(1);
    ARG(1) = 2;
    *B(ARG(0) + 1) = 1;
    *B(ARG(0) + 14) = 2;
    ARG(1) = 6;
    *B(ARG(0) + 9) = 0;
    *H(ARG(0) + 24) = 6;
    ARG(1) = 1;
    *B(ARG(0) + 11) = 0;
    ARG(2) = 3;
    *B(ARG(0) + 12) = 1;
    ARG(1) = 0x12;
    *B(ARG(0) + 13) = 3;
    *H(ARG(0) + 86) = 0x12;
    ARG(1) = 0x09524AF0u;
    ARG(2) = c->lo;
    ARG(1) = ARG(2) + ARG(1);
    ARG(1) = (uint32_t)S8(ARG(1) + 1);
    ARG(2) = 0x08ACCB10u;
    ARG(1) += ARG(2);
    ARG(1) = *B(ARG(1));
    ARG(1) += 0x51;
    *H(ARG(0) + 84) = (uint16_t)ARG(1);
    *W(ARG(0) + 148) = 3;
}



void f_088215C4(Cpu *c);
void f_089CEF04(Cpu *c);

static void frame_out_tails463(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails463(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (menu): once only (+128 clear), +128 and +93 = 1, +2 and +3 cleared, +55 = 7, +56 = 9, +136 = 0x80,
 * +6, +12, +24 cleared, +10 = 0x100, +14 = 0x180, +26 = 0x100 and the rows at +36, +42, +48 cleared
 * (leaf). */
SFA_FUNC(088437A8, menu_open_once_rows_clear) {
    ARG(1) = *B(ARG(0) + 128);
    int done = ARG(1) != 0;
    ARG(1) += 1;
    if (done) return;
    ARG(2) = 1;
    *B(ARG(0) + 128) = (uint8_t)ARG(1);
    *B(ARG(0) + 93) = 1;
    ARG(1) = 7;
    *B(ARG(0) + 2) = 0;
    ARG(2) = 9;
    *B(ARG(0) + 55) = 7;
    ARG(1) = 0x80;
    *B(ARG(0) + 56) = 9;
    *B(ARG(0) + 136) = 0x80;
    *B(ARG(0) + 3) = 0;
    ARG(1) = 0x100;
    *H(ARG(0) + 6) = 0;
    *H(ARG(0) + 10) = 0x100;
    *H(ARG(0) + 12) = 0;
    ARG(2) = 0x180;
    *H(ARG(0) + 24) = 0;
    *H(ARG(0) + 14) = 0x180;
    *H(ARG(0) + 26) = 0x100;
    for (int k = 3; k >= 0; k--) *B(ARG(0) + 36 + k) = 0;
    for (int k = 3; k >= 0; k--) *B(ARG(0) + 42 + k) = 0;
    for (int k = 3; k >= 0; k--) *B(ARG(0) + 48 + k) = 0;
}

/* (obj, rec): at its first step (+5), once the rec's +2 reaches its +120, step 1 and +78 cleared; at its
 * second, y (+20) by +100 and with bit 1 of +78 step 2, +100 and +108 from +96 and +104 and +88 = -+96;
 * then 0x088215C4 (0x20 frame). */
SFA_FUNC(089CE00C, by_120_start_then_rise) {
    c->r[29] -= 0x20;
    ARG(2) = *B(ARG(0) + 5);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(2) == 0) {
        ARG(3) = *B(ARG(0) + 120) & 0xFF;
        ARG(1) = (uint32_t)S16(ARG(1) + 2);
        ARG(3) <<= 16;
        ARG(3) = (uint32_t)((int32_t)ARG(3) >> 16);
        ARG(1) = (int32_t)ARG(1) < (int32_t)ARG(3);
        int before = ARG(1) != 0;
        ARG(1) = ARG(2) + 1;
        if (!before) {
            *B(ARG(0) + 5) = (uint8_t)ARG(1);
            *B(ARG(0) + 78) = 0;
        }
    } else {
        ARG(1) = 1;
        if (ARG(2) == ARG(1)) {
            ARG(1) = *W(ARG(0) + 20);
            ARG(3) = *W(ARG(0) + 100);
            c->r[8] = (uint32_t)S8(ARG(0) + 78);
            ARG(1) += ARG(3);
            *W(ARG(0) + 20) = ARG(1);
            ARG(1) = c->r[8] & 2;
            int clear = ARG(1) == 0;
            ARG(1) = ARG(2) + 1;
            if (!clear) {
                ARG(2) = *W(ARG(0) + 96);
                *B(ARG(0) + 5) = (uint8_t)ARG(1);
                ARG(1) = *W(ARG(0) + 104);
                *W(ARG(0) + 100) = ARG(2);
                *W(ARG(0) + 108) = ARG(1);
                ARG(1) = 0 - ARG(2);
                ARG(2) = ARG(0) + 0x58;
                *W(ARG(2)) = ARG(1);
            }
        }
    }
    f_088215C4(c);
    frame_out_tails463(c);
}

/* (obj, rec): at its first step (+5) step 1 and 0x089CEF04 (obj, 0x60); at its second, once the rec's +2
 * reaches its +120, step 2 and +112 = -0x1000; at its third step 3; then 0x088215C4 (s0 kept, 0x20
 * frame). */
SFA_FUNC(089CE430, steps_ef04_by_120_112) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 5);
    *W(c->r[29] + 20) = c->r[31];
    c->r[6] = (int32_t)ARG(0) < 2;
    if (c->r[6] == 0) {
        c->r[5] = (int32_t)ARG(0) < 3;
        int two = c->r[5] != 0;
        ARG(0) += 1;
        if (two) *B(c->r[16] + 5) = (uint8_t)ARG(0);
    } else if ((int32_t)ARG(0) >= 0) {
        if ((int32_t)ARG(0) > 0) {
            c->r[6] = *B(c->r[16] + 120);
            c->r[5] = (uint32_t)S16(c->r[5] + 2);
            c->r[6] &= 0xFF;
            c->r[6] <<= 16;
            c->r[6] = (uint32_t)((int32_t)c->r[6] >> 16);
            c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
            int before = c->r[5] != 0;
            ARG(0) += 1;
            if (!before) {
                c->r[5] = 0xFFFFF000u;
                *B(c->r[16] + 5) = (uint8_t)ARG(0);
                *H(c->r[16] + 112) = 0xF000;
            }
        } else {
            ARG(0) += 1;
            *B(c->r[16] + 5) = (uint8_t)ARG(0);
            ARG(0) = c->r[16];
            c->r[5] = 0x60; f_089CEF04(c);
        }
    }
    ARG(0) = c->r[16]; f_088215C4(c);
    frame_s0_out_tails463(c);
}



void f_0889693C(Cpu *c);

static void frame_out_tails464(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

/* (obj): +82 one up and a shake by its +137 and +138 (turned the other way on even counts) added to the
 * halves at 0x0951F9F6 and 0x0951FA8E and to the y (+22) of the objects at 0x092E88A0 and 0x092E8940. */
SFA_FUNC(089CE39C, shake_by_137_138) {
    ARG(1) = (uint32_t)S16(ARG(0) + 82) + 1;
    ARG(2) = (uint32_t)S8(ARG(0) + 137);
    *H(ARG(0) + 82) = (uint16_t)ARG(1);
    ARG(3) = (uint32_t)S8(ARG(0) + 138);
    ARG(1) = ARG(2) << 24;
    ARG(2) = ARG(3) << 24;
    ARG(3) = (uint32_t)S16(ARG(0) + 82);
    ARG(0) = (uint32_t)((int32_t)ARG(2) >> 24);
    ARG(2) = ARG(3) & 1;
    ARG(1) = (uint32_t)((int32_t)ARG(1) >> 24);
    if (ARG(2) == 0) {
        ARG(1) = (uint32_t)((int32_t)((0 - ARG(1)) << 16) >> 16);
        ARG(0) = (uint32_t)((int32_t)((0 - ARG(0)) << 16) >> 16);
    }
    ARG(2) = 0x0951F950u;
    ARG(3) = (uint32_t)S16(ARG(2) + 166);
    c->r[8] = (uint32_t)S16(ARG(2) + 318);
    ARG(3) += ARG(1);
    c->r[9] = 0x092E88A0u;
    *H(ARG(2) + 166) = (uint16_t)ARG(3);
    ARG(3) = c->r[8] + ARG(0);
    c->r[8] = (uint32_t)S16(c->r[9] + 22);
    *H(ARG(2) + 318) = (uint16_t)ARG(3);
    ARG(2) = 0x092E8940u;
    ARG(3) = (uint32_t)S16(ARG(2) + 22);
    ARG(1) = c->r[8] + ARG(1);
    *H(c->r[9] + 22) = (uint16_t)ARG(1);
    ARG(0) = ARG(3) + ARG(0);
    *H(ARG(2) + 22) = (uint16_t)ARG(0);
}

/* (effect): kind 7 (+55), x (+6) 0xD, y (+10) and +26 the halves for its +98 at 0x08A12D28 (pairs), +12
 * and +24 cleared, +14 = 0xAE, +56 = 1, +136 = 0x60 and the bytes +36..+39, +42..+45, +48..+51 cleared. */
SFA_FUNC(08842950, effect_7_by_98_2d28) {
    ARG(1) = *H(ARG(0) + 98);
    ARG(2) = 7;
    ARG(3) = 0xD;
    *B(ARG(0) + 55) = 7;
    *H(ARG(0) + 6) = 0xD;
    ARG(1) += ARG(1);
    ARG(3) = 0x08A12D28u;
    ARG(2) = *H(ARG(1) + ARG(1) + ARG(3));
    *H(ARG(0) + 12) = 0;
    ARG(1) += 1;
    *H(ARG(0) + 10) = (uint16_t)ARG(2);
    *H(ARG(0) + 24) = 0;
    *H(ARG(0) + 14) = 0xAE;
    ARG(1) = *H(ARG(1) + ARG(1) + ARG(3));
    *H(ARG(0) + 26) = (uint16_t)ARG(1);
    ARG(2) = 1;
    ARG(1) = 0x60;
    *B(ARG(0) + 56) = 1;
    *B(ARG(0) + 136) = 0x60;
    for (int k = 3; k >= 0; k--) {
        *B(ARG(0) + 48 + k) = 0;
        *B(ARG(0) + 42 + k) = 0;
        *B(ARG(0) + 36 + k) = 0;
    }
}

/* (obj): +9 cleared, +24 = 7, +12 = -1, +13 = 0x18, +148 = 3, at (0x41, 0xAE) (+18, +22), +84 the half
 * at 0x08ACC9C0 for the stage's (the word at 0x09525DA0) +1 (0x25 as 0x15), and 0x0889693C (that, 0, its
 * +3, 0x18) (0x20 frame). */
SFA_FUNC(088848C4, setup_by_stage_c9c0_693c) {
    c->r[29] -= 0x20;
    ARG(2) = *W(0x09525DA0u);
    *B(ARG(0) + 9) = 0;
    *H(ARG(0) + 24) = 7;
    *B(ARG(0) + 12) = 0xFF;
    *B(ARG(0) + 13) = 0x18;
    ARG(3) = 3;
    *W(ARG(0) + 148) = 3;
    ARG(3) = 0xAE;
    *H(ARG(0) + 18) = 0x41;
    *H(ARG(0) + 22) = 0xAE;
    ARG(1) = (uint32_t)S8(ARG(2) + 1);
    ARG(3) = 0x25;
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) == ARG(3)) ARG(1) = 0x15;
    ARG(3) = ARG(0);
    c->r[8] = 0x08ACC9C0u;
    ARG(0) = ARG(1) + ARG(1) + c->r[8];
    c->r[8] = *H(ARG(0));
    ARG(0) = ARG(1) & 0xFFFF;
    *H(ARG(3) + 84) = (uint16_t)c->r[8];
    ARG(2) = (uint32_t)S8(ARG(2) + 3) & 0xFFFF;
    ARG(1) = 0;
    ARG(3) = 0x18; f_0889693C(c);
    frame_out_tails464(c);
}



void f_0880AEA8(Cpu *c);
void f_08821424(Cpu *c);
void f_088888B4(Cpu *c);
void f_0889693C(Cpu *c);

static void frame_out_tails465(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

/* The original's empty count loop up to n (ends with a0 = n + 1, a2 = 0 when n is above zero). */
static void spin_to_a1(Cpu *c) {
    ARG(0) = 0;
    c->r[6] = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (c->r[6] == 0) return;
    ARG(0) += 1;
    do {
        c->r[6] = (int32_t)ARG(0) < (int32_t)c->r[5];
        ARG(0) += 1;
    } while (c->r[6] != 0);
}

/* (obj, timer): before the timer's count (+2) reaches its +120, +96 moves by +104 toward its +18 (not
 * past it: no lower than 0 going down, no higher than 0xFF going up); either way the original's empty
 * count loop to its +80 (leaf). */
SFA_FUNC(089CE8B8, fade_96_toward_18_spin_80) {
    ARG(2) = (uint32_t)S16(ARG(1) + 2);
    ARG(3) = *B(ARG(0) + 120);
    ARG(2) = (int32_t)ARG(2) < (int32_t)ARG(3);
    ARG(1) = (uint32_t)S8(ARG(0) + 80);
    if (ARG(2) != 0) {
        c->r[8] = *W(ARG(0) + 104);
        ARG(3) = (uint32_t)S16(ARG(0) + 18);
        ARG(2) = *W(ARG(0) + 96);
        if ((int32_t)c->r[8] < 0) {
            ARG(3) = (int32_t)ARG(3) < (int32_t)ARG(2);
            ARG(2) += c->r[8];
            if (ARG(3) != 0) {
                *W(ARG(0) + 96) = ARG(2);
                if ((int32_t)ARG(2) < 0) *W(ARG(0) + 96) = 0;
            }
        } else {
            ARG(3) = (int32_t)ARG(2) < (int32_t)ARG(3);
            ARG(2) += c->r[8];
            if (ARG(3) != 0) {
                *W(ARG(0) + 96) = ARG(2);
                int under = (int32_t)ARG(2) < 256;
                ARG(2) = 0xFF;
                if (!under) *W(ARG(0) + 96) = 0xFF;
            }
        }
    }
    spin_to_a1(c);
}

/* The same as 0x088848C4 with the stage word at 0x0951CE38 and the spot (0x45, 0xBD) (0x20 frame). */
SFA_FUNC(0884169C, setup_by_stage_c9c0_693c_b) {
    c->r[29] -= 0x20;
    ARG(2) = *W(0x0951CE38u);
    *B(ARG(0) + 9) = 0;
    *H(ARG(0) + 24) = 7;
    *B(ARG(0) + 12) = 0xFF;
    *B(ARG(0) + 13) = 0x18;
    ARG(3) = 3;
    *W(ARG(0) + 148) = 3;
    ARG(3) = 0xBD;
    *H(ARG(0) + 18) = 0x45;
    *H(ARG(0) + 22) = 0xBD;
    ARG(1) = (uint32_t)S8(ARG(2) + 1);
    ARG(3) = 0x25;
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) == ARG(3)) ARG(1) = 0x15;
    ARG(3) = ARG(0);
    c->r[8] = 0x08ACC9C0u;
    ARG(0) = ARG(1) + ARG(1) + c->r[8];
    c->r[8] = *H(ARG(0));
    ARG(0) = ARG(1) & 0xFFFF;
    *H(ARG(3) + 84) = (uint16_t)c->r[8];
    ARG(2) = (uint32_t)S8(ARG(2) + 3) & 0xFFFF;
    ARG(1) = 0;
    ARG(3) = 0x18; f_0889693C(c);
    frame_out_tails465(c);
}

/* (obj): +84 = 0x64 when the block at 0x0951CE28 has +28 clear; else +84 the half at 0x08A11FC0 for the
 * bit of its +20 word that is set bit number +26 * 3 + +27 (counting set bits, stopping at 32 checked),
 * then 0x08821424 (0x20 frame). */
SFA_FUNC(08841DAC, by_nth_set_bit_1fc0_1424) {
    c->r[29] -= 0x20;
    ARG(1) = 0x0951CE28u;
    ARG(2) = (uint32_t)S8(ARG(1) + 28);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(2) == 0) {
        ARG(1) = 0x64;
        *H(ARG(0) + 84) = 0x64;
    } else {
        ARG(2) = (uint32_t)S8(ARG(1) + 26);
        c->r[10] = (uint32_t)S8(ARG(1) + 27);
        ARG(3) = ARG(2) + ARG(2);
        ARG(2) += ARG(3);
        c->r[10] = ARG(2) + c->r[10];
        ARG(2) = *W(ARG(1) + 20);
        c->r[9] = 0;
        c->r[8] = 0;
        ARG(3) = 0;
        ARG(1) = 1;
        for (;;) {
            c->r[11] = ARG(1) << (c->r[9] & 31);
            c->r[11] = ARG(2) & c->r[11];
            if (c->r[11] != 0) {
                int hit = c->r[10] == c->r[8];
                c->r[8] += 1;
                if (hit) break;
            }
            ARG(3) += 1;
            c->r[11] = (int32_t)ARG(3) < 32;
            c->r[9] += 1;
            if (c->r[11] == 0) break;
        }
        ARG(2) = 0x08A11FC0u;
        ARG(1) = *H(c->r[9] + c->r[9] + ARG(2));
        *H(ARG(0) + 84) = (uint16_t)ARG(1);
    }
    f_08821424(c);
    frame_out_tails465(c);
}

/* (obj): at its first sub-step (+5) +5 = 1 and +82, +83 cleared; then +82 one down, and below zero +82
 * = 3, +83 one up (back to 0 at 6) and the halves at 0x0951F9F2 and 0x0951F9F6 the point pair for +83
 * at 0x08AB62F8 (leaf). */
SFA_FUNC(089CDBB4, cycle_83_points_62f8) {
    ARG(2) = *B(ARG(0) + 5);
    ARG(1) = ARG(0) + 0x52;
    if (ARG(2) == 0) {
        ARG(2) += 1;
        *B(ARG(0) + 5) = (uint8_t)ARG(2);
        *B(ARG(1)) = 0;
        *B(ARG(1) + 1) = 0;
    }
    ARG(0) = (uint32_t)S8(ARG(1)) - 1;
    ARG(2) = ARG(0) << 24;
    *B(ARG(1)) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)ARG(2) >> 24);
    if ((int32_t)ARG(0) >= 0) return;
    ARG(0) = (uint32_t)S8(ARG(1) + 1) + 1;
    ARG(2) = 3;
    ARG(0) <<= 16;
    *B(ARG(1)) = 3;
    ARG(0) = (uint32_t)((int32_t)ARG(0) >> 16);
    ARG(2) = (int32_t)ARG(0) < 6;
    if (ARG(2) == 0) ARG(0) = 0;
    ARG(2) = (ARG(0) << 1) << 16;
    *B(ARG(1) + 1) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)ARG(2) >> 16);
    ARG(1) = 0x08AB62F8u;
    ARG(0) = ARG(0) + ARG(0) + ARG(1);
    ARG(1) = (uint32_t)S16(ARG(0));
    ARG(2) = 0x0951F950u;
    ARG(0) = (uint32_t)S16(ARG(0) + 2);
    *H(ARG(2) + 162) = (uint16_t)ARG(1);
    *H(ARG(2) + 166) = (uint16_t)ARG(0);
}

/* (effect): +4 one up, +1 = 1, +148 = 3, +86 = 0x21, +164 and +9 and +11 cleared, +24 = 6, +14 = 2, +12 =
 * 1, +13 its +78 + 4, +84 the byte for its +32 at 0x08ACCBE2 + 2, and 0x0880AEA8 (2, the 0x20 bytes for
 * +32 at 0x08ACC480, 0, +13, 1) (0x30 frame). */
SFA_FUNC(08844D18, effect_palette_by_32_aea8) {
    c->r[29] -= 0x30;
    ARG(1) = *B(ARG(0) + 4) + 1u;
    ARG(2) = 1;
    *B(ARG(0) + 4) = (uint8_t)ARG(1);
    ARG(1) = 3;
    *B(ARG(0) + 1) = 1;
    ARG(2) = 0x21;
    *W(ARG(0) + 148) = 3;
    *H(ARG(0) + 86) = 0x21;
    ARG(1) = 6;
    *W(ARG(0) + 164) = 0;
    *H(ARG(0) + 24) = 6;
    *B(ARG(0) + 9) = 0;
    ARG(1) = 2;
    ARG(3) = (uint32_t)S8(ARG(0) + 78);
    *B(ARG(0) + 14) = 2;
    ARG(1) = 1;
    *B(ARG(0) + 11) = 0;
    *B(ARG(0) + 12) = 1;
    ARG(1) = (uint32_t)S16(ARG(0) + 32);
    ARG(3) += 4;
    ARG(2) = 0x08ACCBE2u;
    *B(ARG(0) + 13) = (uint8_t)ARG(3);
    ARG(2) = ARG(1) + ARG(2);
    ARG(2) = *B(ARG(2)) + 2u;
    *H(ARG(0) + 84) = (uint16_t)ARG(2);
    ARG(1) = (ARG(1) << 5) + 0x08ACC480u;
    ARG(0) = 2;
    ARG(2) = 0;
    *W(c->r[29] + 32) = c->r[31];
    c->r[8] = 1; f_0880AEA8(c);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

/* (effect): +1 cleared; when the side block for its +78 (0x354 bytes each at 0x09524AF0) has its first
 * byte set, +1 = 1, placed 0x52 right of and 9 below its owner (+88), +84 the byte for the block's
 * second byte at 0x08ACCBE2 + 2 and 0x0880AEA8 (2, the 0x20 bytes for it at 0x08ACC480, 0, +78 + 4, 1)
 * (0x30 frame). */
SFA_FUNC(08844DBC, effect_by_side_block_aea8) {
    c->r[29] -= 0x30;
    ARG(2) = (uint32_t)S8(ARG(0) + 78);
    ARG(1) = 0x354;
    { int64_t m = (int64_t)(int32_t)ARG(2) * (int32_t)ARG(1); c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32); }
    ARG(1) = 0x09524AF0u;
    ARG(3) = *W(ARG(0) + 88);
    c->r[8] = c->lo;
    *B(ARG(0) + 1) = 0;
    ARG(1) = c->r[8] + ARG(1);
    c->r[8] = (uint32_t)S8(ARG(1));
    *W(c->r[29] + 32) = c->r[31];
    int none = c->r[8] == 0;
    c->r[8] = 1;
    if (!none) {
        *B(ARG(0) + 1) = 1;
        c->r[8] = (uint32_t)S16(ARG(3) + 18) + 0x52;
        *H(ARG(0) + 18) = (uint16_t)c->r[8];
        ARG(3) = (uint32_t)S16(ARG(3) + 22) + 9;
        c->r[8] = 0x08AD0000u;
        *H(ARG(0) + 22) = (uint16_t)ARG(3);
        ARG(3) = (uint32_t)S8(ARG(1) + 1);
        c->r[8] = 0x08ACCBE2u;
        ARG(3) = *B(ARG(3) + c->r[8]) + 2u;
        c->r[8] = 0x08AD0000u;
        *H(ARG(0) + 84) = (uint16_t)ARG(3);
        ARG(0) = (uint32_t)S8(ARG(1) + 1);
        ARG(1) = 0x08ACC480u;
        ARG(0) <<= 5;
        ARG(1) = ARG(0) + ARG(1);
        ARG(3) = ARG(2) + 4;
        ARG(0) = 2;
        ARG(2) = 0;
        c->r[8] = 1; f_0880AEA8(c);
    }
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

/* (obj): +84 the half at 0x08A11FC0 for the bit of 0x5FFF9FFF that is set bit number +45 * 3 + +46 of
 * the block at 0x09525DA0 (counting set bits, stopping at 32 checked), then 0x08821424 when that bit is
 * set in the block's +16 word (0x20 frame). */
SFA_FUNC(08884D98, by_nth_mask_bit_1fc0_1424) {
    c->r[29] -= 0x20;
    c->r[2] = 0x09525DA0u;
    ARG(1) = (uint32_t)S8(c->r[2] + 45);
    c->r[11] = (uint32_t)S8(c->r[2] + 46);
    ARG(2) = ARG(1) + ARG(1);
    ARG(1) += ARG(2);
    c->r[11] = ARG(1) + c->r[11];
    ARG(3) = 1;
    ARG(1) = 0x5FFF9FFFu;
    c->r[10] = 0;
    c->r[9] = 0;
    c->r[8] = 0;
    ARG(2) = 1;
    *W(c->r[29] + 16) = c->r[31];
    for (;;) {
        c->r[3] = ARG(2) & ARG(1);
        if (c->r[3] != 0) {
            int hit = c->r[11] == c->r[9];
            c->r[9] += 1;
            if (hit) break;
        }
        c->r[10] += 1;
        c->r[8] += 1;
        c->r[3] = (int32_t)c->r[8] < 32;
        ARG(2) = ARG(3) << (c->r[10] & 31);
        if (c->r[3] == 0) break;
    }
    ARG(3) = 0x08A11FC0u;
    ARG(1) = *H(c->r[10] + c->r[10] + ARG(3));
    *H(ARG(0) + 84) = (uint16_t)ARG(1);
    ARG(1) = *W(c->r[2] + 16) & ARG(2);
    if (ARG(1) != 0) { f_08821424(c); }
    frame_out_tails465(c);
}

/* (effect): kind 7 (+55), +56 = 5, +2 cleared, +136 = 0xC0, at x 0x70 (+6) and y (+10) the half for its
 * +100 at 0x08A26184, +24 and +12 cleared, +14 = 0xA0, +26 = 0x10, the bytes +36..+39, +42..+45 and
 * +48..+51 = 0x40, then 0x088888B4 (0x20 frame). */
SFA_FUNC(08888654, effect_7_by_100_6184) {
    c->r[29] -= 0x20;
    *B(ARG(0) + 55) = 7;
    ARG(1) = 7;
    ARG(2) = 5;
    *B(ARG(0) + 56) = 5;
    *B(ARG(0) + 2) = 0;
    ARG(2) = (uint32_t)S16(ARG(0) + 100);
    *B(ARG(0) + 136) = 0xC0;
    ARG(1) = ARG(2) + ARG(2);
    ARG(2) = 0x08A26184u;
    ARG(3) = 0x70;
    *H(ARG(0) + 6) = 0x70;
    ARG(1) = (uint32_t)S16(ARG(1) + ARG(2));
    *H(ARG(0) + 24) = 0;
    *H(ARG(0) + 10) = (uint16_t)ARG(1);
    *H(ARG(0) + 12) = 0;
    ARG(2) = 0x10;
    *H(ARG(0) + 14) = 0xA0;
    ARG(1) = 0x40;
    *H(ARG(0) + 26) = 0x10;
    for (int k = 3; k >= 0; k--) *B(ARG(0) + 36 + k) = 0x40;
    for (int k = 3; k >= 0; k--) *B(ARG(0) + 42 + k) = 0x40;
    for (int k = 3; k >= 0; k--) *B(ARG(0) + 48 + k) = 0x40;
    *W(c->r[29] + 16) = c->r[31];
    f_088888B4(c);
    frame_out_tails465(c);
}



void f_08821424(Cpu *c);
void f_0882196C(Cpu *c);
void f_08861674(Cpu *c);
void f_08863114(Cpu *c);
void f_0886CA2C(Cpu *c);

static void frame_s0_out_tails466(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails466(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter, step, n): +235 = 1, +7 = 1, it faces its +697 (+11), 0x08863114 and 0x0886CA2C (fighter,
 * +194); then the step, one more when n is below its +508 (with +373 set, or +386 not above zero) or
 * (with +373 clear and +386 above zero) bit 0 of +290 is clear (s0..s2 kept, 0x20 frame). */
SFA_FUNC(0892FB60, start_step_by_508_290) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[18];
    c->r[16] = ARG(0);
    c->r[18] = c->r[5] & 0xFFFF;
    ARG(0) = 1;
    c->r[5] = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 235) = 1;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = (uint32_t)((int32_t)(c->r[6] << 16) >> 16);
    *B(c->r[16] + 7) = 1;
    *B(c->r[16] + 11) = (uint8_t)c->r[5];
    *W(c->r[29] + 28) = c->r[31];
    ARG(0) = c->r[16]; f_08863114(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; f_0886CA2C(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 373);
    int by290 = 0;
    if (ARG(0) == 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 386);
        by290 = (int32_t)ARG(0) > 0;
    }
    if (by290) {
        ARG(0) = *H(c->r[16] + 290) & 1;
        if (ARG(0) == 0) c->r[18] = (c->r[18] + 1) & 0xFFFF;
    } else {
        ARG(0) = (uint32_t)S16(c->r[16] + 508);
        ARG(0) = (int32_t)c->r[17] < (int32_t)ARG(0);
        if (ARG(0) != 0) c->r[18] = (c->r[18] + 1) & 0xFFFF;
    }
    c->r[2] = c->r[18];
    for (int k = 0; k < 3; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (obj): at its first sub-step (+5) +5 = 1, +82 = 0xF and +83 = 2; then every third frame (+83) the half
 * at 0x0951FA8A one down (kept to a byte), and every sixteenth (+82) the half at 0x0951F9F6 flipped by 1
 * (leaf). */
SFA_FUNC(089CDA98, blink_by_82_83) {
    ARG(2) = *B(ARG(0) + 5);
    ARG(1) = ARG(0) + 0x52;
    if (ARG(2) == 0) {
        ARG(2) += 1;
        *B(ARG(0) + 5) = (uint8_t)ARG(2);
        ARG(0) = 0xF;
        ARG(2) = 2;
        *B(ARG(1)) = 0xF;
        *B(ARG(1) + 1) = 2;
    }
    ARG(0) = (uint32_t)S8(ARG(1) + 1) - 1;
    ARG(2) = ARG(0) << 24;
    *B(ARG(1) + 1) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)ARG(2) >> 24);
    int keep = (int32_t)ARG(0) >= 0;
    ARG(0) = 2;
    if (!keep) {
        *B(ARG(1) + 1) = 2;
        ARG(0) = 0x0951F950u;
        ARG(2) = (uint32_t)S16(ARG(0) + 314) - 1;
        *H(ARG(0) + 314) = (uint16_t)ARG(2);
        ARG(2) = (uint32_t)S16(ARG(0) + 314) & 0xFF;
        *H(ARG(0) + 314) = (uint16_t)ARG(2);
    }
    ARG(0) = (uint32_t)S8(ARG(1)) - 1;
    ARG(2) = ARG(0) << 24;
    *B(ARG(1)) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)ARG(2) >> 24);
    keep = (int32_t)ARG(0) >= 0;
    ARG(0) = 0xF;
    if (!keep) {
        *B(ARG(1)) = 0xF;
        ARG(0) = 0x0951F950u;
        ARG(1) = (uint32_t)S16(ARG(0) + 166) ^ 1;
        *H(ARG(0) + 166) = (uint16_t)ARG(1);
    }
}

/* (obj): +4 one up, +12 and +13 cleared, +9 = 3, it takes its owner's (+88) +14, +15, +24, +38, y (+22)
 * and +72, 0x0882196C (obj, the script for the owner's look's (+28) +2 at 0x08A24F80) and +160 = 0xC0,
 * +161..+163 cleared (s0 kept, 0x20 frame). */
SFA_FUNC(08882720, copy_owner_script_4f80) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 4);
    c->r[5] = *W(c->r[16] + 88);
    ARG(0) += 1;
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    *B(c->r[16] + 12) = 0;
    *B(c->r[16] + 13) = 0;
    *B(c->r[16] + 9) = 3;
    *B(c->r[16] + 14) = *B(c->r[5] + 14);
    *B(c->r[16] + 15) = *B(c->r[5] + 15);
    *H(c->r[16] + 24) = *H(c->r[5] + 24);
    *H(c->r[16] + 38) = *H(c->r[5] + 38);
    *H(c->r[16] + 22) = *H(c->r[5] + 22);
    ARG(0) = (uint32_t)S8(c->r[5] + 72);
    *B(c->r[16] + 72) = (uint8_t)ARG(0);
    ARG(0) = *W(c->r[5] + 28);
    ARG(0) = (uint32_t)S8(ARG(0) + 2);
    c->r[5] = 0x08A24F80u;
    ARG(0) = (ARG(0) << 2) + c->r[5];
    c->r[5] = *W(ARG(0));
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; f_0882196C(c);
    ARG(0) = 0xC0;
    *B(c->r[16] + 160) = 0xC0;
    *B(c->r[16] + 161) = 0;
    *B(c->r[16] + 162) = 0;
    *B(c->r[16] + 163) = 0;
    frame_s0_out_tails466(c);
}

/* (obj): +4 one up once its owner (+88) is past step 1 (+4); then while the owner's look (+28) has a +2,
 * the obj takes it as its +3 (a change runs 0x0882196C (obj, the script for it at 0x08A24F80)), its x
 * (+18) and, while the owner's +1 is set, 0x08821424; otherwise +1 cleared (s0, s1 kept, 0x20 frame). */
SFA_FUNC(088827C8, follow_owner_look_4f80) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(ARG(0) + 88);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[17] + 4);
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = (int32_t)ARG(0) < 2;
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 4) + 1u;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
    }
    ARG(0) = *W(c->r[17] + 28);
    ARG(0) = (uint32_t)S8(ARG(0) + 2);
    if (ARG(0) != 0) {
        c->r[5] = *B(c->r[16] + 3);
        int same = c->r[5] == ARG(0);
        c->r[5] = ARG(0) << 2;
        if (!same) {
            *B(c->r[16] + 3) = (uint8_t)ARG(0);
            ARG(0) = 0x08A24F80u;
            ARG(0) = c->r[5] + ARG(0);
            c->r[5] = *W(ARG(0));
            ARG(0) = c->r[16]; f_0882196C(c);
        }
        ARG(0) = (uint32_t)S16(c->r[17] + 18);
        *H(c->r[16] + 18) = (uint16_t)ARG(0);
        ARG(0) = *B(c->r[17] + 1);
        if (ARG(0) != 0) { ARG(0) = c->r[16]; f_08821424(c); tail_s0_s1_tails466(c); return; }
    }
    *B(c->r[16] + 1) = 0;
    tail_s0_s1_tails466(c);
}

/* (fighter): +7 one up, it faces its +697 (+11), +235 = 1, 0x08863114, 0x0886CA2C (fighter, +194) and
 * 0x08861674 (fighter, +194 * 2), or at +194 = 1 with bit 1 of +290 set +7 = 2, its push set (+96
 * 0x68000, +104 -0x8000) and 0x08861674 (fighter, 0x1E) (s0, s1 kept, 0x20 frame). */
SFA_FUNC(08905C28, face_ca2c_1674_by_290) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7) + 1u;
    c->r[5] = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 1;
    *B(c->r[16] + 11) = (uint8_t)c->r[5];
    *B(c->r[16] + 235) = 1;
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; f_08863114(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; f_0886CA2C(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = (uint32_t)((int32_t)((c->r[5] << 1) << 24) >> 24);
    if (c->r[5] == c->r[17]) {
        c->r[5] = *H(c->r[16] + 290) & 2;
        if (c->r[5] != 0) {
            ARG(0) = 2;
            *B(c->r[16] + 7) = 2;
            ARG(0) = 0x68000;
            c->r[5] = 0xFFFF8000u;
            *W(c->r[16] + 96) = 0x68000;
            *W(c->r[16] + 104) = 0xFFFF8000u;
            ARG(0) = 0x1E;
        }
    }
    ARG(0) <<= 24;
    c->r[5] = (uint32_t)((int32_t)ARG(0) >> 24) & 0xFFFF;
    ARG(0) = c->r[16]; f_08861674(c);
    tail_s0_s1_tails466(c);
}



void f_0880AEA8(Cpu *c);
void f_088215C4(Cpu *c);
void f_088219B0(Cpu *c);
void f_0882324C(Cpu *c);
void f_088888B4(Cpu *c);

static void frame_out_tails467(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails467(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (effect): +1 cleared; while the round (0x08E75910) is at +6 = 2 with +4 set, +1 = 1, +84 the byte at
 * 0x08ACCB10 for the second byte of its owner's (+88) side block (+78, 0x354 bytes at 0x09524AF0) + 0x51
 * when the block's first byte is set, and placed 0x2C right of and 0x14 above the owner; then 0x0882324C
 * once the round's +4 is clear (0x20 frame). */
SFA_FUNC(088D05C8, effect_by_round_side_cb10) {
    c->r[29] -= 0x20;
    ARG(2) = *W(ARG(0) + 88);
    ARG(1) = 0x08E75910u;
    *B(ARG(0) + 1) = 0;
    c->r[9] = *H(ARG(1) + 6);
    c->r[8] = 2;
    *W(c->r[29] + 16) = c->r[31];
    ARG(3) = *H(ARG(1) + 4);
    if (c->r[9] == c->r[8] && ARG(3) != 0) {
        ARG(3) = 1;
        *B(ARG(0) + 1) = 1;
        ARG(3) = (uint32_t)S8(ARG(2) + 78);
        c->r[8] = 0x354;
        { int64_t m = (int64_t)(int32_t)ARG(3) * (int32_t)c->r[8]; c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32); }
        ARG(3) = 0x09524AF0u;
        c->r[8] = c->lo;
        ARG(3) = c->r[8] + ARG(3);
        c->r[8] = (uint32_t)S8(ARG(3));
        if (c->r[8] != 0) {
            ARG(3) = (uint32_t)S8(ARG(3) + 1);
            c->r[8] = 0x08ACCB10u;
            ARG(3) = *B(ARG(3) + c->r[8]) + 0x51u;
            *H(ARG(0) + 84) = (uint16_t)ARG(3);
        }
        ARG(3) = (uint32_t)S16(ARG(2) + 18) + 0x2C;
        *H(ARG(0) + 18) = (uint16_t)ARG(3);
        ARG(2) = (uint32_t)S16(ARG(2) + 22) - 0x14;
        *H(ARG(0) + 22) = (uint16_t)ARG(2);
        ARG(3) = *H(ARG(1) + 4);
    }
    if (ARG(3) == 0) { f_0882324C(c); }
    frame_out_tails467(c);
}

/* (obj): +4 one up once bit 7 of its +75 is set; else +82 one up, it rides its owner (+88) at the byte
 * pair (x its way (+11), y) in its +128 list for the owner's look's (+28) +8 entry, 0x088219B0, and
 * 0x088215C4 when +82's low bit matches its +120 (s0 kept, 0x20 frame). */
SFA_FUNC(089CEAC0, ride_owner_by_look_blink) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) {
        ARG(0) = *B(c->r[16] + 4) + 1u;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
        frame_s0_out_tails467(c);
        return;
    }
    ARG(0) = (uint32_t)S16(c->r[16] + 82) + 1;
    c->r[6] = *W(c->r[16] + 88);
    *H(c->r[16] + 82) = (uint16_t)ARG(0);
    ARG(0) = *W(c->r[6] + 28);
    c->r[5] = *W(c->r[16] + 128);
    ARG(0) = *H(ARG(0) + 8);
    c->r[7] = *B(c->r[16] + 11);
    ARG(0) <<= 3;
    c->r[5] += ARG(0);
    ARG(0) = (uint32_t)S8(c->r[5]);
    c->r[5] += 1;
    if (c->r[7] != 0) ARG(0) = (uint32_t)((int32_t)((0 - ARG(0)) << 24) >> 24);
    c->r[7] = (uint32_t)S16(c->r[6] + 18);
    ARG(0) = c->r[7] + ARG(0);
    *H(c->r[16] + 18) = (uint16_t)ARG(0);
    c->r[6] = (uint32_t)S16(c->r[6] + 22);
    c->r[5] = (uint32_t)S8(c->r[5]);
    ARG(0) = c->r[16];
    c->r[5] = c->r[6] + c->r[5];
    *H(c->r[16] + 22) = (uint16_t)c->r[5]; f_088219B0(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 82) & 1;
    c->r[5] = *B(c->r[16] + 120);
    if (ARG(0) == c->r[5]) { ARG(0) = c->r[16]; f_088215C4(c); }
    frame_s0_out_tails467(c);
}

/* (obj): the five 0x20-byte palettes at 0x08A12E80 loaded by 0x0880AEA8 (2, palette, 0, 0, 1, 2, 0xD and
 * 0xE, 1), then the handler for its +3 at 0x08A12FD4 (s0, s1 kept, 0x30 frame). */
SFA_FUNC(08844A24, palettes_2e80_handler_by_3) {
    static const uint32_t slot[5] = { 0, 1, 2, 0xD, 0xE };
    static const uint32_t ra[5] = { 0x08844A58u, 0x08844A70u, 0x08844A88u, 0x08844AA0u, 0x08844AB8u };
    c->r[29] -= 0x30;
    *W(c->r[29] + 32) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 36) = c->r[17];
    c->r[17] = 0x08A12E80u;
    *W(c->r[29] + 40) = c->r[31];
    for (int k = 0; k < 5; k++) {
        c->r[5] = c->r[17] + 0x20 * k;
        ARG(0) = 2;
        c->r[6] = 0;
        c->r[7] = slot[k];
        c->r[8] = 1; c->r[31] = ra[k]; f_0880AEA8(c);
    }
    ARG(0) = *B(c->r[16] + 3);
    c->r[5] = 0x08A12FD4u;
    ARG(0) = (ARG(0) << 2) + c->r[5];
    c->r[5] = *W(ARG(0));
    ARG(0) = c->r[16]; rt_call_indirect(c, c->r[5]);
    c->r[16] = *W(c->r[29] + 32);
    c->r[17] = *W(c->r[29] + 36);
    c->r[31] = *W(c->r[29] + 40);
    c->r[29] += 0x30;
}

/* (effect): kind 7 (+55), +56 = 0xA, +2 cleared, +136 = 0xD0, at x 0x70 (+6) and y (+10) the half for
 * its +100 at 0x08A2618C, +12 and +24 cleared, +14 = 0xA0 and +26 = 0x10, or with +102 set +14 and x from
 * the halves at 0x08A2619A and 0x08A26194, +26 = 0xF and y 0x38; then 0x088888B4 (0x20 frame). */
SFA_FUNC(088886F8, effect_7_by_100_618c) {
    c->r[29] -= 0x20;
    ARG(1) = 7;
    ARG(2) = 0xA;
    *B(ARG(0) + 55) = 7;
    *B(ARG(0) + 56) = 0xA;
    *B(ARG(0) + 2) = 0;
    ARG(1) = 0xD0;
    ARG(2) = (uint32_t)S16(ARG(0) + 100);
    *B(ARG(0) + 136) = 0xD0;
    ARG(1) = ARG(2) + ARG(2);
    ARG(2) = 0x08A2618Cu;
    ARG(3) = 0x70;
    *H(ARG(0) + 6) = 0x70;
    ARG(2) = (uint32_t)S16(ARG(1) + ARG(2));
    *H(ARG(0) + 12) = 0;
    *H(ARG(0) + 10) = (uint16_t)ARG(2);
    ARG(2) = 0xA0;
    *H(ARG(0) + 24) = 0;
    *H(ARG(0) + 14) = 0xA0;
    ARG(2) = (uint32_t)S16(ARG(0) + 102);
    ARG(3) = 0x10;
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 26) = 0x10;
    if (ARG(2) != 0) {
        ARG(2) = (uint32_t)S16(ARG(1) + 0x08A2619Au);
        ARG(3) = 0xF;
        *H(ARG(0) + 14) = (uint16_t)ARG(2);
        ARG(2) = 0x08A26194u;
        *H(ARG(0) + 26) = 0xF;
        ARG(1) = (uint32_t)S16(ARG(1) + ARG(2));
        ARG(2) = 0x38;
        *H(ARG(0) + 6) = (uint16_t)ARG(1);
        *H(ARG(0) + 10) = 0x38;
    }
    f_088888B4(c);
    frame_out_tails467(c);
}



void f_08822F54(Cpu *c);
void f_089FB6A8(Cpu *c);
void f_089FB928(Cpu *c);
void f_089FBA04(Cpu *c);

static void tail_s0_s1_tails468(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (effect): at (x, y), +88 = 3, the kind (+55), +56 = 1, +136 = 0xC0, its colour bytes set (+36, +37,
 * +42, +45, +46, +50, +52 = 0xFF, the rest of +36..+52 cleared), then x (+6) run through 0x089FB928,
 * 0x089FB6A8 (with the word pair) and 0x089FBA04 (0x10 frame). Two copies. */
static void effect_x_by_b928_b6a8_at(Cpu *c, uint32_t x, uint32_t kind, uint32_t y, uint32_t pair, const uint32_t *b) {
    c->r[29] -= 0x10;
    *W(c->r[29]) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = x;
    c->r[5] = 3;
    *H(c->r[16] + 6) = (uint16_t)x;
    c->r[6] = kind;
    *B(c->r[16] + 88) = 3;
    *B(c->r[16] + 55) = (uint8_t)kind;
    ARG(0) = y;
    c->r[5] = 1;
    *H(c->r[16] + 10) = (uint16_t)y;
    ARG(0) = 0xC0;
    *B(c->r[16] + 56) = 1;
    c->r[5] = 0xFF;
    *B(c->r[16] + 136) = 0xC0;
    static const uint8_t off[13] = { 36, 42, 48, 37, 43, 49, 38, 44, 50, 39, 45, 51, 40 };
    static const uint8_t val[13] = { 0xFF, 0xFF, 0, 0xFF, 0, 0, 0, 0, 0xFF, 0, 0xFF, 0, 0 };
    for (int k = 0; k < 13; k++) *B(c->r[16] + off[k]) = val[k];
    ARG(0) = (uint32_t)S16(c->r[16] + 6);
    *B(c->r[16] + 46) = 0xFF;
    *W(c->r[29] + 4) = c->r[31];
    *B(c->r[16] + 52) = 0xFF; c->r[31] = b[0]; f_089FB928(c);
    ARG(0) = (pair + 0x8000) & 0xFFFF0000u;
    c->r[7] = *W(pair + 4);
    c->r[6] = *W(pair);
    c->r[5] = c->r[3];
    ARG(0) = c->r[2]; c->r[31] = b[1]; f_089FB6A8(c);
    c->r[5] = c->r[3];
    ARG(0) = c->r[2]; c->r[31] = b[2]; f_089FBA04(c);
    *H(c->r[16] + 6) = (uint16_t)c->r[2];
    c->r[16] = *W(c->r[29]);
    c->r[31] = *W(c->r[29] + 4);
    c->r[29] += 0x10;
}

SFA_FUNC(08842708, effect_7_x_by_b928_b6a8) {
    static const uint32_t b[3] = { 0x08842790u, 0x088427A8u, 0x088427B4u };
    effect_x_by_b928_b6a8_at(c, 0x1A4, 7, 0x14A, 0x08A12CD8u, b);
}

/* (obj, source, n): +4 one up, +9 = 2, +24 = 7, +72 = 1, it takes the source's +14, floor (+132), +11,
 * +12 and +13 + 1, +86 = 0x1A, +148 = 3, +164 = 1, and a new object 0x08822F54 (0x25, 0) owned by it
 * (+88) with +78 = n, kept at its +48 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(08883858, copy_source_spawn_25_at_48) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = ARG(0);
    ARG(0) = *B(c->r[17] + 4) + 1u;
    c->r[7] = 2;
    *B(c->r[17] + 4) = (uint8_t)ARG(0);
    ARG(0) = 7;
    *B(c->r[17] + 9) = 2;
    *H(c->r[17] + 24) = 7;
    ARG(0) = *B(c->r[5] + 14);
    c->r[7] = 1;
    *B(c->r[17] + 14) = (uint8_t)ARG(0);
    *B(c->r[17] + 72) = 1;
    ARG(0) = (uint32_t)S16(c->r[5] + 132);
    *H(c->r[17] + 132) = (uint16_t)ARG(0);
    ARG(0) = *B(c->r[5] + 11);
    *B(c->r[17] + 11) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)S8(c->r[5] + 12);
    *B(c->r[17] + 12) = (uint8_t)ARG(0);
    ARG(0) = *B(c->r[5] + 13);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = c->r[6];
    ARG(0) += 1;
    c->r[6] = 0x1A;
    *B(c->r[17] + 13) = (uint8_t)ARG(0);
    c->r[5] = 3;
    *H(c->r[17] + 86) = 0x1A;
    ARG(0) = 1;
    *W(c->r[17] + 148) = 3;
    *W(c->r[17] + 164) = 1;
    ARG(0) = 0x25;
    *W(c->r[29] + 24) = c->r[31];
    c->r[5] = 0; f_08822F54(c);
    ARG(0) = c->r[2];
    if (ARG(0) != 0) {
        *B(ARG(0) + 78) = (uint8_t)c->r[16];
        *W(ARG(0) + 88) = c->r[17];
        *W(c->r[17] + 48) = ARG(0);
    }
    tail_s0_s1_tails468(c);
}

/* (obj): +4 one up, +148 = 3, +86 = 8, +20, +16, +38, +15, +14, +11 and +9 cleared, +24 = 7, y (+22)
 * 0x88, x (+18) 0x124 with its owner's (+92) +337 set (else 0x60), +84 0x233 + the difference of the
 * two settings bytes at 0x09517A50 and 0x09517A2A (or 0x09517A28 and 0x09517A52), +12 = 1 and +13 = 3
 * (leaf). */
SFA_FUNC(08884160, setup_by_side_settings_84) {
    ARG(1) = *B(ARG(0) + 4) + 1u;
    ARG(2) = 3;
    *B(ARG(0) + 4) = (uint8_t)ARG(1);
    ARG(1) = 8;
    *W(ARG(0) + 148) = 3;
    *H(ARG(0) + 86) = 8;
    *H(ARG(0) + 20) = 0;
    *H(ARG(0) + 16) = 0;
    *H(ARG(0) + 38) = 0;
    *B(ARG(0) + 15) = 0;
    *B(ARG(0) + 14) = 0;
    *B(ARG(0) + 13) = 0;
    *B(ARG(0) + 11) = 0;
    ARG(1) = 7;
    *B(ARG(0) + 9) = 0;
    *H(ARG(0) + 24) = 7;
    ARG(1) = *W(ARG(0) + 92);
    *B(ARG(0) + 12) = 0;
    ARG(2) = 0x88;
    *H(ARG(0) + 22) = 0x88;
    ARG(3) = (uint32_t)S8(ARG(1) + 337);
    ARG(2) = 0x09517A50u;
    ARG(1) = 0x09517A28u;
    if (ARG(3) != 0) {
        *H(ARG(0) + 18) = 0x124;
        ARG(2) = (uint32_t)S8(ARG(2));
        ARG(1) = (uint32_t)S8(ARG(1) + 2);
        ARG(1) = ARG(2) - ARG(1) + 0x233;
    } else {
        *H(ARG(0) + 18) = 0x60;
        ARG(1) = (uint32_t)S8(ARG(1));
        ARG(2) = (uint32_t)S8(ARG(2) + 2);
        ARG(1) = ARG(1) - ARG(2) + 0x233;
    }
    *H(ARG(0) + 84) = (uint16_t)ARG(1);
    *B(ARG(0) + 12) = 1;
    *B(ARG(0) + 13) = 3;
}



void f_0880A6CC(Cpu *c);
void f_088215C4(Cpu *c);

/* Two copies: the object's (a0) +6, +10, +14 and +26 from row +98 of four halves at the table, with
 * +12 and +24 cleared. */
static void quad_from_table_98_at(Cpu *c, uint32_t table) {
    uint32_t i = (uint32_t)*H(ARG(0) + 98) << 2;
    c->r[7] = table;
    c->r[8] = (i + 1) * 2;
    *H(ARG(0) + 6) = *H(table + i * 2);
    *H(ARG(0) + 10) = *H(table + c->r[8]);
    *H(ARG(0) + 12) = 0;
    *H(ARG(0) + 24) = 0;
    *H(ARG(0) + 14) = *H(table + (i + 2) * 2);
    *H(ARG(0) + 26) = *H(table + (i + 3) * 2);
}

static void text_a6cc_at(Cpu *c, uint32_t s, uint32_t a1, uint32_t x, uint32_t y, uint32_t ra) {
    ARG(0) = s;
    c->r[5] = a1;
    c->r[6] = x;
    c->r[7] = y;
    c->r[8] = 0xA;
    c->r[31] = ra; f_0880A6CC(c);
}

/* (obj): +55 = 7, its four halves from row +98 of 0x08A12CE0, +56 = 1, +136 = 0x80, +36..+39, +42..+45
 * and +48..+51 cleared, +112 = 0x10 and +116 = 8. */
SFA_FUNC(088427C8, quad_2ce0_clear_fades) {
    *B(ARG(0) + 55) = 7;
    quad_from_table_98_at(c, 0x08A12CE0u);
    *B(ARG(0) + 56) = 1;
    *B(ARG(0) + 136) = 0x80;
    for (int k = 0; k < 4; k++) {
        *B(ARG(0) + 36 + k) = 0;
        *B(ARG(0) + 42 + k) = 0;
        *B(ARG(0) + 48 + k) = 0;
    }
    ARG(1) = 0x10;
    ARG(2) = 8;
    *W(ARG(0) + 112) = 0x10;
    *W(ARG(0) + 116) = 8;
}

/* (obj): +55 = 5, its four halves from row +98 of 0x08A12CF8, +56 = 1, +136 = 0xC0, +42..+45 = 0xFF,
 * 0x80, 0x40, 0x60 with +36..+39 and +48..+51 cleared. */
SFA_FUNC(08842888, quad_2cf8_set_fades) {
    static const uint8_t fade[4] = { 0xFF, 0x80, 0x40, 0x60 };
    *B(ARG(0) + 55) = 5;
    quad_from_table_98_at(c, 0x08A12CF8u);
    *B(ARG(0) + 56) = 1;
    *B(ARG(0) + 136) = 0xC0;
    for (int k = 0; k < 4; k++) {
        *B(ARG(0) + 36 + k) = 0;
        *B(ARG(0) + 42 + k) = fade[k];
        *B(ARG(0) + 48 + k) = 0;
    }
    ARG(1) = 0x60;
    ARG(2) = 1;
}

/* (obj): five texts by 0x0880A6CC (layer 0xA): entry +116 of the five-byte list at 0x08A251B5 at
 * (+112, 0x58), entry +117 of the six-byte list at 0x08A251BF at (+114, 0x58), 0x089FEEF4 at (0xA8,
 * 0x90), 0x089FEEFC at (0x148, 0x90) and 0x08A251AB at (0x108, 0x88); then 0x088215C4 (s0 kept, 0x30
 * frame). */
SFA_FUNC(08884268, draw_five_texts_a6cc) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 32) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 36) = c->r[31];
    text_a6cc_at(c, 0x08A251B5u + *B(c->r[16] + 116) * 5, 1, (uint32_t)S16(c->r[16] + 112), 0x58, 0x088842A4u);
    text_a6cc_at(c, 0x08A251BFu + *B(c->r[16] + 117) * 6, 1, (uint32_t)S16(c->r[16] + 114), 0x58, 0x088842D4u);
    text_a6cc_at(c, 0x089FEEF4u, 0, 0xA8, 0x90, 0x088842F0u);
    text_a6cc_at(c, 0x089FEEFCu, 0, 0x148, 0x90, 0x0888430Cu);
    text_a6cc_at(c, 0x08A251ABu, 1, 0x108, 0x88, 0x08884328u);
    ARG(0) = c->r[16]; f_088215C4(c);
    c->r[16] = *W(c->r[29] + 32);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}



void f_088215C4(Cpu *c);

static void frame_out_tails470(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

/* (obj): the script step: its wait +74 one down and at zero, unless the entry's (+28) +1 is clear, its
 * bit 6 ends it (+75 = -1) or it moves to the next entry +6 (eight bytes each; +152 set when its +4
 * changes) taking +74..+77 from it and, with +77 clear, +74 the low byte of +82 and +82 one down (not
 * below 2); then 0x088215C4 (0x20 frame). */
SFA_FUNC(089CDCAC, script_step_entries_8) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 74);
    ARG(2) = *W(ARG(0) + 28);
    ARG(3) = ARG(1) - 1;
    c->r[8] = ARG(3) << 24;
    *B(ARG(0) + 74) = (uint8_t)ARG(3);
    ARG(3) = (uint32_t)((int32_t)c->r[8] >> 24);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = ARG(2);
    if (ARG(3) == 0) {
        ARG(3) = (uint32_t)S8(ARG(1) + 1);
        int end = ARG(3) == 0;
        ARG(3) &= 0x40;
        if (!end) {
            if (ARG(3) != 0) {
                ARG(1) = 0xFFFFFFFFu;
                *B(ARG(0) + 75) = 0xFF;
            } else {
                ARG(1) = (uint32_t)S16(ARG(1) + 6);
                ARG(3) = *H(ARG(2) + 4);
                ARG(1) = ARG(2) + (ARG(1) << 3);
                ARG(2) = *H(ARG(1) + 4);
                int moved = ARG(3) != ARG(2);
                ARG(2) = 1;
                *W(ARG(0) + 152) = moved ? 1 : 0;
                *W(ARG(0) + 28) = ARG(1);
                *B(ARG(0) + 74) = *B(ARG(1));
                *B(ARG(0) + 75) = *B(ARG(1) + 1);
                *B(ARG(0) + 76) = *B(ARG(1) + 2);
                ARG(2) = (uint32_t)S8(ARG(1) + 2);
                ARG(1) = (uint32_t)S8(ARG(1) + 3);
                *B(ARG(0) + 77) = (uint8_t)ARG(1);
                ARG(1) = (uint32_t)S8(ARG(0) + 77);
                if (ARG(1) == 0) {
                    ARG(1) = (uint32_t)S16(ARG(0) + 82);
                    ARG(2) = (uint32_t)(int32_t)(int8_t)ARG(1) - 1;
                    *B(ARG(0) + 74) = (uint8_t)ARG(1);
                    ARG(1) = (uint32_t)(int32_t)(int16_t)ARG(2);
                    ARG(2) = (int32_t)ARG(1) < 2;
                    if (ARG(2) != 0) ARG(1) = 2;
                    *H(ARG(0) + 82) = (uint16_t)ARG(1);
                }
            }
        }
    }
    f_088215C4(c);
    frame_out_tails470(c);
}

/* (obj): picked (+98 is the half +2 of 0x0951CE28) it is lit: +88 = 4, +136 = 0xFF and every fade byte
 * the level +112, which bounces between 8 and 248 by the step +116; else +88 cleared, +136 = 0x80 and
 * the fades cleared; +93 = 1 either way. */
SFA_FUNC(08842C10, pick_glow_112_116) {
    ARG(1) = *H(ARG(0) + 98);
    ARG(2) = *H(0x0951CE28u + 2);
    int picked = ARG(1) == ARG(2);
    ARG(1) = 4;
    if (!picked) {
        ARG(1) = 0x80;
        *B(ARG(0) + 88) = 0;
        *B(ARG(0) + 136) = 0x80;
        for (int k = 0; k < 4; k++) {
            *B(ARG(0) + 36 + k) = 0;
            *B(ARG(0) + 42 + k) = 0;
            *B(ARG(0) + 48 + k) = 0;
        }
        ARG(1) = 1;
        *B(ARG(0) + 93) = 1;
        return;
    }
    *B(ARG(0) + 88) = 4;
    ARG(3) = 0xFF;
    ARG(2) = *W(ARG(0) + 112);
    *B(ARG(0) + 136) = 0xFF;
    for (int k = 0; k < 4; k++) {
        *B(ARG(0) + 36 + k) = (uint8_t)ARG(2);
        *B(ARG(0) + 42 + k) = (uint8_t)ARG(2);
        *B(ARG(0) + 48 + k) = (uint8_t)ARG(2);
    }
    ARG(3) = (int32_t)ARG(2) < 8;
    ARG(1) = *W(ARG(0) + 116);
    int turn = ARG(3) != 0;
    if (!turn) {
        ARG(3) = (int32_t)ARG(2) < 248;
        turn = ARG(3) == 0;
    }
    if (turn) {
        ARG(1) = 0 - ARG(1);
        *W(ARG(0) + 116) = ARG(1);
    }
    ARG(1) = ARG(2) + ARG(1);
    *W(ARG(0) + 112) = ARG(1);
    ARG(1) = 1;
    *B(ARG(0) + 93) = 1;
}


void f_08821368(Cpu *c);
void f_08822EAC(Cpu *c);
void f_08861674(Cpu *c);
void f_08863114(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0886D678(Cpu *c);

static void frame_s0_out_tails471(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): on the ground (+192 clear, +696 cleared) the step +7 handler from 0x08A6DA6C (0x08A6DA7C
 * with +193 set); in the air +696 = 1 and at step 0 +235 and +7 = 1, 0x08863114, 0x0886CA2C (fighter,
 * +194) and the move +194 + 0xC (3 more with +193 set) by 0x08861674, later 0x0886D678 (s0 kept, 0x20
 * frame). */
SFA_FUNC(0892F898, step_by_192_da6c_or_air) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = (uint32_t)S8(c->r[16] + 192);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = *B(c->r[16] + 7);
    if (c->r[5] == 0) {
        c->r[5] = (uint32_t)S8(c->r[16] + 193);
        *B(c->r[16] + 696) = 0;
        ARG(0) <<= 2;
        uint32_t list = c->r[5] != 0 ? 0x08A6DA7Cu : 0x08A6DA6Cu;
        c->r[5] = *W(ARG(0) + list);
        ARG(0) = c->r[16];
        c->r[31] = list == 0x08A6DA7Cu ? 0x0892F8FCu : 0x0892F8DCu; rt_call_indirect(c, c->r[5]);
        frame_s0_out_tails471(c);
        return;
    }
    c->r[5] = ARG(0);
    ARG(0) = 1;
    *B(c->r[16] + 696) = 1;
    if (c->r[5] != 0) {
        ARG(0) = c->r[16]; f_0886D678(c);
        frame_s0_out_tails471(c);
        return;
    }
    *B(c->r[16] + 235) = 1;
    *B(c->r[16] + 7) = 1;
    ARG(0) = c->r[16]; f_08863114(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; f_0886CA2C(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[5] = (uint32_t)S8(c->r[16] + 193);
    if (c->r[5] != 0) ARG(0) = (uint32_t)(int32_t)(int16_t)(ARG(0) + 3);
    c->r[5] = (uint32_t)(int32_t)(int16_t)(ARG(0) + 0xC) & 0xFFFF;
    ARG(0) = c->r[16]; f_08861674(c);
    frame_s0_out_tails471(c);
}

/* (obj): the first time (+128 = 0) +128 and +93 = 1, +2, +56, +3, +12 and +24 cleared, +55 = 7, +136 =
 * 0x80 and its fade bytes from the three words of the row (12 bytes, 0x08A12DF8) for the level (+2 + 1)
 * of the +784 entry of the side picked by bit 0 of +53 of 0x08E75910 (0x092E3EA0, else 0x092E4338). */
SFA_FUNC(088436D4, fade_by_side_level_2df8) {
    ARG(1) = *B(ARG(0) + 128);
    int done = ARG(1) != 0;
    ARG(1) += 1;
    if (done) return;
    ARG(2) = 1;
    *B(ARG(0) + 128) = (uint8_t)ARG(1);
    *B(ARG(0) + 93) = 1;
    *B(ARG(0) + 2) = 0;
    *B(ARG(0) + 55) = 7;
    *B(ARG(0) + 56) = 0;
    *B(ARG(0) + 136) = 0x80;
    *B(ARG(0) + 3) = 0;
    *H(ARG(0) + 12) = 0;
    *H(ARG(0) + 24) = 0;
    ARG(1) = ((uint32_t)S8(0x08E75910u + 53) & 1) != 0 ? 0x092E3EA0u : 0x092E4338u;
    ARG(1) = *W(ARG(1) + 784);
    ARG(1) = (uint32_t)(int32_t)(int16_t)((uint32_t)S8(ARG(1) + 2) + 1);
    ARG(1) = ARG(1) * 12 + 0x08A12DF8u;
    ARG(2) = *W(ARG(1));
    for (int k = 0; k < 4; k++) *B(ARG(0) + 36 + k) = (uint8_t)ARG(2);
    ARG(2) = *W(ARG(1) + 4);
    for (int k = 0; k < 4; k++) *B(ARG(0) + 42 + k) = (uint8_t)ARG(2);
    ARG(1) = *W(ARG(1) + 8);
    for (int k = 0; k < 4; k++) *B(ARG(0) + 48 + k) = (uint8_t)ARG(1);
}

/* (obj, area): a new object 0x08822EAC (0x4D, 2) owned by it (+88) facing the other way with +86 = 5,
 * its +148, +116 and +13 and +12 = -1, placed at random in the area's box (32-byte row of the +300
 * table of 0x09358BE0: centre +0 / +2, spread +4 / +6) by two draws of 0x08821368 (s0..s3 kept, 0x30
 * frame). */
SFA_FUNC(089DBF94, spawn_4d_random_in_area) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 24) = c->r[18];
    c->r[18] = c->r[5] & 0xFFFF;
    ARG(0) = 0x4D;
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 28) = c->r[19];
    *W(c->r[29] + 32) = c->r[31];
    c->r[5] = 2; f_08822EAC(c);
    c->r[17] = c->r[2];
    if (c->r[17] != 0) {
        *W(c->r[17] + 88) = c->r[16];
        ARG(0) = *B(c->r[16] + 11) ^ 1;
        c->r[5] = 5;
        *B(c->r[17] + 11) = (uint8_t)ARG(0);
        *H(c->r[17] + 86) = 5;
        *W(c->r[17] + 148) = *W(c->r[16] + 148);
        c->r[5] = 0x09360000u;
        ARG(0) = *W(0x09358BE0u + 300);
        c->r[5] = c->r[18] << 5;
        c->r[18] = ARG(0) + c->r[5]; f_08821368(c);
        ARG(0) = (uint32_t)S16(c->r[18] + 6);
        c->r[6] = (uint32_t)S16(c->r[18] + 2);
        c->r[5] = c->r[2] & ARG(0);
        ARG(0) = (uint32_t)((int32_t)ARG(0) >> 1);
        ARG(0) = c->r[5] - ARG(0);
        c->r[19] = ARG(0) + c->r[6]; f_08821368(c);
        ARG(0) = (uint32_t)S16(c->r[18] + 4);
        c->r[5] = (uint32_t)S16(c->r[18]);
        c->r[6] = c->r[2] & ARG(0);
        ARG(0) = (uint32_t)((int32_t)ARG(0) >> 1);
        ARG(0) = c->r[6] - ARG(0) + c->r[5];
        *H(c->r[17] + 18) = (uint16_t)ARG(0);
        *H(c->r[17] + 22) = (uint16_t)c->r[19];
        *B(c->r[17] + 116) = *B(c->r[16] + 116);
        c->r[5] = 0xFFFFFFFFu;
        *B(c->r[17] + 12) = 0xFF;
        ARG(0) = *B(c->r[16] + 13);
        *B(c->r[17] + 13) = (uint8_t)ARG(0);
    }
    for (int k = 0; k < 4; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

/* (obj): its y +10 = 0x79 with +1 of 0x09524A28 set (else 0x89); the fade bytes +48..+51 glow up by 2 to
 * 0xE0 and back down to 0x80, +131 the way. */
SFA_FUNC(0888A9E4, glow_48_80_e0) {
    ARG(3) = *B(0x09524A28u + 1);
    ARG(2) = *B(ARG(0) + 131);
    ARG(1) = *B(ARG(0) + 48);
    ARG(3) = ARG(3) != 0 ? 0x79 : 0x89;
    *H(ARG(0) + 10) = (uint16_t)ARG(3);
    if (ARG(2) != 0) {
        ARG(1) += 2;
        ARG(3) = (int32_t)ARG(1) < 225;
        if (ARG(3) == 0) {
            ARG(1) = ARG(2) ^ 1;
            ARG(2) = 0xE0;
            *B(ARG(0) + 131) = (uint8_t)ARG(1);
            for (int k = 0; k < 4; k++) *B(ARG(0) + 48 + k) = 0xE0;
            return;
        }
        ARG(2) = *B(ARG(0) + 49);
        ARG(3) = *B(ARG(0) + 50);
        *B(ARG(0) + 48) = (uint8_t)ARG(1);
        ARG(1) = ARG(2) + 2;
        ARG(2) = *B(ARG(0) + 51);
        *B(ARG(0) + 49) = (uint8_t)ARG(1);
        ARG(1) = ARG(3) + 2;
        *B(ARG(0) + 50) = (uint8_t)ARG(1);
        ARG(1) = ARG(2) + 2;
        *B(ARG(0) + 51) = (uint8_t)ARG(1);
        return;
    }
    ARG(1) -= 2;
    ARG(3) = (int32_t)ARG(1) < 128;
    if (ARG(3) != 0) {
        ARG(1) = ARG(2) ^ 1;
        ARG(2) = 0x80;
        *B(ARG(0) + 131) = (uint8_t)ARG(1);
        for (int k = 0; k < 4; k++) *B(ARG(0) + 48 + k) = 0x80;
        return;
    }
    ARG(2) = *B(ARG(0) + 49);
    ARG(3) = *B(ARG(0) + 50);
    *B(ARG(0) + 48) = (uint8_t)ARG(1);
    ARG(1) = ARG(2) - 2;
    ARG(2) = *B(ARG(0) + 51);
    *B(ARG(0) + 49) = (uint8_t)ARG(1);
    ARG(1) = ARG(3) - 2;
    *B(ARG(0) + 50) = (uint8_t)ARG(1);
    ARG(1) = ARG(2) - 2;
    *B(ARG(0) + 51) = (uint8_t)ARG(1);
}



void f_08861674(Cpu *c);
void f_08863A50(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0897B4FC(Cpu *c);

static void frame_s0_out_tails472(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* Two copies: (buffer, value, width): the value in decimal right-aligned in width characters (spaces
 * before it, "0" for zero, and a 0 byte after it then). */
static void number_to_text_at(Cpu *c) {
    c->r[7] = (uint32_t)(int32_t)(int8_t)c->r[6];
    c->r[6] = 0;
    c->r[9] = (int32_t)c->r[6] < (int32_t)c->r[7];
    c->r[8] = ARG(0);
    if (c->r[9] != 0) {
        c->r[9] = 0x20;
        do {
            *B(c->r[8]) = 0x20;
            c->r[6] += 1;
            c->r[10] = (int32_t)c->r[6] < (int32_t)c->r[7];
            c->r[8] += 1;
        } while (c->r[10] != 0);
    }
    int zero = c->r[5] == 0;
    c->r[6] = 0;
    if (zero) {
        c->r[5] = 0x30;
        ARG(0) += c->r[7];
        *B(ARG(0) - 1) = 0x30;
        *B(ARG(0)) = 0;
        return;
    }
    c->r[9] = c->r[7] - 1;
    c->r[10] = (int32_t)c->r[6] < (int32_t)c->r[9];
    c->r[8] = 1;
    if (c->r[10] != 0) {
        c->r[10] = c->r[8] << 3;
        do {
            c->r[10] = c->r[8] + c->r[10];
            c->r[6] += 1;
            c->r[8] += c->r[10];
            c->r[10] = (int32_t)c->r[6] < (int32_t)c->r[9];
            int more = c->r[10] != 0;
            c->r[10] = c->r[8] << 3;
            if (!more) break;
        } while (1);
    }
    c->r[6] = 0;
    c->r[9] = (int32_t)c->r[6] < (int32_t)c->r[7];
    c->r[10] = 0;
    if (c->r[9] == 0) return;
    c->r[11] = 0x30;
    c->r[9] = 0xA;
    c->r[2] = c->r[5] < c->r[8];
    do {
        if (c->r[2] == 0) {
            DIVU(c, c->r[5], c->r[8]);
            c->r[2] = c->r[6] + ARG(0);
            c->r[10] = 1;
            c->r[3] = c->lo + 0x30;
            *B(c->r[2]) = (uint8_t)c->r[3];
        } else {
            c->r[2] = c->r[6] + ARG(0);
            if (c->r[10] != 0) *B(c->r[2]) = (uint8_t)c->r[11];
        }
        DIVU(c, c->r[5], c->r[8]);
        c->r[6] += 1;
        c->r[2] = (int32_t)c->r[6] < (int32_t)c->r[7];
        c->r[5] = c->hi;
        DIV(c, c->r[8], c->r[9]);
        c->r[8] = c->lo;
        int more = c->r[2] != 0;
        c->r[2] = c->r[5] < c->r[8];
        if (!more) break;
    } while (1);
}

/* (buffer, value, width): the value in decimal right-aligned. */
SFA_FUNC(08842014, number_to_text) {
    number_to_text_at(c);
}

/* (buffer, value, width): the same as 0x08842014. */
SFA_FUNC(08885234, number_to_text_b) {
    number_to_text_at(c);
}

/* (fighter): +7 = 3, +192 and +235 = 1, 0x08863A50 and 0x0886CA2C (fighter, +194); with +193 set the
 * move side + 0x15 (0x1B in the air, +78); else with bit 7 of +0x338 the triple (0, 0x5F, 8) into
 * 0x08B03FC0 and to 0x0897B4FC and the move side + 0x29 (0x2C in the air), or side + 0x12 (0x18) (s0
 * kept, 0x20 frame). */
SFA_FUNC(0897BA3C, start_triple_3fc0_by_338) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 3;
    c->r[5] = 1;
    *B(c->r[16] + 7) = 3;
    *B(c->r[16] + 192) = 1;
    *B(c->r[16] + 235) = 1;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; f_08863A50(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; f_0886CA2C(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 193);
    int b193 = ARG(0) != 0;
    ARG(0) = c->r[16] + 0x334;
    if (!b193) {
        ARG(0) = (uint32_t)S8(ARG(0) + 4) & 0x80;
        int trip = ARG(0) != 0;
        ARG(0) = 0x08B00000u;
        if (trip) {
            *W(0x08B03FC0u) = 0;
            c->r[5] = 0x5F;
            *W(0x08B03FC4u) = 0x5F;
            c->r[6] = 8;
            *W(0x08B03FC8u) = 8;
            c->r[6] = 0x5F;
            c->r[7] = 8;
            ARG(0) = c->r[16];
            c->r[5] = 0; f_0897B4FC(c);
            c->r[6] = (uint32_t)S8(c->r[16] + 78);
            ARG(0) = c->r[6] != 0 ? 0x2C : 0x29;
        } else {
            c->r[6] = (uint32_t)S8(c->r[16] + 78);
            ARG(0) = c->r[6] != 0 ? 0x18 : 0x12;
        }
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        c->r[5] = ARG(0) + c->r[5];
    } else {
        c->r[6] = (uint32_t)S8(c->r[16] + 78);
        ARG(0) = c->r[6] != 0 ? 0x18 : 0x12;
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        ARG(0) = (ARG(0) + 3) & 0xFFFF;
        c->r[5] = ARG(0) + c->r[5];
    }
    c->r[5] &= 0xFFFF;
    ARG(0) = c->r[16]; f_08861674(c);
    frame_s0_out_tails472(c);
}

/* (panel): the first time (+128 = 0) +128 and +93 = 1, +2 and +3 cleared, +55 = 7, +56 = 9, +136 = 0x80,
 * the box (0x78, 0x98) empty, fades 0xC0 / 0 / 0xC0; at +128 = 1 it grows (+14 by 9, +26 by 3) to (0x90,
 * 0x38), then +128 = 2 and +8 of 0x08E75910 one up. */
SFA_FUNC(08843838, panel_grow_90_38) {
    ARG(1) = *B(ARG(0) + 128);
    ARG(2) = 1;
    if (ARG(1) == 0) {
        *B(ARG(0) + 128) = 1;
        *B(ARG(0) + 93) = 1;
        *B(ARG(0) + 2) = 0;
        *B(ARG(0) + 55) = 7;
        *B(ARG(0) + 56) = 9;
        *B(ARG(0) + 136) = 0x80;
        *B(ARG(0) + 3) = 0;
        *H(ARG(0) + 6) = 0x78;
        *H(ARG(0) + 10) = 0x98;
        *H(ARG(0) + 12) = 0;
        *H(ARG(0) + 24) = 0;
        *H(ARG(0) + 14) = 0;
        *H(ARG(0) + 26) = 0;
        for (int k = 0; k < 4; k++) {
            *B(ARG(0) + 36 + k) = 0xC0;
            *B(ARG(0) + 42 + k) = 0;
            *B(ARG(0) + 48 + k) = 0xC0;
        }
        ARG(1) = 0xC0;
        ARG(2) = 0x98;
        return;
    }
    if (ARG(1) != ARG(2)) return;
    ARG(2) = (uint32_t)S16(ARG(0) + 14) + 9;
    ARG(3) = (uint32_t)S16(ARG(0) + 26);
    *H(ARG(0) + 14) = (uint16_t)ARG(2);
    ARG(2) = ARG(3) + 3;
    ARG(3) = (uint32_t)S16(ARG(0) + 14);
    *H(ARG(0) + 26) = (uint16_t)ARG(2);
    ARG(2) = (int32_t)ARG(3) < 144;
    ARG(1) += 1;
    if (ARG(2) != 0) return;
    ARG(2) = 0x90;
    *B(ARG(0) + 128) = (uint8_t)ARG(1);
    ARG(1) = 0x38;
    *H(ARG(0) + 14) = 0x90;
    *H(ARG(0) + 26) = 0x38;
    ARG(0) = 0x08E75910u;
    ARG(1) = *H(ARG(0) + 8) + 1;
    *H(ARG(0) + 8) = (uint16_t)ARG(1);
}



void f_0880A6CC(Cpu *c);
void f_08821B6C(Cpu *c);
void f_088D5E44(Cpu *c);

/* Window colours: the three channel rows (+36.., +42.., +48..) for its four corners. */
static void window_colours(Cpu *c, uint32_t w, const uint8_t *mid) {
    for (int k = 0; k < 4; k++) {
        *B(w + 36 + k) = 0;
        *B(w + 42 + k) = mid[k];
        *B(w + 48 + k) = 0;
    }
}

/* (object): the 11-word block of 0x08E75BA0 (0x08E75BCC without bit 1 of +53 of 0x08E75910) kept on the
 * stack; in modes 2 and 6 (+6) with +8 at 1 0x08821B6C (0x09524AE8, the block) and +16 from its second
 * byte; then the +129 handler of 0x08A12D70 (s0..s2 and ra kept at +60, 0x50 frame). */
SFA_FUNC(088430B8, mode_block_then_handler) {
    c->r[29] -= 0x50;
    *W(c->r[29] + 64) = c->r[17];
    c->r[17] = 0x08E75910u;
    *W(c->r[29] + 60) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S8(c->r[17] + 53);
    c->r[5] = 0x08E75BA0u;
    c->r[6] = ARG(0) & 1;
    *W(c->r[29] + 68) = c->r[18];
    *W(c->r[29] + 72) = c->r[31];
    ARG(0) = *H(c->r[17] + 6);
    if (c->r[6] == 0) c->r[5] += 0x2C;
    for (int k = 0; k < 11; k++) *W(c->r[29] + 16 + 4 * k) = *W(c->r[5] + 4 * k);
    if (ARG(0) == 2 || ARG(0) == 6) {
        c->r[5] = 6;
        if (*H(c->r[17] + 8) == 1) {
            c->r[18] = 0x09524AE8u;
            c->r[5] = c->r[29] + 0x10;
            ARG(0) = c->r[18]; f_08821B6C(c);
            *H(c->r[17] + 16) = (uint16_t)(*B(c->r[18] + 1) & 0xFF);
        }
    }
    c->r[5] = *W(((uint32_t)*B(c->r[16] + 129) << 2) + 0x08A12D70u);
    ARG(0) = c->r[16]; rt_call_indirect(c, c->r[5]);
    c->r[16] = *W(c->r[29] + 60);
    c->r[17] = *W(c->r[29] + 64);
    c->r[18] = *W(c->r[29] + 68);
    c->r[31] = *W(c->r[29] + 72);
    c->r[29] += 0x50;
}

/* (window): set up on the first visit (+128; not while +98): shown, layer 7, the 0x12 frame at
 * (0x64, or 0x4C when 0x088D5E44 says so; 0x54), size 0x10 and its colours (+36.. 0, +42.. 0xFF 0xC0
 * 0x80 0xA0, +48.. 0); afterwards its 0x08A12DF0 text by 0x0880A6CC at (0x10, 0x7C, or 0x94) (s0, s1 and
 * ra kept at +32, 0x30 frame). */
SFA_FUNC(088435B0, window_setup_or_text) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 36) = c->r[17];
    c->r[17] = *B(ARG(0) + 128);
    *W(c->r[29] + 32) = c->r[16];
    *W(c->r[29] + 40) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[17] != 0) {
        f_088D5E44(c);
        int low = c->r[2] != 0;
        ARG(0) = 0x08A12DF0u; c->r[5] = 1; c->r[6] = 0x10; c->r[8] = 9;
        c->r[7] = low ? 0x94 : 0x7C;
        c->r[31] = low ? 0x088436C0u : 0x088436A4u; f_0880A6CC(c);
    } else if (*H(c->r[16] + 98) == 0) {
        *B(c->r[16] + 128) = 1;
        *B(c->r[16] + 93) = 1;
        *B(c->r[16] + 2) = 0;
        *B(c->r[16] + 55) = 7;
        c->r[17] = 0xFF;
        *B(c->r[16] + 56) = 0;
        *B(c->r[16] + 136) = 0xFF;
        *B(c->r[16] + 3) = 0;
        ARG(0) = 0x12;
        *H(c->r[16] + 6) = 0x12;
        c->r[5] = 1;
        f_088D5E44(c);
        *H(c->r[16] + 10) = c->r[2] != 0 ? 0x4C : 0x64;
        *H(c->r[16] + 12) = 0;
        *H(c->r[16] + 24) = 0;
        *H(c->r[16] + 14) = 0x54;
        *H(c->r[16] + 26) = 0x10;
        for (int k = 0; k < 4; k++) { *B(c->r[16] + 36 + k) = 0; *B(c->r[16] + 48 + k) = 0; }
        *B(c->r[16] + 42) = 0xFF;
        *B(c->r[16] + 43) = 0xC0;
        *B(c->r[16] + 44) = 0x80;
        *B(c->r[16] + 45) = 0xA0;
        ARG(0) = 0xA0; c->r[5] = 0x80;
    } else {
        ARG(0) = c->r[17] + 1;
    }
    c->r[16] = *W(c->r[29] + 32);
    c->r[17] = *W(c->r[29] + 36);
    c->r[31] = *W(c->r[29] + 40);
    c->r[29] += 0x30;
}

/* (window): shown (+93) while its row +98 is within the page of 6 of 0x0951CE28 (+26 * 3 + +27 against
 * the +28 count); in mode 2 (+2) the rows other than the pick (mod 6) get the dim colours
 * (0x80 0x40 0x20 0x30), the pick (and every row in other modes) the bright ones (0xFF 0x80 0x40 0x60). */
SFA_FUNC(08842CE4, menu_row_colours) {
    static const uint8_t bright[4] = { 0xFF, 0x80, 0x40, 0x60 }, dim[4] = { 0x80, 0x40, 0x20, 0x30 };
    c->r[9] = 0x0951CE28u;
    c->r[10] = (uint32_t)S8(c->r[9] + 28);
    ARG(3) = 6;
    DIV(c, c->r[10], ARG(3));
    ARG(1) = (uint32_t)S8(c->r[9] + 26);
    c->r[8] = ARG(1) * 3 + (uint32_t)S8(c->r[9] + 27);
    ARG(2) = 0x80;
    c->r[11] = c->lo * 6;
    c->r[2] = c->lo * 2;
    ARG(1) = 0x40;
    if ((int32_t)c->r[8] < (int32_t)c->r[11]) {
        *B(ARG(0) + 93) = 1;
    } else {
        DIV(c, c->r[10], ARG(3));
        c->r[10] = (int32_t)*H(ARG(0) + 98) < (int32_t)c->hi;
        *B(ARG(0) + 93) = c->r[10] != 0 ? 1 : 0;
    }
    c->r[10] = 2;
    c->r[9] = *H(c->r[9] + 2);
    int picked = 0;
    if (c->r[9] == 2) {
        DIV(c, c->r[8], ARG(3));
        ARG(3) = *H(ARG(0) + 98);
        c->r[8] = c->hi;
        picked = c->r[8] != ARG(3);
    }
    if (picked) {
        window_colours(c, ARG(0), dim);
        ARG(1) = 0x30;
    } else {
        ARG(3) = 0xFF;
        window_colours(c, ARG(0), bright);
    }
}

/* (window): the title window (shown, layer 7, +56 8, +136 0x80, frame 0x78 at 0xA8) with its corner
 * colours (0xC0 0xC0 0x40 0x40 over 1s), also kept at 0x08B0263C.. 0x08B02647; with +131 (cleared) it
 * opens (+129, size 0x9A by 0x58), else +129 clear and no size. */
SFA_FUNC(08843464, title_window_setup) {
    static const uint8_t top[4] = { 0xC0, 0xC0, 0x40, 0x40 };
    *B(ARG(0) + 93) = 1;
    *B(ARG(0) + 55) = 7;
    *B(ARG(0) + 56) = 8;
    *B(ARG(0) + 136) = 0x80;
    *H(ARG(0) + 6) = 0x78;
    *H(ARG(0) + 10) = 0xA8;
    for (int k = 0; k < 4; k++) {
        *B(ARG(0) + 36 + k) = top[k];
        *B(0x08B0263Cu + k) = top[k];
        *B(ARG(0) + 42 + k) = 1;
        *B(0x08B02640u + k) = 1;
        *B(ARG(0) + 48 + k) = 1;
        *B(0x08B02644u + k) = 1;
    }
    ARG(2) = 0x08B0263Cu; ARG(3) = 0x08B02640u; c->r[8] = 0x08B02644u; c->r[9] = 0x40;
    ARG(1) = 1;
    ARG(2) = *B(ARG(0) + 131);
    int open = ARG(2) != 0;
    *B(ARG(0) + 129) = open ? 1 : 0;
    static const uint16_t sz[8] = { 12, 24, 14, 26, 16, 28, 18, 30 };
    for (int k = 0; k < 8; k++) *H(ARG(0) + sz[k]) = 0;
    if (open) {
        *H(ARG(0) + 14) = 0x9A;
        *H(ARG(0) + 26) = 0x58;
        *B(ARG(0) + 131) = 0;
        ARG(1) = 0x9A; ARG(2) = 0x58;
    }
}



void f_0882196C(Cpu *c);
void f_08822EAC(Cpu *c);
void f_089CEF04(Cpu *c);

static void tail_s0_s1_tails475(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (object): the burst: shown at the first point of 0x08AB621C flying (+96 0x80000, +100 -0x80000, 32
 * at +82) with 0x089CEF04 (+116), and five 0x49 objects of kind 0x27 copied from it (+118, +119, +86,
 * +148, +24, +9, +14, +13, +12, speeds) at the other points, each with 0x089CEF04 (s0..s4 and ra kept
 * at +16, 0x30 frame). */
SFA_FUNC(089CD538, burst_six_points) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 32) = c->r[20];
    c->r[16] = ARG(0);
    c->r[20] = 1;
    *W(c->r[29] + 28) = c->r[19];
    *B(c->r[16] + 4) = 1;
    c->r[19] = 0x08AB621Cu;
    *H(c->r[16] + 18) = (uint16_t)S16(c->r[19]);
    *H(c->r[16] + 22) = (uint16_t)S16(c->r[19] + 2);
    *W(c->r[16] + 96) = 0x80000;
    *W(c->r[16] + 100) = 0xFFF80000u;
    *W(c->r[29] + 24) = c->r[18];
    c->r[18] = 0x20;
    c->r[5] = *B(c->r[16] + 116);
    *H(c->r[16] + 82) = 0x20;
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 36) = c->r[31];
    ARG(0) = c->r[16]; f_089CEF04(c);
    for (c->r[17] = 1; (int32_t)c->r[17] < 6; c->r[17]++) {
        ARG(0) = 0x49; c->r[5] = 0x27;
        f_08822EAC(c);
        ARG(0) = c->r[2];
        if (ARG(0) == 0) continue;
        *B(ARG(0) + 4) = (uint8_t)c->r[20];
        *B(ARG(0) + 118) = *B(c->r[16] + 118);
        *B(ARG(0) + 119) = *B(c->r[16] + 119);
        *H(ARG(0) + 86) = *H(c->r[16] + 86);
        *W(ARG(0) + 148) = *W(c->r[16] + 148);
        *H(ARG(0) + 24) = *H(c->r[16] + 24);
        *B(ARG(0) + 9) = *B(c->r[16] + 9);
        *B(ARG(0) + 14) = *B(c->r[16] + 14);
        *B(ARG(0) + 13) = *B(c->r[16] + 13);
        *B(ARG(0) + 12) = (uint8_t)S8(c->r[16] + 12);
        *W(ARG(0) + 96) = *W(c->r[16] + 96);
        *W(ARG(0) + 100) = *W(c->r[16] + 100);
        c->r[5] = (c->r[17] << 2) + c->r[19];
        c->r[6] = (uint32_t)S16(c->r[5]);
        *H(ARG(0) + 18) = (uint16_t)c->r[6];
        c->r[5] = (uint32_t)S16(c->r[5] + 2);
        *H(ARG(0) + 82) = (uint16_t)c->r[18];
        *H(ARG(0) + 22) = (uint16_t)c->r[5];
        c->r[5] = *B(c->r[16] + 116);
        f_089CEF04(c);
    }
    for (int k = 0; k < 5; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}

/* (entry, +92 the player): the row +10 is shown while within the side's count (0x09517A28 / 0x09517A50
 * by the player's +337), else step 2: the next step, set up (look 7, shown, frame +11 0x0B) at x 0x98
 * (0xE8 on side 1) and 0xA0 less the 0x08A2521C half up, 0x0882196C with the row's character frame of
 * +16 of 0x08A29FC4; +160 0x80 when the other side's +2 is under the row + 1 (s0, s1 and ra kept at
 * +16). */
SFA_FUNC(08883EE4, ranking_row_setup) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *W(c->r[16] + 92);
    c->r[6] = (uint32_t)S8(c->r[5] + 337);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = *B(c->r[16] + 10);
    if (c->r[6] != 0) { c->r[6] = 0x09517A50u; c->r[17] = 0x09517A28u; }
    else { c->r[6] = 0x09517A28u; c->r[17] = 0x09517A50u; }
    c->r[7] = (int32_t)S8(c->r[6]) < (int32_t)ARG(0);
    if (c->r[7] != 0) {
        ARG(0) = 2;
        *B(c->r[16] + 4) = 2;
        tail_s0_s1_tails475(c);
        return;
    }
    c->r[8] = 1;
    *B(c->r[16] + 4) = (uint8_t)(*B(c->r[16] + 4) + 1);
    *W(c->r[16] + 148) = 0;
    *H(c->r[16] + 86) = 0xB;
    *W(c->r[16] + 164) = 1;
    *H(c->r[16] + 20) = 0;
    *H(c->r[16] + 16) = 0;
    *H(c->r[16] + 38) = 0;
    *B(c->r[16] + 15) = 0;
    *B(c->r[16] + 14) = 0;
    *B(c->r[16] + 13) = 0;
    *B(c->r[16] + 11) = 0;
    *B(c->r[16] + 9) = 0;
    *H(c->r[16] + 24) = 7;
    *B(c->r[16] + 12) = 0;
    *B(c->r[16] + 78) = 0xFF;
    c->r[7] = (uint32_t)S8(c->r[5] + 337);
    *H(c->r[16] + 18) = c->r[7] != 0 ? 0xE8 : 0x98;
    c->r[5] = (uint32_t)S16(ARG(0) + ARG(0) + 0x08A2521Cu);
    c->r[7] = 0xA0;
    *H(c->r[16] + 22) = (uint16_t)(c->r[7] - c->r[5]);
    *B(c->r[16] + 12) = 0;
    *B(c->r[16] + 13) = 0;
    ARG(0) = (uint32_t)S8(c->r[6] + ARG(0) + 3) << 3;
    c->r[5] = *W(0x08A29FC4u + 16) + ARG(0);
    ARG(0) = c->r[16]; f_0882196C(c);
    ARG(0) = *B(c->r[16] + 10) + 1;
    c->r[5] = (uint32_t)S8(c->r[17] + 2);
    ARG(0) = (int32_t)c->r[5] < (int32_t)ARG(0);
    if (ARG(0) == 0) { ARG(0) = 0x80; *B(c->r[16] + 160) = 0x80; }
    else ARG(0) = 0x80;
    tail_s0_s1_tails475(c);
}



void f_0880A6CC(Cpu *c);
void f_08821424(Cpu *c);
void f_0882196C(Cpu *c);
void f_08823338(Cpu *c);
void f_088233BC(Cpu *c);
void f_088D5E44(Cpu *c);
void f_089FB6A8(Cpu *c);
void f_089FB928(Cpu *c);
void f_089FBA04(Cpu *c);

static void frame_out_tails476(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void tail_s0_s1_tails476(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* a * b into lo/hi, the low word back. */
static uint32_t mul_lo(Cpu *c, uint32_t a, uint32_t b) {
    int64_t m = (int64_t)(int32_t)a * (int32_t)b;
    c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
    return c->lo;
}

/* The grid cell's look for 0x08841E4C: the (row * 6 + col)-th set bit of the +20 mask of 0x0951CE28
 * (32 at most) picks the half of 0x08A11F80 for +84, shown by 0x08821424; the registers as the two
 * copies in the original (idx, count, tries, mask, one, base). */
static void grid_cell_look(Cpu *c, int ri, int rc, int rt, int rm, int r1, int rb, uint32_t back) {
    c->r[ri] = 0; c->r[rc] = 0; c->r[rt] = 0;
    c->r[rm] = *W(c->r[17] + 20);
    c->r[r1] = 1;
    c->r[rb] = 0x08A11F80u;
    for (;;) {
        c->r[11] = c->r[r1] << (c->r[ri] & 31);
        c->r[11] = c->r[rm] & c->r[11];
        if (c->r[11] != 0) {
            DIV(c, c->r[18], c->r[19]);
            c->r[11] = c->lo;
            c->r[2] = c->r[11] + c->r[11];
            c->r[11] = (c->r[11] + c->r[2]) * 2 + ARG(0);
            int hit = c->r[rc] == c->r[11];
            c->r[rc] += 1;
            if (hit) break;
        }
        c->r[rt] += 1;
        c->r[11] = (int32_t)c->r[rt] < 32;
        c->r[ri] += 1;
        if (c->r[11] == 0) break;
    }
    ARG(0) = c->r[ri] + c->r[ri] + c->r[rb];
    c->r[5] = *H(ARG(0));
    ARG(0) = c->r[16];
    *H(c->r[16] + 84) = (uint16_t)c->r[5];
    c->r[31] = back; f_08821424(c);
}

/* One radar point: the stat (at least 8) as a float in f14 (f12 for the last). */
static void radar_stat(Cpu *c, int f, gaddr at) {
    c->r[19] = (uint32_t)S16(at);
    if ((int32_t)c->r[19] < 8) c->r[19] = 8;
    c->f[f] = c->r[19];
    FSET(c, f, (float)(int32_t)c->f[f]);
}

/* 1 when the menu mode (+8 of 0x08E75910) is one of the three (or, with 0x088D5E44, the two) given. */
static int mode_in(uint32_t mode, const uint16_t *set, int n) {
    for (int k = 0; k < n; k++) if (mode == set[k]) return 1;
    return 0;
}

/* (object, x, y): r2 the 8-bit angle from the object (+18, +22) to the point: 0x40 / 0xC0 straight
 * across, else the octant of the signs and the 0x08A85EE0 / 0x08A85EE4 tables with the ratio of the
 * smaller to the larger distance * 32. */
SFA_FUNC(08961498, angle_to_point) {
    ARG(3) = (uint32_t)S16(ARG(0) + 18);
    ARG(1) = (uint32_t)(int32_t)(int16_t)ARG(1);
    ARG(2) = (uint32_t)(int32_t)(int16_t)ARG(2);
    c->r[8] = (uint32_t)S16(ARG(0) + 22);
    ARG(2) -= c->r[8];
    ARG(0) = ARG(1) - ARG(3);
    if (ARG(2) == 0) {
        c->r[2] = (int32_t)ARG(0) > 0 ? 0x40 : 0xC0;
        return;
    }
    ARG(3) = (int32_t)ARG(2) >= 0 ? 0 : 0x80;
    c->r[2] = ARG(3);
    ARG(1) = (int32_t)ARG(2) < 0 ? 0 - ARG(2) : ARG(2);
    if (ARG(0) == 0) return;
    ARG(2) = (uint32_t)((int32_t)ARG(3) >> 1);
    ARG(2) = (int32_t)ARG(0) < 0 ? (ARG(2) | 0x80) & 0xFF : ARG(2) & 0xFF;
    ARG(3) = (int32_t)ARG(0) < 0 ? 0 - ARG(0) : ARG(0);
    ARG(0) = ARG(3);
    c->r[8] = (int32_t)ARG(3) < (int32_t)ARG(1);
    if (ARG(0) == ARG(1)) {
        ARG(0) = (uint32_t)((int32_t)ARG(2) >> 6) + 0x08A85EE0u;
        ARG(1) = 0x08A85EE0u;
        c->r[2] = *B(ARG(0));
        return;
    }
    ARG(2) = (uint32_t)((int32_t)ARG(2) >> 1);
    if (c->r[8] != 0) {
        ARG(2) &= 0xFF;
        ARG(0) = ARG(1);
        c->r[8] = ARG(2) & 0xE0;
        ARG(1) = ((uint32_t)((int32_t)c->r[8] >> 5) | ((ARG(2) & 0x1F) << 3)) & 0xFF;
        ARG(2) = ARG(3) << 16;
    } else {
        ARG(2) |= 0x80;
        ARG(3) = ARG(2) & 0xFF;
        ARG(2) = ARG(1) << 16;
        c->r[8] = ARG(3) & 0xE0;
        ARG(1) = ((uint32_t)((int32_t)c->r[8] >> 5) | ((ARG(3) & 0x1F) << 3)) & 0xFF;
    }
    DIV(c, ARG(2), ARG(0));
    ARG(1) = *B(ARG(1) + 0x08A85EE4u);
    ARG(2) = ARG(1) & 1;
    ARG(3) = c->lo << 5;
    ARG(0) = (((ARG(3) & 0xFFFF0000u) >> 16) | ((ARG(3) & 0xFFFF) << 16)) & 0x1F;
    if (ARG(2) != 0) {
        ARG(1) = (ARG(1) - 1) & 0xFF;
        c->r[2] = (ARG(1) - ARG(0)) & 0xFF;
    } else {
        c->r[2] = (ARG(1) + ARG(0)) & 0xFF;
    }
}

/* (window): in mode 1 sub 2 or mode 4 (+8/+10 of 0x08E75910) the yes/no prompt (0x08A12DBE with +9 -0x64,
 * then 0x089FE9D4 / 0x089FE9D8 lit by the choice +1 of 0x09524AE8, +10 0x85 / 0x67); otherwise the five
 * 12-byte entries of 0x08A12D78 drawn with the chosen one lit and +10 from 0x08A12DB4 (s0..s3 and ra kept
 * at +32, 0x40 frame). */
SFA_FUNC(088432FC, prompt_or_list_texts) {
    c->r[29] -= 0x40;
    *W(c->r[29] + 32) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 0x08E75910u;
    *W(c->r[29] + 36) = c->r[17];
    c->r[5] = *H(ARG(0) + 8);
    c->r[17] = 0x08A12D78u;
    *W(c->r[29] + 40) = c->r[18];
    c->r[18] = 0x09524AE8u;
    c->r[6] = 1;
    *W(c->r[29] + 44) = c->r[19];
    *W(c->r[29] + 48) = c->r[31];
    int prompt = (c->r[5] == c->r[6] && *H(ARG(0) + 10) == 2) || c->r[5] == 4;
    if (prompt) {
        ARG(0) = 0x08A12DBEu;
        *B(ARG(0) + 9) = 0x9C;
        c->r[5] = 3; c->r[6] = 0x8A; c->r[7] = 0x52; c->r[8] = 9;
        f_0880A6CC(c);
        c->r[5] = *B(c->r[18] + 1);
        c->r[8] = c->r[5] == 0 ? 3 : 9;
        ARG(0) = 0x089FE9D4u; c->r[5] = 3; c->r[6] = 0xAE; c->r[7] = 0x6C;
        f_0880A6CC(c);
        c->r[5] = *B(c->r[18] + 1);
        c->r[8] = c->r[5] != 0 ? 3 : 9;
        ARG(0) = 0x089FE9D8u; c->r[5] = 3; c->r[6] = 0xB4; c->r[7] = 0x8A;
        f_0880A6CC(c);
        c->r[5] = *B(c->r[18] + 1);
        ARG(0) = c->r[5] == 0 ? 0x85 : 0x67;
        *H(c->r[16] + 10) = (uint16_t)ARG(0);
    } else {
        c->r[19] = 0;
        do {
            c->r[5] = *B(c->r[18] + 1);
            c->r[8] = c->r[19] == c->r[5] ? 3 : 9;
            ARG(0) = *W(c->r[17]);
            c->r[5] = *B(c->r[17] + 4);
            c->r[6] = (uint32_t)S16(c->r[17] + 6);
            c->r[7] = (uint32_t)S16(c->r[17] + 8);
            f_0880A6CC(c);
            c->r[19] = (c->r[19] + 1) & 0xFF;
            c->r[17] += 0xC;
            c->r[5] = (int32_t)c->r[19] < 5;
        } while (c->r[5] != 0);
        ARG(0) = *B(c->r[18] + 1);
        c->r[5] = 0x08A12DB4u;
        *H(c->r[16] + 10) = (uint16_t)S16(ARG(0) + ARG(0) + c->r[5]);
    }
    c->r[16] = *W(c->r[29] + 32);
    c->r[17] = *W(c->r[29] + 36);
    c->r[18] = *W(c->r[29] + 40);
    c->r[19] = *W(c->r[29] + 44);
    c->r[31] = *W(c->r[29] + 48);
    c->r[29] += 0x40;
}

/* (counter): the win counter shown (look 7 at (0x100, 0xC8), frame list 0x08B026D4 at +156): the side's
 * wins (+478 of 0x092E3EA0 / 0x092E4338, +116 when 2 or more) as three digit glyphs 0x232 + digit
 * (leading zeros blank 0x4000) at -0x60, -0x20 and 0x20 (the last marked 0x8000), then 0x0882196C
 * (0x08A25198). */
SFA_FUNC(08883C0C, win_counter_setup) {
    c->r[29] -= 0x20;
    *B(ARG(0) + 4) = (uint8_t)(*B(ARG(0) + 4) + 1);
    c->r[10] = 1;
    *B(ARG(0) + 9) = 1;
    *H(ARG(0) + 86) = 8;
    *W(ARG(0) + 148) = 6;
    *B(ARG(0) + 14) = 0;
    *B(ARG(0) + 13) = 3;
    *B(ARG(0) + 12) = 1;
    *H(ARG(0) + 24) = 7;
    *H(ARG(0) + 18) = 0x100;
    *H(ARG(0) + 22) = 0xC8;
    *H(ARG(0) + 20) = 0;
    c->r[8] = 0x08B026D4u;
    *H(ARG(0) + 16) = 0;
    *W(ARG(0) + 156) = c->r[8];
    ARG(1) = (uint32_t)S8(0x08E75910u + 53);
    ARG(3) = 0x20;
    c->r[9] = ARG(1) & 1;
    ARG(2) = 0x232;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = c->r[8] + 6;
    c->r[9] = *H((c->r[9] != 0 ? 0x092E3EA0u : 0x092E4338u) + 478);
    c->r[11] = c->r[9] < 2u;
    *B(ARG(0) + 116) = c->r[11] != 0 ? 0 : (uint8_t)c->r[10];
    c->r[10] = 0x64;
    DIVU(c, c->r[9], c->r[10]);
    c->r[2] = 0xA;
    c->r[11] = 0xFFFFFFA0u;
    *H(c->r[8]) = (uint16_t)c->r[11];
    *H(c->r[8] + 2) = (uint16_t)ARG(3);
    c->r[3] = c->hi;
    DIVU(c, c->r[9], c->r[10]);
    c->r[11] = c->lo;
    DIVU(c, c->r[3], c->r[2]);
    c->r[11] += 0x232;
    c->r[10] = c->lo;
    DIVU(c, c->r[3], c->r[2]);
    c->r[10] += 0x232;
    c->r[9] = c->hi + 0x232;
    if (c->r[11] == ARG(2)) { c->r[2] = 0x4000; *H(c->r[8] + 4) = 0x4000; }
    else *H(c->r[8] + 4) = (uint16_t)c->r[11];
    c->r[8] = ARG(1);
    ARG(1) = 0xFFFFFFE0u;
    *H(c->r[8]) = (uint16_t)ARG(1);
    *H(c->r[8] + 2) = (uint16_t)ARG(3);
    if (c->r[11] == ARG(2) && c->r[10] == ARG(2)) { ARG(1) = 0x4000; *H(c->r[8] + 4) = 0x4000; }
    else *H(c->r[8] + 4) = (uint16_t)c->r[10];
    ARG(1) = c->r[8] + 6;
    *H(ARG(1)) = (uint16_t)ARG(3);
    ARG(2) = c->r[9] | 0x8000;
    *H(ARG(1) + 2) = (uint16_t)ARG(3);
    *H(ARG(1) + 4) = (uint16_t)ARG(2);
    ARG(1) = 0x08A25198u;
    f_0882196C(c);
    frame_out_tails476(c);
}

/* (fader, scene): until its +82 step passes +137 (then step 2) the +136 * 16 colours of the scene's
 * (+284) +80 palette faded towards their grey by +82 / +137 into palette entry +120 of 0x092DF980, the
 * dirty flag at 0x092E0980 set and +82 on. */
SFA_FUNC(089CEC04, palette_fade_to_grey) {
    ARG(2) = *B(ARG(0) + 120);
    c->r[8] = (uint32_t)S8(ARG(0) + 80);
    ARG(3) = (ARG(2) << 5) + 0x092DF980u;
    ARG(1) = *W(ARG(1) + 284);
    c->r[9] = (uint32_t)S8(ARG(0) + 136);
    ARG(2) = ARG(1) + (c->r[8] << 5);
    ARG(1) = c->r[9] << 4;
    c->r[8] = (uint32_t)S8(ARG(0) + 137);
    c->r[9] = (uint32_t)S16(ARG(0) + 82);
    c->r[8] = (int32_t)c->r[8] < (int32_t)c->r[9];
    ARG(1) &= 0xFFFF;
    if (c->r[8] != 0) {
        ARG(1) = 2;
        *B(ARG(0) + 4) = 2;
        return;
    }
    c->r[3] = 0;
    c->r[8] = (int32_t)c->r[3] < (int32_t)ARG(1);
    if (c->r[8] != 0) {
        do {
            c->r[9] = *H(ARG(2));
            c->r[10] = (uint32_t)((int32_t)c->r[9] >> 5) & 0x1F;
            c->r[11] = (uint32_t)((int32_t)c->r[9] >> 10) & 0x1F;
            c->r[2] = (uint32_t)((int32_t)c->r[9] >> 15) & 0xFF;
            c->r[9] &= 0x1F;
            c->r[8] = (uint32_t)((int32_t)(c->r[11] * 2 + c->r[10] * 12 + c->r[9] * 2) >> 5) & 0xFF;
            c->r[12] = (int32_t)c->r[8] < 32;
            if (c->r[12] == 0) c->r[8] = 0x1F;
            c->r[12] = (uint32_t)S16(ARG(0) + 82);
            c->r[13] = c->r[8] - c->r[11];
            c->r[15] = mul_lo(c, c->r[13], c->r[12]);
            c->r[13] = c->r[8] - c->r[10];
            c->r[14] = (uint32_t)S8(ARG(0) + 137);
            c->r[8] -= c->r[9];
            c->r[13] = mul_lo(c, c->r[13], c->r[12]);
            DIV(c, c->r[15], c->r[14]);
            c->r[2] <<= 15;
            c->r[3] = (c->r[3] + 1) & 0xFFFF;
            ARG(2) += 2;
            c->r[15] = (int32_t)c->r[3] < (int32_t)ARG(1);
            c->r[24] = c->lo;
            c->r[8] = mul_lo(c, c->r[8], c->r[12]);
            DIV(c, c->r[13], c->r[14]);
            c->r[11] = (((c->r[11] + c->r[24]) & 0xFF) << 10) + c->r[2];
            c->r[2] = c->lo;
            DIV(c, c->r[8], c->r[14]);
            c->r[8] = (((c->r[10] + c->r[2]) & 0xFF) << 5) + c->r[11];
            c->r[10] = c->lo;
            c->r[9] = (c->r[9] + c->r[10]) & 0xFF;
            c->r[8] += c->r[9];
            *H(ARG(3)) = (uint16_t)c->r[8];
            ARG(3) += 2;
        } while (c->r[15] != 0);
    }
    ARG(1) = 1;
    *W(0x092E0980u) = ARG(1);
    ARG(1) = (uint32_t)S16(ARG(0) + 82) + 1;
    *H(ARG(0) + 82) = (uint16_t)ARG(1);
}

/* (cell, +82 its index): in the six-wide grid of 0x0951CE28 (+26 / +27 the cursor, +28 the count) a
 * cell before the cursor's row, or in its row up to the count's remainder, gets its look (above); all
 * are lit (0xFF) except on the +2 step 2 page where only the cursor's column is (others 0x80) (s0..s3
 * and ra kept at +16, 0x30 frame). */
SFA_FUNC(08841E4C, grid_cell_step) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 0x0951CE28u;
    c->r[5] = (uint32_t)S8(c->r[17] + 28);
    *W(c->r[29] + 28) = c->r[19];
    c->r[19] = 6;
    DIV(c, c->r[5], c->r[19]);
    c->r[6] = (uint32_t)S8(c->r[17] + 26);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[6] * 3;
    *W(c->r[29] + 24) = c->r[18];
    c->r[18] = (uint32_t)S8(c->r[17] + 27);
    c->r[18] = ARG(0) + c->r[18];
    *W(c->r[29] + 32) = c->r[31];
    c->r[6] = c->lo * 6;
    c->r[6] = (int32_t)c->r[18] < (int32_t)c->r[6];
    ARG(0) = (uint32_t)S16(c->r[16] + 82);
    if (c->r[6] != 0) {
        c->r[10] = 0x08A10000u;
        grid_cell_look(c, 5, 6, 7, 8, 9, 10, 0x08841FACu);
    } else {
        DIV(c, c->r[5], c->r[19]);
        c->r[5] = c->hi;
        c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
        int in_row = c->r[5] != 0;
        c->r[5] = 0x08A10000u;
        if (in_row) grid_cell_look(c, 10, 9, 8, 7, 6, 5, 0x08841F30u);
    }
    ARG(0) = *H(c->r[17] + 2);
    c->r[5] = 2;
    int page2 = ARG(0) == c->r[5];
    ARG(0) = 0xFF;
    if (page2) {
        DIV(c, c->r[18], c->r[19]);
        ARG(0) = (uint32_t)S16(c->r[16] + 82);
        c->r[5] = c->hi;
        ARG(0) = c->r[5] != ARG(0) ? 0x80 : 0xFF;
    }
    *B(c->r[16] + 163) = (uint8_t)ARG(0);
    *B(c->r[16] + 162) = (uint8_t)ARG(0);
    *B(c->r[16] + 161) = (uint8_t)ARG(0);
    for (int k = 0; k < 4; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

/* (chart): the five-point stat chart of the +16 fighter of 0x0951CE28: each stat (+38..+46, at least 8)
 * along its spoke (x +12..+20 by 0 / 0.473 / 0.293 / -0.293 / -0.473, y +24..+32 by -0.5 / -0.154 /
 * 0.4 / 0.4 / -0.154), +93 set, then each x scaled through the double pair at 0x08A12CD8 (s0..s3 and
 * ra kept at the 0x20 frame). */
SFA_FUNC(08842A1C, stat_chart_points) {
    c->r[29] -= 0x20;
    c->r[5] = *W(0x0951CE28u + 16);
    c->r[6] = 0xBE1D036Au;
    c->f[13] = c->r[6];
    *W(c->r[29] + 12) = c->r[19];
    c->r[6] = 0x3ECCCCCDu;
    c->f[12] = c->r[6];
    *W(c->r[29]) = c->r[16];
    *W(c->r[29] + 4) = c->r[17];
    *W(c->r[29] + 8) = c->r[18];
    *W(c->r[29] + 16) = c->r[31];
    radar_stat(c, 14, c->r[5] + 38);
    c->r[6] = 0xBF000000u;
    c->f[15] = c->r[6];
    *H(ARG(0) + 12) = 0;
    FSET(c, 14, FS(c, 14) * FS(c, 15));
    c->f[14] = (uint32_t)CVT_TRUNC(c, FS(c, 14));
    c->r[6] = c->f[14];
    *H(ARG(0) + 24) = (uint16_t)c->r[6];
    static const uint32_t kx[3] = { 0x3EF258BFu, 0x3E962FC9u, 0xBE962FC9u };
    static const int fy[3] = { 13, 12, 12 };
    for (int k = 0; k < 3; k++) {
        radar_stat(c, 14, c->r[5] + 40 + 2 * (uint32_t)k);
        c->r[6] = kx[k];
        c->f[15] = c->r[6];
        FSET(c, 15, FS(c, 14) * FS(c, 15));
        int out = k == 2 ? 12 : 14;
        FSET(c, out, FS(c, 14) * FS(c, fy[k]));
        c->f[15] = (uint32_t)CVT_TRUNC(c, FS(c, 15));
        c->f[out] = (uint32_t)CVT_TRUNC(c, FS(c, out));
        c->r[6] = c->f[15];
        *H(ARG(0) + 14 + 2 * (uint32_t)k) = (uint16_t)c->r[6];
        c->r[6] = c->f[out];
        *H(ARG(0) + 26 + 2 * (uint32_t)k) = (uint16_t)c->r[6];
    }
    radar_stat(c, 12, c->r[5] + 46);
    c->r[5] = 0xBEF258BFu;
    c->f[14] = c->r[5];
    c->r[6] = 1;
    FSET(c, 14, FS(c, 12) * FS(c, 14));
    *B(ARG(0) + 93) = 1;
    c->r[17] = *W(0x08A12CDCu);
    c->r[16] = *W(0x08A12CD8u);
    FSET(c, 12, FS(c, 12) * FS(c, 13));
    c->f[14] = (uint32_t)CVT_TRUNC(c, FS(c, 14));
    c->r[19] = 0;
    c->r[18] = ARG(0);
    c->f[12] = (uint32_t)CVT_TRUNC(c, FS(c, 12));
    c->r[5] = c->f[14];
    *H(ARG(0) + 20) = (uint16_t)c->r[5];
    c->r[5] = c->f[12];
    *H(ARG(0) + 32) = (uint16_t)c->r[5];
    do {
        ARG(0) = (uint32_t)S16(c->r[18] + 12);
        f_089FB928(c);
        c->r[5] = c->r[3]; c->r[7] = c->r[17]; ARG(0) = c->r[2]; c->r[6] = c->r[16];
        f_089FB6A8(c);
        c->r[5] = c->r[3]; ARG(0) = c->r[2];
        f_089FBA04(c);
        *H(c->r[18] + 12) = (uint16_t)c->r[2];
        c->r[19] += 1;
        ARG(0) = (int32_t)c->r[19] < 5;
        c->r[18] += 2;
    } while (ARG(0) != 0);
    c->r[16] = *W(c->r[29]);
    c->r[17] = *W(c->r[29] + 4);
    c->r[18] = *W(c->r[29] + 8);
    c->r[19] = *W(c->r[29] + 12);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (prompt window): in mode 7 only: on its first step (+128) the yes/no window set up (layer 7, frame
 * 9, at (0x7C, 0x94), 0x88 x 0x18, the 0x80 / 0x40 / 0xF0 colours); later placed by the choice (+10 of
 * 0x08E75910: 0x7C / 0x94), its +48 glow pulsing between 0x80 and 0xF0 by 2 (+130 the way), and the
 * two answers 0x089FE9E0 / 0x089FE9E8 drawn lit by the choice (0x08A12E1C) on layer 2 (s0..s2 and ra
 * kept at +32, 0x30 frame). */
SFA_FUNC(0884392C, yes_no_window_step) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 32) = c->r[16];
    c->r[16] = 0x08E75910u;
    c->r[6] = *H(c->r[16] + 8);
    c->r[5] = 7;
    *W(c->r[29] + 36) = c->r[17];
    *W(c->r[29] + 40) = c->r[18];
    *W(c->r[29] + 44) = c->r[31];
    if (c->r[6] == c->r[5]) {
        c->r[5] = *B(ARG(0) + 128);
        int first = c->r[5] == 0;
        c->r[5] += 1;
        if (first) {
            c->r[6] = 1;
            *B(ARG(0) + 128) = (uint8_t)c->r[5];
            *B(ARG(0) + 93) = 1;
            *B(ARG(0) + 2) = 0;
            *B(ARG(0) + 55) = 7;
            *B(ARG(0) + 56) = 9;
            *B(ARG(0) + 136) = 0x80;
            *B(ARG(0) + 3) = 0;
            *H(ARG(0) + 6) = 0x7C;
            *H(ARG(0) + 10) = 0x94;
            for (int k = 3; k >= 0; k--) *B(ARG(0) + 36 + (uint32_t)k) = 0x80;
            for (int k = 3; k >= 0; k--) *B(ARG(0) + 42 + (uint32_t)k) = 0x40;
            for (int k = 3; k >= 0; k--) *B(ARG(0) + 48 + (uint32_t)k) = 0xF0;
            *H(ARG(0) + 12) = 0;
            *H(ARG(0) + 24) = 0;
            *H(ARG(0) + 14) = 0x88;
            *H(ARG(0) + 26) = 0x18;
            *B(ARG(0) + 130) = 0;
            c->r[5] = 0x88; c->r[6] = 0x18; c->r[7] = 0x94;
        } else {
            c->r[7] = *H(c->r[16] + 10);
            c->r[5] = *B(ARG(0) + 48);
            c->r[6] = *B(ARG(0) + 130);
            c->r[17] = 0x08A12E1Cu;
            c->r[7] = c->r[7] != 0 ? 0x7C : 0x94;
            *H(ARG(0) + 10) = (uint16_t)c->r[7];
            *B(ARG(0) + 136) = (uint8_t)c->r[5];
            if (c->r[6] == 0) {
                c->r[5] = (uint32_t)(int32_t)(int16_t)(c->r[5] - 2);
                c->r[7] = (int32_t)c->r[5] < 128;
                if (c->r[7] != 0) {
                    c->r[5] = c->r[6] ^ 1;
                    c->r[6] = 0x80;
                    *B(ARG(0) + 130) = (uint8_t)c->r[5];
                    for (int k = 3; k >= 0; k--) *B(ARG(0) + 48 + (uint32_t)k) = 0x80;
                } else {
                    for (int k = 3; k >= 0; k--) *B(ARG(0) + 48 + (uint32_t)k) = (uint8_t)c->r[5];
                }
            } else {
                c->r[5] = (uint32_t)(int32_t)(int16_t)(c->r[5] + 2);
                c->r[7] = (int32_t)c->r[5] < 241;
                if (c->r[7] != 0) {
                    for (int k = 3; k >= 0; k--) *B(ARG(0) + 48 + (uint32_t)k) = (uint8_t)c->r[5];
                } else {
                    c->r[5] = c->r[6] ^ 1;
                    c->r[6] = 0xF0;
                    *B(ARG(0) + 130) = (uint8_t)c->r[5];
                    for (int k = 3; k >= 0; k--) *B(ARG(0) + 48 + (uint32_t)k) = 0xF0;
                }
            }
            ARG(0) = *H(c->r[16] + 10);
            c->r[8] = *B(ARG(0) + c->r[17]);
            c->r[18] = 2;
            ARG(0) = 0x089FE9E0u; c->r[5] = 2; c->r[6] = 0x88; c->r[7] = 0x60;
            f_0880A6CC(c);
            *B(c->r[2] + 12) = (uint8_t)c->r[18];
            ARG(0) = (*H(c->r[16] + 10) ^ 1) + c->r[17];
            c->r[5] = 2;
            c->r[8] = *B(ARG(0));
            ARG(0) = 0x089FE9E8u; c->r[6] = 0x90; c->r[7] = 0x78;
            f_0880A6CC(c);
            *B(c->r[2] + 12) = (uint8_t)c->r[18];
        }
    }
    c->r[16] = *W(c->r[29] + 32);
    c->r[17] = *W(c->r[29] + 36);
    c->r[18] = *W(c->r[29] + 40);
    c->r[31] = *W(c->r[29] + 44);
    c->r[29] += 0x30;
}

/* (panel): step 0 opens it (modes 9 / 0xC / 0x11, or 4 / 7 with 0x088D5E44: layer 7, frame 9 at
 * (0xE8, 0x36 / 0x3B by 0x088D5E44), 0x60 / 0 / 0xC0 colours), step 1 grows it (+14 by 8, +26 by 2 to
 * 0x80 x 0x20, then 0x16 piece 6 and the mode on), step 2 shrinks it back in modes 0xB / 0xE / 0x10 (or
 * 6 / 9 / 0xB with 0x088D5E44) and, once shut, the mode moves on (for mode 0xB with 0x088D5E44 first
 * 0x088233BC and +14 / +10 of the menu) (s0, s1 and ra kept at +16). */
SFA_FUNC(08843B50, panel_open_grow_shrink) {
    static const uint16_t open_a[3] = { 9, 0xC, 0x11 }, open_b[2] = { 4, 7 };
    static const uint16_t shut_a[3] = { 0xB, 0xE, 0x10 }, shut_b[3] = { 6, 9, 0xB };
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 128);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 0x08E75910u;
    *W(c->r[29] + 24) = c->r[31];
    if (ARG(0) == 0) {
        f_088D5E44(c);
        int open = c->r[2] == 0 && mode_in(*H(c->r[17] + 8), open_a, 3);
        if (!open) {
            f_088D5E44(c);
            open = c->r[2] != 0 && mode_in(*H(c->r[17] + 8), open_b, 2);
        }
        if (open) {
            ARG(0) = *B(c->r[16] + 128) + 1;
            c->r[5] = 1;
            *B(c->r[16] + 128) = (uint8_t)ARG(0);
            *B(c->r[16] + 93) = 1;
            *B(c->r[16] + 2) = 0;
            *B(c->r[16] + 55) = 7;
            *B(c->r[16] + 56) = 9;
            *B(c->r[16] + 136) = 0x80;
            *B(c->r[16] + 3) = 0;
            ARG(0) = 0xE8;
            *H(c->r[16] + 6) = 0xE8;
            f_088D5E44(c);
            ARG(0) = c->r[2] != 0 ? 0x36 : 0x3B;
            *H(c->r[16] + 10) = (uint16_t)ARG(0);
            *H(c->r[16] + 12) = 0;
            *H(c->r[16] + 24) = 0;
            *H(c->r[16] + 14) = 0;
            *H(c->r[16] + 26) = 0;
            for (int k = 3; k >= 0; k--) *B(c->r[16] + 36 + (uint32_t)k) = 0x60;
            for (int k = 3; k >= 0; k--) *B(c->r[16] + 42 + (uint32_t)k) = 0;
            ARG(0) = 0xC0;
            for (int k = 3; k >= 0; k--) *B(c->r[16] + 48 + (uint32_t)k) = 0xC0;
        }
    } else if (ARG(0) == 1) {
        c->r[5] = (uint32_t)S16(c->r[16] + 14);
        c->r[6] = (uint32_t)S16(c->r[16] + 26);
        *H(c->r[16] + 14) = (uint16_t)(c->r[5] + 8);
        c->r[5] = c->r[6] + 2;
        c->r[6] = (uint32_t)S16(c->r[16] + 14);
        *H(c->r[16] + 26) = (uint16_t)c->r[5];
        c->r[5] = (int32_t)c->r[6] < 128;
        ARG(0) += 1;
        if (c->r[5] == 0) {
            c->r[5] = 0x80;
            *B(c->r[16] + 128) = (uint8_t)ARG(0);
            *H(c->r[16] + 14) = 0x80;
            *H(c->r[16] + 26) = 0x20;
            ARG(0) = 0x16; c->r[5] = 6;
            f_08823338(c);
            ARG(0) = *H(c->r[17] + 8) + 1;
            *H(c->r[17] + 8) = (uint16_t)ARG(0);
        }
    } else if (ARG(0) == 2) {
        f_088D5E44(c);
        int shut = c->r[2] == 0 && mode_in(*H(c->r[17] + 8), shut_a, 3);
        if (!shut) {
            f_088D5E44(c);
            shut = c->r[2] != 0 && mode_in(*H(c->r[17] + 8), shut_b, 3);
        }
        if (shut) {
            ARG(0) = (uint32_t)S16(c->r[16] + 14);
            c->r[5] = (uint32_t)S16(c->r[16] + 26);
            *H(c->r[16] + 14) = (uint16_t)(ARG(0) - 8);
            ARG(0) = c->r[5] - 2;
            c->r[5] = (uint32_t)S16(c->r[16] + 14);
            *H(c->r[16] + 26) = (uint16_t)ARG(0);
            if (c->r[5] == 0) {
                *B(c->r[16] + 93) = 0;
                *B(c->r[16] + 128) = 0;
                f_088D5E44(c);
                ARG(0) = *H(c->r[17] + 8);
                if (c->r[2] != 0 && ARG(0) == 0xB) {
                    ARG(0) = c->r[16]; f_088233BC(c);
                    *H(c->r[17] + 14) = 0;
                    *H(c->r[17] + 10) = 1;
                    ARG(0) = *H(c->r[17] + 8);
                }
                c->r[5] = 0xB;
                ARG(0) += 1;
                *H(c->r[17] + 8) = (uint16_t)ARG(0);
            }
        }
    }
    tail_s0_s1_tails476(c);
}



void f_08821424(Cpu *c);
void f_0882196C(Cpu *c);

/* The (row * 6 + col)-th set bit (32 tries at most) of the mask word at maskp picks the half of
 * 0x08A11F80 for +84 of s0, shown by 0x08821424 (rv the index, the registers as the original's copy:
 * idx, count, tries, mask, one, base; r5 / r6 the row * 6 and 6). */
static void nth_bit_look(Cpu *c, gaddr maskp, int rv, int ri, int rc, int rt, int rm, int r1, int rb, uint32_t back) {
    c->r[ri] = 0; c->r[rc] = 0; c->r[rt] = 0;
    c->r[rm] = *W(maskp);
    c->r[r1] = 1;
    c->r[rb] = 0x08A11F80u;
    for (;;) {
        c->r[3] = c->r[r1] << (c->r[ri] & 31);
        c->r[3] = c->r[rm] & c->r[3];
        if (c->r[3] != 0) {
            DIV(c, c->r[5], c->r[6]);
            c->r[3] = c->lo;
            c->r[12] = c->r[3] + c->r[3];
            c->r[3] = (c->r[3] + c->r[12]) * 2 + c->r[rv];
            int hit = c->r[rc] == c->r[3];
            c->r[rc] += 1;
            if (hit) break;
        }
        c->r[rt] += 1;
        c->r[3] = (int32_t)c->r[rt] < 32;
        c->r[ri] += 1;
        if (c->r[3] == 0) break;
    }
    ARG(0) = c->r[ri] + c->r[ri] + c->r[rb];
    c->r[5] = *H(ARG(0));
    ARG(0) = c->r[16];
    *H(c->r[16] + 84) = (uint16_t)c->r[5];
    c->r[31] = back; f_08821424(c);
}

/* The (row * 6 + col)-th set bit of 0x5FFF9FFF (32 tries) picks the half of 0x08A11F80 for +84 of
 * s0; shown by 0x08821424 when the bit is in the +16 mask of 0x09525DA0 (the registers as the
 * original's two copies: idx, count, tries, bit, mask, base). */
static void grid_look_by_mask(Cpu *c, int ri, int rc, int rt, int rbit, int rm, int rb, uint32_t back) {
    c->r[9] = 1;
    c->r[rm] = 0x5FFF9FFFu;
    c->r[rb] = 0x08A11F80u;
    c->r[ri] = 0; c->r[rc] = 0; c->r[rt] = 0;
    c->r[rbit] = c->r[9];
    for (;;) {
        c->r[3] = c->r[rbit] & c->r[rm];
        if (c->r[3] != 0) {
            DIV(c, c->r[17], c->r[18]);
            c->r[3] = c->lo;
            c->r[12] = c->r[3] + c->r[3];
            c->r[3] = (c->r[3] + c->r[12]) * 2 + c->r[5];
            int hit = c->r[rc] == c->r[3];
            c->r[rc] += 1;
            if (hit) break;
        }
        c->r[ri] += 1;
        c->r[rt] += 1;
        c->r[3] = (int32_t)c->r[rt] < 32;
        c->r[rbit] = c->r[9] << (c->r[ri] & 31);
        if (c->r[3] == 0) break;
    }
    uint32_t h = *H(c->r[ri] + c->r[ri] + c->r[rb]);
    *H(c->r[16] + 84) = (uint16_t)h;
    ARG(0) = *W(0x09525DA0u + 16) & c->r[rbit];
    if (ARG(0) != 0) {
        ARG(0) = c->r[16]; c->r[31] = back; f_08821424(c);
        c->r[5] = (uint32_t)S16(c->r[16] + 82);
    }
}

/* The time m'ss"ff (minutes / seconds / frames * 5 / 3 of the three bytes at t) into the text at
 * 0x08A251A0. */
static void time_text(Cpu *c, gaddr t) {
    c->r[8] = 0x08A251A0u;
    c->r[11] = (uint32_t)S8(t);
    DIV(c, c->r[11], ARG(0));
    c->r[2] = c->lo + 0x30;
    *B(c->r[8]) = (uint8_t)c->r[2];
    c->r[10] = (uint32_t)S8(t);
    DIV(c, c->r[10], ARG(0));
    *B(c->r[8] + 2) = (uint8_t)c->r[7];
    c->r[7] = c->hi + 0x30;
    *B(c->r[8] + 1) = (uint8_t)c->r[7];
    c->r[7] = (uint32_t)S8(t + 1);
    DIV(c, c->r[7], ARG(0));
    c->r[7] = c->lo + 0x30;
    *B(c->r[8] + 3) = (uint8_t)c->r[7];
    c->r[7] = (uint32_t)S8(t + 1);
    DIV(c, c->r[7], ARG(0));
    *B(c->r[8] + 5) = (uint8_t)c->r[6];
    c->r[6] = c->hi + 0x30;
    *B(c->r[8] + 4) = (uint8_t)c->r[6];
    c->r[6] = (uint32_t)S8(t + 2) * 5;
    DIV(c, c->r[6], c->r[5]);
    *B(c->r[8] + 8) = 0;
    c->r[5] = c->lo & 0xFFFF;
    DIV(c, c->r[5], ARG(0));
    c->r[6] = c->lo;
    c->r[5] = c->r[6] + 0x30;
    *B(c->r[8] + 6) = (uint8_t)c->r[5];
    c->r[5] = c->hi + 0x30;
    *B(c->r[8] + 7) = (uint8_t)c->r[5];
}

/* (cell, +82 its index): in the six-wide grid of 0x09525DA0 (+47 the row, +44 the count) a cell in a
 * row before the cursor's, or in its row within the count's remainder, gets its look (the +12 mask);
 * all lit 0xFF (s0 and ra kept at +16). */
SFA_FUNC(08884FF4, grid_cell_look_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 0x09525DA0u;
    c->r[8] = (uint32_t)S8(ARG(0) + 44);
    c->r[6] = 6;
    DIV(c, c->r[8], c->r[6]);
    c->r[5] = (uint32_t)S8(ARG(0) + 47) * 6;
    *W(c->r[29] + 20) = c->r[31];
    c->r[9] = c->lo * 6;
    c->r[9] = (int32_t)c->r[5] < (int32_t)c->r[9];
    c->r[7] = (uint32_t)S16(c->r[16] + 82);
    if (c->r[9] != 0) {
        c->r[10] = ARG(0);
        nth_bit_look(c, c->r[10] + 12, 7, 4, 8, 9, 10, 11, 2, 0x0888514Cu);
    } else {
        DIV(c, c->r[8], c->r[6]);
        c->r[8] = c->hi;
        c->r[8] = (int32_t)c->r[7] < (int32_t)c->r[8];
        if (c->r[8] != 0) nth_bit_look(c, ARG(0) + 12, 7, 2, 11, 10, 9, 8, 4, 0x088850CCu);
    }
    ARG(0) = 0xFF;
    *B(c->r[16] + 163) = 0xFF;
    *B(c->r[16] + 162) = 0xFF;
    *B(c->r[16] + 161) = 0xFF;
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (cell, +82 its index): in the 3-wide grid of 0x09525DA0 (+45 the row, +46 the column) the cursor's
 * index (row * 3 + col): under 24 every cell, else only the first two, gets its look; lit 0xFF where
 * the index's remainder by 6 is the cell, else 0x80 (s0..s2 and ra kept at +16). */
SFA_FUNC(08884E3C, grid_cell_look_c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 0x09525DA0u;
    c->r[5] = (uint32_t)S8(ARG(0) + 45);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = (uint32_t)S8(ARG(0) + 46);
    c->r[17] = c->r[5] * 3 + c->r[17];
    c->r[6] = (int32_t)c->r[17] < 24;
    c->r[5] = (uint32_t)S16(c->r[16] + 82);
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[31];
    c->r[18] = 6;
    if (c->r[6] != 0) {
        grid_look_by_mask(c, 6, 7, 8, 10, 11, 2, 0x08884FA8u);
    } else {
        c->r[6] = (int32_t)c->r[5] < 2;
        c->r[9] = 1;
        if (c->r[6] != 0) grid_look_by_mask(c, 2, 11, 10, 8, 7, 6, 0x08884F14u);
    }
    DIV(c, c->r[17], c->r[18]);
    ARG(0) = c->hi;
    ARG(0) = ARG(0) != c->r[5] ? 0x80 : 0xFF;
    *B(c->r[16] + 163) = (uint8_t)ARG(0);
    *B(c->r[16] + 162) = (uint8_t)ARG(0);
    *B(c->r[16] + 161) = (uint8_t)ARG(0);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (counter): the side's (by +53 of 0x08E75910) win counter (+478 of 0x092E3EA0 / 0x092E4338) and its
 * 100 - wins as up to three digit glyphs (0x232 + digit, the leading ones left out; the second
 * number's last marked 0x8000) into the frame list 0x08B026EC (x from 0x10 by 0x40, the numbers' widths
 * at +112 / +114, +116 / +117 for 2 or more), the score (+352) as seven characters (spaces for the
 * leading zeros) into 0x08A251AB, then 0x0882196C (0x08A25198) (s0 and ra kept at +16). */
SFA_FUNC(088845A8, win_counter_digits) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 4) + 1;
    c->r[3] = 1;
    *B(ARG(0) + 4) = (uint8_t)c->r[5];
    *B(ARG(0) + 9) = 1;
    c->r[6] = 6;
    *H(ARG(0) + 86) = 8;
    *W(ARG(0) + 148) = 6;
    *B(ARG(0) + 14) = 0;
    c->r[8] = 1;
    *B(ARG(0) + 13) = 3;
    *B(ARG(0) + 12) = 1;
    c->r[7] = 0x20;
    *H(ARG(0) + 24) = 7;
    *H(ARG(0) + 18) = 0x20;
    *H(ARG(0) + 22) = 0xC8;
    *H(ARG(0) + 20) = 0;
    c->r[10] = 0x08B026ECu;
    *H(ARG(0) + 16) = 0;
    *W(ARG(0) + 156) = c->r[10];
    c->r[9] = (uint32_t)S8(0x08E75910u + 53) & 1;
    c->r[11] = 0x64;
    c->r[6] = 0xA;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 0x08A251ABu;
    c->r[9] = c->r[9] != 0 ? 0x092E3EA0u : 0x092E4338u;
    c->r[2] = *H(c->r[9] + 478);
    c->r[9] = *W(c->r[9] + 352);
    c->r[11] -= c->r[2];
    c->r[13] = (int32_t)c->r[2] < 2;
    c->r[12] = (int32_t)c->r[11] < 2;
    *B(ARG(0) + 116) = c->r[13] == 0 ? (uint8_t)c->r[3] : 0;
    *B(ARG(0) + 117) = c->r[12] == 0 ? (uint8_t)c->r[3] : 0;
    c->r[24] = 0x10;
    c->r[15] = c->r[7];
    c->r[3] = 0;
    c->r[13] = 2;
    c->r[12] = 0x8000;
    do {
        c->r[14] = 0x64;
        c->r[31] = c->r[3] != 0 ? c->r[11] : c->r[2];
        c->r[25] = 0;
        do {
            int show = c->r[14] == c->r[8];
            if (!show) {
                DIV(c, c->r[31], c->r[14]);
                c->r[16] = c->lo;
                show = c->r[16] != 0;
            }
            if (show) {
                DIV(c, c->r[31], c->r[14]);
                *H(c->r[10]) = (uint16_t)c->r[24];
                *H(c->r[10] + 2) = (uint16_t)c->r[15];
                c->r[16] = c->lo;
                DIV(c, c->r[16], c->r[6]);
                c->r[16] = c->hi + 0x232;
                *H(c->r[10] + 4) = (uint16_t)c->r[16];
                if (c->r[3] == c->r[8] && c->r[25] == c->r[13]) {
                    c->r[16] = *H(c->r[10] + 4) + c->r[12];
                    *H(c->r[10] + 4) = (uint16_t)c->r[16];
                }
                c->r[10] += 6;
                c->r[24] += 0x40;
            }
            DIV(c, c->r[14], c->r[6]);
            c->r[25] += 1;
            c->r[16] = (int32_t)c->r[25] < 3;
            c->r[14] = c->lo;
        } while (c->r[16] != 0);
        c->r[14] = c->r[24] + 8;
        if (c->r[3] != 0) {
            *H(ARG(0) + 114) = (uint16_t)c->r[14];
        } else {
            *H(ARG(0) + 112) = (uint16_t)c->r[14];
            if (c->r[2] != 0) c->r[24] = c->r[14];
        }
        c->r[3] += 1;
        c->r[14] = (int32_t)c->r[3] < 2;
        c->r[24] += 0x28;
    } while (c->r[14] != 0);
    c->r[14] = 1000000;
    c->r[3] = 0;
    do {
        c->r[10] = c->r[3] + c->r[5];
        int show = c->r[14] == c->r[8];
        if (!show) {
            DIV(c, c->r[9], c->r[14]);
            c->r[11] = c->lo;
            show = c->r[11] != 0;
        }
        if (show) {
            DIV(c, c->r[9], c->r[14]);
            c->r[11] = c->lo;
            DIV(c, c->r[11], c->r[6]);
            c->r[11] = c->hi + 0x30;
            *B(c->r[10]) = (uint8_t)c->r[11];
        } else {
            *B(c->r[10]) = (uint8_t)c->r[7];
        }
        DIV(c, c->r[14], c->r[6]);
        c->r[3] += 1;
        c->r[10] = (int32_t)c->r[3] < 7;
        c->r[14] = c->lo;
    } while (c->r[10] != 0);
    c->r[5] = 0x08A25198u;
    f_0882196C(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (counter): +4 on; the time text (the clear time 0x09517A20 in mode 0x12, else the round's
 * 0x095179EC), and the side's (by +53 of 0x08E75910) score (+352) as seven characters into 0x08A251AB
 * with the leading zeros spaces (a lone 0 kept). */
SFA_FUNC(0888435C, time_and_score_text) {
    ARG(1) = *B(ARG(0) + 4) + 1;
    c->r[9] = 0x08E75910u;
    *B(ARG(0) + 4) = (uint8_t)ARG(1);
    c->r[10] = (uint32_t)S8(c->r[9] + 114);
    c->r[11] = 0x12;
    ARG(0) = 0xA;
    ARG(3) = 0x27;
    ARG(2) = 0x22;
    ARG(1) = 3;
    if (c->r[10] == c->r[11]) {
        c->r[10] = 0x09510000u;
        time_text(c, 0x09517A20u);
        c->r[11] = 0x09517A20u;
    } else {
        c->r[10] = 0x095179E0u;
        time_text(c, 0x095179ECu);
    }
    c->r[9] = (uint32_t)S8(c->r[9] + 53) & 1;
    ARG(1) = c->r[9] != 0 ? 0x092E3EA0u : 0x092E4338u;
    c->r[9] = *W(ARG(1) + 352);
    c->r[10] = 0x08A251ABu;
    ARG(3) = 1000000;
    c->r[8] = 0;
    ARG(2) = 0;
    ARG(1) = 0x20;
    do {
        DIV(c, c->r[9], ARG(3));
        c->r[2] = c->lo | c->r[8];
        c->r[11] = c->r[10] + 1;
        if (c->r[2] != 0) {
            DIV(c, c->r[9], ARG(3));
            c->r[8] = 1;
            c->r[2] = c->lo + 0x30;
            *B(c->r[10]) = (uint8_t)c->r[2];
        } else {
            *B(c->r[10]) = (uint8_t)ARG(1);
        }
        c->r[10] = c->r[11];
        DIV(c, c->r[9], ARG(3));
        ARG(2) += 1;
        c->r[11] = (int32_t)ARG(2) < 7;
        c->r[9] = c->hi;
        DIV(c, ARG(3), ARG(0));
        ARG(3) = c->lo;
    } while (c->r[11] != 0);
    int any = c->r[8] != 0;
    ARG(0) = 0x30;
    if (!any) *B(c->r[10] - 1) = 0x30;
}



void f_0880A6CC(Cpu *c);
void f_088233BC(Cpu *c);
void f_088432E0(Cpu *c);
void f_08883994(Cpu *c);
void f_088839C8(Cpu *c);
void f_088D5E44(Cpu *c);

/* A help line drawn (0x0880A6CC (text, align, x, y, colour)) and given priority 2 (+12). */
static void help_text(Cpu *c, uint32_t text, uint32_t align, uint32_t x, uint32_t y, uint32_t col,
                      uint32_t back) {
    ARG(0) = text; c->r[5] = align; c->r[6] = x; c->r[7] = y; c->r[8] = col;
    c->r[31] = back; f_0880A6CC(c);
    *B(c->r[2] + 12) = 2;
}

/* The two choice texts at y, coloured by the selection (0x08E75910's +10) from 0x08A12E1E. */
static void help_choices(Cpu *c, uint32_t colours, uint32_t y, uint32_t back1, uint32_t back2) {
    ARG(0) = *H(c->r[17] + 10);
    c->r[5] = 0x08A10000u;
    help_text(c, 0x089FE9FCu, 2, 0xF8, y, *B(ARG(0) + colours), back1);
    ARG(0) = *H(c->r[17] + 10) ^ 1;
    help_text(c, 0x089FEA00u, 2, 0x138, y, *B(ARG(0) + colours), back2);
}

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

/* (box): the pause menu's help box (0x08E75910's +8 the page, +10 the choice; 0x088D5E44 whether it
 * is the confirm form). Closed (+128 clear) it opens on pages 0xA / 0xD / 0x12 (or 5 / 8 in the
 * confirm form): counted (+128), shown (+93), placed (x 0xF8, +10 0x26 / 0x2B by form, size 0x30 x
 * 0x10) and coloured white over grey. Open, it closes on pages 0xB / 0xE / 0x10 (6 / 9 in the
 * confirm form; 0xB there frees it, 0x088233BC); otherwise it follows the choice (x 0xF8 + choice *
 * 64, width 0x30 - choice * 16) and draws the page's question (0x08A12E20 / 0x08A12E28 / 0x089FE9F0)
 * and its two choices (s0..s2 and ra kept at +32, 0x30 frame). */
SFA_FUNC(08843DB0, pause_help_box) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 36) = c->r[17];
    c->r[5] = *B(ARG(0) + 128);
    c->r[17] = 0x08E75910u;
    *W(c->r[29] + 32) = c->r[16];
    *W(c->r[29] + 40) = c->r[18];
    *W(c->r[29] + 44) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        f_088D5E44(c);
        int open = 0;
        if (c->r[2] == 0) {
            ARG(0) = *H(c->r[17] + 8);
            c->r[5] = 0xA;
            if (ARG(0) == c->r[5]) { c->r[5] = 0xD; open = 1; }
            else {
                c->r[5] = 0xD;
                int d = ARG(0) == c->r[5];
                c->r[5] = 0x12;
                if (d || ARG(0) == c->r[5]) open = 1;
            }
        }
        if (!open) {
            f_088D5E44(c);
            if (c->r[2] == 0) goto out;
            ARG(0) = *H(c->r[17] + 8);
            c->r[5] = 5;
            int five = ARG(0) == c->r[5];
            c->r[5] = 8;
            if (!five && ARG(0) != c->r[5]) goto out;
        }
        ARG(0) = *B(c->r[16] + 128);
        c->r[5] = 1;
        ARG(0) += 1;
        *B(c->r[16] + 128) = (uint8_t)ARG(0);
        *B(c->r[16] + 93) = (uint8_t)c->r[5];
        ARG(0) = 7;
        *B(c->r[16] + 2) = 0;
        c->r[5] = 9;
        *B(c->r[16] + 55) = (uint8_t)ARG(0);
        c->r[17] = 0x80;
        *B(c->r[16] + 56) = (uint8_t)c->r[5];
        *B(c->r[16] + 136) = (uint8_t)c->r[17];
        ARG(0) = 0xF8;
        *B(c->r[16] + 3) = 0;
        *H(c->r[16] + 6) = (uint16_t)ARG(0);
        f_088D5E44(c);
        ARG(0) = c->r[2] != 0 ? 0x26 : 0x2B;
        *H(c->r[16] + 10) = (uint16_t)ARG(0);
        *H(c->r[16] + 12) = 0;
        ARG(0) = 0x30;
        *H(c->r[16] + 24) = 0;
        c->r[5] = 0x10;
        *H(c->r[16] + 14) = (uint16_t)ARG(0);
        ARG(0) = 0xFF;
        *H(c->r[16] + 26) = (uint16_t)c->r[5];
        for (int i = 3; i >= 0; i--) *B(c->r[16] + 36 + i) = (uint8_t)ARG(0);
        for (int i = 3; i >= 0; i--) *B(c->r[16] + 42 + i) = 0;
        for (int i = 3; i >= 0; i--) *B(c->r[16] + 48 + i) = (uint8_t)c->r[17];
        goto out;
    }
    f_088D5E44(c);
    if (c->r[2] == 0) {
        ARG(0) = *H(c->r[17] + 8);
        c->r[5] = 0xB;
        int shut = ARG(0) == c->r[5];
        if (!shut) {
            c->r[5] = 0xE;
            shut = ARG(0) == c->r[5];
            c->r[5] = 0x10;
            if (!shut) shut = ARG(0) == c->r[5];
        } else c->r[5] = 0xE;
        if (shut) goto close;
    }
    f_088D5E44(c);
    if (c->r[2] != 0) {
        ARG(0) = *H(c->r[17] + 8);
        c->r[5] = 6;
        int shut = ARG(0) == c->r[5];
        c->r[5] = 9;
        if (shut) goto close;
        shut = ARG(0) == c->r[5];
        c->r[5] = 0xB;
        if (shut) goto close;
        if (ARG(0) == c->r[5]) {
            ARG(0) = c->r[16]; f_088233BC(c);
            goto out;
        }
    }
    ARG(0) = *H(c->r[17] + 10);
    c->r[5] = 0x30;
    ARG(0) = (ARG(0) << 6) + 0xF8;
    *H(c->r[16] + 6) = (uint16_t)ARG(0);
    ARG(0) = *H(c->r[17] + 10) << 4;
    ARG(0) = c->r[5] - ARG(0);
    *H(c->r[16] + 14) = (uint16_t)ARG(0);
    f_088D5E44(c);
    ARG(0) = *H(c->r[17] + 8);
    if (c->r[2] == 0) {
        c->r[5] = 0xA;
        c->r[16] = 2;
        if (ARG(0) == c->r[5]) {
            help_text(c, 0x08A12E20u, 1, 0xF8, 0xB5, 2, 0x08843FFCu);
        } else {
            c->r[5] = 0xD;
            int d = ARG(0) == c->r[5];
            c->r[5] = 0x12;
            if (d) {
                help_text(c, 0x08A12E28u, 1, 0xF8, 0xB5, 2, 0x0884402Cu);
            } else {
                int t = ARG(0) == c->r[5];
                c->r[5] = 0x13;
                if (!t && ARG(0) != c->r[5]) goto choices_dim;
                help_text(c, 0x089FE9F0u, 1, 0xF8, 0xB5, 2, 0x08844060u);
            }
        }
    choices_dim:
        c->r[18] = 0x08A12E1Eu;
        help_choices(c, c->r[18], 0xC5, 0x08844090u, 0x088440BCu);
        goto out;
    }
    c->r[5] = 5;
    int five = ARG(0) == c->r[5];
    c->r[5] = 8;
    if (five) {
        c->r[16] = 2;
        help_text(c, 0x08A12E20u, 1, 0xF8, 0xBA, 2, 0x088440ECu);
        ARG(0) = *H(c->r[17] + 8);
        c->r[5] = 0xB;
    } else if (ARG(0) == c->r[5]) {
        c->r[5] = 0xB;
        c->r[16] = 2;
        help_text(c, 0x08A12E28u, 1, 0xF8, 0xBA, 2, 0x08844120u);
        ARG(0) = *H(c->r[17] + 8);
        c->r[5] = 0xB;
    } else {
        c->r[5] = 0xB;
    }
    if (ARG(0) == c->r[5]) goto out;
    c->r[16] = 0x08A12E1Eu;
    c->r[18] = 2;
    help_choices(c, c->r[16], 0xCA, 0x08844164u, 0x08844190u);
    goto out;
close:
    *B(c->r[16] + 93) = 0;
    *B(c->r[16] + 128) = 0;
out:
    c->r[16] = *W(c->r[29] + 32);
    c->r[17] = *W(c->r[29] + 36);
    c->r[18] = *W(c->r[29] + 40);
    c->r[31] = *W(c->r[29] + 44);
    c->r[29] += 0x30;
}

/* (box): the box hidden (+93) and its open count stepped (+128), then 0x088432E0. */
SFA_FUNC(088432B8, box_hide_step) {
    c->r[29] -= 0x20;
    ARG(1) = *B(ARG(0) + 128);
    *B(ARG(0) + 93) = 0;
    ARG(1) += 1;
    *W(c->r[29] + 16) = c->r[31];
    *B(ARG(0) + 128) = (uint8_t)ARG(1);
    f_088432E0(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): moved by its facing, then moved and sped up. */
SFA_FUNC(08883968, obj_move_both) { two_steps(c, f_08883994, 0x0888397Cu, f_088839C8, 0x08883984u); }



void f_0880AEA8(Cpu *c);
void f_08883B50(Cpu *c);

/* (obj, _, which): the palette 0x08883B50 picks for which loaded into slot 1 (0x0880AEA8 (1, it, 0,
 * the object's +13, 1)). */
SFA_FUNC(08883B10, obj_palette_pick) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 32) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 36) = c->r[31];
    ARG(0) = c->r[6]; f_08883B50(c);
    c->r[7] = *B(c->r[16] + 13);
    ARG(0) = 1; c->r[5] = c->r[2]; c->r[6] = 0; c->r[8] = 1;
    f_0880AEA8(c);
    c->r[16] = *W(c->r[29] + 32);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}



void f_08821044(Cpu *c);
void f_089CF024(Cpu *c);

/* (obj): 0x08821044 and 0x089CF024, then the state (+5) on unless +78 is set. */
SFA_FUNC(089CF528, steps_then_step5) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08821044(c);
    ARG(0) = c->r[16]; f_089CF024(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 78);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 5) + 1;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_088215C4(Cpu *c);
void f_08883B08(Cpu *c);
void f_08883B50(Cpu *c);

/* (obj, which): its look record (0x08883B50 (which), at +28) read into +74, +84 and +75, then
 * 0x08883B08 and drawn. */
SFA_FUNC(08883A20, obj_look_record) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[5]; f_08883B50(c);
    *W(c->r[16] + 28) = c->r[2];
    ARG(0) = *B(c->r[2]);
    c->r[5] = c->r[2] + 1;
    *B(c->r[16] + 74) = (uint8_t)ARG(0);
    ARG(0) = *B(c->r[5]) & 0xFF;
    c->r[5] += 1;
    *H(c->r[16] + 84) = (uint16_t)ARG(0);
    c->r[5] = *B(c->r[5]);
    ARG(0) = c->r[16];
    *B(c->r[16] + 75) = (uint8_t)c->r[5];
    f_08883B08(c);
    ARG(0) = c->r[16]; f_088215C4(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_08861674(Cpu *c);
void f_0892FB60(Cpu *c);

/* (fighter): 0x0892FB60 (fighter, +194 * 2, the table at 0x08A6DA88 by +194); 4 sets state 2
 * (+7); then 0x08861674 with the result. */
SFA_FUNC(0892F988, fb60_then_1674) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[5] = 0x08A70000u;
    c->r[6] = ARG(0) + ARG(0);
    c->r[5] = 0x08A6DA88u;
    ARG(0) <<= 1;
    c->r[6] += c->r[5];
    c->r[5] = ARG(0) & 0xFFFF;
    c->r[6] = (uint32_t)S16(c->r[6]);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; f_0892FB60(c);
    ARG(0) = c->r[2];
    c->r[5] = 4;
    int four = ARG(0) == c->r[5];
    c->r[5] = ARG(0) & 0xFFFF;
    if (four) {
        c->r[5] = 2;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = ARG(0) & 0xFFFF;
    }
    ARG(0) = c->r[16]; f_08861674(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_08821044(Cpu *c);
void f_088215C4(Cpu *c);
void f_088219B0(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0887C614(Cpu *c);
void f_089217D4(Cpu *c);
void f_08921988(Cpu *c);
void f_089CEFC8(Cpu *c);
void f_089CF024(Cpu *c);
void f_089CF0A4(Cpu *c);

/* (fighter): without +77, 0x08921988 and, when 0x089217D4 says so, the state (+7) on, 0x0887C614,
 * y at the floor, +20 / +73 / +262 cleared and move 0x30; otherwise 0x08861848. */
SFA_FUNC(08921748, land_move30) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    int land = 0;
    if (c->r[5] == 0) {
        ARG(0) = c->r[16]; f_08921988(c);
        ARG(0) = c->r[16]; f_089217D4(c);
        land = c->r[2] != 0;
    }
    if (land) {
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        f_0887C614(c);
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        *H(c->r[16] + 20) = 0;
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        *B(c->r[16] + 73) = 0;
        *B(c->r[16] + 262) = 0;
        ARG(0) = c->r[16];
        c->r[5] = 0x30; f_088616EC(c);
    } else { ARG(0) = c->r[16]; f_08861848(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (tail, a0 the kind, s0 the object): below 3 the steps and, without +78, the state (+5) on with
 * speed 0x4000, pull -0x200 and +88 -0x4000; kind 3 0x089CEFC8; then drawn; s0 and ra restored
 * from the 0x20 frame. */
SFA_FUNC(089CDE58, kind_steps_tail) {
    c->r[5] = (int32_t)ARG(0) < 3;
    int low = c->r[5] != 0;
    ARG(0) = (int32_t)ARG(0) < 4;
    if (low) {
        ARG(0) = c->r[16]; f_08821044(c);
        ARG(0) = c->r[16]; f_089CF024(c);
        ARG(0) = c->r[16]; f_089CF0A4(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 78);
        if (ARG(0) == 0) {
            ARG(0) = *B(c->r[16] + 5);
            c->r[5] = 0x4000;
            ARG(0) += 1;
            *B(c->r[16] + 5) = (uint8_t)ARG(0);
            ARG(0) = 0xFFFFFE00u;
            *W(c->r[16] + 100) = c->r[5];
            *W(c->r[16] + 108) = ARG(0);
            ARG(0) = 0xFFFFC000u;
            c->r[5] = c->r[16] + 0x58;
            *W(c->r[5]) = ARG(0);
        }
    } else if (ARG(0) != 0) {
        ARG(0) = c->r[16]; f_089CEFC8(c);
    }
    ARG(0) = c->r[16]; f_088215C4(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): first (+5 clear) it steps on with +78 3; until step 2 the steps (0x08821044, 0x089CF024,
 * 0x089CF0A4) and the state on once +78 clears; then moved and drawn. */
SFA_FUNC(089CE51C, steps_until_2) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 5);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 2;
    if (ARG(0) == 0) {
        ARG(0) += 1;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
        ARG(0) = 3;
        *B(c->r[16] + 78) = (uint8_t)ARG(0);
        ARG(0) = *B(c->r[16] + 5);
    }
    if (ARG(0) != c->r[5]) {
        ARG(0) = c->r[16]; f_08821044(c);
        ARG(0) = c->r[16]; f_089CF024(c);
        ARG(0) = c->r[16]; f_089CF0A4(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 78);
        if (ARG(0) == 0) {
            ARG(0) = *B(c->r[16] + 5) + 1;
            *B(c->r[16] + 5) = (uint8_t)ARG(0);
        }
    }
    ARG(0) = c->r[16]; f_088219B0(c);
    ARG(0) = c->r[16]; f_088215C4(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_08861674(Cpu *c);
void f_0892FB60(Cpu *c);

/* (fighter): 0x0892FB60 (obj, its +194 * 2 + 6, the 0x08A6DA8E entry); then 0x08861674 with the
 * result, or 30 (state 2) when +194 is 1 and +290 bit 1 is set. */
SFA_FUNC(0892FA7C, by_194_1674) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[5] = 0x08A70000u;
    c->r[6] = ARG(0) << 1;
    ARG(0) += ARG(0);
    c->r[5] += 0xFFFFDA8Eu;
    c->r[6] += 6;
    ARG(0) += c->r[5];
    c->r[5] = c->r[6] & 0xFFFF;
    c->r[6] = (uint32_t)S16(ARG(0));
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; f_0892FB60(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    c->r[6] = 1;
    ARG(0) = c->r[2];
    if (c->r[5] != c->r[6]) c->r[5] = ARG(0) & 0xFFFF;
    else {
        c->r[5] = *H(c->r[16] + 290) & 2;
        int bit = c->r[5] != 0;
        c->r[5] = ARG(0) & 0xFFFF;
        if (bit) {
            ARG(0) = 2;
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            ARG(0) = 0x1E;
            c->r[5] = ARG(0) & 0xFFFF;
        }
    }
    ARG(0) = c->r[16]; f_08861674(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_088215C4(Cpu *c);
void f_08883B08(Cpu *c);

/* (obj): its +74 frame count down; at 0 the next 3-byte script entry (+28 by +75 * 3) sets the
 * count (+74), the look (+84) and the step (+75); then 0x08883B08 and 0x088215C4. */
SFA_FUNC(08883A80, script_step3) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = (uint32_t)S8(c->r[16] + 74);
    ARG(0) = *W(c->r[16] + 28);
    c->r[5] -= 1;
    c->r[6] = c->r[5] << 24;
    *B(c->r[16] + 74) = (uint8_t)c->r[5];
    c->r[5] = (uint32_t)((int32_t)c->r[6] >> 24);
    *W(c->r[29] + 20) = c->r[31];
    if (c->r[5] == 0) {
        c->r[5] = (uint32_t)S8(c->r[16] + 75);
        c->r[6] = c->r[5] + c->r[5];
        c->r[5] += c->r[6];
        ARG(0) += c->r[5];
        *W(c->r[16] + 28) = ARG(0);
        c->r[5] = *B(ARG(0));
        ARG(0) += 1;
        *B(c->r[16] + 74) = (uint8_t)c->r[5];
        c->r[5] = *B(ARG(0)) & 0xFF;
        ARG(0) += 1;
        *H(c->r[16] + 84) = (uint16_t)c->r[5];
        ARG(0) = *B(ARG(0));
        *B(c->r[16] + 75) = (uint8_t)ARG(0);
    }
    ARG(0) = c->r[16]; f_08883B08(c);
    ARG(0) = c->r[16]; f_088215C4(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_08821044(Cpu *c);
void f_088215C4(Cpu *c);
void f_089CF024(Cpu *c);
void f_089CF0A4(Cpu *c);

/* (obj, counter): at step 0, once the count reaches +120, step 1 with +78 3; at step 1 0x08821044,
 * 0x089CF024, 0x089CF0A4 and the step on once landed (+78 clear); then 0x088215C4. */
SFA_FUNC(089CDF70, wait_then_fall) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 5);
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) == 0) {
        c->r[6] = *B(c->r[16] + 120) & 0xFF;
        c->r[5] = (uint32_t)S16(c->r[5] + 2);
        c->r[6] = (uint32_t)((int32_t)(c->r[6] << 16) >> 16);
        c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
        int wait = c->r[5] != 0;
        ARG(0) += 1;
        if (!wait) {
            c->r[5] = 3;
            *B(c->r[16] + 5) = (uint8_t)ARG(0);
            *B(c->r[16] + 78) = (uint8_t)c->r[5];
        }
    } else {
        c->r[5] = 1;
        if (ARG(0) == c->r[5]) {
            ARG(0) = c->r[16]; f_08821044(c);
            ARG(0) = c->r[16]; f_089CF024(c);
            ARG(0) = c->r[16]; f_089CF0A4(c);
            ARG(0) = (uint32_t)S8(c->r[16] + 78);
            if (ARG(0) == 0) {
                ARG(0) = *B(c->r[16] + 5) + 1;
                *B(c->r[16] + 5) = (uint8_t)ARG(0);
            }
        }
    }
    ARG(0) = c->r[16]; f_088215C4(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_08861848(Cpu *c);
void f_0886469C(Cpu *c);
void f_0897B9AC(Cpu *c);

/* (fighter): with +824's top bit: 0x0897B9AC unless +373 is clear and a punch (+760 0x70) is held, then
 * state 0 with +192 2 and 0x08861848; without it, +75's top bit gives 0x08861848, else facing from
 * +697 and 0x0886469C. */
SFA_FUNC(0897B7C0, punch_or_b9ac) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 0x334 + 4);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) &= 0x80;
    if (ARG(1) != 0) {
        ARG(1) = (uint32_t)S8(ARG(0) + 373);
        if (ARG(1) != 0) { f_0897B9AC(c); }
        else {
            ARG(1) = *H(ARG(0) + 760) & 0x70;
            int none = ARG(1) == 0;
            ARG(1) = 2;
            if (none) { f_0897B9AC(c); }
            else {
                *B(ARG(0) + 7) = 0;
                *B(ARG(0) + 192) = (uint8_t)ARG(1);
                f_08861848(c);
            }
        }
    } else {
        ARG(1) = (uint32_t)S8(ARG(0) + 75) & 0x80;
        if (ARG(1) != 0) { f_08861848(c); }
        else {
            ARG(2) = (uint32_t)S8(ARG(0) + 697);
            *B(ARG(0) + 11) = (uint8_t)ARG(2);
            f_0886469C(c);
        }
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}



void f_08821044(Cpu *c);
void f_088215C4(Cpu *c);
void f_088219B0(Cpu *c);
void f_089CF024(Cpu *c);
void f_089CF0A4(Cpu *c);

/* (tail, a1 the step, s0 the obj, s1 the camera): at steps 0..1 it moves (x with the 0x092E88A0
 * scroll) and 0x089CF024, the step on once landed; at 0..2 the camera (+162 / +166) from
 * 0x092E88A0's position; +10 and +314 from +162; s0, s1 and ra restored from the 0x20 frame. */
SFA_FUNC(089CE72C, camera_follow_tail) {
    ARG(0) = (int32_t)c->r[5] < 2;
    int low = ARG(0) != 0;
    ARG(0) = (int32_t)c->r[5] < 3;
    if (low) {
        ARG(0) = *W(c->r[16] + 16);
        c->r[5] = *W(c->r[16] + 96);
        c->r[6] = 0x092F0000u;
        ARG(0) += c->r[5];
        *W(c->r[16] + 16) = ARG(0);
        c->r[6] = 0x092E88A0u;
        c->r[7] = *W(c->r[6] + 16);
        ARG(0) = c->r[16];
        c->r[5] = c->r[7] + c->r[5];
        *W(c->r[6] + 16) = c->r[5];
        f_089CF024(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 78);
        int air = ARG(0) != 0;
        ARG(0) = 0x092F0000u;
        if (!air) {
            ARG(0) = *B(c->r[16] + 5) + 1;
            *B(c->r[16] + 5) = (uint8_t)ARG(0);
            ARG(0) = 0x092F0000u;
        }
    }
    if (low || ARG(0) != 0) {
        ARG(0) = 0x092E88A0u;
        c->r[5] = (uint32_t)S16(ARG(0) + 18);
        ARG(0) = (uint32_t)S16(ARG(0) + 22);
        *H(c->r[17] + 162) = (uint16_t)c->r[5];
        *H(c->r[17] + 166) = (uint16_t)ARG(0);
    }
    ARG(0) = (uint32_t)S16(c->r[17] + 162);
    *H(c->r[17] + 10) = (uint16_t)ARG(0);
    *H(c->r[17] + 314) = (uint16_t)ARG(0);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj, counter): at step 0, once the count reaches +120, step 1 with +78 3; at step 1 0x08821044,
 * 0x089CF024, 0x089CF0A4 and the step on once landed; 0x088219B0 then 0x088215C4. */
SFA_FUNC(089CE234, wait_then_fall_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 5);
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) == 0) {
        c->r[6] = *B(c->r[16] + 120) & 0xFF;
        c->r[5] = (uint32_t)S16(c->r[5] + 2);
        c->r[6] = (uint32_t)((int32_t)(c->r[6] << 16) >> 16);
        c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
        int wait = c->r[5] != 0;
        ARG(0) += 1;
        if (!wait) {
            c->r[5] = 3;
            *B(c->r[16] + 5) = (uint8_t)ARG(0);
            *B(c->r[16] + 78) = (uint8_t)c->r[5];
        }
        ARG(0) = c->r[16]; f_088219B0(c);
    } else {
        c->r[5] = 1;
        if (ARG(0) == c->r[5]) {
            ARG(0) = c->r[16]; f_08821044(c);
            ARG(0) = c->r[16]; f_089CF024(c);
            ARG(0) = c->r[16]; f_089CF0A4(c);
            ARG(0) = (uint32_t)S8(c->r[16] + 78);
            if (ARG(0) == 0) {
                ARG(0) = *B(c->r[16] + 5) + 1;
                *B(c->r[16] + 5) = (uint8_t)ARG(0);
            }
        }
        ARG(0) = c->r[16]; f_088219B0(c);
    }
    ARG(0) = c->r[16]; f_088215C4(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_088215C4(Cpu *c);
void f_089CEFC8(Cpu *c);
void f_089CF024(Cpu *c);

/* (obj, counter): step 0 waits for the +120 count (then step 1 with +78 1); step 1 moves (x by its
 * speed), 0x089CF024 and on landing the step on with +88 from -+100; later 0x089CEFC8; then
 * 0x088215C4. */
SFA_FUNC(089CE2E4, wait_slide_land) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 5);
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) == 0) {
        c->r[6] = *B(c->r[16] + 120) & 0xFF;
        c->r[5] = (uint32_t)S16(c->r[5] + 2);
        c->r[6] = (uint32_t)((int32_t)(c->r[6] << 16) >> 16);
        c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
        int wait = c->r[5] != 0;
        ARG(0) += 1;
        if (!wait) {
            c->r[5] = 1;
            *B(c->r[16] + 5) = (uint8_t)ARG(0);
            *B(c->r[16] + 78) = (uint8_t)c->r[5];
        }
    } else {
        c->r[5] = 1;
        if (ARG(0) != c->r[5]) { ARG(0) = c->r[16]; f_089CEFC8(c); }
        else {
            c->r[5] = *W(c->r[16] + 16);
            c->r[6] = *W(c->r[16] + 96);
            ARG(0) = c->r[16];
            c->r[5] += c->r[6];
            *W(c->r[16] + 16) = c->r[5];
            f_089CF024(c);
            ARG(0) = (uint32_t)S8(c->r[16] + 78);
            if (ARG(0) == 0) {
                ARG(0) = *B(c->r[16] + 5);
                c->r[5] = *W(c->r[16] + 100);
                ARG(0) += 1;
                *B(c->r[16] + 5) = (uint8_t)ARG(0);
                ARG(0) = 0 - c->r[5];
                c->r[5] = c->r[16] + 0x58;
                *W(c->r[5]) = ARG(0);
            }
        }
    }
    ARG(0) = c->r[16]; f_088215C4(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}


void f_088432FC(Cpu *c);
void f_08863114(Cpu *c);
void f_0897B680(Cpu *c);
void f_0897B6EC(Cpu *c);
void f_0897B72C(Cpu *c);

/* (sprite): set up 0xA0 x 0x82 with layers 7, colours 1 / 0x20 / 0x90 and a 0x84 x 0x10 box, the
 * 0x09524AE8 state reset (0xFF / 0 / 5 / 0), then 0x088432FC. */
SFA_FUNC(08842ED0, sprite_setup_a0_82) {
    c->r[29] -= 0x20;
    ARG(1) = 7;
    *B(ARG(0) + 55) = (uint8_t)ARG(1);
    ARG(2) = 1;
    *B(ARG(0) + 56) = (uint8_t)ARG(1);
    ARG(1) = 0xA0;
    *B(ARG(0) + 93) = (uint8_t)ARG(2);
    ARG(3) = 0x82;
    *B(ARG(0) + 136) = (uint8_t)ARG(1);
    *H(ARG(0) + 6) = (uint16_t)ARG(3);
    *B(ARG(0) + 36) = (uint8_t)ARG(2);
    *B(ARG(0) + 37) = (uint8_t)ARG(2);
    *B(ARG(0) + 38) = (uint8_t)ARG(2);
    ARG(1) = 0x20;
    *B(ARG(0) + 39) = (uint8_t)ARG(2);
    *B(ARG(0) + 42) = (uint8_t)ARG(1);
    *B(ARG(0) + 43) = (uint8_t)ARG(1);
    *B(ARG(0) + 44) = (uint8_t)ARG(1);
    ARG(2) = 0x90;
    *B(ARG(0) + 45) = (uint8_t)ARG(1);
    *B(ARG(0) + 48) = (uint8_t)ARG(2);
    *B(ARG(0) + 49) = (uint8_t)ARG(2);
    *B(ARG(0) + 50) = (uint8_t)ARG(2);
    *B(ARG(0) + 51) = (uint8_t)ARG(2);
    *H(ARG(0) + 12) = 0;
    ARG(1) = 0x84;
    *H(ARG(0) + 24) = 0;
    ARG(2) = 0x10;
    *H(ARG(0) + 14) = (uint16_t)ARG(1);
    *H(ARG(0) + 26) = (uint16_t)ARG(2);
    ARG(1) = 0x09520000u;
    *B(ARG(0) + 130) = 0;
    ARG(2) = ARG(1) + 0x4AE8;
    ARG(3) = 5;
    *B(ARG(2) + 1) = 0;
    c->r[8] = 0xFF;
    *B(ARG(2) + 2) = (uint8_t)ARG(3);
    *B(ARG(1) + 19176) = (uint8_t)c->r[8];
    *W(c->r[29] + 16) = c->r[31];
    *B(ARG(2) + 3) = 0;
    f_088432FC(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): the state (+7) on, facing from +697, +235 set, 0x08863114; then 0x0897B6EC when the
 * +836 flag is set (and, without +373, 0x0897B72C is set), else 0x0897B680 (always with +193). */
SFA_FUNC(0897B5A4, pick_b680_b6ec) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = (uint32_t)S8(c->r[16] + 697);
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = 1;
    *B(c->r[16] + 11) = (uint8_t)c->r[5];
    *B(c->r[16] + 235) = (uint8_t)ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; f_08863114(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 193);
    if (ARG(0) != 0) { ARG(0) = c->r[16]; f_0897B680(c); goto done; }
    ARG(0) = (uint32_t)S8(c->r[16] + 373);
    {
        int set = ARG(0) != 0;
        ARG(0) = c->r[16] + 0x334;
        if (set) {
            ARG(0) = (uint32_t)S8(ARG(0) + 8);
            if (ARG(0) != 0) { ARG(0) = c->r[16]; f_0897B6EC(c); }
            else { ARG(0) = c->r[16]; f_0897B680(c); }
            goto done;
        }
    }
    ARG(0) = c->r[16]; f_0897B72C(c);
    {
        int none = c->r[2] == 0;
        ARG(0) = c->r[16] + 0x334;
        if (none) { ARG(0) = c->r[16]; f_0897B680(c); goto done; }
    }
    ARG(0) = (uint32_t)S8(ARG(0) + 8);
    if (ARG(0) != 0) { ARG(0) = c->r[16]; f_0897B6EC(c); }
    else { ARG(0) = c->r[16]; f_0897B680(c); }
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_08821044(Cpu *c);
void f_088215C4(Cpu *c);
void f_089CF024(Cpu *c);
void f_089CF0A4(Cpu *c);

/* (obj, ref): step 0: once ref's +2 reaches +120 step 1 with +78 3; step 1: with +117 set
 * 0x0951FAB4 less +100, 0x08821044, 0x089CF024, 0x089CF0A4 and with +78 run out the step on; then
 * the +82 count on, +160 0x70 on odd frames else 0x90, and 0x088215C4. */
SFA_FUNC(089CE968, blink_count_wait) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 5);
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) == 0) {
        c->r[6] = *B(c->r[16] + 120) & 0xFF;
        c->r[5] = (uint32_t)S16(c->r[5] + 2);
        c->r[6] = (uint32_t)((int32_t)(c->r[6] << 16) >> 16);
        c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
        ARG(0) += 1;
        if (c->r[5] == 0) {
            c->r[5] = 3;
            *B(c->r[16] + 5) = (uint8_t)ARG(0);
            *B(c->r[16] + 78) = (uint8_t)c->r[5];
        }
        ARG(0) = (uint32_t)S16(c->r[16] + 82);
    } else {
        c->r[5] = 1;
        if (ARG(0) == c->r[5]) {
            ARG(0) = *B(c->r[16] + 117);
            c->r[5] = 0x09520000u;
            if (ARG(0) != 0) {
                ARG(0) = *W(c->r[16] + 100);
                c->r[5] = 0x0951F950u;
                c->r[6] = *W(c->r[5] + 164);
                ARG(0) = c->r[6] - ARG(0);
                *W(c->r[5] + 164) = ARG(0);
            }
            ARG(0) = c->r[16]; f_08821044(c);
            ARG(0) = c->r[16]; f_089CF024(c);
            ARG(0) = c->r[16]; f_089CF0A4(c);
            ARG(0) = (uint32_t)S8(c->r[16] + 78);
            if (ARG(0) == 0) {
                ARG(0) = *B(c->r[16] + 5) + 1;
                *B(c->r[16] + 5) = (uint8_t)ARG(0);
            }
        }
        ARG(0) = (uint32_t)S16(c->r[16] + 82);
    }
    ARG(0) += 1;
    *H(c->r[16] + 82) = (uint16_t)ARG(0);
    ARG(0) = (ARG(0) & 1) != 0 ? 0x70 : 0x90;
    *B(c->r[16] + 160) = (uint8_t)ARG(0);
    ARG(0) = c->r[16]; f_088215C4(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}


void f_08821044(Cpu *c);
void f_088215C4(Cpu *c);
void f_088219B0(Cpu *c);
void f_088432FC(Cpu *c);
void f_089CF024(Cpu *c);
void f_089CF0A4(Cpu *c);

/* (obj): +93 set, 0x088432FC; the +48..+51 colour pulse by 2 each way, its direction (+130)
 * flipped at 0x10 (going down) or 0x90 (going up). */
SFA_FUNC(088431C8, colour_pulse) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 1;
    *B(c->r[16] + 93) = (uint8_t)ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; f_088432FC(c);
    c->r[5] = *B(c->r[16] + 130);
    ARG(0) = *B(c->r[16] + 48);
    int up = c->r[5] != 0;
    uint32_t d = up ? 2 : 0xFFFFFFFEu;
    ARG(0) += d;
    c->r[6] = up ? (int32_t)ARG(0) < 145 : (int32_t)ARG(0) < 16;
    if (up ? c->r[6] == 0 : c->r[6] != 0) {
        uint32_t edge = up ? 0x90 : 0x10;
        ARG(0) = c->r[5] ^ 1;
        c->r[5] = edge;
        *B(c->r[16] + 130) = (uint8_t)ARG(0);
        *B(c->r[16] + 48) = (uint8_t)edge;
        *B(c->r[16] + 49) = (uint8_t)edge;
        *B(c->r[16] + 50) = (uint8_t)edge;
        *B(c->r[16] + 51) = (uint8_t)edge;
    } else {
        c->r[5] = *B(c->r[16] + 49);
        c->r[6] = *B(c->r[16] + 50);
        *B(c->r[16] + 48) = (uint8_t)ARG(0);
        ARG(0) = c->r[5] + d;
        c->r[5] = *B(c->r[16] + 51);
        *B(c->r[16] + 49) = (uint8_t)ARG(0);
        ARG(0) = c->r[6] + d;
        *B(c->r[16] + 50) = (uint8_t)ARG(0);
        ARG(0) = c->r[5] + d;
        *B(c->r[16] + 51) = (uint8_t)ARG(0);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj, ref): step 0: once ref's +2 reaches +120 step 1 with +78 3, then 0x088219B0; step 1:
 * 0x08821044, 0x089CF024, 0x089CF0A4 and with +78 run out the step on, else after the +137 wait the
 * +78 bits add +80 to y speed (bit 0) and +136 to y step (bit 1); then 0x088219B0; always
 * 0x088215C4. */
SFA_FUNC(089CEE08, wait_then_accel) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 5);
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) == 0) {
        c->r[6] = *B(c->r[16] + 120) & 0xFF;
        c->r[5] = (uint32_t)S16(c->r[5] + 2);
        c->r[6] = (uint32_t)((int32_t)(c->r[6] << 16) >> 16);
        c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
        ARG(0) += 1;
        if (c->r[5] == 0) {
            c->r[5] = 3;
            *B(c->r[16] + 5) = (uint8_t)ARG(0);
            *B(c->r[16] + 78) = (uint8_t)c->r[5];
        }
        ARG(0) = c->r[16]; f_088219B0(c);
        goto tail;
    }
    c->r[5] = 1;
    if (ARG(0) == c->r[5]) {
        ARG(0) = c->r[16]; f_08821044(c);
        ARG(0) = c->r[16]; f_089CF024(c);
        ARG(0) = c->r[16]; f_089CF0A4(c);
        c->r[5] = (uint32_t)S8(c->r[16] + 78);
        if (c->r[5] == 0) {
            ARG(0) = *B(c->r[16] + 5) + 1;
            *B(c->r[16] + 5) = (uint8_t)ARG(0);
        } else {
            ARG(0) = (uint32_t)S8(c->r[16] + 137);
            int ready = (int32_t)ARG(0) <= 0;
            ARG(0) -= 1;
            if (!ready) *B(c->r[16] + 137) = (uint8_t)ARG(0);
            else {
                ARG(0) = c->r[5] & 1;
                int b0 = ARG(0) != 0;
                ARG(0) = c->r[5] & 2;
                if (b0) {
                    ARG(0) = *W(c->r[16] + 104);
                    c->r[6] = (uint32_t)S8(c->r[16] + 80);
                    ARG(0) += c->r[6];
                    *W(c->r[16] + 104) = ARG(0);
                    ARG(0) = c->r[5] & 2;
                }
                if (ARG(0) != 0) {
                    ARG(0) = *W(c->r[16] + 108);
                    c->r[5] = (uint32_t)S8(c->r[16] + 136);
                    ARG(0) += c->r[5];
                    *W(c->r[16] + 108) = ARG(0);
                }
            }
        }
    }
    ARG(0) = c->r[16]; f_088219B0(c);
tail:
    ARG(0) = c->r[16]; f_088215C4(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_08821044(Cpu *c);
void f_088215C4(Cpu *c);
void f_089CEFC8(Cpu *c);
void f_089CF024(Cpu *c);
void f_089CF0A4(Cpu *c);

/* (obj, ref): step 0 once ref's +2 reaches +120 on with +82 from +138; 1 0x08821044 and the +82
 * wait, then on with +78 3 and its x/y steps reversed; 2 0x08821044, 0x089CF024, 0x089CF0A4 and
 * once +78 runs out on with y 0x4000 .. -0x200 and +88 -0x4000; 3 0x089CEFC8; then 0x088215C4. */
SFA_FUNC(089CDE20, rise_steps) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 5);
    *W(c->r[29] + 20) = c->r[31];
    c->r[6] = (int32_t)ARG(0) < 2;
    if (c->r[6] == 0) {
        c->r[5] = (int32_t)ARG(0) < 3;
        int two = c->r[5] != 0;
        ARG(0) = (int32_t)ARG(0) < 4;
        if (two) {
            ARG(0) = c->r[16]; f_08821044(c);
            ARG(0) = c->r[16]; f_089CF024(c);
            ARG(0) = c->r[16]; f_089CF0A4(c);
            ARG(0) = (uint32_t)S8(c->r[16] + 78);
            if (ARG(0) == 0) {
                ARG(0) = *B(c->r[16] + 5) + 1;
                c->r[5] = 0x4000;
                *B(c->r[16] + 5) = (uint8_t)ARG(0);
                ARG(0) = 0xFFFFFE00u;
                *W(c->r[16] + 100) = c->r[5];
                *W(c->r[16] + 108) = ARG(0);
                ARG(0) = 0xFFFFC000u;
                c->r[5] = c->r[16] + 0x58;
                *W(c->r[5]) = ARG(0);
            }
        } else if (ARG(0) != 0) {
            ARG(0) = c->r[16]; f_089CEFC8(c);
        }
        goto tail;
    }
    if ((int32_t)ARG(0) < 0) goto tail;
    if ((int32_t)ARG(0) <= 0) {
        c->r[6] = *B(c->r[16] + 120) & 0xFF;
        c->r[5] = (uint32_t)S16(c->r[5] + 2);
        c->r[6] = (uint32_t)((int32_t)(c->r[6] << 16) >> 16);
        c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
        if (c->r[5] != 0) goto tail;
        c->r[5] = (uint32_t)S8(c->r[16] + 138);
        ARG(0) += 1;
        c->r[5] <<= 24;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
        ARG(0) = (uint32_t)((int32_t)c->r[5] >> 24);
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
        goto tail;
    }
    ARG(0) = c->r[16]; f_08821044(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
    c->r[5] = ARG(0) << 16;
    *H(c->r[16] + 82) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = *B(c->r[16] + 5);
        c->r[5] = *W(c->r[16] + 104);
        ARG(0) += 1;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
        c->r[6] = 3;
        ARG(0) = *W(c->r[16] + 108);
        *B(c->r[16] + 78) = (uint8_t)c->r[6];
        c->r[5] = 0 - c->r[5];
        *W(c->r[16] + 104) = c->r[5];
        ARG(0) = 0 - ARG(0);
        *W(c->r[16] + 108) = ARG(0);
    }
tail:
    ARG(0) = c->r[16]; f_088215C4(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}


void f_089CF024(Cpu *c);

/* (obj, ref): until ref's +2 reaches +119 the step (+4) on; else by +5: 0 once +120 is reached on,
 * 1 moved with the 0x092E88A0 camera (both on x) and on once 0x089CF024 clears +78, 2 tracking;
 * the 0x0951FAB2/0x0951FAB6 target follows 0x092E88B2/B6 and the 0x0951F95A/0x0951FA8A pair takes
 * its x. */
SFA_FUNC(089CE6C8, camera_follow_steps) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[6] = *B(c->r[16] + 119);
    ARG(0) = (uint32_t)S16(c->r[5] + 2);
    c->r[5] = (uint32_t)((int32_t)((c->r[6] & 0xFF) << 16) >> 16);
    *W(c->r[29] + 20) = c->r[17];
    c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = 0x0951F950u;
    if (c->r[5] == 0) {
        ARG(0) = *B(c->r[16] + 4) + 1;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
        goto out_x;
    }
    c->r[5] = *B(c->r[16] + 5);
    if ((int32_t)c->r[5] > 0) {
        ARG(0) = (int32_t)c->r[5] < 2;
        int one = ARG(0) != 0;
        ARG(0) = (int32_t)c->r[5] < 3;
        if (one) {
            ARG(0) = *W(c->r[16] + 16);
            c->r[5] = *W(c->r[16] + 96);
            c->r[6] = 0x092F0000u;
            ARG(0) += c->r[5];
            *W(c->r[16] + 16) = ARG(0);
            c->r[6] = 0x092E88A0u;
            c->r[7] = *W(c->r[6] + 16);
            ARG(0) = c->r[16];
            c->r[5] = c->r[7] + c->r[5];
            *W(c->r[6] + 16) = c->r[5]; f_089CF024(c);
            ARG(0) = (uint32_t)S8(c->r[16] + 78);
            if (ARG(0) == 0) {
                ARG(0) = *B(c->r[16] + 5) + 1;
                *B(c->r[16] + 5) = (uint8_t)ARG(0);
            }
            goto track;
        }
        if (ARG(0) != 0) goto track;
        ARG(0) = (uint32_t)S16(c->r[17] + 162);
        goto store;
    }
    if ((int32_t)c->r[5] < 0) { ARG(0) = (uint32_t)S16(c->r[17] + 162); goto store; }
    c->r[6] = *B(c->r[16] + 120);
    c->r[6] = (uint32_t)((int32_t)((c->r[6] & 0xFF) << 16) >> 16);
    ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[6];
    if (ARG(0) == 0) {
        ARG(0) = c->r[5] + 1;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
    }
track:
    ARG(0) = 0x092E88A0u;
    c->r[5] = (uint32_t)S16(ARG(0) + 18);
    ARG(0) = (uint32_t)S16(ARG(0) + 22);
    *H(c->r[17] + 162) = (uint16_t)c->r[5];
    *H(c->r[17] + 166) = (uint16_t)ARG(0);
out_x:
    ARG(0) = (uint32_t)S16(c->r[17] + 162);
store:
    *H(c->r[17] + 10) = (uint16_t)ARG(0);
    *H(c->r[17] + 314) = (uint16_t)ARG(0);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}


void f_08821044(Cpu *c);
void f_088215C4(Cpu *c);
void f_088219B0(Cpu *c);
void f_089CF024(Cpu *c);

/* (obj, ref): step 0 once ref's +2 reaches +120 on; 1 moving on x until within 48 of +112 (then on
 * with +78 1); 2 x speed stepping, 0x089CF024 and on once +78 clears; 3 once ref's +2 reaches +80
 * stopped and on; later 0x08821044 and with +78 bit 1 the +4 step on; 0x088219B0 each frame and
 * 0x088215C4 always. */
SFA_FUNC(089CE0A8, approach_steps) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 5);
    *W(c->r[29] + 20) = c->r[31];
    c->r[6] = 1;
    if (ARG(0) == 0) {
        c->r[6] = *B(c->r[16] + 120) & 0xFF;
        c->r[5] = (uint32_t)S16(c->r[5] + 2);
        c->r[6] = (uint32_t)((int32_t)(c->r[6] << 16) >> 16);
        c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
        ARG(0) += 1;
        if (c->r[5] == 0) *B(c->r[16] + 5) = (uint8_t)ARG(0);
        goto tail;
    }
    if (ARG(0) == c->r[6]) {
        c->r[5] = *W(c->r[16] + 16);
        c->r[7] = *W(c->r[16] + 96);
        c->r[8] = (uint32_t)S16(c->r[16] + 112);
        c->r[5] += c->r[7];
        *W(c->r[16] + 16) = c->r[5];
        c->r[5] = (uint32_t)S16(c->r[16] + 18);
        c->r[5] = (uint32_t)((int32_t)((c->r[8] - c->r[5]) << 16) >> 16);
        if ((int32_t)c->r[5] < 0) c->r[5] = (uint32_t)((int32_t)((0 - c->r[5]) << 16) >> 16);
        c->r[5] = (int32_t)c->r[5] < 49;
        ARG(0) += 1;
        if (c->r[5] != 0) {
            *B(c->r[16] + 5) = (uint8_t)ARG(0);
            *B(c->r[16] + 78) = (uint8_t)c->r[6];
        }
        ARG(0) = c->r[16]; f_088219B0(c);
        goto tail;
    }
    c->r[6] = 2;
    {
        int other = ARG(0) != c->r[6];
        c->r[6] = 3;
        if (!other) {
            ARG(0) = *W(c->r[16] + 16);
            c->r[5] = *W(c->r[16] + 96);
            c->r[6] = *W(c->r[16] + 104);
            ARG(0) += c->r[5];
            *W(c->r[16] + 16) = ARG(0);
            ARG(0) = c->r[5] + c->r[6];
            *W(c->r[16] + 96) = ARG(0);
            ARG(0) = c->r[16]; f_089CF024(c);
            ARG(0) = (uint32_t)S8(c->r[16] + 78);
            if (ARG(0) == 0) {
                ARG(0) = *B(c->r[16] + 5) + 1;
                *B(c->r[16] + 5) = (uint8_t)ARG(0);
            }
            ARG(0) = c->r[16]; f_088219B0(c);
            goto tail;
        }
    }
    if (ARG(0) == c->r[6]) {
        c->r[6] = (uint32_t)S8(c->r[16] + 80);
        c->r[5] = (uint32_t)S16(c->r[5] + 2);
        c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
        ARG(0) += 1;
        if (c->r[5] == 0) {
            *B(c->r[16] + 5) = (uint8_t)ARG(0);
            *W(c->r[16] + 104) = 0;
            *W(c->r[16] + 96) = 0;
        }
        ARG(0) = c->r[16]; f_088219B0(c);
        goto tail;
    }
    ARG(0) = c->r[16]; f_08821044(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 78) & 2;
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 4) + 1;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
        goto tail;
    }
    ARG(0) = c->r[16]; f_088219B0(c);
tail:
    ARG(0) = c->r[16]; f_088215C4(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_088215C4(Cpu *c);
void f_088230F4(Cpu *c);
void f_08876998(Cpu *c);
void f_088857FC(Cpu *c);
void f_08885874(Cpu *c);

/* (a): a child of +88 (o) by step +4: 0 the start (+9 1, +112 0xFFF, +344 -1, +80 1, o's +24,
 * +171, +128 and +200 copied), 0x08876998 and 0x088857FC; 1 0x08885874, then with o's +251 the
 * +82 count (at 0 +32 from +34 and 0x088857FC, ending unless o's +1) and 0x088215C4 unless o's
 * +572, else the 2 end; 2 by o's step 1/0/8 0x088857FC and 0x088215C4 or step 3; else 0x088230F4. */
SFA_FUNC(08885648, child_follow_steps) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(c->r[16] + 88);
    c->r[5] = *B(c->r[16] + 4);
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = 1;
    if (c->r[5] == 0) {
        c->r[5] += 1;
        c->r[6] = 1;
        *B(c->r[16] + 4) = (uint8_t)c->r[5];
        c->r[5] = 0xFFF;
        *B(c->r[16] + 9) = 1;
        *H(c->r[16] + 112) = 0xFFF;
        *B(c->r[16] + 123) = 0;
        *B(c->r[16] + 116) = 0;
        c->r[5] = 0xFFFFFFFFu;
        *B(c->r[16] + 127) = 0;
        *B(c->r[16] + 344) = 0xFF;
        *B(c->r[16] + 80) = 1;
        ARG(0) = *H(c->r[17] + 24);
        *H(c->r[16] + 24) = (uint16_t)ARG(0);
        ARG(0) = (uint32_t)S8(c->r[17] + 171);
        *B(c->r[16] + 171) = (uint8_t)ARG(0);
        c->r[5] = *W(c->r[17] + 128);
        ARG(0) = c->r[16];
        *W(c->r[16] + 128) = c->r[5];
        c->r[5] = *W(c->r[17] + 200);
        *W(c->r[16] + 200) = c->r[5]; f_08876998(c);
        ARG(0) = c->r[16];
        c->r[5] = c->r[17]; f_088857FC(c);
        goto out;
    }
    c->r[6] = 2;
    if (c->r[5] == ARG(0)) {
        ARG(0) = c->r[16];
        c->r[5] = c->r[17]; f_08885874(c);
        ARG(0) = (uint32_t)S8(c->r[17] + 251);
        {
            int clear = ARG(0) == 0;
            ARG(0) = 2;
            if (clear) {
                *B(c->r[16]) = 2;
                *B(c->r[16] + 4) = 2;
                *B(c->r[16] + 5) = 0;
                *B(c->r[16] + 6) = 0;
                *B(c->r[16] + 7) = 0;
                *B(c->r[16] + 136) = 0;
                goto out;
            }
        }
        ARG(0) = (uint32_t)S8(c->r[17] + 572);
        if (ARG(0) != 0) goto out;
        ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
        c->r[5] = ARG(0) << 16;
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
        ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
        if ((int32_t)ARG(0) >= 0) {
            ARG(0) = (uint32_t)S16(c->r[16] + 32) + 1;
            *H(c->r[16] + 32) = (uint16_t)ARG(0);
        } else {
            ARG(0) = (uint32_t)S16(c->r[16] + 34);
            *H(c->r[16] + 82) = 0;
            *H(c->r[16] + 32) = (uint16_t)ARG(0);
            ARG(0) = c->r[16];
            c->r[5] = c->r[17]; f_088857FC(c);
            ARG(0) = *B(c->r[17] + 1);
            if (ARG(0) == 0) goto out;
        }
        ARG(0) = c->r[16]; f_088215C4(c);
        goto out;
    }
    if (c->r[5] != c->r[6]) {
        ARG(0) = c->r[16]; f_088230F4(c);
        goto out;
    }
    c->r[5] = *B(c->r[17] + 4);
    if (c->r[5] == ARG(0)) {
        ARG(0) = *B(c->r[17] + 5);
        if (ARG(0) == 0) {
            ARG(0) = *B(c->r[17] + 6);
            c->r[5] = 8;
            if (ARG(0) == c->r[5]) {
                ARG(0) = c->r[16];
                c->r[5] = c->r[17]; f_088857FC(c);
                ARG(0) = c->r[16]; f_088215C4(c);
                goto out;
            }
        }
    }
    ARG(0) = 3;
    *B(c->r[16] + 4) = 3;
    *B(c->r[16] + 5) = 0;
    *B(c->r[16] + 6) = 0;
    *B(c->r[16] + 7) = 0;
out:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}



void f_0880A6CC(Cpu *c);
void f_08885234(Cpu *c);

/* (): the stat editor screen (0x09525DA0, texts at 0x08A25380): the points (0x08885234, 8
 * digits) at 0x68/0x66; the five stats at 0x88 down from 0x88 by 0x10, each colour 0xA under
 * its 0x08A3E87A limit (row +42) else 0xB; the six marks of the cell's row (0x08A3E850 bits of
 * +16 clear) from the 0x08A2539C places; the +40 value at 0x128/0x6F unless -1. Every text's +3
 * gets 5. */
SFA_FUNC(08885328, stat_editor_draw) {
    static const uint32_t ra_num[5] = { 0x088853E0u, 0x08885428u, 0x08885470u, 0x088854B8u, 0x088854FCu };
    c->r[29] -= 0x50;
    *W(c->r[29] + 64) = c->r[30];
    c->r[30] = 0x08A20000u;
    *W(c->r[29] + 32) = c->r[16];
    *W(c->r[29] + 56) = c->r[22];
    c->r[16] = 0x08A25380u;
    c->r[22] = 0x09525DA0u;
    ARG(0) = *W(c->r[16] + 4);
    c->r[5] = *W(c->r[22] + 4);
    *W(c->r[29] + 36) = c->r[17];
    *W(c->r[29] + 40) = c->r[18];
    *W(c->r[29] + 44) = c->r[19];
    *W(c->r[29] + 48) = c->r[20];
    *W(c->r[29] + 52) = c->r[21];
    *W(c->r[29] + 60) = c->r[23];
    *W(c->r[29] + 68) = c->r[31];
    c->r[6] = 8; f_08885234(c);
    ARG(0) = *W(c->r[16] + 4);
    c->r[5] = 1;
    c->r[6] = 0x68;
    c->r[7] = 0x66;
    c->r[8] = 0xB; f_0880A6CC(c);
    c->r[23] = 5;
    *B(c->r[2] + 3) = 5;
    ARG(0) = (uint32_t)S8(c->r[22] + 42);
    c->r[5] = ARG(0) + (ARG(0) << 3);
    ARG(0) += c->r[5];
    c->r[5] = 0x08A3E87Au;
    c->r[18] = ARG(0) + c->r[5];
    for (int i = 0; i < 5; i++) {
        ARG(0) = (uint32_t)S16(c->r[22] + 20 + 2 * i);
        c->r[5] = (uint32_t)S16(c->r[18]);
        c->r[17] = 0xA;
        if (i < 4) c->r[18] += 2;
        c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
        if (c->r[5] == 0) c->r[17] = 0xB;
        c->r[5] = ARG(0);
        ARG(0) = *W(c->r[16] + 8 + 4 * i);
        c->r[6] = 4; c->r[31] = ra_num[i]; f_08885234(c);
        ARG(0) = *W(c->r[16] + 8 + 4 * i);
        c->r[8] = c->r[17] & 0xFF;
        c->r[5] = 0;
        c->r[6] = 0x88;
        c->r[7] = 0x88 + 0x10 * i; c->r[31] = ra_num[i] + 0x18; f_0880A6CC(c);
        if (i == 4) ARG(0) = c->r[2];
        *B(c->r[2] + 3) = (uint8_t)c->r[23];
    }
    c->r[5] = (uint32_t)S8(c->r[22] + 45);
    c->r[6] = (uint32_t)S8(c->r[22] + 46);
    c->r[7] = c->r[5] + c->r[5];
    c->r[5] = (c->r[5] + c->r[7] + c->r[6]) & 0xFF;
    c->r[6] = 6;
    DIV(c, c->r[5], c->r[6]);
    c->r[21] = 0x08A3E850u;
    c->r[19] = 0x089FEF40u;
    c->r[18] = 0x08A2539Cu;
    c->r[16] = 0;
    c->r[20] = 1;
    c->r[5] = c->lo;
    c->r[6] = c->r[5] + c->r[5];
    c->r[5] += c->r[6];
    c->r[17] = (c->r[5] + c->r[5]) & 0xFF;
    do {
        c->r[5] = c->r[17] + c->r[21];
        c->r[6] = *W(c->r[22] + 16);
        c->r[5] = *B(c->r[5]);
        c->r[5] = c->r[6] & (c->r[20] << (c->r[5] & 31));
        if (c->r[5] == 0) {
            ARG(0) = (c->r[16] << 2) + c->r[18];
            c->r[5] = *H(ARG(0));
            ARG(0) = *H(ARG(0) + 2);
            c->r[6] = (uint32_t)(int32_t)(int16_t)c->r[5];
            c->r[7] = (uint32_t)(int32_t)(int16_t)ARG(0);
            ARG(0) = c->r[19];
            c->r[5] = 0;
            c->r[8] = 0xA; f_0880A6CC(c);
            ARG(0) = c->r[2];
        }
        c->r[16] = (c->r[16] + 1) & 0xFF;
        c->r[17] += 1;
        *B(ARG(0) + 3) = (uint8_t)c->r[23];
        c->r[5] = (int32_t)c->r[16] < 6;
        c->r[17] &= 0xFF;
    } while (c->r[5] != 0);
    c->r[22] = (uint32_t)S16(c->r[22] + 40);
    ARG(0) = 0xFFFFFFFFu;
    if (c->r[22] != ARG(0)) {
        ARG(0) = *W(c->r[30] + 21376);
        c->r[5] = c->r[22];
        c->r[6] = 8; f_08885234(c);
        ARG(0) = *W(c->r[30] + 21376);
        c->r[5] = 1;
        c->r[6] = 0x128;
        c->r[7] = 0x6F;
        c->r[8] = 0xB; f_0880A6CC(c);
        *B(c->r[2] + 3) = (uint8_t)c->r[23];
    }
    c->r[16] = *W(c->r[29] + 32);
    c->r[17] = *W(c->r[29] + 36);
    c->r[18] = *W(c->r[29] + 40);
    c->r[19] = *W(c->r[29] + 44);
    c->r[20] = *W(c->r[29] + 48);
    c->r[21] = *W(c->r[29] + 52);
    c->r[22] = *W(c->r[29] + 56);
    c->r[23] = *W(c->r[29] + 60);
    c->r[30] = *W(c->r[29] + 64);
    c->r[31] = *W(c->r[29] + 68);
    c->r[29] += 0x50;
}



void f_0880A6CC(Cpu *c);
void f_08842014(Cpu *c);

/* 08842108 text: 0x0880A6CC (text, a1, x, y, colour). */
static void rec_text(Cpu *c, uint32_t text, uint32_t a1, uint32_t x, uint32_t y, uint32_t colour, uint32_t ra) {
    ARG(0) = text;
    c->r[5] = a1;
    c->r[6] = x;
    c->r[7] = y;
    c->r[8] = colour; c->r[31] = ra; f_0880A6CC(c);
}

/* 08842108 number: 0x08842014 (buffer, value, digits). */
static void rec_number(Cpu *c, uint32_t buf, uint32_t value, uint32_t digits, uint32_t ra) {
    ARG(0) = buf;
    c->r[5] = value;
    c->r[6] = digits; c->r[31] = ra; f_08842014(c);
}

/* 08842108 rank: the rank v (record +5..+7) as "--" past 30, "??" when the level +4 is past 30,
 * else the table word (0x08A11E0C/0x08A11E88/0x08A11F04) as a number at (0x77, y); returns the
 * text drawn. */
static uint32_t rec_rank(Cpu *c, uint32_t v, uint32_t field, uint32_t table, uint32_t y, const uint32_t *ra) {
    if (!((int32_t)v < 31)) {
        rec_text(c, *W(c->r[18] + 80), 0, 0x77, y, 0xB, ra[0]);
        return c->r[2];
    }
    uint32_t lvl = *B(c->r[16] + 4);
    if (!((int32_t)lvl < 31)) {
        rec_text(c, *W(c->r[18] + 84), 0, 0x77, y, 0xB, ra[1]);
        return c->r[2];
    }
    c->r[5] = 0x08A10000u + table;
    c->r[6] = *W(c->r[18] + field);
    ARG(0) = (v << 2) + c->r[5];
    rec_number(c, c->r[6], *W(ARG(0)), 8, ra[2]);
    rec_text(c, *W(c->r[18] + field), 0, 0x77, y, 0xA, ra[3]);
    return c->r[2];
}

/* (): the record's page (the 0x0951CE38 record, texts at 0x08A12C54): the level (+4 + 1) at
 * 0x8F/0x24; for the three ranks rows (y 0x47 then 0x6B/0x88/0xA5) their labels, the +8 / +12 /
 * +16 / +20 numbers, the +5..+7 levels at 0x64 and the ranks; the five stats at 0x140 (+38..+46,
 * colour 0xA under their +48..+56 limit, else 0xB). Every text's +3 gets 5. */
SFA_FUNC(08842108, record_info_draw) {
    static const uint32_t ra_r1[4] = { 0x088422C0u, 0x088422ECu, 0x08842314u, 0x0884232Cu };
    static const uint32_t ra_r2[4] = { 0x088423C0u, 0x088423ECu, 0x08842414u, 0x0884242Cu };
    static const uint32_t ra_r3[4] = { 0x088424C0u, 0x088424ECu, 0x08842514u, 0x0884252Cu };
    c->r[29] -= 0x40;
    ARG(0) = 0x0951CE28u;
    *W(c->r[29] + 36) = c->r[17];
    c->r[17] = 0x08A10000u;
    *W(c->r[29] + 32) = c->r[16];
    *W(c->r[29] + 40) = c->r[18];
    c->r[16] = *W(ARG(0) + 16);
    c->r[18] = c->r[17] + 0x2C54;
    *W(c->r[29] + 44) = c->r[19];
    *W(c->r[29] + 48) = c->r[31];
    rec_number(c, *W(c->r[18] + 8), *B(c->r[16] + 4) + 1, 2, 0x08842148u);
    rec_text(c, *W(c->r[18] + 8), 2, 0x8F, 0x24, 0xB, 0x08842160u);
    rec_text(c, *W(c->r[17] + 11348), 0, 0x11, 0x47, 0xA, 0x08842178u);
    rec_number(c, *W(c->r[18] + 16), *W(c->r[16] + 8), 8, 0x08842188u);
    rec_text(c, *W(c->r[18] + 16), 0, 0x2F, 0x47, 0xA, 0x088421A0u);
    {
        static const uint8_t yy[3] = { 0x5A, 0x77, 0x94 };
        static const uint32_t base[3] = { 0x088421B4u, 0x088421E8u, 0x08842218u };
        for (int i = 0; i < 3; i++) {
            rec_number(c, *W(c->r[18] + 24 + 4 * i), *B(c->r[16] + 5 + i) + 1, 2, base[i]);
            rec_text(c, *W(c->r[18] + 24 + 4 * i), 1, 0x64, yy[i], 0xB, base[i] + 0x18);
            if (i == 0) c->r[19] = 5;
            *B(c->r[2] + 3) = (uint8_t)c->r[19];
        }
    }
    {
        static const uint8_t yy[3] = { 0x6B, 0x88, 0xA5 };
        static const uint16_t tab[3] = { 0x1E0C, 0x1E88, 0x1F04 };
        static const uint32_t ra_lbl[3] = { 0x0884224Cu, 0x0884234Cu, 0x0884244Cu };
        const uint32_t *ra_rank[3] = { ra_r1, ra_r2, ra_r3 };
        for (int i = 0; i < 3; i++) {
            rec_text(c, *W(c->r[17] + 11348), 0, 0x11, yy[i], 0xA, ra_lbl[i]);
            *B(c->r[2] + 3) = (uint8_t)c->r[19];
            rec_number(c, *W(c->r[18] + 36 + 8 * i), *W(c->r[16] + 12 + 4 * i), 8, ra_lbl[i] + 0x14);
            rec_text(c, *W(c->r[18] + 36 + 8 * i), 0, 0x2F, yy[i], 0xA, ra_lbl[i] + 0x2C);
            *B(c->r[2] + 3) = (uint8_t)c->r[19];
            rec_text(c, *W(c->r[18] + 4), 0, 0x6F, yy[i], 0xA, ra_lbl[i] + 0x48);
            *B(c->r[2] + 3) = (uint8_t)c->r[19];
            uint32_t v = *B(c->r[16] + 5 + i);
            if (i == 2) c->r[17] = v;
            uint32_t t = rec_rank(c, v, 40 + 8 * i, tab[i], yy[i], ra_rank[i]);
            if (i == 2) c->r[17] = t;
            else ARG(0) = t;
            *B(t + 3) = (uint8_t)c->r[19];
        }
    }
    for (int i = 0; i < 5; i++) {
        c->r[17] = (uint32_t)S16(c->r[16] + 38 + 2 * i);
        ARG(0) = (uint32_t)S16(c->r[16] + 48 + 2 * i);
        c->r[19] = 0xA;
        ARG(0) = (int32_t)c->r[17] < (int32_t)ARG(0);
        if (ARG(0) == 0) c->r[19] = 0xB;
        rec_number(c, *W(c->r[18] + 60 + 4 * i), c->r[17], 4, 0x0884255Cu + 0x40 * i);
        rec_text(c, *W(c->r[18] + 60 + 4 * i), 0, 0x140, 0x80 + 0x10 * i, c->r[19] & 0xFF, 0x08842574u + 0x40 * i);
    }
    c->r[16] = *W(c->r[29] + 32);
    c->r[17] = *W(c->r[29] + 36);
    c->r[18] = *W(c->r[29] + 40);
    c->r[19] = *W(c->r[29] + 44);
    c->r[31] = *W(c->r[29] + 48);
    c->r[29] += 0x40;
}



void f_08883858(Cpu *c);
void f_08883910(Cpu *c);
void f_08883A20(Cpu *c);
void f_08883B10(Cpu *c);

/* (e, p): an effect's set-up: 0x08883858 (e, p, kind), 0x08883B10 (e, p, k2), 0x08883910 (e,
 * size), 0x08883A20 (e, n). */
static void effect_setup(Cpu *c, uint32_t kind, uint32_t k2, uint32_t size, uint32_t n, uint32_t ra) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    c->r[16] = c->r[5];
    c->r[17] = ARG(0);
    *W(c->r[29] + 24) = c->r[31];
    c->r[6] = kind; c->r[31] = ra; f_08883858(c);
    ARG(0) = c->r[17]; c->r[5] = c->r[16];
    c->r[6] = k2; c->r[31] = ra + 0x10; f_08883B10(c);
    ARG(0) = c->r[17];
    c->r[5] = size; c->r[31] = ra + 0x1C; f_08883910(c);
    ARG(0) = c->r[17];
    c->r[5] = n; c->r[31] = ra + 0x28; f_08883A20(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

SFA_FUNC(08882D38, effect_setup_3_7_28_4) { effect_setup(c, 3, 7, 0x28, 4, 0x08882D58u); }

SFA_FUNC(08882F3C, effect_setup_2_7_30_4) { effect_setup(c, 2, 7, 0x30, 4, 0x08882F5Cu); }

SFA_FUNC(08883214, effect_setup_2_4_28_2) { effect_setup(c, 2, 4, 0x28, 2, 0x08883234u); }

SFA_FUNC(08883330, effect_setup_2_7_28_5) { effect_setup(c, 2, 7, 0x28, 5, 0x08883350u); }



void f_08821330(Cpu *c);
void f_088215C4(Cpu *c);
void f_08883858(Cpu *c);
void f_08883910(Cpu *c);
void f_08883A20(Cpu *c);
void f_08883A80(Cpu *c);
void f_08883B10(Cpu *c);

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

/* (x): by the distance to 0x08821330's target (+18 apart, +0x50, under 545) the step +3 picks
 * 0x08883A80 (set) or 0x088215C4; out of range the part +4 steps on. */
SFA_FUNC(08882E94, near_target_pick) {
    uint32_t x = frame_x_in(c);
    call_x(c, x, f_08821330, 0x08882EA8u);
    uint32_t d = ((uint32_t)(S16(x + 18) - S16(c->r[2] + 18)) + 0x50) & 0xFFFF;
    if ((int32_t)d < 545) {
        if (*B(x + 3) != 0) call_x(c, x, f_08883A80, 0x08882EE8u);
        else call_x(c, x, f_088215C4, 0x08882EF8u);
    } else *B(x + 4) = (uint8_t)(*B(x + 4) + 1);
    frame_x_out(c);
}

/* (e, p): an effect's set-up (kind 2, 7, size -0x40, 5) with the x speed 0x40000 and the rest
 * still. */
SFA_FUNC(08883664, effect_setup_slide) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    c->r[16] = c->r[5];
    c->r[17] = ARG(0);
    *W(c->r[29] + 24) = c->r[31];
    c->r[6] = 2; f_08883858(c);
    ARG(0) = c->r[17]; c->r[5] = c->r[16];
    c->r[6] = 7; f_08883B10(c);
    ARG(0) = c->r[17];
    c->r[5] = 0xFFFFFFC0u; f_08883910(c);
    ARG(0) = c->r[17];
    c->r[5] = 5; f_08883A20(c);
    uint32_t e = c->r[17];
    *W(e + 96) = 0x40000;
    *W(e + 108) = 0;
    *W(e + 100) = 0;
    *W(e + 104) = 0;
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}



void f_08882E94(Cpu *c);
void f_08883968(Cpu *c);

/* x kept in s0 in a fresh 0x20 frame (s0 +16, ra +20). */
static uint32_t frame_x_in_tails543(Cpu *c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    return c->r[16];
}

static void frame_x_out_tails543(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void call_x_tails543(Cpu *c, uint32_t x, void (*fn)(Cpu *), uint32_t back) { ARG(0) = x; c->r[31] = back; fn(c); }

/* (x): 0x08883968, then 0x08882E94. */
SFA_FUNC(08882E68, effect_then_near_pick) {
    uint32_t x = frame_x_in_tails543(c);
    call_x_tails543(c, x, f_08883968, 0x08882E7Cu);
    call_x_tails543(c, x, f_08882E94, 0x08882E84u);
    frame_x_out_tails543(c);
}



void f_088215C4(Cpu *c);
void f_08882E68(Cpu *c);
void f_08883858(Cpu *c);
void f_08883910(Cpu *c);
void f_08883A20(Cpu *c);
void f_08883A80(Cpu *c);
void f_08883B08(Cpu *c);
void f_08883B10(Cpu *c);
void f_08883B50(Cpu *c);

/* One of two routines on x (a0) in a fresh 0x20 frame with ra at +16: `b` when take_b. */
static void ra20_pick(Cpu *c, int take_b, void (*a)(Cpu *), uint32_t ra_a, void (*b)(Cpu *), uint32_t ra_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[31];
    if (take_b) { c->r[31] = ra_b; b(c); }
    else { c->r[31] = ra_a; a(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* The effect set-up's first calls: 0x08883858 (e, p, kind), 0x08883B10 (e, p, k2), in a 0x20
 * frame keeping s0 (p) and s1 (e). */
static void effect_begin(Cpu *c, uint32_t kind, uint32_t k2, uint32_t ra) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    c->r[16] = c->r[5];
    c->r[17] = ARG(0);
    *W(c->r[29] + 24) = c->r[31];
    c->r[6] = kind; c->r[31] = ra; f_08883858(c);
    ARG(0) = c->r[17]; c->r[5] = c->r[16];
    c->r[6] = k2; c->r[31] = ra + 0x10; f_08883B10(c);
}

static void effect_end(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (x): with the part +5 set 0x08882E68; else unless the 0x092E1228 +151 flag is set 0x08883A80;
 * with it the flag -1, the part 1, the speeds -0x40000 / 0 / 0x78000 / -0x6000 and 0x08883A20
 * (n). */
static void effect_launch(Cpu *c, uint32_t n, uint32_t ra_pick, uint32_t ra_ab0, uint32_t ra_a20) {
    c->r[5] = *B(ARG(0) + 5);
    c->r[6] = 0x092E0000u;
    if (c->r[5] != 0) { ra20_pick(c, 0, f_08882E68, ra_pick, f_08882E68, ra_pick); return; }
    c->r[6] = 0x092E1228u;
    c->r[7] = (uint32_t)S8(c->r[6] + 151);
    c->r[5] += 1;
    if (c->r[7] == 0) { ra20_pick(c, 0, f_08883A80, ra_ab0, f_08883A80, ra_ab0); return; }
    uint32_t x = ARG(0);
    *B(x + 5) = (uint8_t)c->r[5];
    *B(c->r[6] + 151) = 0xFF;
    *W(x + 96) = 0xFFFC0000u;
    *W(x + 104) = 0;
    *W(x + 100) = 0x78000;
    c->r[6] = 0xFFFFA000u;
    *W(x + 108) = 0xFFFFA000u;
    c->r[5] = n;
    ra20_pick(c, 0, f_08883A20, ra_a20, f_08883A20, ra_a20);
}

/* (e, p): an effect rising from 0x20 higher: size 0x30, speeds 0 / -0x8000 / 0x400, timer
 * 0x40, 0x08883A20 (2). */
SFA_FUNC(08882BB0, effect_rise) {
    effect_begin(c, 1, 3, 0x08882BD0u);
    uint32_t e = c->r[17];
    ARG(0) = e; c->r[5] = 0x30; f_08883910(c);
    int32_t y = S16(e + 22);
    *W(e + 104) = 0;
    *H(e + 22) = (uint16_t)(y + 0x20);
    *W(e + 96) = 0;
    *W(e + 100) = 0xFFFF8000u;
    *W(e + 108) = 0x400;
    *H(e + 82) = 0x40;
    ARG(0) = e; c->r[5] = 2; f_08883A20(c);
    effect_end(c);
}

/* (e, p): an effect at p (0x30 ahead unless p faces +11), 0x20 over e's floor +132, timer 0xF,
 * +96 its x, 0x08883A20 (2). */
SFA_FUNC(088830A8, effect_at_owner) {
    effect_begin(c, 1, 3, 0x088830C8u);
    uint32_t e = c->r[17], p = c->r[16];
    uint32_t dx = *B(p + 11) != 0 ? 0 : 0x30;
    int32_t py = S16(e + 132);
    *H(e + 18) = (uint16_t)(S16(p + 18) + dx);
    *H(e + 22) = (uint16_t)(py + 0x20);
    c->r[5] = 0xF;
    *H(e + 82) = 0xF;
    *W(e + 96) = (uint32_t)S16(e + 18);
    ARG(0) = e; c->r[5] = 2; f_08883A20(c);
    effect_end(c);
}

SFA_FUNC(08883270, effect_launch_3) { effect_launch(c, 3, 0x088832F0u, 0x0888329Cu, 0x088832DCu); }

SFA_FUNC(0888338C, effect_launch_6) { effect_launch(c, 6, 0x0888340Cu, 0x088833B8u, 0x088833F8u); }

/* (e, p): an effect on p's spot facing away from it: +112 the 0x08883B50 (8) entry, +84 its +38,
 * 0x08883B08, 0x088215C4. */
SFA_FUNC(0888344C, effect_facing_away) {
    effect_begin(c, 2, 7, 0x0888346Cu);
    uint32_t e = c->r[17], p = c->r[16];
    *H(e + 18) = (uint16_t)S16(p + 18);
    ARG(0) = 8;
    c->r[5] = (uint32_t)S16(p + 132);
    *H(e + 22) = (uint16_t)c->r[5];
    f_08883B50(c);
    ARG(0) = e + 0x70;
    *W(ARG(0)) = c->r[2];
    *B(e + 11) = (uint8_t)(*B(p + 11) ^ 1);
    c->r[5] = (uint32_t)S16(*W(e + 112) + 38);
    *H(e + 84) = (uint16_t)c->r[5];
    ARG(0) = e; f_08883B08(c);
    ARG(0) = e; f_088215C4(c);
    effect_end(c);
}



void f_088215C4(Cpu *c);
void f_08883858(Cpu *c);
void f_08883B08(Cpu *c);
void f_08883B10(Cpu *c);
void f_08883B50(Cpu *c);

/* The effect set-up's first calls: 0x08883858 (e, p, kind), 0x08883B10 (e, p, k2), in a 0x20
 * frame keeping s0 (p) and s1 (e). */
static void effect_begin_tails546(Cpu *c, uint32_t kind, uint32_t k2, uint32_t ra) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    c->r[16] = c->r[5];
    c->r[17] = ARG(0);
    *W(c->r[29] + 24) = c->r[31];
    c->r[6] = kind; c->r[31] = ra; f_08883858(c);
    ARG(0) = c->r[17]; c->r[5] = c->r[16];
    c->r[6] = k2; c->r[31] = ra + 0x10; f_08883B10(c);
}

static void effect_end_tails546(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (e, p): an effect (kind 0, 3) on p's spot facing away from it with +9 1: +112 the 0x08883B50
 * (2) entry, +84 its +38, 0x08883B08, 0x088215C4. */
SFA_FUNC(08882968, effect_facing_away_2) {
    effect_begin_tails546(c, 0, 3, 0x08882988u);
    uint32_t e = c->r[17], p = c->r[16];
    *B(e + 9) = 1;
    *H(e + 18) = (uint16_t)S16(p + 18);
    ARG(0) = 2;
    c->r[5] = (uint32_t)S16(p + 132);
    *H(e + 22) = (uint16_t)c->r[5];
    f_08883B50(c);
    ARG(0) = e + 0x70;
    *W(ARG(0)) = c->r[2];
    *B(e + 11) = (uint8_t)(*B(p + 11) ^ 1);
    c->r[5] = (uint32_t)S16(*W(e + 112) + 38);
    *H(e + 84) = (uint16_t)c->r[5];
    ARG(0) = e; f_08883B08(c);
    ARG(0) = e; f_088215C4(c);
    effect_end_tails546(c);
}



void f_08883968(Cpu *c);
void f_088839E8(Cpu *c);
void f_08883A80(Cpu *c);

/* x kept in s0 in a fresh 0x20 frame (s0 +16, ra +20). */
static uint32_t frame_x_in_tails548(Cpu *c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    return c->r[16];
}

static void frame_x_out_tails548(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void call_x_tails548(Cpu *c, uint32_t x, void (*fn)(Cpu *), uint32_t back) { ARG(0) = x; c->r[31] = back; fn(c); }

/* (e): an effect's sway: part 0 moves x +18 by the 0x08A25158 table at the +82 timer off its
 * +96, and at the timer's end goes on (speeds 0 / -0x8000 / 0 / 0x400, +82 0x40); part 1 runs
 * 0x08883968 and 0x088839E8; then 0x08883A80. */
SFA_FUNC(08883130, effect_sway) {
    uint32_t x = frame_x_in_tails548(c);
    uint32_t part = *B(x + 5);
    if (part != 0) {
        call_x_tails548(c, x, f_08883968, 0x088831C0u);
        call_x_tails548(c, x, f_088839E8, 0x088831C8u);
        call_x_tails548(c, x, f_08883A80, 0x088831D0u);
        frame_x_out_tails548(c);
        return;
    }
    int32_t t = S16(x + 82);
    c->r[7] = *W(x + 96);
    *H(x + 18) = (uint16_t)(c->r[7] + (uint32_t)S8(0x08A25158u + t));
    *H(x + 82) = (uint16_t)(t - 1);
    if ((int16_t)(t - 1) == 0) {
        *B(x + 5) = 1;
        *W(x + 104) = 0;
        *W(x + 96) = 0;
        *W(x + 100) = 0xFFFF8000u;
        *W(x + 108) = 0x400;
        *H(x + 82) = 0x40;
    }
    call_x_tails548(c, x, f_08883A80, 0x088831B0u);
    frame_x_out_tails548(c);
}



void f_08882E68(Cpu *c);
void f_08883A20(Cpu *c);
void f_08883A80(Cpu *c);

/* (e): an effect's launch by its part +5: 0 unless the 0x092E1228 +151 flag is set (then the
 * flag -1, the part 1 and 0x08883A20 (5)) 0x08883A80; 1 waits for +74 to reach 112, then the
 * part 2 with the speeds -0x40000 / 0 / 0x78000 / -0x6000 and 0x08883A20 (6); later 0x08882E68. */
SFA_FUNC(08882D94, effect_launch_wait) {
    c->r[29] -= 0x20;
    uint32_t e = ARG(0);
    ARG(1) = *B(e + 5);
    *W(c->r[29] + 16) = c->r[31];
    ARG(2) = 1;
    if (ARG(1) == 0) {
        ARG(2) = 0x092E1228u;
        ARG(3) = (uint32_t)S8(ARG(2) + 151);
        ARG(1) = 1;
        if (ARG(3) == 0) { f_08883A80(c); }
        else {
            *B(e + 5) = 1;
            ARG(1) = 0xFFFFFFFFu;
            *B(ARG(2) + 151) = 0xFF;
            ARG(1) = 5;
            f_08883A20(c);
        }
    } else if (ARG(1) == 1) {
        ARG(2) = S8(e + 74) < 112;
        ARG(1) = 2;
        if (ARG(2) != 0) { f_08883A80(c); }
        else {
            *B(e + 5) = 2;
            *W(e + 96) = 0xFFFC0000u;
            *W(e + 104) = 0;
            *W(e + 100) = 0x78000;
            ARG(2) = 0xFFFFA000u;
            *W(e + 108) = 0xFFFFA000u;
            ARG(1) = 6;
            f_08883A20(c);
        }
    } else { f_08882E68(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}



void f_08882E68(Cpu *c);
void f_08883968(Cpu *c);
void f_088839E8(Cpu *c);
void f_08883A20(Cpu *c);
void f_08883A80(Cpu *c);

/* x kept in s0 in a fresh 0x20 frame (s0 +16, ra +20). */
static uint32_t frame_x_in_tails551(Cpu *c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    return c->r[16];
}

static void frame_x_out_tails551(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void call_x_tails551(Cpu *c, uint32_t x, void (*fn)(Cpu *), uint32_t back) { ARG(0) = x; c->r[31] = back; fn(c); }

/* (e): an effect's sway on the 0x08A25124 table: part 0 runs 0x08883968 and 0x088839E8 and, when
 * the 0x092E1228 +151 flag is set, clears it (-1), moves the part on with +82 0xF and +96 its x;
 * later parts move x by the table at the +82 timer and step +4 on at its end; then 0x08883A80. */
SFA_FUNC(08882C38, effect_sway_b) {
    uint32_t x = frame_x_in_tails551(c);
    if (*B(x + 5) == 0) {
        call_x_tails551(c, x, f_08883968, 0x08882C58u);
        call_x_tails551(c, x, f_088839E8, 0x08882C60u);
        ARG(0) = 0x092E1228u;
        c->r[5] = (uint32_t)S8(ARG(0) + 151);
        int set = c->r[5] != 0;
        c->r[5] = 0xFFFFFFFFu;
        if (set) {
            *B(ARG(0) + 151) = 0xFF;
            *B(x + 5) = (uint8_t)(*B(x + 5) + 1);
            c->r[5] = 0xF;
            ARG(0) = (uint32_t)S16(x + 18);
            *H(x + 82) = 0xF;
            *W(x + 96) = ARG(0);
        }
        call_x_tails551(c, x, f_08883A80, 0x08882C9Cu);
    } else {
        int32_t t = S16(x + 82);
        c->r[6] = *W(x + 96);
        c->r[5] = c->r[6] + (uint32_t)S8(0x08A25124u + t);
        *H(x + 18) = (uint16_t)c->r[5];
        *H(x + 82) = (uint16_t)(t - 1);
        if ((int16_t)(t - 1) == 0) *B(x + 4) = (uint8_t)(*B(x + 4) + 1);
        else call_x_tails551(c, x, f_08883A80, 0x08882CF4u);
    }
    frame_x_out_tails551(c);
}

/* (e): an effect's launch: part 0 unless the 0x092E1228 +151 flag is set (then the flag -1, the
 * part 1, the facing +11 flipped and 0x08883A20 (5)) 0x08883A80; part 1 waits for +74 to reach 112,
 * then the part 2 with the x speed 0x40000 (others 0) and 0x08883A20 (6); later 0x08882E68. */
SFA_FUNC(08882F98, effect_launch_turn) {
    c->r[29] -= 0x20;
    uint32_t e = ARG(0);
    ARG(1) = *B(e + 5);
    *W(c->r[29] + 16) = c->r[31];
    ARG(2) = 1;
    if (ARG(1) == 0) {
        ARG(2) = 0x092E1228u;
        ARG(3) = (uint32_t)S8(ARG(2) + 151);
        int set = ARG(3) != 0;
        ARG(3) = e;
        if (!set) { f_08883A80(c); }
        else {
            *B(e + 5) = (uint8_t)(ARG(1) + 1);
            *B(ARG(2) + 151) = 0xFF;
            *B(e + 11) = (uint8_t)(*B(e + 11) ^ 1);
            ARG(0) = e; ARG(1) = 5;
            f_08883A20(c);
        }
    } else if (ARG(1) == 1) {
        ARG(2) = S8(e + 74) < 112;
        ARG(1) = 2;
        if (ARG(2) != 0) { f_08883A80(c); }
        else {
            *B(e + 5) = 2;
            *W(e + 96) = 0x40000;
            *W(e + 108) = 0;
            *W(e + 100) = 0;
            *W(e + 104) = 0;
            ARG(1) = 6;
            f_08883A20(c);
        }
    } else { f_08882E68(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}



void f_088215C4(Cpu *c);
void f_08882E68(Cpu *c);
void f_08883968(Cpu *c);
void f_08883A20(Cpu *c);
void f_08883A80(Cpu *c);

/* x kept in s0 in a fresh 0x20 frame (s0 +16, ra +20). */
static uint32_t frame_x_in_tails557(Cpu *c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    return c->r[16];
}

static void frame_x_out_tails557(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void call_x_tails557(Cpu *c, uint32_t x, void (*fn)(Cpu *), uint32_t back) { ARG(0) = x; c->r[31] = back; fn(c); }

/* (x): a slide-in by +5: 0 runs 0x08883968, then while the distance of +18 from 640 (by the side
 * +11) is under 161 steps on to 0x08883A20 (4), else 0x08883A80, and 0x088215C4; 1 waits for the
 * round byte 0x092E1228 +151 (then step 2, the byte -1, +11 flipped, 0x08883A20 (6)); 2 waits for
 * +74 to reach 112 (step 3, 0x08883A20 (5)), else 0x08883A80; later steps 0x08882E68. */
SFA_FUNC(088836D4, slide_in_steps) {
    uint32_t x = frame_x_in_tails557(c);
    uint32_t s = *B(x + 5);
    c->r[5] = 1;
    if (s == 0) {
        call_x_tails557(c, x, f_08883968, 0x088836F8u);
        c->r[5] = *B(x + 11);
        int32_t p = S16(x + 18);
        int16_t d;
        if (c->r[5] != 0) { c->r[5] = 0x280; d = (int16_t)(0x280 - p); }
        else d = (int16_t)(p - 0x280);
        if (d < 161) {
            c->r[5] = (uint32_t)*B(x + 5) + 1;
            *B(x + 5) = (uint8_t)c->r[5];
            c->r[5] = 4;
            call_x_tails557(c, x, f_08883A20, 0x08883748u);
        } else call_x_tails557(c, x, f_08883A80, 0x08883758u);
        call_x_tails557(c, x, f_088215C4, 0x08883760u);
    } else {
        c->r[5] = 2;
        if (s == 1) {
            const uint32_t round = 0x092E1228u;
            c->r[5] = round;
            c->r[6] = (uint32_t)S8(round + 151);
            if (c->r[6] == 0) call_x_tails557(c, x, f_08883A80, 0x0888378Cu);
            else {
                *B(x + 5) = 2;
                *B(round + 151) = 0xFF;
                *B(x + 11) = (uint8_t)(*B(x + 11) ^ 1);
                c->r[5] = 6;
                call_x_tails557(c, x, f_08883A20, 0x088837B8u);
            }
        } else if (s == 2) {
            c->r[5] = S8(x + 74) < 112;
            if (c->r[5] != 0) call_x_tails557(c, x, f_08883A80, 0x088837E0u);
            else {
                *B(x + 5) = 3;
                c->r[5] = 5;
                call_x_tails557(c, x, f_08883A20, 0x088837F8u);
            }
        } else call_x_tails557(c, x, f_08882E68, 0x08883808u);
    }
    frame_x_out_tails557(c);
}



void f_088215C4(Cpu *c);
void f_08882E94(Cpu *c);
void f_08883B08(Cpu *c);

/* x kept in s0 in a fresh 0x20 frame (s0 +16, ra +20). */
static uint32_t frame_x_in_tails558(Cpu *c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    return c->r[16];
}

static void frame_x_out_tails558(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void call_x_tails558(Cpu *c, uint32_t x, void (*fn)(Cpu *), uint32_t back) { ARG(0) = x; c->r[31] = back; fn(c); }

/* (x, parent): an effect that follows its parent. Step 0 (+5) waits: with the parent's +77 clear
 * it sits on the parent (+18, the floor +132 as +22, the facing +11 turned round) offset by the
 * parent's +296 frame entry in the +112 table (dx toward the facing, dy, a facing flip, +84),
 * then 0x08883B08; once +77 is set it steps on and flies off (+96 0xC0000 against the facing,
 * +100 0x38000, +108 -0x5800 gravity). Then 0x088215C4. Later steps fly (x / y by the speeds,
 * the speeds by +104 / +108) and run 0x08882E94. */
static void follow_parent_run(Cpu *c, uint32_t base) {
    uint32_t p = c->r[5];
    c->r[6] = p;
    uint32_t x = frame_x_in_tails558(c);
    c->r[5] = *B(x + 5);
    ARG(0) = p;
    if (c->r[5] == 0) {
        c->r[6] = (uint32_t)S8(p + 77);
        c->r[5] = 1;
        if (c->r[6] != 0) {
            *B(x + 5) = 1;
            c->r[5] = *B(p + 11) != 0 ? 0xFFF40000u : 0xC0000u;
            *W(x + 96) = c->r[5];
            *W(x + 104) = 0;
            c->r[4] = 0x38000;
            c->r[5] = 0xFFFFA800u;
            *W(x + 100) = c->r[4];
            *W(x + 108) = c->r[5];
        } else {
            *H(x + 18) = (uint16_t)S16(p + 18);
            *H(x + 22) = (uint16_t)S16(p + 132);
            *B(x + 11) = (uint8_t)(*B(p + 11) ^ 1);
            c->r[7] = *B(*W(p + 296) + 8);
            c->r[5] = x + 0x70;
            if (c->r[7] != 0) {
                uint32_t e = *W(x + 112) + (c->r[7] << 3);
                int32_t dx = S16(e);
                if (*B(p + 11) != 0) dx = -dx;
                c->r[8] = (uint32_t)S16(x + 18);
                c->r[9] = (uint32_t)S16(x + 22);
                *H(x + 18) = (uint16_t)(c->r[8] + (uint32_t)dx);
                *H(x + 22) = (uint16_t)(c->r[9] + (uint32_t)S16(e + 2));
                *B(x + 11) = (uint8_t)(*B(p + 11) ^ (uint32_t)S16(e + 4));
                c->r[5] = (uint32_t)S16(e + 6);
                c->r[6] = e + 6;
                c->r[7] = e + 2;
                *H(x + 84) = (uint16_t)c->r[5];
                call_x_tails558(c, x, f_08883B08, base + 0xC0);
            }
        }
        call_x_tails558(c, x, f_088215C4, base + 0x100);
    } else {
        uint32_t vx = *W(x + 96), vy = *W(x + 100);
        c->r[7] = *W(x + 20);
        *W(x + 16) += vx;
        *W(x + 96) = vx + *W(x + 104);
        c->r[5] = vy;
        c->r[6] = c->r[7] + vy;
        *W(x + 20) = c->r[6];
        *W(x + 100) = vy + *W(x + 108);
        call_x_tails558(c, x, f_08882E94, base + 0x148);
    }
    frame_x_out_tails558(c);
}

SFA_FUNC(088829FC, follow_parent_a) { follow_parent_run(c, 0x088829FCu); }

SFA_FUNC(088834D8, follow_parent_b) { follow_parent_run(c, 0x088834D8u); }



void f_0880A6CC(Cpu *c);
void f_088212F4(Cpu *c);
void f_08844C74(Cpu *c);

/* The number writer's digit loop, register for register (the original unrolls it with other
 * registers each time): from the top digit of r[v] (s0 the shift, 4 at the start, r[s] already
 * r[v] >> 4) down to the second-last, each digit's character into r[d] on: s3's digit table
 * once a non-zero digit has come (s1 cleared), s2's blank before. r[t] the digit / character,
 * r[f] the digit again, r[n] the next place. */
static void hex_digits(Cpu *c, int v, int d, int s, int t, int f, int n) {
    do {
        c->r[t] = c->r[s] & 0xF;
        c->r[f] = c->r[t];
        c->r[n] = c->r[d] + 1;
        if (c->r[f] != 0) c->r[17] = 0;
        c->r[t] = (uint32_t)S8(c->r[t] + (c->r[17] == 0 ? c->r[18] : c->r[19]));
        *B(c->r[d]) = (uint8_t)c->r[t];
        c->r[d] = c->r[n];
        c->r[16] = (c->r[16] - 4) & 0xFFFF;
        c->r[s] = c->r[v] >> (c->r[16] & 31);
    } while (c->r[16] != 0);
}

/* x +78 times 18: the fighter's 18-byte row in each text buffer. */
static uint32_t row18(Cpu *c, uint32_t x, int tmp) {
    uint32_t n = (uint32_t)S8(x + 78);
    c->r[tmp] = n << 4;
    c->r[tmp] = n + c->r[tmp];
    return n + c->r[tmp];
}

/* One of the record's byte counts (+off, plus 1) as digits (0x088212F4) into the buffer at
 * sp + slot (the fighter's row), drawn at x fp + dx. */
static void count_block(Cpu *c, uint32_t x, uint32_t off, uint32_t slot, uint32_t dx,
                        uint32_t back1, uint32_t back2) {
    uint32_t sp = c->r[29];
    ARG(0) = *W(sp + 40);
    c->r[17] = 1;
    ARG(0) = *B(ARG(0) + off);
    c->r[16] = 4;
    ARG(0) += 1;
    c->r[31] = back1; f_088212F4(c);
    ARG(0) = (uint32_t)S8(x + 78);
    c->r[5] = c->r[2];
    ARG(0) = row18(c, x, 7);
    c->r[6] = *W(sp + slot);
    ARG(0) += c->r[6];
    c->r[23] = (c->r[5] & 0xF) + c->r[18];
    c->r[6] = c->r[5] >> (c->r[16] & 31);
    hex_digits(c, 5, 4, 6, 7, 8, 6);
    c->r[5] = (uint32_t)S8(c->r[23]);
    c->r[6] = *W(sp + slot);
    *B(ARG(0)) = (uint8_t)c->r[5];
    ARG(0) = row18(c, x, 7) + c->r[6];
    c->r[5] = c->r[30] + dx;
    c->r[6] = (uint32_t)(int32_t)(int16_t)c->r[5];
    c->r[5] = 1; c->r[7] = c->r[20]; c->r[8] = 9;
    c->r[31] = back2; f_0880A6CC(c);
    *B(c->r[2] + 3) = (uint8_t)c->r[21];
}

/* (x): a fighter's record panel (x +78 the side, +88 its data; the record 0x09524AF0 + 0x354
 * side): its title (0x089FEA60, colour 5, 3 for the first side) at the panel's place
 * (0x092E88B2 / 0x092E88B6, x +22), the fighter's number (+5 of +88 and the side into the
 * 0x08A13010 table) as digits, then with a record (+0) its labels (0x089FEA68 / 0x089FEA88)
 * and counts: +4, the time +24 (0x08844C74), +5, +6 and +7, each one more, as digits into the
 * fighter's rows of 0x08A12F40.. (0x088212F4, leading zeroes blank); else the "no record"
 * text 0x089FEA8C. Each text gets kind 6 (+3). A 0x70 frame keeping s0..s7, fp and ra. */
SFA_FUNC(08844E60, record_panel_draw) {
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
    *W(sp + 60) = c->r[16];
    *W(sp + 68) = c->r[18];
    c->r[7] = c->lo;
    *W(sp + 72) = c->r[19];
    *W(sp + 76) = c->r[20];
    c->r[16] = *W(x + 88);
    c->r[6] = c->r[7] + 0x09524AF0u;
    *W(sp + 80) = c->r[21];
    *W(sp + 84) = c->r[22];
    c->r[21] = 5;
    *W(sp + 40) = c->r[6];
    c->r[20] = 0x08A12F40u;    /* the number buffers */
    c->r[19] = 0x08A12FC8u;    /* blank */
    c->r[18] = 0x08A12FBEu;    /* digits */
    c->r[22] = x;
    *W(sp + 64) = c->r[17];
    *W(sp + 88) = c->r[23];
    *W(sp + 92) = c->r[30];
    *W(sp + 96) = c->r[31];
    if (c->r[5] == 0) c->r[21] = 3;
    /* the title */
    c->r[5] = 0x092E88A0u;
    ARG(0) = (uint32_t)S16(x + 22);
    c->r[6] = (uint32_t)S16(0x092E88B2u);
    c->r[5] = (uint32_t)S16(0x092E88B6u);
    c->r[30] = (c->r[6] + 0x72) & 0xFFFF;
    ARG(0) = c->r[5] - ARG(0);
    c->r[23] = (ARG(0) + 0xF0) & 0xFFFF;
    ARG(0) = c->r[30] + 0x3D;
    c->r[5] = c->r[23] - 8;
    c->r[6] = ARG(0) << 16;
    *W(sp + 56) = c->r[23];
    ARG(0) = c->r[5] << 16;
    c->r[23] = (uint32_t)((int32_t)ARG(0) >> 16);
    c->r[21] &= 0xFF;
    c->r[6] = (uint32_t)((int32_t)c->r[6] >> 16);
    c->r[5] = 1; c->r[7] = c->r[23]; c->r[8] = c->r[21];
    ARG(0) = 0x089FEA60u;
    f_0880A6CC(c);
    *B(c->r[2] + 3) = 6;
    /* the fighter's number */
    ARG(0) = (uint32_t)S8(c->r[16] + 5) + (uint32_t)S8(x + 78) + 0x08A13010u;
    c->r[5] = 0x08A13010u;
    c->r[17] = 1;
    c->r[16] = 4;
    ARG(0) = (uint32_t)S8(ARG(0));
    f_088212F4(c);
    ARG(0) = c->r[2];
    c->r[6] = row18(c, x, 6) + c->r[20];
    c->r[5] = (ARG(0) & 0xF) + c->r[18];
    c->r[9] = c->r[23];
    c->r[23] = *W(sp + 56);
    c->r[7] = ARG(0) >> (c->r[16] & 31);
    hex_digits(c, 4, 6, 7, 8, 10, 7);
    ARG(0) = (uint32_t)S8(c->r[5]);
    *W(sp + 36) = c->r[9];
    *B(c->r[6]) = (uint8_t)ARG(0);
    c->r[5] = c->r[30] + 0x57;
    ARG(0) = row18(c, x, 6) + c->r[20];
    c->r[6] = (uint32_t)(int32_t)(int16_t)c->r[5];
    c->r[5] = 1; c->r[7] = c->r[9]; c->r[8] = 9;
    f_0880A6CC(c);
    ARG(0) = 6;
    c->r[5] = *W(sp + 40);
    *B(c->r[2] + 3) = 6;
    c->r[5] = (uint32_t)S8(c->r[5]);
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        /* no record */
        c->r[6] = (uint32_t)(int32_t)(int16_t)(c->r[30] + 0xB8);
        c->r[7] = *W(sp + 36);
        c->r[5] = 2; c->r[8] = c->r[21];
        ARG(0) = 0x089FEA8Cu;
        f_0880A6CC(c);
        *B(c->r[2] + 3) = (uint8_t)c->r[16];
        goto out;
    }
    /* the record's labels */
    c->r[6] = (uint32_t)(int32_t)(int16_t)(c->r[30] + 0x3F);
    *W(sp + 56) = c->r[19];
    c->r[19] = c->r[20];
    c->r[7] = *W(sp + 36);
    c->r[5] = 1; c->r[8] = c->r[21];
    ARG(0) = 0x089FEA68u;
    f_0880A6CC(c);
    ARG(0) = c->r[30] + 0x74;
    c->r[5] = c->r[23] - 7;
    c->r[6] = ARG(0) << 16;
    c->r[20] = (uint32_t)(int32_t)(int16_t)c->r[5];
    c->r[16] = 6;
    *B(c->r[2] + 3) = 6;
    c->r[6] = (uint32_t)((int32_t)c->r[6] >> 16);
    c->r[5] = 2; c->r[7] = c->r[20]; c->r[8] = c->r[21];
    ARG(0) = 0x089FEA88u;
    f_0880A6CC(c);
    *B(c->r[2] + 3) = (uint8_t)c->r[16];
    /* +4 */
    ARG(0) = *W(sp + 40);
    c->r[17] = 1;
    ARG(0) = *B(ARG(0) + 4);
    c->r[16] = 4;
    ARG(0) += 1;
    f_088212F4(c);
    ARG(0) = (uint32_t)S8(x + 78);
    c->r[7] = c->r[19] + 6;
    c->r[5] = ARG(0) << 4;
    c->r[8] = c->r[19] + 9;
    *W(sp + 32) = c->r[7];
    c->r[5] = ARG(0) + c->r[5];
    c->r[9] = c->r[19] + 0xC;
    *W(sp + 44) = c->r[8];
    c->r[6] = c->r[2];
    ARG(0) = ARG(0) + c->r[5];
    c->r[7] = c->r[19] + 0xF;
    *W(sp + 48) = c->r[9];
    c->r[5] = c->r[19] + 3;
    c->r[23] = c->r[6] & 0xF;
    *W(sp + 52) = c->r[7];
    ARG(0) += c->r[5];
    c->r[23] += c->r[18];
    c->r[19] = *W(sp + 56);
    c->r[7] = c->r[6] >> (c->r[16] & 31);
    hex_digits(c, 6, 4, 7, 8, 9, 7);
    c->r[6] = (uint32_t)S8(c->r[23]);
    *B(ARG(0)) = (uint8_t)c->r[6];
    c->r[6] = c->r[30] + 0x96;
    ARG(0) = row18(c, x, 7) + c->r[5];
    c->r[6] = (uint32_t)(int32_t)(int16_t)c->r[6];
    c->r[5] = 2; c->r[7] = c->r[20]; c->r[8] = 9;
    f_0880A6CC(c);
    c->r[21] = 6;
    *B(c->r[2] + 3) = 6;
    /* the time, +24 */
    ARG(0) = *W(sp + 40);
    c->r[17] = 1;
    ARG(0) = *W(ARG(0) + 24);
    c->r[16] = 4;
    f_08844C74(c);
    ARG(0) = c->r[2];
    f_088212F4(c);
    ARG(0) = (uint32_t)S8(x + 78);
    c->r[20] = c->r[2];
    c->r[5] = ARG(0) << 4;
    c->r[7] = *W(sp + 32);
    c->r[5] = ARG(0) + c->r[5];
    ARG(0) = ARG(0) + c->r[5];
    c->r[23] = (c->r[20] & 0xF) + c->r[18];
    ARG(0) += c->r[7];
    c->r[5] = c->r[20] >> (c->r[16] & 31);
    hex_digits(c, 20, 4, 5, 6, 8, 5);
    c->r[5] = (uint32_t)S8(c->r[23]);
    *B(ARG(0)) = (uint8_t)c->r[5];
    c->r[5] = c->r[30] + 0x130;
    ARG(0) = row18(c, x, 6);
    c->r[20] = *W(sp + 36);
    ARG(0) += c->r[7];
    c->r[6] = (uint32_t)(int32_t)(int16_t)c->r[5];
    c->r[5] = 1; c->r[7] = c->r[20]; c->r[8] = 9;
    f_0880A6CC(c);
    *B(c->r[2] + 3) = (uint8_t)c->r[21];
    /* +5 and +6 */
    count_block(c, x, 5, 44, 0xC8, 0x08845280u, 0x08845334u);
    count_block(c, x, 6, 48, 0xE8, 0x08845350u, 0x08845404u);
    /* +7 */
    ARG(0) = *W(sp + 40);
    c->r[17] = 1;
    ARG(0) = *B(ARG(0) + 7);
    c->r[16] = 4;
    ARG(0) += 1;
    f_088212F4(c);
    ARG(0) = (uint32_t)S8(x + 78);
    c->r[5] = c->r[2];
    ARG(0) = row18(c, x, 6);
    c->r[8] = *W(sp + 52);
    ARG(0) += c->r[8];
    c->r[23] = (c->r[5] & 0xF) + c->r[18];
    c->r[6] = c->r[5] >> (c->r[16] & 31);
    hex_digits(c, 5, 4, 6, 6, 9, 7);
    c->r[5] = (uint32_t)S8(c->r[23]);
    *B(ARG(0)) = (uint8_t)c->r[5];
    c->r[5] = c->r[30] + 0x108;
    ARG(0) = row18(c, x, 6) + c->r[8];
    c->r[6] = (uint32_t)(int32_t)(int16_t)c->r[5];
    c->r[5] = 1; c->r[7] = c->r[20]; c->r[8] = 9;
    f_0880A6CC(c);
    *B(c->r[2] + 3) = (uint8_t)c->r[21];
out:
    c->r[16] = *W(sp + 60);
    c->r[17] = *W(sp + 64);
    c->r[18] = *W(sp + 68);
    c->r[19] = *W(sp + 72);
    c->r[20] = *W(sp + 76);
    c->r[21] = *W(sp + 80);
    c->r[22] = *W(sp + 84);
    c->r[23] = *W(sp + 88);
    c->r[30] = *W(sp + 92);
    c->r[31] = *W(sp + 96);
    c->r[29] += 0x70;
}


#define GS 0x08E75910u   /* the game's state */

void f_0880A6CC(Cpu *c);
void f_08822EAC(Cpu *c);
void f_088231C8(Cpu *c);
void f_088233BC(Cpu *c);

/* The box's three colour bytes, each four times: +36..+39, +42..+45, +48..+51 (written from
 * the top down as the original does). */
static void box_colours(uint32_t x, uint32_t r, uint32_t g, uint32_t b) {
    *B(x + 39) = (uint8_t)r; *B(x + 38) = (uint8_t)r; *B(x + 37) = (uint8_t)r; *B(x + 36) = (uint8_t)r;
    *B(x + 45) = (uint8_t)g; *B(x + 44) = (uint8_t)g; *B(x + 43) = (uint8_t)g; *B(x + 42) = (uint8_t)g;
    *B(x + 51) = (uint8_t)b; *B(x + 50) = (uint8_t)b; *B(x + 49) = (uint8_t)b; *B(x + 48) = (uint8_t)b;
}

/* the box's place and size: +6 x, +10 y, +14 width, +26 height */
static void box_rect(uint32_t x, uint32_t px, uint32_t py, uint32_t w, uint32_t h) {
    *H(x + 6) = (uint16_t)px; *H(x + 10) = (uint16_t)py; *H(x + 14) = (uint16_t)w; *H(x + 26) = (uint16_t)h;
}

/* The selected box's flash (kinds 5..9 by the cursor 0x08E7591E + base): the box in the
 * flash level 0x08E75920 / green 0x40 / blue 0x80, the level moving by 0x08E75924 and
 * turning back at 0xFE and 0x80; any other box dark. */
static void box_flash(Cpu *c, uint32_t x, uint32_t kind, uint32_t base, int at8) {
    c->r[7] = (uint32_t)S16(GS + 14) + base;
    if (c->r[7] != kind) {
        *B(x + 136) = (uint8_t)c->r[6];
        box_colours(x, 0, 0, c->r[6]);
        return;
    }
    c->r[5] = (uint32_t)S16(GS + 16);
    c->r[7] = 0x40;
    *B(x + 136) = (uint8_t)c->r[5];
    c->r[5] = (uint32_t)S16(GS + 16);
    box_colours(x, c->r[5], 0x40, c->r[6]);
    if (!at8) {
        c->r[5] = (uint32_t)S16(GS + 16);
        c->r[16] = (uint32_t)S16(GS + 20);
        c->r[6] = 0xFE;
        c->r[5] += c->r[16];
        *H(GS + 16) = (uint16_t)c->r[5];
        c->r[5] = (uint32_t)S16(GS + 16);
        int edge = c->r[5] == c->r[6];
        c->r[6] = 0x80;
        if (edge || c->r[5] == c->r[6]) {
            c->r[5] = 0 - c->r[16];
            *H(GS + 20) = (uint16_t)c->r[5];
        }
    } else {
        c->r[6] = (uint32_t)S16(GS + 16);
        c->r[5] = (uint32_t)S16(GS + 20);
        c->r[7] = 0xFE;
        c->r[6] += c->r[5];
        *H(GS + 16) = (uint16_t)c->r[6];
        c->r[16] = (uint32_t)S16(GS + 16);
        int edge = c->r[16] == c->r[7];
        c->r[6] = 0x80;
        if (edge || c->r[16] == c->r[6]) {
            c->r[5] = 0 - c->r[5];
            *H(GS + 20) = (uint16_t)c->r[5];
        }
    }
}

/* The option screen's record box text (kind 1): the play count of 0x092E3EA0 or 0x092E4338
 * (by the game's +53 bit 1; its +352) right-aligned in 0x08A12E54 +7..+12 (a 0, and spaces
 * on the left), the play time 0x08E7599D..9F (hours, minutes, seconds; minutes in fifths of
 * three) as digit pairs at +19.., and the +357 count at +39 / +40. Its rect and colour 0. */
static void record_text(Cpu *c, uint32_t x) {
    c->r[5] = (uint32_t)S8(ARG(0) + 53) & 1;
    c->r[10] = 0x08A12E54u;
    c->r[8] = 0xA;
    c->r[5] = c->r[5] == 0 ? 0x092E4338u : 0x092E3EA0u;
    c->r[6] = *W(c->r[5] + 352);
    c->r[7] = 12;
    if (c->r[6] != 0) {
        c->r[11] = 0xA;
        do {
            DIVU(c, c->r[6], c->r[11]);
            c->r[2] = c->r[7] + c->r[10];
            c->r[3] = c->hi;
            DIVU(c, c->r[6], c->r[11]);
            c->r[6] = c->r[3] + 0x30;
            *B(c->r[2]) = (uint8_t)c->r[6];
            c->r[6] = c->lo;
            c->r[7] -= 1;
        } while (c->r[6] != 0);
    }
    c->r[6] = 12;
    {
        int none = c->r[7] == c->r[6];
        c->r[6] = (int32_t)c->r[7] < 6;
        if (none) {
            c->r[6] = 0x30;
            c->r[11] = c->r[7] + c->r[10];
            *B(c->r[11]) = '0';
            c->r[7] -= 1;
            c->r[6] = (int32_t)c->r[7] < 6;
        }
    }
    {
        int full = c->r[6] != 0;
        c->r[6] = 0x20;
        if (!full) {
            c->r[11] = c->r[7] + c->r[10];
            do {
                c->r[7] -= 1;
                *B(c->r[11]) = ' ';
                c->r[11] = (int32_t)c->r[7] < 6;
                int more = c->r[11] == 0;
                c->r[11] = c->r[7] + c->r[10];
                if (!more) break;
            } while (1);
        }
    }
    /* the play time */
    c->r[6] = (uint32_t)S8(ARG(0) + 141);
    DIV(c, c->r[6], c->r[8]);
    c->r[6] = (uint32_t)S8(ARG(0) + 143);
    c->r[11] = c->r[6] << 2;
    c->r[6] += c->r[11];
    c->r[7] = 3;
    c->r[11] = c->lo + 0x30;
    *B(c->r[10] + 19) = (uint8_t)c->r[11];
    c->r[11] = (uint32_t)S8(ARG(0) + 141);
    DIV(c, c->r[11], c->r[8]);
    c->r[11] = c->hi + 0x30;
    DIV(c, c->r[6], c->r[7]);
    *B(c->r[10] + 20) = (uint8_t)c->r[11];
    c->r[6] = (uint32_t)S8(ARG(0) + 142);
    c->r[7] = c->lo;
    DIV(c, c->r[6], c->r[8]);
    c->r[6] = c->lo + 0x30;
    *B(c->r[10] + 22) = (uint8_t)c->r[6];
    DIV(c, c->r[7], c->r[8]);
    ARG(0) = (uint32_t)S8(ARG(0) + 142);
    c->r[6] = c->lo;
    DIV(c, ARG(0), c->r[8]);
    ARG(0) = c->r[6] + 0x30;
    *B(c->r[10] + 25) = (uint8_t)ARG(0);
    ARG(0) = c->hi;
    DIV(c, c->r[7], c->r[8]);
    ARG(0) += 0x30;
    *B(c->r[10] + 23) = (uint8_t)ARG(0);
    ARG(0) = c->hi + 0x30;
    *B(c->r[10] + 26) = (uint8_t)ARG(0);
    /* the +357 count, a space for one digit */
    ARG(0) = (uint32_t)S8(c->r[5] + 357);
    c->r[6] = (int32_t)ARG(0) < 10;
    if (c->r[6] != 0) {
        ARG(0) = 0x20;
        *B(c->r[10] + 39) = ' ';
    } else {
        DIV(c, ARG(0), c->r[8]);
        ARG(0) = c->lo + 0x30;
        *B(c->r[10] + 39) = (uint8_t)ARG(0);
    }
    ARG(0) = (uint32_t)S8(c->r[5] + 357);
    DIV(c, ARG(0), c->r[8]);
    ARG(0) = 0x38; c->r[5] = 0x180; c->r[6] = 0x24; c->r[8] = 0;
    c->r[7] = c->hi + 0x30;
    *B(c->r[10] + 40) = (uint8_t)c->r[7];
    box_rect(x, 0, 0x38, 0x180, 0x24);
}

/* (x): an option screen box (+129 its kind, +128 its state). The first time it is set up
 * (unless the cursor 0x08E7591E is 0xFF for kinds 5..7): shown, its rect by kind from the
 * 0x089FEA08 table's cases (the title, the record text, the three rows, the six choices,
 * the language and the message boxes) and its colour from the 0x08A12E36 table (3 bytes,
 * index t0 for kinds past 11). Afterwards by kind (the 0x089FEA38 table): 2..4 the rows
 * cycle their colour and slide in (+98 the delay), with their text (0x0880A6CC); 5..7 and
 * 8..9 the choice under the cursor flashes; 11 the message box opens (0x08822EAC), waits for
 * the game's step 0xB to close it (0x088231C8), then shrinks away (0x088233BC). A 0x30
 * frame keeping s0 / s1. */
SFA_FUNC(088441AC, option_box_step) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 32) = c->r[16];
    uint32_t x = ARG(0);
    c->r[16] = x;
    c->r[9] = *B(x + 128);
    ARG(0) = GS;
    *W(c->r[29] + 36) = c->r[17];
    *W(c->r[29] + 40) = c->r[31];
    uint32_t kind = *B(x + 129);
    c->r[5] = kind;
    if (c->r[9] == 0) {
        /* the set-up */
        c->r[6] = 5;
        if (kind == 5 || (c->r[6] = 6, kind == 6) || (c->r[6] = 7, kind == 7)) {
            c->r[6] = (uint32_t)S16(GS + 14);
            c->r[7] = 0xFF;
            if (c->r[6] == c->r[7]) goto out;
        }
        c->r[6] = c->r[9] + 1;
        c->r[7] = 1;
        *B(x + 128) = (uint8_t)c->r[6];
        *B(x + 93) = 1;
        c->r[6] = 7;
        *B(x + 2) = 0;
        *B(x + 55) = 7;
        c->r[6] = 0x80;
        *B(x + 56) = 0;
        *B(x + 136) = 0x80;
        *B(x + 3) = 0;
        *H(x + 12) = 0;
        *H(x + 24) = 0;
        c->r[6] = kind < 12;
        c->r[9] = 0x08A12E36u;
        if (c->r[6] != 0) {
            c->r[5] = kind << 2;
            c->r[1] = *W(0x089FEA08u + c->r[5]);    /* the original's jump table */
            switch (kind) {
            case 0:  ARG(0) = 0x22; c->r[5] = 0x180; box_rect(x, 0, 0xEA, 0x180, 0x22); c->r[8] = 0; break;
            case 1:  record_text(c, x); break;
            case 2:  ARG(0) = 0x78; c->r[5] = 4; box_rect(x, 0xFFFFFF58u, 0xB4, 0x78, 4); c->r[8] = 1; break;
            case 3:  ARG(0) = 0x78; c->r[5] = 4; box_rect(x, 0xFFFFFF58u, 0xA0, 0x78, 4); c->r[8] = 1; break;
            case 4:  ARG(0) = 0x78; c->r[5] = 4; box_rect(x, 0xFFFFFF58u, 0x8C, 0x78, 4); c->r[8] = 1; break;
            case 5: case 6: case 7: {
                static const uint16_t px[3] = { 0x40, 0xA0, 0x100 };
                *B(x + 93) = 0;
                ARG(0) = 0x40;
                c->r[5] = 0x10;
                box_rect(x, px[kind - 5], 0x30, 0x40, 0x10);
                *B(x + 56) = 0;
                c->r[8] = 2;
                break;
            }
            case 8: case 9:
                ARG(0) = 9; c->r[5] = 0x10;
                box_rect(x, kind == 8 ? 0x60 : 0xE0, 0x30, 0x40, 0x10);
                *B(x + 56) = 9;
                c->r[8] = 2;
                break;
            case 10:
                ARG(0) = *B(x + 130);
                if (ARG(0) != 0) { c->r[5] = 0x45; *H(x + 6) = 0x123; *H(x + 14) = 0x45; }
                else { c->r[5] = 0x65; *H(x + 6) = 0x103; *H(x + 14) = 0x65; }
                ARG(0) = 0x58; c->r[5] = 0x20;
                *H(x + 10) = 0x58;
                *H(x + 26) = 0x20;
                *B(x + 56) = 0;
                c->r[8] = 9;
                break;
            default: /* 11 */
                ARG(0) = 0x20;
                *B(x + 93) = 0;
                c->r[5] = 0x36;
                *H(x + 6) = 0x20;
                *H(x + 10) = 0x36;
                *H(x + 12) = 0;
                *H(x + 24) = 0;
                *B(x + 56) = 0;
                c->r[8] = 9;
                break;
            }
        }
        /* its colour: three bytes at 0x08A12E36 + 3 t0 */
        ARG(0) = c->r[8] + c->r[8] + c->r[8] + c->r[9];
        c->r[5] = *B(ARG(0));
        uint32_t r = c->r[5];
        c->r[5] = *B(ARG(0) + 1);
        uint32_t g = c->r[5];
        ARG(0) = *B(ARG(0) + 2);
        box_colours(x, r, g, ARG(0));
        goto out;
    }
    /* afterwards, by kind */
    c->r[6] = kind - 2;
    c->r[7] = c->r[6] < 10;
    if (c->r[7] == 0) goto out;
    c->r[1] = *W(0x089FEA38u + (c->r[6] << 2));     /* the original's jump table */
    switch (kind) {
    case 2: case 3: case 4: {
        /* the rows: their colour cycles (states 1..6), then they slide in */
        c->r[7] = *B(x + 130);
        ARG(0) = (uint32_t)S16(x + 6);
        c->r[6] = 0x08A12E54u;
        c->r[8] = *H(x + 98);
        if (c->r[7] != 0) {
            c->r[7] += 1;
            *B(x + 130) = (uint8_t)c->r[7];
            c->r[9] = c->r[7] & 0xFF;
            c->r[10] = 7;
            c->r[7] = 0x08A12E36u;
            if (c->r[9] == c->r[10]) { c->r[9] = 1; *B(x + 130) = 1; }
            c->r[9] = *B(x + 130);
            c->r[10] = c->r[9] + c->r[9];
            c->r[9] = c->r[9] + c->r[10];
            c->r[7] = c->r[9] + c->r[7];
            box_colours(x, *B(c->r[7] + 6), *B(c->r[7] + 7), *B(c->r[7] + 8));
            c->r[9] = *B(c->r[7] + 7);
            c->r[7] = *B(c->r[7] + 8);
        }
        {
            int waiting = c->r[8] != 0;
            c->r[7] = c->r[8] - 1;
            if (waiting) {
                *H(x + 98) = (uint16_t)c->r[7];
                c->r[7] = kind << 4;
            } else {
                c->r[7] = 0x18;
                int there = ARG(0) == c->r[7];
                c->r[7] = kind << 4;
                if (!there) {
                    ARG(0) += 0x10;
                    *H(x + 6) = (uint16_t)ARG(0);
                    ARG(0) = (uint32_t)S16(x + 6);
                    c->r[7] = kind << 4;
                }
            }
        }
        /* the row's text: 0x08A12E38 + 14 kind, at its x + 8, y 20 kind + 8 */
        c->r[7] = c->r[7] - kind - kind;
        c->r[6] += 0xFFFFFFE4u;
        ARG(0) += 8;
        c->r[8] = kind << 4;
        c->r[9] = c->r[7] + c->r[6];
        c->r[5] = kind << 2;
        c->r[6] = (uint32_t)(int32_t)(int16_t)ARG(0);
        ARG(0) = c->r[8] + c->r[5] + 8;
        c->r[7] = (uint32_t)(int32_t)(int16_t)ARG(0);
        ARG(0) = c->r[9]; c->r[5] = 1; c->r[8] = 9;
        f_0880A6CC(c);
        break;
    }
    case 5: case 6: case 7:
        c->r[7] = *H(GS + 8);
        c->r[8] = 0xD;
        c->r[6] = 0x80;
        if (c->r[7] == c->r[8]) { c->r[7] = 1; *B(x + 93) = 1; }
        box_flash(c, x, kind, 5, 0);
        break;
    case 8: case 9:
        c->r[7] = *H(GS + 8);
        c->r[8] = 2;
        c->r[6] = 0x80;
        if (c->r[7] == c->r[8]) *B(x + 56) = 0;
        box_flash(c, x, kind, 8, 1);
        break;
    case 11: {
        c->r[5] = *B(x + 130);
        c->r[17] = 1;
        if (c->r[5] == 0) {
            /* opens on the game's step 4 */
            ARG(0) = *H(GS + 8);
            c->r[6] = 4;
            int go = ARG(0) == c->r[6];
            ARG(0) = c->r[5] + 1;
            if (go) { c->r[5] = 1; *B(x + 130) = (uint8_t)ARG(0); *B(x + 93) = 1; }
            break;
        }
        c->r[6] = 2;
        if (c->r[5] == c->r[17]) {
            /* growing to 176 by 11, then the message (0x08822EAC) */
            ARG(0) = (uint32_t)S16(x + 14);
            c->r[6] = (uint32_t)S16(x + 26);
            ARG(0) += 0xB;
            *H(x + 14) = (uint16_t)ARG(0);
            ARG(0) = c->r[6] + 2;
            c->r[6] = (uint32_t)S16(x + 14);
            *H(x + 26) = (uint16_t)ARG(0);
            ARG(0) = (int32_t)c->r[6] < 176;
            int growing = ARG(0) != 0;
            ARG(0) = c->r[5] + 1;
            if (growing) break;
            c->r[5] = 0xB0;
            *B(x + 130) = (uint8_t)ARG(0);
            *H(x + 14) = 0xB0;
            *H(x + 26) = 0x20;
            ARG(0) = 0x80; c->r[5] = 9;
            f_08822EAC(c);
            *H(c->r[2] + 18) = 0x78;
            *H(c->r[2] + 22) = 0x26;
            ARG(0) = *H(x + 98);
            *B(c->r[2] + 78) = 0;
            *H(c->r[2] + 84) = (uint16_t)ARG(0);
            ARG(0) = 0xA;
            c->r[5] = 0x26;
            *B(c->r[2] + 12) = (uint8_t)c->r[17];
            *B(c->r[2] + 13) = 0xA;
            *W(x + 124) = c->r[2];
            break;
        }
        if (c->r[5] == c->r[6]) {
            /* closed on the game's step 0xB */
            ARG(0) = *H(GS + 8);
            c->r[5] = 0xB;
            if (ARG(0) != c->r[5]) break;
            ARG(0) = *W(x + 124); f_088231C8(c);
            ARG(0) = (uint32_t)*B(x + 130) + 1;
            *B(x + 130) = (uint8_t)ARG(0);
            break;
        }
        /* shrinking away, then gone (0x088233BC) */
        ARG(0) = (uint32_t)S16(x + 14);
        c->r[5] = (uint32_t)S16(x + 26);
        ARG(0) += 0xFFFFFFF5u;
        *H(x + 14) = (uint16_t)ARG(0);
        ARG(0) = c->r[5] - 2;
        c->r[5] = (uint32_t)S16(x + 14);
        *H(x + 26) = (uint16_t)ARG(0);
        if (c->r[5] != 0) break;
        ARG(0) = x; f_088233BC(c);
        break;
    }
    default: /* 10: nothing */
        break;
    }
out:
    c->r[16] = *W(c->r[29] + 32);
    c->r[17] = *W(c->r[29] + 36);
    c->r[31] = *W(c->r[29] + 40);
    c->r[29] += 0x30;
}


#define NONE 0xFFFFFFFFu

void f_08867708(Cpu *c);
void f_08868640(Cpu *c);
void f_0886A1E4(Cpu *c);
void f_0886A264(Cpu *c);
void f_0886A2D8(Cpu *c);
void f_0892FE1C(Cpu *c);
void f_0892FEC0(Cpu *c);
void f_0892FF84(Cpu *c);
void f_089300C8(Cpu *c);
void f_0893014C(Cpu *c);
void f_08930204(Cpu *c);
void f_089302B0(Cpu *c);
void f_08930350(Cpu *c);
void f_089303F0(Cpu *c);
void f_0893048C(Cpu *c);
void f_0897BCC0(Cpu *c);
void f_0897BD74(Cpu *c);
void f_0897BE54(Cpu *c);
void f_0897BEDC(Cpu *c);
void f_0897BFE8(Cpu *c);
void f_0897C088(Cpu *c);
void f_0897C11C(Cpu *c);
void f_0897C1DC(Cpu *c);
void f_0897C264(Cpu *c);
void f_0897C2EC(Cpu *c);

/* One step: `check` (fighter, fighter + off, code), where NONE leaves that argument as it was, and
   the move's `start` (fighter) when it passes. */
typedef struct {
    void (*check)(Cpu *);
    uint32_t off, code, back_check;
    void (*start)(Cpu *);
    uint32_t back_start;
} Check;

/* (fighter): the steps in order; a start that returns nonzero ends them. The last start's answer
   is not looked at. A 0x20 frame keeping s0. */
static void run_checks(Cpu *c, const Check *t, int n) {
    gaddr o = ARG(0);
    uint32_t s0 = c->r[16], ra = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = s0; *W(c->r[29] + 20) = ra;
    c->r[16] = o;
    for (int i = 0; i < n; i++) {
        if (t[i].off != NONE) ARG(1) = o + t[i].off;
        ARG(0) = o;
        if (t[i].code != NONE) ARG(2) = t[i].code;
        c->r[31] = t[i].back_check;
        t[i].check(c);
        if (c->r[2] == 0) continue;
        ARG(0) = o;
        c->r[31] = t[i].back_start;
        t[i].start(c);
        if (c->r[2] != 0) break;
    }
    c->r[16] = s0; c->r[31] = ra; c->r[29] += 0x20;
}

SFA_FUNC(0892FC90, move_inputs_2fc90) {
    static const Check t[10] = {
        { f_0886A1E4, NONE, NONE, 0x0892FCA4u, f_0892FEC0, 0x0892FCB4u },
        { f_08867708, 0x368, 0x1C, 0x0892FCCCu, f_08930204, 0x0892FCDCu },
        { f_08867708, 0x370, 0x18, 0x0892FCF4u, f_089302B0, 0x0892FD04u },
        { f_08867708, 0x378, 0x1B, 0x0892FD1Cu, f_08930350, 0x0892FD2Cu },
        { f_08867708, 0x358, 0x5, 0x0892FD44u, f_089300C8, 0x0892FD54u },
        { f_08867708, 0x380, 0x6, 0x0892FD6Cu, f_0893048C, 0x0892FD7Cu },
        { f_08867708, 0x350, 0x1, 0x0892FD94u, f_0892FE1C, 0x0892FDA4u },
        { f_08867708, 0x360, 0x4, 0x0892FDBCu, f_0893014C, 0x0892FDCCu },
        { f_0886A264, NONE, NONE, 0x0892FDDCu, f_0892FF84, 0x0892FDECu },
        { f_0886A2D8, NONE, NONE, 0x0892FDFCu, f_089303F0, 0x0892FE0Cu },
    };
    run_checks(c, t, 10);
}

SFA_FUNC(0897BB34, move_inputs_7bb34) {
    static const Check t[10] = {
        { f_0886A1E4, NONE, NONE, 0x0897BB48u, f_0897BCC0, 0x0897BB58u },
        { f_08867708, 0x370, 0x1C, 0x0897BB70u, f_0897BEDC, 0x0897BB80u },
        { f_08867708, 0x378, 0x18, 0x0897BB98u, f_0897BFE8, 0x0897BBA8u },
        { f_08867708, 0x358, 0xA, 0x0897BBC0u, f_0897C088, 0x0897BBD0u },
        { f_08867708, 0x368, 0x1, 0x0897BBE8u, f_0897C11C, 0x0897BBF8u },
        { f_08867708, 0x350, 0x3, 0x0897BC10u, f_0897C2EC, 0x0897BC20u },
        { f_08867708, 0x360, 0x2, 0x0897BC38u, f_0897C1DC, 0x0897BC48u },
        { f_0886A264, NONE, NONE, 0x0897BC58u, f_0897BD74, 0x0897BC68u },
        { f_08868640, 0x380, 0x22, 0x0897BC80u, f_0897BE54, 0x0897BC90u },
        { f_0886A2D8, NONE, NONE, 0x0897BCA0u, f_0897C264, 0x0897BCB0u },
    };
    run_checks(c, t, 10);
}



/* (object): shown (+1) only while its fighter's record (+78) has +58 set; then placed at the
   fighter's point in 0x08A13408, four right and four up. */
SFA_FUNC(08848050, place_at_fighter_point) {
    gaddr o = ARG(0);
    int32_t i = S8(o + 78);
    int64_t m = (int64_t)i * 0x354;
    c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
    *B(o + 1) = 0;
    if (S8(0x09519588u + (uint32_t)m + 58) == 0) return;
    *B(o + 1) = 1;
    gaddr e = 0x08A13408u + (uint32_t)i * 4;
    *H(o + 18) = (uint16_t)(*H(e) + 4);
    *H(o + 22) = (uint16_t)(*H(e + 2) - 4);
}

/* (object): shown at (0xC0, 0x3C) in mode 2 when its parent's +2 is 1, or in mode 3 when its +1 is 1. */
SFA_FUNC(08847FE4, show_by_mode_2_3) {
    gaddr o = ARG(0), p = *W(o + 88);
    uint32_t m = *H(GAME + 6);
    *B(o + 1) = 0;
    if ((m == 2 && S8(p + 2) == 1) || (m == 3 && S8(p + 1) == 1)) {
        *B(o + 1) = 1;
        *H(o + 18) = 0xC0;
        *H(o + 22) = 0x3C;
    }
}



void f_08861674(Cpu *c);
void f_08863114(Cpu *c);
void f_0886CA2C(Cpu *c);

static void call1(Cpu *c, gaddr o, void (*fn)(Cpu *), uint32_t back) { ARG(0) = o; c->r[31] = back; fn(c); }

static void call2(Cpu *c, gaddr o, uint32_t n, void (*fn)(Cpu *), uint32_t back) {
    ARG(0) = o; ARG(1) = n; c->r[31] = back; fn(c);
}

static void enter3(Cpu *c, gaddr o, uint32_t sv[3]) {
    sv[0] = c->r[16]; sv[1] = c->r[17]; sv[2] = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = sv[0]; *W(c->r[29] + 20) = sv[1]; *W(c->r[29] + 24) = sv[2];
    c->r[16] = o;
}

static void leave3(Cpu *c, const uint32_t sv[3]) {
    c->r[16] = sv[0]; c->r[17] = sv[1]; c->r[31] = sv[2]; c->r[29] += 0x20;
}

/* (fighter): +7 on, facing the opponent, +235 = 1, 0x08863114, the meter by strength and move 6 + 2 x
   strength (7 + with no choice made and unlocked when +290 bit 0 is clear, else when the opponent is
   beyond the strength's distance from 0x08A5388C) of its list. */
SFA_FUNC(08905D54, special_face_6_or_7) {
    gaddr o = ARG(0); uint32_t sv[3];
    enter3(c, o, sv);
    uint32_t st = *B(o + 7);
    int32_t face = S8(o + 697);
    *B(o + 7) = (uint8_t)(st + 1);
    c->r[17] = 1;
    *B(o + 11) = (uint8_t)face; *B(o + 235) = 1;
    call1(c, o, f_08863114, 0x08905D8Cu);
    call2(c, o, (uint32_t)(int32_t)S8(o + 194), f_0886CA2C, 0x08905D98u);
    int32_t s = S8(o + 194);
    uint32_t base = 6;
    if (S8(o + 373) == 0 && S8(o + 386) == 1) { if ((*H(o + 290) & 1) == 0) base = 7; }
    else if (S8(0x08A5388Cu + (uint32_t)s) < S16(o + 508)) base = 7;
    call2(c, o, (base + ((uint32_t)s << 1)) & 0xFFFF, f_08861674, 0x08905E00u);
    leave3(c, sv);
}



void f_08861848(Cpu *c);
void f_0886469C(Cpu *c);
void f_0886DB2C(Cpu *c);

static void call1_round157(Cpu *c, gaddr o, void (*fn)(Cpu *), uint32_t back) { ARG(0) = o; c->r[31] = back; fn(c); }

static void enter(Cpu *c, gaddr o, uint32_t sv[2]) {
    sv[0] = c->r[16]; sv[1] = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = sv[0]; *W(c->r[29] + 20) = sv[1];
    c->r[16] = o;
}

static void leave(Cpu *c, const uint32_t sv[2]) { c->r[16] = sv[0]; c->r[31] = sv[1]; c->r[29] += 0x20; }

static int ended(gaddr o) { return S8(o + 75) < 0; }

/* Ended: standing. Else the +82 timer (when set) runs down, clearing +262 as it runs out; 0x0886DB2C when
   it is out (or was not set), and ticked. */
static void timer_db2c(Cpu *c, uint32_t b1, uint32_t b2, uint32_t b3, uint32_t b4) {
    gaddr o = ARG(0); uint32_t sv[2];
    enter(c, o, sv);
    if (ended(o)) call1_round157(c, o, f_0886469C, b4);
    else {
        int32_t t = S16(o + 82);
        if (t == 0) call1_round157(c, o, f_0886DB2C, b2);
        else {
            *H(o + 82) = (uint16_t)(t - 1);
            if ((int16_t)(t - 1) == 0) { *B(o + 262) = 0; call1_round157(c, o, f_0886DB2C, b1); }
        }
        call1_round157(c, o, f_08861848, b3);
    }
    leave(c, sv);
}

SFA_FUNC(088F8538, move_timer_db2c_8538) { timer_db2c(c, 0x088F857Cu, 0x088F858Cu, 0x088F8594u, 0x088F85A4u); }


SFA_FUNC(08841B7C, step_08841B7C) { run_step(c, *B(ARG(0) + 3), 0x08A12B7Cu, 5, 0x08841BA4u); }

SFA_FUNC(088429E8, step_088429E8) { run_step(c, *B(ARG(0) + 92), 0x08A12D34u, 5, 0x08842A10u); }

SFA_FUNC(08842E44, step_08842E44) { run_step(c, *B(ARG(0) + 128), 0x08A12D48u, 5, 0x08842E6Cu); }

SFA_FUNC(08842F80, step_08842F80) { run_step(c, *B(ARG(0) + 92), 0x08A12D60u, 5, 0x08842FA8u); }

SFA_FUNC(08842FB4, step_08842FB4) { run_step(c, *B(ARG(0) + 129), 0x08A12D68u, 5, 0x08842FDCu); }

SFA_FUNC(0884357C, step_0884357C) { run_step(c, *B(ARG(0) + 92), 0x08A12DD0u, 5, 0x088435A4u); }

SFA_FUNC(08844AEC, step_08844AEC) { run_step(c, *B(ARG(0) + 4), 0x08A12FE0u, 5, 0x08844B14u); }

SFA_FUNC(088826EC, step_088826EC) { run_step(c, *B(ARG(0) + 4), 0x08A250D4u, 5, 0x08882714u); }

SFA_FUNC(08882934, step_08882934) { run_step(c, *B(ARG(0) + 4), 0x08A2510Cu, 6, 0x0888295Cu); }

SFA_FUNC(08882B7C, step_08882B7C) { run_step(c, *B(ARG(0) + 4), 0x08A25118u, 6, 0x08882BA4u); }

SFA_FUNC(08882D04, step_08882D04) { run_step(c, *B(ARG(0) + 4), 0x08A25134u, 6, 0x08882D2Cu); }

SFA_FUNC(08882F08, step_08882F08) { run_step(c, *B(ARG(0) + 4), 0x08A25140u, 6, 0x08882F30u); }

SFA_FUNC(08883074, step_08883074) { run_step(c, *B(ARG(0) + 4), 0x08A2514Cu, 6, 0x0888309Cu); }

SFA_FUNC(088831E0, step_088831E0) { run_step(c, *B(ARG(0) + 4), 0x08A25168u, 6, 0x08883208u); }

SFA_FUNC(088832FC, step_088832FC) { run_step(c, *B(ARG(0) + 4), 0x08A25174u, 6, 0x08883324u); }

SFA_FUNC(08883418, step_08883418) { run_step(c, *B(ARG(0) + 4), 0x08A25180u, 6, 0x08883440u); }

SFA_FUNC(08883630, step_08883630) { run_step(c, *B(ARG(0) + 4), 0x08A2518Cu, 6, 0x08883658u); }

SFA_FUNC(08883BA4, step_08883BA4) { run_step(c, *B(ARG(0) + 3), 0x08A251CCu, 5, 0x08883BCCu); }

SFA_FUNC(08883BD8, step_08883BD8) { run_step(c, *B(ARG(0) + 4), 0x08A251ECu, 5, 0x08883C00u); }

SFA_FUNC(08883DDC, step_08883DDC) { run_step(c, *B(ARG(0) + 4), 0x08A251FCu, 5, 0x08883E04u); }

SFA_FUNC(08883EB0, step_08883EB0) { run_step(c, *B(ARG(0) + 4), 0x08A2520Cu, 5, 0x08883ED8u); }

SFA_FUNC(08884044, step_08884044) { run_step(c, *B(ARG(0) + 4), 0x08A25228u, 5, 0x0888406Cu); }

SFA_FUNC(0888412C, step_0888412C) { run_step(c, *B(ARG(0) + 4), 0x08A25244u, 5, 0x08884154u); }

SFA_FUNC(08884234, step_08884234) { run_step(c, *B(ARG(0) + 4), 0x08A25254u, 5, 0x0888425Cu); }

SFA_FUNC(088847E0, step_088847E0) { run_step(c, *B(ARG(0) + 4), 0x08A252A0u, 5, 0x08884808u); }

SFA_FUNC(08884C90, step_08884C90) { run_step(c, *B(ARG(0) + 3), 0x08A25318u, 5, 0x08884CB8u); }

SFA_FUNC(0889DA24, step_0889DA24) { run_step(c, *B(ARG(0) + 4), 0x08A2ACE0u, 5, 0x0889DA4Cu); }

SFA_FUNC(0889DA7C, step_0889DA7C) { run_step(c, *B(ARG(0) + 4), 0x08A2ACF0u, 5, 0x0889DAA4u); }

SFA_FUNC(0889DAD4, step_0889DAD4) { run_step(c, *B(ARG(0) + 4), 0x08A2AD00u, 5, 0x0889DAFCu); }



SFA_FUNC(0894D0E4, nothing_0894D0E4) { (void)c; }

SFA_FUNC(089CE804, nothing_089CE804) { (void)c; }



#define WRAP20(back, fn) wrap(c, 0x20, 16, back, fn)

void f_08821424(Cpu *c);
void f_088231C8(Cpu *c);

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

SFA_FUNC(0889DB2C, call_088231C8_d) { WRAP20(0x0889DB3Cu, f_088231C8); }

SFA_FUNC(08908F4C, call_088231C8_n) { WRAP20(0x08908F5Cu, f_088231C8); }

SFA_FUNC(08961A50, call_088231C8_q) { WRAP20(0x08961A60u, f_088231C8); }

/* 0x08821424 */
SFA_FUNC(08853E94, call_08821424_a) { WRAP20(0x08853EA4u, f_08821424); }

/* (object): +96 = the word at 0x08A2B35C by its +3. */
SFA_FUNC(088A0594, speed_by_3) { gaddr o = ARG(0); *W(o + 96) = *W(0x08A2B35Cu + (uint32_t)*B(o + 3) * 4); }



void f_0882196C(Cpu *c);

/* (object, table, n): set_animation (0x0882196C) with table[n]; a2 keeps n * 4, as the original's. */
static void animation_from(Cpu *c, gaddr table, uint32_t n, uint32_t back) {
    ARG(2) = table;
    ARG(1) = *W(table + n * 4);
    WRAP20(back, f_0882196C);
}

SFA_FUNC(088828CC, animation_08A24F80) { animation_from(c, 0x08A24F80u, ARG(1) & 0xFFFF, 0x088828F0u); }

