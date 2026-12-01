/* Throws: the thrower's steps while it holds the opponent (each frame the opponent is placed against it
 * by 0x0886DDCC, or the thrower against the opponent by 0x0886DEC8), the launch on a cue, and the let-go.
 * Part characters (the ones drawn in parts) have their own throws, which tick their parts
 * (0x088D3EC0) and can grab a new opponent.
 *
 * Calls set only the arguments the PSP code sets; the rest are left as they are.
 *
 * Offsets stay numbers until something shows what they are.
 */
#include "../decomp.h"
#include "../guest_mem.h"

void f_08861848(Cpu *c);   /* (fighter): its animation ticked */
void f_088616EC(Cpu *c);   /* (fighter, n): its animation n of the second list */
void f_08861A14(Cpu *c);   /* (fighter, n, list): its animation n of `list` */
void f_0886469C(Cpu *c);   /* (fighter): standing again */
void f_0886DDCC(Cpu *c);   /* (thrower): the opponent placed against it */
void f_0886DEC8(Cpu *c);   /* (thrower): it placed against the opponent */
void f_08978890(Cpu *c);
void f_088D3EC0(Cpu *c);   /* (part): ticked */
void f_088D2E54(Cpu *c);   /* (part, n) */
void f_088D2E04(Cpu *c);   /* (part, n): a sound from its bank */
void f_08862004(Cpu *c);   /* (fighter): 1 when it lands */
void f_088D35D0(Cpu *c); void f_088D36D0(Cpu *c); void f_088D2DBC(Cpu *c); void f_088D3960(Cpu *c);
void f_088D3968(Cpu *c); void f_088D2D54(Cpu *c); void f_088D2D74(Cpu *c);
void f_088D4144(Cpu *c);   /* (part): a fighter it could grab, or 0 */
void f_0886AAE8(Cpu *c);   /* (thrower, opponent, throw) */
void f_088D31AC(Cpu *c);

#define F_PART         6
#define F_STEP         7
#define F_FACING       11
#define F_AIRBORNE     73
#define F_GAUGE_74     74
#define F_ANIM_ENDED   75            /* s8: below zero, the animation is over */
#define F_CUE_76       76
#define F_CUE          77            /* s8 */
#define F_TIMER        82            /* s16 */
#define F_OPPONENT     92
#define F_SPEED_X      96
#define F_SPEED_Y      100
#define F_BRAKE_X      104
#define F_BRAKE_Y      108
#define F_HIT_STOPPED  123
#define F_HELD_135     135           /* s8: in a hold */
#define F_STRENGTH     194
#define F_THROWS       224           /* a pointer: the throws' data */

static void on(Cpu *c, GuestFunc f, gaddr fighter) { ARG(0) = fighter; f(c); }
static void step_on(gaddr fighter) { *B(fighter + F_STEP) = (uint8_t)(*B(fighter + F_STEP) + 1); }
static void opponent_placed(Cpu *c, gaddr thrower) { on(c, f_0886DDCC, thrower); }
/* Speeds along the facing: x and its slowing negated facing left. */
static void along_facing(gaddr fighter, uint32_t speed, uint32_t slowing) {
    int facing = *B(fighter + F_FACING) != 0;
    *W(fighter + F_SPEED_X) = facing ? speed : 0u - speed;
    *W(fighter + F_BRAKE_X) = facing ? slowing : 0u - slowing;
}

/* (thrower): without a cue 0x08978890; on one the next step, +74 by 2 x strength - 4, and the opponent
   placed. */
SFA_FUNC(08976B1C, throw_flag_step_74) {
    gaddr thrower = ARG(0);
    if (S8(thrower + F_CUE) == 0) { f_08978890(c); return; }
    step_on(thrower);
    *B(thrower + F_GAUGE_74) = (uint8_t)(S8(thrower + F_GAUGE_74) + (S8(thrower + F_STRENGTH) << 1) - 4);
    opponent_placed(c, thrower);
}

/* (part character): ticked; without the +76 cue the next step, a hop (3.0 along its facing, y 6.0
   falling -0.375) and the opponent placed; with it it is placed against the opponent. */
SFA_FUNC(089BA50C, part_throw_hop) {
    gaddr part = ARG(0);
    on(c, f_088D3EC0, part);
    if (S8(part + F_CUE_76) != 0) { on(c, f_0886DEC8, part); return; }
    step_on(part);
    *B(part + F_AIRBORNE) = 1;
    along_facing(part, 0x30000, 0);
    *W(part + F_SPEED_Y) = 0x60000; *W(part + F_BRAKE_Y) = 0xFFFFA000u;
    opponent_placed(c, part);
}

