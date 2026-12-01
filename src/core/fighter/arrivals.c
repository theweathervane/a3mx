/* Fighters arriving: the round intros that drop in or walk in, a part character's arrival by its
 * strength, and a summoned helper that rides in beside its owner, waits, hops and lands.
 *
 * Offsets stay numbers until something shows what they are.
 */
#include "../decomp.h"
#include "../guest_mem.h"

void f_08861848(Cpu *c);   /* (fighter): its animation ticked */
void f_0886163C(Cpu *c);   /* (fighter, n): its animation n */
void f_088616EC(Cpu *c);   /* (fighter, n): its animation n of the second list */
void f_08862004(Cpu *c);   /* (fighter): 1 when it lands */
void f_0887C614(Cpu *c);   /* (fighter): the landing's sound */
void f_0887DD30(Cpu *c);   /* (fighter, n): a cue */
void f_0886E3CC(Cpu *c);   /* (fighter, a, b): the shake */
void f_08822EAC(Cpu *c);   /* (list, kind): an object made */
void f_08821330(Cpu *c);
void f_0891EA80(Cpu *c); void f_0891F038(Cpu *c); void f_089789AC(Cpu *c);
void f_088D3EC0(Cpu *c); void f_088D31EC(Cpu *c); void f_089CA064(Cpu *c); void f_088D35D0(Cpu *c);
void f_088D36D0(Cpu *c); void f_088D3960(Cpu *c); void f_088D3180(Cpu *c);

#define GAME           0x08E75910u
#define G_PHASE        6             /* u16: 2 once the fight starts */
#define BATTLE_AT      0x092E1228u
#define B_LAYOUT_56    56            /* s16: the line-up */
#define F_SHOWN        1
#define F_STATE        4             /* +4 .. +7: state, sub-state, part, step */
#define F_PART         6
#define F_STEP         7
#define F_FACING       11
#define F_X            16            /* a word, 16.16; the whole pixels at +18 */
#define F_Y            20            /* a word, 16.16; the whole pixels at +22 */
#define F_AIRBORNE     73
#define F_ANIM_ENDED   75            /* s8: below zero, the animation is over */
#define F_CUE          77            /* s8: a frame's cue */
#define F_TIMER        82            /* s16 */
#define F_OWNER        88
#define F_OPPONENT     92
#define F_SPEED_X      96
#define F_SPEED_Y      100
#define F_BRAKE_X      104
#define F_BRAKE_Y      108
#define F_FLOOR        132           /* s16 */
#define F_STRENGTH     194
#define F_SIDE         337
#define F_CHARACTER    338
#define F_FLAG_430     430
#define F_PARTNER      600
#define F_GAUGE_656    656

static void tick(Cpu *c, gaddr fighter) { ARG(0) = fighter; f_08861848(c); }
static void animation(Cpu *c, gaddr fighter, uint32_t n) { ARG(0) = fighter; ARG(1) = n; f_0886163C(c); }

/* Standing again: state 1 / 0 / 0 / 0 and animation 0. */
static void stand(Cpu *c, gaddr fighter) {
    *B(fighter + F_STATE) = 1; *B(fighter + F_STATE + 1) = 0; *B(fighter + F_PART) = 0; *B(fighter + F_STEP) = 0;
    animation(c, fighter, 0);
}

/* (fighter): the intro by its part. 0: with a partner a drop from 224 above the floor (y -2.0, falling
   -0.375, 24 frames; 32 further back in the line-up 2) into animation 0x33, without one part 3 and
   animation 0x22; shown. 1: once the fight starts, +656 = 39 and eight sparks (0x44 / 8) tied to it,
   +78 = 7 down to 0 (stopping when one can't be made). 2: the wait, then down when it lands. 3: standing
   once the animation ends, else ticked. */
