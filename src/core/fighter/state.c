/* Small steps and questions of a fighter's frame.
 *
 * A fighter is 0x498 bytes (the first at 0x092E3EA0). Fields used here; names are given where the code
 * shows what they are, and the rest keep their offset.
 */
#include "../decomp.h"

#define GAME       0x08E75910u
#define G_HALT_38  38            /* s8 */
#define G_FLAG_72  72            /* s8 */
#define BATTLE     0x092E1228u
#define BT_FLAG_13 13            /* s8 */
#define BT_FLAG_14 14            /* s8 */
#define BT_LAYOUT  56            /* s16: 3 is two players against one */
#define FIGHTER_1  0x092E3EA0u
#define FIGHTER_2  0x092E4338u
#define PADS       0x08E75BA0u   /* 44 bytes each: +12 the buttons pressed this frame */
#define PAD_START  0x8000

#define F_ACTIVE      0      /* u8: 1 while in play */
#define F_FACING      11     /* u8: 0 facing right */
#define F_X           18     /* s16 */
#define F_YY          22     /* s16 */
#define F_OPPONENT    92     /* u32: the fighter it is fighting */
#define F_SIDE        337    /* s8: bit 0 set for the second side */
#define F_HELD_366    366    /* s16 */
#define F_SLIDE       690    /* s8: frames of sliding left, an index into SLIDE_STEPS */
#define F_OPPONENT_SIDE 697  /* s8: 1 while the opponent is to the right */
#define F_DIRECTIONS  752    /* u16: 8 is up */

#define SLIDE_STEPS 0x08A190F7u  /* s8 per frame left: how far the fighter slides */

#include "../guest_mem.h"

/* Which side the opponent is on, noted only while the two are more than 24 apart (so it doesn't flip
   as they cross). */
SFA_FUNC(088593D8, fighter_note_opponent_side) {
    gaddr f = ARG(0);
    int16_t d = (int16_t)(S16(f + F_X) - S16(*W(f + F_OPPONENT) + F_X));
    if ((uint16_t)(d + 24) >= 49) *B(f + F_OPPONENT_SIDE) = d < 0;
}

/* The fighter faces away from its opponent. */
SFA_FUNC(088622CC, fighter_faces_away) { RETURN(S8(ARG(0) + F_OPPONENT_SIDE) != *B(ARG(0) + F_FACING)); }

/* One frame of a slide: forward by the table's step for the frames left. */
SFA_FUNC(08859C10, fighter_slide) {
    gaddr f = ARG(0);
    int8_t left = S8(f + F_SLIDE);
    if (left == 0) return;
    *B(f + F_SLIDE) = (uint8_t)(left - 1);
    int8_t step = S8(SLIDE_STEPS + (uint32_t)left);
    if (*B(f + F_FACING) == 0) *H(f + F_X) = (uint16_t)(S16(f + F_X) + step);
    else *H(f + F_X) = (uint16_t)(S16(f + F_X) - step);
}

/* Up is held, and nothing halts the fight. */
SFA_FUNC(08861E94, fighter_holds_up) {
    int halted = S8(BATTLE + BT_FLAG_14) | S8(BATTLE + BT_FLAG_13) | S8(GAME + G_HALT_38);
    RETURN(!halted && (*H(ARG(0) + F_DIRECTIONS) & 8) != 0);
}

/* The other side's first fighter, into both `out`s. */
SFA_FUNC(08863384, fighter_other_side) {
    gaddr other = (S8(ARG(0) + F_SIDE) & 1) ? FIGHTER_1 : FIGHTER_2;
    *W(ARG(2)) = other;
    *W(ARG(1)) = other;
}

/* Two players against one: the second fighter takes the first's +366. */
SFA_FUNC(0885971C, fighters_share_366) {
    if (S16(BATTLE + BT_LAYOUT) == 3) *H(FIGHTER_2 + F_HELD_366) = (uint16_t)S16(FIGHTER_1 + F_HELD_366);
}

/* Bit 0x40 of +248 is dropped unless +112 is 0x90. */
SFA_FUNC(08872994, fighter_drop_flag_40) {
    gaddr f = ARG(0);
    int8_t v = S8(f + 248);
    if (v != 0 && (v & 0x40) != 0 && S16(f + 112) != 0x90) *B(f + 248) = (uint8_t)(v ^ 0x40);
}

/* The three slots at +722 emptied (-1) and the six counters from +728 cleared. */
SFA_FUNC(08873D30, fighter_clear_722) {
    gaddr f = ARG(0);
    *H(f + 726) = 0xFFFF; *H(f + 724) = 0xFFFF; *H(f + 722) = 0xFFFF;
    *H(f + 748) = 0; *H(f + 744) = 0; *H(f + 740) = 0; *H(f + 736) = 0; *H(f + 732) = 0; *H(f + 728) = 0;
}

/* In play, with none of +270, +702, +135 and +573 set, the byte +296 points at set and +272 clear. */
SFA_FUNC(088741C8, fighter_free_741C8) {
    gaddr f = ARG(0);
    RETURN(*B(f + F_ACTIVE) == 1
           && (S8(f + 270) | S8(f + 702) | S8(f + 135) | S8(f + 573)) == 0
           && *B(*W(f + 296)) != 0
           && *W(f + 272) == 0);
}

/* The fighter is in routine 1's step 0 (+4, +5), and that step's part (+6) is none of 3, 5, 7 and 8. */
SFA_FUNC(0887BA84, fighter_in_plain_step) {
    gaddr f = ARG(0);
    uint8_t part = *B(f + 6);
    RETURN(*B(f + 4) == 1 && *B(f + 5) == 0 && part != 3 && part != 5 && part != 7 && part != 8);
}

/* +251 set, +262 clear, the opponent's +112 not negative, and the high byte of the word +528 points at
   3 or 4. */
SFA_FUNC(0887BD00, fighter_check_7BD00) {
    gaddr f = ARG(0);
    if (S8(f + 251) == 0 || S8(f + 262) != 0 || S16(*W(f + F_OPPONENT) + 112) < 0) { RETURN(0); return; }
    int kind = S16(*W(f + 528)) & 0xFF00;
    RETURN(kind == 0x300 || kind == 0x400);
}

/* +412 takes the value given, or 0 while GAME + 72. */
SFA_FUNC(088347B4, fighter_set_412) {
    *B(ARG(0) + 412) = S8(GAME + G_FLAG_72) != 0 ? 0 : (uint8_t)ARG(1);
}

/* Start pressed this frame on the pad of the fighter's side (pad 1 for side 0, pad 2 otherwise), unless
   the second argument's +6 or the first's +43 or +40 is set. */
SFA_FUNC(08834604, side_pressed_start) {
    gaddr a = ARG(0), b = ARG(1), fighter = ARG(2);
    if (S8(b + 6) != 0 || S8(a + 43) != 0 || S8(a + 40) != 0) { RETURN(0); return; }
    uint32_t pressed = *W(PADS + (S8(fighter + F_SIDE) != 0 ? 44u : 0u) + 12);
    RETURN(pressed & PAD_START);
}

#define BT_CLOCK 9               /* s8: the round's clock as shown, 99 down to 0 */
#define F_HEALTH 112             /* s16 */

/* How pressed the fighter is, 0 to 3, into +485: the worse of the clock (under 80, 60, 40) and its
   health (under 112, 72, 32). */
SFA_FUNC(0883727C, fighter_pressure) {
    gaddr f = ARG(0);
    int clock = S8(BATTLE + BT_CLOCK), health = S16(f + F_HEALTH);
    int by_clock = clock < 40 ? 3 : clock < 60 ? 2 : clock < 80 ? 1 : 0;
    int by_health = health < 32 ? 3 : health < 72 ? 2 : health < 112 ? 1 : 0;
    *B(f + 485) = (uint8_t)(by_health < by_clock ? by_clock : by_health);
}

/* How far the fighter is from the near edge of its opponent, into +508: the opponent's x moved by the
   box its current frame names (byte 3 of the data at +256 picks one of the 8-byte boxes at +220: an
   offset and a half-width, one of them turned round by which side the fighter is on). 0 for a fighter
   not in play. */
SFA_FUNC(08859238, fighter_distance) {
    gaddr f = ARG(0), opponent = *W(f + F_OPPONENT);
    int16_t distance = 0;
    if (*B(f + F_ACTIVE) != 0) {
        int16_t offset = 0, width = 0;
        uint8_t box = *B(*W(opponent + 256) + 3);
        if (box != 0) {
            gaddr b = *W(opponent + 220) + box * 8u;
            width = S16(b); offset = S16(b + 4);
            if ((S8(f + F_OPPONENT_SIDE) ^ 1) != 0) width = (int16_t)-width;
            else offset = (int16_t)-offset;
        }
        int16_t edge = (int16_t)(offset + S16(opponent + F_X) + width);
        distance = (int16_t)(S16(f + F_X) - edge);
        if (distance < 0) distance = (int16_t)-distance;
    }
    *H(f + 508) = (uint16_t)distance;
}

#define F_ISM       386          /* s8: 1 is V-ISM */
#define F_PRESSED   760          /* u16: the bits of + 752 that came on this frame */
#define F_RELEASED  762          /* u16: those that went off */
#define F_OTHER     764          /* u16: a second set of bits (bits 0 and 1 turn with the fighter) */

/* A punch and the kick of the same strength changed together this frame (pressed or released: 0x90,
   0x120 or 0x240, and nothing else) with +366 at 72 or more and +777 clear, for a V-ISM fighter or one
   with 0x80080 in +792. */
SFA_FUNC(0886A1E4, fighter_punch_and_kick_alone) {
    gaddr f = ARG(0);
    if (S8(f + F_ISM) != 1 && (*W(f + 792) & 0x80080) == 0) { RETURN(0); return; }
    if (S16(f + F_HELD_366) < 72 || S8(f + 777) != 0) { RETURN(0); return; }
    uint16_t changed = (uint16_t)(*H(f + F_PRESSED) | *H(f + F_RELEASED));
    RETURN(changed == 0x90 || changed == 0x120 || changed == 0x240);
}

/* A punch and the kick of the same strength are among the buttons that changed this frame, and bit 1
   of +764 is set. */
SFA_FUNC_WRAPPED(0886A264, fighter_punch_and_kick_among, anthology_counter_input) {
    gaddr f = ARG(0);
    uint16_t held = (uint16_t)(*H(f + F_PRESSED) | *H(f + F_RELEASED));
    int pair = ((held & 0x10) && (held & 0x80)) || ((held & 0x20) && (held & 0x100)) || ((held & 0x40) && (held & 0x200));
    RETURN(pair && (*H(f + F_OTHER) & 2) != 0);
}

#define FIGHTER_3 0x092E47D0u
#define FIGHTER_4 0x092E4C68u
#define F_FRAME_DATA 296         /* u32: the current frame's data */

static int frame_byte_1_clear(gaddr f) { return *B(f) != 0 && *B(*W(f + F_FRAME_DATA) + 1) == 0; }

/* Each fighter in play whose frame's byte 1 is clear clears a flag on the fighters across from it:
   fighters 1 and 3 clear +570, fighters 2 and 4 clear +571 (1 and 2 spare each other unless the layout
   is 0). */
SFA_FUNC(0885911C, fighters_clear_570) {
    int two_sided = S16(BATTLE + BT_LAYOUT) == 0;
    if (frame_byte_1_clear(FIGHTER_1)) {
        if (two_sided) *B(FIGHTER_2 + 570) = 0;
        *B(FIGHTER_3 + 570) = 0; *B(FIGHTER_4 + 570) = 0;
    }
    if (frame_byte_1_clear(FIGHTER_2)) {
        if (two_sided) *B(FIGHTER_1 + 571) = 0;
        *B(FIGHTER_3 + 571) = 0; *B(FIGHTER_4 + 571) = 0;
    }
    if (frame_byte_1_clear(FIGHTER_3)) { *B(FIGHTER_1 + 570) = 0; *B(FIGHTER_2 + 570) = 0; }
    if (frame_byte_1_clear(FIGHTER_4)) { *B(FIGHTER_1 + 571) = 0; *B(FIGHTER_2 + 571) = 0; }
}

static uint16_t swap_left_right(uint16_t bits) { return (uint16_t)((bits & ~3u) | ((bits & 2) >> 1) | ((bits & 1) << 1)); }

/* The fighter's input for the frame, from the bits 0x08864DFC left in +752: left and right are turned
   round for a fighter facing left, so 1 is always forward; then, against last frame's bits (+754), the
   bits that came on (+760) and went off (+762), and in +666 everything that came on in any of the last
   three frames (+754, +756, +758 are the frames before). +290 keeps the turned bits. +764's left and
   right are turned by which side the opponent is on. */
SFA_FUNC_WRAPPED(08859650, fighter_input_edges, anthology_input_edges) {
    gaddr f = ARG(0);
    uint16_t now = *H(f + 752);
    if (*B(f + F_FACING) != 0) { now = swap_left_right(now); *H(f + 752) = now; }
    uint16_t h1 = *H(f + 754), h2 = *H(f + 756), h3 = *H(f + 758);
    uint16_t pressed = (uint16_t)(~h1 & now);
    *H(f + 290) = now;
    *H(f + F_PRESSED) = pressed;
    *H(f + 666) = (uint16_t)((~h3 & h2) | (~h2 & h1) | pressed);
    *H(f + F_RELEASED) = (uint16_t)(~now & h1);
    if (S8(f + F_OPPONENT_SIDE) != 0) *H(f + F_OTHER) = swap_left_right(*H(f + F_OTHER));
}

/* ---- routines picked from tables ---- */

void rt_call_indirect(Cpu *c, uint32_t addr);

/* A fighter's move routine: the one for +656, or for +670 while +669 is set, called with the fighter and
   that number; afterwards +657 remembers +656. */
SFA_FUNC(0886EDA8, fighter_run_move) {
    gaddr f = ARG(0), saved = c->r[16];
    uint32_t n = (uint32_t)(S8(f + 669) != 0 ? S8(f + 670) : S8(f + 656));
    gaddr fn = *W(0x08A1BFF0u + n * 4u);
    c->r[16] = f; ARG(0) = f; ARG(1) = n; ARG(2) = n; ARG(3) = fn;
    rt_call_indirect(c, fn);
    *B(f + 657) = *B(f + 656);
    c->r[16] = saved;
}

/* Runs the fighter's script: one command after another (the handler for the low four bits of +489,
   each given what the last one answered, the first the second argument) until the count of commands
   left to run this frame (0x08B0268E) is used up. */
#define SCRIPT_BUDGET 0x08B0268Eu
SFA_FUNC(08877564, fighter_run_script) {
    gaddr f = ARG(0), s16 = c->r[16], s17 = c->r[17], s18 = c->r[18];
    uint32_t value = ARG(1);
    c->r[16] = f; c->r[17] = 0x08A22498u; c->r[18] = 0x08B00000u;
    uint16_t left = (uint16_t)(*H(SCRIPT_BUDGET) - 1);
    for (;;) {
        *H(SCRIPT_BUDGET) = left;
        gaddr fn = *W(0x08A22498u + (uint32_t)(S8(f + 489) & 0xF) * 4u);
        ARG(0) = f; ARG(1) = value; ARG(2) = fn;
        rt_call_indirect(c, fn);
        value = c->r[2];
        left = *H(SCRIPT_BUDGET);
        if (left == 0) break;
        left--;
    }
    c->r[16] = s16; c->r[17] = s17; c->r[18] = s18;
}

/* Whether both leading fighters are in routine 1, step 6 (the two are found by the layout's routine,
   which fills two pointers on the stack), and the fight is not at state 7 or 10 with BATTLE + 7 clear. */
SFA_FUNC(088632C4, fighters_both_in_step_6) {
    gaddr saved = c->r[16];
    gaddr fn = *W(0x08A195A0u + (uint32_t)S16(BATTLE + BT_LAYOUT) * 4u);
    c->r[29] -= 0x20;
    gaddr sp = c->r[29];
    c->r[16] = BATTLE; ARG(1) = sp + 16; ARG(2) = sp + 20; ARG(3) = fn; c->r[8] = 0x08A195A0u;
    rt_call_indirect(c, fn);
    gaddr a = *W(sp + 16), b = *W(sp + 20);
    c->r[29] += 0x20;
    c->r[16] = saved;
    if (*B(a + 4) != 1 || *B(a + 5) != 6 || *B(b + 4) != 1 || *B(b + 5) != 6) { RETURN(0); return; }
    int8_t state = S8(BATTLE + 79);
    RETURN(!((state == 7 || state == 10) && S8(BATTLE + 7) == 0));
}

/* ---- more questions ---- */

static int in_step_1_6(gaddr f) { return *B(f + 4) == 1 && *B(f + 5) == 6; }

/* The fighter this one answers to is in routine 1, step 6: in layouts 1 and 2 the third fighter, for a
   fighter whose +810 is 4; in layout 3 (while GAME + 137) the first fighter of the other side, for
   fighters without bit 1 of their side. */
SFA_FUNC(08862B84, fighter_partner_in_step_6) {
    gaddr f = ARG(0);
    int16_t layout = S16(BATTLE + BT_LAYOUT);
    if (layout == 1 || layout == 2) { RETURN(S8(f + 810) == 4 && in_step_1_6(FIGHTER_3)); return; }
    if (layout != 3 || S8(GAME + 137) == 0 || (S8(f + F_SIDE) & 2) != 0) { RETURN(0); return; }
    RETURN(in_step_1_6(S8(f + F_SIDE) != 0 ? FIGHTER_1 : FIGHTER_2));
}

/* Pushes the opponent back by `push` (less the fighter's own speed when its +73 and +541 are set) while
   the fighter is in routine 1, step 1 and nothing forbids it; then, for a fighter with +238 and bit 7 of
   +73, sets +592 once. */
SFA_FUNC(08862F28, fighter_push_opponent) {
    gaddr f = ARG(0), opponent = ARG(1);
    int16_t push = (int16_t)ARG(2);
    if (*B(f + 4) == 1) {
        int ok = *B(f + 5) == 1 && S8(f + 537) == 0;
        if (ok && S8(f + 73) != 0) {
            if (S8(f + 541) == 0) ok = 0;
            else push = (int16_t)(push - ((int32_t)*W(f + 96) >> 16));
        }
        if (ok && S8(f + 239) != 0) ok = 0;
        if (ok && S8(opponent + 713) == 0 && (S8(opponent + 73) != 0 || S8(opponent + 596) != 0)) ok = 0;
        if (ok) *H(opponent + F_X) = (uint16_t)(S16(opponent + F_X) - push);
    }
    if (S8(f + 238) != 0 && (S8(f + 73) & 0x80) != 0 && S8(f + 592) == 0) *B(f + 592) = 1;
}

/* A jump off the wall: characters 4, 7, 0x12 and 0x1C, more than 32 above the floor, with +78 set, down
   not held, touching a wall (+238: 1 or 2) while moving towards it and holding away from it. */
SFA_FUNC(08864140, fighter_can_wall_jump) {
    gaddr f = ARG(0);
    int8_t who = S8(f + 338), wall = S8(f + 238);
    uint16_t held = *H(f + 362);
    int32_t speed = (int32_t)*W(f + 96);
    if (who != 0x1C && who != 7 && who != 4 && who != 0x12) { RETURN(0); return; }
    if (!(S16(f + 132) + 0x20 < S16(f + F_YY)) || S8(f + 78) == 0 || (held & 4) != 0 || wall == 0) { RETURN(0); return; }
    if (speed > 0) RETURN(wall == 2 && (held & 2) != 0);
    else if (speed < 0) RETURN(wall == 1 && (held & 1) != 0);
    else RETURN(0);
}

/* ---- once a frame, for all four ---- */

void f_0883727C(Cpu *c);   /* fighter_pressure */
void f_08859238(Cpu *c);   /* fighter_distance */
void f_08821368(Cpu *c);   /* a random number */

static void for_each_fighter(Cpu *c, GuestFunc fn) {
    static const gaddr FIGHTERS[4] = { FIGHTER_1, FIGHTER_2, FIGHTER_3, FIGHTER_4 };
    c->r[29] -= 0x20;
    for (int i = 0; i < 4; i++) { c->r[4] = FIGHTERS[i]; fn(c); }
    c->r[29] += 0x20;
}
SFA_FUNC(08837238, fighters_pressure) { for_each_fighter(c, f_0883727C); }
SFA_FUNC(088591F4, fighters_distance) { for_each_fighter(c, f_08859238); }

/* The frame's random entry: the hit record's first word points at one of the 32 words at 0x08A18FC0. */
SFA_FUNC(088590E4, frame_random_entry) {
    f_08821368(c);
    *W(0x09358410u) = 0x08A18FC0u + (c->r[2] & 0x1F) * 4u;
}

/* +254 set: for a fighter with +309 clear whose ISM is chosen (+386 not -1), or otherwise with bit 26 of
   +792. */
SFA_FUNC(088597AC, fighter_set_254) {
    gaddr f = ARG(0);
    if ((S8(f + 309) == 0 && S8(f + F_ISM) != -1) || (*W(f + 792) & 0x4000000u) != 0) *B(f + 254) = 1;
}

/* When the second argument's +4, +70 and +6 are all clear the fighter's +340 goes up by one; otherwise
   its +412 is cleared. */
SFA_FUNC(08833C58, fighter_count_340) {
    gaddr b = ARG(1), f = ARG(2);
    if ((S8(b + 4) | S8(b + 70) | S8(b + 6)) != 0) *B(f + 412) = 0;
    else *B(f + 340) = (uint8_t)(S8(f + 340) + 1);
}

/* ---- the character's own routines (the table +416 points at) ---- */

static void run_character_routine(Cpu *c, gaddr f, uint32_t which) {
    gaddr fn = *W(*W(f + 416) + which);
    c->r[29] -= 0x20;
    c->r[5] = fn;
    rt_call_indirect(c, fn);
    c->r[29] += 0x20;
}

SFA_FUNC(0885F838, fighter_character_routine_76) { run_character_routine(c, ARG(0), 76); }

/* Three countdowns (+638, +643, +542) tick, then the character's routine at +64. */
SFA_FUNC_WRAPPED(0885B7D4, fighter_tick_and_routine_64, anthology_attack_frame) {
    gaddr f = ARG(0);
    int8_t a = S8(f + 638), b = S8(f + 643), d = S8(f + 542);
    if (a != 0) *B(f + 638) = (uint8_t)(a - 1);
    if (b != 0) *B(f + 643) = (uint8_t)(b - 1);
    if (d != 0) *B(f + 542) = (uint8_t)(d - 1);
    ARG(2) = (uint32_t)(b != 0 ? b - 1 : b);
    run_character_routine(c, f, 64);
}

/* +551 and +539 cleared, then the character's routine at +88, or at +92 while +373 is set. */
SFA_FUNC(0885C1EC, fighter_routine_88_or_92) {
    gaddr f = ARG(0);
    *B(f + 551) = 0; *B(f + 539) = 0;
    ARG(2) = (uint32_t)S8(f + 373);
    run_character_routine(c, f, S8(f + 373) != 0 ? 92 : 88);
}

/* ---- 0.67.0 ---- */

void f_08872994(Cpu *c);   /* fighter_drop_flag_40 */
void f_0887A10C(Cpu *c);   /* fighter_script_read (object/screen_steps.c) */
SFA_FUNC(08872950, fighters_drop_flag_40) { for_each_fighter(c, f_08872994); }

/* The fighter's walking speed: forward (+78 = 1) unless back is held, from the character's pair in the
   table +704 points at (s16, in 256ths), towards where it faces. */
SFA_FUNC(08861DE4, fighter_set_walk_speed) {
    gaddr f = ARG(0);
    uint32_t forward = (*H(f + 752) & 2) ? 0 : 1;
    *B(f + 78) = (uint8_t)forward;
    int32_t v = S16(*W(f + 704) + ((uint32_t)(S8(f + 338) << 1) + forward) * 2u) << 8;
    *W(f + 96) = (uint32_t)(*B(f + F_FACING) != 0 ? -v : v);
}

/* +564 cleared, then the character's routine at +80. */
SFA_FUNC(08863918, fighter_routine_80) { *B(ARG(0) + 564) = 0; run_character_routine(c, ARG(0), 80); }

/* A change of character asked for (bit 0 of +627): characters 0x11 and 0x13 become each other, and the
   first routine of the character table's +140 list is called with the new one. */
SFA_FUNC(08864494, fighter_swap_11_13) {
    gaddr f = ARG(0);
    if ((S8(f + 627) & 1) == 0) return;
    *B(f + 627) = 0;
    int8_t who = S8(f + 338);
    if (who != 0x11 && who != 0x13) return;
    *B(f + 338) = (uint8_t)(who ^ 2);
    gaddr fn = *W(*W(*W(f + 416) + 140));
    ARG(1) = (uint32_t)S8(f + 338); ARG(2) = ARG(1); ARG(3) = fn;
    rt_call_indirect(c, fn);
}

/* +593 from the table 0x08A19632 by character and ISM. */
SFA_FUNC(08864D70, fighter_set_593) {
    gaddr f = ARG(0);
    *B(f + 593) = *B(0x08A19632u + (uint32_t)(S8(f + 338) << 2) + (uint32_t)S8(f + F_ISM) + 1);
}

/* The second fighter is within 128 of the first (to either side) and its +551 is clear. */
SFA_FUNC(08876F44, fighter_near_and_551_clear) {
    gaddr a = ARG(0), b = ARG(1);
    uint16_t d = (uint16_t)(S16(b + F_X) - S16(a + F_X) + 0x80);
    RETURN(d < 257 && S8(b + 551) == 0);
}

/* A chance by the fighter's level (+375): a random one of the 32 bits of the table's word for that
   level. Answers the bit, not 0 or 1. */
SFA_FUNC(08877258, fighter_chance_by_level) {
    gaddr f = ARG(0), table = ARG(1), s16 = c->r[16], s17 = c->r[17];
    c->r[16] = table; c->r[17] = f;
    f_08821368(c);
    RETURN(*W(table + (uint32_t)S8(f + 375) * 4u) & (1u << (c->r[2] & 0x1F)));
    c->r[16] = s16; c->r[17] = s17;
}

/* Script commands (each is given the fighter and the place in the script after its own word).
   A nested command: the depth (+501) up by one, the next word into +490, and that command's handler
   (0x08A22598) on what follows. */
SFA_FUNC(08878A20, script_nested) {
    gaddr f = ARG(0), p = ARG(1);
    *B(f + 501) = (uint8_t)(S8(f + 501) + 1);
    *H(f + 490) = *H(p);
    gaddr fn = *W(0x08A22598u + (uint32_t)S16(f + 490) * 4u);
    ARG(1) = p + 2; ARG(2) = fn;
    rt_call_indirect(c, fn);
}

/* The end of a nested command: the depth down by one, and the next command read. */
SFA_FUNC(08879D98, script_nested_end) {
    gaddr f = ARG(0);
    *B(f + 501) = (uint8_t)(S8(f + 501) - 1);
    f_0887A10C(c);
}

/* (level, bits): for a fighter above that level (+375) the bits are set in +544; then the next command. */
SFA_FUNC(08879FC4, script_set_544_above_level) {
    gaddr f = ARG(0), p = ARG(1);
    if (S16(p) < S8(f + 375)) *H(f + 544) = (uint16_t)(S16(f + 544) | S16(p + 2));
    c->r[29] -= 0x20;
    c->r[4] = f; c->r[5] = p + 4; c->r[6] = p + 4;
    f_0887A10C(c);
    c->r[29] += 0x20;
}

/* Which side of the screen a fighter's display is on: the table 0x08A2A116 by layout and side, turned
   round in layout 3 unless bit 0 of GAME + 57. */
SFA_FUNC(088988FC, fighter_display_side) {
    int16_t layout = S16(BATTLE + BT_LAYOUT);
    uint32_t side = *B(0x08A2A116u + (uint32_t)(layout << 2) + (uint32_t)S8(ARG(0) + F_SIDE));
    if (layout == 3 && (S8(GAME + 57) & 1) == 0) side = (side ^ 1) & 0xFF;
    RETURN(side);
}

/* ---- 0.68.0 ---- */

/* The fighter's character number as the voices and names use it: 4 and 6 become 0x12 and 0x14 for a
   fighter whose ISM is negative, and anyone with +373 is 0x15 while BATTLE + 59 is 2. */
SFA_FUNC(08812FD4, fighter_character_for_display) {
    gaddr f = ARG(0);
    uint32_t who = (uint32_t)S8(f + 338) & 0xFFFF;
    if (who == 4 && S8(f + F_ISM) < 0) who = 0x12;
    if (who == 6 && S8(f + F_ISM) < 0) who = 0x14;
    if (S8(BATTLE + 59) == 2 && S8(f + 373) != 0) who = 0x15;
    RETURN(who);
}

/* A countdown (+557, from +556) that walks +555 through its row (by +589) of the 32-wide table
   0x08A1FD5C, never above +598; past the row's 32 entries it stays at +598. */
SFA_FUNC(08859AD8, fighter_step_555) {
    gaddr f = ARG(0);
    int8_t left = S8(f + 557);
    if (left == 0) return;
    *B(f + 557) = (uint8_t)(left - 1);
    int32_t done = S8(f + 556) - S8(f + 557);
    int8_t cap = S8(f + 598), v = cap;
    if (done < 32) {
        int8_t t = S8(0x08A1FD5Cu + (uint32_t)((S8(f + 589) << 5) + done));
        if (t < cap) v = t;
    }
    *B(f + 555) = (uint8_t)v;
}

/* The fighter's ISM data: the character table's +20 list holds a pointer for each ISM (after its first
   word) to seven words, kept in +128 (the pointer), +208 to +224, +200 and +300. */
SFA_FUNC_WRAPPED(08862D88, fighter_load_ism_data, anthology_ism_data) {
    gaddr f = ARG(0);
    gaddr p = *W(*W(*W(f + 416) + 20) + (uint32_t)(S8(f + F_ISM) << 2) + 4);
    *W(f + 128) = p;
    for (int i = 0; i < 5; i++) *W(f + 208 + (uint32_t)i * 4u) = W(p)[i];
    *W(f + 200) = W(p)[5];
    *W(f + 300) = W(p)[6];
}

/* An object moved by the character's offset (the s16 pair at 0x08A196DA): x towards where the fighter
   faces, y as given. */
SFA_FUNC(08864D98, fighter_offset_object) {
    gaddr f = ARG(0), o = ARG(1);
    gaddr t = 0x08A196DAu + (uint32_t)(S8(f + 338) << 2);
    *H(o + 22) = (uint16_t)(S16(o + 22) + S16(t + 2));
    *H(o + 18) = (uint16_t)(*B(f + F_FACING) != 0 ? S16(o + 18) - S16(t) : S16(o + 18) + S16(t));
}

/* One of BATTLE's two words at +136 and +140 for the fighter (by its +121), the other way round in
   layouts other than 2 and (unless bit 0 of GAME + 57) 3. */
SFA_FUNC(0886B4D4, fighter_battle_word) {
    int second = S8(ARG(0) + 121) != 0;
    int16_t layout = S16(BATTLE + BT_LAYOUT);
    int straight = layout == 2 || (layout == 3 && (S8(GAME + 57) & 1) == 0);
    RETURN(*W(BATTLE + ((second == straight) ? 140 : 136)));
}

/* By layout, a routine (0x08A22188) for a fighter with +251 and +816 both clear; otherwise 0. */
#include "../object/step.h"
SFA_FUNC(08876BE4, fighter_run_by_layout) {
    gaddr f = ARG(0);
    RETURN(0);
    if (S8(f + 251) != 0 || *W(f + 816) != 0) return;
    run_step(c, (uint32_t)S16(BATTLE + BT_LAYOUT), 0x08A22188u, 5, 0x08876C44u);
}

/* A script command that skips to the end of its block: words are passed over, 0x7600 opening a nested
   block and 0x7602 closing one, until the close that ends this block; then the next command is read. */
SFA_FUNC(08879D1C, script_skip_block) {
    gaddr f = ARG(0), p = ARG(1), next;
    int8_t start = S8(f + 501);
    for (;;) {
        int16_t w = S16(p);
        next = p + 2;
        if (w == 0x7600) *B(f + 501) = (uint8_t)(S8(f + 501) + 1);
        if (w == 0x7602) {
            *B(f + 501) = (uint8_t)(S8(f + 501) - 1);
            if (start == S8(f + 501) + 1) break;
        }
        p = next;
    }
    ARG(1) = next;
    f_0887A10C(c);
}

/* ---- 0.69.0: the CPU's scripts ---- */

void f_088D5E44(Cpu *c);   /* game_network_battle (task/fight.c) */
void f_08877258(Cpu *c);   /* fighter_chance_by_level */
void f_08876BE4(Cpu *c);   /* fighter_run_by_layout */
void f_08822AEC(Cpu *c);   /* fighter_reset_steps (reset.c) */

static uint32_t random32(Cpu *c) { f_08821368(c); return c->r[2]; }

/* In a network battle with +815 set, a script is chosen by chance instead of by the fighter's pressure:
   one time in four the first, otherwise the second, third or fourth, each only if the character's byte
   for this opponent (the table's +172, by the opponent's character) allows it (bits 0 to 2). */