/* (part character): ticked; without a cue the next step, a flight (6.0 along its facing, y 10.0, a
   wait of 24) and 0x088D2E54 (0x54); the opponent placed. */
SFA_FUNC(089BC3C8, part_throw_fly) {
    gaddr part = ARG(0);
    on(c, f_088D3EC0, part);
    if (S8(part + F_CUE) == 0) {
        step_on(part);
        along_facing(part, 0x60000, 0);
        *W(part + F_SPEED_Y) = 0xA0000; *W(part + F_BRAKE_Y) = 0;
        *H(part + F_TIMER) = 0x18;
        ARG(0) = part; ARG(1) = 0x54; f_088D2E54(c);
    }
    opponent_placed(c, part);
}

/* (part character): ticked; without a cue the next step, a dash (12.0 along its facing, y 4.0 falling
   -0.25, guard 2 facing left, 1 facing right), bank sound 0x14 (strength 2 without +820) or 0x12 and
   0x088D2E54 (0x54); the opponent placed. */
SFA_FUNC(089BC1AC, part_throw_dash) {
    gaddr part = ARG(0);
    on(c, f_088D3EC0, part);
    if (S8(part + F_CUE) == 0) {
        step_on(part);
        *W(part + F_SPEED_X) = 0xC0000; *W(part + F_BRAKE_X) = 0;
        *W(part + F_SPEED_Y) = 0x40000; *W(part + F_BRAKE_Y) = 0xFFFFC000u;
        *B(part + 78) = 2;
        if (*B(part + F_FACING) != 0) {
            *B(part + 78) = 1;
            *W(part + F_SPEED_X) = 0u - *W(part + F_SPEED_X); *W(part + F_BRAKE_X) = 0u - *W(part + F_BRAKE_X);
        }
        ARG(0) = part; ARG(1) = S8(part + F_STRENGTH) == 2 && *W(part + 820) == 0 ? 0x14 : 0x12; f_088D2E04(c);
        ARG(0) = part; ARG(1) = 0x54; f_088D2E54(c);
    }
    opponent_placed(c, part);
}

/* (thrower): ticked with the opponent placed until a cue; then the hold ends (+135 cleared on both, the
   opponent turned round): the next part, a wait of 7, a hop back (2.0 away, y 4.0 falling -0.25) and
   animation 0x18 of list 2. */
SFA_FUNC(088EDE54, throw_release_hop) {
    gaddr thrower = ARG(0), other = *W(thrower + F_OPPONENT);
    if (S8(thrower + F_CUE) == 0) { on(c, f_08861848, thrower); opponent_placed(c, thrower); return; }
    *B(thrower + F_PART) = (uint8_t)(*B(thrower + F_PART) + 1);
    *H(thrower + F_TIMER) = 7;
    *B(other + F_FACING) = (uint8_t)(*B(other + F_FACING) ^ 1);
    *B(thrower + F_HELD_135) = 0; *B(other + F_HELD_135) = 0;
    *W(thrower + F_SPEED_X) = *B(thrower + F_FACING) != 0 ? 0xFFFE0000u : 0x20000u;
    *W(thrower + F_BRAKE_X) = 0; *W(thrower + F_SPEED_Y) = 0x40000; *W(thrower + F_BRAKE_Y) = 0xFFFFC000u;
    ARG(0) = thrower; ARG(1) = 0x18; ARG(2) = 2; f_08861A14(c);
}

/* (part character): ticked and 0x08862004; when 0x088D35D0 gives 1 on the ground, the next step,
   0x088D36D0, cue 0x22, animation 0x14, 0x088D3960 (0, 0), 0x088D3968 (-28, 0), 0x088D2D54 and the
   opponent's 0x088D2D74; the opponent placed. */
SFA_FUNC(089BA598, part_throw_land) {
    gaddr part = ARG(0), other = *W(part + F_OPPONENT);
    on(c, f_088D3EC0, part);
    on(c, f_08862004, part);
    on(c, f_088D35D0, part);
    if (c->r[2] == 1) {
        *B(part + F_AIRBORNE) = 0; step_on(part);
        on(c, f_088D36D0, part);
        on(c, f_088D2DBC, part);
        ARG(0) = part; ARG(1) = 0x14; f_088616EC(c);
        ARG(0) = part; ARG(1) = 0; ARG(2) = 0; f_088D3960(c);
        ARG(0) = part; ARG(1) = 0xFFFFFFE4u; ARG(2) = 0; f_088D3968(c);
        on(c, f_088D2D54, part);
        on(c, f_088D2D74, other);
    }
    opponent_placed(c, part);
}

