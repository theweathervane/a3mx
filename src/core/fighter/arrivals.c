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



void f_08861674(Cpu *c);
void f_08863A50(Cpu *c);
void f_0886CA2C(Cpu *c);

static void tail_s0_s1(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): step 3, +192 = 2, +235 = 1, 0x08863A50, +502 = 1 (cleared with 0x0886CA2C (fighter, +194)
 * unless its +540 is set) and 0x08861674 (fighter, 0x18 (0x12 when its +78 is clear), 3 more with +193,
 * plus +194) (s0, s1 kept, 0x20 frame). */
SFA_FUNC(08918AA4, step_3_3a50_by_540_1674_by_78) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 3;
    c->r[5] = 2;
    *B(c->r[16] + 7) = 3;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 1;
    *B(c->r[16] + 192) = 2;
    *B(c->r[16] + 235) = 1;
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; f_08863A50(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 540);
    *B(c->r[16] + 502) = 1;
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    if (c->r[5] == 0) {
        c->r[5] = ARG(0);
        *B(c->r[16] + 502) = 0;
        ARG(0) = c->r[16]; f_0886CA2C(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 194);
    }
    c->r[5] = (uint32_t)S8(c->r[16] + 78);
    c->r[6] = c->r[5] != 0 ? 0x18 : 0x12;
    c->r[7] = (uint32_t)S8(c->r[16] + 193);
    c->r[5] = c->r[6];
    if (c->r[7] != 0) c->r[5] = c->r[6] + 3;
    c->r[5] += ARG(0);
    c->r[5] &= 0xFFFF;
    ARG(0) = c->r[16]; f_08861674(c);
    tail_s0_s1(c);
}