static int network_choice(Cpu *c, gaddr f, uint32_t *choice) {
    f_088D5E44(c);
    if (c->r[2] == 0 || S8(f + 815) == 0) return 0;
    gaddr table = *W(f + 416);
    int8_t allowed = S8(*W(table + 172) + (uint32_t)S8(*W(f + F_OPPONENT) + 338));
    uint32_t r = random32(c) & 3;
    *choice = (r != 0 && (allowed & (1 << (r - 1)))) ? r : 0;
    return 1;
}

static void start_script(gaddr f, gaddr script) {
    *H(f + 486) = *H(script);
    *B(f + 565) = 0; *B(f + 501) = 0;
}

/* Picks the fighter's script from the character's first list (+48: one for each pressure, +485; or +156
   in the network case) and starts it; +511 keeps which. */
SFA_FUNC(0887B1B8, fighter_pick_script) {
    gaddr f = ARG(0), s16 = c->r[16];
    uint32_t n;
    c->r[16] = f;
    *B(f + 550) = 0; *B(f + 511) = 0;
    gaddr table = *W(f + 416), script;
    if (network_choice(c, f, &n)) script = *W(*W(table + 156) + n * 4u);
    else { n = *B(f + 485); script = *W(*W(table + 48) + n * 4u); }
    *B(f + 511) = (uint8_t)n;
    *W(f + 512) = script + 2;
    *W(f + 532) = script + 2;
    start_script(f, script);
    RETURN(script + 2);
    c->r[16] = s16; 
}

/* Picks from the second list (+52, or +160 in the network case): each entry is a table of 32 bytes and a
   list of scripts, and a random byte of the table (moved on by +499 offline) picks the script. */
SFA_FUNC(0887C25C, fighter_pick_script_at_random) {
    gaddr f = ARG(0), s16 = c->r[16];
    uint32_t n;
    c->r[16] = f;
    *B(f + 550) = 0;
    gaddr table = *W(f + 416), script;
    if (network_choice(c, f, &n)) {
        gaddr entry = *W(table + 160) + n * 8u;
        *B(f + 511) = (uint8_t)n;
        gaddr bytes = *W(entry), scripts = *W(entry + 4);
        script = *W(scripts + (uint32_t)(S8(bytes + (random32(c) & 0x1F)) << 2));
    } else {
        gaddr list = *W(table + 52), bytes = *W(list + *B(f + 485) * 8u);
        int8_t at = (int8_t)((random32(c) & 0x1F) + (uint32_t)S8(f + 499));
        int8_t pick = S8(bytes + (uint32_t)at);
        *B(f + 511) = (uint8_t)pick;
        script = *W(*W(list + *B(f + 485) * 8u + 4) + (uint32_t)(pick << 2));
    }
    *W(f + 516) = script + 2;
    start_script(f, script);
    RETURN(script + 2);
    c->r[16] = s16; 
}

/* Whether a CPU fighter acts now: not with +503 or +251; then by chance for its level (the table
   0x08A22A20; a random number is drawn and thrown away first), and if the layout's routine agrees. */
SFA_FUNC(088771DC, fighter_cpu_acts) {
    gaddr f = ARG(0), saved = c->r[16];
    uint32_t yes = 0;
    c->r[16] = f;
    if (S8(f + 503) == 0 && S8(f + 251) == 0) {
        f_08821368(c);
        ARG(0) = f; ARG(1) = 0x08A22A20u;
        f_08877258(c);
        if (c->r[2] != 0) {
            ARG(0) = f;
            f_08876BE4(c);
            yes = c->r[2] != 0;
        }
    }
    RETURN(yes);
    c->r[16] = saved;
}

/* The CPU's wait before it acts (+506): its level's value from 0x08A2271C plus a random one of the 32
   at 0x08A226DC, never under 0. */
SFA_FUNC(0887B48C, fighter_cpu_set_wait) {
    gaddr f = ARG(0), s16 = c->r[16], s17 = c->r[17];
    c->r[16] = f;
    *H(f + 506) = *H(0x08A2271Cu + (uint32_t)(S8(f + 375) * 2));
    int16_t base = S16(f + 506);
    c->r[17] = (uint32_t)base;
    int16_t v = (int16_t)(base + S16(0x08A226DCu + (random32(c) & 0x1F) * 2u));
    *H(f + 506) = (uint16_t)(v < 0 ? 0 : v);
    c->r[16] = s16; c->r[17] = s17;
}

/* Three fields of a script word: bits 4 - 9 into +236, bit 10 into +193, bits 13 - 15 into +194. */
SFA_FUNC(0887B648, fighter_unpack_script_word) {
    gaddr f = ARG(0);
    uint32_t w = ARG(1) & 0xFFFF;
    *B(f + 236) = (uint8_t)((w >> 4) & 0x3F);
    *B(f + 193) = (uint8_t)((w >> 10) & 1);
    *B(f + 194) = (uint8_t)((w >> 13) & 7);
}

/* All four fighters' steps reset (3, 4, 1, 2). */
SFA_FUNC(08822AA8, fighters_reset_steps) {
    static const gaddr ORDER[4] = { FIGHTER_3, FIGHTER_4, FIGHTER_1, FIGHTER_2 };
    for (int i = 0; i < 4; i++) { ARG(0) = ORDER[i]; f_08822AEC(c); }
}

void f_0887B1B8(Cpu *c);   /* fighter_pick_script */
void f_0887A154(Cpu *c);   /* the script command's handler (object/steps.c) */

/* The CPU's script restarted from where it was kept (+512, with +504 as its first word); a command
   whose high byte is -1 picks a new script first. */
SFA_FUNC(0887A350, fighter_restart_script) {
    gaddr f = ARG(0), saved = c->r[16];
    c->r[16] = f;
    *B(f + 565) = 0; *B(f + 501) = 0; *B(f + 484) = 0;
    *H(f + 486) = (uint16_t)S16(f + 504);
    *W(f + 528) = *W(f + 512);
    *H(f + 488) = *H(*W(f + 512));
    if (S8(f + 489) == -1) {
        ARG(0) = f; f_0887B1B8(c);
        ARG(0) = f; ARG(1) = c->r[2]; f_0887A154(c);
    }
    c->r[16] = saved;
}

/* ---- 0.70.0 ---- */

void f_0887B48C(Cpu *c);   /* fighter_cpu_set_wait */
void f_08877F44(Cpu *c);

/* (fighter, script): the wait set, then the script read on, or (with +506) +482 and +483 cleared and
   0x08877F44. */
SFA_FUNC(08877BC4, fighter_cpu_wait_then_read) {
    gaddr f = ARG(0), p = ARG(1), s16 = c->r[16], s17 = c->r[17];
    c->r[16] = p; c->r[17] = f;
    f_0887B48C(c);
    ARG(0) = f; ARG(1) = p;
    if (S16(f + 506) == 0) f_0887A10C(c);
    else { *B(f + 483) = 0; *B(f + 482) = 0; f_08877F44(c); }
    c->r[16] = s16; c->r[17] = s17;
}

/* A script's block left: words passed over (0x7600 opens a nested block, 0x7602 closes one) to this
   block's close or its 0x7601, and the script read on from the word after. */
SFA_FUNC(08879C8C, fighter_script_leave_block) {
    gaddr f = ARG(0), p = ARG(1);
    int32_t depth = S8(f + 501), now = depth;
    for (;; p += 2) {
        if (S16(p) == 0x7600) { *B(f + 501) = (uint8_t)(now + 1); now = S8(f + 501); }
        if (S16(p) == 0x7602) {
            *B(f + 501) = (uint8_t)(now - 1); now = S8(f + 501);
            if (depth == now + 1) break;
        }
        if (S16(p) == 0x7601 && depth == now) break;
    }
    ARG(0) = f; ARG(1) = p + 2; ARG(2) = p + 2;
    f_0887A10C(c);
}

void f_0887BA84(Cpu *c);

/* Characters 4, 7 and 28 with +496, more than 32 below +132, with +78 set: 1 when +238 is 1 moving
   left or up (+96 negative) or 2 the other way. */
SFA_FUNC(08877148, fighter_asks_08877148) {
    gaddr f = ARG(0);
    int8_t ch = S8(f + 338), k = S8(f + 238);
    int32_t speed = (int32_t)*W(f + 96);
    RETURN(0);
    if (S8(f + 496) == 0 || (ch != 4 && ch != 7 && ch != 0x1C)) return;
    if (!(S16(f + 132) + 0x20 < S16(f + 22)) || S8(f + 78) == 0 || k == 0 || speed == 0) return;
    RETURN(k == (speed <= 0 ? 1 : 2));
}

/* 0x0887BA84 says yes and the opponent is in routine 1, step 1, part 1, +7 = 1, with +116 = 2 and
   +698 set. */
SFA_FUNC(0887BAD8, fighter_asks_of_opponent) {
    gaddr f = ARG(0), saved = c->r[16];
    c->r[16] = f;
    f_0887BA84(c);
    int yes = 0;
    if (c->r[2] != 0) {
        gaddr o = *W(f + 92);
        c->r[16] = o;
        yes = *B(o + 4) == 1 && *B(o + 5) == 1 && *B(o + 6) == 1 && *B(o + 7) == 1 && *B(o + 116) == 2 && S8(o + 698) != 0;
    }
    RETURN(yes);
    c->r[16] = saved;
}

/* ---- 0.71.0: the CPU's script branches ---- */

void f_08879C8C(Cpu *c);   /* fighter_script_leave_block */
void f_0887C25C(Cpu *c);   /* fighter_pick_script_at_random */

/* (fighter, script): the script read on into the block when `yes`, or the block left. */
static void script_branch(Cpu *c, gaddr f, gaddr p, int yes) {
    c->r[4] = f; c->r[5] = p; c->r[6] = p;
    if (yes) f_0887A10C(c); else f_08879C8C(c);
}

/* Into the block one time in two. */
SFA_FUNC(08878B30, fighter_script_if_random) {
    gaddr f = ARG(0), p = ARG(1), s16 = c->r[16], s17 = c->r[17];
    c->r[16] = p; c->r[17] = f;
    f_08821368(c);
    uint32_t heads = c->r[2] & 1;
    ARG(0) = f; ARG(1) = p;
    if (heads) f_08879C8C(c); else f_0887A10C(c);
    c->r[16] = s16; c->r[17] = s17;
}

/* Into the block while the opponent's +73 is 1 / while the opponent's +698 is set. */
SFA_FUNC(08878C24, fighter_script_if_opponent_73) {
    gaddr f = ARG(0), p = ARG(1);
    ARG(3) = p;
    script_branch(c, f, p, S8(*W(f + 92) + 73) == 1);
}
SFA_FUNC(08878CD8, fighter_script_if_opponent_698) {
    gaddr f = ARG(0), p = ARG(1);
    ARG(3) = p;
    script_branch(c, f, p, S8(*W(f + 92) + 698) != 0);
}

/* Into the block when the routine by layout (0x08876BE4) says yes. */
SFA_FUNC(08878EEC, fighter_script_if_layout) {
    gaddr f = ARG(0), p = ARG(1), s16 = c->r[16], s17 = c->r[17];
    c->r[16] = p; c->r[17] = f;
    f_08876BE4(c);
    uint32_t yes = c->r[2];
    ARG(0) = f; ARG(1) = p;
    if (yes) f_0887A10C(c); else f_08879C8C(c);
    c->r[16] = s16; c->r[17] = s17;
}

/* (fighter, script): this script kept to come back to (+504 its first word, +512 where), and one
   picked at random read instead. */
SFA_FUNC(08879E10, fighter_script_call_random) {
    gaddr f = ARG(0), saved = c->r[16];
    c->r[16] = f;
    *H(f + 504) = (uint16_t)S16(f + 486);
    *B(f + 484) = 1;
    *W(f + 512) = ARG(1);
    ARG(0) = f;
    f_0887C25C(c);
    ARG(0) = f; ARG(1) = c->r[2];
    f_0887A10C(c);
    c->r[16] = saved;
}

/* A script picked at random (after one picked by level, the first time) and started: +528 its place,
   +488 its first word; answers the word after. */
SFA_FUNC(0887A188, fighter_start_random_script) {
    gaddr f = ARG(0), saved = c->r[16];
    c->r[16] = f;
    if (*B(f + 484) == 0) { ARG(0) = f; f_0887B1B8(c); }
    *B(f + 484) = 1;
    ARG(0) = f;
    f_0887C25C(c);
    gaddr p = c->r[2];
    *W(f + 528) = p;
    *H(f + 488) = (uint16_t)S16(p);
    RETURN(p + 2);
    c->r[16] = saved;
}

void f_08821330(Cpu *c);
void f_08862F28(Cpu *c);
void f_088632C4(Cpu *c);
void f_08877BC4(Cpu *c);   /* fighter_cpu_wait_then_read */

/* Kept off the edges: past the left (+238 = 1) or the right (+238 = 2) by its width (+232, 24 more
   with 0x08A0588A) from the screen (0x08821330's x), the fighter is pushed back in and 0x08862F28 told
   how far. Pushed while +73 bit 7 sets +592. */
SFA_FUNC(08862DF8, fighter_keep_on_screen) {
    gaddr f = ARG(0), s16 = c->r[16], s17 = c->r[17], s18 = c->r[18];
    c->r[16] = f;
    int32_t margin = S8(0x08A0588Au) != 0 ? 0x18 : 0;
    c->r[18] = (uint32_t)margin;
    *B(f + 238) = 0;
    if (S8(f + 671) == 0) {
        gaddr opp = *W(f + 92);
        c->r[17] = opp;
        ARG(0) = f;
        f_08821330(c);
        int16_t x = S16(f + 18), width = S16(f + 232);
        int16_t d = (int16_t)((int16_t)(x - width - margin) - S16(c->r[2] + 18));
        int16_t by = 0;
        uint8_t edge = 0;
        if (d <= 0) { by = d; edge = 1; }
        else {
            int16_t e = (int16_t)((int16_t)(width * 2 + margin * 2 + d) - 0x180);
            if (e >= 0) { by = e; edge = 2; }
        }
        if (edge) {
            *H(f + 18) = (uint16_t)(x - by);
            *B(f + 238) = edge;
            ARG(0) = f; ARG(1) = opp; ARG(2) = (uint32_t)(int32_t)by;
            f_08862F28(c);
        }
    }
    if (S8(f + 238) != 0 && (S8(f + 73) & 0x80) && S8(f + 592) == 0) *B(f + 592) = 1;
    c->r[16] = s16; c->r[17] = s17; c->r[18] = s18;
}

/* (fighter, n): the speeds +96 - +108 from the record (0x08A182C0, 16 bytes) picked through two tables
   by +655, +575 and n; x ones turned round unless +134. */
SFA_FUNC(08863168, fighter_set_speeds) {
    gaddr f = ARG(0);
    uint32_t a = *B(0x08A180C8u + (uint32_t)(S8(f + 655) * 4 + S8(f + 575)));
    uint32_t k = *B(0x08A18218u + a * 2u + ARG(1));
    gaddr e = 0x08A182C0u + k * 16u;
    int keep = S8(f + 134) != 0;
    *W(f + 96)  = keep ? *W(e) : 0u - *W(e);
    *W(f + 104) = keep ? *W(e + 4) : 0u - *W(e + 4);
    *W(f + 100) = *W(e + 8);
    *W(f + 108) = *W(e + 12);
}

/* 1 once (+498 cleared) when nothing halts the fight, 0x088632C4 says no, +498 and +123 are set and
   the record at +296 is shown. */
SFA_FUNC(08876A0C, fighter_asks_08876A0C) {
    gaddr f = ARG(0), saved = c->r[16];
    c->r[16] = f;
    int yes = 0;
    if ((S8(GAME + G_HALT_38) | S8(BATTLE + BT_FLAG_13) | S8(BATTLE + BT_FLAG_14)) == 0) {
        ARG(0) = f;
        f_088632C4(c);
        if (c->r[2] == 0 && S8(f + 498) != 0 && S8(f + 123) != 0 && *B(*W(f + 296) + 1) != 0) {
            *B(f + 498) = 0;
            yes = 1;
        }
    }
    RETURN(yes);
    c->r[16] = saved;
}

/* The question numbered by +492 (table 0x08A22178, by its value / 2) asked of the fighter: 0 with
   +788, or with +688 while less than 32 above +132, or for 0 or 1. */
SFA_FUNC(08876AA8, fighter_ask_by_492) {
    gaddr f = ARG(0);
    RETURN(0);
    if (*B(f + 788) != 0) return;
    if (S8(f + 688) != 0 && S16(f + 22) - S16(f + 132) < 32) return;
    uint32_t m = (uint32_t)(int32_t)S8(f + 492) & 0xFE;
    if (m == 0) return;
    gaddr fn = *W(0x08A22178u + (m >> 1) * 4u);
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[31];
    ARG(0) = f; ARG(1) = fn;
    c->r[31] = 0x08876B3Cu;
    rt_call_indirect(c, fn);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter, script): a first script waits (0x08877BC4); after that the wait set and the script read
   on, or (with +506) +482 = 0, +483 = 8 and 0x08877F44. */
SFA_FUNC(08877A38, fighter_cpu_wait_or_read) {
    gaddr f = ARG(0), p = ARG(1), s16 = c->r[16], s17 = c->r[17];
    c->r[16] = p; c->r[17] = f;
    if (*B(f + 484) == 0) { ARG(0) = f; ARG(1) = p; f_08877BC4(c); }
    else {
        ARG(0) = f; ARG(1) = p;
        f_0887B48C(c);
        ARG(0) = f; ARG(1) = p;
        if (S16(f + 506) != 0) { *B(f + 482) = 0; *B(f + 483) = 8; f_08877F44(c); }
        else f_0887A10C(c);
    }
    c->r[16] = s16; c->r[17] = s17;
}

/* (fighter, script): +492 = the script's word; into the block while it is at least +508. */
SFA_FUNC(08878A68, fighter_script_if_492_reached) {
    gaddr f = ARG(0), p = ARG(1);
    *H(f + 492) = (uint16_t)S16(p);
    script_branch(c, f, p + 2, !(S16(f + 492) < S16(f + 508)));
}

/* With the opponent's health not below 0, by the script's command (+528's word, high byte): 3 yes; 4
   while +536 and +228 are clear; 5 for ISM other than 1 while +366 is at least 48 (ISM 0) or 144. */
SFA_FUNC(0887BD60, fighter_script_command_allowed) {
    gaddr f = ARG(0);
    RETURN(0);
    if (S16(*W(f + 92) + 112) < 0) return;
    uint32_t command = (uint32_t)(int32_t)S16(*W(f + 528)) & 0xFF00;
    if (command == 0x300) { RETURN(1); return; }
    if (command == 0x400) { RETURN(*B(f + 536) == 0 && *W(f + 228) == 0); return; }
    int8_t ism = S8(f + F_ISM);
    if (ism == 1 || command != 0x500) return;
    RETURN(S16(f + 366) >= (ism == 0 ? 48 : 144));
}

/* ---- 0.72.0 ---- */

void f_08877564(Cpu *c);

/* (fighter, out): the button pressed this frame as strength and kind: 0 - 2 (light, medium, heavy)
   and 0 punch or 1 kick; 0, 0 with none. */
SFA_FUNC(08863A9C, fighter_button_pressed) {
    uint16_t b = *H(ARG(0) + 760);
    uint8_t strength = 0, kind = 0;
    if (b & 0x10) { }
    else if (b & 0x20)  strength = 1;
    else if (b & 0x40)  strength = 2;
    else if (b & 0x80)  kind = 1;
    else if (b & 0x100) { strength = 1; kind = 1; }
    else if (b & 0x200) { strength = 2; kind = 1; }
    *B(ARG(1)) = strength;
    *B(ARG(1) + 1) = kind;
}

/* A fighter's move state cleared: its speeds and many flags, +574 of all four fighters, and the
   opponent's +586 / +587. */
SFA_FUNC(088647C4, fighter_clear_move_state) {
    gaddr f = ARG(0), opp = *W(f + 92);
    static const uint16_t bytes[] = { 502, 541, 235, 1146, 768, 713, 310, 260, 693, 562, 671, 596, 689, 688,
                                      281, 282, 591, 668, 566, 644, 573, 270, 777 };
    *H(f + 584) = 0;
    for (int i = 0; i < 4; i++) *B(FIGHTER_1 + 0x498u * (uint32_t)i + 574) = 0;
    *W(f + 108) = 0; *W(f + 100) = 0; *W(f + 104) = 0; *W(f + 96) = 0;
    *W(f + 816) = 0;
    for (size_t i = 0; i < sizeof bytes / sizeof *bytes; i++) *B(f + bytes[i]) = 0;
    *B(opp + 587) = 0; *B(opp + 586) = 0;
}

/* An entry of the fighter's table of values (the shared 0x08A1FFEE with +792's bits 0, 20, 21, else
   the character's from 0x08A2002C, or 0x08A20006 for state 2 with +327): row by +192 (0 - 1, 6, or 12),
   3 more with +193, column +194. */
SFA_FUNC(0886BCB8, fighter_value_by_state) {
    gaddr f = ARG(0);
    gaddr table = (*W(f + 792) & 0x300001u) ? 0x08A1FFEEu : *W(0x08A2002Cu + (uint32_t)(S8(f + 338) << 2));
    int8_t state = S8(f + 192);
    int32_t row;
    if (state < 2) row = state <= 0 ? 0 : 6;
    else if (state >= 3) row = 0;
    else { row = 0xC; if (S8(f + 327) != 0) table = 0x08A20006u; }
    if (S8(f + 193) != 0) row = (int16_t)(row + 3);
    int32_t at = (int16_t)(row + S8(f + 194));
    RETURN(*H(table + (uint32_t)(at * 2)));
}

/* The next script command read (+488, a new script picked first for -1) and run by 0x08877564; where
   it left off kept in +528 and, by the nesting (+484, 0 - 3), in +512 - +524. */
SFA_FUNC(088774A8, fighter_script_step) {
    gaddr f = ARG(0), saved = c->r[16];
    c->r[16] = f;
    gaddr p = *W(f + 528);
    *H(f + 488) = (uint16_t)S16(p);
    *H(0x08B0268Eu) = 1;
    p += 2;
    if (S8(f + 489) == -1) { ARG(0) = f; ARG(1) = p; f_0887A154(c); p = c->r[2]; }
    ARG(0) = f; ARG(1) = p;
    f_08877564(c);
    gaddr at = c->r[2];
    *W(f + 528) = at;
    uint8_t depth = *B(f + 484);
    if (depth < 4) *W(f + 512 + depth * 4u) = at;
    c->r[16] = saved;
}

/* ---- 0.73.0 ---- */

void f_08863A9C(Cpu *c);   /* fighter_button_pressed */
void f_088774A8(Cpu *c);   /* fighter_script_step */
void f_0887A400(Cpu *c);
void f_08877258(Cpu *c);
void f_08879E10(Cpu *c);   /* fighter_script_call_random */

/* A human fighter's button just pressed kept as +194 (strength) and +193 (kind), its held directions
   in +290 (the pair is read into the guest stack, as the original does). */
SFA_FUNC(08863A50, fighter_keep_button) {
    gaddr f = ARG(0), saved = c->r[16];
    c->r[29] -= 0x20;
    c->r[16] = f;
    if (S8(f + 373) == 0) {
        gaddr pair = c->r[29] + 16;
        ARG(0) = f; ARG(1) = pair;
        f_08863A9C(c);
        *B(f + 194) = *B(pair);
        *B(f + 193) = *B(pair + 1);
        *H(f + 290) = *H(f + 752);
    }
    c->r[29] += 0x20;
    c->r[16] = saved;
}

/* The CPU's first frame: a script picked (by level, or at random), then the first command run from
   the script kept for the nesting (+512 or +516); then 0x0887A400. */
static void cpu_first_frame(Cpu *c, GuestFunc pick, uint32_t kept) {
    gaddr f = ARG(0), saved = c->r[16];
    c->r[29] -= 0x20;
    c->r[16] = f;
    if (*B(f + 480) == 0) { *B(f + 480) = 1; c->r[4] = f; pick(c); }
    if (*B(f + 481) == 0) {
        *B(f + 481) = 1;
        *W(f + 528) = *W(f + kept);
        c->r[4] = f; f_088774A8(c);
    }
    c->r[4] = f; f_0887A400(c);
    c->r[29] += 0x20;
    c->r[16] = saved;
}
SFA_FUNC(08877328, fighter_cpu_frame_by_level)  { cpu_first_frame(c, f_0887B1B8, 512); }
SFA_FUNC(08877388, fighter_cpu_frame_at_random) { cpu_first_frame(c, f_0887C25C, 516); }

/* (fighter, script): a script called at random when 0x08877258 (with the list 0x08A22B20) says yes,
   else the script read on. */
SFA_FUNC(08879E58, fighter_script_maybe_call_random) {
    gaddr f = ARG(0), p = ARG(1), s16 = c->r[16], s17 = c->r[17];
    c->r[16] = p; c->r[17] = f;
    ARG(1) = 0x08A22B20u;
    f_08877258(c);
    uint32_t yes = c->r[2];
    ARG(0) = f; ARG(1) = p;
    if (yes) f_08879E10(c); else f_0887A10C(c);
    c->r[16] = s16; c->r[17] = s17;
}

/* (fighter, script): +490 = the script's word; within 2 of +508 the script is read on, otherwise the
   fighter is set to routine 1.0.2.0 (+482 = 1, +483 = 2), with +497 and +78 saying whether +490
   reached +508. */
SFA_FUNC(088780A0, fighter_script_if_near_508) {
    gaddr f = ARG(0), p = ARG(1);
    int16_t word = S16(p);
    int32_t target = S16(f + 508);
    *H(f + 490) = (uint16_t)word;
    RETURN(p + 2);
    uint32_t apart = ((uint32_t)(uint16_t)word - (uint32_t)target) & 0xFFFF;
    if (((apart + 3) & 0xFFFF) < 6) {
        ARG(0) = f; ARG(1) = p + 2;
        f_0887A10C(c);
        return;
    }
    *B(f + 482) = 1; *B(f + 483) = 2;
    *B(f + 4) = 1; *B(f + 6) = 2; *B(f + 7) = 0; *B(f + 5) = 0;
    uint8_t reached = !((int32_t)(uint16_t)S16(f + 490) < target);
    *B(f + 497) = reached; *B(f + 78) = reached;
}

/* ---- 0.74.0 ---- */

void f_08879E58(Cpu *c);   /* fighter_script_maybe_call_random */
void f_0886DC3C(Cpu *c);   /* fighter_clear_644 (hit.c) */
void f_088623BC(Cpu *c);   /* fighter_holds_down (buttons.c) */
void f_0885B7D4(Cpu *c);   /* fighter_tick_and_routine_64 */

/* (fighter, script): with a script command (+488) a script maybe called at random, otherwise one
   called at random. */
SFA_FUNC(08879DBC, fighter_script_call_by_command) {
    gaddr f = ARG(0), p = ARG(1);
    int8_t command = S8(f + 488);
    ARG(0) = f; ARG(1) = p;
    if (command != 0) f_08879E58(c); else f_08879E10(c);
}

/* (fighter): routine 1, 0, 5, 0; facing the opponent's side (+697); +644 cleared, +123 cleared, the
   button kept; +192 and +696 say whether down is held; then the frame's tick and routine 64. */
SFA_FUNC(088639CC, fighter_start_routine_1_5) {
    gaddr f = ARG(0), saved = c->r[16];
    c->r[16] = f;
    *B(f + 4) = 1; *B(f + 5) = 0; *B(f + 6) = 5;
    int8_t side = S8(f + F_OPPONENT_SIDE);
    *B(f + 7) = 0; *B(f + 266) = 0;
    *B(f + F_FACING) = (uint8_t)side;
    ARG(0) = f; f_0886DC3C(c);
    *B(f + 123) = 0;
    ARG(0) = f; f_08863A50(c);
    ARG(0) = f; f_088623BC(c);
    uint8_t down = c->r[2] != 0;
    *B(f + 192) = down; *B(f + 696) = down;
    ARG(0) = f; f_0885B7D4(c);
    c->r[16] = saved;
}

void f_088639C0(Cpu *c);   /* fighter_pressed_attacks (buttons.c) */

/* (fighter): a human fighter (+373 clear) with +80 set and +262 clear, whose opponent still has
   health (+112 not negative), starts routine 1 / 5 when an attack button is pressed. */
SFA_FUNC(0886DB2C, fighter_attack_starts_1_5) {
    gaddr f = ARG(0), saved = c->r[16];
    if (S8(f + 373) != 0 || S8(f + 80) == 0 || S8(f + 262) != 0 || S16(*W(f + F_OPPONENT) + F_HEALTH) < 0) return;
    c->r[16] = f;
    ARG(0) = f; f_088639C0(c);
    if (c->r[2] != 0) { ARG(0) = f; f_088639CC(c); }
    c->r[16] = saved;
}

/* ---- 0.75.0 ---- */

void f_0887E230(Cpu *c);   /* jittered_copy_16 (object/screen_steps.c) */
void f_0887E254(Cpu *c);   /* jittered_copy_17 */

/* (fighter): a jittered copy (+78 = 17 or 16) moved by the character's offset when one is made. */
static void offset_jittered_copy(Cpu *c, GuestFunc copy) {
    gaddr f = ARG(0), saved = c->r[16];
    c->r[29] -= 0x20;
    c->r[16] = f;
    c->r[4] = f; copy(c);
    gaddr o = c->r[2];
    c->r[5] = o;
    if (o != 0) { c->r[4] = f; f_08864D98(c); }
    c->r[29] += 0x20;
    c->r[16] = saved;
}
SFA_FUNC(088638A8, fighter_jittered_copy_17) { offset_jittered_copy(c, f_0887E254); }
SFA_FUNC(088638E0, fighter_jittered_copy_16) { offset_jittered_copy(c, f_0887E230); }

/* (record, v): v by a setting (GAME + 116 when the record's +19 is 2, else GAME + 46): 0 takes an
   eighth off, 2 adds an eighth, 3 a quarter; anything else leaves it. */
SFA_FUNC(08873094, scale_by_setting) {
    int32_t v = (int32_t)ARG(1);
    int8_t level = S8(GAME + (*B(ARG(0) + 19) == 2 ? 116 : 46));
    switch (level) {
    case 0: v -= v >> 3; break;
    case 2: v += v >> 3; break;
    case 3: v += v >> 2; break;
    default: break;
    }
    RETURN(v);
}

/* (fighter): the script read on from the start: with no nesting (+484) a script picked; otherwise the
   one left off at the first level (+504 into +486, +512). Its first word is the command (+488); a
   command of -1 (+489) runs at once, on the word after it for a picked script or on a newly picked
   script for one left off. Answers where it reads next. */
SFA_FUNC(0887A1D8, fighter_script_restart) {
    gaddr f = ARG(0), s16 = c->r[16], s17 = c->r[17];
    c->r[16] = f; c->r[17] = 0xFFFFFFFFu;
    if (*B(f + 484) == 0) {
        *B(f + 484) = 0;
        ARG(0) = f; f_0887B1B8(c);
        gaddr p = c->r[2];
        *W(f + 528) = p;
        *H(f + 488) = (uint16_t)S16(p);
        RETURN(p + 2);
        if (S8(f + 489) == -1) { ARG(0) = f; ARG(1) = p + 2; f_0887A154(c); }
    } else {
        int16_t at = S16(f + 504);
        *B(f + 484) = 0;
        gaddr p = *W(f + 512);
        *H(f + 486) = (uint16_t)at;
        *W(f + 528) = p;
        *H(f + 488) = (uint16_t)S16(p);
        RETURN(p + 2);
        if (S8(f + 489) == -1) {
            ARG(0) = f; f_0887B1B8(c);
            ARG(0) = f; ARG(1) = c->r[2]; f_0887A154(c);
        }
    }
    c->r[16] = s16; c->r[17] = s17;
}

/* (fighter): a CPU fighter of characters 6, 15 or 20, not in +702 / +568, with health, not ISM -1, with
   neither BATTLE + 13 / + 14 nor GAME + 38 set and not both fighters in step 6, answers the chance by
   its level from the list 0x08A22CA0; otherwise 0. */
SFA_FUNC(0885E9A4, fighter_cpu_chance_by_character) {
    gaddr f = ARG(0), s16 = c->r[16], s17 = c->r[17];
    uint32_t answer = 0;
    int8_t ch = S8(f + 338);
    if (S8(f + 373) != 0 && (ch == 6 || ch == 20 || ch == 15) && S8(f + 702) == 0 && S8(f + 568) == 0 &&
        S16(f + F_HEALTH) >= 0 && S8(f + F_ISM) != -1 &&
        (S8(BATTLE + BT_FLAG_13) | S8(BATTLE + BT_FLAG_14) | S8(GAME + G_HALT_38)) == 0) {
        c->r[16] = f; c->r[17] = 0;
        ARG(0) = f; f_088632C4(c);
        if (c->r[2] == 0) { ARG(0) = f; ARG(1) = 0x08A22CA0u; f_08877258(c); answer = c->r[2]; }
        c->r[16] = s16; c->r[17] = s17;
    }
    RETURN(answer);
}

/* ---- 0.76.0 ---- */

void f_08821368(Cpu *c);   /* a random number */

/* (fighter): with +117 = 5, a jittered copy (+78 16 or 17, at random). */
SFA_FUNC(08863850, fighter_jittered_copy_by_117) {
    gaddr f = ARG(0), saved = c->r[16];
    if (*B(f + 117) != 5) return;
    c->r[16] = f;
    f_08821368(c);
    ARG(0) = f;
    if (c->r[2] & 1) f_088638E0(c); else f_088638A8(c);
    c->r[16] = saved;
}

