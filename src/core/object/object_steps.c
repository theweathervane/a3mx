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