void f_0886163C(Cpu *c);
void f_08861674(Cpu *c);
void f_08861848(Cpu *c);
void f_08863114(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0886D678(Cpu *c);

static void frame_out_tails468(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }
static void frame_s0_out(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): after its first step 0x0886D678; at it +7 = 1, it faces its +697 (+11), +235 = 1,
 * 0x08863114, 0x0886CA2C (fighter, +194) and 0x08861674 (fighter, +194 * 2, one more when (with +373 set
 * or +386 not above zero) the half for +194 in the table is below its +508, or (+373 clear, +386 above
 * zero) bit 0 of +290 is clear) (s0 kept, 0x20 frame). Two copies. */
static void first_ca2c_1674_by_508_290_at(Cpu *c, uint32_t table, const uint32_t *b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[31];
    int later = ARG(0) != 0;
    ARG(0) += 1;
    if (later) { ARG(0) = c->r[16]; c->r[31] = b[0]; f_0886D678(c); frame_s0_out(c); return; }
    c->r[5] = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = 1;
    *B(c->r[16] + 11) = (uint8_t)c->r[5];
    *B(c->r[16] + 235) = 1;
    ARG(0) = c->r[16]; c->r[31] = b[1]; f_08863114(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; c->r[31] = b[2]; f_0886CA2C(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    c->r[6] = (uint32_t)S8(c->r[16] + 373);
    ARG(0) = c->r[5] << 1;
    int by290 = 0;
    if (c->r[6] == 0) {
        c->r[6] = (uint32_t)S8(c->r[16] + 386);
        by290 = (int32_t)c->r[6] > 0;
    }
    int more;
    if (by290) {
        c->r[5] = *H(c->r[16] + 290) & 1;
        more = c->r[5] == 0;
    } else {
        c->r[6] = table;
        c->r[5] = *H(c->r[5] + c->r[5] + c->r[6]);
        c->r[6] = (uint32_t)S16(c->r[16] + 508);
        c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
        more = c->r[5] != 0;
    }
    if (more) ARG(0) += 1;
    c->r[5] = ARG(0) & 0xFFFF;
    ARG(0) = c->r[16]; c->r[31] = b[3]; f_08861674(c);
    frame_s0_out(c);
}

/* (fighter): 0x08861848 while the round's bytes at 0x092E124C or 0x092E1244 are set; else +6 one up,
 * +82 = 0x3C, +78 a level (6 with the round's byte at 0x092E126E set, else +692 less one, or with +692
 * clear by its +112: below 28, 56, 84, 112 as 0..3, 0x90 as 4, else 5) and 0x0886163C (fighter, the byte
 * for it at 0x08A642F8) (0x20 frame). */
SFA_FUNC(08918348, step_by_level_42f8_163c) {
    c->r[29] -= 0x20;
    ARG(1) = 0x092E1228u;
    ARG(2) = (uint32_t)S8(ARG(1) + 36);
    *W(c->r[29] + 16) = c->r[31];
    int busy = ARG(2) != 0;
    if (!busy) {
        ARG(2) = (uint32_t)S8(ARG(1) + 28);
        busy = ARG(2) != 0;
    }
    if (busy) { f_08861848(c); frame_out_tails468(c); return; }
    ARG(2) = *B(ARG(0) + 6) + 1u;
    ARG(3) = 0x3C;
    *B(ARG(0) + 6) = (uint8_t)ARG(2);
    *H(ARG(0) + 82) = 0x3C;
    ARG(2) = (uint32_t)S8(ARG(1) + 70);
    int fixed = ARG(2) != 0;
    ARG(1) = 6;
    if (!fixed) {
        ARG(1) = (uint32_t)S8(ARG(0) + 692) - 1;
        int set = (int32_t)ARG(1) >= 0;
        ARG(2) = 0x08A60000u;
        if (!set) {
            static const int32_t lim[4] = { 28, 56, 84, 112 };
            ARG(2) = (uint32_t)S16(ARG(0) + 112);
            int found = 0;
            for (uint32_t k = 0; k < 4 && !found; k++) {
                ARG(3) = (int32_t)ARG(2) < lim[k];
                if (ARG(3) != 0) { ARG(1) = k; found = 1; }
            }
            if (!found) {
                ARG(3) = 0x90;
                ARG(1) = ARG(2) == ARG(3) ? 4 : 5;
            }
        }
    }
    ARG(2) = 0x08A60000u;
    *B(ARG(0) + 78) = (uint8_t)ARG(1);
    ARG(2) = 0x08A642F8u;
    ARG(1) += ARG(2);
    ARG(1) = *B(ARG(1)); f_0886163C(c);
    frame_out_tails468(c);
}

SFA_FUNC(0891868C, first_ca2c_1674_by_508_290) {
    static const uint32_t b[4] = { 0x08918744u, 0x089186C4u, 0x089186D0u, 0x08918734u };
    first_ca2c_1674_by_508_290_at(c, 0x08A6431Cu, b);
}



void f_08861674(Cpu *c);
void f_08863114(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0886D678(Cpu *c);

static void tail_s0_s1_tails476(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): step 0 is the next step, faces +697, +235 set, 0x08863114, 0x0886CA2C (+194) and
 * 0x08861674 with +194 * 2 + 6, one on (with +373 or +386 not above 0) when the +194 half of 0x08A64322
 * is under +508, else when pad +290 bit 1 is clear; at +194 2 with +290 bit 2 and +386 not -1 instead
 * step 2 (+502 set, or clear with 0x0886CA2C (1) without +540) with 0x1F; step 1 is 0x0886D678; step 2
 * takes a +77 nudge (cleared) of +18 the facing way and 0x0886D678. */
SFA_FUNC(08918754, attack_or_nudge_4322) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = 1;
    if (ARG(0) == 0) {
        *B(c->r[16] + 7) = 1;
        *B(c->r[16] + 11) = (uint8_t)S8(c->r[16] + 697);
        *B(c->r[16] + 235) = 1;
        ARG(0) = c->r[16]; f_08863114(c);
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        ARG(0) = c->r[16]; f_0886CA2C(c);
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        c->r[6] = (uint32_t)S8(c->r[16] + 373);
        ARG(0) = (c->r[5] << 1) + 6;
        if (c->r[6] != 0 || !((int32_t)S8(c->r[16] + 386) > 0)) {
            c->r[7] = 0x08A64322u;
            c->r[6] = (int32_t)*H(c->r[5] + c->r[5] + c->r[7]) < (int32_t)(uint32_t)S16(c->r[16] + 508);
            if (c->r[6] != 0) ARG(0) += 1;
        } else {
            c->r[6] = *H(c->r[16] + 290) & 1;
            if (c->r[6] == 0) ARG(0) += 1;
        }
        c->r[6] = 2;
        if (c->r[5] == c->r[6] && (*H(c->r[16] + 290) & 2) && (uint32_t)S8(c->r[16] + 386) != 0xFFFFFFFFu) {
            *B(c->r[16] + 7) = 2;
            ARG(0) = (uint32_t)S8(c->r[16] + 540);
            *B(c->r[16] + 502) = (uint8_t)c->r[17];
            if (ARG(0) == 0) {
                *B(c->r[16] + 502) = 0;
                ARG(0) = c->r[16]; c->r[5] = 1;
                f_0886CA2C(c);
            }
            ARG(0) = 0x1F;
        }
        c->r[5] = ARG(0) & 0xFFFF;
        ARG(0) = c->r[16]; f_08861674(c);
    } else if (ARG(0) == c->r[17]) {
        c->r[5] = 2;
        ARG(0) = c->r[16]; f_0886D678(c);
    } else if (ARG(0) == 2) {
        ARG(0) = (uint32_t)S8(c->r[16] + 77);
        if (ARG(0) != 0) {
            c->r[5] = *B(c->r[16] + 11);
            if (c->r[5] == 0) ARG(0) = 0 - ARG(0);
            c->r[5] = (uint32_t)S16(c->r[16] + 18);
            *B(c->r[16] + 77) = 0;
            *H(c->r[16] + 18) = (uint16_t)(c->r[5] + ARG(0));
        }
        ARG(0) = c->r[16]; f_0886D678(c);
    } else {
        c->r[5] = 2;
    }
    tail_s0_s1_tails476(c);
}



void f_08861674(Cpu *c);
void f_08861848(Cpu *c);
void f_08863114(Cpu *c);
void f_08864740(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0886D678(Cpu *c);
void f_0887E4A0(Cpu *c);

static void tail_s0_s1_tails477(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): the lunge: step 0 faces +697 (+235, 0x08863114, look +194) with action 0xC + +194 (no
 * +193), 0xF + +194 (+194 not 1), or for +194 1 with +290 bit 2 the 0x1E dash (+7 2, +502, look 1 unless
 * +540); 1 0x0886D678; 2 on +77 the lunge speed (0xD0000 / -0xD000 by the facing); 3 slides to a stop
 * (+7 4, the place's low half clear) with 0x0887E4A0 (-0x30, 0) every fourth frame; 4 0x08864740 on a
 * +75 hit; the waits with 0x08861848 (s0, s1 and ra kept at +16). */
SFA_FUNC(089188CC, lunge_steps) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 1;
    *W(c->r[29] + 24) = c->r[31];
    *B(c->r[16] + 696) = 1;
    if (ARG(0) == 0) {
        ARG(0) += 1;
        c->r[5] = (uint32_t)S8(c->r[16] + 697);
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 11) = (uint8_t)c->r[5];
        *B(c->r[16] + 235) = 1;
        ARG(0) = c->r[16]; f_08863114(c);
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        ARG(0) = c->r[16]; f_0886CA2C(c);
        c->r[5] = (uint32_t)S8(c->r[16] + 193);
        ARG(0) = (uint32_t)S8(c->r[16] + 194);
        if (c->r[5] == 0) {
            ARG(0) = (ARG(0) + 0xC) & 0xFFFF;
        } else if (ARG(0) != c->r[17] || (*H(c->r[16] + 290) & 2) == 0) {
            if (ARG(0) == c->r[17]) c->r[5] = 0;
            ARG(0) = (ARG(0) + 0xF) & 0xFFFF;
        } else {
            ARG(0) = 2;
            *B(c->r[16] + 7) = 2;
            ARG(0) = (uint32_t)S8(c->r[16] + 540);
            *B(c->r[16] + 502) = (uint8_t)c->r[17];
            if (ARG(0) == 0) {
                ARG(0) = c->r[16]; c->r[5] = 1;
                f_0886CA2C(c);
            }
            ARG(0) = 0x1E;
        }
        c->r[5] = ARG(0);
        ARG(0) = c->r[16]; f_08861674(c);
    } else if (ARG(0) == 1) {
        c->r[5] = 2;
        ARG(0) = c->r[16]; f_0886D678(c);
    } else if (ARG(0) == 2) {
        c->r[5] = (uint32_t)S8(c->r[16] + 77);
        ARG(0) += 1;
        if (c->r[5] != 0) {
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            *W(c->r[16] + 96) = 0xD0000;
            ARG(0) = 0xFFFF3000u;
            c->r[5] = *B(c->r[16] + 11);
            *W(c->r[16] + 104) = ARG(0);
            if (c->r[5] == 0) {
                ARG(0) = *W(c->r[16] + 96);
                c->r[5] = *W(c->r[16] + 104);
                *W(c->r[16] + 96) = 0 - ARG(0);
                ARG(0) = 0 - c->r[5];
                *W(c->r[16] + 104) = ARG(0);
            }
        }
        ARG(0) = c->r[16]; f_08861848(c);
    } else if (ARG(0) == 3) {
        c->r[5] = *W(c->r[16] + 16);
        c->r[6] = *W(c->r[16] + 96);
        c->r[7] = *W(c->r[16] + 104);
        *W(c->r[16] + 16) = c->r[5] + c->r[6];
        c->r[5] = c->r[6] + c->r[7];
        *W(c->r[16] + 96) = c->r[5];
        if (c->r[5] == 0) {
            ARG(0) += 1;
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            *H(c->r[16] + 16) = 0;
        }
        ARG(0) = (uint32_t)S8(0x08E75910u + 59) & 3;
        int quiet = ARG(0) != 0;
        ARG(0) = c->r[16];
        if (!quiet) {
            c->r[5] = 0xFFFFFFD0u; c->r[6] = 0;
            f_0887E4A0(c);
        }
        ARG(0) = c->r[16]; f_08861848(c);
    } else if (ARG(0) == 4) {
        c->r[5] = 4;
        ARG(0) = (uint32_t)S8(c->r[16] + 75);
        if ((int32_t)ARG(0) < 0) { ARG(0) = c->r[16]; f_08864740(c); }
        else { ARG(0) = c->r[16]; f_08861848(c); }
    } else {
        c->r[5] = 4;
    }
    tail_s0_s1_tails477(c);
}



void f_08861848(Cpu *c);
void f_0891D7C4(Cpu *c);
void f_0891EBE4(Cpu *c);
void f_0891EF20(Cpu *c);

/* +77 at 2 cleared with fn (obj) run, then the fighter's 0x08861848. */
static void on77_then(Cpu *c, void (*fn)(Cpu *), uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    c->r[6] = 2;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == c->r[6]) {
        *B(c->r[16] + 77) = 0;
        ARG(0) = c->r[16]; c->r[31] = b1; fn(c);
    }
    ARG(0) = c->r[16]; c->r[31] = b2; f_08861848(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): at +77 2 it is cleared and 0x0891EBE4 runs; then 0x08861848. */
SFA_FUNC(08918490, on77_ebe4) { on77_then(c, f_0891EBE4, 0x089184B8u, 0x089184C0u); }

/* (fighter): at +77 2 it is cleared and 0x0891D7C4 runs; then 0x08861848. */
SFA_FUNC(089184D0, on77_d7c4) { on77_then(c, f_0891D7C4, 0x089184F8u, 0x08918500u); }

/* (fighter): at +77 2 it is cleared and 0x0891EF20 runs; then 0x08861848. */
SFA_FUNC(089185F0, on77_ef20) { on77_then(c, f_0891EF20, 0x08918618u, 0x08918620u); }



void f_0891868C(Cpu *c);
void f_08918754(Cpu *c);
void f_089188CC(Cpu *c);

/* (fighter): 0x089188CC with +192; else +696 cleared and 0x08918754 with +193, 0x0891868C
 * without. */
SFA_FUNC(08918630, by_192_193_88cc) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 192);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) != 0) { f_089188CC(c); }
    else {
        ARG(1) = (uint32_t)S8(ARG(0) + 193);
        *B(ARG(0) + 696) = 0;
        if (ARG(1) != 0) { f_08918754(c); }
        else { f_0891868C(c); }
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}