/* (attacker, defender, record, v): v adjusted by both fighters' values: the attacker's +796 (+798 when
   the record's +19 is 2; 100 when its +792 has bit 25) and +802, and the defender's +800 (75 is added
   instead when its +792 has bit 25) and +802 taken away, each counted from 100; v grows or shrinks by
   that many 200ths, and is at least 1. Answered as it is for v = 0 or the defender's +117 = 0xFF. */
SFA_FUNC(08872F68, damage_by_values) {
    gaddr a = ARG(0), d = ARG(1), r = ARG(2);
    int32_t v = (int32_t)ARG(3);
    if (v == 0 || *B(d + 117) == 0xFF) { RETURN(v); return; }
    int32_t k;
    if (*W(a + 792) & 0x2000000u) k = 100;
    else k = (*B(r + 19) == 2 ? S16(a + 798) : S16(a + 796)) - 100;
    k += S16(a + 802) - 100;
    if (*W(d + 792) & 0x2000000u) k += 75;
    else k = k - S16(d + 800) + 100;
    k = k - S16(d + 802) + 100;
    if (k > 0)      { DIV(c, (uint32_t)v * (uint32_t)k, 200);  v += (int32_t)c->lo; }
    else if (k < 0) { DIV(c, (uint32_t)v * (uint32_t)-k, 200); v -= (int32_t)c->lo; }
    if (v <= 0) v = 1;
    RETURN(v);
}

/* (record): +126 counts up to 99, and the highest count is kept in +357 of the hit record's fighter
   (in the single layout, 0) and of the pair it belongs to: fighters 1 and 2 in layout 3 unless it is on
   side 2 or 3, otherwise fighters 3 and 4 when it is. */
static void keep_highest(gaddr f, int8_t n) { if (S8(f + 357) < n) *B(f + 357) = (uint8_t)n; }
SFA_FUNC(0887335C, count_126_keep_highest) {
    gaddr r = ARG(0);
    int8_t n = S8(r + 126);
    if (n == 99) return;
    *B(r + 126) = (uint8_t)(n + 1);
    gaddr f = *W(0x09358410u + 24);
    if (S16(BATTLE + BT_LAYOUT) == 0) keep_highest(f, S8(r + 126));
    int second_pair = S8(f + F_SIDE) & 2;
    if (S16(BATTLE + BT_LAYOUT) == 3) {
        if (second_pair) return;
        keep_highest(FIGHTER_1, S8(r + 126)); keep_highest(FIGHTER_2, S8(r + 126));
    } else {
        if (!second_pair) return;
        keep_highest(FIGHTER_3, S8(r + 126)); keep_highest(FIGHTER_4, S8(r + 126));
    }
}

/* Every fighter in play (by the layout: 0 the first two, 1 the first and the pair 3 / 4, 2 the second
   and 3 / 4, 3 the first three) notes its opponent's side. */
SFA_FUNC(088592E4, fighters_note_opponent_side) {
    static const gaddr none[] = { 0 };
    static const gaddr l0[] = { FIGHTER_1, FIGHTER_2, 0 }, l1[] = { FIGHTER_1, FIGHTER_3, FIGHTER_4, 0 },
                       l2[] = { FIGHTER_2, FIGHTER_3, FIGHTER_4, 0 }, l3[] = { FIGHTER_1, FIGHTER_2, FIGHTER_3, 0 };
    int16_t layout = S16(BATTLE + BT_LAYOUT);
    const gaddr *list = layout == 0 ? l0 : layout == 1 ? l1 : layout == 2 ? l2 : layout == 3 ? l3 : none;
    for (; *list; list++) { ARG(0) = *list; f_088593D8(c); }
}

/* (fighter, hit): a gauge (+700) filled by the hit's +12 (a quarter more with +588; 20 or 30 when the
   hit record's fighter's +810 is 2 or 3), unless +810 is 7. Reaching +701 sets +702, empties the
   gauge and +699, and (unless +810 is 8) raises +701 by 5, never past 160. Nothing for a fighter out
   of health, with +637, +792 bit 11 or character 0x24. */
SFA_FUNC(08872080, fighter_fill_gauge_700) {
    gaddr f = ARG(0), hit = ARG(1), other = *W(0x09358410u + 24);
    if (S16(f + F_HEALTH) < 0 || S8(f + 637) != 0 || (*W(f + 792) & 0x800) || S8(f + 338) == 0x24) return;
    int8_t add = (int8_t)*B(hit + 12);
    if (S8(f + 588) != 0) add = (int8_t)(add + (add >> 2));
    int8_t kind = S8(other + 810);
    if (kind == 2) add = 20; else if (kind == 3) add = 30;
    int8_t own = S8(f + 810);
    uint8_t limit = *B(f + 701);
    if (own != 7) *B(f + 700) = (uint8_t)(*B(f + 700) + add);
    if (*B(f + 700) < limit) return;
    *B(f + 702) = 1; *B(f + 700) = 0; *B(f + 699) = 0;
    if (own != 8) { *B(f + 701) = (uint8_t)(limit + 5); limit = *B(f + 701); }
    if (limit >= 160) *B(f + 701) = 0xA0;
}

/* ---- 0.77.0 ---- */

/* (fighter): its speeds from the character's table (+708: 16 s16 a character): x and y speed, then x
   and y acceleration (+96 - +108, each << 8), from row 0 / 8 / 12 by what it is doing (a CPU by +497:
   none, 8, or 12 with bit 7; a human by its held direction: none, 12 for forward, 8 for back). ISM -1
   characters 17 and 19 take their x acceleration unshifted. Facing left (+11) turns the x values. */
SFA_FUNC(08862068, fighter_speeds_by_direction) {
    gaddr f = ARG(0);
    int8_t ch = S8(f + 338);
    uint32_t row;
    if (S8(f + 373) != 0) {
        int8_t v = S8(f + 497);
        row = v == 0 ? 0 : (v & 0x80) ? 12 : 8;
    } else {
        uint16_t d = *H(f + 752);
        row = (d & 3) == 0 ? 0 : (d & 2) ? 8 : 12;
    }
    gaddr p = *W(f + 708) + ((uint32_t)((int32_t)ch << 4) + row) * 2u;
    *W(f + 96) = (uint32_t)(int32_t)S16(p) << 8;
    *W(f + 100) = (uint32_t)(int32_t)S16(p + 2) << 8;
    int unshifted = S8(f + F_ISM) == -1 && (ch == 0x11 || ch == 0x13);
    *W(f + 104) = unshifted ? (uint32_t)(int32_t)S16(p + 4) : (uint32_t)(int32_t)S16(p + 4) << 8;
    *W(f + 108) = (uint32_t)(int32_t)S16(p + 6) << 8;
    if (*B(f + F_FACING) != 0) {
        *W(f + 96) = 0u - *W(f + 96);
        *W(f + 104) = 0u - *W(f + 104);
    }
}

/* (fighter): the character's routine (0x08A19040), then three lists of { index, value } pairs ending
   at -1 (routine table + 116, + 112, + 120) written into the word tables 0x08A10040, 0x08A10130 and
   0x08A0FDC8. */
static void write_pairs(gaddr list, gaddr table) {
    for (gaddr e = list; *W(e) != 0xFFFFFFFFu; e += 8) *W(table + *W(e) * 4u) = *W(e + 4);
}
SFA_FUNC(088597F0, fighter_character_values) {
    gaddr f = ARG(0), saved = c->r[16];
    c->r[16] = f;
    gaddr fn = *W(0x08A19040u + ((uint32_t)(int32_t)S8(f + 338) << 2));
    ARG(0) = f; ARG(1) = fn;
    rt_call_indirect(c, fn);
    write_pairs(*W(*W(f + 416) + 116), 0x08A10040u);
    write_pairs(*W(*W(f + 416) + 112), 0x08A10130u);
    write_pairs(*W(*W(f + 416) + 120), 0x08A0FDC8u);
    c->r[16] = saved;
}

/* (fighter): a CPU script picked by the opponent's +307: from the list at routine table + 164 in a
   network battle with +815, else + 56 (shifted by +499); one of 32 random choices (s8) names the script
   in the entry's second list. +511 = the choice, +486 = its first word, +520 where it reads on, +550 /
   +565 / +501 cleared. Answers +520. */
SFA_FUNC(0887B308, fighter_pick_script_by_opponent) {
    gaddr f = ARG(0), opp = *W(f + 92);
    gaddr s[4] = { c->r[16], c->r[17], c->r[18], c->r[19] };
    c->r[16] = f; c->r[17] = opp;
    *B(f + 550) = 0;
    f_088D5E44(c);
    int net = c->r[2] != 0;
    gaddr table = *W(f + 416);
    int by_network = net && S8(f + 815) != 0;
    gaddr lists = *W(table + (by_network ? 164 : 56));
    gaddr choices = *W(lists + *B(opp + 307) * 8u);
    c->r[18] = lists; c->r[19] = choices;
    f_08821368(c);
    uint32_t r = c->r[2] & 0x1F;
    int8_t pick = by_network ? S8(choices + r)
                             : S8(choices + (uint32_t)(int32_t)(int8_t)(r + (uint32_t)(int32_t)S8(f + 499)));
    gaddr p = *W(*W(lists + *B(opp + 307) * 8u + 4) + ((uint32_t)(int32_t)pick << 2));
    *B(f + 511) = (uint8_t)pick;
    *W(f + 520) = p + 2;
    *H(f + 486) = (uint16_t)S16(p);
    *B(f + 565) = 0; *B(f + 501) = 0;
    c->r[16] = s[0]; c->r[17] = s[1]; c->r[18] = s[2]; c->r[19] = s[3];
    RETURN(p + 2);
}

void f_08805310(Cpu *c);   /* does nothing (empty.c) */

/* (fighter, kind, length): for a human fighter (in Training: only the side GAME + 57 names) 0x08805310
   is called with its pad slot (+775), the two bytes for `kind` at 0x08A1BFD8 and the length. Nothing
   for a length of 0. */
SFA_FUNC(0886E3CC, fighter_call_08805310_by_kind) {
    gaddr f = ARG(0);
    uint32_t kind = ARG(1) & 0xFF, length = ARG(2) & 0xFFFF;
    if (length == 0) return;
    int call;
    if (S8(GAME + 114) == 2) call = (S8(GAME + 57) == 1) ? S8(f + 337) == 0 : S8(f + 337) != 0;
    else call = S8(f + 373) == 0;
    if (!call) return;
    gaddr e = 0x08A1BFD8u + kind * 2u;
    ARG(0) = (uint32_t)(int32_t)S8(f + 775) & 0xFF;
    ARG(1) = *B(e);
    ARG(2) = (uint32_t)(int32_t)S8(e + 1);
    ARG(3) = length;
    f_08805310(c);
}

/* ---- 0.78.0 ---- */

/* (fighter): 1 when a CPU fighter may take a chance (list 0x08A228A0) on its opponent: not while
   +550 or +500, the opponent attacking (+536, or +235) without bit 7 of its +307, itself in routine
   1.0 but not at part 5, 7, 8 or 9; never in a network battle with +815 while its script nesting
   (+484) is 2. */
SFA_FUNC(0887B6B8, fighter_cpu_may_chance) {
    gaddr f = ARG(0), opp = *W(f + 92), s16 = c->r[16], s17 = c->r[17];
    uint32_t answer = 0;
    if (S8(f + 550) != 0 || S8(f + 500) != 0) goto done;
    if (*B(opp + 536) == 0 && S8(opp + 235) == 0) goto done;
    if (*B(opp + 307) & 0x80) goto done;
    if (*B(f + 4) != 1 || *B(f + 5) != 0) goto done;
    uint8_t part = *B(f + 6);
    if (part == 5 || part == 7 || part == 8 || part == 9) goto done;
    c->r[16] = f; c->r[17] = 1;
    ARG(0) = f; ARG(1) = 0x08A228A0u; f_08877258(c);
    if (c->r[2] != 0) {
        f_088D5E44(c);
        answer = !(c->r[2] != 0 && S8(f + 815) != 0 && *B(f + 484) == 2 && *B(f + 5) == 0);
    }
    c->r[16] = s16; c->r[17] = s17;
done:
    RETURN(answer);
}

/* ---- 0.79.0 ---- */

void f_0887B648(Cpu *c);   /* fighter_unpack_script_word */
void f_088D7C1C(Cpu *c);   /* game_continuing_match (task/fight.c) */

/* (fighter, bits): a CPU fighter's state from a script word: +497 = bit 0, +290 = bits 0 - 3. With bit
   11 the word is unpacked by 0x0887B648; otherwise +688 = bits 4 - 7, +192 = bits 8 - 9, +193 = bit 10,
   +194 = bits 13 - 15. */
SFA_FUNC(0887B528, fighter_cpu_state_from_word) {
    gaddr f = ARG(0);
    uint32_t v = ARG(1) & 0xFFFF;
    *B(f + 497) = (uint8_t)(v & 1);
    *H(f + 290) = (uint16_t)(v & 0xF);
    if (v & 0x800) {
        ARG(0) = f; ARG(1) = v; f_0887B648(c);
        return;
    }
    *B(f + 688) = (uint8_t)(v & 0xF0);
    *B(f + 192) = (uint8_t)(((v >> 7) & 6) >> 1);
    *B(f + 193) = (uint8_t)(((v >> 9) & 2) >> 1);
    *B(f + 194) = (uint8_t)(((v >> 12) & 0xE) >> 1);
}

/* (out, base, table, n): addresses written out from entry n of a table of offsets (+8 + 4n the offset
   from base, +264 + 4n a count): a count of 0 writes base + the offset; -1 a list of little-endian
   words (read a byte at a time) at that address, each base + 10 × the word, until -1; a count over 0
   that many words, each naming an entry whose word at +12 is added to base. */
static uint32_t le_word(gaddr p) { return *B(p) | (uint32_t)*B(p + 1) << 8 | (uint32_t)*B(p + 2) << 16 | (uint32_t)*B(p + 3) << 24; }
SFA_FUNC(0886E638, unpack_offsets) {
    gaddr out = ARG(0), base = ARG(1), table = ARG(2);
    uint32_t n = ARG(3);
    gaddr e = table + n * 4u, p = base + *W(e + 8);
    int32_t count = (int32_t)*W(e + 264);
    if (count == 0) { *W(out) = p; return; }
    if (count == -1) {
        for (uint32_t w = le_word(p); w != 0xFFFFFFFFu; w = le_word(p)) {
            *W(out) = base + w * 10u;
            p += 4; out += 4;
        }
        return;
    }
    for (int32_t i = 0; i < (int32_t)*W(e + 264); i++, p += 4, out += 4)
        *W(out) = base + *W(table + (n + le_word(p)) * 4u + 12);
}

/* (fighter): the held directions' history moves on (+754 into +756 into +758) and +754 takes the
   held buttons (+752), only the directions and bit 15 when the pad's setting (byte 18 of its 20-byte
   record at 0x08A058A0 by +775; in a continuing match its 208-byte record at 0x09523438; in Training
   the byte at 0x09525D9A for the side GAME + 53 does not name while 0x0950FF64 is set) says so;
   +766 = +764. */
SFA_FUNC(08858D54, fighter_held_history) {
    gaddr f = ARG(0), saved = c->r[16];
    *H(f + 758) = *H(f + 756);
    *H(f + 756) = *H(f + 754);
    int32_t slot;
    uint8_t setting;
    c->r[16] = f;
    if (S8(GAME + 114) == 2) {
        int named = (S8(GAME + 53) & (1 << (S8(f + 337) & 31))) != 0;
        if (!named && *B(0x0950FF64u) != 0) setting = *B(0x09525D9Au);
        else { slot = S8(f + 775); setting = *B(0x08A058A0u + (uint32_t)(slot * 20) + 18); }
    } else {
        f_088D7C1C(c);
        slot = S8(f + 775);
        if (c->r[2] != 0) setting = *B(0x09523438u + (uint32_t)(slot * 208) + 18);
        else setting = *B(0x08A058A0u + (uint32_t)(slot * 20) + 18);
    }
    c->r[16] = saved;
    uint16_t held = *H(f + 752);
    *H(f + 754) = setting != 0 ? (uint16_t)(held & 0x800F) : held;
    *H(f + 766) = *H(f + 764);
}

/* ---- 0.80.0 ---- */

/* (fighter): +771 from the pairs of characters met (for a human against a CPU the list for the human's
   character at 0x08A215A4, the other way round for a CPU against a human: { opponent, n } until bit 7,
   n into 0x08A195D0 or 0x08A195E1), while neither GAME + 74 nor BATTLE + 79 is set and +415 is
   negative; otherwise 1 for BATTLE + 79 of 7 or 10. */
SFA_FUNC(088644F4, fighter_meeting_value) {
    gaddr f = ARG(0), opp = *W(f + 92);
    int8_t state = S8(BATTLE + 79);
    if (!((S8(GAME + 74) | state) == 0 && S8(f + 415) < 0)) {
        if (state == 7 || state == 10) *B(f + 771) = 1;
        return;
    }
    int cpu = S8(f + 373) != 0, opp_cpu = S8(opp + 373) != 0;
    if (cpu == opp_cpu) return;
    gaddr list = *W(0x08A215A4u + ((uint32_t)(int32_t)S8((cpu ? opp : f) + 338) << 2));
    int8_t target = S8((cpu ? f : opp) + 338);
    gaddr values = cpu ? 0x08A195E1u : 0x08A195D0u;
    *B(f + 771) = 0;
    for (gaddr e = list; !(S8(e) & 0x80); e += 2)
        if (S8(e) == target) { *B(f + 771) = (uint8_t)S8(values + (uint32_t)(int32_t)S8(e + 1)); return; }
}

/* (fighter): a human fighter attacks with a punch or kick button (+760 bits 4 / 7) unless BATTLE + 13,
   GAME + 38 or both fighters in step 6: facing its opponent, +193 = kick (bit 4 clear), +192 = down
   held, the hit flags cleared; the opponent's +592 steps on (1 to 2; 3 sets +270 and ends it); for ISM
   -1 a kick with button bit 6 becomes +194 = 2; +270 cleared. +551 and the answer are 1 when it
   attacks. */
SFA_FUNC(0886BE50, fighter_button_attack) {
    gaddr f = ARG(0), opp = *W(f + 92), s[3] = { c->r[16], c->r[17], c->r[18] };
    uint32_t attacked = 0;
    if ((S8(BATTLE + BT_FLAG_13) | S8(GAME + G_HALT_38)) != 0) goto done;
    c->r[29] -= 0x20;
    c->r[16] = f; c->r[17] = opp; c->r[18] = 0;
    c->r[4] = f; f_088632C4(c);
    uint16_t pressed = *H(f + F_PRESSED);
    if (c->r[2] != 0 || (pressed & 0x90) == 0) { c->r[29] += 0x20; goto done; }
    *B(f + F_FACING) = (uint8_t)S8(f + F_OPPONENT_SIDE);
    *B(f + 193) = (pressed & 0x10) ? 0 : 1;
    *B(f + 192) = (*H(f + F_DIRECTIONS) & 4) ? 1 : 0;
    c->r[4] = f; f_0886DC3C(c);
    int8_t m = S8(opp + 592);
    if (m == 1) { *B(opp + 592) = 2; }
    else if (m == 3) { *B(opp + 270) = 1; *B(opp + 592) = 0; }
    if (S8(f + F_ISM) == -1 && S8(f + 193) != 0 && (*H(f + F_PRESSED) & 0x40)) { *B(f + 193) = 0; *B(f + 194) = 2; }
    *B(f + 270) = 0;
    attacked = 1;
    c->r[29] += 0x20;
done:
    *B(f + 551) = (uint8_t)attacked;
    c->r[16] = s[0]; c->r[17] = s[1]; c->r[18] = s[2];
    RETURN(attacked);
}

/* (fighter, script): a script's routine 1.5: +482 = 3, +4 = 1, +6 = 5, +5 / +7 / +123 cleared, +235 =
   1, facing the opponent, the hit flags cleared; with a command (+488) +483 / +498 = 1 (+498 left 0 for
   ISM -1 characters 17 and 19), else 0; the next word into +490 and the state from it (0x0887B528).
   Answers the word after it. */
SFA_FUNC(08878798, fighter_script_routine_1_5) {
    gaddr f = ARG(0), p = ARG(1), s[3] = { c->r[16], c->r[17], c->r[18] };
    int command = S8(f + 488) != 0;
    int8_t side = S8(f + F_OPPONENT_SIDE);
    c->r[16] = p; c->r[17] = f; c->r[18] = p + 2;
    *B(f + 482) = 3; *B(f + 483) = (uint8_t)command;
    *B(f + 4) = 1; *B(f + 6) = 5; *B(f + 7) = 0; *B(f + 5) = 0;
    *B(f + 498) = (uint8_t)command; *B(f + 235) = 1;
    *B(f + F_FACING) = (uint8_t)side; *B(f + 123) = 0;
    ARG(0) = f; f_0886DC3C(c);
    if (command && S8(f + F_ISM) == -1) {
        int8_t ch = S8(f + 338);
        if (ch == 0x11 || ch == 0x13) *B(f + 498) = 0;
    }
    *H(f + 490) = (uint16_t)S16(p);
    ARG(0) = f; ARG(1) = *H(f + 490); f_0887B528(c);
    c->r[16] = s[0]; c->r[17] = s[1]; c->r[18] = s[2];
    RETURN(p + 2);
}

/* ---- 0.81.0 ---- */

/* (fighter, v, mask): for each of the fighter's eight slots (+1150, s16 each) named by the mask, its
   number less 15 picks an 8-byte entry of the character's first table (0x08A1B3F8; under 24, below its
   count at 0x08A1B4A0) or second (0x08A1B4F4, less 24 again; count 0x08A1B59C); an entry whose up to
   three s16 after its first (until -1) include v answers its first u16. Otherwise 0. */
SFA_FUNC(08867A60, fighter_find_in_slots) {
    gaddr f = ARG(0);
    uint32_t v = ARG(1), mask = ARG(2) & 0xFF;
    int32_t ch = S8(f + 338);
    gaddr first = *W(0x08A1B3F8u + (uint32_t)(ch << 2)), second = *W(0x08A1B4F4u + (uint32_t)(ch << 2));
    int32_t count1 = *H(0x08A1B4A0u + (uint32_t)(ch * 2)) & 0xFF, count2 = *H(0x08A1B59Cu + (uint32_t)(ch * 2)) & 0xFF;
    for (uint32_t i = 0; i < 8; i++) {
        if ((mask & (1u << i)) == 0) continue;
        int32_t k = (int32_t)(((uint32_t)S16(f + 1150 + i * 2) - 15) & 0xFFFF);
        gaddr e;
        if (k < 24) { if (k >= count1) continue; e = first + (uint32_t)k * 8u; }
        else { k = (k - 24) & 0xFFFF; if (k >= count2) continue; e = second + (uint32_t)k * 8u; }
        for (int j = 0; j < 3; j++) {
            int16_t h = S16(e + 2 + (uint32_t)j * 2);
            if (h == -1) break;
            if ((uint32_t)(int32_t)h == v) { RETURN(*H(e)); return; }
        }
    }
    RETURN(0);
}

void f_088D5E44(Cpu *c);   /* game_network_battle (task/fight.c) */

/* (fighter): its place at the start: facing and opponent side (+11 / +697) 1 for the first of a pair
   (+121 clear), else 0; turned round in the layouts 2 and 3 when GAME + 57 bit 0 is clear, or in a
   network battle; at x 0x280 (+16 / +20 cleared), y 0x28 (+132 too), moved back 0x60 (0x4A for the
   fighter on the side GAME + 57 names in layout 3, 0x40 for the third in layouts 1 and 2), towards
   the way it faces. */
SFA_FUNC(08864BC8, fighter_start_place) {
    gaddr f = ARG(0), s[4] = { c->r[16], c->r[17], c->r[18], c->r[19] };
    c->r[16] = f; c->r[17] = 0xFFFFFFA0u; c->r[18] = 3; c->r[19] = BATTLE;
    uint8_t first = S8(f + 121) == 0;
    *B(f + F_FACING) = first; *B(f + F_OPPONENT_SIDE) = first;
    int turn = 0, zero20 = 1;
    if (S16(BATTLE + BT_LAYOUT) >= 2) {
        if ((S8(GAME + 57) & 1) == 0) turn = 1;
        else { f_088D5E44(c); turn = c->r[2] != 0; }
    }
    if (turn) {
        *B(f + F_FACING) = (uint8_t)(*B(f + F_FACING) ^ 1);
        *B(f + F_OPPONENT_SIDE) = (uint8_t)(S8(f + F_OPPONENT_SIDE) ^ 1);
    }
    if (zero20) *H(f + 20) = 0;
    *H(f + 16) = 0; *H(f + 18) = 0x280; *H(f + 132) = 0x28; *H(f + 22) = 0x28;
    int16_t layout = S16(BATTLE + BT_LAYOUT);
    int16_t off = -0x60;
    int8_t side = S8(f + F_SIDE);
    if (layout == 3) { if ((S8(GAME + 57) & 1) ? side == 1 : side == 0) off = -0x4A; }
    else if (layout == 1) { if (side == 2) off = -0x40; }
    else if (layout == 2) { if (side == 3) off = -0x40; }
    if (*B(f + F_FACING) == 0) off = (int16_t)-off;
    *H(f + 18) = (uint16_t)(S16(f + 18) + off);
    c->r[16] = s[0]; c->r[17] = s[1]; c->r[18] = s[2]; c->r[19] = s[3];
}

/* ---- 0.83.0 ---- */

void f_08877F44(Cpu *c);   /* fighter_to_routine_1 (hit.c) */
void f_088772C0(Cpu *c);   /* fighter_run_484 (object/runners.c) */
void f_088347B4(Cpu *c);   /* fighter_set_412 */

/* (fighter): +696 cleared, +117 = 7 with +588, else 8. */
SFA_FUNC(0887192C, fighter_117_by_588) {
    gaddr f = ARG(0);
    *B(f + 696) = 0;
    *B(f + 117) = S8(f + 588) != 0 ? 7 : 8;
}

/* (fighter, a): +506 = 1, +482 cleared, +483 = 8, then to routine 1 (with a, 8). */
SFA_FUNC(08877C30, fighter_506_then_routine_1) {
    gaddr f = ARG(0);
    *H(f + 506) = 1; *B(f + 482) = 0; *B(f + 483) = 8;
    ARG(0) = f; ARG(2) = 8; f_08877F44(c);
}

/* (fighter): the script nesting (+484) = 3, +480 - +483 cleared, then run by +484. */
SFA_FUNC(0887BB6C, fighter_nest_3_and_run) {
    gaddr f = ARG(0);
    *B(f + 484) = 3; *B(f + 483) = 0; *B(f + 482) = 0; *B(f + 481) = 0; *B(f + 480) = 0;
    ARG(0) = f; f_088772C0(c);
}

/* (record): +340 on; +460 / +341 / +452 / +346 / +348 / +350 cleared. */
SFA_FUNC(08891FE8, record_340_on) {
    gaddr r = ARG(0);
    *B(r + 340) = (uint8_t)(S8(r + 340) + 1);
    *B(r + 460) = 0; *W(r + 452) = 0;
    *H(r + 350) = 0; *H(r + 348) = 0; *H(r + 346) = 0;
    *B(r + 341) = 0;
}

/* (?, ?, fighter): +341 on, +347 = 0x5A, +412 set to 10 (0x088347B4). */
SFA_FUNC(088344B4, fighter_341_on_412_10) {
    gaddr f = ARG(2);
    *B(f + 341) = (uint8_t)(S8(f + 341) + 1);
    *B(f + 347) = 0x5A;
    ARG(0) = f; ARG(1) = 0xA; f_088347B4(c);
}

/* ---- the fighter's step each frame -------------------------------------------------------------- */

void rt_call_indirect(Cpu *c, uint32_t addr);
void f_088619EC(Cpu *c); void f_088772C0(Cpu *c); void f_08862DF8(Cpu *c);

#define F_HIT_STOP     127           /* s8: frames of hit-stop left */
#define F_IS_CPU_373   373
#define F_SUPER_553    553
#define F_CHARACTER_338 338
#define F_SPECIAL_236  236
#define F_DATA_416     416           /* its data: +140 a hook for character 4 */
#define STEPS_BY_PART  0x08A19118u   /* a step for each part (+6) */
#define CPU_STEPS      0x08A17FA0u   /* the computer's step for each sub-state (+5) */

/* Run `step` with the fighter (the step is handed its own address too, as the PSP code does). */
static void run_fighter_step(Cpu *c, gaddr fighter, uint32_t step) { ARG(0) = fighter; ARG(1) = step; rt_call_indirect(c, step); }

/* (fighter): its step each frame. In hit-stop it counts down and 0x088619EC runs (character 4 also
   runs its own hook). Otherwise the computer, outside a super while the fight runs, first goes through
   0x088772C0 (not in special 6 of characters 6 / 0xF / 0x14), and in state 1 / 2 then takes the
   computer's step; else the step for its part. Then 0x08862DF8. */
SFA_FUNC(08859C58, fighter_step) {
    gaddr fighter = ARG(0);
    int32_t hit_stop = S8(fighter + F_HIT_STOP);
    if (hit_stop != 0) {
        *B(fighter + F_HIT_STOP) = (uint8_t)(hit_stop - 1);
        f_088619EC(c);
        if (S8(fighter + F_CHARACTER_338) == 4) run_fighter_step(c, fighter, *W(*W(*W(fighter + F_DATA_416) + 140)));
    } else {
        if (S8(fighter + F_IS_CPU_373) != 0 && S8(fighter + F_SUPER_553) == 0
            && (S8(BATTLE + BT_FLAG_14) | S8(BATTLE + BT_FLAG_13) | S8(GAME + G_HALT_38)) == 0) {
            int32_t who = S8(fighter + F_CHARACTER_338);
            int in_special_6 = *B(fighter + 4) == 1 && *B(fighter + 5) == 0 && *B(fighter + 6) == 7
                            && (who == 6 || who == 0x14 || who == 0xF) && S8(fighter + F_SPECIAL_236) == 6;
            if (!in_special_6) {
                ARG(0) = fighter; f_088772C0(c);
                if (*B(fighter + 4) == 1 && *B(fighter + 5) == 2) {
                    run_fighter_step(c, fighter, *W(CPU_STEPS + ((uint32_t)*B(fighter + 5) << 2)));
                    return;
                }
            }
        }
        run_fighter_step(c, fighter, *W(STEPS_BY_PART + ((uint32_t)*B(fighter + 6) << 2)));
    }
    ARG(0) = fighter; f_08862DF8(c);
}

/* ---- a character's lists unpacked from its data ---- */

#define F_ROUTINES     416           /* its routine table: +192 the offsets table, +196 the data */
#define LISTS          21

/* The routine table's lists, entry by entry (unpack_offsets) from its data by `numbers`; the first
   four lists' places kept at +0 - +12, the fifth's at +0x9C8 (three times, its place at +20), and
   +0x9F0 / +0x9FC's at +28 / +36. */
static void unpack_lists(Cpu *c, gaddr routines, const uint16_t *places, const int8_t *numbers) {
    for (int i = 0; i < LISTS; i++) {
        ARG(0) = routines + places[i]; ARG(1) = *W(routines + 196); ARG(2) = *W(routines + 192);
        ARG(3) = (uint32_t)(int32_t)numbers[i];
        f_0886E638(c);
    }
    for (int k = 0; k < 3; k++) *W(routines + 2504 + 4 * k) = routines + 0x9D4;
    *W(routines + 20) = routines + 0x9C8;
    *W(routines) = routines + 0xC8; *W(routines + 4) = routines + 0x308;
    *W(routines + 8) = routines + 0x548; *W(routines + 12) = routines + 0x788;
    *W(routines + 28) = routines + 0x9F0; *W(routines + 36) = routines + 0x9FC;
}

/* (fighter, -, numbers): the character's lists by the 21 numbers given. */
SFA_FUNC(0886EB48, fighter_unpack_lists) {
    static const uint16_t PLACES[LISTS] = { 0xC8, 0x308, 0x548, 0x788, 0x9D4, 0x9D8, 0x9DC, 0x9E0, 0x9E4,
        0x9E8, 0x9EC, 0x9F0, 0x9FC, 0x10, 0x18, 0x20, 0x28, 0x2C, 0x80, 0x84, 0x88 };
    gaddr routines = *W(ARG(0) + F_ROUTINES), given = ARG(2);
    int8_t numbers[LISTS];
    for (int i = 0; i < LISTS; i++) numbers[i] = S8(given + (uint32_t)i);
    unpack_lists(c, routines, PLACES, numbers);
}

/* (fighter): the same with fixed numbers; +0x84 twice and +0x88 not, as the PSP code has it. */
SFA_FUNC(08988FAC, fighter_unpack_lists_fixed) {
    static const uint16_t PLACES[LISTS] = { 0xC8, 0x308, 0x548, 0x788, 0x9D4, 0x9D8, 0x9DC, 0x9E0, 0x9E4,
        0x9E8, 0x9EC, 0x9F0, 0x9FC, 0x10, 0x18, 0x20, 0x28, 0x2C, 0x80, 0x84, 0x84 };
    static const int8_t NUMBERS[LISTS] = { 1, 2, 3, 4, 6, 7, 8, 9, 0xA, 0xE, 0xF, 0x11, 0x18, 5, 0x10, 0x14,
        0x15, 0x16, 0x17, 0x17, 0x17 };
    unpack_lists(c, *W(ARG(0) + F_ROUTINES), PLACES, NUMBERS);
}