SFA_FUNC(08993C6C, intro_drop_sparks) {
    gaddr fighter = ARG(0);
    uint32_t part = *B(fighter + F_PART);
    if (part == 0) {
        uint32_t n;
        if (*W(fighter + F_PARTNER) == 0) { *B(fighter + F_PART) = 3; n = 0x22; }
        else {
            *B(fighter + F_PART) = 1; *H(fighter + F_TIMER) = 0x18;
            *H(fighter + F_Y + 2) = (uint16_t)(S16(fighter + F_FLOOR) + 0xE0);
            *W(fighter + F_SPEED_X) = 0; *W(fighter + F_BRAKE_X) = 0;
            *W(fighter + F_SPEED_Y) = 0xFFFE0000u; *W(fighter + F_BRAKE_Y) = 0xFFFFA000u;
            if (S16(BATTLE_AT + B_LAYOUT_56) == 2) *H(fighter + F_X + 2) = (uint16_t)(S16(fighter + F_X + 2) - 0x20);
            n = 0x33;
        }
        *B(fighter + F_SHOWN) = 1;
        animation(c, fighter, n);
    } else if (part == 1) {
        if (*H(GAME + G_PHASE) != 2) return;
        *B(fighter + F_PART) = 2; *B(fighter + F_SHOWN) = 1; *B(fighter + F_GAUGE_656) = 0x27;
        for (int k = 7; k >= 0; k--) {
            ARG(0) = 0x44; ARG(1) = 8; f_08822EAC(c);
            gaddr spark = c->r[2];
            if (spark == 0) break;
            *B(spark + 78) = (uint8_t)k; *W(spark + F_OWNER) = fighter;
        }
    } else if (part == 2) {
        int16_t left = (int16_t)(S16(fighter + F_TIMER) - 1);
        *H(fighter + F_TIMER) = (uint16_t)left;
        if (left < 0 && CALL1(f_08862004, fighter) != 0) {
            *B(fighter + F_PART) = (uint8_t)(*B(fighter + F_PART) + 1);
            *W(fighter + F_Y) = (uint32_t)S16(fighter + F_FLOOR) << 16;
            *B(fighter + F_AIRBORNE) = 0;
        }
    } else if (part == 3) {
        if (S8(fighter + F_ANIM_ENDED) < 0) stand(c, fighter);
        else tick(c, fighter);
    }
}

/* (fighter): the entrance by its part. 0: shown; against character 10 with +430 it walks in (part 2, 63
   frames, from 0x40 behind, at 1.0, animation 0x34), else part 1 in the air with 0x0891EA80 and
   animation 0x22. 1: set down standing once the animation ends, else ticked. 2: walked until the time
   runs out, then part 3 and animation 0x35. 3: a cue (cleared) makes 0x0891F038, cue 0x44 and a shake;
   standing once the animation ends, else ticked. */
SFA_FUNC(089180E0, entrance_walk_in) {
    gaddr fighter = ARG(0);
    uint32_t part = *B(fighter + F_PART);
    if (part == 0) {
        gaddr other = *W(fighter + F_OPPONENT);
        *B(fighter + F_SHOWN) = 1;
        if (S8(other + F_CHARACTER) == 0xA && S8(other + F_FLAG_430) != 0) {
            *B(fighter + F_PART) = 2;
            *H(fighter + F_TIMER) = 0x3F;
            int32_t x = S16(fighter + F_X + 2);
            if (*B(fighter + F_FACING) != 0) { *H(fighter + F_X + 2) = (uint16_t)(x + 0x40); *W(fighter + F_SPEED_X) = 0xFFFF0000u; }
            else { *H(fighter + F_X + 2) = (uint16_t)(x - 0x40); *W(fighter + F_SPEED_X) = 0x10000; }
            animation(c, fighter, 0x34);
        } else {
            *B(fighter + F_PART) = 1; *B(fighter + F_AIRBORNE) = 1;
            CALL1(f_0891EA80, fighter);
            animation(c, fighter, 0x22);
        }
    } else if (part == 1) {
        if (S8(fighter + F_ANIM_ENDED) >= 0) { tick(c, fighter); return; }
        *B(fighter + F_STATE) = 1; *B(fighter + F_STATE + 1) = 0; *B(fighter + F_PART) = 0; *B(fighter + F_STEP) = 0;
        *H(fighter + F_Y + 2) = (uint16_t)S16(fighter + F_FLOOR);
        *B(fighter + F_AIRBORNE) = 0; *H(fighter + F_Y) = 0;
        animation(c, fighter, 0);
    } else if (part == 2) {
        *W(fighter + F_X) = *W(fighter + F_X) + *W(fighter + F_SPEED_X);
        int16_t left = (int16_t)(S16(fighter + F_TIMER) - 1);
        *H(fighter + F_TIMER) = (uint16_t)left;
        if (left < 0) { *B(fighter + F_PART) = 3; animation(c, fighter, 0x35); }
        else tick(c, fighter);
    } else if (part == 3) {
        if (S8(fighter + F_CUE) != 0) {
            *B(fighter + F_CUE) = 0;
            CALL1(f_0891F038, fighter);
            CALL2(f_0887DD30, fighter, 0x44);
            CALL3(f_0886E3CC, fighter, 7, 4);
        }
        if (S8(fighter + F_ANIM_ENDED) < 0) stand(c, fighter);
        else tick(c, fighter);
    }
}

/* (part character): ticked and 0x088D31EC, 0x089CA064; once 0x088D35D0 gives 1, 0x088D36D0 and
   0x088D3960 (0, 0), then below strength 2 step 9 on the ground into animation 0x2D + strength, else
   the next step with a hop (x 1.5, y 4.0 falling -0.125), 0x088D3180 and animation 0x30. */