void f_0886163C(Cpu *c);
void f_08861848(Cpu *c);
void f_0891D8D8(Cpu *c);

/* (fighter): at +77 2 it is cleared and 0x0891D8D8; at +77 3 it is cleared and move 0x32, else
 * 0x08861848. */
SFA_FUNC(08918510, on77_d8d8_move32) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    c->r[6] = 2;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == c->r[6]) {
        *B(c->r[16] + 77) = 0;
        ARG(0) = c->r[16]; f_0891D8D8(c);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    c->r[5] = 3;
    if (ARG(0) == c->r[5]) {
        *B(c->r[16] + 77) = 0;
        ARG(0) = c->r[16];
        c->r[5] = 0x32; f_0886163C(c);
    } else { ARG(0) = c->r[16]; f_08861848(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_08861848(Cpu *c);
void f_0891EFAC(Cpu *c);

/* (fighter): 0x08861848; at +77 2 voice 0x10 (+656), +77 cleared and 0x0891EFAC; at +77 3 it is
 * cleared and x (+18) moved 8 toward the facing. */
SFA_FUNC(08918578, on77_efac_step8) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    c->r[5] = 2;
    int two = ARG(0) == c->r[5];
    ARG(0) = 0x10;
    if (two) {
        *B(c->r[16] + 656) = (uint8_t)ARG(0);
        *B(c->r[16] + 77) = 0;
        ARG(0) = c->r[16]; f_0891EFAC(c);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    c->r[5] = 3;
    if (ARG(0) == c->r[5]) {
        c->r[5] = *B(c->r[16] + 11);
        *B(c->r[16] + 77) = 0;
        ARG(0) = (uint32_t)S16(c->r[16] + 18);
        ARG(0) = c->r[5] != 0 ? ARG(0) + 8 : ARG(0) - 8;
        *H(c->r[16] + 18) = (uint16_t)ARG(0);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}


#include "../object/step.h"

#define NONE 0xFFFFFFFFu

void f_08867708(Cpu *c);
void f_0886A1E4(Cpu *c);
void f_0886A264(Cpu *c);
void f_0886A2D8(Cpu *c);
void f_08918CCC(Cpu *c);
void f_08918DA0(Cpu *c);
void f_08918E20(Cpu *c);
void f_08918EA4(Cpu *c);
void f_08918F28(Cpu *c);
void f_08919068(Cpu *c);
void f_08919110(Cpu *c);
void f_089191BC(Cpu *c);
void f_08919264(Cpu *c);
void f_0891931C(Cpu *c);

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

SFA_FUNC(08918B40, move_inputs_18b40) {
    static const Check t[10] = {
        { f_0886A1E4, NONE, NONE, 0x08918B54u, f_0891931C, 0x08918B64u },
        { f_08867708, 0x378, 0x18, 0x08918B7Cu, f_089191BC, 0x08918B8Cu },
        { f_08867708, 0x368, 0x17, 0x08918BA4u, f_08919068, 0x08918BB4u },
        { f_08867708, 0x370, 0x1D, 0x08918BCCu, f_08919110, 0x08918BDCu },
        { f_08867708, 0x358, 0x11, 0x08918BF4u, f_08918CCC, 0x08918C04u },
        { f_08867708, 0x350, 0x3, 0x08918C1Cu, f_08918DA0, 0x08918C2Cu },
        { f_08867708, 0x360, 0x5, 0x08918C44u, f_08918E20, 0x08918C54u },
        { f_08867708, 0x380, 0x2, 0x08918C6Cu, f_08918EA4, 0x08918C7Cu },
        { f_0886A264, NONE, NONE, 0x08918C8Cu, f_08918F28, 0x08918C9Cu },
        { f_0886A2D8, NONE, NONE, 0x08918CACu, f_08919264, 0x08918CBCu },
    };
    run_checks(c, t, 10);
}



void f_088616EC(Cpu *c);
void f_088D2DBC(Cpu *c);
void f_088D31EC(Cpu *c);
void f_088D35D0(Cpu *c);
void f_088D36D0(Cpu *c);
void f_088D3960(Cpu *c);
void f_088D3EC0(Cpu *c);
void f_089CA064(Cpu *c);

static void call1(Cpu *c, gaddr o, void (*fn)(Cpu *), uint32_t back) { ARG(0) = o; c->r[31] = back; fn(c); }

static void call2(Cpu *c, gaddr o, uint32_t n, void (*fn)(Cpu *), uint32_t back) {
    ARG(0) = o; ARG(1) = n; c->r[31] = back; fn(c);
}

static void enter(Cpu *c, gaddr o, uint32_t sv[2]) {
    sv[0] = c->r[16]; sv[1] = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = sv[0]; *W(c->r[29] + 20) = sv[1];
    c->r[16] = o;
}

static void leave(Cpu *c, const uint32_t sv[2]) { c->r[16] = sv[0]; c->r[31] = sv[1]; c->r[29] += 0x20; }

/* (character): the part ticked, 0x088D31EC, 0x089CA064; when 0x088D35D0 gives 1, +73 cleared, +7 steps
   on, 0x088D36D0, cue 0x22, 0x088D3960 (0, 0) and move `base` + strength. */
static void part_arrive(Cpu *c, int32_t base, const uint32_t b[8]) {
    gaddr o = ARG(0); uint32_t sv[2];
    enter(c, o, sv);
    call1(c, o, f_088D3EC0, b[0]);
    call1(c, o, f_088D31EC, b[1]);
    call1(c, o, f_089CA064, b[2]);
    call1(c, o, f_088D35D0, b[3]);
    if (c->r[2] == 1) {
        uint32_t st = *B(o + 7);
        *B(o + 73) = 0; *B(o + 7) = (uint8_t)(st + 1);
        call1(c, o, f_088D36D0, b[4]);
        call1(c, o, f_088D2DBC, b[5]);
        ARG(0) = o; ARG(1) = 0; ARG(2) = 0; c->r[31] = b[6]; f_088D3960(c);
        call2(c, o, (uint32_t)(S8(o + 194) + base), f_088616EC, b[7]);
    }
    leave(c, sv);
}

SFA_FUNC(089C8C28, part_arrive_38) {
    static const uint32_t b[8] = { 0x089C8C3Cu, 0x089C8C44u, 0x089C8C4Cu, 0x089C8C54u,
                                   0x089C8C78u, 0x089C8C80u, 0x089C8C90u, 0x089C8CA0u };
    part_arrive(c, 0x38, b);
}


void f_088D2DDC(Cpu *c);
void f_088D3848(Cpu *c);
void f_088D3EC0(Cpu *c);

static void bump(gaddr a) { *B(a) = (uint8_t)(*B(a) + 1); }

static void call1_parts150(Cpu *c, gaddr o, void (*fn)(Cpu *), uint32_t back) { ARG(0) = o; c->r[31] = back; fn(c); }

static void enter_parts150(Cpu *c, gaddr o, uint32_t sv[2]) {
    sv[0] = c->r[16]; sv[1] = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = sv[0]; *W(c->r[29] + 20) = sv[1];
    c->r[16] = o;
}

static void leave_parts150(Cpu *c, const uint32_t sv[2]) { c->r[16] = sv[0]; c->r[31] = sv[1]; c->r[29] += 0x20; }

/* The part animation ticked (s0 kept), then `post` looks at the character. */
static void ptick_then(Cpu *c, void (*post)(Cpu *, gaddr), uint32_t back) {
    gaddr o = ARG(0);
    uint32_t sv[2];
    enter_parts150(c, o, sv);
    call1_parts150(c, o, f_088D3EC0, back);
    post(c, o);
    leave_parts150(c, sv);
}

/* On a frame flag +7 steps on, +73 = 1, 0x088D2DDC and 0x088D3848. */
static void flag_2ddc(Cpu *c, gaddr o, uint32_t b1, uint32_t b2) {
    if (S8(o + 77) != 0) { bump(o + 7); *B(o + 73) = 1; call1_parts150(c, o, f_088D2DDC, b1); call1_parts150(c, o, f_088D3848, b2); }
}

static void post_2ddc_b(Cpu *c, gaddr o) { flag_2ddc(c, o, 0x089C8C10u, 0x089C8C18u); }

SFA_FUNC(089C8BD4, part_tick_flag_2ddc_b) { ptick_then(c, post_2ddc_b, 0x089C8BE8u); }



SFA_FUNC(089182E4, step_089182E4) { run_step(c, *B(ARG(0) + 6), 0x08A642ECu, 5, 0x0891830Cu); }