#include "../select/slot_tables.h"

/* ---- small fighter steps: copies, pairs, layout records, CPU starts, strength and tables ---- */

#define LAYOUT_RECORD_OF 0x08A22DC0u  /* s8 by line-up * 4 + slot */
#define LAYOUT_RECORDS 0x09523CA8u
#define LAYOUT_RECORD_SIZE 0x480
#define ROUTINES_8     0x08A8B6A8u   /* 39 words */
#define CPU_78_MASKS   0x08A9D5DCu   /* u16 by level */
#define FLIP_STEPS     0x08A4991Cu

void f_0886B468(Cpu *c);   /* (fighter): the battle record (+136 or +140) */
void f_0886DC3C(Cpu *c);   /* (fighter): +644 cleared */
void f_08836E60(Cpu *c);   /* (n): added to 0x09524 */
void f_0896A6C4(Cpu *c);   /* (fighter, n) */
void f_08821368(Cpu *c);   /* (): a random number */

/* (object, source): the next step (+4); +24, +12 - +14, +86 and +164 copied from the source, +3 from its
   character (+338); +78 cleared. */
SFA_FUNC(08908C84, copy_from_fighter) {
    gaddr o = ARG(0), s = ARG(1);
    *B(o + 4) = (uint8_t)(*B(o + 4) + 1);
    *H(o + 24) = *H(s + 24);
    *B(o + 3) = *B(s + 338);
    *B(o + 12) = *B(s + 12);
    *B(o + 13) = *B(s + 13);
    *B(o + 78) = 0;
    *B(o + 14) = *B(s + 14);
    *H(o + 86) = *H(s + 86);
    *W(o + 164) = *W(s + 164);
}

/* (fighter or record, a, b): a and b to fighter 1 when +337 has bit 1; else a = fighter 3 and b =
   fighter 4 (fighter 3 when fighter 4's +810 is 4). */
SFA_FUNC(088633BC, pair_for_side) {
    gaddr a = ARG(1), b = ARG(2);
    if (S8(ARG(0) + F_SIDE) & 2) { *W(b) = fighter_at(0); *W(a) = fighter_at(0); return; }
    *W(a) = fighter_at(2);
    *W(b) = S8(fighter_at(3) + 810) != 4 ? fighter_at(3) : fighter_at(2);
}

/* (fighter): +7 = 3 when it or its opponent (+92) is the CPU (+373) and the opponent is character 11;
   else the next part (+7). */
SFA_FUNC(08905718, part_3_against_11) {
    gaddr f = ARG(0), opp = *W(f + F_OPPONENT);
    if ((S8(f + 373) | S8(opp + 373)) != 0 && S8(opp + 338) == 11) { *B(f + 7) = 3; return; }
    *B(f + 7) = (uint8_t)(*B(f + 7) + 1);
}

/* (fighter): its layout record for this line-up and its slot (+78). */
SFA_FUNC(0887CA88, fighter_layout_record) {
    gaddr f = ARG(0);
    int32_t n = S8(LAYOUT_RECORD_OF + (uint32_t)((int32_t)S16(BATTLE + BT_LAYOUT) * 4 + S8(f + 78)));
    RETURN(LAYOUT_RECORDS + (uint32_t)n * LAYOUT_RECORD_SIZE);
}

/* (fighter): +0 = 1, +1 / +2 cleared, the CPU (+373) on; +420 = 0x90, +422 cleared; outside mode 16
   +376 = (ISM +386 + 1) * 2. */
SFA_FUNC(08824114, fighter_cpu_start) {
    gaddr f = ARG(0);
    *B(f) = 1;
    *B(f + 2) = 0; *B(f + 1) = 0;
    *B(f + 373) = 1;
    if (S8(GAME + 114) != 16) *B(f + 376) = (uint8_t)((S8(f + 386) + 1) << 1);
    *H(f + 420) = 0x90;
    *H(f + 422) = 0;
}

/* (fighter, flag): unless flag, the battle record's (battle_136_or_140) +356 = 2; then +696 / +270
   cleared, +81 from +564, and +644 cleared (fighter_clear_644). */
SFA_FUNC(0886C040, fighter_reset_81) {
    gaddr f = ARG(0);
    if (ARG(1) == 0) {
        ARG(0) = f; f_0886B468(c);
        *B(c->r[2] + 356) = 2;
    }
    *B(f + 696) = 0;
    *B(f + 81) = *B(f + 564);
    *B(f + 270) = 0;
    ARG(0) = f; f_0886DC3C(c);
}

/* (fighter): +502 = 1; a human's button strength (+194) * 2 + 2 added (add_to_09524) unless GAME +57 is 3. */
SFA_FUNC(088370D8, fighter_add_strength) {
    gaddr f = ARG(0);
    *B(f + 502) = 1;
    if (S8(GAME + 57) != 3 && S8(f + 373) == 0) {
        ARG(0) = (uint32_t)(int32_t)(int16_t)(S8(f + 194) * 2 + 2);
        f_08836E60(c);
    }
}

/* (object, other): the other's +260 = 14 when the object's +7 is 10, else 12; +311 = 2, +312 = 8. */
SFA_FUNC(088EF8C8, set_260_by_7) {
    gaddr p = ARG(1);
    *B(p + 260) = *B(ARG(0) + 7) == 10 ? 0xE : 0xC;
    *B(p + 311) = 2;
    *B(p + 312) = 8;
}

/* (fighter): +171 cleared, +12 = -1, its routine table (+416) copied from the 39 words of table 8,
   +164 = 1, then 0x0896A6C4 with 0x18. */
SFA_FUNC(0896688C, fighter_table_from_8B6A8) {
    gaddr f = ARG(0);
    *B(f + 171) = 0;
    *B(f + 12) = 0xFF;
    gaddr d = *W(f + 416), s = ROUTINES_8;
    for (uint32_t i = 0; i < 0x27; i++) *W(d + i * 4) = *W(s + i * 4);
    ARG(2) = s + 0x27 * 4; ARG(3) = 0x27; c->r[8] = 0;
    *W(f + 164) = 1;
    ARG(1) = 0x18;
    f_0896A6C4(c);
}

/* (fighter): for the CPU (+373), +78 = -1 when a random one of the sixteen bits of its level's (+375)
   mask is set. */
SFA_FUNC(089A3F24, cpu_random_78) {
    gaddr f = ARG(0);
    if (S8(f + 373) != 0) {
        uint32_t mask = *H(CPU_78_MASKS + (uint32_t)(int32_t)S8(f + 375) * 2);
        f_08821368(c);
        if (mask & (1u << (c->r[2] & 0xF))) *B(f + 78) = 0xFF;
    }
}

/* (fighter): from type 3 (+3) up, +349 flips between 0 and 1 and +13 = +349 + +350; then its step by
   +5. */
SFA_FUNC(088FBFD4, flip_349_then_step) {
    gaddr f = ARG(0);
    if (!(*B(f + 3) < 3)) {
        *B(f + 349) = (uint8_t)(S8(f + 349) ^ 1);
        *B(f + 13) = (uint8_t)(S8(f + 349) + S8(f + 350));
    }
    run_step(c, *B(f + 5), FLIP_STEPS, 5, 0x088FC028u);
}

/* ---- more small fighter steps: targets, tables, holds, pairs and strength ---- */

void f_08821424(Cpu *c);   /* object_draw_if_on_screen */
void f_08821368(Cpu *c);   /* game_random */
void f_0887684C(Cpu *c);   /* fighter_set_frame */
void f_088768F0(Cpu *c);   /* fighter_next_frame */
void f_0886EB48(Cpu *c);   /* fighter_unpack_lists */
void f_0886DC3C(Cpu *c);   /* fighter_clear_644 */

/* (fighter, a, b): its target (+92) the nearer of a and b with health left (+112), looked at again
   every 30 frames (60 for the second side, +337 bit 1; always 30 in mode 13) by +574, or at once when
   one of them is out; a +135 set keeps to a unless a's +135 is clear. Two fighters at step 9 (+5) start
   the count over. */
SFA_FUNC(088594D0, fighter_pick_target) {
    gaddr f = ARG(0), a = ARG(1), b = ARG(2);
    if (S8(f + 135) != 0) {
        ARG(3) = (uint32_t)(int32_t)S8(a + 135);
        *W(f + 92) = ARG(3) == 0 ? b : a;
        return;
    }
    if (*B(a + 5) == 9 && *B(b + 5) == 9) *B(f + 574) = 0;
    if (!(S16(a + 112) < 0) && !(S16(b + 112) < 0)) {
        int32_t n = S8(f + 574);
        if (n != 0) { *B(f + 574) = (uint8_t)(n - 1); return; }
    }
    int16_t x = S16(f + 18);
    uint8_t wait = 0x1E;
    if (S8(GAME + 114) != 13 && (S8(f + 337) & 2)) wait = 0x3C;
    *B(f + 574) = wait;
    int16_t da = (int16_t)(S16(a + 18) - x), db = (int16_t)(S16(b + 18) - x);
    int16_t ada = da < 0 ? (int16_t)-da : da, adb = db < 0 ? (int16_t)-db : db;
    c->r[10] = (uint32_t)(int32_t)adb; 
    if (!(S16(a + 112) < 0)) {
        *W(f + 92) = a;
        if (!(adb < ada)) return;
    }
    if (S16(b + 112) < 0) return;
    *W(f + 92) = b;
}

/* (record): the fighter ahead: in round kind 3 (+42) the one with more +348, then more +346 (fighter 1
   on a tie); else fighter 1 for odd kinds, fighter 2 for even. */
SFA_FUNC(0882B4E4, fighter_ahead) {
    int32_t kind = S8(ARG(0) + 42);
    if (kind != 3) {
        ARG(0) = (uint32_t)kind & 1;
        RETURN(ARG(0) ? fighter_at(0) : fighter_at(1));
        return;
    }
    int32_t w1 = *H(fighter_at(0) + 348), w2 = *H(fighter_at(1) + 348);
    RETURN(fighter_at(0));
    if (w2 < w1) { return; }
    if (w1 < w2) { RETURN(fighter_at(1)); return; }
    int32_t p1 = *H(fighter_at(0) + 346), p2 = *H(fighter_at(1) + 346);
    if (p1 < p2) RETURN(fighter_at(1));
}

/* (fighter): +692 a random one of the bytes at 0x08A85E90: of the first 16 below 128 health (+112), of
   the second 16 from 128, of the third 16 whenever the layout (BATTLE +56) is not 0. */
SFA_FUNC(089610E4, random_692_by_health) {
    gaddr f = ARG(0);
    f_08821368(c);
    uint32_t i = c->r[2] & 0xF;
    ARG(1) = (uint32_t)(int32_t)S16(BATTLE + 56);
    if (ARG(1) != 0) i = (i + 0x20) & 0xFF;
    else if (!(S16(f + 112) < 128)) i = (i + 0x10) & 0xFF;
    ARG(0) = *B(0x08A85E90u + i);
    *B(f + 692) = (uint8_t)ARG(0);
}

/* +171 cleared, +12 = -1, the 39 words at `src` copied to the routine table (+416), its lists unpacked
   (fighter_unpack_lists with n and `lists`), +164 = 1. */
static void fighter_table_from(Cpu *c, gaddr src, uint32_t n, gaddr lists) {
    gaddr f = ARG(0);
    *B(f + 171) = 0;
    *B(f + 12) = 0xFF;
    gaddr d = *W(f + 416);
    for (uint32_t i = 0; i < 0x27; i++) *W(d + i * 4) = *W(src + i * 4);
    ARG(3) = 0;
    ARG(0) = f; ARG(1) = n; ARG(2) = lists;
    f_0886EB48(c);
    ARG(0) = 1;
    *W(f + 164) = 1;
}

SFA_FUNC(0895BEEC, fighter_table_from_858C4) { fighter_table_from(c, 0x08A858C4u, 0x16, 0x08A85960u); }

SFA_FUNC(089A2778, fighter_table_from_9D3B8) { fighter_table_from(c, 0x08A9D3B8u, 0x22, 0x08A9D454u); }

/* (object): the first time (+5 from 0) the owner's (+88) +228 cleared and frame 6; after that the next
   frame, back to step 3 once +75 is negative; drawn if on screen. */
SFA_FUNC(088F1624, frames_until_75) {
    gaddr o = ARG(0);
    gaddr owner = *W(o + 88);
    ARG(1) = owner;
    if (*B(o + 5) == 0) {
        *B(o + 5) = 1;
        *W(owner + 228) = 0;
        ARG(0) = o; ARG(1) = 6;
        f_0887684C(c);
    } else {
        if (S8(o + 75) < 0) { *B(o + 4) = 3; *B(o + 5) = 0; *B(o + 6) = 0; *B(o + 7) = 0; }
        ARG(0) = o; f_088768F0(c);
    }
    ARG(0) = o; f_08821424(c);
}

/* (record, -, fighter): unless the record's +43 / +40 / +72, when its side's bits 4 - 9 at 0x08E75BAC
   (0x08E75BD8 for the second side, +337) are up, the fighter's +348 counts down: +346 = 0x7F and
   +350 = 1 while it lasts, +346 = 1 and +350 cleared at 0. */
SFA_FUNC(08834298, fighter_hold_348) {
    gaddr r = ARG(0), f = ARG(2);
    if (S8(r + 43) != 0 || S8(r + 40) != 0) return;
    if (S8(r + 72) != 0) return;
    ARG(3) = (uint32_t)(int32_t)S8(f + 337);
    uint32_t bits = (ARG(3) == 0 ? *W(0x08E75BA0u + 12) : *W(0x08E75BA0u + 56)) & 0xFFFF;
    ARG(0) = bits & 0x3F0;
    if (ARG(0) == 0) return;
    uint32_t n = *H(f + 348);
    if (n == 0) { *H(f + 350) = 0; *H(f + 346) = 1; return; }
    *H(f + 348) = (uint16_t)(n - 1);
    *H(f + 350) = 1;
    *H(f + 346) = 0x7F;
}

/* (object, a, b): both fighter 3 for the second side (+337 bit 1 clear); else a = fighter 1 and b =
   fighter 2, but while GAME +137 is set a fighter at step 1 / part 6 stands for both. */
SFA_FUNC(0886346C, pair_for_side_2) {
    gaddr a = ARG(1), b = ARG(2);
    if ((S8(ARG(0) + 337) & 2) == 0) { *W(b) = fighter_at(2); *W(a) = fighter_at(2); ARG(0) = fighter_at(2); return; }
    *W(a) = fighter_at(0); *W(b) = fighter_at(1);
    ARG(0) = (uint32_t)(int32_t)S8(GAME + 137);
    if (ARG(0) == 0) return;
    ARG(0) = 1;
    if (*B(fighter_at(0) + 4) == 1 && *B(fighter_at(0) + 5) == 6) { *W(b) = fighter_at(0); return; }
    ARG(2) = *B(fighter_at(1) + 4);
    if (ARG(2) != 1) return;
    ARG(0) = *B(fighter_at(1) + 5); 
    if (ARG(0) != 6) return;
    *W(a) = fighter_at(1);
}

/* (fighter, kick): its button strength (+194, also +552) from the punch (or kick) buttons pressed or
   released: the heavy one gives 2 from +366 = 144, 1 from 96, else 0; the medium one 1 from 96, else 0;
   none 0. Then +644 cleared (fighter_clear_644). */
SFA_FUNC(0886D34C, fighter_strength_by_366) {
    gaddr f = ARG(0);
    uint32_t b = (*H(f + 760) | *H(f + 762)) & 0xFFFF;
    c->r[8] = ARG(1);
    uint32_t heavy = ARG(1) == 0 ? b & 0x40 : b & 0x200, mid = ARG(1) == 0 ? b & 0x20 : b & 0x100;
    int32_t m = S16(f + 366);
    uint32_t s = 0;
    if (heavy) s = !(m < 144) ? 2 : !(m < 96) ? 1 : 0;
    else if (mid) s = !(m < 96) ? 1 : 0;
    ARG(1) = s;
    *B(f + 194) = (uint8_t)s;
    *B(f + 552) = (uint8_t)s;
    f_0886DC3C(c);
}

/* (fighter): +696 = 0 and its step by +7 from 0x08A9D4BC when +192 is clear; else +696 = 1 and from
   0x08A9D4CC with +193, 0x08A9D4C4 without. */
SFA_FUNC(089A2AF0, step_by_192_193) {
    gaddr f = ARG(0);
    uint32_t s = *B(f + 7);
    if (S8(f + 192) == 0) { *B(f + 696) = 0; run_step(c, s, 0x08A9D4BCu, 5, 0x089A2B24u); }
    else {
        *B(f + 696) = 1;
        ARG(3) = (uint32_t)(int32_t)S8(f + 193);
        if (ARG(3) != 0) run_step(c, s, 0x08A9D4CCu, 5, 0x089A2B7Cu);
        else run_step(c, s, 0x08A9D4C4u, 5, 0x089A2B58u);
    }
}

/* (object): the first time (+5 from 0) frame 16 for types (+3) 1 and 4, else 15; after that the next
   frame, back to step 3 once +75 is negative; drawn if on screen. */
SFA_FUNC(088FC37C, frames_by_type) {
    gaddr o = ARG(0);
    if (*B(o + 5) == 0) {
        *B(o + 5) = 1;
        uint32_t t = *B(o + 3);
        ARG(2) = t == 1 ? 1 : 4;
        ARG(0) = o; ARG(1) = (t == 1 || t == 4) ? 0x10 : 0xF;
        f_0887684C(c);
    } else {
        if (S8(o + 75) < 0) { *B(o + 4) = 3; *B(o + 5) = 0; *B(o + 6) = 0; *B(o + 7) = 0; }
        ARG(0) = o; f_088768F0(c);
    }
    ARG(0) = o; f_08821424(c);
}

/* ---- a fighter's start in the round ---- */

#define ENTRY_STEPS        0x08A21C4Cu   /* by the player's +13 */
#define ENTRY_STEPS_MOVING 0x08A21D0Cu   /* the same with +702 or in the air */

void f_0887335C(Cpu *c);   /* (fighter) */
void f_08872174(Cpu *c);   /* (battle object, fighter, player) */
void f_08872080(Cpu *c);   /* (fighter, player) */
void f_08871358(Cpu *c);   /* (fighter, player): down from the start */

/* (battle object, fighter, player): a fighter's start: its entry wait (0xC; with the battle object's +80,
   0x18 for +637, else 0xC / 0x12 / 0x18 by the player's +19; a CPU adds half its level), +592 2 -> 3;
   then with no health left its own start, else its entry step by the player's +13. The steps read the
   player, the fighter and the battle object from s0 - s2. */
SFA_FUNC(088711F0, fighter_start) {
    gaddr o = ARG(0), f = ARG(1), p = ARG(2);
    ARG(0) = f; f_0887335C(c);
    *B(f + 539) = 1;
    uint8_t wait;
    if (S8(o + 80) == 0) wait = 0xC;
    else if (S8(f + 637) != 0) wait = 0x18;
    else { uint8_t q = *B(p + 19); wait = q == 0 ? 0xC : q == 1 ? 0x12 : 0x18; }
    *B(f + 586) = wait;
    ARG(0) = o; ARG(1) = f; ARG(2) = p; f_08872174(c);
    if (S8(f + 373) != 0) *B(f + 586) = (uint8_t)(S8(f + 586) + ((S8(f + 375) >> 1) & 0xF));
    ARG(0) = f; ARG(1) = p; f_08872080(c);
    if (S8(f + 592) == 2) *B(f + 592) = 3;
    if (S16(f + 112) < 0) { ARG(0) = f; ARG(1) = p; f_08871358(c); return; }
    int moving = S8(f + 702) != 0 || S8(f + 73) != 0;
    gaddr step = *W((moving ? ENTRY_STEPS_MOVING : ENTRY_STEPS) + ((uint32_t)*B(p + 13) << 2));
    uint32_t back = c->r[31], s16 = c->r[16], s17 = c->r[17], s18 = c->r[18];
    c->r[16] = p; c->r[17] = f; c->r[18] = o;
    ARG(0) = f; ARG(1) = p; ARG(2) = step;
    rt_call_indirect(c, step);
    c->r[16] = s16; c->r[17] = s17; c->r[18] = s18; c->r[31] = back;
}


void f_0886163C(Cpu *c);
void f_08861724(Cpu *c);
void f_08864740(Cpu *c);
void f_08877F44(Cpu *c);
void f_0887A10C(Cpu *c);
void f_0887BBC8(Cpu *c);

/* (fighter): its +7 one up, +82 = time and +1 = 1, then f on (fighter, arg) (0x20 frame); `a2` is
   what the original leaves in a2 for the call (the time, or the 1). */