/* (part character): standing once the animation ends. A pending grab (hit-stop 1) takes a fighter
   0x088D4144 finds that is not in a hold as its opponent: step 5, animation 0x13, the throw (its throws'
   +0x540) and placed against it. Otherwise the hit-stop cleared and, as on other frames, a cue runs
   0x088D31AC; ticked. */
SFA_FUNC(089BA358, part_grab) {
    gaddr part = ARG(0);
    if (S8(part + F_ANIM_ENDED) < 0) { on(c, f_0886469C, part); return; }
    if (S8(part + F_HIT_STOPPED) == 1) {
        on(c, f_088D4144, part);
        gaddr target = c->r[2];
        if (target != 0 && S8(target + F_HELD_135) == 0) {
            *W(part + F_OPPONENT) = target; *B(part + F_STEP) = 5;
            ARG(0) = part; ARG(1) = 0x13; f_088616EC(c);
            ARG(0) = part; ARG(1) = *W(part + F_OPPONENT); ARG(2) = *W(part + F_THROWS) + 0x540; f_0886AAE8(c);
            on(c, f_0886DEC8, part);
            return;
        }
        *B(part + F_HIT_STOPPED) = 0;
    }
    if (S8(part + F_CUE) != 0) on(c, f_088D31AC, part);
    on(c, f_088D3EC0, part);
}

/* ---- whether a fighter may throw ---- */

#define GAME_T         0x08E75910u
#define G_MODE_T       114
#define MODE2_THROWS   (0x0950FF60u + 17)   /* three bits a side: throws need no button */
#define F_FREEZE_T     251
#define F_STORED_T     816           /* a word */
#define F_STATE_790    790           /* s8: 8 can't throw */
#define F_SIDE_T       337
#define F_THROW_KEYS   764           /* u16: bit 0 the throw pressed, bit 1 held back */
#define F_STATUS_T     792           /* a word: 0x00800020 throws need no button, 0x2000 not while back, 0x100 in the air */
#define F_TRIED        694
#define F_ISM_T        386           /* s8 */

void f_088625C0(Cpu *c);   /* near_other_side */

/* (fighter): 1 when it may throw now: not frozen, storing or in state 8; the throw pressed (in mode 2
   a marked side needs none; +792's 0x00800020 needs none, 0x2000 not while held back); then +694 set,
   with ISM -1 in the air only with +792's 0x100, and something near (near_other_side). */
SFA_FUNC(08862484, fighter_may_throw) {
    gaddr fighter = ARG(0);
    RETURN(0);
    if (S8(fighter + F_FREEZE_T) != 0 || *W(fighter + F_STORED_T) != 0 || S8(fighter + F_STATE_790) == 8) return;
    uint32_t keys = *H(fighter + F_THROW_KEYS), status = *W(fighter + F_STATUS_T);
    if (S8(GAME_T + G_MODE_T) == 2) {
        int side = S8(fighter + F_SIDE_T);
        if ((*B(MODE2_THROWS) & (7u << ((side << 2) & 31))) == 0 && (keys & 1) == 0) return;
    } else if ((status & 0x00800020u) != 0 || (status & 0x2000) != 0) {
        if ((status & 0x2000) != 0 && (keys & 2) != 0) return;
    } else if ((keys & 1) == 0) return;
    *B(fighter + F_TRIED) = 1;
    if (S8(fighter + F_ISM_T) == -1 && S8(fighter + F_AIRBORNE) != 0 && (*W(fighter + F_STATUS_T) & 0x100) == 0) {
        RETURN(0);
        return;
    }
    ARG(0) = fighter; f_088625C0(c);
    RETURN(c->r[2] != 0);
}

/* ---- a fighter put into a throw's hold ---- */

void f_08837058(Cpu *c);   /* (fighter, n): a count up unless +373 */

/* (thrower, held): the held fighter into the hold (state 1.3, a wait of 4, held -1) and the thrower
   holding (+80 with a frozen screen); both fighters' throw and special flags cleared. */
