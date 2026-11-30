/* Short move steps built round the animation's tick: a little work before or after it (a timer, a
 * fall, a frame's cue), a landing, and moves picked as a step begins.
 *
 * Calls set only the arguments the PSP code sets; the rest are left as they are.
 *
 * Offsets stay numbers until something shows what they are.
 */
#include "../decomp.h"
#include "../guest_mem.h"

void f_08861848(Cpu *c);   /* (fighter): its animation ticked */
void f_0885F0F8(Cpu *c); void f_0885CE18(Cpu *c); void f_088F501C(Cpu *c); void f_08903954(Cpu *c);
void f_08908C04(Cpu *c); void f_08908BA8(Cpu *c);
void f_0887C614(Cpu *c);   /* (fighter): the landing's sound */
void f_08861674(Cpu *c);   /* (fighter, n): its move n */
void f_088616EC(Cpu *c);   /* (fighter, n): its animation n of the second list */
void f_0886163C(Cpu *c);   /* (fighter, n) */

#define F_STEP         7
#define F_PART         6
#define F_FACING       11
#define F_Y            20            /* a word, 16.16; the whole pixels at +22 */
#define F_AIRBORNE     73
#define F_ANIM_ENDED   75            /* s8: below zero, the animation is over */
#define F_CUE          77            /* s8: a frame's cue */
#define F_78           78
#define F_SPEED_Y      100
#define F_BRAKE_Y      108
#define F_LANDINGS     125
#define F_FLOOR        132           /* s16 */
#define F_193          193
#define F_STRENGTH     194
#define F_198          198
#define F_543          543
#define F_599          599
#define F_TOWARDS      697
#define F_MARK         0x334         /* +2 a timer, +3 */

static void step_on(gaddr fighter) { *B(fighter + F_STEP) = (uint8_t)(*B(fighter + F_STEP) + 1); }
static void tick(Cpu *c, gaddr fighter) { ARG(0) = fighter; f_08861848(c); }

/* ---- a little work, then the tick ------------------------------------------------------------- */

/* (fighter): the mark's timer counts down, the next step when it runs out; ticked. */
SFA_FUNC(0890A660, move_tick_mark_timer) {
    gaddr fighter = ARG(0);
    int8_t t = (int8_t)(S8(fighter + F_MARK + 2) - 1);
    *B(fighter + F_MARK + 2) = (uint8_t)t;
    if (t < 0) step_on(fighter);
    f_08861848(c);
}

/* (fighter): it falls (its rise slowed); the next step once it comes down; ticked. */
SFA_FUNC(0893175C, move_tick_fall_next) {
    gaddr fighter = ARG(0);
    *W(fighter + F_Y) = *W(fighter + F_Y) + *W(fighter + F_SPEED_Y);
    uint32_t v = *W(fighter + F_SPEED_Y) + *W(fighter + F_BRAKE_Y);
    *W(fighter + F_SPEED_Y) = v;
    if ((int32_t)v < 0) step_on(fighter);
    f_08861848(c);
}

/* (fighter): at the cue's end the next part, in the air, falling from rest by 0x2000; ticked. */
SFA_FUNC(08933974, move_tick_77_hop) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_CUE) == 0) {
        *B(fighter + F_PART) = (uint8_t)(*B(fighter + F_PART) + 1);
        *B(fighter + F_AIRBORNE) = 1;
        *W(fighter + F_SPEED_Y) = 0; *W(fighter + F_BRAKE_Y) = 0xFFFFE000u;
    }
    f_08861848(c);
}

/* (fighter): at the cue's end the next step, in the air, +198 its strength + 5; ticked. */
SFA_FUNC(08949FCC, move_tick_77_198) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_CUE) == 0) {
        step_on(fighter);
        *B(fighter + F_AIRBORNE) = 1;
        *B(fighter + F_198) = (uint8_t)(S8(fighter + F_STRENGTH) + 5);
    }
    f_08861848(c);
}

/* (fighter): facing the opponent unless +599 is set; then 0x0885F0F8. */
SFA_FUNC(0885F0C8, move_dir_then_tick) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_599) == 0) *B(fighter + F_FACING) = *B(fighter + F_TOWARDS);
    f_0885F0F8(c);
}

/* (fighter): on the ground (+73 = -1) one landing more, held down to its floor; then 0x0885CE18. */
SFA_FUNC(0885C374, move_land_count) {
    gaddr fighter = ARG(0);
    int32_t n = S8(fighter + F_LANDINGS);
    *B(fighter + F_AIRBORNE) = 0xFF;
    int32_t floor = S16(fighter + F_FLOOR), y = S16(fighter + F_Y + 2);
    *B(fighter + F_LANDINGS) = (uint8_t)(n + 1);
    if (floor >= y) *H(fighter + F_Y + 2) = (uint16_t)floor;
    f_0885CE18(c);
}

/* (fighter): without a cue step 2 in the air; 0x08903954 and ticked. */
SFA_FUNC(0890381C, move_flag_then_tick) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_CUE) == 0) { *B(fighter + F_STEP) = 2; *B(fighter + F_AIRBORNE) = 1; }
    ARG(0) = fighter; f_08903954(c);
    tick(c, fighter);
}

/* (fighter): 0x08908C04; the next step when 0x08908BA8 is negative; ticked. */
SFA_FUNC(08906C34, move_check2_then_tick) {
    gaddr fighter = ARG(0);
    f_08908C04(c);
    ARG(0) = fighter; f_08908BA8(c);
    if ((int32_t)c->r[2] < 0) step_on(fighter);
    tick(c, fighter);
}

/* (fighter): the next step on the ground, +543 = 5, the landing's sound, ticked. */
SFA_FUNC(0890A2F8, move_step_cue_tick) {
    gaddr fighter = ARG(0);
    step_on(fighter);
    *B(fighter + F_AIRBORNE) = 0; *B(fighter + F_543) = 5;
    ARG(0) = fighter; f_0887C614(c);
    tick(c, fighter);
}

/* ---- the tick, then a little work ------------------------------------------------------------- */

/* (fighter): ticked; on the cue the next step, 0x28 higher. */
static void tick_then_rise(Cpu *c) {
    gaddr fighter = ARG(0);
    tick(c, fighter);
    if (S8(fighter + F_CUE) != 0) { step_on(fighter); *H(fighter + F_Y + 2) = (uint16_t)(S16(fighter + F_Y + 2) + 0x28); }
}
SFA_FUNC(0895DBE4, move_tick_then_rise) { tick_then_rise(c); }
SFA_FUNC(08995714, move_tick_then_rise_b) { tick_then_rise(c); }

/* (fighter): ticked; on the cue the next step in the air, the cue taken. */
SFA_FUNC(0896DF5C, move_tick_then_take) {
    gaddr fighter = ARG(0);
    tick(c, fighter);
    if (S8(fighter + F_CUE) != 0) { step_on(fighter); *B(fighter + F_AIRBORNE) = 1; *B(fighter + F_CUE) = 0; }
}

/* (fighter): ticked; a cue is taken (a negative one gives step 4), then 0x088F501C. */
SFA_FUNC(088F4E04, move_tick_then_flag) {
    gaddr fighter = ARG(0);
    tick(c, fighter);
    int32_t cue = S8(fighter + F_CUE);
    if (cue == 0) return;
    if (cue < 0) *B(fighter + F_STEP) = 4;
    *B(fighter + F_CUE) = 0;
    ARG(0) = fighter; f_088F501C(c);
}

/* (fighter): ticked until a cue; then the next step and the mark's +3 = 10. */
SFA_FUNC(0890B958, move_tick_until_flag) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_CUE) == 0) { f_08861848(c); return; }
    step_on(fighter);
    *B(fighter + F_MARK + 3) = 10;
}

/* (fighter): at the animation's end the next step with move 0x23; else ticked. */
SFA_FUNC(0896B6F0, move_end_then_23) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_ANIM_ENDED) < 0) { step_on(fighter); ARG(1) = 0x23; f_0886163C(c); }
    else f_08861848(c);
}

/* ---- landings and picks ----------------------------------------------------------------------- */

/* (fighter): move 0x12 (0x18 with +78; 3 more with +193) plus its strength. */
SFA_FUNC(0890FB68, move_pick_by_flags) {
    gaddr fighter = ARG(0);
    uint32_t n = S8(fighter + F_78) != 0 ? 0x18 : 0x12;
    if (S8(fighter + F_193) != 0) n = (n + 3) & 0xFFFF;
    ARG(1) = (n + (uint32_t)S8(fighter + F_STRENGTH)) & 0xFFFF;
    f_08861674(c);
}

/* (fighter): step `step`, the landing's sound, on its floor, and the animation 0x30. */
static void land_30(Cpu *c, uint8_t step) {
    gaddr fighter = ARG(0);
    *B(fighter + F_STEP) = step;
    ARG(0) = fighter; f_0887C614(c);
    int32_t y = S16(fighter + F_FLOOR);
    *H(fighter + F_Y) = 0; *H(fighter + F_Y + 2) = (uint16_t)y;
    ARG(0) = fighter; ARG(1) = 0x30; f_088616EC(c);
}
SFA_FUNC(08921940, move_land_30_7) { land_30(c, 7); }
SFA_FUNC(08922AC0, move_land_30_4) { land_30(c, 4); }

/* ---- a leap aimed by distance, and shots thrown on a cue -------------------------------------- */

void f_08822D2C(Cpu *c);   /* (fighter, list, 0): a shot made for it */
void f_08963B64(Cpu *c);   /* (fighter, shot): set up */

#define F_TIMER        82            /* s16 */
#define F_SPEED_X      96
#define F_BRAKE_X      104
#define F_HIT_STOPPED  123
#define F_281          281
#define F_SHOT         228
#define F_SHOTS_OUT    536
#define F_OPPONENT     92

/* (fighter): at the animation's end a leap 48 up toward the opponent: the next step, its timer the
   strength + 2, facing it, its speeds 3/64 of the height to 16 above its floor and of the distance
   along, no slowing, +123 cleared, +281 = -1, and the animation 0x26 + strength (3 more from 33 pixels
   of distance, 6 more from 177); else ticked. */
SFA_FUNC(0896E9DC, move_leap_by_distance) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_ANIM_ENDED) >= 0) { f_08861848(c); return; }
    int32_t y = S16(fighter + F_Y + 2);
    int32_t floor = S16(fighter + F_FLOOR);
    *H(fighter + F_Y + 2) = (uint16_t)(y + 0x30);
    int32_t strength = S8(fighter + F_STRENGTH);
    step_on(fighter);
    *H(fighter + F_TIMER) = (uint16_t)(strength + 2);
    *B(fighter + F_FACING) = (uint8_t)S8(fighter + F_TOWARDS);
    uint32_t target = ((uint32_t)(uint16_t)floor << 16) + 0x100000u;
    int32_t up = (int32_t)(target - *W(fighter + F_Y)) >> 6;
    *W(fighter + F_SPEED_Y) = (uint32_t)(up + up + up);
    uint32_t dx = *W(*W(fighter + F_OPPONENT) + 16) - *W(fighter + 16);
    if ((int32_t)dx < 0) dx = 0u - dx;
    int32_t along = (int32_t)dx >> 6;
    *W(fighter + F_SPEED_X) = (uint32_t)(along + along + along);
    *W(fighter + F_BRAKE_Y) = 0; *W(fighter + F_BRAKE_X) = 0; *B(fighter + F_HIT_STOPPED) = 0;
    int32_t pixels = (int16_t)(dx >> 16);
    *B(fighter + F_281) = 0xFF;
    uint32_t more = pixels < 33 ? 0 : pixels < 177 ? 3 : 6;
    ARG(0) = fighter; ARG(1) = (more + (uint32_t)strength + 0x26) & 0xFFFF; f_088616EC(c);
}

/* (fighter): ticked; on a cue the next step, its timer at 3, and a shot of list 0 (set up by
   0x08963B64; for special 0xA its +346 eleven on), kept at +228 and counted; with +251 set and +286 at
   +662 or more a second one, its +280 = +662. */
SFA_FUNC(08963A54, move_flag_projectiles_0) {
    gaddr fighter = ARG(0);
    tick(c, fighter);
    if (S8(fighter + F_CUE) == 0) return;
    step_on(fighter);
    *H(fighter + F_TIMER) = 3;
    for (int second = 0; second < 2; second++) {
        if (second && !(S8(fighter + 251) != 0 && S16(fighter + 286) >= S16(fighter + 662))) return;
        ARG(0) = fighter; ARG(1) = 0; ARG(2) = 0; f_08822D2C(c);
        gaddr shot = c->r[2];
        if (shot == 0) return;
        ARG(0) = fighter; ARG(1) = shot; f_08963B64(c);
        if (second) *B(shot + 280) = (uint8_t)S16(fighter + 662);
        if (S8(fighter + 236) == 0xA) *B(shot + 346) = (uint8_t)(S8(shot + 346) + 0xB);
        uint32_t out = *B(fighter + F_SHOTS_OUT);
        *W(fighter + F_SHOT) = shot;
        *B(fighter + F_SHOTS_OUT) = (uint8_t)(out + 1);
    }
}

/* ---- more short steps --------------------------------------------------------------------------- */

void f_089145C8(Cpu *c); void f_089145F8(Cpu *c); void f_089B01BC(Cpu *c); void f_089B0244(Cpu *c);
void f_0886E294(Cpu *c); void f_0899CF0C(Cpu *c); void f_088D3D94(Cpu *c); void f_088EF7F8(Cpu *c);
void f_088EF6D4(Cpu *c); void f_08837098(Cpu *c); void f_08939BF4(Cpu *c);

#define F_FLAG_76      76            /* s8: a second frame flag */
#define F_SPEED_Y_AT   100
#define F_BRAKE_Y_AT   108
#define F_IS_CPU       373
#define F_CHOICE       386

/* (fighter): step 0 starts the move, later steps run it. */
static void start_or_run(Cpu *c, GuestFunc start, GuestFunc run) {
    if (*B(ARG(0) + F_STEP) == 0) start(c);
    else run(c);
}
SFA_FUNC(0891458C, move_dispatch_a) { start_or_run(c, f_089145C8, f_089145F8); }
SFA_FUNC(089B0208, move_dispatch_b) { start_or_run(c, f_089B0244, f_089B01BC); }

/* (fighter): at the cue's end the next step, 3.0 along and 5.0 up, falling by 0x8000; ticked. */
SFA_FUNC(0899BF98, move_tick_77_jump2) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_CUE) == 0) {
        step_on(fighter);
        *W(fighter + F_SPEED_X) = 0x30000; *W(fighter + F_BRAKE_X) = 0;
        *W(fighter + F_SPEED_Y_AT) = 0x50000; *W(fighter + F_BRAKE_Y_AT) = 0xFFFF8000u;
    }
    f_08861848(c);
}

/* (fighter): on the cue the next step, 2.5 back and 5.5 up, falling by 0x5000; ticked. */
SFA_FUNC(0890F978, move_tick_77_bounce) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_CUE) != 0) {
        step_on(fighter);
        *W(fighter + F_SPEED_X) = 0xFFFD8000u; *W(fighter + F_BRAKE_X) = 0;
        *W(fighter + F_SPEED_Y_AT) = 0x58000; *W(fighter + F_BRAKE_Y_AT) = 0xFFFFB000u;
    }
    f_08861848(c);
}

/* (fighter): it slides along its facing by its x step, slowing until it would turn back (then both
   cleared); ticked. */
SFA_FUNC(088F0C48, move_tick_slide) {
    gaddr fighter = ARG(0);
    uint32_t v = *W(fighter + F_SPEED_X);
    if (*B(fighter + F_FACING) == 0) *W(fighter + 16) = *W(fighter + 16) - v;
    else *W(fighter + 16) = *W(fighter + 16) + v;
    v += *W(fighter + F_BRAKE_X);
    *W(fighter + F_SPEED_X) = v;
    if ((int32_t)v < 0) { *W(fighter + F_SPEED_X) = 0; *W(fighter + F_BRAKE_X) = 0; }
    f_08861848(c);
}

/* (fighter): a hit (+123) taken marks the opponent's +127 = 4; a cue's low four bits taken move it on a
   step; ticked. */
SFA_FUNC(0891B2F8, move_tick_123_flag) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_HIT_STOPPED) != 0) { *B(fighter + F_HIT_STOPPED) = 0; *B(*W(fighter + F_OPPONENT) + 127) = 4; }
    if (S8(fighter + F_CUE) & 0xF) { *B(fighter + F_CUE) = 0; step_on(fighter); }
    f_08861848(c);
}

/* (fighter): ticked; at the cue's end the next step, falling at 1.5 and by 0x4C00. */
static void tick_then_drop(Cpu *c) {
    gaddr fighter = ARG(0);
    tick(c, fighter);
    if (S8(fighter + F_CUE) == 0) { step_on(fighter); *W(fighter + F_SPEED_Y_AT) = 0xFFFE8000u; *W(fighter + F_BRAKE_Y_AT) = 0xFFFFB400u; }
}
SFA_FUNC(089A6924, move_tick_then_drop) { tick_then_drop(c); }
SFA_FUNC(089A7E10, move_tick_then_drop_b) { tick_then_drop(c); }

/* (fighter): ticked; at the second flag's end the next step, +237 cleared and +573 = strength x 2 + 4. */
SFA_FUNC(089A7B98, move_tick_then_573) {
    gaddr fighter = ARG(0);
    tick(c, fighter);
    if (S8(fighter + F_FLAG_76) == 0) { step_on(fighter); *B(fighter + 237) = 0; *B(fighter + 573) = (uint8_t)((S8(fighter + F_STRENGTH) << 1) + 4); }
}

/* (fighter): ticked; on the cue the next step, 0x2A along its facing. */
SFA_FUNC(08908A7C, move_tick_then_shift) {
    gaddr fighter = ARG(0);
    tick(c, fighter);
    if (S8(fighter + F_CUE) != 0) {
        step_on(fighter);
        *H(fighter + 18) = (uint16_t)(S16(fighter + 18) + (*B(fighter + F_FACING) == 0 ? -0x2A : 0x2A));
    }
}

/* (fighter): its timer cleared (30 on the second side against the same character), the next step and
   move 0x22. */
SFA_FUNC(089C60EC, move_wait_by_opponent) {
    gaddr fighter = ARG(0), other = *W(fighter + F_OPPONENT);
    *H(fighter + F_TIMER) = 0;
    if (S8(fighter + 338) == S8(other + 338) && S8(fighter + 337) != 0) *H(fighter + F_TIMER) = 0x1E;
    step_on(fighter);
    ARG(1) = 0x22; f_0886163C(c);
}

/* (fighter): at the cue's end step 3, +237 cleared, 0x0886E294 and (without +81) +573 = 12; ticked. */
SFA_FUNC(088F4DB0, move_flag_or_recover) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_CUE) == 0) {
        *B(fighter + F_STEP) = 3; *B(fighter + 237) = 0;
        ARG(0) = fighter; f_0886E294(c);
        if (S8(fighter + 81) == 0) *B(fighter + 573) = 0xC;
    }
    tick(c, fighter);
}

/* (fighter): the next step in the air, 4.0 along and 9.0 up falling by 0x7000, move 0x13 + 2 x its
   strength. */
SFA_FUNC(089078C0, move_jump_13) {
    gaddr fighter = ARG(0);
    step_on(fighter);
    *B(fighter + F_AIRBORNE) = 1;
    *W(fighter + F_SPEED_X) = 0x40000; *W(fighter + F_BRAKE_X) = 0; *W(fighter + F_SPEED_Y_AT) = 0x90000;
    int32_t strength = S8(fighter + F_STRENGTH);
    *W(fighter + F_BRAKE_Y_AT) = 0xFFFF9000u;
    ARG(1) = (uint32_t)(strength << 1) + 0x13; f_088616EC(c);
}

/* (fighter): at the animation's end the next step in the air, +123 cleared and move 0xB; else ticked. */
static void end_then_b(Cpu *c) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_ANIM_ENDED) >= 0) { f_08861848(c); return; }
    step_on(fighter); *B(fighter + F_AIRBORNE) = 1; *B(fighter + F_HIT_STOPPED) = 0;
    ARG(1) = 0xB; f_088616EC(c);
}
SFA_FUNC(089213CC, move_end_then_b) { end_then_b(c); }
SFA_FUNC(0892288C, move_end_then_b2) { end_then_b(c); }

/* (fighter): 0x0899CF0C; at the animation's end the next step with move 0x1A, else ticked. */
SFA_FUNC(0899BF44, move_helper_end_1a) {
    gaddr fighter = ARG(0);
    f_0899CF0C(c);
    if (S8(fighter + F_ANIM_ENDED) < 0) { step_on(fighter); ARG(0) = fighter; ARG(1) = 0x1A; f_088616EC(c); }
    else tick(c, fighter);
}

/* (shot): the next step, its fighter's shots out one fewer and let go of it; without +141 its animation
   4 of 0x08AB2FDC. */
SFA_FUNC(089CBD40, effect_release) {
    gaddr shot = ARG(0), fighter = *W(shot + 88);
    *B(shot + 5) = (uint8_t)(*B(shot + 5) + 1);
    *B(fighter + F_SHOTS_OUT) = (uint8_t)(*B(fighter + F_SHOTS_OUT) - 1);
    if (*W(fighter + F_SHOT) == shot) *W(fighter + F_SHOT) = 0;
    if (S8(shot + 141) == 0) { ARG(1) = 0x08AB2FDCu; ARG(2) = 4; f_088D3D94(c); }
}

/* (fighter): step 5, facing away from the wall it is at (+238: 1 -> 0, else 1), the landing's sound and
   move 0x30. */
SFA_FUNC(08864204, move_turn_30) {
    gaddr fighter = ARG(0);
    *B(fighter + F_STEP) = 5;
    *B(fighter + F_FACING) = S8(fighter + 238) == 1 ? 0 : 1;
    ARG(0) = fighter; f_0887C614(c);
    ARG(0) = fighter; ARG(1) = 0x30; f_0886163C(c);
}

/* (fighter): 0x088EF7F8; on its floor it lands (0x088EF6D4), else ticked until a cue. */
SFA_FUNC(088EF67C, move_fall_or_land) {
    gaddr fighter = ARG(0);
    f_088EF7F8(c);
    if (S16(fighter + F_FLOOR) >= S16(fighter + F_Y + 2)) { ARG(0) = fighter; f_088EF6D4(c); }
    else if (S8(fighter + F_CUE) == 0) tick(c, fighter);
}

/* (fighter): landed: step 5 on its floor, +262, the air and the fraction of y cleared, the landing's
   sound and move 0xB. */
SFA_FUNC(089070C4, move_land_b) {
    gaddr fighter = ARG(0);
    int32_t y = S16(fighter + F_FLOOR);
    *B(fighter + F_STEP) = 5; *H(fighter + F_Y + 2) = (uint16_t)y;
    *B(fighter + 262) = 0; *B(fighter + F_AIRBORNE) = 0; *H(fighter + F_Y) = 0;
    ARG(0) = fighter; f_0887C614(c);
    ARG(0) = fighter; ARG(1) = 0xB; f_088616EC(c);
}

/* (fighter): step 2 (3 for the computer), slowing by 0.5, its timer at 8, move 0xD (0x33 with no choice
   made). */
SFA_FUNC(08911058, move_knock_d) {
    gaddr fighter = ARG(0);
    *B(fighter + F_STEP) = S8(fighter + F_IS_CPU) != 0 ? 3 : 2;
    *W(fighter + F_BRAKE_X) = 0xFFFF8000u;
    int32_t choice = S8(fighter + F_CHOICE);
    *H(fighter + F_TIMER) = 8;
    ARG(1) = (choice & 0x80) ? 0x33 : 0xD; f_088616EC(c);
}

/* (fighter): the next step, +0x3C0 cleared, +262 = 1, the move counted, 0x08939BF4 and the animation
   0x20. */
SFA_FUNC(0893878C, move_step_20) {
    gaddr fighter = ARG(0);
    step_on(fighter);
    *B(fighter + 0x3A0 + 32) = 0;
    *B(fighter + 262) = 1;
    ARG(0) = fighter; f_08837098(c);
    ARG(0) = fighter; f_08939BF4(c);
    ARG(0) = fighter; ARG(1) = 0x20; f_088616EC(c);
}

/* ---- standing again at the animation's end, landings, jumps ------------------------------------- */

void f_08861724(Cpu *c);   /* (fighter, n): an animation of list 2 */
void f_0886E3CC(Cpu *c);   /* (fighter, a, b): the shake */
void f_08931A94(Cpu *c);

/* (fighter): back to standing (state 1 / 0 / 0 / 0, move 0, and its +`extra` cleared when given) at the
   animation's end; else ticked. */
static void end_or_tick(Cpu *c, uint32_t extra) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_ANIM_ENDED) >= 0) { f_08861848(c); return; }
    *B(fighter + 4) = 1; *B(fighter + 5) = 0; *B(fighter + 6) = 0; *B(fighter + 7) = 0;
    if (extra) *B(fighter + extra) = 0;
    ARG(1) = 0; f_0886163C(c);
}
SFA_FUNC(0893BC3C, move_end_or_tick_h) { end_or_tick(c, 0); }
SFA_FUNC(08948810, move_end_or_tick_i) { end_or_tick(c, 0); }
SFA_FUNC(089B01BC, move_end_or_tick_j) { end_or_tick(c, 0); }
SFA_FUNC(0897AA00, move_end_or_tick_k) { end_or_tick(c, 0); }
SFA_FUNC(0898976C, move_end_or_tick_l) { end_or_tick(c, 0); }
SFA_FUNC(089145F8, move_end_or_tick_372) { end_or_tick(c, 372); }
SFA_FUNC(0896B738, move_end_or_tick_656) { end_or_tick(c, 656); }

/* (fighter): at the animation's end the next step with the animation 0x2F + its strength; else ticked. */
SFA_FUNC(089683B4, move_end_then_2f) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_ANIM_ENDED) >= 0) { f_08861848(c); return; }
    step_on(fighter);
    ARG(1) = (uint32_t)(S8(fighter + F_STRENGTH) + 0x2F) & 0xFFFF; f_088616EC(c);
}

/* (fighter): its timer runs down; past 0 step 3 with move 0x36, else ticked. */
SFA_FUNC(0892F7DC, move_timer_then_36) {
    gaddr fighter = ARG(0);
    uint32_t t = (uint32_t)S16(fighter + F_TIMER) - 1;
    *H(fighter + F_TIMER) = (uint16_t)t;
    if ((int16_t)t < 0) { *B(fighter + F_STEP) = 3; ARG(1) = 0x36; f_0886163C(c); }
    else f_08861848(c);
}

/* (fighter): landed with kind 4 (+116), +631 cleared, on the ground (-1), one landing more, held down to
   its floor, the animation 6 of list 2. */
SFA_FUNC(0885C858, move_land_6) {
    gaddr fighter = ARG(0);
    int32_t n = S8(fighter + F_LANDINGS);
    *B(fighter + 116) = 4; *B(fighter + 631) = 0; *B(fighter + F_AIRBORNE) = 0xFF;
    int32_t y = S16(fighter + F_Y + 2), floor = S16(fighter + F_FLOOR);
    *B(fighter + F_LANDINGS) = (uint8_t)(n + 1);
    if (y < floor) *H(fighter + F_Y + 2) = (uint16_t)floor;
    ARG(1) = 6; f_08861724(c);
}

/* (fighter): the next step, the grab record (+0x3B8: on, -1 at +5, the opponent's x at +8), +262 = 1,
   the animation 7 of list 1. */
SFA_FUNC(0893DE0C, move_grab_7) {
    gaddr fighter = ARG(0), grab = fighter + 0x3B8;
    step_on(fighter);
    *B(grab) = 1;
    gaddr other = *W(fighter + F_OPPONENT);
    *B(fighter + 262) = 1;
    *W(grab + 8) = *W(other + 16);
    *B(grab + 5) = 0xFF;
    ARG(1) = 7; f_088616EC(c);
}

/* (fighter): ticked; on a cue the next step, +74 = 1 and ticked again. */
SFA_FUNC(0896D6AC, move_tick_flag_twice) {
    gaddr fighter = ARG(0);
    tick(c, fighter);
    if (S8(fighter + F_CUE) != 0) { step_on(fighter); *B(fighter + 74) = 1; tick(c, fighter); }
}

/* (fighter): the shake (9, 0x12), then the animation 0x12 + 4 x its strength + its +96. */
SFA_FUNC(089A3ED8, move_strength_12) {
    gaddr fighter = ARG(0);
    ARG(1) = 9; ARG(2) = 0x12; f_0886E3CC(c);
    uint32_t n = *W(fighter + F_SPEED_X) + ((uint32_t)S8(fighter + F_STRENGTH) << 2) + 0x12;
    ARG(0) = fighter; ARG(1) = n & 0xFFFF; f_088616EC(c);
}

/* (fighter): the next step on the ground at its floor, +235 and +262 cleared, the landing's sound,
   ticked. */
SFA_FUNC(088EF6D4, move_land_cue_tick) {
    gaddr fighter = ARG(0);
    uint32_t step = *B(fighter + F_STEP);
    int32_t y = S16(fighter + F_FLOOR);
    *B(fighter + F_STEP) = (uint8_t)(step + 1);
    *B(fighter + F_AIRBORNE) = 0; *H(fighter + F_Y + 2) = (uint16_t)y; *B(fighter + 235) = 0; *B(fighter + 262) = 0;
    ARG(0) = fighter; f_0887C614(c);
    tick(c, fighter);
}

/* (fighter): step 5 in the air, the fraction of y cleared, 6.0 along slowing by 0x5000 and 8.0 up
   falling by 0x3000, move 0x31. */
SFA_FUNC(088F4E4C, move_jump_31) {
    gaddr fighter = ARG(0);
    *B(fighter + F_STEP) = 5; *B(fighter + F_AIRBORNE) = 1; *H(fighter + F_Y) = 0;
    *W(fighter + F_SPEED_X) = 0x60000; *W(fighter + F_BRAKE_X) = 0xFFFFB000u;
    *W(fighter + F_SPEED_Y) = 0x80000; *W(fighter + F_BRAKE_Y) = 0xFFFFD000u;
    ARG(1) = 0x31; f_088616EC(c);
}

/* (fighter): step 3 in the air, move 0x1F, then its speeds cleared with a slight fall. */
SFA_FUNC(0890F83C, move_hover_1f) {
    gaddr fighter = ARG(0);
    *B(fighter + F_STEP) = 3; *B(fighter + F_AIRBORNE) = 1;
    ARG(0) = fighter; ARG(1) = 0x1F; f_08861674(c);
    *W(fighter + F_SPEED_Y) = 0; *W(fighter + F_BRAKE_Y) = 0xFFFFFFAAu;
    *W(fighter + F_SPEED_X) = 0; *W(fighter + F_BRAKE_X) = 0;
}

/* (fighter): ticked; a cue is taken: the next step slowing by 0.25; then 0x08931A94 either way. */
SFA_FUNC(089319F0, move_tick_then_brake) {
    gaddr fighter = ARG(0);
    tick(c, fighter);
    if (S8(fighter + F_CUE) != 0) {
        uint32_t step = *B(fighter + F_STEP);
        *B(fighter + F_CUE) = 0;
        *B(fighter + F_STEP) = (uint8_t)(step + 1);
        *W(fighter + F_BRAKE_X) = 0xFFFFC000u;
    }
    ARG(0) = fighter; f_08931A94(c);
}

/* (fighter): landed: step 6 on the ground at its floor (fraction cleared), +262 cleared, the landing's
   sound and the animation n. */
static void land_move(Cpu *c, uint32_t n) {
    gaddr fighter = ARG(0);
    *B(fighter + F_STEP) = 6;
    int32_t y = S16(fighter + F_FLOOR);
    *B(fighter + F_AIRBORNE) = 0; *H(fighter + F_Y) = 0; *H(fighter + F_Y + 2) = (uint16_t)y; *B(fighter + 262) = 0;
    ARG(0) = fighter; f_0887C614(c);
    ARG(0) = fighter; ARG(1) = n; f_088616EC(c);
}
SFA_FUNC(08935E6C, move_land_12) { land_move(c, 0x12); }
SFA_FUNC(08936178, move_land_2b) { land_move(c, 0x2B); }

/* (fighter): the next step, the shake (0, 0), +262 cleared, the animation 0x16 + its strength. */
SFA_FUNC(0896900C, move_step_16) {
    gaddr fighter = ARG(0);
    step_on(fighter);
    ARG(0) = fighter; ARG(1) = 0; ARG(2) = 0; f_0886E3CC(c);
    int32_t k = S8(fighter + F_STRENGTH);
    *B(fighter + 262) = 0;
    ARG(0) = fighter; ARG(1) = (uint32_t)(k + 0x16) & 0xFFFF; f_088616EC(c);
}

void f_0885C374(Cpu *c);   /* (fighter): move_land_count */
void f_089A04D8(Cpu *c);   /* (object): object_drift */
void f_0886731C(Cpu *c); void f_0891CDFC(Cpu *c);

SFA_FUNC(088EDD28, move_end_or_tick)   { end_or_tick(c, 0); }
SFA_FUNC(089002D4, move_end_or_tick_b) { end_or_tick(c, 0); }
SFA_FUNC(08905788, move_end_or_tick_c) { end_or_tick(c, 0); }
SFA_FUNC(0891FB6C, move_end_or_tick_d) { end_or_tick(c, 0); }
SFA_FUNC(08924BDC, move_end_or_tick_e) { end_or_tick(c, 0); }
SFA_FUNC(0892F764, move_end_or_tick_f) { end_or_tick(c, 0); }
SFA_FUNC(08933A54, move_end_or_tick_g) { end_or_tick(c, 0); }

/* (fighter): landed with the kind k (+116), +631 cleared, then the landing count. */
static void land_kind(Cpu *c, uint8_t k) {
    *B(ARG(0) + 116) = k; *B(ARG(0) + 631) = 0;
    f_0885C374(c);
}
SFA_FUNC(0885C350, move_land_3) { land_kind(c, 3); }
SFA_FUNC(0885C7A8, move_land_5) { land_kind(c, 5); }
/* As above with the kind 4, +270 = 1, +656 = 3 and +127 = 0x30. */
SFA_FUNC(0885C81C, move_land_4) {
    gaddr fighter = ARG(0);
    *B(fighter + 116) = 4; *B(fighter + 631) = 0; *B(fighter + 270) = 1; *B(fighter + 656) = 3; *B(fighter + 127) = 0x30;
    f_0885C374(c);
}

/* (fighter): its timer runs down 0x100 at a time; below 0 the next step and +74 = 1; ticked. */
SFA_FUNC(0899C504, move_tick_82_fast) {
    gaddr fighter = ARG(0);
    *H(fighter + F_TIMER) = (uint16_t)(S16(fighter + F_TIMER) - 0x100);
    if (S16(fighter + F_TIMER) < 0) { step_on(fighter); *B(fighter + 74) = 1; }
    f_08861848(c);
}

/* (fighter): its timer runs down; at 0 two steps on, +237 cleared and the timer at 4; ticked. */
SFA_FUNC(088F9FCC, move_tick_82_skip2) {
    gaddr fighter = ARG(0);
    uint32_t t = (uint32_t)S16(fighter + F_TIMER) - 1;
    *H(fighter + F_TIMER) = (uint16_t)t;
    if ((int16_t)t == 0) { *B(fighter + F_STEP) = (uint8_t)(*B(fighter + F_STEP) + 2); *B(fighter + 237) = 0; *H(fighter + F_TIMER) = 4; }
    f_08861848(c);
}

/* (fighter): on a cue the next step in the air, 14.0 along slowing by 0x6000; ticked. */
SFA_FUNC(089114AC, move_tick_77_jump) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_CUE) != 0) { step_on(fighter); *B(fighter + F_AIRBORNE) = 1; *W(fighter + F_SPEED_X) = 0xE0000; *W(fighter + F_BRAKE_X) = 0xFFFFA000u; }
    f_08861848(c);
}

/* (fighter): step 4, the mark's +5 cleared, it drifts, is ticked and drifts again. */
SFA_FUNC(089A0308, move_mark_tick) {
    gaddr fighter = ARG(0);
    *B(fighter + F_STEP) = 4;
    *B(fighter + F_MARK + 5) = 0;
    ARG(0) = fighter; f_089A04D8(c);
    ARG(0) = fighter; f_08861848(c);
    ARG(0) = fighter; f_089A04D8(c);
}

/* (fighter): state 1 / 0 / 1 / 0 standing (+696 cleared), 0x0886731C, move 7. */
SFA_FUNC(088623E4, move_reset_7) {
    gaddr fighter = ARG(0);
    *B(fighter + 4) = 1; *B(fighter + 5) = 0; *B(fighter + 6) = 1; *B(fighter + 7) = 0; *B(fighter + 696) = 0;
    ARG(0) = fighter; f_0886731C(c);
    ARG(0) = fighter; ARG(1) = 7; f_0886163C(c);
}

/* (fighter): at the animation's end step 2 with the animation 0x19 + its strength; ticked either way. */
SFA_FUNC(088F9C60, move_end_then_19) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_ANIM_ENDED) < 0) {
        int32_t k = S8(fighter + F_STRENGTH);
        *B(fighter + F_STEP) = 2;
        ARG(0) = fighter; ARG(1) = (uint32_t)(k + 0x19) & 0xFFFF; f_088616EC(c);
    }
    tick(c, fighter);
}

/* (fighter): ticked until the cue's bit 0; then the next step in the air, and ticked. */
SFA_FUNC(08907388, move_tick_flag1) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_CUE) & 1) { step_on(fighter); *B(fighter + F_AIRBORNE) = 1; }
    f_08861848(c);
}

/* (fighter): on the cue's low four bits the next step and a shot (0x0891CDFC); then ticked. */
SFA_FUNC(0891B350, move_flag_helper_tick) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_CUE) & 0xF) { step_on(fighter); ARG(0) = fighter; f_0891CDFC(c); }
    tick(c, fighter);
}

/* (fighter): +656 cleared, the next step, +0x3AA cleared, the move counted and the animation 8. */
SFA_FUNC(08921BF0, move_step_8) {
    gaddr fighter = ARG(0);
    uint32_t step = *B(fighter + F_STEP);
    *B(fighter + 656) = 0;
    *B(fighter + F_STEP) = (uint8_t)(step + 1);
    *B(fighter + 0x3A0 + 10) = 0;
    ARG(0) = fighter; f_08837098(c);
    ARG(0) = fighter; ARG(1) = 8; f_088616EC(c);
}

/* (part): the next step; move 0x32 against character 0, else 0x22. */
SFA_FUNC(08924B90, part_step_by_owner) {
    gaddr part = ARG(0), fighter = *W(part + F_OPPONENT);
    step_on(part);
    ARG(1) = S8(fighter + 338) == 0 ? 0x32 : 0x22;
    f_0886163C(c);
}

/* ---- a move's step, or a dive ---------------------------------------------------------------------- */

void f_088F6AC0(Cpu *c); void f_088F6C4C(Cpu *c); void f_088F6EBC(Cpu *c);
void f_08864888(Cpu *c);   /* (fighter): onto the ground */
void f_08861848(Cpu *c);   /* (fighter): its animation ticked */

#define F_KIND_192     192           /* s8 */
#define F_DIVE_696     696
#define F_SPEED_X      96
#define F_X            16

/* (fighter): by +192: 0 the steps 0x088F6AC0 (0x088F6C4C with +193), +696 cleared; 1 the steps
   0x088F6EBC, +696 set; else a dive: started at step 0 (5.75 down, 4.0 across by its facing), moved
   by hand each frame, onto the ground once it reaches it, else its animation ticked. */
SFA_FUNC(088F69D0, move_step_or_dive) {
    gaddr fighter = ARG(0);
    int32_t kind = S8(fighter + F_KIND_192);
    ARG(2) = (uint32_t)kind;
    if (kind == 0) {
        *B(fighter + F_DIVE_696) = 0;
        ARG(1) = (uint32_t)S8(fighter + F_193);
        if (S8(fighter + F_193) != 0) f_088F6C4C(c); else f_088F6AC0(c);
        return;
    }
    if (kind == 1) { ARG(1) = 1; *B(fighter + F_DIVE_696) = 1; f_088F6EBC(c); return; }
    int32_t floor = S16(fighter + F_FLOOR);
    if (*B(fighter + F_STEP) == 0) {
        *B(fighter + F_STEP) = 1;
        *W(fighter + F_SPEED_Y) = 0xFFFB4000u;
        *W(fighter + F_SPEED_X) = *B(fighter + F_FACING) != 0 ? 0x40000u : 0xFFFC0000u;
    }
    *W(fighter + F_Y) += *W(fighter + F_SPEED_Y);
    *W(fighter + F_X) += *W(fighter + F_SPEED_X);
    ARG(1) = (uint32_t)floor;
    if (floor < S16(fighter + F_Y + 2)) f_08861848(c);
    else { *H(fighter + F_Y + 2) = (uint16_t)floor; f_08864888(c); }
}

/* ---- a slide's wait; a release on the cue ---------------------------------------------------------- */

void f_08938D40(Cpu *c); void f_08938A5C(Cpu *c); void f_08938998(Cpu *c);
void f_08864740(Cpu *c);   /* (fighter): it crouches */
void f_088D3558(Cpu *c);   /* (part, x, y) */
void f_088D36F8(Cpu *c);   /* (part) */
void f_088D3EC0(Cpu *c);   /* (part): an ending step ends the animation */

#define F_SLIDE        0x3C0         /* s8: 0 ends, below 0 0x08938A5C, above it the slide */
#define F_262          262
#define F_237          237

/* (fighter): with no cue and no slide 0x08938D40 looks first; ticked to the animation's end, then by
   F_SLIDE: 0 ends (+262 cleared, crouching), below 0 0x08938A5C, above it 0x08938998. */
SFA_FUNC(089388FC, slide_wait) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_CUE) == 0 && S8(fighter + F_SLIDE) == 0) { ARG(0) = fighter; f_08938D40(c); }
    if (S8(fighter + F_ANIM_ENDED) >= 0) { tick(c, fighter); return; }
    int32_t slide = S8(fighter + F_SLIDE);
    ARG(0) = fighter;
    if (slide == 0) { *B(fighter + F_262) = 0; f_08864740(c); }
    else if (slide < 0) f_08938A5C(c);
    else f_08938998(c);
}

/* (part): on the cue the next step with +237 = -1, released: on the ground 0x088D3558 (0x20, 0x30); in
   the air 0x088D36F8, a y slowing of -0.375 and 0x088D3558 (0x1E, 0x40). Then 0x088D3EC0. */
SFA_FUNC(089BBD5C, release_on_cue) {
    gaddr part = ARG(0);
    if (S8(part + F_CUE) != 0) {
        step_on(part);
        *B(part + F_237) = 0xFF;
        if (S8(part + F_AIRBORNE) == 0) CALL3(f_088D3558, part, 0x20, 0x30);
        else {
            CALL1(f_088D36F8, part);
            *W(part + F_BRAKE_Y) = 0xFFFFA000u;
            CALL3(f_088D3558, part, 0x1E, 0x40);
        }
    }
    CALL1(f_088D3EC0, part);
}

/* ---- a dive kick's step ---------------------------------------------------------------------------- */

void f_08961448(Cpu *c);   /* (fighter): moved; negative when falling */
void f_0886CA2C(Cpu *c);   /* (fighter, amount): the meter */
void f_088616EC(Cpu *c);   /* (fighter, n): its animation n */
void f_0895DE28(Cpu *c);   /* (fighter): 1 when it may go on */
void f_0886B100(Cpu *c);   /* (fighter, kind): the throw check */
void f_0895DD9C(Cpu *c);   /* (fighter): the throw */
void f_08867C30(Cpu *c);   /* (fighter, n): command n */
void f_0895DD5C(Cpu *c);   /* (fighter): the kick */

#define F_PRESSED_760  760           /* u16 */
#define F_HELD_752     752           /* u16: bits 0, 1 the directions */

static int throw_check_59(Cpu *c, gaddr fighter) { ARG(0) = fighter; ARG(1) = 0x59; f_0886B100(c); return c->r[2] != 0; }

/* (fighter): moved (0x08961448); falling onto the ground it lands: step 6, the meter by 3, animation
   0x1A. Else, once 0x0895DE28 lets it: the computer throws when the throw check passes; a person with no
   kick pressed needs command 14 first, then with a direction held tries the throw, else kicks.
   Otherwise its animation ticks. */
SFA_FUNC(0895DC2C, dive_kick_step) {
    gaddr fighter = ARG(0);
    f_08961448(c);
    if ((int32_t)c->r[2] < 0 && S16(fighter + F_FLOOR) >= S16(fighter + F_Y + 2)) {
        *B(fighter + F_STEP) = 6;
        *H(fighter + F_Y + 2) = (uint16_t)S16(fighter + F_FLOOR); *H(fighter + F_Y) = 0;
        *B(fighter + F_AIRBORNE) = 0;
        ARG(0) = fighter; ARG(1) = 3; f_0886CA2C(c);
        ARG(0) = fighter; ARG(1) = 0x1A; f_088616EC(c);
        return;
    }
    ARG(0) = fighter; f_0895DE28(c);
    if (c->r[2] == 0) { tick(c, fighter); return; }
    if (S8(fighter + F_IS_CPU) != 0) {
        if (throw_check_59(c, fighter)) { ARG(0) = fighter; f_0895DD9C(c); }
        else tick(c, fighter);
        return;
    }
    if (!(*H(fighter + F_PRESSED_760) & 0x380)) {
        ARG(0) = fighter; ARG(1) = 0xE; f_08867C30(c);
        if (c->r[2] == 0) { tick(c, fighter); return; }
    }
    if ((*H(fighter + F_HELD_752) & 3) && throw_check_59(c, fighter)) { ARG(0) = fighter; f_0895DD9C(c); return; }
    ARG(0) = fighter; f_0895DD5C(c);
}

/* ---- more shots thrown on a cue: one, and a second with +251 set and +286 at +662 or more ---------- */

void f_089291EC(Cpu *c);   /* (fighter, shot, 0): placed */
void f_088EF8C8(Cpu *c);   /* (fighter, shot): set up */

#define F_SHOT_LEVEL   662           /* s16: the second shot's +280 */

static gaddr make_shot(Cpu *c, gaddr fighter, uint32_t list) {
    ARG(0) = fighter; ARG(1) = list; ARG(2) = 0; f_08822D2C(c);
    return c->r[2];
}
static int second_shot_ready(gaddr fighter) {
    return S8(fighter + 251) != 0 && S16(fighter + 286) >= S16(fighter + F_SHOT_LEVEL);
}
/* What a shot takes from its fighter: +121, +122, its strength (+ add) as +346, +80, +11 .. +14, side
   (as the colour), what it follows, +38 and place; +255, +347 and +112 cleared; its owner. */
static void shot_from_fighter(gaddr shot, gaddr fighter, int32_t add) {
    *B(shot + 122) = *B(fighter + 122); *B(shot + 121) = *B(fighter + 121);
    *B(shot + 346) = (uint8_t)(S8(fighter + F_STRENGTH) + add);
    *B(shot + 255) = 0; *B(shot + 80) = *B(fighter + 80); *B(shot + 347) = 0;
    *B(shot + 14) = *B(fighter + 14); *B(shot + F_FACING) = *B(fighter + F_FACING); *B(shot + 12) = *B(fighter + 12);
    *H(shot + 86) = (uint16_t)S8(fighter + 337);
    *W(shot + 164) = *W(fighter + 164); *H(shot + 38) = *H(fighter + 38); *B(shot + 13) = *B(fighter + 13);
    *H(shot + 18) = *H(fighter + 18); *H(shot + F_Y + 2) = *H(fighter + F_Y + 2); *H(shot + 112) = 0;
    *W(shot + 88) = fighter;
}
static void keep_shot(gaddr fighter, gaddr shot) {
    *W(fighter + F_SHOT) = shot;
    *B(fighter + F_SHOTS_OUT) = (uint8_t)(*B(fighter + F_SHOTS_OUT) + 1);
}

/* (fighter): ticked; on a cue the next step and shots of list 3 (+132 cleared, +260 = 8, +311 = 2, +312
   = 8). */
SFA_FUNC(08900C00, special_shots_3) {
    gaddr fighter = ARG(0);
    tick(c, fighter);
    if (S8(fighter + F_CUE) == 0) return;
    step_on(fighter);
    for (int second = 0; second < 2; second++) {
        if (second && !second_shot_ready(fighter)) return;
        gaddr shot = make_shot(c, fighter, 3);
        if (shot == 0) return;
        shot_from_fighter(shot, fighter, 0); keep_shot(fighter, shot);
        *H(shot + F_FLOOR) = 0;
        if (second) *B(shot + 280) = (uint8_t)S16(fighter + F_SHOT_LEVEL);
        *B(shot + 260) = 8; *B(shot + 311) = 2; *B(shot + 312) = 8;
    }
}

/* (fighter): ticked; on cue 2 the next step, its timer at 5 and shots of list 0xB (strength + 3, +139 =
   2), each placed (0x089291EC). */
SFA_FUNC(08929494, special_shots_b3) {
    gaddr fighter = ARG(0);
    tick(c, fighter);
    if (S8(fighter + F_CUE) != 2) return;
    step_on(fighter);
    *H(fighter + F_TIMER) = 5;
    for (int second = 0; second < 2; second++) {
        if (second && !second_shot_ready(fighter)) return;
        gaddr shot = make_shot(c, fighter, 0xB);
        if (shot == 0) return;
        shot_from_fighter(shot, fighter, 3);
        *B(shot + 139) = 2;
        keep_shot(fighter, shot);
        if (second) *B(shot + 280) = (uint8_t)S16(fighter + F_SHOT_LEVEL);
        ARG(0) = fighter; ARG(1) = shot; ARG(2) = 0; f_089291EC(c);
    }
}

/* (fighter): ticked; on a cue the next step and shots of list 7 (+260 = 7, +311 = 2, +312 = 8). */
SFA_FUNC(0899D958, special_shots_7) {
    gaddr fighter = ARG(0);
    tick(c, fighter);
    if (S8(fighter + F_CUE) == 0) return;
    step_on(fighter);
    for (int second = 0; second < 2; second++) {
        if (second && !second_shot_ready(fighter)) return;
        gaddr shot = make_shot(c, fighter, 7);
        if (shot == 0) return;
        shot_from_fighter(shot, fighter, 0); keep_shot(fighter, shot);
        *B(shot + 260) = 7; *B(shot + 311) = 2; *B(shot + 312) = 8;
        if (second) *B(shot + 280) = (uint8_t)S16(fighter + F_SHOT_LEVEL);
    }
}

/* (fighter): ticked; on a cue the next step, its timer at 3 and shots of list 0 set up by 0x088EF8C8
   (for special 0xA their +346 eleven on). */
SFA_FUNC(088F1F20, special_shots_0) {
    gaddr fighter = ARG(0);
    tick(c, fighter);
    if (S8(fighter + F_CUE) == 0) return;
    step_on(fighter);
    *H(fighter + F_TIMER) = 3;
    for (int second = 0; second < 2; second++) {
        if (second && !second_shot_ready(fighter)) return;
        gaddr shot = make_shot(c, fighter, 0);
        if (shot == 0) return;
        shot_from_fighter(shot, fighter, 0);
        ARG(0) = fighter; ARG(1) = shot; f_088EF8C8(c);
        if (second) *B(shot + 280) = (uint8_t)S16(fighter + F_SHOT_LEVEL);
        if (S8(fighter + 236) == 0xA) *B(shot + 346) = (uint8_t)(S8(shot + 346) + 0xB);
        keep_shot(fighter, shot);
    }
}

/* ---- throws: a slam, a hold that turns, the stage-edge start ---------------------------------------- */

void f_08978890(Cpu *c);   /* (fighter): the slam's frames before it lands */
void f_0886E3CC(Cpu *c);   /* (fighter, a, b): the shake */
void f_0887DD30(Cpu *c);   /* (fighter, n) */
void f_0886DDCC(Cpu *c);   /* (fighter): the opponent placed */
void f_08861BCC(Cpu *c);   /* (fighter) */
void f_0886163C(Cpu *c);   /* (fighter, move) */

#define BATTLE_SLOWED  (0x092E1228u + 35)   /* frames the match runs slowed */
#define CAMERA_X       (0x092E88A0u + 18)   /* s16 */
#define F_HOLDS        135
#define F_SIDE         337
#define F_CHARACTER_338 338

static void shake_both(Cpu *c, gaddr fighter, gaddr other, uint32_t n) {
    CALL3(f_0886E3CC, fighter, n, n);
    CALL3(f_0886E3CC, other, n, n);
}

/* (fighter): until its animation ends 0x08978890; then the slam: the next step, on the floor, 0x30 along
   its facing, both shaken (10, 10), 0x0887DD30 (0x36), the match slowed for 30 frames, the animation
   0x38 and the opponent placed. */
SFA_FUNC(08976A50, throw_slam_38) {
    gaddr fighter = ARG(0), other = *W(fighter + F_OPPONENT);
    if (S8(fighter + F_ANIM_ENDED) >= 0) { f_08978890(c); return; }
    step_on(fighter);
    *H(fighter + F_Y + 2) = (uint16_t)S16(fighter + F_FLOOR);
    *B(fighter + F_AIRBORNE) = 0;
    *H(fighter + F_X + 2) = (uint16_t)(S16(fighter + F_X + 2) + (*B(fighter + F_FACING) != 0 ? 0x30 : -0x30));
    shake_both(c, fighter, other, 0xA);
    CALL2(f_0887DD30, fighter, 0x36);
    *B(BATTLE_SLOWED) = 0x1E;
    CALL2(f_088616EC, fighter, 0x38);
    CALL1(f_0886DDCC, fighter);
}

/* (fighter): the opponent kept at its x and facing; once the animation has ended its timer runs down
   and, run out, the next part: it turns round, both hold, the animation 0 and the opponent placed.
   Otherwise a cue (cleared) shakes both (8, 8); then ticked and 0x08861BCC. */
SFA_FUNC(088EDD74, throw_hold_turn) {
    gaddr fighter = ARG(0), other = *W(fighter + F_OPPONENT);
    *H(other + F_X + 2) = *H(fighter + F_X + 2);
    *B(other + F_FACING) = *B(fighter + F_FACING);
    if (S8(fighter + F_ANIM_ENDED) < 0) {
        int16_t left = (int16_t)(S16(fighter + F_TIMER) - 1);
        *H(fighter + F_TIMER) = (uint16_t)left;
        if (left < 0) {
            *B(fighter + F_PART) = (uint8_t)(*B(fighter + F_PART) + 1);
            *B(fighter + F_FACING) = (uint8_t)(*B(fighter + F_FACING) ^ 1);
            *B(fighter + F_HOLDS) = 1; *B(other + F_HOLDS) = 1;
            CALL2(f_088616EC, fighter, 0);
            CALL1(f_0886DDCC, fighter);
            return;
        }
    }
    if (S8(fighter + F_CUE) != 0) { *B(fighter + F_CUE) = 0; shake_both(c, fighter, other, 8); }
    tick(c, fighter);
    CALL1(f_08861BCC, fighter);
}

/* (fighter): part 0 shows it and, against character 0, starts at the stage's edge (part 2: its x kept
   as its speed, +78 = -1, 0x120 or 0x60 into the screen by its side, facing in, move 0x30), else part
   1 and move 0x22. Part 1 stands once the animation has ended, else ticks. Later parts with +78 clear go
   back to part 1 and move 0x22. */
SFA_FUNC(088F2210, throw_edge_start) {
    gaddr fighter = ARG(0);
    uint32_t part = *B(fighter + F_PART);
    if (part == 0) {
        *B(fighter + F_PART) = 1; *B(fighter + 1) = 1;
        uint32_t move = 0x22;
        if (S8(*W(fighter + F_OPPONENT) + F_CHARACTER_338) == 0) {
            *B(fighter + F_PART) = 2;
            *W(fighter + F_SPEED_X) = *W(fighter + F_X);
            *B(fighter + F_78) = 0xFF;
            int first_side = S8(fighter + F_SIDE) == 0;
            *B(fighter + F_FACING) = first_side ? 0 : 1;
            *H(fighter + F_X + 2) = (uint16_t)(S16(CAMERA_X) + (first_side ? 0x120 : 0x60));
            move = 0x30;
        }
        CALL2(f_0886163C, fighter, move);
    } else if (part == 1) {
        if (S8(fighter + F_ANIM_ENDED) >= 0) { tick(c, fighter); return; }
        *B(fighter + 4) = 1; *B(fighter + 5) = 0; *B(fighter + F_PART) = 0; *B(fighter + F_STEP) = 0;
        CALL2(f_0886163C, fighter, 0);
    } else if (S8(fighter + F_78) == 0) {
        *B(fighter + F_PART) = 1;
        CALL2(f_0886163C, fighter, 0x22);
    }
}

/* ---- a hop to a spot, guard dashes, a ride on another object --------------------------------------- */

void f_08821330(Cpu *c);   /* (fighter): the screen's edges */
void f_08987300(Cpu *c);   /* (fighter, x): aimed at x */
void f_0886E294(Cpu *c);   /* (fighter) */
void f_089B2188(Cpu *c);   /* (fighter): 1 for the follow-up 0x2B */
void f_08862004(Cpu *c);   /* (fighter): 1 when it lands */
void f_089070C4(Cpu *c);   /* (fighter) */
void f_089B298C(Cpu *c); void f_089B2A18(Cpu *c);

#define F_OWN_BUTTONS_362  362      /* u16 */
#define F_DASH_573     573
#define DASH_573_BY    0x08AA3D0Cu   /* s8 by strength (or 0x0886E294's answer with +81) */
#define F_238          238
#define F_236          236

/* (fighter): without a cue, a hop (the next step, in the air, 4.9 up, slowing 0.1875) aimed by
   0x08987300 at the edge's x, or 0x180 past it: a person's own buttons pick (bit 1 the edge, bit 0 past
   it); else past it when it is more than 0xC0 beyond the edge; facing the way it moves. Ticked. */
SFA_FUNC(08987200, move_hop_to_spot) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_CUE) == 0) {
        step_on(fighter);
        *B(fighter + F_AIRBORNE) = 1;
        *W(fighter + F_BRAKE_X) = 0; *W(fighter + F_SPEED_Y) = 0x4E666; *W(fighter + F_BRAKE_Y) = 0xFFFFD000u;
        ARG(0) = fighter; f_08821330(c);
        gaddr edges = c->r[2];
        uint32_t edge = *W(edges + 16), past = edge + 0x1800000u;
        uint32_t own = *H(fighter + F_OWN_BUTTONS_362);
        uint32_t target;
        if (S8(fighter + F_IS_CPU) == 0 && (own & 3) != 0) target = (own & 2) ? edge : past;
        else target = S16(edges + 18) + 0xC0 < S16(fighter + F_X + 2) ? past : edge;
        CALL2(f_08987300, fighter, target);
        *B(fighter + F_FACING) = (int32_t)*W(fighter + F_SPEED_X) >= 0 ? 1 : 0;
    }
    tick(c, fighter);
}

/* The guard dash: 8.0 along, slowing 0.625, +0x53 = 12. */
static void guard_dash(gaddr fighter) {
    *W(fighter + F_SPEED_X) = 0x80000; *W(fighter + F_BRAKE_X) = 0xFFFF6000u;
    *B(fighter + 0x53) = 0xC;
}
static uint32_t follow_up_2b(Cpu *c, gaddr fighter) { return CALL1(f_089B2188, fighter) != 0 ? 0x2B : 0x28; }

/* (fighter): +543 = 2, ticked; unless the cue is negative the next step, +237 cleared, +573 by its
   strength (or 0x0886E294's answer with +81), +0x6C = 0x40, the dash, and the animation 0x2B (special
   0xB with no choice made, or as 0x089B2188 says) or 0x28, plus the strength. */
SFA_FUNC(089B1EDC, move_guard_dash_pick) {
    gaddr fighter = ARG(0);
    *B(fighter + F_543) = 2;
    tick(c, fighter);
    if (S8(fighter + F_CUE) < 0) return;
    *B(fighter + 237) = 0;
    step_on(fighter);
    uint32_t by = CALL1(f_0886E294, fighter);
    if (S8(fighter + 81) == 0) by = (uint32_t)(int32_t)S8(fighter + F_STRENGTH);
    *B(fighter + F_DASH_573) = (uint8_t)S8(DASH_573_BY + by);
    *H(fighter + 0x6C) = 0x40;
    guard_dash(fighter);
    uint32_t base;
    if (S8(fighter + F_CHOICE) < 0) base = S8(fighter + F_236) == 0xB ? 0x2B : 0x28;
    else base = follow_up_2b(c, fighter);
    CALL2(f_088616EC, fighter, (base + (uint32_t)S8(fighter + F_STRENGTH)) & 0xFFFF);
}

/* (fighter): ticked on a cue; else (while moving, 0x089B2A18 and 0x089B298C, never backwards) once the
   animation has ended: the dash into the animation 0x2B (as 0x089B2188 says) or 0x28, or 0x2E with the
   next step once +100's low half, dropping by 0x100, goes negative; plus the strength. */
SFA_FUNC(089B1FDC, move_guard_dash_pick_b) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_CUE) != 0) { tick(c, fighter); return; }
    if (S16(fighter + F_SPEED_X + 2) != 0) {
        CALL1(f_089B2A18, fighter);
        CALL1(f_089B298C, fighter);
        if ((int32_t)*W(fighter + F_SPEED_X) < 0) *W(fighter + F_SPEED_X) = 0;
    }
    if (S8(fighter + F_ANIM_ENDED) >= 0) { tick(c, fighter); return; }
    guard_dash(fighter);
    uint32_t base = follow_up_2b(c, fighter);
    *H(fighter + F_SPEED_Y) = (uint16_t)(*H(fighter + F_SPEED_Y) - 0x100);
    if ((int16_t)*H(fighter + F_SPEED_Y) < 0) { step_on(fighter); base = 0x2E; }
    CALL2(f_088616EC, fighter, (base + (uint32_t)S8(fighter + F_STRENGTH)) & 0xFFFF);
}

/* (fighter): rides the screen edge's object (its x moved as the object's moves, kept at +0x334); when
   it lands 0x089070C4; else with +238 set while falling, or rising from 145 up, the next step into the
   animation 6 + twice the strength; otherwise ticked until a cue. */
SFA_FUNC(08906ED4, move_ride_object) {
    gaddr fighter = ARG(0);
    uint32_t x = *W(CALL1(f_08821330, fighter) + 16);
    *W(fighter + F_X) += x - *W(fighter + F_MARK);
    *W(fighter + F_MARK) = x;
    if (CALL1(f_08862004, fighter) != 0) { CALL1(f_089070C4, fighter); return; }
    int go = S8(fighter + F_238) != 0 && ((int32_t)*W(fighter + F_SPEED_Y) < 0 || S16(fighter + F_Y + 2) >= 145);
    if (go) {
        step_on(fighter);
        CALL2(f_088616EC, fighter, (uint32_t)((S8(fighter + F_STRENGTH) << 1) + 6));
    } else if (S8(fighter + F_CUE) == 0) tick(c, fighter);
}

void f_0898B0F0(Cpu *c);   /* (fighter): its slowing slide */

/* (fighter): its slowing slide while +836 is set. */
SFA_FUNC(0898B0C8, object_slide_if) {
    if (*W(ARG(0) + 836) != 0) f_0898B0F0(c);
}

/* (fighter): 1 when its y plus its frame's +3 (0 in state 1 / 0 / 5) is above its floor. a0 - a2 are
   left as the PSP code leaves them. */
SFA_FUNC(088D35D0, fighter_under_line) {
    gaddr fighter = ARG(0);
    int32_t d = (*B(fighter + 4) == 1 && *B(fighter + 5) == 0 && *B(fighter + 6) == 5) ? 0 : (int16_t)*B(*W(fighter + 296) + 3);
    int32_t y = S16(fighter + F_Y + 2), sum = y + d;
    int above = sum < S16(fighter + F_FLOOR);
    ARG(1) = (uint32_t)sum; ARG(2) = (uint32_t)y; ARG(0) = (uint32_t)above;
    RETURN(above ? 1 : 0);
}

/* ---- a held shot's release, a hop ------------------------------------------------------------------ */

void f_089BD2B4(Cpu *c); void f_089BD30C(Cpu *c); void f_089BD364(Cpu *c);   /* light, medium, heavy */
void f_088D31AC(Cpu *c);
void f_0895D85C(Cpu *c);   /* (fighter): the hop back */
void f_0895D820(Cpu *c);   /* (fighter): the launch */

#define F_CPU_PLAN     490           /* s16: its low four bits the shot */
#define HOP_BRAKES     0x08A85A54u   /* by strength */

/* (fighter): a held shot let go: a person by the kick pressed (light, medium, heavy), the computer by
   its plan (0 - 2) once its timer is under 20. Otherwise the timer counts down: at 0 the light one;
   before that 0x088D3EC0 and, without a cue, 0x088D31AC. */
SFA_FUNC(089BCE48, held_shot_release) {
    static const GuestFunc fire[3] = { f_089BD2B4, f_089BD30C, f_089BD364 };
    gaddr fighter = ARG(0);
    int which = -1;
    if (S8(fighter + F_IS_CPU) == 0) {
        uint32_t keys = *H(fighter + F_PRESSED_760);
        which = (keys & 0x80) ? 0 : (keys & 0x100) ? 1 : (keys & 0x200) ? 2 : -1;
    } else {
        int32_t plan = S16(fighter + F_CPU_PLAN) & 0xF;
        if (plan <= 2 && S16(fighter + F_TIMER) < 20) which = plan;
    }
    if (which >= 0) { CALL1(fire[which], fighter); return; }
    int16_t left = (int16_t)(S16(fighter + F_TIMER) - 1);
    *H(fighter + F_TIMER) = (uint16_t)left;
    if (left == 0) { CALL1(f_089BD2B4, fighter); return; }
    CALL1(f_088D3EC0, fighter);
    if (S8(fighter + F_CUE) == 0) CALL1(f_088D31AC, fighter);
}

/* (fighter): a hop: while +10, the hop back when +123 is negative, else its pause (+0x52) and then the
   launch. Landed: the next step on the ground, 3.0 along with its strength's slowing, animation 0x10;
   else ticked. */
SFA_FUNC(0895D5C8, hop_step) {
    gaddr fighter = ARG(0);
    if (*B(fighter + 10) != 0) {
        if (S8(fighter + 123) < 0) CALL1(f_0895D85C, fighter);
        else {
            int8_t left = (int8_t)(S8(fighter + 0x52) - 1);
            *B(fighter + 0x52) = (uint8_t)left;
            if (left < 0) CALL1(f_0895D820, fighter);
        }
    }
    if (CALL1(f_08862004, fighter) == 0) { tick(c, fighter); return; }
    step_on(fighter);
    *H(fighter + F_Y + 2) = (uint16_t)S16(fighter + F_FLOOR); *H(fighter + F_Y) = 0;
    *B(fighter + F_AIRBORNE) = 0;
    *W(fighter + F_SPEED_Y) = 0; *W(fighter + F_BRAKE_Y) = 0; *W(fighter + F_SPEED_X) = 0x30000;
    *W(fighter + F_BRAKE_X) = *W(HOP_BRAKES + (uint32_t)(S8(fighter + F_STRENGTH) << 2));
    CALL2(f_088616EC, fighter, 0x10);
}

/* ---- a lunge that flashes, a knock-up start, a bounce that flips its guard, a hop / dash / landing -- */

void f_08822EAC(Cpu *c);   /* (list, kind): an object made */
void f_08917840(Cpu *c); void f_0891F938(Cpu *c); void f_08864D40(Cpu *c);

#define F_ALIGN_238    238           /* s8: bit (facing + 1) once it is lined up */
#define F_REACH_508    508           /* s16 */
#define F_GAUGE_656    656
#define F_KNOCK_430    430           /* s8 */
#define F_BOUNCES      0x3A9         /* s8 */
#define LANDING_SPEEDS 0x08A987A0u   /* (speed, slowing) by strength */

/* (fighter): its timer counts 0 - 7, each 0 making a flash (0x2A, 1) on it 0x6C down; it moves its
   speed along its facing; within 16 of its mark (+0x334), lined up, or nearer than 49 the next step
   (+0x33C = 8, 8.0 along) into the animation 8 + strength with +656 = its push / 2; else 0x08917840. */
SFA_FUNC(08915584, move_lunge_flash_8) {
    gaddr fighter = ARG(0), mark = fighter + F_MARK;
    *H(fighter + F_TIMER) = (uint16_t)(((uint32_t)S16(fighter + F_TIMER) + 1) & 7);
    if (S16(fighter + F_TIMER) == 0) {
        ARG(0) = 0x2A; ARG(1) = 1; f_08822EAC(c);
        gaddr flash = c->r[2];
        if (flash != 0) {
            *W(flash + 88) = fighter;
            *H(flash + F_X + 2) = (uint16_t)S16(fighter + F_X + 2);
            *H(flash + F_Y + 2) = (uint16_t)(S16(fighter + F_Y + 2) + 0x6C);
        }
    }
    uint32_t facing = *B(fighter + F_FACING), speed = *W(fighter + F_SPEED_X);
    *W(fighter + F_X) += facing != 0 ? speed : 0u - speed;
    int near = (int32_t)(((uint32_t)S16(fighter + F_X + 2) - (uint32_t)S16(mark) + 0x10) & 0xFFFF) < 32;
    if (near || (S8(fighter + F_ALIGN_238) & (int32_t)(facing + 1)) != 0 || S16(fighter + F_REACH_508) < 49) {
        step_on(fighter);
        *B(mark + 8) = 8;
        *W(fighter + F_SPEED_X) = 0x80000;
        CALL2(f_088616EC, fighter, (uint32_t)(S8(fighter + F_STRENGTH) + 8) & 0xFFFF);
        *B(fighter + F_GAUGE_656) = (uint8_t)(S8(fighter + 76) >> 1);
    } else CALL1(f_08917840, fighter);
}

/* (fighter): against character 0x16 (without +430) part 4, shown, move 0x33. Else knocked up: +78
   cleared, the next part, in the air falling by 0.75 from 0x30 over its floor, +10 cleared; with +430
   (against character 9 pushed 0x30 back, its x kept at +0x68) 0x60 over its floor, shown, move 0x32 and
   a flash (0x1E, 1) on it; then 0x0891F938. */
SFA_FUNC(0891F810, move_knockup_start) {
    gaddr fighter = ARG(0), other = *W(fighter + F_OPPONENT);
    int32_t knock = S8(fighter + F_KNOCK_430);
    if (knock == 0 && S8(other + F_CHARACTER_338) == 0x16) {
        *B(fighter + F_PART) = 4; *B(fighter + 1) = 1;
        CALL2(f_0886163C, fighter, 0x33);
        return;
    }
    *B(fighter + F_78) = 0;
    *B(fighter + F_PART) = (uint8_t)(*B(fighter + F_PART) + 1);
    *W(fighter + F_BRAKE_X) = 0;
    *B(fighter + F_AIRBORNE) = 1;
    *W(fighter + F_SPEED_Y) = 0xFFFF4000u;
    *H(fighter + F_Y + 2) = (uint16_t)(S16(fighter + F_FLOOR) + 0x30);
    *B(fighter + 10) = 0;
    if (knock != 0) {
        if (S8(other + F_CHARACTER_338) == 9) {
            *H(fighter + 0x68) = (uint16_t)S16(fighter + F_X + 2);
            *H(fighter + F_X + 2) = (uint16_t)(S16(fighter + F_X + 2) + (*B(fighter + F_FACING) == 0 ? 0x30 : -0x30));
        }
        *H(fighter + F_Y + 2) = (uint16_t)(S16(fighter + F_FLOOR) + 0x60);
        *B(fighter + 1) = 1;
        CALL2(f_0886163C, fighter, 0x32);
        ARG(0) = 0x1E; ARG(1) = 1; f_08822EAC(c);
        if (c->r[2] != 0) *W(c->r[2] + 88) = fighter;
    }
    CALL1(f_0891F938, fighter);
}

/* (fighter): +656 cleared; a pending hit (+123, cleared) counts F_BOUNCES down (move 0x2C as it passes
   0); its pause (+0x53) runs down, and out or lined up the next step, 0x08864D40 and it lands into move
   0x2D + strength; else shaken (8, 4), moved by its speed, 0x08864D40, its guard flipped (+78, added to
   +13) and ticked. */
SFA_FUNC(08922078, move_bounce_flip_2d) {
    gaddr fighter = ARG(0);
    int32_t hit = S8(fighter + F_HIT_STOPPED);
    *B(fighter + F_GAUGE_656) = 0;
    if (hit != 0) {
        *B(fighter + F_HIT_STOPPED) = 0;
        int32_t n = S8(fighter + F_BOUNCES);
        if (n >= 0) {
            *B(fighter + F_BOUNCES) = (uint8_t)(n - 1);
            if ((int8_t)(n - 1) < 0) CALL2(f_088616EC, fighter, 0x2C);
        }
    }
    int8_t left = (int8_t)(S8(fighter + 0x53) - 1);
    *B(fighter + 0x53) = (uint8_t)left;
    if (left < 0 || (uint32_t)(S8(fighter + F_ALIGN_238) - 1) == *B(fighter + F_FACING)) {
        step_on(fighter);
        CALL1(f_08864D40, fighter);
        *H(fighter + F_Y + 2) = (uint16_t)S16(fighter + F_FLOOR); *H(fighter + F_Y) = 0; *B(fighter + F_AIRBORNE) = 0;
        CALL2(f_088616EC, fighter, (uint32_t)(S8(fighter + F_STRENGTH) + 0x2D) & 0xFFFF);
        return;
    }
    CALL3(f_0886E3CC, fighter, 8, 4);
    *W(fighter + F_X) += *W(fighter + F_SPEED_X);
    CALL1(f_08864D40, fighter);
    *B(fighter + F_78) = (uint8_t)((uint32_t)S8(fighter + F_78) ^ 1);
    *B(fighter + 13) = (uint8_t)(*B(fighter + 13) + (uint32_t)S8(fighter + F_78));
    tick(c, fighter);
}

/* (fighter): with +10: hit back (+123 negative) a hop (step 5, 0.5 back, 8.0 up, slowing 0.5) into
   move 9 + strength, or once its timer runs out a dash (step 6, 2.0 along, falling by 0.375) into move
   0x34. Otherwise landed: the next step on its floor at rest, its strength's speed and slowing along,
   move 0x10; else ticked. */
SFA_FUNC(08995320, move_flags_hop_dash_land) {
    gaddr fighter = ARG(0);
    if (*B(fighter + 10) != 0) {
        if (S8(fighter + F_HIT_STOPPED) < 0) {
            *B(fighter + F_STEP) = 5;
            *W(fighter + F_SPEED_X) = 0xFFFF8000u; *W(fighter + F_BRAKE_X) = 0;
            *W(fighter + F_SPEED_Y) = 0x80000; *W(fighter + F_BRAKE_Y) = 0xFFFF8000u;
            CALL2(f_088616EC, fighter, (uint32_t)(S8(fighter + F_STRENGTH) + 9) & 0xFFFF);
            return;
        }
        int16_t left = (int16_t)(S16(fighter + F_TIMER) - 1);
        *H(fighter + F_TIMER) = (uint16_t)left;
        if (left < 0) {
            *B(fighter + F_STEP) = 6;
            *W(fighter + F_SPEED_X) = 0x20000; *W(fighter + F_BRAKE_X) = 0;
            *W(fighter + F_SPEED_Y) = 0; *W(fighter + F_BRAKE_Y) = 0xFFFFA000u;
            CALL2(f_088616EC, fighter, 0x34);
            return;
        }
    }
    if (CALL1(f_08862004, fighter) == 0) { tick(c, fighter); return; }
    step_on(fighter);
    *W(fighter + F_Y) = (uint32_t)S16(fighter + F_FLOOR) << 16;
    *B(fighter + F_AIRBORNE) = 0; *W(fighter + F_SPEED_Y) = 0; *W(fighter + F_BRAKE_Y) = 0;
    gaddr speeds = LANDING_SPEEDS + ((uint32_t)S8(fighter + F_STRENGTH) << 3);
    *W(fighter + F_SPEED_X) = *W(speeds); *W(fighter + F_BRAKE_X) = *W(speeds + 4);
    CALL2(f_088616EC, fighter, 0x10);
}

/* (fighter, shot): the shot takes what a cue-thrown shot takes from its fighter (shot_from_fighter);
   +260 = 0xE in step 10, else 0xC; +311 = 2, +312 = 8. a0 / a2 are left as the PSP code leaves them. */
SFA_FUNC(08963B64, helper_copy_fighter) {
    gaddr fighter = ARG(0), shot = ARG(1);
    shot_from_fighter(shot, fighter, 0);
    *B(shot + 260) = *B(fighter + F_STEP) == 10 ? 0xE : 0xC;
    *B(shot + 311) = 2; *B(shot + 312) = 8;
    ARG(0) = 2; ARG(2) = 8;
}

/* ---- a throw that knocks over, a landing beside an object, stance hops, a glide -------------------- */

void f_0896F62C(Cpu *c); void f_0896F678(Cpu *c);

#define BATTLE_AT      0x092E1228u
#define B_STAGE        0             /* BATTLE + 0, s16: the stage */
#define B_FLAG_61      61            /* s8 */
#define F_GUARD_653    653
#define F_573          573
#define LAND_OFFSETS   0x08A66DB4u   /* s16 by +0x3A6 */
#define HOP_SPEEDS_DBA8  0x08A6DBA8u  /* by strength */
#define GLIDE_573_DBB4   0x08A6DBB4u  /* s16 by strength (or 0x0886E294's answer with +81) */

/* (fighter): a throw starts, the next part: against character 0x20 with BATTLE + 61 move 0x33; on stage 10
   against a computer character 10 with +430, it knocks over (part 2, +82's high byte 0x50, turned round,
   at rest falling by 0.14 from 0xF0, an effect (0x2F) on it) into move 0x32; else move 0x22. */
SFA_FUNC(089001B8, throw_start_knockover) {
    gaddr fighter = ARG(0), other = *W(fighter + F_OPPONENT);
    *B(fighter + F_PART) = (uint8_t)(*B(fighter + F_PART) + 1);
    int32_t who = S8(other + F_CHARACTER_338);
    uint32_t move = 0x22;
    if (who == 0x20 && S8(BATTLE_AT + B_FLAG_61) != 0) move = 0x33;
    else if (S16(BATTLE_AT + B_STAGE) == 10 && who == 10 && S8(other + F_IS_CPU) != 0 && S8(other + F_KNOCK_430) != 0) {
        *H(fighter + F_TIMER) = (uint16_t)(((uint32_t)S16(fighter + F_TIMER) & 0xFF) | 0x5000);
        *B(fighter + F_PART) = 2;
        *B(fighter + F_FACING) = (uint8_t)(*B(fighter + F_FACING) ^ 1);
        *W(fighter + F_BRAKE_X) = 0; *W(fighter + F_SPEED_Y) = 0; *W(fighter + F_SPEED_X) = 0; *W(fighter + F_BRAKE_Y) = 0xFFFFDC00u;
        *H(fighter + F_Y + 2) = 0xF0;
        ARG(0) = 0x2F; ARG(1) = 0; f_08822EAC(c);
        gaddr effect = c->r[2];
        if (effect != 0) {
            *B(effect + 73) = *B(fighter + F_FACING);
            *H(effect + 86) = (uint16_t)S8(fighter + F_SIDE);
            *W(effect + 88) = fighter; *W(effect + 164) = *W(fighter + 164);
        }
        move = 0x32;
    }
    CALL2(f_0886163C, fighter, move);
}

/* (fighter): its pause (+0x53) runs down; past 0 the next step (+653 = -1 when its guard's bit is in
   +238), it lands beside the screen edge's object (the offset +0x3A6 picks; facing left, 0x180 past it),
   the opponent nudged one pixel its way when lined up (then cleared), and move 9. */
SFA_FUNC(08921C9C, move_wait_land_beside_9) {
    gaddr fighter = ARG(0);
    int8_t left = (int8_t)(S8(fighter + 0x53) - 1);
    *B(fighter + 0x53) = (uint8_t)left;
    if (left >= 0) return;
    step_on(fighter);
    if (S8(fighter + F_ALIGN_238) & (1 << (S8(fighter + F_78) & 31))) *B(fighter + F_GUARD_653) = 0xFF;
    gaddr edges = CALL1(f_08821330, fighter);
    int32_t d = S16(LAND_OFFSETS + (uint32_t)(S8(fighter + 0x3A6) * 2));
    int32_t edge = S16(edges + 18);
    uint32_t x = *B(fighter + F_FACING) != 0 ? (uint32_t)(d + edge) : (uint32_t)((int16_t)(-d) + (int16_t)(edge + 0x180));
    gaddr other = *W(fighter + F_OPPONENT);
    *H(fighter + F_X + 2) = (uint16_t)x;
    if (S8(other + F_ALIGN_238) != 0) {
        *H(other + F_X + 2) = (uint16_t)(S16(other + F_X + 2) + (*B(other + F_FACING) != 0 ? 1 : -1));
        *B(other + F_ALIGN_238) = 0;
    }
    CALL2(f_088616EC, fighter, 9);
}

/* (fighter): a pending hit (+123) sets step 2 with 0x0896F678; else 0x0896F62C, and once falling (no
   choice made) or moving back (a choice made) the next step into move 0x1C + twice the strength (at
   rest falling by 0.4375; moving back a hop of 3.5 back slowing by 0.09); otherwise ticked. */
SFA_FUNC(0896E3B8, move_stance_hop_1c) {
    gaddr fighter = ARG(0);
    int32_t choice = S8(fighter + F_CHOICE);
    if (S8(fighter + F_HIT_STOPPED) != 0) { *B(fighter + F_STEP) = 2; CALL1(f_0896F678, fighter); return; }
    CALL1(f_0896F62C, fighter);
    int going = choice < 0 ? (int32_t)*W(fighter + F_SPEED_Y) < 0 : (int32_t)*W(fighter + F_SPEED_X) < 0;
    if (!going) { tick(c, fighter); return; }
    step_on(fighter);
    if (choice < 0) {
        *W(fighter + F_SPEED_Y) = 0; *W(fighter + F_BRAKE_X) = 0; *W(fighter + F_SPEED_X) = 0;
    } else {
        *W(fighter + F_SPEED_X) = 0xFFFC8000u; *W(fighter + F_BRAKE_X) = 0x1800; *W(fighter + F_SPEED_Y) = 0;
    }
    *W(fighter + F_BRAKE_Y) = 0xFFFF9000u;
    int32_t s = S8(fighter + F_STRENGTH);
    CALL2(f_088616EC, fighter, (uint32_t)(s + s + 0x1C) & 0xFFFF);
}

/* (fighter): +543 = 2, ticked; a negative cue starts a hop (step 3, along and up by its strength,
   slowing 0.5, falling by 0.375); else cue 2 (cleared) pushes it (8.0, slowing 0.5), and without a cue
   (+237 once: cleared and +573 by strength) it glides its speed along its facing until that turns. */
SFA_FUNC(089315A8, move_glide_guard_pick) {
    gaddr fighter = ARG(0);
    *B(fighter + F_543) = 2;
    tick(c, fighter);
    int32_t cue = S8(fighter + F_CUE);
    if (cue < 0) {
        *B(fighter + F_STEP) = 3;
        *W(fighter + F_BRAKE_X) = 0xFFFF8000u; *W(fighter + F_BRAKE_Y) = 0xFFFFA000u;
        uint32_t v = *W(HOP_SPEEDS_DBA8 + ((uint32_t)S8(fighter + F_STRENGTH) << 2));
        *W(fighter + F_SPEED_X) = v; *W(fighter + F_SPEED_Y) = v;
        return;
    }
    if (cue == 2) { *B(fighter + F_CUE) = 0; *W(fighter + F_SPEED_X) = 0x80000; *W(fighter + F_BRAKE_X) = 0xFFFF8000u; cue = S8(fighter + F_CUE); }
    if (cue != 0) return;
    if (S8(fighter + 237) != 0) {
        *B(fighter + 237) = 0;
        uint32_t by = CALL1(f_0886E294, fighter);
        if (S8(fighter + 81) == 0) by = (uint32_t)S8(fighter + F_STRENGTH);
        *B(fighter + F_573) = (uint8_t)S16(GLIDE_573_DBB4 + by + by);
    }
    uint32_t speed = *W(fighter + F_SPEED_X);
    *W(fighter + F_X) += *B(fighter + F_FACING) == 0 ? 0u - speed : speed;
    speed += *W(fighter + F_BRAKE_X);
    *W(fighter + F_SPEED_X) = speed;
    if ((int32_t)speed < 0) { *W(fighter + F_BRAKE_X) = 0; *W(fighter + F_SPEED_X) = 0; }
}

void f_088F84BC(Cpu *c);   /* (fighter, shot): set up */

#define SHOT_260_497F4 0x08A497F4u   /* s8 by strength */

/* (fighter): ticked; on a cue step 3, its timer at 6, and shots of list 2 (2) set up by 0x088F84BC:
   +346 six on, +255 = 1, +112 the strength, +260 by strength, +311 = 2, +312 = 8; the second (with +251
   and +286 at +662 or more) with +280 = +662. Not kept or counted. */
SFA_FUNC(088F9CAC, move_flag_projectiles_22) {
    gaddr fighter = ARG(0);
    tick(c, fighter);
    if (S8(fighter + F_CUE) == 0) return;
    *B(fighter + F_STEP) = 3; *H(fighter + F_TIMER) = 6;
    for (int second = 0; second < 2; second++) {
        if (second && !second_shot_ready(fighter)) return;
        ARG(0) = fighter; ARG(1) = 2; ARG(2) = 2; f_08822D2C(c);
        gaddr shot = c->r[2];
        if (shot == 0) return;
        ARG(0) = fighter; ARG(1) = shot; f_088F84BC(c);
        *B(shot + 346) = (uint8_t)(S8(shot + 346) + 6); *B(shot + 255) = 1;
        *H(shot + 112) = (uint16_t)S8(fighter + F_STRENGTH);
        if (second) *B(shot + 280) = (uint8_t)S16(fighter + F_SHOT_LEVEL);
        *B(shot + 311) = 2;
        *B(shot + 260) = (uint8_t)S8(SHOT_260_497F4 + (uint32_t)S8(fighter + F_STRENGTH));
        *B(shot + 312) = 8;
    }
}

/* ---- small move steps: a move picked as a step begins ---------------------------------------------- */

void f_088D3DD8(Cpu *c);   /* (part): its timer */

#define MOVES_BY_194   0x08A790DEu   /* a byte by strength */

/* (fighter): the next part, facing the opponent, move 0. */
SFA_FUNC(088ED7FC, move_start_697) {
    gaddr fighter = ARG(0);
    *B(fighter + F_PART) = (uint8_t)(*B(fighter + F_PART) + 1);
    *B(fighter + F_FACING) = *B(fighter + F_TOWARDS);
    ARG(1) = 0; f_0886163C(c);
}
/* (fighter): the next step, shown, move 0x22. */
SFA_FUNC(089145C8, move_step1_a22) { step_on(ARG(0)); *B(ARG(0) + 1) = 1; ARG(1) = 0x22; f_0886163C(c); }
/* (fighter): the next step, shown, animation 0x32. */
SFA_FUNC(089B0244, move_step1_b32) { step_on(ARG(0)); *B(ARG(0) + 1) = 1; ARG(1) = 0x32; f_088616EC(c); }
/* (fighter): step 3, +656 and +262 cleared, animation 0x12 + strength. */
SFA_FUNC(0896D594, move_set_b12) {
    gaddr fighter = ARG(0);
    *B(fighter + F_STEP) = 3;
    *B(fighter + F_GAUGE_656) = 0; *B(fighter + F_262) = 0;
    ARG(1) = (uint32_t)(S8(fighter + F_STRENGTH) + 0x12) & 0xFFFF; f_088616EC(c);
}
/* (fighter): state 1 / 0 / 1 / 2 standing, move 4. */
SFA_FUNC(0886244C, move_reset_4) {
    gaddr fighter = ARG(0);
    *B(fighter + 4) = 1; *B(fighter + 5) = 0; *B(fighter + F_PART) = 1; *B(fighter + F_STEP) = 2;
    *B(fighter + 696) = 0;
    ARG(1) = 4; f_0886163C(c);
}
/* (fighter): the next step, +262 set, +644 = 2, animation 0x26. */
SFA_FUNC(088F08C4, move_step_b26) {
    gaddr fighter = ARG(0);
    step_on(fighter); *B(fighter + F_262) = 1; *B(fighter + 644) = 2;
    ARG(1) = 0x26; f_088616EC(c);
}
/* (fighter): the next step, its timer at 60, facing the opponent, move 0. */
SFA_FUNC(08908834, move_step_wait_697) {
    gaddr fighter = ARG(0);
    step_on(fighter); *H(fighter + F_TIMER) = 0x3C; *B(fighter + F_FACING) = *B(fighter + F_TOWARDS);
    ARG(1) = 0; f_0886163C(c);
}
/* (fighter): the animation its strength picks plus its +199. */
SFA_FUNC(0894A35C, move_by_194) {
    gaddr fighter = ARG(0);
    ARG(1) = ((uint32_t)*B(MOVES_BY_194 + (uint32_t)S8(fighter + F_STRENGTH)) + (uint32_t)S8(fighter + 199)) & 0xFFFF;
    f_088616EC(c);
}

/* ---- small move steps: ticked, the step moved on by the cue or the animation's end ----------------- */

/* Ticked after `before` has looked at the fighter. */
static void tick_after(Cpu *c, void (*before)(gaddr)) { before(ARG(0)); f_08861848(c); }
static void no_cue_step_2_air(gaddr f) { if (S8(f + F_CUE) == 0) { *B(f + F_STEP) = 2; *B(f + F_AIRBORNE) = 1; } }
static void no_cue_step_1_air(gaddr f) { if (S8(f + F_CUE) == 0) { *B(f + F_STEP) = 1; *B(f + F_AIRBORNE) = 1; } }
static void cue_not_negative_on(gaddr f) { if (S8(f + F_CUE) >= 0) step_on(f); }
static void no_cue_on(gaddr f) { if (S8(f + F_CUE) == 0) step_on(f); }
static void no_cue_on_237(gaddr f) { if (S8(f + F_CUE) == 0) { *B(f + 237) = 0; step_on(f); } }
static void cue_1_on(gaddr f) { if (S8(f + F_CUE) == 1) step_on(f); }
static void cue_taken_on(gaddr f) { if (S8(f + F_CUE) != 0) { *B(f + F_CUE) = 0; step_on(f); } }
static void ended_stand(gaddr f) {
    if (S8(f + F_ANIM_ENDED) < 0) { *B(f + 4) = 1; *B(f + 5) = 0; *B(f + F_PART) = 0; *B(f + F_STEP) = 0; }
}

SFA_FUNC(088F3514, move_tick_77_2)        { tick_after(c, no_cue_step_2_air); }
SFA_FUNC(088F8124, move_tick_77_2_b)      { tick_after(c, no_cue_step_2_air); }
SFA_FUNC(08976CC4, move_tick_77_1)        { tick_after(c, no_cue_step_1_air); }
SFA_FUNC(08968BE4, move_tick_77_nonneg)   { tick_after(c, cue_not_negative_on); }
SFA_FUNC(08984E74, move_tick_77_zero)     { tick_after(c, no_cue_on); }
SFA_FUNC(08912224, move_tick_77_zero_237) { tick_after(c, no_cue_on_237); }
SFA_FUNC(08926C6C, move_tick_77_one)      { tick_after(c, cue_1_on); }
SFA_FUNC(08926DA4, move_tick_77_one_b)    { tick_after(c, cue_1_on); }
SFA_FUNC(0899FA18, move_tick_77_take)     { tick_after(c, cue_taken_on); }
SFA_FUNC(08947770, move_tick_75_end)      { tick_after(c, ended_stand); }

/* (part): once its animation has ended the next state (step cleared); then its timer. */
SFA_FUNC(089CBD94, part_tick_75_next) {
    gaddr part = ARG(0);
    if (S8(part + F_ANIM_ENDED) < 0) { *B(part + 5) = 0; *B(part + 4) = (uint8_t)(*B(part + 4) + 1); }
    f_088D3DD8(c);
}

/* (fighter): ticked, then +656 = its push / 2. */
SFA_FUNC(08917840, move_tick_656) {
    gaddr fighter = ARG(0);
    tick(c, fighter);
    *B(fighter + F_GAUGE_656) = (uint8_t)(S8(fighter + 76) >> 1);
}

/* (fighter): ticked, then step 4 on a cue. */
SFA_FUNC(0892C388, move_tick_then_4) {
    gaddr fighter = ARG(0);
    tick(c, fighter);
    if (S8(fighter + F_CUE) != 0) *B(fighter + F_STEP) = 4;
}

/* ---- more small move steps ------------------------------------------------------------------------- */

void f_0885D134(Cpu *c);   /* (fighter): the knock-out cue */
void f_0887C408(Cpu *c);   /* (fighter, side, n): a voice */
void f_0892B188(Cpu *c); void f_08944300(Cpu *c);
void f_089B298C(Cpu *c);
void f_08837098(Cpu *c);   /* (fighter): counts the move */

static void cue_taken_on_drift(gaddr f) {
    if (S8(f + F_CUE) != 0) { *B(f + F_CUE) = 0; step_on(f); }
    *W(f + F_X) += *W(f + F_SPEED_X);
}
static void no_cue_step_3_speeds(gaddr f) {
    if (S8(f + F_CUE) != 0) return;
    *B(f + F_STEP) = 3; *B(f + F_AIRBORNE) = 1;
    *W(f + F_SPEED_X) = *W(f + F_SPEED_Y); *W(f + F_BRAKE_X) = *W(f + F_BRAKE_Y);
}
static void cue_on_air_mark(gaddr f) { if (S8(f + F_CUE) != 0) { step_on(f); *B(f + F_AIRBORNE) = 1; *B(f + F_MARK + 8) = 0; } }
static void no_cue_on_air_wait(gaddr f) { if (S8(f + F_CUE) == 0) { step_on(f); *B(f + F_AIRBORNE) = 1; *H(f + F_TIMER) = 0x10; } }
static void fall_then_step_6(gaddr f) {
    *W(f + F_Y) += *W(f + F_SPEED_Y);
    uint32_t v = *W(f + F_SPEED_Y) + *W(f + F_BRAKE_Y);
    *W(f + F_SPEED_Y) = v;
    if ((int32_t)v < 0) *B(f + F_STEP) = 6;
}
static void fight_on_next_part(gaddr f) {
    if (S8(BATTLE_AT + 36) == 0 && S8(BATTLE_AT + 28) == 0) *B(f + F_PART) = (uint8_t)(*B(f + F_PART) + 1);
}

SFA_FUNC(088FE170, move_tick_drift)     { tick_after(c, cue_taken_on_drift); }
SFA_FUNC(08902B98, move_tick_77_speeds) { tick_after(c, no_cue_step_3_speeds); }
SFA_FUNC(0890A460, move_tick_77_mark)   { tick_after(c, cue_on_air_mark); }
SFA_FUNC(08910690, move_tick_77_wait)   { tick_after(c, no_cue_on_air_wait); }
SFA_FUNC(089656C0, move_tick_fall)      { tick_after(c, fall_then_step_6); }
SFA_FUNC(088ED82C, move_tick_battle)    { tick_after(c, fight_on_next_part); }

/* Ticked, then `after` looks at the fighter. */
static void tick_then(Cpu *c, void (*after)(gaddr)) { gaddr f = ARG(0); f_08861848(c); after(f); }
static void cue_on_air(gaddr f) { if (S8(f + F_CUE) != 0) { step_on(f); *B(f + F_AIRBORNE) = 1; } }
static void no_cue_on_air(gaddr f) { if (S8(f + F_CUE) == 0) { step_on(f); *B(f + F_AIRBORNE) = 1; } }
static void ended_on_flagged(gaddr f) { if (S8(f + F_ANIM_ENDED) < 0) { step_on(f); *B(f + 235) = 1; } }

SFA_FUNC(088FF45C, move_tick_then_77_set)   { tick_then(c, cue_on_air); }
SFA_FUNC(089069D4, move_tick_then_77_set_b) { tick_then(c, cue_on_air); }
SFA_FUNC(08906BF0, move_tick_then_77_clear) { tick_then(c, no_cue_on_air); }
SFA_FUNC(089873C0, move_tick_then_75)       { tick_then(c, ended_on_flagged); }

/* (fighter): while it has health its voice 0x203 + its +414; else the knock-out cue. */
SFA_FUNC(0885D0F0, fighter_voice_or_ko) {
    gaddr fighter = ARG(0);
    if (S16(fighter + 112) >= 0) {
        ARG(1) = (uint32_t)(int32_t)S8(fighter + F_SIDE); ARG(2) = (uint32_t)(S8(fighter + 414) + 0x203);
        f_0887C408(c);
    } else f_0885D134(c);
}

/* (fighter): the next step, turned round, animation 0x28 (0x2A with a strength). */
SFA_FUNC(089161F8, move_toggle_28) {
    gaddr fighter = ARG(0);
    step_on(fighter);
    *B(fighter + F_FACING) = (uint8_t)(*B(fighter + F_FACING) ^ 1);
    ARG(1) = S8(fighter + F_STRENGTH) == 0 ? 0x28 : 0x2A; f_088616EC(c);
}

/* (fighter): step 1, 0x0892B188, facing the opponent, animation 0x18. */
SFA_FUNC(0892E4F8, move_start_18) {
    gaddr fighter = ARG(0);
    *B(fighter + F_STEP) = 1;
    CALL1(f_0892B188, fighter);
    *B(fighter + F_FACING) = *B(fighter + F_TOWARDS);
    CALL2(f_088616EC, fighter, 0x18);
}

/* (fighter): ticked; on cue 4 step 3, +262 cleared and 0x08944300. */
SFA_FUNC(08944350, move_tick_then_4b) {
    gaddr fighter = ARG(0);
    tick(c, fighter);
    if (S8(fighter + F_CUE) != 4) return;
    *B(fighter + F_STEP) = 3; *B(fighter + F_262) = 0;
    CALL1(f_08944300, fighter);
}

/* (fighter): 0x08862004; once falling step 6 with its y slowing from +820; then ticked. */
SFA_FUNC(089460C0, move_rise_then_fall) {
    gaddr fighter = ARG(0);
    f_08862004(c);
    if ((int32_t)*W(fighter + F_SPEED_Y) < 0) { *B(fighter + F_STEP) = 6; *W(fighter + F_BRAKE_Y) = *W(fighter + 820); }
    tick(c, fighter);
}

/* (fighter): 0x089B298C; the next step once it moves back; then ticked. */
SFA_FUNC(089B1408, move_check96_then_tick) {
    gaddr fighter = ARG(0);
    f_089B298C(c);
    if ((int32_t)*W(fighter + F_SPEED_X) < 0) step_on(fighter);
    tick(c, fighter);
}

/* (fighter): state 1 / 0 / 3 / 0, +266 cleared, standing, +543 = 5, move 0x10. */
SFA_FUNC(089BD024, move_reset_10) {
    gaddr fighter = ARG(0);
    *B(fighter + 4) = 1; *B(fighter + 5) = 0; *B(fighter + F_PART) = 3; *B(fighter + F_STEP) = 0;
    *B(fighter + 266) = 0; *B(fighter + 696) = 0; *B(fighter + F_543) = 5;
    ARG(1) = 0x10; f_0886163C(c);
}

/* (fighter): the next step, animation 0x1D, the move counted and +262 set. */
SFA_FUNC(089C1C68, move_step_1d) {
    gaddr fighter = ARG(0);
    step_on(fighter);
    ARG(1) = 0x1D; f_088616EC(c);
    CALL1(f_08837098, fighter);
    *B(fighter + F_262) = 1;
}

/* ---- a bouncing special, a held special that repeats on the button, two shots ---------------------- */

void f_0886DB2C(Cpu *c);   /* (fighter) */
void f_0887C614(Cpu *c);   /* (fighter): the landing cue */
void f_08987440(Cpu *c);   /* (fighter): moved */
void f_08969098(Cpu *c);
void f_088632C4(Cpu *c);   /* (fighter): 1 when something stops it */
void f_0896900C(Cpu *c);   /* (fighter): the special ends */
void f_0886DC3C(Cpu *c);

#define F_PRESSES      824           /* a word: presses counted */
#define F_REPEATS      828           /* a word */
#define F_REPEAT_ON    832           /* a word: set at the fifth press */
#define F_551          551

/* (fighter): step 0 starts it (step 1, +262 set, standing, the meter by 7, the move counted, its bounces
   (its timer) the strength, animation strength + 0xE); step 1 until a cue goes up (step 2: 5.0 along, 8.0
   up, falling by 1.0); step 2 moves (0x08987440) while above its floor without a cue, then lands with a
   bounce used (step 1 again, or step 3 with +262 cleared once they are out) and the landing cue; step 3
   crouches once the animation ends, else 0x0886DB2C. Ticked in every step but the start. */
SFA_FUNC(089848E0, bouncing_special) {
    gaddr fighter = ARG(0);
    switch (*B(fighter + F_STEP)) {
    case 0: {
        *B(fighter + F_STEP) = 1; *B(fighter + F_262) = 1; *B(fighter + 696) = 0;
        CALL2(f_0886CA2C, fighter, 7);
        CALL1(f_08837098, fighter);
        int32_t s = S8(fighter + F_STRENGTH);
        *H(fighter + F_TIMER) = (uint16_t)s;
        CALL2(f_088616EC, fighter, (uint32_t)(s + 0xE));
        break;
    }
    case 1:
        if (S8(fighter + F_CUE) == 0) {
            *B(fighter + F_STEP) = 2; *B(fighter + F_AIRBORNE) = 1;
            *W(fighter + F_SPEED_X) = 0x50000; *W(fighter + F_SPEED_Y) = 0x80000;
            *W(fighter + F_BRAKE_X) = 0; *W(fighter + F_BRAKE_Y) = 0xFFFF0000u;
        }
        tick(c, fighter);
        break;
    case 2:
        if (S8(fighter + F_CUE) == 0) {
            CALL1(f_08987440, fighter);
            if (S16(fighter + F_FLOOR) < S16(fighter + F_Y + 2)) { tick(c, fighter); break; }
        }
        {
            int16_t left = (int16_t)(S16(fighter + F_TIMER) - 1);
            *B(fighter + F_STEP) = 1;
            *H(fighter + F_TIMER) = (uint16_t)left;
            if (left < 0) { *B(fighter + F_STEP) = 3; *B(fighter + F_262) = 0; }
        }
        *H(fighter + F_Y + 2) = (uint16_t)S16(fighter + F_FLOOR);
        *B(fighter + F_AIRBORNE) = 0; *H(fighter + F_Y) = 0;
        CALL1(f_0887C614, fighter);
        tick(c, fighter);
        break;
    case 3:
        if (S8(fighter + F_ANIM_ENDED) < 0) CALL1(f_08864740, fighter);
        else { CALL1(f_0886DB2C, fighter); tick(c, fighter); }
        break;
    }
}

/* (fighter): shaken (8, 8) and 0x08969098; it ends (0x0896900C) while either side is held or the game
   halts, or something stops it. A person's presses (+0x52 counting down; any punch counts one into
   +824, the fifth sets +832, +0x52 back to 4) keep it going: once the animation ends with +74 at 1 and
   its +0x53 run out, +828 counts the repeat and, with fewer than 3, a fifth press and +0x52 left, it
   goes again (0x0886DC3C, counted, +551 set, the presses cleared, animation strength + 0x13); else it
   ends. Otherwise ticked. */
SFA_FUNC(08968E2C, held_repeat_special) {
    gaddr fighter = ARG(0), presses = fighter + 0x52;
    CALL3(f_0886E3CC, fighter, 8, 8);
    CALL1(f_08969098, fighter);
    if (S8(BATTLE_AT + 13) != 0 || S8(BATTLE_AT + 14) != 0 || S8(0x08E75910u + 38) != 0) { CALL1(f_0896900C, fighter); return; }
    if (CALL1(f_088632C4, fighter) != 0) { CALL1(f_0896900C, fighter); return; }
    if (S8(fighter + F_IS_CPU) == 0) {
        int32_t v = S8(presses);
        *B(presses) = (uint8_t)(v - 1);
        if (v != 0 && (*H(fighter + F_PRESSED_760) & 0x70)) {
            uint32_t n = *W(fighter + F_PRESSES) + 1;
            *W(fighter + F_PRESSES) = n;
            if (n == 5) *W(fighter + F_REPEAT_ON) = 1;
            *B(presses) = 4;
        }
    }
    if (S8(fighter + F_ANIM_ENDED) < 0 && S8(fighter + 74) == 1) {
        int8_t left = (int8_t)(S8(presses + 1) - 1);
        *B(presses + 1) = (uint8_t)left;
        if (left == 0) {
            uint32_t n = *W(fighter + F_REPEATS) + 1;
            *W(fighter + F_REPEATS) = n;
            if ((int32_t)n < 3 && *W(fighter + F_REPEAT_ON) != 0 && S8(presses) != 0) {
                CALL1(f_0886DC3C, fighter);
                CALL1(f_08837098, fighter);
                *B(fighter + F_551) = 1; *W(fighter + F_REPEAT_ON) = 0; *W(fighter + F_PRESSES) = 0;
                *B(presses) = 4; *B(presses + 1) = 1;
                CALL2(f_088616EC, fighter, (uint32_t)(S8(fighter + F_STRENGTH) + 0x13) & 0xFFFF);
            } else CALL1(f_0896900C, fighter);
            return;
        }
    }
    tick(c, fighter);
}

/* (fighter): ticked; on cue 2 the next step, its timer at 5, and shots of list 0xB (+139 cleared), each
   placed (0x089291EC). */
SFA_FUNC(089292B0, special_two_shots) {
    gaddr fighter = ARG(0);
    tick(c, fighter);
    if (S8(fighter + F_CUE) != 2) return;
    step_on(fighter);
    *H(fighter + F_TIMER) = 5;
    for (int second = 0; second < 2; second++) {
        if (second && !second_shot_ready(fighter)) return;
        gaddr shot = make_shot(c, fighter, 0xB);
        if (shot == 0) return;
        shot_from_fighter(shot, fighter, 0);
        *B(shot + 139) = 0;
        keep_shot(fighter, shot);
        if (second) *B(shot + 280) = (uint8_t)S16(fighter + F_SHOT_LEVEL);
        ARG(0) = fighter; ARG(1) = shot; ARG(2) = 0; f_089291EC(c);
    }
}

/* ---- a random pick of three follow-ups, a copy on an end frame, a pair of glows -------------------- */

void f_08821368(Cpu *c);   /* (): a random number */
void f_088D3180(Cpu *c);   /* (fighter) */
void f_088D2E54(Cpu *c);   /* (fighter, n) */
void f_089C3B0C(Cpu *c);   /* (fighter, 0, 0) */
void f_0886469C(Cpu *c);   /* (fighter): standing */
void f_08904248(Cpu *c);

#define F_PARENT       40
#define COPY_260_A954  0x08A8A954u   /* s8 by strength */

/* (fighter): the next step, +824 cleared, and at random one of three (kept as +3): 0 move 0x22; 1 a leap
   over (turned round, its timer at 4, +591 and +671 set, 0x164 across toward the other side, 0x50 over its
   floor, 10.25 along slowing 0.125, 5.5 up falling by 0.3125, in the air, 0x088D3180, move 0x31,
   0x088D2E54 (0x54)); 2 0x089C3B0C and move 0x32. 0 and 2 clear +820. */
SFA_FUNC(089BEFCC, part_random_pick3) {
    gaddr fighter = ARG(0);
    *W(fighter + 824) = 0;
    step_on(fighter);
    f_08821368(c);
    *B(fighter + 3) = (uint8_t)((int32_t)c->r[2] % 3);
    switch (*B(fighter + 3)) {
    case 0: *W(fighter + 820) = 0; CALL2(f_0886163C, fighter, 0x22); break;
    case 1:
        *H(fighter + F_TIMER) = 4;
        *B(fighter + F_FACING) = (uint8_t)(*B(fighter + F_FACING) ^ 1);
        *B(fighter + 591) = 1; *B(fighter + 671) = 1;
        *H(fighter + F_X + 2) = (uint16_t)((uint32_t)S16(fighter + F_X + 2) + (S8(fighter + F_SIDE) == 0 ? 0x164u : 0xFFFFFE9Cu));
        *H(fighter + F_Y + 2) = (uint16_t)(S16(fighter + F_FLOOR) + 0x50);
        *W(fighter + F_SPEED_X) = 0xA4000; *W(fighter + F_BRAKE_X) = 0xFFFFE000u;
        *W(fighter + F_SPEED_Y) = 0x58000; *W(fighter + F_BRAKE_Y) = 0xFFFFB000u;
        *B(fighter + F_AIRBORNE) = 1;
        CALL1(f_088D3180, fighter);
        CALL2(f_0886163C, fighter, 0x31);
        CALL2(f_088D2E54, fighter, 0x54);
        break;
    case 2:
        *W(fighter + 820) = 0;
        CALL3(f_089C3B0C, fighter, 0, 0);
        CALL2(f_0886163C, fighter, 0x32);
        break;
    }
}

/* (fighter): ticked; at the animation's end standing; on its last frame a cue (cleared with +76) makes
   a copy of list 0 (2) with the fighter's +81, +121, +122, +11 .. +14, +38, place, side (as the colour)
   and what it follows: +346 strength + 3, +112 strength + 2, +255 = 3, +347 = 1, +260 by strength, +311 =
   2, +312 = 8; kept and counted. */
SFA_FUNC(08964458, move_end_frame_copy_b) {
    gaddr fighter = ARG(0);
    tick(c, fighter);
    int32_t ended = S8(fighter + F_ANIM_ENDED);
    if (ended & 0x80) { CALL1(f_0886469C, fighter); return; }
    if (ended != 0 || S8(fighter + F_CUE) == 0) return;
    *B(fighter + F_CUE) = 0; *B(fighter + 76) = 0;
    ARG(0) = fighter; ARG(1) = 0; ARG(2) = 2; f_08822D2C(c);
    gaddr copy = c->r[2];
    if (copy == 0) return;
    *B(copy + 122) = *B(fighter + 122); *B(copy + 81) = *B(fighter + 81); *B(copy + 121) = *B(fighter + 121);
    *B(copy + 346) = (uint8_t)(S8(fighter + F_STRENGTH) + 3);
    *H(copy + 112) = (uint16_t)(S8(fighter + F_STRENGTH) + 2);
    *B(copy + 255) = 3; *B(copy + 347) = 1;
    *B(copy + 14) = *B(fighter + 14);
    *H(copy + 86) = (uint16_t)S8(fighter + F_SIDE);
    *W(copy + 164) = *W(fighter + 164);
    *B(copy + F_FACING) = *B(fighter + F_FACING); *B(copy + 12) = *B(fighter + 12); *B(copy + 13) = *B(fighter + 13);
    *H(copy + 38) = *H(fighter + 38); *H(copy + F_X + 2) = *H(fighter + F_X + 2);
    *W(copy + 88) = fighter; *H(copy + F_Y + 2) = *H(fighter + F_Y + 2);
    keep_shot(fighter, copy);
    *B(copy + 260) = (uint8_t)S8(COPY_260_A954 + (uint32_t)S8(fighter + F_STRENGTH));
    *B(copy + 311) = 2; *B(copy + 312) = 8;
}

/* A glow of kind k on the fighter: its +14, facing, +38 (and with `palette` +12 / +13), place, floor and
   +24, tied to it. */
static void glow_on(gaddr glow, gaddr fighter, uint32_t k, int palette) {
    *B(glow + 9) = (uint8_t)k;
    *B(glow + 14) = *B(fighter + 14); *B(glow + F_FACING) = *B(fighter + F_FACING);
    *H(glow + 38) = *H(fighter + 38);
    if (palette) { *B(glow + 12) = *B(fighter + 12); *B(glow + 13) = *B(fighter + 13); }
    *W(glow + F_X) = *W(fighter + F_X); *W(glow + F_Y) = *W(fighter + F_Y);
    *H(glow + F_FLOOR) = *H(fighter + F_FLOOR);
    *W(glow + 88) = fighter; *H(glow + 24) = *H(fighter + 24);
}

/* (fighter): once its parent's animation has ended: its own ended, step 5 into move 0x24 + twice the
   strength; else a cue (cleared) makes a pair of glows (list 0x19: 1 with the palette, then 0) on it,
   then 0x08904248 and a shake (9, 4). */
SFA_FUNC(089040B4, move_glow_pair) {
    gaddr fighter = ARG(0), parent = *W(fighter + F_PARENT);
    if (S8(parent + F_ANIM_ENDED) >= 0) return;
    if (S8(fighter + F_ANIM_ENDED) < 0) {
        *B(fighter + F_STEP) = 5;
        CALL2(f_088616EC, fighter, (uint32_t)((S8(fighter + F_STRENGTH) << 1) + 0x24) & 0xFFFF);
        return;
    }
    if (S8(fighter + F_CUE) != 0) {
        *B(fighter + F_CUE) = 0;
        ARG(0) = 0x19; ARG(1) = 1; f_08822EAC(c);
        gaddr glow = c->r[2];
        if (glow != 0) {
            glow_on(glow, fighter, 1, 1);
            ARG(0) = 0x19; ARG(1) = 0; f_08822EAC(c);
            if (c->r[2] != 0) glow_on(c->r[2], fighter, 0, 0);
        }
    }
    CALL1(f_08904248, fighter);
    CALL3(f_0886E3CC, fighter, 9, 4);
}

/* ---- a throw by the opponent's character, shots, an afterimage and a copy on a cue ----------------- */

void f_089247DC(Cpu *c);   /* (fighter, shot): set up */
void f_08944300(Cpu *c);

#define F_LIFTS_234    234
#define COPY_260_9770  0x08A49770u   /* s8 by strength */

/* (fighter): a throw starts, the next part, shown; by the opponent's character: 0x17 a lift (part 5,
   +234 set, its timer at 0x13, its x kept at +100, 10.0 along slowing 0.375, animation 0x2A); 0xB played
   by the computer move 0; 1 the edge version (part 2, timer 2, 0x60 or 0x120 into the screen by its side,
   facing in, move 0x30); else move 0x22. */
SFA_FUNC(088EDC14, throw_start_by_char) {
    gaddr fighter = ARG(0), other = *W(fighter + F_OPPONENT);
    *B(fighter + F_PART) = (uint8_t)(*B(fighter + F_PART) + 1); *B(fighter + 1) = 1;
    int32_t who = S8(other + F_CHARACTER_338);
    if (who == 0x17) {
        *B(fighter + F_PART) = 5; *B(fighter + F_LIFTS_234) = 1;
        *H(fighter + F_TIMER) = 0x13; *W(fighter + F_SPEED_Y) = *W(fighter + F_X);
        *W(fighter + F_SPEED_X) = 0xA0000; *W(fighter + F_BRAKE_X) = 0xFFFFA000u;
        CALL2(f_088616EC, fighter, 0x2A);
        return;
    }
    uint32_t move = 0x22;
    if (who == 0xB && S8(other + F_IS_CPU) != 0) move = 0;
    else if (who == 1) {
        *B(fighter + F_PART) = 2; *H(fighter + F_TIMER) = 2;
        int32_t edge = S16(CALL1(f_08821330, fighter) + 18);
        int first_side = S8(fighter + F_SIDE) == 0;
        *H(fighter + F_X + 2) = (uint16_t)(edge + (first_side ? 0x60 : 0x120));
        *B(fighter + F_FACING) = first_side ? 1 : 0;
        move = 0x30;
    }
    CALL2(f_0886163C, fighter, move);
}

/* (fighter): a cue (cleared) moves the step on and makes shots of list 0xA set up by 0x089247DC (+255,
   +347, +112 cleared, +311 = 2, +312 = 8, +260 strength + 10; the second with +280 = +662); ticked. */
SFA_FUNC(08921A74, move_flag_projectiles_a) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_CUE) != 0) {
        *B(fighter + F_CUE) = 0;
        step_on(fighter);
        for (int second = 0; second < 2; second++) {
            if (second && !(S8(fighter + 251) != 0 && (S16(fighter + 286) & 0xFFFF) >= (S16(fighter + F_SHOT_LEVEL) & 0xFFFF))) break;
            gaddr shot = make_shot(c, fighter, 0xA);
            if (shot == 0) break;
            ARG(0) = fighter; ARG(1) = shot; f_089247DC(c);
            *B(shot + 255) = 0; *B(shot + 347) = 0; *H(shot + 112) = 0;
            if (second) *B(shot + 280) = (uint8_t)S16(fighter + F_SHOT_LEVEL);
            *B(shot + 311) = 2; *B(shot + 312) = 8;
            *B(shot + 260) = (uint8_t)(S8(fighter + F_STRENGTH) + 0xA);
        }
    }
    tick(c, fighter);
}

/* (fighter): ticked; any cue runs 0x08944300; cue 3 also sets step 2 and makes an afterimage (list 0x10)
   with the fighter's +121, +122, +14, facing, +38, place, side (as the colour) and what it follows:
   +255 = 5, +346 its strength, +347 and +112 cleared, tied to it (+138 set). */
SFA_FUNC(089441EC, move_flag_afterimage_3) {
    gaddr fighter = ARG(0);
    tick(c, fighter);
    int32_t cue = S8(fighter + F_CUE);
    if (cue == 0) return;
    CALL1(f_08944300, fighter);
    if (cue != 3) return;
    *B(fighter + F_STEP) = 2;
    gaddr image = make_shot(c, fighter, 0x10);
    if (image == 0) return;
    *B(image + 122) = *B(fighter + 122); *B(image + 121) = *B(fighter + 121);
    *B(image + 255) = 5; *B(image + 346) = (uint8_t)S8(fighter + F_STRENGTH); *B(image + 347) = 0;
    *B(image + 14) = *B(fighter + 14);
    *H(image + 86) = (uint16_t)S8(fighter + F_SIDE);
    *W(image + 164) = *W(fighter + 164);
    *B(image + F_FACING) = *B(fighter + F_FACING);
    *H(image + 38) = *H(fighter + 38);
    *W(image + F_X) = *W(fighter + F_X); *W(image + F_Y) = *W(fighter + F_Y);
    *H(image + 112) = 0;
    *W(image + 88) = fighter; *B(image + 138) = 1;
}

/* (fighter): ticked; at the animation's end standing; else a cue (cleared) makes a copy of list 2 (3)
   with the fighter's +81, +121, +122, +11 .. +14, +38 and place: +346 strength + 9, +112 twice the
   strength + 3, +255 = 3, +347 = 1, +260 by strength, +311 = 2, +312 = 8; counted. */
SFA_FUNC(088F8FE8, move_flag_copy) {
    gaddr fighter = ARG(0);
    tick(c, fighter);
    if (S8(fighter + F_ANIM_ENDED) < 0) { CALL1(f_0886469C, fighter); return; }
    if (S8(fighter + F_CUE) == 0) return;
    *B(fighter + F_CUE) = 0;
    ARG(0) = fighter; ARG(1) = 2; ARG(2) = 3; f_08822D2C(c);
    gaddr copy = c->r[2];
    if (copy == 0) return;
    *B(copy + 122) = *B(fighter + 122); *B(copy + 121) = *B(fighter + 121); *B(copy + 81) = *B(fighter + 81);
    *B(copy + 346) = (uint8_t)(S8(fighter + F_STRENGTH) + 9);
    *H(copy + 112) = (uint16_t)((S8(fighter + F_STRENGTH) << 1) + 3);
    *B(copy + 255) = 3; *B(copy + 347) = 1;
    *B(copy + 14) = *B(fighter + 14); *B(copy + F_FACING) = *B(fighter + F_FACING);
    *B(copy + 12) = *B(fighter + 12); *B(copy + 13) = *B(fighter + 13);
    *H(copy + 38) = *H(fighter + 38);
    *W(copy + F_X) = *W(fighter + F_X);
    *W(copy + 88) = fighter; *W(copy + F_Y) = *W(fighter + F_Y);
    *B(fighter + F_SHOTS_OUT) = (uint8_t)(*B(fighter + F_SHOTS_OUT) + 1);
    *B(copy + 260) = (uint8_t)S8(COPY_260_9770 + (uint32_t)S8(fighter + F_STRENGTH));
    *B(copy + 311) = 2; *B(copy + 312) = 8;
}

#define HOLD_573_AE10  0x08A5AE10u   /* s8 by strength */

/* (fighter): its timer runs down; at 0 the next step (+237 cleared, at rest along), 0x0886E294 and +573
   by its strength (0 with +81). */
SFA_FUNC(089112B8, object_hold_timer) {
    gaddr fighter = ARG(0);
    int16_t left = (int16_t)(S16(fighter + F_TIMER) - 1);
    *H(fighter + F_TIMER) = (uint16_t)left;
    if (left != 0) return;
    *B(fighter + 237) = 0;
    step_on(fighter);
    *W(fighter + F_SPEED_X) = 0; *W(fighter + F_BRAKE_X) = 0;
    CALL1(f_0886E294, fighter);
    *B(fighter + F_573) = S8(fighter + 81) != 0 ? 0 : (uint8_t)S8(HOLD_573_AE10 + (uint32_t)(int32_t)S8(fighter + F_STRENGTH));
}

/* ---- a part character's throw fall, a puppet with two glows ---------------------------------------- */

void f_088D2D74(Cpu *c); void f_088D2DBC(Cpu *c); void f_088D36D0(Cpu *c);
void f_088D3960(Cpu *c); void f_088D3968(Cpu *c);
void f_088D35D0(Cpu *c);   /* (fighter): 1 when it is down at its floor */
void f_089BE80C(Cpu *c);   /* (fighter, 0) */
void f_088D2E04(Cpu *c);   /* (fighter, n): a bank cue */
void f_0897CAD4(Cpu *c);   /* (fighter, puppet): set up */
void f_0897D3E8(Cpu *c);

#define F_FALL_MARK    824           /* a word */

/* (part character): its part's ending step, 0x08862004; when its timer runs out it drops (at rest,
   1.0 down falling by 0.5, +591 cleared) with bank cue 0x15 (strength 0 or 1) or 0x17 (2), strengths 1
   and 2 marking the fall; falling under 96 with the mark, 0x089BE80C (0); down at its floor: on the
   ground, the next step, move 0x22, its cues and placement (0x088D2DBC, 0x088D36D0, 0x088D3960 (0, 0),
   0x088D3968 (-28, 0)) and 0x088D2D74 on the opponent. The opponent placed. */
SFA_FUNC(089BC458, part_throw_fall) {
    gaddr fighter = ARG(0), other = *W(fighter + F_OPPONENT);
    CALL1(f_088D3EC0, fighter);
    CALL1(f_08862004, fighter);
    int16_t left = (int16_t)(S16(fighter + F_TIMER) - 1);
    *H(fighter + F_TIMER) = (uint16_t)left;
    if (left == 0) {
        *W(fighter + F_SPEED_X) = 0; *W(fighter + F_BRAKE_X) = 0;
        *W(fighter + F_SPEED_Y) = 0xFFFF0000u; *W(fighter + F_BRAKE_Y) = 0xFFFF8000u;
        int32_t s = S8(fighter + F_STRENGTH);
        *B(fighter + 591) = 0;
        if (s == 0 || s == 1) CALL2(f_088D2E04, fighter, 0x15);
        else if (s == 2) CALL2(f_088D2E04, fighter, 0x17);
        if (s == 1 || s == 2) *W(fighter + F_FALL_MARK) = 1;
    }
    if ((int32_t)*W(fighter + F_SPEED_Y) < 0 && *W(fighter + F_FALL_MARK) == 1 && S16(fighter + F_Y + 2) < 96) {
        CALL2(f_089BE80C, fighter, 0);
        *W(fighter + F_FALL_MARK) = 0;
    }
    if (CALL1(f_088D35D0, fighter) == 1) {
        *B(fighter + F_AIRBORNE) = 0;
        step_on(fighter);
        CALL2(f_088616EC, fighter, 0x22);
        CALL1(f_088D2DBC, fighter);
        CALL1(f_088D36D0, fighter);
        CALL3(f_088D3960, fighter, 0, 0);
        CALL3(f_088D3968, fighter, 0xFFFFFFE4u, 0);
        CALL1(f_088D2D74, other);
    }
    CALL1(f_0886DDCC, fighter);
}

/* A glow tied to the fighter and its puppet, with its side (as the colour) and what it follows. */
static void tie_glow(gaddr glow, gaddr fighter) {
    *W(glow + 88) = fighter;
    *W(glow + 92) = *W(fighter + F_SHOT);
    *H(glow + 86) = (uint16_t)S8(fighter + F_SIDE);
    *W(glow + 164) = *W(fighter + 164);
}

/* (fighter): a cue moves the step on (+262 cleared) and makes a puppet (list 0x21) set up by 0x0897CAD4
   (+80 and its strength copied, +255 = 5, +347 and +112 cleared, its floor, +10 its timer, +260 = 0xD,
   +311 = 2, +312 = 8), kept and counted, with two glows (list 0x1C: 1, then 2 with +2 / +3 set), then
   0x0897D3E8. Ticked. */
SFA_FUNC(0897D13C, move_flag_puppet_glows) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_CUE) != 0) {
        *B(fighter + F_262) = 0;
        step_on(fighter);
        ARG(0) = fighter; ARG(1) = 0x21; ARG(2) = 0; f_08822D2C(c);
        gaddr puppet = c->r[2];
        if (puppet != 0) {
            *B(puppet) = 1; *B(puppet + 1) = 0;
            CALL2(f_0897CAD4, fighter, puppet);
            *B(puppet + 80) = *B(fighter + 80);
            *B(puppet + 255) = 5; *B(puppet + 346) = (uint8_t)S8(fighter + F_STRENGTH); *B(puppet + 347) = 0;
            *H(puppet + 112) = 0;
            *H(puppet + F_FLOOR) = *H(fighter + F_FLOOR);
            *B(puppet + 10) = (uint8_t)S16(fighter + F_TIMER);
            keep_shot(fighter, puppet);
            *B(puppet + 260) = 0xD; *B(puppet + 311) = 2; *B(puppet + 312) = 8;
            ARG(0) = 0x1C; ARG(1) = 1; f_08822EAC(c);
            gaddr glow = c->r[2];
            if (glow != 0) {
                *B(glow) = 1; *B(glow + 1) = 0;
                tie_glow(glow, fighter);
                ARG(0) = 0x1C; ARG(1) = 2; f_08822EAC(c);
                gaddr glow2 = c->r[2];
                if (glow2 != 0) {
                    *B(glow2) = 1; *B(glow2 + 1) = 0; *B(glow2 + 2) = 0x1C; *B(glow2 + 3) = 2;
                    tie_glow(glow2, fighter);
                }
            }
            CALL1(f_0897D3E8, fighter);
        }
    }
    tick(c, fighter);
}

/* ---- a hop back with a voice, a held opponent's puppets -------------------------------------------- */

void f_089426E4(Cpu *c);   /* (puppet, fighter): it takes the fighter's place */

/* (fighter): step 0 a hop back (+262 set, flag cleared, standing, counted, voice 0x209, 1.75 back, 8.75
   up falling by 0.625) into move 0xC; step 1 goes up (step 2, in the air) at a frame without a cue;
   step 2 moves and lands on its floor (the next step, +262 cleared, +74 = 1); step 3 stands once the
   animation ends, else 0x0886DB2C. Ticked throughout. */
SFA_FUNC(08984774, move_hop_back_c) {
    gaddr fighter = ARG(0);
    switch (*B(fighter + F_STEP)) {
    case 0:
        *B(fighter + F_STEP) = 1; *B(fighter + F_262) = 1; *B(fighter + 235) = 0; *B(fighter + 696) = 0;
        CALL1(f_08837098, fighter);
        CALL3(f_0887C408, fighter, (uint32_t)(int32_t)S8(fighter + F_SIDE), 0x209);
        *W(fighter + F_SPEED_X) = 0xFFFE4000u; *W(fighter + F_SPEED_Y) = 0x8C000;
        *W(fighter + F_BRAKE_X) = 0; *W(fighter + F_BRAKE_Y) = 0xFFFF6000u;
        CALL2(f_088616EC, fighter, 0xC);
        break;
    case 1:
        if (S8(fighter + F_CUE) == 0) { *B(fighter + F_STEP) = 2; *B(fighter + F_AIRBORNE) = 1; }
        tick(c, fighter);
        break;
    case 2:
        if (S8(fighter + F_CUE) == 0) tick(c, fighter);
        CALL1(f_08987440, fighter);
        if (S16(fighter + F_FLOOR) >= S16(fighter + F_Y + 2)) {
            *B(fighter + F_262) = 0; step_on(fighter);
            *H(fighter + F_Y + 2) = (uint16_t)S16(fighter + F_FLOOR); *B(fighter + F_AIRBORNE) = 0; *H(fighter + F_Y) = 0;
            *B(fighter + 74) = 1;
            tick(c, fighter);
        }
        break;
    case 3:
        if (S8(fighter + F_ANIM_ENDED) < 0) CALL1(f_0886469C, fighter);
        else { CALL1(f_0886DB2C, fighter); tick(c, fighter); }
        break;
    }
}

/* (fighter): ticked; a cue moves the step on (+0x53 = 5) and makes the held opponent's puppets (list
   0xF; with no choice made +2 / +3 = 0x1C / 0) placed by 0x089426E4: +255, +347, +112 cleared, +260 =
   0xC, +311 = 2, +312 = 8, kept and counted; the second with +280 = +662. */
SFA_FUNC(0893E178, move_flag_puppets_f) {
    gaddr fighter = ARG(0);
    tick(c, fighter);
    if (S8(fighter + F_CUE) == 0) return;
    step_on(fighter);
    *B(fighter + 0x53) = 5;
    for (int second = 0; second < 2; second++) {
        if (second && !(S8(fighter + 251) != 0 && (S16(fighter + 286) & 0xFFFF) >= (S16(fighter + F_SHOT_LEVEL) & 0xFFFF))) return;
        gaddr puppet = make_shot(c, fighter, 0xF);
        if (puppet == 0) return;
        if (S8(fighter + F_CHOICE) < 0) { *B(puppet + 2) = 0x1C; *B(puppet + 3) = 0; }
        CALL2(f_089426E4, puppet, fighter);
        *B(puppet + 255) = 0; *B(puppet + 347) = 0; *H(puppet + 112) = 0;
        keep_shot(fighter, puppet);
        if (second) *B(puppet + 280) = (uint8_t)(S16(fighter + F_SHOT_LEVEL) & 0xFF);
        *B(puppet + 260) = 0xC; *B(puppet + 311) = 2; *B(puppet + 312) = 8;
    }
}

/* ---- a hold to charge, a slowed landing, a dash with an afterimage, an arrival hop, the intro,
   the super start's flash, a carry, a leap at the opponent's height -------------------------------- */

void f_0887E560(Cpu *c); void f_089B2A64(Cpu *c); void f_088D31EC(Cpu *c);

#define CHARGE_BUTTONS 0x08AA70D8u   /* u16 by strength */
#define F_CHARGE_A     828           /* a word */
#define F_CHARGE_B     832           /* a word */
#define F_STICK_290    290           /* u16 */
#define FLASH_GUARDS   0x08A249F8u   /* s8 by part */
#define LEAP_HEIGHTS_DOWN    0x08A66A6Cu   /* s16 by character */
#define LEAP_HEIGHTS_CROUCH  0x08A66ABCu
#define LEAP_HEIGHTS_STAND   0x08A66B0Cu

/* A random number, a0 left as it is. */
static uint32_t random_number_here(Cpu *c) { f_08821368(c); return c->r[2]; }

/* (part character): its part's ending step; its first cue 1 marks +820 with bank cues 0x16 and 0x1B;
   while the strength's button is held F_CHARGE_A counts down (released, F_CHARGE_B is cleared and then
   counts down instead); with both out the next step with bank cue 0x17 into move 0x15 + strength. */
SFA_FUNC(089B6274, part_hold_charge) {
    gaddr fighter = ARG(0);
    CALL1(f_088D3EC0, fighter);
    if (*W(fighter + 820) == 0 && S8(fighter + F_CUE) == 1) {
        *B(fighter + F_CUE) = 0; *W(fighter + 820) = 1;
        CALL2(f_088D2E04, fighter, 0x16);
        CALL2(f_088D2E04, fighter, 0x1B);
    }
    int32_t s = S8(fighter + F_STRENGTH);
    uint32_t button = *H(CHARGE_BUTTONS + (uint32_t)(s + s));
    uint32_t a = *W(fighter + F_CHARGE_A);
    if ((*H(fighter + F_STICK_290) & button) == 0) *W(fighter + F_CHARGE_B) = 0;
    uint32_t b = *W(fighter + F_CHARGE_B), left;
    if (a != 0) { *W(fighter + F_CHARGE_A) = a - 1; left = (a - 1) | b; }
    else if (b == 0) left = 0;
    else { *W(fighter + F_CHARGE_B) = b - 1; left = b - 1; }
    if (left != 0) return;
    *W(fighter + F_CHARGE_B) = 0; step_on(fighter); *W(fighter + F_CHARGE_A) = 0;
    CALL2(f_088D2E04, fighter, 0x17);
    CALL2(f_088616EC, fighter, (uint32_t)(S8(fighter + F_STRENGTH) + 0x15));
}

/* (fighter): step 8 into move 0x2F (after 0x0896F678) when lined up with its facing, when a pending
   hit (cleared) runs its timer out, or on landing on its floor (the match slowed for 16 frames,
   0x0887E560); else ticked. */
SFA_FUNC(0896EAE8, move_land_slow_2f) {
    gaddr fighter = ARG(0);
    int lined_up = (S8(fighter + F_ALIGN_238) & (1 << (*B(fighter + F_FACING) & 31))) != 0;
    int go = lined_up;
    if (!go && S8(fighter + F_HIT_STOPPED) != 0) {
        int16_t left = (int16_t)(S16(fighter + F_TIMER) - 1);
        *B(fighter + F_HIT_STOPPED) = 0;
        *H(fighter + F_TIMER) = (uint16_t)left;
        if (left < 0) go = 1; else tick(c, fighter);
    } else if (!go) {
        CALL1(f_0896F62C, fighter);
        int32_t floor = S16(fighter + F_FLOOR);
        if ((floor & 0xFFFF) < (S16(fighter + F_Y + 2) & 0xFFFF)) tick(c, fighter);
        else {
            *H(fighter + F_Y + 2) = (uint16_t)floor;
            *B(BATTLE_SLOWED) = 0x10;
            CALL1(f_0887E560, fighter);
            go = 1;
        }
    }
    if (!go) return;
    *B(fighter + F_STEP) = 8;
    CALL1(f_0896F678, fighter);
    CALL2(f_088616EC, fighter, 0x2F);
}

/* (fighter): without a cue the next step, 0x089B2A64 (7), an afterimage (list 0x1D) with its +121,
   +122, +14, facing, +38, place, side and what it follows (+255 = 5, +346 its strength), and a dash of
   13.0 + strength slowing 0.375; ticked. */
SFA_FUNC(089B2370, move_dash_afterimage) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_CUE) == 0) {
        step_on(fighter);
        CALL2(f_089B2A64, fighter, 7);
        gaddr image = make_shot(c, fighter, 0x1D);
        if (image != 0) {
            *B(image + 122) = *B(fighter + 122); *B(image + 121) = *B(fighter + 121);
            *B(image + 255) = 5; *B(image + 346) = (uint8_t)S8(fighter + F_STRENGTH); *B(image + 347) = 0;
            *B(image + 14) = *B(fighter + 14); *B(image + F_FACING) = *B(fighter + F_FACING);
            *H(image + 38) = *H(fighter + 38); *H(image + F_X + 2) = *H(fighter + F_X + 2);
            *H(image + 112) = 0; *H(image + F_Y + 2) = *H(fighter + F_Y + 2);
            *W(image + 88) = fighter;
            *H(image + 86) = (uint16_t)S8(fighter + F_SIDE);
            *W(image + 164) = *W(fighter + 164);
        }
        *W(fighter + F_SPEED_X) = ((uint32_t)S8(fighter + F_STRENGTH) << 16) + 0xD0000u;
        *W(fighter + F_BRAKE_X) = 0xFFFFA000u;
    }
    tick(c, fighter);
}

/* (part character): its part's ending step, 0x088D31EC; down at its floor: on the ground, the next step,
   its cues (0x088D36D0, 0x088D2DBC, 0x088D3960 (0, 0)), a hop (1.5 along, 3.0 / 3.5 / 4.0 up by
   strength, falling by 0.125), 0x088D3180, move 0xF + strength and +262 cleared. */
SFA_FUNC(089C8074, part_arrive_hop_f) {
    gaddr fighter = ARG(0);
    CALL1(f_088D3EC0, fighter);
    CALL1(f_088D31EC, fighter);
    if (CALL1(f_088D35D0, fighter) != 1) return;
    *B(fighter + F_AIRBORNE) = 0;
    step_on(fighter);
    CALL1(f_088D36D0, fighter);
    CALL1(f_088D2DBC, fighter);
    CALL3(f_088D3960, fighter, 0, 0);
    int32_t s = S8(fighter + F_STRENGTH);
    if (s == 0) *W(fighter + F_SPEED_Y) = 0x30000;
    else if (s == 1) *W(fighter + F_SPEED_Y) = 0x38000;
    else if (s == 2) *W(fighter + F_SPEED_Y) = 0x40000;
    *W(fighter + F_SPEED_X) = 0x18000; *W(fighter + F_BRAKE_X) = 0; *W(fighter + F_BRAKE_Y) = 0xFFFFE000u;
    CALL1(f_088D3180, fighter);
    CALL2(f_088616EC, fighter, (uint32_t)(S8(fighter + F_STRENGTH) + 0xF));
    *B(fighter + F_262) = 0;
}

/* (fighter): the intro: part 0 (with no line-up, the first round and +415 set) makes its intro effect
   (list 2, by its character) tied both ways, then the next part; part 1 stands (shown) once the
   animation ends, else ticks. */
SFA_FUNC(08983498, move_intro_effect) {
    gaddr fighter = ARG(0);
    uint32_t part = *B(fighter + F_PART);
    if (part == 0) {
        if (S16(BATTLE_AT + 56) == 0 && S16(BATTLE_AT + 2) == 0 && S8(fighter + 415) != 0) {
            ARG(0) = 2; ARG(1) = (uint32_t)S8(fighter + F_CHARACTER_338) & 0xFF; f_08822EAC(c);
            gaddr effect = c->r[2];
            if (effect != 0) {
                *B(effect + 1) = 1; *W(effect + 88) = fighter;
                *B(effect + 12) = *B(fighter + 12); *B(effect + 13) = *B(fighter + 13); *B(effect + 14) = *B(fighter + 14);
                *W(fighter + 88) = effect;
            }
        }
        *B(fighter + F_PART) = (uint8_t)(*B(fighter + F_PART) + 1);
    } else if (part == 1) {
        if (S8(fighter + F_ANIM_ENDED) >= 0) { tick(c, fighter); return; }
        *B(fighter + 4) = 1; *B(fighter + 5) = 0; *B(fighter + F_PART) = 0; *B(fighter + F_STEP) = 0;
        CALL2(f_0886163C, fighter, 0);
        *B(fighter + 1) = 1;
    }
}

/* (fighter): while it has health, three flash parts (list 9: kind 2 at random 0x25, else by the
   random's bit 0) tied to it with its character (as +82), their number (+73) and guard (+78); then
   +703 set, a shake (6, 300) and voice 0x2D. */
SFA_FUNC(08880568, super_start_flash) {
    gaddr fighter = ARG(0);
    if (S16(fighter + 112) < 0) return;
    uint32_t r = random_number_here(c);
    uint32_t kind = r == 0x25 ? 2u : (r & 1) ? 1u : 0u;
    for (uint32_t i = 0; i < 3; i++) {
        ARG(0) = 9; ARG(1) = kind; f_08822EAC(c);
        gaddr part = c->r[2];
        if (part == 0) return;
        *B(part + 14) = *B(fighter + 14);
        *W(part + 88) = fighter;
        *H(part + 82) = (uint16_t)S8(fighter + F_CHARACTER_338);
        *B(part + 73) = (uint8_t)i; *B(part + 78) = (uint8_t)S8(FLASH_GUARDS + i);
        *B(part + 10) = 0;
    }
    *B(fighter + 703) = 1;
    CALL3(f_0886E3CC, fighter, 6, 0x12C);
    CALL3(f_0887C408, fighter, (uint32_t)(int32_t)S8(fighter + F_SIDE), 0x2D);
}

/* (fighter): carries its opponent by its speeds and slowings; when the opponent reaches its floor it is
   dropped there (its x its own +96, +78 cleared), the fighter's place rounded down, part 1, turned round,
   move 0x22; else its timer runs down (0x08861BCC once out) and it ticks. */
SFA_FUNC(088EDF00, move_carry_drop) {
    gaddr fighter = ARG(0), other = *W(fighter + F_OPPONENT);
    *W(other + F_X) += *W(fighter + F_SPEED_X);
    uint32_t vy = *W(fighter + F_SPEED_Y);
    *W(fighter + F_SPEED_X) += *W(fighter + F_BRAKE_X);
    *W(other + F_Y) += vy;
    int32_t floor = S16(fighter + F_FLOOR);
    *W(fighter + F_SPEED_Y) += *W(fighter + F_BRAKE_Y);
    if (floor >= S16(other + F_Y + 2)) {
        *W(other + F_Y) = (uint32_t)floor << 16;
        *W(fighter + F_X) &= 0xFFFF0000u; *W(fighter + F_Y) &= 0xFFFF0000u;
        uint32_t x = *W(other + F_SPEED_X);
        *B(other + F_78) = 0; *W(other + F_X) = x;
        *B(fighter + F_PART) = 1; *B(fighter + F_FACING) = (uint8_t)(*B(fighter + F_FACING) ^ 1);
        ARG(0) = fighter; ARG(1) = 0x22; f_0886163C(c);
        return;
    }
    int16_t left = (int16_t)(S16(fighter + F_TIMER) - 1);
    *H(fighter + F_TIMER) = (uint16_t)left;
    if (left < 0) { ARG(0) = fighter; f_08861BCC(c); }
    tick(c, fighter);
}

/* (fighter): a leap at the opponent: the next step, +656 and +123 cleared, counted, 1/32 of the distance
   along, 6.0 up falling by 0.3125 plus 1/32 of the height to the opponent raised by its target height
   (by its stance: down, crouching, standing; kept at +0x3A0) and capped at 144; move 0xA. */
SFA_FUNC(08922794, move_leap_at_height) {
    gaddr fighter = ARG(0), other = *W(fighter + F_OPPONENT);
    *B(fighter + F_GAUGE_656) = 0; step_on(fighter); *B(fighter + F_HIT_STOPPED) = 0;
    CALL1(f_08837098, fighter);
    uint32_t dx = *W(other + F_X) - *W(fighter + F_X);
    *W(fighter + F_BRAKE_X) = 0;
    *W(fighter + F_SPEED_X) = (uint32_t)((int32_t)dx >> 5);
    *W(fighter + F_SPEED_Y) = 0x60000; *W(fighter + F_BRAKE_Y) = 0xFFFFB000u;
    gaddr heights = S8(other + F_AIRBORNE) != 0 ? LEAP_HEIGHTS_DOWN : S8(other + 696) != 0 ? LEAP_HEIGHTS_CROUCH : LEAP_HEIGHTS_STAND;
    *H(fighter + 0x3A0) = (uint16_t)S16(heights + (uint32_t)(S8(other + F_CHARACTER_338) * 2));
    uint32_t dy = *W(other + F_Y) - *W(fighter + F_Y);
    uint16_t high = (uint16_t)((int16_t)(dy >> 16) + S16(fighter + 0x3A0));
    dy = (dy & 0xFFFF) | ((uint32_t)high << 16);
    if (dy > 0x900000u) dy = 0x900000u;
    *W(fighter + F_SPEED_Y) += (uint32_t)((int32_t)dy >> 5);
    CALL2(f_088616EC, fighter, 0xA);
}

/* ---- more small move steps ------------------------------------------------------------------------- */

void f_089452F8(Cpu *c); void f_08908BD8(Cpu *c);

static void no_cue_on_air_clear(gaddr f) {
    if (S8(f + F_CUE) == 0) { *B(f + F_STEP) = 2; *B(f + F_AIRBORNE) = 1; *B(f + F_573) = 0; *B(f + F_GAUGE_656) = 0; }
}
static void cue_taken_on_air(gaddr f) { if (S8(f + F_CUE) != 0) { step_on(f); *B(f + F_CUE) = 0; *B(f + F_AIRBORNE) = 1; } }
static void push_on_air(gaddr f) { if (S8(f + 76) >= 0) { step_on(f); *B(f + F_AIRBORNE) = 1; *B(f + 76) = 0; } }
static void timer_out_on(gaddr f) {
    int16_t left = (int16_t)(S16(f + F_TIMER) - 1);
    *H(f + F_TIMER) = (uint16_t)left;
    if (left == 0) step_on(f);
}
static void ended_next_part_hidden(gaddr f) {
    if (S8(f + F_ANIM_ENDED) < 0) { *B(f + 5) = (uint8_t)(*B(f + 5) + 1); *B(f + 1) = 0; *B(f + 141) = 1; }
}

SFA_FUNC(088EF5B4, move_tick_77_next)      { tick_after(c, no_cue_on_air); }
SFA_FUNC(0892676C, move_tick_77_next_b)    { tick_after(c, no_cue_on_air); }
SFA_FUNC(08963720, move_tick_77_next_c)    { tick_after(c, no_cue_on_air); }
SFA_FUNC(08968B34, move_tick_77_next_d)    { tick_after(c, no_cue_on_air); }
SFA_FUNC(0892B000, move_tick_77_set2)      { tick_after(c, no_cue_on_air_clear); }
SFA_FUNC(0899FA50, move_tick_77_take_next) { tick_after(c, cue_taken_on_air); }
SFA_FUNC(089A4290, move_tick_76_next)      { tick_after(c, push_on_air); }
SFA_FUNC(089650DC, move_tick_timer)        { tick_after(c, timer_out_on); }
/* (part): once its animation ends the next step, hidden, +141 set; then its timer. */
SFA_FUNC(089CC494, part_tick_75_next5)     { ended_next_part_hidden(ARG(0)); f_088D3DD8(c); }

/* (fighter): the next part, 0xF0 over its floor, shown, move 0x22. */
SFA_FUNC(08933938, move_drop_in) {
    gaddr fighter = ARG(0);
    *B(fighter + F_PART) = (uint8_t)(*B(fighter + F_PART) + 1);
    *H(fighter + F_Y + 2) = (uint16_t)(S16(fighter + F_FLOOR) + 0xF0);
    *B(fighter + 1) = 1;
    ARG(1) = 0x22; f_0886163C(c);
}

/* (fighter): step 7, shown, on its floor, +0x52 = 6, move 0x22. */
SFA_FUNC(089897BC, move_land) {
    gaddr fighter = ARG(0);
    *B(fighter + F_STEP) = 7;
    *B(fighter + 1) = 1;
    *H(fighter + F_Y + 2) = (uint16_t)S16(fighter + F_FLOOR);
    *B(fighter + 0x52) = 6;
    ARG(1) = 0x22; f_0886163C(c);
}

/* (fighter): 0x089452F8, step 8 on a cue, then ticked. */
SFA_FUNC(089452BC, move_then_tick_8) {
    gaddr fighter = ARG(0);
    f_089452F8(c);
    if (S8(fighter + F_CUE) != 0) *B(fighter + F_STEP) = 8;
    tick(c, fighter);
}

/* (fighter): ticked, then the next step without a cue. */
SFA_FUNC(089B20E0, move_tick_then_next) {
    gaddr fighter = ARG(0);
    tick(c, fighter);
    if (S8(fighter + F_CUE) == 0) step_on(fighter);
}

/* (fighter): the next step when 0x08908BD8 is negative, then ticked. */
SFA_FUNC(08906A18, move_check_then_tick) {
    gaddr fighter = ARG(0);
    f_08908BD8(c);
    if ((int32_t)c->r[2] < 0) step_on(fighter);
    tick(c, fighter);
}

/* ---- follow-ups that make an effect on a cue (0x0887FD2C) ------------------------------------------ */

void f_0887FD2C(Cpu *c);   /* (fighter, x, y): the effect at an offset */
void f_0887D144(Cpu *c);

static void effect_at(Cpu *c, gaddr fighter, int32_t x, int32_t y) {
    ARG(0) = fighter; ARG(1) = (uint32_t)x; ARG(2) = (uint32_t)y; f_0887FD2C(c);
}
/* +237: -1, or with `by_81` 1 when +81 is set. */
static uint8_t toward_81(gaddr fighter, int by_81) { return !by_81 || S8(fighter + 81) == 0 ? 0xFF : 1; }

/* How a follow-up runs: the cue it waits on (+77 or +76; CUE_NEGATIVE waits for it below 0), the step
   it sets (0: the next), +237 by +81 or not, ticked before the check or after it, and the offset. */
enum { CUE_NEGATIVE = 0x100 };
enum { TICK_AFTER, TICK_BEFORE };
typedef struct { uint16_t cue; uint8_t step, by_81, tick; int16_t x, y; } CueStep;

static void cue_step(Cpu *c, const CueStep *k) {
    gaddr fighter = ARG(0);
    if (k->tick == TICK_BEFORE) tick(c, fighter);
    int32_t cue = S8(fighter + (k->cue & 0xFF));
    if ((k->cue & CUE_NEGATIVE) ? cue < 0 : cue != 0) {
        *B(fighter + F_STEP) = k->step ? k->step : (uint8_t)(*B(fighter + F_STEP) + 1);
        *B(fighter + 237) = toward_81(fighter, k->by_81);
        effect_at(c, fighter, k->x, k->y);
    }
    if (k->tick == TICK_AFTER) tick(c, fighter);
}

SFA_FUNC(088F09BC, fx_step_13)      { static const CueStep k = { 77, 0, 0, TICK_AFTER, 0x13, 0x3C }; cue_step(c, &k); }
SFA_FUNC(089121D0, fx_step_a)       { static const CueStep k = { 77, 0, 0, TICK_AFTER, 0xA, 0x58 }; cue_step(c, &k); }
SFA_FUNC(089A7B44, fx_step_m30)     { static const CueStep k = { 76, 0, 0, TICK_AFTER, -0x30, 0x48 }; cue_step(c, &k); }
SFA_FUNC(08903C70, fx_step2_32)     { static const CueStep k = { 76, 2, 1, TICK_BEFORE, 0x32, 0x2F }; cue_step(c, &k); }
SFA_FUNC(08903F20, fx_step2_m1a)    { static const CueStep k = { 77, 2, 1, TICK_BEFORE, -0x1A, 0x33 }; cue_step(c, &k); }
SFA_FUNC(088F4D54, fx_step2_1a)     { static const CueStep k = { 77, 2, 1, TICK_AFTER, 0x1A, 0x1A }; cue_step(c, &k); }
SFA_FUNC(0892BA4C, fx_step2_m10)    { static const CueStep k = { 77, 2, 1, TICK_AFTER, -0x10, 0x2E }; cue_step(c, &k); }
SFA_FUNC(0892C2C8, fx_step2_3)      { static const CueStep k = { 77, 2, 1, TICK_AFTER, 3, 0x55 }; cue_step(c, &k); }
SFA_FUNC(089075D8, fx_step_m10)     { static const CueStep k = { 77, 0, 1, TICK_AFTER, -0x10, 0x43 }; cue_step(c, &k); }
SFA_FUNC(08931914, fx_step_m1a)     { static const CueStep k = { 77, 0, 1, TICK_BEFORE, -0x1A, 0x44 }; cue_step(c, &k); }
SFA_FUNC(089742FC, fx_step_m1a_48)  { static const CueStep k = { 77, 0, 1, TICK_AFTER, -0x1A, 0x48 }; cue_step(c, &k); }
SFA_FUNC(08945CDC, fx_step2_m13)    { static const CueStep k = { 76, 2, 1, TICK_AFTER, -0x13, 0x53 }; cue_step(c, &k); }
SFA_FUNC(08927480, fx_step_m28)     { static const CueStep k = { 76, 0, 1, TICK_AFTER, -0x28, 0x62 }; cue_step(c, &k); }
SFA_FUNC(0895ED04, fx_step_neg_me)  { static const CueStep k = { 77 | CUE_NEGATIVE, 0, 1, TICK_BEFORE, -0xE, 0x3C }; cue_step(c, &k); }
SFA_FUNC(089681D8, fx_step_m26)     { static const CueStep k = { 77, 0, 1, TICK_AFTER, -0x26, 0x35 }; cue_step(c, &k); }
SFA_FUNC(08969768, fx_step_m48)     { static const CueStep k = { 77, 0, 1, TICK_AFTER, -0x48, 0x42 }; cue_step(c, &k); }
SFA_FUNC(089A44BC, fx_step_m19)     { static const CueStep k = { 77, 0, 1, TICK_AFTER, -0x19, 0x37 }; cue_step(c, &k); }
SFA_FUNC(089A47F0, fx_step_m24)     { static const CueStep k = { 77, 0, 1, TICK_AFTER, -0x24, 0x1F }; cue_step(c, &k); }
SFA_FUNC(089A4B44, fx_step_m19b)    { static const CueStep k = { 77, 0, 1, TICK_AFTER, -0x19, 0x37 }; cue_step(c, &k); }

/* +543 = 2, then a follow-up like the rest. */
static void cue_step_543(Cpu *c, const CueStep *k) { *B(ARG(0) + F_543) = 2; cue_step(c, k); }
SFA_FUNC(08931544, fx_543_step2_f)   { static const CueStep k = { 77, 2, 1, TICK_AFTER, 0xF, 0x44 }; cue_step_543(c, &k); }
SFA_FUNC(0896547C, fx_543_step2_m12) { static const CueStep k = { 77, 2, 1, TICK_AFTER, -0x12, 0x30 }; cue_step_543(c, &k); }

/* (fighter, x, y): 0x0887D144 and the effect at (x, y). */
SFA_FUNC(088D3558, fx_after_d144) {
    gaddr fighter = ARG(0);
    int32_t x = (int16_t)ARG(1), y = (int16_t)ARG(2);
    CALL1(f_0887D144, fighter);
    effect_at(c, fighter, x, y);
}

/* (fighter): on a cue the next step, +237 by +81 and the effect at (-0x10, 0x43); then ticked, on
   whatever a0 holds after the effect is made (the PSP code keeps no copy of the fighter). */
SFA_FUNC(089072BC, fx_step_m10_a0) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_CUE) != 0) {
        step_on(fighter);
        *B(fighter + 237) = toward_81(fighter, 1);
        effect_at(c, fighter, -0x10, 0x43);
    }
    f_08861848(c);
}

/* (fighter): its timer runs down; at 0 the next step, the timer at 0x38, +237 by +81 and the effect at
   (-0x28, 0x3C). */
SFA_FUNC(08911250, fx_after_count) {
    gaddr fighter = ARG(0);
    int16_t left = (int16_t)(S16(fighter + F_TIMER) - 1);
    *H(fighter + F_TIMER) = (uint16_t)left;
    if (left != 0) return;
    step_on(fighter);
    *H(fighter + F_TIMER) = 0x38;
    *B(fighter + 237) = toward_81(fighter, 1);
    effect_at(c, fighter, -0x28, 0x3C);
}

/* (fighter): its step from 0x08A66DCC with +430, else 0x08A66DBC. */
SFA_FUNC(08921E20, step_7_by_430) {
    gaddr fighter = ARG(0);
    gaddr table = S8(fighter + F_KNOCK_430) != 0 ? 0x08A66DCCu : 0x08A66DBCu;
    uint32_t handler = *W(table + ((uint32_t)*B(fighter + F_STEP) << 2));
    ARG(1) = handler; ARG(2) = table;
    rt_call_indirect(c, handler);
}

/* ---- two characters' flashes ----------------------------------------------------------------------- */

void f_0882E138(Cpu *c);   /* (fighter): the fight in white */
void f_0882E1A0(Cpu *c);   /* (fighter): the fight back in black */
void f_0886B68C(Cpu *c);   /* (fighter, move) */
void f_0886B164(Cpu *c);   /* (fighter, sound) */

#define F_FLASH_WORD   832           /* a word: frames */
#define F_FLASH_BYTE   0x339         /* s8: frames */

/* The white flash: the fight in white, ticked. */
static void flash_white(Cpu *c, gaddr fighter) { CALL1(f_0882E138, fighter); tick(c, fighter); }

/* The flash's end: both shaken (9, 4), the next step, `move`, the fight back in black, ticked, the
   opponent's +698 set and `sound`. */
static void flash_end(Cpu *c, gaddr fighter, uint32_t move, uint32_t sound) {
    CALL3(f_0886E3CC, *W(fighter + F_OPPONENT), 9, 4);
    CALL3(f_0886E3CC, fighter, 9, 4);
    step_on(fighter);
    CALL2(f_0886B68C, fighter, move);
    CALL1(f_0882E1A0, fighter);
    tick(c, fighter);
    *B(*W(fighter + F_OPPONENT) + 698) = 1;
    CALL2(f_0886B164, fighter, sound);
}

/* One hit of the flash: one of two moves at random, both shaken (9, 4). */
static void flash_hit(Cpu *c, gaddr fighter, uint32_t even, uint32_t odd) {
    uint32_t move = (random_number_here(c) & 1) ? odd : even;
    CALL2(f_0886B68C, fighter, move);
    CALL3(f_0886E3CC, *W(fighter + F_OPPONENT), 9, 4);
    CALL3(f_0886E3CC, fighter, 9, 4);
}

/* (fighter): its flash wait (+832) runs down; at 0 the next step, the flash 0x3C frames, in white. */
SFA_FUNC(08965204, flash_wait_832) {
    gaddr fighter = ARG(0);
    uint32_t left = *W(fighter + F_FLASH_WORD) - 1;
    *W(fighter + F_FLASH_WORD) = left;
    if (left != 0) return;
    step_on(fighter);
    *W(fighter + F_FLASH_WORD) = 0x3C;
    flash_white(c, fighter);
}

/* (fighter): the same with its wait in +0x339. */
SFA_FUNC(088FA150, flash_wait_339) {
    gaddr fighter = ARG(0);
    int8_t left = (int8_t)(S8(fighter + F_FLASH_BYTE) - 1);
    *B(fighter + F_FLASH_BYTE) = (uint8_t)left;
    if (left != 0) return;
    step_on(fighter);
    *B(fighter + F_FLASH_BYTE) = 0x3C;
    flash_white(c, fighter);
}

/* (fighter): the flash: while +832 runs, a hit every fifth frame (moves 0x5F / 0x5E); at 0 its end
   with move 0x5C and sound 0x5B. */
SFA_FUNC(08965258, flash_run_832) {
    gaddr fighter = ARG(0);
    uint32_t left = *W(fighter + F_FLASH_WORD) - 1;
    *W(fighter + F_FLASH_WORD) = left;
    if (left == 0) { flash_end(c, fighter, 0x5C, 0x5B); return; }
    *H(fighter + F_TIMER) = (uint16_t)(S16(fighter + F_TIMER) + 1);
    if (S16(fighter + F_TIMER) != 5) return;
    *H(fighter + F_TIMER) = 0;
    ARG(0) = 5; ARG(1) = 5;
    flash_hit(c, fighter, 0x5F, 0x5E);
}

/* (fighter): the same with +0x339, a hit every fourth frame (moves 0x6A / 0x69) and the end with move
   0x66 and sound 0x5D. */
SFA_FUNC(088FA1B4, flash_run_339) {
    gaddr fighter = ARG(0);
    int8_t left = (int8_t)(S8(fighter + F_FLASH_BYTE) - 1);
    *B(fighter + F_FLASH_BYTE) = (uint8_t)left;
    if (left == 0) { flash_end(c, fighter, 0x66, 0x5D); return; }
    *H(fighter + F_TIMER) = (uint16_t)((S16(fighter + F_TIMER) + 1) & 3);
    if (S16(fighter + F_TIMER) != 0) return;
    ARG(0) = 0; ARG(1) = fighter + F_MARK;
    flash_hit(c, fighter, 0x6A, 0x69);
}

void f_0897B4FC(Cpu *c);   /* (fighter, a, b, c): an object thrown */

#define THROWN_KEPT    0x08B03FCCu   /* three words: what was thrown last */

/* (fighter): the meter by strength + 3, counted; then standing with +262 set: with +0x338's top bit
   step 4, an object thrown (0x11, 0x55, 8, kept at THROWN_KEPT) and animation 0x1C; else the next step
   with its timer at 4 and animation 0x15 + strength. */
SFA_FUNC(0897CFB4, throw_object_or_wait) {
    gaddr fighter = ARG(0);
    CALL2(f_0886CA2C, fighter, (uint32_t)(S8(fighter + F_STRENGTH) + 3));
    CALL1(f_08837098, fighter);
    *B(fighter + F_262) = 1; *B(fighter + 696) = 0;
    if (S8(fighter + F_MARK + 4) & 0x80) {
        *B(fighter + F_STEP) = 4;
        *W(THROWN_KEPT) = 0x11; *W(THROWN_KEPT + 4) = 0x55; *W(THROWN_KEPT + 8) = 8;
        CALL4(f_0897B4FC, fighter, 0x11, 0x55, 8);
        CALL2(f_088616EC, fighter, 0x1C);
        return;
    }
    step_on(fighter);
    *H(fighter + F_TIMER) = 4;
    CALL2(f_088616EC, fighter, (uint32_t)(S8(fighter + F_STRENGTH) + 0x15) & 0xFFFF);
}

void f_088D36E0(Cpu *c); void f_088D36EC(Cpu *c);
void f_08910BE0(Cpu *c);
void f_0898DAAC(Cpu *c);   /* (fighter): 1 when it may go on */

/* (part): 0x088D36E0, then 0x088D36EC. */
SFA_FUNC(088D36F8, both_d36e0_d36ec) {
    gaddr part = ARG(0);
    f_088D36E0(c);
    CALL1(f_088D36EC, part);
}

/* (fighter): its timer runs down, ticked until it is out, then 0x08910BE0. a1 - a3 are left as the PSP
   code leaves them. */
SFA_FUNC(089107E8, timed_then_10be0) {
    gaddr fighter = ARG(0);
    uint32_t left = (uint32_t)(S16(fighter + F_TIMER) - 1);
    ARG(2) = left; ARG(3) = left << 16; ARG(1) = (uint32_t)(int32_t)(int16_t)left;
    *H(fighter + F_TIMER) = (uint16_t)left;
    if ((int16_t)left != 0) f_08861848(c); else f_08910BE0(c);
}

/* (fighter): once 0x0898DAAC lets it, step 2, hidden, +10 cleared, move 0x40. */
SFA_FUNC(0898958C, wait_then_cue_40) {
    gaddr fighter = ARG(0);
    f_0898DAAC(c);
    if (c->r[2] == 0) return;
    *B(fighter + F_STEP) = 2; *B(fighter + 1) = 0; *B(fighter + 10) = 0;
    CALL2(f_0886163C, fighter, 0x40);
}

#define AIM_STEPS_447C 0x08A7447Cu   /* s16 by +0x3BC */

/* (fighter): its speed to reach its target's x (+0x3C0's high half plus the step +0x3BC picks, turned
   by its facing) in 16 frames (the distance x 0x1000); +16 and +0x3BC cleared. a1 / a2 are left as the
   PSP code leaves them. */
SFA_FUNC(0893E040, object_aim_x) {
    gaddr fighter = ARG(0);
    int32_t dx = S16(AIM_STEPS_447C + 2u * (uint32_t)(int32_t)S8(fighter + 0x3BC));
    if (*B(fighter + F_FACING) != 0) dx = (int16_t)-dx;
    int32_t to = (int16_t)(dx + (int32_t)(*W(fighter + 0x3C0) >> 16));
    int32_t d = (int16_t)(to - S16(fighter + F_X + 2));
    *W(fighter + F_SPEED_X) = (uint32_t)d << 12;
    *H(fighter + F_X) = 0;
    *B(fighter + 0x3BC) = 0;
    ARG(1) = (uint32_t)d << 12; ARG(2) = fighter + 0x3B8;
}

/* ---- a back-flip, the win pose, a throw's hold, a wait that lands, a part's jump ------------------- */

void f_08863600(Cpu *c); void f_08867060(Cpu *c); void f_0886E238(Cpu *c);
void f_0896F5F8(Cpu *c); void f_088D3848(Cpu *c);

#define F_JUMPS        708           /* a pointer: 32 bytes by character, the back-flip at +0x10 */
#define F_POSE         692
#define F_FRAME_296    296
#define F_HOLDS_135    135

/* (fighter): once the animation ends, a back-flip from its jump table (x, y, x slowing, falling, in
   1/256; the x slowing as it is for characters 0x11 / 0x13 with no choice made), turned round (the x
   speeds turned when it then faces right), into move 0x13; else ticked. */
SFA_FUNC(0885B1A0, fighter_backflip) {
    gaddr fighter = ARG(0);
    if (!(S8(fighter + F_ANIM_ENDED) & 0x80)) { tick(c, fighter); return; }
    int32_t who = S8(fighter + F_CHARACTER_338);
    gaddr jump = *W(fighter + F_JUMPS) + ((uint32_t)who << 5) + 0x10;
    *B(fighter + F_STEP) = 1;
    *W(fighter + F_SPEED_X) = (uint32_t)S16(jump) << 8;
    *W(fighter + F_SPEED_Y) = (uint32_t)S16(jump + 2) << 8;
    int raw = S8(fighter + F_CHOICE) == -1 && (who == 0x11 || who == 0x13);
    *W(fighter + F_BRAKE_X) = raw ? (uint32_t)S16(jump + 4) : (uint32_t)S16(jump + 4) << 8;
    *W(fighter + F_BRAKE_Y) = (uint32_t)S16(jump + 6) << 8;
    *B(fighter + F_FACING) = (uint8_t)(*B(fighter + F_FACING) ^ 1);
    if (*B(fighter + F_FACING) != 0) { *W(fighter + F_SPEED_X) = 0u - *W(fighter + F_SPEED_X); *W(fighter + F_BRAKE_X) = 0u - *W(fighter + F_BRAKE_X); }
    CALL2(f_0886163C, fighter, 0x13);
}

/* (fighter): the win pose: state 1 / 4 / 0 / 0, +573 = 1, a pending +251 / +252 cleared, 0x08863600, the
   pose by the first button held (1 - 6; none, or the computer, 0), facing the opponent, move 0 and
   0x08867060. */
SFA_FUNC(08863504, fighter_win_pose_pick) {
    gaddr fighter = ARG(0);
    *B(fighter + 4) = 1; *B(fighter + 5) = 4; *B(fighter + F_PART) = 0; *B(fighter + F_STEP) = 0;
    *B(fighter + F_573) = 1;
    if (S8(fighter + 251) != 0) { *B(fighter + 251) = 0; *H(fighter + 252) = 0; }
    CALL1(f_08863600, fighter);
    uint32_t pose = 0;
    if (S8(fighter + F_IS_CPU) == 0) {
        uint32_t held = *H(fighter + F_HELD_752);
        for (uint32_t i = 0; i < 6 && pose == 0; i++) if (held & (0x10u << i)) pose = i + 1;
    }
    *B(fighter + F_POSE) = (uint8_t)pose;
    *B(fighter + F_FACING) = (uint8_t)S8(fighter + F_TOWARDS);
    CALL2(f_0886163C, fighter, 0);
    CALL1(f_08867060, fighter);
}

/* The throw table's entry for the held opponent (by its character and our frame's +8): x / y offsets,
   then the pose word and the picture. */
static gaddr throw_entry(gaddr fighter, gaddr other) {
    uint32_t frame = *B(*W(fighter + F_FRAME_296) + 8);
    gaddr table = *W(*W(*W(fighter + 416) + 36) + ((uint32_t)(int32_t)S8(other + F_CHARACTER_338) << 2));
    int32_t i = (int16_t)(frame << 2);
    return table + (uint32_t)(i + i);
}
/* The opponent posed by the entry: +261 by the pose word's sign, facing ours turned by its low bits,
   its picture. */
static void throw_pose(Cpu *c, gaddr fighter, gaddr other, gaddr pose) {
    *B(other + 261) = S16(pose) < 0 ? 0xFF : 0;
    uint32_t facing = (uint32_t)(int16_t)(*B(fighter + F_FACING) & 0xFF);
    *B(other + F_FACING) = (uint8_t)(facing ^ ((uint32_t)S16(pose) & 3));
    ARG(0) = other; ARG(1) = (uint32_t)S16(pose + 2) & 0xFFFF; f_0886E238(c);
}

/* (fighter): holding a throw, the opponent placed at the entry's offset from it (x by its facing) and
   posed. */
SFA_FUNC(0886DDCC, throw_hold_place_opp) {
    gaddr fighter = ARG(0), other = *W(fighter + F_OPPONENT);
    if (S8(fighter + F_HOLDS_135) == 0) return;
    gaddr entry = throw_entry(fighter, other);
    int32_t dx = S16(entry), dy = S16(entry + 2), x = S16(fighter + F_X + 2);
    *H(other + F_X + 2) = (uint16_t)(*B(fighter + F_FACING) != 0 ? x - dx : x + dx);
    *H(other + F_Y + 2) = (uint16_t)(S16(fighter + F_Y + 2) + dy);
    throw_pose(c, fighter, other, entry + 4);
}

/* (fighter): holding a throw, it is placed at the entry's offset from the opponent, which is posed. */
SFA_FUNC(0886DEC8, throw_hold_place_self) {
    gaddr fighter = ARG(0), other = *W(fighter + F_OPPONENT);
    if (S8(fighter + F_HOLDS_135) == 0) return;
    gaddr entry = throw_entry(fighter, other);
    int32_t dx = S16(entry), dy = S16(entry + 2), x = S16(other + F_X + 2);
    *H(fighter + F_X + 2) = (uint16_t)(*B(fighter + F_FACING) != 0 ? x + dx : x - dx);
    *H(fighter + F_Y + 2) = (uint16_t)(S16(other + F_Y + 2) - dy);
    throw_pose(c, fighter, other, entry + 4);
}

/* (fighter): lined up with its facing, or its +0x53 run out: step 8, +0x53 = 14, move 7 + twice the
   strength; else a pending hit (cleared) counts +0x52 down and past 0 step 7 (in the air, +234 set,
   0x0896F678, ticked); otherwise 0x0896F5F8 and ticked. */
SFA_FUNC(0896DCB8, move_wait_land_7_b) {
    gaddr fighter = ARG(0);
    int land = (S8(fighter + F_ALIGN_238) & (1 << (*B(fighter + F_FACING) & 31))) != 0;
    if (!land) {
        int8_t left = (int8_t)(S8(fighter + 0x53) - 1);
        *B(fighter + 0x53) = (uint8_t)left;
        land = left < 0;
    }
    if (land) {
        *B(fighter + F_STEP) = 8; *B(fighter + 0x53) = 0xE;
        CALL2(f_088616EC, fighter, (uint32_t)((S8(fighter + F_STRENGTH) << 1) + 7) & 0xFFFF);
        return;
    }
    if (S8(fighter + F_HIT_STOPPED) != 0) {
        *B(fighter + F_HIT_STOPPED) = 0;
        int8_t left = (int8_t)(S8(fighter + 0x52) - 1);
        *B(fighter + 0x52) = (uint8_t)left;
        if (left < 0) {
            *B(fighter + F_STEP) = 7; *B(fighter + F_AIRBORNE) = 1; *B(fighter + F_LIFTS_234) = 1;
            CALL1(f_0896F678, fighter);
            tick(c, fighter);
            return;
        }
    }
    CALL1(f_0896F5F8, fighter);
    tick(c, fighter);
}

/* (part character): its part's ending step; a cue moves the step on (in the air), 0x088D3848 and a jump
   by strength (3.75 / 4.75 / 6.0 along, 6.0 / 6.5 / 8.0 up, falling by 0.4375 / 0.4375 / 0.5; along its
   facing), then 0x088D2E54 (0x3C) and bank cue 0xB. */
SFA_FUNC(089B5B7C, part_flag_jump_b) {
    gaddr fighter = ARG(0);
    CALL1(f_088D3EC0, fighter);
    if (S8(fighter + F_CUE) == 0) return;
    step_on(fighter); *B(fighter + F_AIRBORNE) = 1;
    CALL1(f_088D3848, fighter);
    static const uint32_t along[3] = { 0x3C000, 0x4C000, 0x60000 }, up[3] = { 0x60000, 0x68000, 0x80000 },
                          fall[3] = { 0xFFFF9000u, 0xFFFF9000u, 0xFFFF8000u };
    int32_t s = S8(fighter + F_STRENGTH);
    if (s >= 0 && s <= 2) { *W(fighter + F_SPEED_X) = along[s]; *W(fighter + F_SPEED_Y) = up[s]; *W(fighter + F_BRAKE_Y) = fall[s]; }
    *W(fighter + F_BRAKE_X) = 0;
    if (*B(fighter + F_FACING) == 0) *W(fighter + F_SPEED_X) = 0u - *W(fighter + F_SPEED_X);
    CALL2(f_088D2E54, fighter, 0x3C);
    CALL2(f_088D2E04, fighter, 0xB);
}

/* ---- a leap, a special that makes its effect once, the common end of a move ------------------------ */

void f_08921FD8(Cpu *c); void f_0886D468(Cpu *c); void f_088370D8(Cpu *c); void f_0891F508(Cpu *c);

/* (fighter): +656 cleared, ticked; with a negative cue the next step, in the air, +123 cleared, 9.0
   along its facing with nothing else moving, and move strength + 0x29; else 0x08921FD8. */
SFA_FUNC(08921F40, leap_to_fd8) {
    gaddr fighter = ARG(0);
    *B(fighter + F_GAUGE_656) = 0;
    tick(c, fighter);
    if (S8(fighter + F_CUE) >= 0) { CALL1(f_08921FD8, fighter); return; }
    step_on(fighter);
    *B(fighter + F_AIRBORNE) = 1; *B(fighter + F_HIT_STOPPED) = 0;
    *W(fighter + F_BRAKE_X) = 0; *W(fighter + F_SPEED_Y) = 0; *W(fighter + F_BRAKE_Y) = 0;
    *W(fighter + F_SPEED_X) = *B(fighter + F_FACING) != 0 ? 0x90000u : 0xFFF70000u;
    CALL2(f_088616EC, fighter, (uint32_t)(S8(fighter + F_STRENGTH) + 0x29) & 0xFFFF);
}

/* (fighter): step 0 starts it (step 1, the meter by distance, 0x088370D8, 0x0891F508, move 0x24); step
   1 ticks: without a cue +237 cleared, the next step and standing; on a cue other than 2 it becomes 2,
   +237 by +81 and the effect at (0xE, 0x50). */
SFA_FUNC(0891B39C, fx_once_e) {
    gaddr fighter = ARG(0);
    uint32_t step = *B(fighter + F_STEP);
    if (step == 0) {
        *B(fighter + F_STEP) = 1;
        CALL1(f_0886D468, fighter); CALL1(f_088370D8, fighter); CALL1(f_0891F508, fighter);
        CALL2(f_088616EC, fighter, 0x24);
        return;
    }
    if (step != 1) return;
    tick(c, fighter);
    int32_t cue = S8(fighter + F_CUE);
    if (cue == 0) { *B(fighter + 237) = 0; step_on(fighter); CALL1(f_0886469C, fighter); }
    else if (cue != 2) {
        *B(fighter + F_CUE) = 2;
        *B(fighter + 237) = toward_81(fighter, 1);
        effect_at(c, fighter, 0xE, 0x50);
    }
}

/* (fighter): the commonest move step: standing again once the animation has ended, else ticked. */
static void stand_or_tick(Cpu *c) {
    if (S8(ARG(0) + F_ANIM_ENDED) < 0) f_0886469C(c); else f_08861848(c);
}
SFA_FUNC(088F08FC, move_end_round_or_tick_08fc) { stand_or_tick(c); }
SFA_FUNC(088F1108, move_end_round_or_tick_1108) { stand_or_tick(c); }
SFA_FUNC(088FA2C4, move_end_round_or_tick_a2c4) { stand_or_tick(c); }
SFA_FUNC(088FE1B4, move_end_round_or_tick_e1b4) { stand_or_tick(c); }
SFA_FUNC(0890C800, move_end_round_or_tick_c800) { stand_or_tick(c); }
SFA_FUNC(089221A0, move_end_round_or_tick_21a0) { stand_or_tick(c); }
SFA_FUNC(0892BCC8, move_end_round_or_tick_bcc8) { stand_or_tick(c); }
SFA_FUNC(0892C538, move_end_round_or_tick_c538) { stand_or_tick(c); }
SFA_FUNC(08931468, move_end_round_or_tick_1468) { stand_or_tick(c); }
SFA_FUNC(0893675C, move_end_round_or_tick_675c) { stand_or_tick(c); }
SFA_FUNC(0893E9D0, move_end_round_or_tick_e9d0) { stand_or_tick(c); }
SFA_FUNC(0895EB90, move_end_round_or_tick_eb90) { stand_or_tick(c); }
SFA_FUNC(08965358, move_end_round_or_tick_5358) { stand_or_tick(c); }
SFA_FUNC(08969218, move_end_round_or_tick_9218) { stand_or_tick(c); }
SFA_FUNC(08969370, move_end_round_or_tick_9370) { stand_or_tick(c); }
SFA_FUNC(089698BC, move_end_round_or_tick_98bc) { stand_or_tick(c); }
SFA_FUNC(0899C54C, move_end_round_or_tick_c54c) { stand_or_tick(c); }
SFA_FUNC(089A4734, move_end_round_or_tick_4734) { stand_or_tick(c); }
SFA_FUNC(089A4A80, move_end_round_or_tick_4a80) { stand_or_tick(c); }
SFA_FUNC(089A70BC, move_end_round_or_tick_70bc) { stand_or_tick(c); }
SFA_FUNC(089B18F8, move_end_round_or_tick_18f8) { stand_or_tick(c); }

/* (part character): standing once the animation has ended, else its part's ending step. */
SFA_FUNC(088D3A80, part_end_round_or_tick) {
    if (S8(ARG(0) + F_ANIM_ENDED) < 0) f_0886469C(c); else f_088D3EC0(c);
}

/* (part character): its part's ending step, then standing once the animation has ended. */
SFA_FUNC(089C9010, part_tick_then_round) {
    gaddr fighter = ARG(0);
    f_088D3EC0(c);
    if (S8(fighter + F_ANIM_ENDED) < 0) { ARG(0) = fighter; f_0886469C(c); }
}

/* (fighter): as the common step, its mark's +4 cleared when it ends. */
SFA_FUNC(0891B018, move_end_round_or_tick_mark) {
    if (S8(ARG(0) + F_ANIM_ENDED) < 0) *B(ARG(0) + F_MARK + 4) = 0;
    stand_or_tick(c);
}

/* (fighter): its +0x52 wait runs down; past 0 standing again. */
SFA_FUNC(08968638, move_wait_then_round) {
    gaddr fighter = ARG(0);
    int8_t left = (int8_t)(S8(fighter + 0x52) - 1);
    *B(fighter + 0x52) = (uint8_t)left;
    if (left < 0) f_0886469C(c);
}

/* ---- an air move's way down, the block's start ----------------------------------------------------- */

void f_08984CF8(Cpu *c);   /* (fighter): the air attack */
void f_08984D38(Cpu *c);   /* (fighter): the air throw */
void f_08987118(Cpu *c); void f_08987404(Cpu *c); void f_08984DF4(Cpu *c);
void f_08863E1C(Cpu *c);   /* (fighter, 1): 1 when it turns to block */
void f_0885D584(Cpu *c);
void f_08861724(Cpu *c);   /* (fighter, n): move n */
void f_08863940(Cpu *c);   /* (fighter): the paid escape */

static int air_throw_check(Cpu *c, gaddr fighter) { ARG(0) = fighter; ARG(1) = 0x2E; f_0886B100(c); return c->r[2] != 0; }

/* (fighter): an air move's way down. Falling, a person on a punch (or command 0x2B) takes the next step:
   the attack, or with a direction held and the throw check passing the throw. The computer does the same
   within 0x28 of its floor and higher up only throws. Otherwise 0x08987118 and 0x08987404, then ticked
   until 32 above its floor, where it is set down for the next step (0x08984DF4). */
SFA_FUNC(08984B70, air_move_down) {
    gaddr fighter = ARG(0);
    if ((int32_t)*W(fighter + F_SPEED_Y) < 0) {
        if (S8(fighter + F_IS_CPU) == 0) {
            int go = (*H(fighter + F_PRESSED_760) & 0x70) != 0;
            if (!go) { ARG(0) = fighter; ARG(1) = 0x2B; f_08867C30(c); go = c->r[2] != 0; }
            if (go) {
                step_on(fighter);
                if ((*H(fighter + F_STICK_290) & 7) != 0 && air_throw_check(c, fighter)) CALL1(f_08984D38, fighter);
                else CALL1(f_08984CF8, fighter);
                return;
            }
        } else if (S16(fighter + F_FLOOR) + 0x28 < S16(fighter + F_Y + 2)) {
            if (air_throw_check(c, fighter)) { CALL1(f_08984D38, fighter); return; }
        } else {
            step_on(fighter);
            CALL1(air_throw_check(c, fighter) ? f_08984D38 : f_08984CF8, fighter);
            return;
        }
    }
    CALL1(f_08987118, fighter);
    CALL1(f_08987404, fighter);
    int32_t floor = S16(fighter + F_FLOOR);
    if (floor - 32 < S16(fighter + F_Y + 2)) { tick(c, fighter); return; }
    step_on(fighter);
    *H(fighter + F_Y + 2) = (uint16_t)floor; *B(fighter + F_AIRBORNE) = 0; *H(fighter + F_Y) = 0;
    CALL1(f_08984DF4, fighter);
}

/* The block: crouching (+696 set, move 0xF) or standing (cleared, move 0xC). The calls here set only
   the arguments the PSP code sets: the callees read what the others hold. */
static void block(Cpu *c, gaddr fighter, int crouching) {
    *B(fighter + 696) = crouching ? 1 : 0;
    ARG(0) = fighter; ARG(1) = crouching ? 0xF : 0xC; f_08861724(c);
}
static void call_on(Cpu *c, gaddr fighter, GuestFunc f) { ARG(0) = fighter; f(c); }

/* (fighter): the block's start. When 0x08863E1C says so the next step, facing away from +134, and
   0x0885D584. Ticked with no health left or something held. A person holding back blocks (crouching
   with down held), else ticks. The computer with a full gauge, a choice made and +500 takes the paid
   escape; else crouches when the opponent has +310 or crouches on the ground, and stands otherwise. */
SFA_FUNC(0885D3F8, block_start) {
    gaddr fighter = ARG(0), other = *W(fighter + F_OPPONENT);
    ARG(1) = 1; f_08863E1C(c);
    if (c->r[2] != 0) {
        int32_t side = S8(fighter + 134);
        step_on(fighter);
        *B(fighter + F_FACING) = (uint8_t)((side ^ 1) & 1);
        call_on(c, fighter, f_0885D584);
        return;
    }
    if (S16(fighter + 112) < 0 || *W(fighter + 816) != 0) { call_on(c, fighter, f_08861848); return; }
    if (S8(fighter + F_IS_CPU) == 0) {
        uint32_t held = *H(fighter + F_HELD_752);
        if (!(held & 1)) call_on(c, fighter, f_08861848);
        else block(c, fighter, (held & 4) != 0);
        return;
    }
    if (S16(fighter + 366) == 0x90 && S8(fighter + F_CHOICE) != -1 && S8(fighter + 500) != 0) { call_on(c, fighter, f_08863940); return; }
    block(c, fighter, S8(other + 310) != 0 || (S8(other + 73) == 0 && S8(other + 696) != 0));
}

/* ---- falls and landings, lunges to a mark, hops, shots and copies on a cue ------------------------- */

void f_088F965C(Cpu *c);   /* (fighter): the guard dash */
void f_0896F62C(Cpu *c); void f_0896F498(Cpu *c); void f_0896F568(Cpu *c); void f_0896F678(Cpu *c);
void f_0896F5F8(Cpu *c); void f_08987440(Cpu *c); void f_0886469C(Cpu *c); void f_0886DB2C(Cpu *c);
void f_0887C408(Cpu *c);   /* (fighter, side, n): a voice */
void f_088D31AC(Cpu *c); void f_088D3EC0(Cpu *c); void f_08881F94(Cpu *c); void f_08867BF0(Cpu *c);
void f_08864D40(Cpu *c); void f_089B14B0(Cpu *c); void f_089B2A18(Cpu *c); void f_089B298C(Cpu *c);
void f_08862484(Cpu *c); void f_088628EC(Cpu *c); void f_088F38E4(Cpu *c); void f_088F84BC(Cpu *c);
void f_089A3B6C(Cpu *c); void f_089BAA50(Cpu *c); void f_089BAAA8(Cpu *c); void f_089BAB0C(Cpu *c);
void f_0886B68C(Cpu *c); void f_0890CC04(Cpu *c); void f_0890D498(Cpu *c); void f_0887E460(Cpu *c);
void f_0887E4A0(Cpu *c); void f_0887E4E0(Cpu *c); void f_08937790(Cpu *c); void f_0893B674(Cpu *c);
void f_0887DD30(Cpu *c); void f_089371B8(Cpu *c); void f_0886175C(Cpu *c); void f_08937820(Cpu *c);
void f_0886E17C(Cpu *c); void f_08821330(Cpu *c);

#define GAME_AT        0x08E75910u
#define G_FRAME        32            /* u8: frames counted */
#define G_FLAGS_59     59            /* s8 */
#define F_PART_FLAG_10 10
#define F_TURN_BITS    238           /* s8: bit (facing) asks it to stop */
#define F_STOP_648     648
#define F_ROLLS        (F_MARK + 5)  /* s8: rolls left */
#define F_REACH        0x3B8         /* a word, 16.16: how far it reaches */
#define TICK_JUMPS_573 0x08A9D710u   /* s8 by strength (or 0x0886E294's answer with +81) */
#define TICK_JUMPS     0x08A9D6E0u   /* x, x slowing, y, fall by strength */
#define GUARD_PICK_53  0x08A8DFC4u   /* s8 by strength (or 0x0886E294's answer with +81) */
#define SLOW_HOP_573   0x08A85B8Cu   /* s8 by strength (or 0x0886E294's answer with +81) */
#define SLOW_HOP_X     0x08A85B90u   /* by strength */
#define GLIDE_HOP_X    0x08A8A9F4u   /* by strength */
#define GLIDE_HOP_Y    0x08A8AA00u
#define ROLL_ANIMS     0x08A585CCu   /* u16 by rolls left */
#define ROLL_SHAKES    0x08A58184u   /* u8 pairs by strength: its own, the opponent's */
#define REACH_BOXES    0x08A6E710u
#define REACH_FRAMES   0x08A6E544u   /* 10 bytes each */

static void on_floor(gaddr f) { *H(f + F_Y + 2) = (uint16_t)S16(f + F_FLOOR); *B(f + F_AIRBORNE) = 0; *H(f + F_Y) = 0; }
static void fall_by_speed(gaddr f) {
    uint32_t speed = *W(f + F_SPEED_Y);
    *W(f + F_Y) = *W(f + F_Y) + speed;
    *W(f + F_SPEED_Y) = speed + *W(f + F_BRAKE_Y);
}
static int above_floor(gaddr f) { return S16(f + F_FLOOR) < S16(f + F_Y + 2); }
static int turn_asked(gaddr f) { return (S8(f + F_TURN_BITS) & (1 << (*B(f + F_FACING) & 31))) != 0; }
static uint32_t by_strength_or_81(Cpu *c, gaddr f) {
    uint32_t answer = CALL1(f_0886E294, f);
    return S8(f + 81) == 0 ? (uint32_t)S8(f + F_STRENGTH) : answer;
}

/* (fighter): once the animation ends step 1 and `dash`; else nudged by the cue and ticked. */
static void creep_then_dash(Cpu *c, GuestFunc dash) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_ANIM_ENDED) < 0) { *B(fighter + F_STEP) = 1; CALL1(dash, fighter); return; }
    *H(fighter + F_X + 2) = (uint16_t)(S16(fighter + F_X + 2) + S8(fighter + F_CUE));
    tick(c, fighter);
}
SFA_FUNC(088F9614, move_creep_then_guard_dash_b) { creep_then_dash(c, f_088F965C); }

/* (fighter): falling; in the air it slides toward its facing and ticks; down, the next step on the
   floor (+262 cleared), the landing's sound and animation 0x18. */
SFA_FUNC(08931168, move_fall_slide_land_18) {
    gaddr fighter = ARG(0);
    fall_by_speed(fighter);
    if (above_floor(fighter)) {
        uint32_t speed = *W(fighter + F_SPEED_X);
        *W(fighter + F_X) = *W(fighter + F_X) + (*B(fighter + F_FACING) != 0 ? speed : 0u - speed);
        *W(fighter + F_SPEED_X) = speed + *W(fighter + F_BRAKE_X);
        tick(c, fighter);
        return;
    }
    step_on(fighter);
    *B(fighter + F_262) = 0;
    on_floor(fighter);
    CALL1(f_0887C614, fighter);
    CALL2(f_088616EC, fighter, 0x18);
}

/* (fighter): 0x0896F62C; in the air ticked; down, a shake (8, 12), the next step on the floor, a hop
   back (x -1.17, y 10.0 falling -0.5), the match slowed 32 frames, 0x0896F498, 0x0896F568, voice 0x27
   and animation 0x1F. */
SFA_FUNC(0896B568, move_land_slow_hop_1f) {
    gaddr fighter = ARG(0);
    CALL1(f_0896F62C, fighter);
    if (*H(fighter + F_FLOOR) < *H(fighter + F_Y + 2)) { tick(c, fighter); return; }
    CALL3(f_0886E3CC, fighter, 8, 0xC);
    step_on(fighter);
    *H(fighter + F_Y + 2) = (uint16_t)S16(fighter + F_FLOOR);
    *W(fighter + F_SPEED_X) = 0xFFFED44Bu; *W(fighter + F_BRAKE_X) = 0;
    *W(fighter + F_SPEED_Y) = 0xA0000; *W(fighter + F_BRAKE_Y) = 0xFFFF8000u;
    *B(BATTLE_SLOWED) = 0x20;
    CALL1(f_0896F498, fighter);
    CALL1(f_0896F568, fighter);
    CALL3(f_0887C408, fighter, (uint32_t)S8(fighter + F_SIDE), 0x27);
    CALL2(f_0886163C, fighter, 0x1F);
}

/* A lunge: it moves on, and stops into its animation once past its mark, when +238 asks for its way of
   moving (1 back, 2 forward), or within 80 of the opponent's x (32 ahead); else ticked. The animation
   is 0x3F, or for the second lunge 0x3C (0x3D at strength 2). */
static void lunge_to_mark(Cpu *c, gaddr fighter, int second) {
    gaddr other = *W(fighter + F_OPPONENT);
    uint32_t speed = *W(fighter + F_SPEED_X);
    *W(fighter + F_X) = *W(fighter + F_X) + speed;
    int facing = *B(fighter + F_FACING) != 0;
    int32_t x = S16(fighter + F_X + 2), mark = S16(fighter + F_MARK);
    int short_of_mark = (int16_t)(facing ? mark - x : x - mark) >= 0;
    int asked = S8(fighter + F_238) == ((int32_t)speed < 0 ? 1 : 2);
    uint32_t ahead = facing ? 0x20u : 0xFFE0u;
    int near = ((ahead + (uint32_t)x - (uint32_t)S16(other + F_X + 2) + 0x50) & 0xFFFF) <= 0xA0;
    if (short_of_mark && !asked && !near) { tick(c, fighter); return; }
    uint32_t move = !second ? 0x3F : S8(fighter + F_STRENGTH) == 2 ? 0x3D : 0x3C;
    step_on(fighter);
    CALL2(f_088616EC, fighter, move);
}
SFA_FUNC(08916B68, move_lunge_to_mark_3f) { lunge_to_mark(c, ARG(0), 0); }
SFA_FUNC(08916900, move_lunge_to_mark_3c) { lunge_to_mark(c, ARG(0), 1); }

/* (fighter): the wait at +0x53 runs down; past it the next step, +237 / +573 / +0x392 cleared, a new
   wait by strength (GUARD_PICK_53), +0x52 = 2 at strength 0 (else 0), +74 set. Ticked unless the cue
   is negative. */
SFA_FUNC(0896E710, move_wait_guard_pick) {
    gaddr fighter = ARG(0);
    int8_t left = (int8_t)(S8(fighter + 0x53) - 1);
    *B(fighter + 0x53) = (uint8_t)left;
    if (left < 0) {
        *B(fighter + F_237) = 0;
        step_on(fighter);
        uint32_t i = by_strength_or_81(c, fighter);
        *B(fighter + F_DASH_573) = 0;
        *B(fighter + 0x53) = (uint8_t)S8(GUARD_PICK_53 + i);
        *B(fighter + 0x52) = S8(fighter + F_STRENGTH) != 0 ? 0 : 2;
        *B(fighter + 0x392) = 0;
        *B(fighter + 74) = 1;
    }
    if (S8(fighter + F_CUE) >= 0) tick(c, fighter);
}

/* (fighter): ticked; without a cue the next step in the air, +237 cleared, +573 by strength and the
   jump's speeds by strength (TICK_JUMPS: x and its slowing toward the facing, y and the fall). */
SFA_FUNC(089A4858, move_tick_jump_573_b) {
    gaddr fighter = ARG(0);
    tick(c, fighter);
    if (S8(fighter + F_CUE) != 0) return;
    step_on(fighter);
    *B(fighter + F_AIRBORNE) = 1; *B(fighter + F_237) = 0;
    uint32_t i = by_strength_or_81(c, fighter);
    gaddr jump = TICK_JUMPS + ((uint32_t)S8(fighter + F_STRENGTH) << 4);
    *B(fighter + F_DASH_573) = (uint8_t)S8(TICK_JUMPS_573 + i);
    int facing = *B(fighter + F_FACING) != 0;
    *W(fighter + F_SPEED_X) = facing ? *W(jump) : 0u - *W(jump);
    *W(fighter + F_BRAKE_X) = facing ? *W(jump + 4) : 0u - *W(jump + 4);
    *W(fighter + F_SPEED_Y) = *W(jump + 8); *W(fighter + F_BRAKE_Y) = *W(jump + 12);
}

/* (part character): ticked; cue 1 (cleared) runs 0x088D31AC; cue 2 (cleared) the next step in the air,
   no x speed and a jump by strength (y 4.0 / 6.0 / 8.0, falling -0.375). */
SFA_FUNC(089BBB5C, part_flag_jump) {
    gaddr part = ARG(0);
    CALL1(f_088D3EC0, part);
    if (S8(part + F_CUE) == 1) { *B(part + F_CUE) = 0; CALL1(f_088D31AC, part); }
    if (S8(part + F_CUE) != 2) return;
    *B(part + F_CUE) = 0;
    step_on(part);
    *W(part + F_SPEED_X) = 0; *W(part + F_BRAKE_X) = 0;
    int32_t strength = S8(part + F_STRENGTH);
    if (strength >= 0 && strength <= 2) {
        *W(part + F_SPEED_Y) = 0x40000u + 0x20000u * (uint32_t)strength;
        *W(part + F_BRAKE_Y) = 0xFFFFA000u;
    }
    *B(part + F_AIRBORNE) = 1;
}

/* Down on the floor with the landing's sound. */
static void landed(Cpu *c, gaddr f) { on_floor(f); CALL1(f_0887C614, f); }

/* (fighter): seven steps of a backward hop and its landing. 0: +262 set, +235 / +696 cleared,
   0x08837098, voice 0x208, a jump back (x -3.0, y 10.0 falling -0.625) and animation 0xB; 1: ticked,
   into the air when the cue clears; 2: ticked, on with a cue, 0x08987440 and down at the floor (step
   3); 3: 0x08987440 and down (step 4); 4: ticked, on cue 2 step 5 with y 5.0; 5: 0x08987440, in the air
   ticked until a cue, down: +262 cleared, step 6, +74 set and ticked; 6: standing once the animation
   ends, else 0x0886DB2C and ticked. */
SFA_FUNC(08988D54, hop_land_special) {
    gaddr fighter = ARG(0);
    switch (*B(fighter + F_STEP)) {
    case 0:
        *B(fighter + F_STEP) = 1; *B(fighter + F_262) = 1; *B(fighter + 235) = 0; *B(fighter + F_DIVE_696) = 0;
        CALL1(f_08837098, fighter);
        CALL3(f_0887C408, fighter, (uint32_t)S8(fighter + F_SIDE), 0x208);
        *W(fighter + F_SPEED_X) = 0xFFFD0000u; *W(fighter + F_SPEED_Y) = 0xA0000;
        *W(fighter + F_BRAKE_X) = 0; *W(fighter + F_BRAKE_Y) = 0xFFFF6000u;
        CALL2(f_088616EC, fighter, 0xB);
        break;
    case 1:
        tick(c, fighter);
        if (S8(fighter + F_CUE) == 0) { *B(fighter + F_AIRBORNE) = 1; step_on(fighter); }
        break;
    case 2:
        tick(c, fighter);
        if (S8(fighter + F_CUE) != 0) step_on(fighter);
        CALL1(f_08987440, fighter);
        if (!above_floor(fighter)) { *B(fighter + F_STEP) = 3; landed(c, fighter); }
        break;
    case 3:
        CALL1(f_08987440, fighter);
        if (!above_floor(fighter)) { step_on(fighter); landed(c, fighter); }
        break;
    case 4:
        tick(c, fighter);
        if (S8(fighter + F_CUE) == 2) { step_on(fighter); *W(fighter + F_SPEED_Y) = 0x50000; *B(fighter + F_CUE) = 0; }
        break;
    case 5:
        CALL1(f_08987440, fighter);
        if (above_floor(fighter)) { if (S8(fighter + F_CUE) == 0) tick(c, fighter); }
        else { *B(fighter + F_262) = 0; step_on(fighter); *B(fighter + 74) = 1; tick(c, fighter); }
        break;
    case 6:
        if (S8(fighter + F_ANIM_ENDED) < 0) CALL1(f_0886469C, fighter);
        else { CALL1(f_0886DB2C, fighter); tick(c, fighter); }
        break;
    }
}

/* (fighter): once the animation ends a copy (list 0x15) takes its picture, facing, place and floor
   (+255 = 3, +347 set, tied to it) and the fighter goes to step 4; animation 0x23 + 2 x strength.
   Else ticked. */
SFA_FUNC(08903FE0, move_end_spawn_copy) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_ANIM_ENDED) >= 0) { tick(c, fighter); return; }
    gaddr copy = make_shot(c, fighter, 0x15);
    if (copy != 0) {
        *B(fighter + F_STEP) = 4;
        *B(copy + 255) = 3; *B(copy + 347) = 1;
        *B(copy + 14) = *B(fighter + 14); *B(copy + F_FACING) = *B(fighter + F_FACING);
        *B(copy + 122) = *B(fighter + 122); *B(copy + 121) = *B(fighter + 121);
        *H(copy + 38) = *H(fighter + 38);
        *B(copy + 12) = *B(fighter + 12); *B(copy + 13) = *B(fighter + 13);
        *W(copy + F_X) = *W(fighter + F_X); *W(copy + F_Y) = *W(fighter + F_Y);
        *W(copy + 88) = fighter; *H(copy + F_FLOOR) = *H(fighter + F_FLOOR);
    }
    CALL2(f_088616EC, fighter, (uint32_t)((S8(fighter + F_STRENGTH) << 1) + 0x23) & 0xFFFF);
}

/* (fighter): +543 = 2, ticked; unless the cue is negative the next step, +237 cleared, +573 by
   strength and a slow hop (x by strength from SLOW_HOP_X slowing -0.125, y 2.0 falling -0.1875). */
SFA_FUNC(0895E774, move_tick_slow_hop) {
    gaddr fighter = ARG(0);
    *B(fighter + F_543) = 2;
    tick(c, fighter);
    if (S8(fighter + F_CUE) < 0) return;
    int by_81 = S8(fighter + 81) != 0;
    step_on(fighter);
    *B(fighter + F_237) = 0;
    uint32_t i = by_81 ? CALL1(f_0886E294, fighter) : (uint32_t)S8(fighter + F_STRENGTH);
    *B(fighter + F_DASH_573) = *B(SLOW_HOP_573 + i);
    *W(fighter + F_SPEED_X) = *W(SLOW_HOP_X + ((uint32_t)S8(fighter + F_STRENGTH) << 2));
    *W(fighter + F_BRAKE_X) = 0xFFFFE000u; *W(fighter + F_SPEED_Y) = 0x20000; *W(fighter + F_BRAKE_Y) = 0xFFFFD000u;
}

/* (fighter): hit-stopped, step 3 and 0x0896F678; else down on the floor (step 4, animation 7 + 2 x
   strength) when asked to turn, with +648 or once the +0x52 wait runs out; otherwise 0x0896F5F8 and
   ticked. */
SFA_FUNC(0896D6F8, move_wait_land_7) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_HIT_STOPPED) != 0) { *B(fighter + F_STEP) = 3; CALL1(f_0896F678, fighter); return; }
    int down = turn_asked(fighter) || S8(fighter + F_STOP_648) != 0;
    if (!down) {
        int8_t left = (int8_t)(S8(fighter + 0x52) - 1);
        *B(fighter + 0x52) = (uint8_t)left;
        down = left == 0;
    }
    if (!down) { CALL1(f_0896F5F8, fighter); tick(c, fighter); return; }
    *B(fighter + F_STEP) = 4;
    on_floor(fighter);
    CALL2(f_088616EC, fighter, (uint32_t)(S8(fighter + F_STRENGTH) * 2 + 7) & 0xFFFF);
}

/* (fighter): a pending hit-stop (cleared) gives voice 0x20D; ticked on a cue; else it flies, and once
   down the next step at the floor (+235 cleared), the landing's sound and move 0x20; else ticked. */
SFA_FUNC(088EE774, move_cue_fly_land_20) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_HIT_STOPPED) != 0) {
        *B(fighter + F_HIT_STOPPED) = 0;
        CALL3(f_0887C408, fighter, (uint32_t)S8(fighter + F_SIDE), 0x20D);
    }
    if (S8(fighter + F_CUE) != 0) { tick(c, fighter); return; }
    *B(fighter + F_AIRBORNE) = 1;
    uint32_t speed = *W(fighter + F_SPEED_Y);
    *W(fighter + F_Y) = *W(fighter + F_Y) + speed;
    *W(fighter + F_X) = *W(fighter + F_X) + *W(fighter + F_SPEED_X);
    *W(fighter + F_SPEED_Y) = speed + *W(fighter + F_BRAKE_Y);
    if (above_floor(fighter)) { tick(c, fighter); return; }
    step_on(fighter);
    *W(fighter + F_Y) = (uint32_t)S16(fighter + F_FLOOR) << 16;
    *B(fighter + 235) = 0; *B(fighter + F_AIRBORNE) = 0;
    CALL1(f_0887C614, fighter);
    CALL2(f_08861674, fighter, 0x20);
}

/* (fighter): a cue sets step 7, 0x08881F94 and voice 0x30; else it slides on, the +82 count is cleared
   and a person's kick (pressed, or 0x08867BF0's answer) steps it on: light at once, middle with +82 =
   2, heavy with +82 = 4. Ticked. */
SFA_FUNC(088FF2E8, move_charge_by_buttons) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_CUE) != 0) {
        *B(fighter + F_STEP) = 7;
        CALL1(f_08881F94, fighter);
        CALL3(f_0887C408, fighter, (uint32_t)S8(fighter + F_SIDE), 0x30);
    } else {
        uint32_t speed = *W(fighter + F_SPEED_X);
        *W(fighter + F_X) = *W(fighter + F_X) + speed;
        *W(fighter + F_SPEED_X) = speed + *W(fighter + F_BRAKE_X);
        *H(fighter + F_TIMER) = 0;
        if (S8(fighter + F_IS_CPU) == 0) {
            uint32_t asked = CALL2(f_08867BF0, fighter, 0x80);
            uint32_t kicks = (*H(fighter + F_PRESSED_760) | (asked & 0xFFFF)) & 0xFFFF;
            int level = kicks & 0x80 ? 0 : kicks & 0x100 ? 1 : kicks & 0x200 ? 2 : -1;
            if (level >= 0) { *H(fighter + F_TIMER) = (uint16_t)(2 * level); step_on(fighter); }
        }
    }
    tick(c, fighter);
}

/* Falling (+20 by +100) toward the floor; within `near` of it the next part and +78 = `k78`. */
static int falls_near_floor(gaddr f, int32_t near, uint8_t k78) {
    *W(f + F_Y) = *W(f + F_Y) + *W(f + F_SPEED_Y);
    if (!((uint16_t)(S16(f + F_Y + 2) - near) < (uint16_t)S16(f + F_FLOOR))) return 0;
    *B(f + F_PART) = (uint8_t)(*B(f + F_PART) + 1);
    *B(f + F_78) = k78;
    return 1;
}

/* (fighter): within 40 of the floor the next part (+78 = 1), and with +430 a spark (0x1E / 2) tied to
   it, 0x08864D40 and animation 0x34; higher up with +430 0x08864D40 and the picture flipped (+10 ^ 1
   added to +13). Ticked otherwise. */
SFA_FUNC(0891F938, move_near_floor_34) {
    gaddr fighter = ARG(0);
    int near = falls_near_floor(fighter, 0x28, 1);
    int knocked = S8(fighter + F_KNOCK_430) != 0;
    if (near && knocked) {
        ARG(0) = 0x1E; ARG(1) = 2; f_08822EAC(c);
        if (c->r[2] != 0) *W(c->r[2] + 88) = fighter;
        CALL1(f_08864D40, fighter);
        CALL2(f_0886163C, fighter, 0x34);
        return;
    }
    if (!near && knocked) {
        CALL1(f_08864D40, fighter);
        *B(fighter + F_PART_FLAG_10) = (uint8_t)(*B(fighter + F_PART_FLAG_10) ^ 1);
        *B(fighter + 13) = (uint8_t)(*B(fighter + 13) + *B(fighter + F_PART_FLAG_10));
    }
    tick(c, fighter);
}

/* (fighter): within 16 of the floor the next part (+78 = 2), the landing's sound and down; with +430
   against an opponent of character 9 part 5 and animation 0x19, else (voice 0x211 with +430) animation
   0x31. Ticked higher up. */
SFA_FUNC(0891FA8C, move_near_floor_31) {
    gaddr fighter = ARG(0);
    if (!falls_near_floor(fighter, 0x10, 2)) { tick(c, fighter); return; }
    CALL1(f_0887C614, fighter);
    on_floor(fighter);
    if (S8(fighter + F_KNOCK_430) != 0) {
        if (S8(*W(fighter + F_OPPONENT) + F_CHARACTER_338) == 9) {
            *B(fighter + F_PART) = 5;
            CALL2(f_088616EC, fighter, 0x19);
            return;
        }
        CALL3(f_0887C408, fighter, (uint32_t)S8(fighter + F_SIDE), 0x211);
    }
    CALL2(f_0886163C, fighter, 0x31);
}

/* (fighter): +100's low half drops by +98; it steps on (+74 set, slowing -0.625) once that is negative,
   with +648, when 0x089B14B0 says so or it is asked to turn; else 0x089B2A18, 0x089B298C and ticked
   while no cue. */
SFA_FUNC(089B1330, move_drift_step) {
    gaddr fighter = ARG(0);
    *H(fighter + F_SPEED_Y) = (uint16_t)(*H(fighter + F_SPEED_Y) - (uint32_t)S16(fighter + 98));
    int go = (int16_t)*H(fighter + F_SPEED_Y) < 0 || S8(fighter + F_STOP_648) != 0
          || CALL1(f_089B14B0, fighter) != 0 || turn_asked(fighter);
    if (go) {
        *B(fighter + 74) = 1;
        step_on(fighter);
        *W(fighter + F_BRAKE_X) = 0xFFFF6000u;
        tick(c, fighter);
        return;
    }
    CALL1(f_089B2A18, fighter);
    CALL1(f_089B298C, fighter);
    if (S8(fighter + F_CUE) == 0) tick(c, fighter);
}

/* (fighter): +543 = 2, ticked; a negative cue starts a hop (step 4, by strength, slowing -0.5, falling
   -0.375); else cue 2 (cleared) pushes it (8.0 slowing -0.5) and it slides toward its facing until it
   stops. */
SFA_FUNC(08965550, move_glide_push) {
    gaddr fighter = ARG(0);
    *B(fighter + F_543) = 2;
    tick(c, fighter);
    int32_t cue = S8(fighter + F_CUE);
    if (cue < 0) {
        *B(fighter + F_STEP) = 4;
        uint32_t i = (uint32_t)S8(fighter + F_STRENGTH) << 2;
        *W(fighter + F_BRAKE_X) = 0xFFFF8000u; *W(fighter + F_BRAKE_Y) = 0xFFFFA000u;
        *W(fighter + F_SPEED_X) = *W(GLIDE_HOP_X + i);
        *W(fighter + F_SPEED_Y) = *W(GLIDE_HOP_Y + i);
        return;
    }
    if (cue == 2) { *B(fighter + F_CUE) = 0; *W(fighter + F_SPEED_X) = 0x80000; *W(fighter + F_BRAKE_X) = 0xFFFF8000u; }
    uint32_t speed = *W(fighter + F_SPEED_X);
    *W(fighter + F_X) = *B(fighter + F_FACING) != 0 ? *W(fighter + F_X) + speed : *W(fighter + F_X) - speed;
    uint32_t next = speed + *W(fighter + F_BRAKE_X);
    *W(fighter + F_SPEED_X) = next;
    if ((int32_t)next < 0) { *W(fighter + F_BRAKE_X) = 0; *W(fighter + F_SPEED_X) = 0; }
}

/* (fighter): once the animation ends, facing the opponent and standing; else ticked, the +76 cue
   nudges it toward its facing (cleared), a negative cue keeps its low bits and clears +262, and a set
   cue moves it on (with 0x08881F94 unless the game's +59 bits 0 - 1); then 0x0886DB2C. */
SFA_FUNC(0897CEA0, move_creep_by_flags) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_ANIM_ENDED) < 0) {
        *B(fighter + F_FACING) = (uint8_t)S8(fighter + F_TOWARDS);
        CALL1(f_0886469C, fighter);
        return;
    }
    tick(c, fighter);
    int32_t nudge = S8(fighter + F_FLAG_76), cue = S8(fighter + F_CUE);
    if (nudge != 0) {
        int32_t x = S16(fighter + F_X + 2);
        *H(fighter + F_X + 2) = (uint16_t)(*B(fighter + F_FACING) != 0 ? x + nudge : x - nudge);
        *B(fighter + F_FLAG_76) = 0;
    }
    if (cue < 0) { cue &= 0x7F; *B(fighter + F_CUE) = (uint8_t)cue; *B(fighter + F_262) = 0; }
    if (cue != 0) {
        *W(fighter + F_X) = *W(fighter + F_X) + *W(fighter + F_SPEED_X);
        if ((S8(GAME_AT + G_FLAGS_59) & 3) == 0) CALL1(f_08881F94, fighter);
    }
    CALL1(f_0886DB2C, fighter);
}

/* (fighter): once 0x08862004 lands it, down on the floor (+235 / +773 cleared) with the landing's
   sound, then a person may go into the guard stance (0x08862484 / 0x088628EC), else step 2 and
   animation 0x11. In the air the +82 wait runs down; at its end the fall stance (1 / 0 / 3 / 1), +773
   counted (+592 cleared) when asked to turn; else ticked. */
SFA_FUNC(0885B3C4, fighter_jump_land) {
    gaddr fighter = ARG(0);
    if (CALL1(f_08862004, fighter) != 0) {
        *B(fighter + F_AIRBORNE) = 0;
        *W(fighter + F_Y) = (uint32_t)S16(fighter + F_FLOOR) << 16;
        *B(fighter + 235) = 0; *B(fighter + 773) = 0;
        CALL1(f_0887C614, fighter);
        if (S8(fighter + F_IS_CPU) == 0 && CALL1(f_08862484, fighter) != 0) { CALL1(f_088628EC, fighter); return; }
        *B(fighter + F_STEP) = 2;
        CALL2(f_0886163C, fighter, 0x11);
        return;
    }
    int16_t left = (int16_t)(S16(fighter + F_TIMER) - 1);
    *H(fighter + F_TIMER) = (uint16_t)left;
    if (left != 0) { tick(c, fighter); return; }
    *B(fighter + 4) = 1; *B(fighter + 5) = 0; *B(fighter + F_PART) = 3; *B(fighter + F_STEP) = 1;
    if (S8(fighter + F_TURN_BITS) != 0) { *B(fighter + 592) = 0; *B(fighter + 773) = (uint8_t)(S8(fighter + 773) + 1); }
}

/* Ticked; on a cue step 2, the +82 wait and a shot of `list` set up by `setup` (+260 = 0xB, +311 = 2,
   +312 = 8); with the meter ready a second, its +280 the meter's level. */
static void cue_shots(Cpu *c, uint16_t wait, uint32_t list, GuestFunc setup) {
    gaddr fighter = ARG(0);
    tick(c, fighter);
    if (S8(fighter + F_CUE) == 0) return;
    *B(fighter + F_STEP) = 2; *H(fighter + F_TIMER) = wait;
    gaddr shot = make_shot(c, fighter, list);
    if (shot == 0) return;
    CALL2(setup, fighter, shot);
    *B(shot + 260) = 0xB; *B(shot + 311) = 2; *B(shot + 312) = 8;
    if (!second_shot_ready(fighter)) return;
    gaddr second = make_shot(c, fighter, list);
    if (second == 0) return;
    CALL2(setup, fighter, second);
    *B(second + 260) = 0xB; *B(second + 280) = (uint8_t)S16(fighter + F_SHOT_LEVEL);
    *B(second + 311) = 2; *B(second + 312) = 8;
}
SFA_FUNC(088F37F8, move_flag_projectiles_1) { cue_shots(c, 3, 1, f_088F38E4); }
SFA_FUNC(088F83D0, move_flag_projectiles_2) { cue_shots(c, 4, 2, f_088F84BC); }

/* (fighter): ticked; on a cue the next step and a copy of it (list 0x26) set up by 0x089A3B6C; with the
   meter ready a second, its +280 the meter's level. */
SFA_FUNC(089A55F4, move_flag_copy_pair) {
    gaddr fighter = ARG(0);
    tick(c, fighter);
    if (S8(fighter + F_CUE) == 0) return;
    step_on(fighter);
    gaddr copy = make_shot(c, fighter, 0x26);
    if (copy == 0) return;
    shot_from_fighter(copy, fighter, 0);
    keep_shot(fighter, copy);
    CALL1(f_089A3B6C, copy);
    if (!second_shot_ready(fighter)) return;
    gaddr second = make_shot(c, fighter, 0x26);
    if (second == 0) return;
    shot_from_fighter(second, fighter, 0);
    keep_shot(fighter, second);
    *B(second + 280) = (uint8_t)S16(fighter + F_SHOT_LEVEL);
    CALL1(f_089A3B6C, second);
}

/* (fighter): a second held shot's release. A person lets go by kick (light 0x089BAA50, middle
   0x089BAAA8, heavy 0x089BAB0C). The computer by its plan's shot and the distance: 0 - 1 the light one
   within 48, 2 the middle within 112, 3 the heavy within 96; 4 - 6 within 64 another move altogether
   (move 10, +78 set, step 0, the plan less 3). Otherwise the wait runs down: at its end the light one,
   for the computer also once it faces the way the opponent does from 128 or further; before that
   0x088D31AC and 0x088D3EC0. */
SFA_FUNC(089BA0F8, held_shot_release_2) {
    gaddr fighter = ARG(0), other = *W(fighter + F_OPPONENT);
    int cpu = S8(fighter + F_IS_CPU) != 0;
    GuestFunc fire = 0;
    if (!cpu) {
        uint32_t kicks = *H(fighter + F_PRESSED_760);
        fire = kicks & 0x80 ? f_089BAA50 : kicks & 0x100 ? f_089BAAA8 : kicks & 0x200 ? f_089BAB0C : 0;
    } else {
        int32_t plan = S16(fighter + F_CPU_PLAN), distance = S16(fighter + F_REACH_508);
        uint32_t shot = (uint32_t)plan & 0xF;
        if (shot <= 1) { if (distance < 48) fire = f_089BAA50; }
        else if (shot == 2) { if (distance < 112) fire = f_089BAAA8; }
        else if (shot == 3) { if (distance < 96) fire = f_089BAB0C; }
        else if (shot < 7 && distance < 64) {
            *B(fighter + F_236) = 0xA; *B(fighter + 235) = 0; *B(fighter + F_78) = 1; *B(fighter + F_STEP) = 0;
            *H(fighter + F_CPU_PLAN) = (uint16_t)(plan - 3);
            return;
        }
    }
    if (fire) { CALL1(fire, fighter); return; }
    int16_t left = (int16_t)(S16(fighter + F_TIMER) - 1);
    *H(fighter + F_TIMER) = (uint16_t)left;
    int now = left == 0
           || (cpu && *B(fighter + F_FACING) == *B(other + F_FACING) && S16(fighter + F_REACH_508) >= 128);
    if (now) { CALL1(f_089BAA50, fighter); return; }
    CALL1(f_088D31AC, fighter);
    CALL1(f_088D3EC0, fighter);
}

/* (fighter): a rolling attack, by its cue. 0: ticked; 2: turned to face the middle from either end of
   the stage (below 513 or from 769) and ticked. Going back, a roll is counted down: at the last the
   next step and animation 0x14, else off again (0x0886B68C 0x4A, 10.0 slowing by 0.875, the match
   slowed 8 frames, voice 0x225, the animation for the rolls left). Going forward: 0x0890CC04; on even
   frames 0x0890D498 while more than strength + 3 rolls are left; every fourth frame a spark at a
   random place (the last roll 0x0887E460, else one time in sixteen 0x0887E4A0, else 0x0887E4E0), each
   with a shake for both fighters by strength; ticked. */
SFA_FUNC(0890DBA4, roll_step) {
    gaddr fighter = ARG(0), other = *W(fighter + F_OPPONENT);
    int32_t cue = S8(fighter + F_CUE);
    if (cue == 2) {
        int32_t x = S16(fighter + F_X + 2);
        if (x < 513) *B(fighter + F_FACING) = 1;
        else if (x >= 769) *B(fighter + F_FACING) = 0;
        tick(c, fighter);
        return;
    }
    if (cue == 0) { tick(c, fighter); return; }
    if ((int32_t)*W(fighter + F_SPEED_X) < 0) {
        int8_t rolls = (int8_t)(S8(fighter + F_ROLLS) - 1);
        *B(fighter + F_ROLLS) = (uint8_t)rolls;
        if (rolls == 0) { step_on(fighter); CALL2(f_088616EC, fighter, 0x14); return; }
        CALL2(f_0886B68C, fighter, 0x4A);
        *W(fighter + F_SPEED_X) = 0xA0000; *W(fighter + F_BRAKE_X) = 0xFFFF2000u;
        *B(BATTLE_SLOWED) = 8;
        CALL3(f_0887C408, fighter, (uint32_t)S8(fighter + F_SIDE), 0x225);
        CALL2(f_088616EC, fighter, *H(ROLL_ANIMS + (uint32_t)(S8(fighter + F_ROLLS) * 2)));
        return;
    }
    ARG(0) = fighter; f_0890CC04(c);
    if (!(*B(GAME_AT + G_FRAME) & 1) && S8(fighter + F_STRENGTH) + 3 < S8(fighter + F_ROLLS)) { ARG(0) = fighter; f_0890D498(c); }
    if ((*B(GAME_AT + G_FRAME) & 3) == 0) {
        int32_t x = (int32_t)(random_number_here(c) & 0xF) + 0x68;
        int32_t y = (int32_t)(random_number_here(c) & 0xF);
        GuestFunc spark = f_0887E460;
        if (S8(fighter + F_ROLLS) != 1) spark = (random_number_here(c) & 0xF) == 0 ? f_0887E4A0 : f_0887E4E0;
        CALL3(spark, fighter, (uint32_t)x, (uint32_t)y);
        gaddr shakes = ROLL_SHAKES + (uint32_t)S8(fighter + F_STRENGTH);
        CALL3(f_0886E3CC, fighter, *B(shakes), 4);
        CALL3(f_0886E3CC, other, *B(shakes + 1), 4);
    }
    tick(c, fighter);
}

/* (fighter): a reaching grab. Ticked while the cue is 0x80; else the reach grows by the speed
   (0x08937790). The miss (0x089371B8) once the animation ends or the reach is more than 384 past
   0x08821330's object. Else 0x0893B674 (0x3E + strength, the reach's place): 0 goes on (a shake,
   ticked); below 0 cue 0x41 and the miss; above 0 the catch: the next step, +196 .. +199 cleared, +573
   = -1, the opponent's +579 cleared, the reach's boxes and frame by an eighth of the distance less 16
   (44 at most), then 0x0886175C, 0x08937820 and 0x0886E17C. */
SFA_FUNC(08936FE8, reach_grab_step) {
    gaddr fighter = ARG(0);
    if (*B(fighter + F_CUE) == 0x80) { tick(c, fighter); return; }
    uint32_t speed = *W(fighter + F_SPEED_X);
    uint32_t reach = *W(fighter + F_REACH) + speed;
    *W(fighter + F_REACH) = reach;
    ARG(0) = fighter; ARG(1) = reach; ARG(2) = speed; f_08937790(c);
    if (S8(fighter + F_ANIM_ENDED) >= 0) {
        gaddr screen = CALL1(f_08821330, fighter);
        uint32_t at = *W(fighter + F_REACH) + *W(fighter + F_X);
        if (at - *W(screen + 16) <= 0x1800000u) {
            int32_t got = (int32_t)CALL3(f_0893B674, fighter, (uint32_t)(S8(fighter + F_STRENGTH) + 0x3E), at);
            if (got == 0) { CALL3(f_0886E3CC, fighter, 7, 4); tick(c, fighter); return; }
            if (got > 0) {
                gaddr other = *W(fighter + F_OPPONENT);
                *B(fighter + 196) = 0; step_on(fighter);
                *B(fighter + 197) = 0; *B(fighter + 198) = 0; *B(fighter + 199) = 0;
                *B(fighter + F_DASH_573) = 0xFF;
                *B(other + 579) = 0;
                int16_t d = (int16_t)(S16(other + F_X + 2) - S16(fighter + F_X + 2));
                if (d < 0) d = (int16_t)-d;
                d = (int16_t)((int16_t)(d - 16) >> 3);
                if ((uint16_t)d >= 45) d = 0x2C;
                *W(*W(fighter + 416) + 16) = REACH_BOXES;
                *W(fighter + 28) = REACH_FRAMES + (uint32_t)d * 10;
                CALL1(f_0886175C, fighter);
                CALL1(f_08937820, fighter);
                CALL1(f_0886E17C, fighter);
                return;
            }
            CALL2(f_0887DD30, fighter, 0x41);
        }
    }
    CALL1(f_089371B8, fighter);
}

/* ---- puppets of a held opponent, dashes, turns, a throw's slide, a jump by strength ---------------- */

void f_089426E4(Cpu *c);   /* (puppet, fighter): set up */
void f_08930930(Cpu *c);   /* (fighter, puppet): set up */
void f_0887CE20(Cpu *c); void f_08964F18(Cpu *c); void f_08999408(Cpu *c); void f_08903620(Cpu *c);
void f_0892F82C(Cpu *c);

#define F_GUARD_78     78
#define F_GUARD_497    497
#define F_549          549
#define PUPPET_HITS    0x08A6DB84u   /* s16 by strength: the puppet's +260 */
#define JUMP_573_66BC  0x08A966BCu   /* u8 by strength (or 0x0886E294's answer with +81) */
#define JUMP_SPEEDS_66C0 0x08A966C0u /* x, x slowing, y, fall by strength */

/* (fighter): ticked; on a cue the next step and the held opponent's puppet (list 0x19, kind 1, set up
   by 0x089426E4): its strength 3 up, +255 = 5, +347 / +112 cleared; +551 set, kept as the fighter's
   shot and counted, +0x53 = 3. */
SFA_FUNC(0893E5D8, move_flag_puppet_b) {
    gaddr fighter = ARG(0);
    tick(c, fighter);
    if (S8(fighter + F_CUE) == 0) return;
    step_on(fighter);
    ARG(0) = fighter; ARG(1) = 0x19; ARG(2) = 1; f_08822D2C(c);
    gaddr puppet = c->r[2];
    if (puppet == 0) return;
    ARG(0) = puppet; ARG(1) = fighter; f_089426E4(c);
    *B(puppet + 346) = (uint8_t)(S8(puppet + 346) + 3);
    *B(puppet + 255) = 5; *B(puppet + 347) = 0; *H(puppet + 112) = 0;
    *B(fighter + F_551) = 1;
    keep_shot(fighter, puppet);
    *B(fighter + 0x53) = 3;
}

/* (fighter): ticked; on a cue the next step and the held opponent's puppet (list 0xD, kind 1, set up by
   0x08930930) with its hit: strength 3 up, +255 = 3, +347 set, +112 = strength + 2, +260 by strength,
   +311 = 2, +312 = 8. */
SFA_FUNC(089313AC, move_flag_puppet_hit) {
    gaddr fighter = ARG(0);
    tick(c, fighter);
    if (S8(fighter + F_CUE) == 0) return;
    step_on(fighter);
    ARG(0) = fighter; ARG(1) = 0xD; ARG(2) = 1; f_08822D2C(c);
    gaddr puppet = c->r[2];
    if (puppet == 0) return;
    ARG(0) = fighter; ARG(1) = puppet; f_08930930(c);
    *B(puppet + 346) = (uint8_t)(S8(puppet + 346) + 3);
    *B(puppet + 255) = 3; *B(puppet + 347) = 1;
    int32_t strength = S8(fighter + F_STRENGTH);
    *H(puppet + 112) = (uint16_t)(strength + 2);
    *B(puppet + 260) = (uint8_t)S16(PUPPET_HITS + (uint32_t)(strength * 2));
    *B(puppet + 311) = 2; *B(puppet + 312) = 8;
}

/* A dash: +262 set, step 1; the computer guards (+235 cleared, +78 its facing against +497), a
   person +644 = 2; 0x08837098, 8.0 (11.5 without +193) slowing 0.1875, +549 = -1 (0 with +80),
   animation `move`, 0x0887CE20 and `then`. */
static void dash_start(Cpu *c, uint32_t move, GuestFunc then) {
    gaddr fighter = ARG(0);
    *B(fighter + F_262) = 1;
    *B(fighter + F_STEP) = 1;
    if (S8(fighter + F_IS_CPU) != 0) {
        *B(fighter + 235) = 0;
        *B(fighter + F_GUARD_78) = (uint8_t)(*B(fighter + F_FACING) ^ (uint32_t)S8(fighter + F_GUARD_497));
    } else *B(fighter + 644) = 2;
    ARG(0) = fighter; f_08837098(c);
    *W(fighter + F_BRAKE_X) = 0xFFFFD000u;
    *W(fighter + F_SPEED_X) = S8(fighter + 193) != 0 ? 0x80000u : 0xB8000u;
    *B(fighter + F_549) = S8(fighter + 80) != 0 ? 0 : 0xFF;
    ARG(0) = fighter; ARG(1) = move; f_088616EC(c);
    ARG(0) = fighter; f_0887CE20(c);
    ARG(0) = fighter; then(c);
}
SFA_FUNC(08964D08, move_dash_start_31) { dash_start(c, 0x31, f_08964F18); }

/* (fighter): 0x08999408 while no cue; once it faces the way +238 asks (less 1) or the wait runs out,
   the next step at 3.0 speeding by 0.1875 toward its facing into animation 0x59; else ticked. */
SFA_FUNC(08996848, move_turn_or_timer_59) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_CUE) == 0) { ARG(0) = fighter; f_08999408(c); }
    uint32_t facing = *B(fighter + F_FACING);
    int go = (uint32_t)(S8(fighter + F_238) - 1) == facing;
    if (!go) {
        int16_t left = (int16_t)(S16(fighter + F_TIMER) - 1);
        *H(fighter + F_TIMER) = (uint16_t)left;
        go = left < 0;
    }
    if (!go) { tick(c, fighter); return; }
    step_on(fighter);
    if (facing == 0) { *W(fighter + F_SPEED_X) = 0xFFFD0000u; *W(fighter + F_BRAKE_X) = 0xFFFFD000u; }
    else { *W(fighter + F_SPEED_X) = 0x30000; *W(fighter + F_BRAKE_X) = 0x3000; }
    ARG(0) = fighter; ARG(1) = 0x59; f_088616EC(c);
}

/* (fighter): ticked; on a cue step 2, a wait of 5 and a shot of list 4 set up by 0x08903620; with the
   meter ready a second, its +280 the meter's level. */
SFA_FUNC(08903570, move_flag_projectile_pair) {
    gaddr fighter = ARG(0);
    tick(c, fighter);
    if (S8(fighter + F_CUE) == 0) return;
    *B(fighter + F_STEP) = 2; *H(fighter + F_TIMER) = 5;
    gaddr shot = make_shot(c, fighter, 4);
    if (shot == 0) return;
    ARG(0) = fighter; ARG(1) = shot; f_08903620(c);
    if (!second_shot_ready(fighter)) return;
    gaddr second = make_shot(c, fighter, 4);
    if (second == 0) return;
    ARG(0) = fighter; ARG(1) = second; f_08903620(c);
    *B(second + 280) = (uint8_t)S16(fighter + F_SHOT_LEVEL);
}

/* (fighter): slides back from its facing as it slows; once stopped step 3, set at 0x2E0 or 0x220 by
   its side and animation 0x31; else ticked, 0x0892F82C and a shake (7, 4). */
SFA_FUNC(0892F6A8, move_throw_slide_place) {
    gaddr fighter = ARG(0);
    uint32_t speed = *W(fighter + F_SPEED_X);
    *W(fighter + F_X) = *B(fighter + F_FACING) == 0 ? *W(fighter + F_X) + speed : *W(fighter + F_X) - speed;
    uint32_t next = speed + *W(fighter + F_BRAKE_X);
    *W(fighter + F_SPEED_X) = next;
    if ((int32_t)next < 0) {
        *B(fighter + F_STEP) = 3; *W(fighter + F_BRAKE_X) = 0; *W(fighter + F_SPEED_X) = 0;
        *H(fighter + F_X) = 0;
        *H(fighter + F_X + 2) = (S8(fighter + F_SIDE) & 1) ? 0x2E0 : 0x220;
        ARG(0) = fighter; ARG(1) = 0x31; f_0886163C(c);
        return;
    }
    tick(c, fighter);
    ARG(0) = fighter; f_0892F82C(c);
    ARG(0) = fighter; ARG(1) = 7; ARG(2) = 4; f_0886E3CC(c);
}

/* (fighter): +543 = 2, ticked; unless the cue is negative the next step in the air, +237 cleared, +573
   by strength and the jump's speeds by strength. */
SFA_FUNC(0898FD5C, move_tick_jump_573) {
    gaddr fighter = ARG(0);
    *B(fighter + F_543) = 2;
    tick(c, fighter);
    if (S8(fighter + F_CUE) & 0x80) return;
    *B(fighter + F_237) = 0;
    step_on(fighter);
    uint32_t i = by_strength_or_81(c, fighter);
    *B(fighter + F_DASH_573) = *B(JUMP_573_66BC + i);
    *B(fighter + F_AIRBORNE) = 1;
    gaddr jump = JUMP_SPEEDS_66C0 + ((uint32_t)S8(fighter + F_STRENGTH) << 4);
    *W(fighter + F_SPEED_X) = *W(jump); *W(fighter + F_BRAKE_X) = *W(jump + 4);
    *W(fighter + F_SPEED_Y) = *W(jump + 8); *W(fighter + F_BRAKE_Y) = *W(jump + 12);
}

/* ---- moving by speeds, a nudge by the held direction, a shot's hit, a kick held -------------------- */

/* (object): x along its facing, stopped once the speed would turn round, then y; gives the new y
   speed. */
SFA_FUNC(08904A20, move_x_stop_then_y) {
    gaddr object = ARG(0);
    uint32_t speed = *W(object + F_SPEED_X);
    *W(object + F_X) += *B(object + F_FACING) == 0 ? 0u - speed : speed;
    uint32_t next = speed + *W(object + F_BRAKE_X);
    *W(object + F_SPEED_X) = next;
    if ((int32_t)next < 0) { *W(object + F_BRAKE_X) = 0; *W(object + F_SPEED_X) = 0; }
    uint32_t fall = *W(object + F_SPEED_Y);
    *W(object + F_Y) += fall;
    uint32_t next_fall = fall + *W(object + F_BRAKE_Y);
    *W(object + F_SPEED_Y) = next_fall;
    RETURN(next_fall);
}

/* (object): moved on both axes by their speeds and slowings; 1 once it is at or below the floor. */
SFA_FUNC(0890DA50, move_xy_not_below_132) {
    gaddr object = ARG(0);
    uint32_t vx = *W(object + F_SPEED_X), vy = *W(object + F_SPEED_Y);
    *W(object + F_X) += vx;
    *W(object + F_Y) += vy;
    *W(object + F_SPEED_X) = vx + *W(object + F_BRAKE_X);
    *W(object + F_SPEED_Y) = vy + *W(object + F_BRAKE_Y);
    RETURN(!above_floor(object));
}

/* (fighter): a person holding forward or back is nudged 3 that way. */
SFA_FUNC(08921988, nudge_3_by_held) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_IS_CPU) != 0) return;
    uint32_t held = *H(fighter + F_STICK_290);
    if ((held & 3) == 0) return;
    int32_t by = (held & 2) ? -3 : 3;
    if (*B(fighter + F_FACING) != 0) by = (int16_t)-by;
    *H(fighter + F_X + 2) = (uint16_t)(S16(fighter + F_X + 2) + by);
}

#define SHOT_HITS_A63C 0x08A6A63Cu   /* s16 by strength */
#define SHOT_HITS_A642 0x08A6A642u   /* the same for the second kind */

/* (fighter, shot, second): the shot's hit: +311 = 2, +312 = 8, +260 by the fighter's strength from
   the first or second table. */
SFA_FUNC(089291EC, set_260_by_194_which) {
    gaddr fighter = ARG(0), shot = ARG(1);
    *B(shot + 311) = 2; *B(shot + 312) = 8;
    uint32_t i = (uint32_t)(int32_t)S8(fighter + F_STRENGTH) * 2;
    *B(shot + 260) = (uint8_t)S16(((int8_t)ARG(2) != 0 ? SHOT_HITS_A642 : SHOT_HITS_A63C) + i);
}

/* (fighter): the computer clears its y speed's low byte and gives 1 while its opponent is in the air; a
   person gives 1 holding a kick and no punch. */
SFA_FUNC(089B2188, kick_held_or_partner_73) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_IS_CPU) != 0) {
        *W(fighter + F_SPEED_Y) &= 0xFFFFFF00u;
        RETURN(S8(*W(fighter + F_OPPONENT) + F_AIRBORNE) != 0);
        return;
    }
    uint32_t held = *H(fighter + F_HELD_752);
    RETURN(!(held & 0x70) && (held & 0x380));
}

/* ---- a fighter's list-9 helpers ------------------------------------------------------------------ */

void f_0891CDCC(Cpu *c);   /* (fighter, helper): set up */

/* A list-9 helper set up from its fighter (its looks, strength, facing, +336 .. +339 = 1 / 0 / 7 / 0,
   +126 = `second`, and for the second one +280 the meter's level), kept as the fighter's shot and
   counted, 0x0891CDCC, then its colour and +164 from the fighter. */
static void helper_9(Cpu *c, gaddr fighter, gaddr helper, uint8_t second) {
    *B(helper + 122) = (uint8_t)S8(fighter + 122); *B(helper + 121) = (uint8_t)S8(fighter + 121);
    *B(helper + 80) = (uint8_t)S8(fighter + 80);
    *B(helper + 346) = (uint8_t)S8(fighter + F_STRENGTH);
    *B(helper + 255) = 0; *B(helper + 348) = *B(fighter + 0x338); *B(helper + 347) = 0;
    *B(helper + 14) = *B(fighter + 14); *B(helper + F_FACING) = *B(fighter + F_FACING);
    *B(helper + 12) = (uint8_t)S8(fighter + 12); *B(helper + 13) = *B(fighter + 13);
    *H(helper + 112) = 0; *H(helper + 38) = (uint16_t)S16(fighter + 38);
    *B(helper + 336) = 1; *B(helper + 337) = 0; *B(helper + 338) = 7; *B(helper + 339) = 0;
    *W(helper + 88) = fighter;
    *B(helper + 126) = second;
    if (second) *B(helper + 280) = (uint8_t)S16(fighter + F_SHOT_LEVEL);
    keep_shot(fighter, helper);
    ARG(0) = fighter; ARG(1) = helper; f_0891CDCC(c);
    *H(helper + 86) = *H(fighter + 86);
    *W(helper + 164) = *W(fighter + 164);
}

/* (fighter): a list-9 helper; with the meter ready a second one. */
SFA_FUNC(0891F0C4, fighter_helpers_9) {
    gaddr fighter = ARG(0);
    ARG(1) = 9; ARG(2) = 0; f_08822D2C(c);
    gaddr helper = c->r[2];
    if (helper == 0) return;
    helper_9(c, fighter, helper, 0);
    if (!second_shot_ready(fighter)) return;
    gaddr second = make_shot(c, fighter, 9);
    if (second != 0) helper_9(c, fighter, second, 1);
}

/* ---- sparks on a cue, rises, slides and dashes by strength, small turns ---------------------------- */

void f_08880034(Cpu *c);   /* (fighter, x, y): hit sparks at an offset */
void f_088D4094(Cpu *c); void f_08861DE4(Cpu *c); void f_08861D78(Cpu *c);

#define RISE_5BD8      0x08A85BD8u   /* by strength */
#define RISE_67FC      0x08A967FCu
#define DASH_66F0      0x08A966F0u   /* by strength */
#define TICK_573_3B30  0x08A43B30u   /* s8 by strength; +3 with +81 */
#define TICK_573_3A5C  0x08A53A5Cu   /* s8 by strength (or 0x0886E294's answer with +81) */
#define DASH_5A14      0x08A85A14u   /* by strength */
#define AFTER_PAUSE    0x08A85ED0u   /* u16 by +692 */
#define CROUCH_MASKS   0x08A1959Cu   /* u16 by the guard's bit 0 */

/* (fighter): on the +76 cue the next step, +237 toward +81 and sparks 25 ahead and 62 up; ticked. */
static void cue_sparks(Cpu *c) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_FLAG_76) != 0) {
        step_on(fighter);
        *B(fighter + F_237) = toward_81(fighter, 1);
        ARG(0) = fighter; ARG(1) = 0x19; ARG(2) = 0x3E; f_08880034(c);
    }
    tick(c, fighter);
}
SFA_FUNC(088F0010, move_flag_sparks) { cue_sparks(c); }
SFA_FUNC(08964384, move_flag_sparks_b) { cue_sparks(c); }

/* (fighter): ticked; on a cue the next step into the air rising by strength (falling -0.34). */
static void cue_rise(Cpu *c, gaddr rises) {
    gaddr fighter = ARG(0);
    tick(c, fighter);
    if (S8(fighter + F_CUE) == 0) return;
    step_on(fighter);
    *B(fighter + F_AIRBORNE) = 1;
    *W(fighter + F_SPEED_Y) = *W(rises + ((uint32_t)S8(fighter + F_STRENGTH) << 2));
    *W(fighter + F_BRAKE_Y) = 0xFFFFA800u;
}
SFA_FUNC(0895EDEC, move_tick_flag_rise) { cue_rise(c, RISE_5BD8); }
SFA_FUNC(089914DC, move_tick_flag_rise_b) { cue_rise(c, RISE_67FC); }

/* (fighter): once the animation ends +820 counts down, and when its bit 7 turns on the next step and
   animation 8; otherwise it moves on and ticks. */
SFA_FUNC(08963DF8, move_slide_count_8_b) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_ANIM_ENDED) < 0) {
        uint32_t left = *W(fighter + 820) - 1;
        *W(fighter + 820) = left;
        if (left & 0x80) { step_on(fighter); CALL2(f_088616EC, fighter, 8); return; }
    }
    *W(fighter + F_X) += *W(fighter + F_SPEED_X);
    tick(c, fighter);
}

/* (fighter): without a cue the next step in the air, a wait of 5, +123 cleared and a dash by strength;
   ticked. */
SFA_FUNC(0898FF14, move_tick_77_dash) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_CUE) == 0) {
        step_on(fighter);
        *B(fighter + F_AIRBORNE) = 1; *H(fighter + F_TIMER) = 5; *B(fighter + F_HIT_STOPPED) = 0;
        *W(fighter + F_BRAKE_X) = 0;
        *W(fighter + F_SPEED_X) = *W(DASH_66F0 + ((uint32_t)S8(fighter + F_STRENGTH) << 2));
    }
    tick(c, fighter);
}

/* (part character): ticked; without a cue +237 cleared, the next step, a dash of 16.0 toward its
   facing and 0x088D4094. */
SFA_FUNC(089BBAF4, part_tick_dash) {
    gaddr part = ARG(0);
    CALL1(f_088D3EC0, part);
    if (S8(part + F_CUE) != 0) return;
    *B(part + F_237) = 0; step_on(part);
    *W(part + F_BRAKE_X) = 0;
    *W(part + F_SPEED_X) = *B(part + F_FACING) != 0 ? 0x100000u : 0u - 0x100000u;
    CALL1(f_088D4094, part);
}

/* (fighter): standing begins: the next step, +372 cleared, animation 0 (0x30 for character 10; the
   computer crouching steps on again into animation 1). */
SFA_FUNC(08859E14, move_stand_start) {
    gaddr fighter = ARG(0);
    step_on(fighter);
    *B(fighter + 372) = 0;
    uint32_t n = 0;
    if (S8(fighter + F_IS_CPU) != 0) { if (S8(fighter + F_DIVE_696) != 0) { step_on(fighter); n = 1; } }
    else if (S8(fighter + F_CHARACTER_338) == 0xA) n = 0x30;
    CALL2(f_0886163C, fighter, n);
}

/* (fighter): for characters 6 and 0x14 a cue (cleared) makes an effect (0x3A / 5) tied to it; ticked. */
SFA_FUNC(0885A1DC, move_flag_effect_3a) {
    gaddr fighter = ARG(0);
    int32_t who = S8(fighter + F_CHARACTER_338);
    if ((who == 6 || who == 0x14) && S8(fighter + F_CUE) != 0) {
        *B(fighter + F_CUE) = 0;
        ARG(0) = 0x3A; ARG(1) = 5; f_08822EAC(c);
        if (c->r[2] != 0) *W(c->r[2] + 88) = fighter;
    }
    tick(c, fighter);
}

/* (fighter): crouching begins: state 1 / 0 / 2 / 1, 0x08861DE4, animation 2 holding forward, else 3. */
SFA_FUNC(08861D78, move_crouch_start) {
    gaddr fighter = ARG(0);
    *B(fighter + 4) = 1; *B(fighter + 5) = 0; *B(fighter + F_PART) = 2; *B(fighter + F_STEP) = 1;
    CALL1(f_08861DE4, fighter);
    CALL2(f_0886163C, fighter, (*H(fighter + F_HELD_752) & 2) ? 2 : 3);
}

/* (fighter): ticked; without the +76 cue the next step, +237 cleared and +573 by strength (+3's entry
   with +81). */
static void tick_573_entry_3(Cpu *c, gaddr table) {
    gaddr fighter = ARG(0);
    tick(c, fighter);
    if (S8(fighter + F_FLAG_76) != 0) return;
    int by_81 = S8(fighter + 81) != 0;
    step_on(fighter);
    *B(fighter + F_237) = 0;
    *B(fighter + F_DASH_573) = (uint8_t)(by_81 ? S8(table + 3) : S8(table + (uint32_t)S8(fighter + F_STRENGTH)));
}
SFA_FUNC(088F0078, move_tick_573_d) { tick_573_entry_3(c, TICK_573_3B30); }
SFA_FUNC(089643EC, move_tick_573_f) { tick_573_entry_3(c, 0x08A8A950u); }

/* (fighter): ticked until a cue; then the next step, the cue taken and 2.125 toward its facing. */
SFA_FUNC(088FE104, move_tick_flag_step) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_CUE) == 0) { tick(c, fighter); return; }
    step_on(fighter);
    *B(fighter + F_CUE) = 0;
    *W(fighter + F_SPEED_X) = *B(fighter + F_FACING) != 0 ? 0x22000u : 0xFFFDE000u;
}

/* (fighter): ticked; without a cue +237 cleared, the next step (or step 3) and +573 by strength from
   `table` (or by 0x0886E294's answer with +81; `byte` takes that answer's low byte, signed). */
static void tick_573_e294(Cpu *c, gaddr table, int step_3, int byte) {
    gaddr fighter = ARG(0);
    tick(c, fighter);
    if (S8(fighter + F_CUE) != 0) return;
    if (step_3) *B(fighter + F_STEP) = 3; else step_on(fighter);
    *B(fighter + F_237) = 0;
    uint32_t answer = CALL1(f_0886E294, fighter);
    if (byte) answer = (uint32_t)(int32_t)(int8_t)answer;
    uint32_t i = S8(fighter + 81) == 0 ? (uint32_t)S8(fighter + F_STRENGTH) : answer;
    *B(fighter + F_DASH_573) = (uint8_t)S8(table + i);
}
SFA_FUNC(0890731C, move_tick_573_e) { tick_573_e294(c, TICK_573_3A5C, 0, 0); }
SFA_FUNC(089A4BAC, move_tick_573_g) { tick_573_e294(c, 0x08A9D738u, 0, 0); }
SFA_FUNC(08907638, move_tick_573_h) { tick_573_e294(c, 0x08A53AD8u, 0, 1); }
SFA_FUNC(089654E0, move_tick_573_i) { *B(ARG(0) + F_543) = 2; tick_573_e294(c, 0x08A8A9F0u, 1, 0); }

/* (fighter): ticked; on a cue a jump: the next step, the cue taken, in the air, x -2.25 slowing 0.02,
   y 6.0 falling -0.1875. */
SFA_FUNC(0893F0B4, move_tick_flag_jump) {
    gaddr fighter = ARG(0);
    tick(c, fighter);
    if (S8(fighter + F_CUE) == 0) return;
    step_on(fighter); *B(fighter + F_CUE) = 0; *B(fighter + F_AIRBORNE) = 1;
    *W(fighter + F_SPEED_X) = 0xFFFDC000u; *W(fighter + F_SPEED_Y) = 0x60000;
    *W(fighter + F_BRAKE_X) = 0x500; *W(fighter + F_BRAKE_Y) = 0xFFFFD000u;
}

/* (fighter): on a cue the next step in the air, +0x53 = 7 and a dash by strength slowing 0.1875;
   ticked. */
SFA_FUNC(0895D110, move_tick_flag_dash) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_CUE) != 0) {
        step_on(fighter); *B(fighter + F_AIRBORNE) = 1; *B(fighter + 0x53) = 7;
        *W(fighter + F_SPEED_X) = *W(DASH_5A14 + ((uint32_t)S8(fighter + F_STRENGTH) << 2));
        *W(fighter + F_BRAKE_X) = 0xFFFFD000u;
    }
    tick(c, fighter);
}

/* (fighter): while the fight halts (BATTLE + 36 / + 28) ticked; else the next step and the animation
   for its +692. */
SFA_FUNC(089611FC, move_after_pause) {
    gaddr fighter = ARG(0);
    if (S8(0x092E1228u + 36) != 0 || S8(0x092E1228u + 28) != 0) { tick(c, fighter); return; }
    step_on(fighter);
    CALL2(f_0886163C, fighter, *H(AFTER_PAUSE + 2 * (uint32_t)S8(fighter + 692)));
}

/* (fighter): walking: holding its guard's crouch buttons it crouches; it moves on. */
SFA_FUNC(08861E30, move_walk) {
    gaddr fighter = ARG(0);
    uint32_t mask = *H(CROUCH_MASKS + 2 * ((uint32_t)S8(fighter + 78) & 1));
    if (*H(fighter + F_HELD_752) & mask) { ARG(0) = fighter; f_08861D78(c); }
    *W(fighter + F_X) += *W(fighter + F_SPEED_X);
}

/* ---- hops, a random voice, jumps and slides by strength, timed recoveries, hits in a row ---------- */

void f_0885D134(Cpu *c); void f_089088E4(Cpu *c); void f_08923864(Cpu *c); void f_0893E0B0(Cpu *c);
void f_08961448(Cpu *c); void f_0896134C(Cpu *c); void f_089A45C8(Cpu *c);

#define JUMP2_X        0x08A49868u   /* by strength */
#define SPEEDS4_1630   0x08A51630u   /* x, x slowing, y, fall by strength */
#define SLIDE_WAITS    0x08A7632Cu   /* u8 by strength */
#define SPEEDS_5AF0    0x08A85AF0u   /* x, y, x slowing, fall by strength */
#define SPEEDS_8838    0x08A98838u
#define NEXT_HIT_WAITS 0x08A9D6B4u   /* s8 by the hit's count (+820) */

/* (fighter): ticked; without a cue the next step 64 higher in the air, rising 8.5 (falling -0.375). */
SFA_FUNC(0896E5D0, move_tick_hop_up) {
    gaddr fighter = ARG(0);
    tick(c, fighter);
    if (S8(fighter + F_CUE) != 0) return;
    step_on(fighter);
    *H(fighter + F_Y + 2) = (uint16_t)(S16(fighter + F_Y + 2) + 0x40);
    *B(fighter + F_AIRBORNE) = 1;
    *W(fighter + F_BRAKE_X) = 0; *W(fighter + F_SPEED_X) = 0;
    *W(fighter + F_SPEED_Y) = 0x88000; *W(fighter + F_BRAKE_Y) = 0xFFFFA000u;
}

/* (fighter): 0x089B2A18, 0x089B298C; going back or on a cue the next step; ticked. */
SFA_FUNC(089B211C, move_back_or_flag_tick) {
    gaddr fighter = ARG(0);
    CALL1(f_089B2A18, fighter);
    CALL1(f_089B298C, fighter);
    if ((int32_t)*W(fighter + F_SPEED_X) < 0 || S8(fighter + F_CUE) != 0) step_on(fighter);
    tick(c, fighter);
}

/* (fighter): with life left one of its two voices at random (0x201 / 0x202 + +414); else 0x0885D134. */
SFA_FUNC(0885D080, fighter_voice_random) {
    gaddr fighter = ARG(0);
    if (S16(fighter + 112) < 0) { CALL1(f_0885D134, fighter); return; }
    f_08821368(c);
    uint32_t voice = (uint32_t)(S8(fighter + 414) + ((c->r[2] & 1) ? 0x202 : 0x201));
    ARG(0) = fighter; ARG(1) = (uint32_t)(int32_t)S8(fighter + F_SIDE); ARG(2) = voice; f_0887C408(c);
}

/* (fighter): ticked; a cue (taken) jumps: step 2 in the air, x by strength, y 7.0 falling -0.34. */
SFA_FUNC(088FA524, move_tick_flag_jump2) {
    gaddr fighter = ARG(0);
    tick(c, fighter);
    if (S8(fighter + F_CUE) == 0) return;
    *B(fighter + F_STEP) = 2; *B(fighter + F_CUE) = 0; *B(fighter + F_AIRBORNE) = 1;
    *W(fighter + F_BRAKE_X) = 0;
    *W(fighter + F_SPEED_X) = *W(JUMP2_X + ((uint32_t)S8(fighter + F_STRENGTH) << 2));
    *W(fighter + F_SPEED_Y) = 0x70000; *W(fighter + F_BRAKE_Y) = 0xFFFFA800u;
}

/* (fighter): without a cue step 4 in the air with the speeds by strength; ticked. */
SFA_FUNC(08903D30, move_tick_77_speeds4) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_CUE) == 0) {
        gaddr speeds = SPEEDS4_1630 + ((uint32_t)S8(fighter + F_STRENGTH) << 4);
        *B(fighter + F_STEP) = 4; *B(fighter + F_AIRBORNE) = 1;
        *W(fighter + F_SPEED_X) = *W(speeds); *W(fighter + F_BRAKE_X) = *W(speeds + 4);
        *W(fighter + F_SPEED_Y) = *W(speeds + 8); *W(fighter + F_BRAKE_Y) = *W(speeds + 12);
    }
    tick(c, fighter);
}

/* (fighter): on the +76 cue the next step and an effect (0x76 / 12) tied to it, shown, with +100 = 7
   and +108 = 0x63; then 0x089088E4. */
SFA_FUNC(08908AD4, move_flag_effect_76) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_FLAG_76) != 0) {
        step_on(fighter);
        ARG(0) = 0x76; ARG(1) = 0xC; f_08822EAC(c);
        gaddr effect = c->r[2];
        if (effect != 0) { *B(effect) = 1; *B(effect + 1) = 0; *W(effect + 88) = fighter; *W(effect + 100) = 7; *W(effect + 108) = 0x63; }
    }
    CALL1(f_089088E4, fighter);
}

/* (fighter): without a cue 0x08923864, and at or below the floor the next step down there (+262
   cleared); ticked. */
SFA_FUNC(089211B4, move_air_land_c) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_CUE) == 0) {
        CALL1(f_08923864, fighter);
        if (!(*H(fighter + F_FLOOR) < *H(fighter + F_Y + 2))) {
            *H(fighter + F_Y + 2) = (uint16_t)S16(fighter + F_FLOOR);
            step_on(fighter);
            *H(fighter + F_Y) = 0; *B(fighter + F_AIRBORNE) = 0; *B(fighter + F_262) = 0;
        }
    }
    tick(c, fighter);
}

/* (fighter): ticked and 0x0893E0B0; once the animation ends the next step with +0x52 = 1, and on the
   ground +0x52 = 6, +262 cleared and standing (animation 0). */
SFA_FUNC(0893DF38, move_tick_end_stand) {
    gaddr fighter = ARG(0);
    tick(c, fighter);
    CALL1(f_0893E0B0, fighter);
    if (S8(fighter + F_ANIM_ENDED) >= 0) return;
    step_on(fighter);
    *B(fighter + 0x52) = 1;
    if (S8(fighter + F_AIRBORNE) != 0) return;
    *B(fighter + 0x52) = 6; *B(fighter + F_262) = 0;
    CALL2(f_0886163C, fighter, 0);
}

/* (fighter): move 2 x strength, or the one after: a person with choice 1 when holding forward, else
   when the distance (+508) is past 16 x strength + 32. */
SFA_FUNC(08942A68, move_pick_by_charge) {
    gaddr fighter = ARG(0);
    int32_t strength = S8(fighter + F_STRENGTH);
    uint32_t n = (uint32_t)(strength * 2);
    if (S8(fighter + F_IS_CPU) == 0 && S8(fighter + F_CHOICE) == 1) { if (*H(fighter + F_STICK_290) & 1) n += 1; }
    else if ((strength << 4) + 0x20 < S16(fighter + F_REACH_508)) n += 1;
    CALL2(f_08861674, fighter, n & 0xFFFF);
}

/* (fighter): ticked; a cue (taken) slides: step 2, 6.0 slowing by strength, a wait by strength. */
SFA_FUNC(08944E38, move_tick_flag_slide) {
    gaddr fighter = ARG(0);
    tick(c, fighter);
    if (S8(fighter + F_CUE) == 0) return;
    int32_t strength = S8(fighter + F_STRENGTH);
    *B(fighter + F_STEP) = 2; *B(fighter + F_CUE) = 0;
    *W(fighter + F_SPEED_X) = 0x60000;
    *W(fighter + F_BRAKE_X) = (uint32_t)(strength << 11) + 0xFFFFC000u;
    *H(fighter + F_TIMER) = *B(SLIDE_WAITS + (uint32_t)strength);
}

/* (fighter): the wait runs down; at its end the next step, +237 cleared, a wait of 6, +832 = 48 and
   4.5 toward its facing; ticked. */
SFA_FUNC(0896506C, move_timer_dash) {
    gaddr fighter = ARG(0);
    int16_t left = (int16_t)(S16(fighter + F_TIMER) - 1);
    *H(fighter + F_TIMER) = (uint16_t)left;
    if (left == 0) {
        step_on(fighter); *B(fighter + F_237) = 0; *H(fighter + F_TIMER) = 6; *W(fighter + 832) = 0x30;
        *W(fighter + F_SPEED_X) = *B(fighter + F_FACING) == 0 ? 0xFFFB8000u : 0x48000u;
    }
    tick(c, fighter);
}

/* (fighter): ticked; without a cue the next step in the air with the speeds by strength (x, y, x
   slowing, fall). */
static void tick_speeds(Cpu *c, gaddr table) {
    gaddr fighter = ARG(0);
    tick(c, fighter);
    if (S8(fighter + F_CUE) != 0) return;
    gaddr speeds = table + ((uint32_t)S8(fighter + F_STRENGTH) << 4);
    step_on(fighter);
    *B(fighter + F_AIRBORNE) = 1;
    *W(fighter + F_SPEED_X) = *W(speeds); *W(fighter + F_SPEED_Y) = *W(speeds + 4);
    *W(fighter + F_BRAKE_X) = *W(speeds + 8); *W(fighter + F_BRAKE_Y) = *W(speeds + 12);
}
SFA_FUNC(0895DB68, move_tick_flag_speeds_a) { tick_speeds(c, SPEEDS_5AF0); }
SFA_FUNC(08995698, move_tick_flag_speeds_b) { tick_speeds(c, SPEEDS_8838); }

/* (fighter): 0x08961448; in the air a cue keeps it there; going back the next step and animation 0x25 +
   strength; else ticked. */
SFA_FUNC(0895E8D0, move_back_25_b) {
    gaddr fighter = ARG(0);
    CALL1(f_08961448, fighter);
    if (S8(fighter + F_AIRBORNE) != 0 && S8(fighter + F_CUE) != 0) *B(fighter + F_AIRBORNE) = 1;
    if ((int32_t)*W(fighter + F_SPEED_X) >= 0) { tick(c, fighter); return; }
    step_on(fighter);
    CALL2(f_088616EC, fighter, (uint32_t)(S8(fighter + F_STRENGTH) + 0x25) & 0xFFFF);
}

/* (fighter): a cue (taken) fires unless 0x0896134C says no: +656 = 0x22 and a shot (0x78 / 1) with
   its colour, +164 and what it follows, tied to it; ticked. */
SFA_FUNC(089612D0, move_flag_projectile) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_CUE) != 0) {
        *B(fighter + F_CUE) = 0;
        if (CALL1(f_0896134C, fighter) == 0) {
            *B(fighter + F_GAUGE_656) = 0x22;
            ARG(0) = 0x78; ARG(1) = 1; f_08822EAC(c);
            gaddr shot = c->r[2];
            if (shot != 0) {
                *H(shot + 86) = *H(fighter + 86); *W(shot + 164) = *W(fighter + 164);
                *W(shot + 88) = fighter; *W(shot + 148) = *W(fighter + 148);
            }
        }
    }
    tick(c, fighter);
}

/* Standing once the animation ends. Else the wait, when set, runs down (+262 cleared as it runs out);
   0x0886DB2C when it is out or was never set; then `ticked`. */
static void timed_recovery(Cpu *c, GuestFunc ticked) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_ANIM_ENDED) < 0) { CALL1(f_0886469C, fighter); return; }
    int32_t left = S16(fighter + F_TIMER);
    if (left == 0) CALL1(f_0886DB2C, fighter);
    else {
        *H(fighter + F_TIMER) = (uint16_t)(left - 1);
        if ((int16_t)(left - 1) == 0) { *B(fighter + F_262) = 0; CALL1(f_0886DB2C, fighter); }
    }
    CALL1(ticked, fighter);
}
SFA_FUNC(08963C28, move_recover_timer_c) { timed_recovery(c, f_08861848); }
SFA_FUNC(089B5D10, part_recover_timer) { timed_recovery(c, f_088D3EC0); }
SFA_FUNC(089B63D0, part_recover_timer_b) { timed_recovery(c, f_088D3EC0); }

/* (fighter): ticked until a cue; each cue (taken) takes one off the +0x52 wait, and when its bit 7
   turns on the next step and animation 0x29. */
SFA_FUNC(089897FC, move_flag_count_29) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_CUE) == 0) { tick(c, fighter); return; }
    *B(fighter + F_CUE) = 0;
    uint32_t left = (uint32_t)*B(fighter + 0x52) - 1;
    *B(fighter + 0x52) = (uint8_t)left;
    if (!(left & 0x80)) { tick(c, fighter); return; }
    step_on(fighter);
    CALL2(f_088616EC, fighter, 0x29);
}

/* (fighter): a cue starts the next hit: step 3 in the air, the cues cleared, a wait by the hit's count,
   0x089A45C8 and the count on; ticked. */
SFA_FUNC(089A46B8, move_flag_next_hit) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_CUE) != 0) {
        *B(fighter + F_STEP) = 3; *B(fighter + F_AIRBORNE) = 1;
        uint32_t hits = *W(fighter + 820);
        *B(fighter + F_FLAG_76) = 0; *B(fighter + F_CUE) = 0;
        *H(fighter + F_TIMER) = (uint16_t)S8(NEXT_HIT_WAITS + hits);
        CALL1(f_089A45C8, fighter);
        *W(fighter + 820) = *W(fighter + 820) + 1;
    }
    tick(c, fighter);
}

/* ---- throws off, jumps back, dashes and leaps, a jump's start by its guard ------------------------ */

void f_088D35C0(Cpu *c); void f_088D2DBC(Cpu *c); void f_08864494(Cpu *c); void f_0886731C(Cpu *c);
void f_0886D29C(Cpu *c); void f_089930D8(Cpu *c); void f_089376A8(Cpu *c); void f_08936DD8(Cpu *c);
void f_088D35D0(Cpu *c); void f_088D36D0(Cpu *c); void f_088D3960(Cpu *c); void f_088D3140(Cpu *c);

#define TICK_573_5BD4  0x08A85BD4u   /* u8 by strength (or 0x0886E294's answer with +81) */
#define DASH_58_WAITS  0x08A98908u   /* s8 by strength */
#define DASH_58_SPEEDS 0x08A9890Cu   /* (speed, slowing) by strength */
#define JUMP_WAITS     0x08A9876Cu   /* s8 by strength */
#define JUMP_SPEEDS    0x08A98770u   /* x, y, x slowing, fall by strength */
#define WAIT_DASH_X    0x08A8B928u   /* (speed, slowing) by strength */
#define WAIT_DASH_CPU  0x08A8B940u   /* u8 by +193 */
#define F_GUARD_653    653

/* (fighter): ticked; unless the cue is negative the next step, +237 cleared and +573 by strength. */
SFA_FUNC(0895ED6C, move_tick_573_r) {
    gaddr fighter = ARG(0);
    tick(c, fighter);
    if (S8(fighter + F_CUE) < 0) return;
    int by_81 = S8(fighter + 81) != 0;
    step_on(fighter);
    *B(fighter + F_237) = 0;
    if (by_81) *B(fighter + F_DASH_573) = *B(CALL1(f_0886E294, fighter) + TICK_573_5BD4);
    else *B(fighter + F_DASH_573) = *B(TICK_573_5BD4 + (uint32_t)S8(fighter + F_STRENGTH));
}

/* (fighter): thrown off: step 12 in the air, 120 out on its side, 168 up, 10.5 along and -10.5 down
   with nothing slowing it, shown, animation 0x40. */
SFA_FUNC(0896B4E8, move_thrown_off) {
    gaddr fighter = ARG(0);
    *B(fighter + F_STEP) = 0xC; *B(fighter + F_AIRBORNE) = 1;
    *H(fighter + F_X + 2) = (uint16_t)(S16(fighter + F_X + 2) + (S8(fighter + F_SIDE) != 0 ? 0x78 : -0x78));
    *H(fighter + F_Y + 2) = (uint16_t)(S16(fighter + F_Y + 2) + 0xA8);
    *W(fighter + F_SPEED_X) = 0xA8000; *W(fighter + F_SPEED_Y) = 0xFFF58000u;
    *W(fighter + F_BRAKE_Y) = 0; *W(fighter + F_BRAKE_X) = 0;
    *B(fighter + 1) = 1;
    CALL2(f_0886163C, fighter, 0x40);
}

/* (fighter): a jump back: the next step at the floor (+262 cleared), facing away from where the
   opponent is not, x -3.0, y 8.0 falling -2.0, in the air, animation 0x18. */
SFA_FUNC(08984DF4, move_jump_back_18) {
    gaddr fighter = ARG(0), other = *W(fighter + F_OPPONENT);
    step_on(fighter);
    *B(fighter + F_262) = 0; *H(fighter + F_Y + 2) = (uint16_t)S16(fighter + F_FLOOR); *H(fighter + F_Y) = 0;
    *B(fighter + F_FACING) = S16(other + F_X + 2) < S16(fighter + F_X + 2) ? 0 : 1;
    *W(fighter + F_SPEED_X) = 0xFFFD0000u; *W(fighter + F_SPEED_Y) = 0x80000;
    *W(fighter + F_BRAKE_X) = 0; *W(fighter + F_BRAKE_Y) = 0xFFFE0000u;
    *B(fighter + F_AIRBORNE) = 1;
    CALL2(f_088616EC, fighter, 0x18);
}

/* (fighter): when 0x089930D8 says so the next step, falling -0.34, animation 0x37 + 2 x strength; else
   the wait's bit 0 flips and it ticks every other frame. */
SFA_FUNC(089915F4, move_check_37) {
    gaddr fighter = ARG(0);
    if (CALL1(f_089930D8, fighter) != 0) {
        int32_t strength = S8(fighter + F_STRENGTH);
        step_on(fighter);
        *W(fighter + F_BRAKE_Y) = 0xFFFFA800u;
        CALL2(f_088616EC, fighter, (uint32_t)((strength << 1) + 0x37) & 0xFFFF);
        return;
    }
    uint32_t flip = (uint32_t)S16(fighter + F_TIMER) ^ 1;
    *H(fighter + F_TIMER) = (uint16_t)flip;
    if ((int16_t)flip != 0) tick(c, fighter);
}

/* (fighter): a wait and a dash by strength along its facing, animation 0x58. */
SFA_FUNC(089967C8, move_dash_58) {
    gaddr fighter = ARG(0);
    int32_t strength = S8(fighter + F_STRENGTH);
    *H(fighter + F_TIMER) = (uint16_t)S8(DASH_58_WAITS + (uint32_t)strength);
    gaddr speeds = DASH_58_SPEEDS + ((uint32_t)strength << 3);
    int facing = *B(fighter + F_FACING) != 0;
    *W(fighter + F_SPEED_X) = facing ? *W(speeds) : 0u - *W(speeds);
    *W(fighter + F_BRAKE_X) = facing ? *W(speeds + 4) : 0u - *W(speeds + 4);
    CALL2(f_088616EC, fighter, 0x58);
}

/* (part character): ticked; standing once the animation ends; else a cue runs 0x088D3140, the first
   time also 0x088D35C0 (its facing), then the next step and a wait of 9. */
SFA_FUNC(089B9EF4, part_flag_step_9) {
    gaddr part = ARG(0);
    CALL1(f_088D3EC0, part);
    if (S8(part + F_ANIM_ENDED) < 0) { CALL1(f_0886469C, part); return; }
    if (S8(part + F_CUE) == 0) return;
    CALL1(f_088D3140, part);
    if (S16(part + F_TIMER) == 0) {
        *H(part + F_TIMER) = 1;
        ARG(0) = part; ARG(1) = *B(part + F_FACING); f_088D35C0(c);
    }
    step_on(part);
    *H(part + F_TIMER) = 9;
}

/* (part character): ticked and 0x08862004; when 0x088D35D0 gives 1 the next step on the ground,
   animation 0xA, 0x088D2DBC, 0x088D36D0, 0x088D3960 (0, 0) and +262 cleared. */
SFA_FUNC(089BB95C, part_air_teleport_c) {
    gaddr part = ARG(0);
    CALL1(f_088D3EC0, part);
    CALL1(f_08862004, part);
    if (CALL1(f_088D35D0, part) != 1) return;
    *B(part + F_AIRBORNE) = 0; step_on(part);
    CALL2(f_088616EC, part, 0xA);
    CALL1(f_088D2DBC, part);
    CALL1(f_088D36D0, part);
    CALL3(f_088D3960, part, 0, 0);
    *B(part + F_262) = 0;
}

/* (fighter): 0x08864494, then crouching (state 1 / 0 / 0 / 2), 0x0886731C, 0x0886D29C, its hit state
   cleared and animation 1. */
SFA_FUNC(08864740, move_round_crouch) {
    gaddr fighter = ARG(0);
    CALL1(f_08864494, fighter);
    *B(fighter + 4) = 1; *B(fighter + 5) = 0; *B(fighter + F_PART) = 0; *B(fighter + F_STEP) = 2;
    *B(fighter + F_DIVE_696) = 1;
    CALL1(f_0886731C, fighter);
    CALL1(f_0886D29C, fighter);
    *B(fighter + 538) = 0; *B(fighter + 125) = 0; *H(fighter + 778) = 0; *B(fighter + 126) = 0; *W(fighter + 244) = 0;
    CALL2(f_0886163C, fighter, 1);
}

/* (fighter): ticked; without a cue the next step in the air with a wait and speeds by strength (the x
   ones along its facing). */
SFA_FUNC(08995264, move_tick_jump_timer) {
    gaddr fighter = ARG(0);
    tick(c, fighter);
    if (S8(fighter + F_CUE) != 0) return;
    step_on(fighter);
    int32_t strength = S8(fighter + F_STRENGTH);
    *B(fighter + F_AIRBORNE) = 1;
    *H(fighter + F_TIMER) = (uint16_t)S8(JUMP_WAITS + (uint32_t)strength);
    gaddr speeds = JUMP_SPEEDS + ((uint32_t)strength << 4);
    int facing = *B(fighter + F_FACING) != 0;
    *W(fighter + F_SPEED_X) = facing ? *W(speeds) : 0u - *W(speeds);
    *W(fighter + F_BRAKE_X) = facing ? *W(speeds + 8) : 0u - *W(speeds + 8);
    *W(fighter + F_SPEED_Y) = *W(speeds + 4); *W(fighter + F_BRAKE_Y) = *W(speeds + 12);
}

/* The guard dash: moves on by its guard (forward or back) as it slows, facing the opponent; once
   +238 has its guard's bit (+653 = -1) or the speed is down to `slowest`, step 3, a wait, +262 cleared
   and animation 0; else ticked. */
static void guard_dash_stop(Cpu *c, int32_t slowest, uint16_t wait) {
    gaddr fighter = ARG(0);
    int32_t guard = S8(fighter + 78);
    uint32_t speed = *W(fighter + F_SPEED_X);
    *W(fighter + F_X) = guard != 0 ? *W(fighter + F_X) + speed : *W(fighter + F_X) - speed;
    *W(fighter + F_SPEED_X) = speed + *W(fighter + F_BRAKE_X);
    *B(fighter + F_FACING) = (uint8_t)S8(fighter + F_TOWARDS);
    int stop = 1;
    if (S8(fighter + F_238) & (1 << (guard & 31))) *B(fighter + F_GUARD_653) = 0xFF;
    else stop = !(slowest < (int32_t)*W(fighter + F_SPEED_X));
    if (!stop) { tick(c, fighter); return; }
    *B(fighter + F_STEP) = 3; *H(fighter + F_TIMER) = wait; *B(fighter + F_262) = 0;
    CALL2(f_0886163C, fighter, 0);
}
/* Stopping at 2.25 (3.0 with +193), a wait of 10. */
SFA_FUNC(088F965C, move_guard_dash_stop_b) { guard_dash_stop(c, S8(ARG(0) + 193) != 0 ? 0x30000 : 0x24000, 0xA); }

/* (fighter): 0x089376A8; on cue 1 (voice 0x207 when +0x52 is 2) the +0x53 count runs down: past 0 the
   next step and animation 0x31; else the cue taken and 0x08936DD8; ticked unless it stepped on. */
SFA_FUNC(08936D18, move_count_flight_31) {
    gaddr fighter = ARG(0);
    CALL1(f_089376A8, fighter);
    if (S8(fighter + F_CUE) == 1) {
        if (S8(fighter + 0x52) == 2)
            CALL3(f_0887C408, fighter, (uint32_t)(int32_t)S8(fighter + F_SIDE), 0x207);
        int8_t left = (int8_t)(S8(fighter + 0x53) - 1);
        *B(fighter + 0x53) = (uint8_t)left;
        if (left < 0) { step_on(fighter); CALL2(f_088616EC, fighter, 0x31); return; }
        *B(fighter + F_CUE) = 0;
        CALL1(f_08936DD8, fighter);
    }
    tick(c, fighter);
}

/* (fighter): a shake (8, 8); a cue makes the next step with +824 .. +832 and the y speeds cleared,
   +0x52 = 4 (the computer's by +193), +0x53 = 2 and a dash by strength; else ticked. */
SFA_FUNC(08968D6C, move_flag_wait_dash) {
    gaddr fighter = ARG(0);
    ARG(1) = 8; ARG(2) = 8; f_0886E3CC(c);
    if (S8(fighter + F_CUE) == 0) { tick(c, fighter); return; }
    *W(fighter + 824) = 0; step_on(fighter);
    *W(fighter + 828) = 0; *W(fighter + 832) = 0; *W(fighter + F_SPEED_Y) = 0; *W(fighter + F_BRAKE_Y) = 0;
    *B(fighter + 0x52) = 4; *B(fighter + 0x53) = 2;
    gaddr dash = WAIT_DASH_X + ((uint32_t)S8(fighter + F_STRENGTH) << 3);
    *W(fighter + F_SPEED_X) = *W(dash); *W(fighter + F_BRAKE_X) = *W(dash + 4);
    if (S8(fighter + F_IS_CPU) != 0) *B(fighter + 0x52) = *B(WAIT_DASH_CPU + (uint32_t)(int32_t)S8(fighter + 193));
}

/* (fighter): a leap at the opponent: the next step, +262 set, 6/256 of the distance each way (y plus
   8.75, falling -0.4375), 19 up, facing it and 57 toward it, animation 0x12. */
SFA_FUNC(08984AB0, move_leap_at_opponent) {
    gaddr fighter = ARG(0), other = *W(fighter + F_OPPONENT);
    step_on(fighter);
    *B(fighter + F_262) = 1;
    int32_t vx = (int32_t)((*W(other + F_X) - *W(fighter + F_X)) * 6u) >> 8;
    *W(fighter + F_SPEED_X) = (uint32_t)vx;
    *W(fighter + F_SPEED_Y) = (uint32_t)((int32_t)((*W(other + F_Y) - *W(fighter + F_Y)) * 6u) >> 8) + 0x8C000u;
    *W(fighter + F_BRAKE_X) = 0; *W(fighter + F_BRAKE_Y) = 0xFFFF9000u;
    *H(fighter + F_Y + 2) = (uint16_t)(S16(fighter + F_Y + 2) + 0x13);
    *B(fighter + F_FACING) = vx >= 0 ? 1 : 0;
    *H(fighter + F_X + 2) = (uint16_t)(S16(fighter + F_X + 2) + (vx >= 0 ? 0x39 : -0x39));
    CALL2(f_088616EC, fighter, 0x12);
}

/* (fighter): once the animation ends the next step, standing up into the air (+543 cleared) and the
   jump by its guard: forward 0x13 (with no choice made 0x46 for character 0xE, 0x4E for 0x19), back
   0x14 (0x47 for character 0xE with no choice made), else 0x12; ticked before. */
SFA_FUNC(0885AA00, fighter_jump_start_pick) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_ANIM_ENDED) >= 0) { tick(c, fighter); return; }
    step_on(fighter);
    *B(fighter + F_DIVE_696) = 0; *B(fighter + F_AIRBORNE) = 1; *B(fighter + F_543) = 0;
    int32_t guard = S8(fighter + 78), who = S8(fighter + F_CHARACTER_338);
    int no_choice = S8(fighter + F_CHOICE) == -1;
    uint32_t n = 0x12;
    if (guard == 1) n = no_choice && who == 0xE ? 0x46 : no_choice && who == 0x19 ? 0x4E : 0x13;
    else if (guard == -1) n = who == 0xE && no_choice ? 0x47 : 0x14;
    CALL2(f_0886163C, fighter, n);
}

/* ---- the win pose, a roll, an air move's way back, effects on a count ---------------------------- */

void f_0886BE50(Cpu *c); void f_0890F03C(Cpu *c); void f_0890F16C(Cpu *c);
void f_08921850(Cpu *c); void f_08922B08(Cpu *c); void f_08922AC0(Cpu *c); void f_089229C0(Cpu *c);
void f_0891EE94(Cpu *c); void f_0890AB14(Cpu *c); void f_089164E8(Cpu *c);

#define WIN_POSES      0x08A439C0u   /* s8, sixteen to pick from */
#define WIN_POSE_ANIMS 0x08A439D0u   /* u16 by pose */
#define F_POSE_692     692           /* s8 */
#define FX_573_0888    0x08A70888u   /* u16 by strength (or 0x0886E294's answer with +81) */
#define FX_573_8378    0x08A58378u   /* u8 by strength, 3 with +81 */
#define FX_573_6DE2    0x08A66DE2u   /* u8 */
#define FX_573_FFE8    0x08A5FFE8u   /* u16 by strength */
#define F_FX_COUNT     (F_MARK + 3)  /* s8: the effect's count */

/* (fighter): the win pose: the next part, a wait of 60, and by its pose (+692): 6 (or 0 with +828) pose
   8, animation 0x26; 1 - 4 and 7 on their own animation; 5, and 0 against a person: against character
   1 facing it 112 or more away in a running timed round with no meter, a walk to it (pose 7, 3.0,
   animation 2); otherwise (and 0 against the computer) a pose at random and its animation. */
SFA_FUNC(088ED874, win_pose_pick) {
    gaddr fighter = ARG(0), other = *W(fighter + F_OPPONENT);
    *B(fighter + F_PART) = (uint8_t)(*B(fighter + F_PART) + 1);
    int32_t pose = S8(fighter + F_POSE_692);
    *H(fighter + F_TIMER) = 0x3C;
    int walk_check;
    if (pose == 5) walk_check = 1;
    else if (pose == 0 || pose == 6) {
        if (*W(fighter + 828) != 0 || pose == 6) { *B(fighter + F_POSE_692) = 8; CALL2(f_0886163C, fighter, 0x26); return; }
        walk_check = S8(other + F_IS_CPU) == 0;
    } else { CALL2(f_0886163C, fighter, *H(WIN_POSE_ANIMS + (uint32_t)(pose * 2))); return; }
    if (walk_check) {
        int32_t x = S16(fighter + F_X + 2), apart = x - S16(other + F_X + 2);
        if (apart < 0) apart = -apart;
        int walk = S8(0x092E1228u + 13) == 0 && S8(other + F_CHARACTER_338) == 1 && S8(0x092E1228u + 5) != 0
                && S16(fighter + 366) == 0 && *B(fighter + F_FACING) != *B(other + F_FACING) && apart + 0x70 >= 225;
        if (walk) {
            *B(fighter + F_POSE_692) = 7;
            *W(fighter + F_SPEED_Y) = 0; *W(fighter + F_BRAKE_X) = 0; *W(fighter + F_BRAKE_Y) = 0;
            if (S16(other + F_X + 2) < x) { *B(fighter + F_FACING) = 0; *W(fighter + F_SPEED_X) = 0xFFFD0000u; }
            else { *B(fighter + F_FACING) = 1; *W(fighter + F_SPEED_X) = 0x30000; }
            CALL2(f_0886163C, fighter, 2);
            return;
        }
    }
    ARG(0) = other; f_08821368(c);
    *B(fighter + F_POSE_692) = *B(WIN_POSES + (c->r[2] & 0xF));
    CALL2(f_0886163C, fighter, *H(WIN_POSE_ANIMS + (uint32_t)(S8(fighter + F_POSE_692) * 2)));
}

/* (fighter): a roll's step: once the animation ends its mark cleared and standing. The computer goes
   by 0x0890F03C. A person on a negative cue rolls back (+567 = -1, step 0, ticked) when 0x0886BE50 says
   so; otherwise the roll's turn (0x0890F16C). */
SFA_FUNC(0890F0C0, roll_step_f0c0) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_ANIM_ENDED) < 0) { *B(fighter + F_MARK) = 0; CALL1(f_0886469C, fighter); return; }
    if (S8(fighter + F_IS_CPU) != 0) { CALL1(f_0890F03C, fighter); return; }
    if (S8(fighter + F_CUE) < 0 && CALL1(f_0886BE50, fighter) != 0) {
        *B(fighter + 567) = 0xFF; *B(fighter + F_STEP) = 0;
        tick(c, fighter);
        return;
    }
    CALL1(f_0890F16C, fighter);
}

/* (fighter): an air move, a person's side (the computer's is 0x089229C0): 0x08922AC0 once 0x08921850
   says so. Near the top of its flight (under 6 a frame up or down) a kick just pressed leaps back
   (0x08922B08 with 0 / 1 / 2 for the light / middle / heavy kick); otherwise ticked. */
SFA_FUNC(089228E0, air_move_player_228e0) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_IS_CPU) != 0) { CALL1(f_089229C0, fighter); return; }
    if (CALL1(f_08921850, fighter) != 0) { CALL1(f_08922AC0, fighter); return; }
    int32_t rising = S16(fighter + F_SPEED_Y + 2);
    if ((int32_t)*W(fighter + F_SPEED_Y) < 0) rising = (int16_t)-rising;
    if ((uint16_t)rising >= 6) { tick(c, fighter); return; }
    uint32_t kicks = *H(fighter + F_PRESSED_760);
    if (kicks & 0x70) { ARG(0) = fighter; ARG(1) = (kicks & 0x10) ? 0 : (kicks & 0x20) ? 1 : 2; f_08922B08(c); }
    else { ARG(0) = fighter; ARG(1) = 2; f_08861848(c); }
}

/* (fighter): ticked; without a cue the next step, no y speed, +237 cleared, +573 by strength, 5.0 back
   from its facing, +0x53 = strength + 1, +0x52 cleared, 0x08936DD8 and animation 0x30; a cue other than
   2 becomes 2, +237 toward +81 and the effect at (-0x25, 0x3A). */
SFA_FUNC(08936C08, fx_or_back_30) {
    gaddr fighter = ARG(0);
    tick(c, fighter);
    int32_t cue = S8(fighter + F_CUE);
    if (cue == 0) {
        *W(fighter + F_BRAKE_Y) = 0; step_on(fighter); *W(fighter + F_SPEED_Y) = 0; *B(fighter + F_237) = 0;
        uint32_t answer = CALL1(f_0886E294, fighter);
        int32_t strength = S8(fighter + F_STRENGTH);
        int32_t i = S8(fighter + 81) != 0 ? (int16_t)answer : strength;
        *B(fighter + F_DASH_573) = (uint8_t)*H(FX_573_0888 + (uint32_t)(i * 2));
        *W(fighter + F_SPEED_X) = *B(fighter + F_FACING) != 0 ? 0xFFFB0000u : 0x50000u;
        *W(fighter + F_BRAKE_X) = 0;
        *B(fighter + 0x53) = (uint8_t)(strength + 1); *B(fighter + 0x52) = 0;
        CALL1(f_08936DD8, fighter);
        CALL2(f_088616EC, fighter, 0x30);
    } else if (cue != 2) {
        *B(fighter + F_CUE) = 2; *B(fighter + F_237) = toward_81(fighter, 1);
        effect_at(c, fighter, -0x25, 0x3A);
    }
}

/* (fighter): ticked; a negative cue: +237 / +573 cleared, the next step, 0x0886E294 (+573 = 14 without
   +81), a thrown object (list 0x16) with its looks and +346 / +347 / +336 = 1, +255 = 4, +338 = 8, tied
   to it, and 0x0891EE94; another cue but 2 becomes 2, +237 toward +81 and the effect at (0, 0x54). */
SFA_FUNC(0891B1E4, fx_or_throw_16) {
    gaddr fighter = ARG(0);
    tick(c, fighter);
    int32_t cue = S8(fighter + F_CUE);
    if (cue < 0) {
        *B(fighter + F_237) = 0; step_on(fighter); *B(fighter + F_DASH_573) = 0;
        CALL1(f_0886E294, fighter);
        if (S8(fighter + 81) == 0) *B(fighter + F_DASH_573) = 0xE;
        gaddr thrown = make_shot(c, fighter, 0x16);
        if (thrown != 0) {
            *B(thrown + 122) = *B(fighter + 122); *B(thrown + 121) = *B(fighter + 121);
            *B(thrown + 346) = 1; *B(thrown + 255) = 4; *B(thrown + 347) = 1;
            *B(thrown + 14) = *B(fighter + 14); *B(thrown + 336) = 1; *H(thrown + 38) = *H(fighter + 38);
            *B(thrown + 337) = 0; *B(thrown + 338) = 8; *B(thrown + 339) = 0;
            *W(thrown + 88) = fighter;
        }
        CALL1(f_0891EE94, fighter);
    } else if (cue != 2) {
        *B(fighter + F_CUE) = 2; *B(fighter + F_237) = toward_81(fighter, 1);
        effect_at(c, fighter, 0, 0x54);
    }
}

/* (fighter): the effect's count: at 0x2F +237 toward +81 and the effect at (-2, 0x5C); it runs down,
   and at its end +237 cleared, 0x0886E294 and +573 by strength (3 with +81). Then once the animation
   ends, at strength 2 the next step and a hop (4.0 along its facing slowing 0.0195, y 11.0 falling
   -0.875, no wait) into animation 0x2C, at other strengths standing; until then a cue (taken) runs
   0x0890AB14, 0x0890CC04 while not going back, and ticked. */
SFA_FUNC(0890A84C, fx_count_hop_2c) {
    gaddr fighter = ARG(0);
    int32_t count = S8(fighter + F_FX_COUNT);
    if (count == 0x2F) {
        *B(fighter + F_237) = toward_81(fighter, 1);
        effect_at(c, fighter, -2, 0x5C);
        count = S8(fighter + F_FX_COUNT);
    }
    if (count != 0) {
        int8_t left = (int8_t)(count - 1);
        *B(fighter + F_FX_COUNT) = (uint8_t)left;
        if (left != 0) return;
        *B(fighter + F_237) = 0;
        CALL1(f_0886E294, fighter);
        *B(fighter + F_DASH_573) = *B(FX_573_8378 + (uint32_t)(S8(fighter + 81) != 0 ? 3 : S8(fighter + F_STRENGTH)));
    }
    if (S8(fighter + F_ANIM_ENDED) < 0) {
        if (S8(fighter + F_STRENGTH) != 2) { CALL1(f_0886469C, fighter); return; }
        step_on(fighter);
        *B(fighter + F_AIRBORNE) = 1;
        *W(fighter + F_SPEED_Y) = 0xB0000; *W(fighter + F_BRAKE_Y) = 0xFFFF2000u;
        int facing = *B(fighter + F_FACING) != 0;
        *W(fighter + F_SPEED_X) = facing ? 0x40000u : 0xFFFC0000u;
        *W(fighter + F_BRAKE_X) = facing ? 0xFFFFFB00u : 0x500u;
        *H(fighter + F_TIMER) = 0;
        CALL2(f_088616EC, fighter, 0x2C);
        return;
    }
    if (S8(fighter + F_CUE) != 0) { *B(fighter + F_CUE) = 0; CALL1(f_0890AB14, fighter); }
    if ((int32_t)*W(fighter + F_SPEED_X) >= 0) CALL1(f_0890CC04, fighter);
    tick(c, fighter);
}

/* (fighter): +656 cleared; cue 2: +237 cleared, 0x0886E294 and +573 by strength (or its answer with
   +81); cue 1 (taken): +237 toward +81 and the effect at (0x2F, 0x41). */
SFA_FUNC(08921FD8, fx_573_2f) {
    gaddr fighter = ARG(0);
    int32_t cue = S8(fighter + F_CUE);
    *B(fighter + F_GAUGE_656) = 0;
    if (cue == 2) {
        *B(fighter + F_237) = 0;
        uint32_t answer = CALL1(f_0886E294, fighter);
        uint32_t i = S8(fighter + 81) != 0 ? answer : (uint32_t)S8(fighter + F_STRENGTH);
        *B(fighter + F_DASH_573) = *B(FX_573_6DE2 + i);
    } else if (cue == 1) {
        *B(fighter + F_237) = toward_81(fighter, 1); *B(fighter + F_CUE) = 0;
        effect_at(c, fighter, 0x2F, 0x41);
    }
}

/* (fighter): the effect's count: not running, a cue starts it at 10 with the next step, else ticked;
   running, at 0x31 the effect at (-0x26, 0x62), and it runs down: at its end +237 cleared, 0x0886E294
   and +573 cleared. */
SFA_FUNC(0890A1D8, fx_count_31) {
    gaddr fighter = ARG(0);
    int32_t count = S8(fighter + F_FX_COUNT);
    if (count == 0) {
        if (S8(fighter + F_CUE) != 0) { step_on(fighter); *B(fighter + F_FX_COUNT) = 0xA; }
        else tick(c, fighter);
        return;
    }
    int32_t left = count - 1;
    if (count == 0x31) { effect_at(c, fighter, -0x26, 0x62); left = S8(fighter + F_FX_COUNT) - 1; }
    *B(fighter + F_FX_COUNT) = (uint8_t)left;
    if ((int8_t)left != 0) return;
    *B(fighter + F_237) = 0;
    CALL1(f_0886E294, fighter);
    *B(fighter + F_DASH_573) = 0;
}

/* (fighter): ticked; a cue (taken) gives +237 toward +81 and the effect at (-0xA, 0x72); once +75 is
   set the next step, +237 cleared, 0x0886E294, +573 by strength (0 with +81), animation 0x40 +
   strength and 0x089164E8. */
SFA_FUNC(08916424, fx_end_40) {
    gaddr fighter = ARG(0);
    tick(c, fighter);
    if (S8(fighter + F_CUE) != 0) {
        *B(fighter + F_CUE) = 0; *B(fighter + F_237) = toward_81(fighter, 1);
        effect_at(c, fighter, -0xA, 0x72);
    }
    if (S8(fighter + F_ANIM_ENDED) == 0) return;
    *B(fighter + F_237) = 0;
    step_on(fighter);
    CALL1(f_0886E294, fighter);
    int32_t strength = S8(fighter + F_STRENGTH);
    *B(fighter + F_DASH_573) = (uint8_t)(S8(fighter + 81) != 0 ? 0 : (int8_t)*H(FX_573_FFE8 + (uint32_t)(strength * 2)));
    ARG(0) = fighter; ARG(1) = (uint32_t)(strength + 0x40) & 0xFFFF; f_088616EC(c);
    CALL1(f_089164E8, fighter);
}

/* ---- a nudge by the computer's direction, a grab's count, the computer's step by direction --------- */

#include "../object/step.h"

#define CPU_BY_DIRECTION 0x08A70A40u   /* a step by the computer's direction (+290, low four bits) */

/* (fighter, by): a person holding a direction (+362) is nudged `by` that way. */
SFA_FUNC(089363D0, nudge_by_held) {
    gaddr fighter = ARG(0);
    int32_t by = (int16_t)ARG(1);
    if (S8(fighter + F_IS_CPU) != 0) return;
    uint32_t held = *H(fighter + F_OWN_BUTTONS_362);
    if ((held & 3) == 0) return;
    int16_t x = S16(fighter + F_X + 2);
    *H(fighter + F_X + 2) = (uint16_t)((held & 2) ? x - by : x + by);
}

/* (fighter): +196 counted, +0x53 = ' ', then cue 0x42 with it. */
SFA_FUNC(08937290, count_196_record_42) {
    gaddr fighter = ARG(0);
    *B(fighter + 196) = (uint8_t)(S8(fighter + 196) + 1);
    *B(fighter + 0x53) = 0x20;
    ARG(2) = fighter + 0x53; ARG(1) = 0x42;
    f_0887DD30(c);
}

/* (fighter): the computer's step by its direction. */
SFA_FUNC(08939BF4, cpu_by_held) {
    gaddr fighter = ARG(0);
    int8_t cpu = S8(fighter + F_IS_CPU);
    ARG(1) = (uint32_t)(int32_t)cpu;
    if (cpu == 0) return;
    run_step(c, *H(fighter + F_STICK_290) & 0xF, CPU_BY_DIRECTION, 5, 0x08939C2Cu);
}

/* ---- a shadow's entry, a chase, counted hits, the shared attack step ----------------------------- */

void f_0893BB94(Cpu *c); void f_0893BC3C(Cpu *c); void f_0898F9DC(Cpu *c); void f_08993064(Cpu *c);
void f_089B7598(Cpu *c); void f_089BE80C(Cpu *c); void f_088F9788(Cpu *c);
void f_0886D678(Cpu *c);   /* (fighter): the attack step most characters share */
void f_089B0554(Cpu *c); void f_08983758(Cpu *c);

#define F_HOLD_592     592           /* s8: the hold it is in */
#define F_LET_GO_270   270

/* (fighter): the shadow made in part 0 (0x0893BB94), later 0x0893BC3C. */
SFA_FUNC(0893BB58, move_shadow_entry) {
    gaddr fighter = ARG(0);
    if (*B(fighter + F_PART) == 0) f_0893BB94(c); else f_0893BC3C(c);
}

/* (fighter): once the animation ends, with the opponent alive and going up, a leap after it (the next
   step, 12.0 slowing 0.75, y 6.0 rising 1/16) into animation 0x32 + strength; else step 11 with a
   wait of 30. Ticked before. */
SFA_FUNC(08968400, move_end_chase_32) {
    gaddr fighter = ARG(0), other = *W(fighter + F_OPPONENT);
    if (S8(fighter + F_ANIM_ENDED) >= 0) { tick(c, fighter); return; }
    if (S16(other + 112) >= 0 && S8(other + F_AIRBORNE) < 0) {
        step_on(fighter);
        *W(fighter + F_SPEED_X) = 0xC0000; *W(fighter + F_BRAKE_X) = 0xFFFF4000u;
        *W(fighter + F_SPEED_Y) = 0x60000; *W(fighter + F_BRAKE_Y) = 0x1000;
        CALL2(f_088616EC, fighter, (uint32_t)(S8(fighter + F_STRENGTH) + 0x32) & 0xFFFF);
    } else { *B(fighter + F_STEP) = 0xB; *B(fighter + 0x52) = 0x1E; }
}

/* (fighter): ticked on a cue; else in the air until 0x08862004 lands it: the next step, the landing's
   sound, a shake (9, 10), down at the floor (+262 cleared) and animation 0x13 + strength. */
SFA_FUNC(08973F34, move_air_land_13) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_CUE) != 0) { tick(c, fighter); return; }
    *B(fighter + F_AIRBORNE) = 1;
    if (CALL1(f_08862004, fighter) == 0) { tick(c, fighter); return; }
    step_on(fighter);
    CALL1(f_0887C614, fighter);
    ARG(0) = fighter; ARG(1) = 9; ARG(2) = 0xA; f_0886E3CC(c);
    on_floor(fighter); *B(fighter + F_262) = 0;
    CALL2(f_088616EC, fighter, (uint32_t)(S8(fighter + F_STRENGTH) + 0x13) & 0xFFFF);
}

/* (fighter): a cue while hit-stopped runs 0x0898F9DC; else +123 cleared, stopped once going back, and
   falling the next step creeping 0.5 into animation 6 + strength; else 0x08993064 and ticked. */
SFA_FUNC(0899002C, move_flag_or_creep_6) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_CUE) != 0 && S8(fighter + F_HIT_STOPPED) != 0) { CALL1(f_0898F9DC, fighter); return; }
    *B(fighter + F_HIT_STOPPED) = 0;
    if ((int32_t)*W(fighter + F_SPEED_X) < 0) { *W(fighter + F_SPEED_X) = 0; *W(fighter + F_BRAKE_X) = 0; }
    if ((int32_t)*W(fighter + F_SPEED_Y) < 0) {
        step_on(fighter);
        *W(fighter + F_SPEED_X) = 0x8000; *W(fighter + F_BRAKE_X) = 0;
        CALL2(f_088616EC, fighter, (uint32_t)(S8(fighter + F_STRENGTH) + 6) & 0xFFFF);
        return;
    }
    CALL1(f_08993064, fighter);
    tick(c, fighter);
}

/* (fighter): step 0 into step 1 and animation 0x30 against character 3 when BATTLE + 61 is set, else
   0x22; later standing once the animation ends, else ticked. */
SFA_FUNC(0899CE64, move_throw_start_check) {
    gaddr fighter = ARG(0);
    if (*B(fighter + F_STEP) == 0) {
        gaddr other = *W(fighter + F_OPPONENT);
        *B(fighter + F_STEP) = 1;
        CALL2(f_0886163C, fighter, S8(other + F_CHARACTER_338) == 3 && S8(0x092E1228u + 61) != 0 ? 0x30 : 0x22);
    } else if (S8(fighter + F_ANIM_ENDED) < 0) {
        *B(fighter + 4) = 1; *B(fighter + F_STEP) = 0; *B(fighter + F_PART) = 0; *B(fighter + 5) = 0;
        CALL2(f_0886163C, fighter, 0);
    } else tick(c, fighter);
}

/* The opponent let go of the hold it is in (unless it holds by +251 with `unless_251`). */
static void hold_let_go(gaddr other, gaddr fighter, int unless_251) {
    if (S8(other + F_HOLD_592) != 0 && !(unless_251 && S8(fighter + 251) != 0)) {
        *B(other + F_LET_GO_270) = 1; *B(other + F_HOLD_592) = 0;
    }
}

/* (part character): the opponent's hold let go, the +76 cue runs 0x088D3140, ticked and 0x089B7598;
   each cue (taken) counts +828 down, and at 0 the next step into animation 3 + strength (+262
   cleared). */
SFA_FUNC(089B5A04, part_count_hits_3) {
    gaddr part = ARG(0);
    hold_let_go(*W(part + F_OPPONENT), part, 1);
    if (S8(part + F_FLAG_76) != 0) CALL1(f_088D3140, part);
    CALL1(f_088D3EC0, part);
    CALL1(f_089B7598, part);
    if (S8(part + F_CUE) == 0) return;
    *B(part + F_CUE) = 0;
    uint32_t left = *W(part + 828) - 1;
    *W(part + 828) = left;
    if (left != 0) return;
    step_on(part);
    CALL2(f_088616EC, part, (uint32_t)(S8(part + F_STRENGTH) + 3));
    *B(part + F_262) = 0;
}

/* (part character): the opponent's hold let go; ticked; each cue (taken) counts the wait down (at 0
   the next step and animation 9), and with +824 = 1 it is cleared and 0x089BE80C (1). */
SFA_FUNC(089BB844, part_count_9) {
    gaddr part = ARG(0);
    hold_let_go(*W(part + F_OPPONENT), part, 0);
    CALL1(f_088D3EC0, part);
    if (S8(part + F_CUE) == 0) return;
    int16_t left = (int16_t)(S16(part + F_TIMER) - 1);
    *B(part + F_CUE) = 0;
    *H(part + F_TIMER) = (uint16_t)left;
    if (left == 0) { step_on(part); CALL2(f_088616EC, part, 9); }
    if (*W(part + 824) == 1) { *W(part + 824) = 0; CALL2(f_089BE80C, part, 1); }
}

SFA_FUNC(088F9568, move_dash_start_14) { dash_start(c, 0x14, f_088F9788); }

/* Characters' attack steps that are the shared one under their own address. */
SFA_FUNC(088EE4F8, attack_step_e4f8) { f_0886D678(c); }
SFA_FUNC(088EE758, attack_step_e758) { f_0886D678(c); }
SFA_FUNC(088EE90C, attack_step_e90c) { f_0886D678(c); }
SFA_FUNC(0890F64C, attack_step_f64c) { f_0886D678(c); }
SFA_FUNC(0890F754, attack_step_f754) { f_0886D678(c); }
SFA_FUNC(0890F8D4, attack_step_f8d4) { f_0886D678(c); }
SFA_FUNC(089147D8, attack_step_47d8) { f_0886D678(c); }
SFA_FUNC(08925954, attack_step_5954) { f_0886D678(c); }
SFA_FUNC(0896709C, attack_step_709c) { f_0886D678(c); }
SFA_FUNC(0897B1A4, attack_step_b1a4) { f_0886D678(c); }
SFA_FUNC(0899E544, attack_step_e544) { f_0886D678(c); }
SFA_FUNC(089A2C7C, attack_step_2c7c) { f_0886D678(c); }
SFA_FUNC(089B88D4, attack_step_88d4) { f_0886D678(c); }

/* (fighter): standing; step 0 is 0x089B0554, later the attack step. */
SFA_FUNC(089B0518, attack_or_0554) {
    gaddr fighter = ARG(0);
    uint32_t step = *B(fighter + F_STEP);
    *B(fighter + F_DIVE_696) = 0;
    if (step == 0) f_089B0554(c); else f_0886D678(c);
}

/* (fighter): step 0 is 0x08983758, step 1 the attack step. */
SFA_FUNC(08983714, attack_or_3758) {
    uint32_t step = *B(ARG(0) + F_STEP);
    if (step == 0) f_08983758(c);
    else if (step == 1) f_0886D678(c);
}

/* (fighter): on the +76 cue's bit 0, 3 along its facing; then the attack step. */
SFA_FUNC(08942AD8, attack_nudge) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_FLAG_76) & 1) *H(fighter + F_X + 2) = (uint16_t)(S16(fighter + F_X + 2) + (*B(fighter + F_FACING) != 0 ? 3 : -3));
    f_0886D678(c);
}

/* ---- a part character's teleport, walks, pushes, counts, lunges --------------------------------- */

void f_088D31EC(Cpu *c); void f_089BF140(Cpu *c); void f_089C3B0C(Cpu *c); void f_088D2DDC(Cpu *c);
void f_088D3848(Cpu *c); void f_088F501C(Cpu *c); void f_088F504C(Cpu *c); void f_08929118(Cpu *c);
void f_0893207C(Cpu *c);

#define TELEPORT_X     0x08AB147Cu   /* a word by side: where it reappears */
#define TICK_573_BB34  0x08A6BB34u   /* s8 by strength (or 0x0886E294's answer with +81) */
#define TICK_573_162C  0x08A5162Cu
#define TICK_573_1678  0x08A51678u

/* (part character): the teleport. Before it (+824 clear) the +820 wait runs down, then 0x088D31EC and,
   once 0x088D35D0 says so, it reappears at its side's place 24 in, the teleports counted, 0x088D36D0,
   on the ground with +74 set, and ticked; until then ticked (cue 2, taken, gives 0x089C3B0C (3, 0)).
   After it, once the animation ends, it turns round back at its side's place and stands (0x089BF140). */
SFA_FUNC(089BF27C, part_teleport) {
    gaddr part = ARG(0);
    if (*W(part + 824) != 0) {
        CALL1(f_088D3EC0, part);
        if (S8(part + F_ANIM_ENDED) >= 0) return;
        int32_t side = S8(part + F_SIDE);
        *B(part + F_FACING) = (uint8_t)(*B(part + F_FACING) ^ 1);
        *B(part + 591) = 0; *B(part + 671) = 0;
        *W(part + F_X) = *W(TELEPORT_X + ((uint32_t)side << 2));
        CALL1(f_089BF140, part);
        return;
    }
    int32_t wait = (int32_t)*W(part + 820);
    if (wait > 0) { *W(part + 820) = (uint32_t)(wait - 1); return; }
    CALL1(f_088D31EC, part);
    if (CALL1(f_088D35D0, part) == 1) {
        *W(part + 820) = 0;
        *W(part + 824) = *W(part + 824) + 1;
        CALL1(f_088D36D0, part);
        int32_t side = S8(part + F_SIDE);
        *B(part + F_AIRBORNE) = 0;
        *W(part + F_X) = *W(TELEPORT_X + ((uint32_t)side << 2));
        *H(part + F_X + 2) = (uint16_t)(S16(part + F_X + 2) + (side == 0 ? 0x18 : -0x18));
        *B(part + 74) = 1;
        CALL1(f_088D3EC0, part);
        return;
    }
    CALL1(f_088D3EC0, part);
    if (S8(part + F_CUE) == 2) { *B(part + F_CUE) = 0; CALL3(f_089C3B0C, part, 3, 0); }
}

/* (fighter): ticked; without a cue step 3, +237 cleared and +573 by strength. */
SFA_FUNC(0892C324, move_tick_573_c) { tick_573_e294(c, TICK_573_BB34, 1, 0); }

/* (fighter): walks back from its facing; at x 640 step 2 and animation 0x30, else ticked. */
SFA_FUNC(0892F644, move_walk_to_640) {
    gaddr fighter = ARG(0);
    uint32_t speed = *W(fighter + F_SPEED_X);
    *W(fighter + F_X) += *B(fighter + F_FACING) != 0 ? 0u - speed : speed;
    if (S16(fighter + F_X + 2) == 0x280) { *B(fighter + F_STEP) = 2; CALL2(f_0886163C, fighter, 0x30); }
    else tick(c, fighter);
}

/* (fighter): with nothing held (+228) +262 cleared, the next step and animation 0x11; else ticked;
   then a shake (8, 4). */
SFA_FUNC(0893E49C, move_hold_or_11) {
    gaddr fighter = ARG(0);
    if (*W(fighter + F_SHOT) == 0) {
        *B(fighter + F_262) = 0; step_on(fighter);
        CALL2(f_088616EC, fighter, 0x11);
    } else tick(c, fighter);
    ARG(0) = fighter; ARG(1) = 8; ARG(2) = 4; f_0886E3CC(c);
}

/* (fighter): step 4 (8 unless special 2), a hop (x -0.75, y 10.0 falling -0.5) and animation 9 +
   strength. */
static void hop_9(Cpu *c) {
    gaddr fighter = ARG(0);
    *B(fighter + F_STEP) = S8(fighter + F_236) == 2 ? 4 : 8;
    *W(fighter + F_SPEED_X) = 0xFFFF4000u; *W(fighter + F_BRAKE_X) = 0;
    *W(fighter + F_SPEED_Y) = 0xA0000; *W(fighter + F_BRAKE_Y) = 0xFFFF8000u;
    CALL2(f_088616EC, fighter, (uint32_t)(S8(fighter + F_STRENGTH) + 9) & 0xFFFF);
}
SFA_FUNC(0898F9DC, move_hop_9) { hop_9(c); }
SFA_FUNC(08995134, move_hop_9_b) { hop_9(c); }

/* (fighter): a negative cue (taken) sets the wait's high byte to 0x22 less 2 x strength and steps on;
   ticked. */
SFA_FUNC(0899C33C, move_flag_82) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_CUE) < 0) {
        step_on(fighter);
        uint32_t low = (uint32_t)S16(fighter + F_TIMER) & 0xFF;
        *H(fighter + F_TIMER) = (uint16_t)((low | 0x2200) - ((uint32_t)S8(fighter + F_STRENGTH) << 9));
        *B(fighter + F_CUE) = 0;
    }
    tick(c, fighter);
}

/* (fighter): step 3 crouching, +310 set, +594 cleared, pushed back 8.0 slowing 0.25 from its facing,
   animation 0xD. */
SFA_FUNC(089BAAA8, move_push_d) {
    gaddr fighter = ARG(0);
    *B(fighter + F_STEP) = 3; *B(fighter + 310) = 1; *B(fighter + F_DIVE_696) = 1; *B(fighter + 594) = 0;
    int facing = *B(fighter + F_FACING) != 0;
    *W(fighter + F_SPEED_X) = facing ? 0x80000u : 0xFFF80000u;
    *W(fighter + F_BRAKE_X) = facing ? 0xFFFFC000u : 0x4000u;
    CALL2(f_088616EC, fighter, 0xD);
}

/* (part character): ticked; a cue makes the next step into the air with 0x088D2DDC and 0x088D3848;
   else 0x0886DB2C. */
SFA_FUNC(089C8164, part_tick_flag_or_db2c) {
    gaddr part = ARG(0);
    CALL1(f_088D3EC0, part);
    if (S8(part + F_CUE) == 0) { CALL1(f_0886DB2C, part); return; }
    step_on(part); *B(part + F_AIRBORNE) = 1;
    CALL1(f_088D2DDC, part);
    CALL1(f_088D3848, part);
}

/* (fighter): without a cue +237 / +123 / the wait cleared, the next step, +260 = 6, pushed 8.0
   slowing 0.5, and 0x0886E294; ticked. */
SFA_FUNC(088F0A10, move_flag_push_tick) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_CUE) == 0) {
        *B(fighter + F_237) = 0; step_on(fighter);
        *B(fighter + F_HIT_STOPPED) = 0; *H(fighter + F_TIMER) = 0; *B(fighter + 260) = 6;
        *W(fighter + F_SPEED_X) = 0x80000; *W(fighter + F_BRAKE_X) = 0xFFFF8000u;
        CALL1(f_0886E294, fighter);
    }
    tick(c, fighter);
}

/* (fighter): once the animation ends a count of its mark (+0x334 + `at`) runs down; out (below 0, or at
   0 with `at_zero`), step 3 and animation `move`; otherwise it moves on and ticks. */
static void count_then(Cpu *c, uint32_t at, int at_zero, uint32_t move) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_ANIM_ENDED) < 0) {
        int8_t left = (int8_t)(S8(fighter + F_MARK + at) - 1);
        *B(fighter + F_MARK + at) = (uint8_t)left;
        if (at_zero ? left == 0 : left < 0) { *B(fighter + F_STEP) = 3; CALL2(f_088616EC, fighter, move); return; }
    }
    *W(fighter + F_X) += *W(fighter + F_SPEED_X);
    tick(c, fighter);
}
SFA_FUNC(088F3B20, move_count_then_9) { count_then(c, 0, 0, 9); }
SFA_FUNC(088F8714, move_count_then_d) { count_then(c, 4, 1, 0xD); }

/* (fighter): 0x088F501C; once the animation ends 0x088F504C, step 6, its mark 4 and animation 0x32;
   else ticked. */
SFA_FUNC(088F4E9C, move_end_then_32) {
    gaddr fighter = ARG(0);
    CALL1(f_088F501C, fighter);
    if (S8(fighter + F_ANIM_ENDED) >= 0) { tick(c, fighter); return; }
    CALL1(f_088F504C, fighter);
    *B(fighter + F_STEP) = 6; *B(fighter + F_MARK) = 4;
    CALL2(f_088616EC, fighter, 0x32);
}

/* (fighter): once the animation ends back to standing; else a cue (taken) slows the match for 24
   frames, and ticked. */
SFA_FUNC(088F6160, move_end_or_shake) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_ANIM_ENDED) < 0) {
        *B(fighter + 4) = 1; *B(fighter + 5) = 0; *B(fighter + F_PART) = 0; *B(fighter + F_STEP) = 0;
        CALL2(f_0886163C, fighter, 0);
        return;
    }
    if (S8(fighter + F_CUE) != 0) { *B(fighter + F_CUE) = 0; *B(BATTLE_SLOWED) = 0x18; }
    tick(c, fighter);
}

/* (fighter): the next step, +262 set, a lunge of 8.5 slowing 0.25 along its facing, animation 0x2F. */
SFA_FUNC(088FF280, move_lunge_2f) {
    gaddr fighter = ARG(0);
    step_on(fighter);
    *B(fighter + F_262) = 1;
    int facing = *B(fighter + F_FACING) != 0;
    *W(fighter + F_SPEED_X) = facing ? 0x88000u : 0xFFF78000u;
    *W(fighter + F_BRAKE_X) = facing ? 0xFFFFC000u : 0x4000u;
    CALL2(f_088616EC, fighter, 0x2F);
}

/* (fighter): ticked; when the cue (`which`: +76 or +77) is clear step 3, +237 cleared and +573 by
   strength (or 0x0886E294's answer with +81). */
static void tick_573_step_3(Cpu *c, uint32_t which, gaddr table) {
    gaddr fighter = ARG(0);
    tick(c, fighter);
    if (S8(fighter + which) != 0) return;
    *B(fighter + F_STEP) = 3;
    uint32_t i = S8(fighter + 81) != 0 ? CALL1(f_0886E294, fighter) : (uint32_t)S8(fighter + F_STRENGTH);
    *B(fighter + F_237) = 0;
    *B(fighter + F_DASH_573) = (uint8_t)S8(table + i);
}
SFA_FUNC(08903CC8, move_tick_573_76) { tick_573_step_3(c, F_FLAG_76, TICK_573_162C); }
SFA_FUNC(08903F78, move_tick_573_77) { tick_573_step_3(c, F_CUE, TICK_573_1678); }

/* (fighter): ticked; on cue 2 the next step into the air, 40 along its facing. */
SFA_FUNC(08927560, move_tick_flag2_step40) {
    gaddr fighter = ARG(0);
    tick(c, fighter);
    if (S8(fighter + F_CUE) != 2) return;
    step_on(fighter);
    *B(fighter + F_AIRBORNE) = 1;
    *H(fighter + F_X + 2) = (uint16_t)(S16(fighter + F_X + 2) + (*B(fighter + F_FACING) != 0 ? 0x28 : -0x28));
}

/* (fighter): 0x08929118; once falling the next step, no x speed, falling -0.5, animation 0x23 +
   strength; else ticked. */
SFA_FUNC(089275C8, move_fall_23) {
    gaddr fighter = ARG(0);
    CALL1(f_08929118, fighter);
    if ((int32_t)*W(fighter + F_SPEED_Y) >= 0) { tick(c, fighter); return; }
    step_on(fighter);
    *W(fighter + F_SPEED_X) = 0; *W(fighter + F_BRAKE_Y) = 0xFFFF8000u;
    CALL2(f_088616EC, fighter, (uint32_t)(S8(fighter + F_STRENGTH) + 0x23) & 0xFFFF);
}

/* (fighter): ticked; without a cue, when 0x0893207C is not negative, the next step and animation
   0x2A; else 0x0892F82C. */
SFA_FUNC(08931EE4, move_tick_check_2a) {
    gaddr fighter = ARG(0);
    tick(c, fighter);
    if (S8(fighter + F_CUE) == 0 && (int32_t)CALL1(f_0893207C, fighter) >= 0) {
        step_on(fighter);
        CALL2(f_088616EC, fighter, 0x2A);
        return;
    }
    CALL1(f_0892F82C, fighter);
}

/* ---- the smallest steps: a tick, a pick of animation ------------------------------------------- */

void f_08861BE8(Cpu *c); void f_08861A38(Cpu *c);
void f_089A04D8(Cpu *c);
void f_0891B9E0(Cpu *c); void f_0891DE70(Cpu *c); void f_0892B31C(Cpu *c); void f_08877258(Cpu *c);
void f_088F16D4(Cpu *c); void f_088F1AD4(Cpu *c); void f_088F14D8(Cpu *c); void f_08965F58(Cpu *c);
void f_08966370(Cpu *c); void f_08965D58(Cpu *c); void f_08974620(Cpu *c); void f_08974578(Cpu *c);
void f_089746E4(Cpu *c); void f_089745AC(Cpu *c);
void f_08876998(Cpu *c); void f_0887684C(Cpu *c);

#define MOVES_BY_117   0x08A18F3Cu   /* u8 by +117 */
#define SLIDE_573_BB30 0x08A6BB30u   /* u8 by strength (or 0x0886E294's answer with +81) */
#define HOP_TIMER_X    0x08A85A48u   /* by strength */
#define TIMER_HOP_X    0x08A966FCu   /* by strength */
#define RISE_CANCEL    0x08A964D8u   /* the computer's pattern for the cancel */

/* (fighter): ticked. */
SFA_FUNC(0885F0F8, move_tick) { f_08861848(c); }
/* (fighter, n): animation n of the first list. */
SFA_FUNC(088D3A64, move_pick_c) { f_08861674(c); }
/* (task): its fighter's (+92) frame timer ticked. */
SFA_FUNC(08861BCC, owner_anim_tick) { ARG(0) = *W(ARG(0) + 92); f_08861BE8(c); }
/* (task, a, b): its fighter's animation from a list. */
SFA_FUNC(08861A14, owner_anim_from_list) {
    ARG(0) = *W(ARG(0) + 92); ARG(1) &= 0xFFFF; ARG(2) &= 0xFFFF;
    f_08861A38(c);
}
/* (fighter): ticked only with +305. */
SFA_FUNC(088619EC, move_tick_if_305) { if (*B(ARG(0) + 305) != 0) f_08861848(c); }
/* (fighter): ticked unless the cue is 2. */
SFA_FUNC(08908B7C, move_tick_unless_77_2) { if (S8(ARG(0) + F_CUE) != 2) f_08861848(c); }

/* (fighter): the next step and animation n of `list`. */
static void step_into(Cpu *c, uint32_t n, GuestFunc list) { step_on(ARG(0)); ARG(1) = n; list(c); }
SFA_FUNC(088F0FD8, move_step_b02) { step_into(c, 0x02, f_088616EC); }
SFA_FUNC(0890C6F0, move_step_b2f) { step_into(c, 0x2F, f_088616EC); }
SFA_FUNC(0896E5A8, move_step_b24) { step_into(c, 0x24, f_088616EC); }
SFA_FUNC(08998278, move_step_b2d) { step_into(c, 0x2D, f_088616EC); }
SFA_FUNC(089B4458, move_step_a22) { step_into(c, 0x22, f_0886163C); }
SFA_FUNC(089B84BC, move_step_a22_b) { step_into(c, 0x22, f_0886163C); }

/* (fighter): step 4, +266 cleared, animation 0x1C. */
SFA_FUNC(0886425C, move_set_1c) { *B(ARG(0) + F_STEP) = 4; *B(ARG(0) + 266) = 0; ARG(1) = 0x1C; f_0886163C(c); }
/* (fighter): step 2, shown, animation 0x22. */
SFA_FUNC(0890575C, move_set_22) { *B(ARG(0) + F_STEP) = 2; *B(ARG(0) + 1) = 1; ARG(1) = 0x22; f_0886163C(c); }
/* (fighter): step 5, a wait of 120, animation 0x35. */
SFA_FUNC(0892F7B0, move_set_35) { *B(ARG(0) + F_STEP) = 5; *H(ARG(0) + F_TIMER) = 0x78; ARG(1) = 0x35; f_0886163C(c); }
/* (fighter): the move of list 2 for its +117. */
SFA_FUNC(0885CE18, move_by_117) { ARG(1) = *B(MOVES_BY_117 + *B(ARG(0) + 117)); f_08861724(c); }
/* (fighter): ticked, then 0x089A04D8. */
SFA_FUNC(089A0194, move_tick_then) { gaddr fighter = ARG(0); f_08861848(c); ARG(0) = fighter; f_089A04D8(c); }

/* ---- a slide that grabs, timed steps, shot pairs, slides and hops by strength -------------------- */

/* (fighter): once going back the next step slowing 0.375; else 0x0890CC04, and a pending hit-stop
   (taken) against a standing opponent that can be grabbed (+117 not -1): knocked out the same step
   on, else step 7 with +235; ticked. */
SFA_FUNC(0890BAC8, move_slide_grab) {
    gaddr fighter = ARG(0);
    if ((int32_t)*W(fighter + F_SPEED_X) < 0) { step_on(fighter); *W(fighter + F_BRAKE_X) = 0xFFFFA000u; }
    else {
        CALL1(f_0890CC04, fighter);
        if (S8(fighter + F_HIT_STOPPED) != 0) {
            gaddr other = *W(fighter + F_OPPONENT);
            *B(fighter + F_HIT_STOPPED) = 0;
            if (S8(other + F_AIRBORNE) == 0 && *B(other + 117) != 0xFF) {
                if (S16(other + 112) < 0) { step_on(fighter); *W(fighter + F_BRAKE_X) = 0xFFFFA000u; }
                else { *B(fighter + F_STEP) = 7; *B(fighter + 235) = 1; }
            }
        }
    }
    tick(c, fighter);
}

/* (fighter): the wait runs down; past it the next step into animation 0x13 + strength; else
   0x0891B9E0 (stopped once the speed is 0), a cue clears +262 with 0x0886DB2C (else 0x0891DE70), and
   ticked. */
SFA_FUNC(0891B878, move_timer_13_recover) {
    gaddr fighter = ARG(0);
    int16_t left = (int16_t)(S16(fighter + F_TIMER) - 1);
    *H(fighter + F_TIMER) = (uint16_t)left;
    if (left < 0) { step_on(fighter); CALL2(f_088616EC, fighter, (uint32_t)(S8(fighter + F_STRENGTH) + 0x13) & 0xFFFF); return; }
    CALL1(f_0891B9E0, fighter);
    if (*W(fighter + F_SPEED_X) == 0) { *W(fighter + F_BRAKE_X) = 0; *W(fighter + F_SPEED_X) = 0; }
    if (S8(fighter + F_CUE) != 0) { *B(fighter + F_262) = 0; CALL1(f_0886DB2C, fighter); }
    else CALL1(f_0891DE70, fighter);
    tick(c, fighter);
}

/* (fighter): ticked; on a cue step 2, a wait of 5 and a shot of list 0xC set up by 0x0892B31C; with the
   meter ready a second, its +280 the meter's level (given to the set-up too). */
SFA_FUNC(0892B26C, move_flag_projectile_pair_c) {
    gaddr fighter = ARG(0);
    tick(c, fighter);
    if (S8(fighter + F_CUE) == 0) return;
    *B(fighter + F_STEP) = 2; *H(fighter + F_TIMER) = 5;
    gaddr shot = make_shot(c, fighter, 0xC);
    if (shot == 0) return;
    ARG(0) = fighter; ARG(1) = shot; f_0892B31C(c);
    if (!second_shot_ready(fighter)) return;
    gaddr second = make_shot(c, fighter, 0xC);
    if (second == 0) return;
    uint32_t level = (uint32_t)S16(fighter + F_SHOT_LEVEL) & 0xFF;
    *B(second + 280) = (uint8_t)level;
    ARG(0) = fighter; ARG(1) = second; ARG(2) = level; f_0892B31C(c);
}

/* (fighter): ticked; without a cue (taking +237 for +573 by strength the first time) it slides along
   its facing as it slows; once stopped the next step. */
SFA_FUNC(0892BAA8, move_tick_slide_573) {
    gaddr fighter = ARG(0);
    tick(c, fighter);
    if (S8(fighter + F_CUE) != 0) return;
    if (S8(fighter + F_237) != 0) {
        *B(fighter + F_237) = 0;
        uint32_t answer = CALL1(f_0886E294, fighter);
        *B(fighter + F_DASH_573) = *B(SLIDE_573_BB30 + (S8(fighter + 81) == 0 ? (uint32_t)S8(fighter + F_STRENGTH) : answer));
    }
    uint32_t speed = *W(fighter + F_SPEED_X);
    *W(fighter + F_X) += *B(fighter + F_FACING) == 0 ? 0u - speed : speed;
    uint32_t next = speed + *W(fighter + F_BRAKE_X);
    *W(fighter + F_SPEED_X) = next;
    if ((int32_t)next < 0) { *W(fighter + F_BRAKE_X) = 0; step_on(fighter); *W(fighter + F_SPEED_X) = 0; }
}

/* (fighter): ticked; without a cue the next step into the air, +0x52 = 12 + 4 x strength, x by
   strength slowing 1/16 along its facing, falling -3/32 from rest. */
SFA_FUNC(0895D518, move_tick_hop_timer) {
    gaddr fighter = ARG(0);
    tick(c, fighter);
    if (S8(fighter + F_CUE) != 0) return;
    step_on(fighter);
    *B(fighter + F_AIRBORNE) = 1;
    *B(fighter + 0x52) = (uint8_t)((S8(fighter + F_STRENGTH) << 2) + 0xC);
    uint32_t speed = *W(HOP_TIMER_X + ((uint32_t)S8(fighter + F_STRENGTH) << 2));
    int facing = *B(fighter + F_FACING) != 0;
    *W(fighter + F_SPEED_X) = facing ? speed : 0u - speed;
    *W(fighter + F_SPEED_Y) = 0;
    *W(fighter + F_BRAKE_X) = facing ? 0xFFFFF000u : 0x1000u;
    *W(fighter + F_BRAKE_Y) = 0xFFFFE800u;
}

/* Stopping at 3.0, a wait of 12. */
SFA_FUNC(08964DFC, move_guard_dash_stop) { guard_dash_stop(c, 0x30000, 0xC); }

/* (fighter): 0x08993064; a cue while hit-stopped runs 0x0898F9DC; else +123 cleared and the wait runs
   down: at its end the next step with a hop (x by strength slowing 0.1875, y 8.0 falling -0.375);
   ticked. */
SFA_FUNC(0898FF7C, move_timer_hop) {
    gaddr fighter = ARG(0);
    CALL1(f_08993064, fighter);
    if (S8(fighter + F_CUE) != 0 && S8(fighter + F_HIT_STOPPED) != 0) { CALL1(f_0898F9DC, fighter); return; }
    int16_t left = (int16_t)(S16(fighter + F_TIMER) - 1);
    *B(fighter + F_HIT_STOPPED) = 0;
    *H(fighter + F_TIMER) = (uint16_t)left;
    if (left == 0) {
        step_on(fighter);
        *W(fighter + F_SPEED_X) = *W(TIMER_HOP_X + ((uint32_t)S8(fighter + F_STRENGTH) << 2));
        *W(fighter + F_BRAKE_X) = 0xFFFFD000u; *W(fighter + F_SPEED_Y) = 0x80000; *W(fighter + F_BRAKE_Y) = 0xFFFFA000u;
    }
    tick(c, fighter);
}

/* (fighter): 0x089930D8; rising under 1.0 a frame, the next step falling -1/32, +234 set, the wait
   cleared; else the cancel is marked (+74) for the computer by its pattern, for a person on any press;
   ticked. */
SFA_FUNC(08991544, move_rise_cancel_mark_b) {
    gaddr fighter = ARG(0);
    CALL1(f_089930D8, fighter);
    if ((*W(fighter + F_SPEED_Y) & 0xFFFF0000u) < 0x10000u) {
        step_on(fighter);
        *W(fighter + F_BRAKE_Y) = 0xFFFFF800u; *B(fighter + 234) = 1; *H(fighter + F_TIMER) = 0;
    } else if (S8(fighter + F_IS_CPU) != 0) {
        if (CALL2(f_08877258, fighter, RISE_CANCEL) != 0) *B(fighter + 74) = 1;
    } else if (*H(fighter + F_PRESSED_760) & 0x3FF) *B(fighter + 74) = 1;
    tick(c, fighter);
}

/* ---- helpers that come in, a forward dash ------------------------------------------------------ */

/* A helper's start: its tables, and by kind (+346) what it does first. */
typedef struct {
    uint32_t tables_352, tables_356, tables_128, tables_200;
    gaddr frames;                    /* s8 by kind; 16 on for an owner with no choice made */
    gaddr speeds;                    /* a word by kind */
    GuestFunc prepare, pieces, first;
} HelperStart;

/* (helper): the next state, its owner's picture, its tables and 0x08876998; kinds 3 - 10 `prepare` (and
   `pieces` for an owner with no choice made); kinds 11 and up the next colour row; +344 its frame by
   kind, the speed by kind along its facing, 0x59 in front and 0x38 up; frame kind (17 on with no choice
   made) and `first`. */
static void helper_start(Cpu *c, const HelperStart *h) {
    gaddr helper = ARG(0), owner = *W(helper + 88);
    uint32_t kind = (uint32_t)(int32_t)S8(helper + 346) & 0xFFFF;
    *B(helper + 4) = (uint8_t)(*B(helper + 4) + 1);
    *B(helper + 9) = 0;
    *H(helper + 24) = *H(owner + 24);
    *W(helper + 352) = h->tables_352; *W(helper + 356) = h->tables_356;
    *W(helper + 128) = h->tables_128; *W(helper + 200) = h->tables_200;
    CALL1(f_08876998, helper);
    int small = (int32_t)kind < 11;
    if (small && (int32_t)kind >= 3) {
        CALL1(h->prepare, helper);
        if (S8(owner + F_CHOICE) == -1) CALL1(h->pieces, helper);
    }
    *B(helper + F_AIRBORNE) = 0; *W(helper + F_SPEED_Y) = 0;
    int32_t x = S16(helper + F_X + 2);
    if (!small) *B(helper + 13) = (uint8_t)(*B(helper + 13) + 1);
    *B(helper + 344) = (uint8_t)S8(h->frames + kind + (S8(owner + F_CHOICE) == -1 ? 16 : 0));
    uint32_t speed = *W(h->speeds + (kind << 2));
    if (*B(helper + F_FACING) != 0) { *W(helper + F_SPEED_X) = speed; *H(helper + F_X + 2) = (uint16_t)(x + 0x59); }
    else { *W(helper + F_SPEED_X) = 0 - speed; *H(helper + F_X + 2) = (uint16_t)(x - 0x59); }
    *H(helper + F_Y + 2) = (uint16_t)(S16(helper + F_Y + 2) + 0x38);
    if (S8(owner + F_CHOICE) == -1) kind = (kind + 0x11) & 0xFFFF;
    CALL2(f_0887684C, helper, kind);
    CALL1(h->first, helper);
}
SFA_FUNC(088F133C, helper_start_f133c) {
    static const HelperStart h = { 0x08A40768u, 0x08A407F0u, 0x08A40AD4u, 0x08A408BCu, 0x08A43BD8u, 0x08A43BF8u,
                                   f_088F16D4, f_088F1AD4, f_088F14D8 };
    helper_start(c, &h);
}
SFA_FUNC(08965BBC, helper_start_65bbc) {
    static const HelperStart h = { 0x08A86F3Cu, 0x08A86FC4u, 0x08A872ACu, 0x08A87092u, 0x08A8AA3Cu, 0x08A8AA5Cu,
                                   f_08965F58, f_08966370, f_08965D58 };
    helper_start(c, &h);
}

/* (fighter): a forward dash. It ends (step 5, animation 3) while the fight halts, with the opponent
   knocked out, or when its time runs out. At a wall on its facing side, or for a person not holding
   forward, it stops short (step 4, the time 8 less, animation 4). Before that 0x08974620 may pick a
   move (0x08974578 with the byte it writes), or 0x089745AC leaps when 0x089746E4 says so or with
   +648; else it moves on by its speed and ticks. */
SFA_FUNC(089743B8, dash_forward) {
    gaddr fighter = ARG(0);
    c->r[29] -= 0x20;
    gaddr picked = c->r[29] + 16;   /* 0x08974620 writes the move it picks here */
    int end = (S8(0x092E1228u + 14) | S8(0x092E1228u + 13)) != 0 || S16(*W(fighter + F_OPPONENT) + 112) < 0;
    if (!end) {
        int32_t left = S16(fighter + F_TIMER);
        if (left == 0) end = 1;
        else { *H(fighter + F_TIMER) = (uint16_t)(left - 1); end = (int16_t)(left - 1) == 0; }
    }
    if (end) { *B(fighter + F_STEP) = 5; CALL2(f_088616EC, fighter, 3); c->r[29] += 0x20; return; }
    if (!(S8(fighter + F_238) & (int32_t)(1u << (*B(fighter + F_FACING) & 31)))) {
        if (CALL2(f_08974620, fighter, picked) != 0) { CALL2(f_08974578, fighter, (uint32_t)(int32_t)S8(picked)); c->r[29] += 0x20; return; }
        if (CALL1(f_089746E4, fighter) != 0 || S8(fighter + F_STOP_648) != 0) { CALL1(f_089745AC, fighter); c->r[29] += 0x20; return; }
        uint32_t speed = *W(fighter + F_SPEED_X);
        *W(fighter + F_X) = *B(fighter + F_FACING) != 0 ? *W(fighter + F_X) + speed : *W(fighter + F_X) - speed;
        if (S8(fighter + F_IS_CPU) != 0 || !(*H(fighter + F_HELD_752) & 1)) { tick(c, fighter); c->r[29] += 0x20; return; }
    }
    int32_t left = S16(fighter + F_TIMER) - 8;
    *B(fighter + F_STEP) = 4;
    *H(fighter + F_TIMER) = (uint16_t)((int16_t)left < 0 ? 0 : left);
    CALL2(f_088616EC, fighter, 4);
    c->r[29] += 0x20;
}

/* ---- small fighter helpers: a cue, the hit-stop given, two punches, a cue's move ----------------- */

void f_0887DD64(Cpu *c); void f_0886BF84(Cpu *c); void f_0893BCF8(Cpu *c); void f_0893C140(Cpu *c);
void f_08917870(Cpu *c);

#define HIT_STOPS      0x08A1BFD4u   /* s8 by strength (3 with +308 or +81) */
#define MARK_336       0x08A9C04Cu   /* s16 by strength x 4 + the mark's count */
#define CUE_RECORDS    224           /* a pointer: 32-byte records */
#define COPY_260_3B34  0x08A43B34u   /* s8 by strength */

/* (fighter, n): cue n: 0x0887DD64 with the opponent and its n-th record. */
SFA_FUNC(0887DD30, call_0887DD64_record) {
    gaddr fighter = ARG(0);
    uint32_t other = *W(fighter + F_OPPONENT);
    ARG(2) = *W(fighter + CUE_RECORDS) + ((ARG(1) & 0xFF) << 5);
    ARG(3) = other; ARG(1) = other;
    f_0887DD64(c);
}

/* (fighter): 0 unless +566 is set; then 0x0886BF84's answer. */
SFA_FUNC(0886C8BC, if_566_call_0886BF84) {
    int8_t set = S8(ARG(0) + 566);
    ARG(1) = (uint32_t)(int32_t)set;
    if (set == 0) { RETURN(0); return; }
    f_0886BF84(c);
}

/* (fighter): standing, then 0x0893C140 with +193, else 0x0893BCF8. */
SFA_FUNC(0893BCBC, by_193) {
    gaddr fighter = ARG(0);
    int8_t kind = S8(fighter + 193);
    ARG(1) = (uint32_t)(int32_t)kind;
    *B(fighter + F_DIVE_696) = 0;
    if (kind != 0) f_0893C140(c); else f_0893BCF8(c);
}

/* (fighter): the opponent's hit-stop by its strength (3 with +308 or +81); gives that strength. */
SFA_FUNC(0886E294, opponent_127_by_194) {
    gaddr fighter = ARG(0), other = *W(fighter + F_OPPONENT);
    int32_t strength = (S8(fighter + 308) | S8(fighter + 81)) == 0 ? S8(fighter + F_STRENGTH) : 3;
    *B(other + 127) = (uint8_t)S8(HIT_STOPS + (uint32_t)strength);
    RETURN((uint32_t)strength);
}

/* (fighter): its mark cleared and +0x336 by strength and the mark's count. */
SFA_FUNC(089A04A4, set_336_by_194) {
    gaddr fighter = ARG(0);
    *H(fighter + F_MARK) = 0;
    int32_t i = S8(fighter + F_STRENGTH) * 4 + S8(fighter + F_MARK + 5);
    *H(fighter + F_MARK + 2) = (uint16_t)S16(MARK_336 + (uint32_t)i * 2);
}

/* (fighter): 1 when exactly two or three punches were just pressed. */
SFA_FUNC(088D30A0, two_punches_pressed) {
    uint32_t buttons = *H(ARG(0) + F_PRESSED_760) & 0x3F0;
    RETURN(buttons == 0x50 || buttons == 0x70 || buttons == 0x30 || buttons == 0x60);
}

/* (fighter): with a pending hit-stop (taken) the wait counts down, +234 set at 0. */
SFA_FUNC(08903954, count_82_on_123) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_HIT_STOPPED) == 0) return;
    int16_t left = (int16_t)(S16(fighter + F_TIMER) - 1);
    *B(fighter + F_HIT_STOPPED) = 0;
    *H(fighter + F_TIMER) = (uint16_t)left;
    if (left == 0) *B(fighter + 234) = 1;
}

/* (fighter): when its cue changes (kept at +0x3BD) +656 = the cue + 0x18 (0 for a negative one). */
SFA_FUNC(0893E0B0, move_656_from_77) {
    gaddr fighter = ARG(0);
    int8_t cue = S8(fighter + F_CUE);
    if (cue == S8(fighter + 0x3BD)) return;
    *B(fighter + 0x3BD) = (uint8_t)cue;
    cue = S8(fighter + F_CUE);
    *B(fighter + F_GAUGE_656) = cue < 0 ? 0 : (uint8_t)(cue + 0x18);
}

/* ---- a copy on an end frame, a win pose with a special, a charged lunge, an intro on a partner ---- */

/* (fighter): ticked; standing once the animation ends; on its last frame a cue makes a copy (list 0 /
   2) with the fighter's looks and place, strength + 3, +112 = strength + 2, +255 = 3, +347 set, its
   hit by strength, +311 = 2, +312 = 8, kept as its shot and counted. */
SFA_FUNC(088F00E4, move_end_frame_copy) {
    gaddr fighter = ARG(0);
    tick(c, fighter);
    int32_t ended = S8(fighter + F_ANIM_ENDED);
    if (ended < 0) { CALL1(f_0886469C, fighter); return; }
    if (ended != 0 || S8(fighter + F_CUE) == 0) return;
    ARG(0) = fighter; ARG(1) = 0; ARG(2) = 2; f_08822D2C(c);
    gaddr copy = c->r[2];
    if (copy == 0) return;
    *B(copy + 122) = *B(fighter + 122); *B(copy + 81) = *B(fighter + 81); *B(copy + 121) = *B(fighter + 121);
    *B(copy + 346) = (uint8_t)(S8(fighter + F_STRENGTH) + 3);
    *H(copy + 112) = (uint16_t)(S8(fighter + F_STRENGTH) + 2);
    *B(copy + 255) = 3; *B(copy + 347) = 1;
    *B(copy + 14) = *B(fighter + 14);
    *H(copy + 86) = (uint16_t)S8(fighter + F_SIDE);
    *W(copy + 164) = *W(fighter + 164);
    *B(copy + F_FACING) = *B(fighter + F_FACING); *B(copy + 12) = *B(fighter + 12); *B(copy + 13) = *B(fighter + 13);
    *H(copy + 38) = *H(fighter + 38); *H(copy + F_X + 2) = *H(fighter + F_X + 2);
    *W(copy + 88) = fighter; *H(copy + F_Y + 2) = *H(fighter + F_Y + 2);
    keep_shot(fighter, copy);
    *B(copy + 260) = (uint8_t)S8(COPY_260_3B34 + (uint32_t)S8(fighter + F_STRENGTH));
    *B(copy + 311) = 2; *B(copy + 312) = 8;
}

/* (fighter): a win pose. Step 0: step 1, shown, and (in the first kind, in mode 9 unless +415 is
   negative, a person against the computer's character 10) a special: an effect (0x19 / 2) tied to it
   with +656 = 32, +372 cleared and animation 0x31; otherwise step 2 at once. Step 1 waits for the
   fight to start. Later standing once the animation ends, else ticked. */
SFA_FUNC(08900EFC, win_pose_special) {
    gaddr fighter = ARG(0), other = *W(fighter + F_OPPONENT);
    uint32_t step = *B(fighter + F_STEP);
    if (step == 1) { if (*H(GAME_AT + 6) == 2) *B(fighter + F_STEP) = 2; return; }
    if (step == 0) {
        *B(fighter + F_STEP) = 1; *B(fighter + 1) = 1;
        int special = S8(0x092E1228u + 79) == 0 && (S8(fighter + 415) < 0 || S8(GAME_AT + 114) == 9)
                   && S8(fighter + F_IS_CPU) == 0 && S8(other + F_IS_CPU) != 0 && S8(other + F_CHARACTER_338) == 0xA;
        if (special) {
            ARG(0) = 0x19; ARG(1) = 2; f_08822EAC(c);
            if (c->r[2] != 0) { *W(c->r[2] + 88) = fighter; *B(fighter + F_GAUGE_656) = 0x20; }
            *B(fighter + 372) = 0;
            CALL2(f_0886163C, fighter, 0x31);
            return;
        }
        *B(fighter + F_STEP) = 2;
    }
    if (S8(fighter + F_ANIM_ENDED) < 0) {
        *B(fighter + 4) = 1; *B(fighter + 5) = 0; *B(fighter + F_PART) = 0; *B(fighter + F_STEP) = 0;
        CALL2(f_0886163C, fighter, 0);
    } else tick(c, fighter);
}

/* (fighter): the wait counts up (every 8th frame 0x08917870); it moves on, and stops into animation 0x31
   + 3 x strength + its charge (the mark's +4) once past its mark, when +238 asks for its way of
   moving, with a pending hit-stop, or within 64 of the opponent (32 ahead); else ticked. */
SFA_FUNC(08916578, move_lunge_charge_31) {
    gaddr fighter = ARG(0), other = *W(fighter + F_OPPONENT);
    uint32_t counted = (uint32_t)S16(fighter + F_TIMER) + 1;
    *H(fighter + F_TIMER) = (uint16_t)counted;
    if ((counted & 7) == 0) CALL1(f_08917870, fighter);
    uint32_t speed = *W(fighter + F_SPEED_X);
    int facing = *B(fighter + F_FACING) != 0;
    *W(fighter + F_X) += speed;
    int32_t x = S16(fighter + F_X + 2), mark = S16(fighter + F_MARK);
    int short_of_mark = (int16_t)(facing ? mark - x : x - mark) >= 0;
    int asked = S8(fighter + F_238) == ((int32_t)speed < 0 ? 1 : 2);
    int near = (((facing ? 0x20u : 0xFFE0u) + (uint32_t)x - (uint32_t)S16(other + F_X + 2) + 0x40) & 0xFFFF) <= 0x80;
    if (short_of_mark && !asked && S8(fighter + F_HIT_STOPPED) == 0 && !near) { tick(c, fighter); return; }
    int32_t strength = S8(fighter + F_STRENGTH);
    step_on(fighter);
    CALL2(f_088616EC, fighter, (uint32_t)(strength * 3 + S8(fighter + F_MARK + 4) + 0x31) & 0xFFFF);
}

/* (fighter): the intro with a partner. Part 0: with one part 1 hidden and animation 0x33, without one
   shown, part 3 and animation 0x22. Part 1 waits for the fight to start (shown, +656 = 6). Part 2
   waits for the partner's cue 2, then takes its place 32 ahead. Part 3 standing once the animation
   ends, else ticked. */
SFA_FUNC(0898E608, intro_with_partner) {
    gaddr fighter = ARG(0);
    uint32_t part = *B(fighter + F_PART);
    if (part == 0) {
        if (*W(fighter + 600) == 0) { *B(fighter + 1) = 1; *B(fighter + F_PART) = 3; CALL2(f_0886163C, fighter, 0x22); }
        else { *B(fighter + F_PART) = 1; *B(fighter + 1) = 0; CALL2(f_0886163C, fighter, 0x33); }
    } else if (part == 1) {
        if (*H(GAME_AT + 6) == 2) { *B(fighter + F_PART) = 2; *B(fighter + 1) = 1; *B(fighter + F_GAUGE_656) = 6; }
    } else if (part == 2) {
        gaddr partner = *W(fighter + 600);
        if (S8(partner + F_CUE) == 2) {
            *B(fighter + F_PART) = 3;
            *H(fighter + F_Y + 2) = (uint16_t)S16(partner + F_Y + 2);
            int32_t x = S16(partner + F_X + 2);
            *H(fighter + F_X + 2) = (uint16_t)(*B(fighter + F_FACING) != 0 ? x + 0x20 : x - 0x20);
        }
    } else if (part == 3) {
        if (S8(fighter + F_ANIM_ENDED) < 0) {
            *B(fighter + 4) = 1; *B(fighter + 5) = 0; *B(fighter + F_PART) = 0; *B(fighter + F_STEP) = 0;
            CALL2(f_0886163C, fighter, 0);
        } else tick(c, fighter);
    }
}

/* ---- falls with a slide, picks by choice, a dash to a mark, a puppet, waits ---------------------- */

void f_08864740(Cpu *c); void f_0890F5EC(Cpu *c); void f_08912FEC(Cpu *c); void f_08912FBC(Cpu *c);

#define WAIT_573_4528  0x08A74528u   /* s8 by strength (or 0x0886E294's answer with +81) */

/* (fighter): it falls; above the floor it also slides along its facing as it slows (step 3 once it
   would turn round); ticked. */
SFA_FUNC(088F8158, move_fall_slide) {
    gaddr fighter = ARG(0);
    fall_by_speed(fighter);
    if (above_floor(fighter)) {
        uint32_t speed = *W(fighter + F_SPEED_X);
        *W(fighter + F_X) += *B(fighter + F_FACING) != 0 ? speed : 0u - speed;
        uint32_t next = speed + *W(fighter + F_BRAKE_X);
        *W(fighter + F_SPEED_X) = next;
        if ((int32_t)next < 0) *B(fighter + F_STEP) = 3;
    }
    tick(c, fighter);
}

/* (fighter): the computer, or a person without choice 1, 0x0890F5EC; else move 2 x strength + 6
   holding forward, + 7 otherwise. */
SFA_FUNC(0890F564, move_pick_lock_b) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_IS_CPU) != 0 || S8(fighter + F_CHOICE) != 1) { f_0890F5EC(c); return; }
    uint32_t n = (uint32_t)S8(fighter + F_STRENGTH) << 1;
    CALL2(f_08861674, fighter, (n + ((*H(fighter + F_STICK_290) & 1) ? 6 : 7)) & 0xFFFF);
}

/* (fighter): crouching once the animation ends; else ticked, but on a cue 0x08912FBC first, and going
   back it ticks twice with +74 set. */
SFA_FUNC(0890F8F0, move_crouch_or_flag_tick) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_ANIM_ENDED) < 0) { CALL1(f_08864740, fighter); return; }
    if (S8(fighter + F_CUE) != 0) {
        CALL1(f_08912FBC, fighter);
        if (*W(fighter + F_SPEED_X) & 0x80000000u) { *B(fighter + 74) = 1; tick(c, fighter); }
    }
    tick(c, fighter);
}

/* (fighter): once the animation ends the next step, its mark 352 ahead of where it is, and a dash
   (8.0 slowing 0.75) along its facing; ticked. */
SFA_FUNC(08916878, move_dash_mark) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_ANIM_ENDED) < 0) {
        int32_t x = S16(fighter + F_X + 2);
        step_on(fighter);
        if (*B(fighter + F_FACING) == 0) {
            *H(fighter + F_MARK) = (uint16_t)(x - 0x160);
            *W(fighter + F_SPEED_X) = 0xFFF80000u; *W(fighter + F_BRAKE_X) = 0xC000;
        } else {
            *H(fighter + F_MARK) = (uint16_t)(x + 0x160);
            *W(fighter + F_SPEED_X) = 0x80000; *W(fighter + F_BRAKE_X) = 0xFFFF4000u;
        }
    }
    tick(c, fighter);
}

/* (fighter): the +0x52 wait runs down while it moves on; at its end the next step facing the
   opponent, +653 = -1 when +238 has its guard's bit, and animation 8. */
SFA_FUNC(0893DEB0, move_dash_then_8) {
    gaddr fighter = ARG(0);
    int8_t left = (int8_t)(S8(fighter + 0x52) - 1);
    *B(fighter + 0x52) = (uint8_t)left;
    if (left != 0) { *W(fighter + F_X) += *W(fighter + F_SPEED_X); return; }
    step_on(fighter);
    *B(fighter + F_FACING) = (uint8_t)S8(fighter + F_TOWARDS);
    if (S8(fighter + F_238) & (1 << (S8(fighter + 78) & 31))) *B(fighter + F_GUARD_653) = 0xFF;
    CALL2(f_088616EC, fighter, 8);
}

/* (fighter): ticked; on a cue the next step and the held opponent's puppet (list 0x19, kind 0, set up by
   0x089426E4): +255 = 5, +347 / +112 cleared, kept as its shot and counted. */
SFA_FUNC(0893E414, move_flag_puppet) {
    gaddr fighter = ARG(0);
    tick(c, fighter);
    if (S8(fighter + F_CUE) == 0) return;
    step_on(fighter);
    gaddr puppet = make_shot(c, fighter, 0x19);
    if (puppet == 0) return;
    ARG(0) = puppet; ARG(1) = fighter; f_089426E4(c);
    *B(puppet + 255) = 5; *B(puppet + 347) = 0; *H(puppet + 112) = 0;
    keep_shot(fighter, puppet);
}

/* (fighter): the +0x53 wait runs down; past it +237 cleared, the next step and +573 by strength;
   ticked. */
SFA_FUNC(0893F02C, move_wait_573) {
    gaddr fighter = ARG(0);
    int8_t left = (int8_t)(S8(fighter + 0x53) - 1);
    *B(fighter + 0x53) = (uint8_t)left;
    if (left < 0) {
        *B(fighter + F_237) = 0; step_on(fighter);
        *B(fighter + F_DASH_573) = (uint8_t)S8(WAIT_573_4528 + by_strength_or_81(c, fighter));
    }
    tick(c, fighter);
}

/* ---- the block's second step -------------------------------------------------------------------- */

void f_0885CA48(Cpu *c);   /* (fighter): the block lands hard */
void f_08882634(Cpu *c); void f_0885CC1C(Cpu *c); void f_0885CD4C(Cpu *c);

#define F_GUARD_556    556           /* s8: the guard left */
#define F_HIT_TAKES    557           /* s8: what the hit takes from it */
#define F_BLOCKS_647   647           /* s8: blocks counted */

/* (fighter): a hit blocked: step 2 facing the opponent, the blocks counted. With less guard than the
   hit takes the block lands hard (0x0885CA48). On the ground (+116 = 1, no wait): within 16 of breaking
   +656 = 0xD and the copy (0x08882634); 0x0885CC1C; then a person blocks as it crouches or stands; the
   computer crouches against the opponent's +310 or a crouching opponent on the ground, else stands, and
   without hit-stop 0x0885CD4C. In the air (+116 = 2, +73 = -1, +543 = 10) move 0x12 and the same
   0x0885CD4C. */
SFA_FUNC(0885C8A8, block_second) {
    gaddr fighter = ARG(0), other = *W(fighter + F_OPPONENT);
    *B(fighter + F_STEP) = 2;
    *B(fighter + F_FACING) = (uint8_t)S8(fighter + F_TOWARDS);
    int32_t guard = S8(fighter + F_GUARD_556);
    int in_air = S8(fighter + F_AIRBORNE) != 0;
    *B(fighter + F_BLOCKS_647) = (uint8_t)(S8(fighter + F_BLOCKS_647) + 1);
    int32_t takes = S8(fighter + F_HIT_TAKES);
    int hard = guard < takes;
    if (in_air) {
        *B(fighter + 116) = 2; *B(fighter + F_AIRBORNE) = 0xFF; *B(fighter + F_543) = 0xA;
        if (hard) { CALL1(f_0885CA48, fighter); return; }
        CALL2(f_08861724, fighter, 0x12);
        if (S8(fighter + 127) == 0) CALL1(f_0885CD4C, fighter);
        return;
    }
    *B(fighter + 116) = 1; *H(fighter + F_TIMER) = 0;
    if (hard) { CALL1(f_0885CA48, fighter); return; }
    if (guard - takes < 17) { *B(fighter + F_GAUGE_656) = 0xD; CALL1(f_08882634, fighter); }
    CALL1(f_0885CC1C, fighter);
    if (S8(fighter + F_IS_CPU) == 0) { CALL2(f_08861724, fighter, S8(fighter + F_DIVE_696) != 0 ? 0xF : 0xC); return; }
    int crouch = S8(other + 310) != 0 || (S8(other + F_AIRBORNE) == 0 && S8(other + F_DIVE_696) != 0);
    *B(fighter + F_DIVE_696) = crouch ? 1 : 0;
    CALL2(f_08861724, fighter, crouch ? 0xF : 0xC);
    if (S8(fighter + 127) == 0) CALL1(f_0885CD4C, fighter);
}

/* ---- an arc that stops, a part's arrival, a pose's table or its timer, jumps by strength ---------- */

#define POSE_7_STEPS   0x08A439E0u   /* a step for each step of pose 7 */
#define FLAG6_JUMPS    0x08A6A4ECu   /* (x, y) by 2 x (strength + +828) */
#define JUMP_4_SPEEDS  0x08A6BAECu   /* x, x slowing, y, fall by strength */

/* (fighter): rises and slides along its facing as it slows; once stopped the next step and animation
   0xE; else ticked. */
SFA_FUNC(089A6894, move_arc_stop_e) {
    gaddr fighter = ARG(0);
    fall_by_speed(fighter);
    uint32_t speed = *W(fighter + F_SPEED_X);
    *W(fighter + F_X) += *B(fighter + F_FACING) == 0 ? 0u - speed : speed;
    uint32_t next = speed + *W(fighter + F_BRAKE_X);
    *W(fighter + F_SPEED_X) = next;
    if ((int32_t)next >= 0) { tick(c, fighter); return; }
    *W(fighter + F_BRAKE_X) = 0; step_on(fighter); *W(fighter + F_SPEED_X) = 0;
    CALL2(f_088616EC, fighter, 0xE);
}

/* (part character): 0x08862004; when 0x088D35D0 gives 1, on the ground, the next step, 0x088D36D0,
   +235 cleared, 0x088D3960 (0, 0), +74 set, ticked and +262 cleared; else ticked while no cue. */
SFA_FUNC(089C15D4, part_arrive_tick) {
    gaddr part = ARG(0);
    CALL1(f_08862004, part);
    if (CALL1(f_088D35D0, part) == 1) {
        *B(part + F_AIRBORNE) = 0; step_on(part);
        CALL1(f_088D36D0, part);
        *B(part + 235) = 0;
        CALL3(f_088D3960, part, 0, 0);
        *B(part + 74) = 1;
        CALL1(f_088D3EC0, part);
        *B(part + F_262) = 0;
    } else if (S8(part + F_CUE) == 0) CALL1(f_088D3EC0, part);
}

/* (fighter): in pose 7 its steps from the pose's table; else the wait, when set, runs down, and at its
   end its side's bit is set in BATTLE + 11; ticked. */
SFA_FUNC(088EDA28, move_mode7_table_or_timer) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_POSE_692) == 7) {
        uint32_t step = *W(POSE_7_STEPS + ((uint32_t)*B(fighter + F_STEP) << 2));
        ARG(1) = step; c->r[6] = POSE_7_STEPS;
        rt_call_indirect(c, step);
        return;
    }
    int32_t wait = S16(fighter + F_TIMER);
    if (wait != 0) {
        *H(fighter + F_TIMER) = (uint16_t)(wait - 1);
        if ((int16_t)(wait - 1) == 0)
            *B(0x092E1228u + 11) = (uint8_t)(S8(0x092E1228u + 11) | (1u << (S8(fighter + F_SIDE) & 31)));
    }
    tick(c, fighter);
}

/* (fighter): on cue 6 a jump: the next step in the air, speeds by 2 x (strength + +828) (x slowing
   0.5, falling 0.375, or 0.5 for the fifth); ticked. */
SFA_FUNC(089276D8, move_flag6_jump) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_CUE) == 6) {
        int32_t strength = S8(fighter + F_STRENGTH);
        uint32_t extra = *W(fighter + 828);
        step_on(fighter);
        *B(fighter + F_AIRBORNE) = 1;
        int32_t i = (int16_t)(((uint32_t)strength + extra) << 1);
        gaddr jump = FLAG6_JUMPS + ((uint32_t)i << 2);
        *W(fighter + F_SPEED_X) = *W(jump); *W(fighter + F_BRAKE_X) = 0xFFFF8000u;
        *W(fighter + F_SPEED_Y) = *W(jump + 4);
        *W(fighter + F_BRAKE_Y) = i == 4 ? 0xFFFF8000u : 0xFFFFA000u;
    }
    tick(c, fighter);
}

/* (fighter): without a cue step 2 in the air (its y fraction cleared) with the speeds by strength (the x
   ones along its facing); ticked. */
SFA_FUNC(0892B52C, move_jump_4speeds) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_CUE) == 0) {
        gaddr jump = JUMP_4_SPEEDS + ((uint32_t)S8(fighter + F_STRENGTH) << 4);
        *B(fighter + F_STEP) = 2; *B(fighter + F_AIRBORNE) = 1; *H(fighter + F_Y) = 0;
        *W(fighter + F_SPEED_Y) = *W(jump + 8); *W(fighter + F_BRAKE_Y) = *W(jump + 12);
        int facing = *B(fighter + F_FACING) != 0;
        *W(fighter + F_SPEED_X) = facing ? *W(jump) : 0u - *W(jump);
        *W(fighter + F_BRAKE_X) = facing ? *W(jump + 4) : 0u - *W(jump + 4);
    }
    tick(c, fighter);
}

/* ---- waits that mark a side, part characters' landings and stances, sinks, slides and leaps ------- */

void f_089612D0(Cpu *c); void f_088D2DBC(Cpu *c); void f_089BD024(Cpu *c); void f_089BD068(Cpu *c);
void f_08917840(Cpu *c); void f_089291C0(Cpu *c); void f_08961428(Cpu *c); void f_0894CAF4(Cpu *c);

#define WAIT_46_573    0x08A4976Cu   /* s8 by strength, +3 with +81 */
#define SPEEDS_AE28    0x08A5AE28u   /* x, x slowing, y, fall by strength */
#define END_JUMP_8     0x08A643A8u   /* x, y, x slowing, fall by strength */
#define CUE_JUMP_5720  0x08A95720u   /* x, x slowing, y, fall by strength */
#define RISE_CANCEL_C  0x08A8582Cu   /* the computer's pattern for the cancel */

/* (fighter): the +0x52 wait runs down; past it the next step and its side's bit set in BATTLE + 11;
   then the cue's shot (0x089612D0). */
SFA_FUNC(08961268, move_wait_side_projectile) {
    gaddr fighter = ARG(0);
    int8_t left = (int8_t)(S8(fighter + 0x52) - 1);
    *B(fighter + 0x52) = (uint8_t)left;
    if (left < 0) {
        step_on(fighter);
        *B(0x092E1228u + 11) = (uint8_t)((uint32_t)S8(0x092E1228u + 11) | (1u << (S8(fighter + F_SIDE) & 31)));
    }
    f_089612D0(c);
}

/* (part character): ticked and 0x08862004; when 0x088D35D0 gives 1 on the ground, the next step,
   animation 0x23, cue 0x22, 0x088D36D0 and 0x088D3960 (0, 0). */
SFA_FUNC(089BC684, part_air_teleport_b) {
    gaddr part = ARG(0);
    CALL1(f_088D3EC0, part);
    CALL1(f_08862004, part);
    if (CALL1(f_088D35D0, part) != 1) return;
    *B(part + F_AIRBORNE) = 0; step_on(part);
    CALL2(f_088616EC, part, 0x23);
    CALL1(f_088D2DBC, part);
    CALL1(f_088D36D0, part);
    ARG(0) = part; ARG(1) = 0; ARG(2) = 0; f_088D3960(c);
}

/* (part character): once the animation ends back to its stance (+832 / +73 / +78 set, 0x089BD024,
   0x089BD068, +492 / +493 / +262 cleared); else a cue runs 0x088D31AC and it ticks. */
SFA_FUNC(089BD154, part_end_stance) {
    gaddr part = ARG(0);
    if (S8(part + F_ANIM_ENDED) < 0) {
        *W(part + 832) = 1; *B(part + F_AIRBORNE) = 1;
        CALL1(f_089BD024, part);
        *B(part + 78) = 1;
        CALL1(f_089BD068, part);
        *B(part + 493) = 0; *B(part + 492) = 0; *B(part + F_262) = 0;
        return;
    }
    if (S8(part + F_CUE) != 0) CALL1(f_088D31AC, part);
    CALL1(f_088D3EC0, part);
}

/* (part character): standing once the animation ends; else its timed recovery, ticking the part. */
SFA_FUNC(089C7A34, part_recover_timer_c) {
    gaddr part = ARG(0);
    if (S8(part + F_ANIM_ENDED) < 0) { CALL1(f_0886469C, part); return; }
    int32_t wait = S16(part + F_TIMER);
    if (wait == 0) CALL1(f_0886DB2C, part);
    else {
        *H(part + F_TIMER) = (uint16_t)(wait - 1);
        if ((int16_t)(wait - 1) == 0) { CALL1(f_0886DB2C, part); *B(part + F_262) = 0; }
    }
    CALL1(f_088D3EC0, part);
}

/* (fighter): sinking 1/8 a frame and ticked; once the animation ends +820 counts down, and at 0 the next
   step into animation 0x20 + strength instead. */
SFA_FUNC(088F043C, move_sink_count_20) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_ANIM_ENDED) < 0) {
        uint32_t left = *W(fighter + 820) - 1;
        *W(fighter + 820) = left;
        if (left == 0) { step_on(fighter); CALL2(f_088616EC, fighter, (uint32_t)(S8(fighter + F_STRENGTH) + 0x20) & 0xFFFF); return; }
    }
    *W(fighter + F_Y) = *W(fighter + F_Y) - 0x2000;
    tick(c, fighter);
}

/* (fighter): flies; once falling step 2, its mark strength + 1 and animation 0xA + strength; else
   ticked. */
SFA_FUNC(088F3AA0, move_fly_then_a) {
    gaddr fighter = ARG(0);
    *W(fighter + F_X) += *W(fighter + F_SPEED_X);
    fall_by_speed(fighter);
    if ((int32_t)*W(fighter + F_SPEED_Y) >= 0) { tick(c, fighter); return; }
    *B(fighter + F_STEP) = 2;
    *B(fighter + F_MARK) = (uint8_t)(S8(fighter + F_STRENGTH) + 1);
    CALL2(f_088616EC, fighter, (uint32_t)(S8(fighter + F_STRENGTH) + 0xA) & 0xFFFF);
}

/* (fighter): the wait runs down; past it step 3, +237 cleared, +573 by strength (the fourth with +81)
   and animation 0x46 + strength; else ticked. */
SFA_FUNC(088F8F68, move_wait_then_46) {
    gaddr fighter = ARG(0);
    int16_t left = (int16_t)(S16(fighter + F_TIMER) - 1);
    *H(fighter + F_TIMER) = (uint16_t)left;
    if (left >= 0) { tick(c, fighter); return; }
    *B(fighter + F_STEP) = 3; *B(fighter + F_237) = 0;
    int32_t strength = S8(fighter + F_STRENGTH);
    *B(fighter + F_DASH_573) = (uint8_t)S8(WAIT_46_573 + (S8(fighter + 81) == 0 ? (uint32_t)strength : 3));
    CALL2(f_088616EC, fighter, (uint32_t)(strength + 0x46) & 0xFFFF);
}

/* (fighter): the first time it starts falling (no wait yet) a wait of 1, hit-stop 10, no y speed and a
   fall of -0.375, and an opponent in state 1 / 1 is lifted 3.0; ticked unless still rising on that first
   check. */
SFA_FUNC(0890AA58, move_bounce_lift) {
    gaddr fighter = ARG(0);
    if (S16(fighter + F_TIMER) == 0) {
        if ((int32_t)*W(fighter + F_SPEED_Y) >= 0) return;
        *H(fighter + F_TIMER) = 1; *B(fighter + 127) = 0xA; *W(fighter + F_SPEED_Y) = 0;
        gaddr other = *W(fighter + F_OPPONENT);
        *W(fighter + F_BRAKE_Y) = 0xFFFFA000u;
        if ((((uint32_t)*B(other + 4) << 8) | *B(other + 5)) == 0x101) *W(other + F_SPEED_Y) = *W(other + F_SPEED_Y) + 0x30000;
    }
    tick(c, fighter);
}

/* (fighter): ticked; unless the cue is negative the next step in the air with the speeds by
   strength. */
SFA_FUNC(08911620, move_tick_flag_speeds_c) {
    gaddr fighter = ARG(0);
    tick(c, fighter);
    if (S8(fighter + F_CUE) & 0x80) return;
    gaddr speeds = SPEEDS_AE28 + ((uint32_t)S8(fighter + F_STRENGTH) << 4);
    step_on(fighter);
    *B(fighter + F_AIRBORNE) = 1;
    *W(fighter + F_SPEED_X) = *W(speeds); *W(fighter + F_BRAKE_X) = *W(speeds + 4);
    *W(fighter + F_SPEED_Y) = *W(speeds + 8); *W(fighter + F_BRAKE_Y) = *W(speeds + 12);
}

/* (fighter): its mark's +8 counts down (+262 cleared as it passes 0); it slides along its facing as it
   slows, the next step once stopped; then 0x08917840. */
SFA_FUNC(089156A8, move_slide_mark8) {
    gaddr fighter = ARG(0);
    int32_t left = S8(fighter + F_MARK + 8);
    *B(fighter + F_MARK + 8) = (uint8_t)(left - 1);
    uint32_t speed = *W(fighter + F_SPEED_X);
    if (left == 0) *B(fighter + F_262) = 0;
    *W(fighter + F_X) += *B(fighter + F_FACING) != 0 ? speed : 0u - speed;
    uint32_t next = speed + *W(fighter + F_BRAKE_X);
    *W(fighter + F_SPEED_X) = next;
    if ((int32_t)next < 0) step_on(fighter);
    CALL1(f_08917840, fighter);
}

/* (fighter): once going back the next step, stopped; else 0x089291C0 and it slides along its facing as
   it slows; ticked. */
SFA_FUNC(089267A8, move_slide_until_stop) {
    gaddr fighter = ARG(0);
    if ((int32_t)*W(fighter + F_SPEED_X) < 0) {
        *W(fighter + F_BRAKE_X) = 0; step_on(fighter); *W(fighter + F_SPEED_X) = 0;
    } else {
        CALL1(f_089291C0, fighter);
        uint32_t speed = *W(fighter + F_SPEED_X);
        *W(fighter + F_X) += *B(fighter + F_FACING) != 0 ? speed : 0u - speed;
        *W(fighter + F_SPEED_X) = speed + *W(fighter + F_BRAKE_X);
    }
    tick(c, fighter);
}

/* (fighter): on a cue the next step (no wait) and two effects of list 0x2A tied to it: kind 1 108 up,
   kind 0 where it stands; then 0x08917840. */
SFA_FUNC(089154E8, move_flag_effect_pair) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_CUE) != 0) {
        *H(fighter + F_TIMER) = 0; step_on(fighter);
        ARG(0) = 0x2A; ARG(1) = 1; f_08822EAC(c);
        gaddr high = c->r[2];
        if (high != 0) {
            *W(high + 88) = fighter;
            *H(high + F_X + 2) = (uint16_t)S16(fighter + F_X + 2);
            *H(high + F_Y + 2) = (uint16_t)(S16(fighter + F_Y + 2) + 0x6C);
            ARG(0) = 0x2A; ARG(1) = 0; f_08822EAC(c);
            gaddr low = c->r[2];
            if (low != 0) {
                *W(low + 88) = fighter;
                *H(low + F_X + 2) = (uint16_t)S16(fighter + F_X + 2);
                *H(low + F_Y + 2) = (uint16_t)S16(fighter + F_Y + 2);
            }
        }
    }
    CALL1(f_08917840, fighter);
}

/* (fighter): once the animation ends the next step with the speeds by strength (the x ones along its
   facing) and animation 8; else ticked. */
SFA_FUNC(08919990, move_end_jump_8) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_ANIM_ENDED) >= 0) { tick(c, fighter); return; }
    step_on(fighter);
    gaddr jump = END_JUMP_8 + ((uint32_t)S8(fighter + F_STRENGTH) << 4);
    *W(fighter + F_SPEED_Y) = *W(jump + 4); *W(fighter + F_BRAKE_Y) = *W(jump + 12);
    int facing = *B(fighter + F_FACING) != 0;
    *W(fighter + F_SPEED_X) = facing ? *W(jump) : 0u - *W(jump);
    *W(fighter + F_BRAKE_X) = facing ? *W(jump + 8) : 0u - *W(jump + 8);
    CALL2(f_088616EC, fighter, 8);
}

/* (fighter): it falls; down, the next step at the floor (+235 cleared), the landing's sound and
   ticked; in the air ticked while no cue. */
SFA_FUNC(089317A4, move_fall_land_cue_c) {
    gaddr fighter = ARG(0);
    fall_by_speed(fighter);
    if (above_floor(fighter)) { if (S8(fighter + F_CUE) == 0) tick(c, fighter); return; }
    step_on(fighter);
    *B(fighter + 235) = 0;
    on_floor(fighter);
    CALL1(f_0887C614, fighter);
    tick(c, fighter);
}

/* (fighter): once the animation ends a leap (the next step in the air, y 6.5 falling -0.28) at (384 -
   the distance to the opponent) / 32 along its facing, animation 0x28; else ticked. */
SFA_FUNC(08936020, move_end_leap_by_gap) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_ANIM_ENDED) >= 0) { tick(c, fighter); return; }
    step_on(fighter);
    *B(fighter + F_AIRBORNE) = 1;
    *W(fighter + F_SPEED_Y) = 0x68000; *W(fighter + F_BRAKE_Y) = 0xFFFFB800u;
    uint32_t gap = *W(*W(fighter + F_OPPONENT) + F_X) - *W(fighter + F_X);
    if ((int32_t)gap >= 0) gap = 0u - gap;
    gap += 0x1800000u;
    if (*B(fighter + F_FACING) != 0) gap = 0u - gap;
    *W(fighter + F_SPEED_X) = (uint32_t)((int32_t)gap >> 5);
    *W(fighter + F_BRAKE_X) = 0;
    CALL2(f_088616EC, fighter, 0x28);
}

/* (fighter): by hand at strength 1 holding back a jump (step 2, 10.0 along its facing slowing 1/16,
   y 4.5 falling -0.375) into move 0x21; else 0x08942A68. */
SFA_FUNC(089429CC, move_pick_jump_21) {
    gaddr fighter = ARG(0);
    if (!(S8(fighter + F_CHOICE) == 1 && S8(fighter + F_STRENGTH) == 1 && (*H(fighter + F_STICK_290) & 2))) { f_08942A68(c); return; }
    *B(fighter + F_STEP) = 2;
    *W(fighter + F_SPEED_Y) = 0x48000; *W(fighter + F_BRAKE_Y) = 0xFFFFA000u;
    int facing = *B(fighter + F_FACING) != 0;
    *W(fighter + F_SPEED_X) = facing ? 0xA0000u : 0xFFF60000u;
    *W(fighter + F_BRAKE_X) = facing ? 0xFFFFF000u : 0x1000u;
    CALL2(f_08861674, fighter, 0x21);
}

/* (fighter): with a hit-stop the next step into a slow hop (x 0.75, y 1.5625 falling 1/16, a wait of 48,
   +820 = 1); then once 0x0894CAF4 says so step 5 falling -0.375 into animation 0x2E; else ticked. */
SFA_FUNC(0894A014, move_hop_then_2e) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_HIT_STOPPED) != 0) {
        step_on(fighter);
        *W(fighter + F_SPEED_X) = 0xC000; *W(fighter + F_SPEED_Y) = 0x19000;
        *W(fighter + F_BRAKE_X) = 0; *W(fighter + F_BRAKE_Y) = 0xFFFFF000u;
        *H(fighter + F_TIMER) = 0x30; *W(fighter + 820) = 1;
    }
    if (CALL1(f_0894CAF4, fighter) == 0) { tick(c, fighter); return; }
    *B(fighter + F_STEP) = 5; *W(fighter + F_BRAKE_Y) = 0xFFFFA000u;
    CALL2(f_088616EC, fighter, 0x2E);
}

/* (fighter): 0x08961428; rising under 1.0 a frame the next step falling -1/32, +234 set, no wait; else
   the cancel marked (+74) for the computer by its pattern, for a person on any press; ticked. */
SFA_FUNC(0895EE54, move_rise_cancel_mark) {
    gaddr fighter = ARG(0);
    CALL1(f_08961428, fighter);
    if ((int32_t)*W(fighter + F_SPEED_Y) < 0x10000) {
        step_on(fighter);
        *W(fighter + F_BRAKE_Y) = 0xFFFFF800u; *B(fighter + 234) = 1; *H(fighter + F_TIMER) = 0;
    } else if (S8(fighter + F_IS_CPU) != 0) {
        if (CALL2(f_08877258, fighter, RISE_CANCEL_C) != 0) *B(fighter + 74) = 1;
    } else if (*H(fighter + F_PRESSED_760) & 0x3FF) *B(fighter + 74) = 1;
    tick(c, fighter);
}

/* (fighter): ticked; a cue jumps: the next step in the air with the speeds by strength (x ones along its
   facing). */
SFA_FUNC(0898B20C, move_tick_flag_jump7) {
    gaddr fighter = ARG(0);
    tick(c, fighter);
    if (S8(fighter + F_CUE) == 0) return;
    step_on(fighter);
    gaddr jump = CUE_JUMP_5720 + ((uint32_t)S8(fighter + F_STRENGTH) << 4);
    *B(fighter + F_AIRBORNE) = 1;
    int facing = *B(fighter + F_FACING) != 0;
    *W(fighter + F_SPEED_X) = facing ? *W(jump) : 0u - *W(jump);
    *W(fighter + F_BRAKE_X) = facing ? *W(jump + 4) : 0u - *W(jump + 4);
    *W(fighter + F_SPEED_Y) = *W(jump + 8); *W(fighter + F_BRAKE_Y) = *W(jump + 12);
}

/* ---- a creep into the guard dash, bounces, creeps that land, releases, a rise with a one-off ------ */

void f_08964DFC(Cpu *c); void f_08908BD8(Cpu *c); void f_08908B7C(Cpu *c); void f_08961448(Cpu *c);
void f_0890CC44(Cpu *c); void f_0899FC90(Cpu *c); void f_089A25A0(Cpu *c); void f_089A26D8(Cpu *c);

#define RELEASE_BUTTONS 0x08A92630u  /* u16 by strength: the button held */
#define FALL_3_SPEEDS  0x08A9BFB0u   /* x, y, x slowing, fall by strength */

SFA_FUNC(08964DB4, move_creep_then_guard_dash) { creep_then_dash(c, f_08964DFC); }

/* (fighter): 0x08908BD8 (going down, the fall grows by its mark's +4); above the floor 0x08908B7C;
   down, the next step on the floor, a second hop (x 7.0, y 3.0 falling -0.375, the mark's +4 = -0.1875)
   and the landing's sound. */
SFA_FUNC(089073D4, move_bounce_hop) {
    gaddr fighter = ARG(0);
    if ((int32_t)CALL1(f_08908BD8, fighter) < 0) *W(fighter + F_BRAKE_Y) = *W(fighter + F_BRAKE_Y) + *W(fighter + F_MARK + 4);
    if (above_floor(fighter)) { CALL1(f_08908B7C, fighter); return; }
    step_on(fighter);
    on_floor(fighter);
    *W(fighter + F_SPEED_X) = 0x70000; *W(fighter + F_BRAKE_X) = 0;
    *W(fighter + F_SPEED_Y) = 0x30000; *W(fighter + F_BRAKE_Y) = 0xFFFFA000u;
    *W(fighter + F_MARK + 4) = 0xFFFFD000u;
    CALL1(f_0887C614, fighter);
}

/* (fighter): ticked while no cue; when 0x08961448 is negative at the floor, the next step there with no
   speeds, 24 along its facing, the landing's sound, +74 set and ticked. */
SFA_FUNC(0895D9A4, move_creep_land_cue) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_CUE) == 0) tick(c, fighter);
    if (!((int32_t)CALL1(f_08961448, fighter) < 0 && !above_floor(fighter))) return;
    on_floor(fighter);
    step_on(fighter);
    *W(fighter + F_SPEED_X) = 0; *W(fighter + F_SPEED_Y) = 0; *W(fighter + F_BRAKE_X) = 0; *W(fighter + F_BRAKE_Y) = 0;
    int32_t x = S16(fighter + F_X + 2);
    *H(fighter + F_X + 2) = (uint16_t)(*B(fighter + F_FACING) != 0 ? x + 0x18 : x - 0x18);
    CALL1(f_0887C614, fighter);
    *B(fighter + 74) = 1;
    tick(c, fighter);
}

/* (fighter): ticked; on each cue (taken), let go of the strength's button or with the wait run out, the
   next step into animation 0x2D + strength. */
SFA_FUNC(0897D088, move_hold_release_2d) {
    gaddr fighter = ARG(0);
    tick(c, fighter);
    if (S8(fighter + F_CUE) == 0) return;
    int32_t strength = S8(fighter + F_STRENGTH);
    *B(fighter + F_CUE) = 0;
    int release = (*H(fighter + F_HELD_752) & *H(RELEASE_BUTTONS + (uint32_t)(strength * 2))) == 0;
    if (!release) {
        int16_t left = (int16_t)(S16(fighter + F_TIMER) - 1);
        *H(fighter + F_TIMER) = (uint16_t)left;
        release = left == 0;
    }
    if (release) { step_on(fighter); CALL2(f_088616EC, fighter, (uint32_t)(strength + 0x2D) & 0xFFFF); }
}

/* (fighter): ticked on a cue; else it flies, and down the next step on the floor (+262 cleared), the
   landing's sound and animation 0xE; else ticked. */
SFA_FUNC(088FDCF8, move_fly_land_e) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_CUE) != 0) { tick(c, fighter); return; }
    *B(fighter + F_AIRBORNE) = 1;
    uint32_t speed = *W(fighter + F_SPEED_Y);
    *W(fighter + F_Y) += speed;
    *W(fighter + F_X) += *W(fighter + F_SPEED_X);
    *W(fighter + F_SPEED_Y) = speed + *W(fighter + F_BRAKE_Y);
    if (above_floor(fighter)) { tick(c, fighter); return; }
    *H(fighter + F_Y + 2) = (uint16_t)S16(fighter + F_FLOOR);
    step_on(fighter);
    *B(fighter + F_AIRBORNE) = 0; *B(fighter + F_262) = 0;
    CALL1(f_0887C614, fighter);
    CALL2(f_088616EC, fighter, 0xE);
}

/* (fighter): 0x0890CC44; rising under 2.0 a frame the first time (its mark's +8) animation 0xF; rising
   0x0890CC04 and ticked; falling the next step with x 1.5, y -8.0, voice 0x207 and animation 7. */
SFA_FUNC(0890A4A4, move_rise_once_f) {
    gaddr fighter = ARG(0);
    CALL1(f_0890CC44, fighter);
    int32_t rise = (int32_t)*W(fighter + F_SPEED_Y);
    if (rise < 0x20000 && S8(fighter + F_MARK + 8) == 0) { *B(fighter + F_MARK + 8) = 1; CALL2(f_088616EC, fighter, 0xF); return; }
    if (rise >= 0) { CALL1(f_0890CC04, fighter); tick(c, fighter); return; }
    step_on(fighter);
    *W(fighter + F_SPEED_X) = 0x18000; *W(fighter + F_SPEED_Y) = 0xFFF80000u;
    CALL3(f_0887C408, fighter, (uint32_t)(int32_t)S8(fighter + F_SIDE), 0x207);
    CALL2(f_088616EC, fighter, 7);
}

/* (fighter): a cue (taken) at strength 1 or 2 runs 0x089A25A0 and 0x089A26D8; 0x0899FC90; falling the
   next step with the speeds by strength into animation 3 + strength; else ticked. */
SFA_FUNC(0899FA90, move_flag_fall_3) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_CUE) != 0) {
        *B(fighter + F_CUE) = 0;
        if (S8(fighter + F_STRENGTH) != 0) { CALL1(f_089A25A0, fighter); CALL1(f_089A26D8, fighter); }
    }
    CALL1(f_0899FC90, fighter);
    if ((int32_t)*W(fighter + F_SPEED_Y) >= 0) { tick(c, fighter); return; }
    step_on(fighter);
    int32_t strength = S8(fighter + F_STRENGTH);
    gaddr speeds = FALL_3_SPEEDS + ((uint32_t)strength << 4);
    *W(fighter + F_SPEED_X) = *W(speeds); *W(fighter + F_SPEED_Y) = *W(speeds + 4);
    *W(fighter + F_BRAKE_X) = *W(speeds + 8); *W(fighter + F_BRAKE_Y) = *W(speeds + 12);
    CALL2(f_088616EC, fighter, (uint32_t)(strength + 3) & 0xFFFF);
}

/* ---- a chain's wait, rises that land, a knock-down by weight, drifts, shifts, a fall's effect ------ */

void f_089178BC(Cpu *c); void f_0885C374(Cpu *c); void f_088FF65C(Cpu *c);
void f_08921850(Cpu *c); void f_08921940(Cpu *c); void f_08930930(Cpu *c); void f_088FE670(Cpu *c);

#define HOP2_X         0x08A9E8A4u   /* by strength */
#define LANDINGS_BY_WEIGHT 0x08A191E0u  /* u8 by weight (+655) */
#define F_WEIGHT       655           /* s8: from 16 a full landing */
#define TICK_573_DBD0  0x08A6DBD0u   /* s16 by strength (or 0x0886E294's answer with +81) */
#define SHOT_D_HITS    0x08A6DB12u   /* s16 by strength */
#define RISE_WAITS     0x08A192E8u   /* s16, sixteen to pick from */

/* (fighter): the wait runs down; past it the chain's next hit (0x089178BC). */
SFA_FUNC(089161C4, move_chain_wait) {
    gaddr fighter = ARG(0);
    int16_t left = (int16_t)(S16(fighter + F_TIMER) - 1);
    *H(fighter + F_TIMER) = (uint16_t)left;
    if (left < 0) f_089178BC(c);
}

/* (fighter): ticked while no cue; 0x08993064; down, the next step on the floor into animation 0x4A +
   strength. */
SFA_FUNC(089900D4, move_tick_land_4a_b) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_CUE) == 0) tick(c, fighter);
    CALL1(f_08993064, fighter);
    if (above_floor(fighter)) return;
    step_on(fighter);
    *W(fighter + F_Y) = (uint32_t)S16(fighter + F_FLOOR) << 16;
    *B(fighter + F_AIRBORNE) = 0;
    CALL2(f_088616EC, fighter, (uint32_t)(S8(fighter + F_STRENGTH) + 0x4A) & 0xFFFF);
}

/* (fighter): once 0x08862004 lands it the next step on the floor with +74 set, +262 cleared and the
   landing's sound; a cue (taken) sets the fall to -0.375; ticked. */
SFA_FUNC(089A42D0, move_rise_land_cue_tick) {
    gaddr fighter = ARG(0);
    if (CALL1(f_08862004, fighter) != 0) {
        step_on(fighter); *B(fighter + 74) = 1;
        *W(fighter + F_Y) = (uint32_t)S16(fighter + F_FLOOR) << 16;
        *B(fighter + F_AIRBORNE) = 0; *B(fighter + F_262) = 0;
        CALL1(f_0887C614, fighter);
    }
    if (S8(fighter + F_CUE) != 0) { *B(fighter + F_CUE) = 0; *W(fighter + F_BRAKE_Y) = 0xFFFFA000u; }
    tick(c, fighter);
}

/* (fighter): without a cue the next step into a hop (y 2.0 falling -0.25, x by strength along its
   facing); ticked. */
SFA_FUNC(089A7BE8, move_tick_77_hop2) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_CUE) == 0) {
        step_on(fighter); *B(fighter + F_AIRBORNE) = 1;
        *W(fighter + F_BRAKE_Y) = 0xFFFFC000u; *W(fighter + F_BRAKE_X) = 0; *W(fighter + F_SPEED_Y) = 0x20000;
        uint32_t speed = *W(HOP2_X + ((uint32_t)S8(fighter + F_STRENGTH) << 2));
        *W(fighter + F_SPEED_X) = *B(fighter + F_FACING) == 0 ? 0u - speed : speed;
    }
    tick(c, fighter);
}

/* (fighter): once 0x08862004 lands it the next step on the floor into animation 0x1A + 2 x strength;
   else ticked unless the cue is negative. */
SFA_FUNC(089A7C60, move_rise_land_1a) {
    gaddr fighter = ARG(0);
    if (CALL1(f_08862004, fighter) == 0) { if (S8(fighter + F_CUE) >= 0) tick(c, fighter); return; }
    int32_t strength = S8(fighter + F_STRENGTH);
    step_on(fighter);
    on_floor(fighter);
    CALL2(f_088616EC, fighter, (uint32_t)((strength << 1) + 0x1A) & 0xFFFF);
}

/* (fighter): knocked down (+116 = 4, +631 cleared, +73 = -1, +125 counted): from weight 16 the full
   landing (0x0885C374); lighter, kept at the floor and the move for its weight. */
SFA_FUNC(0885C514, move_knockdown_weight) {
    gaddr fighter = ARG(0);
    int32_t landings = S8(fighter + F_LANDINGS);
    *B(fighter + 116) = 4; *B(fighter + 631) = 0; *B(fighter + F_AIRBORNE) = 0xFF;
    int32_t weight = S8(fighter + F_WEIGHT);
    *B(fighter + F_LANDINGS) = (uint8_t)(landings + 1);
    if (weight >= 16) { CALL1(f_0885C374, fighter); return; }
    if (S16(fighter + F_Y + 2) < S16(fighter + F_FLOOR)) *H(fighter + F_Y + 2) = (uint16_t)S16(fighter + F_FLOOR);
    CALL2(f_08861724, fighter, *B(LANDINGS_BY_WEIGHT + (uint32_t)weight));
}

/* (fighter): standing once the animation ends; else its timed recovery and ticked. */
static void timed_recovery_tick(Cpu *c) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_ANIM_ENDED) < 0) { CALL1(f_0886469C, fighter); return; }
    int32_t wait = S16(fighter + F_TIMER);
    if (wait == 0) CALL1(f_0886DB2C, fighter);
    else {
        *H(fighter + F_TIMER) = (uint16_t)(wait - 1);
        if ((int16_t)(wait - 1) == 0) { *B(fighter + F_262) = 0; CALL1(f_0886DB2C, fighter); }
    }
    tick(c, fighter);
}
SFA_FUNC(088EF90C, move_recover_timer) { timed_recovery_tick(c); }
SFA_FUNC(089309AC, move_recover_timer_b) { timed_recovery_tick(c); }

/* (fighter): 0x088FF65C; once falling the next step drifting 1.0 along its facing, falling -1.0, into
   animation 0x2E; else ticked. */
SFA_FUNC(088FF4A0, move_fall_drift_2e) {
    gaddr fighter = ARG(0);
    CALL1(f_088FF65C, fighter);
    if ((int32_t)*W(fighter + F_SPEED_Y) >= 0) { tick(c, fighter); return; }
    *W(fighter + F_SPEED_Y) = 0; step_on(fighter); *W(fighter + F_BRAKE_X) = 0;
    *W(fighter + F_BRAKE_Y) = 0xFFFF0000u;
    *W(fighter + F_SPEED_X) = *B(fighter + F_FACING) != 0 ? 0x10000u : 0xFFFF0000u;
    CALL2(f_088616EC, fighter, 0x2E);
}

/* (fighter): the wait counts down, ticked, 0x0891DE70; a negative cue (taken) steps on; any cue's low
   seven bits (taken) move it that far along its facing. */
SFA_FUNC(0891B7FC, move_tick_flag_shift) {
    gaddr fighter = ARG(0);
    *H(fighter + F_TIMER) = (uint16_t)(S16(fighter + F_TIMER) - 1);
    tick(c, fighter);
    CALL1(f_0891DE70, fighter);
    int32_t cue = S8(fighter + F_CUE);
    if (cue < 0) { *B(fighter + F_CUE) = 0; step_on(fighter); }
    if (cue & 0x7F) {
        int32_t by = *B(fighter + F_FACING) == 0 ? -cue : cue;
        *B(fighter + F_CUE) = 0;
        *H(fighter + F_X + 2) = (uint16_t)(S16(fighter + F_X + 2) + by);
    }
}

/* (fighter): falls; within 32 of the floor the next part and an effect (0x1E / 0) tied to it; ticked. */
SFA_FUNC(0891FA10, move_fall_effect_1e) {
    gaddr fighter = ARG(0);
    *W(fighter + F_Y) += *W(fighter + F_SPEED_Y);
    if ((uint16_t)(S16(fighter + F_Y + 2) - 0x20) < (uint16_t)S16(fighter + F_FLOOR)) {
        *B(fighter + F_PART) = (uint8_t)(*B(fighter + F_PART) + 1);
        ARG(0) = 0x1E; ARG(1) = 0; f_08822EAC(c);
        if (c->r[2] != 0) *W(c->r[2] + 88) = fighter;
    }
    tick(c, fighter);
}

/* (fighter): 0x08921850; when it says so 0x08921940; else with a hit-stop the next step, the opponent's
   hit-stop 16 and animation 0xC; else ticked. */
SFA_FUNC(08921498, move_check_123_c) {
    gaddr fighter = ARG(0);
    if (CALL1(f_08921850, fighter) != 0) { CALL1(f_08921940, fighter); return; }
    if (S8(fighter + F_HIT_STOPPED) == 0) { tick(c, fighter); return; }
    step_on(fighter);
    *B(*W(fighter + F_OPPONENT) + 127) = 0x10;
    CALL2(f_088616EC, fighter, 0xC);
}

/* (fighter): ticked; without a cue +237 cleared, the next step, +573 by strength and 3.0 along. */
SFA_FUNC(08931974, move_tick_573_q) {
    gaddr fighter = ARG(0);
    tick(c, fighter);
    if (S8(fighter + F_CUE) != 0) return;
    *B(fighter + F_237) = 0; step_on(fighter);
    uint32_t i = by_strength_or_81(c, fighter);
    *B(fighter + F_DASH_573) = (uint8_t)S16(TICK_573_DBD0 + i * 2);
    *W(fighter + F_SPEED_X) = 0x30000; *W(fighter + F_BRAKE_X) = 0;
}

/* (fighter): a cue jumps (the next step in the air, 5.0 back from its facing slowing 0.09, y 4.5
   falling -0.3125); ticked. */
SFA_FUNC(089387E4, move_tick_flag_jump4) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_CUE) != 0) {
        step_on(fighter);
        *B(fighter + F_AIRBORNE) = 1;
        if (*B(fighter + F_FACING) == 0) { *W(fighter + F_SPEED_X) = 0x50000; *W(fighter + F_BRAKE_X) = 0xFFFFE800u; }
        else { *W(fighter + F_SPEED_X) = 0xFFFB0000u; *W(fighter + F_BRAKE_X) = 0x1800; }
        *W(fighter + F_SPEED_Y) = 0x48000; *W(fighter + F_BRAKE_Y) = 0xFFFFB000u;
    }
    tick(c, fighter);
}

/* ---- a shot pair with a voice, the down step's end, a jump into 0x22 -------------------------------- */

/* The voice for its side. */
static void voice(Cpu *c, gaddr fighter, uint32_t n) { CALL3(f_0887C408, fighter, (uint32_t)(int32_t)S8(fighter + F_SIDE), n); }

/* (fighter): ticked; on a cue the next step, a wait of 5, voice 0x220 (0x221 at strength 1 or 2) and a
   shot of list 0xD set up by 0x08930930 with its hit by strength, +311 = 2, +312 = 8; with the meter
   ready a second, its +280 the meter's level. */
SFA_FUNC(089307E4, move_flag_projectiles_d) {
    gaddr fighter = ARG(0);
    tick(c, fighter);
    if (S8(fighter + F_CUE) == 0) return;
    step_on(fighter);
    *H(fighter + F_TIMER) = 5;
    voice(c, fighter, S8(fighter + F_STRENGTH) == 0 ? 0x220 : 0x221);
    gaddr shot = make_shot(c, fighter, 0xD);
    if (shot == 0) return;
    ARG(0) = fighter; ARG(1) = shot; f_08930930(c);
    *B(shot + 260) = (uint8_t)S16(SHOT_D_HITS + (uint32_t)(S8(fighter + F_STRENGTH) * 2));
    *B(shot + 311) = 2; *B(shot + 312) = 8;
    if (!second_shot_ready(fighter)) return;
    gaddr second = make_shot(c, fighter, 0xD);
    if (second == 0) return;
    ARG(0) = fighter; ARG(1) = second; f_08930930(c);
    *B(second + 280) = (uint8_t)S16(fighter + F_SHOT_LEVEL);
    *B(second + 311) = 2;
    *B(second + 260) = (uint8_t)S16(SHOT_D_HITS + (uint32_t)(S8(fighter + F_STRENGTH) * 2));
    *B(second + 312) = 8;
}

/* (fighter): down; once the animation ends: with +702 a roll to recover (+116 = 6, its hit and hold
   marks cleared, +701 five more unless +810 is 8 and 16 more with +308, voice 0x204 + +414; character
   0x24 gets up at once with voice 0x2E, the others rise after a random wait with move 0x1A); without it
   up again (state 1 / 1 / 2 / 0, marks cleared). Ticked before. */
SFA_FUNC(0885DE60, fighter_down_end) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_ANIM_ENDED) >= 0) { tick(c, fighter); return; }
    if (S8(fighter + 702) != 0) {
        *B(fighter + 116) = 6; *B(fighter + F_STEP) = 0;
        static const uint16_t cleared[] = { 595, 588, 770, 592, 270, 696, 625, 624, 702, 700, 699 };
        for (unsigned i = 0; i < sizeof cleared / sizeof cleared[0]; i++) *B(fighter + cleared[i]) = 0;
        if (S8(fighter + 810) != 8) *B(fighter + 701) = (uint8_t)(*B(fighter + 701) + 5);
        if (S8(fighter + 308) != 0) *B(fighter + 701) = (uint8_t)(*B(fighter + 701) + 0x10);
        voice(c, fighter, (uint32_t)(S8(fighter + 414) + 0x204));
        if (S8(fighter + F_CHARACTER_338) != 0x24) {
            ARG(0) = fighter; f_08821368(c);
            *H(fighter + F_TIMER) = (uint16_t)S16(RISE_WAITS + ((c->r[2] & 0xF) << 1));
            CALL2(f_08861724, fighter, 0x1A);
            return;
        }
        voice(c, fighter, 0x2E);
    }
    *B(fighter + 4) = 1; *B(fighter + 5) = 1; *B(fighter + F_PART) = 2; *B(fighter + F_STEP) = 0;
    static const uint16_t marks[] = { 696, 770, 592, 270, 539, 541, 698 };
    for (unsigned i = 0; i < sizeof marks / sizeof marks[0]; i++) *B(fighter + marks[i]) = 0;
}

/* (fighter): below strength 2 a fall in the air (0x088FE670) that lands at the floor, ticked on a cue;
   at strength 1 and 2 ticked, and once the animation ends a hop (the next step, 12.0 slowing 0.5, y 9.0
   falling -0.375) into animation 0x21, else 0x088FE670 while no cue. Landing: the landing's sound, step
   6 and animation 0x22 + strength. */
SFA_FUNC(088FE41C, move_jump_land_22_b) {
    gaddr fighter = ARG(0);
    int land = 0;
    if (S8(fighter + F_STRENGTH) < 2) {
        if (S8(fighter + F_CUE) != 0) { tick(c, fighter); return; }
        *B(fighter + F_AIRBORNE) = 1;
        CALL1(f_088FE670, fighter);
        fall_by_speed(fighter);
        if (above_floor(fighter)) { tick(c, fighter); return; }
        *H(fighter + F_Y + 2) = (uint16_t)S16(fighter + F_FLOOR); *B(fighter + F_AIRBORNE) = 0;
        land = 1;
    } else {
        tick(c, fighter);
        if (S8(fighter + F_ANIM_ENDED) < 0) {
            if (S8(fighter + F_STRENGTH) == 0) land = 1;
            else {
                step_on(fighter);
                *W(fighter + F_SPEED_X) = 0xC0000; *W(fighter + F_BRAKE_X) = 0xFFFF8000u;
                *W(fighter + F_SPEED_Y) = 0x90000; *W(fighter + F_BRAKE_Y) = 0xFFFFA000u;
                CALL2(f_088616EC, fighter, 0x21);
                return;
            }
        } else if (S8(fighter + F_CUE) == 0) CALL1(f_088FE670, fighter);
    }
    if (!land) return;
    CALL1(f_0887C614, fighter);
    *B(fighter + F_STEP) = 6;
    CALL2(f_088616EC, fighter, (uint32_t)(S8(fighter + F_STRENGTH) + 0x22) & 0xFFFF);
}

/* ---- win poses by the opponent, a copy with two glows -------------------------------------------- */

void f_08822F54(Cpu *c);   /* (list, kind): an object made */
void f_0899C504(Cpu *c);

#define WIN_ROUND_LEVEL 0x095176F3u  /* s8: from 6 the sparkles */

/* An effect of list 0x78 with the fighter's colour, +164 and what it follows, tied to it. */
static void win_effect(Cpu *c, gaddr fighter) {
    ARG(0) = 0x78; ARG(1) = 0; f_08822EAC(c);
    gaddr effect = c->r[2];
    if (effect == 0) return;
    *H(effect + 86) = *H(fighter + 86); *W(effect + 164) = *W(fighter + 164);
    *W(effect + 88) = fighter; *W(effect + 148) = *W(fighter + 148);
}

/* (fighter): a win pose. Part 0: part 1, shown; against character 10 animation 0x22 (with the effect
   when the computer plays it) or 0x32; against others a coin toss gives the effect and 0x22, or
   animation 0 of the second list. Later standing once the animation ends, else ticked. */
SFA_FUNC(0895BF64, win_pose_coin) {
    gaddr fighter = ARG(0), other = *W(fighter + F_OPPONENT);
    if (*B(fighter + F_PART) == 0) {
        *B(fighter + F_PART) = 1; *B(fighter + 1) = 1;
        int32_t who = S8(other + F_CHARACTER_338);
        if (who == 0xA) {
            if (S8(other + F_IS_CPU) != 0) { win_effect(c, fighter); CALL2(f_0886163C, fighter, 0x22); }
            else CALL2(f_0886163C, fighter, 0x32);
            return;
        }
        ARG(0) = (uint32_t)who; f_08821368(c);
        if (c->r[2] & 1) { win_effect(c, fighter); CALL2(f_0886163C, fighter, 0x22); }
        else CALL2(f_088616EC, fighter, 0);
        return;
    }
    if (S8(fighter + F_ANIM_ENDED) < 0) {
        *B(fighter + 4) = 1; *B(fighter + 5) = 0; *B(fighter + F_PART) = 0; *B(fighter + F_STEP) = 0;
        CALL2(f_0886163C, fighter, 0);
    } else tick(c, fighter);
}

/* (fighter): a win pose, shown: against character 0x1A part 2, from level 6 six sparkles (list 0x2D,
   three of kind 0 and three of kind 1, +78 their number), its x kept at +108, 192 in from its side and a
   dash of 7.0 into animation 0x21; against 0x26 part 5; else part 1 and animation 0x22. */
SFA_FUNC(08947614, win_pose_sparkles) {
    gaddr fighter = ARG(0), other = *W(fighter + F_OPPONENT);
    *B(fighter + 1) = 1;
    int32_t who = S8(other + F_CHARACTER_338);
    if (who == 0x1A) {
        *B(fighter + F_PART) = 2;
        if (S8(WIN_ROUND_LEVEL) >= 6)
            for (uint32_t i = 0; i < 6; i++) {
                ARG(0) = 0x2D; ARG(1) = i < 3 ? 0 : 1; f_08822EAC(c);
                if (c->r[2] != 0) *B(c->r[2] + 78) = (uint8_t)i;
            }
        int side = S8(fighter + F_SIDE) != 0;
        *W(fighter + F_BRAKE_Y) = *W(fighter + F_X);
        *H(fighter + F_X + 2) = (uint16_t)((uint32_t)S16(fighter + F_X + 2) + (side ? 0xC0u : 0xFFFFFF40u));
        *W(fighter + F_SPEED_X) = side ? 0xFFF90000u : 0x70000u;
        CALL2(f_088616EC, fighter, 0x21);
    } else if (who == 0x26) *B(fighter + F_PART) = 5;
    else { *B(fighter + F_PART) = 1; CALL2(f_0886163C, fighter, 0x22); }
}

/* A glow (list 0x16) tied to the fighter with its side and +164, kept at its `slot`. */
static void glow_kept(gaddr glow, gaddr fighter, uint32_t slot) {
    *W(glow + 88) = fighter;
    *W(fighter + slot) = glow;
    *H(glow + 86) = (uint16_t)S8(fighter + F_SIDE);
    *W(glow + 164) = *W(fighter + 164);
}

/* (fighter): on a cue the next step and a copy (list 7, kind 1) with its looks and place, its strength,
   +112 = strength + 1, +255 cleared, +347 set, kept as its shot and counted, with two glows (0x16 / 1 and
   2) kept at +44 / +48; then 0x0899C504. */
SFA_FUNC(0899C3A0, move_flag_copy_glows) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_CUE) != 0) {
        step_on(fighter);
        ARG(0) = fighter; ARG(1) = 7; ARG(2) = 1; f_08822D2C(c);
        gaddr copy = c->r[2];
        if (copy != 0) {
            *B(copy + 122) = *B(fighter + 122); *B(copy + 121) = *B(fighter + 121);
            *B(copy + 346) = *B(fighter + F_STRENGTH); *B(copy + 80) = *B(fighter + 80);
            *B(copy + 14) = *B(fighter + 14); *B(copy + F_FACING) = *B(fighter + F_FACING);
            *B(copy + 12) = *B(fighter + 12); *B(copy + 13) = *B(fighter + 13);
            *H(copy + 38) = *H(fighter + 38); *H(copy + F_X + 2) = *H(fighter + F_X + 2);
            *B(copy + 255) = 0; *H(copy + F_Y + 2) = *H(fighter + F_Y + 2); *B(copy + 347) = 1;
            *H(copy + 112) = (uint16_t)(S8(fighter + F_STRENGTH) + 1);
            *W(fighter + F_SHOT) = copy; *W(copy + 88) = fighter;
            *B(fighter + F_SHOTS_OUT) = (uint8_t)(*B(fighter + F_SHOTS_OUT) + 1);
            *H(copy + 86) = (uint16_t)S8(fighter + F_SIDE);
            *W(copy + 164) = *W(fighter + 164);
            ARG(0) = 0x16; ARG(1) = 1; f_08822F54(c);
            if (c->r[2] != 0) glow_kept(c->r[2], fighter, 44);
            ARG(0) = 0x16; ARG(1) = 2; f_08822F54(c);
            if (c->r[2] != 0) glow_kept(c->r[2], fighter, 48);
        }
    }
    CALL1(f_0899C504, fighter);
}

/* ---- the knock-out check's entry, hops back, flights, a lunge to a mark, a cut-short throw, a glide - */

void f_0885D21C(Cpu *c); void f_0896E118(Cpu *c); void f_0890AA58(Cpu *c); void f_0892F7B0(Cpu *c);
void f_08939BF4(Cpu *c);

#define STANCE_VOICES  0x08A94768u   /* s16: the voice, the second for special 5 */

/* (fighter): the next step, then the knock-out check (0x0885D21C). */
SFA_FUNC(0885D1F8, fighter_hit_ko_step) { step_on(ARG(0)); f_0885D21C(c); }

/* (fighter): with a hit-stop a hop back (step 5, x -2.0 slowing 1/64, y 4.5 falling -0.3125, its x and
   y fractions cleared); else 0x0896E118. */
SFA_FUNC(0896E0B4, move_hop_back_or) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_HIT_STOPPED) == 0) { f_0896E118(c); return; }
    *B(fighter + F_STEP) = 5;
    *W(fighter + F_SPEED_X) = 0xFFFE0000u; *W(fighter + F_BRAKE_X) = 0x400;
    *W(fighter + F_SPEED_Y) = 0x48000; *W(fighter + F_BRAKE_Y) = 0xFFFFB000u;
    *H(fighter + F_Y) = 0; *H(fighter + F_X) = 0;
}

/* (fighter): flies; down, the next step at the floor and animation 0x2D; else 0x0890AA58. */
SFA_FUNC(0890A9C8, move_fly_land_2d) {
    gaddr fighter = ARG(0);
    uint32_t vx = *W(fighter + F_SPEED_X), vy = *W(fighter + F_SPEED_Y);
    *W(fighter + F_X) += vx; *W(fighter + F_Y) += vy;
    *W(fighter + F_SPEED_X) = vx + *W(fighter + F_BRAKE_X);
    *W(fighter + F_SPEED_Y) = vy + *W(fighter + F_BRAKE_Y);
    if (above_floor(fighter)) { f_0890AA58(c); return; }
    *H(fighter + F_Y + 2) = (uint16_t)S16(fighter + F_FLOOR);
    step_on(fighter);
    *B(fighter + F_AIRBORNE) = 0;
    CALL2(f_088616EC, fighter, 0x2D);
}

/* (fighter): a cue starts a lunge: the next step, no wait or hit-stop, 9.0 slowing 0.25 along its
   facing, its mark 192 ahead, 0x08917870; ticked. */
SFA_FUNC(089164E8, move_flag_lunge_mark) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_CUE) != 0) {
        *H(fighter + F_TIMER) = 0; step_on(fighter);
        *B(fighter + F_HIT_STOPPED) = 0;
        int32_t x = S16(fighter + F_X + 2);
        if (*B(fighter + F_FACING) == 0) { *W(fighter + F_SPEED_X) = 0xFFF70000u; *W(fighter + F_BRAKE_X) = 0x4000; *H(fighter + F_MARK) = (uint16_t)(x - 0xC0); }
        else { *W(fighter + F_SPEED_X) = 0x90000; *W(fighter + F_BRAKE_X) = 0xFFFFC000u; *H(fighter + F_MARK) = (uint16_t)(x + 0xC0); }
        CALL1(f_08917870, fighter);
    }
    tick(c, fighter);
}

/* (fighter): it falls; down, +235 cleared, the next step at the floor, the landing's sound and ticked;
   in the air ticked while no cue. */
SFA_FUNC(0892BC38, move_fall_land_cue_b) {
    gaddr fighter = ARG(0);
    fall_by_speed(fighter);
    if (above_floor(fighter)) { if (S8(fighter + F_CUE) == 0) tick(c, fighter); return; }
    *B(fighter + 235) = 0; step_on(fighter); *B(fighter + F_AIRBORNE) = 0;
    *H(fighter + F_Y + 2) = (uint16_t)S16(fighter + F_FLOOR);
    CALL1(f_0887C614, fighter);
    tick(c, fighter);
}

/* (fighter): shown; against characters 0xC / 0x1D / 0x22 step 4 and 0x0892F7B0; else set at x 0x170
   or 0x390 by its side, 8.0 slowing 0.375, step 1 and animation 0x22. */
SFA_FUNC(0892F5B4, move_throw_or_cut) {
    gaddr fighter = ARG(0);
    int32_t who = S8(*W(fighter + F_OPPONENT) + F_CHARACTER_338);
    *B(fighter + 1) = 1;
    if (who == 0xC || who == 0x1D || who == 0x22) { *B(fighter + F_STEP) = 4; f_0892F7B0(c); return; }
    *H(fighter + F_X + 2) = (S8(fighter + F_SIDE) & 1) ? 0x170 : 0x390;
    *W(fighter + F_SPEED_X) = 0x80000; *W(fighter + F_BRAKE_X) = 0xFFFFA000u;
    *B(fighter + F_STEP) = 1;
    CALL2(f_0886163C, fighter, 0x22);
}

/* (fighter): the next step, +262 set, 0x08837098, 0x08939BF4, no y speed, +0x53 = 8, 5.0 back from its
   facing and animation 0x19 + strength. */
SFA_FUNC(0893848C, move_step_19_back) {
    gaddr fighter = ARG(0);
    step_on(fighter);
    *B(fighter + F_262) = 1;
    CALL1(f_08837098, fighter);
    CALL1(f_08939BF4, fighter);
    *W(fighter + F_BRAKE_Y) = 0; *W(fighter + F_SPEED_Y) = 0; *W(fighter + F_BRAKE_X) = 0;
    *B(fighter + 0x53) = 8;
    *W(fighter + F_SPEED_X) = *B(fighter + F_FACING) != 0 ? 0xFFFB0000u : 0x50000u;
    CALL2(f_088616EC, fighter, (uint32_t)(S8(fighter + F_STRENGTH) + 0x19) & 0xFFFF);
}

/* (fighter): +543 = 2; going back, step 5; else (rising too while no cue) it glides along its facing as
   it slows; ticked. */
SFA_FUNC(08965630, move_glide) {
    gaddr fighter = ARG(0);
    uint32_t speed = *W(fighter + F_SPEED_X);
    *B(fighter + F_543) = 2;
    if ((int32_t)speed < 0) *B(fighter + F_STEP) = 5;
    else {
        uint32_t x = *W(fighter + F_X);
        if (S8(fighter + F_CUE) == 0) { *B(fighter + F_AIRBORNE) = 1; fall_by_speed(fighter); }
        *W(fighter + F_X) = *B(fighter + F_FACING) == 0 ? x - speed : x + speed;
        *W(fighter + F_SPEED_X) = speed + *W(fighter + F_BRAKE_X);
    }
    tick(c, fighter);
}

/* (fighter): the next step, a voice by its special (5 the second), then animation 0x13 for special 3,
   else 0x11. */
SFA_FUNC(08987170, move_stance_voice) {
    gaddr fighter = ARG(0);
    step_on(fighter);
    uint32_t which = S8(fighter + F_236) == 5 ? 1 : 0;
    CALL3(f_0887C408, fighter, (uint32_t)(int32_t)S8(fighter + F_SIDE), (uint32_t)(int32_t)S16(STANCE_VOICES + which * 2));
    CALL2(f_088616EC, fighter, S8(fighter + F_236) == 3 ? 0x13 : 0x11);
}

/* ---- smaller steps: counts, jumps, holds, rises, the part's tick, slides ------------------------- */

void f_0895E620(Cpu *c); void f_0892B168(Cpu *c); void f_088D3EB8(Cpu *c); void f_088D3DD8(Cpu *c);
void f_088D3D94(Cpu *c); void f_088EFBF4(Cpu *c); void f_08821424(Cpu *c); void f_08911550(Cpu *c);

#define PART_HOMING    0x08AB2FDCu   /* the homing effect's animations */
#define GUARD_PICK_ENTRY 0x08A8B870u /* u8 by strength: the speeds' entry */
#define GUARD_PICK_SPEEDS 0x08A8B874u /* x, x slowing, y, fall */
#define GUARD_PICK_573 0x08A8B86Cu   /* u8 */
#define PART_DASH_SPEEDS 0x08AB1590u /* by the +76 cue */
#define GUARD_PAD_FLAGS 0x0950FF71u  /* u8: in mode 2, 3 bits a side */

/* (fighter): ticked; a cue (taken) sets +656 = 31; once the animation ends the next step, +0x53 = 12. */
SFA_FUNC(08921C3C, move_tick_656_end) {
    gaddr fighter = ARG(0);
    tick(c, fighter);
    if (S8(fighter + F_CUE) != 0) { *B(fighter + F_CUE) = 0; *B(fighter + F_GAUGE_656) = 0x1F; }
    if (S8(fighter + F_ANIM_ENDED) < 0) { step_on(fighter); *B(fighter + 0x53) = 0xC; }
}

/* (fighter): without a cue +196 counted and in the air with a jump (x 9.0 slowing 0.75, y 5.0 falling
   -0.5); ticked. */
SFA_FUNC(08937340, move_tick_77_jump3) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_CUE) == 0) {
        *B(fighter + 196) = (uint8_t)(S8(fighter + 196) + 1);
        *B(fighter + F_AIRBORNE) = 1;
        *W(fighter + F_SPEED_X) = 0x90000; *W(fighter + F_BRAKE_X) = 0xFFFF4000u;
        *W(fighter + F_SPEED_Y) = 0x50000; *W(fighter + F_BRAKE_Y) = 0xFFFF8000u;
    }
    tick(c, fighter);
}

/* (fighter): with nothing held the next step and animation 0x15; else ticked; then a shake (8, 4). */
SFA_FUNC(0893E684, move_hold_or_15) {
    gaddr fighter = ARG(0);
    if (*W(fighter + F_SHOT) == 0) { step_on(fighter); CALL2(f_088616EC, fighter, 0x15); }
    else tick(c, fighter);
    ARG(0) = fighter; ARG(1) = 8; ARG(2) = 4; f_0886E3CC(c);
}

/* (fighter): 0x0895E620; when it gives 0, +196 counted, +74 set and ticked; else ticked while no cue. */
SFA_FUNC(0895E4B8, move_helper_count) {
    gaddr fighter = ARG(0);
    if (CALL1(f_0895E620, fighter) == 0) {
        *B(fighter + 196) = (uint8_t)(S8(fighter + 196) + 1); *B(fighter + 74) = 1;
        tick(c, fighter);
    } else if (S8(fighter + F_CUE) == 0) tick(c, fighter);
}

/* (fighter): the next step, +262 set; without +80, in part 7 +254 counts down, else shown; standing and
   animation 0xE. */
SFA_FUNC(08969118, move_step_e) {
    gaddr fighter = ARG(0);
    step_on(fighter);
    *B(fighter + F_262) = 1;
    if (S8(fighter + 80) == 0) {
        if (*B(fighter + F_PART) == 7) *B(fighter + 254) = (uint8_t)(S8(fighter + 254) - 1);
        else *B(fighter + 1) = 1;
    }
    *B(fighter + F_DIVE_696) = 0;
    CALL2(f_088616EC, fighter, 0xE);
}

/* (fighter): without a cue +237 cleared, the next step, 0x0886E294, +573 cleared and animation 3; else
   ticked. */
SFA_FUNC(089697D0, move_flag_or_3) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_CUE) != 0) { tick(c, fighter); return; }
    *B(fighter + F_237) = 0; step_on(fighter);
    CALL1(f_0886E294, fighter);
    *B(fighter + F_DASH_573) = 0;
    CALL2(f_088616EC, fighter, 3);
}

/* (fighter): 0x0899FC90; once falling the next step into animation 3 + strength; else ticked. */
SFA_FUNC(0899FB48, move_fall_then_3) {
    gaddr fighter = ARG(0);
    CALL1(f_0899FC90, fighter);
    if ((int32_t)*W(fighter + F_SPEED_Y) >= 0) { tick(c, fighter); return; }
    step_on(fighter);
    CALL2(f_088616EC, fighter, (uint32_t)(S8(fighter + F_STRENGTH) + 3) & 0xFFFF);
}

/* (fighter): once 0x08862004 lands it the next step on the floor with +74 set and the landing's sound;
   ticked either way. */
SFA_FUNC(089A4A20, move_rise_land_tick) {
    gaddr fighter = ARG(0);
    if (CALL1(f_08862004, fighter) != 0) {
        step_on(fighter); *B(fighter + 74) = 1;
        *W(fighter + F_Y) = (uint32_t)S16(fighter + F_FLOOR) << 16;
        *B(fighter + F_AIRBORNE) = 0;
        CALL1(f_0887C614, fighter);
    }
    tick(c, fighter);
}

/* (fighter): 0x089B298C; going back the next step; ticked while no cue; then a shake (9, 4). */
SFA_FUNC(089B2460, move_back_tick_e3cc) {
    gaddr fighter = ARG(0);
    CALL1(f_089B298C, fighter);
    if ((int32_t)*W(fighter + F_SPEED_X) < 0) step_on(fighter);
    if (S8(fighter + F_CUE) == 0) tick(c, fighter);
    ARG(0) = fighter; ARG(1) = 9; ARG(2) = 4; f_0886E3CC(c);
}

/* (fighter): the next step, a wait of 3, +824 set, the hit-stop cleared, +644 = 2, animation 8 and +262
   set. */
SFA_FUNC(089BB7E4, move_step_8_hold) {
    gaddr fighter = ARG(0);
    step_on(fighter);
    *H(fighter + F_TIMER) = 3; *W(fighter + 824) = 1; *B(fighter + F_HIT_STOPPED) = 0; *B(fighter + 644) = 2;
    CALL2(f_088616EC, fighter, 8);
    *B(fighter + F_262) = 1;
}

/* (fighter): facing the opponent; against a grounded opponent while it has +310 or crouches, step 2 and
   animation 0x18 (the guard low); else step 0 and 0x15. */
SFA_FUNC(0885BEAC, move_guard_or_15) {
    gaddr fighter = ARG(0), other = *W(fighter + F_OPPONENT);
    *B(fighter + F_FACING) = *B(fighter + F_TOWARDS);
    int low = (S8(fighter + 310) | S8(fighter + F_DIVE_696)) != 0;
    if (S8(other + F_AIRBORNE) == 0 && low) { *B(fighter + F_STEP) = 2; CALL2(f_0886163C, fighter, 0x18); }
    else { *B(fighter + F_STEP) = 0; CALL2(f_0886163C, fighter, 0x15); }
}

/* (part): its animation ended when the frame says so (bit 6 of its second byte), else ticked; gives
   -128 once ended, else 0. */
SFA_FUNC(088D3EC0, part_tick_ended) {
    gaddr part = ARG(0);
    if (S8(*W(part + 28) + 1) & 0x40) *B(part + F_ANIM_ENDED) = 0xFF;
    else tick(c, part);
    RETURN((uint32_t)(int32_t)(int8_t)(S8(part + F_ANIM_ENDED) & 0x80));
}

/* (fighter): once the animation ends +820 runs down; past it the next step and animation 8; otherwise
   it moves on and ticks. */
SFA_FUNC(088EFADC, move_slide_count_8) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_ANIM_ENDED) < 0) {
        uint32_t left = *W(fighter + 820) - 1;
        *W(fighter + 820) = left;
        if ((int32_t)left < 0) { step_on(fighter); CALL2(f_088616EC, fighter, 8); return; }
    }
    *W(fighter + F_X) += *W(fighter + F_SPEED_X);
    tick(c, fighter);
}

/* (fighter): 0x088EFBF4; once it lands the next step, the landing's sound, at the floor and animation
   0x2E; else ticked. */
SFA_FUNC(088F04BC, move_land_2e) {
    gaddr fighter = ARG(0);
    if (CALL1(f_088EFBF4, fighter) == 0) { tick(c, fighter); return; }
    step_on(fighter);
    CALL1(f_0887C614, fighter);
    *W(fighter + F_Y) = (uint32_t)S16(fighter + F_FLOOR) << 16;
    CALL2(f_088616EC, fighter, 0x2E);
}

/* (fighter): moves on as it slows; once the animation ends the next step and animation 0x3E; else
   ticked. */
SFA_FUNC(08916A60, move_slide_end_3e) {
    gaddr fighter = ARG(0);
    uint32_t speed = *W(fighter + F_SPEED_X);
    *W(fighter + F_X) += speed;
    *W(fighter + F_SPEED_X) = speed + *W(fighter + F_BRAKE_X);
    if (S8(fighter + F_ANIM_ENDED) < 0) { step_on(fighter); CALL2(f_088616EC, fighter, 0x3E); }
    else tick(c, fighter);
}

/* (fighter): ticked; on a cue the next step in the air, 40 along its facing. */
SFA_FUNC(08926F28, move_tick_step40) {
    gaddr fighter = ARG(0);
    tick(c, fighter);
    if (S8(fighter + F_CUE) == 0) return;
    step_on(fighter);
    *B(fighter + F_AIRBORNE) = 1;
    *H(fighter + F_X + 2) = (uint16_t)(S16(fighter + F_X + 2) + (*B(fighter + F_FACING) != 0 ? 0x28 : -0x28));
}

/* (fighter): 0x0892B168; slides along its facing as it slows, step 3 once stopped; ticked. */
SFA_FUNC(0892B03C, move_slide_facing) {
    gaddr fighter = ARG(0);
    CALL1(f_0892B168, fighter);
    uint32_t speed = *W(fighter + F_SPEED_X);
    *W(fighter + F_X) += *B(fighter + F_FACING) == 0 ? 0u - speed : speed;
    uint32_t next = speed + *W(fighter + F_BRAKE_X);
    *W(fighter + F_SPEED_X) = next;
    if ((int32_t)next < 0) *B(fighter + F_STEP) = 3;
    tick(c, fighter);
}

/* ---- a part's homing effect, a hop or a step, a guard pick, a part's dash, the guard stance, the end
   pose -------------------------------------------------------------------------------------------- */

/* (effect): while the fight runs and 0x088D3EB8 lets it live: hit (+123 = 1), or with a negative +123
   or its animation over (+141 set then), the next state; then 0x088D3DD8. Drawn. */
SFA_FUNC(089CC17C, part_effect_life) {
    gaddr effect = ARG(0);
    if (S8(0x092E1228u + 37) == 0 && S8(0x092E1228u + 78) == 0) {
        if (CALL1(f_088D3EB8, effect) != 0) return;
        int32_t hit = S8(effect + 123);
        if (hit == 1) { *B(effect + 5) = 0; *B(effect + 4) = (uint8_t)(*B(effect + 4) + 1); *B(effect + 6) = 0; *B(effect + 7) = 0; }
        else if (hit < 0 || S8(effect + F_ANIM_ENDED) < 0) {
            *B(effect + 141) = 1; *B(effect + 4) = (uint8_t)(*B(effect + 4) + 1);
            *B(effect + 5) = 0; *B(effect + 6) = 0; *B(effect + 7) = 0;
        }
        CALL1(f_088D3DD8, effect);
    }
    CALL1(f_08821424, effect);
}

/* (effect): its part counted; a fresh one (or one hit) takes animation 0x11 and homes on its owner's
   opponent at a sixteenth of the distance a frame (+140 = 16); else the part counted again and
   animation 0xF. */
SFA_FUNC(089CC2BC, part_effect_home) {
    gaddr effect = ARG(0), target = *W(*W(effect + 88) + F_OPPONENT);
    int32_t done = S8(effect + 141);
    *B(effect + 5) = (uint8_t)(*B(effect + 5) + 1);
    if (done == 0 || S8(effect + 123) == 1) {
        ARG(0) = effect; ARG(1) = PART_HOMING; ARG(2) = 0x11; f_088D3D94(c);
        int32_t dx = (int32_t)(*W(target + F_X) - *W(effect + F_X));
        *W(effect + F_SPEED_X) = (uint32_t)((dx + (int32_t)(((uint32_t)(dx >> 4)) >> 28)) >> 4);
        int32_t dy = (int32_t)(*W(target + F_Y) - *W(effect + F_Y));
        *W(effect + F_SPEED_Y) = (uint32_t)((dy + (int32_t)(((uint32_t)(dy >> 4)) >> 28)) >> 4);
        *W(effect + F_BRAKE_X) = 0; *W(effect + F_BRAKE_Y) = 0; *B(effect + 140) = 0x10;
    } else {
        *B(effect + 5) = (uint8_t)(*B(effect + 5) + 1);
        ARG(0) = effect; ARG(1) = PART_HOMING; ARG(2) = 0xF; f_088D3D94(c);
    }
}

/* (fighter): ticked; once the animation ends step 5 into animation 0x1C + 2 x strength; on the cues
   +76 = 3 and +77 = -1 a hop back (the next step, x -3.5, y 9.0 falling -1.0, in the air); otherwise
   0x08911550, a cue (taken) first giving 8.0 slowing 0.5. */
SFA_FUNC(0891133C, move_tick_hop_or_1c) {
    gaddr fighter = ARG(0);
    tick(c, fighter);
    if (S8(fighter + F_ANIM_ENDED) < 0) {
        *B(fighter + F_STEP) = 5;
        CALL2(f_088616EC, fighter, (uint32_t)((S8(fighter + F_STRENGTH) << 1) + 0x1C) & 0xFFFF);
        return;
    }
    int32_t cue_76 = S8(fighter + F_FLAG_76), cue = S8(fighter + F_CUE);
    if (cue_76 == 3 && cue == -1) {
        step_on(fighter);
        *W(fighter + F_SPEED_X) = 0xFFFC8000u; *W(fighter + F_BRAKE_X) = 0;
        *W(fighter + F_SPEED_Y) = 0x90000; *W(fighter + F_BRAKE_Y) = 0xFFFF0000u;
        *B(fighter + F_AIRBORNE) = 1;
        return;
    }
    if (cue != 0) { *B(fighter + F_CUE) = 0; *W(fighter + F_SPEED_X) = 0x80000; *W(fighter + F_BRAKE_X) = 0xFFFF8000u; }
    CALL1(f_08911550, fighter);
}

/* (fighter): without a cue the next step, +237 cleared and the guard pick: without +81 the speeds by
   the strength's entry, and +573 by strength (or 0x0886E294's answer with +81); ticked. */
SFA_FUNC(08968240, move_guard_pick_speeds) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_CUE) == 0) {
        *B(fighter + F_237) = 0; step_on(fighter);
        uint32_t i = CALL1(f_0886E294, fighter) & 0xFFFF;
        if (S8(fighter + 81) == 0) {
            i = (uint32_t)S8(fighter + F_STRENGTH) & 0xFFFF;
            gaddr speeds = GUARD_PICK_SPEEDS + ((uint32_t)*B(GUARD_PICK_ENTRY + i) << 2);
            *W(fighter + F_SPEED_X) = *W(speeds); *W(fighter + F_BRAKE_X) = *W(speeds + 4);
            *W(fighter + F_SPEED_Y) = *W(speeds + 8); *W(fighter + F_BRAKE_Y) = *W(speeds + 12);
        }
        *B(fighter + F_DASH_573) = *B(GUARD_PICK_573 + i);
    }
    tick(c, fighter);
}

/* (part character): ticked; standing once the animation ends. Else the +76 cue (taken) sets its dash
   (cue 2: 16.0 / 43.0 / 36.0 by strength; else by the cue) along its facing, 0x088D31AC, a positive cue
   (taken) clears +262, then 0x0886DB2C. */
SFA_FUNC(089C1364, part_dash_by_flag) {
    gaddr part = ARG(0);
    CALL1(f_088D3EC0, part);
    if (S8(part + F_ANIM_ENDED) < 0) { CALL1(f_0886469C, part); return; }
    int32_t cue_76 = S8(part + F_FLAG_76);
    if (cue_76 == 2) {
        int32_t strength = S8(part + F_STRENGTH);
        if (strength == 0) *W(part + F_SPEED_X) = 0x100000;
        else if (strength == 1) *W(part + F_SPEED_X) = 0x2B0000;
        else if (strength == 2) *W(part + F_SPEED_X) = 0x240000;
    } else *W(part + F_SPEED_X) = *W(PART_DASH_SPEEDS + ((uint32_t)cue_76 << 2));
    *B(part + F_FLAG_76) = 0;
    if (*B(part + F_FACING) == 0) *W(part + F_SPEED_X) = 0u - *W(part + F_SPEED_X);
    CALL1(f_088D31AC, part);
    if (S8(part + F_CUE) > 0) { *B(part + F_CUE) = 0; *B(part + F_262) = 0; }
    CALL1(f_0886DB2C, part);
}

/* (fighter): the guard stance (state 1 / 0 / 6): +266 cleared, facing the opponent, crouching (step 2,
   animation 0x18) holding down (in mode 2 by its side's pad flags), else step 0 and animation 0x15. */
SFA_FUNC(088628EC, move_guard_stance_start) {
    gaddr fighter = ARG(0);
    *B(fighter + 266) = 0;
    *B(fighter + F_FACING) = (uint8_t)S8(fighter + F_TOWARDS);
    int crouch;
    if (S8(GAME_AT + 114) == 2) {
        uint32_t flags = (*B(GUARD_PAD_FLAGS) & (7u << ((S8(fighter + F_SIDE) << 2) & 31))) & 0xFF;
        crouch = (flags & 1) ? 0 : (flags & 2) ? 1 : (*H(fighter + F_HELD_752) & 4) != 0;
    } else crouch = (*H(fighter + F_HELD_752) & 4) != 0;
    *B(fighter + F_DIVE_696) = crouch ? 1 : 0;
    *B(fighter + 4) = 1; *B(fighter + 5) = 0; *B(fighter + F_PART) = 6; *B(fighter + F_STEP) = crouch ? 2 : 0;
    CALL2(f_0886163C, fighter, crouch ? 0x18 : 0x15);
}

/* (fighter): once the round is over (GAME + 38), the end pose (state 1 / 0 / 0 / 3, facing the opponent;
   character 2 turned): a draw (animation 0x29) or a loss (0x28) keeps that facing; a win takes 0x27
   (characters 0xD / 0x1D), 0x25 (0xF / 0x16) or 0x23, facing the opponent. Gives 1, or 0 while the
   round runs. */
SFA_FUNC(08864284, fighter_round_end_pose) {
    gaddr fighter = ARG(0), other = *W(fighter + F_OPPONENT);
    if (S8(GAME_AT + 38) == 0) { RETURN(0); return; }
    *B(fighter + 4) = 1; *B(fighter + 5) = 0; *B(fighter + F_PART) = 0; *B(fighter + F_STEP) = 3;
    int32_t towards = S8(fighter + F_TOWARDS), who = S8(fighter + F_CHARACTER_338);
    *B(fighter + F_FACING) = (uint8_t)towards;
    if (who == 2) *B(fighter + F_FACING) = (uint8_t)(*B(fighter + F_FACING) ^ 1);
    int32_t life = S16(fighter + 112), other_life = S16(other + 112);
    uint32_t n;
    if (life == other_life) n = 0x29;
    else if (life < other_life) n = 0x28;
    else {
        n = who == 0xD || who == 0x1D ? 0x27 : who == 0xF || who == 0x16 ? 0x25 : 0x23;
        *B(fighter + F_FACING) = (uint8_t)towards;
    }
    CALL2(f_0886163C, fighter, n);
    RETURN(1);
}