static void step_up_timed_then(Cpu *c, uint32_t time, uint32_t a2, GuestFn f, uint32_t arg, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 7) + 1u;
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    *H(ARG(0) + 82) = (uint16_t)time;
    *B(ARG(0) + 1) = 1;
    c->r[6] = a2;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = arg;
    c->r[31] = back; f(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* The end of a routine (its return address at +16 of a 0x20 frame): the fighter's +698, +541 and
   +239 cleared, its +11 set from +697 (left in a1), then 0x08864740 on it. */
SFA_FUNC(08861138, tail_fighter_clear_then_08864740) {
    gaddr f = ARG(0);
    *B(f + 698) = 0;
    ARG(1) = (uint32_t)S8(f + 697);
    *B(f + 541) = 0;
    *B(f + 239) = 0;
    *B(f + 11) = (uint8_t)ARG(1);
    f_08864740(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): +117 becomes 0x20 and +698 1, +73 is cleared, +22 takes +132. */
SFA_FUNC(08871A10, fighter_set_117_698) {
    gaddr f = ARG(0);
    ARG(2) = (uint32_t)S16(f + 132);
    *B(f + 117) = 0x20;
    *B(f + 73) = 0;
    *H(f + 22) = (uint16_t)ARG(2);
    *B(f + 698) = 1;
}

/* (fighter): +123 and +482 cleared, +483 = 5, then 0x08877F44 on it (0x20 frame). */
SFA_FUNC(08877E64, fighter_482_483_then_7f44) {
    c->r[29] -= 0x20;
    *B(ARG(0) + 123) = 0;
    ARG(2) = 5;
    *B(ARG(0) + 482) = 0;
    *W(c->r[29] + 16) = c->r[31];
    *B(ARG(0) + 483) = 5;
    f_08877F44(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): 0x0887BBC8's answer, or 0 when its owner's (+92) +543 is set (0x20 frame). */
SFA_FUNC(0887BB9C, bbc8_unless_owner_543) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(*W(ARG(0) + 92) + 543);
    *W(c->r[29] + 16) = c->r[31];
    c->r[2] = 0;
    if (ARG(1) == 0) { f_0887BBC8(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter, list): +506 takes the list's first half-word (a1 left past it), +482 cleared, +483 = 8,
   then 0x08877F44 (0x20 frame). */
SFA_FUNC(08877C5C, fighter_506_from_list_then_7f44) {
    c->r[29] -= 0x20;
    ARG(2) = (uint32_t)S16(ARG(1));
    *H(ARG(0) + 506) = (uint16_t)ARG(2);
    ARG(1) += 2;
    ARG(2) = 8;
    *B(ARG(0) + 482) = 0;
    *W(c->r[29] + 16) = c->r[31];
    *B(ARG(0) + 483) = 8;
    f_08877F44(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(0885F890, step_up_60_then_6163c) { step_up_timed_then(c, 0x3C, 0x3C, f_0886163C, 0, 0x0885F8BCu); }

SFA_FUNC(0885F988, step_up_30_then_61724_1b) { step_up_timed_then(c, 0x1E, 0x1E, f_08861724, 0x1B, 0x0885F9B4u); }

SFA_FUNC(0885FC74, step_up_30_then_61724_1a) { step_up_timed_then(c, 0x1E, 1, f_08861724, 0x1A, 0x0885FCA0u); }

/* (fighter, n): unless its owner's (+92) +599 is set, 0x0887A10C (fighter, n) (0x20 frame; n left in
   v0 and a0). */
SFA_FUNC(08877F08, a10c_unless_owner_599) {
    c->r[29] -= 0x20;
    ARG(2) = *W(ARG(0) + 92);
    c->r[2] = ARG(1);
    ARG(2) = (uint32_t)S8(ARG(2) + 599);
    ARG(1) = ARG(0);
    *W(c->r[29] + 16) = c->r[31];
    ARG(0) = c->r[2];
    if (ARG(2) == 0) {
        ARG(2) = ARG(0);
        ARG(0) = ARG(1);
        ARG(1) = ARG(2);
        f_0887A10C(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}



void f_08821368(Cpu *c);
void f_08861848(Cpu *c);
void f_0886469C(Cpu *c);

/* (fighter): its +692 becomes the signed byte the low four bits of 0x08821368's answer pick in
   `table` (0x10 frame, s0 at +0). Several tables. */
static void fighter_692_from_s8(Cpu *c, gaddr table, uint32_t back) {
    c->r[29] -= 0x10;
    *W(c->r[29]) = c->r[16];
    *W(c->r[29] + 4) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = back; f_08821368(c);
    c->r[5] = table;
    ARG(0) = (uint32_t)S8((c->r[2] & 0xF) + table);
    *B(c->r[16] + 692) = (uint8_t)ARG(0);
    c->r[16] = *W(c->r[29]); c->r[31] = *W(c->r[29] + 4);
    c->r[29] += 0x10;
}

/* (fighter): 0x0886469C when the half-word at 0x08E75916 is 2, else 0x08861848 (0x20 frame). */
static void by_5916_is_2(Cpu *c, uint32_t back_go, uint32_t back_469c) {
    c->r[29] -= 0x20;
    c->r[6] = *H(0x08E75910u + 6);
    c->r[5] = 2;
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[6] != 2) { c->r[31] = back_go; f_08861848(c); }
    else { c->r[31] = back_469c; f_0886469C(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): its +82 count one down: 0x0886469C when it reaches zero, else 0x08861848 (0x20 frame). */
static void count_82_469c_or_go(Cpu *c, uint32_t back_go, uint32_t back_469c) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S16(ARG(0) + 82) - 1u;
    c->r[7] = c->r[6] << 16;
    c->r[5] = (uint32_t)((int32_t)c->r[7] >> 16);
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = (uint16_t)c->r[6];
    if (c->r[5] != 0) { c->r[31] = back_go; f_08861848(c); }
    else { c->r[31] = back_469c; f_0886469C(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(089A2824, fighter_692_from_d488) { fighter_692_from_s8(c, 0x08A9D488u, 0x089A2838u); }

SFA_FUNC(0885F90C, by_5916_is_2_a) { by_5916_is_2(c, 0x0885F934u, 0x0885F948u); }

SFA_FUNC(0885FA64, by_5916_is_2_b) { by_5916_is_2(c, 0x0885FA8Cu, 0x0885FAA0u); }

SFA_FUNC(0885FBF8, by_5916_is_2_c) { by_5916_is_2(c, 0x0885FC20u, 0x0885FC34u); }

SFA_FUNC(0885FCF0, by_5916_is_2_d) { by_5916_is_2(c, 0x0885FD18u, 0x0885FD2Cu); }

SFA_FUNC(0886056C, by_5916_is_2_e) { by_5916_is_2(c, 0x08860594u, 0x088605A8u); }

SFA_FUNC(08860C08, by_5916_is_2_f) { by_5916_is_2(c, 0x08860C30u, 0x08860C44u); }

SFA_FUNC(08860D74, by_5916_is_2_g) { by_5916_is_2(c, 0x08860D9Cu, 0x08860DB0u); }

SFA_FUNC(0885FEC4, count_82_469c_or_go_a) { count_82_469c_or_go(c, 0x0885FEECu, 0x0885FF00u); }

SFA_FUNC(0886018C, count_82_469c_or_go_b) { count_82_469c_or_go(c, 0x088601B4u, 0x088601C8u); }

SFA_FUNC(088602F0, count_82_469c_or_go_c) { count_82_469c_or_go(c, 0x08860318u, 0x0886032Cu); }

SFA_FUNC(08860454, count_82_469c_or_go_d) { count_82_469c_or_go(c, 0x0886047Cu, 0x08860490u); }

SFA_FUNC(08860A80, count_82_469c_or_go_e) { count_82_469c_or_go(c, 0x08860AA8u, 0x08860ABCu); }

SFA_FUNC(08860ED0, count_82_469c_or_go_f) { count_82_469c_or_go(c, 0x08860EF8u, 0x08860F0Cu); }



void f_0886163C(Cpu *c);
void f_08861724(Cpu *c);
void f_08861848(Cpu *c);

static void frame_out(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

/* (fighter): when bit 7 of its +75 is set, +372 cleared, +7 one up and f (fighter, k); else 0x08861848 (0x20 frame). */
static void up_372_by_bit7(Cpu *c, uint32_t k, GuestFn f, uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] &= 0x80;
    if (c->r[5] == 0) { c->r[31] = b2; f_08861848(c); frame_out(c); return; }
    c->r[5] = *B(ARG(0) + 7);
    *B(ARG(0) + 372) = 0;
    c->r[5] += 1;
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    c->r[5] = k;
    c->r[31] = b1; f(c);
    frame_out(c);
}

/* (fighter): when the half-word at 0x08E75916 is 2, +7 one up and +82 = 60; then 0x08861848 (0x20 frame). */
static void up_60_if_5916_is_2(Cpu *c, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[6] = *H(0x08E75916u);
    c->r[5] = 2;
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[6] == c->r[5]) {
        c->r[5] = *B(ARG(0) + 7) + 1u;
        c->r[6] = 0x3C;
        *B(ARG(0) + 7) = (uint8_t)c->r[5];
        *H(ARG(0) + 82) = 0x3C;
    }
    c->r[31] = back; f_08861848(c);
    frame_out(c);
}

/* (fighter): when bit 7 of its +75 is set, its +7 one up and 0x0886163C (fighter, 0); else
 * 0x08861848 (0x20 frame). */
SFA_FUNC(08860D28, step_by_75_high) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) &= 0x80;
    if (ARG(1) == 0) { f_08861848(c); frame_out(c); return; }
    ARG(2) = *B(ARG(0) + 7) + 1u;
    ARG(1) = 0;
    *B(ARG(0) + 7) = (uint8_t)ARG(2);
    f_0886163C(c);
    frame_out(c);
}

SFA_FUNC(0885FA14, up_372_by_bit7_a) { up_372_by_bit7(c, 0, f_0886163C, 0x0885FA44u, 0x0885FA58u); }

SFA_FUNC(0885FBA8, up_372_by_bit7_b) { up_372_by_bit7(c, 0, f_0886163C, 0x0885FBD8u, 0x0885FBECu); }

SFA_FUNC(0885FE1C, up_372_by_bit7_c) { up_372_by_bit7(c, 0x1A, f_08861724, 0x0885FE4Cu, 0x0885FE60u); }

/* (fighter): when the half-word at 0x08E75916 is 2, +7 one up and 0x08861724 (fighter, 0x19); else
 * 0x08861848 (0x20 frame). */
SFA_FUNC(0885FFE0, up_19_if_5916_is_2) {
    c->r[29] -= 0x20;
    ARG(2) = *H(0x08E75916u);
    ARG(1) = 2;
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(2) != ARG(1)) { f_08861848(c); frame_out(c); return; }
    ARG(2) = *B(ARG(0) + 7) + 1u;
    ARG(1) = 0x19;
    *B(ARG(0) + 7) = (uint8_t)ARG(2);
    f_08861724(c);
    frame_out(c);
}

SFA_FUNC(08860144, up_60_if_5916_a) { up_60_if_5916_is_2(c, 0x08860180u); }

SFA_FUNC(088602A8, up_60_if_5916_b) { up_60_if_5916_is_2(c, 0x088602E4u); }

SFA_FUNC(0886040C, up_60_if_5916_c) { up_60_if_5916_is_2(c, 0x08860448u); }

SFA_FUNC(08860690, up_60_if_5916_d) { up_60_if_5916_is_2(c, 0x088606CCu); }

SFA_FUNC(08860A38, up_60_if_5916_e) { up_60_if_5916_is_2(c, 0x08860A74u); }

SFA_FUNC(08860E88, up_60_if_5916_f) { up_60_if_5916_is_2(c, 0x08860EC4u); }

/* (fighter): its count at +82 one down; when out, +6, +7 and +771 cleared (nothing called), else
 * 0x08861848 (0x20 frame). */
SFA_FUNC(088606D8, count_82_then_restart) {
    c->r[29] -= 0x20;
    ARG(2) = (uint32_t)S16(ARG(0) + 82) - 1;
    ARG(3) = ARG(2) << 16;
    ARG(1) = (uint32_t)((int32_t)ARG(3) >> 16);
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = (uint16_t)ARG(2);
    if (ARG(1) != 0) { f_08861848(c); frame_out(c); return; }
    *B(ARG(0) + 6) = 0;
    *B(ARG(0) + 7) = 0;
    *B(ARG(0) + 771) = 0;
    frame_out(c);
}

/* (fighter): +82 one down; when its low byte runs out, +6 = 1 and the low byte set to 1; then
 * 0x08861848 (0x20 frame). */
SFA_FUNC(0886118C, count_82_low_byte) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S16(ARG(0) + 82) - 1;
    *H(ARG(0) + 82) = (uint16_t)ARG(1);
    ARG(1) = (uint32_t)S16(ARG(0) + 82);
    *W(c->r[29] + 16) = c->r[31];
    ARG(2) = ARG(1) & 0xFF;
    int running = ARG(2) != 0;
    ARG(2) = 1;
    if (!running) {
        ARG(1) = (ARG(1) & 0xFF00) | 1;
        *B(ARG(0) + 6) = 1;
        *H(ARG(0) + 82) = (uint16_t)ARG(1);
    }
    f_08861848(c);
    frame_out(c);
}



void f_0886163C(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861724(Cpu *c);
void f_08861848(Cpu *c);

static void frame_out_tails444(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

/* (fighter): its count at +82 one down; while running 0x08861848, when out +7 one up and
 * 0x08861724 (fighter, 0x19) (0x20 frame). */
static void count_82_or_up_19(Cpu *c, uint32_t b_up, uint32_t b_run) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S16(ARG(0) + 82) - 1;
    c->r[7] = c->r[6] << 16;
    c->r[5] = (uint32_t)((int32_t)c->r[7] >> 16);
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = (uint16_t)c->r[6];
    if (c->r[5] != 0) { c->r[31] = b_run; f_08861848(c); frame_out_tails444(c); return; }
    c->r[6] = *B(ARG(0) + 7) + 1u;
    c->r[5] = 0x19;
    *B(ARG(0) + 7) = (uint8_t)c->r[6];
    c->r[31] = b_up; f_08861724(c);
    frame_out_tails444(c);
}

SFA_FUNC(0885F9C0, count_82_or_up_19_a) { count_82_or_up_19(c, 0x0885FA08u, 0x0885F9E8u); }

SFA_FUNC(0885FDC8, count_82_or_up_19_b) { count_82_or_up_19(c, 0x0885FE10u, 0x0885FDF0u); }

/* (fighter): unless the round's byte +151 (0x092E12BF) is clear, +7 one up and 0x088616EC (fighter, 0);
 * else 0x08861848 (0x20 frame). */
SFA_FUNC(08860CD4, up_if_round_151) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(0x092E1228u + 151);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = ARG(1) < 1u;
    if ((int32_t)ARG(1) > 0) { f_08861848(c); frame_out_tails444(c); return; }
    ARG(2) = *B(ARG(0) + 7) + 1u;
    ARG(1) = 0;
    *B(ARG(0) + 7) = (uint8_t)ARG(2);
    f_088616EC(c);
    frame_out_tails444(c);
}

/* (fighter): when the half-word at 0x08E75916 is 2, +7 one up, +82 = 60 and 0x0886163C (fighter, 0);
 * else 0x08861848 (0x20 frame). */
SFA_FUNC(0885FE6C, up_60_163c_if_5916) {
    c->r[29] -= 0x20;
    ARG(2) = *H(0x08E75916u);
    ARG(1) = 2;
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(2) != ARG(1)) { f_08861848(c); frame_out_tails444(c); return; }
    ARG(1) = *B(ARG(0) + 7) + 1u;
    ARG(2) = 0x3C;
    *B(ARG(0) + 7) = (uint8_t)ARG(1);
    *H(ARG(0) + 82) = 0x3C;
    ARG(1) = 0;
    f_0886163C(c);
    frame_out_tails444(c);
}



void f_0886163C(Cpu *c);

static void frame_out_tails445(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

/* (fighter): +7 one up, +1 = 1, +82 = 60, then 0x0886163C (fighter, 0x36 for move 12, 0x23 for move
 * 0x1D, else 0) (0x20 frame). */
SFA_FUNC(088604D0, up_163c_by_move) {
    c->r[29] -= 0x20;
    ARG(1) = *B(ARG(0) + 7) + 1u;
    ARG(2) = 1;
    *B(ARG(0) + 7) = (uint8_t)ARG(1);
    ARG(1) = 0x3C;
    *B(ARG(0) + 1) = 1;
    *H(ARG(0) + 82) = 0x3C;
    ARG(1) = (uint32_t)S8(ARG(0) + 338);
    ARG(3) = 0xC;
    *W(c->r[29] + 16) = c->r[31];
    ARG(2) = 0x36;
    if (ARG(1) != ARG(3)) {
        ARG(2) = 0;
        ARG(3) = 0x1D;
        if (ARG(1) == ARG(3)) ARG(2) = 0x23;
    }
    ARG(1) = ARG(2);
    f_0886163C(c);
    frame_out_tails445(c);
}

/* (fighter, *a, *b): for the second side both get the second fighter (0x092E4338); else *a the third
 * (0x092E47D0) and *b the fourth (0x092E4C68), or the third when the fourth's +810 is 4. */
SFA_FUNC(08863414, partners_by_side) {
    ARG(0) = (uint32_t)S8(ARG(0) + 337) & 2;
    int first = ARG(0) == 0;
    ARG(0) = ARG(1);
    if (!first) {
        ARG(0) = 0x092E4338u;
        *W(ARG(2)) = ARG(0);
        *W(ARG(1)) = ARG(0);
        return;
    }
    ARG(1) = 0x092E47D0u;
    *W(ARG(0)) = ARG(1);
    ARG(0) = 0x092E4C68u;
    c->r[8] = (uint32_t)S8(0x092E4C68u + 810);
    ARG(3) = 4;
    *W(ARG(2)) = c->r[8] != ARG(3) ? ARG(0) : ARG(1);
}



void f_08828C04(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_088619EC(Cpu *c);
void f_0887199C(Cpu *c);
void f_0887A10C(Cpu *c);

static void frame_out_tails447(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }
static void frame_s0_out(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter, x): 0x0887199C (fighter, x) unless its +599 is set; else +117 = 0x1E, +73 cleared, y (+22)
 * its floor (+132) and +698 = 1 (0x20 frame). */
SFA_FUNC(088719B0, f199c_unless_599_land) {
    c->r[29] -= 0x20;
    ARG(2) = ARG(1);
    ARG(3) = (uint32_t)S8(ARG(0) + 599);
    ARG(1) = ARG(0);
    *W(c->r[29] + 16) = c->r[31];
    ARG(0) = ARG(2);
    if (ARG(3) == 0) {
        ARG(2) = ARG(0);
        ARG(0) = ARG(1);
        ARG(1) = ARG(2);
        f_0887199C(c);
        frame_out_tails447(c);
        return;
    }
    ARG(0) = 0x1E;
    ARG(2) = (uint32_t)S16(ARG(1) + 132);
    *B(ARG(1) + 117) = 0x1E;
    *B(ARG(1) + 73) = 0;
    ARG(0) = 1;
    *H(ARG(1) + 22) = (uint16_t)ARG(2);
    *B(ARG(1) + 698) = 1;
    frame_out_tails447(c);
}

/* (fighter, rec): +490 and +506 from the rec's first two half-words; 0x0887A10C (fighter, rec + 4)
 * while +490 is below +508, else +482 cleared and +483 = 0xC (0x20 frame). */
SFA_FUNC(08877D00, a10c_while_490_below_508) {
    c->r[29] -= 0x20;
    ARG(2) = (uint32_t)S16(ARG(1));
    ARG(1) += 2;
    *H(ARG(0) + 490) = (uint16_t)ARG(2);
    ARG(3) = (uint32_t)S16(ARG(1));
    c->r[8] = (uint32_t)S16(ARG(0) + 508);
    ARG(2) -= c->r[8];
    c->r[2] = ARG(1) + 2;
    ARG(2) = (uint32_t)((int32_t)(ARG(2) << 16) >> 16);
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 506) = (uint16_t)ARG(3);
    if ((int32_t)ARG(2) < 0) { ARG(1) = c->r[2]; f_0887A10C(c); frame_out_tails447(c); return; }
    ARG(1) = 0xC;
    *B(ARG(0) + 482) = 0;
    *B(ARG(0) + 483) = 0xC;
    frame_out_tails447(c);
}

/* (fighter): y (+22) 4 up; while it is still past its floor (+132), 0x08861848; else +7 one up, y
 * +20 the floor and 0x088616EC (fighter, 0) (0x20 frame). */
SFA_FUNC(0885FB40, rise_4_until_floor) {
    c->r[29] -= 0x20;
    ARG(2) = (uint32_t)S16(ARG(0) + 22);
    ARG(1) = (uint32_t)S16(ARG(0) + 132);
    ARG(2) -= 4;
    ARG(3) = ARG(2) << 16;
    *H(ARG(0) + 22) = (uint16_t)ARG(2);
    ARG(2) = (uint32_t)((int32_t)ARG(3) >> 16);
    ARG(2) = (int32_t)ARG(1) < (int32_t)ARG(2);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(2) != 0) { f_08861848(c); frame_out_tails447(c); return; }
    ARG(2) = *B(ARG(0) + 7);
    ARG(1) <<= 16;
    ARG(2) += 1;
    *B(ARG(0) + 7) = (uint8_t)ARG(2);
    *W(ARG(0) + 20) = ARG(1);
    ARG(1) = 0; f_088616EC(c);
    frame_out_tails447(c);
}

/* (fighter): while its count at +127 is set, 0x088619EC and one down; else the handler the table at
 * 0x08A19588 holds for its +6, called; then 0x08828C04 (0x20 frame). */
SFA_FUNC(088615D4, count_127_or_step_6_9588) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 127);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (ARG(1) != 0) {
        ARG(0) = c->r[16]; f_088619EC(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 127) - 1;
        *B(c->r[16] + 127) = (uint8_t)ARG(0);
    } else {
        ARG(0) = *B(c->r[16] + 6);
        ARG(1) = 0x08A19588u;
        ARG(1) = *W((ARG(0) << 2) + ARG(1));
        ARG(0) = c->r[16]; rt_call_indirect(c, ARG(1));
    }
    ARG(0) = c->r[16]; f_08828C04(c);
    frame_s0_out(c);
}

/* (fighter, rec): when the rec's first half-word is below +375, the bits of its second cleared from
 * +544; then 0x0887A10C (fighter, rec + 4) (0x20 frame). */
SFA_FUNC(0887A018, clear_544_bits_a10c) {
    c->r[29] -= 0x20;
    ARG(2) = ARG(1) + 2;
    ARG(3) = (uint32_t)S16(ARG(2));
    c->r[8] = ARG(2) + 2;
    ARG(3) ^= 0xFFFF;
    ARG(1) = (uint32_t)S16(ARG(1));
    ARG(2) = ARG(3) << 16;
    ARG(3) = (uint32_t)S8(ARG(0) + 375);
    ARG(3) = (int32_t)ARG(1) < (int32_t)ARG(3);
    ARG(2) = (uint32_t)((int32_t)ARG(2) >> 16);
    ARG(1) = ARG(0);
    *W(c->r[29] + 16) = c->r[31];
    ARG(0) = c->r[8];
    if (ARG(3) != 0) {
        ARG(3) = (uint32_t)S16(ARG(1) + 544);
        ARG(2) = ARG(3) & ARG(2);
        *H(ARG(1) + 544) = (uint16_t)ARG(2);
    }
    ARG(2) = ARG(0);
    ARG(0) = ARG(1);
    ARG(1) = ARG(2);
    f_0887A10C(c);
    frame_out_tails447(c);
}

/* The end of a set-up with the fighter in s0 (s0..s2 kept at 0.., 0x10 frame): +511 = bit 0 of s2, the
 * list the pair of words at s1 holds for it read: +486 its first half-word, +512 and +532 the rest;
 * +565 and +501 cleared. */
SFA_FUNC(0887B250, tail_list_by_s2_bit0) {
    ARG(0) = 0;
    ARG(1) = c->r[18] & 1;
    if (ARG(1) != 0) ARG(0) = 1;
    ARG(1) = ARG(0) << 2;
    c->r[17] += ARG(1);
    c->r[17] = *W(c->r[17]);
    *B(c->r[16] + 511) = (uint8_t)ARG(0);
    c->r[2] = c->r[17] + 2;
    ARG(0) = (uint32_t)S16(c->r[17]);
    *W(c->r[16] + 512) = c->r[2];
    *H(c->r[16] + 486) = (uint16_t)ARG(0);
    *W(c->r[16] + 532) = c->r[2];
    *B(c->r[16] + 565) = 0;
    *B(c->r[16] + 501) = 0;
    c->r[16] = *W(c->r[29]);
    c->r[17] = *W(c->r[29] + 4);
    c->r[18] = *W(c->r[29] + 8);
    c->r[31] = *W(c->r[29] + 12);
    c->r[29] += 0x10;
}



void f_0886163C(Cpu *c);
void f_08861848(Cpu *c);
void f_08862004(Cpu *c);
void f_0887C614(Cpu *c);

static void frame_s0_out_tails450(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x08862004; when it says so, +7 one up, it lands (y +20 its floor +132; +100, +108, +73
 * cleared), 0x0887C614 and 0x0886163C (fighter, 0x11); else 0x08861848 (0x20 frame). */
SFA_FUNC(088608AC, f2004_land_stop_c614_163c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08862004(c);
    if (c->r[2] == 0) { ARG(0) = c->r[16]; f_08861848(c); frame_s0_out_tails450(c); return; }
    ARG(0) = *B(c->r[16] + 7);
    ARG(1) = (uint32_t)S16(c->r[16] + 132);
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = ARG(1) << 16;
    *W(c->r[16] + 20) = ARG(0);
    *W(c->r[16] + 100) = 0;
    *W(c->r[16] + 108) = 0;
    *B(c->r[16] + 73) = 0;
    ARG(0) = c->r[16]; f_0887C614(c);
    ARG(0) = c->r[16]; ARG(1) = 0x11; f_0886163C(c);
    frame_s0_out_tails450(c);
}

/* (fighter): v0 = 1 when its +508 is at most +495 and its height over its owner (+22 against the
 * owner's +92 +22) is within the band of +494 either side; else 0. */
SFA_FUNC(08876B7C, in_reach_by_494_495) {
    ARG(1) = (uint32_t)S8(ARG(0) + 495) & 0xFFFF;
    ARG(2) = (uint32_t)S16(ARG(0) + 508);
    ARG(1) = (int32_t)ARG(1) < (int32_t)ARG(2);
    if (ARG(1) != 0) { c->r[2] = 0; return; }
    ARG(1) = (uint32_t)S8(ARG(0) + 494);
    ARG(2) = *W(ARG(0) + 92);
    ARG(0) = (uint32_t)S16(ARG(0) + 22);
    ARG(2) = (uint32_t)S16(ARG(2) + 22);
    ARG(1) &= 0xFFFF;
    ARG(0) = (ARG(0) - ARG(2)) & 0xFFFF;
    ARG(0) = (ARG(0) + ARG(1)) & 0xFFFF;
    ARG(1) = (ARG(1) << 1) & 0xFFFF;
    c->r[2] = ((int32_t)ARG(1) < (int32_t)ARG(0)) ^ 1;
}



void f_0886163C(Cpu *c);
void f_08861848(Cpu *c);

static void frame_out_tails452(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

/* (fighter): 0x08861848 while the byte at 0x092E124C or 0x092E1244 is set; else +7 one up, +82 = 60,
 * +78 cleared and 0x0886163C (fighter, the byte for its +692 at 0x08A9D4A4) (0x20 frame). */
SFA_FUNC(089A28C4, unless_round_flags_163c_by_692_b) {
    c->r[29] -= 0x20;
    ARG(1) = 0x092E1228u;
    ARG(2) = (uint32_t)S8(ARG(1) + 36);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(2) == 0) {
        ARG(1) = (uint32_t)S8(ARG(1) + 28);
        if (ARG(1) == 0) {
            ARG(1) = *B(ARG(0) + 7);
            ARG(2) = 0x3C;
            ARG(1) += 1;
            *B(ARG(0) + 7) = (uint8_t)ARG(1);
            ARG(1) = (uint32_t)S8(ARG(0) + 692);
            *H(ARG(0) + 82) = 0x3C;
            ARG(2) = 0x08A9D4A4u;
            *B(ARG(0) + 78) = 0;
            ARG(1) += ARG(2);
            ARG(1) = *B(ARG(1)); f_0886163C(c);
            frame_out_tails452(c);
            return;
        }
    }
    f_08861848(c);
    frame_out_tails452(c);
}


void f_0886163C(Cpu *c);
void f_08861848(Cpu *c);
void f_08862004(Cpu *c);
void f_0887A10C(Cpu *c);

static void frame_out_tails453(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails453(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x08862004; when it says so and the fighter is falling (+100 below zero), it lands (y +20
 * its floor +132; +73, +235, +768, +773, +282 cleared), 0x0886163C (fighter, 0x11) and +6 one up;
 * otherwise 0x08861848 (0x20 frame). */
SFA_FUNC(08861284, f2004_land_163c_11_up_6) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08862004(c);
    if (c->r[2] != 0) {
        ARG(0) = *W(c->r[16] + 100);
        if ((int32_t)ARG(0) < 0) {
            ARG(0) = (uint32_t)S16(c->r[16] + 132);
            *B(c->r[16] + 73) = 0;
            ARG(0) <<= 16;
            *W(c->r[16] + 20) = ARG(0);
            *B(c->r[16] + 235) = 0;
            *B(c->r[16] + 768) = 0;
            *B(c->r[16] + 773) = 0;
            *B(c->r[16] + 282) = 0;
            ARG(0) = c->r[16]; ARG(1) = 0x11; f_0886163C(c);
            ARG(0) = *B(c->r[16] + 6) + 1u;
            *B(c->r[16] + 6) = (uint8_t)ARG(0);
            frame_s0_out_tails453(c);
            return;
        }
    }
    ARG(0) = c->r[16]; f_08861848(c);
    frame_s0_out_tails453(c);
}

/* (fighter, list): +490 and +506 from the list's first two half-words; when +490 is below its +508, +482
 * cleared, +483 = 11 and steps 1, 0, 0, 0; else 0x0887A10C (fighter, the list past them) (0x20
 * frame). */
SFA_FUNC(08877C8C, take_490_506_or_a10c) {
    c->r[29] -= 0x20;
    ARG(2) = (uint32_t)S16(ARG(1));
    ARG(1) += 2;
    *H(ARG(0) + 490) = (uint16_t)ARG(2);
    ARG(3) = (uint32_t)S16(ARG(1));
    c->r[8] = (uint32_t)S16(ARG(0) + 508);
    ARG(2) = (uint32_t)(int32_t)(int16_t)(ARG(2) - c->r[8]);
    c->r[2] = ARG(1) + 2;
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 506) = (uint16_t)ARG(3);
    if ((int32_t)ARG(2) < 0) {
        ARG(1) = 0xB;
        *B(ARG(0) + 482) = 0;
        ARG(2) = 1;
        *B(ARG(0) + 483) = 0xB;
        *B(ARG(0) + 4) = 1;
        *B(ARG(0) + 7) = 0;
        *B(ARG(0) + 6) = 0;
        *B(ARG(0) + 5) = 0;
        frame_out_tails453(c);
        return;
    }
    ARG(1) = c->r[2]; f_0887A10C(c);
    frame_out_tails453(c);
}



void f_08876BE4(Cpu *c);
void f_0887A10C(Cpu *c);

static void tail_s0_s1(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter, list): when 0x08876BE4 (fighter, list) says so, +482 = 6, +483 = 1, steps 1, 0, 6, 4 and v0
 * the list; else 0x0887A10C (fighter, list) (s0, s1 kept, 0x20 frame). */
SFA_FUNC(08877E8C, by_6be4_steps_or_a10c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = ARG(0);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(1); f_08876BE4(c);
    int yes = c->r[2] != 0;
    ARG(0) = 6;
    if (!yes) {
        ARG(0) = c->r[17]; ARG(1) = c->r[16]; f_0887A10C(c);
        tail_s0_s1(c);
        return;
    }
    ARG(1) = 1;
    *B(c->r[17] + 482) = 6;
    *B(c->r[17] + 483) = 1;
    *B(c->r[17] + 4) = 1;
    *B(c->r[17] + 5) = 0;
    ARG(1) = 4;
    *B(c->r[17] + 6) = 6;
    *B(c->r[17] + 7) = 4;
    c->r[2] = c->r[16];
    tail_s0_s1(c);
}



void f_08821368(Cpu *c);

/* The end of a routine with s0..s2 kept in a 0x10 frame (s0 a fighter, s1 a pair of tables, s2 a
 * choice): pair 0 or 1 by bit 0 of s2 (kept at +511), then a random entry (0x08821368, low 5 bits) of
 * its first table picks a list from the second: +516 the list past its first half-word, +486 that
 * half-word; +565 and +501 cleared. */
SFA_FUNC(0887C2F0, tail_pick_list_by_random) {
    ARG(0) = 0;
    ARG(1) = c->r[18] & 1;
    if (ARG(1) != 0) ARG(0) = 1;
    ARG(1) = ARG(0) << 3;
    c->r[17] += ARG(1);
    *B(c->r[16] + 511) = (uint8_t)ARG(0);
    c->r[18] = *W(c->r[17]);
    c->r[17] = *W(c->r[17] + 4); f_08821368(c);
    ARG(0) = c->r[2] & 0x1F;
    ARG(0) = c->r[18] + ARG(0);
    ARG(0) = (uint32_t)S8(ARG(0)) << 2;
    ARG(0) = c->r[17] + ARG(0);
    ARG(0) = *W(ARG(0));
    c->r[2] = ARG(0) + 2;
    ARG(0) = (uint32_t)S16(ARG(0));
    *W(c->r[16] + 516) = c->r[2];
    *H(c->r[16] + 486) = (uint16_t)ARG(0);
    *B(c->r[16] + 565) = 0;
    *B(c->r[16] + 501) = 0;
    c->r[16] = *W(c->r[29]);
    c->r[17] = *W(c->r[29] + 4);
    c->r[18] = *W(c->r[29] + 8);
    c->r[31] = *W(c->r[29] + 12);
    c->r[29] += 0x10;
}



void f_0886163C(Cpu *c);
void f_08861848(Cpu *c);
void f_08862004(Cpu *c);

static void frame_out_tails458(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails458(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): x (+16) by +96; once it is within 0x60 of the edge it faces (x +18 against 0x280), +372
 * cleared, +7 one up and 0x0886163C (fighter, 0); else 0x08861848 (0x20 frame). */
SFA_FUNC(08860B80, slide_to_edge_163c_0) {
    c->r[29] -= 0x20;
    ARG(1) = *W(ARG(0) + 16);
    ARG(2) = *W(ARG(0) + 96);
    ARG(3) = *B(ARG(0) + 11);
    ARG(1) += ARG(2);
    *W(ARG(0) + 16) = ARG(1);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = (uint32_t)S16(ARG(0) + 18);
    if (ARG(3) != 0) {
        ARG(2) = 0x280;
        ARG(1) = (uint32_t)(int32_t)(int16_t)(ARG(2) - ARG(1));
    } else {
        ARG(1) = (uint32_t)(int32_t)(int16_t)(ARG(1) - 0x280);
    }
    ARG(1) = (int32_t)ARG(1) < 97;
    if (ARG(1) == 0) { f_08861848(c); frame_out_tails458(c); return; }
    ARG(1) = *B(ARG(0) + 7);
    *B(ARG(0) + 372) = 0;
    ARG(1) += 1;
    *B(ARG(0) + 7) = (uint8_t)ARG(1);
    ARG(1) = 0; f_0886163C(c);
    frame_out_tails458(c);
}

/* (fighter): 0x08862004; when it says so and the fighter is falling (+100 below zero), it lands (y +20
 * its floor +132; +73, +235, +768, +773, +591, +573 cleared), 0x0886163C (fighter, 0x11), steps 1, 0,
 * 1, 0 and +502 cleared; otherwise 0x08861848 (0x20 frame). */
SFA_FUNC(08861548, f2004_land_163c_11_steps) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08862004(c);
    if (c->r[2] != 0) {
        ARG(0) = *W(c->r[16] + 100);
        if ((int32_t)ARG(0) < 0) {
            ARG(0) = (uint32_t)S16(c->r[16] + 132);
            *B(c->r[16] + 73) = 0;
            ARG(0) <<= 16;
            *W(c->r[16] + 20) = ARG(0);
            *B(c->r[16] + 235) = 0;
            *B(c->r[16] + 768) = 0;
            *B(c->r[16] + 773) = 0;
            *B(c->r[16] + 591) = 0;
            *B(c->r[16] + 573) = 0;
            ARG(0) = c->r[16]; ARG(1) = 0x11; f_0886163C(c);
            ARG(0) = 1;
            *B(c->r[16] + 4) = 1;
            *B(c->r[16] + 5) = 0;
            *B(c->r[16] + 6) = 1;
            *B(c->r[16] + 7) = 0;
            *B(c->r[16] + 502) = 0;
            frame_s0_out_tails458(c);
            return;
        }
    }
    ARG(0) = c->r[16]; f_08861848(c);
    frame_s0_out_tails458(c);
}



void f_0886163C(Cpu *c);

static void frame_s0_out_tails459(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): +7 one up, +1 = 1, 0x0886163C (fighter, 2), its speeds set (+96 0x2E000 its way, +11; the
 * rest cleared) and x (+18) 0x80 back from the way it faces (s0 kept, 0x20 frame). */
SFA_FUNC(08860AFC, start_163c_2_push_back) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7) + 1u;
    ARG(1) = 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 1) = 1;
    ARG(0) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    ARG(1) = 2; f_0886163C(c);
    ARG(0) = 0x2E000;
    *W(c->r[16] + 96) = 0x2E000;
    *W(c->r[16] + 108) = 0;
    *W(c->r[16] + 100) = 0;
    ARG(1) = *B(c->r[16] + 11);
    *W(c->r[16] + 104) = 0;
    ARG(0) = (uint32_t)S16(c->r[16] + 18);
    if (ARG(1) != 0) {
        ARG(0) -= 0x80;
        *H(c->r[16] + 18) = (uint16_t)ARG(0);
    } else {
        ARG(1) = 0 - *W(c->r[16] + 96);
        ARG(0) += 0x80;
        *W(c->r[16] + 96) = ARG(1);
        *H(c->r[16] + 18) = (uint16_t)ARG(0);
    }
    frame_s0_out_tails459(c);
}



void f_08862F28(Cpu *c);

/* The end of a routine with s0..s2 kept in a 0x20 frame (s0 a fighter, s1 the other, s2 a width): the
 * overlap a0 + 2 * (a1 + s2) - 0x180; when it is not below zero, x (+18) = a2 - it, +238 = 2 and
 * 0x08862F28 (s0, s1, it); then when +238 is set, bit 7 of its +73 is set and +592 is clear, +592 = 1. */
SFA_FUNC(08862E98, tail_push_apart_2f28_592) {
    ARG(1) <<= 1;
    ARG(3) = c->r[18] << 1;
    ARG(1) += ARG(3);
    ARG(0) = ARG(1) + ARG(0);
    ARG(0) = (uint32_t)(int32_t)(int16_t)ARG(0);
    ARG(0) -= 0x180;
    ARG(0) = (uint32_t)(int32_t)(int16_t)ARG(0);
    ARG(3) = ARG(0);
    if ((int32_t)ARG(0) >= 0) {
        ARG(0) = ARG(2) - ARG(3);
        ARG(1) = 2;
        *H(c->r[16] + 18) = (uint16_t)ARG(0);
        *B(c->r[16] + 238) = 2;
        ARG(0) = c->r[16];
        ARG(1) = c->r[17];
        ARG(2) = ARG(3); f_08862F28(c);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 238);
    if (ARG(0) != 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 73) & 0x80;
        if (ARG(0) != 0) {
            ARG(0) = (uint32_t)S8(c->r[16] + 592);
            int set = ARG(0) != 0;
            ARG(0) = 1;
            if (!set) *B(c->r[16] + 592) = 1;
        }
    }
    for (int k = 0; k < 3; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}



/* (_, fighter, rec, n): n (an eighth more with its +588 set) taken from its +112 (not below zero when
 * mode 2 at 0x08E75982, or bit 7 of the rec's +8, says so) and added to +778, +782 = n and +780 kept as
 * the most of +778 (leaf). */
SFA_FUNC(08872AB8, take_112_add_778) {
    c->r[9] = (uint32_t)S8(ARG(1) + 588);
    c->r[8] = 2;
    ARG(0) = (uint32_t)S16(ARG(1) + 778);
    if (c->r[9] != 0) {
        c->r[9] = (uint32_t)((int32_t)ARG(3) >> 3);
        ARG(3) += c->r[9];
        ARG(3) = (uint32_t)(int32_t)(int16_t)ARG(3);
    }
    c->r[9] = (uint32_t)S16(ARG(1) + 112);
    c->r[10] = 0x08E70000u;
    c->r[9] -= ARG(3);
    *H(ARG(1) + 112) = (uint16_t)c->r[9];
    c->r[9] = c->r[10] + 0x5910;
    c->r[9] = (uint32_t)S8(c->r[9] + 114);
    int clamp;
    if (c->r[9] != c->r[8]) {
        ARG(2) = *B(ARG(2) + 8);
        ARG(2) &= 0x80;
        clamp = ARG(2) != 0;
    } else {
        clamp = 1;
    }
    if (clamp) {
        ARG(2) = (uint32_t)S16(ARG(1) + 112);
        if ((int32_t)ARG(2) < 0) *H(ARG(1) + 112) = 0;
    }
    ARG(0) += ARG(3);
    *H(ARG(1) + 778) = (uint16_t)ARG(0);
    *H(ARG(1) + 782) = (uint16_t)ARG(3);
    ARG(2) = (uint32_t)S16(ARG(1) + 780);
    ARG(0) = (uint32_t)S16(ARG(1) + 778);
    ARG(2) = (int32_t)ARG(2) < (int32_t)ARG(0);
    if (ARG(2) != 0) *H(ARG(1) + 780) = (uint16_t)ARG(0);
}

/* The end of a routine with s0..s2 kept in a 0x10 frame (s0 a fighter, s1 a list of scripts, s2 flags, a0
 * a kind): the script picked (kinds 0..2: 0, or 2 with flag bit 1; kind 3: 0, or 3 with bit 2; else 0),
 * +511 its number, +512 and +532 just past its first half, +486 that half and +565, +501 cleared. */
SFA_FUNC(0887B234, tail_pick_script_by_kind_flags) {
    ARG(1) = (int32_t)ARG(0) < 3;
    int low = ARG(1) != 0;
    ARG(0) = (int32_t)ARG(0) < 4;
    if (low) {
        ARG(0) = 0;
        ARG(1) = c->r[18] & 2;
        if (ARG(1) != 0) ARG(0) = 2;
        ARG(1) = ARG(0) << 2;
        c->r[17] += ARG(1);
        c->r[17] = *W(c->r[17]);
    } else if (ARG(0) != 0) {
        ARG(0) = 0;
        ARG(1) = c->r[18] & 4;
        if (ARG(1) != 0) ARG(0) = 3;
        ARG(1) = ARG(0) << 2;
        c->r[17] += ARG(1);
        c->r[17] = *W(c->r[17]);
    } else {
        ARG(0) = 0;
        c->r[17] = *W(c->r[17]);
    }
    *B(c->r[16] + 511) = (uint8_t)ARG(0);
    c->r[2] = c->r[17] + 2;
    ARG(0) = (uint32_t)S16(c->r[17]);
    *W(c->r[16] + 512) = c->r[2];
    *H(c->r[16] + 486) = (uint16_t)ARG(0);
    *W(c->r[16] + 532) = c->r[2];
    *B(c->r[16] + 565) = 0;
    *B(c->r[16] + 501) = 0;
    c->r[16] = *W(c->r[29]);
    c->r[17] = *W(c->r[29] + 4);
    c->r[18] = *W(c->r[29] + 8);
    c->r[31] = *W(c->r[29] + 12);
    c->r[29] += 0x10;
}



void f_08821368(Cpu *c);
void f_0886163C(Cpu *c);

static void frame_s0_out_tails467(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (the tail of a voice pick; a0 a level, s0 the fighter, s1 the list pairs, s2 flags): the pair by the
 * level (below 3: 2 with flag bit 1, else 0; 3: 3 with flag bit 2, else 0; else 0) kept at +511, then
 * from its byte list (0x08821368 & 0x1F) and word list the half there as +486 and the address after it
 * as +516, +565 and +501 cleared; then the caller's s0..s2 and ra back and its 0x10 frame gone. */
SFA_FUNC(0887C2D4, voice_pick_tail) {
    int32_t n = (int32_t)ARG(0);
    ARG(1) = n < 3;
    ARG(0) = n < 4;
    if (ARG(1) != 0) {
        ARG(0) = 0;
        ARG(1) = c->r[18] & 2;
        if (ARG(1) != 0) ARG(0) = 2;
        ARG(1) = (ARG(0) << 1) << 2;
        c->r[17] += ARG(1);
    } else if (ARG(0) != 0) {
        ARG(0) = 0;
        ARG(1) = c->r[18] & 4;
        if (ARG(1) != 0) ARG(0) = 3;
        ARG(1) = (ARG(0) << 1) << 2;
        c->r[17] += ARG(1);
    } else {
        ARG(0) = 0;
    }
    *B(c->r[16] + 511) = (uint8_t)ARG(0);
    c->r[18] = *W(c->r[17]);
    c->r[17] = *W(c->r[17] + 4); f_08821368(c);
    ARG(0) = c->r[2] & 0x1F;
    ARG(0) = c->r[18] + ARG(0);
    ARG(0) = (uint32_t)S8(ARG(0)) << 2;
    ARG(0) = c->r[17] + ARG(0);
    ARG(0) = *W(ARG(0));
    c->r[2] = ARG(0) + 2;
    ARG(0) = (uint32_t)S16(ARG(0));
    *W(c->r[16] + 516) = c->r[2];
    *H(c->r[16] + 486) = (uint16_t)ARG(0);
    *B(c->r[16] + 565) = 0;
    *B(c->r[16] + 501) = 0;
    c->r[16] = *W(c->r[29]);
    c->r[17] = *W(c->r[29] + 4);
    c->r[18] = *W(c->r[29] + 8);
    c->r[31] = *W(c->r[29] + 12);
    c->r[29] += 0x10;
}

/* (fighter): knocked away: +282, +579, +270 and +373 = 1, +497 = -1, +266, +696, +251 and +252
 * cleared, +543 = 5, its speeds set (+96 0x80000, +100 0x60000, +104 -0x500, +108 -0x4000, +96 and +104
 * turned the other way facing right), +78 = -1, 0x0886163C (fighter, 0x14) and +6 one up (s0 kept, 0x20
 * frame). */
SFA_FUNC(088611D4, knock_away_163c_14) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(1) = 1;
    *B(c->r[16] + 282) = 1;
    *B(c->r[16] + 579) = 1;
    *B(c->r[16] + 270) = 1;
    ARG(0) = 0xFFFFFFFFu;
    *B(c->r[16] + 373) = 1;
    *B(c->r[16] + 497) = 0xFF;
    *B(c->r[16] + 266) = 0;
    ARG(1) = 5;
    *B(c->r[16] + 696) = 0;
    *B(c->r[16] + 543) = 5;
    *B(c->r[16] + 251) = 0;
    *H(c->r[16] + 252) = 0;
    *W(c->r[16] + 96) = 0x80000;
    ARG(1) = 0x60000;
    ARG(2) = 0xFFFFFB00u;
    *W(c->r[16] + 100) = 0x60000;
    *W(c->r[16] + 104) = 0xFFFFFB00u;
    ARG(2) = *B(c->r[16] + 11);
    ARG(1) = 0xFFFFC000u;
    *W(c->r[29] + 20) = c->r[31];
    *W(c->r[16] + 108) = 0xFFFFC000u;
    if (ARG(2) != 0) {
        ARG(1) = *W(c->r[16] + 96);
        ARG(2) = *W(c->r[16] + 104);
        ARG(1) = 0 - ARG(1);
        *W(c->r[16] + 96) = ARG(1);
        ARG(1) = 0 - ARG(2);
        *W(c->r[16] + 104) = ARG(1);
    }
    *B(c->r[16] + 78) = (uint8_t)ARG(0);
    ARG(0) = c->r[16];
    ARG(1) = 0x14; f_0886163C(c);
    ARG(0) = *B(c->r[16] + 6) + 1u;
    *B(c->r[16] + 6) = (uint8_t)ARG(0);
    frame_s0_out_tails467(c);
}

/* (fighter): +6 one up, +82 = 0x3C and 0x0886163C (fighter, the step for its +692 from the halves at
 * 0x08A8B762 (0x08A8B76E with bit 7 of +386 set), or with +692 clear for the byte for 0x08821368 & 0xF
 * at 0x08A8B754) (s0 kept, 0x20 frame). */
SFA_FUNC(08966998, step_by_692_b754_163c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 6) + 1u;
    *B(c->r[16] + 6) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 692);
    ARG(1) = 0x3C;
    *W(c->r[29] + 20) = c->r[31];
    *H(c->r[16] + 82) = 0x3C;
    uint32_t ra;
    if (ARG(0) == 0) {
        f_08821368(c);
        ARG(1) = 0x08A8B754u;
        ARG(0) = (c->r[2] & 0xF) + ARG(1);
        ARG(0) = *B(ARG(0));
        ARG(1) = 0x08A8B764u;
        ARG(0) = ARG(0) + ARG(0) + ARG(1);
        ra = 0x089669FCu;
    } else {
        ARG(1) = (uint32_t)S8(c->r[16] + 386);
        int pos = (int32_t)ARG(1) >= 0;
        ARG(0) += ARG(0);
        ARG(1) = pos ? 0x08A8B764u : 0x08A8B770u;
        ARG(0) += ARG(1);
        ra = pos ? 0x08966A48u : 0x08966A28u;
    }
    ARG(1) = *H(ARG(0) - 2);
    ARG(0) = c->r[16]; c->r[31] = ra; f_0886163C(c);
    frame_s0_out_tails467(c);
}