SFA_FUNC(089C8B04, part_arrive_by_strength) {
    gaddr part = ARG(0);
    CALL1(f_088D3EC0, part);
    CALL1(f_088D31EC, part);
    CALL1(f_089CA064, part);
    if (CALL1(f_088D35D0, part) != 1) return;
    CALL1(f_088D36D0, part);
    CALL3(f_088D3960, part, 0, 0);
    int32_t strength = S8(part + F_STRENGTH);
    if (strength < 2) {
        *B(part + F_STEP) = 9; *B(part + F_AIRBORNE) = 0; *B(part + 235) = 0;
        CALL2(f_088616EC, part, (uint32_t)(strength + 0x2D));
    } else {
        *B(part + F_STEP) = (uint8_t)(*B(part + F_STEP) + 1);
        *W(part + F_SPEED_X) = 0x18000; *W(part + F_SPEED_Y) = 0x40000;
        *W(part + F_BRAKE_X) = 0; *W(part + F_BRAKE_Y) = 0xFFFFE000u;
        CALL1(f_088D3180, part);
        CALL2(f_088616EC, part, 0x30);
    }
}

/* (helper): step 0 sets it beside the screen (0x089789AC; 480 in or 96 out by its side from
   0x08821330's object, 38 up; 18 frames) and ticks; 1 waits; 2 on a cue (cleared) sets its owner's +9 =
   2, and once the animation ends hops (48 up, y 4.0 falling -0.375, 0.5 and 22 toward its facing) into
   animation 0x13, else ticked; then standing at the floor once it lands, else ticked. */
SFA_FUNC(08972670, helper_ride_in) {
    gaddr helper = ARG(0), owner = *W(helper + F_OWNER);
    uint32_t step = *B(helper + F_STEP);
    if (step == 0) {
        *B(helper + F_STEP) = 1;
        CALL1(f_089789AC, helper);
        *H(helper + F_TIMER) = 0x12;
        gaddr screen = CALL1(f_08821330, helper);
        int32_t x = S16(screen + 18);
        *H(helper + F_X + 2) = (uint16_t)(S8(helper + F_SIDE) != 0 ? x + 0x1E0 : x - 0x60);
        *H(helper + F_Y + 2) = (uint16_t)(S16(helper + F_Y + 2) + 0x26);
        tick(c, helper);
    } else if (step == 1) {
        int16_t left = (int16_t)(S16(helper + F_TIMER) - 1);
        *H(helper + F_TIMER) = (uint16_t)left;
        if (left == 0) *B(helper + F_STEP) = 2;
    } else if (step == 2) {
        if (S8(helper + F_CUE) != 0) { *B(helper + F_CUE) = 0; *B(owner + 9) = 2; }
        if (S8(helper + F_ANIM_ENDED) >= 0) { tick(c, helper); return; }
        *B(helper + F_STEP) = 3; *B(helper + F_AIRBORNE) = 1;
        *H(helper + F_Y + 2) = (uint16_t)(S16(helper + F_Y + 2) + 0x30);
        *W(helper + F_SPEED_Y) = 0x40000; *W(helper + F_BRAKE_Y) = 0xFFFFA000u;
        *W(helper + F_BRAKE_X) = 0;
        int32_t x = S16(helper + F_X + 2);
        if (*B(helper + F_FACING) != 0) { *W(helper + F_SPEED_X) = 0x8000; *H(helper + F_X + 2) = (uint16_t)(x + 0x16); }
        else { *W(helper + F_SPEED_X) = 0xFFFF8000u; *H(helper + F_X + 2) = (uint16_t)(x - 0x16); }
        animation(c, helper, 0x13);
    } else {
        if (CALL1(f_08862004, helper) == 0) { tick(c, helper); return; }
        *B(helper + F_STATE) = 1; *B(helper + F_STATE + 1) = 0; *B(helper + F_PART) = 0; *B(helper + F_STEP) = 0;
        *B(helper + F_AIRBORNE) = 0;
        *H(helper + F_Y + 2) = (uint16_t)S16(helper + F_FLOOR); *H(helper + F_Y) = 0;
        CALL1(f_0887C614, helper);
        animation(c, helper, 0);
    }
}


static void frame_out(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

/* (fighter): its count at +82, when set, one down; at zero its side's bit (1 << +337) set in the byte
 * at 0x092E1233; then the handler the table at 0x08A64300 holds for its +78, called (0x20 frame). */
SFA_FUNC(0891841C, count_82_mark_side_by_78) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S16(ARG(0) + 82);
    *W(c->r[29] + 16) = c->r[31];
    int none = ARG(1) == 0;
    ARG(1) -= 1;
    if (!none) {
        ARG(2) = ARG(1) << 16;
        *H(ARG(0) + 82) = (uint16_t)ARG(1);
        ARG(1) = (uint32_t)((int32_t)ARG(2) >> 16);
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
    ARG(2) = 0x08A64300u;
    ARG(1) = (ARG(1) << 2) + ARG(2);
    ARG(1) = *W(ARG(1));
    rt_call_indirect(c, ARG(1));
    frame_out(c);
}

