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


void f_08821368(Cpu *c);
void f_088230F4(Cpu *c);
void f_0886163C(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08862004(Cpu *c);
void f_08863E1C(Cpu *c);
void f_0886469C(Cpu *c);
void f_08864740(Cpu *c);
void f_0886B144(Cpu *c);
void f_0887C408(Cpu *c);
void f_0887C614(Cpu *c);
void f_088D2DBC(Cpu *c);
void f_088D36D0(Cpu *c);
void f_088D3960(Cpu *c);
void f_088D3A64(Cpu *c);
void f_088D3EC0(Cpu *c);
void f_0891B994(Cpu *c);
void f_0894CBCC(Cpu *c);

/* (obj): its +7 one up (left in a2), then 0x088616EC on (obj, 0) (0x20 frame). */
static void up_7_then_616ec(Cpu *c, uint32_t back) {
    c->r[29] -= 0x20;
    ARG(2) = *B(ARG(0) + 7) + 1u;
    ARG(1) = 0;
    *W(c->r[29] + 16) = c->r[31];
    *B(ARG(0) + 7) = (uint8_t)ARG(2);
    c->r[31] = back; f_088616EC(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): the byte at +step becomes 1 and +11 takes +697, then f on (fighter, 0) (0x20 frame). */
static void step_1_then(Cpu *c, uint32_t step, GuestFn f, uint32_t back) {
    c->r[29] -= 0x20;
    ARG(1) = 1;
    ARG(2) = (uint32_t)S8(ARG(0) + 697);
    *B(ARG(0) + step) = 1;
    *B(ARG(0) + 11) = (uint8_t)ARG(2);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = 0;
    c->r[31] = back; f(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* Ends of routines with the object in s0 (0x20 frame): its +7 one up, +73 cleared, +22 takes
   +132, then 0x08861848 on it. */
static void tail_7_up_keep_132(Cpu *c, uint32_t back) {
    ARG(0) = *B(c->r[16] + 7) + 1u;
    ARG(1) = (uint32_t)S16(c->r[16] + 132);
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 73) = 0;
    *H(c->r[16] + 22) = (uint16_t)ARG(1);
    ARG(0) = c->r[16];
    c->r[31] = back; f_08861848(c);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): by its +75: below zero (landed), the bytes at `a` and `b` (when given) cleared and
   0x0886469C; otherwise 0x08861848 (0x20 frame). */
static void land_or_go(Cpu *c, uint32_t a, uint32_t b, uint32_t back_land, uint32_t back_go) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)ARG(1) < 0) {
        if (a) *B(ARG(0) + a) = 0;
        if (b) *B(ARG(0) + b) = 0;
        c->r[31] = back_land; f_0886469C(c);
    } else {
        c->r[31] = back_go; f_08861848(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): 0x08861848, then, once landed (+75 below zero), 0x0886469C or 0x08864740 (0x20 frame,
   s0 the fighter). */
static void go_then_if_landed(Cpu *c, GuestFn landed, uint32_t back) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[31] = back; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) { ARG(0) = c->r[16]; c->r[31] = back + 20; landed(c); }
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* Ends of routines with s0, s1 kept (0x20 frame): 0x088D3A64 on (s0, near or far by its +508). */
static void tail_3a64_by_508_below(Cpu *c, int32_t below, uint32_t near, uint32_t far, uint32_t back) {
    ARG(1) = (int32_t)S16(c->r[16] + 508) < below;
    ARG(1) = ARG(1) != 0 ? near : far;
    ARG(0) = c->r[16];
    c->r[31] = back; f_088D3A64(c);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* Ends of routines with s0, s1 kept (0x20 frame): s0's +73 cleared, 0x088D36D0 and 0x088D2DBC (in
   either order), 0x088D3960 (s0, 0, 0), then 0x0886469C. */
static void tail_land_reset(Cpu *c, GuestFn first, GuestFn second, uint32_t back) {
    *B(c->r[16] + 73) = 0;
    ARG(0) = c->r[16]; c->r[31] = back; first(c);
    ARG(0) = c->r[16]; c->r[31] = back + 8; second(c);
    ARG(0) = c->r[16]; ARG(1) = 0; ARG(2) = 0;
    c->r[31] = back + 24; f_088D3960(c);
    ARG(0) = c->r[16]; c->r[31] = back + 32; f_0886469C(c);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj): 0x088D3EC0, then 0x0886469C once landed (+75 below zero) (0x20 frame, s0 the object). */
static void d3ec0_then_if_landed(Cpu *c, uint32_t back) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[31] = back; f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) { ARG(0) = c->r[16]; c->r[31] = back + 20; f_0886469C(c); }
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): landed (+75 below zero), its owner's (+92) +543 = 5 and 0x0894CBCC; otherwise
   0x08861848 (0x20 frame). Two copies. */
static void landed_owner_543_cbcc(Cpu *c, uint32_t back_land, uint32_t back_go) {
    c->r[29] -= 0x20;
    ARG(2) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = *W(ARG(0) + 92);
    if ((int32_t)ARG(2) < 0) {
        ARG(2) = 5;
        *B(ARG(1) + 543) = 5;
        c->r[31] = back_land; f_0894CBCC(c);
    } else {
        c->r[31] = back_go; f_08861848(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): landed (+75 below zero), it turns round (+11 flips) and 0x0886469C; otherwise
   0x08861848 (0x20 frame). */
static void landed_turn(Cpu *c, uint32_t back_land, uint32_t back_go) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)ARG(1) < 0) {
        ARG(2) = *B(ARG(0) + 11) ^ 1u;
        *B(ARG(0) + 11) = (uint8_t)ARG(2);
        c->r[31] = back_land; f_0886469C(c);
    } else {
        c->r[31] = back_go; f_08861848(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): its side's bit (1 << +337) set in the round state's (0x092E1228) +11. */
SFA_FUNC(088D3B2C, round_mark_side) {
    ARG(0) = 1u << ((uint32_t)S8(ARG(0) + 337) & 31);
    ARG(2) = (uint32_t)S8(0x092E1228u + 11);
    ARG(0) |= ARG(2);
    *B(0x092E1228u + 11) = (uint8_t)ARG(0);
}

SFA_FUNC(0893FE04, up_7_then_616ec_a) { up_7_then_616ec(c, 0x0893FE20u); }

/* The end of a routine with the object in s0 (0x20 frame): its +7 one up, then 0x088616EC on
   (it, 4). */
SFA_FUNC(08969E4C, tail_7_up_then_616ec_4) {
    c->r[5] = *B(c->r[16] + 7) + 1u;
    ARG(0) = c->r[16];
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    ARG(1) = 4;
    f_088616EC(c);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

SFA_FUNC(089B2524, up_7_then_616ec_h) { up_7_then_616ec(c, 0x089B2540u); }

/* The end of a routine with the object in s0 (0x20 frame): a0 + 1 goes to its +3 when the byte
   +1 of its +296 record is set. */
SFA_FUNC(089B4A98, tail_3_from_296) {
    c->r[5] = *B(*W(c->r[16] + 296) + 1);
    ARG(0) += 1;
    if (c->r[5] != 0) *B(c->r[16] + 3) = (uint8_t)ARG(0);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

SFA_FUNC(08901068, step_6_is_1_then_6163c) { step_1_then(c, 6, f_0886163C, 0x08901088u); }

/* (obj): +7 = 6 and its owner's (+92) +127 cleared, then 0x088616EC on (obj, 0x19) (0x20 frame). */
SFA_FUNC(08919F84, step_7_is_6_then_616ec) {
    c->r[29] -= 0x20;
    ARG(1) = 6;
    ARG(2) = *W(ARG(0) + 92);
    *B(ARG(0) + 7) = 6;
    *B(ARG(2) + 127) = 0;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = 0x19;
    f_088616EC(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* The end of a routine with the object in s0 (0x20 frame): 0x0887C408 (it, a1, 0x211), then
   0x088616EC (it, 0x16). */
SFA_FUNC(0891B4E8, tail_c408_211_then_616ec) {
    ARG(0) = c->r[16]; ARG(2) = 0x211;
    f_0887C408(c);
    ARG(0) = c->r[16]; ARG(1) = 0x16;
    f_088616EC(c);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): +7 = 3, +622 = 60, then 0x088616EC on (obj, 0x20) (0x20 frame). */
SFA_FUNC(0892E46C, step_7_is_3_then_616ec) {
    c->r[29] -= 0x20;
    ARG(1) = 3; ARG(2) = 0x3C;
    *B(ARG(0) + 7) = 3;
    *B(ARG(0) + 622) = 0x3C;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = 0x20;
    f_088616EC(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(0893231C, step_7_is_1_then_616ec_b) { step_1_then(c, 7, f_088616EC, 0x0893233Cu); }

SFA_FUNC(08932780, step_7_is_1_then_616ec_c) { step_1_then(c, 7, f_088616EC, 0x089327A0u); }

/* (obj): its owner's (+92) +20 moved by the object's +100, which then grows by its +108. */
SFA_FUNC(0893432C, move_owner_by_speed) {
    ARG(1) = *W(ARG(0) + 92);
    ARG(2) = *W(ARG(0) + 100);
    ARG(3) = *W(ARG(1) + 20);
    ARG(2) = ARG(3) + ARG(2);
    *W(ARG(1) + 20) = ARG(2);
    ARG(1) = *W(ARG(0) + 100);
    ARG(2) = *W(ARG(0) + 108);
    ARG(1) += ARG(2);
    *W(ARG(0) + 100) = ARG(1);
}

/* (obj): +7 = 0x11, +1 = 1, then 0x088616EC on (obj, 0x32) (0x20 frame). */
SFA_FUNC(0896B788, step_7_is_11_then_616ec) {
    c->r[29] -= 0x20;
    ARG(1) = 0x11; ARG(2) = 1;
    *B(ARG(0) + 7) = 0x11;
    *B(ARG(0) + 1) = 1;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = 0x32;
    f_088616EC(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(0890B9FC, tail_7_up_keep_132_a) { tail_7_up_keep_132(c, 0x0890BA1Cu); }

/* (obj): its owner's (+92) +656 cleared, then set to 11 when bit 0 of the byte at 0x08E7594B is
   set (a1 left 11 either way). */
SFA_FUNC(0891A234, owner_656_by_594b) {
    ARG(0) = *W(ARG(0) + 92);
    *B(ARG(0) + 656) = 0;
    ARG(1) = (uint32_t)S8(0x08E75910u + 59) & 1;
    int set = ARG(1) != 0;
    if (set) *B(ARG(0) + 656) = 11;
}

/* (fighter): +7, +696 and +197 cleared, +196 = 1, then 0x0886163C on (fighter, 7) (0x20 frame). */
SFA_FUNC(0892E1F0, restart_then_6163c_7) {
    c->r[29] -= 0x20;
    ARG(1) = 1;
    *B(ARG(0) + 7) = 0;
    *B(ARG(0) + 196) = 1;
    *B(ARG(0) + 696) = 0;
    *B(ARG(0) + 197) = 0;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = 7;
    f_0886163C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): unless its +373 or +824 is set, +824 takes bits 7..9 of its +760 when any of bits
   4..9 is set. */
SFA_FUNC(0894C1E4, fighter_824_from_760) {
    ARG(1) = (uint32_t)S8(ARG(0) + 373);
    if (ARG(1) != 0) return;
    ARG(1) = *W(ARG(0) + 824);
    if (ARG(1) != 0) return;
    ARG(1) = *H(ARG(0) + 760);
    ARG(2) = ARG(1) & 0x3F0u;
    ARG(1) &= 0x380u;
    if (ARG(2) == 0) return;
    *W(ARG(0) + 824) = ARG(1);
}

SFA_FUNC(089B02A8, obj_692_from_21368_b) {
    c->r[29] -= 0x10;
    *W(c->r[29]) = c->r[16];
    *W(c->r[29] + 4) = c->r[31];
    c->r[16] = ARG(0);
    f_08821368(c);
    ARG(0) = (c->r[2] & 1) + 1u;
    *B(c->r[16] + 692) = (uint8_t)ARG(0);
    c->r[16] = *W(c->r[29]); c->r[31] = *W(c->r[29] + 4);
    c->r[29] += 0x10;
}

/* The end of a routine with the object in s0 (0x20 frame): +100 = -0x30000, then 0x088616EC (it,
   a0 + 0x15) and +262 = 1. */
SFA_FUNC(089C8344, tail_drop_then_616ec) {
    c->r[5] = 0xFFFD0000u;
    *W(c->r[16] + 100) = 0xFFFD0000u;
    ARG(1) = ARG(0) + 0x15; ARG(0) = c->r[16];
    f_088616EC(c);
    ARG(0) = 1;
    *B(c->r[16] + 262) = 1;
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): when 0x08863E1C (fighter, 0) answers yes, its +7 becomes 2 (0x20 frame, s0 the fighter). */
SFA_FUNC(0885D304, step_2_if_63e1c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    ARG(1) = 0;
    f_08863E1C(c);
    ARG(0) = 2;
    if (c->r[2] != 0) *B(c->r[16] + 7) = 2;
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x08861848 when its +373 is clear and its +760 has any of bits 4..6 (0x20 frame). */
SFA_FUNC(08908B44, call_61848_on_760_70) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 373);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) == 0) {
        ARG(1) = *H(ARG(0) + 760) & 0x70u;
        if (ARG(1) != 0) { f_08861848(c); }
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(0891A1F8, land_or_go_235_7) { land_or_go(c, 235, 7, 0x0891A228u, 0x0891A214u); }

SFA_FUNC(08934A8C, land_or_go_73) { land_or_go(c, 73, 0, 0x08934ABCu, 0x08934AA8u); }

/* (fighter): its +7 one up, then 0x0891B994 and 0x08861848 on it (0x20 frame, s0 the fighter). */
SFA_FUNC(0891A470, step_up_b994_61848) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *B(c->r[16] + 7) + 1u;
    *W(c->r[29] + 20) = c->r[31];
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    f_0891B994(c);
    ARG(0) = c->r[16];
    f_08861848(c);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): anything holding it: the round state's (0x092E1228) +13 and +7, the byte 0x08E75936 and
   its own +824, or-ed together. */
SFA_FUNC(0892CD1C, fighter_any_hold) {
    ARG(2) = (uint32_t)S8(0x092E1228u + 13);
    ARG(3) = (uint32_t)S8(0x08E75910u + 38);
    ARG(1) = (uint32_t)S8(0x092E1228u + 7);
    ARG(2) |= ARG(3);
    c->r[2] = *W(ARG(0) + 824);
    ARG(0) = ARG(2) | ARG(1);
    c->r[2] |= ARG(0);
}

/* (fighter): +7 and +696 cleared, +196 = 1, +197 = 2, then 0x0886163C on (fighter, 4) (0x20 frame). */
SFA_FUNC(0892E220, restart_2_then_6163c_4) {
    c->r[29] -= 0x20;
    ARG(1) = 1;
    *B(ARG(0) + 7) = 0;
    ARG(2) = 2;
    *B(ARG(0) + 196) = 1;
    *B(ARG(0) + 197) = 2;
    *B(ARG(0) + 696) = 0;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = 4;
    f_0886163C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): moved on both axes (x by +96, y by +100), +100 then grows by +108. */
SFA_FUNC(08932B24, obj_move_xy) {
    gaddr o = ARG(0);
    ARG(2) = *W(o + 96);
    ARG(3) = *W(o + 20);
    ARG(1) = *W(o + 16) + ARG(2);
    ARG(2) = *W(o + 100);
    *W(o + 16) = ARG(1);
    ARG(1) = *W(o + 108);
    ARG(3) += ARG(2);
    *W(o + 20) = ARG(3);
    ARG(1) = ARG(2) + ARG(1);
    *W(o + 100) = ARG(1);
}

/* (fighter): when its +77 is 2: its +7 one up, +77 cleared, +656 = 0x17. */
SFA_FUNC(089340D8, fighter_77_done) {
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    if (ARG(1) != 2) return;
    ARG(1) = *B(ARG(0) + 7) + 1u;
    *B(ARG(0) + 7) = (uint8_t)ARG(1);
    *B(ARG(0) + 77) = 0;
    *B(ARG(0) + 656) = 0x17;
}

/* (obj): the 16 words from +0x350 and the two at +0x3B0 cleared (a0 left at +0x3B4, a1 = 16, a2 past
   the 16, a3 = 0). */
SFA_FUNC(089406EC, clear_16_words_and_3b0) {
    gaddr o = ARG(0), p = o + 0x350;
    for (int i = 0; i < 16; i++, p += 4) *W(p) = 0;
    ARG(1) = 16; ARG(2) = p; ARG(3) = 0;
    *W(o + 0x3B0) = 0;
    *W(o + 0x3B4) = 0;
    ARG(0) = o + 0x3B4;
}

SFA_FUNC(08947B70, go_then_469c_a) { go_then_if_landed(c, f_0886469C, 0x08947B84u); }

/* The half-word that the low four bits of 0x08821368's answer pick at 0x08A79374 (0x10 frame). */
SFA_FUNC(0894C268, pick_9374) {
    c->r[29] -= 0x10;
    *W(c->r[29]) = c->r[31];
    f_08821368(c);
    c->r[5] = 0x08A79374u;
    ARG(0) = (c->r[2] & 0xF) * 2u + 0x08A79374u;
    c->r[2] = *H(ARG(0));
    c->r[31] = *W(c->r[29]);
    c->r[29] += 0x10;
}

/* (fighter): its +7 one up unless its +77 is below zero, then 0x08861848 (0x20 frame). */
SFA_FUNC(08968558, step_7_up_unless_77_neg) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)ARG(1) >= 0) {
        ARG(1) = *B(ARG(0) + 7) + 1u;
        *B(ARG(0) + 7) = (uint8_t)ARG(1);
    }
    f_08861848(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(0896A1E8, land_or_go_282) { land_or_go(c, 282, 0, 0x0896A218u, 0x0896A204u); }

/* The end of a routine with s0, s1 kept (0x20 frame): 0x088D3A64 on (s0, 4 when its +508 is below
   66, else 5). */
SFA_FUNC(089B4D44, tail_3a64_by_508) {
    c->r[5] = (int32_t)S16(c->r[16] + 508) < 66;
    ARG(1) = c->r[5] != 0 ? 4 : 5;
    ARG(0) = c->r[16];
    f_088D3A64(c);
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

SFA_FUNC(089B4E78, tail_3a64_by_508_70) { tail_3a64_by_508_below(c, 70, 0xA, 0xB, 0x089B4E98u); }

SFA_FUNC(089BBEC0, tail_land_reset_b) { tail_land_reset(c, f_088D2DBC, f_088D36D0, 0x089BBECCu); }

SFA_FUNC(089C92F0, d3ec0_then_469c_c) { d3ec0_then_if_landed(c, 0x089C9304u); }

/* (fighter): its +7 one up, then 0x0886B144 (fighter, 0x5D) and 0x08861848 (0x20 frame, s0). */
SFA_FUNC(08912C48, step_up_b144_5d_then_61848) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *B(c->r[16] + 7) + 1u;
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    *W(c->r[29] + 20) = c->r[31];
    ARG(1) = 0x5D;
    f_0886B144(c);
    ARG(0) = c->r[16];
    f_08861848(c);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): landed (+75 below zero), its owner's (+92) +543 = 5 and 0x08864740; otherwise
   0x08861848 (0x20 frame; the owner left in a1). */
SFA_FUNC(0892738C, landed_owner_543_or_go) {
    c->r[29] -= 0x20;
    ARG(2) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = *W(ARG(0) + 92);
    if ((int32_t)ARG(2) < 0) {
        ARG(2) = 5;
        *B(ARG(1) + 543) = 5;
        f_08864740(c);
    } else {
        f_08861848(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): with its +77 set, +16 moved by +96; then 0x08861848 (0x20 frame). */
SFA_FUNC(0892CB00, move_x_if_77_then_61848) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) != 0) {
        ARG(2) = *W(ARG(0) + 96);
        ARG(1) = *W(ARG(0) + 16) + ARG(2);
        *W(ARG(0) + 16) = ARG(1);
    }
    f_08861848(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): by bit 1 of its +752: +78 = 0 and speed -0x30000, or +78 = 2 and speed 0x20000; the
   speed turned round when its +11 is set, then stored at +96. */
SFA_FUNC(0892DFA8, fighter_78_and_speed_by_752) {
    ARG(2) = *H(ARG(0) + 752);
    ARG(3) = ARG(2) & 2;
    if (ARG(3) != 0) { ARG(1) = 0; ARG(2) = 0xFFFD0000u; }
    else { ARG(1) = 2; ARG(2) = 0x20000; }
    ARG(3) = *B(ARG(0) + 11);
    *B(ARG(0) + 78) = (uint8_t)ARG(1);
    if (ARG(3) != 0) ARG(2) = 0u - ARG(2);
    *W(ARG(0) + 96) = ARG(2);
}

SFA_FUNC(08932E10, step_up_60_turn_then_6163c_b) {
    c->r[29] -= 0x20;
    ARG(1) = *B(ARG(0) + 7) + 1u;
    *B(ARG(0) + 7) = (uint8_t)ARG(1);
    ARG(2) = 0x3C;
    ARG(1) = (uint32_t)S8(ARG(0) + 697);
    *H(ARG(0) + 82) = 0x3C;
    *B(ARG(0) + 11) = (uint8_t)ARG(1);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = 0;
    f_0886163C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(0893A390, owner_536_down_then_230f4_b) {
    c->r[29] -= 0x20;
    ARG(1) = *W(ARG(0) + 88);
    ARG(2) = *B(ARG(1) + 536) - 1u;
    *B(ARG(1) + 536) = (uint8_t)ARG(2);
    ARG(2) &= 0xFF;
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(2) == 0) *W(ARG(1) + 228) = 0;
    f_088230F4(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* The end of a routine with s0..s2 kept (0x20 frame): 0x0886B144 (s0, 1), its +7 one up, then
   0x088616EC (s0, 5). */
SFA_FUNC(08940068, tail_b144_step_up_616ec) {
    ARG(0) = c->r[16]; ARG(1) = 1;
    f_0886B144(c);
    c->r[5] = *B(c->r[16] + 7) + 1u;
    ARG(0) = c->r[16];
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    ARG(1) = 5;
    f_088616EC(c);
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (fighter): landed (+75 below zero), +6 = 4 and 0x0886163C (fighter, 0x30); otherwise 0x08861848
   (0x20 frame). */
SFA_FUNC(08947824, landed_6_is_4_or_go) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    int air = (int32_t)ARG(1) >= 0;
    ARG(1) = 4;
    if (!air) {
        *B(ARG(0) + 6) = 4;
        ARG(1) = 0x30;
        f_0886163C(c);
    } else {
        f_08861848(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* The end of a routine with the object in s0 (0x20 frame): its +7 one up, +20 = a0 << 16, +73
   cleared, then 0x0887C614 and 0x088616EC (s0, 0x55). */
SFA_FUNC(0894B720, tail_step_up_place_then_c614) {
    c->r[5] = *B(c->r[16] + 7) + 1u;
    ARG(0) <<= 16;
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    *W(c->r[16] + 20) = ARG(0);
    *B(c->r[16] + 73) = 0;
    ARG(0) = c->r[16];
    f_0887C614(c);
    ARG(0) = c->r[16]; ARG(1) = 0x55;
    f_088616EC(c);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

SFA_FUNC(0894B75C, landed_owner_543_cbcc_a) { landed_owner_543_cbcc(c, 0x0894B77Cu, 0x0894B790u); }

SFA_FUNC(0894C1A4, landed_owner_543_cbcc_b) { landed_owner_543_cbcc(c, 0x0894C1C4u, 0x0894C1D8u); }

/* (fighter): its +7 one up, +262 = 1, +644 = 2, then 0x088616EC (fighter, 0x26) (0x20 frame). */
SFA_FUNC(08964C54, step_up_262_644_then_616ec) {
    c->r[29] -= 0x20;
    ARG(1) = *B(ARG(0) + 7) + 1u;
    ARG(2) = 1;
    *B(ARG(0) + 7) = (uint8_t)ARG(1);
    ARG(1) = 2;
    *B(ARG(0) + 262) = 1;
    *B(ARG(0) + 644) = 2;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = 0x26;
    f_088616EC(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(08998DC0, go_then_469c_bit7_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75) & 0x80u;
    if (ARG(0) != 0) { ARG(0) = c->r[16]; f_0886469C(c); }
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

SFA_FUNC(08998E30, up_6_turn_then_6163c_b) {
    c->r[29] -= 0x20;
    ARG(2) = (uint32_t)S8(ARG(0) + 697);
    *B(ARG(0) + 6) = (uint8_t)(*B(ARG(0) + 6) + 1u);
    *B(ARG(0) + 11) = (uint8_t)ARG(2);
    *B(ARG(0) + 197) = 0;
    *B(ARG(0) + 196) = 0;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = 0;
    f_0886163C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): landed (+75 below zero), it turns round (+11 flips) and 0x0886469C; otherwise
   0x08861848 (0x20 frame). */
SFA_FUNC(0899C7B8, landed_turn_or_go) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)ARG(1) < 0) {
        ARG(2) = *B(ARG(0) + 11) ^ 1u;
        *B(ARG(0) + 11) = (uint8_t)ARG(2);
        f_0886469C(c);
    } else {
        f_08861848(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): its +692 becomes 1 + 0x08821368's answer modulo 6 (signed) (0x10 frame, s0 at +0). */
SFA_FUNC(0899CCC0, fighter_692_random_6) {
    c->r[29] -= 0x10;
    *W(c->r[29]) = c->r[16];
    *W(c->r[29] + 4) = c->r[31];
    c->r[16] = ARG(0);
    f_08821368(c);
    ARG(0) = 6;
    DIV(c, c->r[2], ARG(0));
    ARG(0) = c->hi + 1u;
    *B(c->r[16] + 692) = (uint8_t)ARG(0);
    c->r[16] = *W(c->r[29]); c->r[31] = *W(c->r[29] + 4);
    c->r[29] += 0x10;
}

SFA_FUNC(089B4D0C, tail_3a64_by_508_32) { tail_3a64_by_508_below(c, 32, 0, 1, 0x089B4D64u); }

SFA_FUNC(089B4E40, tail_3a64_by_508_48a) { tail_3a64_by_508_below(c, 48, 6, 7, 0x089B4E98u); }

SFA_FUNC(089B8E68, tail_3a64_by_508_48b) { tail_3a64_by_508_below(c, 48, 6, 7, 0x089B8EECu); }

SFA_FUNC(089BF900, go_then_clear_591_469c_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) {
        *B(c->r[16] + 591) = 0;
        ARG(0) = c->r[16]; f_0886469C(c);
    }
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): a pending push at +76 is applied to +18 the way +11 faces (back when clear), then cleared. */
SFA_FUNC(088D3F24, obj_apply_push_76) {
    ARG(2) = (uint32_t)S8(ARG(0) + 76);
    if (ARG(2) == 0) return;
    ARG(3) = *B(ARG(0) + 11);
    ARG(1) = (uint32_t)S16(ARG(0) + 18);
    ARG(1) = ARG(3) != 0 ? ARG(1) + ARG(2) : ARG(1) - ARG(2);
    *H(ARG(0) + 18) = (uint16_t)ARG(1);
    *B(ARG(0) + 76) = 0;
}

SFA_FUNC(088F11A8, landed_turn_or_go_b) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)ARG(1) < 0) {
        ARG(2) = *B(ARG(0) + 11) ^ 1u;
        *B(ARG(0) + 11) = (uint8_t)ARG(2);
        f_0886469C(c);
    } else {
        f_08861848(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): its +6 becomes 2 unless the round state's (0x092E1228) +36 or +28 is set; then
   0x08861848 (0x20 frame). */
SFA_FUNC(08901094, step_6_is_2_unless_round) {
    c->r[29] -= 0x20;
    ARG(1) = 0x092E1228u;
    ARG(2) = (uint32_t)S8(0x092E1228u + 36);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(2) == 0) {
        ARG(1) = (uint32_t)S8(0x092E1228u + 28);
        int set = ARG(1) != 0;
        ARG(1) = 2;
        if (!set) *B(ARG(0) + 6) = 2;
    }
    f_08861848(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(08912D94, by_62004_d) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08862004(c);
    ARG(0) = c->r[16];
    if (c->r[2] == 0) { f_08861848(c); }
    else { f_0886469C(c); }
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): its +82 count one down; at zero its +7 goes one up and its x speeds (+96, +104) stop. */
SFA_FUNC(08912DD8, count_82_then_stop) {
    ARG(1) = (uint32_t)S16(ARG(0) + 82) - 1u;
    ARG(2) = ARG(1) << 16;
    *H(ARG(0) + 82) = (uint16_t)ARG(1);
    ARG(1) = (uint32_t)((int32_t)ARG(2) >> 16);
    if (ARG(1) != 0) return;
    ARG(1) = *B(ARG(0) + 7);
    *W(ARG(0) + 96) = 0;
    ARG(1) += 1;
    *B(ARG(0) + 7) = (uint8_t)ARG(1);
    *W(ARG(0) + 104) = 0;
}

/* (fighter): landed (+75 below zero), its owner's (+92) +656 and its own +235 and +7 cleared, then
   0x0886469C; otherwise 0x08861848 (0x20 frame). */
SFA_FUNC(0891A1B4, landed_reset_owner_656) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)ARG(1) < 0) {
        ARG(2) = *W(ARG(0) + 92);
        *B(ARG(2) + 656) = 0;
        *B(ARG(0) + 235) = 0;
        *B(ARG(0) + 7) = 0;
        f_0886469C(c);
    } else {
        f_08861848(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): landed (+75 below zero), +0x33C, +7 and +235 cleared and 0x08864740; otherwise
   0x08861848 (0x20 frame; a1 left at fighter + 0x334). */
SFA_FUNC(0891AE20, landed_reset_33c) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    int landed = (int32_t)ARG(1) < 0;
    ARG(1) = ARG(0) + 0x334;
    if (landed) {
        *B(ARG(1) + 8) = 0;
        *B(ARG(0) + 7) = 0;
        *B(ARG(0) + 235) = 0;
        f_08864740(c);
    } else {
        f_08861848(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): +696 = 1, then the handler its +7 picks from the table at 0x08A66CF4 (0x20 frame). */
SFA_FUNC(089203B4, mark_696_then_step_6cf4) {
    c->r[29] -= 0x20;
    ARG(1) = *B(ARG(0) + 7);
    ARG(2) = 1;
    *B(ARG(0) + 696) = 1;
    ARG(2) = 0x08A66CF4u;
    ARG(1) = *W((ARG(1) << 2) + 0x08A66CF4u);
    *W(c->r[29] + 16) = c->r[31];
    rt_call_indirect(c, ARG(1));
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(08932694, landed_turn_i) { landed_turn(c, 0x089326B8u, 0x089326CCu); }

/* (fighter): unless its +77 is set, its +7 one up and +73 = 1; then 0x08861848 (0x20 frame). */
SFA_FUNC(08926A40, step_up_73_unless_77) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) == 0) {
        ARG(1) = *B(ARG(0) + 7) + 1u;
        ARG(2) = 1;
        *B(ARG(0) + 7) = (uint8_t)ARG(1);
        *B(ARG(0) + 73) = 1;
    }
    f_08861848(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): landed (+75 below zero), its owner's (+92) +543 = 5 and 0x0886469C; otherwise
   0x08861848 (0x20 frame). */
SFA_FUNC(08930D24, landed_owner_543_469c_c) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)ARG(1) < 0) {
        ARG(1) = *W(ARG(0) + 92);
        ARG(2) = 5;
        *B(ARG(1) + 543) = 5;
        f_0886469C(c);
    } else {
        f_08861848(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}



void f_08821368(Cpu *c);
void f_088370D8(Cpu *c);
void f_0886163C(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08861BE8(Cpu *c);
void f_08862004(Cpu *c);
void f_0886469C(Cpu *c);
void f_08864740(Cpu *c);
void f_0886B144(Cpu *c);
void f_0886D468(Cpu *c);
void f_0886DB2C(Cpu *c);
void f_0887C614(Cpu *c);
void f_0887D144(Cpu *c);
void f_088D3EC0(Cpu *c);
void f_088F33FC(Cpu *c);

/* (fighter): landed (+75 below zero), it turns round (+11 flips) and `landed`; otherwise 0x08861848
   (0x20 frame). */
static void landed_turn_then(Cpu *c, GuestFn landed, uint32_t back_land, uint32_t back_go) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)ARG(1) < 0) {
        ARG(2) = *B(ARG(0) + 11) ^ 1u;
        *B(ARG(0) + 11) = (uint8_t)ARG(2);
        c->r[31] = back_land; landed(c);
    } else {
        c->r[31] = back_go; f_08861848(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): unless its +77 is set, its +7 one up and +73 = 1; then 0x08861848 (0x20 frame). */
static void step_up_73_unless_77_tails440(Cpu *c, uint32_t back) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) == 0) {
        ARG(1) = *B(ARG(0) + 7) + 1u;
        ARG(2) = 1;
        *B(ARG(0) + 7) = (uint8_t)ARG(1);
        *B(ARG(0) + 73) = 1;
    }
    c->r[31] = back; f_08861848(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): with bit 7 of its +75 (landed), +11 takes +697 and `landed`; otherwise 0x08861848 (0x20
   frame). */
static void landed7_face(Cpu *c, GuestFn landed, uint32_t back_land, uint32_t back_go) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75) & 0x80u;
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) != 0) {
        ARG(2) = (uint32_t)S8(ARG(0) + 697);
        *B(ARG(0) + 11) = (uint8_t)ARG(2);
        c->r[31] = back_land; landed(c);
    } else {
        c->r[31] = back_go; f_08861848(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): `yes` when 0x08862004 answers yes, else 0x08861848 (0x20 frame, s0). */
static void by_62004_then(Cpu *c, GuestFn yes, uint32_t back) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[31] = back; f_08862004(c);
    ARG(0) = c->r[16];
    if (c->r[2] == 0) { c->r[31] = back + 16; f_08861848(c); }
    else { c->r[31] = back + 32; yes(c); }
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): its +6 one up unless the round state's (0x092E1228) +28 is set, then 0x08861848 (0x20
   frame). Two copies. */
static void up_6_unless_round_28(Cpu *c, uint32_t back) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(0x092E1228u + 28);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) == 0) {
        ARG(1) = *B(ARG(0) + 6) + 1u;
        *B(ARG(0) + 6) = (uint8_t)ARG(1);
    }
    c->r[31] = back; f_08861848(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* How many of the two fighters (0x092E3EA0, 0x092E4338) have 10 at +338 (v0 left as it was when the
   first has not). Two copies. */
static void count_338_is_10_of(Cpu *c) {
    ARG(1) = (uint32_t)S8(0x092E3EA0u + 338);
    if (ARG(1) == 10) c->r[2] = 1;
    ARG(1) = (uint32_t)S8(0x092E4338u + 338);
    if (ARG(1) == 10) c->r[2] += 1;
}

/* (fighter): its +7 one up, then f1, f2 and 0x088616EC (fighter, n) (0x20 frame, s0). Two orders. */
static void step_up_two_then_616ec(Cpu *c, GuestFn f1, GuestFn f2, uint32_t n, uint32_t back) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    ARG(1) = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[31];
    ARG(1) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(1);
    c->r[31] = back; f1(c);
    ARG(0) = c->r[16]; c->r[31] = back + 8; f2(c);
    ARG(0) = c->r[16]; ARG(1) = n;
    c->r[31] = back + 20; f_088616EC(c);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): with its +77 set, +7 = step and 0x0886B144 (fighter, n); then 0x08861848 (0x20 frame,
   s0). Two copies. */
static void if_77_step_b144_then_go(Cpu *c, uint32_t step, uint32_t n, uint32_t back) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(1) != 0) {
        ARG(0) = step;
        *B(c->r[16] + 7) = (uint8_t)step;
        ARG(0) = c->r[16]; ARG(1) = n;
        c->r[31] = back; f_0886B144(c);
    }
    ARG(0) = c->r[16];
    c->r[31] = back + 8; f_08861848(c);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x0887C614 and 0x0886469C when 0x08862004 answers yes, else 0x08861848 (0x20 frame,
   s0). Three copies. */
static void by_62004_c614(Cpu *c, uint32_t back) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[31] = back; f_08862004(c);
    ARG(0) = c->r[16];
    if (c->r[2] == 0) { c->r[31] = back + 16; f_08861848(c); }
    else {
        c->r[31] = back + 32; f_0887C614(c);
        ARG(0) = c->r[16]; c->r[31] = back + 40; f_0886469C(c);
    }
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): landed (+75 below zero), its +6 one up and 0x0886163C (fighter, n); otherwise 0x08861848
   (0x20 frame). Two copies. */
static void landed_up_6_then_6163c(Cpu *c, uint32_t n, uint32_t back_land, uint32_t back_go) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)ARG(1) < 0) {
        ARG(2) = *B(ARG(0) + 6) + 1u;
        ARG(1) = n;
        *B(ARG(0) + 6) = (uint8_t)ARG(2);
        c->r[31] = back_land; f_0886163C(c);
    } else {
        c->r[31] = back_go; f_08861848(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): its +7 one up, then 0x0886D468, 0x088370D8, 0x0887D144 and 0x088616EC (fighter, n)
   (0x20 frame, s0). */
static void step_up_three_then(Cpu *c, uint32_t n, uint32_t back) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    ARG(1) = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[31];
    ARG(1) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(1);
    c->r[31] = back; f_0886D468(c);
    ARG(0) = c->r[16]; c->r[31] = back + 8; f_088370D8(c);
    ARG(0) = c->r[16]; c->r[31] = back + 16; f_0887D144(c);
    ARG(0) = c->r[16]; ARG(1) = n;
    c->r[31] = back + 28; f_088616EC(c);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x0887C614 and 0x0886469C when 0x08862004 answers yes, else 0x08861848 (0x20 frame, s0). */
static void by_62004_yes_c614(Cpu *c, uint32_t back) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[31] = back; f_08862004(c);
    ARG(0) = c->r[16];
    if (c->r[2] != 0) {
        c->r[31] = back + 16; f_0887C614(c);
        ARG(0) = c->r[16]; c->r[31] = back + 24; f_0886469C(c);
    } else {
        c->r[31] = back + 40; f_08861848(c);
    }
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): its +7 one up, +83 = 60, +11 takes +697, then 0x0886163C (fighter, 0) (0x20 frame;
   a2 left holding the +697). Two copies. */
static void step_up_83_turn_then_6163c(Cpu *c, uint32_t back) {
    c->r[29] -= 0x20;
    ARG(1) = *B(ARG(0) + 7) + 1u;
    ARG(2) = ARG(0) + 0x52;
    *B(ARG(0) + 7) = (uint8_t)ARG(1);
    ARG(1) = 0x3C;
    ARG(2) += 1;
    *B(ARG(2)) = 0x3C;
    ARG(2) = (uint32_t)S8(ARG(0) + 697);
    ARG(1) = 0;
    *W(c->r[29] + 16) = c->r[31];
    *B(ARG(0) + 11) = (uint8_t)ARG(2);
    c->r[31] = back; f_0886163C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): landed (+75 below zero), 0x0886469C; otherwise 0x0886DB2C and 0x088D3EC0 (0x20 frame, s0).
   Four copies. */
static void landed_469c_or_db2c_d3ec0(Cpu *c, uint32_t back_land, uint32_t back_air) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    if ((int32_t)ARG(1) < 0) { c->r[31] = back_land; f_0886469C(c); }
    else {
        c->r[31] = back_air; f_0886DB2C(c);
        ARG(0) = c->r[16]; c->r[31] = back_air + 8; f_088D3EC0(c);
    }
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x0886469C when 0x08862004 answers yes, else 0x08861848 (0x20 frame, s0). */
SFA_FUNC(08932A54, by_62004_f) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08862004(c);
    ARG(0) = c->r[16];
    if (c->r[2] != 0) { f_0886469C(c); }
    else { f_08861848(c); }
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): its +692 becomes the signed byte the low four bits of 0x08821368's answer pick at
   0x08A6DCA4 (0x10 frame, s0 at +0). */
SFA_FUNC(08932B88, fighter_692_from_dca4) {
    c->r[29] -= 0x10;
    *W(c->r[29]) = c->r[16];
    *W(c->r[29] + 4) = c->r[31];
    c->r[16] = ARG(0);
    f_08821368(c);
    c->r[5] = 0x08A6DCA4u;
    ARG(0) = (uint32_t)S8((c->r[2] & 0xF) + 0x08A6DCA4u);
    *B(c->r[16] + 692) = (uint8_t)ARG(0);
    c->r[16] = *W(c->r[29]); c->r[31] = *W(c->r[29] + 4);
    c->r[29] += 0x10;
}

/* (fighter): its +6 one up unless the round state's (0x092E1228) +28 is set, then 0x08861848 (0x20
   frame). */
SFA_FUNC(08934388, up_6_unless_round_28_c) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(0x092E1228u + 28);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) == 0) {
        ARG(1) = *B(ARG(0) + 6) + 1u;
        *B(ARG(0) + 6) = (uint8_t)ARG(1);
    }
    f_08861848(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): +696 = 1, then the handler its +7 picks from the table at 0x08A70728 (0x20 frame). */
SFA_FUNC(08934AC8, mark_696_then_step_0728) {
    c->r[29] -= 0x20;
    ARG(1) = *B(ARG(0) + 7);
    *B(ARG(0) + 696) = 1;
    ARG(2) = 0x08A70728u;
    ARG(1) = *W((ARG(1) << 2) + 0x08A70728u);
    *W(c->r[29] + 16) = c->r[31];
    rt_call_indirect(c, ARG(1));
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(08940270, landed_turn_k) { landed_turn_then(c, f_0886469C, 0x08940294u, 0x089402A8u); }

/* (fighter): unless its +77 is set, its +7 one up and +73 = 1; then 0x08861848 (0x20 frame). */
SFA_FUNC(08942B24, step_up_73_unless_77_b) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) == 0) {
        ARG(1) = *B(ARG(0) + 7) + 1u;
        ARG(2) = 1;
        *B(ARG(0) + 7) = (uint8_t)ARG(1);
        *B(ARG(0) + 73) = 1;
    }
    f_08861848(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(089684A8, step_up_73_unless_77_d) { step_up_73_unless_77_tails440(c, 0x089684D8u); }

SFA_FUNC(0897B3B0, landed7_face_469c_a) { landed7_face(c, f_0886469C, 0x0897B3D4u, 0x0897B3E8u); }

SFA_FUNC(0899CA38, by_62004_j) { by_62004_then(c, f_0886469C, 0x0899CA4Cu); }

SFA_FUNC(0899CC48, by_62004_4740) { by_62004_then(c, f_08864740, 0x0899CC5Cu); }

SFA_FUNC(08998E68, up_6_unless_round_28_e) { up_6_unless_round_28(c, 0x08998E98u); }

SFA_FUNC(089990A8, count_338_is_10_c) { count_338_is_10_of(c); }

/* (fighter): its +7 one up, bits 10..13 set in its +82, +11 takes +697, then 0x0886163C (fighter,
   0) (0x20 frame). */
SFA_FUNC(0899CD2C, step_up_82_3c00_then_6163c) {
    c->r[29] -= 0x20;
    ARG(1) = *B(ARG(0) + 7) + 1u;
    ARG(2) = (uint32_t)S16(ARG(0) + 82);
    *B(ARG(0) + 7) = (uint8_t)ARG(1);
    ARG(1) = ARG(2) | 0x3C00u;
    ARG(2) = (uint32_t)S8(ARG(0) + 697);
    *H(ARG(0) + 82) = (uint16_t)ARG(1);
    *B(ARG(0) + 11) = (uint8_t)ARG(2);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = 0;
    f_0886163C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(089C8494, step_up_70d8_d468_then_616ec) { step_up_two_then_616ec(c, f_088370D8, f_0886D468, 7, 0x089C84B4u); }

/* (obj): +6 = 8, then the handler its +7 picks from the table at 0x08AB5DC4 (0x20 frame). */
SFA_FUNC(089C8458, set_6_then_step_5dc4) {
    c->r[29] -= 0x20;
    ARG(1) = *B(ARG(0) + 7);
    *B(ARG(0) + 6) = 8;
    ARG(2) = 0x08AB5DC4u;
    ARG(1) = *W((ARG(1) << 2) + 0x08AB5DC4u);
    *W(c->r[29] + 16) = c->r[31];
    rt_call_indirect(c, ARG(1));
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): 0x088D3EC0, then its +7 one up unless its +77 is set (0x20 frame, s0). */
SFA_FUNC(089C8618, d3ec0_then_step_up_unless_77) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 7) + 1u;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
    }
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

SFA_FUNC(088F129C, if_77_step_1_b144_50) { if_77_step_b144_then_go(c, 1, 0x50, 0x088F12C8u); }

/* (fighter): steps (1, 0, 7, 0), +236 = 3, +235 = 1, then the step dispatcher 0x088F33FC (0x20
   frame). */
SFA_FUNC(088F29A0, steps_3_then_f33fc) {
    c->r[29] -= 0x20;
    *B(ARG(0) + 4) = 1; *B(ARG(0) + 5) = 0; *B(ARG(0) + 6) = 7; *B(ARG(0) + 7) = 0;
    ARG(1) = 3; ARG(2) = 1;
    *B(ARG(0) + 236) = 3;
    *W(c->r[29] + 16) = c->r[31];
    *B(ARG(0) + 235) = 1;
    f_088F33FC(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): its +82 count one down; at zero its +7 goes one up; then 0x08861848 (0x20 frame). */
SFA_FUNC(088FA018, count_82_then_step_up) {
    c->r[29] -= 0x20;
    ARG(2) = (uint32_t)S16(ARG(0) + 82) - 1u;
    ARG(3) = ARG(2) << 16;
    ARG(1) = (uint32_t)((int32_t)ARG(3) >> 16);
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = (uint16_t)ARG(2);
    if (ARG(1) == 0) {
        ARG(1) = *B(ARG(0) + 7) + 1u;
        *B(ARG(0) + 7) = (uint8_t)ARG(1);
    }
    f_08861848(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): its +82 count one down: 0x0886469C when it reaches zero, else 0x08861848. */
SFA_FUNC(088FA300, count_82_469c_or_go_g) {
    c->r[29] -= 0x20;
    ARG(2) = (uint32_t)S16(ARG(0) + 82) - 1u;
    ARG(3) = ARG(2) << 16;
    ARG(1) = (uint32_t)((int32_t)ARG(3) >> 16);
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = (uint16_t)ARG(2);
    if (ARG(1) == 0) { f_0886469C(c); }
    else { f_08861848(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): moved on both axes, each speed growing by its acceleration (+16 by +96 by +104, +20 by
   +100 by +108). */
SFA_FUNC(08900408, obj_move_xy_accel) {
    gaddr o = ARG(0);
    ARG(2) = *W(o + 96); ARG(3) = *W(o + 104);
    ARG(1) = *W(o + 16) + ARG(2);
    c->r[8] = *W(o + 20);
    *W(o + 16) = ARG(1);
    ARG(1) = ARG(2) + ARG(3);
    ARG(2) = *W(o + 100);
    *W(o + 96) = ARG(1);
    ARG(1) = *W(o + 108);
    ARG(3) = c->r[8] + ARG(2);
    *W(o + 20) = ARG(3);
    ARG(1) = ARG(2) + ARG(1);
    *W(o + 100) = ARG(1);
}

SFA_FUNC(0890C9AC, by_62004_c614_a) { by_62004_c614(c, 0x0890C9C0u); }

/* (fighter): with bit 7 of its +75 (landed), it turns round (+11 flips) and 0x0886469C; otherwise
   0x08861848 (0x20 frame). */
SFA_FUNC(089128A0, landed7_turn_or_go) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75) & 0x80u;
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) != 0) {
        ARG(2) = *B(ARG(0) + 11) ^ 1u;
        *B(ARG(0) + 11) = (uint8_t)ARG(2);
        f_0886469C(c);
    } else {
        f_08861848(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(0891FBB8, landed_up_6_then_6163c_35) { landed_up_6_then_6163c(c, 0x35, 0x0891FBE0u, 0x0891FBF4u); }

SFA_FUNC(0891FC00, landed_up_6_then_6163c_36) { landed_up_6_then_6163c(c, 0x36, 0x0891FC28u, 0x0891FC3Cu); }

SFA_FUNC(0892C190, count_82_469c_or_go_h) {
    c->r[29] -= 0x20;
    ARG(2) = (uint32_t)S16(ARG(0) + 82) - 1u;
    ARG(3) = ARG(2) << 16;
    ARG(1) = (uint32_t)((int32_t)ARG(3) >> 16);
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = (uint16_t)ARG(2);
    if (ARG(1) != 0) { f_08861848(c); }
    else { f_0886469C(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): its +197 one up, then 0x0886163C (fighter, 0); or, with its +696 set, +197 = 2 and
   0x0886163C (fighter, 1) (0x20 frame). */
SFA_FUNC(0892CDE8, up_197_then_6163c_by_696) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 197) + 1u;
    ARG(2) = (uint32_t)S8(ARG(0) + 696);
    *B(ARG(0) + 197) = (uint8_t)ARG(1);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = 0;
    if (ARG(2) != 0) {
        *B(ARG(0) + 197) = 2;
        ARG(1) = 1;
    }
    ARG(1) &= 0xFFFF;
    f_0886163C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): which of bits 4..8 of its +752 comes first: 0, 1, 2, 0x100, 0x101, or 0x102 for none. */
SFA_FUNC(0892E30C, fighter_752_first_bit) {
    ARG(0) = *H(ARG(0) + 752);
    static const uint32_t answer[4] = { 0, 1, 2, 0x100 };
    for (int i = 0; i < 4; i++) {
        ARG(1) = ARG(0) & (0x10u << i);
        c->r[2] = answer[i];
        if (ARG(1) != 0) return;
    }
    ARG(0) &= 0x100;
    c->r[2] = 0x101;
    if (ARG(0) != 0) return;
    c->r[2] = 0x102;
}

SFA_FUNC(08936924, step_up_three_then_3e) { step_up_three_then(c, 0x3E, 0x08936944u); }

SFA_FUNC(0894B310, step_up_three_then_53) { step_up_three_then(c, 0x53, 0x0894B330u); }

SFA_FUNC(08940368, by_62004_yes_c614_b) { by_62004_yes_c614(c, 0x0894037Cu); }

SFA_FUNC(0893E988, landed_step_up_616ec_17) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)ARG(1) < 0) {
        ARG(2) = *B(ARG(0) + 7) + 1u;
        ARG(1) = 0x17;
        *B(ARG(0) + 7) = (uint8_t)ARG(2);
        f_088616EC(c);
    } else {
        f_08861848(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): landed (+75 below zero), its steps become (1, 0, 0, 0); otherwise 0x08861848 (0x20 frame). */
SFA_FUNC(08947864, landed_steps_1_or_go) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    int air = (int32_t)ARG(1) >= 0;
    ARG(1) = 1;
    if (air) { f_08861848(c); }
    else { *B(ARG(0) + 4) = 1; *B(ARG(0) + 5) = 0; *B(ARG(0) + 6) = 0; *B(ARG(0) + 7) = 0; }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(0896F2EC, by_62004_yes_c614_d) { by_62004_yes_c614(c, 0x0896F300u); }

SFA_FUNC(08965394, count_82_469c_or_go_i) {
    c->r[29] -= 0x20;
    ARG(2) = (uint32_t)S16(ARG(0) + 82) - 1u;
    ARG(3) = ARG(2) << 16;
    ARG(1) = (uint32_t)((int32_t)ARG(3) >> 16);
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = (uint16_t)ARG(2);
    if (ARG(1) == 0) { f_0886469C(c); }
    else { f_08861848(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(08965A24, landed7_turn_or_go_b) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75) & 0x80u;
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) != 0) {
        ARG(2) = *B(ARG(0) + 11) ^ 1u;
        *B(ARG(0) + 11) = (uint8_t)ARG(2);
        f_0886469C(c);
    } else {
        f_08861848(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(08965B1C, if_77_step_1_b144_50_b) { if_77_step_b144_then_go(c, 1, 0x50, 0x08965B48u); }

SFA_FUNC(0896A2E0, if_77_step_1_b144_60) { if_77_step_b144_then_go(c, 1, 0x60, 0x0896A30Cu); }

/* (fighter): landed (+75 below zero), 0x08864740; otherwise 0x0886DB2C and 0x08861848 (0x20 frame,
   s0). */
SFA_FUNC(089685F0, landed_4740_or_db2c_go_c) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) { f_08864740(c); }
    else {
        f_0886DB2C(c);
        ARG(0) = c->r[16]; f_08861848(c);
    }
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): unless its +77 is set (then 0x08861848), its +7 goes one up and +73 becomes 1 (0x20
   frame). */
SFA_FUNC(0897B300, step_up_73_or_go_if_77) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) == 0) {
        ARG(1) = *B(ARG(0) + 7);
        ARG(2) = 1;
        ARG(1) += 1;
        *B(ARG(0) + 7) = (uint8_t)ARG(1);
        *B(ARG(0) + 73) = 1;
    } else {
        f_08861848(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj, fighter): unless the fighter's +77 is set, the object's +196 one up, +78 and +74 = 1; then
   0x08861BE8 on the fighter (0x20 frame). */
SFA_FUNC(08990544, mark_hit_then_61be8) {
    c->r[29] -= 0x20;
    ARG(2) = (uint32_t)S8(ARG(1) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(2) == 0) {
        ARG(2) = (uint32_t)S8(ARG(0) + 196) + 1u;
        ARG(3) = 1;
        *B(ARG(0) + 196) = (uint8_t)ARG(2);
        *B(ARG(0) + 78) = 1;
        *B(ARG(0) + 74) = 1;
    }
    ARG(0) = ARG(1);
    f_08861BE8(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(08998928, by_62004_c614_f) { by_62004_c614(c, 0x0899893Cu); }

/* (fighter): unless its +77 is set, its +7 one up and its x and y speeds stopped (+96, +100, +104);
   then 0x08861848 (0x20 frame). */
SFA_FUNC(0899CA7C, step_up_stop_unless_77) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) == 0) {
        ARG(1) = *B(ARG(0) + 7);
        *W(ARG(0) + 100) = 0;
        ARG(1) += 1;
        *B(ARG(0) + 7) = (uint8_t)ARG(1);
        *W(ARG(0) + 104) = 0;
        *W(ARG(0) + 96) = 0;
    }
    f_08861848(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(089B030C, step_up_83_turn_then_6163c_c) { step_up_83_turn_then_6163c(c, 0x089B0340u); }

SFA_FUNC(089B2890, by_62004_yes_c614_e) { by_62004_yes_c614(c, 0x089B28A4u); }

/* (fighter): its +7 one up, 0x0886D468, 0x088370D8, then 0x088616EC (fighter, its +194 + 0x28)
   (0x20 frame, s0). */
SFA_FUNC(089BC734, step_up_d468_70d8_then_616ec_194) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] += 1;
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    f_0886D468(c);
    ARG(0) = c->r[16]; f_088370D8(c);
    ARG(1) = (uint32_t)S8(c->r[16] + 194) + 0x28;
    ARG(0) = c->r[16];
    f_088616EC(c);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): 0x088D3EC0, then 0x08864740 once landed (+75 below zero), else 0x0886DB2C (0x20 frame, s0). */
SFA_FUNC(089C1A54, d3ec0_then_4740_or_db2c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    int landed = (int32_t)ARG(0) < 0;
    ARG(0) = c->r[16];
    if (landed) { f_08864740(c); }
    else { f_0886DB2C(c); }
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

SFA_FUNC(089C1A9C, landed_469c_or_db2c_d3ec0_a) { landed_469c_or_db2c_d3ec0(c, 0x089C1ABCu, 0x089C1ACCu); }

SFA_FUNC(089C8410, landed_469c_or_db2c_d3ec0_c) { landed_469c_or_db2c_d3ec0(c, 0x089C8430u, 0x089C8440u); }

SFA_FUNC(089C8810, landed_469c_or_db2c_d3ec0_d) { landed_469c_or_db2c_d3ec0(c, 0x089C8830u, 0x089C8840u); }



void f_088370D8(Cpu *c);
void f_0886163C(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08862004(Cpu *c);
void f_0886469C(Cpu *c);
void f_0886A530(Cpu *c);
void f_0886B144(Cpu *c);
void f_0886B68C(Cpu *c);
void f_0886D468(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_0886DEC8(Cpu *c);
void f_0887D144(Cpu *c);
void f_088D3EC0(Cpu *c);
void f_088D407C(Cpu *c);
void f_088D4094(Cpu *c);
void f_0891B9E0(Cpu *c);
void f_0891CDFC(Cpu *c);

static void frame_out(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out(Cpu *c) {
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): +20 moved by +100, +100 sped by +108; step 5 when that is below zero; then 0x08861848 (0x20 frame). */
static void fall_then_5(Cpu *c, uint32_t back) {
    c->r[29] -= 0x20;
    ARG(1) = *W(ARG(0) + 20);
    ARG(2) = *W(ARG(0) + 100);
    ARG(3) = *W(ARG(0) + 108);
    *W(ARG(0) + 20) = ARG(1) + ARG(2);
    ARG(1) = ARG(2) + ARG(3);
    *W(c->r[29] + 16) = c->r[31];
    *W(ARG(0) + 100) = ARG(1);
    if ((int32_t)ARG(1) < 0) { ARG(1) = 5; *B(ARG(0) + 7) = 5; }
    c->r[31] = back; f_08861848(c);
    frame_out(c);
}

/* (fighter): when bit 7 of its byte +o is set, +7 one up and 0x0886163C (fighter, k); else 0x08861848
 * (0x20 frame). */
static void up_by_bit7(Cpu *c, int o, int s8, uint32_t k, uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    ARG(1) = s8 ? (uint32_t)S8(ARG(0) + o) : *B(ARG(0) + o);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) &= 0x80;
    if (ARG(1) == 0) { c->r[31] = b2; f_08861848(c); frame_out(c); return; }
    ARG(2) = *B(ARG(0) + 7) + 1u;
    ARG(1) = k;
    *B(ARG(0) + 7) = (uint8_t)ARG(2);
    c->r[31] = b1; f_0886163C(c);
    frame_out(c);
}

/* (fighter): its count at +82 one down; when below zero, it is cleared and +7 moves on. Then f (0x20 frame). */
static void count_82_below_up_then(Cpu *c, GuestFn f, uint32_t back) {
    c->r[29] -= 0x20;
    ARG(2) = (uint32_t)S16(ARG(0) + 82) - 1;
    ARG(3) = ARG(2) << 16;
    ARG(1) = (uint32_t)((int32_t)ARG(3) >> 16);
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = (uint16_t)ARG(2);
    if ((int32_t)ARG(1) < 0) {
        ARG(1) = *B(ARG(0) + 7);
        *H(ARG(0) + 82) = 0;
        ARG(1) += 1;
        *B(ARG(0) + 7) = (uint8_t)ARG(1);
    }
    c->r[31] = back; f(c);
    frame_out(c);
}

static void tail_s0_s1(Cpu *c) {
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): 0x088D3EC0, then unless its +76 is set, +237 cleared, +7 one up and f (0x20 frame). */
static void d3ec0_unless_76_up(Cpu *c, uint32_t back, GuestFn f) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[31] = back; f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 76);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 237) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[16];
        c->r[31] = back + 0x24; f(c);
    }
    frame_s0_out(c);
}

/* As 0x088F124C (landing when 0x08862004 says so). */
static void land_if_62004_at(Cpu *c, uint32_t b0, uint32_t b_else, uint32_t b_land) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[31] = b0; f_08862004(c);
    if (c->r[2] != 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        *B(c->r[16] + 73) = 0;
        ARG(0) <<= 16;
        *W(c->r[16] + 20) = ARG(0);
        ARG(0) = c->r[16];
        c->r[31] = b_land; f_0886469C(c);
    } else {
        ARG(0) = c->r[16];
        c->r[31] = b_else; f_08861848(c);
    }
    frame_s0_out(c);
}

/* (fighter): when bit 7 of its +75 is set, 0x0886A530 then 0x0886469C; else 0x08861848 (0x20 frame). */
static void a530_469c_by_75_high(Cpu *c, uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    ARG(0) = ARG(1) & 0x80;
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) != 0) {
        ARG(0) = c->r[16]; c->r[31] = b1; f_0886A530(c);
        ARG(0) = c->r[16]; c->r[31] = b1 + 8; f_0886469C(c);
    } else {
        ARG(0) = c->r[16]; c->r[31] = b2; f_08861848(c);
    }
    frame_s0_out(c);
}

/* (fighter): its count at +82 one down; when below zero, its bit (1 << +337) set in the round's byte
 * at 0x092E1233. Two copies. */
static void count_82_below_mark(Cpu *c) {
    ARG(1) = (uint32_t)S16(ARG(0) + 82) - 1;
    ARG(2) = ARG(1) << 16;
    *H(ARG(0) + 82) = (uint16_t)ARG(1);
    ARG(1) = (uint32_t)((int32_t)ARG(2) >> 16);
    if ((int32_t)ARG(1) >= 0) return;
    ARG(0) = (uint32_t)S8(ARG(0) + 337);
    ARG(0) = 1u << (ARG(0) & 31);
    ARG(2) = (uint32_t)S8(0x092E1228u + 11);
    ARG(0) |= ARG(2);
    *B(0x092E1228u + 11) = (uint8_t)ARG(0);
}

/* (fighter): when bit 7 of its +75 is set, +828 = 1 if its owner's (+92) +112 is below zero, then
 * 0x0886469C; else 0x08861848 (0x20 frame). */
SFA_FUNC(088F0DD0, fighter_828_by_owner) {
    c->r[29] -= 0x20;
    ARG(2) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = *W(ARG(0) + 92);
    if ((int32_t)ARG(2) >= 0) { f_08861848(c); frame_out(c); return; }
    ARG(1) = (uint32_t)S16(ARG(1) + 112);
    int ahead = (int32_t)ARG(1) >= 0;
    ARG(1) = 1;
    if (!ahead) *W(ARG(0) + 828) = 1;
    f_0886469C(c);
    frame_out(c);
}

SFA_FUNC(088F941C, fall_then_5_b) { fall_then_5(c, 0x088F9454u); }

/* (fighter): when +75 is below zero, +6 = 1, its facing (+11) turned and 0x0886163C (fighter, 0x31);
 * else 0x08861848 (0x20 frame). */
SFA_FUNC(089003BC, turn_by_75) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)ARG(1) >= 0) { f_08861848(c); frame_out(c); return; }
    ARG(1) = *B(ARG(0) + 11);
    ARG(2) = 1;
    *B(ARG(0) + 6) = 1;
    ARG(1) ^= 1;
    *B(ARG(0) + 11) = (uint8_t)ARG(1);
    ARG(1) = 0x31;
    f_0886163C(c);
    frame_out(c);
}

/* (fighter): its count at +234 one down if running; when +123 is above zero it is cleared and +234
 * set from the table at 0x08A51575 by +194. */
SFA_FUNC(089033D4, fighter_count_234) {
    ARG(1) = (uint32_t)S8(ARG(0) + 234);
    int idle = ARG(1) == 0;
    ARG(1) -= 1;
    if (!idle) *B(ARG(0) + 234) = (uint8_t)ARG(1);
    ARG(1) = (uint32_t)S8(ARG(0) + 123);
    if ((int32_t)ARG(1) <= 0) return;
    ARG(1) = (uint32_t)S8(ARG(0) + 194);
    ARG(2) = 0x08A51575u;
    *B(ARG(0) + 123) = 0;
    ARG(1) = (uint32_t)S8(ARG(1) + ARG(2));
    *B(ARG(0) + 234) = (uint8_t)ARG(1);
}

/* (fighter): when +75 is below zero, the steps restarted at 1 and 0x0886163C (fighter, 0); else
 * 0x08861848 (0x20 frame). */
SFA_FUNC(08905B44, restart_by_75_b) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    int below = (int32_t)ARG(1) < 0;
    ARG(1) = 1;
    if (!below) { f_08861848(c); frame_out(c); return; }
    *B(ARG(0) + 4) = 1;
    *B(ARG(0) + 5) = 0; *B(ARG(0) + 6) = 0; *B(ARG(0) + 7) = 0;
    ARG(1) = 0;
    f_0886163C(c);
    frame_out(c);
}

/* (fighter): 0x0891B9E0, then when its +77 is set, +77 cleared and +7 one up; then 0x08861848 (0x20 frame). */
SFA_FUNC(0891B150, b9e0_then_if_77_up) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_0891B9E0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 77) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
    }
    ARG(0) = c->r[16];
    f_08861848(c);
    frame_s0_out(c);
}

/* (fighter): 0x0891B9E0, then when its +77 is set, +7 one up and 0x0891CDFC; then 0x08861848 (0x20 frame). */
SFA_FUNC(0891B198, b9e0_then_if_77_cdfc) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_0891B9E0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        c->r[5] = *B(c->r[16] + 7) + 1u;
        ARG(0) = c->r[16];
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        f_0891CDFC(c);
    }
    ARG(0) = c->r[16];
    f_08861848(c);
    frame_s0_out(c);
}

/* (obj): where it will land: its flight (x +16, y +20, speeds +96 / +100, accelerations +104 / +108)
 * run on until y reaches its floor (+132); that x kept at +0x3C0. 1 returned. */
SFA_FUNC(0893EC18, obj_landing_x) {
    c->r[11] = *W(ARG(0) + 16);
    c->r[10] = *W(ARG(0) + 96);
    c->r[9] = *W(ARG(0) + 20);
    c->r[8] = *W(ARG(0) + 100);
    c->r[7] = *W(ARG(0) + 104);
    c->r[6] = *W(ARG(0) + 108);
    c->r[5] = (uint32_t)S16(ARG(0) + 132);
    do {
        c->r[11] += c->r[10];
        c->r[9] += c->r[8];
        c->r[10] += c->r[7];
        c->r[2] = (int32_t)c->r[9] < (int32_t)c->r[5];
        c->r[8] += c->r[6];
    } while (c->r[2] == 0);
    ARG(0) += 0x3B8;
    *W(ARG(0) + 8) = c->r[11];
}

/* (fighter): the word for its move (+338) from the table at 0x08A2002C, 12 on when +192 is set and
 * 6 on when +193 is, plus twice +194. */
SFA_FUNC(089408D0, fighter_move_entry) {
    ARG(2) = 0x08A2002Cu;
    ARG(1) = *W(((uint32_t)S8(ARG(0) + 338) << 2) + ARG(2));
    ARG(2) = (uint32_t)S8(ARG(0) + 192);
    if (ARG(2) != 0) ARG(1) += 0xC;
    ARG(2) = (uint32_t)S8(ARG(0) + 193);
    if (ARG(2) != 0) ARG(1) += 6;
    ARG(0) = (uint32_t)S8(ARG(0) + 194);
    c->r[2] = ARG(1) + ARG(0) + ARG(0);
}

/* The end of a routine with the fighter in s0 (0x20 frame): its x speed (+96) turned back at a quarter,
 * +82 = 20 and +824 = a0 + 1. */
SFA_FUNC(089479C8, tail_bounce_quarter) {
    c->r[5] = *W(c->r[16] + 96);
    ARG(0) += 1;
    c->r[6] = (uint32_t)((int32_t)c->r[5] >> 2) >> 30;
    c->r[5] = (uint32_t)((int32_t)(c->r[5] + c->r[6]) >> 2);
    c->r[5] = 0 - c->r[5];
    c->r[6] = 0x14;
    *W(c->r[16] + 96) = c->r[5];
    *H(c->r[16] + 82) = 0x14;
    *W(c->r[16] + 824) = ARG(0);
    frame_s0_out(c);
}

/* (obj): one step of its flight (x +16 by +96, +96 by +104, y +20 by +100, +100 by +108); whether
 * +100 is now below zero. */
SFA_FUNC(0894CAB4, obj_fly_step) {
    ARG(1) = *W(ARG(0) + 16);
    ARG(2) = *W(ARG(0) + 96);
    ARG(3) = *W(ARG(0) + 104);
    c->r[8] = *W(ARG(0) + 20);
    *W(ARG(0) + 16) = ARG(1) + ARG(2);
    ARG(1) = ARG(2) + ARG(3);
    ARG(2) = *W(ARG(0) + 100);
    *W(ARG(0) + 96) = ARG(1);
    ARG(1) = *W(ARG(0) + 108);
    ARG(3) = c->r[8] + ARG(2);
    *W(ARG(0) + 20) = ARG(3);
    c->r[2] = ARG(2) + ARG(1);
    *W(ARG(0) + 100) = c->r[2];
    c->r[2] = (int32_t)c->r[2] < 0;
}

/* (fighter): +7 one up, 0x0886B144 (fighter, 0x4D), +282 = 1, then 0x088616EC (fighter, 2) (0x20 frame). */
SFA_FUNC(0896A1A0, up_4d_then_282) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *B(c->r[16] + 7) + 1u;
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 0x4D;
    f_0886B144(c);
    ARG(0) = 1;
    *B(c->r[16] + 282) = 1;
    ARG(0) = c->r[16];
    c->r[5] = 2;
    f_088616EC(c);
    frame_s0_out(c);
}

/* (fighter): as 0x088F6568 (the steps restarted at 1 by +75). */
SFA_FUNC(0896B7B4, restart_by_75_d) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    int ahead = (int32_t)ARG(1) >= 0;
    ARG(1) = 1;
    if (ahead) { f_08861848(c); frame_out(c); return; }
    *B(ARG(0) + 4) = 1;
    *B(ARG(0) + 5) = 0; *B(ARG(0) + 6) = 0; *B(ARG(0) + 7) = 0;
    ARG(1) = 0;
    f_0886163C(c);
    frame_out(c);
}

SFA_FUNC(08989720, up_by_10_high_42) { up_by_bit7(c, 10, 0, 0x42, 0x0898974Cu, 0x08989760u); }

SFA_FUNC(08998974, count_82_below_ddcc_b) { count_82_below_up_then(c, f_0886DDCC, 0x089989ACu); }

SFA_FUNC(08998BC4, count_82_below_dec8_b) { count_82_below_up_then(c, f_0886DEC8, 0x08998BFCu); }

/* (fighter): as 0x088FFB58, with 0x51. */
SFA_FUNC(0899C870, if_77_negative_up_51) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) {
        c->r[5] = *B(c->r[16] + 7) + 1u;
        ARG(0) = c->r[16];
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 0x51;
        f_0886B144(c);
    }
    ARG(0) = c->r[16];
    f_08861848(c);
    frame_s0_out(c);
}

/* As 0x0895A594, with 0x5F. */
SFA_FUNC(089B28DC, if_77_negative_up_b68c_5f) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) {
        c->r[5] = *B(c->r[16] + 7) + 1u;
        ARG(0) = c->r[16];
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 0x5F;
        f_0886B68C(c);
    }
    ARG(0) = c->r[16];
    f_08861848(c);
    frame_s0_out(c);
}

/* The end of a routine with the fighter in s0 (0x20 frame): its x speed (+96) turned back at a quarter,
 * +828 = 20 and +832 = a0 + 1. */
SFA_FUNC(089B45D8, tail_bounce_quarter_b) {
    c->r[5] = *W(c->r[16] + 96);
    ARG(0) += 1;
    c->r[6] = (uint32_t)((int32_t)c->r[5] >> 2) >> 30;
    c->r[5] = (uint32_t)((int32_t)(c->r[5] + c->r[6]) >> 2);
    c->r[5] = 0 - c->r[5];
    c->r[6] = 0x14;
    *W(c->r[16] + 96) = c->r[5];
    *W(c->r[16] + 828) = 0x14;
    *W(c->r[16] + 832) = ARG(0);
    frame_s0_out(c);
}

SFA_FUNC(089B6600, d3ec0_unless_76_a) { d3ec0_unless_76_up(c, 0x089B6614u, f_088D4094); }

SFA_FUNC(089BC7D0, d3ec0_unless_76_b) { d3ec0_unless_76_up(c, 0x089BC7E4u, f_088D4094); }

SFA_FUNC(089C852C, d3ec0_unless_76_c) { d3ec0_unless_76_up(c, 0x089C8540u, f_088D407C); }

/* (fighter): its facing (+11) from +697; at step 0, step 1, +656 = 0x2B and 0x0886163C (fighter, 0);
 * else 0x08861848 (0x20 frame). */
SFA_FUNC(0885F68C, face_697_or_start) {
    c->r[29] -= 0x20;
    ARG(2) = *B(ARG(0) + 7);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = (uint32_t)S8(ARG(0) + 697);
    if (ARG(2) != 0) {
        *B(ARG(0) + 11) = (uint8_t)ARG(1);
        f_08861848(c);
        frame_out(c);
        return;
    }
    ARG(2) += 1;
    ARG(3) = 0x2B;
    *B(ARG(0) + 7) = (uint8_t)ARG(2);
    *B(ARG(0) + 656) = 0x2B;
    *B(ARG(0) + 11) = (uint8_t)ARG(1);
    ARG(1) = 0;
    f_0886163C(c);
    frame_out(c);
}

/* (fighter): when 0x08862004 says so, +73 cleared, y (+20) its floor (+132) and 0x0886469C; else
 * 0x08861848 (0x20 frame). */
SFA_FUNC(088F124C, land_if_62004) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08862004(c);
    if (c->r[2] != 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        *B(c->r[16] + 73) = 0;
        ARG(0) <<= 16;
        *W(c->r[16] + 20) = ARG(0);
        ARG(0) = c->r[16];
        f_0886469C(c);
    } else {
        ARG(0) = c->r[16];
        f_08861848(c);
    }
    frame_s0_out(c);
}

/* (fighter): step 4, x (+18) 20 on (-20 for player 2, +337), +1 = 1, then 0x0886163C (fighter, 0x38) (0x20 frame). */
SFA_FUNC(089057D4, step_4_shift_20) {
    c->r[29] -= 0x20;
    ARG(1) = 4;
    *B(ARG(0) + 7) = 4;
    ARG(2) = (uint32_t)S8(ARG(0) + 337);
    ARG(1) = 0x14;
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(2) != 0) ARG(1) = 0xFFFFFFECu;
    ARG(2) = (uint32_t)S16(ARG(0) + 18);
    ARG(3) = 1;
    ARG(1) = ARG(2) + ARG(1);
    *H(ARG(0) + 18) = (uint16_t)ARG(1);
    *B(ARG(0) + 1) = 1;
    ARG(1) = 0x38;
    f_0886163C(c);
    frame_out(c);
}

/* (fighter): its count at +82, if running, one down; when it runs out, the fighter's bit (1 << +337)
 * set in the round's byte at 0x092E1233. */
SFA_FUNC(08932ED4, count_82_mark_leaf) {
    ARG(1) = (uint32_t)S16(ARG(0) + 82);
    int idle = ARG(1) == 0;
    ARG(1) -= 1;
    if (idle) return;
    ARG(2) = ARG(1) << 16;
    *H(ARG(0) + 82) = (uint16_t)ARG(1);
    ARG(1) = (uint32_t)((int32_t)ARG(2) >> 16);
    if (ARG(1) != 0) return;
    ARG(0) = (uint32_t)S8(ARG(0) + 337);
    ARG(0) = 1u << (ARG(0) & 31);
    ARG(2) = (uint32_t)S8(0x092E1228u + 11);
    ARG(0) |= ARG(2);
    *B(0x092E1228u + 11) = (uint8_t)ARG(0);
}

/* (fighter): +6 one up, +7 cleared, y (+22) 0xF0 above its floor (+132), still (+100, +108 cleared),
 * +78 = 2, then 0x0886163C (fighter, 0x31) (0x20 frame). */
SFA_FUNC(08933AA0, rise_f0_then_163c) {
    c->r[29] -= 0x20;
    ARG(1) = *B(ARG(0) + 6) + 1u;
    ARG(2) = (uint32_t)S16(ARG(0) + 132);
    *B(ARG(0) + 6) = (uint8_t)ARG(1);
    *B(ARG(0) + 7) = 0;
    ARG(1) = ARG(2) + 0xF0;
    *H(ARG(0) + 22) = (uint16_t)ARG(1);
    *W(ARG(0) + 108) = 0;
    ARG(1) = 2;
    *W(ARG(0) + 100) = 0;
    *B(ARG(0) + 78) = 2;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = 0x31;
    f_0886163C(c);
    frame_out(c);
}

/* The end of a routine with the fighter in s0 (s0, s1 kept, 0x20 frame): turned round when bit 0 of
 * +752 is set, then 0x088616EC (s0, 3) and 0x0886DDCC. */
SFA_FUNC(0894C7F0, tail_turn_by_752) {
    ARG(0) = *H(c->r[16] + 752) & 1u;
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 11) ^ 1u;
        *B(c->r[16] + 11) = (uint8_t)ARG(0);
    }
    ARG(0) = c->r[16];
    c->r[5] = 3;
    f_088616EC(c);
    ARG(0) = c->r[16];
    f_0886DDCC(c);
    tail_s0_s1(c);
}

SFA_FUNC(0896489C, a530_469c_by_75_b) { a530_469c_by_75_high(c, 0x089648C4u, 0x089648DCu); }

SFA_FUNC(08965ACC, land_if_62004_e) { land_if_62004_at(c, 0x08965AE0u, 0x08965AF0u, 0x08965B0Cu); }

/* (fighter): +7 one up, 0x0887D144, 0x0886D468, 0x088370D8, then 0x088616EC (fighter, 0x39 + its +194) (0x20 frame). */
SFA_FUNC(08976D2C, up_then_four_calls) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *B(c->r[16] + 7) + 1u;
    *W(c->r[29] + 20) = c->r[31];
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    f_0887D144(c);
    ARG(0) = c->r[16]; f_0886D468(c);
    ARG(0) = c->r[16]; f_088370D8(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16];
    c->r[5] = (c->r[5] + 0x39) & 0xFFFF;
    f_088616EC(c);
    frame_s0_out(c);
}

SFA_FUNC(089992CC, count_82_below_mark_b) { count_82_below_mark(c); }



void f_0882E264(Cpu *c);
void f_088370D8(Cpu *c);
void f_0886163C(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08861A38(Cpu *c);
void f_08861BE8(Cpu *c);
void f_0886469C(Cpu *c);
void f_0886B144(Cpu *c);
void f_0886D468(Cpu *c);
void f_0886E3CC(Cpu *c);
void f_0887C408(Cpu *c);
void f_0887D144(Cpu *c);
void f_0887E560(Cpu *c);
void f_088D31AC(Cpu *c);
void f_088D3EC0(Cpu *c);
void f_08908BA8(Cpu *c);
void f_0893E0B0(Cpu *c);

static void frame_out_tails444(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails444(Cpu *c) {
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): when bit 7 of its +75 is set, +7 one up, facing (+11) from +697 and 0x0886163C (fighter, 0);
 * else 0x08861848 (0x20 frame). */
static void face_697_by_75_high(Cpu *c, uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) &= 0x80;
    if (ARG(1) == 0) { c->r[31] = b2; f_08861848(c); frame_out_tails444(c); return; }
    ARG(1) = *B(ARG(0) + 7) + 1u;
    ARG(2) = (uint32_t)S8(ARG(0) + 697);
    *B(ARG(0) + 7) = (uint8_t)ARG(1);
    *B(ARG(0) + 11) = (uint8_t)ARG(2);
    ARG(1) = 0;
    c->r[31] = b1; f_0886163C(c);
    frame_out_tails444(c);
}

/* (fighter): +7 one up, +262 = 1, its count at +254 one down unless +80 is set, +235 and +696
 * cleared, then 0x088616EC (fighter, k) (0x20 frame). */
static void up_count_254_235_then(Cpu *c, uint32_t k, uint32_t back) {
    c->r[29] -= 0x20;
    ARG(1) = *B(ARG(0) + 7) + 1u;
    *B(ARG(0) + 7) = (uint8_t)ARG(1);
    ARG(1) = (uint32_t)S8(ARG(0) + 80);
    ARG(2) = 1;
    *W(c->r[29] + 16) = c->r[31];
    *B(ARG(0) + 262) = 1;
    if (ARG(1) == 0) {
        ARG(1) = (uint32_t)S8(ARG(0) + 254) - 1;
        *B(ARG(0) + 254) = (uint8_t)ARG(1);
    }
    *B(ARG(0) + 235) = 0;
    *B(ARG(0) + 696) = 0;
    ARG(1) = k;
    c->r[31] = back; f_088616EC(c);
    frame_out_tails444(c);
}

/* (obj, fighter): when the byte (+o of the obj, or of the fighter) is below zero, the obj's count at
 * +196 one up and 0x08861A38 (fighter, k, 1); else 0x08861BE8 (fighter) (0x20 frame). */
static void hit_or_61be8(Cpu *c, int of_fighter, int o, uint32_t k, uint32_t b_hit, uint32_t b_else) {
    c->r[29] -= 0x20;
    ARG(2) = ARG(1);
    ARG(3) = (uint32_t)S8((of_fighter ? ARG(2) : ARG(0)) + o);
    ARG(1) = ARG(0);
    *W(c->r[29] + 16) = c->r[31];
    ARG(0) = ARG(2);
    if ((int32_t)ARG(3) >= 0) { c->r[31] = b_else; f_08861BE8(c); frame_out_tails444(c); return; }
    ARG(2) = (uint32_t)S8(ARG(1) + 196) + 1;
    *B(ARG(1) + 196) = (uint8_t)ARG(2);
    ARG(1) = k;
    ARG(2) = 1;
    c->r[31] = b_hit; f_08861A38(c);
    frame_out_tails444(c);
}

/* (obj): one step of its flight (x only while +96 is set); whether +100 is now below zero. */
static void obj_fly_step_x(Cpu *c) {
    ARG(1) = *W(ARG(0) + 96);
    if (ARG(1) != 0) {
        ARG(2) = *W(ARG(0) + 16);
        ARG(3) = *W(ARG(0) + 104);
        ARG(2) += ARG(1);
        *W(ARG(0) + 16) = ARG(2);
        ARG(1) += ARG(3);
        *W(ARG(0) + 96) = ARG(1);
    }
    ARG(1) = *W(ARG(0) + 20);
    ARG(2) = *W(ARG(0) + 100);
    ARG(3) = *W(ARG(0) + 108);
    ARG(1) += ARG(2);
    *W(ARG(0) + 20) = ARG(1);
    c->r[2] = ARG(2) + ARG(3);
    *W(ARG(0) + 100) = c->r[2];
    c->r[2] = (int32_t)c->r[2] < 0;
}

/* (fighter): when +75 is below zero 0x0886469C; else 0x088D31AC when +77 is set, then 0x088D3EC0 (0x20 frame). */
static void d31ac_d3ec0_or_469c(Cpu *c, uint32_t b1, uint32_t b2, uint32_t b3) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    if ((int32_t)ARG(1) < 0) {
        ARG(0) = c->r[16]; c->r[31] = b1; f_0886469C(c);
    } else {
        ARG(0) = (uint32_t)S8(c->r[16] + 77);
        if (ARG(0) != 0) { ARG(0) = c->r[16]; c->r[31] = b2; f_088D31AC(c); }
        ARG(0) = c->r[16]; c->r[31] = b3; f_088D3EC0(c);
    }
    frame_s0_out_tails444(c);
}

SFA_FUNC(0885F1CC, face_697_by_75_a) { face_697_by_75_high(c, 0x0885F200u, 0x0885F214u); }

SFA_FUNC(0885F564, face_697_by_75_b) { face_697_by_75_high(c, 0x0885F598u, 0x0885F5ACu); }

/* (fighter): when 0x08908BA8 answers below zero, +77 cleared and +7 one up; then 0x08861848 unless
 * its +77 is below zero (0x20 frame). */
SFA_FUNC(089058EC, f8ba8_then_unless_77) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08908BA8(c);
    if ((int32_t)c->r[2] < 0) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 77) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if ((int32_t)ARG(0) >= 0) { ARG(0) = c->r[16]; f_08861848(c); }
    frame_s0_out_tails444(c);
}

/* (obj): 0x0882E264 on the word for its count (+82, one down when running) from the list at 0x08A5AEF8 (0x20 frame). */
SFA_FUNC(089125F8, e264_by_count_82) {
    c->r[29] -= 0x20;
    ARG(2) = (uint32_t)S16(ARG(0) + 82);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = 0x08A60000u;
    if (ARG(2) == 0) {
        ARG(0) = *W(0x08A5AEF8u);
        f_0882E264(c);
        frame_out_tails444(c);
        return;
    }
    ARG(2) -= 1;
    *H(ARG(0) + 82) = (uint16_t)ARG(2);
    ARG(0) = (uint32_t)S16(ARG(0) + 82);
    ARG(1) = 0x08A5AEF8u;
    ARG(0) = *W((ARG(0) << 2) + ARG(1));
    f_0882E264(c);
    frame_out_tails444(c);
}

/* (fighter): when its +77 is set, step 4 and 0x0886B144 (fighter, 0x5C); then 0x08861848 (0x20 frame). */
SFA_FUNC(08912BF4, if_77_step_4_5c) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = c->r[16]; f_08861848(c);
    } else {
        ARG(0) = 4;
        *B(c->r[16] + 7) = 4;
        ARG(0) = c->r[16]; c->r[5] = 0x5C; f_0886B144(c);
        ARG(0) = c->r[16]; f_08861848(c);
    }
    frame_s0_out_tails444(c);
}

SFA_FUNC(0893F708, up_count_254_9) { up_count_254_235_then(c, 9, 0x0893F748u); }

/* (fighter): step 0, facing (+11) from +697, +196 = 4, +197 = 1 when +696 is set (else cleared), then
 * 0x0886163C (fighter, 0xD when it is, else 0xA) (0x20 frame). */
SFA_FUNC(0892E198, restart_196_4) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 697);
    *B(ARG(0) + 7) = 0;
    ARG(2) = 4;
    *B(ARG(0) + 11) = (uint8_t)ARG(1);
    *B(ARG(0) + 196) = 4;
    *B(ARG(0) + 197) = 0;
    ARG(2) = (uint32_t)S8(ARG(0) + 696);
    *W(c->r[29] + 16) = c->r[31];
    int clear = ARG(2) == 0;
    ARG(1) = 0xA;
    if (!clear) { ARG(2) = 1; ARG(1) = 0xD; *B(ARG(0) + 197) = 1; }
    ARG(1) &= 0xFFFF;
    f_0886163C(c);
    frame_out_tails444(c);
}

/* (fighter): 0x08861848 and 0x0893E0B0; when +75 is below zero, steps 1, 1, 2, 0 and +73 cleared (0x20 frame). */
SFA_FUNC(0893EBC8, two_then_steps_by_75) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    ARG(0) = c->r[16]; f_0893E0B0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    int ahead = (int32_t)ARG(0) >= 0;
    ARG(0) = 1;
    if (!ahead) {
        *B(c->r[16] + 4) = 1;
        c->r[5] = 2;
        *B(c->r[16] + 5) = 1;
        *B(c->r[16] + 6) = 2;
        *B(c->r[16] + 7) = 0;
        *B(c->r[16] + 73) = 0;
    }
    frame_s0_out_tails444(c);
}

/* (obj): y (+20) moved by +100, +100 sped by +108; on reaching its floor (+132, compared unsigned)
 * it is set there (+22, +20 cleared). */
SFA_FUNC(0893F894, obj_fall_to_floor) {
    ARG(1) = *W(ARG(0) + 20);
    ARG(2) = *W(ARG(0) + 100);
    ARG(3) = *W(ARG(0) + 108);
    *W(ARG(0) + 20) = ARG(1) + ARG(2);
    ARG(1) = (uint32_t)S16(ARG(0) + 132);
    ARG(2) += ARG(3);
    ARG(3) = (uint32_t)S16(ARG(0) + 22);
    *W(ARG(0) + 100) = ARG(2);
    ARG(2) = ARG(1) & 0xFFFF;
    ARG(3) &= 0xFFFF;
    ARG(2) = (int32_t)ARG(2) < (int32_t)ARG(3);
    if (ARG(2) != 0) return;
    *H(ARG(0) + 22) = (uint16_t)ARG(1);
    *H(ARG(0) + 20) = 0;
}

/* The end of a routine with the fighter in s0 (s0..s2 kept, 0x20 frame): 0x0887C408 (s0, +337, the
 * half-word at 0x08A749F4), 0x0886E3CC (8, 0x10) on it and its owner (+92), then 0x0887E560. */
SFA_FUNC(0894601C, tail_c408_e3cc_e560) {
    ARG(0) = 0x08A749E4u;
    c->r[5] = (uint32_t)S8(c->r[16] + 337);
    c->r[6] = *H(0x08A749F4u);
    ARG(0) = c->r[16]; f_0887C408(c);
    ARG(0) = c->r[16]; c->r[5] = 8; c->r[6] = 0x10; f_0886E3CC(c);
    ARG(0) = *W(c->r[16] + 92); c->r[5] = 8; c->r[6] = 0x10; f_0886E3CC(c);
    ARG(0) = c->r[16]; f_0887E560(c);
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (fighter): +7 one up, 0x0886D468, 0x088370D8, 0x0887D144, then 0x088616EC (fighter, 0x4C + twice +194) (0x20 frame). */
SFA_FUNC(0894AF14, up_three_calls_4c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *B(c->r[16] + 7) + 1u;
    *W(c->r[29] + 20) = c->r[31];
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    f_0886D468(c);
    ARG(0) = c->r[16]; f_088370D8(c);
    ARG(0) = c->r[16]; f_0887D144(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194) << 1;
    ARG(0) = c->r[16];
    c->r[5] = (c->r[5] + 0x4C) & 0xFFFF;
    f_088616EC(c);
    frame_s0_out_tails444(c);
}

SFA_FUNC(08990584, hit_66_by_78) { hit_or_61be8(c, 0, 78, 0x66, 0x089905CCu, 0x089905A8u); }

SFA_FUNC(089989B8, obj_fly_step_c) { obj_fly_step_x(c); }

SFA_FUNC(089BA304, d31ac_d3ec0_or_469c_a) { d31ac_d3ec0_or_469c(c, 0x089BA324u, 0x089BA340u, 0x089BA348u); }

SFA_FUNC(089BCFD0, d31ac_d3ec0_or_469c_b) { d31ac_d3ec0_or_469c(c, 0x089BCFF0u, 0x089BD00Cu, 0x089BD014u); }

/* (fighter): +235 cleared, +7 one up, +696 cleared, +262 = 1, its count at +254 one down unless +80
 * is set, then 0x088616EC (fighter, 3) (0x20 frame). */
SFA_FUNC(089C7AE4, up_count_254_3) {
    c->r[29] -= 0x20;
    ARG(1) = *B(ARG(0) + 7);
    *B(ARG(0) + 235) = 0;
    ARG(1) += 1;
    *B(ARG(0) + 7) = (uint8_t)ARG(1);
    *B(ARG(0) + 696) = 0;
    ARG(2) = (uint32_t)S8(ARG(0) + 80);
    ARG(1) = 1;
    *W(c->r[29] + 16) = c->r[31];
    *B(ARG(0) + 262) = 1;
    if (ARG(2) == 0) {
        ARG(1) = (uint32_t)S8(ARG(0) + 254) - 1;
        *B(ARG(0) + 254) = (uint8_t)ARG(1);
    }
    ARG(1) = 3;
    f_088616EC(c);
    frame_out_tails444(c);
}



void f_08821368(Cpu *c);
void f_08822EAC(Cpu *c);
void f_08837098(Cpu *c);
void f_088370D8(Cpu *c);
void f_0886163C(Cpu *c);
void f_08861674(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08861A38(Cpu *c);
void f_08862004(Cpu *c);
void f_0886469C(Cpu *c);
void f_08864740(Cpu *c);
void f_0886B144(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0886D468(Cpu *c);
void f_0886DB2C(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_0887C614(Cpu *c);
void f_0887D144(Cpu *c);
void f_088D3558(Cpu *c);
void f_088D3EC0(Cpu *c);
void f_088FF65C(Cpu *c);
void f_0896A34C(Cpu *c);

static void frame_out_tails445(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails445(Cpu *c) {
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): when the round's +36 and +28 are both clear, +7 one up and 0x0886163C (fighter, k);
 * else 0x08861848 (0x20 frame). */
static void up_k_if_round_quiet(Cpu *c, uint32_t k, uint32_t b_up, uint32_t b_else) {
    c->r[29] -= 0x20;
    ARG(1) = 0x092E1228u;
    ARG(2) = (uint32_t)S8(0x092E1228u + 36);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(2) == 0) {
        ARG(1) = (uint32_t)S8(0x092E1228u + 28);
        if (ARG(1) == 0) {
            ARG(2) = *B(ARG(0) + 7) + 1u;
            ARG(1) = k;
            *B(ARG(0) + 7) = (uint8_t)ARG(2);
            c->r[31] = b_up; f_0886163C(c);
            frame_out_tails445(c);
            return;
        }
    }
    c->r[31] = b_else; f_08861848(c);
    frame_out_tails445(c);
}

/* (fighter): 0x08861848; y (+20) its floor (+132) when its +77 is set; then 0x08864740 when bit 7 of
 * its +75 is set (0x20 frame). Two copies. */
static void f61848_floor_then_4740(Cpu *c, uint32_t b0, uint32_t b1) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[31] = b0; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132) << 16;
        *W(c->r[16] + 20) = ARG(0);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 75) & 0x80;
    if (ARG(0) != 0) { ARG(0) = c->r[16]; c->r[31] = b1; f_08864740(c); }
    frame_s0_out_tails445(c);
}

/* (fighter): (0x088D3EC0 first when `first`); when its byte +o is set, +7 one up, +237 = -1 and
 * 0x088D3558 (fighter, k5, k6); (0x088D3EC0 last otherwise) (0x20 frame). */
static void flag_up_237_3558(Cpu *c, int first, int o, uint32_t k5, uint32_t k6, uint32_t b_d3558, uint32_t b_d3ec0) {
    c->r[29] -= 0x20;
    if (!first) ARG(1) = (uint32_t)S8(ARG(0) + o);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    int set;
    if (first) {
        c->r[31] = b_d3ec0; f_088D3EC0(c);
        ARG(0) = (uint32_t)S8(c->r[16] + o);
        set = ARG(0) != 0;
    } else set = ARG(1) != 0;
    if (set) {
        ARG(0) = *B(c->r[16] + 7) + 1u;
        ARG(1) = 0xFFFFFFFFu;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 237) = 0xFF;
        ARG(0) = c->r[16]; ARG(1) = k5; ARG(2) = k6;
        c->r[31] = b_d3558; f_088D3558(c);
    }
    if (!first) { ARG(0) = c->r[16]; c->r[31] = b_d3ec0; f_088D3EC0(c); }
    frame_s0_out_tails445(c);
}

/* (fighter): a new object 0x08822EAC (9, 0) owned by it (+88), its +73 and +10 cleared, +14 from the
 * fighter and +82 its move (+338) (0x20 frame). */
SFA_FUNC(088806B4, spawn_9_for_move) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 9;
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 0;
    f_08822EAC(c);
    *B(c->r[2] + 73) = 0;
    ARG(0) = *B(c->r[16] + 14);
    *B(c->r[2] + 14) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 338);
    *W(c->r[2] + 88) = c->r[16];
    *H(c->r[2] + 82) = (uint16_t)ARG(0);
    *B(c->r[2] + 10) = 0;
    frame_s0_out_tails445(c);
}

/* (fighter): x (+16) moved by +96, +96 sped by +104; when that stops it, +7 one up, +16 to a whole
 * pixel, +74 = 1 and 0x08861848 (0x20 frame). */
SFA_FUNC(089204F8, slide_until_still) {
    c->r[29] -= 0x20;
    ARG(1) = *W(ARG(0) + 16);
    ARG(2) = *W(ARG(0) + 96);
    ARG(3) = *W(ARG(0) + 104);
    *W(ARG(0) + 16) = ARG(1) + ARG(2);
    ARG(1) = ARG(2) + ARG(3);
    *W(c->r[29] + 16) = c->r[31];
    *W(ARG(0) + 96) = ARG(1);
    if (ARG(1) == 0) {
        ARG(1) = *B(ARG(0) + 7) + 1u;
        ARG(2) = 1;
        *B(ARG(0) + 7) = (uint8_t)ARG(1);
        *H(ARG(0) + 16) = 0;
        *B(ARG(0) + 74) = 1;
        f_08861848(c);
    }
    frame_out_tails445(c);
}

/* (fighter): when bit 7 of its +75 is set, its owner's (+92) +543 = 5 and 0x08864740; else 0x0886DB2C
 * then 0x08861848 (0x20 frame). */
SFA_FUNC(08926B84, owner_543_4740_by_75_high) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = (uint32_t)S8(c->r[16] + 75);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] &= 0x80;
    ARG(0) = *W(c->r[16] + 92);
    if (c->r[5] != 0) {
        c->r[5] = 5;
        *B(ARG(0) + 543) = 5;
        ARG(0) = c->r[16]; f_08864740(c);
    } else {
        ARG(0) = c->r[16]; f_0886DB2C(c);
        ARG(0) = c->r[16]; f_08861848(c);
    }
    frame_s0_out_tails445(c);
}

SFA_FUNC(08932DB8, up_34_if_round_quiet) { up_k_if_round_quiet(c, 0x34, 0x08932E04u, 0x08932DE8u); }

/* (fighter): when +75 is below zero, +6 one up, 0x0886163C (fighter, 0x32) and +7 cleared; else
 * 0x08861848 (0x20 frame). */
SFA_FUNC(08933BA4, up_6_32_by_75) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] >= 0) {
        ARG(0) = c->r[16]; f_08861848(c);
    } else {
        c->r[5] = *B(c->r[16] + 6) + 1u;
        ARG(0) = c->r[16];
        *B(c->r[16] + 6) = (uint8_t)c->r[5];
        c->r[5] = 0x32;
        f_0886163C(c);
        *B(c->r[16] + 7) = 0;
    }
    frame_s0_out_tails445(c);
}

/* (fighter): its +0x3BE / +0x3BF from the half-word for 0x08821368's low four bits in the table at
 * 0x08A70AC0 (high and low byte) (0x10 frame, s0 at +0, the return address at +4). */
SFA_FUNC(08939D28, fighter_3be_random) {
    c->r[29] -= 0x10;
    *W(c->r[29]) = c->r[16];
    *W(c->r[29] + 4) = c->r[31];
    c->r[16] = ARG(0);
    f_08821368(c);
    ARG(0) = c->r[2] & 0xF;
    c->r[5] = 0x08A70AC0u;
    ARG(0) = *H(ARG(0) + ARG(0) + c->r[5]);
    c->r[5] = c->r[16] + 0x3A0;
    c->r[6] = (uint32_t)((int32_t)ARG(0) >> 8);
    ARG(0) &= 0xFF;
    *B(c->r[5] + 30) = (uint8_t)c->r[6];
    *B(c->r[5] + 31) = (uint8_t)ARG(0);
    c->r[16] = *W(c->r[29]);
    c->r[31] = *W(c->r[29] + 4);
    c->r[29] += 0x10;
}

/* (fighter): +7 one up, +262 = 1, 0x0886CA2C (fighter, 5 + +194), 0x08837098, then 0x088616EC (fighter, 0x33) (0x20 frame). */
SFA_FUNC(0894A5A8, up_ca2c_by_kind_33) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7) + 1u;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    c->r[5] = 1;
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    *B(c->r[16] + 262) = 1;
    c->r[5] = ARG(0) + 5;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; f_0886CA2C(c);
    ARG(0) = c->r[16]; f_08837098(c);
    ARG(0) = c->r[16]; c->r[5] = 0x33; f_088616EC(c);
    frame_s0_out_tails445(c);
}

/* (fighter): 0x0896A34C; on reaching its floor (+132 not below y +22), +73 cleared, y set there, +20
 * cleared and 0x0886469C; else 0x08861848 (0x20 frame). */
SFA_FUNC(08969CFC, a34c_land_or_61848) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_0896A34C(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (c->r[5] == 0) {
        *B(c->r[16] + 73) = 0;
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        *H(c->r[16] + 20) = 0;
        ARG(0) = c->r[16]; f_0886469C(c);
    } else {
        ARG(0) = c->r[16]; f_08861848(c);
    }
    frame_s0_out_tails445(c);
}

/* (fighter): when its +77 is set, +7 one up and 0x0886B144 (fighter, 0x4C); else 0x08861848 and
 * 0x0886DDCC (0x20 frame). */
SFA_FUNC(08969FC4, if_77_up_4c_or_two) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        c->r[5] = *B(c->r[16] + 7) + 1u;
        ARG(0) = c->r[16];
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 0x4C;
        f_0886B144(c);
    } else {
        ARG(0) = c->r[16]; f_08861848(c);
        ARG(0) = c->r[16]; f_0886DDCC(c);
    }
    frame_s0_out_tails445(c);
}

/* (fighter): when 0x08862004 says so, +73 cleared, y (+22) its floor (+132), +20 cleared, 0x0887C614
 * and 0x0886469C; else 0x08861848 (0x20 frame). */
SFA_FUNC(0896A284, land_two_if_62004) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08862004(c);
    if (c->r[2] != 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        *B(c->r[16] + 73) = 0;
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        *H(c->r[16] + 20) = 0;
        ARG(0) = c->r[16]; f_0887C614(c);
        ARG(0) = c->r[16]; f_0886469C(c);
    } else {
        ARG(0) = c->r[16]; f_08861848(c);
    }
    frame_s0_out_tails445(c);
}

/* (fighter): when its +77 is set, it is cleared and the count at +82 one down; 0x0886469C when that
 * goes below zero, else 0x08861848 (0x20 frame). */
SFA_FUNC(0896ECF0, if_77_count_82_469c) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) != 0) {
        ARG(1) = (uint32_t)S16(ARG(0) + 82);
        *B(ARG(0) + 77) = 0;
        ARG(1) -= 1;
        ARG(2) = ARG(1) << 16;
        *H(ARG(0) + 82) = (uint16_t)ARG(1);
        ARG(1) = (uint32_t)((int32_t)ARG(2) >> 16);
        if ((int32_t)ARG(1) < 0) { f_0886469C(c); frame_out_tails445(c); return; }
    }
    f_08861848(c);
    frame_out_tails445(c);
}

/* (obj, fighter): the obj's count at +196 one up; the fighter hit (+262 = 1, +696 cleared, +656 = 0x23,
 * +573 = 0x7F, +579 = 1) and 0x08861A38 (fighter, 0x58, 1) (0x20 frame). */
SFA_FUNC(08990400, hit_58_656_23) {
    c->r[29] -= 0x20;
    ARG(2) = (uint32_t)S8(ARG(0) + 196) + 1;
    ARG(3) = 1;
    *B(ARG(0) + 196) = (uint8_t)ARG(2);
    *B(ARG(1) + 262) = 1;
    ARG(0) = 0x23;
    *B(ARG(1) + 696) = 0;
    ARG(2) = 0x7F;
    *B(ARG(1) + 656) = 0x23;
    *B(ARG(1) + 573) = 0x7F;
    *B(ARG(1) + 579) = 1;
    ARG(0) = ARG(1);
    ARG(1) = 0x58;
    *W(c->r[29] + 16) = c->r[31];
    ARG(2) = 1;
    f_08861A38(c);
    frame_out_tails445(c);
}

SFA_FUNC(08998B70, f61848_floor_4740_b) { f61848_floor_then_4740(c, 0x08998B84u, 0x08998BB4u); }

SFA_FUNC(089B65AC, d3ec0_if_76_d3558) { flag_up_237_3558(c, 1, 76, 0xFFFFFFD8u, 0x60, 0x089B65F0u, 0x089B65C0u); }

SFA_FUNC(089BC77C, if_76_d3558_then_d3ec0) { flag_up_237_3558(c, 0, 76, 0xA, 0x35, 0x089BC7B8u, 0x089BC7C0u); }

/* (fighter): when its +77 is set, +7 one up and 0x0886B144 (fighter, 0x28); else 0x088D3EC0 and
 * 0x0886DDCC (0x20 frame). */
SFA_FUNC(089B8CF8, if_77_up_28_or_two) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        c->r[5] = *B(c->r[16] + 7) + 1u;
        ARG(0) = c->r[16];
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 0x28;
        f_0886B144(c);
    } else {
        ARG(0) = c->r[16]; f_088D3EC0(c);
        ARG(0) = c->r[16]; f_0886DDCC(c);
    }
    frame_s0_out_tails445(c);
}

SFA_FUNC(089C84D8, if_76_d3558_then_d3ec0_b) { flag_up_237_3558(c, 0, 76, 0xD, 0x46, 0x089C8514u, 0x089C851Cu); }

/* (fighter): when 0x088FF65C answers not below zero, +6 one up, y (+22) its floor (+132), 0x0887C614
 * and 0x0886163C (fighter, 0x30); else 0x08861848 (0x20 frame). */
SFA_FUNC(0890035C, f65c_land_163c_30) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_088FF65C(c);
    if ((int32_t)c->r[2] >= 0) {
        ARG(0) = *B(c->r[16] + 6);
        c->r[5] = (uint32_t)S16(c->r[16] + 132);
        ARG(0) += 1;
        *B(c->r[16] + 6) = (uint8_t)ARG(0);
        *H(c->r[16] + 22) = (uint16_t)c->r[5];
        ARG(0) = c->r[16]; f_0887C614(c);
        ARG(0) = c->r[16]; c->r[5] = 0x30; f_0886163C(c);
    } else {
        ARG(0) = c->r[16]; f_08861848(c);
    }
    frame_s0_out_tails445(c);
}

/* (fighter): 0x08861848, then unless its +77 is set, +7 one up, +73 = 1 and thrown up (+100 0x50000,
 * +108 -0x4000) (0x20 frame). */
SFA_FUNC(08908978, f61848_unless_77_rise) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 7) + 1u;
        c->r[5] = 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 73) = 1;
        ARG(0) = 0x50000;
        c->r[5] = 0xFFFFC000u;
        *W(c->r[16] + 100) = 0x50000;
        *W(c->r[16] + 108) = 0xFFFFC000u;
    }
    frame_s0_out_tails445(c);
}

/* (fighter): x (+16) moved by +96, +96 sped by +104; when that stops it, +7 one up, +16 to a whole
 * pixel and +74 = 1; then 0x08861848 (0x20 frame). */
SFA_FUNC(0892270C, slide_then_61848) {
    c->r[29] -= 0x20;
    ARG(1) = *W(ARG(0) + 16);
    ARG(2) = *W(ARG(0) + 96);
    ARG(3) = *W(ARG(0) + 104);
    *W(ARG(0) + 16) = ARG(1) + ARG(2);
    ARG(1) = ARG(2) + ARG(3);
    *W(c->r[29] + 16) = c->r[31];
    *W(ARG(0) + 96) = ARG(1);
    if (ARG(1) == 0) {
        ARG(1) = *B(ARG(0) + 7) + 1u;
        ARG(2) = 1;
        *B(ARG(0) + 7) = (uint8_t)ARG(1);
        *H(ARG(0) + 16) = 0;
        *B(ARG(0) + 74) = 1;
    }
    f_08861848(c);
    frame_out_tails445(c);
}

/* (fighter): +7 one up, +262 = 1, for the computer's fighter (+373) +78 from +497; 0x08837098, then
 * 0x088616EC (fighter, 8) (0x20 frame). */
SFA_FUNC(089367D4, up_78_from_497_then_two) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 7) + 1u;
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    c->r[6] = 1;
    c->r[5] = (uint32_t)S8(ARG(0) + 373);
    *B(ARG(0) + 262) = 1;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 497);
        *B(c->r[16] + 78) = (uint8_t)ARG(0);
    }
    ARG(0) = c->r[16]; f_08837098(c);
    ARG(0) = c->r[16]; c->r[5] = 8; f_088616EC(c);
    frame_s0_out_tails445(c);
}

/* (fighter): its +0x3BC = the half-word for its +375 at 0x08A70A80 plus 0x08821368's low five bits
 * (0x10 frame, s0 at +0, s1 at +4, the return address at +8). */
SFA_FUNC(08939CD4, fighter_3bc_random) {
    c->r[29] -= 0x10;
    *W(c->r[29]) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 375);
    c->r[5] = 0x08A70A80u;
    ARG(0) = ARG(0) + ARG(0) + c->r[5];
    *W(c->r[29] + 4) = c->r[17];
    *W(c->r[29] + 8) = c->r[31];
    c->r[17] = (uint32_t)S16(ARG(0));
    f_08821368(c);
    ARG(0) = c->r[2] & 0x1F;
    ARG(0) = c->r[17] + ARG(0);
    c->r[5] = c->r[16] + 0x3A0;
    *H(c->r[5] + 28) = (uint16_t)ARG(0);
    c->r[16] = *W(c->r[29]);
    c->r[17] = *W(c->r[29] + 4);
    c->r[31] = *W(c->r[29] + 8);
    c->r[29] += 0x10;
}

/* (fighter): x (+16) moved by +96, +96 sped by +104; when that stops it, +7 one up and 0x08861674
 * (fighter, 0x36); else 0x08861848 (0x20 frame). */
SFA_FUNC(0893F634, slide_then_1674_36) {
    c->r[29] -= 0x20;
    ARG(1) = *W(ARG(0) + 16);
    ARG(2) = *W(ARG(0) + 96);
    ARG(3) = *W(ARG(0) + 104);
    *W(ARG(0) + 16) = ARG(1) + ARG(2);
    ARG(1) = ARG(2) + ARG(3);
    *W(c->r[29] + 16) = c->r[31];
    *W(ARG(0) + 96) = ARG(1);
    if (ARG(1) != 0) { f_08861848(c); frame_out_tails445(c); return; }
    ARG(2) = *B(ARG(0) + 7) + 1u;
    ARG(1) = 0x36;
    *B(ARG(0) + 7) = (uint8_t)ARG(2);
    f_08861674(c);
    frame_out_tails445(c);
}

/* (fighter): +7 one up, +0x53 = 0x32, 0x0887D144, 0x0886D468, 0x088370D8, then 0x088616EC (fighter,
 * 0x23) (0x20 frame). */
SFA_FUNC(0893F910, up_53_32_four_calls) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7) + 1u;
    c->r[5] = c->r[16] + 0x52;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = 0x32;
    c->r[5] += 1;
    *B(c->r[5]) = 0x32;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; f_0887D144(c);
    ARG(0) = c->r[16]; f_0886D468(c);
    ARG(0) = c->r[16]; f_088370D8(c);
    ARG(0) = c->r[16]; c->r[5] = 0x23; f_088616EC(c);
    frame_s0_out_tails445(c);
}

/* (fighter): 0x08861848; its count at +82 one down, and when below zero +7 one up and 0x0886163C
 * (fighter, 0x33) (0x20 frame). */
SFA_FUNC(08947B18, f61848_count_82_163c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
    c->r[5] = ARG(0) << 16;
    *H(c->r[16] + 82) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
    if ((int32_t)ARG(0) < 0) {
        c->r[5] = *B(c->r[16] + 7) + 1u;
        ARG(0) = c->r[16];
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 0x33;
        f_0886163C(c);
    }
    frame_s0_out_tails445(c);
}

/* (fighter): +7 one up, +502 = 1, 0x0886D468, 0x088370D8, 0x0887D144, then 0x088616EC (fighter,
 * 0x5C + +194) (0x20 frame). */
SFA_FUNC(0894B7D0, up_502_three_calls_5c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7) + 1u;
    c->r[5] = 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 502) = 1;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; f_0886D468(c);
    ARG(0) = c->r[16]; f_088370D8(c);
    ARG(0) = c->r[16]; f_0887D144(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16];
    c->r[5] = (c->r[5] + 0x5C) & 0xFFFF;
    f_088616EC(c);
    frame_s0_out_tails445(c);
}

/* (fighter, buttons): when it is facing (+11), the half-word at 0x08A79364 for its buttons 0x80, 0x100,
 * 0x200 (bits 0..2 of the index); else the buttons as they are. */
SFA_FUNC(0894C218, buttons_by_facing) {
    c->r[2] = ARG(1) & 0xFFFF;
    ARG(1) = *B(ARG(0) + 11);
    ARG(0) = 0;
    if (ARG(1) == 0) return;
    ARG(1) = c->r[2] & 0x80;
    if (ARG(1) != 0) ARG(0) = 1;
    ARG(1) = c->r[2] & 0x100;
    if (ARG(1) != 0) ARG(0) |= 2;
    ARG(1) = c->r[2] & 0x200;
    if (ARG(1) != 0) ARG(0) |= 4;
    ARG(1) = 0x08A79364u;
    ARG(0) = ARG(0) + ARG(0) + ARG(1);
    c->r[2] = *H(ARG(0));
}

/* (fighter): its owner (+92) thrown (speeds 0x40000, 0x20000, -0x6000, -0xC000), then 0x08861848 and
 * 0x0886DDCC (0x20 frame). */
SFA_FUNC(0896947C, throw_owner_then_two) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *W(c->r[16] + 92);
    c->r[6] = 0xFFFFA000u;
    *W(ARG(0) + 96) = 0x40000;
    *W(ARG(0) + 104) = 0xFFFFA000u;
    *W(ARG(0) + 100) = 0x20000;
    c->r[5] = 0xFFFF4000u;
    *W(ARG(0) + 108) = 0xFFFF4000u;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; f_08861848(c);
    ARG(0) = c->r[16]; f_0886DDCC(c);
    frame_s0_out_tails445(c);
}

/* (fighter): 0x0896A34C; on reaching its floor, +73 cleared, y set there, +20 cleared, 0x0887C614 and
 * 0x0886469C; else 0x08861848 (0x20 frame). */
SFA_FUNC(0896967C, a34c_land_c614) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_0896A34C(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (c->r[5] == 0) {
        *B(c->r[16] + 73) = 0;
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        *H(c->r[16] + 20) = 0;
        ARG(0) = c->r[16]; f_0887C614(c);
        ARG(0) = c->r[16]; f_0886469C(c);
    } else {
        ARG(0) = c->r[16]; f_08861848(c);
    }
    frame_s0_out_tails445(c);
}

/* (fighter): 0x08861848; then 0x0886469C when +75 is below zero, or when its +77 is 2, +77 cleared and
 * turned round (+11) (0x20 frame). */
SFA_FUNC(0896A01C, f61848_turn_if_77_2) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = c->r[16]; f_0886469C(c);
    } else {
        ARG(0) = (uint32_t)S8(c->r[16] + 77);
        c->r[5] = 2;
        if (ARG(0) == c->r[5]) {
            ARG(0) = *B(c->r[16] + 11);
            *B(c->r[16] + 77) = 0;
            ARG(0) ^= 1;
            *B(c->r[16] + 11) = (uint8_t)ARG(0);
        }
    }
    frame_s0_out_tails445(c);
}

/* (fighter): +7 one up, +262 = 1, its count at +254 one down unless +80 is set, +235 and +696 cleared,
 * +82 = 2, then 0x088616EC (fighter, 0x32) (0x20 frame). */
SFA_FUNC(0896EC9C, up_count_254_82_32) {
    c->r[29] -= 0x20;
    ARG(1) = *B(ARG(0) + 7) + 1u;
    *B(ARG(0) + 7) = (uint8_t)ARG(1);
    ARG(1) = (uint32_t)S8(ARG(0) + 80);
    ARG(2) = 1;
    *W(c->r[29] + 16) = c->r[31];
    *B(ARG(0) + 262) = 1;
    if (ARG(1) == 0) {
        ARG(1) = (uint32_t)S8(ARG(0) + 254) - 1;
        *B(ARG(0) + 254) = (uint8_t)ARG(1);
    }
    *B(ARG(0) + 235) = 0;
    ARG(1) = 2;
    *B(ARG(0) + 696) = 0;
    *H(ARG(0) + 82) = 2;
    ARG(1) = 0x32;
    f_088616EC(c);
    frame_out_tails445(c);
}



void f_088370D8(Cpu *c);
void f_0886163C(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861724(Cpu *c);
void f_08861848(Cpu *c);
void f_08861EDC(Cpu *c);
void f_08862004(Cpu *c);
void f_0886469C(Cpu *c);
void f_0886A530(Cpu *c);
void f_0886AE04(Cpu *c);
void f_0886B144(Cpu *c);
void f_0886D468(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_0886E294(Cpu *c);
void f_0886E3CC(Cpu *c);
void f_0887C614(Cpu *c);
void f_0887D144(Cpu *c);
void f_088D36D0(Cpu *c);
void f_088D3EC0(Cpu *c);
void f_089376A8(Cpu *c);
void f_089B7590(Cpu *c);

static void frame_out_tails446(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails446(Cpu *c) {
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x08861848; unless its +77 is set, +7 one up, y (+22) 8 above its floor (+132), +20
 * cleared and 0x0886B144 (fighter, 0x4C) (0x20 frame). */
static void f61848_unless_77_b144_4c_at(Cpu *c, uint32_t b0, uint32_t b1) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[31] = b0; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 7) + 1u;
        ARG(1) = (uint32_t)S16(c->r[16] + 132);
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = ARG(1) - 8;
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        *H(c->r[16] + 20) = 0;
        ARG(0) = c->r[16]; ARG(1) = 0x4C; c->r[31] = b1; f_0886B144(c);
    }
    frame_s0_out_tails446(c);
}

/* (fighter): when 0x0886AE04 (fighter, k) says so, +7 = 2 and 0x088616EC (fighter, kB); else +7 one
 * up and 0x088616EC (fighter, kA) (0x20 frame). */
static void ae04_step_2_or_up_at(Cpu *c, uint32_t k, uint32_t kA, uint32_t kB, uint32_t b1, uint32_t bA, uint32_t bB) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    ARG(1) = k; c->r[31] = b1; f_0886AE04(c);
    int yes = c->r[2] != 0;
    ARG(0) = 2;
    if (yes) {
        *B(c->r[16] + 7) = 2;
        ARG(0) = c->r[16]; ARG(1) = kB; c->r[31] = bB; f_088616EC(c);
    } else {
        ARG(1) = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        ARG(1) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(1);
        ARG(1) = kA; c->r[31] = bA; f_088616EC(c);
    }
    frame_s0_out_tails446(c);
}

/* (fighter): when its +228 is clear, +7 one up and 0x088616EC (fighter, k), else 0x08861848; then
 * 0x0886E3CC (fighter, 8, 4) (0x20 frame). Two copies. */
static void by_228_up_e3cc_at(Cpu *c, uint32_t k, uint32_t b_up, uint32_t b_else, uint32_t b3) {
    c->r[29] -= 0x20;
    ARG(1) = *W(ARG(0) + 228);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(1) == 0) {
        ARG(1) = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        ARG(1) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(1);
        ARG(1) = k; c->r[31] = b_up; f_088616EC(c);
    } else {
        ARG(0) = c->r[16]; c->r[31] = b_else; f_08861848(c);
    }
    ARG(0) = c->r[16]; ARG(1) = 8; ARG(2) = 4; c->r[31] = b3; f_0886E3CC(c);
    frame_s0_out_tails446(c);
}

/* (fighter): 0x08862004; when it says so, step s, it lands (y +20 its floor +132, +73 cleared),
 * 0x0887C614 and 0x088616EC (fighter, k); else 0x08861848 (0x20 frame). Four copies. */
static void land_step_16ec_at(Cpu *c, uint32_t s, uint32_t k, uint32_t b1, uint32_t b_else, uint32_t b2, uint32_t b3) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[31] = b1; f_08862004(c);
    if (c->r[2] == 0) {
        ARG(0) = c->r[16]; c->r[31] = b_else; f_08861848(c);
    } else {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        ARG(1) = s;
        *B(c->r[16] + 7) = (uint8_t)s;
        ARG(0) <<= 16;
        *W(c->r[16] + 20) = ARG(0);
        *B(c->r[16] + 73) = 0;
        ARG(0) = c->r[16]; c->r[31] = b2; f_0887C614(c);
        ARG(0) = c->r[16]; ARG(1) = k; c->r[31] = b3; f_088616EC(c);
    }
    frame_s0_out_tails446(c);
}

/* (fighter): when its +77 is set, +77 and +73 cleared and 0x0887C614; then 0x0886A530 and 0x0886469C
 * when bit 7 of its +75 is set, else 0x08861848 (0x20 frame). Two copies. */
static void if_77_c614_by_75_a530_at(Cpu *c, uint32_t b1, uint32_t b2, uint32_t b3, uint32_t b_else) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(1) != 0) {
        *B(c->r[16] + 77) = 0;
        *B(c->r[16] + 73) = 0;
        ARG(0) = c->r[16]; c->r[31] = b1; f_0887C614(c);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = c->r[16]; c->r[31] = b2; f_0886A530(c);
        ARG(0) = c->r[16]; c->r[31] = b3; f_0886469C(c);
    } else {
        ARG(0) = c->r[16]; c->r[31] = b_else; f_08861848(c);
    }
    frame_s0_out_tails446(c);
}

/* (fighter): when its +77 is set, +7 one up and 0x0886B144 (fighter, kB when +193 is set, else kA);
 * then 0x08861848 (0x20 frame). Two copies. */
static void if_77_b144_by_193_at(Cpu *c, uint32_t kA, uint32_t kB, uint32_t bA, uint32_t bB, uint32_t b2) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(1) != 0) {
        ARG(0) = *B(c->r[16] + 7);
        ARG(1) = (uint32_t)S8(c->r[16] + 193);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        if (ARG(1) != 0) { ARG(0) = c->r[16]; ARG(1) = kB; c->r[31] = bB; }
        else { ARG(0) = c->r[16]; ARG(1) = kA; c->r[31] = bA; }
        f_0886B144(c);
    }
    ARG(0) = c->r[16]; c->r[31] = b2; f_08861848(c);
    frame_s0_out_tails446(c);
}

/* (fighter): 0x08861848; unless its +77 is set, +237 cleared, +7 one up and +573 the byte in the table
 * given for what 0x0886E294 answers (signed or not) (0x20 frame). Two copies. */
static void f61848_up_573_at(Cpu *c, uint32_t table, int sign, uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[31] = b1; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 237) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; c->r[31] = b2; f_0886E294(c);
        ARG(0) = table;
        ARG(0) = c->r[2] + ARG(0);
        ARG(0) = sign ? (uint32_t)S8(ARG(0)) : *B(ARG(0));
        *B(c->r[16] + 573) = (uint8_t)ARG(0);
    }
    frame_s0_out_tails446(c);
}

/* (fighter): 0x08862004; when it says so, +7 one up, it lands (y +22 its floor +132, +20 and +73
 * cleared) and 0x088616EC (fighter, k); else 0x08861848 (0x20 frame). Two copies. */
static void f2004_up_land_16ec_at(Cpu *c, uint32_t k, uint32_t b1, uint32_t b_else, uint32_t b2) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[31] = b1; f_08862004(c);
    if (c->r[2] == 0) {
        ARG(0) = c->r[16]; c->r[31] = b_else; f_08861848(c);
    } else {
        ARG(0) = *B(c->r[16] + 7);
        ARG(1) = (uint32_t)S16(c->r[16] + 132);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *H(c->r[16] + 22) = (uint16_t)ARG(1);
        *H(c->r[16] + 20) = 0;
        *B(c->r[16] + 73) = 0;
        ARG(0) = c->r[16]; ARG(1) = k; c->r[31] = b2; f_088616EC(c);
    }
    frame_s0_out_tails446(c);
}

/* (fighter): 0x08861848; when bit 7 of its +77 is set, +77 cleared, +7 one up and 0x0886B144 (fighter,
 * 0x4D); else 0x0886DDCC (0x20 frame). Two copies. */
static void f61848_by_77_neg_b144_4d_at(Cpu *c, uint32_t b1, uint32_t b2, uint32_t b3) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[31] = b1; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77) & 0x80;
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 77) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; ARG(1) = 0x4D; c->r[31] = b2; f_0886B144(c);
    } else {
        ARG(0) = c->r[16]; c->r[31] = b3; f_0886DDCC(c);
    }
    frame_s0_out_tails446(c);
}

SFA_FUNC(08998B18, f61848_unless_77_b144_4c_b) { f61848_unless_77_b144_4c_at(c, 0x08998B2Cu, 0x08998B60u); }

/* (fighter): +7 one up, +828 = 3 + +194, 0x089B7590, 0x0886D468, 0x088370D8, then 0x088616EC (fighter,
 * 0x1C + +194) (0x20 frame). */
SFA_FUNC(089B654C, up_828_by_kind_four_calls) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = c->r[5] + 3;
    *W(c->r[16] + 828) = ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; f_089B7590(c);
    ARG(0) = c->r[16]; f_0886D468(c);
    ARG(0) = c->r[16]; f_088370D8(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16];
    c->r[5] += 0x1C;
    f_088616EC(c);
    frame_s0_out_tails446(c);
}

/* (fighter): 0x08862004; while its +100 is below zero, +7 one up and 0x088616EC (fighter, 9 + +194);
 * else 0x088D3EC0 (0x20 frame). */
SFA_FUNC(089C1870, f2004_up_by_kind_or_d3ec0) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08862004(c);
    ARG(0) = *W(c->r[16] + 100);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        c->r[5] += 9;
        ARG(0) = c->r[16];
        f_088616EC(c);
    } else {
        ARG(0) = c->r[16]; f_088D3EC0(c);
    }
    frame_s0_out_tails446(c);
}

/* (fighter): while its +77 is set, its count at +828 one down, and +7 one up and +74 = 1 once it is
 * below zero (nothing called); else 0x088D3EC0 (0x20 frame). */
SFA_FUNC(089C7C40, count_828_by_77) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) == 0) { f_088D3EC0(c); frame_out_tails446(c); return; }
    ARG(1) = *W(ARG(0) + 828) - 1;
    *W(ARG(0) + 828) = ARG(1);
    if ((int32_t)ARG(1) < 0) {
        ARG(1) = *B(ARG(0) + 7) + 1u;
        ARG(2) = 1;
        *B(ARG(0) + 7) = (uint8_t)ARG(1);
        *B(ARG(0) + 74) = 1;
    }
    frame_out_tails446(c);
}

/* (fighter): when the half-word at 0x08E75916 is 6, +7 one up, facing (+11) from +697, the half-word
 * at 0x08E75924 = 60 and 0x0886163C (fighter, 2); else 0x08861848 (0x20 frame). */
SFA_FUNC(0885F270, if_5916_6_face_163c_2) {
    c->r[29] -= 0x20;
    ARG(1) = 0x08E75910u;
    ARG(3) = *H(ARG(1) + 6);
    ARG(2) = 6;
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(3) != 6) { f_08861848(c); frame_out_tails446(c); return; }
    ARG(2) = *B(ARG(0) + 7);
    ARG(3) = (uint32_t)S8(ARG(0) + 697);
    ARG(2) += 1;
    *B(ARG(0) + 7) = (uint8_t)ARG(2);
    *B(ARG(0) + 11) = (uint8_t)ARG(3);
    ARG(2) = 0x3C;
    *H(ARG(1) + 20) = 0x3C;
    ARG(1) = 2;
    f_0886163C(c);
    frame_out_tails446(c);
}

/* (fighter): steps 1, 0, 3, 2, +696 cleared, 0x088D36D0, +73 and +235 cleared, then 0x0886163C
 * (fighter, 0x11) (0x20 frame). */
SFA_FUNC(088D3ABC, steps_1_0_3_2_36d0_163c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 1;
    *B(c->r[16] + 4) = 1;
    ARG(0) = 3;
    *B(c->r[16] + 5) = 0;
    c->r[5] = 2;
    *B(c->r[16] + 6) = 3;
    *B(c->r[16] + 7) = 2;
    *B(c->r[16] + 696) = 0;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; f_088D36D0(c);
    *B(c->r[16] + 73) = 0;
    *B(c->r[16] + 235) = 0;
    ARG(0) = c->r[16]; c->r[5] = 0x11; f_0886163C(c);
    frame_s0_out_tails446(c);
}

/* (fighter): its +82 one down; when its +77 is 1, +6 one up, +77 cleared and +74 = 4; else 0x08861848
 * (0x20 frame). */
SFA_FUNC(088EDFF8, down_82_if_77_next) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S16(ARG(0) + 82);
    ARG(2) = (uint32_t)S8(ARG(0) + 77);
    ARG(1) -= 1;
    *H(ARG(0) + 82) = (uint16_t)ARG(1);
    ARG(1) = 1;
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(2) != 1) { f_08861848(c); frame_out_tails446(c); return; }
    ARG(1) = *B(ARG(0) + 6) + 1u;
    ARG(2) = 4;
    *B(ARG(0) + 6) = (uint8_t)ARG(1);
    *B(ARG(0) + 77) = 0;
    *B(ARG(0) + 74) = 4;
    frame_out_tails446(c);
}

/* (fighter): 0x08862004; when it says so, it lands (+73 cleared, y +20 its floor +132) and 0x0886469C;
 * else +108 = -0x4000 once +100 is below zero, and 0x08861848 (0x20 frame). */
SFA_FUNC(089148EC, f2004_land_469c_or_fall) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08862004(c);
    if (c->r[2] != 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        *B(c->r[16] + 73) = 0;
        ARG(0) <<= 16;
        *W(c->r[16] + 20) = ARG(0);
        ARG(0) = c->r[16]; f_0886469C(c);
    } else {
        ARG(0) = *W(c->r[16] + 100);
        int up = (int32_t)ARG(0) >= 0;
        ARG(0) = 0xFFFFC000u;
        if (!up) *W(c->r[16] + 108) = ARG(0);
        ARG(0) = c->r[16]; f_08861848(c);
    }
    frame_s0_out_tails446(c);
}

/* (fighter): +7 one up, the byte at +0x33C = 0xFF, +82 = 4, +96 = 0x80000 its sign kept (-0x80000 when
 * below zero), then 0x088616EC (fighter, 9) (0x20 frame). */
SFA_FUNC(0891A804, up_96_80000_by_sign) {
    c->r[29] -= 0x20;
    ARG(1) = *B(ARG(0) + 7) + 1u;
    *B(ARG(0) + 7) = (uint8_t)ARG(1);
    ARG(2) = 0xFF;
    ARG(1) = ARG(0) + 0x334;
    *B(ARG(1) + 8) = 0xFF;
    ARG(2) = *W(ARG(0) + 96);
    ARG(1) = 4;
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = 4;
    ARG(1) = (int32_t)ARG(2) >= 0 ? 0x80000u : 0xFFF80000u;
    *W(ARG(0) + 96) = ARG(1);
    ARG(1) = 9;
    f_088616EC(c);
    frame_out_tails446(c);
}

/* (fighter): +77 and +656 cleared when +77 is set; then, when bit 7 of its +75 is set, steps 1, 0, 0,
 * 0 and 0x0886163C (fighter, 0), else 0x08861848 (0x20 frame). */
SFA_FUNC(0891FCB4, clear_77_by_75_steps_1) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) != 0) { *B(ARG(0) + 77) = 0; *B(ARG(0) + 656) = 0; }
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    int high = (int32_t)ARG(1) < 0;
    ARG(1) = 1;
    if (!high) { f_08861848(c); frame_out_tails446(c); return; }
    *B(ARG(0) + 4) = 1;
    *B(ARG(0) + 5) = 0;
    *B(ARG(0) + 6) = 0;
    *B(ARG(0) + 7) = 0;
    ARG(1) = 0;
    f_0886163C(c);
    frame_out_tails446(c);
}

SFA_FUNC(088F11EC, ae04_50_step_2_or_up) { ae04_step_2_or_up_at(c, 0x50, 0x1A, 0, 0x088F1204u, 0x088F1224u, 0x088F123Cu); }

/* (fighter): x (+16) by +96; +77 cleared when it is 4, +7 one up when it is 0x16; then 0x08861848
 * (0x20 frame). */
SFA_FUNC(089272D0, slide_by_77) {
    c->r[29] -= 0x20;
    ARG(1) = *W(ARG(0) + 16);
    ARG(2) = *W(ARG(0) + 96);
    ARG(3) = (uint32_t)S8(ARG(0) + 77);
    ARG(1) += ARG(2);
    *W(ARG(0) + 16) = ARG(1);
    ARG(1) = 4;
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(3) == 4) *B(ARG(0) + 77) = 0;
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    ARG(2) = 0x16;
    if (ARG(1) == 0x16) {
        ARG(1) = *B(ARG(0) + 7) + 1u;
        *B(ARG(0) + 7) = (uint8_t)ARG(1);
    }
    f_08861848(c);
    frame_out_tails446(c);
}

/* (fighter): 0x08861848; its count at +82 one down, and when it runs out +7 one up, +82 = 1 and +237
 * cleared (0x20 frame). */
SFA_FUNC(0892C68C, f61848_count_82_237) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
    c->r[5] = ARG(0) << 16;
    *H(c->r[16] + 82) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 1;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *H(c->r[16] + 82) = 1;
        *B(c->r[16] + 237) = 0;
    }
    frame_s0_out_tails446(c);
}

/* (fighter): the high byte of its +82 one down; 0x0886469C when it reaches zero, else 0x08861848 (0x20
 * frame). */
SFA_FUNC(0892CAA0, count_82_high_469c) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S16(ARG(0) + 82);
    ARG(2) = (uint32_t)((int32_t)ARG(1) >> 8);
    ARG(2) = (uint32_t)(int16_t)(uint16_t)ARG(2);
    ARG(2) -= 1;
    ARG(2) = (uint32_t)(int16_t)(uint16_t)ARG(2);
    ARG(3) = ARG(2) << 8;
    ARG(1) &= 0xFF;
    ARG(1) = ARG(3) | ARG(1);
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = (uint16_t)ARG(1);
    if (ARG(2) == 0) { f_0886469C(c); }
    else { f_08861848(c); }
    frame_out_tails446(c);
}

/* (fighter): +7 one up; when 0x0886AE04 (fighter, 0x1F) says so, +7 = 2 and 0x088616EC (fighter, 6),
 * else 0x088616EC (fighter, 0x2E) (0x20 frame). */
SFA_FUNC(089329F4, up_ae04_1f_6_or_2e) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *B(c->r[16] + 7) + 1u;
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 0x1F; f_0886AE04(c);
    int no = c->r[2] == 0;
    ARG(0) = c->r[16];
    if (no) { c->r[5] = 0x2E; f_088616EC(c); }
    else {
        ARG(0) = 2;
        *B(c->r[16] + 7) = 2;
        ARG(0) = c->r[16]; c->r[5] = 6; f_088616EC(c);
    }
    frame_s0_out_tails446(c);
}

/* (fighter): while the round's +36 and +28 are clear, +7 one up and 0x0886163C (fighter, 0x22 +
 * +692); else 0x08861848 (0x20 frame). */
SFA_FUNC(08932E48, quiet_round_163c_by_692) {
    c->r[29] -= 0x20;
    ARG(1) = 0x092E1228u;
    ARG(2) = (uint32_t)S8(ARG(1) + 36);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(2) == 0) {
        ARG(1) = (uint32_t)S8(ARG(1) + 28);
        if (ARG(1) == 0) {
            ARG(1) = *B(ARG(0) + 7);
            ARG(2) = (uint32_t)S8(ARG(0) + 692);
            ARG(1) += 1;
            *B(ARG(0) + 7) = (uint8_t)ARG(1);
            ARG(1) = (ARG(2) + 0x22) & 0xFFFF;
            f_0886163C(c);
            frame_out_tails446(c);
            return;
        }
    }
    f_08861848(c);
    frame_out_tails446(c);
}

/* (fighter): +6 one up, +83 = 120, then 0x0886163C (fighter, 0x28, or 0x29 when the round's +76 is
 * set) (0x20 frame). */
SFA_FUNC(089343C4, up_83_120_163c_by_76) {
    c->r[29] -= 0x20;
    ARG(1) = *B(ARG(0) + 6) + 1u;
    ARG(2) = ARG(0) + 0x52;
    *B(ARG(0) + 6) = (uint8_t)ARG(1);
    ARG(1) = 0x78;
    ARG(2) += 1;
    *B(ARG(2)) = 0x78;
    ARG(1) = (uint32_t)S8(0x092E1228u + 76);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) != 0) { ARG(1) = 0x29; }
    else { ARG(1) = 0x28; }
    f_0886163C(c);
    frame_out_tails446(c);
}

/* (fighter): 0x089376A8; once y (+22) is above its floor (+132), it lands (+73, +20 cleared, y the
 * floor), +7 one up and 0x08861724 (fighter, 0x16) (0x20 frame). */
SFA_FUNC(089346CC, f76a8_land_1724) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_089376A8(c);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (int32_t)c->r[5] < (int32_t)ARG(0);
    if (c->r[5] != 0) {
        c->r[5] = *B(c->r[16] + 7);
        *B(c->r[16] + 73) = 0;
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        *H(c->r[16] + 20) = 0;
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        ARG(0) = c->r[16]; c->r[5] = 0x16; f_08861724(c);
    }
    frame_s0_out_tails446(c);
}

/* (fighter): when bit 7 of its +75 is set, +7 one up and its speeds set (+96 0, +100 -0x10000, +104 0,
 * +108 -0x6000); then 0x08861848 and 0x0886DDCC (0x20 frame). */
SFA_FUNC(0893F2A0, by_75_up_speeds_ddcc) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) {
        ARG(0) = *B(c->r[16] + 7);
        *W(c->r[16] + 96) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *W(c->r[16] + 100) = 0xFFFF0000u;
        ARG(0) = 0xFFFFA000u;
        *W(c->r[16] + 104) = 0;
        *W(c->r[16] + 108) = ARG(0);
    }
    ARG(0) = c->r[16]; f_08861848(c);
    ARG(0) = c->r[16]; f_0886DDCC(c);
    frame_s0_out_tails446(c);
}

SFA_FUNC(0893FB18, by_228_up_24_e3cc) { by_228_up_e3cc_at(c, 0x24, 0x0893FB48u, 0x0893FB58u, 0x0893FB68u); }

SFA_FUNC(0893FD28, by_228_up_26_e3cc) { by_228_up_e3cc_at(c, 0x26, 0x0893FD58u, 0x0893FD68u, 0x0893FD78u); }

/* (fighter): 0x08861848; when its +77 is set, +7 one up, and 0x08861EDC when its owner's (+92) +112 is
 * below zero and bit 3 of +752 is set (0x20 frame). */
SFA_FUNC(08940158, f61848_if_77_up_1edc) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = *W(c->r[16] + 92);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = (uint32_t)S16(c->r[5] + 112);
        if ((int32_t)ARG(0) < 0) {
            ARG(0) = *H(c->r[16] + 752) & 8;
            if (ARG(0) != 0) { ARG(0) = c->r[16]; f_08861EDC(c); }
        }
    }
    frame_s0_out_tails446(c);
}

/* (fighter, buttons, pick): v0 = 1 when bit 0 of its +752 is set and the button the pick names is held
 * in the half-word at buttons: bit (pick's low byte + 6 when bit 2 of +752 is set + 3 when pick's
 * second byte is set). The pick is kept at the caller's 0(sp). */
SFA_FUNC(08940910, button_by_pick_752) {
    *W(c->r[29]) = ARG(2);
    ARG(0) = *H(ARG(0) + 752);
    ARG(3) = ARG(0) & 1;
    ARG(2) = 0;
    if (ARG(3) == 0) { c->r[2] = 0; return; }
    ARG(0) &= 4;
    c->r[2] = 1;
    if (ARG(0) != 0) ARG(2) = 6;
    ARG(0) = *B(c->r[29] + 1);
    if (ARG(0) != 0) ARG(2) += 3;
    ARG(0) = *B(c->r[29]);
    ARG(1) = *H(ARG(1));
    ARG(0) += ARG(2);
    ARG(0) = c->r[2] << (ARG(0) & 31);
    ARG(0) = ARG(1) & ARG(0);
    if (ARG(0) == 0) c->r[2] = 0;
}

SFA_FUNC(08945200, land_step_8_16ec_10) { land_step_16ec_at(c, 8, 0x10, 0x08945214u, 0x08945224u, 0x08945248u, 0x08945254u); }

/* (fighter): 0x08862004; once +100 is below zero, step 5 and +108 = -0x18000 (-0x12000 when +194 is
 * clear); then 0x08861848 and 0x0886DDCC (0x20 frame). */
SFA_FUNC(08945024, f2004_falling_step_5) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08862004(c);
    ARG(0) = *W(c->r[16] + 100);
    int up = (int32_t)ARG(0) >= 0;
    ARG(0) = 5;
    if (!up) {
        *B(c->r[16] + 7) = 5;
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        ARG(0) = c->r[5] != 0 ? 0xFFFE8000u : 0xFFFEE000u;
        *W(c->r[16] + 108) = ARG(0);
    }
    ARG(0) = c->r[16]; f_08861848(c);
    ARG(0) = c->r[16]; f_0886DDCC(c);
    frame_s0_out_tails446(c);
}

SFA_FUNC(0890304C, if_77_c614_by_75_a530) { if_77_c614_by_75_a530_at(c, 0x08903074u, 0x08903088u, 0x08903090u, 0x089030A0u); }

SFA_FUNC(088F1144, if_77_b144_4d_4e_61848) { if_77_b144_by_193_at(c, 0x4D, 0x4E, 0x088F117Cu, 0x088F1190u, 0x088F1198u); }

SFA_FUNC(089659C0, if_77_b144_4d_4e_61848_b) { if_77_b144_by_193_at(c, 0x4D, 0x4E, 0x089659F8u, 0x08965A0Cu, 0x08965A14u); }

SFA_FUNC(08965A6C, ae04_50_step_2_or_up_b) { ae04_step_2_or_up_at(c, 0x50, 0x1A, 0, 0x08965A84u, 0x08965AA4u, 0x08965ABCu); }

SFA_FUNC(0896A224, ae04_60_step_2_or_up) { ae04_step_2_or_up_at(c, 0x60, 6, 0x2C, 0x0896A23Cu, 0x0896A274u, 0x0896A254u); }

/* (fighter): +7 one up, its speeds set (+100 0x40000, +108 -0x6000, +96 0), 0x0886D468, 0x088370D8,
 * 0x0887D144, then 0x088616EC (fighter, 0x1C) (0x20 frame). */
SFA_FUNC(089645D4, up_jump_40000_16ec_1c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7) + 1u;
    c->r[5] = 0x40000;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = 0xFFFFA000u;
    *W(c->r[16] + 100) = 0x40000;
    *W(c->r[16] + 108) = 0xFFFFA000u;
    *W(c->r[16] + 96) = 0;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; f_0886D468(c);
    ARG(0) = c->r[16]; f_088370D8(c);
    ARG(0) = c->r[16]; f_0887D144(c);
    ARG(0) = c->r[16]; c->r[5] = 0x1C; f_088616EC(c);
    frame_s0_out_tails446(c);
}

SFA_FUNC(089646A8, f61848_up_573_by_e294) { f61848_up_573_at(c, 0x08A8A974u, 1, 0x089646BCu, 0x089646E0u); }

SFA_FUNC(08976DF0, f61848_up_573_by_e294_b) { f61848_up_573_at(c, 0x08A90224u, 0, 0x08976E04u, 0x08976E28u); }

SFA_FUNC(08976FAC, f2004_up_land_16ec_3f) { f2004_up_land_16ec_at(c, 0x3F, 0x08976FC0u, 0x08976FD0u, 0x08976FFCu); }

SFA_FUNC(08998CEC, f61848_by_77_neg_b144_4d_b) { f61848_by_77_neg_b144_4d_at(c, 0x08998D00u, 0x08998D2Cu, 0x08998D3Cu); }

/* (fighter): its count at +96 one down; +6 one up once it is below zero (+196 cleared) or while its
 * partner's (+600) +112 is below zero; then 0x08861848 (0x20 frame). */
SFA_FUNC(08998F40, count_96_or_partner_112) {
    c->r[29] -= 0x20;
    ARG(1) = *W(ARG(0) + 600);
    ARG(2) = *W(ARG(0) + 96);
    *W(c->r[29] + 16) = c->r[31];
    ARG(2) -= 1;
    *W(ARG(0) + 96) = ARG(2);
    if ((int32_t)ARG(2) < 0) {
        ARG(1) = *B(ARG(0) + 6);
        *B(ARG(0) + 196) = 0;
        ARG(1) += 1;
        *B(ARG(0) + 6) = (uint8_t)ARG(1);
    } else {
        ARG(1) = (uint32_t)S16(ARG(1) + 112);
        if ((int32_t)ARG(1) < 0) {
            ARG(1) = *B(ARG(0) + 6) + 1u;
            *B(ARG(0) + 6) = (uint8_t)ARG(1);
        }
    }
    f_08861848(c);
    frame_out_tails446(c);
}

/* (fighter): 0x088D3EC0; its +82 one down while above zero; at zero, when bit 7 of its +75 is set, +7
 * one up and 0x088616EC (fighter, 0x3A) (0x20 frame). */
SFA_FUNC(089BCAF8, d3ec0_down_82_by_75_3a) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_088D3EC0(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 82);
    int left = (int32_t)ARG(0) > 0;
    ARG(0) -= 1;
    if (left) *H(c->r[16] + 82) = (uint16_t)ARG(0);
    else {
        ARG(0) = (uint32_t)S8(c->r[16] + 75);
        if ((int32_t)ARG(0) < 0) {
            c->r[5] = *B(c->r[16] + 7);
            ARG(0) = c->r[16];
            c->r[5] += 1;
            *B(c->r[16] + 7) = (uint8_t)c->r[5];
            c->r[5] = 0x3A; f_088616EC(c);
        }
    }
    frame_s0_out_tails446(c);
}



void f_08821424(Cpu *c);
void f_088370D8(Cpu *c);
void f_0886163C(Cpu *c);
void f_08861674(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861724(Cpu *c);
void f_08861848(Cpu *c);
void f_08862004(Cpu *c);
void f_08863114(Cpu *c);
void f_0886469C(Cpu *c);
void f_08864740(Cpu *c);
void f_0886B144(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0886D468(Cpu *c);
void f_0886E3CC(Cpu *c);
void f_0887C408(Cpu *c);
void f_0887C614(Cpu *c);
void f_0887D144(Cpu *c);
void f_0887FD2C(Cpu *c);
void f_088D3140(Cpu *c);
void f_088D31AC(Cpu *c);
void f_088D35C0(Cpu *c);
void f_088D3EC0(Cpu *c);
void f_0892B188(Cpu *c);

static void frame_out_tails447(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails447(Cpu *c) {
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails447(Cpu *c) {
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): 0x0886469C when bit 7 of its +75 is set; else, when its +77 is set, x (+16) 0x20000 its
 * way (+11), then 0x08861848 (0x20 frame). Two copies. */
static void by_75_469c_or_step_x_at(Cpu *c, uint32_t b_469c, uint32_t b_61848) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)ARG(1) < 0) { c->r[31] = b_469c; f_0886469C(c); frame_out_tails447(c); return; }
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    if (ARG(1) != 0) {
        ARG(2) = *B(ARG(0) + 11);
        ARG(1) = ARG(2) == 0 ? 0xFFFE0000u : 0x20000u;
        ARG(2) = *W(ARG(0) + 16);
        ARG(1) = ARG(2) + ARG(1);
        *W(ARG(0) + 16) = ARG(1);
    }
    c->r[31] = b_61848; f_08861848(c);
    frame_out_tails447(c);
}

/* (fighter): 0x08862004; when it answers no, +7 one up, it lands (y +22 its floor +132; +20, +16 and
 * +73 cleared) and 0x0886163C (fighter, 0x11); else 0x08861848 (0x20 frame). */
static void f2004_no_land_163c_at(Cpu *c, uint32_t b1, uint32_t b_else, uint32_t b2) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[31] = b1; f_08862004(c);
    if (c->r[2] != 0) {
        ARG(0) = c->r[16]; c->r[31] = b_else; f_08861848(c);
    } else {
        ARG(0) = *B(c->r[16] + 7);
        ARG(1) = (uint32_t)S16(c->r[16] + 132);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *H(c->r[16] + 22) = (uint16_t)ARG(1);
        *H(c->r[16] + 20) = 0;
        *H(c->r[16] + 16) = 0;
        *B(c->r[16] + 73) = 0;
        ARG(0) = c->r[16]; ARG(1) = 0x11; c->r[31] = b2; f_0886163C(c);
    }
    frame_s0_out_tails447(c);
}

/* (fighter): when its +77 is set, +7 one up and pushed its way (+11): +96 = v, +104 = -0x8000 (or -v,
 * 0x8000 facing left); then 0x08861848 (0x20 frame). Two copies. */
static void if_77_push_way_at(Cpu *c, uint32_t v, uint32_t back) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) != 0) {
        ARG(1) = *B(ARG(0) + 7);
        ARG(2) = *B(ARG(0) + 11);
        ARG(1) += 1;
        *B(ARG(0) + 7) = (uint8_t)ARG(1);
        if (ARG(2) != 0) { ARG(1) = v; ARG(2) = 0xFFFF8000u; }
        else { ARG(1) = 0 - v; ARG(2) = 0x8000; }
        *W(ARG(0) + 96) = ARG(1);
        *W(ARG(0) + 104) = ARG(2);
    }
    c->r[31] = back; f_08861848(c);
    frame_out_tails447(c);
}

/* (fighter): its count at +82 one down; when it runs out, +7 = 2, +82 = 0x35, +237 = 1 when +81 is set
 * (else -1) and 0x0887FD2C (fighter, -6, 0x4A) (0x20 frame). Two copies. */
static void count_82_fd2c_4a_at(Cpu *c, uint32_t back) {
    c->r[29] -= 0x20;
    ARG(2) = (uint32_t)S16(ARG(0) + 82) - 1;
    ARG(3) = ARG(2) << 16;
    ARG(1) = (uint32_t)((int32_t)ARG(3) >> 16);
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = (uint16_t)ARG(2);
    if (ARG(1) == 0) {
        ARG(1) = 2;
        ARG(2) = 0x35;
        *B(ARG(0) + 7) = 2;
        *H(ARG(0) + 82) = 0x35;
        ARG(2) = (uint32_t)S8(ARG(0) + 81);
        ARG(1) = ARG(2) != 0 ? 1 : 0xFFFFFFFFu;
        *B(ARG(0) + 237) = (uint8_t)ARG(1);
        ARG(1) = 0xFFFFFFFAu;
        ARG(2) = 0x4A; c->r[31] = back; f_0887FD2C(c);
    }
    frame_out_tails447(c);
}

/* (fighter): when its +77 is above zero, +7 one up, 0x0886B144 (fighter, k), 0x0886E3CC (fighter, 8, 8)
 * and (its owner +92, 8, 8); then 0x08861848 (0x20 frame). Two copies. */
static void if_77_b144_two_e3cc_at(Cpu *c, uint32_t k, uint32_t b1, uint32_t b2, uint32_t b3, uint32_t b4) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    if ((int32_t)ARG(1) > 0) {
        ARG(1) = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        ARG(1) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(1);
        ARG(1) = k; c->r[31] = b1; f_0886B144(c);
        ARG(0) = c->r[16]; ARG(1) = 8; ARG(2) = 8; c->r[31] = b2; f_0886E3CC(c);
        ARG(0) = *W(c->r[16] + 92); ARG(1) = 8; ARG(2) = 8; c->r[31] = b3; f_0886E3CC(c);
    }
    ARG(0) = c->r[16]; c->r[31] = b4; f_08861848(c);
    frame_s0_out_tails447(c);
}

SFA_FUNC(088F2814, by_75_469c_or_step_x_20000) { by_75_469c_or_step_x_at(c, 0x088F286Cu, 0x088F2858u); }

SFA_FUNC(08920498, if_77_push_way_c0000) { if_77_push_way_at(c, 0xC0000, 0x089204ECu); }

SFA_FUNC(089226AC, if_77_push_way_e0000) { if_77_push_way_at(c, 0xE0000, 0x08922700u); }

/* (fighter): when bit 7 of its +75 is set, +73 cleared, +7 one up, 0x0887C614 and 0x088616EC (fighter,
 * 0x36 + +194); else 0x08861848 (0x20 frame). */
SFA_FUNC(08927328, by_75_up_c614_16ec_36) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] >= 0) {
        ARG(0) = c->r[16]; f_08861848(c);
    } else {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 73) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; f_0887C614(c);
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        ARG(0) = c->r[16];
        c->r[5] = (c->r[5] + 0x36) & 0xFFFF;
        f_088616EC(c);
    }
    frame_s0_out_tails447(c);
}

/* (fighter): +7 = 1, 0x0892B188, +262 and +73 = 1, +696 cleared, +96 = -0x30000 (0x30000 when +11 is
 * clear), then 0x088616EC (fighter, 0x13) (0x20 frame). */
SFA_FUNC(0892C1D8, b188_jump_16ec_13) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 1;
    *B(c->r[16] + 7) = 1;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; f_0892B188(c);
    ARG(0) = 1;
    *B(c->r[16] + 262) = 1;
    *B(c->r[16] + 73) = 1;
    *B(c->r[16] + 696) = 0;
    c->r[5] = *B(c->r[16] + 11);
    ARG(0) = c->r[5] == 0 ? 0x30000u : 0xFFFD0000u;
    *W(c->r[16] + 96) = ARG(0);
    ARG(0) = c->r[16]; c->r[5] = 0x13; f_088616EC(c);
    frame_s0_out_tails447(c);
}

/* (fighter): unless its +228 is set, its +82 one down while above zero; when bit 7 of its +75 is set,
 * 0x0886469C once +82 is 0 or below; else 0x08861848 (0x20 frame). */
SFA_FUNC(08933C6C, count_82_by_228_469c) {
    c->r[29] -= 0x20;
    ARG(1) = *W(ARG(0) + 228);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) == 0) {
        ARG(1) = (uint32_t)S16(ARG(0) + 82);
        int left = (int32_t)ARG(1) > 0;
        ARG(1) -= 1;
        if (left) *H(ARG(0) + 82) = (uint16_t)ARG(1);
    }
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    if ((int32_t)ARG(1) >= 0) { f_08861848(c); frame_out_tails447(c); return; }
    ARG(1) = (uint32_t)S16(ARG(0) + 82);
    if ((int32_t)ARG(1) <= 0) { f_0886469C(c); }
    frame_out_tails447(c);
}

/* (fighter): when its +77 is set, x (+16) by +96 and +96 sped by +104; then 0x08864740 when bit 7 of
 * its +75 is set, else 0x08861848 (0x20 frame). */
SFA_FUNC(08934BB8, if_77_slide_by_75_4740) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) != 0) {
        ARG(1) = *W(ARG(0) + 16);
        ARG(2) = *W(ARG(0) + 96);
        ARG(3) = *W(ARG(0) + 104);
        ARG(1) += ARG(2);
        *W(ARG(0) + 16) = ARG(1);
        ARG(1) = ARG(2) + ARG(3);
        *W(ARG(0) + 96) = ARG(1);
    }
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    if ((int32_t)ARG(1) < 0) { f_08864740(c); }
    else { f_08861848(c); }
    frame_out_tails447(c);
}

/* (obj): the handler the table at 0x08A70B0C holds for its +5, called; then 0x08821424 when bit 0 of
 * the byte at 0x08E7594B is set (0x20 frame). */
SFA_FUNC(0893A1E8, step_5_0b0c_1424_by_594b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 5);
    c->r[5] = 0x08A70B0Cu;
    c->r[5] = *W((ARG(0) << 2) + c->r[5]);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; rt_call_indirect(c, c->r[5]);
    ARG(0) = (uint32_t)S8(0x08E7594Bu) & 1;
    if (ARG(0) != 0) { ARG(0) = c->r[16]; f_08821424(c); }
    frame_s0_out_tails447(c);
}

/* (fighter): 0x08861848; when bit 7 of its +75 is set, +7 one up, +596 cleared and 0x088616EC (fighter,
 * 0x27 + +194); then 0x0886E3CC (fighter, 8, 4) (0x20 frame). */
SFA_FUNC(0893EEB0, f61848_by_75_16ec_27_e3cc) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    int high = (int32_t)ARG(0) < 0;
    ARG(0) = c->r[16];
    if (high) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        c->r[5] += 0x27;
        *B(c->r[16] + 596) = 0;
        c->r[5] &= 0xFFFF;
        ARG(0) = c->r[16]; f_088616EC(c);
        ARG(0) = c->r[16];
    }
    c->r[5] = 8; c->r[6] = 4; f_0886E3CC(c);
    frame_s0_out_tails447(c);
}

SFA_FUNC(08903A50, count_82_fd2c_4a) { count_82_fd2c_4a_at(c, 0x08903AA0u); }

/* (fighter): +7 one up, +310 = 1, +83 = 50, 0x0887D144, 0x0886D468, 0x088370D8, then 0x088616EC
 * (fighter, 0x25) (0x20 frame). */
SFA_FUNC(0893FBAC, up_310_83_four_calls_25) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7) + 1u;
    c->r[5] = 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 310) = 1;
    ARG(0) = c->r[16] + 0x53;
    c->r[5] = 0x32;
    *B(ARG(0)) = 0x32;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; f_0887D144(c);
    ARG(0) = c->r[16]; f_0886D468(c);
    ARG(0) = c->r[16]; f_088370D8(c);
    ARG(0) = c->r[16]; c->r[5] = 0x25; f_088616EC(c);
    frame_s0_out_tails447(c);
}

/* (fighter): 0x08862004; when it says so, +7 one up, it lands (y +20 its floor +132, +73 cleared) and
 * 0x088616EC (fighter, 0x2C); else 0x08861848 (0x20 frame). */
SFA_FUNC(08942BDC, f2004_up_land_16ec_2c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08862004(c);
    if (c->r[2] == 0) {
        ARG(0) = c->r[16]; f_08861848(c);
    } else {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S16(c->r[16] + 132);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[5] << 16;
        *W(c->r[16] + 20) = ARG(0);
        *B(c->r[16] + 73) = 0;
        ARG(0) = c->r[16]; c->r[5] = 0x2C; f_088616EC(c);
    }
    frame_s0_out_tails447(c);
}

SFA_FUNC(0890CBA0, f2004_no_land_163c) { f2004_no_land_163c_at(c, 0x0890CBB4u, 0x0890CBC4u, 0x0890CBF4u); }

/* (fighter): step 3 and 0x088616EC (fighter, 0) when its +193 is clear; else step 5, +240 = 180, +82
 * and +820 cleared, turned round (+11) and 0x088616EC (fighter, 1) (0x20 frame). */
SFA_FUNC(08969F24, by_193_step_3_or_turn) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 193);
    *W(c->r[29] + 16) = c->r[31];
    int set = ARG(1) != 0;
    ARG(1) = 5;
    if (!set) {
        ARG(1) = 3;
        *B(ARG(0) + 7) = 3;
        ARG(1) = 0; f_088616EC(c);
        frame_out_tails447(c);
        return;
    }
    *B(ARG(0) + 7) = 5;
    ARG(2) = 0xB4;
    ARG(1) = *B(ARG(0) + 11);
    *H(ARG(0) + 240) = 0xB4;
    *H(ARG(0) + 82) = 0;
    *W(ARG(0) + 820) = 0;
    ARG(1) ^= 1;
    *B(ARG(0) + 11) = (uint8_t)ARG(1);
    ARG(1) = 1; f_088616EC(c);
    frame_out_tails447(c);
}

/* (fighter): when its +77 is above zero, +7 one up, its speeds set (+96 -0x10000, +104 0, +100
 * 0x58000) and 0x0886B144 (fighter, 0x46); then 0x08861848 (0x20 frame). */
SFA_FUNC(0896F438, if_77_jump_b144_46) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] > 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 0xFFFF0000u;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *W(c->r[16] + 96) = 0xFFFF0000u;
        *W(c->r[16] + 104) = 0;
        ARG(0) = 0x58000;
        *W(c->r[16] + 100) = 0x58000;
        ARG(0) = c->r[16]; c->r[5] = 0x46; f_0886B144(c);
    }
    ARG(0) = c->r[16]; f_08861848(c);
    frame_s0_out_tails447(c);
}

SFA_FUNC(089B2924, if_77_b144_5e_two_e3cc) { if_77_b144_two_e3cc_at(c, 0x5E, 0x089B2954u, 0x089B2964u, 0x089B2974u, 0x089B297Cu); }

/* (fighter): when bit 7 of its +75 is set, +7 one up, 0x0886163C (fighter, 0x18), 0x0887C408 (fighter,
 * +337, 0x229) and +82 = 32; else 0x088D3EC0 (0x20 frame). */
SFA_FUNC(089B85E4, by_75_163c_18_c408_229) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] >= 0) {
        ARG(0) = c->r[16]; f_088D3EC0(c);
    } else {
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 0x18; f_0886163C(c);
        c->r[5] = (uint32_t)S8(c->r[16] + 337);
        ARG(0) = c->r[16];
        c->r[6] = 0x229; f_0887C408(c);
        ARG(0) = 0x20;
        *H(c->r[16] + 82) = 0x20;
    }
    frame_s0_out_tails447(c);
}

/* The end of a routine with the fighter in s0 (0x20 frame): +7 one up, +123 cleared, +194 and +235 =
 * 1, facing (+11) from +697, 0x08863114, 0x0886CA2C (fighter, +194), pushed (+96 0x100000, +104 0),
 * 0x088D3140, then 0x08861674 (fighter, 0x1F). */
SFA_FUNC(089B89A8, tail_up_push_100000) {
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = 1;
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 123) = 0;
    ARG(0) = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 194) = 1;
    *B(c->r[16] + 235) = 1;
    *B(c->r[16] + 11) = (uint8_t)ARG(0);
    ARG(0) = c->r[16]; f_08863114(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; f_0886CA2C(c);
    ARG(0) = 0x100000;
    *W(c->r[16] + 96) = 0x100000;
    *W(c->r[16] + 104) = 0;
    ARG(0) = c->r[16]; f_088D3140(c);
    ARG(0) = c->r[16]; c->r[5] = 0x1F; f_08861674(c);
    frame_s0_out_tails447(c);
}

/* (fighter): 0x088D3EC0; 0x088D35C0 (fighter, +11) once when its +76 is set (+76 cleared), 0x088D31AC
 * when its +77 is set, then 0x0886469C when bit 7 of its +75 is set (0x20 frame). */
SFA_FUNC(089BC9E4, d3ec0_35c0_31ac_469c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 76);
    if (ARG(0) != 0) {
        c->r[5] = *B(c->r[16] + 11);
        *B(c->r[16] + 76) = 0;
        ARG(0) = c->r[16]; f_088D35C0(c);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) { ARG(0) = c->r[16]; f_088D31AC(c); }
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) { ARG(0) = c->r[16]; f_0886469C(c); }
    frame_s0_out_tails447(c);
}

/* (fighter): 0x088D3EC0; its count at +832 one down, and once it is below zero +7 one up, 0x08861724
 * (its owner +92, 0x24) and +832 = 12 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(089C9048, d3ec0_count_832_1724) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 92);
    f_088D3EC0(c);
    ARG(0) = *W(c->r[16] + 832) - 1;
    *W(c->r[16] + 832) = ARG(0);
    if ((int32_t)ARG(0) < 0) {
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) = c->r[17];
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 0x24; f_08861724(c);
        ARG(0) = 0xC;
        *W(c->r[16] + 832) = 0xC;
    }
    tail_s0_s1_tails447(c);
}

/* (fighter): when the round's +18 is 10, +7 one up, +671 and +591 = 1, turned round (+11) and
 * 0x0886163C (fighter, 2); else 0x08861848 (0x20 frame). */
SFA_FUNC(0885F5B8, round_18_10_turn_163c_2) {
    c->r[29] -= 0x20;
    ARG(2) = (uint32_t)S16(0x092E1228u + 18);
    ARG(1) = 0xA;
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(2) != 0xA) { f_08861848(c); frame_out_tails447(c); return; }
    ARG(1) = *B(ARG(0) + 7);
    ARG(3) = *B(ARG(0) + 11);
    ARG(1) += 1;
    ARG(2) = 1;
    *B(ARG(0) + 7) = (uint8_t)ARG(1);
    *B(ARG(0) + 671) = 1;
    *B(ARG(0) + 591) = 1;
    ARG(1) = ARG(3) ^ 1;
    *B(ARG(0) + 11) = (uint8_t)ARG(1);
    ARG(1) = 2; f_0886163C(c);
    frame_out_tails447(c);
}

/* (fighter): when it stands free (steps 1, 1, 1, 1, +112 not below zero, +73 and +116 clear) and its
 * +74 is below 11, +123 cleared and +74 = 30. */
SFA_FUNC(0886E354, stands_74_30) {
    ARG(1) = 1;
    static const uint8_t steps[4] = { 4, 5, 6, 7 };
    for (int i = 0; i < 4; i++) {
        ARG(2) = *B(ARG(0) + steps[i]);
        if (ARG(2) != 1) return;
    }
    ARG(1) = (uint32_t)S16(ARG(0) + 112);
    if ((int32_t)ARG(1) < 0) return;
    ARG(1) = (uint32_t)S8(ARG(0) + 73);
    if (ARG(1) != 0) return;
    ARG(1) = *B(ARG(0) + 116);
    if (ARG(1) != 0) return;
    ARG(1) = (uint32_t)S8(ARG(0) + 74);
    ARG(1) = (int32_t)ARG(1) < 11;
    int low = ARG(1) != 0;
    ARG(1) = 0x1E;
    if (!low) return;
    *B(ARG(0) + 123) = 0;
    *B(ARG(0) + 74) = 0x1E;
}

/* (fighter): +7 one up, +262 = 1, its count at +254 one down unless +80 is set, +235 and +696
 * cleared, then 0x088616EC (fighter, 0x24, or 0x25 when bit 1 of +290 is set) (0x20 frame). */
SFA_FUNC(088F059C, up_count_254_16ec_by_290) {
    c->r[29] -= 0x20;
    ARG(2) = *B(ARG(0) + 7) + 1u;
    *B(ARG(0) + 7) = (uint8_t)ARG(2);
    ARG(2) = (uint32_t)S8(ARG(0) + 80);
    ARG(3) = 1;
    ARG(1) = 0x24;
    *W(c->r[29] + 16) = c->r[31];
    *B(ARG(0) + 262) = 1;
    if (ARG(2) == 0) {
        ARG(2) = (uint32_t)S8(ARG(0) + 254) - 1;
        *B(ARG(0) + 254) = (uint8_t)ARG(2);
    }
    ARG(2) = *H(ARG(0) + 290);
    *B(ARG(0) + 235) = 0;
    *B(ARG(0) + 696) = 0;
    ARG(2) &= 2;
    if (ARG(2) != 0) ARG(1) = 0x25;
    f_088616EC(c);
    frame_out_tails447(c);
}

/* (fighter): +7 = 1, +543 = 2, pushed (+96 0x80000, +104 -0x8000), 0x0887D144, 0x0886D468, 0x088370D8,
 * then 0x088616EC (fighter, 0x26 + +194) (0x20 frame). */
SFA_FUNC(088F9190, push_80000_543_four_calls_26) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 1;
    c->r[5] = 2;
    *B(c->r[16] + 7) = 1;
    *B(c->r[16] + 543) = 2;
    ARG(0) = 0x80000;
    c->r[5] = 0xFFFF8000u;
    *W(c->r[16] + 96) = 0x80000;
    *W(c->r[16] + 104) = 0xFFFF8000u;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; f_0887D144(c);
    ARG(0) = c->r[16]; f_0886D468(c);
    ARG(0) = c->r[16]; f_088370D8(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16];
    c->r[5] = (c->r[5] + 0x26) & 0xFFFF;
    f_088616EC(c);
    frame_s0_out_tails447(c);
}

/* (fighter): +543 = 2; when its +77 is set, +7 = 2, +237 = 1 when +81 is set (else -1) and 0x0887FD2C
 * (fighter, -18, 0x30); then 0x08861848 (0x20 frame). */
SFA_FUNC(088F91FC, set_543_if_77_fd2c_30) {
    c->r[29] -= 0x20;
    c->r[5] = 2;
    c->r[6] = (uint32_t)S8(ARG(0) + 77);
    *B(ARG(0) + 543) = 2;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[6] != 0) {
        ARG(0) = 2;
        *B(c->r[16] + 7) = 2;
        c->r[5] = (uint32_t)S8(c->r[16] + 81);
        ARG(0) = c->r[5] != 0 ? 1 : 0xFFFFFFFFu;
        *B(c->r[16] + 237) = (uint8_t)ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = 0xFFFFFFEEu;
        c->r[6] = 0x30; f_0887FD2C(c);
    }
    ARG(0) = c->r[16]; f_08861848(c);
    frame_s0_out_tails447(c);
}



void f_08828C04(Cpu *c);
void f_08837098(Cpu *c);
void f_088370D8(Cpu *c);
void f_08861674(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08862004(Cpu *c);
void f_08863114(Cpu *c);
void f_0886469C(Cpu *c);
void f_0886A2D8(Cpu *c);
void f_0886AE04(Cpu *c);
void f_0886BB1C(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0886D468(Cpu *c);
void f_088768F0(Cpu *c);
void f_0887C614(Cpu *c);
void f_0887D144(Cpu *c);
void f_0887FD2C(Cpu *c);
void f_088D2DBC(Cpu *c);
void f_088D3140(Cpu *c);
void f_088D3180(Cpu *c);
void f_088D31AC(Cpu *c);
void f_088D35D0(Cpu *c);
void f_088D3960(Cpu *c);
void f_088D3A64(Cpu *c);
void f_088D3EC0(Cpu *c);
void f_0892B188(Cpu *c);
void f_08961448(Cpu *c);
void f_0896A34C(Cpu *c);
void f_089CB650(Cpu *c);

static void frame_out_tails448(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails448(Cpu *c) {
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails448(Cpu *c) {
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): +7 one up, +262 = 1, its count at +254 one down unless +80 is set, +235 and +696
 * cleared, then 0x088616EC (fighter, kA, or kB when bit 1 of +290 is set) (0x20 frame). Two copies. */
static void up_count_254_16ec_by_290_at(Cpu *c, uint32_t kA, uint32_t kB, uint32_t back) {
    c->r[29] -= 0x20;
    ARG(2) = *B(ARG(0) + 7) + 1u;
    *B(ARG(0) + 7) = (uint8_t)ARG(2);
    ARG(2) = (uint32_t)S8(ARG(0) + 80);
    ARG(3) = 1;
    ARG(1) = kA;
    *W(c->r[29] + 16) = c->r[31];
    *B(ARG(0) + 262) = 1;
    if (ARG(2) == 0) {
        ARG(2) = (uint32_t)S8(ARG(0) + 254) - 1;
        *B(ARG(0) + 254) = (uint8_t)ARG(2);
    }
    ARG(2) = *H(ARG(0) + 290);
    *B(ARG(0) + 235) = 0;
    *B(ARG(0) + 696) = 0;
    ARG(2) &= 2;
    if (ARG(2) != 0) ARG(1) = kB;
    c->r[31] = back; f_088616EC(c);
    frame_out_tails448(c);
}

/* (fighter): its count at +82 one down, x (+18) shaken about +108 by the byte for the count's low two
 * bits at 0x08A53868; at zero, x back to +108, +7 one up and pushed (+96 -0x20000, +104 0x5C00). */
SFA_FUNC(08905890, shake_82_then_push) {
    ARG(1) = (uint32_t)S16(ARG(0) + 82) - 1;
    ARG(2) = 0x08A50000u;
    ARG(3) = ARG(1) & 3;
    ARG(2) = 0x08A53868u;
    *H(ARG(0) + 82) = (uint16_t)ARG(1);
    ARG(1) = ARG(3) + ARG(2);
    ARG(2) = (uint32_t)S8(ARG(1));
    ARG(1) = *W(ARG(0) + 108);
    ARG(3) = (uint32_t)S16(ARG(0) + 82);
    ARG(2) += ARG(1);
    *H(ARG(0) + 18) = (uint16_t)ARG(2);
    if (ARG(3) != 0) return;
    ARG(2) = *B(ARG(0) + 7);
    *H(ARG(0) + 18) = (uint16_t)ARG(1);
    ARG(1) = ARG(2) + 1;
    *B(ARG(0) + 7) = (uint8_t)ARG(1);

    *W(ARG(0) + 96) = 0xFFFE0000u;
    *W(ARG(0) + 104) = 0x5C00;
}

/* (fighter): +7 = 1, 0x0892B188, +73 and +262 = 1, +696 cleared, +96 = 0x40000 (-0x40000 when +11 is
 * clear), 0x088616EC (fighter, 0x12) and 0x08837098 (0x20 frame). */
SFA_FUNC(0892C074, b188_jump_16ec_12) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 1;
    *B(c->r[16] + 7) = 1;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; f_0892B188(c);
    ARG(0) = 1;
    *B(c->r[16] + 73) = 1;
    *B(c->r[16] + 262) = 1;
    *B(c->r[16] + 696) = 0;
    c->r[5] = *B(c->r[16] + 11);
    ARG(0) = c->r[5] == 0 ? 0xFFFC0000u : 0x40000u;
    *W(c->r[16] + 96) = ARG(0);
    ARG(0) = c->r[16]; c->r[5] = 0x12; f_088616EC(c);
    ARG(0) = c->r[16]; f_08837098(c);
    frame_s0_out_tails448(c);
}

/* (fighter): +196 = 1, 0x0887D144, 0x0886D468, 0x088370D8, +0x334, +123 and +824 cleared, +82 = 1200,
 * then 0x088616EC (fighter, 0x1A) (0x20 frame). */
SFA_FUNC(0892DD30, start_196_count_82_1200) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 1;
    *B(c->r[16] + 196) = 1;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; f_0887D144(c);
    ARG(0) = c->r[16]; f_0886D468(c);
    ARG(0) = c->r[16]; f_088370D8(c);
    ARG(0) = c->r[16] + 0x334;
    *W(ARG(0)) = 0;
    ARG(0) = 0;
    *B(c->r[16] + 123) = 0;
    c->r[5] = 0x4B0;
    *W(c->r[16] + 824) = 0;
    *H(c->r[16] + 82) = 0x4B0;
    ARG(0) = c->r[16]; c->r[5] = 0x1A; f_088616EC(c);
    frame_s0_out_tails448(c);
}

/* (fighter): when its +76 is set, +196 = 2, +237 = 1 when +81 is set (else -1), +622 = 60 and
 * 0x0887FD2C (fighter, 0x1F, 0x4B); then 0x08861848 (0x20 frame). */
SFA_FUNC(0892DD9C, if_76_196_2_fd2c_4b) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 76);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = 2;
        *B(c->r[16] + 196) = 2;
        c->r[5] = (uint32_t)S8(c->r[16] + 81);
        ARG(0) = c->r[5] != 0 ? 1 : 0xFFFFFFFFu;
        c->r[5] = 0x3C;
        *B(c->r[16] + 237) = (uint8_t)ARG(0);
        *B(c->r[16] + 622) = 0x3C;
        ARG(0) = c->r[16];
        c->r[5] = 0x1F;
        c->r[6] = 0x4B; f_0887FD2C(c);
    }
    ARG(0) = c->r[16]; f_08861848(c);
    frame_s0_out_tails448(c);
}

/* (fighter): when 0x0886A2D8 says so and it stands (+7 and +73 clear) with +196 not yet 7: +7 cleared,
 * +196 = 7, +197 cleared, facing (+11) from +697 and 0x08828C04 (0x20 frame). */
SFA_FUNC(0892E3FC, a2d8_196_7_8c04) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_0886A2D8(c);
    if (c->r[2] == 0) { frame_s0_out_tails448(c); return; }
    ARG(0) = *B(c->r[16] + 7);
    if (ARG(0) != 0) { frame_s0_out_tails448(c); return; }
    ARG(0) = (uint32_t)S8(c->r[16] + 73);
    if (ARG(0) != 0) { frame_s0_out_tails448(c); return; }
    c->r[5] = (uint32_t)S8(c->r[16] + 196);
    ARG(0) = 7;
    if (c->r[5] == 7) { frame_s0_out_tails448(c); return; }
    *B(c->r[16] + 7) = 0;
    c->r[5] = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 196) = 7;
    *B(c->r[16] + 197) = 0;
    *B(c->r[16] + 11) = (uint8_t)c->r[5];
    ARG(0) = c->r[16]; f_08828C04(c);
    frame_s0_out_tails448(c);
}

/* (fighter): y (+20) by +100, +100 sped by +108; once y (+22) is below 40, steps 3, 0, 0, 0 and +20
 * cleared; then 0x088768F0 (0x20 frame). */
SFA_FUNC(0893A330, rise_until_40_68f0) {
    c->r[29] -= 0x20;
    ARG(1) = *W(ARG(0) + 20);
    ARG(2) = *W(ARG(0) + 100);
    ARG(3) = *W(ARG(0) + 108);
    ARG(1) += ARG(2);
    *W(ARG(0) + 20) = ARG(1);
    ARG(1) = *H(ARG(0) + 22);
    ARG(2) += ARG(3);
    ARG(1) = (int32_t)ARG(1) < 40;
    *W(c->r[29] + 16) = c->r[31];
    *W(ARG(0) + 100) = ARG(2);
    if (ARG(1) != 0) {
        ARG(1) = 3;
        *B(ARG(0) + 4) = 3;
        *B(ARG(0) + 5) = 0;
        *B(ARG(0) + 6) = 0;
        *B(ARG(0) + 7) = 0;
        *H(ARG(0) + 20) = 0;
    }
    f_088768F0(c);
    frame_out_tails448(c);
}

/* (fighter): +7 one up, +83 = 50, +596 and +1146 = 1, 0x0887D144, 0x0886D468, 0x088370D8, then
 * 0x088616EC (fighter, 0x19) (0x20 frame). */
SFA_FUNC(0893EC8C, up_83_596_four_calls_19) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7) + 1u;
    c->r[5] = c->r[16] + 0x52;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = 0x32;
    c->r[5] += 1;
    *B(c->r[5]) = 0x32;
    ARG(0) = 1;
    *B(c->r[16] + 596) = 1;
    *B(c->r[16] + 1146) = 1;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; f_0887D144(c);
    ARG(0) = c->r[16]; f_0886D468(c);
    ARG(0) = c->r[16]; f_088370D8(c);
    ARG(0) = c->r[16]; c->r[5] = 0x19; f_088616EC(c);
    frame_s0_out_tails448(c);
}

/* (fighter): +7 one up, 0x0886CA2C (fighter, 3); when 0x0886AE04 (fighter, 0x5E) says so, +7 = 2 and
 * 0x088616EC (fighter, 6), else 0x088616EC (fighter, 3) (0x20 frame). */
SFA_FUNC(089402FC, up_ca2c_ae04_5e_6_or_3) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *B(c->r[16] + 7) + 1u;
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 3; f_0886CA2C(c);
    ARG(0) = c->r[16]; c->r[5] = 0x5E; f_0886AE04(c);
    int no = c->r[2] == 0;
    ARG(0) = c->r[16];
    if (no) { c->r[5] = 3; f_088616EC(c); }
    else {
        ARG(0) = 2;
        *B(c->r[16] + 7) = 2;
        ARG(0) = c->r[16]; c->r[5] = 6; f_088616EC(c);
    }
    frame_s0_out_tails448(c);
}

/* (fighter): 0x08961448; when it answers below zero and y (+22) is not past its floor (+132), step 3, it
 * lands there (+20, +73 cleared) and 0x088616EC (fighter, 0x2C); else 0x08861848 (0x20 frame). */
SFA_FUNC(0895D740, f1448_land_16ec_2c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08961448(c);
    if ((int32_t)c->r[2] < 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
        int past = c->r[5] != 0;
        c->r[5] = 3;
        if (!past) {
            *B(c->r[16] + 7) = 3;
            *H(c->r[16] + 22) = (uint16_t)ARG(0);
            *H(c->r[16] + 20) = 0;
            *B(c->r[16] + 73) = 0;
            ARG(0) = c->r[16]; c->r[5] = 0x2C; f_088616EC(c);
            frame_s0_out_tails448(c);
            return;
        }
    }
    ARG(0) = c->r[16]; f_08861848(c);
    frame_s0_out_tails448(c);
}

/* (fighter): 0x0896A34C; once y (+22) is not past its floor (+132), it lands there (+7 one up; +20, +73
 * cleared); then 0x08861848 unless its +77 is set (0x20 frame). */
SFA_FUNC(0896858C, a34c_land_unless_77) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_0896A34C(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (c->r[5] == 0) {
        c->r[5] = *B(c->r[16] + 7);
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        ARG(0) = c->r[5] + 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *H(c->r[16] + 20) = 0;
        *B(c->r[16] + 73) = 0;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) { ARG(0) = c->r[16]; f_08861848(c); }
    frame_s0_out_tails448(c);
}

SFA_FUNC(08964920, up_count_254_16ec_by_290_b) { up_count_254_16ec_by_290_at(c, 0x24, 0x25, 0x08964974u); }

/* (fighter): 0x08862004; when it says so, +7 one up, +74 = 1, it lands (y +20 its floor +132, +73
 * cleared) and 0x0887C614; then 0x08861848 (0x20 frame). */
SFA_FUNC(0897B344, f2004_up_74_land_c614) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08862004(c);
    if (c->r[2] == 0) {
        ARG(0) = c->r[16]; f_08861848(c);
    } else {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S16(c->r[16] + 132);
        ARG(0) += 1;
        c->r[6] = 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 74) = 1;
        ARG(0) = c->r[5] << 16;
        *W(c->r[16] + 20) = ARG(0);
        *B(c->r[16] + 73) = 0;
        ARG(0) = c->r[16]; f_0887C614(c);
        ARG(0) = c->r[16]; f_08861848(c);
    }
    frame_s0_out_tails448(c);
}

/* (fighter): the high byte of its +82 one down; once that goes below zero, +7 one up and the round's +11
 * gets the fighter's bit (1 << +337); then 0x08861848 (0x20 frame). */
SFA_FUNC(0899CDE8, down_82_high_mark_round_11) {
    c->r[29] -= 0x20;
    ARG(2) = (uint32_t)S16(ARG(0) + 82) - 0x100;
    *H(ARG(0) + 82) = (uint16_t)ARG(2);
    ARG(1) = (uint32_t)S16(ARG(0) + 82);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)ARG(1) < 0) {
        ARG(1) = *B(ARG(0) + 7) + 1u;
        ARG(2) = 0x092E0000u;
        *B(ARG(0) + 7) = (uint8_t)ARG(1);
        ARG(1) = 0x092E1228u;
        ARG(2) = (uint32_t)S8(ARG(0) + 337);
        ARG(3) = (uint32_t)S8(ARG(1) + 11);
        c->r[8] = 1;
        ARG(2) = c->r[8] << (ARG(2) & 31);
        ARG(2) = ARG(3) | ARG(2);
        *B(ARG(1) + 11) = (uint8_t)ARG(2);
    }
    f_08861848(c);
    frame_out_tails448(c);
}

/* (fighter): +7 one up, +591 = 1, pushed (+96 0x18000, +104 0), +828 = 22, +832 = 0, 0x088D3180, then
 * 0x088616EC (fighter, 0) (0x20 frame). */
SFA_FUNC(089B44F4, up_push_18000_d3180) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7) + 1u;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    c->r[5] = 1;
    *B(c->r[16] + 591) = 1;
    ARG(0) = 0x18000;
    *W(c->r[16] + 96) = 0x18000;
    ARG(0) = 0x16;
    *W(c->r[16] + 104) = 0;
    *W(c->r[16] + 828) = 0x16;
    *W(c->r[16] + 832) = 0;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; f_088D3180(c);
    ARG(0) = c->r[16]; c->r[5] = 0; f_088616EC(c);
    frame_s0_out_tails448(c);
}

/* The end of a routine with the fighter in s0 (0x20 frame): +7 one up, +123 cleared, +194 = 2, +235 =
 * 1, facing (+11) from +697, 0x08863114, 0x0886CA2C (fighter, +194), pushed (+96 0x100000, +104 0),
 * 0x088D3140, then 0x08861674 (fighter, 0x20). */
SFA_FUNC(089B8AB0, tail_up_push_100000_20) {
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = 2;
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 123) = 0;
    *B(c->r[16] + 194) = 2;
    ARG(0) = 1;
    c->r[5] = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 235) = 1;
    *B(c->r[16] + 11) = (uint8_t)c->r[5];
    ARG(0) = c->r[16]; f_08863114(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; f_0886CA2C(c);
    ARG(0) = 0x100000;
    *W(c->r[16] + 96) = 0x100000;
    *W(c->r[16] + 104) = 0;
    ARG(0) = c->r[16]; f_088D3140(c);
    ARG(0) = c->r[16]; c->r[5] = 0x20; f_08861674(c);
    frame_s0_out_tails448(c);
}

/* The end of a routine with the fighter in s0 (s0, s1 kept, 0x20 frame): 0x088D3A64 (fighter, 0xA)
 * while its +508 is below 42; else step 2, +96 = 0x80000 its way (+11), +104 = 0 and 0x088D3A64
 * (fighter, 0xB). */
SFA_FUNC(089B8EA0, tail_by_508_3a64) {
    ARG(0) = (uint32_t)S16(c->r[16] + 508);
    ARG(0) = (int32_t)ARG(0) < 42;
    int low = ARG(0) != 0;
    ARG(0) = 2;
    if (low) ARG(0) = 0xA;
    else {
        *B(c->r[16] + 7) = 2;
        ARG(0) = 0x80000;
        *W(c->r[16] + 96) = 0x80000;
        ARG(0) = *B(c->r[16] + 11);
        *W(c->r[16] + 104) = 0;
        if (ARG(0) == 0) {
            ARG(0) = 0 - *W(c->r[16] + 96);
            *W(c->r[16] + 96) = ARG(0);
        }
        ARG(0) = 0xB;
    }
    c->r[5] = ARG(0);
    ARG(0) = c->r[16]; f_088D3A64(c);
    tail_s0_s1_tails448(c);
}

/* (fighter): 0x088D3EC0; 0x088D31AC once when its +76 is set (+76 cleared); then 0x0886469C when bit 7
 * of its +75 is set, else +7 cleared and +567 = -1 when 0x0886BB1C says so (0x20 frame). */
SFA_FUNC(089B8F1C, d3ec0_31ac_469c_or_bb1c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 76);
    if (ARG(0) != 0) {
        *B(c->r[16] + 76) = 0;
        ARG(0) = c->r[16]; f_088D31AC(c);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = c->r[16]; f_0886469C(c);
    } else {
        ARG(0) = c->r[16]; f_0886BB1C(c);
        int yes = c->r[2] != 0;
        ARG(0) = 0xFFFFFFFFu;
        if (yes) { *B(c->r[16] + 7) = 0; *B(c->r[16] + 567) = 0xFF; }
    }
    frame_s0_out_tails448(c);
}

/* (fighter): 0x088D3EC0, 0x08862004 and 0x088D35D0; when that answers 1, +73 cleared, +7 one up,
 * 0x088616EC (fighter, 0x39), 0x088D2DBC and 0x088D3960 (fighter, 0, 0) (0x20 frame). */
SFA_FUNC(089BCCFC, d35d0_1_up_landing_39) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_088D3EC0(c);
    ARG(0) = c->r[16]; f_08862004(c);
    ARG(0) = c->r[16]; f_088D35D0(c);
    ARG(0) = 1;
    if (c->r[2] == 1) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 73) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; c->r[5] = 0x39; f_088616EC(c);
        ARG(0) = c->r[16]; f_088D2DBC(c);
        ARG(0) = c->r[16]; c->r[5] = 0; c->r[6] = 0; f_088D3960(c);
    }
    frame_s0_out_tails448(c);
}

/* (fighter): 0x088D3EC0; 0x0886469C when bit 7 of its +75 is set; else, at +75 clear with +77 set, +77
 * cleared, 0x089CB650 (fighter, 1) and +536 one up (0x20 frame). */
SFA_FUNC(089C8574, d3ec0_469c_or_b650) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) { ARG(0) = c->r[16]; f_0886469C(c); frame_s0_out_tails448(c); return; }
    if (ARG(0) == 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 77);
        if (ARG(0) != 0) {
            *B(c->r[16] + 77) = 0;
            ARG(0) = c->r[16]; c->r[5] = 1; f_089CB650(c);
            ARG(0) = *B(c->r[16] + 536) + 1u;
            *B(c->r[16] + 536) = (uint8_t)ARG(0);
        }
    }
    frame_s0_out_tails448(c);
}



void f_08821330(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861724(Cpu *c);
void f_08861848(Cpu *c);
void f_0886469C(Cpu *c);
void f_08864888(Cpu *c);
void f_0886B68C(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_0886DEC8(Cpu *c);
void f_0886E3CC(Cpu *c);
void f_0887FD2C(Cpu *c);
void f_08913018(Cpu *c);
void f_0891B994(Cpu *c);
void f_0891DD70(Cpu *c);
void f_08999370(Cpu *c);

static void frame_out_tails449(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails449(Cpu *c) {
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): when its +76 is set, +7 one up, +237 = 1 when +81 is set (else -1) and fn (fighter, a, b);
 * then 0x08861848 (0x20 frame). Two copies. */
static void if_76_up_237_call_at(Cpu *c, void (*fn)(Cpu *), uint32_t a, uint32_t b, uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 76);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(1) != 0) {
        ARG(0) = *B(c->r[16] + 7);
        ARG(1) = (uint32_t)S8(c->r[16] + 81);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = ARG(1) != 0 ? 1 : 0xFFFFFFFFu;
        *B(c->r[16] + 237) = (uint8_t)ARG(0);
        ARG(0) = c->r[16];
        ARG(1) = a;
        ARG(2) = b; c->r[31] = b1; fn(c);
    }
    ARG(0) = c->r[16]; c->r[31] = b2; f_08861848(c);
    frame_s0_out_tails449(c);
}

/* (fighter): 0x08861848; when its +77 is set, +7 one up, its speeds set (+96 -0x10000, +100 0x40000,
 * +104 0, +108 -0x7000) and 0x0886DDCC; else 0x0886DEC8 (0x20 frame). */
static void f61848_if_77_jump_ddcc_or_dec8_at(Cpu *c, uint32_t b1, uint32_t b2, uint32_t b3) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[31] = b1; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = b2; f_0886DEC8(c); frame_s0_out_tails449(c); return; }
    ARG(0) = *B(c->r[16] + 7);
    ARG(1) = 0xFFFF0000u;
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *W(c->r[16] + 96) = 0xFFFF0000u;
    ARG(0) = 0x40000;
    *W(c->r[16] + 100) = 0x40000;
    ARG(0) = 0xFFFF9000u;
    *W(c->r[16] + 104) = 0;
    *W(c->r[16] + 108) = 0xFFFF9000u;
    ARG(0) = c->r[16]; c->r[31] = b3; f_0886DDCC(c);
    frame_s0_out_tails449(c);
}

/* (fighter): +7 one up, the round's +35 = 0x30, 0x0886B68C (fighter, 0x52), 0x0886DDCC, then 0x0886E3CC
 * (fighter, 9, 5) and (its owner +92, 9, 5) (0x20 frame). */
static void up_round_35_b68c_52_two_e3cc_at(Cpu *c, uint32_t b1, uint32_t b2, uint32_t b3, uint32_t b4) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    ARG(0) = *B(c->r[16] + 7) + 1u;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = 0x092E0000u;
    ARG(1) = 0x30;
    ARG(0) = 0x092E1228u;
    *B(ARG(0) + 35) = 0x30;
    ARG(0) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    ARG(1) = 0x52; c->r[31] = b1; f_0886B68C(c);
    ARG(0) = c->r[16]; c->r[31] = b2; f_0886DDCC(c);
    ARG(0) = c->r[16]; ARG(1) = 9; ARG(2) = 5; c->r[31] = b3; f_0886E3CC(c);
    ARG(0) = *W(c->r[16] + 92); ARG(1) = 9; ARG(2) = 5; c->r[31] = b4; f_0886E3CC(c);
    frame_s0_out_tails449(c);
}

/* v0 from the round's +56: 1 for 1..3, 0 for 4 on or below zero; at zero, how many of the fighter
 * records at 0x092E3EA0 and 0x092E4338 have +338 = 10. */
static void count_by_round_56_at(Cpu *c) {
    ARG(0) = (uint32_t)S16(0x092E1228u + 56);
    c->r[2] = 0;
    if ((int32_t)ARG(0) > 0) {
        ARG(0) = (int32_t)ARG(0) < 4;
        if (ARG(0) != 0) c->r[2] = 1;
        return;
    }
    if ((int32_t)ARG(0) < 0) return;
    ARG(1) = 0x092E3EA0u;
    ARG(1) = (uint32_t)S8(ARG(1) + 338);
    if (ARG(1) == 0xA) c->r[2] = 1;
    ARG(1) = 0x092E4338u;
    ARG(1) = (uint32_t)S8(ARG(1) + 338);
    if (ARG(1) == 0xA) c->r[2] += 1;
}

/* (fighter): its +606 goes round 0..7, then 0x088616EC (fighter, the byte for it at 0x08A188F0, or at
 * 0x08A188F8 when its +696 is set) (0x20 frame). */
SFA_FUNC(0885BF54, round_606_16ec_by_696) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 606) + 1;
    *B(ARG(0) + 606) = (uint8_t)ARG(1);
    ARG(1) = (uint32_t)S8(ARG(0) + 606);
    ARG(2) = (uint32_t)S8(ARG(0) + 696);
    ARG(1) &= 7;
    *B(ARG(0) + 606) = (uint8_t)ARG(1);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = (uint32_t)S8(ARG(0) + 606);
    if (ARG(2) != 0) { ARG(2) = 0x08A188F8u; }
    else { ARG(2) = 0x08A188F0u; }
    ARG(1) = *B(ARG(1) + ARG(2));
    f_088616EC(c);
    frame_out_tails449(c);
}

/* (fighter): 0x08821330; while its x is within -0x40..0x1BF of what that answers, x (+16) 0x30000 its
 * way (+11); then 0x08861848 (0x20 frame). */
SFA_FUNC(0885F620, step_x_30000_near_1330) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08821330(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 18);
    c->r[5] = (uint32_t)S16(c->r[2] + 18);
    ARG(0) = ARG(0) - c->r[5] + 0x40;
    ARG(0) = (int32_t)ARG(0) < 512;
    if (ARG(0) != 0) {
        c->r[6] = *B(c->r[16] + 11);
        c->r[5] = *W(c->r[16] + 16);
        ARG(0) = 0x30000;
        ARG(0) = c->r[6] != 0 ? c->r[5] + ARG(0) : c->r[5] - ARG(0);
        *W(c->r[16] + 16) = ARG(0);
    }
    ARG(0) = c->r[16]; f_08861848(c);
    frame_s0_out_tails449(c);
}

/* (fighter): 0x08913018; when it is falling (+100 below zero) and y (+22) is above its floor (+132),
 * 0x08864888; else 0x08861848 (0x20 frame). */
SFA_FUNC(08912F48, f3018_falling_4888) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08913018(c);
    ARG(0) = *W(c->r[16] + 100);
    c->r[5] = 0x80000000u;
    ARG(0) &= c->r[5];
    if (ARG(0) == 0) { ARG(0) = c->r[16]; f_08861848(c); frame_s0_out_tails449(c); return; }
    ARG(0) = (uint32_t)S16(c->r[16] + 22);
    c->r[5] = (uint32_t)S16(c->r[16] + 132);
    ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (ARG(0) != 0) { ARG(0) = c->r[16]; f_08864888(c); }
    else { ARG(0) = c->r[16]; f_08861848(c); }
    frame_s0_out_tails449(c);
}

/* (fighter): 0x08861848; 0x0886469C when bit 7 of its +75 is set; else, when its +77 is set, +77
 * cleared and x (+18) 16 its way (+11) (0x20 frame). */
SFA_FUNC(08914AF4, f61848_469c_or_step_16) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75) & 0x80;
    if (ARG(0) != 0) { ARG(0) = c->r[16]; f_0886469C(c); frame_s0_out_tails449(c); return; }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        *B(c->r[16] + 77) = 0;
        c->r[5] = (uint32_t)S16(c->r[16] + 18);
        c->r[6] = *B(c->r[16] + 11);
        ARG(0) = c->r[6] == 0 ? 0xFFFFFFF0u : 0x10;
        ARG(0) = c->r[5] + ARG(0);
        *H(c->r[16] + 18) = (uint16_t)ARG(0);
    }
    frame_s0_out_tails449(c);
}

/* (fighter): 0x0891B994 and 0x0891DD70; once it is falling (+100 below zero) or bit 7 of its +75 is set,
 * +7 one up and 0x088616EC (fighter, 0xA); else 0x08861848 (0x20 frame). */
SFA_FUNC(08919B78, b994_dd70_falling_16ec_a) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_0891B994(c);
    ARG(0) = c->r[16]; f_0891DD70(c);
    ARG(0) = *W(c->r[16] + 100);
    c->r[5] = 0x80000000u;
    ARG(0) &= c->r[5];
    if (ARG(0) == 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 75);
        if ((int32_t)ARG(0) >= 0) { ARG(0) = c->r[16]; f_08861848(c); frame_s0_out_tails449(c); return; }
    }
    c->r[5] = *B(c->r[16] + 7);
    ARG(0) = c->r[16];
    c->r[5] += 1;
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    c->r[5] = 0xA; f_088616EC(c);
    frame_s0_out_tails449(c);
}

/* (fighter): +77 cleared and +656 = 0x1F when +77 is set; then, when bit 7 of its +75 is set, +6 one
 * up, x (+18) from +104 and 0x088616EC (fighter, 0x1C); else 0x08861848 (0x20 frame). */
SFA_FUNC(0891FC48, clear_77_by_75_x_from_104) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    int set = ARG(1) != 0;
    ARG(1) = 0x1F;
    if (set) { *B(ARG(0) + 77) = 0; *B(ARG(0) + 656) = 0x1F; }
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    int high = (int32_t)ARG(1) < 0;
    ARG(1) = ARG(0);
    if (!high) { f_08861848(c); frame_out_tails449(c); return; }
    ARG(0) = *B(ARG(1) + 6) + 1u;
    ARG(2) = ARG(1) + 0x68;
    *B(ARG(1) + 6) = (uint8_t)ARG(0);
    ARG(2) = *H(ARG(2));
    ARG(0) = ARG(1);
    *H(ARG(1) + 18) = (uint16_t)ARG(2);
    ARG(1) = 0x1C; f_088616EC(c);
    frame_out_tails449(c);
}

/* (fighter): 0x08861848; when its +77 is set, +7 one up, x (+18) 10 its way (+11) and in the air (+73
 * = 1) (0x20 frame). */
SFA_FUNC(089269DC, f61848_if_77_hop_10) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = *B(c->r[16] + 11);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = (uint32_t)S16(c->r[16] + 18);
        ARG(0) += c->r[5] != 0 ? 0xA : 0xFFFFFFF6u;
        *H(c->r[16] + 18) = (uint16_t)ARG(0);
        ARG(0) = 1;
        *B(c->r[16] + 73) = 1;
    }
    frame_s0_out_tails449(c);
}

SFA_FUNC(0892717C, if_76_up_fd2c_61) { if_76_up_237_call_at(c, f_0887FD2C, 0xFFFFFFD8u, 0x61, 0x089271CCu, 0x089271D4u); }

/* (fighter): when its +77 is set, +7 one up, +237 = -1, +82 = 50, 0x0887FD2C (fighter, -37, 0x41) and
 * 0x0886E3CC (fighter, 6, 0x22); then 0x08861848 (0x20 frame). */
SFA_FUNC(0892C620, if_77_fd2c_41_e3cc) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 0xFFFFFFFFu;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = 0x32;
        *B(c->r[16] + 237) = 0xFF;
        *H(c->r[16] + 82) = 0x32;
        ARG(0) = c->r[16]; c->r[5] = 0xFFFFFFDBu; c->r[6] = 0x41; f_0887FD2C(c);
        ARG(0) = c->r[16]; c->r[5] = 6; c->r[6] = 0x22; f_0886E3CC(c);
    }
    ARG(0) = c->r[16]; f_08861848(c);
    frame_s0_out_tails449(c);
}

/* (fighter): its four speeds (+96, +100, +104, +108) from the 16-byte entry at 0x08A6BB90 for its
 * buttons (+752: none, bit 1, or bit 0 alone), +96 and +104 turned round when it faces right (+11). */
SFA_FUNC(0892E10C, speeds_by_752_bb90) {
    ARG(2) = *H(ARG(0) + 752);
    ARG(3) = ARG(2) & 3;
    ARG(1) = 0;
    if (ARG(3) != 0) {
        ARG(2) &= 2;
        ARG(1) = 4;
        if (ARG(2) == 0) ARG(1) = 8;
    }
    ARG(2) = 0x08A70000u;
    ARG(1) <<= 2;
    ARG(2) = 0x08A6BB90u;
    ARG(1) += ARG(2);
    ARG(2) = *W(ARG(1) + 4);
    *W(ARG(0) + 100) = ARG(2);
    ARG(2) = *W(ARG(1) + 12);
    ARG(3) = *B(ARG(0) + 11);
    *W(ARG(0) + 108) = ARG(2);
    ARG(2) = *W(ARG(1));
    ARG(1) = *W(ARG(1) + 8);
    if (ARG(3) != 0) { ARG(2) = 0 - ARG(2); ARG(1) = 0 - ARG(1); }
    *W(ARG(0) + 96) = ARG(2);
    *W(ARG(0) + 104) = ARG(1);
}

/* (fighter): 0x08861848; when its +77 is set, +7 one up, in the air (+73 = 1) and its speeds set (+96
 * 0x18000, +100 0x78000, +108 -0x6000) (0x20 frame). */
SFA_FUNC(08930C2C, f61848_if_77_jump_78000) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 1;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = 0x18000;
        *B(c->r[16] + 73) = 1;
        *W(c->r[16] + 96) = 0x18000;
        ARG(0) = 0x78000;
        c->r[5] = 0xFFFFA000u;
        *W(c->r[16] + 100) = 0x78000;
        *W(c->r[16] + 108) = 0xFFFFA000u;
    }
    frame_s0_out_tails449(c);
}

/* (fighter): its count at +82 one down; when it runs out, +7 one up, in the air (+73 = 1), +100 =
 * 0x28000, +108 = -0x4800 and 0x08861724 (fighter, 0x15) (0x20 frame). */
SFA_FUNC(08934668, count_82_jump_1724) {
    c->r[29] -= 0x20;
    ARG(1) = ARG(0) + 0x52;
    ARG(2) = (uint32_t)S8(ARG(1)) - 1;
    ARG(3) = ARG(2) << 24;
    *B(ARG(1)) = (uint8_t)ARG(2);
    ARG(1) = (uint32_t)((int32_t)ARG(3) >> 24);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) == 0) {
        ARG(1) = *B(ARG(0) + 7) + 1u;
        ARG(2) = 1;
        *B(ARG(0) + 7) = (uint8_t)ARG(1);
        ARG(1) = 0x28000;
        *B(ARG(0) + 73) = 1;
        ARG(2) = 0xFFFFB800u;
        *W(ARG(0) + 100) = 0x28000;
        *W(ARG(0) + 108) = 0xFFFFB800u;
        ARG(1) = 0x15; f_08861724(c);
    }
    frame_out_tails449(c);
}

/* (fighter): 0x08861848; when its +77 is set, +7 one up, +237 = 1 when +81 is set (else -1) and
 * 0x0887FD2C (fighter, -53, 0x37) (0x20 frame). */
SFA_FUNC(0894B830, f61848_if_77_fd2c_37) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S8(c->r[16] + 81);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[5] != 0 ? 1 : 0xFFFFFFFFu;
        *B(c->r[16] + 237) = (uint8_t)ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = 0xFFFFFFCBu;
        c->r[6] = 0x37; f_0887FD2C(c);
    }
    frame_s0_out_tails449(c);
}

/* (fighter): 0x08999370; when it says so and y (+22) is above its floor (+132), step 3, it lands (y
 * +20 the floor, +73 cleared) and 0x088616EC (fighter, 0x2C); else 0x08861848 (0x20 frame). */
SFA_FUNC(089954EC, f9370_land_step_3_2c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08999370(c);
    if (c->r[2] != 0) {
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = (int32_t)c->r[5] < (int32_t)ARG(0);
        int above = c->r[5] != 0;
        c->r[5] = 3;
        if (above) {
            ARG(0) <<= 16;
            *B(c->r[16] + 7) = 3;
            *W(c->r[16] + 20) = ARG(0);
            *B(c->r[16] + 73) = 0;
            ARG(0) = c->r[16]; c->r[5] = 0x2C; f_088616EC(c);
            frame_s0_out_tails449(c);
            return;
        }
    }
    ARG(0) = c->r[16]; f_08861848(c);
    frame_s0_out_tails449(c);
}

SFA_FUNC(08998550, f61848_if_77_jump_ddcc_or_dec8_b) { f61848_if_77_jump_ddcc_or_dec8_at(c, 0x08998564u, 0x08998578u, 0x089985ACu); }

SFA_FUNC(08998640, up_round_35_b68c_52_two_e3cc_b) { up_round_35_b68c_52_two_e3cc_at(c, 0x08998678u, 0x08998680u, 0x08998690u, 0x089986A0u); }

SFA_FUNC(08999070, count_by_round_56_b) { count_by_round_56_at(c); }



void f_08822EAC(Cpu *c);
void f_0886163C(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08861BCC(Cpu *c);
void f_08862004(Cpu *c);
void f_0886469C(Cpu *c);
void f_0886B144(Cpu *c);
void f_0886B68C(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_0886E3CC(Cpu *c);
void f_088D2DB4(Cpu *c);
void f_088D2DBC(Cpu *c);
void f_088D31AC(Cpu *c);
void f_088D35D0(Cpu *c);
void f_088D36D0(Cpu *c);
void f_088D3960(Cpu *c);
void f_088D3A64(Cpu *c);
void f_088D3EC0(Cpu *c);

static void frame_out_tails450(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails450(Cpu *c) {
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails450(Cpu *c) {
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* The end of a routine with the fighter in s0 (s0, s1 kept, 0x20 frame): 0x088D3A64 (fighter, k): k =
 * a (a + 1 from +508 = t1 on) for a0 below 2, b (b + 1 from +508 = t2 on) for a0 = 2, else 0. Two
 * copies. */
static void tail_3a64_by_508_at(Cpu *c, uint32_t a, int t1, uint32_t b, int t2, uint32_t back) {
    ARG(1) = (int32_t)ARG(0) < 2;
    int low = ARG(1) != 0;
    ARG(0) = (int32_t)ARG(0) < 3;
    if (low) {
        ARG(1) = (uint32_t)S16(c->r[16] + 508);
        ARG(0) = a + 1;
        ARG(1) = (int32_t)ARG(1) < t1;
        if (ARG(1) != 0) ARG(0) = a;
        ARG(1) = ARG(0);
    } else if (ARG(0) != 0) {
        ARG(1) = (uint32_t)S16(c->r[16] + 508);
        ARG(0) = b + 1;
        ARG(1) = (int32_t)ARG(1) < t2;
        if (ARG(1) != 0) ARG(0) = b;
        ARG(1) = ARG(0);
    } else ARG(1) = ARG(0);
    ARG(0) = c->r[16]; c->r[31] = back; f_088D3A64(c);
    tail_s0_s1_tails450(c);
}

/* (fighter): when its +77 is set, 0x0886E3CC (fighter, 8, 8) and (its owner +92, 8, 8), +7 one up,
 * 0x0886B68C (fighter, 0x5D) and 0x0886B144 (fighter, 0x5C); then 0x08861848 (0x20 frame). */
SFA_FUNC(089B2710, if_77_two_e3cc_b68c_5d) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = c->r[16]; c->r[5] = 8; c->r[6] = 8; f_0886E3CC(c);
        ARG(0) = *W(c->r[16] + 92); c->r[5] = 8; c->r[6] = 8; f_0886E3CC(c);
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 0x5D; f_0886B68C(c);
        ARG(0) = c->r[16]; c->r[5] = 0x5C; f_0886B144(c);
    }
    ARG(0) = c->r[16]; f_08861848(c);
    frame_s0_out_tails450(c);
}

/* (fighter): +7 one up, +828, +82 and +3 cleared, 0x0886163C (fighter, 0), then x (+18) 0x42 its way
 * (back when its +337 is set) (0x20 frame). */
SFA_FUNC(089B4868, up_163c_0_x_42) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    *W(c->r[16] + 828) = 0;
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *H(c->r[16] + 82) = 0;
    *B(c->r[16] + 3) = 0;
    ARG(0) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 0; f_0886163C(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 337);
    ARG(0) = (uint32_t)S16(c->r[16] + 18);
    ARG(0) += c->r[5] != 0 ? 0xFFFFFFBEu : 0x42;
    *H(c->r[16] + 18) = (uint16_t)ARG(0);
    frame_s0_out_tails450(c);
}

SFA_FUNC(089B4CF0, tail_3a64_by_508_4cf0) { tail_3a64_by_508_at(c, 2, 44, 4, 66, 0x089B4D64u); }

SFA_FUNC(089B4E24, tail_3a64_by_508_b) { tail_3a64_by_508_at(c, 8, 48, 0xA, 70, 0x089B4E98u); }

/* (fighter): 0x088D3EC0; when its +77 is set, +77 and +123 cleared, +7 two up and 0x0886B144 (fighter,
 * 0x38); else 0x0886DDCC (0x20 frame). */
SFA_FUNC(089B67B4, d3ec0_if_77_up2_b144_38) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) { ARG(0) = c->r[16]; f_0886DDCC(c); frame_s0_out_tails450(c); return; }
    ARG(0) = *B(c->r[16] + 7);
    *B(c->r[16] + 77) = 0;
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    *B(c->r[16] + 123) = 0;
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = c->r[16]; c->r[5] = 0x38; f_0886B144(c);
    frame_s0_out_tails450(c);
}

/* (fighter): 0x088D3EC0, 0x08862004 and 0x088D35D0; when that answers 1, +73 cleared, +7 one up,
 * 0x088D2DBC, 0x088D36D0, 0x088D3960 (fighter, 0, 0) and 0x088616EC (fighter, 0x34) (0x20 frame). */
SFA_FUNC(089BBC2C, d35d0_1_up_landing_34_last) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_088D3EC0(c);
    ARG(0) = c->r[16]; f_08862004(c);
    ARG(0) = c->r[16]; f_088D35D0(c);
    ARG(0) = 1;
    if (c->r[2] == 1) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 73) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; f_088D2DBC(c);
        ARG(0) = c->r[16]; f_088D36D0(c);
        ARG(0) = c->r[16]; c->r[5] = 0; c->r[6] = 0; f_088D3960(c);
        ARG(0) = c->r[16]; c->r[5] = 0x34; f_088616EC(c);
    }
    frame_s0_out_tails450(c);
}

/* (fighter): 0x088D3EC0 and 0x088D31AC; unless its +77 is set, +7 = 1, +82 = 60, +96 = -0x80000 its way
 * (0x80000 facing left), +104 = 0 and 0x088D2DB4 (0x20 frame). */
SFA_FUNC(089BD248, d3ec0_31ac_push_back_2db4) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_088D3EC0(c);
    ARG(0) = c->r[16]; f_088D31AC(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    int set = ARG(0) != 0;
    ARG(0) = 1;
    if (!set) {
        c->r[5] = 0x3C;
        *B(c->r[16] + 7) = 1;
        *H(c->r[16] + 82) = 0x3C;
        ARG(0) = 0xFFF80000u;
        *W(c->r[16] + 96) = 0xFFF80000u;
        ARG(0) = *B(c->r[16] + 11);
        *W(c->r[16] + 104) = 0;
        if (ARG(0) == 0) {
            ARG(0) = 0 - *W(c->r[16] + 96);
            *W(c->r[16] + 96) = ARG(0);
        }
        ARG(0) = c->r[16]; f_088D2DB4(c);
    }
    frame_s0_out_tails450(c);
}

/* (fighter): while its +508 is below 64, +7 one up, facing (+11) from +697 and 0x0886163C (fighter, 0);
 * else x (+18) 3 its way and 0x08861848 (0x20 frame). */
SFA_FUNC(0885F2D0, by_508_163c_or_step_3) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S16(ARG(0) + 508);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = (int32_t)ARG(1) < 64;
    if (ARG(1) != 0) {
        ARG(1) = *B(ARG(0) + 7);
        ARG(2) = (uint32_t)S8(ARG(0) + 697);
        ARG(1) += 1;
        *B(ARG(0) + 7) = (uint8_t)ARG(1);
        *B(ARG(0) + 11) = (uint8_t)ARG(2);
        ARG(1) = 0; f_0886163C(c);
        frame_out_tails450(c);
        return;
    }
    ARG(2) = *B(ARG(0) + 11);
    ARG(1) = (uint32_t)S16(ARG(0) + 18);
    ARG(1) += ARG(2) != 0 ? 3 : 0xFFFFFFFDu;
    *H(ARG(0) + 18) = (uint16_t)ARG(1);
    f_08861848(c);
    frame_out_tails450(c);
}

/* (fighter): its count at +82 one down while set; when it runs out the round's +11 gets the fighter's
 * bit (1 << +337); then 0x08861848 and 0x08861BCC (0x20 frame). */
SFA_FUNC(088EDB70, count_82_mark_round_11_1bcc) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S16(c->r[16] + 82);
    *W(c->r[29] + 20) = c->r[31];
    int zero = ARG(0) == 0;
    ARG(0) -= 1;
    if (!zero) {
        c->r[5] = ARG(0) << 16;
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
        ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
        if (ARG(0) == 0) {
            ARG(0) = (uint32_t)S8(c->r[16] + 337);
            c->r[5] = 1;
            ARG(0) = c->r[5] << (ARG(0) & 31);
            c->r[5] = 0x092E1228u;
            c->r[6] = (uint32_t)S8(c->r[5] + 11);
            ARG(0) = c->r[6] | ARG(0);
            *B(c->r[5] + 11) = (uint8_t)ARG(0);
        }
    }
    ARG(0) = c->r[16]; f_08861848(c);
    ARG(0) = c->r[16]; f_08861BCC(c);
    frame_s0_out_tails450(c);
}

/* (fighter): 0x08861848; 0x0886469C when bit 7 of its +75 is set; else x (+18) moved by +77 its way
 * (+11) and +77 cleared (0x20 frame). */
SFA_FUNC(088F2878, f61848_469c_or_x_by_77) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) { ARG(0) = c->r[16]; f_0886469C(c); frame_s0_out_tails450(c); return; }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    c->r[5] = *B(c->r[16] + 11);
    ARG(0) = (uint32_t)((int32_t)(ARG(0) << 24) >> 24);
    *B(c->r[16] + 77) = 0;
    if (c->r[5] == 0) ARG(0) = (uint32_t)((int32_t)((0 - ARG(0)) << 16) >> 16);
    c->r[5] = (uint32_t)S16(c->r[16] + 18);
    ARG(0) = c->r[5] + ARG(0);
    *H(c->r[16] + 18) = (uint16_t)ARG(0);
    frame_s0_out_tails450(c);
}

/* (fighter): when its +77 is set, +7 one up and a new object 0x08822EAC (0x76, 0xC), in use (+0 = 1,
 * +1 = 0), owned by it (+88), with +100 = -17 and +108 = 0x67; then 0x08861848 (0x20 frame). */
SFA_FUNC(08905AD4, if_77_spawn_76) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) = 0x76;
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 0xC; f_08822EAC(c);
        ARG(0) = c->r[2];
        c->r[5] = 1;
        if (ARG(0) != 0) {
            *B(ARG(0)) = 1;
            *B(ARG(0) + 1) = 0;
            c->r[5] = 0xFFFFFFEFu;
            *W(ARG(0) + 88) = c->r[16];
            c->r[6] = 0x67;
            *W(ARG(0) + 100) = 0xFFFFFFEFu;
            *W(ARG(0) + 108) = 0x67;
        }
    }
    ARG(0) = c->r[16]; f_08861848(c);
    frame_s0_out_tails450(c);
}



void f_08822EAC(Cpu *c);
void f_088370D8(Cpu *c);
void f_0886163C(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861724(Cpu *c);
void f_08861848(Cpu *c);
void f_08861A38(Cpu *c);
void f_08861BE8(Cpu *c);
void f_08862004(Cpu *c);
void f_08864888(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0887C614(Cpu *c);
void f_0887D144(Cpu *c);
void f_0887FD2C(Cpu *c);
void f_0892B188(Cpu *c);
void f_089376A8(Cpu *c);
void f_08961448(Cpu *c);
void f_0896A34C(Cpu *c);
void f_0896F62C(Cpu *c);
void f_08999370(Cpu *c);

static void frame_out_tails451(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails451(Cpu *c) {
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails451(Cpu *c) {
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): +235 and +696 cleared, +7 one up, +262 = 1, +83 = 0x1F, its count at +254 one down unless
 * +80 is set, +110 cleared, then 0x088616EC (fighter, 0x32) (0x20 frame). */
static void up_83_1f_count_254_16ec_32_at(Cpu *c, uint32_t back) {
    c->r[29] -= 0x20;
    ARG(1) = *B(ARG(0) + 7);
    *B(ARG(0) + 235) = 0;
    ARG(1) += 1;
    *B(ARG(0) + 7) = (uint8_t)ARG(1);
    ARG(1) = 1;
    *B(ARG(0) + 696) = 0;
    *B(ARG(0) + 262) = 1;
    ARG(1) = ARG(0) + 0x53;
    ARG(2) = 0x1F;
    *B(ARG(1)) = 0x1F;
    ARG(1) = (uint32_t)S8(ARG(0) + 80);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) == 0) {
        ARG(1) = (uint32_t)S8(ARG(0) + 254) - 1;
        *B(ARG(0) + 254) = (uint8_t)ARG(1);
    }
    ARG(1) = ARG(0) + 0x6C;
    *H(ARG(1) + 2) = 0;
    ARG(1) = 0x32; c->r[31] = back; f_088616EC(c);
    frame_out_tails451(c);
}

/* (fighter): 0x0896F62C; once it is falling (+100 below zero) and y (+22) is not past its floor (+132)
 * (as half-words), it lands there (+20, +73 cleared) and 0x08864888; else 0x08861848 (0x20 frame). */
static void falling_land_4888_at(Cpu *c, void (*fn)(Cpu *), uint32_t b1, uint32_t b2, uint32_t b3) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[31] = b1; fn(c);
    ARG(0) = *W(c->r[16] + 100);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        ARG(1) = (uint32_t)S16(c->r[16] + 22);
        ARG(2) = ARG(0) & 0xFFFF;
        ARG(1) &= 0xFFFF;
        ARG(1) = (int32_t)ARG(2) < (int32_t)ARG(1);
        if (ARG(1) == 0) {
            *H(c->r[16] + 22) = (uint16_t)ARG(0);
            *H(c->r[16] + 20) = 0;
            *B(c->r[16] + 73) = 0;
            ARG(0) = c->r[16]; c->r[31] = b2; f_08864888(c);
            frame_s0_out_tails451(c);
            return;
        }
    }
    ARG(0) = c->r[16]; c->r[31] = b3; f_08861848(c);
    frame_s0_out_tails451(c);
}

/* (fighter): 0x08861848 unless its +77 is set; then, when fn says so and y (+22) is not past its floor
 * (+132), +7 one up, it lands (y +20 the floor, +73 cleared) and 0x0887C614 (0x20 frame). Two copies. */
static void land_after_check_at(Cpu *c, void (*fn)(Cpu *), uint32_t b1, uint32_t b2, uint32_t b3) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(1) == 0) { ARG(0) = c->r[16]; c->r[31] = b1; f_08861848(c); }
    ARG(0) = c->r[16]; c->r[31] = b2; fn(c);
    if (c->r[2] != 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        ARG(1) = (uint32_t)S16(c->r[16] + 22);
        ARG(1) = (int32_t)ARG(0) < (int32_t)ARG(1);
        if (ARG(1) == 0) {
            ARG(1) = *B(c->r[16] + 7);
            ARG(0) <<= 16;
            ARG(1) += 1;
            *B(c->r[16] + 7) = (uint8_t)ARG(1);
            *W(c->r[16] + 20) = ARG(0);
            *B(c->r[16] + 73) = 0;
            ARG(0) = c->r[16]; c->r[31] = b3; f_0887C614(c);
        }
    }
    frame_s0_out_tails451(c);
}

/* (fighter): +7 one up, 0x0892B188, +262 = 1, 0x0887D144, 0x0886CA2C (fighter, -48), 0x088370D8, +235,
 * +194 and +552 cleared, +696 = 1, then 0x088616EC (fighter, 3) (s0, s1 kept, 0x20 frame). */
SFA_FUNC(0892C5A8, up_b188_ca2c_16ec_3) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[17];
    c->r[5] += 1;
    *W(c->r[29] + 24) = c->r[31];
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    f_0892B188(c);
    c->r[17] = 1;
    *B(c->r[16] + 262) = 1;
    ARG(0) = c->r[16]; f_0887D144(c);
    ARG(0) = c->r[16]; c->r[5] = 0xFFFFFFD0u; f_0886CA2C(c);
    ARG(0) = c->r[16]; f_088370D8(c);
    *B(c->r[16] + 235) = 0;
    *B(c->r[16] + 696) = 1;
    *B(c->r[16] + 194) = 0;
    *B(c->r[16] + 552) = 0;
    ARG(0) = c->r[16]; c->r[5] = 3; f_088616EC(c);
    tail_s0_s1_tails451(c);
}

/* (fighter): 0x08862004; when it says so and it is falling (+100 below zero), it lands (+235, +73
 * cleared, y +20 its floor +132), 0x0887C614, +197 = 2 and 0x0886163C (fighter, 0x11); else 0x08861848
 * (0x20 frame). */
SFA_FUNC(0892D5CC, f2004_falling_land_197_163c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08862004(c);
    if (c->r[2] != 0) {
        ARG(0) = *W(c->r[16] + 100);
        if ((int32_t)ARG(0) < 0) {
            ARG(0) = (uint32_t)S16(c->r[16] + 132);
            *B(c->r[16] + 235) = 0;
            ARG(0) <<= 16;
            *W(c->r[16] + 20) = ARG(0);
            *B(c->r[16] + 73) = 0;
            ARG(0) = c->r[16]; f_0887C614(c);
            ARG(0) = 2;
            *B(c->r[16] + 197) = 2;
            ARG(0) = c->r[16]; c->r[5] = 0x11; f_0886163C(c);
            frame_s0_out_tails451(c);
            return;
        }
    }
    ARG(0) = c->r[16]; f_08861848(c);
    frame_s0_out_tails451(c);
}

/* (fighter): 0x089376A8; once y (+22) is above its floor (+132), it lands (+73, +20 cleared, y the
 * floor, +7 one up), +656 cleared, +82 = 4 and 0x08861724 (fighter, 0x14) (0x20 frame). */
SFA_FUNC(089345FC, f76a8_land_1724_14) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_089376A8(c);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (int32_t)c->r[5] < (int32_t)ARG(0);
    if (c->r[5] != 0) {
        c->r[5] = *B(c->r[16] + 7);
        *B(c->r[16] + 73) = 0;
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        *H(c->r[16] + 20) = 0;
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        *B(c->r[16] + 656) = 0;
        ARG(0) = 4;
        c->r[5] = c->r[16] + 0x52;
        *B(c->r[5]) = 4;
        ARG(0) = c->r[16]; c->r[5] = 0x14; f_08861724(c);
    }
    frame_s0_out_tails451(c);
}

/* (fighter): 0x08861848; when bit 0 of its +77 is set, +7 one up, facing (+11) from +697, +16 and +123
 * cleared, +237 = 1 when +81 is set (else -1) (0x20 frame). */
SFA_FUNC(0894AF6C, f61848_by_77_bit0_face_237) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77) & 1;
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S8(c->r[16] + 697);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 11) = (uint8_t)c->r[5];
        *H(c->r[16] + 16) = 0;
        ARG(0) = (uint32_t)S8(c->r[16] + 81);
        *B(c->r[16] + 123) = 0;
        ARG(0) = ARG(0) != 0 ? 1 : 0xFFFFFFFFu;
        *B(c->r[16] + 237) = (uint8_t)ARG(0);
    }
    frame_s0_out_tails451(c);
}

/* (fighter): 0x08961448; when it answers below zero and y (+22) is not past its floor (+132), step 3,
 * it lands (y the floor, +20 and +73 cleared), +104 = -0x4000 and 0x088616EC (fighter, 0x35); else
 * 0x08861848 (0x20 frame). */
SFA_FUNC(0895D7AC, f1448_land_step_3_35) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08961448(c);
    if ((int32_t)c->r[2] < 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
        int past = c->r[5] != 0;
        c->r[5] = 3;
        if (!past) {
            *B(c->r[16] + 7) = 3;
            *H(c->r[16] + 22) = (uint16_t)ARG(0);
            *H(c->r[16] + 20) = 0;
            ARG(0) = 0xFFFFC000u;
            *B(c->r[16] + 73) = 0;
            *W(c->r[16] + 104) = 0xFFFFC000u;
            ARG(0) = c->r[16]; c->r[5] = 0x35; f_088616EC(c);
            frame_s0_out_tails451(c);
            return;
        }
    }
    ARG(0) = c->r[16]; f_08861848(c);
    frame_s0_out_tails451(c);
}

/* (fighter): 0x0896A34C; once +96 is below zero, +7 one up, +96 and +104 cleared, +100 = -0x40000, +108
 * = -0x4000 and 0x08861848; else 0x08861848 unless its +77 is set (0x20 frame). */
SFA_FUNC(089684E4, a34c_drop_when_back) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_0896A34C(c);
    ARG(0) = *W(c->r[16] + 96);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = *B(c->r[16] + 7);
        *W(c->r[16] + 96) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *W(c->r[16] + 104) = 0;
        ARG(0) = 0xFFFC0000u;
        c->r[5] = 0xFFFFC000u;
        *W(c->r[16] + 100) = 0xFFFC0000u;
        *W(c->r[16] + 108) = 0xFFFFC000u;
        ARG(0) = c->r[16]; f_08861848(c);
    } else {
        ARG(0) = (uint32_t)S8(c->r[16] + 77);
        if (ARG(0) == 0) { ARG(0) = c->r[16]; f_08861848(c); }
    }
    frame_s0_out_tails451(c);
}

/* (fighter): when its +77 is set, +7 one up, +237 = 1 when +81 is set (else -1), 0x0887FD2C (fighter,
 * 0x20, 0x54) and 0x08861848; else 0x08861848 (0x20 frame). */
SFA_FUNC(08976D80, if_77_up_fd2c_54) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) { ARG(0) = c->r[16]; f_08861848(c); frame_s0_out_tails451(c); return; }
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = (uint32_t)S8(c->r[16] + 81);
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = c->r[5] != 0 ? 1 : 0xFFFFFFFFu;
    *B(c->r[16] + 237) = (uint8_t)ARG(0);
    ARG(0) = c->r[16];
    c->r[5] = 0x20;
    c->r[6] = 0x54; f_0887FD2C(c);
    ARG(0) = c->r[16]; f_08861848(c);
    frame_s0_out_tails451(c);
}

/* (rec, fighter): 0x08861BE8 (fighter) unless bit 7 of the fighter's +75 is set; then the rec's +196
 * one up, a new object 0x08822EAC (0x44, 5) owned by the fighter, and 0x08861A38 (fighter, 0x65, 1)
 * (0x20 frame). */
SFA_FUNC(089904D4, by_75_spawn_44_1a38) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S8(c->r[5] + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = c->r[5];
    if ((int32_t)c->r[6] >= 0) { ARG(0) = c->r[16]; f_08861BE8(c); frame_s0_out_tails451(c); return; }
    c->r[5] = ARG(0);
    c->r[6] = (uint32_t)S8(c->r[5] + 196) + 1;
    ARG(0) = 0x44;
    *B(c->r[5] + 196) = (uint8_t)c->r[6];
    c->r[5] = 5; f_08822EAC(c);
    ARG(0) = c->r[2];
    if (ARG(0) != 0) *W(ARG(0) + 88) = c->r[16];
    ARG(0) = c->r[16];
    c->r[5] = 0x65;
    c->r[6] = 1; f_08861A38(c);
    frame_s0_out_tails451(c);
}

SFA_FUNC(08998D4C, land_after_9370) { land_after_check_at(c, f_08999370, 0x08998D6Cu, 0x08998D74u, 0x08998DB0u); }

SFA_FUNC(089B1968, up_83_1f_count_254_16ec_32_b) { up_83_1f_count_254_16ec_32_at(c, 0x089B19C4u); }

SFA_FUNC(0896F3C0, f62c_falling_land_4888) { falling_land_4888_at(c, f_0896F62C, 0x0896F3D4u, 0x0896F410u, 0x0896F428u); }



void f_08821330(Cpu *c);
void f_088370D8(Cpu *c);
void f_0886163C(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886469C(Cpu *c);
void f_0886B68C(Cpu *c);
void f_0886D468(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_0886E3CC(Cpu *c);
void f_0887C614(Cpu *c);
void f_0887D144(Cpu *c);
void f_0887DD30(Cpu *c);
void f_08963F34(Cpu *c);
void f_0896F62C(Cpu *c);
void f_08999370(Cpu *c);

static void frame_out_tails452(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails452(Cpu *c) {
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails452(Cpu *c) {
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): when its +77 is above zero, +7 one up, +82 = n, +108 its x (+18), 0x0887DD30 (fighter, the
 * +1 of the record at +296) and 0x0886E3CC (fighter, the byte at 0x08A53756, 4); then 0x08861848 (0x20
 * frame). Two copies. */
static void if_77_up_82_dd30_e3cc_at(Cpu *c, uint32_t n, uint32_t b1, uint32_t b2, uint32_t b3) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    if ((int32_t)ARG(1) > 0) {
        ARG(0) = *B(c->r[16] + 7) + 1u;
        ARG(1) = n;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = (uint32_t)S16(c->r[16] + 18);
        *H(c->r[16] + 82) = (uint16_t)n;
        ARG(1) = *W(c->r[16] + 296);
        *W(c->r[16] + 108) = ARG(0);
        ARG(1) = *B(ARG(1) + 1);
        ARG(0) = c->r[16]; c->r[31] = b1; f_0887DD30(c);
        ARG(0) = 0x08A53754u;
        ARG(1) = *B(ARG(0) + 2);
        ARG(0) = c->r[16]; ARG(2) = 4; c->r[31] = b2; f_0886E3CC(c);
    }
    ARG(0) = c->r[16]; c->r[31] = b3; f_08861848(c);
    frame_s0_out_tails452(c);
}

SFA_FUNC(0890581C, if_77_up_82_8_dd30_e3cc) { if_77_up_82_dd30_e3cc_at(c, 8, 0x08905860u, 0x08905878u, 0x08905880u); }

SFA_FUNC(0890593C, if_77_up_82_10_dd30_e3cc) { if_77_up_82_dd30_e3cc_at(c, 0x10, 0x08905980u, 0x08905998u, 0x089059A0u); }

/* (fighter): when bit 7 of its +75 is set, +7 one up, 0x0886163C (fighter, 0x39) and x (+16) the
 * other's (0x08821330) + 0x600000 (0x1200000 when its +337 is set); else 0x08861848 (0x20 frame). */
SFA_FUNC(08905A60, by_75_163c_39_x_by_other) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] >= 0) { ARG(0) = c->r[16]; f_08861848(c); frame_s0_out_tails452(c); return; }
    c->r[5] = *B(c->r[16] + 7) + 1u;
    ARG(0) = c->r[16];
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    c->r[5] = 0x39; f_0886163C(c);
    ARG(0) = c->r[16]; f_08821330(c);
    c->r[6] = (uint32_t)S8(c->r[16] + 337);
    c->r[5] = c->r[2];
    ARG(0) = 0x600000;
    if (c->r[6] != 0) ARG(0) = 0x1200000;
    c->r[5] = *W(c->r[5] + 16);
    ARG(0) += c->r[5];
    *W(c->r[16] + 16) = ARG(0);
    frame_s0_out_tails452(c);
}

/* (fighter): +7 one up, +96 = 0x20000 its way (+11) and its other speeds cleared, 0x0886D468,
 * 0x088370D8, 0x0887D144, then 0x088616EC (fighter, 0x15 + +194) (0x20 frame). */
SFA_FUNC(08927104, up_slide_three_calls_16ec_15) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    *W(c->r[16] + 108) = 0;
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *W(c->r[16] + 100) = 0;
    *W(c->r[16] + 104) = 0;
    c->r[5] = *B(c->r[16] + 11);
    ARG(0) = 0x20000;
    *W(c->r[29] + 20) = c->r[31];
    if (c->r[5] == 0) ARG(0) = 0xFFFE0000u;
    *W(c->r[16] + 96) = ARG(0);
    ARG(0) = c->r[16]; f_0886D468(c);
    ARG(0) = c->r[16]; f_088370D8(c);
    ARG(0) = c->r[16]; f_0887D144(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16];
    c->r[5] = (c->r[5] + 0x15) & 0xFFFF;
    f_088616EC(c);
    frame_s0_out_tails452(c);
}

/* (fighter): 0x08861848; when its +77 is 3, +7 one up, in the air (+73 = 1) and +96 = 0xA0000 its way
 * (+11); otherwise x (+16) by +96 (0x20 frame). */
SFA_FUNC(08927264, f61848_by_77_3_leap_or_slide) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    c->r[5] = 3;
    if (ARG(0) == 3) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 1;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 73) = 1;
        c->r[5] = *B(c->r[16] + 11);
        ARG(0) = 0xA0000;
        if (c->r[5] == 0) ARG(0) = 0xFFF60000u;
        *W(c->r[16] + 96) = ARG(0);
    } else {
        ARG(0) = *W(c->r[16] + 16);
        c->r[5] = *W(c->r[16] + 96);
        ARG(0) += c->r[5];
        *W(c->r[16] + 16) = ARG(0);
    }
    frame_s0_out_tails452(c);
}

/* (fighter): when bit 7 of its +75 is set, 0x0886E3CC (its owner (+92), 9, 8) and (fighter, 9, 8), +7
 * one up, 0x0887DD30 (fighter, 0x6C) and 0x088616EC (fighter, 4); else 0x08861848 (0x20 frame). */
SFA_FUNC(0893252C, by_75_two_e3cc_dd30_16ec_4) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] >= 0) { ARG(0) = c->r[16]; f_08861848(c); frame_s0_out_tails452(c); return; }
    ARG(0) = *W(c->r[16] + 92); c->r[5] = 9; c->r[6] = 8; f_0886E3CC(c);
    ARG(0) = c->r[16]; c->r[5] = 9; c->r[6] = 8; f_0886E3CC(c);
    c->r[5] = *B(c->r[16] + 7) + 1u;
    ARG(0) = c->r[16];
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    c->r[5] = 0x6C; f_0887DD30(c);
    ARG(0) = c->r[16]; c->r[5] = 4; f_088616EC(c);
    frame_s0_out_tails452(c);
}

/* (fighter): its count at +83, when set, one down; at zero, its side's bit (1 << +337) set in the byte
 * at 0x092E1233; then 0x08861848 (0x20 frame). */
SFA_FUNC(0894067C, count_83_mark_side) {
    c->r[29] -= 0x20;
    ARG(1) = ARG(0) + 0x52;
    ARG(2) = (uint32_t)S8(ARG(1) + 1);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) += 1;
    if (ARG(2) != 0) {
        ARG(2) = (uint32_t)S8(ARG(1)) - 1;
        ARG(3) = ARG(2) << 24;
        *B(ARG(1)) = (uint8_t)ARG(2);
        ARG(1) = (uint32_t)((int32_t)ARG(3) >> 24);
        if (ARG(1) == 0) {
            ARG(1) = (uint32_t)S8(ARG(0) + 337);
            ARG(2) = 1;
            ARG(1) = ARG(2) << (ARG(1) & 31);
            ARG(2) = 0x092E1228u;
            ARG(3) = (uint32_t)S8(ARG(2) + 11);
            ARG(1) = ARG(3) | ARG(1);
            *B(ARG(2) + 11) = (uint8_t)ARG(1);
        }
    }
    f_08861848(c);
    frame_out_tails452(c);
}

/* (fighter): 0x08963F34; when it says so, 0x0887C614 and it lands (y +22 its floor +132, +20 cleared),
 * then 0x0886469C when its +373 is set, else +7 one up and 0x088616EC (fighter, 0x2E); otherwise
 * 0x08861848 (0x20 frame). */
SFA_FUNC(0896481C, f3f34_land_by_373) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08963F34(c);
    if (c->r[2] == 0) { ARG(0) = c->r[16]; f_08861848(c); frame_s0_out_tails452(c); return; }
    ARG(0) = c->r[16]; f_0887C614(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S8(c->r[16] + 373);
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    *H(c->r[16] + 20) = 0;
    if (c->r[5] != 0) { ARG(0) = c->r[16]; f_0886469C(c); frame_s0_out_tails452(c); return; }
    c->r[5] = *B(c->r[16] + 7) + 1u;
    ARG(0) = c->r[16];
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    c->r[5] = 0x2E; f_088616EC(c);
    frame_s0_out_tails452(c);
}

/* (fighter): the handler for its +7 called, from the table at 0x08A8B9D8 (then 0x0886DDCC) when its
 * +192 is 2, else from the one at 0x08A8B9BC (0x20 frame). */
SFA_FUNC(08969D54, step_7_by_192) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = (uint32_t)S8(c->r[16] + 192);
    ARG(0) = *B(c->r[16] + 7);
    c->r[6] = 2;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) <<= 2;
    if (c->r[5] == 2) {
        c->r[5] = 0x08A8B9D8u;
        ARG(0) += c->r[5];
        c->r[5] = *W(ARG(0));
        ARG(0) = c->r[16]; rt_call_indirect(c, c->r[5]);
        ARG(0) = c->r[16]; f_0886DDCC(c);
    } else {
        c->r[5] = 0x08A8B9BCu;
        ARG(0) += c->r[5];
        c->r[5] = *W(ARG(0));
        ARG(0) = c->r[16]; rt_call_indirect(c, c->r[5]);
    }
    frame_s0_out_tails452(c);
}

/* (fighter): 0x0896F62C; once y (+22) is not past its floor (+132) (as half-words), it lands there (+20,
 * +73 cleared), +7 one up and 0x0887C614; then 0x08861848 unless its +77 is set (0x20 frame). */
SFA_FUNC(0896F118, f62c_land_c614_unless_77) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_0896F62C(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    c->r[6] = ARG(0) & 0xFFFF;
    c->r[5] &= 0xFFFF;
    c->r[5] = (int32_t)c->r[6] < (int32_t)c->r[5];
    if (c->r[5] == 0) {
        c->r[5] = *B(c->r[16] + 7);
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        ARG(0) = c->r[5] + 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *H(c->r[16] + 20) = 0;
        *B(c->r[16] + 73) = 0;
        ARG(0) = c->r[16]; f_0887C614(c);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) { ARG(0) = c->r[16]; f_08861848(c); }
    frame_s0_out_tails452(c);
}

/* (fighter): the handler the table at 0x08A96708 holds for its +7, called; then the one at 0x08A96714
 * holds for its +196, called with (fighter, its +600 as it was) (s0, s1 kept, 0x20 frame). */
SFA_FUNC(0899018C, step_7_then_196_with_600) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = 0x08A96708u;
    ARG(0) <<= 2;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(c->r[16] + 600);
    ARG(0) += c->r[5];
    c->r[5] = *W(ARG(0));
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; rt_call_indirect(c, c->r[5]);
    ARG(0) = (uint32_t)S8(c->r[16] + 196);
    c->r[5] = 0x08A96714u;
    ARG(0) = (ARG(0) << 2) + c->r[5];
    c->r[6] = *W(ARG(0));
    ARG(0) = c->r[16]; c->r[5] = c->r[17]; rt_call_indirect(c, c->r[6]);
    tail_s0_s1_tails452(c);
}

/* (fighter): 0x08999370; when it says so and y (+22) is below its floor (+132), step 3, it lands (y
 * +20 the floor, +73 cleared), +104 = -0x4000 and 0x088616EC (fighter, 0x35); else 0x08861848 (0x20
 * frame). */
SFA_FUNC(08995558, f9370_land_step_3_35) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08999370(c);
    if (c->r[2] != 0) {
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = (int32_t)c->r[5] < (int32_t)ARG(0);
        int below = c->r[5] != 0;
        c->r[5] = 3;
        if (below) {
            ARG(0) <<= 16;
            *B(c->r[16] + 7) = 3;
            *W(c->r[16] + 20) = ARG(0);
            ARG(0) = 0xFFFFC000u;
            *B(c->r[16] + 73) = 0;
            *W(c->r[16] + 104) = 0xFFFFC000u;
            ARG(0) = c->r[16]; c->r[5] = 0x35; f_088616EC(c);
            frame_s0_out_tails452(c);
            return;
        }
    }
    ARG(0) = c->r[16]; f_08861848(c);
    frame_s0_out_tails452(c);
}

/* (fighter): when its +77 is set, +7 one up, the byte at 0x092E124B = 0x30, 0x0886B68C (fighter, 0x52),
 * 0x0886E3CC (its owner (+92), 9, 4) and (fighter, 9, 4); then 0x08861848 (0x20 frame). */
SFA_FUNC(0899C7F8, if_77_b68c_52_two_e3cc) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = *B(c->r[16] + 7) + 1u;
        c->r[5] = 0x30;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = 0x092E1228u;
        *B(ARG(0) + 35) = 0x30;
        ARG(0) = c->r[16]; c->r[5] = 0x52; f_0886B68C(c);
        ARG(0) = *W(c->r[16] + 92); c->r[5] = 9; c->r[6] = 4; f_0886E3CC(c);
        ARG(0) = c->r[16]; c->r[5] = 9; c->r[6] = 4; f_0886E3CC(c);
    }
    ARG(0) = c->r[16]; f_08861848(c);
    frame_s0_out_tails452(c);
}



void f_0886163C(Cpu *c);
void f_088616EC(Cpu *c);
void f_0886175C(Cpu *c);
void f_08861848(Cpu *c);
void f_08862004(Cpu *c);
void f_0886469C(Cpu *c);
void f_0886B144(Cpu *c);
void f_088768F0(Cpu *c);
void f_0887C408(Cpu *c);
void f_0887C614(Cpu *c);
void f_0887FD2C(Cpu *c);
void f_088D2DBC(Cpu *c);
void f_088D31AC(Cpu *c);
void f_088D35C0(Cpu *c);
void f_088D35D0(Cpu *c);
void f_088D36D0(Cpu *c);
void f_088D3960(Cpu *c);
void f_088D3A64(Cpu *c);
void f_088D3EC0(Cpu *c);
void f_08908C04(Cpu *c);
void f_0893F1D0(Cpu *c);
void f_089BD024(Cpu *c);
void f_089BD068(Cpu *c);

static void frame_out_tails453(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails453(Cpu *c) {
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails453(Cpu *c) {
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): 0x08862004 and 0x088D35D0; when that answers 1, +73 cleared, +7 one up, 0x088D36D0,
 * 0x088D2DBC, 0x088D3960 (fighter, 0, 0) and 0x088616EC (fighter, k), +262 cleared after it when
 * asked; else 0x088D3EC0 (0x20 frame). Two copies. */
static void f35d0_land_up_16ec_at(Cpu *c, uint32_t k, int clear262, const uint32_t *b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[31] = b[0]; f_08862004(c);
    ARG(0) = c->r[16]; c->r[31] = b[1]; f_088D35D0(c);
    ARG(0) = 1;
    if (c->r[2] != 1) { ARG(0) = c->r[16]; c->r[31] = b[6]; f_088D3EC0(c); frame_s0_out_tails453(c); return; }
    ARG(0) = *B(c->r[16] + 7);
    *B(c->r[16] + 73) = 0;
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = c->r[16]; c->r[31] = b[2]; f_088D36D0(c);
    ARG(0) = c->r[16]; c->r[31] = b[3]; f_088D2DBC(c);
    ARG(0) = c->r[16]; ARG(1) = 0; ARG(2) = 0; c->r[31] = b[4]; f_088D3960(c);
    ARG(0) = c->r[16]; ARG(1) = k; c->r[31] = b[5]; f_088616EC(c);
    if (clear262) *B(c->r[16] + 262) = 0;
    frame_s0_out_tails453(c);
}

/* (fighter): +820 the high byte of +822, 0x088616EC (fighter, 0x1D + +78), +28 by ten times +821, then
 * 0x0886175C (s0, s1 kept, 0x20 frame). Two copies. */
static void set_820_16ec_skip_28_at(Cpu *c, uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    ARG(0) = (uint32_t)S16(c->r[17] + 2) & 0xFF00;
    ARG(0) = (uint32_t)((int32_t)ARG(0) >> 8);
    *B(c->r[17]) = (uint8_t)ARG(0);
    ARG(1) = (uint32_t)S8(c->r[16] + 78);
    ARG(0) = c->r[16];
    ARG(1) += 0x1D;
    *W(c->r[29] + 24) = c->r[31];
    ARG(1) &= 0xFFFF; c->r[31] = b1; f_088616EC(c);
    ARG(0) = *B(c->r[17] + 1);
    ARG(2) = ARG(0) << 3;
    ARG(1) = *W(c->r[16] + 28);
    ARG(2) = ARG(0) + ARG(2);
    ARG(0) += ARG(2);
    ARG(0) = ARG(1) + ARG(0);
    *W(c->r[16] + 28) = ARG(0);
    ARG(0) = c->r[16]; c->r[31] = b2; f_0886175C(c);
    tail_s0_s1_tails453(c);
}

/* (fighter): 0x08861848 while the byte at 0x092E124C or 0x092E1244 is set; else +7 one up and 0x0886163C
 * (fighter, 0x23 when its +692 is 6, else 0x24) (0x20 frame). (A copy of 0x0895809C.) */
SFA_FUNC(089B034C, unless_round_flags_163c_by_692_c) {
    c->r[29] -= 0x20;
    ARG(1) = 0x092E1228u;
    ARG(2) = (uint32_t)S8(ARG(1) + 36);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(2) == 0) {
        ARG(1) = (uint32_t)S8(ARG(1) + 28);
        if (ARG(1) == 0) {
            ARG(1) = *B(ARG(0) + 7);
            ARG(2) = (uint32_t)S8(ARG(0) + 692);
            ARG(1) += 1;
            *B(ARG(0) + 7) = (uint8_t)ARG(1);
            ARG(1) = 6;
            if (ARG(2) == 6) { ARG(1) = 0x23; f_0886163C(c); }
            else { ARG(1) = 0x24; f_0886163C(c); }
            frame_out_tails453(c);
            return;
        }
    }
    f_08861848(c);
    frame_out_tails453(c);
}

/* (fighter): 0x088D3EC0 while its owner's (+92) +228 is clear; else, once that object is within 80 of
 * it (x +18), +7 one up and 0x088D3A64 (fighter, 5) (0x20 frame). */
SFA_FUNC(089B8570, near_owner_228_3a64_5) {
    c->r[29] -= 0x20;
    ARG(1) = *W(ARG(0) + 92);
    ARG(3) = *W(ARG(1) + 228);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(3) == 0) { f_088D3EC0(c); frame_out_tails453(c); return; }
    ARG(3) = (uint32_t)S16(ARG(3) + 18);
    ARG(2) = (uint32_t)S16(ARG(0) + 18);
    ARG(1) = ARG(3) - ARG(2);
    ARG(3) = ARG(2) - ARG(3);
    if ((int32_t)ARG(1) >= 0) ARG(3) = (int32_t)ARG(1) < 81;
    else ARG(3) = (int32_t)ARG(3) < 81;
    if (ARG(3) != 0) {
        ARG(2) = *B(ARG(0) + 7) + 1u;
        ARG(1) = 5;
        *B(ARG(0) + 7) = (uint8_t)ARG(2);
        f_088D3A64(c);
    }
    frame_out_tails453(c);
}

/* (fighter): 0x088D3EC0; then when its +77 is set, +7 one up, +82 = 60, +96 = 0x60000 its way (+11),
 * +104 = 0 and 0x088D35C0 (fighter, its facing) (0x20 frame). */
SFA_FUNC(089BC818, f3ec0_if_77_35c0) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7) + 1u;
        c->r[5] = 0x3C;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *H(c->r[16] + 82) = 0x3C;
        ARG(0) = 0x60000;
        *W(c->r[16] + 96) = 0x60000;
        ARG(0) = *B(c->r[16] + 11);
        *W(c->r[16] + 104) = 0;
        if (ARG(0) == 0) {
            c->r[5] = 0 - *W(c->r[16] + 96);
            *W(c->r[16] + 96) = c->r[5];
        }
        c->r[5] = ARG(0);
        ARG(0) = c->r[16]; f_088D35C0(c);
    }
    frame_s0_out_tails453(c);
}

/* (fighter): 0x088D3EC0; then unless its +77 is set, +7 one up, in the air (+73 = 1) and its speeds
 * set (+96 0x40000 its way (+11), +104 0, +100 0x40000, +108 -0x6000) (0x20 frame). */
SFA_FUNC(089BCC8C, f3ec0_unless_77_jump_40000) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 7) + 1u;
        c->r[5] = 0x40000;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *W(c->r[16] + 96) = 0x40000;
        *W(c->r[16] + 104) = 0;
        ARG(0) = 0xFFFFA000u;
        *W(c->r[16] + 100) = 0x40000;
        *W(c->r[16] + 108) = 0xFFFFA000u;
        c->r[5] = 1;
        ARG(0) = *B(c->r[16] + 11);
        *B(c->r[16] + 73) = 1;
        if (ARG(0) != 0) {
            ARG(0) = 0 - *W(c->r[16] + 96);
            *W(c->r[16] + 96) = ARG(0);
        }
    }
    frame_s0_out_tails453(c);
}

/* (fighter): when bit 7 of its +75 is set, +832 = 1, in the air (+73 = 1), 0x089BD024, +78 = -1,
 * 0x089BD068 and +492, +493, +262 cleared; else 0x088D31AC when its +77 is set, then 0x088D3EC0 (0x20
 * frame). */
SFA_FUNC(089BD1D0, by_75_d024_d068_or_31ac_3ec0) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) {
        ARG(0) = 1;
        *W(c->r[16] + 832) = 1;
        *B(c->r[16] + 73) = 1;
        ARG(0) = c->r[16]; f_089BD024(c);
        ARG(0) = 0xFFFFFFFFu;
        *B(c->r[16] + 78) = 0xFF;
        ARG(0) = c->r[16]; f_089BD068(c);
        *B(c->r[16] + 493) = 0;
        *B(c->r[16] + 492) = 0;
        *B(c->r[16] + 262) = 0;
    } else {
        ARG(0) = (uint32_t)S8(c->r[16] + 77);
        if (ARG(0) != 0) { ARG(0) = c->r[16]; f_088D31AC(c); }
        ARG(0) = c->r[16]; f_088D3EC0(c);
    }
    frame_s0_out_tails453(c);
}

/* (fighter): 0x08862004 and 0x088D35D0; when that answers 1, +7 = 7, +73 and +591 cleared, 0x088D36D0,
 * 0x088D2DBC, 0x088D3960 (fighter, 0, 0), 0x088616EC (fighter, 0xC + +194) and +262 cleared; else
 * 0x088D3EC0 (0x20 frame). */
SFA_FUNC(089C18CC, f35d0_land_step_7_16ec_c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08862004(c);
    ARG(0) = c->r[16]; f_088D35D0(c);
    ARG(0) = 1;
    int other = c->r[2] != 1;
    ARG(0) = 7;
    if (other) { ARG(0) = c->r[16]; f_088D3EC0(c); frame_s0_out_tails453(c); return; }
    *B(c->r[16] + 7) = 7;
    *B(c->r[16] + 73) = 0;
    *B(c->r[16] + 591) = 0;
    ARG(0) = c->r[16]; f_088D36D0(c);
    ARG(0) = c->r[16]; f_088D2DBC(c);
    ARG(0) = c->r[16]; c->r[5] = 0; c->r[6] = 0; f_088D3960(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16];
    c->r[5] += 0xC; f_088616EC(c);
    *B(c->r[16] + 262) = 0;
    frame_s0_out_tails453(c);
}

SFA_FUNC(089C19D0, f35d0_land_up_16ec_9) {
    static const uint32_t b[7] = { 0x089C19E4u, 0x089C19ECu, 0x089C1A10u, 0x089C1A18u, 0x089C1A28u, 0x089C1A34u, 0x089C1A44u };
    f35d0_land_up_16ec_at(c, 9, 1, b);
}

/* (fighter): 0x08908C04; when it answers below zero and y (+22) is not past its floor (+132), it lands
 * there (+20, +73 cleared), +7 one up and 0x0887C614; then 0x08861848 unless its +77 is set (0x20
 * frame). */
SFA_FUNC(089089CC, c04_land_c614_unless_77) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08908C04(c);
    if ((int32_t)c->r[2] < 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
        if (c->r[5] == 0) {
            c->r[5] = *B(c->r[16] + 7);
            c->r[6] = 0;
            c->r[5] += 1;
            *B(c->r[16] + 7) = (uint8_t)c->r[5];
            *H(c->r[16] + 22) = (uint16_t)ARG(0);
            *B(c->r[16] + 73) = 0;
            ARG(0) = 0;
            *H(c->r[16] + 20) = 0;
            ARG(0) = c->r[16]; f_0887C614(c);
        }
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) { ARG(0) = c->r[16]; f_08861848(c); }
    frame_s0_out_tails453(c);
}

/* (fighter): 0x08861848; when its +77 is set it steps 0x1B forward (x +18, -0x1C facing left); then,
 * when bit 7 of its +75 is set, +820 cleared and 0x0886469C (0x20 frame). */
SFA_FUNC(0890F668, f61848_step_by_77_469c_by_75) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    c->r[5] = (uint32_t)S8(c->r[16] + 77);
    ARG(0) &= 0x80;
    uint32_t back = 0x0890F6A0u;
    if (c->r[5] != 0) {
        c->r[6] = *B(c->r[16] + 11);
        c->r[5] = 0xFFE4;
        if (c->r[6] != 0) c->r[5] = 0x1B;
        c->r[6] = (uint32_t)S16(c->r[16] + 18);
        c->r[5] = c->r[6] + c->r[5];
        *H(c->r[16] + 18) = (uint16_t)c->r[5];
        if (ARG(0) == 0) { frame_s0_out_tails453(c); return; }
        back = 0x0890F6D8u;
    } else {
        int none = ARG(0) == 0;
        ARG(0) = c->r[16] + 0x334;
        if (none) { frame_s0_out_tails453(c); return; }
    }
    ARG(0) = c->r[16] + 0x334;
    *B(ARG(0)) = 0;
    ARG(0) = c->r[16]; c->r[31] = back; f_0886469C(c);
    frame_s0_out_tails453(c);
}

/* (fighter): 0x08861848; then when its +77 is set, +7 one up, +100 and +96 cleared, +108 = -0x6000,
 * 0x0886B144 (fighter, 1) and, when its owner's (+92) +698 is set, the owner's +538 cleared and
 * 0x0887C408 (fighter, its +337, 0x211) (0x20 frame). */
SFA_FUNC(089325A8, f61848_if_77_drop_b144_c408) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7);
        *W(c->r[16] + 100) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = 0xFFFFA000u;
        *W(c->r[16] + 96) = 0;
        *W(c->r[16] + 108) = 0xFFFFA000u;
        ARG(0) = c->r[16]; c->r[5] = 1; f_0886B144(c);
        ARG(0) = *W(c->r[16] + 92);
        c->r[5] = (uint32_t)S8(ARG(0) + 698);
        if (c->r[5] != 0) {
            *B(ARG(0) + 538) = 0;
            c->r[5] = (uint32_t)S8(c->r[16] + 337);
            ARG(0) = c->r[16];
            c->r[6] = 0x211; f_0887C408(c);
        }
    }
    frame_s0_out_tails453(c);
}

/* (obj): y (+20) by +100, +100 by +108; once y (+22) is below 40, +5 one up, y set to 40 (+20 cleared),
 * +100 = 0x20000 and +108 = -0x4000; then 0x088768F0 (0x20 frame). */
SFA_FUNC(0893A2C0, rise_to_40_768f0) {
    c->r[29] -= 0x20;
    ARG(1) = *W(ARG(0) + 20);
    ARG(2) = *W(ARG(0) + 100);
    ARG(3) = *W(ARG(0) + 108);
    ARG(1) += ARG(2);
    *W(ARG(0) + 20) = ARG(1);
    ARG(1) = (uint32_t)S16(ARG(0) + 22) & 0xFFFF;
    ARG(2) += ARG(3);
    ARG(1) = (int32_t)ARG(1) < 40;
    *W(c->r[29] + 16) = c->r[31];
    *W(ARG(0) + 100) = ARG(2);
    if (ARG(1) != 0) {
        ARG(1) = *B(ARG(0) + 5) + 1u;
        ARG(2) = 0x28;
        *B(ARG(0) + 5) = (uint8_t)ARG(1);
        *H(ARG(0) + 22) = 0x28;
        *H(ARG(0) + 20) = 0;
        ARG(1) = 0x20000;
        ARG(2) = 0xFFFFC000u;
        *W(ARG(0) + 100) = 0x20000;
        *W(ARG(0) + 108) = 0xFFFFC000u;
    }
    f_088768F0(c);
    frame_out_tails453(c);
}

/* (fighter): 0x0893F1D0; once y (+22) is not past its floor (+132) (as half-words), it lands there (+20,
 * +73 cleared), +7 one up, 0x0887C614 and 0x0886163C (fighter, 0x11); else 0x08861848 (0x20 frame). */
SFA_FUNC(0893F508, f1d0_land_c614_163c_11) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_0893F1D0(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    c->r[6] = ARG(0) & 0xFFFF;
    c->r[5] &= 0xFFFF;
    c->r[5] = (int32_t)c->r[6] < (int32_t)c->r[5];
    if (c->r[5] != 0) { ARG(0) = c->r[16]; f_08861848(c); frame_s0_out_tails453(c); return; }
    c->r[5] = *B(c->r[16] + 7);
    *B(c->r[16] + 73) = 0;
    c->r[5] += 1;
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    *H(c->r[16] + 20) = 0;
    ARG(0) = c->r[16]; f_0887C614(c);
    ARG(0) = c->r[16]; c->r[5] = 0x11; f_0886163C(c);
    frame_s0_out_tails453(c);
}

/* (fighter): x (+16) by +96; once it reaches the target x (+108) (from above when its +337 is set,
 * from below otherwise), it is set there, +6 = 3 and 0x0886163C (fighter, 0x23); else 0x08861848
 * (0x20 frame). */
SFA_FUNC(089477A8, slide_to_108_by_337_163c_23) {
    c->r[29] -= 0x20;
    ARG(1) = *W(ARG(0) + 16);
    ARG(3) = *W(ARG(0) + 96);
    ARG(2) = (uint32_t)S8(ARG(0) + 337);
    ARG(1) += ARG(3);
    *W(ARG(0) + 16) = ARG(1);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = *W(ARG(0) + 108);
    int there;
    if (ARG(2) != 0) {
        ARG(3) = *W(ARG(0) + 16) - ARG(1);
        there = (int32_t)ARG(3) <= 0;
        if (there) ARG(2) = 3;
    } else {
        ARG(2) = *W(ARG(0) + 16) - ARG(1);
        there = (int32_t)ARG(2) >= 0;
        ARG(2) = 3;
    }
    if (!there) { f_08861848(c); frame_out_tails453(c); return; }
    *B(ARG(0) + 6) = 3;
    *W(ARG(0) + 16) = ARG(1);
    ARG(1) = 0x23; f_0886163C(c);
    frame_out_tails453(c);
}

/* (fighter): 0x08861848; then when its +77 is set, +7 one up, facing (+11) from +697, +16 cleared,
 * +237 = 1 when +81 is set (else -1) and 0x0887FD2C (fighter, 12, 0x4D) (0x20 frame). */
SFA_FUNC(0894B35C, f61848_if_77_face_fd2c_4d) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S8(c->r[16] + 697);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 11) = (uint8_t)c->r[5];
        ARG(0) = (uint32_t)S8(c->r[16] + 81);
        *H(c->r[16] + 16) = 0;
        ARG(0) = ARG(0) != 0 ? 1 : 0xFFFFFFFFu;
        *B(c->r[16] + 237) = (uint8_t)ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = 0xC;
        c->r[6] = 0x4D; f_0887FD2C(c);
    }
    frame_s0_out_tails453(c);
}

SFA_FUNC(08903360, set_820_16ec_skip_28) { set_820_16ec_skip_28_at(c, 0x0890339Cu, 0x089033C0u); }



void f_0886163C(Cpu *c);
void f_08861724(Cpu *c);
void f_08861848(Cpu *c);

static void frame_out_tails454(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

/* (fighter): 0x08861848 unless the half-word at 0x08E75916 is 6; then +7 one up and, when its +599 is
 * set, the half-word at 0x08E75924 = 30 and 0x08861724 (fighter, 0x19); else step 2, facing (+11)
 * from +697 and 0x0886163C (fighter, 0) (0x20 frame). Two copies. */
static void by_mode_6_1724_or_163c_at(Cpu *c, const uint32_t *b) {
    c->r[29] -= 0x20;
    ARG(1) = 0x08E75910u;
    ARG(3) = *H(ARG(1) + 6);
    ARG(2) = 6;
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(3) != 6) { c->r[31] = b[0]; f_08861848(c); frame_out_tails454(c); return; }
    ARG(2) = *B(ARG(0) + 7);
    ARG(3) = (uint32_t)S8(ARG(0) + 599);
    ARG(2) += 1;
    *B(ARG(0) + 7) = (uint8_t)ARG(2);
    if (ARG(3) != 0) {
        ARG(2) = 0x1E;
        *H(ARG(1) + 20) = 0x1E;
        ARG(1) = 0x19; c->r[31] = b[1]; f_08861724(c);
        frame_out_tails454(c);
        return;
    }
    ARG(1) = 2;
    ARG(2) = (uint32_t)S8(ARG(0) + 697);
    *B(ARG(0) + 7) = 2;
    *B(ARG(0) + 11) = (uint8_t)ARG(2);
    ARG(1) = 0; c->r[31] = b[2]; f_0886163C(c);
    frame_out_tails454(c);
}

/* (fighter): 0x08861848 while the byte at 0x092E124C or 0x092E1244 is set; else +7 one up and 0x0886163C
 * (fighter, the half-word for its +692 at 0x08A9AF18) (0x20 frame). */
SFA_FUNC(0899CD68, unless_round_flags_163c_by_692_af18) {
    c->r[29] -= 0x20;
    ARG(1) = 0x092E1228u;
    ARG(2) = (uint32_t)S8(ARG(1) + 36);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(2) != 0) { f_08861848(c); frame_out_tails454(c); return; }
    ARG(1) = (uint32_t)S8(ARG(1) + 28);
    if (ARG(1) != 0) { f_08861848(c); frame_out_tails454(c); return; }
    ARG(1) = *B(ARG(0) + 7);
    ARG(2) = (uint32_t)S8(ARG(0) + 692);
    ARG(1) += 1;
    *B(ARG(0) + 7) = (uint8_t)ARG(1);
    ARG(1) = ARG(2) + ARG(2);
    ARG(2) = 0x08A9AF18u;
    ARG(1) += ARG(2);
    ARG(1) = *H(ARG(1)); f_0886163C(c);
    frame_out_tails454(c);
}

SFA_FUNC(0885F148, by_mode_6_1724_or_163c) {
    static const uint32_t b[3] = { 0x0885F170u, 0x0885F19Cu, 0x0885F1C0u };
    by_mode_6_1724_or_163c_at(c, b);
}

SFA_FUNC(0885F4E0, by_mode_6_1724_or_163c_b) {
    static const uint32_t b[3] = { 0x0885F508u, 0x0885F534u, 0x0885F558u };
    by_mode_6_1724_or_163c_at(c, b);
}



void f_0886163C(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886469C(Cpu *c);
void f_0886A530(Cpu *c);
void f_0886BB1C(Cpu *c);
void f_0886DB2C(Cpu *c);
void f_0886E294(Cpu *c);
void f_0887684C(Cpu *c);
void f_0887C408(Cpu *c);
void f_08881F94(Cpu *c);
void f_0894CBCC(Cpu *c);

static void frame_out_tails455(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails455(Cpu *c) {
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): its count at +82 one down; at zero, step 3, +237 cleared and +573 the byte of a table
 * for 0x0886E294's answer (when +81 is set) or for its +194 (0x20 frame). Two copies. */
static void count_82_573_by_table_at(Cpu *c, uint32_t table, uint32_t back) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S16(ARG(0) + 82);
    *W(c->r[29] + 16) = c->r[16];
    ARG(1) -= 1;
    ARG(2) = ARG(1) << 16;
    *H(ARG(0) + 82) = (uint16_t)ARG(1);
    ARG(0) = (uint32_t)((int32_t)ARG(2) >> 16);
    *W(c->r[29] + 20) = c->r[31];
    int run = ARG(0) != 0;
    ARG(0) = 3;
    if (!run) {
        ARG(1) = (uint32_t)S8(c->r[16] + 81);
        *B(c->r[16] + 7) = 3;
        if (ARG(1) != 0) { ARG(0) = c->r[16]; c->r[31] = back; f_0886E294(c); ARG(0) = c->r[2]; }
        else ARG(0) = (uint32_t)S8(c->r[16] + 194);
        ARG(1) = table;
        ARG(0) += ARG(1);
        ARG(0) = (uint32_t)S8(ARG(0));
        *B(c->r[16] + 237) = 0;
        *B(c->r[16] + 573) = (uint8_t)ARG(0);
    }
    frame_s0_out_tails455(c);
}

/* (fighter): 0x0886A530 and 0x0886469C when bit 7 of its +75 is set; else 0x08881F94 (with +77
 * cleared) when its +77 is set, x (+16) by +96 and +96 by +104, 0x0886DB2C and 0x08861848 (0x20
 * frame). */
SFA_FUNC(088FF5D8, by_75_469c_or_1f94_slide) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) {
        ARG(0) = c->r[16]; f_0886A530(c);
        ARG(0) = c->r[16]; f_0886469C(c);
        frame_s0_out_tails455(c);
        return;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        *B(c->r[16] + 77) = 0;
        ARG(0) = c->r[16]; f_08881F94(c);
    }
    ARG(0) = *W(c->r[16] + 16);
    c->r[5] = *W(c->r[16] + 96);
    c->r[6] = *W(c->r[16] + 104);
    ARG(0) += c->r[5];
    *W(c->r[16] + 16) = ARG(0);
    ARG(0) = c->r[5] + c->r[6];
    *W(c->r[16] + 96) = ARG(0);
    ARG(0) = c->r[16]; f_0886DB2C(c);
    ARG(0) = c->r[16]; f_08861848(c);
    frame_s0_out_tails455(c);
}

/* (fighter): 0x0886469C when bit 7 of its +75 is set; else, unless its +194 is 2 with its +80 set,
 * 0x0886BB1C (+7 cleared when it says so); then 0x08861848 (0x20 frame). */
SFA_FUNC(08914A6C, by_75_469c_or_bb1c) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[5] & 0x80;
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) != 0) { ARG(0) = c->r[16]; f_0886469C(c); frame_s0_out_tails455(c); return; }
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = 2;
    int skip = 0;
    if (c->r[5] == 2) {
        ARG(0) = (uint32_t)S8(c->r[16] + 80);
        skip = ARG(0) != 0;
    }
    if (skip) { ARG(0) = c->r[16]; f_08861848(c); frame_s0_out_tails455(c); return; }
    ARG(0) = c->r[16]; f_0886BB1C(c);
    if (c->r[2] != 0) *B(c->r[16] + 7) = 0;
    ARG(0) = c->r[16]; f_08861848(c);
    frame_s0_out_tails455(c);
}

/* (fighter): 0x08861848; then its count at +83, when set, one down, and at zero its side's bit
 * (1 << +337) set in the byte at 0x092E1233 (0x20 frame). */
SFA_FUNC(0891FE88, f61848_count_83_mark_side) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    ARG(0) = c->r[16] + 0x52;
    c->r[5] = (uint32_t)S8(ARG(0) + 1);
    ARG(0) += 1;
    if (c->r[5] != 0) {
        c->r[5] = (uint32_t)S8(ARG(0)) - 1;
        c->r[6] = c->r[5] << 24;
        *B(ARG(0)) = (uint8_t)c->r[5];
        ARG(0) = (uint32_t)((int32_t)c->r[6] >> 24);
        if (ARG(0) == 0) {
            ARG(0) = (uint32_t)S8(c->r[16] + 337);
            c->r[5] = 1;
            ARG(0) = c->r[5] << (ARG(0) & 31);
            c->r[5] = 0x092E1228u;
            c->r[6] = (uint32_t)S8(c->r[5] + 11);
            ARG(0) = c->r[6] | ARG(0);
            *B(c->r[5] + 11) = (uint8_t)ARG(0);
        }
    }
    frame_s0_out_tails455(c);
}

/* (fighter): the low byte of +82 one down; at zero, +7 one up, in the air (+73 = 1), +96 = 0x30000 its
 * way (+11) and 0x088616EC (fighter, 0x21); then 0x08861848 (0x20 frame). */
SFA_FUNC(0892C6E4, count_82lo_hop_16ec_21) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S16(ARG(0) + 82);
    c->r[6] = (c->r[5] & 0xFF) - 1;
    c->r[5] &= 0xFF00;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] |= c->r[6];
    *W(c->r[29] + 20) = c->r[31];
    *H(ARG(0) + 82) = (uint16_t)c->r[5];
    if (c->r[6] == 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 1;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 73) = 1;
        c->r[5] = *B(c->r[16] + 11);
        ARG(0) = 0x30000;
        if (c->r[5] == 0) ARG(0) = 0xFFFD0000u;
        *W(c->r[16] + 96) = ARG(0);
        ARG(0) = c->r[16]; c->r[5] = 0x21; f_088616EC(c);
    }
    ARG(0) = c->r[16]; f_08861848(c);
    frame_s0_out_tails455(c);
}

/* (fighter): when bit 7 of its +75 is set, +197 one up, +696 and +543 cleared, in the air (+73 = 1) and
 * 0x0886163C (fighter, 0x13 when its +78 is 1, 0x14 when -1, else 0x12); else 0x08861848 (0x20
 * frame). */
SFA_FUNC(0892D3C0, by_75_197_163c_by_78) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)ARG(1) >= 0) { f_08861848(c); frame_out_tails455(c); return; }
    ARG(1) = (uint32_t)S8(ARG(0) + 197) + 1;
    ARG(3) = 1;
    *B(ARG(0) + 197) = (uint8_t)ARG(1);
    *B(ARG(0) + 696) = 0;
    *B(ARG(0) + 73) = 1;
    *B(ARG(0) + 543) = 0;
    ARG(1) = (uint32_t)S8(ARG(0) + 78);
    int one = ARG(1) == 1;
    ARG(2) = 0x13;
    if (!one) {
        ARG(2) = ARG(1);
        ARG(1) = 0x12;
        ARG(3) = 0xFFFFFFFFu;
        if (ARG(2) == 0xFFFFFFFFu) ARG(1) = 0x14;
        ARG(2) = ARG(1);
    }
    ARG(1) = ARG(2) & 0xFFFF; f_0886163C(c);
    frame_out_tails455(c);
}

/* (obj): +5 one up and its owner's (+88) +228 cleared; then steps 3, 0, 0, 0 when its +123 is set,
 * else +100 = 0xA0000, +108 = -0x10000, 0x0887684C (obj, 3) and 0x0887C408 (owner, its +337, 0x228)
 * (0x20 frame). */
SFA_FUNC(0893A248, up_5_clear_228_or_jump) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 5);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = *W(ARG(0) + 88);
    c->r[5] += 1;
    *B(ARG(0) + 5) = (uint8_t)c->r[5];
    *W(c->r[16] + 228) = 0;
    c->r[5] = (uint32_t)S8(ARG(0) + 123);
    *W(c->r[29] + 20) = c->r[31];
    int set = c->r[5] != 0;
    c->r[5] = 0xA0000;
    if (set) {
        c->r[5] = 3;
        *B(ARG(0) + 4) = 3;
        *B(ARG(0) + 5) = 0;
        *B(ARG(0) + 6) = 0;
        *B(ARG(0) + 7) = 0;
        frame_s0_out_tails455(c);
        return;
    }
    *W(ARG(0) + 100) = 0xA0000;
    c->r[5] = 0xFFFF0000u;
    *W(ARG(0) + 108) = 0xFFFF0000u;
    c->r[5] = 3; f_0887684C(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 337);
    ARG(0) = c->r[16];
    c->r[6] = 0x228; f_0887C408(c);
    frame_s0_out_tails455(c);
}

/* (fighter): when bit 7 of its +75 is set, +7 one up, +108 and +100 cleared, +96 = 0xC0000 its way
 * (+11) with +104 = 0x10000 against it, and 0x088616EC (fighter, 0x18); else 0x08861848 (0x20 frame). */
SFA_FUNC(0893F5B8, by_75_dash_c0000_16ec_18) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)ARG(1) >= 0) { f_08861848(c); frame_out_tails455(c); return; }
    ARG(1) = *B(ARG(0) + 7);
    *W(ARG(0) + 108) = 0;
    ARG(1) += 1;
    *B(ARG(0) + 7) = (uint8_t)ARG(1);
    ARG(1) = *B(ARG(0) + 11);
    *W(ARG(0) + 100) = 0;
    if (ARG(1) != 0) {
        ARG(1) = 0xC0000; *W(ARG(0) + 96) = 0xC0000;
        ARG(1) = 0xFFFF0000u; *W(ARG(0) + 104) = 0xFFFF0000u;
    } else {
        ARG(1) = 0xFFF40000u; *W(ARG(0) + 96) = 0xFFF40000u;
        ARG(1) = 0x10000; *W(ARG(0) + 104) = 0x10000;
    }
    ARG(1) = 0x18; f_088616EC(c);
    frame_out_tails455(c);
}

/* (fighter): its count at +83 one down; once below zero, +237 cleared, +7 one up and +573 the byte at
 * 0x08A7457C for 3 (when +81 is set) or for its +194; then 0x08861848 (0x20 frame). */
SFA_FUNC(0893FC14, count_83_573_by_457c) {
    c->r[29] -= 0x20;
    ARG(1) = ARG(0) + 0x53;
    ARG(2) = (uint32_t)S8(ARG(1)) - 1;
    ARG(3) = ARG(2) << 24;
    *B(ARG(1)) = (uint8_t)ARG(2);
    ARG(1) = (uint32_t)((int32_t)ARG(3) >> 24);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)ARG(1) < 0) {
        ARG(1) = *B(ARG(0) + 7);
        *B(ARG(0) + 237) = 0;
        ARG(1) += 1;
        *B(ARG(0) + 7) = (uint8_t)ARG(1);
        ARG(2) = (uint32_t)S8(ARG(0) + 81);
        ARG(1) = 3;
        if (ARG(2) == 0) ARG(1) = (uint32_t)S8(ARG(0) + 194);
        ARG(2) = 0x08A7457Cu;
        ARG(1) += ARG(2);
        ARG(1) = (uint32_t)S8(ARG(1));
        *B(ARG(0) + 573) = (uint8_t)ARG(1);
    }
    f_08861848(c);
    frame_out_tails455(c);
}

SFA_FUNC(08903AAC, count_82_573_by_1610) { count_82_573_by_table_at(c, 0x08A51610u, 0x08903AECu); }

/* (fighter): x (+16) by +96 its way (+11) and +96 by +104 (both cleared once it is below zero); then,
 * when bit 7 of its +75 is set, its owner's (+92) +543 = 5 and 0x0894CBCC, else 0x08861848 (0x20
 * frame). */
SFA_FUNC(0894B260, slow_slide_by_75_cbcc) {
    c->r[29] -= 0x20;
    ARG(3) = *W(ARG(0) + 92);
    c->r[8] = *B(ARG(0) + 11);
    ARG(2) = *W(ARG(0) + 16);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = *W(ARG(0) + 96);
    ARG(2) = c->r[8] != 0 ? ARG(2) + ARG(1) : ARG(2) - ARG(1);
    *W(ARG(0) + 16) = ARG(2);
    ARG(2) = *W(ARG(0) + 104);
    ARG(1) += ARG(2);
    *W(ARG(0) + 96) = ARG(1);
    if ((int32_t)ARG(1) < 0) {
        *W(ARG(0) + 96) = 0;
        *W(ARG(0) + 104) = 0;
    }
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    int clear = (int32_t)ARG(1) >= 0;
    ARG(1) = 5;
    if (clear) { f_08861848(c); frame_out_tails455(c); return; }
    *B(ARG(3) + 543) = 5; f_0894CBCC(c);
    frame_out_tails455(c);
}

/* (fighter): when bit 7 of its +75 is set, its count at +820 one down and at zero +7 one up and
 * 0x088616EC (fighter, 0x20 + +194); otherwise +20 less 0x2000 and 0x08861848 (0x20 frame). */
SFA_FUNC(08964798, by_75_count_820_16ec_20) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) &= 0x80;
    uint32_t back = 0x08964810u;
    if (ARG(1) != 0) {
        ARG(1) = *W(ARG(0) + 820) - 1;
        *W(ARG(0) + 820) = ARG(1);
        if (ARG(1) == 0) {
            ARG(1) = *B(ARG(0) + 7);
            ARG(2) = (uint32_t)S8(ARG(0) + 194);
            ARG(1) += 1;
            *B(ARG(0) + 7) = (uint8_t)ARG(1);
            ARG(1) = (ARG(2) + 0x20) & 0xFFFF; f_088616EC(c);
            frame_out_tails455(c);
            return;
        }
        back = 0x089647F8u;
    }
    ARG(2) = *W(ARG(0) + 20) - 0x2000;
    *W(ARG(0) + 20) = ARG(2); c->r[31] = back; f_08861848(c);
    frame_out_tails455(c);
}



void f_08861674(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08861A14(Cpu *c);
void f_08861BCC(Cpu *c);
void f_08862004(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_0886E294(Cpu *c);
void f_08931D14(Cpu *c);
void f_0893207C(Cpu *c);
void f_089320AC(Cpu *c);
void f_0893E0B0(Cpu *c);
void f_08999370(Cpu *c);

static void frame_out_tails456(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails456(Cpu *c) {
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails456(Cpu *c) {
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): unless its +77 is set, +74 = 1 and 0x08861848; then fn, and when it says so and y (+22)
 * is not past its floor (+132), +7 one up, y +20 the floor, +74 = 1 and 0x08861848 (0x20 frame). Two
 * copies. */
static void unless_77_74_fn_land_at(Cpu *c, void (*fn)(Cpu *), const uint32_t *b) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(1) == 0) {
        ARG(0) = 1;
        *B(c->r[16] + 74) = 1;
        ARG(0) = c->r[16]; c->r[31] = b[0]; f_08861848(c);
    }
    ARG(0) = c->r[16]; c->r[31] = b[1]; fn(c);
    if (c->r[2] != 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        ARG(1) = (uint32_t)S16(c->r[16] + 22);
        ARG(1) = (int32_t)ARG(0) < (int32_t)ARG(1);
        if (ARG(1) == 0) {
            ARG(1) = *B(c->r[16] + 7);
            ARG(0) <<= 16;
            ARG(1) += 1;
            *B(c->r[16] + 7) = (uint8_t)ARG(1);
            ARG(1) = 1;
            *W(c->r[16] + 20) = ARG(0);
            *B(c->r[16] + 74) = 1;
            ARG(0) = c->r[16]; c->r[31] = b[2]; f_08861848(c);
        }
    }
    frame_s0_out_tails456(c);
}

SFA_FUNC(0899873C, unless_77_74_9370_land) {
    static const uint32_t b[3] = { 0x08998764u, 0x0899876Cu, 0x089987ACu };
    unless_77_74_fn_land_at(c, f_08999370, b);
}

/* (fighter): 0x08861848 unless its +77 is 2; then fn, and when it says so and y (+22) is not past its
 * floor (+132), +7 one up, y +20 the floor, +74 = 1 and 0x08861848; then 0x0886DDCC (0x20 frame). (A
 * copy of 0x0899226C.) */
SFA_FUNC(089985BC, unless_77_2_then_9370_land_ddcc) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    c->r[6] = 2;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 2) { ARG(0) = c->r[16]; f_08861848(c); }
    ARG(0) = c->r[16]; f_08999370(c);
    if (c->r[2] != 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
        if (c->r[5] == 0) {
            c->r[5] = *B(c->r[16] + 7);
            ARG(0) <<= 16;
            c->r[5] += 1;
            *B(c->r[16] + 7) = (uint8_t)c->r[5];
            c->r[5] = 1;
            *W(c->r[16] + 20) = ARG(0);
            *B(c->r[16] + 74) = 1;
            ARG(0) = c->r[16]; f_08861848(c);
        }
    }
    ARG(0) = c->r[16]; f_0886DDCC(c);
    frame_s0_out_tails456(c);
}

/* (fighter): +656 cleared, x (+16) by +96 and its count at +82 one down; once below zero, +7 one up,
 * +502 cleared, facing (+11) from +697, shown (+1), +656 = 0x1F, y (+22) its floor (+132) and
 * 0x088616EC (fighter, 9) (0x20 frame). */
SFA_FUNC(08922384, slide_count_82_land_16ec_9) {
    c->r[29] -= 0x20;
    ARG(1) = *W(ARG(0) + 16);
    ARG(2) = *W(ARG(0) + 96);
    ARG(3) = (uint32_t)S16(ARG(0) + 82);
    *B(ARG(0) + 656) = 0;
    ARG(1) += ARG(2);
    ARG(2) = ARG(3) - 1;
    *W(ARG(0) + 16) = ARG(1);
    ARG(1) = (uint32_t)(int32_t)(int16_t)ARG(2);
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = (uint16_t)ARG(2);
    if ((int32_t)ARG(1) < 0) {
        ARG(1) = *B(ARG(0) + 7);
        ARG(2) = (uint32_t)S8(ARG(0) + 697);
        ARG(1) += 1;
        *B(ARG(0) + 7) = (uint8_t)ARG(1);
        *B(ARG(0) + 502) = 0;
        ARG(1) = 1;
        *B(ARG(0) + 11) = (uint8_t)ARG(2);
        *B(ARG(0) + 1) = 1;
        ARG(2) = 0x1F;
        ARG(1) = (uint32_t)S16(ARG(0) + 132);
        *B(ARG(0) + 656) = 0x1F;
        *H(ARG(0) + 22) = (uint16_t)ARG(1);
        ARG(1) = 9; f_088616EC(c);
    }
    frame_out_tails456(c);
}

/* (fighter): 0x08861848; then unless its +76 is set, +7 one up, +237 cleared and +573 the byte at
 * 0x08A6A4BC for 0x0886E294's answer (when +81 is set) or for its +194 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(089271E4, f61848_unless_76_573_by_a4bc) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 76);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S8(c->r[16] + 81);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        c->r[17] = 0x08A6A4BCu;
        *B(c->r[16] + 237) = 0;
        if (c->r[5] != 0) {
            ARG(0) = c->r[16]; f_0886E294(c);
            ARG(0) = c->r[2] + c->r[17];
        } else {
            ARG(0) = (uint32_t)S8(c->r[16] + 194);
            ARG(0) += c->r[17];
        }
        ARG(0) = (uint32_t)S8(ARG(0));
        *B(c->r[16] + 573) = (uint8_t)ARG(0);
    }
    tail_s0_s1_tails456(c);
}

/* (fighter): 0x08861848; then when its +77 is set, +7 one up, in the air (+73 = 1), +696 cleared and
 * its speeds set (+96 0x1C000 its way, +104 0, +100 0x80000, +108 -0x5000) (0x20 frame). */
SFA_FUNC(0892C914, f61848_if_77_leap_1c000) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 1;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 73) = 1;
        *B(c->r[16] + 696) = 0;
        c->r[5] = *B(c->r[16] + 11);
        ARG(0) = c->r[5] != 0 ? 0x1C000u : 0xFFFE4000u;
        *W(c->r[16] + 96) = ARG(0);
        *W(c->r[16] + 104) = 0;
        ARG(0) = 0x80000;
        c->r[5] = 0xFFFFB000u;
        *W(c->r[16] + 100) = 0x80000;
        *W(c->r[16] + 108) = 0xFFFFB000u;
    }
    frame_s0_out_tails456(c);
}

/* (fighter): 0x08861848 and 0x089320AC; while y (+22) is above its floor (+132), 0x0893207C, and once it
 * is falling (+100 below zero) with its +825 set, step 2, +123 cleared and 0x088616EC (fighter, 0x2B +
 * +194); on the floor, 0x08931D14 (0x20 frame). */
SFA_FUNC(08931F9C, f20ac_air_207c_or_1d14) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    ARG(0) = c->r[16]; f_089320AC(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (ARG(0) == 0) { ARG(0) = c->r[16]; f_08931D14(c); frame_s0_out_tails456(c); return; }
    ARG(0) = c->r[16]; f_0893207C(c);
    ARG(0) = *W(c->r[16] + 100);
    int rising = (int32_t)ARG(0) >= 0;
    ARG(0) = c->r[16] + 0x334;
    if (!rising) {
        ARG(0) = (uint32_t)S8(ARG(0) + 5);
        if (ARG(0) != 0) {
            c->r[5] = (uint32_t)S8(c->r[16] + 194);
            ARG(0) = 2;
            *B(c->r[16] + 7) = 2;
            c->r[5] += 0x2B;
            *B(c->r[16] + 123) = 0;
            c->r[5] &= 0xFFFF;
            ARG(0) = c->r[16]; f_088616EC(c);
        }
    }
    frame_s0_out_tails456(c);
}

/* (fighter): its count at the byte +82 one down; at zero, +7 one up, its owner (+92) in the air (+73 =
 * 1), +100 = 0x28000, +108 = -0x4800 and 0x08861A14 (fighter, 0x15, 2); else 0x08861BCC (0x20 frame). */
SFA_FUNC(0893422C, count_82b_owner_air_1a14) {
    c->r[29] -= 0x20;
    ARG(2) = ARG(0) + 0x52;
    ARG(1) = *W(ARG(0) + 92);
    ARG(3) = (uint32_t)S8(ARG(2)) - 1;
    c->r[8] = ARG(3) << 24;
    *B(ARG(2)) = (uint8_t)ARG(3);
    ARG(2) = (uint32_t)((int32_t)c->r[8] >> 24);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(2) != 0) { f_08861BCC(c); frame_out_tails456(c); return; }
    ARG(2) = *B(ARG(0) + 7) + 1u;
    ARG(3) = 1;
    *B(ARG(0) + 7) = (uint8_t)ARG(2);
    *B(ARG(1) + 73) = 1;
    ARG(1) = 0x28000;
    ARG(2) = 0xFFFFB800u;
    *W(ARG(0) + 100) = 0x28000;
    *W(ARG(0) + 108) = 0xFFFFB800u;
    ARG(1) = 0x15;
    ARG(2) = 2; f_08861A14(c);
    frame_out_tails456(c);
}

/* (fighter, k): when its +194 is 1 and bit 1 of its +290 is set, step 2, in the air (+73 = 1),
 * 0x08861674 (fighter, 0x1E) and its speeds set (+100 0, +108 -0x50, +96 and +104 0); else 0x08861674
 * (fighter, k) (0x20 frame). */
SFA_FUNC(08934A08, by_194_290_hop_or_1674) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[6] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = 1;
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] &= 0xFFFF;
    int go = 0;
    if (c->r[6] == 1) {
        c->r[6] = *H(c->r[16] + 290) & 2;
        go = c->r[6] != 0;
    }
    if (!go) { ARG(0) = c->r[16]; f_08861674(c); frame_s0_out_tails456(c); return; }
    c->r[5] = 2;
    *B(c->r[16] + 7) = 2;
    *B(c->r[16] + 73) = 1;
    ARG(0) = c->r[16]; c->r[5] = 0x1E; f_08861674(c);
    ARG(0) = 0xFFFFFFB0u;
    *W(c->r[16] + 100) = 0;
    *W(c->r[16] + 108) = 0xFFFFFFB0u;
    *W(c->r[16] + 96) = 0;
    *W(c->r[16] + 104) = 0;
    frame_s0_out_tails456(c);
}

/* (fighter): 0x08861848 and 0x0893E0B0; then unless its +76 is set, +7 one up, x (+16) from its +960,
 * y (+22) its floor (+132), facing (+11) from +697, and +125, +778, +126, +541, +698 cleared (0x20
 * frame). */
SFA_FUNC(0893EB4C, f61848_e0b0_place_reset) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    ARG(0) = c->r[16]; f_0893E0B0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 76);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = c->r[16] + 0x3B8;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = *W(c->r[5] + 8);
        c->r[5] = (uint32_t)S16(c->r[16] + 132);
        *W(c->r[16] + 16) = ARG(0);
        ARG(0) = (uint32_t)S8(c->r[16] + 697);
        *H(c->r[16] + 22) = (uint16_t)c->r[5];
        c->r[5] = 0;
        *B(c->r[16] + 11) = (uint8_t)ARG(0);
        *B(c->r[16] + 125) = 0;
        ARG(0) = 0;
        *H(c->r[16] + 778) = 0;
        *B(c->r[16] + 126) = 0;
        *B(c->r[16] + 541) = 0;
        *B(c->r[16] + 698) = 0;
    }
    frame_s0_out_tails456(c);
}

/* (fighter): 0x08862004; then +96 = 0x24000 its way (+11) with +104 = 0x800 against it; once falling
 * (+100 below zero) +7 one up, and then 0x20000 instead when its +194 is 2; then 0x08861848 (0x20
 * frame). */
SFA_FUNC(08942B60, f2004_drift_24000) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08862004(c);
    c->r[6] = *W(c->r[16] + 100);
    c->r[5] = 0x20000;
    ARG(0) = 0xFFFFF800u;
    int rising = (int32_t)c->r[6] >= 0;
    c->r[5] += 0x4000;
    if (!rising) {
        c->r[6] = *B(c->r[16] + 7);
        c->r[7] = (uint32_t)S8(c->r[16] + 194);
        c->r[6] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[6];
        c->r[6] = 2;
        if (c->r[7] == 2) c->r[5] = 0x20000;
    }
    c->r[6] = *B(c->r[16] + 11);
    if (c->r[6] == 0) {
        c->r[5] = 0 - c->r[5];
        ARG(0) = 0x800;
    }
    *W(c->r[16] + 96) = c->r[5];
    *W(c->r[16] + 104) = ARG(0);
    ARG(0) = c->r[16]; f_08861848(c);
    frame_s0_out_tails456(c);
}



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886469C(Cpu *c);
void f_0886B144(Cpu *c);
void f_0886E3CC(Cpu *c);
void f_0887DD30(Cpu *c);
void f_088D2DBC(Cpu *c);
void f_088D31CC(Cpu *c);
void f_088D35D0(Cpu *c);
void f_088D36D0(Cpu *c);
void f_088D3960(Cpu *c);
void f_088D3EC0(Cpu *c);
void f_0896F62C(Cpu *c);
void f_089CA064(Cpu *c);

static void frame_out_tails457(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails457(Cpu *c) {
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x08861848 while its +77 is set; else x (+16) by +96 its way (+11) and +96 by +104, and
 * once +96 is below zero +7 one up, else 0x08861848 (0x20 frame). Two copies. */
static void slow_slide_until_back_at(Cpu *c, const uint32_t *b) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) != 0) { c->r[31] = b[0]; f_08861848(c); frame_out_tails457(c); return; }
    ARG(3) = *B(ARG(0) + 11);
    ARG(1) = *W(ARG(0) + 16);
    ARG(2) = *W(ARG(0) + 96);
    if (ARG(3) != 0) ARG(1) += ARG(2);
    else { ARG(3) = 0 - ARG(2); ARG(1) += ARG(3); }
    ARG(3) = *W(ARG(0) + 104);
    *W(ARG(0) + 16) = ARG(1);
    ARG(1) = ARG(2) + ARG(3);
    *W(ARG(0) + 96) = ARG(1);
    if ((int32_t)ARG(1) >= 0) { c->r[31] = b[1]; f_08861848(c); frame_out_tails457(c); return; }
    ARG(1) = *B(ARG(0) + 7) + 1u;
    *B(ARG(0) + 7) = (uint8_t)ARG(1);
    frame_out_tails457(c);
}

/* (fighter): 0x0896F62C; once it is falling (+100 below zero) and y (+22) is not past its floor (+132)
 * (as half-words), it lands there (+20, +73 cleared), +7 one up and 0x088616EC (fighter, 0x30); else
 * 0x08861848 (0x20 frame). */
SFA_FUNC(0896EBD8, f62c_falling_land_16ec_30) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_0896F62C(c);
    ARG(0) = *W(c->r[16] + 100);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        c->r[6] = ARG(0) & 0xFFFF;
        c->r[5] &= 0xFFFF;
        c->r[5] = (int32_t)c->r[6] < (int32_t)c->r[5];
        if (c->r[5] == 0) {
            c->r[5] = *B(c->r[16] + 7);
            *H(c->r[16] + 22) = (uint16_t)ARG(0);
            ARG(0) = c->r[5] + 1;
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            *H(c->r[16] + 20) = 0;
            *B(c->r[16] + 73) = 0;
            ARG(0) = c->r[16]; c->r[5] = 0x30; f_088616EC(c);
            frame_s0_out_tails457(c);
            return;
        }
    }
    ARG(0) = c->r[16]; f_08861848(c);
    frame_s0_out_tails457(c);
}

/* (fighter): when its +77 is above zero, +7 one up, +96 = -0x20000, +104 = 0, +100 = 0x60000,
 * 0x0887DD30 (fighter, 0x56), 0x0886B144 (fighter, 0x3B), 0x0886E3CC (fighter, 8, 8) and (its owner
 * (+92), 8, 8); then 0x08861848 (0x20 frame). */
SFA_FUNC(0896F338, if_77_pos_hop_dd30_b144_two_e3cc) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] > 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 0xFFFE0000u;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *W(c->r[16] + 96) = 0xFFFE0000u;
        *W(c->r[16] + 104) = 0;
        ARG(0) = 0x60000;
        *W(c->r[16] + 100) = 0x60000;
        ARG(0) = c->r[16]; c->r[5] = 0x56; f_0887DD30(c);
        ARG(0) = c->r[16]; c->r[5] = 0x3B; f_0886B144(c);
        ARG(0) = c->r[16]; c->r[5] = 8; c->r[6] = 8; f_0886E3CC(c);
        ARG(0) = *W(c->r[16] + 92); c->r[5] = 8; c->r[6] = 8; f_0886E3CC(c);
    }
    ARG(0) = c->r[16]; f_08861848(c);
    frame_s0_out_tails457(c);
}

SFA_FUNC(08974184, slow_slide_until_back_b) {
    static const uint32_t b[2] = { 0x089741A0u, 0x089741E4u };
    slow_slide_until_back_at(c, b);
}

/* (fighter): at step 0, +7 and +262 = 1, +254 one down unless its +80 is set, +696 and +235 cleared
 * and 0x088616EC (fighter, 0x1F); later 0x0886469C when bit 7 of its +75 is set, else 0x08861848 (0x20
 * frame). */
SFA_FUNC(0897402C, start_262_254_235_16ec_1f) {
    c->r[29] -= 0x20;
    ARG(1) = *B(ARG(0) + 7);
    *W(c->r[29] + 16) = c->r[31];
    int later = ARG(1) != 0;
    ARG(1) += 1;
    if (later) {
        ARG(1) = (uint32_t)S8(ARG(0) + 75) & 0x80;
        if (ARG(1) != 0) { f_0886469C(c); }
        else { f_08861848(c); }
        frame_out_tails457(c);
        return;
    }
    *B(ARG(0) + 7) = (uint8_t)ARG(1);
    ARG(2) = 1;
    ARG(1) = (uint32_t)S8(ARG(0) + 80);
    *B(ARG(0) + 262) = 1;
    if (ARG(1) == 0) {
        ARG(1) = (uint32_t)S8(ARG(0) + 254) - 1;
        *B(ARG(0) + 254) = (uint8_t)ARG(1);
    }
    *B(ARG(0) + 696) = 0;
    *B(ARG(0) + 235) = 0;
    ARG(1) = 0x1F; f_088616EC(c);
    frame_out_tails457(c);
}

/* (fighter): 0x088D3EC0; then unless its +77 is set, 0x088D31CC, 0x089CA064 and 0x088D35D0, and when
 * that answers 1, +73 cleared, +7 one up, 0x088D36D0, 0x088D2DBC, 0x088D3960 (fighter, 0, 0),
 * 0x088616EC (fighter, 0x18 + +194) and +262 cleared (0x20 frame). */
SFA_FUNC(089C8378, f3ec0_unless_77_land_16ec_18) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) {
        ARG(0) = c->r[16]; f_088D31CC(c);
        ARG(0) = c->r[16]; f_089CA064(c);
        ARG(0) = c->r[16]; f_088D35D0(c);
        ARG(0) = 1;
        if (c->r[2] == 1) {
            ARG(0) = *B(c->r[16] + 7);
            *B(c->r[16] + 73) = 0;
            ARG(0) += 1;
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            ARG(0) = c->r[16]; f_088D36D0(c);
            ARG(0) = c->r[16]; f_088D2DBC(c);
            ARG(0) = c->r[16]; c->r[5] = 0; c->r[6] = 0; f_088D3960(c);
            c->r[5] = (uint32_t)S8(c->r[16] + 194);
            ARG(0) = c->r[16];
            c->r[5] += 0x18; f_088616EC(c);
            *B(c->r[16] + 262) = 0;
        }
    }
    frame_s0_out_tails457(c);
}



void f_08822D2C(Cpu *c);
void f_0886163C(Cpu *c);
void f_08861674(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08861A38(Cpu *c);
void f_08861BE8(Cpu *c);
void f_08863A50(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0887C614(Cpu *c);
void f_0887FD2C(Cpu *c);
void f_088D31AC(Cpu *c);
void f_088D3EC0(Cpu *c);
void f_0891DD70(Cpu *c);
void f_089291C0(Cpu *c);
void f_089426E4(Cpu *c);
void f_089BE80C(Cpu *c);

static void frame_out_tails458(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails458(Cpu *c) {
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails458(Cpu *c) {
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): step 3, +235 = 1, +192 = 2, 0x08863A50, 0x0886CA2C (fighter, +194) and 0x08861674
 * (fighter, +194 + 0x18 when its +78 is set or 0x12, 3 more when its +193 is set) (0x20 frame). Two
 * copies. */
static void step_3_192_3a50_ca2c_1674_at(Cpu *c, const uint32_t *b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    ARG(0) = 3;
    ARG(1) = 1;
    *B(c->r[16] + 7) = 3;
    ARG(0) = 2;
    *B(c->r[16] + 235) = 1;
    *B(c->r[16] + 192) = 2;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = b[0]; f_08863A50(c);
    ARG(1) = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; c->r[31] = b[1]; f_0886CA2C(c);
    ARG(1) = (uint32_t)S8(c->r[16] + 78);
    ARG(0) = 0x18;
    if (ARG(1) == 0) ARG(0) = 0x12;
    ARG(2) = (uint32_t)S8(c->r[16] + 193);
    ARG(1) = ARG(0);
    if (ARG(2) != 0) ARG(1) = (ARG(0) + 3) & 0xFFFF;
    ARG(2) = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16];
    ARG(1) = (ARG(1) + ARG(2)) & 0xFFFF; c->r[31] = b[2]; f_08861674(c);
    frame_s0_out_tails458(c);
}

/* (fighter): its count at +83 one down; when its +77 is set, +7 one up, +237 = 1 when +81 is set (else
 * -1) and 0x0887FD2C (fighter, p, q); then 0x08861848 (0x20 frame). Two copies. */
static void count_83_if_77_fd2c_at(Cpu *c, uint32_t p, uint32_t q, uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    ARG(1) = ARG(0) + 0x53;
    ARG(2) = (uint32_t)S8(ARG(1));
    *W(c->r[29] + 16) = c->r[16];
    ARG(2) -= 1;
    *B(ARG(1)) = (uint8_t)ARG(2);
    ARG(0) = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7);
        ARG(1) = (uint32_t)S8(c->r[16] + 81);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = ARG(1) != 0 ? 1 : 0xFFFFFFFFu;
        *B(c->r[16] + 237) = (uint8_t)ARG(0);
        ARG(0) = c->r[16];
        ARG(1) = p;
        ARG(2) = q; c->r[31] = b1; f_0887FD2C(c);
    }
    ARG(0) = c->r[16]; c->r[31] = b2; f_08861848(c);
    frame_s0_out_tails458(c);
}

/* (fighter): y (+20) by +100 and +100 by +108; once it is down to its floor (+132), step 6, y (+22) the
 * floor, +235 and +73 cleared, 0x0887C614 and 0x08861848; before that 0x08861848 only while its
 * +77 is clear (s0 kept, 0x20 frame). Two copies. */
static void fall_land_c614_at(Cpu *c, const uint32_t *b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    ARG(0) = *W(c->r[16] + 20);
    ARG(1) = *W(c->r[16] + 100);
    ARG(2) = *W(c->r[16] + 108);
    ARG(0) += ARG(1);
    *W(c->r[16] + 20) = ARG(0);
    ARG(1) += ARG(2);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    ARG(2) = (uint32_t)S16(c->r[16] + 22);
    *W(c->r[16] + 100) = ARG(1);
    ARG(1) = (int32_t)ARG(0) < (int32_t)ARG(2);
    *W(c->r[29] + 20) = c->r[31];
    int above = ARG(1) != 0;
    ARG(1) = 6;
    if (above) {
        ARG(0) = (uint32_t)S8(c->r[16] + 77);
        if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = b[0]; f_08861848(c); }
        frame_s0_out_tails458(c);
        return;
    }
    *B(c->r[16] + 7) = 6;
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    *B(c->r[16] + 235) = 0;
    *B(c->r[16] + 73) = 0;
    ARG(0) = c->r[16]; c->r[31] = b[1]; f_0887C614(c);
    ARG(0) = c->r[16]; c->r[31] = b[2]; f_08861848(c);
    frame_s0_out_tails458(c);
}

/* (fighter): once +96 is below zero, +7 one up and +104, +96 cleared; else 0x089291C0, x (+16) by +96
 * its way (+11) and +96 by +104; then 0x08861848 (0x20 frame). */
SFA_FUNC(08926A7C, slow_slide_91c0_until_back) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 96);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) {
        ARG(0) = *B(c->r[16] + 7);
        *W(c->r[16] + 104) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *W(c->r[16] + 96) = 0;
    } else {
        ARG(0) = c->r[16]; f_089291C0(c);
        c->r[6] = *B(c->r[16] + 11);
        c->r[5] = *W(c->r[16] + 96);
        ARG(0) = *W(c->r[16] + 16);
        ARG(0) = c->r[6] != 0 ? ARG(0) + c->r[5] : ARG(0) - c->r[5];
        *W(c->r[16] + 16) = ARG(0);
        ARG(0) = *W(c->r[16] + 104);
        ARG(0) = c->r[5] + ARG(0);
        *W(c->r[16] + 96) = ARG(0);
    }
    ARG(0) = c->r[16]; f_08861848(c);
    frame_s0_out_tails458(c);
}

/* (fighter): x (+16) by +96 and 0x089291C0; once y (+22) is not past its floor (+132), it lands there
 * (+20, +73, +262 cleared), +7 one up, 0x0887C614 and 0x088616EC (fighter, 0x12); else 0x08861848
 * (0x20 frame). */
SFA_FUNC(08926AFC, slide_91c0_land_16ec_12) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *W(c->r[16] + 16);
    c->r[6] = *W(c->r[16] + 96);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] += c->r[6];
    *W(c->r[16] + 16) = c->r[5]; f_089291C0(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (c->r[5] != 0) { ARG(0) = c->r[16]; f_08861848(c); frame_s0_out_tails458(c); return; }
    c->r[5] = *B(c->r[16] + 7);
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    ARG(0) = c->r[5] + 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 73) = 0;
    *H(c->r[16] + 20) = 0;
    *B(c->r[16] + 262) = 0;
    ARG(0) = c->r[16]; f_0887C614(c);
    ARG(0) = c->r[16]; c->r[5] = 0x12; f_088616EC(c);
    frame_s0_out_tails458(c);
}

SFA_FUNC(0893ECF8, count_83_if_77_fd2c_60) { count_83_if_77_fd2c_at(c, 0xFFFFFFF2u, 0x60, 0x0893ED60u, 0x0893ED68u); }

SFA_FUNC(0893F970, count_83_if_77_fd2c_4a) { count_83_if_77_fd2c_at(c, 8, 0x4A, 0x0893F9D8u, 0x0893F9E0u); }

SFA_FUNC(0898E748, step_3_192_3a50_ca2c_1674_c) {
    static const uint32_t b[3] = { 0x0898E778u, 0x0898E784u, 0x0898E7BCu };
    step_3_192_3a50_ca2c_1674_at(c, b);
}

/* (rec, fighter): 0x08861BE8 (fighter) unless bit 7 of the fighter's +75 is set; then the rec's +196
 * one up, the fighter's +573 = 0x1A and +579 cleared, the fighter placed 0x30 from the rec (x +18, the
 * rec's way when they face the same way, else back) on its floor, and 0x08861A38 (fighter, 0x59, 1)
 * (0x20 frame). */
SFA_FUNC(08990450, by_75_place_by_rec_1a38_59) {
    c->r[29] -= 0x20;
    ARG(2) = (uint32_t)S8(ARG(1) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)ARG(2) >= 0) { ARG(0) = ARG(1); f_08861BE8(c); frame_out_tails458(c); return; }
    ARG(2) = (uint32_t)S8(ARG(0) + 196);
    ARG(3) = 0x1A;
    ARG(2) += 1;
    *B(ARG(0) + 196) = (uint8_t)ARG(2);
    *B(ARG(1) + 573) = 0x1A;
    *B(ARG(1) + 579) = 0;
    ARG(2) = *B(ARG(0) + 11);
    ARG(3) = *B(ARG(1) + 11);
    int other = ARG(2) != ARG(3);
    ARG(0) = (uint32_t)S16(ARG(0) + 18);
    ARG(0) += other ? 0xFFFFFFD0u : 0x30u;
    *H(ARG(1) + 18) = (uint16_t)ARG(0);
    ARG(2) = (uint32_t)S16(ARG(1) + 132);
    ARG(0) = ARG(1);
    *H(ARG(1) + 22) = (uint16_t)ARG(2);
    ARG(1) = 0x59;
    ARG(2) = 1; f_08861A38(c);
    frame_out_tails458(c);
}

/* (fighter): 0x088D3EC0; then while its +3 is clear and bit 7 of its +75 is set, +3 = 1, +82 = 2 and
 * 0x0886163C (fighter, 0); once +3 is set, its count at +82 one down and at zero steps 1, 0, 0, 0 and
 * +372 cleared (0x20 frame). */
SFA_FUNC(089B472C, f3ec0_by_3_163c_or_count_82) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_088D3EC0(c);
    ARG(0) = *B(c->r[16] + 3);
    if (ARG(0) == 0) {
        c->r[5] = (uint32_t)S8(c->r[16] + 75);
        int clear = (int32_t)c->r[5] >= 0;
        ARG(0) += 1;
        if (!clear) {
            c->r[5] = 2;
            *B(c->r[16] + 3) = (uint8_t)ARG(0);
            *H(c->r[16] + 82) = 2;
            ARG(0) = c->r[16]; c->r[5] = 0; f_0886163C(c);
        }
    } else {
        ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
        c->r[5] = ARG(0) << 16;
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
        ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
        int run = ARG(0) != 0;
        ARG(0) = 1;
        if (!run) {
            *B(c->r[16] + 4) = 1;
            *B(c->r[16] + 5) = 0;
            *B(c->r[16] + 6) = 0;
            *B(c->r[16] + 7) = 0;
            *B(c->r[16] + 372) = 0;
        }
    }
    frame_s0_out_tails458(c);
}

/* (fighter): 0x088D3EC0; then when its +77 is set, +77 cleared and its count at +82 one down (at zero +7
 * one up and 0x088616EC (fighter, 0x38)), and when its +824 is 1, 0x089BE80C (fighter, 1) and +824
 * cleared (s0, s1 kept, 0x20 frame). */
SFA_FUNC(089BCC04, f3ec0_if_77_count_82_be80c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 82);
        *B(c->r[16] + 77) = 0;
        ARG(0) -= 1;
        c->r[5] = ARG(0) << 16;
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
        ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
        int run = ARG(0) != 0;
        c->r[17] = 1;
        if (!run) {
            c->r[5] = *B(c->r[16] + 7) + 1u;
            ARG(0) = c->r[16];
            *B(c->r[16] + 7) = (uint8_t)c->r[5];
            c->r[5] = 0x38; f_088616EC(c);
        }
        ARG(0) = *W(c->r[16] + 824);
        int other = ARG(0) != c->r[17];
        ARG(0) = c->r[16];
        if (!other) {
            c->r[5] = 1; f_089BE80C(c);
            *W(c->r[16] + 824) = 0;
        }
    }
    tail_s0_s1_tails458(c);
}

/* (fighter): 0x088D3EC0; then unless its +77 is set, +7 one up, +96 = 0x200000 its way (+11), +104 = 0,
 * 0x088D31AC, in the air (+73 = 1), +96 cleared, +100 = 0x50000 and +108 = -0x8000 (0x20 frame). */
SFA_FUNC(089C1950, f3ec0_unless_77_31ac_leap) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 0x200000;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *W(c->r[16] + 96) = 0x200000;
        ARG(0) = *B(c->r[16] + 11);
        *W(c->r[16] + 104) = 0;
        if (ARG(0) == 0) {
            ARG(0) = 0 - *W(c->r[16] + 96);
            *W(c->r[16] + 96) = ARG(0);
        }
        ARG(0) = c->r[16]; f_088D31AC(c);
        ARG(0) = 1;
        *B(c->r[16] + 73) = 1;
        *W(c->r[16] + 96) = 0;
        ARG(0) = 0x50000;
        c->r[5] = 0xFFFF8000u;
        *W(c->r[16] + 100) = 0x50000;
        *W(c->r[16] + 108) = 0xFFFF8000u;
    }
    frame_s0_out_tails458(c);
}

/* (fighter): unless bit 7 of its +77 is set: when +77 is clear, +7 one up, in the air (+73 = 1) and its
 * speeds set (+96 0x40000, +104 -0x8000, +100 0xA0000, +108 -0x6000); else x (+16) 0x30000 its way
 * (+11); then 0x08861848 (0x20 frame). */
SFA_FUNC(088F0CA0, by_77_leap_or_step_1848) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)ARG(1) >= 0) {
        if (ARG(1) != 0) {
            ARG(3) = *B(ARG(0) + 11);
            ARG(2) = *W(ARG(0) + 16);
            ARG(1) = 0x30000;
            ARG(1) = ARG(3) != 0 ? ARG(2) + ARG(1) : ARG(2) - ARG(1);
            *W(ARG(0) + 16) = ARG(1);
        } else {
            ARG(1) = *B(ARG(0) + 7) + 1u;
            ARG(2) = 1;
            *B(ARG(0) + 7) = (uint8_t)ARG(1);
            *B(ARG(0) + 73) = 1;
            ARG(1) = 0x40000;
            ARG(2) = 0xFFFF8000u;
            *W(ARG(0) + 96) = 0x40000;
            *W(ARG(0) + 104) = 0xFFFF8000u;
            ARG(1) = 0xA0000;
            ARG(2) = 0xFFFFA000u;
            *W(ARG(0) + 100) = 0xA0000;
            *W(ARG(0) + 108) = 0xFFFFA000u;
        }
    }
    f_08861848(c);
    frame_out_tails458(c);
}

SFA_FUNC(088F9460, fall_land_c614_b) {
    static const uint32_t b[3] = { 0x088F94B4u, 0x088F94D4u, 0x088F94DCu };
    fall_land_c614_at(c, b);
}

/* (fighter): +7 one up, +696 cleared, +235 and +262 = 1, +254 one down unless its +80 is set, then
 * 0x088616EC (fighter, 0x17, or 0x18 by bit 1 of +290, 2 more by bit 0), +235 cleared by either bit
 * (0x20 frame). */
SFA_FUNC(08916CD4, start_16ec_17_by_290) {
    c->r[29] -= 0x20;
    ARG(1) = *B(ARG(0) + 7) + 1u;
    *B(ARG(0) + 7) = (uint8_t)ARG(1);
    ARG(2) = 1;
    *B(ARG(0) + 696) = 0;
    *B(ARG(0) + 235) = 1;
    *B(ARG(0) + 262) = 1;
    ARG(3) = (uint32_t)S8(ARG(0) + 80);
    ARG(2) = 0x17;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = *H(ARG(0) + 290);
    if (ARG(3) == 0) {
        ARG(3) = (uint32_t)S8(ARG(0) + 254) - 1;
        *B(ARG(0) + 254) = (uint8_t)ARG(3);
    }
    ARG(3) = ARG(1) & 2;
    if (ARG(3) != 0) {
        ARG(2) = 0x18;
        *B(ARG(0) + 235) = 0;
    }
    ARG(1) &= 1;
    if (ARG(1) != 0) {
        ARG(2) = (ARG(2) + 2) & 0xFFFF;
        *B(ARG(0) + 235) = 0;
    }
    ARG(1) = ARG(2); f_088616EC(c);
    frame_out_tails458(c);
}

/* (fighter): 0x0891DD70 and its count at +82 one down; once it runs below zero all four speeds halved,
 * +7 one up and 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(08919AF4, dd70_count_82_halve_speeds) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_0891DD70(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
    c->r[5] = ARG(0) << 16;
    *H(c->r[16] + 82) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = *W(c->r[16] + 96);
        c->r[5] = *W(c->r[16] + 104);
        ARG(0) = (uint32_t)((int32_t)ARG(0) >> 1);
        c->r[6] = *W(c->r[16] + 100);
        *W(c->r[16] + 96) = ARG(0);
        ARG(0) = (uint32_t)((int32_t)c->r[5] >> 1);
        c->r[5] = *W(c->r[16] + 108);
        *W(c->r[16] + 104) = ARG(0);
        ARG(0) = (uint32_t)((int32_t)c->r[6] >> 1);
        c->r[6] = *B(c->r[16] + 7);
        *W(c->r[16] + 100) = ARG(0);
        ARG(0) = (uint32_t)((int32_t)c->r[5] >> 1);
        *W(c->r[16] + 108) = ARG(0);
        ARG(0) = c->r[6] + 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; f_08861848(c);
    }
    frame_s0_out_tails458(c);
}

/* (fighter): 0x08861848; then when its +77 is set, +7 one up and a new object 0x08822D2C (fighter,
 * 0x1B, 0); when there is one, 0x089426E4 (obj, fighter), its +81 the fighter's, +255 = 5, +347
 * cleared, +112 = 0xFF and +78 = 0x16 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(0893EE24, f1848_if_77_spawn_1b_26e4) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 0x1B;
        c->r[6] = 0; f_08822D2C(c);
        c->r[17] = c->r[2];
        ARG(0) = c->r[17];
        if (c->r[17] != 0) {
            c->r[5] = c->r[16]; f_089426E4(c);
            ARG(0) = (uint32_t)S8(c->r[16] + 81);
            c->r[5] = 5;
            *B(c->r[17] + 81) = (uint8_t)ARG(0);
            *B(c->r[17] + 255) = 5;
            ARG(0) = 0xFF;
            *B(c->r[17] + 347) = 0;
            c->r[5] = 0x16;
            *H(c->r[17] + 112) = 0xFF;
            *B(c->r[17] + 78) = 0x16;
        }
    }
    tail_s0_s1_tails458(c);
}



void f_08837098(Cpu *c);
void f_088370D8(Cpu *c);
void f_0886163C(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08862004(Cpu *c);
void f_08864888(Cpu *c);
void f_0886A6D4(Cpu *c);
void f_0886B144(Cpu *c);
void f_0886D468(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_0886E294(Cpu *c);
void f_0886E3CC(Cpu *c);
void f_0887C614(Cpu *c);
void f_0887D144(Cpu *c);
void f_0887DD30(Cpu *c);
void f_088D31AC(Cpu *c);
void f_088D3EC0(Cpu *c);
void f_089049E4(Cpu *c);
void f_08923864(Cpu *c);
void f_0892B188(Cpu *c);
void f_0893F1D0(Cpu *c);

static void frame_out_tails459(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails459(Cpu *c) {
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails459(Cpu *c) {
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): 0x08861848; then when bit 7 of its +77 is set, +77 cleared, +7 one up, its speeds set
 * (+96 0x13000, +100 0x80000, +104 0, +108 -0xB000), 0x0886DDCC and 0x0886B144 (fighter, 0x4B); else
 * 0x0886DDCC (s0 kept, 0x20 frame). Two copies. */
static void f1848_by_77_hop_ddcc_b144_4b_at(Cpu *c, const uint32_t *b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[31] = b[0]; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77) & 0x80;
    if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = b[3]; f_0886DDCC(c); frame_s0_out_tails459(c); return; }
    ARG(0) = *B(c->r[16] + 7);
    *B(c->r[16] + 77) = 0;
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *W(c->r[16] + 96) = 0x13000;
    *W(c->r[16] + 100) = 0x80000;
    *W(c->r[16] + 104) = 0;
    ARG(0) = 0xFFFF5000u;
    *W(c->r[16] + 108) = 0xFFFF5000u;
    ARG(0) = c->r[16]; c->r[31] = b[1]; f_0886DDCC(c);
    ARG(0) = c->r[16]; ARG(1) = 0x4B; c->r[31] = b[2]; f_0886B144(c);
    frame_s0_out_tails459(c);
}

/* (fighter): 0x0893F1D0; once y (+22) is down to its floor (+132, as unsigned halves), +73 cleared, +7
 * one up, it stands on the floor, 0x0887C614, +82 its +194 and 0x088616EC (fighter, 0x21); before that
 * 0x08861848 and 0x0886DDCC (s0 kept, 0x20 frame). */
SFA_FUNC(0893F2FC, f1d0_land_c614_16ec_21) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_0893F1D0(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    c->r[6] = ARG(0) & 0xFFFF;
    c->r[5] &= 0xFFFF;
    c->r[5] = (int32_t)c->r[6] < (int32_t)c->r[5];
    if (c->r[5] != 0) {
        ARG(0) = c->r[16]; f_08861848(c);
        ARG(0) = c->r[16]; f_0886DDCC(c);
        frame_s0_out_tails459(c);
        return;
    }
    c->r[5] = *B(c->r[16] + 7);
    *B(c->r[16] + 73) = 0;
    c->r[5] += 1;
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    *H(c->r[16] + 20) = 0;
    ARG(0) = c->r[16]; f_0887C614(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[5] = c->r[16] + 0x52;
    *B(c->r[5]) = (uint8_t)ARG(0);
    ARG(0) = c->r[16];
    c->r[5] = 0x21; f_088616EC(c);
    frame_s0_out_tails459(c);
}

/* (fighter): +82 the byte for its +194 at 0x08A9673C, +96 and +104 the pair of words for it at
 * 0x08A96740 (its way, +11), then 0x088616EC (fighter, 0x58) (0x20 frame). */
SFA_FUNC(08990690, dash_by_194_16ec_58) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 194);
    ARG(2) = ARG(1) + 0x08A9673Cu;
    ARG(2) = (uint32_t)S8(ARG(2));
    ARG(1) <<= 1;
    *H(ARG(0) + 82) = (uint16_t)ARG(2);
    ARG(2) = ARG(1) << 2;
    ARG(1) = 0x08A96740u;
    ARG(3) = *B(ARG(0) + 11);
    ARG(2) += ARG(1);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = *W(ARG(2));
    if (ARG(3) != 0) {
        *W(ARG(0) + 96) = ARG(1);
        ARG(1) = *W(ARG(2) + 4);
        *W(ARG(0) + 104) = ARG(1);
    } else {
        ARG(1) = 0 - ARG(1);
        *W(ARG(0) + 96) = ARG(1);
        ARG(1) = 0 - *W(ARG(2) + 4);
        *W(ARG(0) + 104) = ARG(1);
    }
    ARG(1) = 0x58; f_088616EC(c);
    frame_out_tails459(c);
}

SFA_FUNC(089986B0, f1848_by_77_hop_ddcc_b144_4b_b) {
    static const uint32_t b[4] = { 0x089986C4u, 0x08998710u, 0x0899871Cu, 0x0899872Cu };
    f1848_by_77_hop_ddcc_b144_4b_at(c, b);
}

/* (fighter): 0x088D3EC0; then unless its +77 is set, 0x088D31AC and its count at +82 one down; at zero
 * +7 one up, +104 = -0x4000 its way (+11) and 0x088616EC (fighter, 0x2E + +194) (s0 kept, 0x20
 * frame). */
SFA_FUNC(089BC958, f3ec0_31ac_count_82_16ec_2e) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) {
        ARG(0) = c->r[16]; f_088D31AC(c);
        ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
        c->r[5] = ARG(0) << 16;
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
        ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
        if (ARG(0) == 0) {
            ARG(0) = *B(c->r[16] + 7);
            c->r[5] = 0xFFFFC000u;
            ARG(0) += 1;
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            ARG(0) = *B(c->r[16] + 11);
            *W(c->r[16] + 104) = 0xFFFFC000u;
            if (ARG(0) == 0) {
                ARG(0) = 0 - *W(c->r[16] + 104);
                *W(c->r[16] + 104) = ARG(0);
            }
            c->r[5] = (uint32_t)S8(c->r[16] + 194);
            ARG(0) = c->r[16];
            c->r[5] += 0x2E; f_088616EC(c);
        }
    }
    frame_s0_out_tails459(c);
}

/* The end of a routine with s0, s1 kept in a 0x20 frame (s0 a fighter, s1 a step): +77 = 3, +108 =
 * -0x10000, y (+20) up by 0x90000 and +100 = 0x80000; then x (+18) moved by s1 its way (+11), and when
 * bit 7 of its +75 is set 0x0886163C (fighter, 0x36) and +7 one up. */
SFA_FUNC(089BF5B0, tail_77_3_rise_step_163c_36) {
    ARG(0) = 3;
    c->r[5] = *W(c->r[16] + 20);
    *B(c->r[16] + 77) = 3;
    ARG(0) = 0xFFFF0000u;
    *W(c->r[16] + 108) = 0xFFFF0000u;
    ARG(0) = c->r[5] + 0x90000;
    *W(c->r[16] + 20) = ARG(0);
    ARG(0) = 0x80000;
    *W(c->r[16] + 100) = 0x80000;
    ARG(0) = *B(c->r[16] + 11);
    int way = ARG(0) != 0;
    ARG(0) = 0 - c->r[17];
    if (!way) {
        c->r[17] = ARG(0) << 16;
        c->r[17] = (uint32_t)((int32_t)c->r[17] >> 16);
    }
    ARG(0) = (uint32_t)S16(c->r[16] + 18) + c->r[17];
    *H(c->r[16] + 18) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    int clear = (int32_t)ARG(0) >= 0;
    ARG(0) = c->r[16];
    if (!clear) {
        c->r[5] = 0x36; f_0886163C(c);
        ARG(0) = *B(c->r[16] + 7) + 1u;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
    }
    tail_s0_s1_tails459(c);
}

/* (fighter): its count at +82 one down; once it runs below zero +6 one up, +82 = 0xB, +832 = 3, its
 * owner's (+92) +127 = 0xC, 0x0887DD30 (fighter, 0x5B), 0x0886E3CC (fighter, 9, 4) and 0x0886163C
 * (fighter, 0x15) (s0 kept, 0x20 frame). */
SFA_FUNC(088EE13C, count_82_dd30_5b_e3cc_163c_15) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S16(ARG(0) + 82);
    *W(c->r[29] + 16) = c->r[16];
    c->r[5] -= 1;
    c->r[16] = ARG(0);
    c->r[6] = c->r[5] << 16;
    *H(ARG(0) + 82) = (uint16_t)c->r[5];
    ARG(0) = (uint32_t)((int32_t)c->r[6] >> 16);
    *W(c->r[29] + 20) = c->r[31];
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = *B(c->r[16] + 6) + 1u;
        c->r[5] = 0xB;
        *B(c->r[16] + 6) = (uint8_t)ARG(0);
        *H(c->r[16] + 82) = 0xB;
        ARG(0) = 3;
        c->r[5] = *W(c->r[16] + 92);
        *W(c->r[16] + 832) = 3;
        ARG(0) = 0xC;
        *B(c->r[5] + 127) = 0xC;
        ARG(0) = c->r[16];
        c->r[5] = 0x5B; f_0887DD30(c);
        ARG(0) = c->r[16]; c->r[5] = 9; c->r[6] = 4; f_0886E3CC(c);
        ARG(0) = c->r[16]; c->r[5] = 0x15; f_0886163C(c);
    }
    frame_s0_out_tails459(c);
}

/* (fighter): 0x089049E4; when it answers below zero and the fighter is down to its floor (+132), +7 one
 * up, 0x0887C614, turned round (+11), it stands on the floor, +73 cleared and 0x088616EC (fighter,
 * 0x2D); otherwise 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(08903284, f49e4_land_turn_16ec_2d) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_089049E4(c);
    if ((int32_t)c->r[2] < 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
        if (ARG(0) == 0) {
            c->r[5] = *B(c->r[16] + 7);
            ARG(0) = c->r[16];
            c->r[5] += 1;
            *B(c->r[16] + 7) = (uint8_t)c->r[5]; f_0887C614(c);
            ARG(0) = *B(c->r[16] + 11);
            c->r[5] = (uint32_t)S16(c->r[16] + 132);
            ARG(0) ^= 1;
            *B(c->r[16] + 11) = (uint8_t)ARG(0);
            ARG(0) = 0;
            *H(c->r[16] + 22) = (uint16_t)c->r[5];
            *B(c->r[16] + 73) = 0;
            *H(c->r[16] + 20) = 0;
            ARG(0) = c->r[16];
            c->r[5] = 0x2D; f_088616EC(c);
            frame_s0_out_tails459(c);
            return;
        }
    }
    ARG(0) = c->r[16]; f_08861848(c);
    frame_s0_out_tails459(c);
}

/* (fighter): step 1, +82 = 4, 0x0886D468, 0x088370D8, 0x0887D144, its four speeds (+96, +104, +100,
 * +108) from the 16-byte record for its +194 at 0x08A515E0 and 0x088616EC (fighter, 0x19 + +194) (s0
 * kept, 0x20 frame). */
SFA_FUNC(089039C0, start_d468_speeds_by_194_16ec_19) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 1;
    c->r[5] = 4;
    *B(c->r[16] + 7) = 1;
    *H(c->r[16] + 82) = 4;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; f_0886D468(c);
    ARG(0) = c->r[16]; f_088370D8(c);
    ARG(0) = c->r[16]; f_0887D144(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[6] = ARG(0) << 4;
    c->r[5] = c->r[6] + 0x08A515E0u;
    c->r[6] = *W(c->r[5]);
    *W(c->r[16] + 96) = c->r[6];
    c->r[6] = *W(c->r[5] + 4);
    *W(c->r[16] + 104) = c->r[6];
    c->r[6] = *W(c->r[5] + 8);
    *W(c->r[16] + 100) = c->r[6];
    c->r[6] = *W(c->r[5] + 12);
    ARG(0) += 0x19;
    c->r[5] = ARG(0) & 0xFFFF;
    *W(c->r[16] + 108) = c->r[6];
    ARG(0) = c->r[16]; f_088616EC(c);
    frame_s0_out_tails459(c);
}

/* (fighter): 0x08923864; once y (+22) is down to its floor (+132, as unsigned halves), step 5, it stands
 * on it, +73 cleared, 0x0887C614 and 0x088616EC (fighter, 0x24 for +194 0, 0x23 with step 3 for 2, else
 * 0x25); before that 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(08922618, f3864_land_c614_16ec_by_194) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08923864(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    c->r[6] = ARG(0) & 0xFFFF;
    c->r[5] &= 0xFFFF;
    c->r[5] = (int32_t)c->r[6] < (int32_t)c->r[5];
    int above = c->r[5] != 0;
    c->r[5] = 5;
    if (above) { ARG(0) = c->r[16]; f_08861848(c); frame_s0_out_tails459(c); return; }
    *B(c->r[16] + 7) = 5;
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    *H(c->r[16] + 20) = 0;
    *B(c->r[16] + 73) = 0;
    ARG(0) = c->r[16]; f_0887C614(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[5] = 0x24;
    if (ARG(0) != 0) {
        c->r[6] = 2;
        c->r[5] = 0x25;
        if (ARG(0) == c->r[6]) {
            *B(c->r[16] + 7) = 3;
            c->r[5] = 0x23;
        }
    }
    ARG(0) = c->r[16]; f_088616EC(c);
    frame_s0_out_tails459(c);
}

/* (fighter): at step 0, step 1, +235 cleared, 0x0892B188, +262 = 1, 0x088616EC (fighter, 0x1D, or 0x25
 * with +235 = 1 when its +386 is -1) and 0x08837098; later 0x08861848; then 0x08864888 when 0x08862004
 * says so (s0 kept, 0x20 frame). */
SFA_FUNC(0892BFA8, start_b188_16ec_1d_or_25_4888) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 7);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = c->r[16]; f_08861848(c);
    } else {
        ARG(0) = 1;
        *B(c->r[16] + 7) = 1;
        *B(c->r[16] + 235) = 0;
        ARG(0) = c->r[16]; f_0892B188(c);
        c->r[5] = 1;
        *B(c->r[16] + 262) = 1;
        c->r[6] = (uint32_t)S8(c->r[16] + 386);
        c->r[7] = 0xFFFFFFFFu;
        ARG(0) = 0x1D;
        if (c->r[6] == c->r[7]) {
            *B(c->r[16] + 235) = 1;
            ARG(0) = 0x25;
        }
        c->r[5] = ARG(0) & 0xFFFF;
        ARG(0) = c->r[16]; f_088616EC(c);
        ARG(0) = c->r[16]; f_08837098(c);
    }
    ARG(0) = c->r[16]; f_08862004(c);
    if (c->r[2] != 0) { ARG(0) = c->r[16]; f_08864888(c); }
    frame_s0_out_tails459(c);
}

/* (fighter): 0x08861848 and its count at +622 one down; at zero +237, +199..+196 and +7 cleared, +502
 * cleared and +573 the byte at 0x08A6BB8C for its +194 (for 0x0886E294's answer when its +81 is set)
 * (s0 kept, 0x20 frame). */
SFA_FUNC(0892DE00, f1848_count_622_573_by_bb8c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 622) - 1;
    c->r[5] = ARG(0) << 24;
    *B(c->r[16] + 622) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[5] >> 24);
    if (ARG(0) == 0) {
        *B(c->r[16] + 237) = 0;
        *B(c->r[16] + 199) = 0;
        *B(c->r[16] + 198) = 0;
        *B(c->r[16] + 197) = 0;
        *B(c->r[16] + 196) = 0;
        *B(c->r[16] + 7) = 0;
        ARG(0) = c->r[16]; f_0886E294(c);
        c->r[5] = (uint32_t)S8(c->r[16] + 81);
        ARG(0) = c->r[2];
        if (c->r[5] == 0) ARG(0) = (uint32_t)S8(c->r[16] + 194);
        c->r[5] = 0x08A6BB8Cu;
        ARG(0) += c->r[5];
        ARG(0) = (uint32_t)S8(ARG(0));
        *B(c->r[16] + 502) = 0;
        *B(c->r[16] + 573) = (uint8_t)ARG(0);
    }
    frame_s0_out_tails459(c);
}

/* (fighter): 0x08861848 unless bit 7 of its +75 is set; then when 0x0886A6D4 (fighter, 1) says so, step
 * 2, +240 = 0xB4, +0x336 and +82 cleared and 0x088616EC (fighter, 2), else step 8 and 0x088616EC
 * (fighter, 1) (s0 kept, 0x20 frame). */
SFA_FUNC(08932348, by_75_a6d4_1_16ec_2_or_1) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] >= 0) { ARG(0) = c->r[16]; f_08861848(c); frame_s0_out_tails459(c); return; }
    ARG(0) = c->r[16];
    c->r[5] = 1; f_0886A6D4(c);
    int no = c->r[2] == 0;
    ARG(0) = 8;
    if (no) {
        *B(c->r[16] + 7) = 8;
        ARG(0) = c->r[16];
        c->r[5] = 1; f_088616EC(c);
        frame_s0_out_tails459(c);
        return;
    }
    ARG(0) = 2;
    c->r[5] = 0xB4;
    *B(c->r[16] + 7) = 2;
    *H(c->r[16] + 240) = 0xB4;
    ARG(0) = c->r[16] + 0x334;
    c->r[5] = 0;
    *B(ARG(0) + 2) = 0;
    ARG(0) = 0;
    *H(c->r[16] + 82) = 0;
    ARG(0) = c->r[16];
    c->r[5] = 2; f_088616EC(c);
    frame_s0_out_tails459(c);
}

/* (fighter): 0x08861848; then when its +77 is set, +7 one up, +77 cleared, in the air (+73 = 1),
 * 0x0887DD30 (fighter, 6), +100 = 0x40000, +108 = -0x6000, +96 = 0x36000 (-0x36000 when its +11 is
 * set) and 0x0886B144 (fighter, 5) (s0 kept, 0x20 frame). */
SFA_FUNC(08932888, f1848_if_77_dd30_6_leap_b144_5) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 1;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 77) = 0;
        *B(c->r[16] + 73) = 1;
        ARG(0) = c->r[16];
        c->r[5] = 6; f_0887DD30(c);
        ARG(0) = 0x40000;
        c->r[5] = 0xFFFFA000u;
        *W(c->r[16] + 100) = 0x40000;
        *W(c->r[16] + 108) = 0xFFFFA000u;
        c->r[5] = *B(c->r[16] + 11);
        ARG(0) = c->r[5] == 0 ? 0x36000u : 0xFFFCA000u;
        *W(c->r[16] + 96) = ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = 5; f_0886B144(c);
    }
    frame_s0_out_tails459(c);
}



void f_08837098(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886469C(Cpu *c);
void f_0886B100(Cpu *c);
void f_0886B144(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0886E294(Cpu *c);
void f_0887C614(Cpu *c);
void f_0887DD30(Cpu *c);
void f_08931038(Cpu *c);
void f_0894CBCC(Cpu *c);

static void frame_out_tails460(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails460(Cpu *c) {
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails460(Cpu *c) {
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): 0x08861848; then when its +77 is set, +7 one up, +77 cleared, in the air (+73 = 1),
 * 0x0887DD30 (fighter, 6), +100 = 0x40000, +108 = -0x6000, +96 = 0x36000 (-0x36000 when its +11 is
 * set) and 0x0886B144 (fighter, 0x1F) (s0 kept, 0x20 frame). */
SFA_FUNC(08932A98, f1848_if_77_dd30_6_leap_b144_1f) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 1;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 77) = 0;
        *B(c->r[16] + 73) = 1;
        ARG(0) = c->r[16];
        c->r[5] = 6; f_0887DD30(c);
        ARG(0) = 0x40000;
        c->r[5] = 0xFFFFA000u;
        *W(c->r[16] + 100) = 0x40000;
        *W(c->r[16] + 108) = 0xFFFFA000u;
        c->r[5] = *B(c->r[16] + 11);
        ARG(0) = c->r[5] == 0 ? 0x36000u : 0xFFFCA000u;
        *W(c->r[16] + 96) = ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = 0x1F; f_0886B144(c);
    }
    frame_s0_out_tails460(c);
}

/* (fighter): its count at +83 one down; once it runs below zero +237 cleared, +7 one up and +573 the
 * byte at 0x08A74560 for its +194 (for 0x0886E294's answer when its +81 is set); then 0x08861848 (s0
 * kept, 0x20 frame). */
SFA_FUNC(0893F9F0, count_83_573_by_4560_1848) {
    c->r[29] -= 0x20;
    c->r[5] = ARG(0) + 0x53;
    c->r[6] = (uint32_t)S8(c->r[5]);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[6] - 1;
    c->r[6] = ARG(0) << 24;
    *B(c->r[5]) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[6] >> 24);
    *W(c->r[29] + 20) = c->r[31];
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 237) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; f_0886E294(c);
        c->r[5] = (uint32_t)S8(c->r[16] + 81);
        ARG(0) = c->r[2];
        if (c->r[5] == 0) ARG(0) = (uint32_t)S8(c->r[16] + 194);
        c->r[5] = 0x08A74560u;
        ARG(0) += c->r[5];
        ARG(0) = (uint32_t)S8(ARG(0));
        *B(c->r[16] + 573) = (uint8_t)ARG(0);
    }
    ARG(0) = c->r[16]; f_08861848(c);
    frame_s0_out_tails460(c);
}

/* (fighter): 0x08861848 while its +77 is set; else in the air (+73 = 1), y (+20) by +100 and +100 by
 * +108; once +100 runs below zero, +7 one up, +820 = 1 + 2 * +194 and 0x088616EC (fighter, 0x1D +
 * +194), until then 0x08861848 (0x20 frame). */
SFA_FUNC(08964704, rise_until_100_16ec_1d) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) != 0) { f_08861848(c); frame_out_tails460(c); return; }
    ARG(1) = *W(ARG(0) + 20);
    ARG(2) = 1;
    ARG(3) = *W(ARG(0) + 100);
    *B(ARG(0) + 73) = 1;
    ARG(2) = *W(ARG(0) + 108);
    ARG(1) += ARG(3);
    *W(ARG(0) + 20) = ARG(1);
    ARG(1) = ARG(3) + ARG(2);
    *W(ARG(0) + 100) = ARG(1);
    if ((int32_t)ARG(1) >= 0) { f_08861848(c); frame_out_tails460(c); return; }
    ARG(1) = *B(ARG(0) + 7);
    ARG(2) = (uint32_t)S8(ARG(0) + 194);
    ARG(1) += 1;
    ARG(3) = ARG(2) << 1;
    *B(ARG(0) + 7) = (uint8_t)ARG(1);
    ARG(1) = ARG(3) + 1;
    ARG(2) += 0x1D;
    *W(ARG(0) + 820) = ARG(1);
    ARG(1) = ARG(2) & 0xFFFF; f_088616EC(c);
    frame_out_tails460(c);
}

/* The end of a routine with s0, s1 kept in a 0x20 frame (s0 a fighter, s1 the other): 0x08861848 unless
 * 0x0886B100 (s0, 0x4E) says so; then step 5 and 0x088616EC (s0, 0x19) when the other is in the air
 * (+73) or (with its +696 clear) s0 is less than s0's +820 above it, else step 4 and 0x088616EC (s0,
 * 0x18). */
SFA_FUNC(0899582C, tail_b100_4e_16ec_18_or_19) {
    ARG(0) = c->r[16];
    c->r[5] = 0x4E; f_0886B100(c);
    if (c->r[2] == 0) { ARG(0) = c->r[16]; f_08861848(c); tail_s0_s1_tails460(c); return; }
    ARG(0) = (uint32_t)S8(c->r[17] + 73);
    int high = ARG(0) != 0;
    ARG(0) = 5;
    if (!high) {
        ARG(0) = (uint32_t)S8(c->r[17] + 696);
        int set = ARG(0) != 0;
        ARG(0) = 4;
        if (!set) {
            ARG(0) = (uint32_t)S16(c->r[16] + 22);
            c->r[5] = (uint32_t)S16(c->r[17] + 22);
            c->r[6] = *W(c->r[16] + 820);
            ARG(0) -= c->r[5];
            ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[6];
            high = ARG(0) != 0;
            ARG(0) = high ? 5 : 4;
        }
    }
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = c->r[16];
    if (high) { c->r[5] = 0x19; f_088616EC(c); }
    else { c->r[5] = 0x18; f_088616EC(c); }
    tail_s0_s1_tails460(c);
}

/* (fighter): at step 0, +262 and +7 = 1, +254 one down unless its +80 is set, +235 = 1, +696 cleared and
 * 0x088616EC (fighter, 2); later 0x0886469C once bit 7 of its +75 is set, else when its +77 is set +77
 * cleared and the byte at 0x092E124B = 0x18, and 0x08861848 (0x20 frame). */
SFA_FUNC(088FA348, start_16ec_2_or_469c_or_1848) {
    c->r[29] -= 0x20;
    ARG(1) = *B(ARG(0) + 7);
    *W(c->r[29] + 16) = c->r[31];
    int later = ARG(1) != 0;
    ARG(1) = 1;
    if (!later) {
        *B(ARG(0) + 262) = 1;
        ARG(2) = (uint32_t)S8(ARG(0) + 80);
        *B(ARG(0) + 7) = 1;
        if (ARG(2) == 0) {
            ARG(2) = (uint32_t)S8(ARG(0) + 254) - 1;
            *B(ARG(0) + 254) = (uint8_t)ARG(2);
        }
        *B(ARG(0) + 235) = 1;
        *B(ARG(0) + 696) = 0;
        ARG(1) = 2; f_088616EC(c);
        frame_out_tails460(c);
        return;
    }
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    if ((int32_t)ARG(1) < 0) { f_0886469C(c); frame_out_tails460(c); return; }
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    ARG(2) = 0x092E0000u;
    if (ARG(1) != 0) {
        *B(ARG(0) + 77) = 0;
        ARG(1) = 0x18;
        ARG(2) += 0x1228;
        *B(ARG(2) + 35) = 0x18;
    }
    f_08861848(c);
    frame_out_tails460(c);
}

/* (fighter): +7 one up, +262 = 1, 0x0886CA2C (fighter, 7), 0x08837098, +104 = -0x8000, +108 = -0x6000,
 * +96 and +100 from the pair of words for its +194 at 0x08A6A43C and 0x088616EC (fighter, 0x2F + +194)
 * (s0 kept, 0x20 frame). */
SFA_FUNC(0892694C, start_ca2c_7_leap_by_194_16ec_2f) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7) + 1u;
    c->r[5] = 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 262) = 1;
    ARG(0) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 7; f_0886CA2C(c);
    ARG(0) = c->r[16]; f_08837098(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[5] = 0xFFFF8000u;
    c->r[6] = 0xFFFFA000u;
    *W(c->r[16] + 104) = 0xFFFF8000u;
    *W(c->r[16] + 108) = 0xFFFFA000u;
    c->r[5] = ARG(0) << 3;
    c->r[6] = 0x08A6A43Cu;
    c->r[5] += c->r[6];
    c->r[6] = *W(c->r[5]);
    *W(c->r[16] + 96) = c->r[6];
    c->r[6] = *W(c->r[5] + 4);
    ARG(0) += 0x2F;
    c->r[5] = ARG(0) & 0xFFFF;
    *W(c->r[16] + 100) = c->r[6];
    ARG(0) = c->r[16]; f_088616EC(c);
    frame_s0_out_tails460(c);
}

/* (fighter): 0x08931038; once it is down to its floor (+132), +7 one up, it stands on it, +73 cleared,
 * 0x0887C614 and 0x088616EC (fighter, 0xD); before that x (+16) by +96 its way (+11) and 0x08861848 (s0
 * kept, 0x20 frame). */
SFA_FUNC(08930C90, f1038_land_c614_16ec_d) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08931038(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (c->r[5] != 0) {
        c->r[6] = *B(c->r[16] + 11);
        c->r[5] = *W(c->r[16] + 16);
        ARG(0) = *W(c->r[16] + 96);
        if (c->r[6] == 0) ARG(0) = 0 - ARG(0);
        ARG(0) = c->r[5] + ARG(0);
        *W(c->r[16] + 16) = ARG(0);
        ARG(0) = c->r[16]; f_08861848(c);
        frame_s0_out_tails460(c);
        return;
    }
    c->r[5] = *B(c->r[16] + 7);
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    ARG(0) = c->r[5] + 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *H(c->r[16] + 20) = 0;
    *B(c->r[16] + 73) = 0;
    ARG(0) = c->r[16]; f_0887C614(c);
    ARG(0) = c->r[16]; c->r[5] = 0xD; f_088616EC(c);
    frame_s0_out_tails460(c);
}

/* (obj): while its count at +83 is set, one down; when it runs out, bit +337 set in the byte at
 * 0x092E1233; then the handler for its +78 at 0x08A7067C called with it (0x20 frame). */
SFA_FUNC(08933E88, count_83_mark_handler_by_78) {
    c->r[29] -= 0x20;
    ARG(1) = ARG(0) + 0x52;
    ARG(2) = *B(ARG(1) + 1);
    ARG(2) <<= 24;
    ARG(2) = (uint32_t)((int32_t)ARG(2) >> 24);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) += 1;
    if (ARG(2) != 0) {
        ARG(2) = (uint32_t)S8(ARG(1)) - 1;
        ARG(3) = ARG(2) << 24;
        *B(ARG(1)) = (uint8_t)ARG(2);
        ARG(1) = (uint32_t)((int32_t)ARG(3) >> 24);
        if (ARG(1) == 0) {
            ARG(1) = (uint32_t)S8(ARG(0) + 337);
            ARG(2) = 1;
            ARG(1) = ARG(2) << (ARG(1) & 31);
            ARG(2) = 0x092E1228u;
            ARG(3) = (uint32_t)S8(ARG(2) + 11);
            ARG(1) = ARG(3) | ARG(1);
            *B(ARG(2) + 11) = (uint8_t)ARG(1);
        }
    }
    ARG(1) = (uint32_t)S8(ARG(0) + 78);
    ARG(2) = 0x08A7067Cu;
    ARG(1) <<= 2;
    ARG(1) += ARG(2);
    ARG(1) = *W(ARG(1));
    rt_call_indirect(c, ARG(1));
    frame_out_tails460(c);
}

/* (fighter): 0x08861848; then unless its +77 is set, +7 one up, 0x0886E294, +237 and +573 cleared, its
 * four speeds (+96, +104, +100, +108) from the 16-byte record for its +194 at 0x08A79170 and in the air
 * (+73 = 1) (s0 kept, 0x20 frame). */
SFA_FUNC(0894B3D0, f1848_unless_77_e294_speeds_by_194) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) {
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5]; f_0886E294(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 194);
        c->r[5] = 0x08A79170u;
        ARG(0) <<= 4;
        *B(c->r[16] + 237) = 0;
        *B(c->r[16] + 573) = 0;
        ARG(0) += c->r[5];
        c->r[5] = *W(ARG(0));
        *W(c->r[16] + 96) = c->r[5];
        c->r[5] = *W(ARG(0) + 4);
        c->r[6] = 1;
        *W(c->r[16] + 104) = c->r[5];
        c->r[5] = *W(ARG(0) + 8);
        *W(c->r[16] + 100) = c->r[5];
        ARG(0) = *W(ARG(0) + 12);
        *B(c->r[16] + 73) = 1;
        *W(c->r[16] + 108) = ARG(0);
    }
    frame_s0_out_tails460(c);
}

/* (fighter): at step 0, step 1, +262 = 1, +254 one down unless its +80 is set and 0x088616EC (fighter,
 * 0xD when its +338 is 0x11, else 0xE); later 0x0894CBCC when bit 7 of its +75 is set, else 0x08861848
 * (0x20 frame). */
SFA_FUNC(0894C29C, start_16ec_d_or_e_by_338) {
    c->r[29] -= 0x20;
    ARG(1) = *B(ARG(0) + 7);
    *W(c->r[29] + 16) = c->r[31];
    int later = ARG(1) != 0;
    ARG(1) += 1;
    if (later) {
        ARG(1) = (uint32_t)S8(ARG(0) + 75);
        if ((int32_t)ARG(1) < 0) { f_0894CBCC(c); }
        else { f_08861848(c); }
        frame_out_tails460(c);
        return;
    }
    *B(ARG(0) + 7) = (uint8_t)ARG(1);
    ARG(2) = 1;
    ARG(1) = (uint32_t)S8(ARG(0) + 80);
    *B(ARG(0) + 262) = 1;
    if (ARG(1) == 0) {
        ARG(1) = (uint32_t)S8(ARG(0) + 254) - 1;
        *B(ARG(0) + 254) = (uint8_t)ARG(1);
    }
    ARG(1) = (uint32_t)S8(ARG(0) + 338);
    ARG(2) = 0x11;
    if (ARG(1) != ARG(2)) { ARG(1) = 0xE; f_088616EC(c); }
    else { ARG(1) = 0xD; f_088616EC(c); }
    frame_out_tails460(c);
}



void f_0886163C(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886E294(Cpu *c);
void f_088768F0(Cpu *c);
void f_0887FD2C(Cpu *c);
void f_088D2E04(Cpu *c);
void f_088D3EC0(Cpu *c);
void f_0891B9E0(Cpu *c);

static void frame_out_tails461(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails461(Cpu *c) {
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x08861848; with its +77 clear, +573 cleared, +7 one up, +237 and +77 cleared, 0x0886E294
 * and +573 = v573 unless its +81 is set; with +77 set and not 2, +77 = 2, +237 = 1 (-1 unless its +81 is
 * set) and 0x0887FD2C (fighter, dx, k) (s0 kept, 0x20 frame). Two copies. */
static void f1848_by_77_e294_or_fd2c_at(Cpu *c, uint32_t v573, uint32_t dx, uint32_t k,
                                        const uint32_t *b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[31] = b[0]; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    ARG(1) = ARG(0);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 573) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 237) = 0;
        *B(c->r[16] + 77) = 0;
        ARG(0) = c->r[16]; c->r[31] = b[1]; f_0886E294(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 81);
        int set = ARG(0) != 0;
        ARG(0) = v573;
        if (!set) *B(c->r[16] + 573) = (uint8_t)v573;
        frame_s0_out_tails461(c);
        return;
    }
    ARG(0) = 2;
    if (ARG(1) == ARG(0)) { frame_s0_out_tails461(c); return; }
    *B(c->r[16] + 77) = 2;
    ARG(1) = 0xFFFFFFFFu;
    ARG(0) = (uint32_t)S8(c->r[16] + 81);
    *B(c->r[16] + 237) = 0xFF;
    if (ARG(0) != 0) {
        ARG(0) = 1;
        *B(c->r[16] + 237) = 1;
    }
    ARG(0) = c->r[16];
    ARG(1) = dx;
    ARG(2) = k; c->r[31] = b[2]; f_0887FD2C(c);
    frame_s0_out_tails461(c);
}

/* (fighter): unless its owner (+92) has a linked obj (+228): while its count at +82 is above zero, one
 * down and at zero 0x0886163C (fighter, 4); once it is down, when bit 7 of its +75 is set, +7 one up,
 * 0x088D2E04 (fighter, 0x2D), +82 = 0x54 and 0x088616EC (fighter, 0); then 0x088D3EC0 (s0 kept, 0x20
 * frame). */
SFA_FUNC(089B8648, count_82_163c_4_or_2e04_2d) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 92);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *W(c->r[5] + 228);
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) == 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 82);
        int down = (int32_t)ARG(0) <= 0;
        ARG(0) -= 1;
        if (!down) {
            c->r[5] = ARG(0) << 16;
            *H(c->r[16] + 82) = (uint16_t)ARG(0);
            ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
            int run = ARG(0) != 0;
            ARG(0) = c->r[16];
            if (!run) { c->r[5] = 4; f_0886163C(c); }
        } else {
            ARG(0) = (uint32_t)S8(c->r[16] + 75);
            if ((int32_t)ARG(0) < 0) {
                c->r[5] = *B(c->r[16] + 7);
                ARG(0) = c->r[16];
                c->r[5] += 1;
                *B(c->r[16] + 7) = (uint8_t)c->r[5];
                c->r[5] = 0x2D; f_088D2E04(c);
                ARG(0) = 0x54;
                *H(c->r[16] + 82) = 0x54;
                ARG(0) = c->r[16];
                c->r[5] = 0; f_088616EC(c);
            }
        }
    }
    ARG(0) = c->r[16]; f_088D3EC0(c);
    frame_s0_out_tails461(c);
}

/* (fighter): 0x08861848; with its +77 clear, +573 cleared, +7 one up, 0x0886E294, +573 = 8 when its
 * +237 is below zero and +237 cleared; with +77 set and not 2, +77 = 2, +237 = 1 (-1 unless its +81 is
 * set) and 0x0887FD2C (fighter, -0x19, 0x31) (s0 kept, 0x20 frame). */
SFA_FUNC(0891A588, f1848_by_77_e294_or_fd2c_19) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    c->r[5] = ARG(0);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 573) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; f_0886E294(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 237);
        int neg = (int32_t)ARG(0) < 0;
        ARG(0) = 8;
        if (neg) *B(c->r[16] + 573) = 8;
        *B(c->r[16] + 237) = 0;
        frame_s0_out_tails461(c);
        return;
    }
    ARG(0) = 2;
    if (c->r[5] == ARG(0)) { frame_s0_out_tails461(c); return; }
    *B(c->r[16] + 77) = 2;
    c->r[5] = 0xFFFFFFFFu;
    ARG(0) = (uint32_t)S8(c->r[16] + 81);
    *B(c->r[16] + 237) = 0xFF;
    if (ARG(0) != 0) {
        ARG(0) = 1;
        *B(c->r[16] + 237) = 1;
    }
    ARG(0) = c->r[16];
    c->r[5] = 0xFFFFFFE7u;
    c->r[6] = 0x31; f_0887FD2C(c);
    frame_s0_out_tails461(c);
}

SFA_FUNC(0891A8BC, f1848_by_77_e294_c_or_fd2c_2c) {
    static const uint32_t b[3] = { 0x0891A8D0u, 0x0891A8FCu, 0x0891A948u };
    f1848_by_77_e294_or_fd2c_at(c, 0xC, 0xFFFFFFD4u, 0x40, b);
}

SFA_FUNC(0891B0B4, f1848_by_77_e294_8_or_fd2c_c) {
    static const uint32_t b[3] = { 0x0891B0C8u, 0x0891B0F4u, 0x0891B140u };
    f1848_by_77_e294_or_fd2c_at(c, 8, 0xFFFFFFF4u, 0x3F, b);
}

/* (fighter): a pending +0x33C cleared with the byte at 0x092E124B = 0x18 once its owner (+92) is on the
 * ground (+73 clear); 0x0891B9E0; then once it is falling (+100 below zero) +7 one up, turned round (+11)
 * and 0x088616EC (fighter, 0xB) (s0 kept, 0x20 frame). */
SFA_FUNC(0891ACDC, by_33c_b9e0_fall_turn_16ec_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[16] + 0x334;
    c->r[5] = *B(ARG(0) + 8);
    *W(c->r[29] + 20) = c->r[31];
    if (c->r[5] != 0) {
        c->r[5] = *W(c->r[16] + 92);
        c->r[5] = (uint32_t)S8(c->r[5] + 73);
        if (c->r[5] == 0) {
            *B(ARG(0) + 8) = 0;
            c->r[5] = 0x092E1228u;
            ARG(0) = 0x18;
            *B(c->r[5] + 35) = 0x18;
        }
    }
    ARG(0) = c->r[16]; f_0891B9E0(c);
    ARG(0) = *W(c->r[16] + 100);
    c->r[5] = 0x80000000u;
    ARG(0) &= c->r[5];
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = *B(c->r[16] + 11);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[5] ^ 1;
        *B(c->r[16] + 11) = (uint8_t)ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = 0xB; f_088616EC(c);
    }
    frame_s0_out_tails461(c);
}

/* (obj): its count at +82 one down; at zero +0 = 1, steps 1, 0, 0, 0, +96 negated (or with its +347
 * set, +96 its +104 the way its owner (+88) faces), +108 and +100 cleared; then 0x088768F0 (0x20
 * frame). */
SFA_FUNC(08939FEC, count_82_turn_or_104_68f0) {
    c->r[29] -= 0x20;
    ARG(2) = (uint32_t)S16(ARG(0) + 82) - 1;
    ARG(3) = ARG(2) << 16;
    ARG(1) = (uint32_t)((int32_t)ARG(3) >> 16);
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = (uint16_t)ARG(2);
    if (ARG(1) == 0) {
        ARG(1) = 1;
        *B(ARG(0)) = 1;
        ARG(2) = *W(ARG(0) + 96);
        *B(ARG(0) + 4) = 1;
        *B(ARG(0) + 5) = 0;
        *B(ARG(0) + 6) = 0;
        *B(ARG(0) + 7) = 0;
        ARG(1) = 0 - ARG(2);
        ARG(2) = (uint32_t)S8(ARG(0) + 347);
        *W(ARG(0) + 96) = ARG(1);
        if (ARG(2) != 0) {
            ARG(1) = *W(ARG(0) + 104);
            ARG(2) = *W(ARG(0) + 88);
            *W(ARG(0) + 96) = ARG(1);
            ARG(1) = *B(ARG(2) + 11);
            if (ARG(1) != 0) {
                ARG(1) = 0 - *W(ARG(0) + 96);
                *W(ARG(0) + 96) = ARG(1);
            }
        }
        *W(ARG(0) + 108) = 0;
        *W(ARG(0) + 100) = 0;
    }
    f_088768F0(c);
    frame_out_tails461(c);
}



void f_08837098(Cpu *c);
void f_0886163C(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08863114(Cpu *c);
void f_0886B144(Cpu *c);
void f_0886B68C(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0886E3CC(Cpu *c);
void f_088768F0(Cpu *c);
void f_088D2C8C(Cpu *c);
void f_088D2DBC(Cpu *c);
void f_088D34F4(Cpu *c);
void f_088D36D0(Cpu *c);
void f_088D3960(Cpu *c);
void f_088D3A64(Cpu *c);
void f_088D3EC0(Cpu *c);

static void frame_out_tails462(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails462(Cpu *c) {
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails462(Cpu *c) {
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): +7 one up, +235 = 1, facing (+11) from +697, 0x08863114, 0x0886CA2C (fighter, +194) and
 * 0x088D3A64 (fighter, k + +194) for +194 0..2 (s0 kept, 0x20 frame). Four copies. */
static void start_3114_ca2c_3a64_by_194_at(Cpu *c, uint32_t k, const uint32_t *b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    ARG(0) = *B(c->r[16] + 7) + 1u;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(1) = 1;
    ARG(0) = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 235) = 1;
    *B(c->r[16] + 11) = (uint8_t)ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = b[0]; f_08863114(c);
    ARG(1) = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; c->r[31] = b[1]; f_0886CA2C(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    int pos = (int32_t)ARG(0) > 0;
    ARG(1) = (int32_t)ARG(0) < 2;
    if (!pos) {
        int neg = (int32_t)ARG(0) < 0;
        ARG(0) = c->r[16];
        if (!neg) { ARG(1) = k; c->r[31] = b[2]; f_088D3A64(c); }
        frame_s0_out_tails462(c);
        return;
    }
    int one = ARG(1) != 0;
    ARG(0) = (int32_t)ARG(0) < 3;
    if (one) {
        ARG(0) = c->r[16];
        ARG(1) = k + 1; c->r[31] = b[3]; f_088D3A64(c);
        frame_s0_out_tails462(c);
        return;
    }
    int two = ARG(0) != 0;
    ARG(0) = c->r[16];
    if (two) { ARG(1) = k + 2; c->r[31] = b[4]; f_088D3A64(c); }
    frame_s0_out_tails462(c);
}

/* (fighter): when its +77 is set, +77 cleared, +7 one up, 0x0886B68C (fighter, 0x54), 0x0886B144
 * (fighter, 0x27), 0x0886E3CC (8, 8) for it and its owner (+92) and its speeds set (+96 -0x18000, +104
 * 0, +100 0x60000, +108 -0xA000); then 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(0896F07C, if_77_b68c_b144_e3cc_both_leap) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 77) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; c->r[5] = 0x54; f_0886B68C(c);
        ARG(0) = c->r[16]; c->r[5] = 0x27; f_0886B144(c);
        ARG(0) = c->r[16]; c->r[5] = 8; c->r[6] = 8; f_0886E3CC(c);
        ARG(0) = *W(c->r[16] + 92); c->r[5] = 8; c->r[6] = 8; f_0886E3CC(c);
        ARG(0) = 0xFFFE8000u;
        *W(c->r[16] + 96) = 0xFFFE8000u;
        *W(c->r[16] + 104) = 0;
        ARG(0) = 0x60000;
        *W(c->r[16] + 100) = 0x60000;
        ARG(0) = 0xFFFF6000u;
        *W(c->r[16] + 108) = 0xFFFF6000u;
    }
    ARG(0) = c->r[16]; f_08861848(c);
    frame_s0_out_tails462(c);
}

/* (fighter): +7 one up, +262 = 1, +696 and +196..+199 cleared, +656 = 0x23, 0x0886CA2C (fighter, 6),
 * 0x08837098, +78 cleared, +82 = 0x50, +820 = 5, +96 = 0, +100 = 1 and 0x088616EC (fighter, 0x51) (s0,
 * s1 kept, 0x20 frame). */
SFA_FUNC(089901FC, start_ca2c_6_7098_16ec_51) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[17];
    ARG(0) += 1;
    c->r[17] = 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 262) = 1;
    *B(c->r[16] + 696) = 0;
    *B(c->r[16] + 199) = 0;
    *B(c->r[16] + 198) = 0;
    *B(c->r[16] + 197) = 0;
    ARG(0) = 0x23;
    *B(c->r[16] + 196) = 0;
    *B(c->r[16] + 656) = 0x23;
    ARG(0) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[5] = 6; f_0886CA2C(c);
    ARG(0) = c->r[16]; f_08837098(c);
    ARG(0) = 0x50;
    *B(c->r[16] + 78) = 0;
    c->r[5] = 5;
    *H(c->r[16] + 82) = 0x50;
    *W(c->r[16] + 820) = 5;
    *W(c->r[16] + 96) = 0;
    *W(c->r[16] + 100) = c->r[17];
    ARG(0) = c->r[16];
    c->r[5] = 0x51; f_088616EC(c);
    tail_s0_s1_tails462(c);
}

SFA_FUNC(089B4EC8, start_3114_ca2c_3a64_c) {
    static const uint32_t b[5] = { 0x089B4EFCu, 0x089B4F08u, 0x089B4F24u, 0x089B4F50u, 0x089B4F60u };
    start_3114_ca2c_3a64_by_194_at(c, 0xC, b);
}

SFA_FUNC(089B4F8C, start_3114_ca2c_3a64_f) {
    static const uint32_t b[5] = { 0x089B4FC0u, 0x089B4FCCu, 0x089B4FE8u, 0x089B5014u, 0x089B5024u };
    start_3114_ca2c_3a64_by_194_at(c, 0xF, b);
}

SFA_FUNC(089B8F8C, start_3114_ca2c_3a64_c_b) {
    static const uint32_t b[5] = { 0x089B8FC0u, 0x089B8FCCu, 0x089B8FE8u, 0x089B9014u, 0x089B9024u };
    start_3114_ca2c_3a64_by_194_at(c, 0xC, b);
}

SFA_FUNC(089B9050, start_3114_ca2c_3a64_f_b) {
    static const uint32_t b[5] = { 0x089B9084u, 0x089B9090u, 0x089B90ACu, 0x089B90D8u, 0x089B90E8u };
    start_3114_ca2c_3a64_by_194_at(c, 0xF, b);
}

/* (fighter): while its +824 is clear, 0x088D3EC0 and, when its +77 is 1, +824 one up and +820 the half
 * 0x088D2C8C (fighter, 1) answers; once set, its count at +820 one down: at zero +7 one up and 0x0886163C
 * (fighter, 0x33), else 0x088D3EC0 (s0 kept, 0x20 frame). */
SFA_FUNC(089BF3D8, by_824_2c8c_count_820_163c_33) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 824);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = *W(c->r[16] + 820) - 1;
        *W(c->r[16] + 820) = ARG(0);
        if (ARG(0) != 0) { ARG(0) = c->r[16]; f_088D3EC0(c); frame_s0_out_tails462(c); return; }
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 0x33; f_0886163C(c);
        frame_s0_out_tails462(c);
        return;
    }
    ARG(0) = c->r[16]; f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    c->r[5] = 1;
    if (ARG(0) == c->r[5]) {
        c->r[5] = *W(c->r[16] + 824);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *W(c->r[16] + 824) = c->r[5];
        c->r[5] = 1; f_088D2C8C(c);
        ARG(0) = c->r[2] << 16;
        ARG(0) = (uint32_t)((int32_t)ARG(0) >> 16);
        *W(c->r[16] + 820) = ARG(0);
    }
    frame_s0_out_tails462(c);
}

/* (fighter): 0x08861848; then when its +77 is set, +7 one up, its speeds set (+96 0xC0000 and +104 0 its
 * way, +11; +100 0x60000, +108 -0x4000), y (+22) up by 0x18 and in the air (+73 = 1) (s0 kept, 0x20
 * frame). */
SFA_FUNC(089BF654, f1848_if_77_leap_c0000_rise_18) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 0xC0000;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *W(c->r[16] + 96) = 0xC0000;
        *W(c->r[16] + 104) = 0;
        ARG(0) = 0x60000;
        *W(c->r[16] + 100) = 0x60000;
        c->r[5] = 0xFFFFC000u;
        ARG(0) = *B(c->r[16] + 11);
        *W(c->r[16] + 108) = 0xFFFFC000u;
        if (ARG(0) == 0) {
            ARG(0) = *W(c->r[16] + 96);
            c->r[5] = *W(c->r[16] + 104);
            ARG(0) = 0 - ARG(0);
            *W(c->r[16] + 96) = ARG(0);
            ARG(0) = 0 - c->r[5];
            *W(c->r[16] + 104) = ARG(0);
        }
        ARG(0) = (uint32_t)S16(c->r[16] + 22) - 0x18;
        c->r[5] = 1;
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        *B(c->r[16] + 73) = 1;
    }
    frame_s0_out_tails462(c);
}

/* (fighter): by its +194: 0 sets step 4, 1 and 2 add one to +7; then 0x088D34F4 (fighter, 4),
 * 0x08837098, 0x088616EC (fighter, 6 + +194) and +262 = 1 (s0 kept, 0x20 frame). */
SFA_FUNC(089C16E0, step_by_194_34f4_16ec_6) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    *W(c->r[29] + 20) = c->r[31];
    int pos = (int32_t)ARG(0) > 0;
    c->r[5] = (int32_t)ARG(0) < 2;
    if (!pos) {
        int neg = (int32_t)ARG(0) < 0;
        ARG(0) = c->r[16];
        if (!neg) {
            ARG(0) = 4;
            *B(c->r[16] + 7) = 4;
            ARG(0) = c->r[16];
        }
    } else {
        int one = c->r[5] != 0;
        ARG(0) = (int32_t)ARG(0) < 3;
        if (one || ARG(0) != 0) {
            ARG(0) = *B(c->r[16] + 7) + 1u;
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
        }
        ARG(0) = c->r[16];
    }
    c->r[5] = 4; f_088D34F4(c);
    ARG(0) = c->r[16]; f_08837098(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16];
    c->r[5] += 6; f_088616EC(c);
    ARG(0) = 1;
    *B(c->r[16] + 262) = 1;
    frame_s0_out_tails462(c);
}

/* (fighter): step 4, 0x088D36D0, 0x088D2DBC, 0x088D3960 (fighter, 0, 0), +73 and +235 cleared,
 * 0x088616EC (fighter, 0x18, 0x22 or 0x23 for +194 0, 1, 2) and +262 cleared (s0 kept, 0x20 frame). */
SFA_FUNC(089C8764, land_36d0_16ec_by_194) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 4;
    *B(c->r[16] + 7) = 4;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; f_088D36D0(c);
    ARG(0) = c->r[16]; f_088D2DBC(c);
    ARG(0) = c->r[16]; c->r[5] = 0; c->r[6] = 0; f_088D3960(c);
    *B(c->r[16] + 73) = 0;
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    *B(c->r[16] + 235) = 0;
    if ((int32_t)ARG(0) <= 0) {
        int neg = (int32_t)ARG(0) < 0;
        ARG(0) = c->r[16];
        if (!neg) { c->r[5] = 0x18; f_088616EC(c); }
    } else {
        c->r[5] = (int32_t)ARG(0) < 2;
        int one = c->r[5] != 0;
        ARG(0) = (int32_t)ARG(0) < 3;
        if (one) {
            ARG(0) = c->r[16];
            c->r[5] = 0x22; f_088616EC(c);
        } else {
            int two = ARG(0) != 0;
            ARG(0) = c->r[16];
            if (two) { c->r[5] = 0x23; f_088616EC(c); }
        }
    }
    *B(c->r[16] + 262) = 0;
    frame_s0_out_tails462(c);
}

/* (fighter, dy): v0 = 1 when y (+22) + dy (+ the box height byte for its frame, unless at steps 1, 0, 5)
 * is below its floor (+132), else 0 (leaf). */
SFA_FUNC(088D363C, below_floor_by_frame) {
    c->r[8] = *B(ARG(0) + 4);
    ARG(3) = ARG(1) << 16;
    ARG(2) = (uint32_t)S16(ARG(0) + 22);
    ARG(3) = (uint32_t)((int32_t)ARG(3) >> 16);
    c->r[2] = 1;
    ARG(1) = (uint32_t)S16(ARG(0) + 132);
    int box = c->r[8] != c->r[2];
    if (!box) {
        c->r[8] = *B(ARG(0) + 5);
        box = c->r[8] != 0;
        if (!box) {
            c->r[8] = *B(ARG(0) + 6);
            c->r[9] = 5;
            box = c->r[8] != c->r[9];
        }
    }
    if (!box) {
        ARG(3) = ARG(2) + ARG(3);
        ARG(3) = (int32_t)ARG(3) < (int32_t)ARG(1);
    } else {
        c->r[8] = *W(ARG(0) + 28);
        ARG(0) = *W(ARG(0) + 416);
        c->r[8] = *H(c->r[8] + 8);
        ARG(0) = *W(ARG(0) + 16);
        c->r[9] = c->r[8] + c->r[8];
        c->r[8] = c->r[8] + c->r[9];
        c->r[8] <<= 2;
        ARG(0) += c->r[8];
        ARG(0) = *B(ARG(0) + 3);
        ARG(0) += ARG(3);
        ARG(0) = (uint32_t)(int32_t)(int16_t)ARG(0);
        ARG(3) = ARG(2) + ARG(0);
        ARG(3) = (int32_t)ARG(3) < (int32_t)ARG(1);
    }
    if (ARG(3) == 0) c->r[2] = 0;
}

/* (fighter): +543 = 2; once +96 is below zero, step 4; until then (in the air, +73 = 1, y +20 by +100
 * and +100 by +108 while its +77 is clear) x (+16) by +96 its way (+11) and +96 by +104; then 0x08861848
 * (0x20 frame). The same as 0x088F459C. */
SFA_FUNC(088F938C, drift_until_96_step_4_b) {
    c->r[29] -= 0x20;
    ARG(1) = *W(ARG(0) + 96);
    ARG(2) = 2;
    *W(c->r[29] + 16) = c->r[31];
    *B(ARG(0) + 543) = 2;
    if ((int32_t)ARG(1) < 0) {
        ARG(1) = 4;
        *B(ARG(0) + 7) = 4;
    } else {
        ARG(3) = (uint32_t)S8(ARG(0) + 77);
        ARG(2) = *W(ARG(0) + 16);
        if (ARG(3) == 0) {
            ARG(3) = *W(ARG(0) + 20);
            c->r[8] = 1;
            c->r[9] = *W(ARG(0) + 100);
            *B(ARG(0) + 73) = 1;
            c->r[8] = *W(ARG(0) + 108);
            ARG(3) += c->r[9];
            *W(ARG(0) + 20) = ARG(3);
            ARG(3) = c->r[9] + c->r[8];
            *W(ARG(0) + 100) = ARG(3);
        }
        ARG(3) = *B(ARG(0) + 11);
        ARG(2) = ARG(3) == 0 ? ARG(2) - ARG(1) : ARG(2) + ARG(1);
        *W(ARG(0) + 16) = ARG(2);
        ARG(2) = *W(ARG(0) + 104);
        ARG(1) += ARG(2);
        *W(ARG(0) + 96) = ARG(1);
    }
    f_08861848(c);
    frame_out_tails462(c);
}

/* (fighter): +6 = 3, +82 = 0x3C, then 0x0886163C (fighter, 0x23 at +112 0x90 or +692 6, else 0x23 + the
 * byte at 0x08A51448 for +692 less one, or for the low four bits of the byte at 0x08E75930 when +692 is
 * clear) (0x20 frame). */
SFA_FUNC(089010D4, f163c_23_by_692_1448) {
    c->r[29] -= 0x20;
    ARG(1) = 3;
    ARG(2) = 0x3C;
    *B(ARG(0) + 6) = 3;
    *H(ARG(0) + 82) = 0x3C;
    ARG(2) = (uint32_t)S16(ARG(0) + 112);
    ARG(3) = 0x90;
    *W(c->r[29] + 16) = c->r[31];
    int full = ARG(2) == ARG(3);
    ARG(1) = 0;
    if (!full) {
        ARG(2) = (uint32_t)S8(ARG(0) + 692);
        ARG(3) = 6;
        int six = ARG(2) == ARG(3);
        ARG(1) += 0x23;
        if (six) {
            ARG(1) &= 0xFFFF; f_0886163C(c);
            frame_out_tails462(c);
            return;
        }
        ARG(1) = (uint32_t)(int32_t)(int8_t)ARG(2) & 0xFFFF;
        int zero = ARG(1) == 0;
        ARG(1) -= 1;
        if (zero) {
            ARG(1) = 0x08E75910u;
            ARG(1) = *B(ARG(1) + 32) & 0xF;
        } else {
            ARG(1) &= 0xFFFF;
        }
        ARG(2) = 0x08A51448u;
        ARG(1) += ARG(2);
        ARG(1) = *B(ARG(1)) & 0xFF;
    }
    ARG(1) += 0x23;
    ARG(1) &= 0xFFFF; f_0886163C(c);
    frame_out_tails462(c);
}

/* (obj): its count at +82 one down; once it runs below zero +0 = 1, steps 1, 0, 0, 0, +96 negated (or
 * with its +347 set, +96 its +104 the way its owner (+88) faces), +100 = 0x40000 and +108 cleared; then
 * 0x088768F0 (0x20 frame). */
SFA_FUNC(0893A158, count_82_turn_rise_68f0) {
    c->r[29] -= 0x20;
    ARG(2) = (uint32_t)S16(ARG(0) + 82) - 1;
    ARG(3) = ARG(2) << 16;
    ARG(1) = (uint32_t)((int32_t)ARG(3) >> 16);
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = (uint16_t)ARG(2);
    if ((int32_t)ARG(1) < 0) {
        ARG(1) = 1;
        *B(ARG(0)) = 1;
        ARG(2) = *W(ARG(0) + 96);
        *B(ARG(0) + 4) = 1;
        *B(ARG(0) + 5) = 0;
        *B(ARG(0) + 6) = 0;
        *B(ARG(0) + 7) = 0;
        ARG(1) = 0 - ARG(2);
        ARG(2) = (uint32_t)S8(ARG(0) + 347);
        *W(ARG(0) + 96) = ARG(1);
        if (ARG(2) != 0) {
            ARG(1) = *W(ARG(0) + 104);
            ARG(2) = *W(ARG(0) + 88);
            *W(ARG(0) + 96) = ARG(1);
            ARG(1) = *B(ARG(2) + 11);
            if (ARG(1) != 0) {
                ARG(1) = 0 - *W(ARG(0) + 96);
                *W(ARG(0) + 96) = ARG(1);
            }
        }
        ARG(1) = 0x40000;
        *W(ARG(0) + 100) = 0x40000;
        *W(ARG(0) + 108) = 0;
    }
    f_088768F0(c);
    frame_out_tails462(c);
}

/* (fighter): while it is rising (+100 not below zero), y (+20) by +100 and +100 by +108, and while above
 * its floor (+132, as unsigned halves) x (+16) by +96 and +96 by +104; then +560..+562 and +656 cleared,
 * +7 one up and 0x088616EC (fighter, 2) (0x20 frame). */
SFA_FUNC(0893EA40, rise_drift_then_16ec_2) {
    c->r[29] -= 0x20;
    ARG(1) = *W(ARG(0) + 100);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)ARG(1) >= 0) {
        ARG(2) = *W(ARG(0) + 20);
        ARG(3) = *W(ARG(0) + 108);
        ARG(2) += ARG(1);
        *W(ARG(0) + 20) = ARG(2);
        ARG(2) = (uint32_t)S16(ARG(0) + 132);
        ARG(1) += ARG(3);
        ARG(3) = (uint32_t)S16(ARG(0) + 22);
        *W(ARG(0) + 100) = ARG(1);
        ARG(1) = ARG(2) & 0xFFFF;
        ARG(2) = ARG(3) & 0xFFFF;
        ARG(1) = (int32_t)ARG(1) < (int32_t)ARG(2);
        if (ARG(1) != 0) {
            ARG(1) = *W(ARG(0) + 16);
            ARG(2) = *W(ARG(0) + 96);
            ARG(3) = *W(ARG(0) + 104);
            ARG(1) += ARG(2);
            *W(ARG(0) + 16) = ARG(1);
            ARG(1) = ARG(2) + ARG(3);
            *W(ARG(0) + 96) = ARG(1);
        }
    }
    ARG(1) = *B(ARG(0) + 7);
    *B(ARG(0) + 562) = 0;
    ARG(1) += 1;
    *B(ARG(0) + 7) = (uint8_t)ARG(1);
    *B(ARG(0) + 560) = 0;
    *B(ARG(0) + 561) = 0;
    *B(ARG(0) + 656) = 0;
    ARG(1) = 2; f_088616EC(c);
    frame_out_tails462(c);
}



void f_08822D2C(Cpu *c);
void f_0886163C(Cpu *c);
void f_08861674(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08863A50(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_088D31AC(Cpu *c);
void f_088D3A64(Cpu *c);
void f_08934CC0(Cpu *c);
void f_08934D08(Cpu *c);
void f_089426E4(Cpu *c);
void f_0896A34C(Cpu *c);
void f_089B2A64(Cpu *c);

static void frame_s0_out_tails463(Cpu *c) {
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails463(Cpu *c) {
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): 0x08861848; then when its +77 is 2, +7 one up and a new object 0x08822D2C (fighter, 0x1E,
 * k); when there is one, 0x089426E4 (obj, fighter), its +81 the fighter's, +112 = 2 + +194, +255 = 5,
 * +347 = 1, the fighter's +228 the obj and +536 one up (s0, s1 kept, 0x20 frame). Two copies. */
static void if_77_2_spawn_1e_link_at(Cpu *c, uint32_t k, const uint32_t *b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[31] = b[0]; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    ARG(1) = 2;
    if (ARG(0) == ARG(1)) {
        ARG(1) = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        ARG(1) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(1);
        ARG(1) = 0x1E;
        ARG(2) = k; c->r[31] = b[1]; f_08822D2C(c);
        ARG(0) = c->r[17];
        if (c->r[17] != 0) {
            ARG(1) = c->r[16]; c->r[31] = b[2]; f_089426E4(c);
            ARG(0) = (uint32_t)S8(c->r[16] + 81);
            ARG(1) = 5;
            *B(c->r[17] + 81) = (uint8_t)ARG(0);
            ARG(0) = (uint32_t)S8(c->r[16] + 194);
            ARG(2) = 1;
            ARG(0) += 2;
            *H(c->r[17] + 112) = (uint16_t)ARG(0);
            *B(c->r[17] + 255) = 5;
            *B(c->r[17] + 347) = 1;
            ARG(0) = *B(c->r[16] + 536);
            *W(c->r[16] + 228) = c->r[17];
            ARG(0) += 1;
            *B(c->r[16] + 536) = (uint8_t)ARG(0);
        }
    }
    tail_s0_s1_tails463(c);
}

/* The end of a routine with s0, s1 kept in a 0x20 frame (s0 a fighter, a1 a kind): 0x088D3A64 (s0, n)
 * with n 8 or 9 (by +508 below 48) for kinds 0, 1; for kind 2 0xA while +508 is below 42, else step 2,
 * +96 = 0x80000 its way (+11), +104 cleared and 0xB; otherwise 0. */
SFA_FUNC(089B8E4C, tail_3a64_by_kind_508) {
    ARG(0) = (int32_t)c->r[5] < 2;
    int low = ARG(0) != 0;
    ARG(0) = (int32_t)c->r[5] < 3;
    if (low) {
        c->r[5] = (uint32_t)S16(c->r[16] + 508);
        ARG(0) = 9;
        c->r[5] = (int32_t)c->r[5] < 48;
        if (c->r[5] != 0) ARG(0) = 8;
        c->r[5] = ARG(0);
    } else if (ARG(0) != 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 508);
        ARG(0) = (int32_t)ARG(0) < 42;
        int near = ARG(0) != 0;
        ARG(0) = 2;
        if (near) {
            ARG(0) = 0xA;
        } else {
            *B(c->r[16] + 7) = 2;
            ARG(0) = 0x80000;
            *W(c->r[16] + 96) = 0x80000;
            ARG(0) = *B(c->r[16] + 11);
            *W(c->r[16] + 104) = 0;
            if (ARG(0) == 0) {
                ARG(0) = 0 - *W(c->r[16] + 96);
                *W(c->r[16] + 96) = ARG(0);
            }
            ARG(0) = 0xB;
        }
        c->r[5] = ARG(0);
    } else {
        c->r[5] = ARG(0);
    }
    ARG(0) = c->r[16]; f_088D3A64(c);
    tail_s0_s1_tails463(c);
}

/* (fighter): step 3, +192 = 2, +235 = 1, 0x08863A50; 0x08934D08 when 0x08934CC0 says so, else 0x0886CA2C
 * (fighter, +194) and 0x08861674 (fighter, 0x18 (0x12 with +78 clear), 3 more with +193, plus +194) (s0
 * kept, 0x20 frame). */
SFA_FUNC(08934C1C, step_3_3a50_4cc0_or_1674) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 3;
    c->r[5] = 2;
    *B(c->r[16] + 7) = 3;
    ARG(0) = 1;
    *B(c->r[16] + 192) = 2;
    *B(c->r[16] + 235) = 1;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; f_08863A50(c);
    ARG(0) = c->r[16]; f_08934CC0(c);
    if (c->r[2] != 0) { ARG(0) = c->r[16]; f_08934D08(c); frame_s0_out_tails463(c); return; }
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; f_0886CA2C(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 78);
    c->r[5] = ARG(0) == 0 ? 0x12 : 0x18;
    c->r[6] = (uint32_t)S8(c->r[16] + 193);
    ARG(0) = c->r[5];
    if (c->r[6] != 0) ARG(0) = (c->r[5] + 3) & 0xFFFF;
    c->r[6] = (uint32_t)S8(c->r[16] + 194);
    c->r[5] = ARG(0) + c->r[6];
    ARG(0) = c->r[16];
    c->r[5] &= 0xFFFF; f_08861674(c);
    frame_s0_out_tails463(c);
}

SFA_FUNC(0893FA78, if_77_2_spawn_1e_0_link) {
    static const uint32_t b[3] = { 0x0893FA90u, 0x0893FABCu, 0x0893FAD0u };
    if_77_2_spawn_1e_link_at(c, 0, b);
}

SFA_FUNC(0893FC88, if_77_2_spawn_1e_1_link) {
    static const uint32_t b[3] = { 0x0893FCA0u, 0x0893FCCCu, 0x0893FCE0u };
    if_77_2_spawn_1e_link_at(c, 1, b);
}

/* (fighter): 0x08861848; its count at +82 one down and 0x088D31AC while above zero; then when bit 7 of
 * its +75 is set, +7 one up, x (+16) the x at 0x092E88B0 + 0x5C0000 (0x1240000 when its +337 is set),
 * +591 cleared, 0x0886163C (fighter, 0x32) and +82 = 0x31 (s0 kept, 0x20 frame). */
SFA_FUNC(08947A7C, count_82_31ac_by_75_place_163c_32) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 82);
    int down = (int32_t)ARG(0) <= 0;
    ARG(0) -= 1;
    if (!down) {
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
        ARG(0) = c->r[16]; f_088D31AC(c);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S8(c->r[16] + 337);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = 0x092E88A0u;
        ARG(0) = *W(ARG(0) + 16);
        c->r[5] = c->r[5] != 0 ? 0x1240000u : 0x5C0000u;
        ARG(0) += c->r[5];
        *W(c->r[16] + 16) = ARG(0);
        *B(c->r[16] + 591) = 0;
        ARG(0) = c->r[16];
        c->r[5] = 0x32; f_0886163C(c);
        ARG(0) = 0x31;
        *H(c->r[16] + 82) = 0x31;
    }
    frame_s0_out_tails463(c);
}

/* (fighter): 0x0896A34C; once y (+22) is below its floor (+132), +73 cleared, +7 one up, it stands on
 * it and 0x08861848; before that 0x08861848 while its +76 is clear and x (+18) moved by its +77 its way
 * (+11), +77 cleared; then 0x0886DDCC (s0 kept, 0x20 frame). */
SFA_FUNC(089699EC, a34c_land_or_nudge_77) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_0896A34C(c);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (int32_t)c->r[5] < (int32_t)ARG(0);
    if (c->r[5] != 0) {
        c->r[5] = *B(c->r[16] + 7);
        *B(c->r[16] + 73) = 0;
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        *H(c->r[16] + 20) = 0;
        ARG(0) = c->r[16]; f_08861848(c);
    } else {
        ARG(0) = (uint32_t)S8(c->r[16] + 76);
        if (ARG(0) == 0) { ARG(0) = c->r[16]; f_08861848(c); }
        c->r[6] = *B(c->r[16] + 11);
        c->r[5] = (uint32_t)S16(c->r[16] + 18);
        ARG(0) = (uint32_t)S8(c->r[16] + 77);
        ARG(0) = c->r[6] != 0 ? c->r[5] + ARG(0) : c->r[5] - ARG(0);
        *H(c->r[16] + 18) = (uint16_t)ARG(0);
        *B(c->r[16] + 77) = 0;
    }
    ARG(0) = c->r[16]; f_0886DDCC(c);
    frame_s0_out_tails463(c);
}

/* (fighter): when bit 7 of its +75 is set, +7 one up and 0x088616EC (fighter, 0x3C + +194); else
 * 0x08861848 and, when bits 0..2 of its +76 are set, x (+18) moved by the half for them at 0x08A90228
 * its way (+11) and +76 cleared (s0 kept, 0x20 frame). */
SFA_FUNC(08976E4C, by_75_16ec_3c_or_nudge_by_76) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[5] & 0x80;
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        c->r[5] = (c->r[5] + 0x3C) & 0xFFFF;
        ARG(0) = c->r[16]; f_088616EC(c);
        frame_s0_out_tails463(c);
        return;
    }
    ARG(0) = c->r[16]; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 76) & 7;
    c->r[7] = 0x08A90000u;
    if (ARG(0) != 0) {
        c->r[6] = *B(c->r[16] + 11);
        ARG(0) += ARG(0);
        c->r[7] += 0x228;
        c->r[5] = (uint32_t)S16(c->r[16] + 18);
        ARG(0) += c->r[7];
        ARG(0) = (uint32_t)S16(ARG(0));
        ARG(0) = c->r[6] != 0 ? c->r[5] + ARG(0) : c->r[5] - ARG(0);
        *H(c->r[16] + 18) = (uint16_t)ARG(0);
        *B(c->r[16] + 76) = 0;
    }
    frame_s0_out_tails463(c);
}

/* (fighter): 0x08861848; a pending +77 cleared with +7 one up and 0x089B2A64 (fighter, 0) and (fighter,
 * 1); then its count at +83 one down and, below zero, bit +337 set in the byte at 0x092E1233 (s0 kept,
 * 0x20 frame). */
SFA_FUNC(089B03CC, f1848_if_77_2a64_pair_count_83) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    int set = ARG(0) != 0;
    ARG(0) = c->r[16] + 0x52;
    if (set) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 77) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; c->r[5] = 0; f_089B2A64(c);
        ARG(0) = c->r[16]; c->r[5] = 1; f_089B2A64(c);
        ARG(0) = c->r[16] + 0x52;
    }
    ARG(0) += 1;
    c->r[5] = (uint32_t)S8(ARG(0)) - 1;
    c->r[6] = c->r[5] << 24;
    *B(ARG(0)) = (uint8_t)c->r[5];
    ARG(0) = (uint32_t)((int32_t)c->r[6] >> 24);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 337);
        c->r[5] = 1;
        ARG(0) = c->r[5] << (ARG(0) & 31);
        c->r[5] = 0x092E1228u;
        c->r[6] = (uint32_t)S8(c->r[5] + 11);
        ARG(0) = c->r[6] | ARG(0);
        *B(c->r[5] + 11) = (uint8_t)ARG(0);
    }
    frame_s0_out_tails463(c);
}



void f_08821330(Cpu *c);
void f_08821368(Cpu *c);
void f_08837098(Cpu *c);
void f_0886163C(Cpu *c);
void f_08861674(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08861BCC(Cpu *c);
void f_08862004(Cpu *c);
void f_08863114(Cpu *c);
void f_0886B144(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_088D34F4(Cpu *c);
void f_0891B9E0(Cpu *c);

static void frame_s0_out_tails464(Cpu *c) {
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails464(Cpu *c) {
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): 0x08861848; then when its +77 is set, its owner's (+92) +599 = 1, +7 one up, +77 cleared, x
 * (+18) 0x50 its way (+11), its speeds set (+96 0x20000, +100 0x80000, +108 -0x8000), in the air (+73 =
 * 1) and 0x0886B144 (fighter, kind); then 0x08861BCC (s0, s1 kept, 0x20 frame). Two copies. */
static void if_77_owner_599_hop_b144_at(Cpu *c, uint32_t kind, const uint32_t *b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[31] = b[0]; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    int none = ARG(0) == 0;
    ARG(0) = 1;
    if (!none) {
        *B(c->r[17] + 599) = 1;
        ARG(1) = *B(c->r[16] + 7);
        ARG(2) = *B(c->r[16] + 11);
        ARG(1) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(1);
        *B(c->r[16] + 77) = 0;
        ARG(1) = c->r[17] + (ARG(2) != 0 ? 0x50u : 0xFFFFFFB0u);
        *H(c->r[16] + 18) = (uint16_t)ARG(1);
        *W(c->r[16] + 96) = 0x20000;
        ARG(1) = 0x80000;
        ARG(2) = 0xFFFF8000u;
        *W(c->r[16] + 100) = 0x80000;
        *W(c->r[16] + 108) = 0xFFFF8000u;
        *B(c->r[16] + 73) = 1;
        ARG(0) = c->r[16];
        ARG(1) = kind; c->r[31] = b[1]; f_0886B144(c);
    }
    ARG(0) = c->r[16]; c->r[31] = b[2]; f_08861BCC(c);
    tail_s0_s1_tails464(c);
}

/* (fighter): while its +82 is set, y (+22) up by 2 and +82 down by 2; 0x08861848; then when 0x08862004
 * says so, +7 one up, +73 cleared, x (+16) the word for its +337 at 0x08AB147C, y (+20) its floor (+132)
 * and 0x0886163C (fighter, 0x11) (s0 kept, 0x20 frame). */
SFA_FUNC(089BF864, rise_82_1848_land_at_147c_163c_11) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S16(c->r[16] + 82);
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) != 0) {
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        ARG(0) -= 2;
        c->r[5] += 2;
        *H(c->r[16] + 22) = (uint16_t)c->r[5];
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
    }
    ARG(0) = c->r[16]; f_08861848(c);
    ARG(0) = c->r[16]; f_08862004(c);
    if (c->r[2] != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S8(c->r[16] + 337);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[5] << 2;
        c->r[5] = 0x08AB147Cu;
        *B(c->r[16] + 73) = 0;
        ARG(0) += c->r[5];
        ARG(0) = *W(ARG(0));
        c->r[5] = (uint32_t)S16(c->r[16] + 132);
        *W(c->r[16] + 16) = ARG(0);
        ARG(0) = c->r[5] << 16;
        *W(c->r[16] + 20) = ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = 0x11; f_0886163C(c);
    }
    frame_s0_out_tails464(c);
}

/* (fighter): a pending +0x33C cleared with the byte at 0x092E124B = 0x18 once its owner (+92) is on the
 * ground (+73 clear); 0x0891B9E0; then once it is falling (+100 below zero) +7 one up, turned round
 * (+11) and 0x088616EC (fighter, 0xB), else 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(08919CAC, by_33c_b9e0_fall_turn_16ec_b_or_1848) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[16] + 0x334;
    c->r[5] = *B(ARG(0) + 8);
    *W(c->r[29] + 20) = c->r[31];
    if (c->r[5] != 0) {
        c->r[5] = *W(c->r[16] + 92);
        c->r[5] = (uint32_t)S8(c->r[5] + 73);
        if (c->r[5] == 0) {
            *B(ARG(0) + 8) = 0;
            c->r[5] = 0x092E1228u;
            ARG(0) = 0x18;
            *B(c->r[5] + 35) = 0x18;
        }
    }
    ARG(0) = c->r[16]; f_0891B9E0(c);
    ARG(0) = *W(c->r[16] + 100);
    c->r[5] = 0x80000000u;
    ARG(0) &= c->r[5];
    if (ARG(0) == 0) { ARG(0) = c->r[16]; f_08861848(c); frame_s0_out_tails464(c); return; }
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = *B(c->r[16] + 11);
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = c->r[5] ^ 1;
    *B(c->r[16] + 11) = (uint8_t)ARG(0);
    ARG(0) = c->r[16];
    c->r[5] = 0xB; f_088616EC(c);
    frame_s0_out_tails464(c);
}

/* (fighter): 0x0891B9E0 and 0x08861848; when its +77 is set, +7 one up and, with its +123 set and its
 * owner's (+92) +117 not 0xFF, +0x33D = 0xFF and +123 cleared, else its speeds +104, +96 cleared; then
 * (unless stopped) +104 and +96 cleared once it is within 0x24 of the owner (x +18) (s0 kept, 0x20
 * frame). */
SFA_FUNC(0891A958, b9e0_1848_by_77_123_near_owner_stop) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_0891B9E0(c);
    ARG(0) = c->r[16]; f_08861848(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 77);
    ARG(0) = *W(c->r[16] + 92);
    if (c->r[5] != 0) {
        c->r[5] = *B(c->r[16] + 7) + 1u;
        c->r[6] = (uint32_t)S8(c->r[16] + 123);
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        int stop = c->r[6] == 0;
        if (!stop) {
            c->r[5] = *B(ARG(0) + 117);
            c->r[6] = 0xFF;
            stop = c->r[5] == c->r[6];
            c->r[5] = 0xFF;
        }
        if (stop) {
            *W(c->r[16] + 104) = 0;
            *W(c->r[16] + 96) = 0;
            frame_s0_out_tails464(c);
            return;
        }
        c->r[6] = c->r[16] + 0x334;
        *B(c->r[6] + 9) = 0xFF;
        *B(c->r[16] + 123) = 0;
    }
    ARG(0) = (uint32_t)S16(ARG(0) + 18);
    c->r[5] = (uint32_t)S16(c->r[16] + 18);
    ARG(0) -= c->r[5];
    ARG(0) += 0x24;
    ARG(0) = ARG(0) < 0x49u;
    if (ARG(0) != 0) {
        *W(c->r[16] + 104) = 0;
        *W(c->r[16] + 96) = 0;
    }
    frame_s0_out_tails464(c);
}

/* (fighter): while its count at +83 is set, one down, and when it runs out bit +337 set in the byte at
 * 0x092E1233; then the handler for its step (+7) at 0x08A706F0 called with it and 0x08861848 (s0 kept,
 * 0x20 frame). */
SFA_FUNC(08934424, count_83_mark_handler_by_7_1848) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[16] + 0x52;
    c->r[5] = *B(ARG(0) + 1);
    c->r[5] <<= 24;
    c->r[5] = (uint32_t)((int32_t)c->r[5] >> 24);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) += 1;
    if (c->r[5] != 0) {
        c->r[5] = (uint32_t)S8(ARG(0)) - 1;
        c->r[6] = c->r[5] << 24;
        *B(ARG(0)) = (uint8_t)c->r[5];
        ARG(0) = (uint32_t)((int32_t)c->r[6] >> 24);
        if (ARG(0) == 0) {
            ARG(0) = (uint32_t)S8(c->r[16] + 337);
            c->r[5] = 1;
            ARG(0) = c->r[5] << (ARG(0) & 31);
            c->r[5] = 0x092E1228u;
            c->r[6] = (uint32_t)S8(c->r[5] + 11);
            ARG(0) = c->r[6] | ARG(0);
            *B(c->r[5] + 11) = (uint8_t)ARG(0);
        }
    }
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = 0x08A706F0u;
    ARG(0) <<= 2;
    ARG(0) += c->r[5];
    c->r[5] = *W(ARG(0));
    ARG(0) = c->r[16]; rt_call_indirect(c, c->r[5]);
    ARG(0) = c->r[16]; f_08861848(c);
    frame_s0_out_tails464(c);
}

SFA_FUNC(089695DC, if_77_owner_599_hop_b144_55) {
    static const uint32_t b[3] = { 0x089695F8u, 0x08969660u, 0x08969668u };
    if_77_owner_599_hop_b144_at(c, 0x55, b);
}

SFA_FUNC(08969C5C, if_77_owner_599_hop_b144_46) {
    static const uint32_t b[3] = { 0x08969C78u, 0x08969CE0u, 0x08969CE8u };
    if_77_owner_599_hop_b144_at(c, 0x46, b);
}

/* (fighter): when its +10 is set, +7 one up, +1 = 1, placed 0x24 (0x15C with its +337 set) past the x of
 * 0x08821330's answer and 0x58 above its floor (+132), its speeds set (+96 0x18000, +100 0x30000, +108
 * -0x4445), in the air (+73 = 1) and 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(089895D0, by_10_place_by_1330_hop) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 10);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 1;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 1) = 1;
        ARG(0) = c->r[16]; f_08821330(c);
        c->r[5] = (uint32_t)S8(c->r[16] + 337);
        ARG(0) = (uint32_t)S16(c->r[2] + 18);
        ARG(0) += c->r[5] != 0 ? 0x15C : 0x24;
        *H(c->r[16] + 18) = (uint16_t)ARG(0);
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = 0x20000;
        ARG(0) += 0x58;
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        ARG(0) = 0x18000;
        *W(c->r[16] + 96) = 0x18000;
        ARG(0) = 0x30000;
        c->r[5] = 0xFFFFBBBBu;
        *W(c->r[16] + 100) = 0x30000;
        ARG(0) = 1;
        *W(c->r[16] + 108) = 0xFFFFBBBBu;
        *B(c->r[16] + 73) = 1;
        ARG(0) = c->r[16]; f_08861848(c);
    }
    frame_s0_out_tails464(c);
}

/* The same as 0x08992B54 with its table at 0x08A98AEC (s0, s1 kept, 0x20 frame). */
SFA_FUNC(08998EA4, step_4_196_by_692_8aec) {
    c->r[29] -= 0x20;
    *B(ARG(0) + 6) = 4;
    c->r[6] = 0x3C;
    c->r[5] = 0xFFFFFFFFu;
    *H(ARG(0) + 82) = 0x3C;
    *B(ARG(0) + 197) = 0xFF;
    c->r[6] = 0x258;
    c->r[5] = *W(ARG(0) + 600);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 0;
    *W(ARG(0) + 96) = 0x258;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = 3;
        *B(c->r[16] + 6) = 3;
        c->r[17] = 0x10;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 692) - 1;
    int set = (int32_t)ARG(0) >= 0;
    c->r[5] = 0x08AA0000u;
    if (!set) {
        f_08821368(c);
        ARG(0) = c->r[2] & 0xF;
        c->r[5] = 0x08AA0000u;
    }
    ARG(0) = c->r[17] + ARG(0);
    c->r[5] -= 0x7514;
    ARG(0) += c->r[5];
    c->r[5] = (uint32_t)S8(ARG(0));
    ARG(0) = c->r[16];
    *B(c->r[16] + 196) = (uint8_t)c->r[5]; f_08861848(c);
    tail_s0_s1_tails464(c);
}

/* (fighter): +7 one up, 0x088D34F4 (fighter, 4), 0x08837098, its speeds cleared (+96 -0x30000 down (+100)
 * when +194 is 0 to 2), 0x088616EC (fighter, +194 + 0x15) and +262 = 1 (s0 kept, 0x20 frame). */
SFA_FUNC(089C82CC, d34f4_7098_stop_16ec_by_194) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *B(c->r[16] + 7) + 1u;
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 4; f_088D34F4(c);
    ARG(0) = c->r[16]; f_08837098(c);
    *W(c->r[16] + 96) = 0;
    *W(c->r[16] + 104) = 0;
    *W(c->r[16] + 100) = 0;
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    *W(c->r[16] + 108) = 0;
    if ((int32_t)ARG(0) >= 0 && (int32_t)ARG(0) < 3) {
        c->r[5] = 0xFFFD0000u;
        *W(c->r[16] + 100) = 0xFFFD0000u;
    }
    c->r[5] = ARG(0) + 0x15;
    ARG(0) = c->r[16]; f_088616EC(c);
    ARG(0) = 1;
    *B(c->r[16] + 262) = 1;
    frame_s0_out_tails464(c);
}

/* (fighter): +7 one up, it faces its +697 (+11), +235 = 1, 0x08863114, 0x0886CA2C (fighter, +194), then
 * 0x08861674 (fighter, +194 + 0xC, or + 0xF with +193 set (and +7 one more up at +194 = 2), + 0x1E more
 * with +430 set) (s0 kept, 0x20 frame). */
SFA_FUNC(089203F0, face_ca2c_1674_by_193_430) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7) + 1u;
    c->r[5] = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = 1;
    *B(c->r[16] + 11) = (uint8_t)c->r[5];
    *B(c->r[16] + 235) = 1;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; f_08863114(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; f_0886CA2C(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 193);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    if (c->r[5] != 0) {
        c->r[5] = ARG(0);
        ARG(0) = (c->r[5] + 0xF) & 0xFFFF;
        c->r[6] = 2;
        if (c->r[5] == 2) {
            c->r[5] = *B(c->r[16] + 7) + 1u;
            *B(c->r[16] + 7) = (uint8_t)c->r[5];
        }
    } else {
        ARG(0) = (ARG(0) + 0xC) & 0xFFFF;
    }
    c->r[5] = (uint32_t)S8(c->r[16] + 430);
    int set = c->r[5] != 0;
    c->r[5] = ARG(0);
    if (set) {
        ARG(0) = (ARG(0) + 0x1E) & 0xFFFF;
        c->r[5] = ARG(0);
    }
    ARG(0) = c->r[16]; f_08861674(c);
    frame_s0_out_tails464(c);
}



void f_08822EAC(Cpu *c);
void f_08861674(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08863A50(Cpu *c);
void f_0886469C(Cpu *c);
void f_0886A530(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_0887C614(Cpu *c);
void f_088D31AC(Cpu *c);
void f_088D3EC0(Cpu *c);
void f_0891B9E0(Cpu *c);
void f_0894CAF4(Cpu *c);

static void frame_out_tails465(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails465(Cpu *c) {
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): +7 = 3 and 0x088616EC (fighter, 0x37) when any of the bytes +7, +13, +14 at 0x092E1228 is
 * set, or bit 7 of its +75 is set with its +373 set or bit 15 of +362 clear; with +75 and +362's bit 15
 * set (+373 clear), +7 one up, +110 = 1 and 0x088616EC (fighter, 0x33); until bit 7 of +75 is set
 * 0x08861848 (0x20 frame). Two copies. */
static void by_round_flags_75_16ec_at(Cpu *c, const uint32_t *b) {
    c->r[29] -= 0x20;
    ARG(1) = 0x092E1228u;
    ARG(2) = (uint32_t)S8(ARG(1) + 13);
    ARG(3) = (uint32_t)S8(ARG(1) + 7);
    ARG(1) = (uint32_t)S8(ARG(1) + 14);
    ARG(2) |= ARG(3);
    ARG(1) = ARG(2) | ARG(1);
    ARG(1) = (uint32_t)((int32_t)(ARG(1) << 24) >> 24);
    *W(c->r[29] + 16) = c->r[31];
    int end = ARG(1) != 0;
    ARG(1) = 3;
    if (!end) {
        ARG(1) = (uint32_t)S8(ARG(0) + 75);
        if ((int32_t)ARG(1) >= 0) { c->r[31] = b[1]; f_08861848(c); frame_out_tails465(c); return; }
        ARG(1) = (uint32_t)S8(ARG(0) + 373);
        end = ARG(1) != 0;
        ARG(1) = 3;
        if (!end) {
            ARG(1) = *H(ARG(0) + 362) & 0x8000;
            end = ARG(1) == 0;
            ARG(1) = 3;
        }
        if (!end) {
            ARG(1) = *B(ARG(0) + 7) + 1u;
            ARG(2) = 1;
            *B(ARG(0) + 7) = (uint8_t)ARG(1);
            ARG(1) = ARG(0) + 0x6C;
            *H(ARG(1) + 2) = 1;
            ARG(1) = 0x33; c->r[31] = b[0]; f_088616EC(c);
            frame_out_tails465(c);
            return;
        }
    }
    *B(ARG(0) + 7) = (uint8_t)ARG(1);
    ARG(1) = 0x37; c->r[31] = b[2]; f_088616EC(c);
    frame_out_tails465(c);
}

/* (fighter): while +96 is set x (+16) by it its way (+11) and +96 down by +104 to no lower than 0; when
 * its +77 is set, +77 cleared, +96 its +100 and +104 its +108; then once bit 7 of +75 is set 0x0886A530
 * and 0x0886469C, else 0x08861848 (s0 kept, 0x20 frame). Two copies. */
static void slide_slow_reload_a530_469c_at(Cpu *c, const uint32_t *b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    ARG(1) = *W(c->r[16] + 96);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = ARG(1);
    if (ARG(0) != 0) {
        ARG(2) = *B(c->r[16] + 11);
        if (ARG(2) == 0) ARG(0) = 0 - ARG(1);
        ARG(2) = *W(c->r[16] + 16);
        ARG(3) = *W(c->r[16] + 104);
        ARG(0) = ARG(2) + ARG(0);
        *W(c->r[16] + 16) = ARG(0);
        ARG(0) = ARG(1) - ARG(3);
        *W(c->r[16] + 96) = ARG(0);
        if ((int32_t)ARG(0) < 0) *W(c->r[16] + 96) = 0;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = *W(c->r[16] + 100);
        *B(c->r[16] + 77) = 0;
        ARG(1) = *W(c->r[16] + 108);
        *W(c->r[16] + 96) = ARG(0);
        *W(c->r[16] + 104) = ARG(1);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = c->r[16]; c->r[31] = b[0]; f_0886A530(c);
        ARG(0) = c->r[16]; c->r[31] = b[1]; f_0886469C(c);
    } else {
        ARG(0) = c->r[16]; c->r[31] = b[2]; f_08861848(c);
    }
    frame_s0_out_tails465(c);
}

/* (fighter): when its +77 is set, a new object 0x08822EAC (0x75, 0xC) owned by it (+88) with its +337
 * (+86) and +164, +100 = 7 and +108 = 0x52, and +77 cleared (left set with none); then +622 one down,
 * and below zero 0x0886469C, else 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(0892DE88, by_77_spawn_75_c_count_622) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = 0x75;
        c->r[5] = 0xC; f_08822EAC(c);
        ARG(0) = c->r[2];
        if (ARG(0) != 0) {
            c->r[5] = (uint32_t)S8(c->r[16] + 337);
            c->r[6] = 7;
            *H(ARG(0) + 86) = (uint16_t)c->r[5];
            c->r[5] = *W(c->r[16] + 164);
            *W(ARG(0) + 164) = c->r[5];
            *W(ARG(0) + 88) = c->r[16];
            c->r[5] = 0x52;
            *W(ARG(0) + 100) = 7;
            *W(ARG(0) + 108) = 0x52;
            *B(c->r[16] + 77) = 0;
        }
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 622) - 1;
    c->r[5] = ARG(0) << 24;
    *B(c->r[16] + 622) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[5] >> 24);
    if ((int32_t)ARG(0) < 0) { ARG(0) = c->r[16]; f_0886469C(c); }
    else { ARG(0) = c->r[16]; f_08861848(c); }
    frame_s0_out_tails465(c);
}

/* (fighter): y (+20) by +100, x (+16) by +96 and +100 by +108; once y (+22) is down to its floor (+132)
 * it stands on it, +7 one up, +262 and +73 cleared, 0x0887C614 and 0x088616EC (fighter, 0x18); until
 * then 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(089321C0, arc_land_c614_16ec_18) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *W(c->r[16] + 20);
    c->r[5] = *W(c->r[16] + 16);
    c->r[6] = *W(c->r[16] + 100);
    c->r[7] = *W(c->r[16] + 96);
    ARG(0) += c->r[6];
    c->r[5] += c->r[7];
    *W(c->r[16] + 20) = ARG(0);
    *W(c->r[16] + 16) = c->r[5];
    c->r[5] = *W(c->r[16] + 108);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = c->r[6] + c->r[5];
    c->r[6] = (uint32_t)S16(c->r[16] + 22);
    *W(c->r[16] + 100) = c->r[5];
    c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[6];
    *W(c->r[29] + 20) = c->r[31];
    if (c->r[5] != 0) { ARG(0) = c->r[16]; f_08861848(c); frame_s0_out_tails465(c); return; }
    c->r[5] = *B(c->r[16] + 7);
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    ARG(0) = c->r[5] + 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 262) = 0;
    *B(c->r[16] + 73) = 0;
    ARG(0) = 0;
    *H(c->r[16] + 20) = 0;
    ARG(0) = c->r[16]; f_0887C614(c);
    ARG(0) = c->r[16];
    c->r[5] = 0x18; f_088616EC(c);
    frame_s0_out_tails465(c);
}

/* (fighter): with its +76 clear and 0x0894CAF4 answering, +108 = -0x3800 and once y (+22) is down to its
 * floor (+132) + 8, +7 one up, y (+20) that floor, it turns round (+11) and 0x088616EC (fighter, +194 * 2
 * + 0x57); else 0x08861848; then 0x0886DDCC (s0 kept, 0x20 frame). */
SFA_FUNC(0894B518, by_caf4_land_turn_16ec_57) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 76);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    int go = 0;
    if (c->r[5] == 0) {
        ARG(0) = c->r[16]; f_0894CAF4(c);
        go = c->r[2] != 0;
    }
    if (!go) {
        ARG(0) = c->r[16]; f_08861848(c);
    } else {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = 0xFFFFC800u;
        *W(c->r[16] + 108) = 0xFFFFC800u;
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        ARG(0) += 8;
        c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
        if (c->r[5] != 0) {
            ARG(0) = c->r[16]; f_08861848(c);
        } else {
            c->r[5] = *B(c->r[16] + 7);
            c->r[6] = *B(c->r[16] + 11);
            c->r[5] += 1;
            *B(c->r[16] + 7) = (uint8_t)c->r[5];
            ARG(0) <<= 16;
            c->r[5] = (uint32_t)S8(c->r[16] + 194);
            *W(c->r[16] + 20) = ARG(0);
            ARG(0) = c->r[6] ^ 1;
            c->r[5] <<= 1;
            *B(c->r[16] + 11) = (uint8_t)ARG(0);
            c->r[5] = (c->r[5] + 0x57) & 0xFFFF;
            ARG(0) = c->r[16]; f_088616EC(c);
        }
    }
    ARG(0) = c->r[16]; f_0886DDCC(c);
    frame_s0_out_tails465(c);
}

SFA_FUNC(089B19D0, by_round_flags_75_16ec_37_33_b) {
    static const uint32_t b[3] = { 0x089B1A4Cu, 0x089B1A60u, 0x089B1A78u };
    by_round_flags_75_16ec_at(c, b);
}

/* (fighter): 0x088D3EC0; while its +828 is above zero it counts down with 0x088D31AC; once bit 7 of its
 * +75 is set, +7 one up, x (+16) the x of the object at 0x092E88A0 + the word for its +337 at 0x08AA6FC8
 * + 0xC0 units, +591 cleared, +828 = 0x66, 0x088616EC (fighter, 0x18) and +3 cleared (s0 kept, 0x20
 * frame). */
SFA_FUNC(089B4688, d3ec0_count_828_place_16ec_18) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); f_088D3EC0(c);
    ARG(0) = *W(c->r[16] + 828);
    int more = (int32_t)ARG(0) > 0;
    ARG(0) -= 1;
    if (more) {
        *W(c->r[16] + 828) = ARG(0);
        ARG(0) = c->r[16]; f_088D31AC(c);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = *B(c->r[16] + 7) + 1u;
        c->r[5] = (uint32_t)S8(c->r[16] + 337);
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = (c->r[5] << 2) + 0x08AA6FC8u;
        ARG(0) = *W(ARG(0));
        c->r[5] = *W(0x092E88A0u + 16);
        c->r[6] = 0xC00000;
        ARG(0) = c->r[5] + ARG(0) + c->r[6];
        *W(c->r[16] + 16) = ARG(0);
        *B(c->r[16] + 591) = 0;
        ARG(0) = 0x66;
        *W(c->r[16] + 828) = 0x66;
        ARG(0) = c->r[16];
        c->r[5] = 0x18; f_088616EC(c);
        *B(c->r[16] + 3) = 0;
    }
    frame_s0_out_tails465(c);
}

SFA_FUNC(08903B20, slide_slow_reload_a530_469c) {
    static const uint32_t b[3] = { 0x08903BA0u, 0x08903BA8u, 0x08903BB8u };
    slide_slow_reload_a530_469c_at(c, b);
}

/* (fighter): when its +828 is set and its opponent (+92) is on the ground (+73 clear), +828 cleared and
 * the round's byte at 0x092E124B = 0x18; then 0x0891B9E0, and once y (+22) is below its floor (+132)
 * +7 one up, it stands on it, +73 cleared, 0x0887C614 and 0x088616EC (fighter, 0xC); until then
 * 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(0891AD70, by_828_b9e0_land_c614_16ec_c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[16] + 0x334;
    c->r[5] = *B(ARG(0) + 8);
    *W(c->r[29] + 20) = c->r[31];
    if (c->r[5] != 0) {
        c->r[5] = (uint32_t)S8(*W(c->r[16] + 92) + 73);
        if (c->r[5] == 0) {
            *B(ARG(0) + 8) = 0;
            c->r[5] = 0x092E1228u;
            ARG(0) = 0x18;
            *B(c->r[5] + 35) = 0x18;
        }
    }
    ARG(0) = c->r[16]; f_0891B9E0(c);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (int32_t)c->r[5] < (int32_t)ARG(0);
    if (c->r[5] == 0) { ARG(0) = c->r[16]; f_08861848(c); frame_s0_out_tails465(c); return; }
    c->r[5] = *B(c->r[16] + 7);
    c->r[6] = 0;
    c->r[5] += 1;
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    *B(c->r[16] + 73) = 0;
    ARG(0) = 0;
    *H(c->r[16] + 20) = 0;
    ARG(0) = c->r[16]; f_0887C614(c);
    ARG(0) = c->r[16];
    c->r[5] = 0xC; f_088616EC(c);
    frame_s0_out_tails465(c);
}

/* (fighter): +7 = 3, +192 = 2, +235 = 1, 0x08863A50, 0x0886CA2C (fighter, +194), then 0x08861674
 * (fighter, +194 + 0x12 (0x18 with +78 set), + 3 more with +193 set, + 0x1E more with +430 set) (s0
 * kept, 0x20 frame). */
SFA_FUNC(08920584, step_3_ca2c_1674_by_78_193_430) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 3;
    c->r[5] = 2;
    *B(c->r[16] + 7) = 3;
    ARG(0) = 1;
    *B(c->r[16] + 192) = 2;
    *B(c->r[16] + 235) = 1;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; f_08863A50(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; f_0886CA2C(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[6] = (uint32_t)S8(c->r[16] + 78);
    ARG(0) = (uint32_t)((int32_t)(ARG(0) << 24) >> 24) & 0xFFFF;
    c->r[5] = c->r[6] != 0 ? 0x18 : 0x12;
    c->r[6] = (uint32_t)S8(c->r[16] + 193);
    if (c->r[6] != 0) {
        ARG(0) += c->r[5];
        ARG(0) = (ARG(0) + 3) & 0xFFFF;
    } else {
        ARG(0) = (c->r[5] + ARG(0)) & 0xFFFF;
    }
    c->r[6] = (uint32_t)S8(c->r[16] + 430);
    c->r[5] = ARG(0);
    if (c->r[6] != 0) c->r[5] = (ARG(0) + 0x1E) & 0xFFFF;
    ARG(0) = c->r[16]; f_08861674(c);
    frame_s0_out_tails465(c);
}



void f_08837098(Cpu *c);
void f_08861674(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08863114(Cpu *c);
void f_0886469C(Cpu *c);
void f_0886B164(Cpu *c);
void f_0886B68C(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_0886DEC8(Cpu *c);
void f_0886E294(Cpu *c);
void f_0886E3CC(Cpu *c);
void f_0887C614(Cpu *c);
void f_0887DD30(Cpu *c);
void f_08912FEC(Cpu *c);
void f_0899CF4C(Cpu *c);

static void frame_out_tails466(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails466(Cpu *c) {
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails466(Cpu *c) {
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): until bit 7 of its +75 is set 0x08861848 and x (+16) by +96 while +77 is set; then +7 = 2,
 * on the ground (+73 clear), +82 = 0x48, it faces its +697 (+11), 0x0886CA2C (fighter, 5), 0x088616EC
 * (fighter, 0x14, or 0x30 with +235 = 1 when +386 is -1) and 0x0886E3CC (fighter, 6, 0x38) (s0 kept,
 * 0x20 frame). */
SFA_FUNC(0892C0DC, by_75_ca2c_16ec_e3cc_6_38) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] >= 0) {
        ARG(0) = c->r[16]; f_08861848(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 77);
        if (ARG(0) != 0) {
            ARG(0) = *W(c->r[16] + 16);
            c->r[5] = *W(c->r[16] + 96);
            ARG(0) += c->r[5];
            *W(c->r[16] + 16) = ARG(0);
        }
        frame_s0_out_tails466(c);
        return;
    }
    ARG(0) = 2;
    *B(c->r[16] + 7) = 2;
    *B(c->r[16] + 73) = 0;
    ARG(0) = 0x48;
    c->r[5] = (uint32_t)S8(c->r[16] + 697);
    *H(c->r[16] + 82) = 0x48;
    *B(c->r[16] + 11) = (uint8_t)c->r[5];
    ARG(0) = c->r[16];
    c->r[5] = 5; f_0886CA2C(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 386);
    c->r[6] = 0xFFFFFFFFu;
    int other = c->r[5] != c->r[6];
    ARG(0) = 0x14;
    if (!other) {
        ARG(0) = 1;
        *B(c->r[16] + 235) = 1;
        ARG(0) = 0x30;
    }
    c->r[5] = ARG(0) & 0xFFFF;
    ARG(0) = c->r[16]; f_088616EC(c);
    ARG(0) = c->r[16];
    c->r[5] = 6;
    c->r[6] = 0x38; f_0886E3CC(c);
    frame_s0_out_tails466(c);
}

/* (fighter): x (+16) by +96, y (+20) by +100, +96 by +104 and +100 by +108; once y (+22) is down to its
 * floor (+132) +7 = 3, it stands on it, +262 and +73 cleared, 0x0887C614, +696 = 1 and 0x088616EC
 * (fighter, 0x10); until then 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(0892CC3C, arc_land_c614_696_16ec_10) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *W(c->r[16] + 16);
    c->r[5] = *W(c->r[16] + 96);
    c->r[6] = *W(c->r[16] + 20);
    c->r[7] = *W(c->r[16] + 100);
    c->r[8] = *W(c->r[16] + 104);
    ARG(0) += c->r[5];
    *W(c->r[16] + 16) = ARG(0);
    ARG(0) = c->r[6] + c->r[7];
    c->r[5] += c->r[8];
    *W(c->r[16] + 20) = ARG(0);
    *W(c->r[16] + 96) = c->r[5];
    ARG(0) = *W(c->r[16] + 108);
    c->r[5] = (uint32_t)S16(c->r[16] + 132);
    ARG(0) = c->r[7] + ARG(0);
    *W(c->r[16] + 100) = ARG(0);
    c->r[6] = (uint32_t)S16(c->r[16] + 22);
    ARG(0) = c->r[5];
    c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[6];
    *W(c->r[29] + 20) = c->r[31];
    int above = c->r[5] != 0;
    c->r[5] = 3;
    if (above) { ARG(0) = c->r[16]; f_08861848(c); frame_s0_out_tails466(c); return; }
    *B(c->r[16] + 7) = 3;
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    *B(c->r[16] + 262) = 0;
    *B(c->r[16] + 73) = 0;
    ARG(0) = c->r[16]; f_0887C614(c);
    ARG(0) = 1;
    *B(c->r[16] + 696) = 1;
    ARG(0) = c->r[16];
    c->r[5] = 0x10; f_088616EC(c);
    frame_s0_out_tails466(c);
}

/* (fighter): the handler for its +7 from the list at 0x08A6DC70 (+192 at 2), 0x08A6DC58 (+193 set) or
 * 0x08A6DC34, then 0x0886DEC8 with +76 set, else 0x0886DDCC (s0 kept, 0x20 frame). */
SFA_FUNC(08932264, handler_by_192_193_dec8_ddcc) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = (uint32_t)S8(c->r[16] + 192);
    ARG(0) = *B(c->r[16] + 7);
    c->r[6] = 2;
    *W(c->r[29] + 20) = c->r[31];
    int two = c->r[5] == c->r[6];
    ARG(0) <<= 2;
    uint32_t list, ra;
    if (two) { list = 0x08A6DC70u; ra = 0x089322E8u; }
    else {
        c->r[5] = (uint32_t)S8(c->r[16] + 193);
        if (c->r[5] != 0) { list = 0x08A6DC58u; ra = 0x089322C8u; }
        else { list = 0x08A6DC34u; ra = 0x089322ACu; }
    }
    c->r[5] = *W(ARG(0) + list);
    ARG(0) = c->r[16]; c->r[31] = ra; rt_call_indirect(c, c->r[5]);
    ARG(0) = (uint32_t)S8(c->r[16] + 76);
    if (ARG(0) != 0) { ARG(0) = c->r[16]; f_0886DEC8(c); }
    else { ARG(0) = c->r[16]; f_0886DDCC(c); }
    frame_s0_out_tails466(c);
}

/* (fighter): +7 one up, it faces its +697 (+11), +235 = 1, 0x08863114, 0x0886CA2C (fighter, +194), and
 * with +193 set at +194 = 2, +7 = 2 and its push set (+96 0xA0000 facing right, else -0xA0000, +104 the
 * other way 0xC000); then 0x08861674 (fighter, +194 + 0xC, or + 0xF with +193 set) (s0 kept, 0x20
 * frame). */
SFA_FUNC(08934B04, face_ca2c_push_1674_by_193) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7) + 1u;
    c->r[5] = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = 1;
    *B(c->r[16] + 11) = (uint8_t)c->r[5];
    *B(c->r[16] + 235) = 1;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; f_08863114(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; f_0886CA2C(c);
    c->r[6] = (uint32_t)S8(c->r[16] + 193);
    ARG(0) = 0xC;
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    if (c->r[6] != 0) {
        c->r[6] = 2;
        int two = c->r[5] == c->r[6];
        ARG(0) = 0xF;
        if (two) {
            c->r[6] = 2;
            c->r[7] = *B(c->r[16] + 11);
            *B(c->r[16] + 7) = 2;
            if (c->r[7] != 0) {
                *W(c->r[16] + 96) = 0xA0000;
                c->r[6] = 0xFFFF4000u;
                *W(c->r[16] + 104) = 0xFFFF4000u;
            } else {
                c->r[6] = 0xFFF60000u;
                c->r[7] = 0xC000;
                *W(c->r[16] + 96) = 0xFFF60000u;
                *W(c->r[16] + 104) = 0xC000;
            }
        }
    }
    c->r[5] = (ARG(0) + c->r[5]) & 0xFFFF;
    ARG(0) = c->r[16]; f_08861674(c);
    frame_s0_out_tails466(c);
}

/* (fighter): +83 one down; until below zero 0x08861848; then +237 cleared, +7 one up, 0x0886E294, +573
 * the byte at 0x08A744F0 for its answer (for +194 with +81 clear), +78 = 0x16 and 0x088616EC (fighter,
 * +194 + 0x1A) (s0 kept, 0x20 frame). */
SFA_FUNC(0893ED78, count_83_e294_573_16ec) {
    c->r[29] -= 0x20;
    c->r[5] = ARG(0) + 0x53;
    c->r[6] = (uint32_t)S8(c->r[5]);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[6] - 1;
    c->r[6] = ARG(0) << 24;
    *B(c->r[5]) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[6] >> 24);
    *W(c->r[29] + 20) = c->r[31];
    if ((int32_t)ARG(0) >= 0) { ARG(0) = c->r[16]; f_08861848(c); frame_s0_out_tails466(c); return; }
    ARG(0) = *B(c->r[16] + 7);
    *B(c->r[16] + 237) = 0;
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = c->r[16]; f_0886E294(c);
    c->r[6] = (uint32_t)S8(c->r[16] + 81);
    c->r[5] = c->r[2];
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    if (c->r[6] == 0) c->r[5] = ARG(0);
    c->r[6] = 0x08A744F0u;
    c->r[5] = (uint32_t)S8(c->r[5] + c->r[6]);
    c->r[6] = 0x16;
    *B(c->r[16] + 573) = (uint8_t)c->r[5];
    c->r[5] = ARG(0) + 0x1A;
    *B(c->r[16] + 78) = 0x16;
    c->r[5] &= 0xFFFF;
    ARG(0) = c->r[16]; f_088616EC(c);
    frame_s0_out_tails466(c);
}

/* (fighter): 0x0886E3CC (its opponent (+92), 9, 8) and (fighter, 9, 0xC), +7 one up, the opponent's +698
 * = 1, 0x0887DD30 (fighter, 6), 0x0886B164 (fighter, the byte for +194 at 0x08A74530), in the air (+73
 * = 1) and its speeds set (+96 0x24000, +100 0x60000, +104 -0x500, +108 -0x3000) (s0, s1 kept, 0x20
 * frame). */
SFA_FUNC(0893F458, e3cc_pair_dd30_b164_leap) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *W(c->r[16] + 92);
    c->r[5] = 9;
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[6] = 8; f_0886E3CC(c);
    ARG(0) = c->r[16];
    c->r[5] = 9;
    c->r[6] = 0xC; f_0886E3CC(c);
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = *W(c->r[16] + 92);
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    c->r[17] = 1;
    *B(c->r[5] + 698) = 1;
    ARG(0) = c->r[16];
    c->r[5] = 6; f_0887DD30(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[5] = 0x08A74530u;
    ARG(0) += c->r[5];
    c->r[5] = (uint32_t)S8(ARG(0));
    ARG(0) = c->r[16]; f_0886B164(c);
    *B(c->r[16] + 73) = 1;
    *W(c->r[16] + 96) = 0x24000;
    ARG(0) = 0x60000;
    c->r[5] = 0xFFFFFB00u;
    *W(c->r[16] + 100) = 0x60000;
    ARG(0) = 0xFFFFD000u;
    *W(c->r[16] + 104) = 0xFFFFFB00u;
    *W(c->r[16] + 108) = 0xFFFFD000u;
    tail_s0_s1_tails466(c);
}

/* (fighter): 0x0899CF4C; when that answers below zero and y (+22) is down to its floor (+132) it stands
 * on it, +7 one up, +73 cleared, the round's byte at 0x092E124B = 0x30, 0x0886E3CC (its opponent (+92), 9,
 * 4) and (fighter, 9, 4), 0x0886B68C (fighter, 0x55) and 0x088616EC (fighter, 4); otherwise 0x08861848
 * (s0 kept, 0x20 frame). */
SFA_FUNC(0899CABC, by_cf4c_land_e3cc_pair_b68c_55) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); f_0899CF4C(c);
    if ((int32_t)c->r[2] >= 0) { ARG(0) = c->r[16]; f_08861848(c); frame_s0_out_tails466(c); return; }
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (c->r[5] != 0) { ARG(0) = c->r[16]; f_08861848(c); frame_s0_out_tails466(c); return; }
    c->r[5] = *B(c->r[16] + 7);
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    ARG(0) = c->r[5] + 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    c->r[5] = 0x092E1228u;
    *B(c->r[16] + 73) = 0;
    ARG(0) = 0x30;
    *B(c->r[5] + 35) = 0x30;
    ARG(0) = *W(c->r[16] + 92);
    c->r[5] = 9;
    c->r[6] = 4; f_0886E3CC(c);
    ARG(0) = c->r[16];
    c->r[5] = 9;
    c->r[6] = 4; f_0886E3CC(c);
    ARG(0) = c->r[16];
    c->r[5] = 0x55; f_0886B68C(c);
    ARG(0) = c->r[16];
    c->r[5] = 4; f_088616EC(c);
    frame_s0_out_tails466(c);
}

/* (fighter): x (+16) by +96 its way (+11), +96 by +104 (both cleared once +96 drops below zero), y (+20)
 * by +100 and +100 by +108, and once y (+22) is below its floor (+132) +7 one up and y on the floor; then
 * 0x08861848 while +77 is clear (0x20 frame). */
SFA_FUNC(088F0D28, slide_rise_land_by_77_1848) {
    c->r[29] -= 0x20;
    c->r[8] = *B(ARG(0) + 11);
    ARG(3) = *W(ARG(0) + 16);
    ARG(2) = *W(ARG(0) + 96);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = (uint32_t)S16(ARG(0) + 132);
    ARG(3) = c->r[8] != 0 ? ARG(3) + ARG(2) : ARG(3) - ARG(2);
    *W(ARG(0) + 16) = ARG(3);
    ARG(3) = *W(ARG(0) + 104);
    ARG(2) += ARG(3);
    *W(ARG(0) + 96) = ARG(2);
    if ((int32_t)ARG(2) < 0) {
        *W(ARG(0) + 96) = 0;
        *W(ARG(0) + 104) = 0;
    }
    ARG(2) = *W(ARG(0) + 20);
    ARG(3) = *W(ARG(0) + 100);
    c->r[8] = *W(ARG(0) + 108);
    ARG(2) += ARG(3);
    *W(ARG(0) + 20) = ARG(2);
    ARG(2) = ARG(3) + c->r[8];
    ARG(3) = (uint32_t)S16(ARG(0) + 22);
    *W(ARG(0) + 100) = ARG(2);
    ARG(2) = (int32_t)ARG(3) < (int32_t)ARG(1);
    if (ARG(2) != 0) {
        ARG(2) = *B(ARG(0) + 7) + 1u;
        ARG(1) <<= 16;
        *B(ARG(0) + 7) = (uint8_t)ARG(2);
        *W(ARG(0) + 20) = ARG(1);
    }
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    if (ARG(1) == 0) { f_08861848(c); }
    frame_out_tails466(c);
}

/* (fighter): 0x08912FEC; while rising (+100 not negative) 0x08861848; falling, once y (+22) is below its
 * floor (+132) +7 one up, y on the floor, +73 cleared and 0x0886469C when bit 7 of its opponent's (+92)
 * +112 is set, else 0x0887C614 and 0x088616EC (fighter, 0x2C); until then 0x08861848 (s0, s1 kept, 0x20
 * frame). */
SFA_FUNC(089124F4, after_2fec_fall_land_469c_or_16ec_2c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 92); f_08912FEC(c);
    ARG(0) = *W(c->r[16] + 100);
    c->r[5] = 0x80000000u;
    ARG(0) &= c->r[5];
    if (ARG(0) == 0) { ARG(0) = c->r[16]; f_08861848(c); tail_s0_s1_tails466(c); return; }
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (int32_t)c->r[5] < (int32_t)ARG(0);
    if (c->r[5] == 0) { ARG(0) = c->r[16]; f_08861848(c); tail_s0_s1_tails466(c); return; }
    c->r[5] = *B(c->r[16] + 7);
    ARG(0) <<= 16;
    c->r[5] += 1;
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    *W(c->r[16] + 20) = ARG(0);
    *B(c->r[16] + 73) = 0;
    ARG(0) = (uint32_t)S16(c->r[17] + 112) & 0x80;
    if (ARG(0) != 0) {
        ARG(0) = c->r[16]; f_0886469C(c);
    } else {
        ARG(0) = c->r[16]; f_0887C614(c);
        ARG(0) = c->r[16];
        c->r[5] = 0x2C; f_088616EC(c);
    }
    tail_s0_s1_tails466(c);
}

/* (fighter): +262 and +7 = 1, 0x0886CA2C (fighter, 6), 0x08837098, +696 cleared, +108 = -0x2800 and +96
 * (halved when bit 7 of +78 is set) pushed further its way (by facing when still) by the word for +194
 * at 0x08A6DC28, then 0x088616EC (fighter, 0x2F) (s0 kept, 0x20 frame). */
SFA_FUNC(0893210C, start_push_by_194_dc28_16ec_2f) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 1;
    *B(c->r[16] + 262) = 1;
    *B(c->r[16] + 7) = 1;
    ARG(0) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 6; f_0886CA2C(c);
    ARG(0) = c->r[16]; f_08837098(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[5] = 0xFFFFD800u;
    *B(c->r[16] + 696) = 0;
    *W(c->r[16] + 108) = 0xFFFFD800u;
    c->r[5] = 0x08A6DC28u;
    ARG(0) = (ARG(0) << 2) + c->r[5];
    c->r[5] = *W(ARG(0));
    c->r[6] = (uint32_t)S8(c->r[16] + 78);
    ARG(0) = *W(c->r[16] + 96);
    if ((int32_t)c->r[6] < 0) {
        ARG(0) = (uint32_t)((int32_t)ARG(0) >> 1);
        *W(c->r[16] + 96) = ARG(0);
    }
    c->r[6] = *B(c->r[16] + 11);
    if (c->r[6] != 0) {
        if ((int32_t)ARG(0) < 0) c->r[5] = 0 - c->r[5];
    } else {
        c->r[5] = 0 - c->r[5];
        if ((int32_t)ARG(0) > 0) c->r[5] = 0 - c->r[5];
    }
    ARG(0) += c->r[5];
    *W(c->r[16] + 96) = ARG(0);
    ARG(0) = c->r[16];
    c->r[5] = 0x2F; f_088616EC(c);
    frame_s0_out_tails466(c);
}



void f_08821330(Cpu *c);
void f_08822D2C(Cpu *c);
void f_08822EAC(Cpu *c);
void f_08837098(Cpu *c);
void f_088370D8(Cpu *c);
void f_0886163C(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08861A14(Cpu *c);
void f_08862004(Cpu *c);
void f_08862484(Cpu *c);
void f_088628EC(Cpu *c);
void f_0886469C(Cpu *c);
void f_08864740(Cpu *c);
void f_0886A530(Cpu *c);
void f_0886AE04(Cpu *c);
void f_0886B144(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0886D468(Cpu *c);
void f_0887C408(Cpu *c);
void f_0887C614(Cpu *c);
void f_0887D144(Cpu *c);
void f_0887FD2C(Cpu *c);
void f_0891B994(Cpu *c);
void f_0891DD70(Cpu *c);
void f_0893B604(Cpu *c);

static void frame_out_tails467(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails467(Cpu *c) {
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails467(Cpu *c) {
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): at its first step (+7 clear) +262 and +7 = 1, +644 = 2, +235 and +73 cleared, 0x08837098,
 * +96 0x40000 facing right (else -0x40000) and 0x088616EC (fighter, +194 + 0x2B); later once bit 7 of
 * its +75 is set 0x0886A530 and 0x08864740, until then x (+16) by +96 while +77 is clear and 0x08861848
 * (s0 kept, 0x20 frame). Two copies. */
static void start_slide_16ec_2b_or_a530_at(Cpu *c, const uint32_t *b) {
    c->r[29] -= 0x20;
    ARG(1) = *B(ARG(0) + 7);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(1) == 0) {
        ARG(0) = 1;
        *B(c->r[16] + 262) = 1;
        ARG(1) = 2;
        *B(c->r[16] + 7) = 1;
        *B(c->r[16] + 644) = 2;
        *B(c->r[16] + 235) = 0;
        *B(c->r[16] + 73) = 0;
        ARG(0) = c->r[16]; c->r[31] = b[0]; f_08837098(c);
        ARG(1) = *B(c->r[16] + 11);
        ARG(0) = ARG(1) != 0 ? 0x40000u : 0xFFFC0000u;
        ARG(1) = (uint32_t)S8(c->r[16] + 194);
        *W(c->r[16] + 96) = ARG(0);
        ARG(1) = (ARG(1) + 0x2B) & 0xFFFF;
        ARG(0) = c->r[16]; c->r[31] = b[1]; f_088616EC(c);
        frame_s0_out_tails467(c);
        return;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = c->r[16]; c->r[31] = b[2]; f_0886A530(c);
        ARG(0) = c->r[16]; c->r[31] = b[3]; f_08864740(c);
        frame_s0_out_tails467(c);
        return;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) {
        ARG(0) = *W(c->r[16] + 16);
        ARG(1) = *W(c->r[16] + 96);
        ARG(0) += ARG(1);
        *W(c->r[16] + 16) = ARG(0);
    }
    ARG(0) = c->r[16]; c->r[31] = b[4]; f_08861848(c);
    frame_s0_out_tails467(c);
}

/* (fighter): +82 one down; once below zero +7 one up, in the air (+73 = 1), 0x0886B144 (fighter, 0x52),
 * its speeds set (+96 0x20000, +104 -0x500, +100 0x40000, +108 -0x5000, +96 and +104 turned the other
 * way facing right) and 0x0886163C (fighter, 0x14); until then 0x08861848 (s0 kept, 0x20 frame).
 * Two copies. */
static void count_82_leap_b144_52_163c_14_at(Cpu *c, const uint32_t *b) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S16(ARG(0) + 82) - 1;
    *W(c->r[29] + 16) = c->r[16];
    ARG(2) = ARG(1) << 16;
    *H(ARG(0) + 82) = (uint16_t)ARG(1);
    ARG(0) = (uint32_t)((int32_t)ARG(2) >> 16);
    *W(c->r[29] + 20) = c->r[31];
    if ((int32_t)ARG(0) >= 0) { ARG(0) = c->r[16]; c->r[31] = b[0]; f_08861848(c); frame_s0_out_tails467(c); return; }
    ARG(0) = *B(c->r[16] + 7);
    ARG(1) = 1;
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 73) = 1;
    ARG(0) = c->r[16];
    ARG(1) = 0x52; c->r[31] = b[1]; f_0886B144(c);
    *W(c->r[16] + 96) = 0x20000;
    ARG(1) = 0xFFFFFB00u;
    *W(c->r[16] + 104) = 0xFFFFFB00u;
    ARG(0) = 0x40000;
    *W(c->r[16] + 100) = 0x40000;
    ARG(1) = 0xFFFFB000u;
    ARG(0) = *B(c->r[16] + 11);
    *W(c->r[16] + 108) = 0xFFFFB000u;
    if (ARG(0) != 0) {
        ARG(0) = *W(c->r[16] + 96);
        ARG(1) = *W(c->r[16] + 104);
        ARG(0) = 0 - ARG(0);
        *W(c->r[16] + 96) = ARG(0);
        ARG(0) = 0 - ARG(1);
        *W(c->r[16] + 104) = ARG(0);
    }
    ARG(0) = c->r[16];
    ARG(1) = 0x14; c->r[31] = b[2]; f_0886163C(c);
    frame_s0_out_tails467(c);
}

/* (fighter): when 0x0886AE04 (fighter, kind) answers, it faces right (+11) when (with +373 set) it is
 * past 0xC0 right of 0x08821330's answer (as unsigned halves), or (with +373 clear) bit 0 of +362 alone
 * is set, left when bit 1 is set, and +7 = 2 and 0x088616EC (fighter, 2); else +7 one up and 0x088616EC
 * (fighter, 8) (s0 kept, 0x20 frame). Two copies. */
static void by_ae04_face_16ec_2_or_8_at(Cpu *c, uint32_t kind, const uint32_t *b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    ARG(1) = kind; c->r[31] = b[0]; f_0886AE04(c);
    if (c->r[2] == 0) {
        ARG(1) = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        ARG(1) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(1);
        ARG(1) = 8; c->r[31] = b[1]; f_088616EC(c);
        frame_s0_out_tails467(c);
        return;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 373);
    if (ARG(0) != 0) {
        ARG(0) = c->r[16]; c->r[31] = b[2]; f_08821330(c);
        ARG(0) = (uint32_t)S16(c->r[2] + 18);
        ARG(1) = (uint32_t)S16(c->r[16] + 18);
        ARG(0) = (ARG(0) + 0xC0) & 0xFFFF;
        ARG(1) &= 0xFFFF;
        ARG(0) = (int32_t)ARG(0) < (int32_t)ARG(1);
        int past = ARG(0) != 0;
        ARG(0) = 1;
        *B(c->r[16] + 11) = past ? 1 : 0;
    } else {
        ARG(0) = *H(c->r[16] + 362);
        ARG(1) = ARG(0) & 3;
        ARG(0) &= 2;
        if (ARG(1) != 0) {
            int left = ARG(0) != 0;
            ARG(0) = 1;
            *B(c->r[16] + 11) = left ? 0 : 1;
        }
    }
    ARG(0) = 2;
    *B(c->r[16] + 7) = 2;
    ARG(0) = c->r[16];
    ARG(1) = 2; c->r[31] = b[3]; f_088616EC(c);
    frame_s0_out_tails467(c);
}

/* (fighter): x (+16) by +96 its way (+11), y (+20) by +100 and +100 by +108; once y (+22) is down to its
 * floor (+132) +7 one up, it stands on it, +73 cleared, 0x0887C614 and 0x0886163C (fighter, the step);
 * until then 0x08861848 (s0 kept, 0x20 frame). Two copies. */
static void arc_land_c614_163c_at(Cpu *c, uint32_t step, const uint32_t *b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    ARG(3) = *B(c->r[16] + 11);
    ARG(2) = *W(c->r[16] + 16);
    ARG(1) = *W(c->r[16] + 96);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    ARG(1) = ARG(3) != 0 ? ARG(2) + ARG(1) : ARG(2) - ARG(1);
    *W(c->r[16] + 16) = ARG(1);
    ARG(1) = *W(c->r[16] + 20);
    ARG(2) = *W(c->r[16] + 100);
    ARG(3) = *W(c->r[16] + 108);
    ARG(1) += ARG(2);
    *W(c->r[16] + 20) = ARG(1);
    ARG(1) = ARG(2) + ARG(3);
    ARG(2) = (uint32_t)S16(c->r[16] + 22);
    *W(c->r[16] + 100) = ARG(1);
    ARG(1) = (int32_t)ARG(0) < (int32_t)ARG(2);
    if (ARG(1) != 0) { ARG(0) = c->r[16]; c->r[31] = b[0]; f_08861848(c); frame_s0_out_tails467(c); return; }
    ARG(1) = *B(c->r[16] + 7);
    ARG(2) = 0;
    ARG(1) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(1);
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    *B(c->r[16] + 73) = 0;
    ARG(0) = 0;
    *H(c->r[16] + 20) = 0;
    ARG(0) = c->r[16]; c->r[31] = b[1]; f_0887C614(c);
    ARG(0) = c->r[16];
    ARG(1) = step; c->r[31] = b[2]; f_0886163C(c);
    frame_s0_out_tails467(c);
}

/* (fighter): when 0x08862004 answers while falling (+100 negative) it lands (+73 cleared, y on its
 * floor, +235, +768, +773 cleared), 0x0887C614, and then 0x088628EC when (with +373 clear) 0x08862484
 * answers, else +7 = 2 and 0x0886163C (fighter, 0x11); otherwise +7 = 1 and +235 cleared once bit 7 of
 * +75 is set, and 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(0885B29C, by_2004_land_2484_28ec_or_163c_11) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); f_08862004(c);
    int land = c->r[2] != 0;
    if (land) {
        ARG(0) = *W(c->r[16] + 100);
        land = (int32_t)ARG(0) < 0;
    }
    if (!land) {
        ARG(0) = (uint32_t)S8(c->r[16] + 75) & 0x80;
        int none = ARG(0) == 0;
        ARG(0) = 1;
        if (!none) {
            *B(c->r[16] + 7) = 1;
            *B(c->r[16] + 235) = 0;
        }
        ARG(0) = c->r[16]; f_08861848(c);
        frame_s0_out_tails467(c);
        return;
    }
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    *B(c->r[16] + 73) = 0;
    ARG(0) <<= 16;
    *W(c->r[16] + 20) = ARG(0);
    *B(c->r[16] + 235) = 0;
    *B(c->r[16] + 768) = 0;
    *B(c->r[16] + 773) = 0;
    ARG(0) = c->r[16]; f_0887C614(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 373);
    int set = ARG(0) != 0;
    ARG(0) = 2;
    if (!set) {
        ARG(0) = c->r[16]; f_08862484(c);
        if (c->r[2] != 0) { ARG(0) = c->r[16]; f_088628EC(c); frame_s0_out_tails467(c); return; }
        ARG(0) = 2;
    }
    *B(c->r[16] + 7) = 2;
    ARG(0) = c->r[16];
    c->r[5] = 0x11; f_0886163C(c);
    frame_s0_out_tails467(c);
}

/* (fighter): +573 = 2; at its first step (+7 clear) +7 = 1, +82 = 0x78 and the round's byte at 0x092E1294
 * one up with bit 1 of its +337 set; at step 1 +82 one down (at zero +7 = 0xFF) and it blinks (+1 set on
 * odd counts unless the round's byte at 0x092E124C is -1); else +1 cleared; then 0x08861848 (0x20
 * frame). */
SFA_FUNC(0885F6DC, blink_by_82_573_2) {
    c->r[29] -= 0x20;
    ARG(1) = *B(ARG(0) + 7);
    ARG(2) = 2;
    *W(c->r[29] + 16) = c->r[31];
    *B(ARG(0) + 573) = 2;
    if (ARG(1) == 0) {
        ARG(1) += 1;
        *B(ARG(0) + 7) = (uint8_t)ARG(1);
        ARG(1) = (uint32_t)S8(ARG(0) + 337);
        ARG(2) = 0x78;
        ARG(1) &= 2;
        *H(ARG(0) + 82) = 0x78;
        if (ARG(1) != 0) {
            ARG(1) = 0x092E1228u;
            ARG(2) = (uint32_t)S8(ARG(1) + 108) + 1;
            *B(ARG(1) + 108) = (uint8_t)ARG(2);
        }
    } else {
        ARG(2) = 1;
        if (ARG(1) != ARG(2)) {
            *B(ARG(0) + 1) = 0;
        } else {
            ARG(1) = (uint32_t)S16(ARG(0) + 82) - 1;
            ARG(2) = ARG(1) << 16;
            *H(ARG(0) + 82) = (uint16_t)ARG(1);
            ARG(1) = (uint32_t)((int32_t)ARG(2) >> 16);
            int left = ARG(1) != 0;
            ARG(1) = 0xFF;
            if (!left) *B(ARG(0) + 7) = 0xFF;
            ARG(1) = (uint32_t)S16(ARG(0) + 82) & 1;
            ARG(2) = 0x092E0000u;
            if (ARG(1) != 0) {
                ARG(2) = (uint32_t)S8(0x092E124Cu);
                ARG(1) = 0xFFFFFFFFu;
                int neg = ARG(2) == ARG(1);
                ARG(1) = 1;
                if (!neg) *B(ARG(0) + 1) = 1;
            } else {
                *B(ARG(0) + 1) = 0;
            }
        }
    }
    f_08861848(c);
    frame_out_tails467(c);
}

/* (fighter): within 0x51 of its opponent's (+92) x, it is put 0x50 to the opponent's side it faces
 * (+11), +7 one up, 0x0886163C (fighter, 0x31) and 0x08861A14 (fighter, 0x32, 0); else x (+16) by +96
 * and 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(088EDABC, dash_to_opponent_163c_31) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *W(c->r[16] + 92);
    c->r[6] = (uint32_t)S16(c->r[16] + 18);
    c->r[5] = (uint32_t)S16(c->r[5] + 18);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[6] - c->r[5];
    if ((int32_t)ARG(0) < 0) ARG(0) = c->r[5] - c->r[6];
    c->r[6] = ARG(0) + 0x50;
    c->r[6] = (int32_t)c->r[6] < 161;
    if (c->r[6] == 0) {
        c->r[5] = *W(c->r[16] + 16);
        c->r[6] = *W(c->r[16] + 96);
        ARG(0) = c->r[16];
        c->r[5] += c->r[6];
        *W(c->r[16] + 16) = c->r[5]; f_08861848(c);
        frame_s0_out_tails467(c);
        return;
    }
    ARG(0) = *B(c->r[16] + 11);
    ARG(0) = ARG(0) != 0 ? c->r[5] - 0x50 : c->r[5] + 0x50;
    *H(c->r[16] + 18) = (uint16_t)ARG(0);
    c->r[5] = *B(c->r[16] + 7);
    ARG(0) = c->r[16];
    c->r[5] += 1;
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    c->r[5] = 0x31; f_0886163C(c);
    ARG(0) = c->r[16];
    c->r[5] = 0x32;
    c->r[6] = 0; f_08861A14(c);
    frame_s0_out_tails467(c);
}

SFA_FUNC(088FA3E0, start_slide_16ec_2b_or_a530) {
    static const uint32_t b[5] = { 0x088FA41Cu, 0x088FA444u, 0x088FA460u, 0x088FA468u, 0x088FA490u };
    start_slide_16ec_2b_or_a530_at(c, b);
}

SFA_FUNC(0890CAEC, count_82_leap_b144_52_163c_14) {
    static const uint32_t b[3] = { 0x0890CB20u, 0x0890CB44u, 0x0890CB90u };
    count_82_leap_b144_52_163c_14_at(c, b);
}

/* (fighter): 0x0891B994 and 0x0891DD70; while its +77 is clear 0x08861848; then +7 one up, +77 cleared,
 * its opponent's (+92) +568 and +698 = 1, 0x0886B144 (fighter, +194 + 0x37) and its speeds the four words
 * at 0x08A643D8 (+96 and +104 turned round facing left) (s0 kept, 0x20 frame). */
SFA_FUNC(08919BF0, b994_dd70_by_77_b144_leap) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); f_0891B994(c);
    ARG(0) = c->r[16]; f_0891DD70(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) { ARG(0) = c->r[16]; f_08861848(c); frame_s0_out_tails467(c); return; }
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = *W(c->r[16] + 92);
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 77) = 0;
    ARG(0) = 1;
    *B(c->r[5] + 568) = 1;
    *B(c->r[5] + 698) = 1;
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16];
    c->r[5] += 0x37; f_0886B144(c);
    ARG(0) = 0x08A60000u;
    c->r[5] = 0x08A643D8u;
    c->r[6] = *W(c->r[5] + 4);
    c->r[7] = *B(c->r[16] + 11);
    *W(c->r[16] + 100) = c->r[6];
    c->r[6] = *W(c->r[5] + 12);
    *W(c->r[16] + 108) = c->r[6];
    ARG(0) = *W(0x08A643D8u);
    if (c->r[7] != 0) {
        *W(c->r[16] + 96) = ARG(0);
        ARG(0) = *W(c->r[5] + 8);
        *W(c->r[16] + 104) = ARG(0);
    } else {
        ARG(0) = 0 - ARG(0);
        *W(c->r[16] + 96) = ARG(0);
        ARG(0) = 0 - *W(c->r[5] + 8);
        *W(c->r[16] + 104) = ARG(0);
    }
    frame_s0_out_tails467(c);
}

/* (fighter, n): a new object 0x08822D2C (fighter, 0xE, the byte for n at 0x08A7086C) set up by
 * 0x0893B604 (it, fighter), with the fighter's +194 (+346), +255 = 5, +347 = 1, +112 cleared and +96,
 * +100 the pair for n at 0x08A70824; the fighter holds it (+228) and its +536 goes one up (s0..s2 kept,
 * 0x20 frame). */
SFA_FUNC(08936AD8, spawn_held_by_n_086c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = c->r[5];
    c->r[5] = 0x08A7086Cu;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = ARG(0);
    ARG(0) = c->r[16] + c->r[5];
    c->r[6] = *B(ARG(0));
    ARG(0) = c->r[17];
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[31];
    c->r[5] = 0xE; f_08822D2C(c);
    c->r[18] = c->r[2];
    ARG(0) = c->r[18];
    if (c->r[18] != 0) {
        c->r[5] = c->r[17]; f_0893B604(c);
        ARG(0) = (uint32_t)S8(c->r[17] + 194);
        c->r[5] = 5;
        *B(c->r[18] + 346) = (uint8_t)ARG(0);
        ARG(0) = 1;
        *B(c->r[18] + 255) = 5;
        *B(c->r[18] + 347) = 1;
        c->r[5] = 0x08A70824u;
        ARG(0) = c->r[16] << 3;
        *H(c->r[18] + 112) = 0;
        ARG(0) += c->r[5];
        c->r[5] = *W(ARG(0));
        *W(c->r[18] + 96) = c->r[5];
        ARG(0) = *W(ARG(0) + 4);
        *W(c->r[18] + 100) = ARG(0);
        ARG(0) = *B(c->r[17] + 536);
        *W(c->r[17] + 228) = c->r[18];
        ARG(0) += 1;
        *B(c->r[17] + 536) = (uint8_t)ARG(0);
    }
    for (int k = 0; k < 3; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

SFA_FUNC(089B27CC, by_ae04_face_16ec_2_or_8_b) {
    static const uint32_t b[4] = { 0x089B27E4u, 0x089B2880u, 0x089B2800u, 0x089B2864u };
    by_ae04_face_16ec_2_or_8_at(c, 0x5E, b);
}

SFA_FUNC(0898966C, arc_land_c614_163c_41) {
    static const uint32_t b[3] = { 0x089896D8u, 0x08989704u, 0x08989710u };
    arc_land_c614_163c_at(c, 0x41, b);
}

/* (fighter): at its first step (+7 clear) +7 = 1, +696 cleared, +262 = 1, +254 one down with +80 clear,
 * 0x0887C408 (fighter, +337, 0x213 with bit 0 of the byte at 0x08E75930 set, else 0x211) and
 * 0x088616EC (fighter, 0x16); at step 1 once bit 7 of +75 is set +262 cleared and 0x0886469C, until
 * then 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(0891B478, start_c408_by_frame_16ec_16) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = 1;
    if (c->r[5] == 0) {
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        *B(c->r[16] + 696) = 0;
        c->r[6] = (uint32_t)S8(c->r[16] + 80);
        *B(c->r[16] + 262) = 1;
        c->r[5] = (uint32_t)S8(c->r[16] + 337);
        if (c->r[6] == 0) {
            ARG(0) = (uint32_t)S8(c->r[16] + 254) - 1;
            *B(c->r[16] + 254) = (uint8_t)ARG(0);
        }
        ARG(0) = *B(0x08E75930u) & 1;
        int odd = ARG(0) != 0;
        ARG(0) = c->r[16];
        if (odd) { c->r[6] = 0x213; f_0887C408(c); }
        else { c->r[6] = 0x211; f_0887C408(c); }
        ARG(0) = c->r[16];
        c->r[5] = 0x16; f_088616EC(c);
        frame_s0_out_tails467(c);
        return;
    }
    if (c->r[5] == ARG(0)) {
        ARG(0) = (uint32_t)S8(c->r[16] + 75);
        if ((int32_t)ARG(0) < 0) {
            *B(c->r[16] + 262) = 0;
            ARG(0) = c->r[16]; f_0886469C(c);
        } else {
            ARG(0) = c->r[16]; f_08861848(c);
        }
    }
    frame_s0_out_tails467(c);
}

/* (fighter): +656 cleared, +7 one up, +502 = 1, 0x0886D468, 0x088370D8, in the air (+73 = 1), +237
 * cleared, +100 = 0x28000, +108 = -0x4000, its push (+96 0x80000 and +104 -0x4000 facing right, else
 * -0x80000 and 0x4000), 0x0887FD2C (fighter, -0x19, 0x44), 0x0887D144 and 0x088616EC (fighter, +194 +
 * 0x1D) (s0, s1 kept, 0x20 frame). */
SFA_FUNC(08922430, leap_fd2c_d144_16ec_1d) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    *B(c->r[16] + 656) = 0;
    ARG(0) += 1;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 502) = 1;
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; f_0886D468(c);
    ARG(0) = c->r[16]; f_088370D8(c);
    *B(c->r[16] + 73) = 1;
    ARG(0) = 0x30000;
    *B(c->r[16] + 237) = 0;
    c->r[5] = 0x28000;
    *W(c->r[16] + 100) = 0x28000;
    c->r[5] = *B(c->r[16] + 11);
    ARG(0) = 0xFFFFC000u;
    *W(c->r[16] + 108) = 0xFFFFC000u;
    if (c->r[5] != 0) {
        c->r[5] = 0x80000;
        *W(c->r[16] + 96) = 0x80000;
        *W(c->r[16] + 104) = 0xFFFFC000u;
    } else {
        ARG(0) = 0xFFF80000u;
        c->r[5] = 0x4000;
        *W(c->r[16] + 96) = 0xFFF80000u;
        *W(c->r[16] + 104) = 0x4000;
    }
    ARG(0) = c->r[16];
    c->r[5] = 0xFFFFFFE7u;
    c->r[6] = 0x44; f_0887FD2C(c);
    ARG(0) = c->r[16]; f_0887D144(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16];
    c->r[5] = (c->r[5] + 0x1D) & 0xFFFF; f_088616EC(c);
    tail_s0_s1_tails467(c);
}

/* (fighter): at +77 = 1, a new object 0x08822EAC (0x3B, 7) with +9 = 3, owned by it (+88, +92), its
 * facing (+11), 0x33 ahead of it and 0x3B above its floor (+132), its +337 (+86) and +164; then +77
 * cleared and +7 one up (s0 kept, 0x20 frame). */
SFA_FUNC(089344C0, by_77_spawn_3b_ahead) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    c->r[6] = 1;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != c->r[6]) { frame_s0_out_tails467(c); return; }
    ARG(0) = 0x3B;
    c->r[5] = 7; f_08822EAC(c);
    c->r[5] = c->r[2];
    ARG(0) = 3;
    if (c->r[5] == 0) { frame_s0_out_tails467(c); return; }
    *B(c->r[5] + 9) = 3;
    *W(c->r[5] + 88) = c->r[16];
    *W(c->r[5] + 92) = c->r[16];
    ARG(0) = *B(c->r[16] + 11);
    *B(c->r[5] + 11) = (uint8_t)ARG(0);
    c->r[6] = *B(c->r[16] + 11);
    ARG(0) = (uint32_t)S16(c->r[16] + 18);
    ARG(0) += c->r[6] != 0 ? 0x33u : 0xFFFFFFCDu;
    *H(c->r[5] + 18) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)S16(c->r[16] + 132) + 0x3B;
    *H(c->r[5] + 22) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 337);
    *H(c->r[5] + 86) = (uint16_t)ARG(0);
    ARG(0) = *W(c->r[16] + 164);
    *W(c->r[5] + 164) = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    *B(c->r[16] + 77) = 0;
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    frame_s0_out_tails467(c);
}

/* (obj, frames): 1 when its opponent's (+92) script (+296) has +1 set; else walking the opponent's look
 * (+28) the given frames ahead (less its +74, 10-byte frames by their +6 counts, while their +1 has
 * neither bit 6 nor 7 set) to the script entry (+8, 12 bytes each in the opponent's block's (+416) +16
 * list) there, 1 when that has +1 set, else 0 (leaf). */
SFA_FUNC(089B47B4, script_flag_ahead) {
    c->r[6] = (uint32_t)((int32_t)(c->r[5] << 16) >> 16);
    c->r[5] = *W(ARG(0) + 92);
    ARG(0) = *W(c->r[5] + 296);
    c->r[7] = *B(ARG(0) + 1);
    c->r[2] = 1;
    if (c->r[7] != 0) return;
    c->r[9] = c->r[5];
    c->r[7] = *W(c->r[9] + 28);
    c->r[8] = (uint32_t)S8(c->r[9] + 74);
    c->r[5] = ARG(0);
    ARG(0) = c->r[6] - c->r[8];
    c->r[8] = (uint32_t)((int32_t)(ARG(0) << 16) >> 16);
    ARG(0) = (uint32_t)S8(c->r[7] + 1);
    c->r[6] = *W(c->r[9] + 416);
    ARG(0) &= 0xC0;
    for (;;) {
        if (ARG(0) != 0) c->r[8] = 0;
        if ((int32_t)c->r[8] <= 0) break;
        ARG(0) = (uint32_t)S16(c->r[7] + 6);
        c->r[5] = ARG(0) << 3;
        c->r[5] = ARG(0) + c->r[5];
        ARG(0) += c->r[5];
        c->r[7] += ARG(0);
        ARG(0) = *H(c->r[7] + 8);
        c->r[5] = *W(c->r[6] + 16);
        c->r[9] = ARG(0) + ARG(0);
        ARG(0) += c->r[9];
        c->r[9] = *B(c->r[7]);
        ARG(0) <<= 2;
        c->r[5] += ARG(0);
        c->r[8] -= c->r[9];
        ARG(0) = (uint32_t)S8(c->r[7] + 1);
        c->r[8] = (uint32_t)((int32_t)(c->r[8] << 16) >> 16);
        ARG(0) &= 0xC0;
    }
    ARG(0) = *B(c->r[5] + 1);
    if (ARG(0) != 0) return;
    c->r[2] = 0;
}

/* (fighter): 0x0886CA2C (fighter, 3); when 0x0886AE04 (fighter, 0x5E) answers, it faces right (+11)
 * when (with +373 set) it is past 0xC0 right of 0x08821330's answer, or (with +373 clear and bits 0..1 of
 * +362 set) bit 1 is set, and +7 = 2, +82 = 0xC and 0x088616EC (fighter, 3); else +7 one up and
 * 0x088616EC (fighter, 0x30) (s0 kept, 0x20 frame). */
SFA_FUNC(08912CC4, ca2c_3_by_ae04_face_16ec_3_or_30) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 3; f_0886CA2C(c);
    ARG(0) = c->r[16];
    c->r[5] = 0x5E; f_0886AE04(c);
    if (c->r[2] == 0) {
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 0x30; f_088616EC(c);
        frame_s0_out_tails467(c);
        return;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 373);
    if (ARG(0) != 0) {
        ARG(0) = c->r[16]; f_08821330(c);
        ARG(0) = (uint32_t)S16(c->r[2] + 18);
        c->r[5] = (uint32_t)S16(c->r[16] + 18);
        ARG(0) += 0xC0;
        ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
        int past = ARG(0) != 0;
        ARG(0) = 1;
        *B(c->r[16] + 11) = past ? 1 : 0;
    } else {
        ARG(0) = *H(c->r[16] + 362);
        c->r[5] = ARG(0) & 3;
        ARG(0) &= 2;
        if (c->r[5] != 0) {
            int clear = ARG(0) == 0;
            ARG(0) = 1;
            *B(c->r[16] + 11) = clear ? 0 : 1;
        }
    }
    ARG(0) = 2;
    c->r[5] = 0xC;
    *B(c->r[16] + 7) = 2;
    *H(c->r[16] + 82) = 0xC;
    ARG(0) = c->r[16];
    c->r[5] = 3; f_088616EC(c);
    frame_s0_out_tails467(c);
}



void f_08821330(Cpu *c);
void f_08822EAC(Cpu *c);
void f_08837098(Cpu *c);
void f_088370D8(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886469C(Cpu *c);
void f_0886B144(Cpu *c);
void f_0886B68C(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0886D468(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_0886E3CC(Cpu *c);
void f_0887D144(Cpu *c);
void f_08913018(Cpu *c);
void f_0891B994(Cpu *c);
void f_0891DD70(Cpu *c);

static void frame_out_tails468(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails468(Cpu *c) {
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails468(Cpu *c) {
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): at its first step (+7 clear) +262 and +7 = 1, +96 the word for +194 in the table (turned
 * round facing left), 0x0886CA2C (fighter, +194 + 5), 0x08837098 and 0x088616EC (fighter, +194 + 0x30);
 * later 0x0886469C once bit 7 of +75 is set, until then x (+16) by +96 while +77 is set and 0x08861848
 * (s0 kept, 0x20 frame). Two copies. */
static void start_slide_or_469c_at(Cpu *c, uint32_t table, const uint32_t *b) {
    c->r[29] -= 0x20;
    ARG(1) = *B(ARG(0) + 7);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(1) == 0) {
        ARG(1) = 1;
        ARG(0) = (uint32_t)S8(c->r[16] + 194);
        *B(c->r[16] + 262) = 1;
        *B(c->r[16] + 7) = 1;
        ARG(2) = table;
        ARG(1) = *W((ARG(0) << 2) + ARG(2));
        ARG(2) = *B(c->r[16] + 11);
        *W(c->r[16] + 96) = ARG(1);
        if (ARG(2) == 0) {
            ARG(1) = 0 - *W(c->r[16] + 96);
            *W(c->r[16] + 96) = ARG(1);
        }
        ARG(1) = ARG(0) + 5;
        ARG(0) = c->r[16]; c->r[31] = b[0]; f_0886CA2C(c);
        ARG(0) = c->r[16]; c->r[31] = b[1]; f_08837098(c);
        ARG(1) = (uint32_t)S8(c->r[16] + 194);
        ARG(0) = c->r[16];
        ARG(1) = (ARG(1) + 0x30) & 0xFFFF; c->r[31] = b[2]; f_088616EC(c);
        frame_s0_out_tails468(c);
        return;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) { ARG(0) = c->r[16]; c->r[31] = b[3]; f_0886469C(c); frame_s0_out_tails468(c); return; }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = *W(c->r[16] + 16);
        ARG(1) = *W(c->r[16] + 96);
        ARG(0) += ARG(1);
        *W(c->r[16] + 16) = ARG(0);
    }
    ARG(0) = c->r[16]; c->r[31] = b[4]; f_08861848(c);
    frame_s0_out_tails468(c);
}

/* (fighter): 0x0891B994 and 0x0891DD70; while its +77 is clear 0x08861848; then +77 cleared, +7 one up,
 * +78 cleared (-1 when its opponent's (+92) +112 is negative), the opponent's +568 and +698 = 1, 0x0886B144
 * (fighter, +194 + 0x3B) and its speeds set (+96 0x20000, +100 0x40000, +104 0, +108 -0x4000, +96 and +104
 * turned the other way facing left) (s0 kept, 0x20 frame). */
SFA_FUNC(0891AC18, b994_dd70_by_77_b144_3b_leap) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); f_0891B994(c);
    ARG(0) = c->r[16]; f_0891DD70(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) { ARG(0) = c->r[16]; f_08861848(c); frame_s0_out_tails468(c); return; }
    ARG(0) = *B(c->r[16] + 7);
    *B(c->r[16] + 77) = 0;
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = *W(c->r[16] + 92);
    *B(c->r[16] + 78) = 0;
    c->r[5] = 1;
    *B(ARG(0) + 568) = 1;
    c->r[6] = (uint32_t)S16(ARG(0) + 112);
    *B(ARG(0) + 698) = 1;
    if ((int32_t)c->r[6] < 0) {
        ARG(0) = 0xFFFFFFFFu;
        *B(c->r[16] + 78) = 0xFF;
    }
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16];
    c->r[5] += 0x3B; f_0886B144(c);
    *W(c->r[16] + 96) = 0x20000;
    *W(c->r[16] + 100) = 0x40000;
    *W(c->r[16] + 104) = 0;
    ARG(0) = 0xFFFFC000u;
    c->r[5] = *B(c->r[16] + 11);
    *W(c->r[16] + 108) = 0xFFFFC000u;
    if (c->r[5] == 0) {
        ARG(0) = *W(c->r[16] + 96);
        c->r[5] = *W(c->r[16] + 104);
        ARG(0) = 0 - ARG(0);
        *W(c->r[16] + 96) = ARG(0);
        ARG(0) = 0 - c->r[5];
        *W(c->r[16] + 104) = ARG(0);
    }
    frame_s0_out_tails468(c);
}

/* (fighter): at +77 = 1, a new object 0x08822EAC (0x3B, 2) with +9 = 3, owned by it (+88) and its
 * opponent (+92), its facing (+11), 0x33 ahead of it and 0x3B above its floor (+132), its +337 (+86) and
 * +164; then +77 cleared and +7 one up (s0 kept, 0x20 frame). */
SFA_FUNC(08934020, by_77_spawn_3b_2_ahead) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    c->r[6] = 1;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != c->r[6]) { frame_s0_out_tails468(c); return; }
    ARG(0) = 0x3B;
    c->r[5] = 2; f_08822EAC(c);
    c->r[5] = c->r[2];
    ARG(0) = 3;
    if (c->r[5] == 0) { frame_s0_out_tails468(c); return; }
    *B(c->r[5] + 9) = 3;
    *W(c->r[5] + 88) = c->r[16];
    ARG(0) = *W(c->r[16] + 92);
    *W(c->r[5] + 92) = ARG(0);
    ARG(0) = *B(c->r[16] + 11);
    *B(c->r[5] + 11) = (uint8_t)ARG(0);
    c->r[6] = *B(c->r[16] + 11);
    ARG(0) = (uint32_t)S16(c->r[16] + 18);
    ARG(0) += c->r[6] != 0 ? 0x33u : 0xFFFFFFCDu;
    *H(c->r[5] + 18) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)S16(c->r[16] + 132) + 0x3B;
    *H(c->r[5] + 22) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 337);
    *H(c->r[5] + 86) = (uint16_t)ARG(0);
    ARG(0) = *W(c->r[16] + 164);
    *W(c->r[5] + 164) = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    *B(c->r[16] + 77) = 0;
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    frame_s0_out_tails468(c);
}

/* (fighter): 0x08861848; when its +77 is set, +77 cleared and +82 one down: below zero +7 one up and
 * 0x088616EC (fighter, 0x22), else 0x0886E3CC (its opponent (+92), 9, 8) and (fighter, 9, 0xC) and
 * 0x0886B68C (fighter, the byte at 0x08A7452C for +194 + +82); then 0x0886DDCC (s0, s1 kept, 0x20 frame). */
SFA_FUNC(0893F38C, after_1848_hits_by_82_b68c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0); f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        *B(c->r[16] + 77) = 0;
        c->r[17] = c->r[16] + 0x52;
        ARG(0) = (uint32_t)S8(c->r[17]) - 1;
        c->r[5] = ARG(0) << 24;
        *B(c->r[17]) = (uint8_t)ARG(0);
        ARG(0) = (uint32_t)((int32_t)c->r[5] >> 24);
        if ((int32_t)ARG(0) < 0) {
            c->r[5] = *B(c->r[16] + 7);
            ARG(0) = c->r[16];
            c->r[5] += 1;
            *B(c->r[16] + 7) = (uint8_t)c->r[5];
            c->r[5] = 0x22; f_088616EC(c);
        } else {
            ARG(0) = *W(c->r[16] + 92);
            c->r[5] = 9;
            c->r[6] = 8; f_0886E3CC(c);
            ARG(0) = c->r[16];
            c->r[5] = 9;
            c->r[6] = 0xC; f_0886E3CC(c);
            ARG(0) = (uint32_t)((int32_t)((uint32_t)*B(c->r[17]) << 24) >> 24);
            c->r[5] = (uint32_t)S8(c->r[16] + 194);
            ARG(0) = c->r[5] + ARG(0);
            c->r[5] = 0x08A7452Cu;
            ARG(0) += c->r[5];
            c->r[5] = (uint32_t)S8(ARG(0));
            ARG(0) = c->r[16]; f_0886B68C(c);
        }
    }
    ARG(0) = c->r[16]; f_0886DDCC(c);
    tail_s0_s1_tails468(c);
}

/* (fighter): 0x08861848; with +77 clear, +7 = 5, in the air (+73 = 1), +96 and +104 cleared, +100 =
 * 0xA0000, +108 = -0x6000 and x (+18) 0x18 its way (+11); with +77 positive x (+16) 0x30000 its way;
 * then when its +76 is set the round's byte at 0x092E124B = 0x32 and +76 cleared (s0 kept, 0x20 frame). */
SFA_FUNC(088F0EA0, after_1848_hop_or_slide_by_77) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    c->r[5] = ARG(0);
    if ((int32_t)ARG(0) >= 0) {
        int set = c->r[5] != 0;
        ARG(0) = *B(c->r[16] + 11);
        if (set) {
            c->r[6] = ARG(0);
            c->r[5] = *W(c->r[16] + 16);
            ARG(0) = 0x30000;
            ARG(0) = c->r[6] != 0 ? c->r[5] + ARG(0) : c->r[5] - ARG(0);
            *W(c->r[16] + 16) = ARG(0);
        } else {
            c->r[5] = ARG(0);
            ARG(0) = 5;
            c->r[6] = 1;
            *B(c->r[16] + 7) = 5;
            *B(c->r[16] + 73) = 1;
            *W(c->r[16] + 96) = 0;
            *W(c->r[16] + 104) = 0;
            ARG(0) = 0xA0000;
            c->r[6] = 0xFFFFA000u;
            *W(c->r[16] + 100) = 0xA0000;
            *W(c->r[16] + 108) = 0xFFFFA000u;
            ARG(0) = (uint32_t)S16(c->r[16] + 18);
            ARG(0) += c->r[5] != 0 ? 0x18u : 0xFFFFFFE8u;
            *H(c->r[16] + 18) = (uint16_t)ARG(0);
        }
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 76);
    c->r[5] = 0x092E0000u;
    if (ARG(0) != 0) {
        ARG(0) = 0x32;
        c->r[5] = 0x092E1228u;
        *B(c->r[5] + 35) = 0x32;
        *B(c->r[16] + 76) = 0;
    }
    frame_s0_out_tails468(c);
}

SFA_FUNC(08903414, start_slide_1578_or_469c) {
    static const uint32_t b[5] = { 0x08903474u, 0x0890347Cu, 0x08903490u, 0x089034ACu, 0x089034D4u };
    start_slide_or_469c_at(c, 0x08A51578u, b);
}

/* (fighter): 0x08913018; falling (+100 negative) to below its floor (+132), +7 one up, y on the floor,
 * +73 cleared, the round's byte at 0x092E124B = 0x40, 0x0886B68C (fighter, 0x5E), 0x0886E3CC (fighter,
 * 0xA, 0x14) and (its opponent (+92), 0xA, 0x14) and 0x088616EC (fighter, 4); else 0x08861848 (s0, s1
 * kept, 0x20 frame). */
SFA_FUNC(08912E10, after_3018_land_b68c_5e_e3cc) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 92); f_08913018(c);
    ARG(0) = *W(c->r[16] + 100);
    c->r[5] = 0x80000000u;
    ARG(0) &= c->r[5];
    if (ARG(0) == 0) { ARG(0) = c->r[16]; f_08861848(c); tail_s0_s1_tails468(c); return; }
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (int32_t)c->r[5] < (int32_t)ARG(0);
    if (c->r[5] == 0) { ARG(0) = c->r[16]; f_08861848(c); tail_s0_s1_tails468(c); return; }
    c->r[5] = *B(c->r[16] + 7);
    ARG(0) <<= 16;
    c->r[5] += 1;
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    *W(c->r[16] + 20) = ARG(0);
    c->r[5] = 0x092E1228u;
    *B(c->r[16] + 73) = 0;
    ARG(0) = 0x40;
    *B(c->r[5] + 35) = 0x40;
    ARG(0) = c->r[16];
    c->r[5] = 0x5E; f_0886B68C(c);
    ARG(0) = c->r[16];
    c->r[5] = 0xA;
    c->r[6] = 0x14; f_0886E3CC(c);
    ARG(0) = c->r[17];
    c->r[5] = 0xA;
    c->r[6] = 0x14; f_0886E3CC(c);
    ARG(0) = c->r[16];
    c->r[5] = 4; f_088616EC(c);
    tail_s0_s1_tails468(c);
}

/* (fighter): 0x08861848; at +77 = 1 +77 cleared and +656 = 0x1F; at +77 = 2 +7 one up, +77 and +82
 * cleared, in the air (+73 = 1) 0x20 above its floor and +656 cleared; then while +83 counts down to
 * zero, at zero the round's byte at 0x092E1233 gets the bit for its +337 (s0 kept, 0x20 frame). */
SFA_FUNC(0891FF3C, after_1848_by_77_count_83_flag) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); f_08861848(c);
    c->r[6] = (uint32_t)S8(c->r[16] + 77);
    c->r[5] = 1;
    ARG(0) = c->r[16] + 0x52;
    if (c->r[6] == c->r[5]) {
        c->r[6] = 0x1F;
        *B(c->r[16] + 77) = 0;
        *B(c->r[16] + 656) = 0x1F;
    }
    c->r[6] = (uint32_t)S8(c->r[16] + 77);
    c->r[7] = 2;
    if (c->r[6] == c->r[7]) {
        c->r[6] = *B(c->r[16] + 7);
        *B(c->r[16] + 77) = 0;
        c->r[6] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[6];
        *B(ARG(0)) = 0;
        c->r[6] = (uint32_t)S16(c->r[16] + 132);
        *B(c->r[16] + 73) = 1;
        c->r[6] += 0x20;
        *H(c->r[16] + 22) = (uint16_t)c->r[6];
        *B(c->r[16] + 656) = 0;
    }
    c->r[6] = *B(ARG(0) + 1);
    c->r[6] = (uint32_t)((int32_t)(c->r[6] << 24) >> 24);
    ARG(0) += 1;
    if (c->r[6] != 0) {
        c->r[6] = (uint32_t)S8(ARG(0)) - 1;
        c->r[7] = c->r[6] << 24;
        *B(ARG(0)) = (uint8_t)c->r[6];
        ARG(0) = (uint32_t)((int32_t)c->r[7] >> 24);
        int left = ARG(0) != 0;
        c->r[6] = 0x092E0000u;
        if (!left) {
            ARG(0) = (uint32_t)S8(c->r[16] + 337);
            c->r[6] = 0x092E1228u;
            c->r[7] = (uint32_t)S8(c->r[6] + 11);
            ARG(0) = c->r[5] << (ARG(0) & 31);
            ARG(0) = c->r[7] | ARG(0);
            *B(c->r[6] + 11) = (uint8_t)ARG(0);
        }
    }
    frame_s0_out_tails468(c);
}

/* (fighter): +656 cleared, +7 one up, 0x0886D468, 0x088370D8, +644 = 2, +654 = -1, +502 and +671 = 1,
 * +123, +104, +100, +108, +935, +936 and +237 cleared, 0x0887D144, and +96 a sixteenth of the way (in
 * the high half) to 0x08821330's answer's x (+0x1C0 facing left), then 0x088616EC (fighter, 0x31) (s0
 * kept, 0x20 frame). */
SFA_FUNC(089221DC, dash_to_1330_16ec_31) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    *B(c->r[16] + 656) = 0;
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; f_0886D468(c);
    ARG(0) = c->r[16]; f_088370D8(c);
    ARG(0) = 2;
    c->r[5] = 0xFFFFFFFFu;
    *B(c->r[16] + 644) = 2;
    ARG(0) = 1;
    *B(c->r[16] + 654) = 0xFF;
    *B(c->r[16] + 502) = 1;
    *B(c->r[16] + 671) = 1;
    *B(c->r[16] + 123) = 0;
    *W(c->r[16] + 104) = 0;
    *W(c->r[16] + 100) = 0;
    *W(c->r[16] + 108) = 0;
    ARG(0) = c->r[16] + 0x3A0;
    *B(ARG(0) + 7) = 0;
    *B(ARG(0) + 8) = 0;
    *B(c->r[16] + 237) = 0;
    ARG(0) = c->r[16]; f_0887D144(c);
    ARG(0) = c->r[16]; f_08821330(c);
    *W(c->r[29] + 16) = 0;
    ARG(0) = (uint32_t)S16(c->r[2] + 18);
    c->r[5] = (uint32_t)S16(c->r[16] + 18);
    c->r[6] = *B(c->r[16] + 11);
    ARG(0) -= c->r[5];
    *H(c->r[29] + 18) = (uint16_t)ARG(0);
    if (c->r[6] == 0) {
        ARG(0) = (uint32_t)S16(c->r[29] + 18) + 0x1C0;
        *H(c->r[29] + 18) = (uint16_t)ARG(0);
    }
    c->r[5] = *W(c->r[29] + 16);
    ARG(0) = c->r[16];
    c->r[5] = (uint32_t)((int32_t)c->r[5] >> 4);
    *W(c->r[16] + 96) = c->r[5];
    c->r[5] = 0x31; f_088616EC(c);
    c->r[16] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): once bit 7 of its +75 is set, step 1, 0, 3, 1 (+4..+7), in the air (+73 = 1), +696 and +262
 * cleared, +108 = -0x5A00 and with bit 7 of +78 set +100 0x74000, +96 0x78000 and +104 -0x500 and
 * 0x088616EC (fighter, 0xB), else +100 0x70000, +96 -0x78000, +104 0x500 and (fighter, 0xA), +96 and +104
 * turned round facing right; until then 0x08861848 (0x20 frame). */
SFA_FUNC(0893682C, by_75_leap_by_78_16ec_b_a) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    int wait = (int32_t)ARG(1) >= 0;
    ARG(1) = 1;
    if (wait) { f_08861848(c); frame_out_tails468(c); return; }
    *B(ARG(0) + 4) = 1;
    ARG(2) = 3;
    *B(ARG(0) + 5) = 0;
    *B(ARG(0) + 6) = 3;
    ARG(2) = 1;
    *B(ARG(0) + 7) = 1;
    *B(ARG(0) + 73) = 1;
    *B(ARG(0) + 696) = 0;
    ARG(2) = (uint32_t)S8(ARG(0) + 78);
    *B(ARG(0) + 262) = 0;
    ARG(1) = 0xFFFFA600u;
    if ((int32_t)ARG(2) < 0) {
        ARG(2) = 0x74000;
        *W(ARG(0) + 100) = 0x74000;
        *W(ARG(0) + 108) = 0xFFFFA600u;
        ARG(3) = 0x78000;
        ARG(2) = 0xFFFFFB00u;
        ARG(1) = 0xB;
    } else {
        ARG(2) = 0x70000;
        *W(ARG(0) + 100) = 0x70000;
        *W(ARG(0) + 108) = 0xFFFFA600u;
        ARG(3) = 0xFFF88000u;
        ARG(2) = 0x500;
        ARG(1) = 0xA;
    }
    c->r[8] = *B(ARG(0) + 11);
    if (c->r[8] != 0) {
        ARG(3) = 0 - ARG(3);
        ARG(2) = 0 - ARG(2);
    }
    *W(ARG(0) + 96) = ARG(3);
    *W(ARG(0) + 104) = ARG(2); f_088616EC(c);
    frame_out_tails468(c);
}

/* (fighter): with its +77 clear, x (+16) 0x30000 its way and 0x08861848; then with bit 7 of +77 set +7
 * one up, in the air (+73 = 1), +108 = -0x8000, +104 cleared and +96, +100 the pair for +194 at
 * 0x08A90238 (+96 turned round facing left); else 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(08976EE8, walk_by_77_leap_0238) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        c->r[5] = *W(c->r[16] + 16);
        c->r[6] = *B(c->r[16] + 11);
        ARG(0) = c->r[6] != 0 ? 0x30000u : 0xFFFD0000u;
        ARG(0) = c->r[5] + ARG(0);
        *W(c->r[16] + 16) = ARG(0);
        ARG(0) = c->r[16]; f_08861848(c);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77) & 0x80;
    if (ARG(0) == 0) { ARG(0) = c->r[16]; f_08861848(c); frame_s0_out_tails468(c); return; }
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = 1;
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    *B(c->r[16] + 73) = 1;
    c->r[6] = 0xFFFF8000u;
    ARG(0) <<= 3;
    c->r[5] = 0x08A90238u;
    *W(c->r[16] + 108) = 0xFFFF8000u;
    *W(c->r[16] + 104) = 0;
    ARG(0) += c->r[5];
    c->r[5] = *W(ARG(0));
    c->r[6] = *B(c->r[16] + 11);
    *W(c->r[16] + 96) = c->r[5];
    ARG(0) = *W(ARG(0) + 4);
    *W(c->r[16] + 100) = ARG(0);
    if (c->r[6] == 0) {
        ARG(0) = 0 - *W(c->r[16] + 96);
        *W(c->r[16] + 96) = ARG(0);
    }
    frame_s0_out_tails468(c);
}



void f_08821330(Cpu *c);
void f_08822EAC(Cpu *c);
void f_08837098(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08862004(Cpu *c);
void f_0886469C(Cpu *c);
void f_0886A6D4(Cpu *c);
void f_0886AAE8(Cpu *c);
void f_0886AC80(Cpu *c);
void f_0886AE04(Cpu *c);
void f_0886B68C(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_0886E294(Cpu *c);
void f_0886E3CC(Cpu *c);
void f_0887C614(Cpu *c);
void f_0887FD2C(Cpu *c);
void f_088D2E04(Cpu *c);
void f_088D31AC(Cpu *c);
void f_088D3EC0(Cpu *c);
void f_088D4144(Cpu *c);
void f_089049E4(Cpu *c);
void f_0891B994(Cpu *c);
void f_0891DD70(Cpu *c);
void f_0892B188(Cpu *c);
void f_08999370(Cpu *c);
void f_089B7590(Cpu *c);
void f_089B7598(Cpu *c);

static void frame_s0_out_tails469(Cpu *c) {
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* Two copies: the fighter (a0): 0x08861848 while +77 is clear, then its step; above the floor +132
 * 0x0886DDCC only; on it y set to the floor and, with +77 set, the bounce: +7 one up, speed (0x20000, 0)
 * with up 0x80000 and -0x6000 pull, the shake +35 of 0x092E1228 = 0x30, 0x0886B68C (fighter, 0x53),
 * 0x0886DDCC and 0x0886E3CC (9, 8) for it and its opponent (+92); else 0x0886DDCC (s0 kept, 0x20
 * frame). */
static void land_bounce_at(Cpu *c, void (*step)(Cpu *), const uint32_t *b) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(1) == 0) { ARG(0) = c->r[16]; c->r[31] = b[0]; f_08861848(c); }
    ARG(0) = c->r[16]; c->r[31] = b[1]; step(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    ARG(1) = (uint32_t)S16(c->r[16] + 22);
    ARG(1) = (int32_t)ARG(0) < (int32_t)ARG(1);
    ARG(0) <<= 16;
    if (ARG(1) != 0) {
        ARG(0) = c->r[16]; c->r[31] = b[2]; f_0886DDCC(c);
        frame_s0_out_tails469(c);
        return;
    }
    ARG(1) = (uint32_t)S8(c->r[16] + 77);
    *W(c->r[16] + 20) = ARG(0);
    if (ARG(1) == 0) {
        ARG(0) = c->r[16]; c->r[31] = b[3]; f_0886DDCC(c);
        frame_s0_out_tails469(c);
        return;
    }
    *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
    *W(c->r[16] + 96) = 0x20000;
    *W(c->r[16] + 100) = 0x80000;
    *W(c->r[16] + 104) = 0;
    *W(c->r[16] + 108) = 0xFFFFA000u;
    *B(0x092E1228u + 35) = 0x30;
    ARG(0) = c->r[16];
    ARG(1) = 0x53; c->r[31] = b[4]; f_0886B68C(c);
    ARG(0) = c->r[16]; c->r[31] = b[5]; f_0886DDCC(c);
    ARG(0) = c->r[16];
    ARG(1) = 9;
    ARG(2) = 8; c->r[31] = b[6]; f_0886E3CC(c);
    ARG(0) = *W(c->r[16] + 92);
    ARG(1) = 9;
    ARG(2) = 8; c->r[31] = b[7]; f_0886E3CC(c);
    frame_s0_out_tails469(c);
}

/* Two copies: the fighter (a0): 0x0886469C when 0x08862004 holds; until bit 7 of +75 is set
 * 0x08861848; then the special 0x0886AE04 (fighter, n), failing with +7 one up (and +82 cleared when
 * asked) and the fail move; else it faces (+11) away from the 0x08821330 object when beyond its x + 0xC0
 * (with +373 set), or by bits 0..1 of +362 (bit 1 clear faces right), +7 = 3 and the move (s0 kept, 0x20
 * frame). */
static void special_ae04_face_at(Cpu *c, uint32_t n, uint32_t fail, int clear82, uint32_t move,
                                 const uint32_t *b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[31] = b[0]; f_08862004(c);
    if (c->r[2] != 0) {
        ARG(0) = c->r[16]; c->r[31] = b[1]; f_0886469C(c);
        frame_s0_out_tails469(c);
        return;
    }
    int go = S8(c->r[16] + 75) < 0;
    ARG(0) = c->r[16];
    if (!go) { c->r[31] = b[2]; f_08861848(c); frame_s0_out_tails469(c); return; }
    ARG(1) = n; c->r[31] = b[3]; f_0886AE04(c);
    if (c->r[2] == 0) {
        if (clear82) *H(c->r[16] + 82) = 0;
        ARG(1) = *B(c->r[16] + 7) + 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(1);
        ARG(0) = c->r[16];
        ARG(1) = fail; c->r[31] = b[4]; f_088616EC(c);
        frame_s0_out_tails469(c);
        return;
    }
    if (S8(c->r[16] + 373) != 0) {
        ARG(0) = c->r[16]; c->r[31] = b[5]; f_08821330(c);
        if (!clear82) *B(c->r[16] + 11) = 0;
        ARG(1) = (uint32_t)S16(c->r[16] + 18);
        int beyond = (int32_t)((uint32_t)S16(c->r[2] + 18) + 0xC0) < (int32_t)ARG(1);
        *B(c->r[16] + 11) = beyond ? 1 : 0;
    } else {
        ARG(0) = *H(c->r[16] + 362);
        ARG(1) = ARG(0) & 3;
        if (ARG(1) != 0) *B(c->r[16] + 11) = (ARG(0) & 2) == 0 ? 1 : 0;
    }
    *B(c->r[16] + 7) = 3;
    ARG(0) = c->r[16];
    ARG(1) = move; c->r[31] = b[6]; f_088616EC(c);
    frame_s0_out_tails469(c);
}

/* (fighter): 0x0891B994 and 0x0891DD70; once falling (+100 negative) +7 = 7, +104 and +96 cleared and
 * 0x088616EC (fighter, 0xB); while rising, with its opponent (+92) in the air (+73) and its +702 clear,
 * when 0x0886AC80 (fighter, 0x3B) answers +7 one up, +828 = -1, +82 = 4, +96 0x80000 its way and
 * 0x088616EC (fighter, 9); otherwise 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(0891A4A8, b994_dd70_fall_or_catch_ac80) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); f_0891B994(c);
    ARG(0) = c->r[16]; f_0891DD70(c);
    ARG(0) = *W(c->r[16] + 100);
    c->r[5] = *W(c->r[16] + 92);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = 7;
        *B(c->r[16] + 7) = 7;
        *W(c->r[16] + 104) = 0;
        *W(c->r[16] + 96) = 0;
        ARG(0) = c->r[16];
        c->r[5] = 0xB; f_088616EC(c);
        frame_s0_out_tails469(c);
        return;
    }
    int got = 0;
    if (ARG(0) != 0) {
        ARG(0) = (uint32_t)S8(c->r[5] + 702);
        if (ARG(0) == 0) {
            ARG(0) = (uint32_t)S8(c->r[5] + 73);
            int air = ARG(0) != 0;
            ARG(0) = c->r[16];
            if (air) {
                c->r[5] = 0x3B; f_0886AC80(c);
                got = c->r[2] != 0;
            }
        }
    }
    if (!got) { ARG(0) = c->r[16]; f_08861848(c); frame_s0_out_tails469(c); return; }
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = 0xFF;
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = c->r[16] + 0x334;
    *B(ARG(0) + 8) = 0xFF;
    ARG(0) = 4;
    c->r[5] = *W(c->r[16] + 96);
    *H(c->r[16] + 82) = 4;
    ARG(0) = (int32_t)c->r[5] >= 0 ? 0x80000u : 0xFFF80000u;
    *W(c->r[16] + 96) = ARG(0);
    ARG(0) = c->r[16];
    c->r[5] = 9; f_088616EC(c);
    frame_s0_out_tails469(c);
}

/* (fighter): 0x08861848 until bit 7 of its +75 is set; then when 0x0886A6D4 (fighter, 5) answers, +7
 * one up, it faces left (+11 cleared), turning right when (with +373 set) it is short of 0xC0 right of
 * 0x08821330's answer, or (with +373 clear and bits 0..1 of +364 set) bit 1 is clear, and 0x088616EC
 * (fighter, 6); else +7 = 5 and 0x088616EC (fighter, 1) (s0 kept, 0x20 frame). */
SFA_FUNC(089327AC, by_75_a6d4_5_face_364_16ec_6) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] >= 0) { ARG(0) = c->r[16]; f_08861848(c); frame_s0_out_tails469(c); return; }
    ARG(0) = c->r[16];
    c->r[5] = 5; f_0886A6D4(c);
    int got = c->r[2] != 0;
    ARG(0) = 5;
    if (!got) {
        *B(c->r[16] + 7) = 5;
        ARG(0) = c->r[16];
        c->r[5] = 1; f_088616EC(c);
        frame_s0_out_tails469(c);
        return;
    }
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = (uint32_t)S8(c->r[16] + 373);
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 11) = 0;
    if (c->r[5] != 0) {
        ARG(0) = c->r[16]; f_08821330(c);
        ARG(0) = (uint32_t)S16(c->r[2] + 18);
        c->r[5] = (uint32_t)S16(c->r[16] + 18);
        ARG(0) += 0xC0;
        ARG(0) = (int32_t)c->r[5] < (int32_t)ARG(0);
        int turn = ARG(0) != 0;
        ARG(0) = c->r[16];
        if (turn) {
            ARG(0) = *B(c->r[16] + 11) ^ 1;
            *B(c->r[16] + 11) = (uint8_t)ARG(0);
            ARG(0) = c->r[16];
        }
    } else {
        ARG(0) = *H(c->r[16] + 364);
        c->r[5] = ARG(0) & 3;
        ARG(0) &= 2;
        if (c->r[5] != 0) {
            int set = ARG(0) != 0;
            ARG(0) = c->r[16];
            if (!set) {
                ARG(0) = *B(c->r[16] + 11) ^ 1;
                *B(c->r[16] + 11) = (uint8_t)ARG(0);
            }
        }
        ARG(0) = c->r[16];
    }
    c->r[5] = 6; f_088616EC(c);
    frame_s0_out_tails469(c);
}

/* (fighter): 0x08861848; once bit 7 of its +75 is set +7 one up, +77 and +237 cleared, 0x0886E294, +573
 * the half's low byte at 0x08A7081C for its answer (for +194 with +81 clear) and 0x088616EC (fighter,
 * 0x3F); else unless its +77 is 2, +77 = 2, +237 = 1 with +81 set (else -1) and 0x0887FD2C (fighter,
 * -0x57, 0x31) (s0 kept, 0x20 frame). */
SFA_FUNC(08936970, after_1848_e294_573_or_fd2c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 77) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 237) = 0;
        ARG(0) = c->r[16]; f_0886E294(c);
        ARG(0) = c->r[2] << 16;
        c->r[5] = (uint32_t)S8(c->r[16] + 81);
        ARG(0) = (uint32_t)((int32_t)ARG(0) >> 16);
        if (c->r[5] == 0) ARG(0) = (uint32_t)S8(c->r[16] + 194);
        c->r[5] = 0x08A7081Cu;
        ARG(0) = ARG(0) + ARG(0) + c->r[5];
        c->r[5] = *H(ARG(0));
        ARG(0) = c->r[16];
        *B(c->r[16] + 573) = (uint8_t)c->r[5];
        c->r[5] = 0x3F; f_088616EC(c);
        frame_s0_out_tails469(c);
        return;
    }
    c->r[5] = (uint32_t)S8(c->r[16] + 77);
    ARG(0) = 2;
    if (c->r[5] == ARG(0)) { frame_s0_out_tails469(c); return; }
    c->r[5] = (uint32_t)S8(c->r[16] + 81);
    *B(c->r[16] + 77) = 2;
    ARG(0) = c->r[5] != 0 ? 1u : 0xFFFFFFFFu;
    *B(c->r[16] + 237) = (uint8_t)ARG(0);
    ARG(0) = c->r[16];
    c->r[5] = 0xFFFFFFA9u;
    c->r[6] = 0x31; f_0887FD2C(c);
    frame_s0_out_tails469(c);
}

/* (fighter): 0x089B7590 at its first step (+7 clear); then +696 = 1 with its +192 set (else cleared) and
 * the handler for +7 from the list at 0x08AA7050 / 0x08AA7058 (+192 set, by +193) or 0x08AA7040 /
 * 0x08AA7048, then 0x089B7598 (s0 kept, 0x20 frame). */
SFA_FUNC(089B4B88, handler_by_192_193_7040) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) == 0) {
        ARG(0) = c->r[16]; f_089B7590(c);
        ARG(0) = *B(c->r[16] + 7);
    }
    c->r[6] = (uint32_t)S8(c->r[16] + 192);
    c->r[5] = (uint32_t)S8(c->r[16] + 193);
    ARG(0) <<= 2;
    uint32_t list, ra;
    if (c->r[6] != 0) {
        c->r[6] = 1;
        *B(c->r[16] + 696) = 1;
        if (c->r[5] != 0) { list = 0x08AA7058u; ra = 0x089B4C4Cu; }
        else { list = 0x08AA7050u; ra = 0x089B4C2Cu; }
    } else {
        *B(c->r[16] + 696) = 0;
        if (c->r[5] != 0) { list = 0x08AA7048u; ra = 0x089B4C00u; }
        else { list = 0x08AA7040u; ra = 0x089B4BE0u; }
    }
    c->r[5] = *W(ARG(0) + list);
    ARG(0) = c->r[16]; c->r[31] = ra; rt_call_indirect(c, c->r[5]);
    ARG(0) = c->r[16]; f_089B7598(c);
    frame_s0_out_tails469(c);
}

/* (fighter): +82 one down; at zero +7 = 6, +104 = -0x4000 (0x4000 facing left) and 0x088616EC (fighter,
 * 0x41); until then 0x088D3EC0 and 0x088D31AC, and with bits 7..9 of its +760 set +7 one up, +82 = 0x18,
 * +96 0x80000 its way and 0x088616EC (fighter, +194 + 0x2B) (s0 kept, 0x20 frame). */
SFA_FUNC(089BC888, count_82_or_d3ec0_31ac_by_760) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S16(ARG(0) + 82) - 1;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[6] = c->r[5] << 16;
    *H(ARG(0) + 82) = (uint16_t)c->r[5];
    ARG(0) = (uint32_t)((int32_t)c->r[6] >> 16);
    *W(c->r[29] + 20) = c->r[31];
    int left = ARG(0) != 0;
    ARG(0) = 6;
    if (!left) {
        *B(c->r[16] + 7) = 6;
        c->r[5] = 0xFFFFC000u;
        ARG(0) = *B(c->r[16] + 11);
        *W(c->r[16] + 104) = 0xFFFFC000u;
        if (ARG(0) == 0) {
            ARG(0) = 0 - *W(c->r[16] + 104);
            *W(c->r[16] + 104) = ARG(0);
        }
        ARG(0) = c->r[16];
        c->r[5] = 0x41; f_088616EC(c);
        frame_s0_out_tails469(c);
        return;
    }
    ARG(0) = c->r[16]; f_088D3EC0(c);
    ARG(0) = c->r[16]; f_088D31AC(c);
    ARG(0) = *H(c->r[16] + 760) & 0x380;
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 0x18;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *H(c->r[16] + 82) = 0x18;
        ARG(0) = 0x80000;
        c->r[5] = *B(c->r[16] + 11);
        *W(c->r[16] + 96) = 0x80000;
        if (c->r[5] == 0) {
            ARG(0) = 0 - *W(c->r[16] + 96);
            *W(c->r[16] + 96) = ARG(0);
        }
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        ARG(0) = c->r[16];
        c->r[5] += 0x2B; f_088616EC(c);
    }
    frame_s0_out_tails469(c);
}

/* (fighter): +7 = 1, 0x0892B188, +262 = 1, 0x0886CA2C (fighter, 6) and 0x08837098; then speed +100 and
 * +108 from the side's (+194) row of 0x08A6BB44 and its first two words added to +96 and +104, both
 * turned when +78 is negative (with +96 halved first) and again when facing left; then 0x088616EC
 * (fighter, +194 + 0x27) (s0 kept, 0x20 frame). */
SFA_FUNC(0892CB6C, start_by_bb44_row_27) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *B(c->r[16] + 7) = 1;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; f_0892B188(c);
    *B(c->r[16] + 262) = 1;
    ARG(0) = c->r[16];
    c->r[5] = 6; f_0886CA2C(c);
    ARG(0) = c->r[16]; f_08837098(c);
    c->r[7] = (uint32_t)S8(c->r[16] + 194);
    uint32_t row = (c->r[7] << 4) + 0x08A6BB44u;
    *W(c->r[16] + 100) = *W(row + 8);
    c->r[5] = *W(row + 12);
    c->r[8] = (uint32_t)S8(c->r[16] + 78);
    *W(c->r[16] + 108) = c->r[5];
    c->r[6] = *W(row);
    c->r[5] = *W(row + 4);
    ARG(0) = *W(c->r[16] + 96);
    if ((int32_t)c->r[8] < 0) {
        ARG(0) = (uint32_t)((int32_t)ARG(0) >> 1);
        *W(c->r[16] + 96) = ARG(0);
        c->r[6] = 0 - c->r[6];
        c->r[5] = 0 - c->r[5];
    }
    if (*B(c->r[16] + 11) == 0) {
        c->r[6] = 0 - c->r[6];
        c->r[5] = 0 - c->r[5];
    }
    c->r[8] = *W(c->r[16] + 104);
    ARG(0) += c->r[6];
    *W(c->r[16] + 96) = ARG(0);
    ARG(0) = c->r[8] + c->r[5];
    c->r[5] = (c->r[7] + 0x27) & 0xFFFF;
    *W(c->r[16] + 104) = ARG(0);
    ARG(0) = c->r[16]; f_088616EC(c);
    frame_s0_out_tails469(c);
}

/* (fighter): at +77 = 1 a new object 0x08822EAC (0x3B, 0) owned by it (+88) at y 0xF0 with +9 and +14
 * cleared, its x (+18), +78 and look (+3) from the entry for the low bits of +76 at 0x08A70694, +337
 * (+86) and +164, and +77 cleared; at +77 = 2 it is cleared and +656 = 0x16; then 0x08861848 (s0 kept,
 * 0x20 frame). */
SFA_FUNC(08933F10, spawn_3b_by_77_1848) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    c->r[6] = 1;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == c->r[6]) {
        ARG(0) = 0x3B;
        c->r[5] = 0; f_08822EAC(c);
        ARG(0) = c->r[2];
        if (ARG(0) != 0) {
            *B(ARG(0) + 9) = 0;
            *B(ARG(0) + 14) = 0;
            *H(ARG(0) + 22) = 0xF0;
            *W(ARG(0) + 88) = c->r[16];
            c->r[5] = (((uint32_t)S8(c->r[16] + 76) & 0xF) << 2) + 0x08A70694u;
            c->r[6] = *H(c->r[5] + 2);
            c->r[5] = *H(c->r[5]);
            c->r[7] = (uint32_t)((int32_t)c->r[6] >> 8);
            *H(ARG(0) + 18) = (uint16_t)c->r[5];
            c->r[5] = c->r[6] & 0xFF;
            *B(ARG(0) + 78) = (uint8_t)c->r[7];
            *B(ARG(0) + 3) = (uint8_t)c->r[5];
            c->r[5] = (uint32_t)S8(c->r[16] + 337);
            *H(ARG(0) + 86) = (uint16_t)c->r[5];
            c->r[5] = *W(c->r[16] + 164);
            *W(ARG(0) + 164) = c->r[5];
            *B(c->r[16] + 77) = 0;
        }
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    c->r[5] = 2;
    int two = ARG(0) == c->r[5];
    ARG(0) = 0x16;
    if (two) {
        *B(c->r[16] + 77) = 0;
        *B(c->r[16] + 656) = 0x16;
    }
    ARG(0) = c->r[16]; f_08861848(c);
    frame_s0_out_tails469(c);
}

/* (fighter): the landing bounce with the step 0x08999370. */
SFA_FUNC(08998C08, land_bounce_9370) {
    static const uint32_t b[8] = { 0x08998C28u, 0x08998C30u, 0x08998C4Cu, 0x08998C68u,
                                   0x08998CB4u, 0x08998CBCu, 0x08998CCCu, 0x08998CDCu };
    land_bounce_at(c, f_08999370, b);
}

/* (fighter): at +77 = 1 (cleared) with +123 = 1 a target from 0x088D4144 with its +135 clear becomes the
 * opponent (+92, its +125 cleared), +7 one up, 0x0886AAE8 (fighter, it, +224 + 0x6C0), 0x088616EC
 * (fighter, 0x22), 0x0886DDCC and 0x088D2E04 (fighter, 9); with none +123 cleared, and else +7 = 6. At
 * +77 = 2 +77, +123 and +594 are cleared. Then 0x088D3EC0 (s0 kept, 0x20 frame). */
SFA_FUNC(089B66D8, grab_target_4144_or_6) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    c->r[5] = 1;
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) == c->r[5]) {
        ARG(0) = (uint32_t)S8(c->r[16] + 123);
        *B(c->r[16] + 77) = 0;
        int got = 0;
        if (ARG(0) == c->r[5]) {
            ARG(0) = c->r[16]; f_088D4144(c);
            ARG(0) = c->r[2];
            if (ARG(0) != 0) c->r[5] = (uint32_t)S8(ARG(0) + 135);
            if (ARG(0) != 0 && c->r[5] == 0) {
                got = 1;
                c->r[5] = *B(c->r[16] + 7);
                *W(c->r[16] + 92) = ARG(0);
                *B(c->r[16] + 7) = (uint8_t)(c->r[5] + 1);
                *B(ARG(0) + 125) = 0;
                c->r[5] = *W(c->r[16] + 92);
                c->r[6] = *W(c->r[16] + 224) + 0x6C0;
                ARG(0) = c->r[16]; f_0886AAE8(c);
                ARG(0) = c->r[16];
                c->r[5] = 0x22; f_088616EC(c);
                ARG(0) = c->r[16]; f_0886DDCC(c);
                ARG(0) = c->r[16];
                c->r[5] = 9; f_088D2E04(c);
            } else {
                *B(c->r[16] + 123) = 0;
            }
        }
        if (!got) *B(c->r[16] + 7) = 6;
        ARG(0) = (uint32_t)S8(c->r[16] + 77);
    }
    c->r[5] = 2;
    if (ARG(0) == c->r[5]) {
        *B(c->r[16] + 77) = 0;
        *B(c->r[16] + 123) = 0;
        *B(c->r[16] + 594) = 0;
    }
    ARG(0) = c->r[16]; f_088D3EC0(c);
    frame_s0_out_tails469(c);
}

/* (fighter): with 0x089049E4 negative and y at the floor +132 it lands: +7 = 9, turned (+11), y the
 * floor with +20 and +73 cleared, 0x0887C614 and 0x088616EC (fighter, 0x2C); else until bit 7 of +75 is
 * set 0x08861848, then the count +0x334 one down and at zero +7 one up and the move 0x2B, else the move
 * +194 * 2 + 0x26 (s0 kept, 0x20 frame). */
SFA_FUNC(0890319C, land_or_count_334) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); f_089049E4(c);
    if ((int32_t)c->r[2] < 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        if ((int32_t)ARG(0) >= (int32_t)c->r[5]) {
            c->r[5] = *B(c->r[16] + 11) ^ 1;
            c->r[6] = 9;
            *B(c->r[16] + 7) = 9;
            *B(c->r[16] + 11) = (uint8_t)c->r[5];
            c->r[5] = 0;
            *H(c->r[16] + 22) = (uint16_t)ARG(0);
            *B(c->r[16] + 73) = 0;
            *H(c->r[16] + 20) = 0;
            ARG(0) = c->r[16]; f_0887C614(c);
            ARG(0) = c->r[16];
            c->r[5] = 0x2C; f_088616EC(c);
            frame_s0_out_tails469(c);
            return;
        }
    }
    int done = S8(c->r[16] + 75) >= 0;
    ARG(0) = c->r[16] + 0x334;
    if (done) {
        ARG(0) = c->r[16]; f_08861848(c);
        frame_s0_out_tails469(c);
        return;
    }
    c->r[5] = *B(ARG(0)) - 1;
    *B(ARG(0)) = (uint8_t)c->r[5];
    ARG(0) = c->r[5] & 0xFF;
    if (ARG(0) != 0) {
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        ARG(0) = c->r[16];
        c->r[5] = ((c->r[5] << 1) + 0x26) & 0xFFFF; f_088616EC(c);
    } else {
        ARG(0) = c->r[16];
        *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
        c->r[5] = 0x2B; f_088616EC(c);
    }
    frame_s0_out_tails469(c);
}

/* (fighter): the special 0x52 (fail 0x32 with +82 cleared, else 0x33). */
SFA_FUNC(0890C8B8, special_52_face_33) {
    static const uint32_t b[7] = { 0x0890C8CCu, 0x0890C8DCu, 0x0890C8F4u, 0x0890C904u,
                                   0x0890C928u, 0x0890C940u, 0x0890C99Cu };
    special_ae04_face_at(c, 0x52, 0x32, 1, 0x33, b);
}



void f_08821330(Cpu *c);
void f_08821368(Cpu *c);
void f_08822D2C(Cpu *c);
void f_08837098(Cpu *c);
void f_0886163C(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08862004(Cpu *c);
void f_0886A6D4(Cpu *c);
void f_0886B68C(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_08921FD8(Cpu *c);
void f_089247DC(Cpu *c);

static void frame_out_tails470(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails470(Cpu *c) {
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails470(Cpu *c) {
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* Two copies: the fighter (a0): with +77 set and 0x0886A6D4 (fighter, n) holding it faces away from the 0x08821330
 * object when beyond its x + 0xC0 (as halves, with +373 set) or by bits 0..1 of +362, +240 = 0x3C, +7 =
 * 3 and the move 1; failing, +7 one up and 0x08861848, which also runs while +77 is clear (s0, s1 kept,
 * 0x20 frame). */
static void special_a6d4_face_1_at(Cpu *c, uint32_t n, const uint32_t *b) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    if (ARG(1) != 0) {
        ARG(0) = c->r[16];
        ARG(1) = n; c->r[31] = b[0]; f_0886A6D4(c);
        if (c->r[2] == 0) {
            ARG(0) = *B(c->r[16] + 7) + 1;
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
        } else {
            ARG(0) = (uint32_t)S8(c->r[16] + 373);
            if (ARG(0) != 0) {
                ARG(0) = c->r[16]; c->r[31] = b[1]; f_08821330(c);
                ARG(1) = (uint32_t)S16(c->r[16] + 18) & 0xFFFF;
                ARG(0) = ((uint32_t)S16(c->r[2] + 18) + 0xC0) & 0xFFFF;
                ARG(0) = (int32_t)ARG(0) < (int32_t)ARG(1);
                *B(c->r[16] + 11) = ARG(0) != 0 ? 1 : 0;
            } else {
                ARG(0) = *H(c->r[16] + 362);
                ARG(1) = ARG(0) & 3;
                ARG(0) &= 2;
                if (ARG(1) != 0) *B(c->r[16] + 11) = ARG(0) != 0 ? 0 : 1;
            }
            *H(c->r[16] + 240) = 0x3C;
            ARG(1) = 3;
            *B(c->r[16] + 7) = 3;
            ARG(0) = c->r[16];
            ARG(1) = 1; c->r[31] = b[2]; f_088616EC(c);
            tail_s0_s1_tails470(c);
            return;
        }
    }
    ARG(0) = c->r[16]; c->r[31] = b[3]; f_08861848(c);
    tail_s0_s1_tails470(c);
}

/* Two copies: the fighter (a0): +262 = 1 and 0x0886CA2C (fighter, +194 + 5) with 0x08837098; on the ground (+192 clear)
 * +7 = 1, +123 cleared, +78 = +194 * 3 and the move +78 + 0x1C; in the air +7 = 6, the up speed +100
 * raised by 0x8000 (0x20000 while not above 0x60000) and the move +194 * 2 + 0x25 (s0 kept, 0x20
 * frame). */
static void start_by_192_ground_air_at(Cpu *c, const uint32_t *b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    ARG(2) = (uint32_t)S8(c->r[16] + 192);
    ARG(0) = (uint32_t)S8(c->r[16] + 194) + 5;
    ARG(1) = 1;
    *W(c->r[29] + 20) = c->r[31];
    int air = ARG(2) != 0;
    ARG(2) = ARG(0);
    *B(c->r[16] + 7) = air ? 6 : 1;
    *B(c->r[16] + 262) = 1;
    ARG(0) = c->r[16];
    ARG(1) = ARG(2);
    if (!air) {
        c->r[31] = b[0]; f_0886CA2C(c);
        ARG(0) = c->r[16]; c->r[31] = b[1]; f_08837098(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 194);
        *B(c->r[16] + 123) = 0;
        ARG(1) = ARG(0) + ARG(0);
        ARG(0) += ARG(1);
        *B(c->r[16] + 78) = (uint8_t)ARG(0);
        ARG(1) = ((uint32_t)S8(c->r[16] + 78) + 0x1C) & 0xFFFF;
        ARG(0) = c->r[16]; c->r[31] = b[2]; f_088616EC(c);
        frame_s0_out_tails470(c);
        return;
    }
    c->r[31] = b[3]; f_0886CA2C(c);
    ARG(0) = c->r[16]; c->r[31] = b[4]; f_08837098(c);
    ARG(1) = *W(c->r[16] + 100);
    ARG(3) = (int32_t)0x60000 < (int32_t)ARG(1);
    ARG(2) = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = ARG(3) == 0 ? 0x20000 : 0x8000;
    ARG(0) += ARG(1);
    ARG(1) = ARG(2) << 1;
    *W(c->r[16] + 100) = ARG(0);
    ARG(1) = (ARG(1) + 0x25) & 0xFFFF;
    ARG(0) = c->r[16]; c->r[31] = b[5]; f_088616EC(c);
    frame_s0_out_tails470(c);
}

/* Two copies: the fighter (a0): while +77 is set 0x08861848; else, falling with +82 clear to within 0x10 of the floor
 * +132, +82 = -1 and the move 0x34; then with 0x08862004 holding it lands: +7 one up, +82 = 0x17, the
 * shake (+35 of 0x092E1228 = 0x18), y the floor (+20, +73 and +77 cleared), the move 0x35, 0x0886DDCC and
 * 0x0886B68C (fighter, 0x55); else 0x08861848 (s0 kept, 0x20 frame). */
static void fall_then_land_35_shake_at(Cpu *c, const uint32_t *b) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(1) != 0) {
        ARG(0) = c->r[16]; c->r[31] = b[0]; f_08861848(c);
        frame_s0_out_tails470(c);
        return;
    }
    if (S16(c->r[16] + 82) == 0 && (int32_t)*W(c->r[16] + 100) < 0) {
        ARG(1) = (uint32_t)S16(c->r[16] + 22);
        ARG(0) = (int32_t)((uint32_t)S16(c->r[16] + 132) + 0x10) < (int32_t)ARG(1);
        int far = ARG(0) != 0;
        ARG(0) = 0xFFFFFFFFu;
        if (!far) {
            *H(c->r[16] + 82) = 0xFFFF;
            ARG(0) = c->r[16];
            ARG(1) = 0x34; c->r[31] = b[1]; f_088616EC(c);
        }
    }
    ARG(0) = c->r[16]; c->r[31] = b[2]; f_08862004(c);
    if (c->r[2] == 0) {
        ARG(0) = c->r[16]; c->r[31] = b[3]; f_08861848(c);
        frame_s0_out_tails470(c);
        return;
    }
    *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
    *H(c->r[16] + 82) = 0x17;
    *B(0x092E1228u + 35) = 0x18;
    *H(c->r[16] + 22) = *H(c->r[16] + 132);
    *B(c->r[16] + 73) = 0;
    *H(c->r[16] + 20) = 0;
    *B(c->r[16] + 77) = 0;
    ARG(0) = c->r[16];
    ARG(1) = 0x35; c->r[31] = b[4]; f_088616EC(c);
    ARG(0) = c->r[16]; c->r[31] = b[5]; f_0886DDCC(c);
    ARG(0) = c->r[16];
    ARG(1) = 0x55; c->r[31] = b[6]; f_0886B68C(c);
    frame_s0_out_tails470(c);
}

/* (fighter): the special 0x5C, facing, then the move 1. */
SFA_FUNC(089B254C, special_5c_face_1) {
    static const uint32_t b[4] = { 0x089B2574u, 0x089B2590u, 0x089B25FCu, 0x089B2620u };
    special_a6d4_face_1_at(c, 0x5C, b);
}

/* (fighter): +656 cleared, 0x08861848 and x by +96; until bit 7 of +75 is set 0x08921FD8; then +7 one
 * up, +73 = 1, +82 = 0x60, +671 and +1 cleared, speed 0x90000 its way and a new object 0x08822D2C
 * (fighter, 0x23, 0) set up by 0x089247DC (fighter, it) with +112 = +194 * 2 + 4, +255 = 5 and +347 = 1
 * (s0..s2 kept, 0x20 frame). */
SFA_FUNC(089222A8, dash_spawn_23_47dc) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[31];
    *B(c->r[16] + 656) = 0;
    f_08861848(c);
    c->r[5] = *W(c->r[16] + 96);
    c->r[6] = (uint32_t)S8(c->r[16] + 75);
    ARG(0) = *W(c->r[16] + 16) + c->r[5];
    *W(c->r[16] + 16) = ARG(0);
    if ((int32_t)c->r[6] >= 0) {
        ARG(0) = c->r[16]; f_08921FD8(c);
    } else {
        *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
        c->r[18] = 1;
        *B(c->r[16] + 73) = 1;
        *H(c->r[16] + 82) = 0x60;
        *B(c->r[16] + 671) = 0;
        ARG(0) = *B(c->r[16] + 11);
        *B(c->r[16] + 1) = 0;
        *W(c->r[16] + 96) = ARG(0) != 0 ? 0x90000 : 0xFFF70000u;
        ARG(0) = c->r[16];
        c->r[5] = 0x23;
        c->r[6] = 0; f_08822D2C(c);
        c->r[17] = c->r[2];
        ARG(0) = c->r[16];
        if (c->r[17] != 0) {
            c->r[5] = c->r[17]; f_089247DC(c);
            ARG(0) = ((uint32_t)S8(c->r[16] + 194) << 1) + 4;
            c->r[5] = 5;
            *H(c->r[17] + 112) = (uint16_t)ARG(0);
            *B(c->r[17] + 255) = 5;
            *B(c->r[17] + 347) = (uint8_t)c->r[18];
        }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (fighter): +6 one up, +0x53 = 0x3C and the counter +692 one down (from a start out of the byte list
 * at 0x08A745E0 by the low bits of 0x08821368 when it is 0); +6 its byte at 0x08A745F6 and 0x0886163C
 * (fighter, its byte at 0x08A745F0) (s0..s2 kept, 0x20 frame). */
SFA_FUNC(089404A8, count_692_pick_45f0) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *B(c->r[16] + 6) = (uint8_t)(*B(c->r[16] + 6) + 1);
    c->r[5] = c->r[16] + 0x53;
    ARG(0) = 0x3C;
    *B(c->r[5]) = 0x3C;
    *W(c->r[29] + 24) = c->r[18];
    ARG(0) = (uint32_t)S8(c->r[16] + 692);
    c->r[18] = 0x08A745F6u;
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 28) = c->r[31];
    c->r[17] = 0x08A745F0u;
    if (ARG(0) == 0) {
        f_08821368(c);
        c->r[5] = 0x08A745E0u;
        ARG(0) = (uint32_t)S8((c->r[2] & 0xF) + c->r[5]) - 1;
    } else {
        ARG(0) -= 1;
    }
    *B(c->r[16] + 692) = (uint8_t)ARG(0);
    c->r[5] = (uint32_t)S8(c->r[16] + 692);
    ARG(0) = (uint32_t)S8(c->r[5] + c->r[18]);
    c->r[18] = c->r[5] + c->r[17];
    *B(c->r[16] + 6) = (uint8_t)ARG(0);
    c->r[5] = (uint32_t)S8(c->r[18]) & 0xFFFF;
    ARG(0) = c->r[16]; f_0886163C(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (fighter): with +77 set and 0x0886A6D4 (fighter, 0x27) holding it faces away from the 0x08821330
 * object when beyond its x + 0xC0 (as halves, with +373 set) or by bits 0..1 of +362, +73 = 1, +240 =
 * 0x78, +82 cleared, +7 = 3 and the move 0; failing, +7 one up and 0x08861848, which also runs while +77
 * is clear (s0 kept, 0x20 frame). */
SFA_FUNC(0896EEB8, special_27_face_0) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = c->r[16];
        c->r[5] = 0x27; f_0886A6D4(c);
        if (c->r[2] == 0) {
            *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
        } else {
            if (S8(c->r[16] + 373) != 0) {
                ARG(0) = c->r[16]; f_08821330(c);
                c->r[5] = (uint32_t)S16(c->r[16] + 18) & 0xFFFF;
                ARG(0) = ((uint32_t)S16(c->r[2] + 18) & 0xFFFF) + 0xC0;
                *B(c->r[16] + 11) = (int32_t)ARG(0) < (int32_t)c->r[5] ? 1 : 0;
            } else {
                ARG(0) = *H(c->r[16] + 362);
                c->r[5] = ARG(0) & 3;
                if (c->r[5] != 0) *B(c->r[16] + 11) = (ARG(0) & 2) == 0 ? 1 : 0;
            }
            *B(c->r[16] + 73) = 1;
            c->r[5] = 0x78;
            *H(c->r[16] + 240) = 0x78;
            *H(c->r[16] + 82) = 0;
            *B(c->r[16] + 7) = 3;
            ARG(0) = c->r[16];
            c->r[5] = 0; f_088616EC(c);
            frame_s0_out_tails470(c);
            return;
        }
    }
    ARG(0) = c->r[16]; f_08861848(c);
    frame_s0_out_tails470(c);
}

/* (fighter): the ground or air start. */
SFA_FUNC(08902C58, start_by_192_ground_air) {
    static const uint32_t b[6] = { 0x08902C98u, 0x08902CA0u, 0x08902CC8u, 0x08902CECu, 0x08902CF4u, 0x08902D2Cu };
    start_by_192_ground_air_at(c, b);
}

/* (fighter): until bit 7 of +75 is set it notes (with +123 set) its opponent's (+92) step +117 in
 * +0x33D unless that is 0xFF, then 0x08861848; then +7 one up, +73 = 1, up 0x88000 with -0x6000 pull and
 * the move 0x23, the side speed towards the opponent ((its x - ours) << 12) when +0x33D is set, else
 * (0xC0000, -0x8000) its way (0x20 frame). */
SFA_FUNC(0891A620, jump_at_opp_by_33d) {
    c->r[29] -= 0x20;
    ARG(2) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = *W(ARG(0) + 92);
    if ((int32_t)ARG(2) >= 0) {
        ARG(2) = (uint32_t)S8(ARG(0) + 123);
        if (ARG(2) != 0) {
            ARG(1) = *B(ARG(1) + 117);
            ARG(2) = 0xFF;
            int none = ARG(1) == ARG(2);
            ARG(1) = 0xFF;
            if (!none) {
                ARG(2) = ARG(0) + 0x334;
                *B(ARG(2) + 9) = 0xFF;
            }
        }
        f_08861848(c);
        frame_out_tails470(c);
        return;
    }
    *B(ARG(0) + 7) = (uint8_t)(*B(ARG(0) + 7) + 1);
    *B(ARG(0) + 73) = 1;
    *W(ARG(0) + 100) = 0x88000;
    ARG(3) = 0xFFFFA000u;
    *W(ARG(0) + 108) = 0xFFFFA000u;
    ARG(2) = *B(ARG(0) + 0x334 + 9);
    if (ARG(2) != 0) {
        ARG(1) = (uint32_t)S16(ARG(1) + 18);
        ARG(2) = (uint32_t)S16(ARG(0) + 18);
        *W(ARG(0) + 104) = 0;
        ARG(1) = (ARG(1) - ARG(2)) << 12;
        *W(ARG(0) + 96) = ARG(1);
    } else {
        *W(ARG(0) + 96) = 0xC0000;
        ARG(2) = 0xFFFF8000u;
        ARG(1) = *B(ARG(0) + 11);
        *W(ARG(0) + 104) = 0xFFFF8000u;
        if (ARG(1) == 0) {
            ARG(2) = *W(ARG(0) + 104);
            *W(ARG(0) + 96) = 0 - *W(ARG(0) + 96);
            ARG(1) = 0 - ARG(2);
            *W(ARG(0) + 104) = ARG(1);
        }
    }
    ARG(1) = 0x23; f_088616EC(c);
    frame_out_tails470(c);
}

/* (fighter): with no pause (+36 and +28 of 0x092E1228 clear) +6 one up, +0x53 = 0x3C and the move from
 * the halves at 0x08A66C84 by +78 (+692 - 1, or a pick from the byte list 0x08A66C74 by the low bits of
 * 0x08821368 when +692 is 0) by 0x0886163C; else 0x08861848 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(0891FD78, pick_78_move_6c84) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 0x092E1228u;
    c->r[5] = (uint32_t)S8(ARG(0) + 36);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    int paused = c->r[5] != 0;
    if (!paused) { ARG(0) = (uint32_t)S8(ARG(0) + 28); paused = ARG(0) != 0; }
    if (paused) {
        ARG(0) = c->r[16]; f_08861848(c);
        tail_s0_s1_tails470(c);
        return;
    }
    *B(c->r[16] + 6) = (uint8_t)(*B(c->r[16] + 6) + 1);
    c->r[5] = c->r[16] + 0x53;
    ARG(0) = 0x3C;
    *B(c->r[5]) = 0x3C;
    ARG(0) = (uint32_t)S8(c->r[16] + 692);
    c->r[17] = 0x08A66C84u;
    if (ARG(0) == 0) {
        f_08821368(c);
        c->r[5] = 0x08A66C74u;
        ARG(0) = (uint32_t)S8((c->r[2] & 0xF) + c->r[5]);
    } else {
        ARG(0) -= 1;
    }
    *B(c->r[16] + 78) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 78) * 2;
    c->r[17] = *H(ARG(0) + c->r[17]);
    ARG(0) = c->r[16];
    c->r[5] = c->r[17]; f_0886163C(c);
    tail_s0_s1_tails470(c);
}

/* (fighter): the fall and landing 0x35. */
SFA_FUNC(0890C9F8, fall_then_land_35_shake) {
    static const uint32_t b[7] = { 0x0890CA18u, 0x0890CA60u, 0x0890CA68u, 0x0890CA78u, 0x0890CAC8u, 0x0890CAD0u, 0x0890CADCu };
    fall_then_land_35_shake_at(c, b);
}



void f_08821330(Cpu *c);
void f_08821368(Cpu *c);
void f_08822EAC(Cpu *c);
void f_0886163C(Cpu *c);
void f_08861674(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08863114(Cpu *c);
void f_0886469C(Cpu *c);
void f_0886AE04(Cpu *c);
void f_0886B144(Cpu *c);
void f_0886B68C(Cpu *c);
void f_0886BB1C(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_0886DEC8(Cpu *c);
void f_0886E294(Cpu *c);
void f_0886E3CC(Cpu *c);
void f_0887C408(Cpu *c);
void f_0887FD2C(Cpu *c);
void f_088D3140(Cpu *c);
void f_088D3EC0(Cpu *c);
void f_0892EA9C(Cpu *c);
void f_0894CAF4(Cpu *c);
void f_0894CBCC(Cpu *c);

static void frame_out_tails471(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails471(Cpu *c) {
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails471(Cpu *c) {
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* Two copies: the fighter (a0): +7 one up, +11 = +697, +235 = 1, 0x08863114 and 0x0886CA2C (fighter, +194);
 * then the move +194 * 2 + base by 0x08861674, one more when +373 is set or +386 is not 1 and the side's half in the table is
 * below +508, else when bit 0 of +290 is clear, and 0x1E more with +430 set (s0, s1 kept, 0x20 frame). */
static void start_move_by_290_508_430_at(Cpu *c, uint32_t base, uint32_t table, const uint32_t *b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    ARG(1) = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
    *W(c->r[29] + 20) = c->r[17];
    *B(c->r[16] + 11) = (uint8_t)ARG(1);
    *B(c->r[16] + 235) = 1;
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = b[0]; f_08863114(c);
    ARG(1) = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; c->r[31] = b[1]; f_0886CA2C(c);
    ARG(1) = (uint32_t)S8(c->r[16] + 194);
    uint32_t move = ((ARG(1) << 1) + base) & 0xFFFF;
    int strong;
    if (S8(c->r[16] + 373) != 0 || (uint32_t)S8(c->r[16] + 386) != c->r[17]) {
        ARG(1) = *H(ARG(1) * 2 + table);
        ARG(2) = (uint32_t)S16(c->r[16] + 508) & 0xFFFF;
        strong = (int32_t)ARG(1) < (int32_t)ARG(2);
    } else {
        ARG(2) = 0x08A60000u;
        strong = (*H(c->r[16] + 290) & 1) == 0;
    }
    if (strong) move = (move + 1) & 0xFFFF;
    ARG(1) = (uint32_t)S8(c->r[16] + 430);
    if (ARG(1) != 0) move = (move + 0x1E) & 0xFFFF;
    ARG(1) = move;
    ARG(0) = c->r[16]; c->r[31] = b[2]; f_08861674(c);
    tail_s0_s1_tails471(c);
}

/* Two copies: the grab pose (fighter a0 holding its opponent +92 while that is grabbed, +135): the
 * offset (+0, +2) and flags (+4) of the hold entry for the step +8 of its +296 entry in the opponent's
 * +338 list of the +36 table of its +416 data; the held one (or, the other way, the fighter) placed at
 * the other's position plus the offset, the opponent's +261 = -1 for negative flags, and its facing +11
 * = ours with the low two flag bits. */
static void hold_by_entry_at(Cpu *c, int place_opp) {
    ARG(1) = (uint32_t)S8(ARG(0) + 135);
    ARG(2) = *W(ARG(0) + 92);
    if (ARG(1) == 0) return;
    ARG(1) = *W(ARG(0) + 296);
    ARG(3) = *W(ARG(0) + 416);
    ARG(1) = *B(ARG(1) + 8);
    c->r[8] = (uint32_t)S8(ARG(2) + 338) << 2;
    ARG(3) = *W(ARG(3) + 36);
    ARG(1) = (uint32_t)(int32_t)(int16_t)(ARG(1) << 2);
    ARG(3) = *W(ARG(3) + c->r[8]);
    ARG(1) += ARG(1);
    c->r[9] = ARG(3) + ARG(1);
    ARG(1) = c->r[9] + 2;
    c->r[8] = (uint32_t)S16(ARG(1));
    c->r[9] = (uint32_t)S16(c->r[9]);
    c->r[10] = *B(ARG(0) + 11);
    ARG(1) += 2;
    if (place_opp) {
        ARG(3) = (uint32_t)S16(ARG(0) + 18);
        ARG(3) = c->r[10] != 0 ? ARG(3) - c->r[9] : ARG(3) + c->r[9];
        *H(ARG(2) + 18) = (uint16_t)ARG(3);
        ARG(3) = (uint32_t)S16(ARG(0) + 22) + c->r[8];
        *H(ARG(2) + 22) = (uint16_t)ARG(3);
    } else {
        ARG(3) = (uint32_t)S16(ARG(2) + 18);
        ARG(3) = c->r[10] != 0 ? ARG(3) + c->r[9] : ARG(3) - c->r[9];
        *H(ARG(0) + 18) = (uint16_t)ARG(3);
        ARG(3) = (uint32_t)S16(ARG(2) + 22) + c->r[8];
        *H(ARG(0) + 22) = (uint16_t)ARG(3);
    }
    ARG(3) = (uint32_t)S16(ARG(1));
    int neg = (int32_t)ARG(3) < 0;
    ARG(3) = 0xFFFFFFFFu;
    *B(ARG(2) + 261) = neg ? 0xFF : 0;
    ARG(0) = *B(ARG(0) + 11);
    ARG(1) = (uint32_t)S16(ARG(1));
    ARG(3) = ARG(0) & 0xFF;
    ARG(0) = ARG(1) & 3;
    ARG(1) = (uint32_t)((int32_t)(ARG(3) << 16) >> 16);
    ARG(0) = ARG(1) ^ ARG(0);
    *B(ARG(2) + 11) = (uint8_t)ARG(0);
}

/* (fighter, target): 0x0887C408 (fighter, +337, 0x20D); the target's +630 and +632 from the side's
 * (+194) byte pair at 0x08A7910C; with the fighter's +828 clear the target gets +628 = 9, +629 and +639
 * = 0x3C and a new object 0x08822EAC (0x17, 0) for both (+92 the target, +88 the fighter, which sets
 * +828 = 1); else the target's +639 drops by 10 to no less than 9 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(0894AE00, mark_target_910c_spawn_17) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = ARG(0);
    c->r[16] = c->r[5];
    c->r[5] = (uint32_t)S8(c->r[17] + 337);
    *W(c->r[29] + 24) = c->r[31];
    c->r[6] = 0x20D; f_0887C408(c);
    *H(c->r[16] + 632) = 0;
    c->r[5] = 0x08A7910Cu;
    ARG(0) = ((uint32_t)S8(c->r[17] + 194) << 1) + c->r[5];
    *B(c->r[16] + 630) = *B(ARG(0));
    ARG(0) = ((uint32_t)S8(c->r[17] + 194) << 1) + c->r[5];
    ARG(0) = (uint32_t)S8(ARG(0) + 1);
    *H(c->r[16] + 632) = (uint16_t)ARG(0);
    ARG(0) = *W(c->r[17] + 828);
    int held = ARG(0) != 0;
    ARG(0) = 9;
    if (!held) {
        c->r[5] = 0x3C;
        *B(c->r[16] + 628) = 9;
        *B(c->r[16] + 629) = 0x3C;
        *B(c->r[16] + 639) = 0x3C;
        ARG(0) = 0x17;
        c->r[5] = 0; f_08822EAC(c);
        ARG(0) = c->r[2];
        if (ARG(0) != 0) {
            *W(ARG(0) + 92) = c->r[16];
            *W(ARG(0) + 88) = c->r[17];
            ARG(0) = 1;
            *W(c->r[17] + 828) = 1;
        }
    } else {
        ARG(0) = (uint32_t)S8(c->r[16] + 639) - 10;
        c->r[5] = ARG(0) << 24;
        *B(c->r[16] + 639) = (uint8_t)ARG(0);
        ARG(0) = (uint32_t)((int32_t)c->r[5] >> 24);
        ARG(0) = (int32_t)ARG(0) < 9;
        int low = ARG(0) != 0;
        ARG(0) = 9;
        if (low) *B(c->r[16] + 639) = 9;
    }
    tail_s0_s1_tails471(c);
}

/* (fighter): 0x08861848; with +77 clear +198 and +237 cleared, +7 one up and the row picked by
 * 0x0886E294 (or by the side +194 * 2 with +81 clear): +199 and +573 its two bytes at 0x08A791CC and the
 * speeds +96 / +104 (turned when facing left), +100 and +108 its four words at 0x08A791D4, with +824
 * cleared (s0 kept, 0x20 frame). */
SFA_FUNC(0894B898, launch_by_row_91d4) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) { frame_s0_out_tails471(c); return; }
    *B(c->r[16] + 198) = 0;
    *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
    *B(c->r[16] + 237) = 0;
    ARG(0) = c->r[16]; f_0886E294(c);
    c->r[6] = (uint32_t)S8(c->r[16] + 81);
    c->r[5] = 0x08A791D4u;
    ARG(0) = c->r[2];
    if (c->r[6] == 0) ARG(0) = (uint32_t)S8(c->r[16] + 194) << 1;
    c->r[6] = ARG(0) + 0x08A791CCu;
    c->r[7] = (uint32_t)S8(c->r[6]);
    ARG(0) <<= 1;
    *B(c->r[16] + 199) = (uint8_t)c->r[7];
    c->r[6] = (uint32_t)S8(c->r[6] + 1);
    ARG(0) <<= 2;
    *B(c->r[16] + 573) = (uint8_t)c->r[6];
    c->r[6] = *B(c->r[16] + 11);
    c->r[5] = ARG(0) + c->r[5];
    if (c->r[6] == 0) {
        *W(c->r[16] + 96) = 0 - *W(c->r[5]);
        ARG(0) = 0 - *W(c->r[5] + 4);
        *W(c->r[16] + 104) = ARG(0);
    } else {
        *W(c->r[16] + 96) = *W(c->r[5]);
        *W(c->r[16] + 104) = *W(c->r[5] + 4);
    }
    *W(c->r[16] + 100) = *W(c->r[5] + 8);
    ARG(0) = *W(c->r[5] + 12);
    *W(c->r[16] + 824) = 0;
    *W(c->r[16] + 108) = ARG(0);
    frame_s0_out_tails471(c);
}

/* (fighter): +82 counts down and at zero +7 one up, the up speed (no more than 0) run with its pull until
 * the height over the floor + 0x18 is used up, the side speed +96 the gap to the side's mark at
 * 0x08AB147C over those steps (0 when none), 0x0886163C (fighter, 0x37) and +82 = 0x18 (s0 kept, 0x20
 * frame). */
SFA_FUNC(089BF788, arc_to_mark_147c) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S16(ARG(0) + 82);
    *W(c->r[29] + 16) = c->r[16];
    ARG(1) -= 1;
    ARG(2) = ARG(1) << 16;
    *H(ARG(0) + 82) = (uint16_t)ARG(1);
    ARG(0) = (uint32_t)((int32_t)ARG(2) >> 16);
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) != 0) { frame_s0_out_tails471(c); return; }
    *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
    ARG(1) = (uint32_t)S16(c->r[16] + 132);
    ARG(3) = *W(c->r[16] + 20);
    ARG(0) = (ARG(1) - 0x18) << 16;
    ARG(1) = *W(c->r[16] + 100);
    ARG(3) -= ARG(0);
    if ((int32_t)ARG(1) > 0) *W(c->r[16] + 100) = 0;
    ARG(1) = *W(c->r[16] + 100);
    ARG(2) = 0;
    ARG(0) = *W(c->r[16] + 108);
    while ((int32_t)ARG(3) > 0) {
        int done = (int32_t)ARG(0) >= 0;
        ARG(3) += ARG(1);
        if (done) break;
        ARG(1) += ARG(0);
        ARG(2) += 1;
    }
    if (ARG(2) == 0) {
        *W(c->r[16] + 96) = 0;
    } else {
        ARG(0) = *W(((uint32_t)S8(c->r[16] + 337) << 2) + 0x08AB147Cu);
        ARG(1) = *W(c->r[16] + 16);
        ARG(0) -= ARG(1);
        DIV(c, ARG(0), ARG(2));
        ARG(0) = c->lo;
        *W(c->r[16] + 96) = ARG(0);
    }
    ARG(0) = c->r[16];
    ARG(1) = 0x37; f_0886163C(c);
    ARG(0) = 0x18;
    *H(c->r[16] + 82) = 0x18;
    frame_s0_out_tails471(c);
}

/* (fighter): with bit 7 of +75 set 0x0886469C; with +123 clear 0x08861848; else +123 cleared and +82 one
 * up, and at 2 with +386 = -1, +373 clear and bit 3 of +752 the jump (+7 one up, +73 = 1, 0x20000 its way,
 * up 0x80000 with -0xC000 pull) and the move 0x20 by 0x08861674; else 0x08861848 (0x20 frame). */
SFA_FUNC(089147F4, count_82_then_jump_20) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) &= 0x80;
    if (ARG(1) != 0) { f_0886469C(c); frame_out_tails471(c); return; }
    ARG(1) = (uint32_t)S8(ARG(0) + 123);
    if (ARG(1) == 0) { f_08861848(c); frame_out_tails471(c); return; }
    ARG(1) = (uint32_t)S16(ARG(0) + 82);
    *B(ARG(0) + 123) = 0;
    ARG(1) += 1;
    ARG(2) = ARG(1) << 16;
    *H(ARG(0) + 82) = (uint16_t)ARG(1);
    ARG(1) = (uint32_t)((int32_t)ARG(2) >> 16);
    ARG(2) = 2;
    int go = ARG(1) == ARG(2);
    if (go) { ARG(1) = (uint32_t)S8(ARG(0) + 386); ARG(2) = 0xFFFFFFFFu; go = ARG(1) == ARG(2); }
    if (go) { ARG(1) = (uint32_t)S8(ARG(0) + 373); go = ARG(1) == 0; }
    if (go) { ARG(1) = *H(ARG(0) + 752) & 8; go = ARG(1) != 0; }
    if (!go) { f_08861848(c); frame_out_tails471(c); return; }
    ARG(1) = *B(ARG(0) + 7) + 1;
    ARG(2) = 1;
    *B(ARG(0) + 7) = (uint8_t)ARG(1);
    *B(ARG(0) + 73) = 1;
    ARG(2) = *B(ARG(0) + 11);
    *W(ARG(0) + 96) = ARG(2) != 0 ? 0x20000 : 0xFFFE0000u;
    *W(ARG(0) + 104) = 0;
    *W(ARG(0) + 100) = 0x80000;
    *W(ARG(0) + 108) = 0xFFFF4000u;
    ARG(1) = 0x20; f_08861674(c);
    frame_out_tails471(c);
}

/* (fighter): 0x0892EA9C; until bit 7 of +75 is set 0x08861848; then +197 one up, +622 = 0x3C, +73
 * cleared, the sound 0x0887C408 (fighter, +2, the half at 0x08A6AAC8 for the entry at 0x08A6BB80 by the
 * side * 2, 6 more with +193 set and one more while moving back), the move +194 * 2 + 0x2B and 0x0886E3CC
 * (fighter, 6, 0x2C) (s0 kept, 0x20 frame). */
SFA_FUNC(0892D9B0, sound_by_side_bb80_2b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); f_0892EA9C(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) >= 0) {
        ARG(0) = c->r[16]; f_08861848(c);
        frame_s0_out_tails471(c);
        return;
    }
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    *B(c->r[16] + 197) = (uint8_t)((uint32_t)S8(c->r[16] + 197) + 1);
    c->r[6] = 0x3C;
    *B(c->r[16] + 622) = 0x3C;
    *B(c->r[16] + 73) = 0;
    ARG(0) = (uint32_t)(int32_t)(int8_t)(c->r[5] << 1);
    c->r[5] = (uint32_t)S8(c->r[16] + 193);
    if (c->r[5] != 0) ARG(0) = (uint32_t)(int32_t)(int8_t)(ARG(0) + 6);
    c->r[5] = *W(c->r[16] + 96);
    if ((int32_t)c->r[5] < 0) ARG(0) = (uint32_t)(int32_t)(int8_t)(ARG(0) + 1);
    c->r[5] = 0x08A6BB80u;
    ARG(0) = (uint32_t)S8(ARG(0) + c->r[5]);
    c->r[5] = *B(c->r[16] + 2);
    c->r[6] = *H((ARG(0) << 1) + 0x08A6AAC8u);
    ARG(0) = c->r[16]; f_0887C408(c);
    c->r[5] = (((uint32_t)S8(c->r[16] + 194) << 1) + 0x2B) & 0xFFFF;
    ARG(0) = c->r[16]; f_088616EC(c);
    ARG(0) = c->r[16];
    c->r[5] = 6;
    c->r[6] = 0x2C; f_0886E3CC(c);
    frame_s0_out_tails471(c);
}

/* (fighter): with +77 set (cleared) the shake (+35 of 0x092E1228 = 0x20), 0x0886B68C (fighter, +77 +
 * 0xC4) and 0x0886E3CC (9, 0xA) for it and its opponent (+92); with +76 set +7 one up, the opponent's +698
 * = 1, 0x0886B144 (fighter, +194 + 0xC4), the hop back (0x40000 away, up 0x60000 with -0x6000 pull) and
 * +78 cleared; else 0x08861848 and 0x0886DEC8 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(0894B5C8, hit_77_76_hop_c4) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 92);
    if (ARG(0) != 0) {
        *B(c->r[16] + 77) = 0;
        *B(0x092E1228u + 35) = 0x20;
        c->r[5] = ARG(0) + 0xC4;
        ARG(0) = c->r[16]; f_0886B68C(c);
        ARG(0) = c->r[16];
        c->r[5] = 9;
        c->r[6] = 0xA; f_0886E3CC(c);
        ARG(0) = c->r[17];
        c->r[5] = 9;
        c->r[6] = 0xA; f_0886E3CC(c);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 76);
    if (ARG(0) == 0) {
        ARG(0) = c->r[16]; f_08861848(c);
        ARG(0) = c->r[16]; f_0886DEC8(c);
        tail_s0_s1_tails471(c);
        return;
    }
    c->r[5] = 1;
    *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
    *B(c->r[17] + 698) = 1;
    c->r[5] = (uint32_t)S8(c->r[16] + 194) + 0xC4;
    ARG(0) = c->r[16]; f_0886B144(c);
    ARG(0) = *B(c->r[16] + 11) != 0 ? 0xFFFC0000u : 0x40000;
    *W(c->r[16] + 96) = ARG(0);
    *W(c->r[16] + 104) = 0;
    ARG(0) = 0x60000;
    c->r[5] = 0xFFFFA000u;
    *W(c->r[16] + 100) = 0x60000;
    *W(c->r[16] + 108) = 0xFFFFA000u;
    *B(c->r[16] + 78) = 0;
    tail_s0_s1_tails471(c);
}

/* (fighter): 0x08861848; a negative +76 (cleared) gives 0x0886B68C (fighter, 0x47), the shake (+35 of
 * 0x092E1228 = 0x18), 0x0886DDCC and 0x0886E3CC (9, 8) for it and its opponent (+92); a positive one +7
 * one up, +76 cleared, +73 = 1, speed (0x10000, 0) with the side's up speed and pull from 0x08A8B9A4 and
 * 0x0886DDCC; with +76 clear 0x0886DDCC (s0, s1 kept, 0x20 frame). */
SFA_FUNC(089698F8, hit_76_shake_or_rise_b9a4) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 92); f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 76);
    if (ARG(0) == 0) {
        ARG(0) = c->r[16]; f_0886DDCC(c);
        tail_s0_s1_tails471(c);
        return;
    }
    if ((int32_t)ARG(0) < 0) {
        *B(c->r[16] + 76) = 0;
        ARG(0) = c->r[16];
        c->r[5] = 0x47; f_0886B68C(c);
        *B(0x092E1228u + 35) = 0x18;
        ARG(0) = c->r[16]; f_0886DDCC(c);
        ARG(0) = c->r[16];
        c->r[5] = 9;
        c->r[6] = 8; f_0886E3CC(c);
        ARG(0) = c->r[17];
        c->r[5] = 9;
        c->r[6] = 8; f_0886E3CC(c);
        tail_s0_s1_tails471(c);
        return;
    }
    c->r[5] = 1;
    *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
    *B(c->r[16] + 76) = 0;
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    *B(c->r[16] + 73) = 1;
    *W(c->r[16] + 104) = 0;
    *W(c->r[16] + 96) = 0x10000;
    c->r[5] = (ARG(0) << 3) + 0x08A8B9A4u;
    c->r[6] = *W(c->r[5]);
    ARG(0) = c->r[16];
    *W(c->r[16] + 100) = c->r[6];
    c->r[5] = *W(c->r[5] + 4);
    *W(c->r[16] + 108) = c->r[5];
    f_0886DDCC(c);
    tail_s0_s1_tails471(c);
}

/* (fighter): a positive +77 (cleared) gives +7 one up and the rise (0x20000 forward, up 0xC0000 with
 * -0xC000 pull); a negative one (cleared) 0x0886B68C (fighter, 0x47), the shake (+35 of 0x092E1228 =
 * 0x18) and 0x0886E3CC (9, 8) for it and its opponent (+92); else and after that the opponent is thrown
 * (0x40000 with -0x6000 drag, up 0x20000 with -0xC000 pull), 0x08861848 and 0x0886DDCC (s0..s3 kept,
 * 0x30 frame). */
SFA_FUNC(08969A8C, throw_opp_by_77) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 28) = c->r[19];
    c->r[19] = *W(c->r[16] + 92);
    *W(c->r[29] + 20) = c->r[17];
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    c->r[17] = 0xFFFF4000u;
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 32) = c->r[31];
    c->r[18] = 0x20000;
    if ((int32_t)ARG(0) > 0) {
        *B(c->r[16] + 77) = 0;
        ARG(0) = *B(c->r[16] + 7) + 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *W(c->r[16] + 96) = c->r[18];
        *W(c->r[16] + 104) = 0;
        ARG(0) = 0xC0000;
        *W(c->r[16] + 100) = 0xC0000;
        *W(c->r[16] + 108) = c->r[17];
    } else {
        int neg = (int32_t)ARG(0) < 0;
        ARG(0) = 0x40000;
        if (neg) {
            *B(c->r[16] + 77) = 0;
            ARG(0) = c->r[16];
            c->r[5] = 0x47; f_0886B68C(c);
            *B(0x092E1228u + 35) = 0x18;
            ARG(0) = c->r[16];
            c->r[5] = 9;
            c->r[6] = 8; f_0886E3CC(c);
            ARG(0) = c->r[19];
            c->r[5] = 9;
            c->r[6] = 8; f_0886E3CC(c);
            ARG(0) = 0x40000;
        }
        c->r[5] = 0xFFFFA000u;
        *W(c->r[19] + 96) = ARG(0);
        *W(c->r[19] + 104) = c->r[5];
        *W(c->r[19] + 100) = c->r[18];
        *W(c->r[19] + 108) = c->r[17];
        ARG(0) = c->r[16]; f_08861848(c);
        ARG(0) = c->r[16]; f_0886DDCC(c);
    }
    for (int k = 0; k < 4; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

/* (fighter): 0x088D3EC0; with bit 7 of +75 set 0x0886469C; else with +373 clear, +123 set, the press
 * 0x40 alone in bits 4..6 of +760 and no direction in +752 +7 one up, +123 cleared, +194 = 2, +235 = 1,
 * +11 = +697, 0x08863114, 0x0886CA2C (fighter, +194), +96 = 0x100000 (no drag), 0x088D3140 and the move
 * 0x20 by 0x08861674; otherwise with 0x0886BB1C holding +7 cleared and +567 = -1 (s0 kept, 0x20 frame). */
SFA_FUNC(089B8A30, press_40_dash_or_bb1c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = c->r[16]; f_0886469C(c);
        frame_s0_out_tails471(c);
        return;
    }
    int go = S8(c->r[16] + 373) == 0 && S8(c->r[16] + 123) != 0;
    if (go) {
        ARG(0) = *H(c->r[16] + 760) & 0x70;
        c->r[5] = 0x40;
        go = ARG(0) == c->r[5];
    }
    if (go) { ARG(0) = *H(c->r[16] + 752) & 0xF; go = ARG(0) == 0; }
    if (!go) {
        ARG(0) = c->r[16]; f_0886BB1C(c);
        ARG(0) = 0xFFFFFFFFu;
        if (c->r[2] != 0) {
            *B(c->r[16] + 7) = 0;
            *B(c->r[16] + 567) = 0xFF;
        }
        frame_s0_out_tails471(c);
        return;
    }
    *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
    *B(c->r[16] + 123) = 0;
    *B(c->r[16] + 194) = 2;
    c->r[5] = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 235) = 1;
    *B(c->r[16] + 11) = (uint8_t)c->r[5];
    ARG(0) = c->r[16]; f_08863114(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; f_0886CA2C(c);
    *W(c->r[16] + 96) = 0x100000;
    *W(c->r[16] + 104) = 0;
    ARG(0) = c->r[16]; f_088D3140(c);
    ARG(0) = c->r[16];
    c->r[5] = 0x20; f_08861674(c);
    frame_s0_out_tails471(c);
}

/* (fighter): the move from +194 * 2 with the halves at 0x08A66CE8. */
SFA_FUNC(089201AC, start_move_by_290_508_430) {
    static const uint32_t b[3] = { 0x089201E4u, 0x089201F0u, 0x0892027Cu };
    start_move_by_290_508_430_at(c, 0, 0x08A66CE8u, b);
}

/* (fighter): the move from +194 * 2 + 6 with the halves at 0x08A66CEE. */
SFA_FUNC(089202CC, start_move_by_290_508_430_b) {
    static const uint32_t b[3] = { 0x08920304u, 0x08920310u, 0x089203A0u };
    start_move_by_290_508_430_at(c, 6, 0x08A66CEEu, b);
}

/* (fighter): 0x08861848; with +77 clear +7 one up, +73 = 1, +573 cleared (4 with +237 negative after
 * 0x0886E294), +237 cleared, the jump (0x80000 its way with -0x8000 drag, up 0x80000 with -0x6000 pull)
 * and the move 0x23; with +77 set and not 2 it is 2, +237 = 1 or -1 by +81 and 0x0887FD2C (fighter,
 * -0x1F, 0x2E) (s0 kept, 0x20 frame). */
SFA_FUNC(0891A384, jump_23_or_fd2c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    c->r[5] = ARG(0);
    if (ARG(0) != 0) {
        ARG(0) = 2;
        if (c->r[5] == ARG(0)) { frame_s0_out_tails471(c); return; }
        *B(c->r[16] + 77) = 2;
        c->r[5] = 0xFFFFFFFFu;
        ARG(0) = (uint32_t)S8(c->r[16] + 81);
        *B(c->r[16] + 237) = 0xFF;
        if (ARG(0) != 0) { ARG(0) = 1; *B(c->r[16] + 237) = 1; }
        ARG(0) = c->r[16];
        c->r[5] = 0xFFFFFFE1u;
        c->r[6] = 0x2E; f_0887FD2C(c);
        frame_s0_out_tails471(c);
        return;
    }
    *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
    c->r[5] = 1;
    *B(c->r[16] + 73) = 1;
    *B(c->r[16] + 573) = 0;
    ARG(0) = c->r[16]; f_0886E294(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 237);
    int neg = (int32_t)ARG(0) < 0;
    ARG(0) = 4;
    if (neg) *B(c->r[16] + 573) = 4;
    *B(c->r[16] + 237) = 0;
    *W(c->r[16] + 96) = 0x80000;
    *W(c->r[16] + 104) = 0xFFFF8000u;
    *W(c->r[16] + 100) = 0x80000;
    c->r[5] = 0xFFFFA000u;
    ARG(0) = *B(c->r[16] + 11);
    *W(c->r[16] + 108) = c->r[5];
    if (ARG(0) == 0) {
        c->r[5] = *W(c->r[16] + 104);
        *W(c->r[16] + 96) = 0 - *W(c->r[16] + 96);
        ARG(0) = 0 - c->r[5];
        *W(c->r[16] + 104) = ARG(0);
    }
    ARG(0) = c->r[16];
    c->r[5] = 0x23; f_088616EC(c);
    frame_s0_out_tails471(c);
}

/* (fighter): 0x08861848; with +77 clear +78 and +123 cleared, +7 one up, +73 = 1, a turn (+11) by bit 1
 * of +752 (or by chance from 0x08821368 with +373 set), and the leap at the 0x08821330 object (0x180 to
 * its side when facing left) over (0x18 - +194 * 4) steps, up 0xA5000 with -0x8000 pull (s0 kept, 0x20
 * frame). */
SFA_FUNC(0894A600, leap_at_1330_by_side) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) { frame_s0_out_tails471(c); return; }
    *B(c->r[16] + 78) = 0;
    *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
    *B(c->r[16] + 123) = 0;
    ARG(0) = 1;
    c->r[5] = (uint32_t)S8(c->r[16] + 373);
    *B(c->r[16] + 73) = 1;
    int turn;
    if (c->r[5] == 0) {
        ARG(0) = *H(c->r[16] + 752) & 2;
        turn = ARG(0) != 0;
    } else {
        f_08821368(c);
        ARG(0) = c->r[2] & 1;
        turn = ARG(0) != 0;
    }
    if (turn) *B(c->r[16] + 11) = (uint8_t)(*B(c->r[16] + 11) ^ 1);
    ARG(0) = c->r[16]; f_08821330(c);
    c->r[5] = *B(c->r[16] + 11);
    ARG(0) = *W(c->r[2] + 16);
    if (c->r[5] == 0) { c->r[5] = 0x1800000; ARG(0) += c->r[5]; }
    c->r[5] = *W(c->r[16] + 16);
    c->r[6] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) -= c->r[5];
    c->r[5] = 0x18 - (c->r[6] << 2);
    c->r[6] = 0x18;
    DIV(c, ARG(0), c->r[5]);
    *W(c->r[16] + 104) = 0;
    ARG(0) = 0xA5000;
    c->r[5] = 0xFFFF8000u;
    *W(c->r[16] + 100) = 0xA5000;
    *W(c->r[16] + 108) = 0xFFFF8000u;
    ARG(0) = c->lo;
    *W(c->r[16] + 96) = ARG(0);
    frame_s0_out_tails471(c);
}

/* (fighter): once bit 7 of +75 is set the opponent's (+92) +543 = 5 and 0x0894CBCC; before that (look
 * +338 not 0x11) at step 0 +7 = 1 and speed (0x50000, -0x3000), 0x08861848, 0x0894CAF4 with bit 7 of +77
 * clear, and the low bits of +77 nudge x its way (keeping bit 7); with look 0x11 just 0x08861848 (s0 kept,
 * 0x20 frame). */
SFA_FUNC(0894C33C, slide_by_77_or_cbcc) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *W(c->r[16] + 92);
    c->r[6] = (uint32_t)S8(c->r[16] + 338);
    c->r[7] = 0x11;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if (c->r[6] == c->r[7]) {
        int go = (int32_t)ARG(0) < 0;
        ARG(0) = 5;
        if (go) {
            *B(c->r[5] + 543) = 5;
            ARG(0) = c->r[16]; f_0894CBCC(c);
        } else {
            ARG(0) = c->r[16]; f_08861848(c);
        }
        frame_s0_out_tails471(c);
        return;
    }
    c->r[6] = *B(c->r[16] + 7);
    int first = c->r[6] == 0;
    c->r[6] += 1;
    if (first) {
        *B(c->r[16] + 7) = (uint8_t)c->r[6];
        c->r[6] = 0x50000;
        c->r[7] = 0xFFFFD000u;
        *W(c->r[16] + 96) = 0x50000;
        *W(c->r[16] + 104) = 0xFFFFD000u;
        *W(c->r[16] + 100) = 0;
        *W(c->r[16] + 108) = 0;
    }
    int go = (int32_t)ARG(0) < 0;
    ARG(0) = 5;
    if (go) {
        *B(c->r[5] + 543) = 5;
        ARG(0) = c->r[16]; f_0894CBCC(c);
        frame_s0_out_tails471(c);
        return;
    }
    ARG(0) = c->r[16]; f_08861848(c);
    c->r[6] = (uint32_t)S8(c->r[16] + 77);
    c->r[5] = c->r[6] & 0x7F;
    if ((int32_t)c->r[6] >= 0) {
        ARG(0) = c->r[16]; f_0894CAF4(c);
        c->r[6] = (uint32_t)S8(c->r[16] + 77);
        c->r[5] = c->r[6] & 0x7F;
    }
    if (c->r[5] != 0) {
        c->r[7] = *B(c->r[16] + 11);
        ARG(0) = (uint32_t)S16(c->r[16] + 18);
        ARG(0) = c->r[7] != 0 ? ARG(0) + c->r[5] : ARG(0) - c->r[5];
        *H(c->r[16] + 18) = (uint16_t)ARG(0);
        ARG(0) = c->r[6] & 0x80;
        *B(c->r[16] + 77) = (uint8_t)ARG(0);
    }
    frame_s0_out_tails471(c);
}

/* (fighter): the special 0x0886AE04 (fighter, 0x53, or 0x54 with +193 set); failing +7 = 1 and the move
 * 0x13; else it faces away from the layer 0x092E88A0 when beyond its x + 0xC0 (as halves, with +373 set)
 * or by bits 0..1 of +362 (bit 0 set faces left), then +7 = 2 and the move 3 with +193 set, else +7 = 6
 * and the move 2 (s0 kept, 0x20 frame). */
SFA_FUNC(0899C93C, special_53_54_face_3_2) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = S8(c->r[16] + 193) != 0 ? 0x54 : 0x53;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; f_0886AE04(c);
    ARG(0) = 1;
    if (c->r[2] == 0) {
        *B(c->r[16] + 7) = 1;
        ARG(0) = c->r[16];
        c->r[5] = 0x13; f_088616EC(c);
        frame_s0_out_tails471(c);
        return;
    }
    if (S8(c->r[16] + 373) != 0) {
        ARG(0) = c->r[16]; f_08821330(c);
        c->r[5] = (uint32_t)S16(c->r[16] + 18);
        ARG(0) = ((uint32_t)S16(0x092E88A0u + 18) + 0xC0) & 0xFFFF;
        ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
        c->r[5] = (uint32_t)S8(c->r[16] + 193);
        if (ARG(0) != 0) *B(c->r[16] + 11) = 0;
        else { ARG(0) = 1; *B(c->r[16] + 11) = 1; }
    } else {
        ARG(0) = *H(c->r[16] + 362);
        c->r[6] = ARG(0) & 3;
        c->r[5] = (uint32_t)S8(c->r[16] + 193);
        if (c->r[6] != 0) {
            ARG(0) &= 1;
            *B(c->r[16] + 11) = 0;
            if (ARG(0) != 0) { ARG(0) = 1; *B(c->r[16] + 11) = 1; }
        }
    }
    int air = c->r[5] != 0;
    ARG(0) = 6;
    if (air) {
        *B(c->r[16] + 7) = 2;
        ARG(0) = c->r[16];
        c->r[5] = 3; f_088616EC(c);
    } else {
        *B(c->r[16] + 7) = 6;
        ARG(0) = c->r[16];
        c->r[5] = 2; f_088616EC(c);
    }
    frame_s0_out_tails471(c);
}

/* (fighter): the held opponent placed by the hold entry. */
SFA_FUNC(0886DFC4, hold_place_opp_by_entry) {
    hold_by_entry_at(c, 1);
}

/* (fighter): the fighter placed by its hold entry against the opponent. */
SFA_FUNC(0886E0A0, hold_place_self_by_entry) {
    hold_by_entry_at(c, 0);
}

/* (fighter): unless +671 is set, it is kept clear of the 0x08821330 object: the gap from its x less the
 * reach +232 (and 0x18 more with 0x08A0588A set) is taken back when negative, or the overshoot past twice
 * the reach + 0x180 when positive, moving its opponent (+92) along while that is grabbed (+135) (s0..s2
 * kept, 0x20 frame). */
SFA_FUNC(089C1DCC, keep_clear_of_1330) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(0x08A0588Au);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[18];
    c->r[18] = c->r[5] != 0 ? 0x18 : 0;
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 28) = c->r[31];
    ARG(0) = (uint32_t)S8(c->r[16] + 671);
    if (ARG(0) == 0) {
        c->r[17] = *W(c->r[16] + 92);
        ARG(0) = c->r[16]; f_08821330(c);
        c->r[6] = (uint32_t)S16(c->r[16] + 18);
        c->r[5] = (uint32_t)S16(c->r[16] + 232);
        ARG(0) = (uint32_t)S16(c->r[2] + 18);
        c->r[7] = (uint32_t)(int32_t)(int16_t)(c->r[6] - c->r[5] - c->r[18]);
        ARG(0) = (uint32_t)(int32_t)(int16_t)(c->r[7] - ARG(0));
        int pos = (int32_t)ARG(0) > 0;
        c->r[5] <<= 1;
        if (!pos) {
            c->r[5] = c->r[6] - ARG(0);
            c->r[6] = (uint32_t)S8(c->r[16] + 135);
            *H(c->r[16] + 18) = (uint16_t)c->r[5];
            if (c->r[6] != 0) {
                c->r[5] = (uint32_t)S16(c->r[17] + 18);
                ARG(0) = c->r[5] - ARG(0);
                *H(c->r[17] + 18) = (uint16_t)ARG(0);
            }
        } else {
            c->r[7] = c->r[18] << 1;
            c->r[5] += c->r[7];
            ARG(0) = (uint32_t)(int32_t)(int16_t)(c->r[5] + ARG(0)) - 0x180;
            c->r[18] = (uint32_t)(int32_t)(int16_t)ARG(0);
            int neg = (int32_t)c->r[18] < 0;
            ARG(0) = c->r[6] - c->r[18];
            if (!neg) {
                c->r[5] = (uint32_t)S8(c->r[16] + 135);
                *H(c->r[16] + 18) = (uint16_t)ARG(0);
                if (c->r[5] != 0) {
                    ARG(0) = (uint32_t)S16(c->r[17] + 18) - c->r[18];
                    *H(c->r[17] + 18) = (uint16_t)ARG(0);
                }
            }
        }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (fighter): x by +96 its way and the speed slowed by +104 to a stop; the wait +82 one down and below
 * zero +6 one up, +82 = 0x23, the push back (0xC0000 away with 0x9000 drag) and 0x0886E3CC (9, 0xA) for it
 * and its opponent (+92); else 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(088EE054, slide_stop_then_push_back) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *B(c->r[16] + 11);
    c->r[6] = *W(c->r[16] + 16);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = *W(c->r[16] + 96);
    if (c->r[5] != 0) c->r[6] += ARG(0);
    else { c->r[7] = 0 - ARG(0); c->r[6] += c->r[7]; }
    c->r[7] = *W(c->r[16] + 104);
    *W(c->r[16] + 16) = c->r[6];
    ARG(0) += c->r[7];
    *W(c->r[16] + 96) = ARG(0);
    if ((int32_t)ARG(0) < 0) {
        *W(c->r[16] + 104) = 0;
        *W(c->r[16] + 96) = 0;
    }
    ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
    c->r[6] = ARG(0) << 16;
    *H(c->r[16] + 82) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[6] >> 16);
    if ((int32_t)ARG(0) >= 0) {
        ARG(0) = c->r[16]; f_08861848(c);
        frame_s0_out_tails471(c);
        return;
    }
    *B(c->r[16] + 6) = (uint8_t)(*B(c->r[16] + 6) + 1);
    c->r[6] = 0x23;
    *H(c->r[16] + 82) = 0x23;
    *W(c->r[16] + 96) = 0xFFF40000u;
    c->r[6] = 0x9000;
    *W(c->r[16] + 104) = 0x9000;
    if (c->r[5] == 0) {
        c->r[5] = *W(c->r[16] + 104);
        *W(c->r[16] + 96) = 0 - *W(c->r[16] + 96);
        ARG(0) = 0 - c->r[5];
        *W(c->r[16] + 104) = ARG(0);
    }
    ARG(0) = c->r[16];
    c->r[5] = 9;
    c->r[6] = 0xA; f_0886E3CC(c);
    ARG(0) = *W(c->r[16] + 92);
    c->r[5] = 9;
    c->r[6] = 0xA; f_0886E3CC(c);
    frame_s0_out_tails471(c);
}



void f_08821330(Cpu *c);
void f_08821368(Cpu *c);
void f_0886163C(Cpu *c);
void f_08861674(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08863114(Cpu *c);
void f_0886A6D4(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0886E3CC(Cpu *c);
void f_0887DD30(Cpu *c);
void f_088D2E04(Cpu *c);
void f_088D31AC(Cpu *c);
void f_088D31EC(Cpu *c);
void f_088D3A64(Cpu *c);
void f_088D3D94(Cpu *c);
void f_088D3DD8(Cpu *c);
void f_088D3EC0(Cpu *c);
void f_089049E4(Cpu *c);
void f_0897B4FC(Cpu *c);

static void frame_s0_out_tails472(Cpu *c) {
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails472(Cpu *c) {
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* Two copies: the fighter (a0): with +75 positive (or bit 7 clear) 0x08861848; else with 0x0886A6D4
 * (fighter, n0, or n1 with +193 set) failing +7 one up and the fail move; else +7 = 3, it faces away from the 0x08821330 object when beyond its
 * x + 0xC0 (with +373 set) or by bits 0..1 of +362 (bit 1 set faces left), and the move m0 (m1 with +193
 * set) (s0 kept, 0x20 frame). */
static void special_face_two_moves_at(Cpu *c, int bit7, uint32_t n0, uint32_t n1, uint32_t fail,
                                        uint32_t m0, uint32_t m1, const uint32_t *b) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    if (bit7 ? (ARG(1) & 0x80) == 0 : (int32_t)ARG(1) > 0) {
        ARG(0) = c->r[16]; c->r[31] = b[0]; f_08861848(c);
        frame_s0_out_tails472(c);
        return;
    }
    ARG(1) = S8(c->r[16] + 193) != 0 ? n1 : n0;
    ARG(0) = c->r[16]; c->r[31] = b[1]; f_0886A6D4(c);
    if (c->r[2] == 0) {
        ARG(1) = *B(c->r[16] + 7) + 1;
        ARG(0) = c->r[16];
        *B(c->r[16] + 7) = (uint8_t)ARG(1);
        ARG(1) = fail; c->r[31] = b[2]; f_088616EC(c);
        frame_s0_out_tails472(c);
        return;
    }
    ARG(1) = (uint32_t)S8(c->r[16] + 373);
    *B(c->r[16] + 7) = 3;
    if (ARG(1) != 0) {
        ARG(0) = c->r[16]; c->r[31] = b[3]; f_08821330(c);
        ARG(1) = (uint32_t)S16(c->r[16] + 18);
        ARG(0) = (int32_t)((uint32_t)S16(c->r[2] + 18) + 0xC0) < (int32_t)ARG(1);
        ARG(1) = (uint32_t)S8(c->r[16] + 193);
        if (ARG(0) != 0) { ARG(0) = 1; *B(c->r[16] + 11) = 1; }
        else *B(c->r[16] + 11) = 0;
    } else {
        ARG(0) = *H(c->r[16] + 362);
        ARG(2) = ARG(0) & 3;
        ARG(1) = (uint32_t)S8(c->r[16] + 193);
        if (ARG(2) != 0) {
            int left = (ARG(0) & 2) != 0;
            ARG(0) = 1;
            *B(c->r[16] + 11) = left ? 1 : 0;
        }
    }
    int air = ARG(1) != 0;
    ARG(0) = c->r[16];
    ARG(1) = air ? m1 : m0; c->r[31] = air ? b[4] : b[5]; f_088616EC(c);
    frame_s0_out_tails472(c);
}

/* Two copies: the fighter (a0): +7 one up, +235 = 1, +11 = +697, 0x08863114 and 0x0886CA2C (fighter,
 * +194); then the pose by 0x088D3A64: with +373 clear and +386 = 1 side * 2 + base (one more with bit 0 of
 * +290 clear); else by side and +508 below its threshold (the lower pose) or not (one more): sides 0..2
 * from their pair, above 2 → 0, below 0 the side (s0, s1 kept, 0x20 frame). */
static void pose_by_side_508_at(Cpu *c, uint32_t base, uint32_t lo0, int32_t thr0, uint32_t lo1, int32_t thr1,
                               uint32_t lo2, int32_t thr2, const uint32_t *b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
    *W(c->r[29] + 20) = c->r[17];
    ARG(0) = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 235) = 1;
    *B(c->r[16] + 11) = (uint8_t)ARG(0);
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = b[0]; f_08863114(c);
    ARG(1) = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; c->r[31] = b[1]; f_0886CA2C(c);
    ARG(1) = (uint32_t)S8(c->r[16] + 373);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    if (ARG(1) == 0 && (uint32_t)S8(c->r[16] + 386) == c->r[17]) {
        ARG(1) = *H(c->r[16] + 290) & 1;
        ARG(0) += ARG(0) + base;
        if (ARG(1) == 0) ARG(0) += 1;
        ARG(1) = ARG(0);
    } else {
        int32_t side = (int32_t)ARG(0);
        ARG(1) = side < 2;
        if (side > 0) {
            ARG(0) = side < 3;
            if (side == 1) {
                ARG(1) = (int32_t)S16(c->r[16] + 508) < thr1;
                ARG(0) = ARG(1) != 0 ? lo1 : lo1 + 1;
                ARG(1) = ARG(0);
            } else if (side == 2) {
                ARG(1) = (int32_t)S16(c->r[16] + 508) < thr2;
                ARG(0) = ARG(1) != 0 ? lo2 : lo2 + 1;
                ARG(1) = ARG(0);
            } else {
                ARG(1) = ARG(0);
            }
        } else if (side < 0) {
            ARG(1) = ARG(0);
        } else {
            ARG(1) = (int32_t)S16(c->r[16] + 508) < thr0;
            ARG(0) = ARG(1) != 0 ? lo0 : lo0 + 1;
            ARG(1) = ARG(0);
        }
    }
    ARG(0) = c->r[16]; c->r[31] = b[2]; f_088D3A64(c);
    tail_s0_s1_tails472(c);
}

/* (fighter): +7 one up, +11 = +697, +235 = 1, 0x08863114 and 0x0886CA2C (fighter, +194); then the move
 * +194 * 2 by 0x08861674, one more when +373 is set or +386 is not 1 and the side's half at 0x08A7070C
 * is below +508, else when bit 0 of +290 is clear (s0, s1 kept, 0x20 frame). */
SFA_FUNC(089347E4, start_move_by_070c_290) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 1;
    *B(c->r[16] + 11) = (uint8_t)c->r[5];
    *B(c->r[16] + 235) = 1;
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; f_08863114(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; f_0886CA2C(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    c->r[6] = (uint32_t)S8(c->r[16] + 373);
    uint32_t move = (c->r[5] << 1) & 0xFFFF, ra;
    if (c->r[6] != 0 || (uint32_t)S8(c->r[16] + 386) != c->r[17]) {
        c->r[5] = (uint32_t)S16(c->r[5] * 2 + 0x08A7070Cu) & 0xFFFF;
        c->r[6] = (uint32_t)S16(c->r[16] + 508) & 0xFFFF;
        int strong = (int32_t)c->r[5] < (int32_t)c->r[6];
        if (strong) { move = (move + 1) & 0xFFFF; ra = 0x089348BCu; } else ra = 0x089348CCu;
    } else {
        c->r[6] = 0x08A70000u;
        if ((*H(c->r[16] + 290) & 1) == 0) { move = (move + 1) & 0xFFFF; ra = 0x08934868u; }
        else ra = 0x08934878u;
    }
    c->r[5] = move;
    ARG(0) = c->r[16]; c->r[31] = ra; f_08861674(c);
    tail_s0_s1_tails472(c);
}

/* (fighter): +7 one up, +11 = +697, +235 = 1, 0x08863114, 0x0886CA2C (fighter, +194) and +696 cleared;
 * on the ground the triple (3, 0x57, 0) into 0x08B03FA8 and to 0x0897B4FC with the move base 0x23, in the
 * air (+696 = 1) (0xC, 0x3D, 0) and 0x26; then the move base + side by 0x08861674 (s0..s2 kept, 0x20
 * frame). */
SFA_FUNC(0897B3F4, start_triple_3fa8_by_192) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
    *W(c->r[29] + 24) = c->r[18];
    c->r[18] = 1;
    *B(c->r[16] + 11) = (uint8_t)c->r[5];
    *B(c->r[16] + 235) = 1;
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 28) = c->r[31];
    ARG(0) = c->r[16]; f_08863114(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; f_0886CA2C(c);
    *B(c->r[16] + 696) = 0;
    c->r[7] = (uint32_t)S8(c->r[16] + 192);
    c->r[17] = 0x23;
    if (c->r[7] != 0) {
        *B(c->r[16] + 696) = 1;
        c->r[17] = 0x26;
        c->r[7] = 0xC;
        c->r[8] = 0x3D;
    } else {
        c->r[7] = 3;
        c->r[8] = 0x57;
    }
    *W(0x08B03FA8u) = c->r[7];
    *W(0x08B03FACu) = c->r[8];
    *W(0x08B03FB0u) = 0;
    c->r[5] = c->r[7];
    c->r[6] = c->r[8];
    c->r[7] = 0;
    ARG(0) = c->r[16]; f_0897B4FC(c);
    c->r[5] = (c->r[17] + (uint32_t)S8(c->r[16] + 194)) & 0xFFFF;
    ARG(0) = c->r[16]; f_08861674(c);
    for (int k = 0; k < 3; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (fighter): once bit 7 of +75 is set +7 one up, +0x334 the side's byte at 0x08A51572 and the slide
 * (0x38000 on in its run's way, or 0x18000 its facing when standing) with the move +194 * 2 + 0x26;
 * before that, with 0x089049E4 negative and on the floor +132 the same standing slide, else 0x08861848
 * (s0 kept, 0x20 frame). */
SFA_FUNC(089030B0, slide_26_by_96) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] >= 0) {
        ARG(0) = c->r[16]; f_089049E4(c);
        int floor_ = 0;
        if ((int32_t)c->r[2] < 0) {
            ARG(0) = (uint32_t)S16(c->r[16] + 132);
            c->r[5] = (uint32_t)S16(c->r[16] + 22);
            ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
            floor_ = ARG(0) == 0;
        }
        if (!floor_) {
            ARG(0) = c->r[16]; f_08861848(c);
            frame_s0_out_tails472(c);
            return;
        }
    } else {
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
        ARG(0) = (uint32_t)S8(c->r[5] + 0x08A51572u);
        c->r[5] = c->r[16] + 0x334;
        *B(c->r[5]) = (uint8_t)ARG(0);
        ARG(0) = *W(c->r[16] + 96);
        c->r[5] = 0x38000;
        if (ARG(0) != 0) {
            c->r[6] = (uint32_t)S8(c->r[16] + 194);
            c->r[7] = ARG(0);
            ARG(0) = ((c->r[6] << 1) + 0x26) & 0xFFFF;
            if ((int32_t)c->r[7] <= 0) c->r[5] = 0 - c->r[5];
            *W(c->r[16] + 96) = c->r[5];
            c->r[5] = ARG(0);
            *W(c->r[16] + 104) = 0;
            ARG(0) = c->r[16]; f_088616EC(c);
            frame_s0_out_tails472(c);
            return;
        }
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[6] = *B(c->r[16] + 11);
    ARG(0) = ((ARG(0) << 1) + 0x26) & 0xFFFF;
    c->r[5] = 0x18000;
    if (c->r[6] == 0) c->r[5] = 0 - c->r[5];
    *W(c->r[16] + 96) = c->r[5];
    c->r[5] = ARG(0);
    *W(c->r[16] + 104) = 0;
    ARG(0) = c->r[16]; f_088616EC(c);
    frame_s0_out_tails472(c);
}

/* (fighter): the special 0x4D / 0x4E (once bit 7 of +75 is set) with the fail move 3 and the moves 0 / 1. */
SFA_FUNC(08965874, special_4d_4e_face_0_1) {
    static const uint32_t b[6] = { 0x0896589Cu, 0x089658BCu, 0x089658DCu, 0x089658F8u, 0x08965970u, 0x08965960u };
    special_face_two_moves_at(c, 1, 0x4D, 0x4E, 3, 0, 1, b);
}

/* (fighter): 0x088D3EC0; with +77 clear +7 one up, +73 = 1, the dash 0x200000 its way, 0x088D31AC, -0x6000
 * pull and the side's (+194) arc: (0, 0x50000), (0x10000, 0x70000) or (0x20000, 0x90000) for sides 0..2,
 * turned when facing left (s0 kept, 0x20 frame). */
SFA_FUNC(089C177C, dash_then_arc_by_side) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) { frame_s0_out_tails472(c); return; }
    *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
    c->r[5] = 1;
    *B(c->r[16] + 73) = 1;
    *W(c->r[16] + 96) = 0x200000;
    ARG(0) = *B(c->r[16] + 11);
    *W(c->r[16] + 104) = 0;
    if (ARG(0) == 0) *W(c->r[16] + 96) = 0 - *W(c->r[16] + 96);
    ARG(0) = c->r[16]; f_088D31AC(c);
    c->r[5] = 0xFFFFA000u;
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    *W(c->r[16] + 108) = 0xFFFFA000u;
    int32_t side = (int32_t)ARG(0);
    if (side > 0) {
        c->r[5] = side < 2;
        ARG(0) = side < 3;
        if (side == 1) {
            *W(c->r[16] + 96) = 0x10000;
            ARG(0) = 0x70000;
            *W(c->r[16] + 100) = 0x70000;
        } else if (side == 2) {
            ARG(0) = 0x20000;
            *W(c->r[16] + 96) = 0x20000;
            ARG(0) = 0x90000;
            *W(c->r[16] + 100) = 0x90000;
        }
    } else if (side == 0) {
        *W(c->r[16] + 96) = 0;
        ARG(0) = 0x50000;
        *W(c->r[16] + 100) = 0x50000;
    }
    ARG(0) = *B(c->r[16] + 11);
    if (ARG(0) == 0) {
        c->r[5] = *W(c->r[16] + 104);
        *W(c->r[16] + 96) = 0 - *W(c->r[16] + 96);
        ARG(0) = 0 - c->r[5];
        *W(c->r[16] + 104) = ARG(0);
    }
    frame_s0_out_tails472(c);
}

/* (obj): it ends (+5 one up, 0x088D3D94 (obj, 0x08AB2FDC, 0x10)) unless its owner (+88) is at +236 = 9
 * in step 8 below 8 with +539 clear and the object's +123 not -1; else it waits out +140 (with 0x088D31EC)
 * and then follows its owner's target (+92) position; then 0x088D3DD8 (s0 kept, 0x20 frame). */
SFA_FUNC(089CC394, follow_target_or_end_2fdc) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[6] = *W(c->r[16] + 88);
    ARG(0) = *W(c->r[6] + 92);
    c->r[8] = (uint32_t)S8(c->r[6] + 236);
    c->r[7] = 0;
    c->r[9] = 9;
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 0x08AB2FDCu;
    if (c->r[8] != c->r[9]) c->r[7] = 1;
    else {
        c->r[8] = *B(c->r[6] + 6);
        c->r[9] = 8;
        if (c->r[8] != c->r[9]) c->r[7] = 1;
        else {
            c->r[8] = *B(c->r[6] + 7);
            c->r[8] = (int32_t)c->r[8] < 8;
            if (c->r[8] == 0) c->r[7] = 1;
            else {
                c->r[6] = (uint32_t)S8(c->r[6] + 539);
                if (c->r[6] != 0) c->r[7] = 1;
                else {
                    c->r[6] = (uint32_t)S8(c->r[16] + 123);
                    c->r[8] = 0xFFFFFFFFu;
                    if (c->r[6] == c->r[8]) c->r[7] = 1;
                }
            }
        }
    }
    if (c->r[7] != 0) {
        c->r[6] = *B(c->r[16] + 5) + 1;
        *B(c->r[16] + 5) = (uint8_t)c->r[6];
        ARG(0) = c->r[16];
        c->r[6] = 0x10; f_088D3D94(c);
    } else {
        c->r[5] = (uint32_t)S8(c->r[16] + 140);
        if (c->r[5] != 0) {
            ARG(0) = c->r[5] - 1;
            *B(c->r[16] + 140) = (uint8_t)ARG(0);
            ARG(0) = c->r[16]; f_088D31EC(c);
        } else {
            c->r[5] = *W(ARG(0) + 0x10);
            c->r[6] = c->r[16] + 0x10;
            ARG(0) += 0x14;
            *W(c->r[6]) = c->r[5];
            ARG(0) = *W(ARG(0));
            c->r[5] = c->r[16] + 0x14;
            *W(c->r[5]) = ARG(0);
        }
    }
    ARG(0) = c->r[16]; f_088D3DD8(c);
    frame_s0_out_tails472(c);
}

/* (fighter): 0x088D3EC0; at +77 (cleared) +7 one up, +828 = 0x24 and 0x088D2E04 (fighter, 0x11 for the
 * lowest held button of bits 4..9 of +362 being the 2nd, 4th or 6th (or, with +373 set or none held, a
 * roll of 0x08821368 mod 6 at 1, 3 or 5), else 0x10) (s0 kept, 0x20 frame). */
SFA_FUNC(089C7B30, roll_button_2e04_10_11) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) { frame_s0_out_tails472(c); return; }
    *B(c->r[16] + 77) = 0;
    ARG(0) = *B(c->r[16] + 7) + 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    f_08821368(c);
    ARG(0) = 6;
    DIV(c, c->r[2], ARG(0));
    c->r[5] = (uint32_t)S8(c->r[16] + 373);
    ARG(0) = 0x24;
    c->r[6] = (uint32_t)(int32_t)(int16_t)c->hi;
    if (c->r[5] == 0) {
        static const uint32_t bits[5] = { 0x10, 0x20, 0x40, 0x80, 0x100 };
        uint32_t v = *H(c->r[16] + 362) & 0x3F0;
        c->r[5] = v;
        c->r[7] = v & 0x10;
        int k;
        for (k = 0; k < 5; k++) {
            int hit = c->r[7] != 0;
            if (k < 4) c->r[7] = v & bits[k + 1];
            else c->r[5] = v & 0x200;
            if (hit) { c->r[6] = (uint32_t)k; break; }
        }
        if (k == 5 && c->r[5] != 0) c->r[6] = 5;
    }
    c->r[5] = 5;
    int odd = c->r[6] == 5 || c->r[6] == 3 || c->r[6] == 1;
    c->r[5] = c->r[6] == 5 ? 3 : 1;
    *W(c->r[16] + 828) = ARG(0);
    ARG(0) = c->r[16];
    c->r[5] = odd ? 0x11 : 0x10; c->r[31] = odd ? 0x089C7C30u : 0x089C7C18u; f_088D2E04(c);
    frame_s0_out_tails472(c);
}

/* (fighter): the poses 0..5 by side (thresholds 32, 44, 66). */
SFA_FUNC(089B4C64, pose_by_side_508) {
    static const uint32_t b[3] = { 0x089B4C9Cu, 0x089B4CA8u, 0x089B4D64u };
    pose_by_side_508_at(c, 0, 0, 32, 2, 44, 4, 66, b);
}

/* (fighter): the poses 6..11 by side (thresholds 48, 48, 70). */
SFA_FUNC(089B4D94, pose_by_side_508_b) {
    static const uint32_t b[3] = { 0x089B4DCCu, 0x089B4DD8u, 0x089B4E98u };
    pose_by_side_508_at(c, 6, 6, 48, 8, 48, 10, 70, b);
}

/* (fighter): while the wait +82 runs it shakes (x ±2 by bit 1 of +82, with 0x0887DD30 (fighter, 0x5B)
 * and 0x0886E3CC (9, 4) every fourth frame by +832) with 0x08861848; after, x by its slowing speed and
 * on passing the mark +100 it stops there with +6 = 1, +234 cleared and 0x0886163C (fighter, 0x17), else
 * 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(088EE1C8, shake_then_slide_to_100) {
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
        ARG(0) = *W(c->r[16] + 832) - 1;
        *W(c->r[16] + 832) = ARG(0);
        if ((int32_t)ARG(0) < 0) {
            *W(c->r[16] + 832) = 3;
            ARG(0) = c->r[16];
            c->r[5] = 0x5B; f_0887DD30(c);
            ARG(0) = c->r[16];
            c->r[5] = 9;
            c->r[6] = 4; f_0886E3CC(c);
        }
        c->r[6] = (uint32_t)S16(c->r[16] + 82) & 2;
        c->r[5] = (uint32_t)S16(c->r[16] + 18);
        ARG(0) = c->r[6] != 0 ? 0xFFFFFFFEu : 2;
        *H(c->r[16] + 18) = (uint16_t)(c->r[5] + ARG(0));
        ARG(0) = c->r[16]; f_08861848(c);
        frame_s0_out_tails472(c);
        return;
    }
    ARG(0) = *W(c->r[16] + 16);
    c->r[5] = *W(c->r[16] + 96);
    c->r[6] = *W(c->r[16] + 104);
    ARG(0) += c->r[5];
    *W(c->r[16] + 16) = ARG(0);
    c->r[6] = c->r[5] + c->r[6];
    *W(c->r[16] + 96) = c->r[6];
    c->r[5] = (int32_t)c->r[6] < 0 ? 0xFFFFFFFFu : 1;
    ARG(0) = *W(c->r[16] + 100);
    c->r[6] = ARG(0) - *W(c->r[16] + 16);
    c->r[5] ^= c->r[6];
    int before = (int32_t)c->r[5] >= 0;
    c->r[5] = 1;
    if (before) {
        ARG(0) = c->r[16]; f_08861848(c);
        frame_s0_out_tails472(c);
        return;
    }
    *B(c->r[16] + 6) = 1;
    *B(c->r[16] + 234) = 0;
    *W(c->r[16] + 16) = ARG(0);
    ARG(0) = c->r[16];
    c->r[5] = 0x17; f_0886163C(c);
    frame_s0_out_tails472(c);
}



void f_08821330(Cpu *c);
void f_08821368(Cpu *c);
void f_08821384(Cpu *c);
void f_08821424(Cpu *c);
void f_08822EAC(Cpu *c);
void f_088370D8(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886AE04(Cpu *c);
void f_0886D468(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_08874AA0(Cpu *c);
void f_088768F0(Cpu *c);
void f_0887D144(Cpu *c);

static void frame_s0_out_tails473(Cpu *c) {
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (object): 0x08861848, then the bob counter +82 stepped (kept in 0..63) and a half of 0x08A66CA8 (at
 * +82 / 4, 16 on when a 0x08821368 roll is odd) / 256 added to +20; then the +83 timer run down, its end
 * setting the bit of +337 in +11 of 0x092E1228 (s0..s2 and ra kept at +20, 0x30 frame). */
SFA_FUNC(0891FFFC, bob_and_timer) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 20) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 24) = c->r[17];
    *W(c->r[29] + 28) = c->r[18];
    *W(c->r[29] + 32) = c->r[31];
    *W(c->r[29] + 16) = 0;
    f_08861848(c);
    c->r[18] = c->r[16] + 0x52;
    *B(c->r[18]) = (uint8_t)((uint32_t)S8(c->r[18]) + 1);
    c->r[17] = 0;
    *B(c->r[18]) = (uint8_t)((uint32_t)S8(c->r[18]) & 0x3F);
    f_08821368(c);
    if (c->r[2] & 1) c->r[17] = 0x10;
    ARG(0) = c->r[17] + (uint32_t)((int32_t)S8(c->r[18]) >> 2);
    ARG(0) = (uint32_t)S16(ARG(0) + ARG(0) + 0x08A66CA8u);
    *H(c->r[29] + 18) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)*W(c->r[29] + 16) >> 8);
    *W(c->r[16] + 20) += ARG(0);
    *W(c->r[29] + 16) = ARG(0);
    ARG(0) = c->r[18] + 1;
    if (S8(ARG(0)) != 0) {
        c->r[5] = (uint32_t)S8(ARG(0)) - 1;
        *B(ARG(0)) = (uint8_t)c->r[5];
        if ((int8_t)c->r[5] == 0) {
            c->r[5] = 0x092E1228u;
            ARG(0) = 1u << ((uint32_t)S8(c->r[16] + 337) & 31);
            *B(c->r[5] + 11) = (uint8_t)((uint32_t)S8(c->r[5] + 11) | ARG(0));
        }
    }
    c->r[16] = *W(c->r[29] + 20);
    c->r[17] = *W(c->r[29] + 24);
    c->r[18] = *W(c->r[29] + 28);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

/* (object): unless paused (+37, +78 of 0x092E1228): 0x08874AA0 sets state 2 (+4..+7) when it hits,
 * otherwise a +22 under 40 is lifted to 40 with state 2; with +347 and a +77 landing (cleared) +18 from
 * +0x150 and +0x152 added to +22; then it moves (+16 by +96, +20 by +100, +100 by +108), 0x088768F0 and
 * 0x08821384; then always 0x08821424. */
SFA_FUNC(08939DE0, fall_to_floor_40) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = (uint32_t)S8(0x092E1228u + 37) | (uint32_t)S8(0x092E1228u + 78);
    if (ARG(0) == 0) {
        ARG(0) = c->r[16];
        f_08874AA0(c);
        int lift = c->r[2] != 0;
        if (!lift && (int32_t)S16(c->r[16] + 22) < 40) { *H(c->r[16] + 22) = 40; lift = 1; }
        if (lift) {
            *B(c->r[16] + 4) = 2;
            *B(c->r[16] + 5) = 0;
            *B(c->r[16] + 6) = 0;
            *B(c->r[16] + 7) = 0;
        }
        if (S8(c->r[16] + 347) != 0 && S8(c->r[16] + 77) != 0) {
            *B(c->r[16] + 77) = 0;
            *H(c->r[16] + 18) = (uint16_t)S16(c->r[16] + 0x150);
            *H(c->r[16] + 22) = (uint16_t)(S16(c->r[16] + 22) + S16(c->r[16] + 0x152));
        }
        c->r[5] = *W(c->r[16] + 100);
        *W(c->r[16] + 16) += *W(c->r[16] + 96);
        *W(c->r[16] + 20) += c->r[5];
        *W(c->r[16] + 100) = c->r[5] + *W(c->r[16] + 108);
        ARG(0) = c->r[16];
        f_088768F0(c);
        ARG(0) = c->r[16];
        f_08821384(c);
    }
    ARG(0) = c->r[16];
    f_08821424(c);
    frame_s0_out_tails473(c);
}

/* (fighter): 0x0886AE04 with 0x46 (0x3B with +193); when it fails the next step at +7 and step 0x3A;
 * otherwise the facing +11 set (towards the 0x08821330 partner past 0xC0 with +373, else from the +362
 * pad bits 2 and 1), step 2 and, without +193, a 0x27 object (its +88 the fighter) with step 4 and 0x3E,
 * or with +193 step 0x3B. */
SFA_FUNC(0896F1D4, start_or_spawn_27) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = (uint32_t)S8(c->r[16] + 193);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = c->r[5] != 0 ? 0x3B : 0x46;
    ARG(0) = c->r[16];
    f_0886AE04(c);
    if (c->r[2] == 0) {
        c->r[5] = *B(c->r[16] + 7) + 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        ARG(0) = c->r[16]; c->r[5] = 0x3A;
        f_088616EC(c);
        frame_s0_out_tails473(c);
        return;
    }
    if (S8(c->r[16] + 373) != 0) {
        ARG(0) = c->r[16];
        f_08821330(c);
        ARG(0) = ((uint32_t)S16(c->r[2] + 18) + 0xC0) & 0xFFFF;
        c->r[5] = (uint32_t)S16(c->r[16] + 18) & 0xFFFF;
        *B(c->r[16] + 11) = (int32_t)ARG(0) < (int32_t)c->r[5] ? 1 : 0;
    } else {
        ARG(0) = *H(c->r[16] + 362);
        if (ARG(0) & 3) *B(c->r[16] + 11) = (ARG(0) & 2) ? 0 : 1;
    }
    c->r[5] = (uint32_t)S8(c->r[16] + 193);
    *B(c->r[16] + 7) = 2;
    if (c->r[5] != 0) {
        ARG(0) = c->r[16]; c->r[5] = 0x3B;
        f_088616EC(c);
    } else {
        ARG(0) = 0x27; c->r[5] = 0xB;
        f_08822EAC(c);
        if (c->r[2] != 0) *W(c->r[2] + 88) = c->r[16];
        *B(c->r[16] + 7) = 4;
        ARG(0) = c->r[16]; c->r[5] = 0x3E;
        f_088616EC(c);
    }
    frame_s0_out_tails473(c);
}

/* (fighter): on the first visit (+196) +196 set, +0x33C/+0x33D and +123 clear, 0x0886D468, 0x088370D8,
 * 0x0887D144 without +540 and step +194 + 0x20; on the second the +7 step of the +194 table (0, 1, 2 at
 * 0x08A64404, 0x08A64428, 0x08A6444C); then always 0x0886DDCC. */
SFA_FUNC(0891A260, three_tables_by_194) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 196);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = ARG(0);
    if (ARG(0) == 0) {
        *B(c->r[16] + 196) = 1;
        ARG(0) = c->r[16] + 0x334;
        *B(ARG(0) + 9) = 0;
        *B(ARG(0) + 8) = 0;
        *B(c->r[16] + 123) = 0;
        ARG(0) = c->r[16]; f_0886D468(c);
        ARG(0) = c->r[16]; f_088370D8(c);
        if (S8(c->r[16] + 540) == 0) { ARG(0) = c->r[16]; f_0887D144(c); }
        c->r[5] = ((uint32_t)S8(c->r[16] + 194) + 0x20) & 0xFFFF;
        ARG(0) = c->r[16];
        f_088616EC(c);
    } else if (ARG(0) == 1) {
        static const uint32_t tab[3] = { 0x08A64404u, 0x08A64428u, 0x08A6444Cu };
        static const uint32_t ra[3] = { 0x0891A30Cu, 0x0891A33Cu, 0x0891A36Cu };
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        if (c->r[5] < 3) {
            uint32_t k = c->r[5];
            ARG(0) = (uint32_t)*B(c->r[16] + 7) << 2;
            c->r[5] = *W(ARG(0) + tab[k]);
            ARG(0) = c->r[16];
            c->r[31] = ra[k]; rt_call_indirect(c, c->r[5]);
        } else {
            ARG(0) = 2;
        }
    }
    ARG(0) = c->r[16];
    f_0886DDCC(c);
    frame_s0_out_tails473(c);
}



void f_08821330(Cpu *c);
void f_08837098(Cpu *c);
void f_0886163C(Cpu *c);
void f_08861674(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08863114(Cpu *c);
void f_0886469C(Cpu *c);
void f_0886A6D4(Cpu *c);
void f_0886AE04(Cpu *c);
void f_0886BB1C(Cpu *c);
void f_0886BE50(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_0886DEC8(Cpu *c);
void f_0886E294(Cpu *c);
void f_0887C614(Cpu *c);
void f_088D3140(Cpu *c);
void f_088D3EC0(Cpu *c);
void f_0891B9E0(Cpu *c);
void f_08923864(Cpu *c);
void f_0894CAF4(Cpu *c);
void f_0894CBCC(Cpu *c);
void f_089A0194(Cpu *c);
void f_089A0308(Cpu *c);
void f_089A0454(Cpu *c);
void f_089A04A4(Cpu *c);

static void frame_out_tails474(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails474(Cpu *c) {
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails474(Cpu *c) {
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* Two copies: (fighter): paused (+13, +7, +14 of 0x092E1228) or let go of (+373, or pad +362 bit
 * 0x8000 clear, while +75 is negative) it is step 3 with 0x37; the +0x53 charge runs down while +760
 * (without +373); once it is negative it is set to 31 and +0x6E taken from the table at its old value,
 * then step +0x6E + 0x32; otherwise 0x08861848. */
static void charge_release_at(Cpu *c, uint32_t table, const uint32_t *b) {
    c->r[29] -= 0x20;
    ARG(2) = (uint32_t)S8(0x092E1228u + 13) | (uint32_t)S8(0x092E1228u + 7);
    ARG(1) = (uint32_t)(int32_t)(int8_t)(ARG(2) | (uint32_t)S8(0x092E1228u + 14));
    *W(c->r[29] + 16) = c->r[31];
    int out = ARG(1) != 0;
    if (!out) {
        if (S8(ARG(0) + 373) == 0 && *H(ARG(0) + 760) != 0)
            *B(ARG(0) + 0x53) = (uint8_t)((uint32_t)S8(ARG(0) + 0x53) - 1);
        if (S8(ARG(0) + 75) >= 0) {
            c->r[31] = b[2]; f_08861848(c);
            frame_out_tails474(c);
            return;
        }
        out = S8(ARG(0) + 373) != 0 || (*H(ARG(0) + 362) & 0x8000) == 0;
    }
    if (out) {
        *B(ARG(0) + 7) = 3;
        ARG(1) = 0x37;
        c->r[31] = b[3]; f_088616EC(c);
        frame_out_tails474(c);
        return;
    }
    ARG(1) = ARG(0) + 0x52;
    ARG(2) = (uint32_t)S8(ARG(1) + 1);
    if ((int32_t)ARG(2) >= 0) {
        ARG(2) = 0x1F;
        c->r[31] = b[1]; f_08861848(c);
    } else {
        *B(ARG(1) + 1) = 0x1F;
        ARG(1) = ARG(0) + 0x6C;
        ARG(3) = table;
        ARG(2) = (uint32_t)S8((uint32_t)S16(ARG(1) + 2) + ARG(3));
        *H(ARG(1) + 2) = (uint16_t)ARG(2);
        ARG(1) = ((uint32_t)S16(ARG(1) + 2) + 0x32) & 0xFFFF;
        c->r[31] = b[0]; f_088616EC(c);
    }
    frame_out_tails474(c);
}

/* Two copies: (fighter): 0x0886AE04 with 0x5B (0x5C with +193): when it fails the next step and 0x2E;
 * otherwise the facing set (towards the 0x08821330 partner past 0xC0 with +373, else turned by pad +752
 * bit 1), 12 at +82 and step 2 with 0x20 and 0x0886DDCC, or with +193 step 7 turned round and dropping
 * (-0x4000) with 0x1F and 0x0886DEC8. */
static void start_turn_5b_at(Cpu *c, const uint32_t *b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    ARG(1) = S8(c->r[16] + 193) != 0 ? 0x5C : 0x5B;
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = b[0]; f_0886AE04(c);
    if (c->r[2] == 0) {
        ARG(1) = *B(c->r[16] + 7) + 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(1);
        ARG(0) = c->r[16]; ARG(1) = 0x2E;
        c->r[31] = b[6]; f_088616EC(c);
        tail_s0_s1_tails474(c);
        return;
    }
    if (S8(c->r[16] + 373) != 0) {
        *B(c->r[16] + 11) = 0;
        ARG(0) = c->r[16]; c->r[31] = b[1]; f_08821330(c);
        ARG(0) = (uint32_t)S16(c->r[2] + 18) + 0xC0;
        ARG(1) = (int32_t)ARG(0) < (int32_t)(uint32_t)S16(c->r[16] + 18);
        if (ARG(1) == 0) { ARG(1) = 1; *B(c->r[16] + 11) = 1; }
    } else {
        ARG(1) = *H(c->r[16] + 752) & 1;
        if (ARG(1) != 0) { ARG(1) = *B(c->r[16] + 11) ^ 1; *B(c->r[16] + 11) = (uint8_t)ARG(1); }
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 193);
    if (ARG(0) == 0) {
        *B(c->r[16] + 7) = 2;
        *H(c->r[16] + 82) = (uint16_t)c->r[17];
        ARG(0) = c->r[16]; ARG(1) = 0x20;
        c->r[31] = b[2]; f_088616EC(c);
        ARG(0) = c->r[16]; c->r[31] = b[3]; f_0886DDCC(c);
    } else {
        *B(c->r[16] + 7) = 7;
        *B(c->r[16] + 11) = (uint8_t)(*B(c->r[16] + 11) ^ 1);
        *W(c->r[16] + 96) = 0;
        *W(c->r[16] + 100) = 0;
        *W(c->r[16] + 104) = 0;
        *W(c->r[16] + 108) = 0xFFFFC000u;
        *H(c->r[16] + 82) = (uint16_t)c->r[17];
        ARG(0) = c->r[16]; ARG(1) = 0x1F;
        c->r[31] = b[4]; f_088616EC(c);
        ARG(0) = c->r[16]; c->r[31] = b[5]; f_0886DEC8(c);
    }
    tail_s0_s1_tails474(c);
}

/* (fighter): moves (+20 by +100, +16 by +96, +100 by +108); still above the floor (+132) 0x08861848
 * unless +77; landed: the next step at +7 on the floor, +73 clear, 0x0887C614 and, unless paused (+13, +14
 * of 0x092E1228, +38 of 0x08E75910: 0x0886469C), +82 marked 0x7000, +11 from +697, +644 2 and step
 * 0x20. */
SFA_FUNC(0892C98C, fall_land_20) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[6] = *W(c->r[16] + 100);
    *W(c->r[16] + 20) += c->r[6];
    *W(c->r[16] + 16) += *W(c->r[16] + 96);
    *W(c->r[16] + 100) = c->r[6] + *W(c->r[16] + 108);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[6] = (uint32_t)S16(c->r[16] + 22);
    *W(c->r[29] + 20) = c->r[31];
    if ((int32_t)ARG(0) < (int32_t)c->r[6]) {
        if (S8(c->r[16] + 77) == 0) { ARG(0) = c->r[16]; f_08861848(c); }
        frame_s0_out_tails474(c);
        return;
    }
    c->r[5] = *B(c->r[16] + 7) + 1;
    *B(c->r[16] + 73) = 0;
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    ARG(0) = c->r[16]; f_0887C614(c);
    c->r[5] = (uint32_t)S8(0x08E75910u + 38);
    ARG(0) = (uint32_t)(int32_t)(int16_t)((uint32_t)S8(0x092E1228u + 13) | (uint32_t)S8(0x092E1228u + 14));
    ARG(0) = (uint32_t)(int32_t)(int16_t)(ARG(0) | c->r[5]);
    if (ARG(0) != 0) {
        ARG(0) = c->r[16]; f_0886469C(c);
    } else {
        ARG(0) = (uint32_t)S16(c->r[16] + 82);
        c->r[5] = (uint32_t)S8(c->r[16] + 697);
        *H(c->r[16] + 82) = (uint16_t)((ARG(0) & 0xFF) | 0x7000);
        *B(c->r[16] + 11) = (uint8_t)c->r[5];
        *B(c->r[16] + 644) = 2;
        ARG(0) = c->r[16]; c->r[5] = 0x20;
        f_088616EC(c);
    }
    frame_s0_out_tails474(c);
}

/* (fighter): 0x08861848; at a +77 hit 0x0886A6D4 with 0x50 (0x51 with +193): when it fails the next
 * step at +7; otherwise the facing +11 set (away from the layer 0x092E88A0 past 0xC0 with +373, else from
 * the +362 pad bit 1) and step 5 with 1 (with +193), or step 3 turned round with 0. */
SFA_FUNC(0899C614, hit_turn_50) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    if (S8(c->r[16] + 77) == 0) { frame_s0_out_tails474(c); return; }
    c->r[5] = S8(c->r[16] + 193) != 0 ? 0x51 : 0x50;
    ARG(0) = c->r[16]; f_0886A6D4(c);
    if (c->r[2] == 0) {
        *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
        frame_s0_out_tails474(c);
        return;
    }
    if (S8(c->r[16] + 373) != 0) {
        ARG(0) = c->r[16]; f_08821330(c);
        *B(c->r[16] + 11) = 0;
        ARG(0) = ((uint32_t)S16(0x092E88A0u + 18) + 0xC0) & 0xFFFF;
        c->r[5] = (uint32_t)S16(c->r[16] + 18);
        *B(c->r[16] + 11) = (int32_t)ARG(0) < (int32_t)c->r[5] ? 0 : 1;
    } else {
        ARG(0) = *H(c->r[16] + 362);
        if (ARG(0) & 3) *B(c->r[16] + 11) = (ARG(0) & 1) ? 1 : 0;
    }
    c->r[5] = (uint32_t)S8(c->r[16] + 193);
    *B(c->r[16] + 7) = 5;
    if (c->r[5] != 0) {
        c->r[5] = 1;
    } else {
        c->r[5] = *B(c->r[16] + 11) ^ 1;
        *B(c->r[16] + 7) = 3;
        *B(c->r[16] + 11) = (uint8_t)c->r[5];
        c->r[5] = 0;
    }
    ARG(0) = c->r[16]; f_088616EC(c);
    frame_s0_out_tails474(c);
}

/* (fighter): by +77: a negative one with +75 set and a +0x338 hold is the next step at +7 (0x0886CA2C
 * with +194 + 7, 0x08837098, the hold cleared, the 8 bytes at +0x388 copied to +0x378, +895 set,
 * 0x089A0454, 0x089A04A4 and step +194 + 0x15), with no hold 0x089A0194, with +75 clear 0x089A0308;
 * otherwise 0x089A0194 (positive) or 0x089A0308 (0). */
SFA_FUNC(089A01C0, hold_release_step) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    if ((int32_t)ARG(0) >= 0) {
        if (ARG(0) == 0) { ARG(0) = c->r[16]; f_089A0308(c); }
        else { ARG(0) = c->r[16]; f_089A0194(c); }
        tail_s0_s1_tails474(c);
        return;
    }
    c->r[17] = c->r[16] + 0x334;
    if (S8(c->r[16] + 75) < 0) {
        ARG(0) = c->r[16]; f_089A0308(c);
    } else if (S8(c->r[17] + 4) == 0) {
        ARG(0) = c->r[16]; f_089A0194(c);
    } else {
        c->r[5] = (uint32_t)S8(c->r[16] + 194) + 7;
        *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
        ARG(0) = c->r[16]; f_0886CA2C(c);
        ARG(0) = c->r[16]; f_08837098(c);
        *B(c->r[17] + 4) = 0;
        for (int k = 0; k < 8; k++) *B(c->r[16] + 0x378 + k) = *B(c->r[16] + 0x388 + k);
        *B(c->r[16] + 895) = 1;
        ARG(0) = c->r[16]; f_089A0454(c);
        ARG(0) = c->r[16]; f_089A04A4(c);
        c->r[5] = ((uint32_t)S8(c->r[16] + 194) + 0x15) & 0xFFFF;
        ARG(0) = c->r[16]; f_088616EC(c);
    }
    tail_s0_s1_tails474(c);
}

/* (fighter): the next step at +7, faces +697, +235 set, 0x08863114; at +194 2 with pad +290 bit 2
 * 0x0886CA2C (1) and step 0x1F; otherwise (step 2 for +194 2) 0x0886CA2C (+194) and 0x08861674 with
 * +194 * 2 + 6, one on (with +373, or +386 not 1) when the +194 half of 0x08A5FEDA is under +508, (with
 * +386 at 1) when +290 bit 1 is clear. */
SFA_FUNC(0891494C, step_by_194_and_508_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 1;
    *B(c->r[16] + 11) = (uint8_t)c->r[5];
    *B(c->r[16] + 235) = 1;
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; f_08863114(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[5] = ARG(0);
    if (ARG(0) == 2) {
        if (*H(c->r[16] + 290) & 2) {
            ARG(0) = c->r[16]; c->r[5] = 1;
            f_0886CA2C(c);
            ARG(0) = c->r[16]; c->r[5] = 0x1F;
            f_08861674(c);
            tail_s0_s1_tails474(c);
            return;
        }
        *B(c->r[16] + 7) = 2;
        c->r[5] = ARG(0);
    }
    ARG(0) = c->r[16]; f_0886CA2C(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[6] = (uint32_t)S8(c->r[16] + 373);
    c->r[5] = ((ARG(0) << 1) + 6) & 0xFFFF;
    int by_508 = c->r[6] != 0;
    if (!by_508) {
        c->r[6] = (uint32_t)S8(c->r[16] + 386);
        by_508 = c->r[6] != c->r[17];
    }
    c->r[6] = 0x08A60000u;
    if (by_508) {
        ARG(0) = (uint32_t)S16(ARG(0) + ARG(0) + 0x08A5FEDAu);
        c->r[6] = (uint32_t)S16(c->r[16] + 508);
        if ((int32_t)ARG(0) < (int32_t)c->r[6]) c->r[5] = (c->r[5] + 1) & 0xFFFF;
    } else {
        ARG(0) = *H(c->r[16] + 290) & 1;
        if (ARG(0) == 0) c->r[5] = (c->r[5] + 1) & 0xFFFF;
    }
    ARG(0) = c->r[16]; f_08861674(c);
    tail_s0_s1_tails474(c);
}

/* (fighter): the same with its table at 0x08AA3CDC. */
SFA_FUNC(089B1A84, charge_release_3cdc) {
    static const uint32_t b[4] = { 0x089B1B5Cu, 0x089B1B70u, 0x089B1B84u, 0x089B1B9Cu };
    charge_release_at(c, 0x08AA3CDCu, b);
}

/* (fighter): 0x08861848 until +75 bit 0x80; then 0x0886A6D4 with 0x5B (0x5C with +193): when it fails
 * the next step and 0x2E; otherwise step 3 with the facing +11 set (towards the 0x08821330 partner past
 * 0xC0 with +373, else from the +362 pad bit 2) and step 0, or with +193 step 5 turned round with 192 at
 * +240, +0x342 clear and step 1. */
SFA_FUNC(089126E8, start_turn_5b) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    if ((c->r[5] & 0x80) == 0) {
        f_08861848(c);
        frame_s0_out_tails474(c);
        return;
    }
    c->r[5] = S8(c->r[16] + 193) != 0 ? 0x5C : 0x5B;
    ARG(0) = c->r[16]; f_0886A6D4(c);
    if (c->r[2] == 0) {
        *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
        ARG(0) = c->r[16]; c->r[5] = 0x2E;
        f_088616EC(c);
        frame_s0_out_tails474(c);
        return;
    }
    *B(c->r[16] + 7) = 3;
    if (S8(c->r[16] + 373) != 0) {
        ARG(0) = c->r[16]; f_08821330(c);
        ARG(0) = (uint32_t)S16(c->r[2] + 18) + 0xC0;
        c->r[5] = (uint32_t)S16(c->r[16] + 18);
        *B(c->r[16] + 11) = (int32_t)ARG(0) < (int32_t)c->r[5] ? 1 : 0;
    } else {
        ARG(0) = *H(c->r[16] + 362);
        if (ARG(0) & 3) *B(c->r[16] + 11) = (ARG(0) & 2) ? 1 : 0;
    }
    c->r[5] = (uint32_t)S8(c->r[16] + 193);
    if (c->r[5] == 0) {
        ARG(0) = c->r[16]; c->r[5] = 0;
        f_088616EC(c);
    } else {
        *H(c->r[16] + 240) = 0xC0;
        *H(c->r[16] + 0x342) = 0;
        *B(c->r[16] + 7) = 5;
        *B(c->r[16] + 11) = (uint8_t)(*B(c->r[16] + 11) ^ 1);
        ARG(0) = c->r[16]; c->r[5] = 1;
        f_088616EC(c);
    }
    frame_s0_out_tails474(c);
}

/* (fighter, +92 the target): 0x0891B9E0; with +75 negative the next step in the air (+100 0x90000, +108
 * -0x6000) towards the target (+96 the gap << 12 with +0x33D, else 0xE0000 / -0x8000 turned for the
 * facing) and step 0x23; otherwise a +123 hit on a live target (+117 not 0xFF) sets +0x33D to 0xFF, the
 * x speeds stop within 36 of it, and 0x08861848. */
SFA_FUNC(0891AA00, leap_at_target) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_0891B9E0(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 75);
    ARG(0) = *W(c->r[16] + 92);
    if ((int32_t)c->r[5] < 0) {
        *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
        *B(c->r[16] + 73) = 1;
        *W(c->r[16] + 100) = 0x90000;
        *W(c->r[16] + 108) = 0xFFFFA000u;
        if (*B(c->r[16] + 0x33D) != 0) {
            ARG(0) = (uint32_t)S16(ARG(0) + 18);
            c->r[5] = (uint32_t)S16(c->r[16] + 18);
            *W(c->r[16] + 104) = 0;
            *W(c->r[16] + 96) = (ARG(0) - c->r[5]) << 12;
        } else {
            *W(c->r[16] + 96) = 0xE0000;
            *W(c->r[16] + 104) = 0xFFFF8000u;
            if (*B(c->r[16] + 11) == 0) {
                *W(c->r[16] + 96) = 0 - *W(c->r[16] + 96);
                *W(c->r[16] + 104) = 0 - *W(c->r[16] + 104);
            }
        }
        ARG(0) = c->r[16]; c->r[5] = 0x23;
        f_088616EC(c);
    } else {
        if (S8(c->r[16] + 123) != 0 && *B(ARG(0) + 117) != 0xFF) {
            *B(c->r[16] + 0x33D) = 0xFF;
            *B(c->r[16] + 123) = 0;
        }
        ARG(0) = (uint32_t)S16(ARG(0) + 18);
        c->r[5] = (uint32_t)S16(c->r[16] + 18);
        if (ARG(0) - c->r[5] + 0x24 < 0x49u) {
            *W(c->r[16] + 104) = 0;
            *W(c->r[16] + 96) = 0;
        }
        ARG(0) = c->r[16]; f_08861848(c);
    }
    frame_s0_out_tails474(c);
}

/* (fighter): the same as 0x089924AC. */
SFA_FUNC(089987FC, start_turn_5b_d) {
    static const uint32_t b[7] = { 0x0899882Cu, 0x0899884Cu, 0x089988A8u, 0x089988B0u, 0x089988F0u,
                                   0x089988F8u, 0x08998914u };
    start_turn_5b_at(c, b);
}

/* (fighter): with +75 negative 0x0886469C and 0x088D3EC0; a negative +77 asks 0x0886BE50 (1: back to step 0 with +567
 * clear); without +373 a +123 hit with pad +760 at 0x20 (& 0x70) and no +752 direction starts the dash
 * (the next step, +123 clear, +194 1, +235 set, faces +697, 0x08863114, 0x0886CA2C (+194), +96 0x100000,
 * 0x088D3140, step 0x1F); otherwise 0x0886BB1C (taken: step 0 with +567 -1) and 0x088D3EC0. */
SFA_FUNC(089B88F0, dash_or_guard) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) {
        f_0886469C(c);
        ARG(0) = c->r[16]; f_088D3EC0(c);
        frame_s0_out_tails474(c);
        return;
    }
    if (S8(c->r[16] + 77) < 0) {
        ARG(0) = c->r[16]; f_0886BE50(c);
        ARG(0) = 1;
        if (c->r[2] == ARG(0)) {
            *B(c->r[16] + 7) = 0;
            *B(c->r[16] + 567) = 0;
            frame_s0_out_tails474(c);
            return;
        }
    }
    int dash = 0;
    if (S8(c->r[16] + 373) == 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 123);
        if (ARG(0) != 0) {
            c->r[5] = 0x20;
            dash = (*H(c->r[16] + 760) & 0x70) == c->r[5] && (*H(c->r[16] + 752) & 0xF) == 0;
        }
    }
    if (dash) {
        c->r[5] = 1;
        *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
        *B(c->r[16] + 123) = 0;
        ARG(0) = (uint32_t)S8(c->r[16] + 697);
        *B(c->r[16] + 194) = 1;
        *B(c->r[16] + 235) = 1;
        *B(c->r[16] + 11) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; f_08863114(c);
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        ARG(0) = c->r[16]; f_0886CA2C(c);
        *W(c->r[16] + 96) = 0x100000;
        *W(c->r[16] + 104) = 0;
        ARG(0) = c->r[16]; f_088D3140(c);
        ARG(0) = c->r[16]; c->r[5] = 0x1F;
        f_08861674(c);
        frame_s0_out_tails474(c);
        return;
    }
    ARG(0) = c->r[16]; f_0886BB1C(c);
    ARG(0) = 0xFFFFFFFFu;
    if (c->r[2] != 0) {
        *B(c->r[16] + 7) = 0;
        *B(c->r[16] + 567) = 0xFF;
    }
    ARG(0) = c->r[16]; f_088D3EC0(c);
    frame_s0_out_tails474(c);
}

/* (fighter): 0x08861848 and +237 1 (-1 without +81); a +77 of 2 clears it and sets +573 from 0x08A66E00
 * by the 0x0886E294 pick (+81) or +194; without +77 (and +76 not 1, +237 cleared either way)
 * 0x08923864 and, landed, the next step, 0x0887C614, the bounce (+100 0x28000, +108 -0x3000, +96/+104
 * 0xA0000 / -0x1000 the facing way) and step +194 + 0x20. */
SFA_FUNC(089224F0, land_bounce_by_77) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 81);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    c->r[5] = c->r[5] != 0 ? 1 : 0xFFFFFFFFu;
    *B(c->r[16] + 237) = (uint8_t)c->r[5];
    if (ARG(0) != 0) {
        c->r[5] = 2;
        if (ARG(0) == c->r[5]) {
            *B(c->r[16] + 237) = 0;
            ARG(0) = c->r[16]; f_0886E294(c);
            c->r[5] = (uint32_t)S8(c->r[16] + 81);
            ARG(0) = c->r[5] != 0 ? c->r[2] : (uint32_t)S8(c->r[16] + 194);
            c->r[5] = 0x08A66E00u;
            *B(c->r[16] + 573) = (uint8_t)S8(ARG(0) + c->r[5]);
        }
        frame_s0_out_tails474(c);
        return;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 76);
    c->r[5] = 1;
    *B(c->r[16] + 237) = 0;
    if (ARG(0) != c->r[5]) {
        ARG(0) = c->r[16]; f_08923864(c);
        ARG(0) = (uint32_t)S16(c->r[16] + 132) & 0xFFFF;
        c->r[5] = (uint32_t)S16(c->r[16] + 22) & 0xFFFF;
        if (!((int32_t)ARG(0) < (int32_t)c->r[5])) {
            c->r[5] = *B(c->r[16] + 7) + 1;
            *B(c->r[16] + 7) = (uint8_t)c->r[5];
            ARG(0) = c->r[16]; f_0887C614(c);
            *W(c->r[16] + 100) = 0x28000;
            *W(c->r[16] + 108) = 0xFFFFD000u;
            if (*B(c->r[16] + 11) != 0) {
                *W(c->r[16] + 96) = 0xA0000;
                *W(c->r[16] + 104) = 0xFFFFF000u;
            } else {
                *W(c->r[16] + 96) = 0xFFF60000u;
                *W(c->r[16] + 104) = 0x1000;
            }
            c->r[5] = ((uint32_t)S8(c->r[16] + 194) + 0x20) & 0xFFFF;
            ARG(0) = c->r[16]; f_088616EC(c);
        }
    }
    frame_s0_out_tails474(c);
}

/* (fighter, +92 the partner): step 0 takes its speeds from the first (second for character 0x13) row
 * of 0x08A79394, airborne, then 0x08861848; step 1 waits for 0x0894CAF4 (not while +77) and lands on
 * the floor (+132) with the next step, 0x0887C614 and 0x0886163C (0x11); step 2 sets the partner's +543
 * to 5 and 0x0894CBCC once +75 goes negative; otherwise 0x08861848. */
SFA_FUNC(0894C434, leap_land_steps) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[7] = *W(c->r[16] + 92);
    c->r[5] = *B(c->r[16] + 7);
    c->r[6] = 0;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = 1;
    if (c->r[5] == 0) {
        c->r[5] = 1;
        c->r[7] = (uint32_t)S8(c->r[16] + 338);
        *B(c->r[16] + 7) = 1;
        if (c->r[7] == 0x13) c->r[6] = 4;
        c->r[5] = ARG(0);
        c->r[6] = (c->r[6] << 2) + 0x08A79394u;
        *W(c->r[16] + 96) = *W(c->r[6]);
        *W(c->r[16] + 104) = *W(c->r[6] + 4);
        c->r[7] = *W(c->r[6] + 8);
        *W(c->r[16] + 100) = c->r[7];
        *B(c->r[16] + 73) = (uint8_t)c->r[5];
        c->r[6] = *W(c->r[6] + 12);
        *W(c->r[16] + 108) = c->r[6];
        ARG(0) = c->r[16]; f_08861848(c);
    } else if (c->r[5] == ARG(0)) {
        int fall = 1;
        if (S8(c->r[16] + 77) == 0) {
            ARG(0) = c->r[16]; f_0894CAF4(c);
            fall = c->r[2] == 0;
        }
        if (fall) {
            ARG(0) = c->r[16]; f_08861848(c);
        } else {
            ARG(0) = (uint32_t)S16(c->r[16] + 132);
            c->r[5] = (int32_t)ARG(0) < (int32_t)(uint32_t)S16(c->r[16] + 22);
            if (c->r[5] == 0) {
                *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
                *W(c->r[16] + 20) = ARG(0) << 16;
                *B(c->r[16] + 73) = 0;
                ARG(0) = c->r[16]; f_0887C614(c);
                ARG(0) = c->r[16]; c->r[5] = 0x11;
                f_0886163C(c);
            }
        }
    } else if (c->r[5] == 2) {
        if (S8(c->r[16] + 75) < 0) {
            *B(c->r[7] + 543) = 5;
            ARG(0) = c->r[16]; f_0894CBCC(c);
        } else {
            ARG(0) = c->r[16]; f_08861848(c);
        }
    } else {
        ARG(0) = 2;
    }
    frame_s0_out_tails474(c);
}

/* (fighter): step 1, +235 set, faces +697, 0x08863114, 0x0886CA2C (+194) and 0x08861674 with +194 * 2 +
 * 6: with pad +290 bit 2 it is 0x1F with a 16 step the facing way for +194 2 (step 3) or 0x1E (step 2);
 * otherwise one on (with +373 or +386 not above 0) when the +194 half of 0x08A45404 is under +508, or
 * (else) when +290 bit 1 is clear, the 16 step also for 0xB; +194 0 is just 6. */
SFA_FUNC(088F26E8, attack_step_by_pad) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 235) = 1;
    *B(c->r[16] + 7) = 1;
    *B(c->r[16] + 11) = (uint8_t)c->r[5];
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; f_08863114(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; f_0886CA2C(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = (c->r[5] << 1) + 6;
    if (c->r[5] != 0) {
        c->r[6] = *H(c->r[16] + 290);
        if (c->r[6] & 2) {
            if (c->r[5] == 2) {
                *B(c->r[16] + 7) = 3;
                c->r[5] = (uint32_t)S16(c->r[16] + 18);
                ARG(0) = *B(c->r[16] + 11) != 0 ? 0x10 : 0xFFFFFFF0u;
                *H(c->r[16] + 18) = (uint16_t)(c->r[5] + ARG(0));
                ARG(0) = 0x1F;
            } else {
                *B(c->r[16] + 7) = 2;
                ARG(0) = 0x1E;
            }
        } else {
            c->r[7] = (uint32_t)S8(c->r[16] + 373);
            int by_508 = c->r[7] != 0;
            if (!by_508) {
                c->r[7] = (uint32_t)S8(c->r[16] + 386);
                by_508 = !((int32_t)c->r[7] > 0);
            }
            if (by_508) {
                c->r[6] = 0x08A40000u;
                c->r[5] = (uint32_t)S16(c->r[5] + c->r[5] + 0x08A45404u);
                c->r[6] = (uint32_t)S16(c->r[16] + 508);
                if ((int32_t)c->r[5] < (int32_t)c->r[6]) ARG(0) += 1;
            } else {
                c->r[5] = c->r[6] & 1;
                if (c->r[5] == 0) ARG(0) += 1;
            }
            c->r[5] = 0xB;
            if (ARG(0) == c->r[5]) {
                c->r[5] = (uint32_t)S16(c->r[16] + 18);
                c->r[6] = *B(c->r[16] + 11) != 0 ? 0x10 : 0xFFFFFFF0u;
                *H(c->r[16] + 18) = (uint16_t)(c->r[5] + c->r[6]);
            }
        }
    }
    c->r[5] = ARG(0) & 0xFFFF;
    ARG(0) = c->r[16]; f_08861674(c);
    frame_s0_out_tails474(c);
}



void f_08821330(Cpu *c);
void f_08821368(Cpu *c);
void f_0886163C(Cpu *c);
void f_08861674(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08863114(Cpu *c);
void f_0886A6D4(Cpu *c);
void f_0886B144(Cpu *c);
void f_0886B68C(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0886E17C(Cpu *c);
void f_0886E294(Cpu *c);
void f_0886E3CC(Cpu *c);
void f_0887335C(Cpu *c);
void f_0887DD30(Cpu *c);
void f_088D3A64(Cpu *c);

static void frame_s0_out_tails475(Cpu *c) {
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails475(Cpu *c) {
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* Two copies: (fighter): +543 2 and 0x08861848; a negative +77 is step 3 in the air (+96/+100 from the +194 rows of
 * the table and 12 bytes on, +104 -0x8000, +108 -0x6000); a +77 of 2 (cleared) a slide (+96 0x80000, +104
 * -0x8000); without +77 a +237 hit (cleared) sets +573 from 24 bytes on (by the 0x0886E294 pick with
 * +81, else +194), else the slide runs (+16 by +96 the facing way, slowed by +104 until it stops). */
static void slide_by_77_at(Cpu *c, uint32_t rows, const uint32_t *b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    *B(c->r[16] + 543) = 2;
    c->r[31] = b[0]; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if ((int32_t)ARG(0) < 0) {
        *B(c->r[16] + 7) = 3;
        *W(c->r[16] + 104) = 0xFFFF8000u;
        *W(c->r[16] + 108) = 0xFFFFA000u;
        ARG(0) = (uint32_t)S8(c->r[16] + 194) << 2;
        *W(c->r[16] + 96) = *W(ARG(0) + rows);
        *W(c->r[16] + 100) = *W(ARG(0) + rows + 0xC);
        tail_s0_s1_tails475(c);
        return;
    }
    if (ARG(0) == c->r[17]) {
        *B(c->r[16] + 77) = 0;
        *W(c->r[16] + 96) = 0x80000;
        *W(c->r[16] + 104) = 0xFFFF8000u;
        ARG(0) = (uint32_t)S8(c->r[16] + 77);
    }
    if (ARG(0) == 0) {
        if (S8(c->r[16] + 237) != 0) {
            *B(c->r[16] + 237) = 0;
            ARG(0) = c->r[16]; c->r[31] = b[1]; f_0886E294(c);
            ARG(1) = (uint32_t)S8(c->r[16] + 81);
            ARG(0) = ARG(1) != 0 ? c->r[2] : (uint32_t)S8(c->r[16] + 194);
            ARG(1) = rows + 0x18;
            *B(c->r[16] + 573) = (uint8_t)S8(ARG(0) + ARG(1));
        } else {
            ARG(2) = *B(c->r[16] + 11);
            ARG(1) = *W(c->r[16] + 96);
            ARG(0) = *W(c->r[16] + 16);
            *W(c->r[16] + 16) = ARG(2) != 0 ? ARG(0) + ARG(1) : ARG(0) - ARG(1);
            ARG(0) = ARG(1) + *W(c->r[16] + 104);
            *W(c->r[16] + 96) = ARG(0);
            if ((int32_t)ARG(0) < 0) {
                *W(c->r[16] + 104) = 0;
                *W(c->r[16] + 96) = 0;
            }
        }
    }
    tail_s0_s1_tails475(c);
}

/* (fighter): the next step at +7, faces +697, +235 set, 0x08863114, 0x0886CA2C (+194); then
 * 0x08861674 with +194 * 2 + 6, one on with +386 at 1 (no +373) or when the +194 half of 0x08A92516 is
 * under +508; at +194 2 with pad +290 bit 2 instead a hop (step 2, +100 0x40000, +108 -0x6000, +96
 * 0x36000 the facing way) and 0x1F. */
SFA_FUNC(0897B1C0, attack_or_hop_2516) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 1;
    *B(c->r[16] + 11) = (uint8_t)c->r[5];
    *B(c->r[16] + 235) = 1;
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; f_08863114(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; f_0886CA2C(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    c->r[6] = (uint32_t)S8(c->r[16] + 373);
    ARG(0) = ((c->r[5] << 1) + 6) & 0xFFFF;
    if (c->r[6] == 0 && (uint32_t)S8(c->r[16] + 386) == c->r[17]) {
        ARG(0) = (ARG(0) + 1) & 0xFFFF;
    } else {
        c->r[7] = 0x08A90000u;
        c->r[6] = (int32_t)(uint32_t)S16(c->r[5] + c->r[5] + 0x08A92516u) < (int32_t)(uint32_t)S16(c->r[16] + 508);
        if (c->r[6] != 0) ARG(0) = (ARG(0) + 1) & 0xFFFF;
    }
    c->r[6] = 2;
    if (c->r[5] == c->r[6] && (*H(c->r[16] + 290) & 2)) {
        *B(c->r[16] + 7) = 2;
        *W(c->r[16] + 100) = 0x40000;
        *W(c->r[16] + 108) = 0xFFFFA000u;
        *W(c->r[16] + 96) = *B(c->r[16] + 11) != 0 ? 0x36000 : 0xFFFCA000u;
        *W(c->r[16] + 104) = 0;
        ARG(0) = 0x1F;
    }
    c->r[5] = ARG(0);
    ARG(0) = c->r[16]; f_08861674(c);
    tail_s0_s1_tails475(c);
}

/* (fighter): the slide with its rows at 0x08A49790. */
SFA_FUNC(088F9260, slide_by_77_9260) {
    static const uint32_t b[2] = { 0x088F9280u, 0x088F9318u };
    slide_by_77_at(c, 0x08A49790u, b);
}

/* (fighter): 0x08861848 until +75 goes negative; then 0x0886A6D4 with 4 (1 at +194 0): when it fails
 * the next step with 1; otherwise step 3, 0x0886CA2C (3), the facing set (towards the 0x08821330
 * partner past 0xC0 with +373, else from the +362 pad bit 2) and turned round with 4, or with +193 6. */
SFA_FUNC(0893FE2C, start_turn_by_194) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] >= 0) {
        f_08861848(c);
        frame_s0_out_tails475(c);
        return;
    }
    c->r[5] = S8(c->r[16] + 194) == 0 ? 1 : 4;
    ARG(0) = c->r[16]; f_0886A6D4(c);
    if (c->r[2] == 0) {
        c->r[5] = *B(c->r[16] + 7) + 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        ARG(0) = c->r[16]; c->r[5] = 1;
        f_088616EC(c);
        frame_s0_out_tails475(c);
        return;
    }
    *B(c->r[16] + 7) = 3;
    ARG(0) = c->r[16]; c->r[5] = 3;
    f_0886CA2C(c);
    int by_partner = S8(c->r[16] + 373) != 0;
    if (by_partner) {
        ARG(0) = c->r[16]; f_08821330(c);
        *B(c->r[16] + 11) = 0;
        ARG(0) = ((uint32_t)S16(c->r[2] + 18) + 0xC0) & 0xFFFF;
        c->r[5] = (uint32_t)S16(c->r[16] + 18) & 0xFFFF;
        c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
        if (c->r[5] != 0) *B(c->r[16] + 11) = (uint8_t)(*B(c->r[16] + 11) + 1);
    } else {
        ARG(0) = *H(c->r[16] + 362);
        if (ARG(0) & 3) {
            *B(c->r[16] + 11) = 0;
            if (ARG(0) & 2) *B(c->r[16] + 11) = (uint8_t)(*B(c->r[16] + 11) + 1);
        }
    }
    c->r[5] = (uint32_t)S8(c->r[16] + 193);
    ARG(0) = c->r[16];
    if (c->r[5] == 0) {
        c->r[5] = *B(c->r[16] + 11) ^ 1;
        *B(c->r[16] + 11) = (uint8_t)c->r[5];
        c->r[5] = 4;
        c->r[31] = by_partner ? 0x0893FEDCu : 0x0893FF38u; f_088616EC(c);
    } else {
        c->r[5] = 6;
        c->r[31] = by_partner ? 0x0893FEECu : 0x0893FF48u; f_088616EC(c);
    }
    frame_s0_out_tails475(c);
}

/* (fighter): the partner block picked by +594's lowest bit (0x092E3EA0 / 0x092E4338 / 0x092E47D0 /
 * 0x092E4C68) kept at +92; it slides (+16 by +96 the facing way, slowed by +104 to a stop); a negative
 * +77 is the next step with the partner's +698 set, 0x0887DD30 (0xB7), 0x0886B144 (+194 + 0xB8), the
 * fighter at +24 of 0x09358410 and 0x0887335C on the partner; a positive one (cleared) 0x0886B68C and
 * 0x0886E3CC (8, 4) on both; then 0x08861848 and 0x0886E17C. */
SFA_FUNC(0894B10C, push_partner_by_594) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[7] = (uint32_t)S8(c->r[16] + 594);
    c->r[6] = *W(c->r[16] + 16);
    c->r[5] = *W(c->r[16] + 96);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (c->r[7] & 1) c->r[17] = 0x092E3EA0u;
    else if (c->r[7] & 2) c->r[17] = 0x092E4338u;
    else if (c->r[7] & 4) c->r[17] = 0x092E47D0u;
    else if (c->r[7] & 8) c->r[17] = 0x092E4C68u;
    c->r[8] = c->r[7] & 4;
    c->r[7] = *B(c->r[16] + 11);
    *W(c->r[16] + 92) = c->r[17];
    c->r[6] = c->r[7] != 0 ? c->r[6] + c->r[5] : c->r[6] - c->r[5];
    *W(c->r[16] + 16) = c->r[6];
    c->r[6] = *W(c->r[16] + 104);
    c->r[5] += c->r[6];
    *W(c->r[16] + 96) = c->r[5];
    if ((int32_t)c->r[5] < 0) {
        *W(c->r[16] + 96) = 0;
        *W(c->r[16] + 104) = 0;
    }
    if ((int32_t)ARG(0) < 0) {
        *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
        *B(c->r[17] + 698) = 1;
        ARG(0) = c->r[16]; c->r[5] = 0xB7;
        f_0887DD30(c);
        c->r[5] = (uint32_t)S8(c->r[16] + 194) + 0xB8;
        ARG(0) = c->r[16]; f_0886B144(c);
        *W(0x09358410u + 24) = c->r[16];
        ARG(0) = c->r[17]; f_0887335C(c);
    } else {
        c->r[5] = ARG(0) + 0xB7;
        if (ARG(0) != 0) {
            *B(c->r[16] + 77) = 0;
            ARG(0) = c->r[16]; f_0886B68C(c);
            ARG(0) = c->r[16]; c->r[5] = 8; c->r[6] = 4;
            f_0886E3CC(c);
            ARG(0) = c->r[17]; c->r[5] = 8; c->r[6] = 4;
            f_0886E3CC(c);
        }
    }
    ARG(0) = c->r[16]; f_08861848(c);
    ARG(0) = c->r[16]; f_0886E17C(c);
    tail_s0_s1_tails475(c);
}

/* (fighter): unless paused (+36, +28 of 0x092E1228: 0x08861848) the next phase at +6 with step 0, 60
 * at +0x53, and the CPU's next move: +692 - 1 or a roll of 0x08A70660; outside mode +79 kept, else move
 * 1 rerolled as a roll mod 5 (one on when above 0); move 1 is 5 while paused (+13 or +38 of
 * 0x08E75910); +78 the move and 0x0886163C with its half of 0x08A70670. */
SFA_FUNC(08933D34, cpu_pick_move_c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 0x092E1228u;
    c->r[5] = (uint32_t)S8(c->r[17] + 36);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0 || S8(c->r[17] + 28) != 0) {
        ARG(0) = c->r[16]; f_08861848(c);
        tail_s0_s1_tails475(c);
        return;
    }
    *B(c->r[16] + 7) = 0;
    *B(c->r[16] + 6) = (uint8_t)(*B(c->r[16] + 6) + 1);
    *B(c->r[16] + 0x53) = 0x3C;
    ARG(0) = (uint32_t)(int32_t)(int8_t)((uint32_t)S8(c->r[16] + 692) - 1);
    if ((int32_t)ARG(0) < 0) {
        f_08821368(c);
        c->r[5] = 0x08A70660u;
        ARG(0) = (uint32_t)(int32_t)(int8_t)((uint32_t)S8((c->r[2] & 0xF) + c->r[5]) - 1);
    }
    c->r[5] = (uint32_t)S8(c->r[17] + 79);
    if (c->r[5] != 0) {
        c->r[5] = 1;
        if (ARG(0) == c->r[5]) {
            f_08821368(c);
            ARG(0) = 5;
            DIV(c, c->r[2], ARG(0));
            ARG(0) = (uint32_t)(int32_t)(int8_t)c->hi;
            if ((int32_t)ARG(0) > 0) ARG(0) = (uint32_t)(int32_t)(int8_t)(ARG(0) + 1);
        }
    }
    *B(c->r[16] + 692) = (uint8_t)ARG(0);
    c->r[6] = (uint32_t)S8(0x08E75910u + 38);
    c->r[5] = (uint32_t)S8(c->r[17] + 13) | c->r[6];
    if (c->r[5] != 0) {
        c->r[5] = 1;
        if (ARG(0) == c->r[5]) ARG(0) = 5;
    }
    c->r[5] = ARG(0) + ARG(0);
    *B(c->r[16] + 78) = (uint8_t)ARG(0);
    c->r[5] = *H(c->r[5] + 0x08A70670u);
    ARG(0) = c->r[16]; f_0886163C(c);
    tail_s0_s1_tails475(c);
}

/* (fighter): the next step, faces +697, +235 set, 0x08863114, 0x0886CA2C (+194), then 0x088D3A64 with
 * the strength: with +386 at 1 (no +373) +194 * 2 + 6 (one on with pad +290 bit 1 clear, and at +194 2
 * then a step-2 dash at 0x80000 the facing way); otherwise by +194 and +508: 0 is 6 (+508 under 48) or
 * 7, 1 is 8 or 9, 2 is 0xA (under 42) or the dash with 0xB, negatives 1 and others 0. */
SFA_FUNC(089B8D8C, strength_by_508_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 1;
    ARG(0) = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 235) = 1;
    *B(c->r[16] + 11) = (uint8_t)ARG(0);
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; f_08863114(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; f_0886CA2C(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    int dash = 0;
    if (S8(c->r[16] + 373) == 0 && (uint32_t)S8(c->r[16] + 386) == c->r[17]) {
        c->r[6] = *H(c->r[16] + 290) & 1;
        ARG(0) = c->r[5] + c->r[5] + 6;
        if (c->r[6] == 0) {
            ARG(0) += 1;
            if (c->r[5] == 2) dash = 1;
        }
    } else {
        int32_t k = (int32_t)c->r[5];
        ARG(0) = k < 2;
        if (k == 0) ARG(0) = (int32_t)(uint32_t)S16(c->r[16] + 508) < 48 ? 6 : 7;
        else if (k < 0) ARG(0) = 1;
        else if (k == 1) ARG(0) = (int32_t)(uint32_t)S16(c->r[16] + 508) < 48 ? 8 : 9;
        else if (k == 2) {
            if ((int32_t)(uint32_t)S16(c->r[16] + 508) < 42) ARG(0) = 0xA;
            else { dash = 1; ARG(0) = 0xB; }
        } else ARG(0) = 0;
    }
    if (dash) {
        *B(c->r[16] + 7) = 2;
        *W(c->r[16] + 96) = 0x80000;
        *W(c->r[16] + 104) = 0;
        if (*B(c->r[16] + 11) == 0) *W(c->r[16] + 96) = 0 - *W(c->r[16] + 96);
    }
    c->r[5] = ARG(0);
    ARG(0) = c->r[16]; f_088D3A64(c);
    tail_s0_s1_tails475(c);
}



void f_0886163C(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08861A14(Cpu *c);
void f_08861BCC(Cpu *c);
void f_0886A6D4(Cpu *c);
void f_0886B144(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_0886DEC8(Cpu *c);
void f_0886E3CC(Cpu *c);
void f_0887DD30(Cpu *c);
void f_0894CBCC(Cpu *c);

static void frame_s0_out_tails476(Cpu *c) {
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails476(Cpu *c) {
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* The +82 wait run down, its end setting the fighter's bit (+337) in +11 of 0x092E1228. */
static void wait_82_then_flag(Cpu *c) {
    ARG(0) = (uint32_t)S16(c->r[16] + 82);
    if (ARG(0) != 0) {
        ARG(0) -= 1;
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
        if ((int16_t)ARG(0) == 0) {
            ARG(1) = 0x092E1228u;
            ARG(0) = 1u << ((uint32_t)S8(c->r[16] + 337) & 31);
            *B(ARG(1) + 11) = (uint8_t)((uint32_t)S8(ARG(1) + 11) | ARG(0));
        }
    }
}

/* (fighter, +92 the partner): outside move 7 (+692) the +82 wait and 0x08861848; in move 7 it walks
 * (+16 by +96) up to within 80 of the partner, then places itself 80 the facing side (-0xA0 facing
 * left), the next step, 0x0886163C (0x31) and 0x08861A14 (0x32, 0); later steps the +82 wait,
 * 0x08861848 and 0x08861BCC. */
SFA_FUNC(088F23BC, walk_to_partner) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 692);
    c->r[6] = 7;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != c->r[6]) {
        wait_82_then_flag(c);
        ARG(0) = c->r[16]; f_08861848(c);
        frame_s0_out_tails476(c);
        return;
    }
    c->r[5] = *B(c->r[16] + 7);
    ARG(0) = *W(c->r[16] + 92);
    if (c->r[5] != 0) {
        wait_82_then_flag(c);
        ARG(0) = c->r[16]; f_08861848(c);
        ARG(0) = c->r[16]; f_08861BCC(c);
        frame_s0_out_tails476(c);
        return;
    }
    ARG(0) = (uint32_t)S16(ARG(0) + 18);
    c->r[7] = (uint32_t)S16(c->r[16] + 18);
    c->r[6] = ARG(0) - c->r[7];
    if ((int32_t)c->r[6] < 0) c->r[6] = c->r[7] - ARG(0);
    c->r[7] = (int32_t)(c->r[6] + 0x50) < 161;
    if (c->r[7] == 0) {
        c->r[5] = *W(c->r[16] + 16);
        c->r[6] = *W(c->r[16] + 96);
        *W(c->r[16] + 16) = c->r[5] + c->r[6];
        ARG(0) = c->r[16]; f_08861848(c);
    } else {
        c->r[6] = *B(c->r[16] + 11);
        ARG(0) += 0x50;
        if (c->r[6] != 0) ARG(0) = (uint32_t)(int32_t)(int16_t)ARG(0) - 0xA0;
        *H(c->r[16] + 18) = (uint16_t)ARG(0);
        *B(c->r[16] + 7) = (uint8_t)(c->r[5] + 1);
        ARG(0) = c->r[16]; c->r[5] = 0x31;
        f_0886163C(c);
        ARG(0) = c->r[16]; c->r[5] = 0x32; c->r[6] = 0;
        f_08861A14(c);
    }
    frame_s0_out_tails476(c);
}

/* (fighter, +92 the partner): step 0 the next step with 0; step 1 once +75 goes negative 0x0886A6D4
 * (0xB5) (failing: the next step with 1) turned round (kept with pad +752 bit 2 and no +373) with 4 and
 * 0x0886DEC8; step 2 a +76 hit: positive the next step with 0x0886B144 (0xB5) and 0x0886E3CC (9, 8) on
 * both, negative (cleared) 0x0887DD30 (0xB6); steps 1 and 2 then 0x08861848 and 0x0886DDCC (0x0886DEC8
 * with +77); step 3 0x0894CBCC with +75 negative, else 0x08861848. */
SFA_FUNC(0894C908, grab_steps_b5) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 92);
    int tail = 0;
    if (ARG(0) == 0) {
        *B(c->r[16] + 7) = 1;
        ARG(0) = c->r[16]; c->r[5] = 0;
        f_088616EC(c);
    } else if (ARG(0) == 1) {
        c->r[5] = (uint32_t)S8(c->r[16] + 75);
        ARG(0) += 1;
        if ((int32_t)c->r[5] >= 0) {
            tail = 1;
        } else {
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            ARG(0) = c->r[16]; c->r[5] = 0xB5;
            f_0886A6D4(c);
            if (c->r[2] == 0) {
                c->r[5] = *B(c->r[16] + 7) + 1;
                *B(c->r[16] + 7) = (uint8_t)c->r[5];
                ARG(0) = c->r[16]; c->r[5] = 1;
                f_088616EC(c);
            } else {
                ARG(0) = *B(c->r[16] + 11) ^ 1;
                c->r[5] = (uint32_t)S8(c->r[16] + 373);
                if (c->r[5] != 0 || (*H(c->r[16] + 752) & 2) == 0) *B(c->r[16] + 11) = (uint8_t)ARG(0);
                ARG(0) = c->r[16]; c->r[5] = 4;
                f_088616EC(c);
                ARG(0) = c->r[16]; f_0886DEC8(c);
            }
        }
    } else if (ARG(0) == 2) {
        c->r[5] = (uint32_t)S8(c->r[16] + 76);
        if (c->r[5] != 0) {
            ARG(0) += 1;
            if ((int32_t)c->r[5] < 0) {
                *B(c->r[16] + 76) = 0;
                ARG(0) = c->r[16]; c->r[5] = 0xB6;
                f_0887DD30(c);
            } else {
                *B(c->r[16] + 7) = (uint8_t)ARG(0);
                ARG(0) = c->r[16]; c->r[5] = 0xB5;
                f_0886B144(c);
                ARG(0) = c->r[16]; c->r[5] = 9; c->r[6] = 8;
                f_0886E3CC(c);
                ARG(0) = c->r[17]; c->r[5] = 9; c->r[6] = 8;
                f_0886E3CC(c);
            }
        }
        tail = 1;
    } else if (ARG(0) == 3) {
        if (S8(c->r[16] + 75) < 0) { ARG(0) = c->r[16]; f_0894CBCC(c); }
        else { ARG(0) = c->r[16]; f_08861848(c); }
    } else {
        c->r[5] = 3;
    }
    if (tail) {
        ARG(0) = c->r[16]; f_08861848(c);
        if (S8(c->r[16] + 77) == 0) { ARG(0) = c->r[16]; f_0886DDCC(c); }
        else { ARG(0) = c->r[16]; f_0886DEC8(c); }
    }
    tail_s0_s1_tails476(c);
}



void f_08821330(Cpu *c);
void f_08821384(Cpu *c);
void f_08821424(Cpu *c);
void f_0882196C(Cpu *c);
void f_08822EAC(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886A6D4(Cpu *c);
void f_0886B144(Cpu *c);
void f_0886B68C(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_0886E3CC(Cpu *c);
void f_08877258(Cpu *c);
void f_0894CBCC(Cpu *c);

static void tail_s0_s1_tails477(Cpu *c) {
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter, +92 the rival): the 0xB2 grab: step 0 the next step with 0; step 1 on a +75 hit 0x0886A6D4
 * (0xB2) (failing: step on with 1) facing its rival (a CPU turned toward it, a player by +752 bit 1)
 * with 3; step 2 on +76 or a +77 hit (0x0886B68C with +77 + 0xB2, both shaken 9 / 10, unless the
 * rival's +698) the throw (step on, 0x0886B144 0xB2, both 9 / 8), then 0x08861848; step 3 0x0894CBCC on a
 * +75 hit, else 0x08861848; then 0x0886DDCC (s0, s1 and ra kept at +16). */
SFA_FUNC(0894C730, grab_steps_b2) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 92);
    int tail_1848 = 0;
    if (ARG(0) == 0) {
        *B(c->r[16] + 7) = 1;
        ARG(0) = c->r[16]; c->r[5] = 0;
        f_088616EC(c);
    } else if (ARG(0) == 1) {
        c->r[5] = (uint32_t)S8(c->r[16] + 75);
        ARG(0) += 1;
        if ((int32_t)c->r[5] >= 0) {
            tail_1848 = 1;
        } else {
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            ARG(0) = c->r[16]; c->r[5] = 0xB2;
            f_0886A6D4(c);
            if (c->r[2] == 0) {
                c->r[5] = *B(c->r[16] + 7) + 1;
                ARG(0) = c->r[16];
                *B(c->r[16] + 7) = (uint8_t)c->r[5];
                c->r[5] = 1;
                f_088616EC(c);
            } else {
                ARG(0) = (uint32_t)S8(c->r[16] + 373);
                int flip;
                if (ARG(0) != 0) {
                    *B(c->r[16] + 11) = 0;
                    ARG(0) = c->r[16]; f_08821330(c);
                    ARG(0) = (uint32_t)S16(c->r[2] + 18) + 0xC0;
                    c->r[5] = (uint32_t)S16(c->r[16] + 18);
                    flip = (int32_t)c->r[5] < (int32_t)ARG(0);
                } else {
                    flip = (*H(c->r[16] + 752) & 1) != 0;
                }
                if (flip) {
                    ARG(0) = *B(c->r[16] + 11) ^ 1;
                    *B(c->r[16] + 11) = (uint8_t)ARG(0);
                }
                ARG(0) = c->r[16]; c->r[5] = 3;
                f_088616EC(c);
            }
        }
    } else if (ARG(0) == 2) {
        ARG(0) = (uint32_t)S8(c->r[16] + 76);
        int throw_it = ARG(0) != 0;
        if (!throw_it) {
            ARG(0) = (uint32_t)S8(c->r[16] + 77);
            c->r[5] = ARG(0) + 0xB2;
            if (ARG(0) != 0) {
                ARG(0) = c->r[16]; f_0886B68C(c);
                *B(c->r[16] + 77) = 0;
                ARG(0) = c->r[16]; c->r[5] = 9; c->r[6] = 0xA;
                f_0886E3CC(c);
                ARG(0) = c->r[17]; c->r[5] = 9; c->r[6] = 0xA;
                f_0886E3CC(c);
                ARG(0) = (uint32_t)S8(c->r[17] + 698);
                throw_it = ARG(0) == 0;
            }
        }
        if (throw_it) {
            c->r[5] = *B(c->r[16] + 7) + 1;
            ARG(0) = c->r[16];
            *B(c->r[16] + 7) = (uint8_t)c->r[5];
            c->r[5] = 0xB2;
            f_0886B144(c);
            ARG(0) = c->r[16]; c->r[5] = 9; c->r[6] = 8;
            f_0886E3CC(c);
            ARG(0) = c->r[17]; c->r[5] = 9; c->r[6] = 8;
            f_0886E3CC(c);
        }
        tail_1848 = 1;
    } else if (ARG(0) == 3) {
        ARG(0) = (uint32_t)S8(c->r[16] + 75);
        if ((int32_t)ARG(0) < 0) { ARG(0) = c->r[16]; f_0894CBCC(c); }
        else { ARG(0) = c->r[16]; f_08861848(c); }
    } else {
        c->r[5] = 3;
    }
    if (tail_1848) { ARG(0) = c->r[16]; f_08861848(c); }
    ARG(0) = c->r[16]; f_0886DDCC(c);
    tail_s0_s1_tails477(c);
}

/* (fighter, +92 the rival): on a +75 hit either the jump back (a CPU by 0x08877258 (0x08A78E70), a
 * player by +752 bit 4: +7 7, a quarter of +96 back, 1 up, -0x6000, action 0x43) or the next step's
 * dodge: by the pad (+752's low bits) or, for a CPU, toward / away from the rival (within 0x10 none):
 * none the 0x3E + 2 * +194 action standing (+78 1), else a 0x28000 hop (by facing and bit 1 / 2,
 * turned for bit 1) with action 0x3E + 2 * +194; otherwise 0x08861848 (s0, s1 and ra kept at +16). */
SFA_FUNC(0894A830, dodge_or_jump_back) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(ARG(0) + 92);
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] >= 0) {
        ARG(0) = c->r[16]; f_08861848(c);
        goto out;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 373);
    c->r[5] = 0x08A80000u;
    int back;
    if (ARG(0) != 0) {
        ARG(0) = c->r[16]; c->r[5] = 0x08A78E70u;
        f_08877258(c);
        back = c->r[2] == 0;
    } else {
        back = (*H(c->r[16] + 752) & 8) != 0;
    }
    if (back) {
        ARG(0) = *W(c->r[16] + 96);
        c->r[5] = 7;
        *B(c->r[16] + 7) = 7;
        ARG(0) = (uint32_t)((int32_t)ARG(0) >> 2);
        *W(c->r[16] + 96) = ARG(0);
        *W(c->r[16] + 104) = 0;
        ARG(0) = 0x10000;
        c->r[5] = 0xFFFFA000u;
        *W(c->r[16] + 100) = ARG(0);
        *W(c->r[16] + 108) = c->r[5];
        ARG(0) = c->r[16]; c->r[5] = 0x43;
        f_088616EC(c);
        goto out;
    }
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) += 1;
    c->r[6] = (uint32_t)S8(c->r[16] + 373);
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = c->r[5] << 1;
    if (c->r[6] != 0) {
        c->r[17] = (uint32_t)S16(c->r[17] + 18);
        c->r[5] = (uint32_t)S16(c->r[16] + 18);
        c->r[6] = 1;
        c->r[17] -= c->r[5];
        c->r[5] = *B(c->r[16] + 11);
        if ((int32_t)c->r[17] < 0) c->r[6] = 2;
        c->r[7] = c->r[5];
        c->r[5] = c->r[7] != 0 ? c->r[6] ^ 3 : c->r[6];
        c->r[6] = (int32_t)((c->r[17] + 0x10) & 0xFFFF) < 33;
        if (c->r[6] != 0) c->r[5] = 0;
    } else {
        c->r[5] = *H(c->r[16] + 752) & 3;
    }
    c->r[6] = c->r[5] & 3;
    c->r[2] = ARG(0);
    if (c->r[6] == 0) {
        c->r[5] = ARG(0);
        c->r[9] = 0xFFFF8000u;
        c->r[2] = c->r[5] + 1 + 0x3D;
        ARG(0) = 1;
        c->r[7] = 0;
        c->r[8] = 0;
        c->r[10] = c->r[9];
    } else {
        c->r[9] = 0xFFFF8000u;
        c->r[6] = *B(c->r[16] + 11);
        c->r[7] = 0x28000;
        ARG(0) = 0;
        c->r[8] = 0;
        c->r[10] = c->r[9];
        c->r[11] = c->r[5] & 1;
        c->r[2] += 0x3D;
        int away = c->r[6] != 0 ? (c->r[5] & 2) == 0 : c->r[11] == 0;
        if (away) { c->r[7] = 0xFFFD8000u; c->r[8] = 0; }
        c->r[5] = c->r[6] ^ 1;
        if (c->r[11] != 0) *B(c->r[16] + 11) = (uint8_t)c->r[5];
    }
    *B(c->r[16] + 78) = (uint8_t)ARG(0);
    *W(c->r[16] + 96) = c->r[7];
    *W(c->r[16] + 104) = c->r[8];
    *W(c->r[16] + 100) = c->r[9];
    *W(c->r[16] + 108) = c->r[10];
    c->r[5] = c->r[2] & 0xFFFF;
    ARG(0) = c->r[16]; f_088616EC(c);
out:
    tail_s0_s1_tails477(c);
}

/* (prop, +88 its fighter): step 0 held in its hand (6 in front, look +76 of 0x08A679B8); 1 on the
 * fighter's +77 bit 1 raised (0x19 in front, 3 up, look +84, a 0x18 kind-2 flash on the fighter); 2
 * when it clears thrown (8 across by the facing from 0x44 in front, 0x38 below, 2 up, -0x4000, look
 * +80); 3.. flies (+4 on at the fighter's floor) with 0x08821384, drawn on alternate frames; drawn by
 * 0x08821424 (s0, s1 and ra kept at +16). */
SFA_FUNC(08929688, held_prop_throw) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 5);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 88);
    int draw = 1;
    if (ARG(0) == 0) {
        *B(c->r[16] + 5) = 1;
        c->r[7] = *B(c->r[16] + 11);
        ARG(0) = 0x08A679B8u;
        c->r[5] = (uint32_t)S16(c->r[17] + 18);
        c->r[6] = c->r[7] != 0 ? 6 : 0xFFFFFFFAu;
        c->r[7] = ARG(0);
        *H(c->r[16] + 18) = (uint16_t)(c->r[5] + c->r[6]);
        c->r[5] = (uint32_t)S16(c->r[17] + 22);
        *H(c->r[16] + 22) = (uint16_t)c->r[5];
        c->r[5] = *W(c->r[7] + 76);
        ARG(0) = c->r[16]; f_0882196C(c);
    } else if (ARG(0) == 1) {
        c->r[5] = 2;
        ARG(0) = (uint32_t)S8(c->r[17] + 77) & 1;
        if (ARG(0) == 0) {
            ARG(0) = 2;
        } else {
            ARG(0) = 2;
            *B(c->r[16] + 5) = 2;
            c->r[7] = *B(c->r[16] + 11);
            ARG(0) = 0x08A679B8u;
            c->r[5] = (uint32_t)S16(c->r[17] + 18);
            c->r[6] = c->r[7] != 0 ? 0x19 : 0xFFFFFFE7u;
            *H(c->r[16] + 18) = (uint16_t)(c->r[5] + c->r[6]);
            c->r[5] = (uint32_t)S16(c->r[17] + 22) - 3;
            *H(c->r[16] + 22) = (uint16_t)c->r[5];
            c->r[5] = *W(ARG(0) + 84);
            ARG(0) = c->r[16]; f_0882196C(c);
            ARG(0) = 0x18; c->r[5] = 2;
            f_08822EAC(c);
            c->r[5] = c->r[2];
            if (c->r[5] != 0) *W(c->r[5] + 88) = c->r[17];
        }
    } else if (ARG(0) == 2) {
        ARG(0) = (uint32_t)S8(c->r[17] + 77) & 1;
        if (ARG(0) != 0) {
            ARG(0) = 3;
        } else {
            ARG(0) = 3;
            c->r[5] = *B(c->r[16] + 11);
            *B(c->r[16] + 5) = 3;
            ARG(0) = 0x08A679B8u;
            if (c->r[5] == 0) { *W(c->r[16] + 96) = 0x80000; c->r[5] = 0x44; }
            else { *W(c->r[16] + 96) = 0xFFF80000u; c->r[5] = 0xFFFFFFBCu; }
            *W(c->r[16] + 104) = 0;
            c->r[6] = 0x20000;
            c->r[7] = 0xFFFFC000u;
            *W(c->r[16] + 100) = c->r[6];
            *W(c->r[16] + 108) = c->r[7];
            c->r[6] = (uint32_t)S16(c->r[17] + 18);
            *H(c->r[16] + 18) = (uint16_t)(c->r[6] + c->r[5]);
            c->r[5] = (uint32_t)S16(c->r[17] + 22) + 0x38;
            *H(c->r[16] + 22) = (uint16_t)c->r[5];
            c->r[5] = *W(ARG(0) + 80);
            ARG(0) = c->r[16]; f_0882196C(c);
        }
    } else {
        ARG(0) = *W(c->r[16] + 16);
        c->r[5] = *W(c->r[16] + 96);
        c->r[6] = *W(c->r[16] + 20);
        ARG(0) += c->r[5];
        c->r[7] = *W(c->r[16] + 100);
        *W(c->r[16] + 16) = ARG(0);
        ARG(0) = *W(c->r[16] + 104);
        c->r[6] += c->r[7];
        c->r[8] = *W(c->r[16] + 108);
        *W(c->r[16] + 20) = c->r[6];
        *W(c->r[16] + 96) = c->r[5] + ARG(0);
        ARG(0) = c->r[7] + c->r[8];
        *W(c->r[16] + 100) = ARG(0);
        if ((int32_t)ARG(0) < 0) {
            ARG(0) = (int32_t)S16(c->r[17] + 132) < (int32_t)S16(c->r[16] + 22);
            if (ARG(0) == 0) *B(c->r[16] + 4) = (uint8_t)(*B(c->r[16] + 4) + 1);
        }
        ARG(0) = c->r[16]; f_08821384(c);
        c->r[5] = (uint32_t)S8(0x08E75910u + 66);
        ARG(0) = (uint32_t)S8(0x08E75910u + 59);
        ARG(0) = (c->r[5] + ARG(0)) & 1;
        draw = ARG(0) != 0;
    }
    if (draw) { ARG(0) = c->r[16]; f_08821424(c); }
    tail_s0_s1_tails477(c);
}