void f_08861848(Cpu *c);
void f_08864740(Cpu *c);

static void frame_out_tails469(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

/* (fighter): while bit 7 of +75 is set and +74 is 1, the low byte of +82 counts down and its high byte
 * one down; once that is zero +698 is cleared, +541 and +239 too, +11 = +697 and 0x08864740 runs.
 * Otherwise (or before that) with look 2 of +752 x moves by +96, else the low byte of +82 set back to
 * 0x100 once it is zero and x moves too; then 0x08861848 (0x20 frame). */
SFA_FUNC(088610BC, count_82_move_x_1848) {
    c->r[29] -= 0x20;
    ARG(1) = ((uint32_t)S8(ARG(0) + 75) & 0x80) == 0;
    ARG(2) = ((uint32_t)S8(ARG(0) + 74) ^ 1) != 0;
    ARG(1) |= ARG(2);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) == 0) {
        ARG(1) = (uint32_t)S16(ARG(0) + 82);
        if ((ARG(1) & 0xFF) != 0) {
            *H(ARG(0) + 82) = (uint16_t)(ARG(1) - 1);
            ARG(1) = (uint32_t)S16(ARG(0) + 82);
        }
        ARG(1) -= 0x100;
        *H(ARG(0) + 82) = (uint16_t)ARG(1);
        ARG(1) = (uint32_t)S16(ARG(0) + 82) & 0xFF00;
        if (ARG(1) == 0) {
            *B(ARG(0) + 698) = 0;
            ARG(1) = (uint32_t)S8(ARG(0) + 697);
            *B(ARG(0) + 541) = 0;
            *B(ARG(0) + 239) = 0;
            *B(ARG(0) + 11) = (uint8_t)ARG(1);
            f_08864740(c);
            frame_out_tails469(c);
            return;
        }
    }
    ARG(1) = *H(ARG(0) + 752);
    ARG(2) = 2;
    ARG(1) &= 0xF;
    if (ARG(1) != ARG(2)) {
        ARG(1) = (uint32_t)S16(ARG(0) + 82) & 0xFF;
        if (ARG(1) == 0) *H(ARG(0) + 82) = 0x100;
        ARG(1) |= 0x100;
    }
    ARG(2) = *W(ARG(0) + 16);
    ARG(3) = *W(ARG(0) + 96);
    ARG(2) += ARG(3);
    *W(ARG(0) + 16) = ARG(2);
    f_08861848(c);
    frame_out_tails469(c);
}



/* (tail, a0 the other, a1 the fighter, a2 the pad, a3 the amount, t0, t1 the kind): whether a hit of
 * this kind counts for the stun meter (kind 3 by the +791/+816 counters and +126, kind 4 by the pad's
 * +19 against t0, kind 5 by the other's +135; +810 at 4 never); then +778 takes the amount (one eighth
 * more with +588) and +112 loses it (kept from going negative in mode 2, or with the pad's +8 bit 0x80),
 * +782 the amount and +780 the most so far. */
SFA_FUNC(08872A1C, stun_meter_add) {
    c->r[10] = 3;
    if (c->r[9] == c->r[10]) {
        c->r[10] = 4;
        c->r[8] = (uint32_t)S8(ARG(1) + 791);
        ARG(0) = *W(ARG(1) + 816);
        if (c->r[8] == 0) {
            int none = ARG(0) == 0;
            ARG(0) = c->r[8] + 1;
            if (none) return;
            *B(ARG(1) + 791) = (uint8_t)ARG(0);
        } else if (ARG(0) == 0) {
            ARG(0) = (int32_t)S8(ARG(1) + 126) < 2;
            if (ARG(0) != 0) { *B(ARG(1) + 791) = 0; return; }
        }
    } else {
        c->r[10] = 4;
        if (c->r[9] == c->r[10]) {
            ARG(0) = *B(ARG(2) + 19);
            if (ARG(0) != c->r[8]) return;
        } else {
            c->r[8] = 5;
            if (c->r[9] == c->r[8]) {
                ARG(0) = (uint32_t)S8(ARG(0) + 135);
                if (ARG(0) == 0) return;
            }
        }
    }
    ARG(0) = (uint32_t)S8(ARG(1) + 810);
    c->r[8] = 4;
    if (ARG(0) == c->r[8]) return;
    c->r[9] = (uint32_t)S8(ARG(1) + 588);
    c->r[8] = 2;
    ARG(0) = (uint32_t)S16(ARG(1) + 778);
    if (c->r[9] != 0) {
        c->r[9] = (uint32_t)((int32_t)ARG(3) >> 3);
        ARG(3) = (uint32_t)(int32_t)(int16_t)(ARG(3) + c->r[9]);
    }
    c->r[9] = (uint32_t)S16(ARG(1) + 112) - ARG(3);
    *H(ARG(1) + 112) = (uint16_t)c->r[9];
    c->r[10] = 0x08E70000u;
    c->r[9] = (uint32_t)S8(0x08E75910u + 114);
    int keep;
    if (c->r[9] == c->r[8]) {
        keep = 1;
    } else {
        ARG(2) = *B(ARG(2) + 8) & 0x80;
        keep = ARG(2) != 0;
    }
    if (keep) {
        ARG(2) = (uint32_t)S16(ARG(1) + 112);
        if ((int32_t)ARG(2) < 0) *H(ARG(1) + 112) = 0;
    }
    ARG(0) += ARG(3);
    *H(ARG(1) + 778) = (uint16_t)ARG(0);
    *H(ARG(1) + 782) = (uint16_t)ARG(3);
    ARG(2) = (uint32_t)S16(ARG(1) + 780);
    ARG(0) = (uint32_t)S16(ARG(1) + 778);
    ARG(2) = (int32_t)ARG(2) < (int32_t)ARG(0);
    if (ARG(2) != 0) *H(ARG(1) + 780) = (uint16_t)ARG(0);
}



void f_08821330(Cpu *c);
void f_0886163C(Cpu *c);
void f_08861848(Cpu *c);
void f_08862004(Cpu *c);
void f_08864D40(Cpu *c);
void f_0886D29C(Cpu *c);
void f_0887B1B8(Cpu *c);
void f_0887C614(Cpu *c);

static void frame_s0_out_tails475(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* The same as 0x08872A1C (batch 474), with kind 2 counting only when the other's +80 is set: whether a
 * hit counts for the stun meter, then +778/+112/+782/+780 as there. */
static void stun_meter_at(Cpu *c, int kind2) {
    c->r[10] = 3;
    if (kind2) {
        ARG(0) = (uint32_t)S8(ARG(0) + 80);
        if (ARG(0) == 0) return;
    } else if (c->r[9] == c->r[10]) {
        c->r[10] = 4;
        c->r[8] = (uint32_t)S8(c->r[5] + 791);
        ARG(0) = *W(c->r[5] + 816);
        if (c->r[8] == 0) {
            int none = ARG(0) == 0;
            ARG(0) = c->r[8] + 1;
            if (none) return;
            *B(c->r[5] + 791) = (uint8_t)ARG(0);
        } else if (ARG(0) == 0) {
            ARG(0) = (int32_t)S8(c->r[5] + 126) < 2;
            if (ARG(0) != 0) { *B(c->r[5] + 791) = 0; return; }
        }
    } else {
        c->r[10] = 4;
        if (c->r[9] == c->r[10]) {
            ARG(0) = *B(c->r[6] + 19);
            if (ARG(0) != c->r[8]) return;
        } else {
            c->r[8] = 5;
            if (c->r[9] == c->r[8]) {
                ARG(0) = (uint32_t)S8(ARG(0) + 135);
                if (ARG(0) == 0) return;
            }
        }
    }
    ARG(0) = (uint32_t)S8(c->r[5] + 810);
    c->r[8] = 4;
    if (ARG(0) == c->r[8]) return;
    c->r[9] = (uint32_t)S8(c->r[5] + 588);
    c->r[8] = 2;
    ARG(0) = (uint32_t)S16(c->r[5] + 778);
    if (c->r[9] != 0) {
        c->r[9] = (uint32_t)((int32_t)c->r[7] >> 3);
        c->r[7] = (uint32_t)(int32_t)(int16_t)(c->r[7] + c->r[9]);
    }
    c->r[9] = (uint32_t)S16(c->r[5] + 112) - c->r[7];
    *H(c->r[5] + 112) = (uint16_t)c->r[9];
    c->r[10] = 0x08E70000u;
    c->r[9] = (uint32_t)S8(0x08E75910u + 114);
    int keep;
    if (c->r[9] == c->r[8]) {
        keep = 1;
    } else {
        c->r[6] = *B(c->r[6] + 8) & 0x80;
        keep = c->r[6] != 0;
    }
    if (keep) {
        c->r[6] = (uint32_t)S16(c->r[5] + 112);
        if ((int32_t)c->r[6] < 0) *H(c->r[5] + 112) = 0;
    }
    ARG(0) += c->r[7];
    *H(c->r[5] + 778) = (uint16_t)ARG(0);
    *H(c->r[5] + 782) = (uint16_t)c->r[7];
    c->r[6] = (uint32_t)S16(c->r[5] + 780);
    ARG(0) = (uint32_t)S16(c->r[5] + 778);
    c->r[6] = (int32_t)c->r[6] < (int32_t)ARG(0);
    if (c->r[6] != 0) *H(c->r[5] + 780) = (uint16_t)ARG(0);
}

/* (tail, a0 the other, a1 the fighter, a2 the pad, a3 the amount, t1 the kind): the stun meter add with
 * kind 2 too. */
SFA_FUNC(088729FC, stun_meter_add_k2) {
    c->r[8] = 2;
    stun_meter_at(c, c->r[9] == c->r[8]);
}

/* (fighter, +92 the opponent): the next step, shown unless +36 of 0x092E1228 is -1, +579 clear; placed
 * 0x80 off the 0x08821330 partner (facing it, 0xC0 + / - 0x80 by whether the opponent is within 192)
 * 0x100 up dropping (-0x4000), airborne with its throw flags cleared and +788 set; 0x0886163C with 0x12
 * (+386 -1) or 0x1B; character 0x1C runs its +416 table (+140) handler; with +373 +485 clear and
 * 0x0887B1B8 (s0..s3 and ra kept at +16, 0x30 frame). */
SFA_FUNC(08860758, drop_in_by_partner) {
    c->r[29] -= 0x30;
    ARG(1) = *B(ARG(0) + 7) + 1;
    *W(c->r[29] + 28) = c->r[19];
    c->r[19] = *W(ARG(0) + 92);
    *B(ARG(0) + 7) = (uint8_t)ARG(1);
    ARG(1) = (uint32_t)S8(0x092E1228u + 36);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[18];
    c->r[18] = 0xFFFFFFFFu;
    c->r[17] = 1;
    c->r[16] = ARG(0);
    *W(c->r[29] + 32) = c->r[31];
    if (ARG(1) != c->r[18]) *B(c->r[16] + 1) = 1;
    *B(c->r[16] + 579) = 0;
    ARG(0) = c->r[16]; f_08821330(c);
    *H(c->r[16] + 18) = (uint16_t)((uint32_t)S16(c->r[2] + 18) + 0xC0);
    ARG(0) = (int32_t)((uint32_t)S16(c->r[19] + 18) - (uint32_t)S16(c->r[2] + 18)) < 192;
    c->r[19] = (uint32_t)S16(c->r[16] + 18);
    if (ARG(0) != 0) {
        *B(c->r[16] + 11) = 0;
        *H(c->r[16] + 18) = (uint16_t)(c->r[19] + 0x80);
    } else {
        *B(c->r[16] + 11) = 1;
        *H(c->r[16] + 18) = (uint16_t)(c->r[19] - 0x80);
    }
    *H(c->r[16] + 22) = 0x100;
    *W(c->r[16] + 96) = 0;
    *W(c->r[16] + 104) = 0;
    *W(c->r[16] + 100) = 0;
    *W(c->r[16] + 108) = 0xFFFFC000u;
    *B(c->r[16] + 73) = 1;
    *B(c->r[16] + 774) = 0;
    for (int k = 480; k <= 484; k++) *B(c->r[16] + k) = 0;
    *B(c->r[16] + 788) = 1;
    ARG(1) = (uint32_t)S8(c->r[16] + 386) == c->r[18] ? 0x12 : 0x1B;
    ARG(0) = c->r[16];
    c->r[31] = ARG(1) == 0x12 ? 0x08860840u : 0x08860854u; f_0886163C(c);
    if (S8(c->r[16] + 338) == 0x1C) {
        ARG(1) = *W(*W(*W(c->r[16] + 416) + 140));
        ARG(0) = c->r[16]; rt_call_indirect(c, ARG(1));
    }
    if (S8(c->r[16] + 373) != 0) {
        *B(c->r[16] + 485) = 0;
        ARG(0) = c->r[16]; f_0887B1B8(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[19] = *W(c->r[29] + 28);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

/* (fighter): 0x08862004; until it lands coming down 0x08861848; landed it is the round start (phase 2,
 * +543 5, on the floor, faces +697, 0x0886D29C, its round state cleared, +82 0x40C, 0x08864D40, +656 4
 * for character 9 with +540, 0x0887C614) walking in at its 0x08A194E0 speed (turned for the facing and
 * again with +563, step 0x1F then, else 0x1E). */
SFA_FUNC(08860F60, land_round_start) {
    static const uint16_t clear[] = { 73, 235, 126, 125, 560, 561, 562, 127, 626, 624, 625, 588, 595, 591,
                                      688, 270, 592, 770, 596, 671, 538, 539 };
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08862004(c);
    ARG(0) = ((int32_t)*W(c->r[16] + 100) < 0) ^ 1;
    ARG(1) = c->r[2] < 1u;
    ARG(0) = ARG(1) | ARG(0);
    if (ARG(0) != 0) {
        ARG(0) = c->r[16]; f_08861848(c);
        frame_s0_out_tails475(c);
        return;
    }
    ARG(1) = (uint32_t)S16(c->r[16] + 132);
    *B(c->r[16] + 6) = 2;
    *B(c->r[16] + 543) = 5;
    *W(c->r[16] + 20) = ARG(1) << 16;
    *B(c->r[16] + 11) = (uint8_t)S8(c->r[16] + 697);
    ARG(0) = c->r[16]; f_0886D29C(c);
    for (unsigned k = 0; k < sizeof clear / sizeof clear[0]; k++) *B(c->r[16] + clear[k]) = 0;
    *H(c->r[16] + 778) = 0;
    *W(c->r[16] + 244) = 0;
    *H(c->r[16] + 82) = 0x40C;
    *B(c->r[16] + 656) = 0;
    ARG(0) = c->r[16]; f_08864D40(c);
    if (S8(c->r[16] + 338) == 9 && S8(c->r[16] + 540) != 0) *B(c->r[16] + 656) = 4;
    ARG(0) = c->r[16]; f_0887C614(c);
    ARG(0) = *W(((uint32_t)S8(c->r[16] + 338) << 2) + 0x08A194E0u);
    ARG(2) = *B(c->r[16] + 11);
    ARG(1) = 0x1E;
    if (ARG(2) != 0) ARG(0) = 0 - ARG(0);
    ARG(2) = (uint32_t)S8(c->r[16] + 563);
    if (ARG(2) != 0) { ARG(0) = 0 - ARG(0); ARG(1) = 0x1F; }
    *W(c->r[16] + 96) = ARG(0);
    ARG(0) = c->r[16]; f_0886163C(c);
    frame_s0_out_tails475(c);
}



void f_08822D2C(Cpu *c);
void f_08822EAC(Cpu *c);
void f_088616EC(Cpu *c);
void f_08863114(Cpu *c);
void f_0887CAD0(Cpu *c);
void f_089CCEC0(Cpu *c);

/* (fighter): thrown back on landing (+266 / +696 / +579 / +270 clear, +543 5, +573 0x20, +73 / +591
 * 1): the speeds (+96..+108) for an air (+7) or ground fall, mirrored by +11, its height (+16) from
 * the camera (0x092E88A0, +0x1800000 facing left) less the fall's rise, the fall look of 0x08A18F6C by
 * +338 (0x088616EC), +78 / +1 / +235 set, +6 on, 0x08863114 and +373 clear (s0, s1 and ra kept at
 * +16). */
SFA_FUNC(088613C8, knockback_fall_start) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *B(c->r[16] + 266) = 0;
    ARG(0) = 5;
    *B(c->r[16] + 696) = 0;
    *B(c->r[16] + 543) = 5;
    *B(c->r[16] + 579) = 0;
    ARG(0) = 0x20;
    *B(c->r[16] + 270) = 0;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 1;
    *B(c->r[16] + 573) = 0x20;
    *B(c->r[16] + 73) = 1;
    ARG(3) = *B(c->r[16] + 7);
    *B(c->r[16] + 591) = 1;
    ARG(2) = 0x092E88A0u;
    ARG(0) = 0x500;
    ARG(1) = *B(c->r[16] + 11);
    *W(c->r[29] + 24) = c->r[31];
    ARG(3) = ARG(3) != 0 ? 1 : 0;
    if (ARG(3) != 0) {
        ARG(3) = ARG(0);
        ARG(0) = 0xFFF70000u;
        *W(c->r[16] + 96) = ARG(0);
        c->r[8] = 0x68000;
        *W(c->r[16] + 100) = c->r[8];
        c->r[8] = 0xFFFFC000u;
        *W(c->r[16] + 104) = ARG(3);
        *W(c->r[16] + 108) = c->r[8];
        *B(c->r[16] + 7) = 0;
        c->r[9] = 0xFFF98000u;
    } else {
        ARG(3) = ARG(0);
        ARG(0) = 0xFFF98000u;
        *W(c->r[16] + 96) = ARG(0);
        c->r[8] = 0x64000;
        *W(c->r[16] + 100) = c->r[8];
        c->r[8] = 0xFFFFB000u;
        *W(c->r[16] + 104) = ARG(3);
        *W(c->r[16] + 108) = c->r[8];
        c->r[9] = 0xFFF9C000u;
    }
    if (ARG(1) != 0) {
        ARG(0) = 0 - ARG(0);
        ARG(3) = 0 - ARG(3);
        *W(c->r[16] + 96) = ARG(0);
        *W(c->r[16] + 104) = ARG(3);
    }
    ARG(2) = *W(ARG(2) + 16);
    if (ARG(1) == 0) {
        ARG(1) = 0x1800000;
        ARG(2) += ARG(1);
    }
    *W(c->r[16] + 16) = ARG(2);
    DIV(c, c->r[9], c->r[8]);
    ARG(1) = ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 338);
    c->r[8] = 1;
    *B(c->r[16] + 78) = (uint8_t)c->r[17];
    *B(c->r[16] + 1) = 1;
    c->r[8] = ARG(0) + ARG(0) + 0x08A18F6Cu;
    ARG(0) = c->r[16];
    c->r[9] = c->lo;
    { int64_t m = (int64_t)(int32_t)ARG(3) * (int32_t)c->r[9]; c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32); }
    ARG(3) = c->lo;
    ARG(1) += ARG(3);
    { int64_t m = (int64_t)(int32_t)c->r[9] * (int32_t)ARG(1); c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32); }
    ARG(1) = c->lo;
    ARG(1) = ARG(2) - ARG(1);
    *W(c->r[16] + 16) = ARG(1);
    ARG(1) = *H(c->r[8]);
    f_088616EC(c);
    ARG(0) = *B(c->r[16] + 6);
    *B(c->r[16] + 235) = (uint8_t)c->r[17];
    ARG(0) += 1;
    *B(c->r[16] + 6) = (uint8_t)ARG(0);
    ARG(0) = c->r[16]; f_08863114(c);
    *B(c->r[16] + 373) = 0;
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): three 0x22 trail images of it (0x08822D2C) behind its +337 colour set (0x0887CAD0, +96),
 * each with its look (+14 / +12 / +13 shaded by +338: 0x14 three on, 0x29 six on, others -2 / four on),
 * its delay (+82: +664 doubled per image, the last +662), +255 5, +347 / +80 1, +122 / +121 / +81 /
 * +86 / +164 from it (+12 1 for +593 4), +608 the newest and 0x089CCEC0 for character 0x29 (s0..s7, fp
 * and ra kept at +16, 0x40 frame). */
SFA_FUNC(0886E9A0, trail_images) {
    c->r[29] -= 0x40;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    for (int k = 1; k < 8; k++) *W(c->r[29] + 16 + 4 * k) = c->r[16 + k];
    *W(c->r[29] + 48) = c->r[30];
    *W(c->r[29] + 52) = c->r[31];
    ARG(0) = (uint32_t)S8(c->r[16] + 337);
    f_0887CAD0(c);
    c->r[17] = c->r[2];
    c->r[18] = 0;
    c->r[19] = 2;
    c->r[20] = 0x29;
    c->r[21] = 0xFFFFFFFEu;
    c->r[22] = 5;
    c->r[23] = 1;
    c->r[30] = 4;
    ARG(0) = c->r[16];
    do {
        ARG(1) = 0x22; ARG(2) = 0;
        f_08822D2C(c);
        ARG(0) = c->r[2];
        if (ARG(0) != 0) {
            *B(ARG(0) + 14) = *B(c->r[16] + 14);
            ARG(1) = (uint32_t)S8(c->r[16] + 337);
            *W(ARG(0) + 96) = c->r[17];
            *B(ARG(0) + 78) = (uint8_t)ARG(1);
            if (c->r[18] == c->r[19]) ARG(1) = (uint32_t)S16(c->r[16] + 662);
            else ARG(1) = (uint32_t)S16(c->r[16] + 664) << (c->r[18] & 31);
            *H(ARG(0) + 82) = (uint16_t)ARG(1);
            *W(ARG(0) + 88) = c->r[16];
            *B(ARG(0) + 12) = (uint8_t)S8(c->r[16] + 12);
            ARG(1) = (uint32_t)S8(c->r[16] + 338);
            uint32_t up;
            if ((int32_t)ARG(1) < 21 ? (int32_t)ARG(1) >= 20 : ARG(1) == c->r[20]) {
                *B(ARG(0) + 12) = (uint8_t)S8(c->r[16] + 12);
                up = (int32_t)ARG(1) < 21 ? 3 : 6;
            } else {
                *B(ARG(0) + 12) = (uint8_t)c->r[21];
                up = 4;
            }
            ARG(1) = *B(c->r[16] + 13) + up;
            *B(ARG(0) + 13) = (uint8_t)ARG(1);
            *B(ARG(0) + 255) = (uint8_t)c->r[22];
            *B(ARG(0) + 347) = (uint8_t)c->r[23];
            *B(ARG(0) + 122) = (uint8_t)S8(c->r[16] + 122);
            ARG(1) = (uint32_t)S8(c->r[16] + 121);
            *B(ARG(0) + 80) = (uint8_t)c->r[23];
            *B(ARG(0) + 121) = (uint8_t)ARG(1);
            *B(ARG(0) + 81) = (uint8_t)S8(c->r[16] + 81);
            *H(ARG(0) + 86) = *H(c->r[16] + 86);
            *W(ARG(0) + 164) = *W(c->r[16] + 164);
            ARG(1) = (uint32_t)S8(c->r[16] + 593);
            *W(c->r[16] + 608) = ARG(0);
            if (ARG(1) == c->r[30]) *B(ARG(0) + 12) = (uint8_t)c->r[23];
            ARG(1) = (uint32_t)S8(c->r[16] + 338);
            if (ARG(1) == c->r[20]) { f_089CCEC0(c); }
        }
        c->r[18] += 1;
        ARG(0) = (int32_t)c->r[18] < 3;
        if (ARG(0) == 0) break;
        ARG(0) = c->r[16];
    } while (1);
    for (int k = 0; k < 8; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[30] = *W(c->r[29] + 48);
    c->r[31] = *W(c->r[29] + 52);
    c->r[29] += 0x40;
}

/* (fighter): from stage 2 (+0x7AF3 of 0x09510000) two 0x14 after-images (kinds 0 / 1, +82 its +664
 * doubled per image) and a 0x22 trail image (0x08822D2C, +82 +662, +608 the newest), each with its
 * +337 colour set (0x0887CAD0, +96), look and shade (by +338: 0x14 lit 1 / +337 + 0x1B for the images,
 * 0x29 its own +12 and four / six on, others -2 and three / four on), +72 / +86 / +164 (and the trail's
 * +255 5, +347 / +80 1, +122 / +121 / +81), +12 1 for +593 4, and 0x089CCEC0 for character 0x29 (s0..s6
 * and ra kept at +16, 0x30 frame). */
SFA_FUNC(0886E758, after_images) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    for (int k = 1; k < 7; k++) *W(c->r[29] + 16 + 4 * k) = c->r[16 + k];
    *W(c->r[29] + 44) = c->r[31];
    ARG(0) = (uint32_t)S8(c->r[16] + 337);
    f_0887CAD0(c);
    ARG(0) = (uint32_t)S8(0x09510000u + 30451);
    ARG(0) = (int32_t)ARG(0) < 2;
    c->r[17] = c->r[2];
    if (ARG(0) != 0) goto out;
    c->r[18] = 0;
    c->r[20] = 1;
    c->r[19] = 0x29;
    c->r[21] = 0xFFFFFFFEu;
    c->r[22] = 4;
    ARG(1) = c->r[18] & 0xFF;
    do {
        ARG(0) = 0x14;
        f_08822EAC(c);
        ARG(1) = *B(c->r[16] + 14);
        ARG(0) = c->r[2];
        *B(ARG(0) + 14) = (uint8_t)ARG(1);
        ARG(1) = (uint32_t)S8(c->r[16] + 337);
        *W(ARG(0) + 96) = c->r[17];
        *B(ARG(0) + 78) = (uint8_t)ARG(1);
        ARG(1) = (uint32_t)S16(c->r[16] + 664);
        *W(ARG(0) + 88) = c->r[16];
        ARG(1) <<= (c->r[18] & 31);
        *H(ARG(0) + 82) = (uint16_t)ARG(1);
        ARG(1) = (uint32_t)S8(c->r[16] + 338);
        if ((int32_t)ARG(1) < 21 && !((int32_t)ARG(1) < 20)) {
            *B(ARG(0) + 12) = (uint8_t)c->r[20];
            ARG(1) = (uint32_t)S8(c->r[16] + 337) + 0x1B;
            *B(ARG(0) + 13) = (uint8_t)ARG(1);
        } else if (!((int32_t)ARG(1) < 21) && ARG(1) == c->r[19]) {
            *B(ARG(0) + 12) = (uint8_t)S8(c->r[16] + 12);
            ARG(1) = *B(c->r[16] + 13) + 4;
            *B(ARG(0) + 13) = (uint8_t)ARG(1);
        } else {
            *B(ARG(0) + 12) = (uint8_t)c->r[21];
            ARG(1) = *B(c->r[16] + 13) + 3;
            *B(ARG(0) + 13) = (uint8_t)ARG(1);
        }
        *B(ARG(0) + 72) = (uint8_t)c->r[20];
        *H(ARG(0) + 86) = *H(c->r[16] + 86);
        *W(ARG(0) + 164) = *W(c->r[16] + 164);
        ARG(1) = (uint32_t)S8(c->r[16] + 593);
        if (ARG(1) == c->r[22]) *B(ARG(0) + 12) = (uint8_t)c->r[20];
        ARG(1) = (uint32_t)S8(c->r[16] + 338);
        if (ARG(1) == c->r[19]) { f_089CCEC0(c); }
        c->r[18] += 1;
        ARG(0) = (int32_t)c->r[18] < 2;
        ARG(1) = c->r[18] & 0xFF;
    } while (ARG(0) != 0);
    ARG(0) = c->r[16]; ARG(1) = 0x22; ARG(2) = 0;
    f_08822D2C(c);
    ARG(0) = c->r[2];
    if (ARG(0) == 0) goto out;
    *B(ARG(0) + 14) = *B(c->r[16] + 14);
    ARG(1) = (uint32_t)S8(c->r[16] + 337);
    *W(ARG(0) + 96) = c->r[17];
    *B(ARG(0) + 78) = (uint8_t)ARG(1);
    ARG(1) = (uint32_t)S16(c->r[16] + 662);
    *W(ARG(0) + 88) = c->r[16];
    *H(ARG(0) + 82) = (uint16_t)ARG(1);
    c->r[17] = (uint32_t)S8(c->r[16] + 338);
    uint32_t up;
    if ((int32_t)c->r[17] < 21 ? !((int32_t)c->r[17] < 20) : c->r[17] == c->r[19]) {
        *B(ARG(0) + 12) = (uint8_t)S8(c->r[16] + 12);
        up = (int32_t)c->r[17] < 21 ? 3 : 6;
    } else {
        *B(ARG(0) + 12) = (uint8_t)c->r[21];
        up = 4;
    }
    *B(ARG(0) + 13) = (uint8_t)(*B(c->r[16] + 13) + up);
    ARG(1) = 5;
    *B(ARG(0) + 255) = 5;
    *B(ARG(0) + 347) = (uint8_t)c->r[20];
    *B(ARG(0) + 122) = (uint8_t)S8(c->r[16] + 122);
    ARG(1) = (uint32_t)S8(c->r[16] + 121);
    *B(ARG(0) + 80) = (uint8_t)c->r[20];
    *B(ARG(0) + 121) = (uint8_t)ARG(1);
    *B(ARG(0) + 81) = (uint8_t)S8(c->r[16] + 81);
    *H(ARG(0) + 86) = *H(c->r[16] + 86);
    *W(ARG(0) + 164) = *W(c->r[16] + 164);
    ARG(1) = (uint32_t)S8(c->r[16] + 593);
    *W(c->r[16] + 608) = ARG(0);
    if (ARG(1) == c->r[22]) *B(ARG(0) + 12) = (uint8_t)c->r[20];
    ARG(1) = (uint32_t)S8(c->r[16] + 338);
    if (ARG(1) == c->r[19]) { f_089CCEC0(c); }
out:
    for (int k = 0; k < 7; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 44);
    c->r[29] += 0x30;
}