SFA_FUNC(0886ABB4, throw_hold) {
    gaddr thrower = ARG(0), held = ARG(1);
    *B(held + 4) = 1; *B(held + 5) = 3; *B(held + 6) = 0; *B(held + F_STEP) = 0;
    *B(held + F_HELD_135) = 0xFF;
    *B(thrower + F_HELD_135) = 1;
    *B(held + 698) = 1;
    *H(held + F_TIMER) = 4;
    *B(held + 579) = 1; *B(held + 539) = 1; *B(held + 1145) = 0;
    ARG(0) = thrower; ARG(1) = 1; f_08837058(c);
    if (S8(thrower + F_FREEZE_T) != 0) *B(thrower + 80) = 1;
    *B(thrower + 644) = 0; *B(thrower + 639) = 0; *B(thrower + 629) = 0; *B(thrower + 628) = 0;
    *B(thrower + 502) = 0; *B(held + 502) = 0;
    *B(thrower + 235) = 0; *B(held + 235) = 0;
    *B(held + 777) = 0;
}


void f_0886DDCC(Cpu *c);
void f_088D2E04(Cpu *c);
void f_088D2E54(Cpu *c);

/* The end of a routine with the object in s0 (0x20 frame): 0x088D2E04 (it, 0x12), 0x088D2E54 (it,
   0x54), 0x0886DDCC (it). */
SFA_FUNC(089BC250, tail_2e04_2e54_ddcc) {
    ARG(0) = c->r[16]; ARG(1) = 0x12;
    f_088D2E04(c);
    ARG(0) = c->r[16]; ARG(1) = 0x54;
    f_088D2E54(c);
    ARG(0) = c->r[16];
    f_0886DDCC(c);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_088616EC(Cpu *c);
void f_08862004(Cpu *c);
void f_088D2DBC(Cpu *c);
void f_088D35D0(Cpu *c);
void f_088D36D0(Cpu *c);
void f_088D3960(Cpu *c);
void f_088D3EC0(Cpu *c);

static void frame_s0_out(Cpu *c) {
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x088D3EC0, 0x08862004 and 0x088D35D0; when that answers 1, +73 cleared, +7 one up,
 * 0x088616EC (fighter, k), 0x088D2DBC, 0x088D36D0 and 0x088D3960 (fighter, 0, 0) (0x20 frame). Three
 * copies. */
static void d35d0_1_up_landing_at(Cpu *c, uint32_t k, uint32_t b1, uint32_t b2, uint32_t b3, uint32_t b4, uint32_t b5, uint32_t b6, uint32_t b7) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[31] = b1; f_088D3EC0(c);
    ARG(0) = c->r[16]; c->r[31] = b2; f_08862004(c);
    ARG(0) = c->r[16]; c->r[31] = b3; f_088D35D0(c);
    ARG(0) = 1;
    if (c->r[2] == 1) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 73) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; ARG(1) = k; c->r[31] = b4; f_088616EC(c);
        ARG(0) = c->r[16]; c->r[31] = b5; f_088D2DBC(c);
        ARG(0) = c->r[16]; c->r[31] = b6; f_088D36D0(c);
        ARG(0) = c->r[16]; ARG(1) = 0; ARG(2) = 0; c->r[31] = b7; f_088D3960(c);
    }
    frame_s0_out(c);
}

SFA_FUNC(089BA95C, d35d0_1_up_landing_12) { d35d0_1_up_landing_at(c, 0x12, 0x089BA970u, 0x089BA978u, 0x089BA980u, 0x089BA9A8u, 0x089BA9B0u, 0x089BA9B8u, 0x089BA9C8u); }



void f_088D2DB4(Cpu *c);
void f_088D31AC(Cpu *c);
void f_088D34F4(Cpu *c);
void f_088D3EC0(Cpu *c);

static void frame_s0_out_tails453(Cpu *c) {
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x088D3EC0 and 0x088D31AC; then unless its +77 is set, +7 = 1, 0x088D34F4 (fighter, 4), +82
 * = 60, +96 = 0x80000 its way (+11), +104 = 0 and 0x088D2DB4 (0x20 frame). */
SFA_FUNC(089BA9D8, f3ec0_31ac_unless_77_34f4) {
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
        *B(c->r[16] + 7) = 1;
        ARG(0) = c->r[16]; c->r[5] = 4; f_088D34F4(c);
        ARG(0) = 0x3C;
        *H(c->r[16] + 82) = 0x3C;
        ARG(0) = 0x80000;
        *W(c->r[16] + 96) = 0x80000;
        ARG(0) = *B(c->r[16] + 11);
        *W(c->r[16] + 104) = 0;
        if (ARG(0) == 0) {
            ARG(0) = 0 - *W(c->r[16] + 96);
            *W(c->r[16] + 96) = ARG(0);
        }
        ARG(0) = c->r[16]; f_088D2DB4(c);
    }
    frame_s0_out_tails453(c);
}