void f_08877258(Cpu *c);
void f_0887A334(Cpu *c);
void f_0887A350(Cpu *c);

/* (obj): 0x0887A334 when 0x08877258 (obj, 0x08A22820) is set, else 0x0887A350. */
SFA_FUNC(0887A3B4, by_7258_a334_a350) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    ARG(1) = 0x08A22820u;
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    f_08877258(c);
    ARG(0) = c->r[16];
    if (c->r[2] != 0) { f_0887A334(c); }
    else { f_0887A350(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_0886163C(Cpu *c);
void f_08883818(Cpu *c);
void f_089A2938(Cpu *c);

/* (fighter): the state (+7) on, +1 set, 0x08883818 (fighter, 7), +372 clear and move 0x22. */
SFA_FUNC(08860C84, step7_move22) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7) + 1;
    ARG(1) = 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 1) = (uint8_t)ARG(1);
    ARG(0) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    ARG(1) = 7; f_08883818(c);
    *B(c->r[16] + 372) = 0;
    ARG(0) = c->r[16];
    ARG(1) = 0x22; f_0886163C(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): 0x089A2938, or once the owner is gone (+75 negative) the state (+7) on and move
 * 0x30 + +78. */
SFA_FUNC(089A29C8, gone_move_30) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)ARG(1) >= 0) { f_089A2938(c); }
    else {
        ARG(1) = *B(ARG(0) + 7);
        ARG(2) = (uint32_t)S8(ARG(0) + 78);
        ARG(1) += 1;
        *B(ARG(0) + 7) = (uint8_t)ARG(1);
        ARG(1) = (ARG(2) + 0x30) & 0xFFFF;
        f_0886163C(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): the state (+7) on, +1 set, +82 60, 0x08883818 (fighter, 8) and move 0. */
SFA_FUNC(08860DF0, step7_wait60_move0) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7) + 1;
    ARG(1) = 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = 0x3C;
    *B(c->r[16] + 1) = (uint8_t)ARG(1);
    *H(c->r[16] + 82) = (uint16_t)ARG(0);
    ARG(0) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    ARG(1) = 8; f_08883818(c);
    ARG(0) = c->r[16];
    ARG(1) = 0; f_0886163C(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_0886163C(Cpu *c);
void f_08861724(Cpu *c);
void f_08883818(Cpu *c);

/* The state (+7) on, +1 set, +82 the wait, 0x08883818 (fighter, kind), +656 the voice and then
 * fn (fighter, move). */
static void step7_wait_voice(Cpu *c, uint32_t wait, uint32_t kind, uint32_t voice, void (*fn)(Cpu *),
                             uint32_t move, uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7) + 1;
    c->r[5] = 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = wait;
    *B(c->r[16] + 1) = (uint8_t)c->r[5];
    *H(c->r[16] + 82) = (uint16_t)ARG(0);
    ARG(0) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = kind; c->r[31] = b1; f_08883818(c);
    ARG(0) = voice;
    *B(c->r[16] + 656) = (uint8_t)ARG(0);
    ARG(0) = c->r[16];
    c->r[5] = move; c->r[31] = b2; fn(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): the state (+7) on, +1 set, +82 45, 0x08883818 (fighter, 1), +656 0x2B and
 * 0x08861724 (fighter, 0x1B). */
SFA_FUNC(0885FD6C, step7_wait45_1b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7) + 1;
    ARG(1) = 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = 0x2D;
    *B(c->r[16] + 1) = (uint8_t)ARG(1);
    *H(c->r[16] + 82) = (uint16_t)ARG(0);
    ARG(0) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    ARG(1) = 1; f_08883818(c);
    ARG(0) = 0x2B;
    *B(c->r[16] + 656) = (uint8_t)ARG(0);
    ARG(0) = c->r[16];
    ARG(1) = 0x1B; f_08861724(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 32 frames, kind 1, voice 0x2B, then 0x08861724 (0x1B). */
SFA_FUNC(0885FF40, wait32_voice2b) { step7_wait_voice(c, 0x20, 1, 0x2B, f_08861724, 0x1B, 0x0885FF78u, 0x0885FF8Cu); }

/* (fighter): 60 frames, kind 1, voice 0x2B, then move 0. */
SFA_FUNC(088600A4, wait60_voice2b) { step7_wait_voice(c, 0x3C, 1, 0x2B, f_0886163C, 0, 0x088600DCu, 0x088600F0u); }

/* (fighter): 60 frames, kind 2, voice 0x2C, then move 0. */
SFA_FUNC(08860208, wait60_voice2c) { step7_wait_voice(c, 0x3C, 2, 0x2C, f_0886163C, 0, 0x08860240u, 0x08860254u); }

/* (fighter): 60 frames, kind 3, voice 0x2D, then move 0. */
SFA_FUNC(0886036C, wait60_voice2d) { step7_wait_voice(c, 0x3C, 3, 0x2D, f_0886163C, 0, 0x088603A4u, 0x088603B8u); }



void f_0886163C(Cpu *c);
void f_08877F44(Cpu *c);
void f_0887A10C(Cpu *c);
void f_0887BB9C(Cpu *c);
void f_08883818(Cpu *c);

/* (fighter): the state (+7) on, +1 set, 0x08883818 (fighter, 0), voice 0x2A (+656), y 224 below the
 * floor and move 0x22. */
SFA_FUNC(0885FAE0, step7_drop_move22) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7) + 1;
    ARG(1) = 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 1) = (uint8_t)ARG(1);
    ARG(0) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    ARG(1) = 0; f_08883818(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    ARG(1) = 0x2A;
    *B(c->r[16] + 656) = (uint8_t)ARG(1);
    ARG(0) += 0xE0;
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    ARG(0) = c->r[16];
    ARG(1) = 0x22; f_0886163C(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): the state (+7) on, +1 set, +82 60, 0x08883818 for the partner (+92, 5) and the
 * fighter (6), then move 0. */
SFA_FUNC(08860990, step7_pair_5_6) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7) + 1;
    ARG(1) = 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 1) = (uint8_t)ARG(1);
    ARG(0) = 0x3C;
    ARG(1) = *W(c->r[16] + 92);
    *H(c->r[16] + 82) = (uint16_t)ARG(0);
    ARG(0) = ARG(1);
    *W(c->r[29] + 20) = c->r[31];
    ARG(1) = 5; f_08883818(c);
    ARG(0) = c->r[16];
    ARG(1) = 6; f_08883818(c);
    ARG(0) = c->r[16];
    ARG(1) = 0; f_0886163C(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): the state (+7) on, +82 60, +1 cleared; unless character 0x1F 0x08883818 (fighter, 1)
 * with voice 0x2B; then move 0. */
SFA_FUNC(088605E8, step7_wait60_voice) {
    c->r[29] -= 0x20;
    ARG(1) = *B(ARG(0) + 7) + 1;
    ARG(2) = 0x3C;
    *B(ARG(0) + 7) = (uint8_t)ARG(1);
    *H(ARG(0) + 82) = (uint16_t)ARG(2);
    ARG(1) = (uint32_t)S8(ARG(0) + 338);
    *B(ARG(0) + 1) = 0;
    ARG(2) = 0x1F;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (ARG(1) != ARG(2)) {
        ARG(0) = c->r[16];
        ARG(1) = 1; f_08883818(c);
        ARG(0) = 0x2B;
        *B(c->r[16] + 656) = (uint8_t)ARG(0);
    }
    ARG(0) = c->r[16];
    ARG(1) = 0; f_0886163C(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter, arg): 0x0887A10C (fighter, arg) when 0x0887BB9C is set, else +482 cleared, +483 13 and
 * 0x08877F44 (fighter, arg). */
SFA_FUNC(08877D60, by_bb9c_a10c_7f44) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = ARG(0);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(1);
    f_0887BB9C(c);
    int set = c->r[2] != 0;
    ARG(0) = 0xD;
    if (set) {
        ARG(0) = c->r[17]; ARG(1) = c->r[16];
        f_0887A10C(c);
    } else {
        *B(c->r[17] + 482) = 0;
        *B(c->r[17] + 483) = (uint8_t)ARG(0);
        ARG(0) = c->r[17]; ARG(1) = c->r[16];
        f_08877F44(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}



void f_0886163C(Cpu *c);
void f_089A2938(Cpu *c);

/* (fighter): 0x089A2938, or once the owner is gone state 2 (+7), +78 counted on to at most 3 and
 * move 0x25. */
SFA_FUNC(089A2A18, gone_count78_move25) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)ARG(1) >= 0) { f_089A2938(c); }
    else {
        ARG(1) = (uint32_t)S8(ARG(0) + 78) + 1;
        ARG(2) = 2;
        *B(ARG(0) + 7) = (uint8_t)ARG(2);
        ARG(2) = ARG(1) << 24;
        *B(ARG(0) + 78) = (uint8_t)ARG(1);
        ARG(1) = (uint32_t)((int32_t)ARG(2) >> 24);
        ARG(1) = (int32_t)ARG(1) < 3;
        int under = ARG(1) != 0;
        ARG(1) = 3;
        if (!under) *B(ARG(0) + 78) = (uint8_t)ARG(1);
        ARG(1) = 0x25; f_0886163C(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}



void f_0886CCC0(Cpu *c);
void f_0886DC3C(Cpu *c);
void f_0887A10C(Cpu *c);

/* (fighter, arg): unless 0x0886CCC0 is set, 0x0887A10C (fighter, arg); with it reset to state
 * 1/0/5/0 (+482 3, +483 / +498 cleared, +235 set, facing from +697), 0x0886DC3C and the arg back. */
SFA_FUNC(08877DCC, reset_or_a10c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = ARG(0);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(1);
    f_0886CCC0(c);
    int set = c->r[2] != 0;
    ARG(0) = 3;
    if (!set) {
        ARG(0) = c->r[17];
        ARG(1) = c->r[16]; f_0887A10C(c);
    } else {
        *B(c->r[17] + 482) = (uint8_t)ARG(0);
        ARG(0) = 1;
        *B(c->r[17] + 483) = 0;
        ARG(1) = 5;
        *B(c->r[17] + 4) = (uint8_t)ARG(0);
        *B(c->r[17] + 6) = (uint8_t)ARG(1);
        *B(c->r[17] + 7) = 0;
        *B(c->r[17] + 5) = 0;
        ARG(0) = 1;
        ARG(1) = (uint32_t)S8(c->r[17] + 697);
        *B(c->r[17] + 235) = (uint8_t)ARG(0);
        *B(c->r[17] + 498) = 0;
        *B(c->r[17] + 11) = (uint8_t)ARG(1);
        ARG(0) = c->r[17]; f_0886DC3C(c);
        c->r[2] = c->r[16];
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}



void f_08862210(Cpu *c);
void f_088629CC(Cpu *c);
void f_088632C4(Cpu *c);
void f_08863504(Cpu *c);
void f_08866824(Cpu *c);

/* (fighter): +16 0xFD000000; when its partner (+1168) has +112 negative it takes the partner's
 * facing (+11 & 1), the partner's +373 set, its own cleared and +6 on; else 0x08866824 (1) set goes
 * to 0x08862210, otherwise +1 cleared and 0x088629CC (round stopped) or 0x08863504 (0x088632C4 set)
 * with +772 9. */
SFA_FUNC(08861300, partner_or_2210) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *W(c->r[16] + 1168);
    ARG(1) = 0xFD000000u;
    *W(c->r[16] + 16) = ARG(1);
    ARG(1) = (uint32_t)S16(ARG(0) + 112);
    *W(c->r[29] + 20) = c->r[31];
    if ((int32_t)ARG(1) < 0) {
        ARG(1) = *B(ARG(0) + 11) & 1;
        ARG(2) = 1;
        *B(c->r[16] + 11) = (uint8_t)ARG(1);
        *B(ARG(0) + 373) = (uint8_t)ARG(2);
        ARG(0) = *B(c->r[16] + 6);
        *B(c->r[16] + 373) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 6) = (uint8_t)ARG(0);
        goto done;
    }
    ARG(0) = c->r[16];
    ARG(1) = 1; f_08866824(c);
    {
        int set = c->r[2] != 0;
        ARG(0) = 0x092E0000u;
        if (set) { ARG(0) = c->r[16]; f_08862210(c); goto done; }
    }
    *B(c->r[16] + 1) = 0;
    ARG(0) = (uint32_t)S8(ARG(0) + 0x1228 + 13);
    if (ARG(0) != 0) {
        ARG(0) = c->r[16]; f_088629CC(c);
        ARG(0) = 9;
        *B(c->r[16] + 772) = (uint8_t)ARG(0);
    } else {
        ARG(0) = c->r[16]; f_088632C4(c);
        if (c->r[2] != 0) {
            ARG(0) = c->r[16]; f_08863504(c);
            ARG(0) = 9;
            *B(c->r[16] + 772) = (uint8_t)ARG(0);
        }
    }
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_089F31AC(Cpu *c);
void f_089F3430(Cpu *c);
void f_089F3470(Cpu *c);
void hle_sceIoClose(Cpu *c);
void hle_sceIoOpen(Cpu *c);
void hle_sceIoWrite(Cpu *c);

/* (list, name): a debug dump: the 0x208-byte header (sizes and offsets) and the 0x092F1E00 data
 * block are built from the list of {address, size, tag} entries (sizes rounded up to 4), the file
 * name formatted from 0x089FEE30 and both written with sceIoOpen/Write/Close. */
SFA_FUNC(0886E4CC, dump_blocks_file) {
    c->r[29] -= 0x250;
    *W(c->r[29] + 552) = c->r[16];
    *W(c->r[29] + 556) = c->r[17];
    *W(c->r[29] + 572) = c->r[21];
    c->r[16] = ARG(1);
    c->r[21] = ARG(0);
    c->r[17] = c->r[29] + 0x20;
    ARG(0) = c->r[17];
    ARG(1) = 0;
    *W(c->r[29] + 560) = c->r[18];
    *W(c->r[29] + 564) = c->r[19];
    *W(c->r[29] + 568) = c->r[20];
    *W(c->r[29] + 576) = c->r[31];
    ARG(2) = 0x208; f_089F3470(c);
    c->r[18] = 0x092F1E00u;
    ARG(2) = 0xC400;
    ARG(0) = c->r[18];
    ARG(1) = 0; f_089F3470(c);
    c->r[19] = c->r[18];
    c->r[20] = c->r[29];
    ARG(0) = *W(c->r[21]);
    do {
        ARG(1) = ARG(0);
        ARG(0) = *W(c->r[29] + 36);
        ARG(2) = *W(c->r[21] + 8);
        *W(c->r[20] + 40) = ARG(0);
        ARG(3) = *W(c->r[21] + 4);
        *W(c->r[20] + 296) = ARG(2);
        ARG(0) = c->r[19];
        ARG(2) = ARG(3); f_089F3430(c);
        ARG(0) = *W(c->r[21] + 4);
        if ((int32_t)ARG(0) >= 0) ARG(1) = ARG(0) & 3;
        else ARG(1) = 0 - ((0 - ARG(0)) & 3);
        int odd = ARG(1) != 0;
        ARG(1) = ARG(0);
        if (odd) {
            if ((int32_t)ARG(1) >= 0) ARG(1) &= 3;
            else ARG(1) = 0 - ((0 - ARG(1)) & 3);
            ARG(0) = ARG(0) - ARG(1) + 4;
        }
        ARG(1) = *W(c->r[29] + 36);
        c->r[19] += ARG(0);
        ARG(0) = ARG(1) + ARG(0);
        *W(c->r[29] + 36) = ARG(0);
        c->r[21] += 0xC;
        ARG(0) = *W(c->r[21]);
        c->r[20] += 4;
    } while (ARG(0) != 0);
    c->r[19] = c->r[29] + 0x10;
    ARG(0) = c->r[19];
    ARG(2) = c->r[16];
    ARG(1) = 0x089FEE30u; f_089F31AC(c);
    ARG(0) = c->r[19];
    ARG(1) = 0x202;
    ARG(2) = 0; hle_sceIoOpen(c);
    c->r[16] = c->r[2];
    ARG(0) = c->r[16];
    ARG(1) = c->r[17];
    ARG(2) = 0x208; hle_sceIoWrite(c);
    ARG(2) = *W(c->r[29] + 36);
    ARG(0) = c->r[16];
    ARG(1) = c->r[18]; hle_sceIoWrite(c);
    ARG(0) = c->r[16]; hle_sceIoClose(c);
    c->r[16] = *W(c->r[29] + 552);
    c->r[17] = *W(c->r[29] + 556);
    c->r[18] = *W(c->r[29] + 560);
    c->r[19] = *W(c->r[29] + 564);
    c->r[20] = *W(c->r[29] + 568);
    c->r[21] = *W(c->r[29] + 572);
    c->r[31] = *W(c->r[29] + 576);
    c->r[29] += 0x250;
}



/* (x, obj, a2, push; t1 the kind): a push's carry onto a fighter: kind 5 needs x's +135, other
 * kinds the obj's +810 not 4; with +588 the push grows by an eighth. The push comes off +112
 * (kept at 0 or more in the training mode 2, or with a2's +8 bit 7), and adds into +778
 * (+782 the push, +780 the most). */
SFA_FUNC(08872A98, push_carry) {
    uint32_t o = ARG(1);
    c->r[8] = 5;
    if (c->r[9] == c->r[8]) {
        ARG(0) = (uint32_t)S8(ARG(0) + 135);
        if (ARG(0) == 0) return;
    }
    ARG(0) = (uint32_t)S8(o + 810);
    c->r[8] = 4;
    if (ARG(0) == c->r[8]) return;
    c->r[9] = (uint32_t)S8(o + 588);
    c->r[8] = 2;
    ARG(0) = (uint32_t)S16(o + 778);
    if (c->r[9] != 0) {
        c->r[9] = (uint32_t)((int32_t)ARG(3) >> 3);
        ARG(3) = (uint32_t)(int32_t)(int16_t)(ARG(3) + c->r[9]);
    }
    c->r[9] = (uint32_t)S16(o + 112);
    c->r[10] = 0x08E70000u;
    c->r[9] -= ARG(3);
    *H(o + 112) = (uint16_t)c->r[9];
    c->r[9] = (uint32_t)S8(0x08E75910u + 114);
    int floor0;
    if (c->r[9] == c->r[8]) floor0 = 1;
    else {
        ARG(2) = *B(ARG(2) + 8);
        ARG(2) &= 0x80;
        floor0 = ARG(2) != 0;
    }
    if (floor0) {
        ARG(2) = (uint32_t)S16(o + 112);
        if ((int32_t)ARG(2) < 0) *H(o + 112) = 0;
    }
    ARG(0) += ARG(3);
    *H(o + 778) = (uint16_t)ARG(0);
    *H(o + 782) = (uint16_t)ARG(3);
    ARG(2) = (uint32_t)S16(o + 780);
    ARG(0) = (uint32_t)S16(o + 778);
    ARG(2) = (int32_t)ARG(2) < (int32_t)ARG(0);
    if (ARG(2) != 0) *H(o + 780) = (uint16_t)ARG(0);
}



#define F1 0x092E3EA0u   /* the two fighters */
#define F2 0x092E4338u

void f_08822AEC(Cpu *c);

/* (game, side, f): a player joins on a select screen: f's select state reset (+340 3, the
 * choices cleared, +336 2, +360 1, its pad's +448..+450 into +338 / +386 / +376, +420 0x90),
 * the side's play count (+352) one more if the other side is a ready machine player below 99,
 * 0x08822AEC, and the player's bit (+337) into the game's present (+53) and joined (+41) sets,
 * +58 1. hooks.c switches a late joiner's cursor on. A 0x30 frame keeping s0..s3 and ra. */
SFA_FUNC_WRAPPED(0883465C, player_joins, hooks_player_joins) {
    c->r[29] -= 0x30;
    uint32_t sp = c->r[29];
    *W(sp + 24) = c->r[18];
    c->r[18] = ARG(0);
    uint32_t f = ARG(2);
    ARG(0) = 3;
    *B(f + 340) = 3;
    *B(f + 432) = 0; *B(f + 413) = 0; *B(f + 431) = 0; *B(f + 428) = 0;
    *B(f + 385) = 0; *B(f + 430) = 0;
    ARG(3) = 0;
    *B(f + 356) = 0;
    *B(f + 451) = 0;
    *H(f + 426) = 0;
    c->r[8] = 0;
    *B(f + 374) = 0; *B(f + 373) = 0;
    *H(f + 350) = 0; *H(f + 348) = 0; *H(f + 346) = 0; *H(f + 344) = 0;
    *B(f + 342) = 0;
    c->r[8] = 2;
    *B(f + 341) = 0;
    *B(f + 336) = 2;
    *W(sp + 28) = c->r[19];
    c->r[19] = 1;
    ARG(3) = (uint32_t)S8(f + 448);
    *B(f + 360) = 1;
    c->r[8] = (uint32_t)S8(f + 450);
    *B(f + 338) = (uint8_t)ARG(3);
    ARG(3) = (uint32_t)S8(f + 449);
    *B(f + 386) = (uint8_t)c->r[8];
    *B(f + 376) = (uint8_t)ARG(3);
    c->r[8] = 0x90;
    ARG(3) = (uint32_t)S8(f + 337);
    *W(sp + 20) = c->r[17];
    *H(f + 420) = 0x90;
    c->r[17] = ARG(1);
    *W(sp + 16) = c->r[16];
    *W(sp + 32) = c->r[31];
    c->r[16] = f;
    ARG(1) = ARG(3) != 0 ? F1 : F2;      /* the other side */
    ARG(2) = (uint32_t)S8(ARG(1) + 336);
    if (ARG(2) != 0) {
        ARG(2) = (uint32_t)S8(ARG(1) + 340);
        if (ARG(2) == ARG(0)) {
            ARG(0) = (uint32_t)S8(ARG(1) + 361);
            ARG(2) = 0x63;
            if (ARG(0) != ARG(2)) {
                ARG(0) = *W(ARG(1) + 352) + 1;
                *W(ARG(1) + 352) = ARG(0);
            }
        }
    }
    ARG(0) = f; f_08822AEC(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 337);
    ARG(1) = (uint32_t)S8(c->r[18] + 53);
    ARG(0) = c->r[19] << (ARG(0) & 31);
    ARG(0) = ARG(1) | ARG(0);
    *B(c->r[18] + 53) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 337);
    ARG(1) = (uint32_t)S8(c->r[18] + 41);
    ARG(0) = c->r[19] << (ARG(0) & 31);
    ARG(0) = ARG(1) | ARG(0);
    *B(c->r[18] + 41) = (uint8_t)ARG(0);
    *B(c->r[18] + 58) = (uint8_t)c->r[19];
    *W(c->r[16] + 388) = 0;
    *B(c->r[17] + 67) = 0;
    c->r[16] = *W(sp + 16);
    c->r[17] = *W(sp + 20);
    c->r[18] = *W(sp + 24);
    c->r[19] = *W(sp + 28);
    c->r[31] = *W(sp + 32);
    c->r[29] += 0x30;
}



void f_088D7C1C(Cpu *c);
void f_089F3430(Cpu *c);

/* A pad word's kicks, START and SELECT (0x80 / 0x100 / 0x200 / 0x4000 / 0x8000) into fp and s7..s4,
 * as each way in of 0x08864DFC leaves them (the punches and directions go to its frame). */
static void kicks_start_select(Cpu *c, uint32_t w)
{
    c->r[30] = w & 0x80;
    c->r[23] = w & 0x100;
    c->r[22] = w & 0x200;
    c->r[21] = w & 0x4000;
    c->r[20] = w & 0x8000;
}

/* (f): a fighter's pad turned into game bits once a frame. The pad is the fighter's own (+775: 0..2,
 * 0x08E75BA4 / 0x08E75BD0 / 0x08E75BFC; -1 none: nothing changes) in modes 13 and 19; in TRAINING (2)
 * the fighter's own held word (+362) for player +2; in the Variable modes (15, 7 with 0x092E1277 5,
 * 16 with 0x092E12C7 3) the starter's (0x08E75945 bit 0: pad 1's, else pad 0's), else pad 0's for
 * player number 0 and pad 1's for any other. The pad's buttons go into the 16-byte row of the player
 * at 0x08B0264E (one halfword a button: 0x10 0x20 0x40 0x80 0x100 0x200 0x4000 0x8000); then each of
 * the eight buttons held looks up its config entry (0x09523438 + 208 a player when 0x088D7C1C says so,
 * else 0x08A058A0 + 20 a player): an entry below 15 is one of the basic attack bits (the 30-byte
 * table at 0x08A19782 copied to the frame), 15..38 an entry of the character's (+338) first table
 * (0x08A1B3F8, 8 bytes an entry; its count 0x08A1B4A0), 39 on its second (0x08A1B4F4; count
 * 0x08A1B59C), past the count nothing; the entry is
 * kept at +1150 + 2 a button. +752 (and +764) the directions with every attack. playercfg.c adds L2 /
 * R2 and hands fighters to other pads. A 0x80 frame keeping s0..s7, fp and ra. */
SFA_FUNC_WRAPPED(08864DFC, fighter_read_pad, playercfg_read_pad) {
    c->r[29] -= 0x80;
    uint32_t sp = c->r[29];
    *W(sp + 88) = c->r[16];
    c->r[16] = ARG(0);
    *W(sp + 92) = c->r[17];
    *W(sp + 96) = c->r[18];
    *W(sp + 100) = c->r[19];
    *W(sp + 104) = c->r[20];
    *W(sp + 108) = c->r[21];
    *W(sp + 112) = c->r[22];
    *W(sp + 116) = c->r[23];
    *W(sp + 120) = c->r[30];
    *W(sp + 124) = c->r[31];
    /* the basic attack bits, 15 halfwords, onto the frame */
    ARG(0) = sp + 16;
    ARG(1) = 0x08A19782u;
    ARG(2) = 0x1E;
    f_089F3430(c);
    /* the character's two special tables and their counts */
    {
        uint32_t ch = (uint32_t)S8(c->r[16] + 338);
        ARG(2) = ch << 2;
        ARG(1) = *W(ARG(2) + 0x08A1B3F8u);
        ARG(0) = ch + ch;
        ARG(3) = ARG(0) + 0x08A1B4A0u;
        c->r[8] = 0x08A1B4F4u;
        *W(sp + 76) = ARG(1);
        ARG(1) = *H(ARG(3));
        ARG(2) += c->r[8];
        ARG(3) = 0x08A1B59Cu;
        ARG(2) = *W(ARG(2));
        *H(sp + 72) = (uint16_t)ARG(1);
        ARG(0) = *H(ARG(0) + ARG(3));
        *W(sp + 68) = ARG(2);
        ARG(1) = 0x08E75910u;
        *H(sp + 64) = (uint16_t)ARG(0);
    }
    ARG(3) = (uint32_t)S8(ARG(1) + 114);
    c->r[17] = 0;
    ARG(0) = 0xD;
    c->r[9] = c->r[16];
    if (ARG(3) != ARG(0)) {
        ARG(0) = 0x13;
        c->r[8] = 0x08B00000u;
        if (ARG(3) != ARG(0)) goto other_modes;
    }
    /* modes 13 and 19: the fighter's own pad */
    c->r[18] = (uint32_t)S8(c->r[9] + 775);
    ARG(0) = 1;
    if (c->r[18] == 0) {
        *W(sp + 84) = c->r[9];
        ARG(0) = *W(0x08E75BA4u) & 0xFFFF;
    } else {
        int one = c->r[18] == ARG(0);
        ARG(0) = 2;
        if (one) {
            *W(sp + 84) = c->r[9];
            ARG(0) = *W(0x08E75BD0u) & 0xFFFF;
        } else {
            int two = c->r[18] == ARG(0);
            ARG(0) = 0xFFFFFFFFu;
            if (two) {
                *W(sp + 84) = c->r[9];
                ARG(0) = *W(0x08E75BFCu) & 0xFFFF;
            } else {
                *W(sp + 84) = c->r[9];
                if (c->r[18] == ARG(0)) goto done;   /* no pad */
            }
        }
    }
    ARG(1) = ARG(0) & 0x10;
    *W(sp + 56) = ARG(1);
    ARG(1) = ARG(0) & 0x20;
    ARG(2) = ARG(0) & 0x40;
    *W(sp + 52) = ARG(1);
    c->r[19] = c->r[18] << 4;
    c->r[8] = 0x08B0264Eu;
    *W(sp + 48) = ARG(2);
    ARG(1) = ARG(0) & 0xF;
    c->r[16] = c->r[19] + c->r[8];
    kicks_start_select(c, ARG(0));
    *W(sp + 80) = ARG(1);
    goto configs;

other_modes:
    *W(sp + 84) = c->r[9];
    ARG(0) = 2;
    c->r[8] += 0x264E;
    if (ARG(3) == ARG(0)) {
        /* TRAINING: the fighter's own held word, for its player */
        uint32_t f = *W(sp + 84);
        ARG(1) = *B(f + 2);
        c->r[20] = *H(f + 362);
        c->r[18] = (uint32_t)(int32_t)(int8_t)ARG(1);
        ARG(0) = c->r[20] & 0x10;
        ARG(1) = c->r[20] & 0x20;
        *W(sp + 56) = ARG(0);
        ARG(0) = c->r[20] & 0x40;
        *W(sp + 52) = ARG(1);
        *W(sp + 48) = ARG(0);
        c->r[19] = c->r[18] << 4;
        ARG(0) = c->r[20] & 0xF;
        c->r[16] = c->r[19] + c->r[8];
        kicks_start_select(c, c->r[20]);
        *W(sp + 80) = ARG(0);
        goto configs;
    }
    ARG(2) = 0x08E75BA0u;
    c->r[10] = 0xF;
    if (ARG(3) == c->r[10]) goto variable;
    c->r[10] = 7;
    {
        int seven = ARG(3) == c->r[10];
        c->r[10] = 0x10;
        if (seven) {
            c->r[11] = (uint32_t)S8(0x092E1228u + 79);
            c->r[10] = 5;
            if (c->r[11] == c->r[10]) { ARG(1) = (uint32_t)S8(ARG(1) + 53); goto variable_pad; }
            c->r[10] = 0x10;
        }
    }
    {
        int sixteen = ARG(3) == c->r[10];
        c->r[10] = 0x092E0000u;
        if (!sixteen) { c->r[18] = *B(c->r[9] + 2); goto by_player; }
        c->r[10] = (uint32_t)S8(0x092E1228u + 159);
        ARG(3) = 3;
        if (c->r[10] != ARG(3)) { c->r[18] = *B(c->r[9] + 2); goto by_player; }
    }
variable:
    ARG(1) = (uint32_t)S8(ARG(1) + 53);
variable_pad:
    /* the Variable modes: the starter's pad (pad 1's when 0x08E75945 bit 0, else pad 0's) */
    ARG(3) = ARG(1) & 1;
    if (ARG(3) == 0) ARG(2) = *W(ARG(2) + 48) & 0xFFFF;
    else ARG(2) = *W(ARG(2) + 4) & 0xFFFF;
    *W(sp + 84) = c->r[9];
    ARG(3) = ARG(2) & 0x10;
    c->r[10] = ARG(2) & 0x20;
    *W(sp + 56) = ARG(3);
    c->r[11] = ARG(2) & 0x40;
    *W(sp + 52) = c->r[10];
    *W(sp + 48) = c->r[11];
    ARG(3) = ARG(2) & 0xF;
    c->r[18] = 0;
    kicks_start_select(c, ARG(2));
    *W(sp + 80) = ARG(3);
    if (ARG(1) == ARG(0)) {                         /* (0x08E75945 2: the second player's row) */
        *W(sp + 84) = c->r[9];
        c->r[18] = 1;
    }
    c->r[19] = c->r[18] << 4;
    c->r[16] = c->r[19] + c->r[8];
    goto configs;

by_player:
    /* pad 0's for player number 0, pad 1's for any other */
    if (c->r[18] != 0) ARG(0) = *W(ARG(2) + 48);
    else ARG(0) = *W(ARG(2) + 4);
    *W(sp + 84) = c->r[9];
    ARG(0) &= 0xFFFF;
    ARG(1) = ARG(0) & 0x10;
    ARG(2) = ARG(0) & 0x20;
    *W(sp + 56) = ARG(1);
    ARG(1) = ARG(0) & 0x40;
    *W(sp + 52) = ARG(2);
    c->r[18] = (uint32_t)(int32_t)(int8_t)c->r[18];
    *W(sp + 48) = ARG(1);
    c->r[19] = c->r[18] << 4;
    ARG(1) = ARG(0) & 0xF;
    c->r[16] = c->r[19] + c->r[8];
    kicks_start_select(c, ARG(0));
    *W(sp + 80) = ARG(1);

configs:
    /* the player's button configs: the other set (208 each) when 0x088D7C1C says so */
    *W(sp + 60) = c->r[8];
    f_088D7C1C(c);
    ARG(0) = c->r[18] << 4;
    if (c->r[2] != 0) {
        ARG(0) = (c->r[18] * 3) << 4;
        ARG(1) = c->r[18] << 8;
        c->r[18] = ARG(1) - ARG(0) + 0x09523438u;
        ARG(0) = 0x09520000u + 0x3438;
    } else {
        ARG(1) = c->r[18] << 2;
        c->r[18] = ARG(0) + ARG(1) + 0x08A058A0u;
        ARG(0) = 0x08A058A0u;
    }
    /* the player's row of buttons */
    *H(c->r[16]) = (uint16_t)*W(sp + 56);
    *H(c->r[16] + 2) = (uint16_t)*W(sp + 52);
    *H(c->r[16] + 4) = (uint16_t)*W(sp + 48);
    ARG(1) = *W(sp + 52);
    ARG(2) = *W(sp + 48);
    *H(c->r[16] + 6) = (uint16_t)c->r[30];
    *H(c->r[16] + 8) = (uint16_t)c->r[23];
    *H(c->r[16] + 10) = (uint16_t)c->r[22];
    *H(c->r[16] + 12) = (uint16_t)c->r[21];
    *H(c->r[16] + 14) = (uint16_t)c->r[20];
    /* each held button's config entry into the attack bits */
    c->r[11] = *W(sp + 84);
    ARG(3) = *H(sp + 64);
    c->r[8] = *W(sp + 68);
    c->r[19] += *W(sp + 60);
    c->r[9] = *H(sp + 72);
    c->r[16] = 0;
    ARG(0) = c->r[11];
    c->r[10] = *W(sp + 76);
    do {
        ARG(1) = *H(c->r[19]);
        if (ARG(1) == 0) { c->r[16] += 1; goto next; }
        ARG(1) = *H(c->r[18]);
        if ((int32_t)ARG(1) < 15) {
            ARG(2) = ARG(1) - 15;
            c->r[17] = (c->r[17] | *H(sp + 16 + ARG(1) * 2)) & 0xFFFF;
            ARG(2) = *H(sp + 16 + ARG(1) * 2);
        } else {
            ARG(2) = (ARG(1) - 15) & 0xFFFF;
            c->r[2] = (int32_t)ARG(2) < 24;
            if (c->r[2] != 0) {
                c->r[2] = (int32_t)ARG(2) < (int32_t)c->r[9];
                ARG(2) <<= 2;
                if (c->r[2] != 0) {
                    ARG(2) = *H(c->r[10] + ARG(2) + ARG(2));
                    c->r[17] = (c->r[17] | ARG(2)) & 0xFFFF;
                }
            } else {
                c->r[2] = (int32_t)ARG(2) < (int32_t)c->r[9];
                ARG(2) = (ARG(2) - 24) & 0xFFFF;
                c->r[2] = (int32_t)ARG(2) < (int32_t)ARG(3);
                ARG(2) <<= 2;
                if (c->r[2] != 0) {
                    ARG(2) = *H(c->r[8] + ARG(2) + ARG(2));
                    c->r[17] = (c->r[17] | ARG(2)) & 0xFFFF;
                }
            }
        }
        *H(ARG(0) + 1150) = (uint16_t)ARG(1);
        c->r[16] += 1;
next:
        c->r[19] += 2;
        c->r[18] += 2;
        ARG(1) = (int32_t)c->r[16] < 8;
        ARG(0) += 2;
    } while (ARG(1) != 0);
    ARG(0) = *W(sp + 80) | c->r[17];
    *H(c->r[11] + 752) = (uint16_t)ARG(0);
    ARG(0) = *H(c->r[11] + 752);
    *H(c->r[11] + 764) = (uint16_t)ARG(0);
done:
    c->r[16] = *W(sp + 88);
    c->r[17] = *W(sp + 92);
    c->r[18] = *W(sp + 96);
    c->r[19] = *W(sp + 100);
    c->r[20] = *W(sp + 104);
    c->r[21] = *W(sp + 108);
    c->r[22] = *W(sp + 112);
    c->r[23] = *W(sp + 116);
    c->r[30] = *W(sp + 120);
    c->r[31] = *W(sp + 124);
    c->r[29] += 0x80;
}


void f_0886175C(Cpu *c);

/* (fighter, n): move n (+84) picked: unless +308, its two cancel bytes (the character's +28 list for the
   fighter's +386, two bytes per move) to +542 / +643; its animation (+12 list) made current and
   applied. */
SFA_FUNC(08861674, fighter_move_pick) {
    gaddr o = ARG(0);
    uint32_t n = ARG(1) & 0xFFFF;
    uint32_t ra = c->r[31];
    c->r[29] -= 0x20;
    gaddr tab = *W(o + 416);
    *W(c->r[29] + 16) = ra;
    if (S8(o + 308) == 0) {
        gaddr p = *W(*W(tab + 28) + ((uint32_t)S8(o + 386) << 2) + 4) + (n << 1);
        *B(o + 542) = *B(p);
        *B(o + 643) = *B(p + 1);
    }
    *H(o + 84) = (uint16_t)n;
    *W(o + 28) = *W(*W(tab + 12) + (n << 2));
    ARG(0) = o; f_0886175C(c);
    c->r[31] = ra;
    c->r[29] += 0x20;
}



void f_08861900(Cpu *c);

/* (fighter): the step's frame count (+74) runs down. At 0 an ending step (+1 bit 6) ends the
   animation (+75 = -1), else the animation jumps by the step's +6 (10 bytes a step) and is applied
   (0x08861900). With one frame left an ending step ends it already. */
SFA_FUNC(08861848, fighter_anim_tick_main) {
    gaddr o = ARG(0);
    uint32_t ra = c->r[31];
    c->r[29] -= 0x20;
    int8_t t = (int8_t)(S8(o + 74) - 1);
    gaddr st = *W(o + 28);
    *W(c->r[29] + 16) = ra;
    *B(o + 74) = (uint8_t)t;
    int32_t f = S8(st + 1);
    if (t != 0) {
        if (S8(o + 74) == 1 && (f & 0x40)) *B(o + 75) = 0xFF;
    } else if (f & 0x40) *B(o + 75) = 0xFF;
    else {
        *W(o + 28) = st + (uint32_t)(S16(st + 6) * 10);
        c->r[31] = (f & 0x80) ? 0x088618E0u : 0x088618F4u;
        f_08861900(c);
    }
    c->r[31] = ra;
    c->r[29] += 0x20;
}



void f_0886175C(Cpu *c);

/* (fighter, n): animation n (+84) of the character's list `which` (+416 +0 / +4 / +8) made current
   (+28) and applied. */
static void anim_pick(Cpu *c, uint32_t which, uint32_t back) {
    gaddr o = ARG(0);
    uint32_t n = ARG(1);
    uint32_t ra = c->r[31];
    c->r[29] -= 0x20;
    gaddr list = *W(*W(o + 416) + which);
    *H(o + 84) = (uint16_t)n;
    *W(c->r[29] + 16) = ra;
    *W(o + 28) = *W(list + ((n & 0xFFFF) << 2));
    c->r[31] = back; f_0886175C(c);
    c->r[31] = ra;
    c->r[29] += 0x20;
}

SFA_FUNC(0886163C, fighter_anim_pick0) { anim_pick(c, 0, 0x08861668u); }

SFA_FUNC(088616EC, fighter_anim_pick1) { anim_pick(c, 4, 0x08861718u); }

SFA_FUNC(08861724, fighter_anim_pick2) { anim_pick(c, 8, 0x08861750u); }



void f_0887C408(Cpu *c);

/* The step (+28): its frame (the character's frame table, +416 +16, 12 bytes each by the step's +8) kept
   at +296, the step's four bytes at +74 - +77, the frame's picture (+200 + 4 * frame +0) at +256 / +204,
   the frame's box set (+300 + 4 * frame +2) copied to +304 - +307; the set's sound (+306, also kept at
   +79) plays through the fighter's cue list (+292) from its side. +152 = 1. */
static void anim_apply(Cpu *c, gaddr o, gaddr st, uint32_t back) {
    uint32_t ra = c->r[31], s0 = c->r[16];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = s0;
    c->r[16] = o;
    gaddr fr = *W(*W(o + 416) + 16) + (uint32_t)*H(st + 8) * 12;
    *W(o + 296) = fr;
    *B(o + 74) = *B(st);
    *B(o + 75) = *B(st + 1);
    *B(o + 76) = *B(st + 2);
    *B(o + 77) = *B(st + 3);
    gaddr pic = *W(o + 200) + ((uint32_t)*B(fr) << 2);
    *W(o + 256) = pic; *W(o + 204) = pic;
    gaddr box = *W(o + 300) + ((uint32_t)*B(fr + 2) << 2);
    uint8_t b0 = *B(box), b1 = *B(box + 1), b2 = *B(box + 2);
    *B(o + 0x130) = b0;
    uint8_t b3 = *B(box + 3);
    *B(o + 0x131) = b1; *B(o + 0x132) = b2; *B(o + 0x133) = b3;
    uint32_t snd = *B(o + 306);
    *W(c->r[29] + 20) = ra;
    *B(o + 79) = (uint8_t)snd;
    if (snd != 0 && *W(o + 292) != 0) {
        int32_t n = S16(*W(o + 292) + snd + snd);
        if (n != 0) {
            ARG(0) = o; ARG(1) = (uint32_t)(int32_t)S8(o + 337); ARG(2) = (uint32_t)n;
            c->r[31] = back; f_0887C408(c);
        }
    }
    *W(o + 152) = 1;
    c->r[16] = s0; c->r[31] = ra;
    c->r[29] += 0x20;
}

/* (fighter): its current step (+28) applied. */
SFA_FUNC(0886175C, fighter_anim_apply_a) { anim_apply(c, ARG(0), *W(ARG(0) + 28), 0x08861830u); }

SFA_FUNC(08861900, fighter_anim_apply) { anim_apply(c, ARG(0), *W(ARG(0) + 28), 0x088619D4u); }



#define G_MODE     114
#define HIT_DAMAGE 0x09358430u   /* s16: the damage of the hit being applied */

/* (attacker, fighter, hit): the attacker's rule (+790): 0 always; 1 only once the fighter's +126 is 3 or
   more; 2 only with the attacker's +80; 3 once the fighter's +791 is set (set here the first time +816
   is), or with +816, or (resetting +791) not below +126 = 2; 4 only for hits of kind 2 (+19); 5 only with
   the attacker's +135; others always. Never while the fighter's +810 is 4. The damage (an eighth more
   with +588) comes off +112 (held at 0 in mode 2, or for hits with +8 bit 7), adds to the combo damage
   +778 (its best +780), and is the last hit +782. */
SFA_FUNC(088729C4, fighter_damage_apply) {
    gaddr a = ARG(0), f = ARG(1), hit = ARG(2);
    int32_t dmg = S16(HIT_DAMAGE);
    int32_t rule = S8(a + 790);
    int apply;
    switch (rule) {
    case 0: apply = 1; break;
    case 1: apply = S8(f + 126) >= 3; break;
    case 2: apply = S8(a + 80) != 0; break;
    case 3:
        if (S8(f + 791) == 0) {
            if (*W(f + 816) == 0) return;
            *B(f + 791) = 1;
            apply = 1;
        } else if (*W(f + 816) != 0) apply = 1;
        else if (S8(f + 126) < 2) { *B(f + 791) = 0; return; }
        else apply = 1;
        break;
    case 4: apply = *B(hit + 19) == 2; break;
    case 5: apply = S8(a + 135) != 0; break;
    default: apply = 1; break;
    }
    if (!apply || S8(f + 810) == 4) return;
    if (S8(f + 588) != 0) dmg = (int16_t)(dmg + (dmg >> 3));
    int32_t combo = S16(f + 778);
    *H(f + 112) = (uint16_t)(S16(f + 112) - dmg);
    int hold;
    if (S8(GAME + G_MODE) == 2) hold = 1;
    else hold = (*B(hit + 8) & 0x80) != 0;
    if (hold && S16(f + 112) < 0) *H(f + 112) = 0;
    combo += dmg;
    *H(f + 778) = (uint16_t)combo;
    *H(f + 782) = (uint16_t)dmg;
    if (S16(f + 780) < S16(f + 778)) *H(f + 780) = *H(f + 778);
}


void f_08821330(Cpu *c);

/* (fighter): unless +671, the fighters pushed apart: +238 of the opponent says how (1: they overlapped,
   both moved by the overlap; 2: past the screen's width, both moved back), the margin 0x18 when
   0x08A0588A is set. The answer is the routine pointer 0x08821330 gave. */
SFA_FUNC(08862FF0, fighters_push_apart) {
    gaddr f = ARG(0), opp = *W(f + 92);
    gaddr s[5] = { c->r[16], c->r[17], c->r[18], c->r[19], c->r[20] };
    int32_t margin = S8(0x08A0588Au) != 0 ? 0x18 : 0;
    c->r[16] = f; c->r[18] = (uint32_t)margin; c->r[19] = opp;
    if (S8(f + 671) == 0) {
        *B(opp + 238) = 0;
        gaddr left, right;
        if (S16(f + 18) < S16(opp + 18)) { left = f; right = opp; } else { left = opp; right = f; }
        c->r[17] = right; c->r[20] = left;
        ARG(0) = f;
        f_08821330(c);
        int32_t edge = S16(c->r[2] + 18);
        c->r[20] = (uint32_t)edge;
        int16_t d = (int16_t)(S16(left + 18) - S16(left + 232) - edge - margin);
        if (d < 0) {
            *H(f + 18) = (uint16_t)(S16(f + 18) - d);
            *H(opp + 18) = (uint16_t)(S16(opp + 18) - d);
            *B(opp + 238) = 1;
        } else {
            int16_t over = (int16_t)(S16(right + 18) - edge + S16(right + 232) + margin - 0x180);
            if (over >= 0) {
                *H(f + 18) = (uint16_t)(S16(f + 18) - over);
                *H(opp + 18) = (uint16_t)(S16(opp + 18) - over);
                *B(opp + 238) = 2;
            }
        }
    }
    c->r[16] = s[0]; c->r[17] = s[1]; c->r[18] = s[2]; c->r[19] = s[3]; c->r[20] = s[4];
}



void f_088347B4(Cpu *c);
void f_08879C8C(Cpu *c);
void f_0887A10C(Cpu *c);

/* (a, b, fighter): a new direction press (+362 not in +364) adds one to +341 and reloads +347 with 31;
   otherwise +347 counts down, at 0 also adding to +341, and in between +412 = 10 (0x088347B4). */
SFA_FUNC(088344E8, fighter_count_presses) {
    gaddr f = ARG(2);
    uint32_t m = ~(uint32_t)*H(f + 364) & *H(f + 362) & 0x3F0;
    ARG(0) = f;
    int again = m != 0;
    if (!again) {
        uint8_t n = (uint8_t)(*B(f + 347) - 1);
        *B(f + 347) = n;
        if (n != 0) {
            ARG(1) = 10;
            f_088347B4(c);
        } else again = 1;
    }
    if (again) {
        *B(f + 341) = (uint8_t)(S8(f + 341) + 1);
        *B(f + 347) = 0x1F;
        
    }
}

/* (fighter, script): script command: +492 from the script; past the level (+508) the block is left
   (0x08879C8C), otherwise read on (0x0887A10C). */
SFA_FUNC(08878ACC, fighter_script_cmd_492) {
    gaddr f = ARG(0), p = ARG(1);
    *H(f + 492) = (uint16_t)S16(p);
    int leave = S16(f + 508) < S16(f + 492);
    c->r[29] -= 0x20;
    ARG(0) = f; ARG(1) = p + 2; ARG(2) = p + 2;
    if (leave) f_08879C8C(c); else f_0887A10C(c);
    c->r[29] += 0x20;
}



void f_0886163C(Cpu *c);
void f_08861848(Cpu *c);

static void call1(Cpu *c, gaddr o, void (*fn)(Cpu *), uint32_t back) { ARG(0) = o; c->r[31] = back; fn(c); }

static void call2(Cpu *c, gaddr o, uint32_t n, void (*fn)(Cpu *), uint32_t back) {
    ARG(0) = o; ARG(1) = n; c->r[31] = back; fn(c);
}

static void frame_in(Cpu *c, uint32_t *ra) { *ra = c->r[31]; c->r[29] -= 0x20; *W(c->r[29] + 16) = *ra; }

static void frame_out_moves154(Cpu *c, uint32_t ra) { c->r[31] = ra; c->r[29] += 0x20; }

/* (fighter): step 0 picks move 0x22 (step 1); later, back to standing when the animation ends, else ticked. */
static void start_22_or_end(Cpu *c, uint32_t b_start, uint32_t b_stand, uint32_t b_tick) {
    gaddr o = ARG(0);
    uint32_t ra;
    uint32_t st = *B(o + 7);
    frame_in(c, &ra);
    if (st == 0) { *B(o + 7) = 1; call2(c, o, 0x22, f_0886163C, b_start); }
    else if (S8(o + 75) < 0) {
        *B(o + 4) = 1; *B(o + 5) = 0; *B(o + 6) = 0; *B(o + 7) = 0;
        call2(c, o, 0, f_0886163C, b_stand);
    } else call1(c, o, f_08861848, b_tick);
    frame_out_moves154(c, ra);
}

SFA_FUNC(089A2A80, move_start_22_or_end_b) { start_22_or_end(c, 0x089A2AA0u, 0x089A2AD0u, 0x089A2AE4u); }



void f_0886163C(Cpu *c);
void f_08862068(Cpu *c);

static void call1_moves172(Cpu *c, gaddr o, void (*fn)(Cpu *), uint32_t back) { ARG(0) = o; c->r[31] = back; fn(c); }

static void call2_moves172(Cpu *c, gaddr o, uint32_t n, void (*fn)(Cpu *), uint32_t back) {
    ARG(0) = o; ARG(1) = n; c->r[31] = back; fn(c);
}

static void enter(Cpu *c, gaddr o, uint32_t sv[2]) {
    sv[0] = c->r[16]; sv[1] = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = sv[0]; *W(c->r[29] + 20) = sv[1];
    c->r[16] = o;
}

static void leave(Cpu *c, const uint32_t sv[2]) { c->r[16] = sv[0]; c->r[31] = sv[1]; c->r[29] += 0x20; }

/* (fighter): guarding: step 1 / 0 / 3 / 0, +266 / +696 cleared, +543 = 5, 0x08862068, the guard
   (+78) from the held direction (+752 bit 1: 1, bit 0: -1, else 0) and move 0x10. */
SFA_FUNC(08861EDC, move_guard_start) {
    gaddr o = ARG(0); uint32_t sv[2];
    enter(c, o, sv);
    *B(o + 4) = 1; *B(o + 5) = 0; *B(o + 6) = 3; *B(o + 7) = 0;
    *B(o + 266) = 0; *B(o + 696) = 0; *B(o + 543) = 5;
    call1_moves172(c, o, f_08862068, 0x08861F1Cu);
    uint32_t h = *H(o + 752);
    *B(o + 78) = (h & 2) ? 1 : (h & 1) ? 0xFF : 0;
    call2_moves172(c, o, 0x10, f_0886163C, 0x08861F58u);
    leave(c, sv);
}



void f_08861848(Cpu *c);

/* The 0x20 frame these routines keep (the return address at +16, s0 at +16 / ra at +20 when s0 is kept). */
static void frame_out_shapes442(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

/* (obj): its count at +82 one down; when it reaches zero (at_zero) or does not (!at_zero), +372 is
 * cleared and the step at +7 moves on. Then f (obj). */
static void count_82_step_then(Cpu *c, int at_zero, GuestFn f, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S16(ARG(0) + 82) - 1;
    c->r[7] = c->r[6] << 16;
    c->r[5] = (uint32_t)((int32_t)c->r[7] >> 16);
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = (uint16_t)c->r[6];
    if ((c->r[5] == 0) == at_zero) {
        c->r[5] = *B(ARG(0) + 7);
        *B(ARG(0) + 372) = 0;
        c->r[5] += 1;
        *B(ARG(0) + 7) = (uint8_t)c->r[5];
    }
    c->r[31] = back; f(c);
    frame_out_shapes442(c);
}

/* (obj): when the round's flags at +o1 and +o2 are both clear, the obj's +fld one up. Then f (obj). */
static void up_if_both_clear(Cpu *c, uint32_t round, int o1, int o2, int fld, GuestFn f, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[5] = round;
    c->r[6] = (uint32_t)S8(round + o1);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[6] == 0) {
        c->r[5] = (uint32_t)S8(round + o2);
        if (c->r[5] == 0) {
            c->r[5] = *B(ARG(0) + fld) + 1u;
            *B(ARG(0) + fld) = (uint8_t)c->r[5];
        }
    }
    c->r[31] = back; f(c);
    frame_out_shapes442(c);
}

/* (fighter): its count at +82, if running, one down; when it runs out, the fighter's bit (1 << +337)
 * is set in the round's byte at +o. Then f (fighter). */
static void count_82_then_mark(Cpu *c, uint32_t round, int o, GuestFn f, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S16(ARG(0) + 82);
    *W(c->r[29] + 16) = c->r[31];
    int idle = c->r[5] == 0;
    c->r[5] -= 1;
    if (!idle) {
        c->r[6] = c->r[5] << 16;
        *H(ARG(0) + 82) = (uint16_t)c->r[5];
        c->r[5] = (uint32_t)((int32_t)c->r[6] >> 16);
        if (c->r[5] == 0) {
            c->r[5] = (uint32_t)S8(ARG(0) + 337);
            c->r[6] = 1;
            c->r[5] = 1u << (c->r[5] & 31);
            c->r[6] = round;
            c->r[7] = (uint32_t)S8(round + o);
            c->r[5] |= c->r[7];
            *B(round + o) = (uint8_t)c->r[5];
        }
    }
    c->r[31] = back; f(c);
    frame_out_shapes442(c);
}

/* count82_step_at_zero */
SFA_FUNC(0885F8C8, count_82_0885F8C8) { count_82_step_then(c, 1, f_08861848, 0x0885F900u); }

SFA_FUNC(0885FCAC, count_82_0885FCAC) { count_82_step_then(c, 1, f_08861848, 0x0885FCE4u); }

/* count82_step_unless_zero */
SFA_FUNC(0885FF9C, count_82_0885FF9C) { count_82_step_then(c, 0, f_08861848, 0x0885FFD4u); }

SFA_FUNC(08860100, count_82_08860100) { count_82_step_then(c, 0, f_08861848, 0x08860138u); }

SFA_FUNC(08860264, count_82_08860264) { count_82_step_then(c, 0, f_08861848, 0x0886029Cu); }

SFA_FUNC(088603C8, count_82_088603C8) { count_82_step_then(c, 0, f_08861848, 0x08860400u); }

SFA_FUNC(08860528, count_82_08860528) { count_82_step_then(c, 0, f_08861848, 0x08860560u); }

SFA_FUNC(0886064C, count_82_0886064C) { count_82_step_then(c, 0, f_08861848, 0x08860684u); }

SFA_FUNC(088609F4, count_82_088609F4) { count_82_step_then(c, 0, f_08861848, 0x08860A2Cu); }

SFA_FUNC(08860E44, count_82_08860E44) { count_82_step_then(c, 0, f_08861848, 0x08860E7Cu); }

SFA_FUNC(08966950, quiet_up_08966950) { up_if_both_clear(c, 0x092E1228u, 36, 28, 6, f_08861848, 0x0896698Cu); }

SFA_FUNC(08966A58, count_82_mark_08966A58) { count_82_then_mark(c, 0x092E1228u, 11, f_08861848, 0x08966AA8u); }

SFA_FUNC(089A2938, count_82_mark_089A2938) { count_82_then_mark(c, 0x092E1228u, 11, f_08861848, 0x089A2988u); }



#define CAMERA_LAYER 0x092E88A0u
#define SIDE_BANKS   0x092E89E8u   /* a sound bank per side */
#define SIDE_VOLUMES 0x08A22D20u   /* s8, four per setting (BATTLE +56) */

void f_0880A0BC(Cpu *c);

static void queue(Cpu *c, uint32_t bank, uint32_t vol, uint32_t cue, uint32_t pan, uint32_t back) {
    uint32_t ra = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = ra;
    ARG(0) = bank; ARG(1) = vol; ARG(2) = cue; ARG(3) = pan;
    c->r[31] = back; f_0880A0BC(c);
    c->r[31] = ra;
    c->r[29] += 0x20;
}

/* (volume, cue, pan): the cue queued from bank 0. */
SFA_FUNC(0887C4CC, sound_cue) {
    queue(c, 0, ARG(0), ARG(1) & 0xFFFF, (uint32_t)(int32_t)(int16_t)ARG(2), 0x0887C4ECu);
}

/* (object, side, cue): the cue queued with the side's volume for the current setting, panned by the
   object's x against the camera (+18, held to -192 .. 575); cues of group 2 and up come from the side's
   own bank. */
SFA_FUNC(0887C408, sound_cue_from) {
    gaddr o = ARG(0);
    uint32_t side = ARG(1), cue = ARG(2);
    int32_t x = (int16_t)(S16(o + 18) - S16(CAMERA_LAYER + 18));
    int32_t vol = (int8_t)*B(SIDE_VOLUMES + ((uint32_t)S16(BATTLE + 56) << 2) + side);
    int32_t grp = (int32_t)(cue & 0xFF00) >> 8;
    if (x < -192) x = -192;
    else if (x >= 576) x = 0x23F;
    uint32_t bank = grp < 2 ? 0 : *W(SIDE_BANKS + (side << 2));
    c->r[8] = cue & 0xFFFF;
    queue(c, bank, (uint32_t)vol, cue & 0xFFFF, (uint32_t)x, 0x0887C4C0u);
}


void f_08877258(Cpu *c);
void f_088774A8(Cpu *c);
void f_0887A188(Cpu *c);
void f_0887A1D8(Cpu *c);
void f_0887A400(Cpu *c);
void f_0887B308(Cpu *c);

/* (fighter, x): a chance by level from 0x08A227A0; taken, the script restarted (0x0887A1D8), otherwise one
   started at random (0x0887A188). */
SFA_FUNC(0887A2A4, fighter_restart_or_random) {
    gaddr f = ARG(0);
    uint32_t x = ARG(1), s16 = c->r[16], s17 = c->r[17];
    c->r[16] = x; c->r[17] = f;
    ARG(1) = 0x08A227A0u;
    f_08877258(c);
    ARG(0) = f; ARG(1) = x;
    if (c->r[2] != 0) f_0887A1D8(c);
    else f_0887A188(c);
    c->r[16] = s16; c->r[17] = s17;
}

/* (fighter): the CPU's first script (+480) and first command (+481) the first time, then the step
   by +482 (0x0887A400). */
SFA_FUNC(088773E8, fighter_cpu_script_frame) {
    gaddr f = ARG(0), s16 = c->r[16];
    c->r[16] = f;
    if (*B(f + 480) == 0) {
        *B(f + 480) = 1;
        ARG(0) = f;
        f_0887B308(c);
    }
    if (*B(f + 481) == 0) {
        uint32_t at = *W(f + 520);
        *B(f + 481) = 1;
        *W(f + 528) = at;
        ARG(0) = f; ARG(1) = at;
        f_088774A8(c);
    }
    ARG(0) = f;
    f_0887A400(c);
    c->r[16] = s16;
}



SFA_FUNC(0885F85C, step_0885F85C) { run_step(c, *B(ARG(0) + 7), 0x08A193E4u, 5, 0x0885F884u); }

SFA_FUNC(0885F954, step_0885F954) { run_step(c, *B(ARG(0) + 7), 0x08A193F0u, 5, 0x0885F97Cu); }

SFA_FUNC(0885FAAC, step_0885FAAC) { run_step(c, *B(ARG(0) + 7), 0x08A19400u, 5, 0x0885FAD4u); }

SFA_FUNC(0885FC40, step_0885FC40) { run_step(c, *B(ARG(0) + 7), 0x08A19410u, 5, 0x0885FC68u); }

SFA_FUNC(0885FD38, step_0885FD38) { run_step(c, *B(ARG(0) + 7), 0x08A1941Cu, 5, 0x0885FD60u); }

SFA_FUNC(0885FF0C, step_0885FF0C) { run_step(c, *B(ARG(0) + 7), 0x08A19430u, 5, 0x0885FF34u); }

SFA_FUNC(08860070, step_08860070) { run_step(c, *B(ARG(0) + 7), 0x08A19440u, 5, 0x08860098u); }

SFA_FUNC(088601D4, step_088601D4) { run_step(c, *B(ARG(0) + 7), 0x08A19450u, 5, 0x088601FCu); }

SFA_FUNC(08860338, step_08860338) { run_step(c, *B(ARG(0) + 7), 0x08A19460u, 5, 0x08860360u); }

SFA_FUNC(0886049C, step_0886049C) { run_step(c, *B(ARG(0) + 7), 0x08A19470u, 5, 0x088604C4u); }

SFA_FUNC(088605B4, step_088605B4) { run_step(c, *B(ARG(0) + 7), 0x08A1947Cu, 5, 0x088605DCu); }

SFA_FUNC(08860724, step_08860724) { run_step(c, *B(ARG(0) + 7), 0x08A1948Cu, 5, 0x0886074Cu); }

SFA_FUNC(0886095C, step_0886095C) { run_step(c, *B(ARG(0) + 7), 0x08A19498u, 5, 0x08860984u); }

SFA_FUNC(08860AC8, step_08860AC8) { run_step(c, *B(ARG(0) + 7), 0x08A194A8u, 5, 0x08860AF0u); }

SFA_FUNC(08860C50, step_08860C50) { run_step(c, *B(ARG(0) + 7), 0x08A194B4u, 5, 0x08860C78u); }

SFA_FUNC(08860DBC, step_08860DBC) { run_step(c, *B(ARG(0) + 7), 0x08A194C4u, 5, 0x08860DE4u); }

SFA_FUNC(089668EC, step_089668EC) { run_step(c, *B(ARG(0) + 6), 0x08A8B744u, 5, 0x08966914u); }

SFA_FUNC(089A27F0, step_089A27F0) { run_step(c, (uint32_t)S8(ARG(0) + 692), 0x08A9D46Cu, 5, 0x089A2818u); }

SFA_FUNC(089A2860, step_089A2860) { run_step(c, *B(ARG(0) + 7), 0x08A9D498u, 5, 0x089A2888u); }

SFA_FUNC(089A2994, step_089A2994) { run_step(c, *B(ARG(0) + 7), 0x08A9D4ACu, 5, 0x089A29BCu); }



/* (fighter): +698 = 1 and +117 = a fixed value. */
static void mark_698_117(gaddr f, uint8_t v) { *B(f + 117) = v; *B(f + 698) = 1; }

/* (fighter, other): +117 = the other's +13. */
SFA_FUNC(08871954, take_13_as_117) { *B(ARG(0) + 117) = *B(ARG(1) + 13); }

SFA_FUNC(08871960, mark_698_take_13_b) { gaddr f = ARG(0); *B(f + 698) = 1; *B(f + 117) = *B(ARG(1) + 13); }

SFA_FUNC(0887199C, mark_698_117_0D_b) { mark_698_117(ARG(0), 0x0D); }

SFA_FUNC(08871974, mark_698_117_15) { mark_698_117(ARG(0), 0x15); }

SFA_FUNC(08871988, mark_698_117_18) { mark_698_117(ARG(0), 0x18); }

SFA_FUNC(08871A30, mark_698_117_21) { mark_698_117(ARG(0), 0x21); }

/* (fighter): 1 when +494 has reached +508. */
SFA_FUNC(08876B48, count_494_reached_508) { gaddr f = ARG(0); RETURN(!(S16(f + 494) < S16(f + 508))); }



#define WRAP20(back, fn) wrap(c, 0x20, 16, back, fn)

void f_08863168(Cpu *c);
void f_0886DC3C(Cpu *c);
void f_0887A10C(Cpu *c);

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

/* (fighter): +123 cleared, then 0x0886DC3C. */
SFA_FUNC(08863114, clear_123_then_0886DC3C) { *B(ARG(0) + 123) = 0; WRAP20(0x08863124u, f_0886DC3C); }

/* (x): 0x08863168 (x, 0) / (x, 1). */
SFA_FUNC(08863130, call_08863168_0) { ARG(1) = 0; WRAP20(0x08863140u, f_08863168); }

SFA_FUNC(0886314C, call_08863168_1) { ARG(1) = 1; WRAP20(0x0886315Cu, f_08863168); }

/* (fighter): +550 cleared, then 0x0887A10C. */
SFA_FUNC(0887A078, clear_550_then_0887A10C) { *B(ARG(0) + 550) = 0; WRAP20(0x0887A088u, f_0887A10C); }

/* (fighter): +506 counted down; 1 once it is 0 (then left at 0), else 0. */
SFA_FUNC(08876B5C, count_down_506) {
    gaddr f = ARG(0);
    int16_t v = S16(f + 506);
    if (v == 0) { RETURN(1); return; }
    *H(f + 506) = (uint16_t)(v - 1);
    RETURN(0);
}

