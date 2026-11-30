/* A few characters' moves: the first frame of an attack (facing the opponent, the meter, the
 * animation by strength) and what the later frames do.
 *
 * Offsets stay numbers until something shows what they are.
 */
#include "../decomp.h"
#include "../guest_mem.h"

void f_0895C0F4(Cpu *c); void f_0890947C(Cpu *c);
void f_08863114(Cpu *c);   /* (fighter): an attack begins */
void f_0886CA2C(Cpu *c);   /* (fighter, amount): the meter (anthology_meter_gain wraps it) */
void f_08861674(Cpu *c);   /* (fighter, n): its move n */
void f_088616EC(Cpu *c);   /* (fighter, n): its animation n of the second list */
void f_0886D678(Cpu *c);   /* (fighter): an attack's later frames */
void f_0895C18C(Cpu *c);   /* (fighter): the standing version */
void f_089093FC(Cpu *c);   /* (fighter): the version without the jump flag */
void f_08864740(Cpu *c);   /* (fighter): it crouches */
void f_0890CC04(Cpu *c);   /* (fighter): moved along its facing */
void f_08861848(Cpu *c);   /* (fighter): its animation ticked */

#define F_STEP         7
#define F_FACING       11
#define F_SPEED_X      96            /* a word, 16.16 */
#define F_SPEED_Y      100
#define F_BRAKE_X      104
#define F_BRAKE_Y      108
#define F_ANIM_ENDED   75            /* s8: below zero, the animation is over */
#define F_MOVING       77
#define F_STANCE       192           /* crouching */
#define F_JUMP_FLAG    193
#define F_STRENGTH     194           /* 0 light, 1 medium, 2 heavy */
#define F_SPECIAL_FLAG 235
#define F_SPECIAL      236
#define F_CROUCHING    696
#define F_TOWARDS      697

/* An attack's first frame: step 1, facing the opponent, the meter by `meter`, and its move. */
static void attack_begins(Cpu *c, gaddr fighter, uint32_t meter, uint32_t move) {
    *B(fighter + F_STEP) = 1;
    *B(fighter + F_FACING) = (uint8_t)S8(fighter + F_TOWARDS);
    *B(fighter + F_SPECIAL_FLAG) = 1;
    CALL1(f_08863114, fighter);
    CALL2(f_0886CA2C, fighter, meter);
    CALL2(f_08861674, fighter, move & 0xFFFF);
}

/* (fighter): a crouching attack: its first frame (move by strength from 0xC, or 0xF with the jump
   flag), then the attack's frames. */
SFA_FUNC(0895C0F4, attack_crouch_c) {
    gaddr fighter = ARG(0);
    if (*B(fighter + F_STEP) != 0) { CALL1(f_0886D678, fighter); return; }
    *B(fighter + F_STEP) = 1;
    *B(fighter + F_SPECIAL_FLAG) = 1;
    *B(fighter + F_FACING) = (uint8_t)S8(fighter + F_TOWARDS);
    CALL1(f_08863114, fighter);
    CALL2(f_0886CA2C, fighter, (uint32_t)S8(fighter + F_STRENGTH));
    int jump = S8(fighter + F_JUMP_FLAG) != 0;
    CALL2(f_08861674, fighter, (uint32_t)(S8(fighter + F_STRENGTH) + (jump ? 0xF : 0xC)) & 0xFFFF);
}

/* (fighter): the attack by stance: standing or crouching. */
SFA_FUNC(0895C0B8, attack_by_stance_c) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_STANCE) == 0) {
        *B(fighter + F_CROUCHING) = 0;
        CALL2(f_0895C18C, fighter, 1);
    } else {
        *B(fighter + F_CROUCHING) = 1;
        CALL2(f_0895C0F4, fighter, 1);
    }
}

/* (fighter): an attack by strength. Light and medium: the first frame (move 0xF on), then the
   attack's frames. Heavy: a lunge (10.0 forward, braking by 0.75) with the meter by 2 and move 0x11;
   later it crouches once the animation is over, else moves while it is moving forward. */
SFA_FUNC(0890947C, attack_193_lunge) {
    gaddr fighter = ARG(0);
    int strength = S8(fighter + F_STRENGTH);
    uint32_t step = *B(fighter + F_STEP);
    if (strength == 0 || strength == 1) {
        if (step == 0) attack_begins(c, fighter, (uint32_t)S8(fighter + F_STRENGTH), (uint32_t)(S8(fighter + F_STRENGTH) + 0xF));
        else if (step == 1) CALL1(f_0886D678, fighter);
    } else if (strength == 2) {
        if (step == 0) {
            *W(fighter + F_SPEED_X) = 0xA0000;
            *W(fighter + F_BRAKE_X) = 0xFFFF4000u;
            attack_begins(c, fighter, 2, 0x11);
        } else if (step == 1) {
            if (S8(fighter + F_ANIM_ENDED) < 0) { CALL1(f_08864740, fighter); return; }
            if (S8(fighter + F_MOVING) != 0 && (int32_t)*W(fighter + F_SPEED_X) >= 0) CALL1(f_0890CC04, fighter);
            CALL1(f_08861848, fighter);
        }
    }
}

/* (fighter): crouching, with or without the jump flag. */
SFA_FUNC(089093BC, attack_by_193) {
    gaddr fighter = ARG(0);
    int jump = S8(fighter + F_JUMP_FLAG);
    *B(fighter + F_CROUCHING) = 1;
    CALL3(jump == 0 ? f_089093FC : f_0890947C, fighter, 1, (uint32_t)jump);
}

/* (fighter): a lift into the air (back 0.75, up 10.0, falling by 0.5), its step by the special (2:
   step 4, 0xC: step 7, else 8) and animation 9 on by strength. */
SFA_FUNC(0895D3E0, lift_by_236) {
    gaddr fighter = ARG(0);
    int special = S8(fighter + F_SPECIAL);
    *B(fighter + F_STEP) = special == 2 ? 4 : special == 0xC ? 7 : 8;
    *W(fighter + F_SPEED_X) = 0xFFFF4000u;
    *W(fighter + F_BRAKE_X) = 0;
    *W(fighter + F_SPEED_Y) = 0xA0000;
    *W(fighter + F_BRAKE_Y) = 0xFFFF8000u;
    uint32_t strength = (uint32_t)S8(fighter + F_STRENGTH);
    CALL4(f_088616EC, fighter, (strength + 9) & 0xFFFF, strength, 0xFFFF8000u);
}

void f_0887B1A8(Cpu *c);   /* (fighter): its move flags set */

#define F_MOVE_FLAGS   480           /* five bytes; +483 says they are set */

/* (fighter): its move flags: when set, cleared once it is past the first step, else set again at
   state 1 / 0 (0x0887B1A8); when not set, 0x0887B1A8 at state 1 / 0 / 0. */
SFA_FUNC(0887B0DC, fighter_move_flags) {
    gaddr fighter = ARG(0);
    uint8_t state = *B(fighter + 4), step = *B(fighter + 5), part = *B(fighter + 6);
    if (*B(fighter + F_MOVE_FLAGS + 3) != 0) {
        if (step != 0) for (int i = 4; i >= 0; i--) *B(fighter + F_MOVE_FLAGS + (uint32_t)i) = 0;
        else if (state == 1 && part == 0) f_0887B1A8(c);
    } else if (state == 1 && step == 0 && part == 0) f_0887B1A8(c);
}

/* ---- more attacks: first frames and their later steps ----------------------------------------- */

void f_088616EC(Cpu *c);   /* (fighter, n): its animation n of the second list */
void rt_call_indirect(Cpu *c, uint32_t addr);
void f_08861EDC(Cpu *c); void f_088EE894(Cpu *c); void f_088EE90C(Cpu *c); void f_0892B188(Cpu *c);

#define F_SPEED_X_AT   96
#define F_BRAKE_X_AT   104
#define F_CUE          77            /* s8 */
#define F_TIMER        82            /* s16 */
#define F_AIR          73
#define F_HIT_STOPPED  123
#define F_OPPONENT     92
#define F_IS_CPU       373
#define F_CHOICE       386           /* s8 */
#define F_STICK        290           /* u16 */
#define F_REACH        508           /* s16 */
#define F_PRESSED      760           /* u16 */

/* (fighter): the attack's frames; at the cue's end the next step, its timer at 0xB and 7.0 along its
   facing, slowing by 0.5. */
SFA_FUNC(089A2D74, attack_then_dash) {
    gaddr fighter = ARG(0);
    f_0886D678(c);
    if (S8(fighter + F_CUE) != 0) return;
    *B(fighter + F_STEP) = (uint8_t)(*B(fighter + F_STEP) + 1);
    *H(fighter + F_TIMER) = 0xB;
    if (*B(fighter + F_FACING) != 0) { *W(fighter + F_SPEED_X_AT) = 0x70000; *W(fighter + F_BRAKE_X_AT) = 0xFFFF8000u; }
    else { *W(fighter + F_SPEED_X_AT) = 0xFFF90000u; *W(fighter + F_BRAKE_X_AT) = 0x8000; }
}

/* (fighter): an attack's first frame as attack_begins, with the move strength + 0xC (to 16 bits with
   `mask`); later the attack's frames. */
static void start_c(Cpu *c, int mask) {
    gaddr fighter = ARG(0);
    uint32_t step = *B(fighter + F_STEP);
    if (step == 1) { CALL1(f_0886D678, fighter); return; }
    if (step != 0) return;
    *B(fighter + F_STEP) = 1;
    *B(fighter + F_SPECIAL_FLAG) = 1; *B(fighter + F_FACING) = *B(fighter + F_TOWARDS);
    CALL1(f_08863114, fighter);
    CALL2(f_0886CA2C, fighter, (uint32_t)S8(fighter + F_STRENGTH));
    uint32_t move = (uint32_t)(S8(fighter + F_STRENGTH) + 0xC);
    CALL2(f_08861674, fighter, mask ? move & 0xFFFF : move);
}
SFA_FUNC(08983A38, attack_start_c) { start_c(c, 0); }
SFA_FUNC(089093FC, attack_start_c16) { start_c(c, 1); }

/* (fighter): an attack's first frame with the move strength + 0xC (3 more with +193); later its
   frames. */
SFA_FUNC(088F6EBC, attack_start_c_193) {
    gaddr fighter = ARG(0);
    if (*B(fighter + F_STEP) != 0) { CALL1(f_0886D678, fighter); return; }
    *B(fighter + F_SPECIAL_FLAG) = 1; *B(fighter + F_STEP) = 1; *B(fighter + F_FACING) = *B(fighter + F_TOWARDS);
    CALL1(f_08863114, fighter);
    int32_t strength = S8(fighter + F_STRENGTH);
    CALL2(f_0886CA2C, fighter, (uint32_t)strength);
    if (S8(fighter + F_JUMP_FLAG) != 0) strength += 3;
    CALL2(f_08861674, fighter, (uint32_t)(strength + 0xC) & 0xFFFF);
}

/* (fighter): at the cue's end the next step and the attack's frames; on the cue, a person with a choice
   made (not -1) holding button 0x100 takes the next step and the animation 0x1F; else the attack's
   frames. */
SFA_FUNC(089259F8, attack_or_1f) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_CUE) == 0) { *B(fighter + F_STEP) = (uint8_t)(*B(fighter + F_STEP) + 1); f_0886D678(c); return; }
    if (S8(fighter + F_IS_CPU) == 0 && S8(fighter + F_CHOICE) != -1 && (*H(fighter + F_PRESSED) & 0x100)) {
        *B(fighter + F_STEP) = (uint8_t)(*B(fighter + F_STEP) + 1);
        ARG(1) = 0x1F; f_088616EC(c);
    } else f_0886D678(c);
}

/* (fighter): the attack's frames; on a hit the opponent's +586 / +587 cleared from the second hit, and
   on the first counted hit (+828 = 1) the opponent's pending flag let go (+592 into +270, with +773)
   and its +125 cleared, the fighter in the air, one hit more (+668) and 0x08861EDC. */
SFA_FUNC(089C02F8, attack_hit_count) {
    gaddr fighter = ARG(0), other = *W(fighter + F_OPPONENT);
    CALL1(f_0886D678, fighter);
    if (S8(fighter + F_HIT_STOPPED) == 0) return;
    if (S8(fighter + 668) >= 2) { *B(other + 586) = 0; *B(other + 587) = 0; }
    if (*W(fighter + 828) != 1) return;
    if (S8(other + 773) != 0 && S8(other + 592) != 0) { *B(other + 270) = 1; *B(other + 592) = 0; }
    *B(other + 125) = 0;
    int32_t hits = S8(fighter + 668);
    *B(fighter + F_AIR) = 1;
    *B(fighter + 668) = (uint8_t)(hits + 1);
    CALL1(f_08861EDC, fighter);
}

/* (fighter): standing, +696 cleared and the step's handler from 0x08A43A0C (0x08A43A1C with +193);
   crouching, +696 = 1 and 0x088EE894 at step 0, later 0x088EE90C. */
SFA_FUNC(088EE2CC, attack_by_stance) {
    gaddr fighter = ARG(0);
    uint32_t step = *B(fighter + F_STEP);
    if (S8(fighter + F_STANCE) == 0) {
        *B(fighter + F_CROUCHING) = 0;
        gaddr table = S8(fighter + F_JUMP_FLAG) != 0 ? 0x08A43A1Cu : 0x08A43A0Cu;
        uint32_t handler = *W(table + (step << 2));
        ARG(1) = handler; ARG(2) = table;
        rt_call_indirect(c, handler);
        return;
    }
    *B(fighter + F_CROUCHING) = 1; ARG(2) = 1;
    if (step == 0) f_088EE894(c);
    else f_088EE90C(c);
}

/* (fighter): +696 = 1; an attack's first frame with 0x0892B188 before it and the move strength + 0xC
   (0xF with +193); later its frames. */
SFA_FUNC(0892A258, attack_start_b188) {
    gaddr fighter = ARG(0);
    *B(fighter + F_CROUCHING) = 1;
    if (*B(fighter + F_STEP) != 0) { CALL1(f_0886D678, fighter); return; }
    *B(fighter + F_STEP) = 1; *B(fighter + F_FACING) = *B(fighter + F_TOWARDS); *B(fighter + F_SPECIAL_FLAG) = 1;
    CALL1(f_0892B188, fighter);
    CALL1(f_08863114, fighter);
    uint32_t strength = (uint32_t)S8(fighter + F_STRENGTH) & 0xFFFF;
    CALL2(f_0886CA2C, fighter, strength);
    uint32_t base = S8(fighter + F_JUMP_FLAG) != 0 ? 0xF : 0xC;
    CALL2(f_08861674, fighter, (base + strength) & 0xFFFF);
}

/* (fighter): an attack's first frame with move 7 (a person with the choice at 1 and no direction held
   down), else 6 within 49 of the opponent and 7 further; later its frames. */
SFA_FUNC(08966C94, attack_start_6_7) {
    gaddr fighter = ARG(0);
    if (*B(fighter + F_STEP) != 0) { CALL1(f_0886D678, fighter); return; }
    *B(fighter + F_STEP) = 1;
    *B(fighter + F_FACING) = *B(fighter + F_TOWARDS); *B(fighter + F_SPECIAL_FLAG) = 1;
    CALL1(f_08863114, fighter);
    uint32_t move;
    if (S8(fighter + F_IS_CPU) == 0 && S8(fighter + F_CHOICE) == 1 && (*H(fighter + F_STICK) & 1) == 0) move = 7;
    else move = S16(fighter + F_REACH) < 49 ? 6 : 7;
    CALL2(f_08861674, fighter, move);
}

void f_0887B6B8(Cpu *c);   /* (fighter): whether to take 0x0887B7CC */
void f_0887B7CC(Cpu *c);

/* (fighter): 0x0887B7CC when 0x0887B6B8 says so; else its move flags set at its first part, while +490
   is under its reach (+508), or with +78 and +238 both set. */
SFA_FUNC(0887AB34, fighter_move_choice) {
    gaddr fighter = ARG(0);
    f_0887B6B8(c);
    ARG(0) = fighter;
    if (c->r[2] != 0) f_0887B7CC(c);
    else if (*B(fighter + 6) == 0 || S16(fighter + 490) < S16(fighter + 508)
             || (S8(fighter + 78) != 0 && S8(fighter + 238) != 0)) f_0887B1A8(c);
}

/* ---- a character's punch and kick moves that turn into each other ----------------------------- */

void f_0894CC44(Cpu *c);   /* (fighter, n): turned into the other move */
void f_0894D408(Cpu *c); void f_0894D0EC(Cpu *c);
void f_08862004(Cpu *c);   /* (fighter): whether 0x08864888 takes over */
void f_08864888(Cpu *c);
void f_08861848(Cpu *c);   /* (fighter): its animation ticked */

#define F_491          491           /* bit 4: the computer's move is the punch */

/* The usual first step of a move: step 1 facing the opponent, flagged, an attack begins, and the meter
   by its strength. */
static void first_step(Cpu *c, gaddr fighter) {
    int8_t towards = (int8_t)S8(fighter + F_TOWARDS);
    *B(fighter + F_STEP) = 1;
    *B(fighter + F_FACING) = (uint8_t)towards;
    *B(fighter + F_SPECIAL_FLAG) = 1;
    ARG(0) = fighter; f_08863114(c);
    ARG(0) = fighter; ARG(1) = (uint32_t)(int32_t)S8(fighter + F_STRENGTH); f_0886CA2C(c);
}

/* The standing move's two steps: the first with the animation twice the strength (6 more with +193),
   one more when far (a person with the choice at 1: no direction held back; the others: further than
   the word from `far` by strength); afterwards the attack's frames. */
static void standing_two_steps(Cpu *c, gaddr fighter, gaddr far) {
    uint8_t step = *B(fighter + F_STEP);
    *B(fighter + F_CROUCHING) = 0;
    if (step != 0) { ARG(0) = fighter; f_0886D678(c); return; }
    first_step(c, fighter);
    int32_t strength = S8(fighter + F_STRENGTH);
    int32_t animation = (int16_t)((S8(fighter + F_JUMP_FLAG) != 0 ? 6 : 0) + (strength << 1));
    int is_far;
    if (S8(fighter + F_IS_CPU) == 0 && S8(fighter + F_CHOICE) == 1) is_far = !(*H(fighter + F_STICK) & 1);
    else is_far = S16(far + (uint32_t)(strength * 2)) < S16(fighter + F_REACH);
    if (is_far) animation = (int16_t)(animation + 1);
    ARG(0) = fighter; ARG(1) = (uint32_t)animation & 0xFFFF; f_08861674(c);
}

/* The animation's push (+76) moves the fighter along its facing by hand, once. */
static void push_forward(gaddr fighter) {
    int32_t push = S8(fighter + 76);
    if (push == 0) return;
    if (*B(fighter + F_FACING) == 0) push = (int16_t)-push;
    int32_t x = S16(fighter + 18);
    *B(fighter + 76) = 0;
    *H(fighter + 18) = (uint16_t)(x + push);
}

/* The crouching move's first step: the animation 0xC + strength (3 more with +193). */
static void crouching_first(Cpu *c, gaddr fighter, int heavy_644) {
    first_step(c, fighter);
    int32_t alt = S8(fighter + F_JUMP_FLAG), strength = S8(fighter + F_STRENGTH);
    if (heavy_644 && alt == 0 && strength == 2) *B(fighter + 644) = 1;
    int32_t animation = (int16_t)(strength + 0xC);
    if (alt != 0) animation = (int16_t)(animation + 3);
    ARG(0) = fighter; ARG(1) = (uint32_t)animation & 0xFFFF; f_08861674(c);
}

/* (fighter): the punch move. The computer with +491's bit 4 turns it into the other move first. With
   +192, crouching: the first step, then the attack's frames. Without it the standing two steps (far by
   0x08A79430); with no choice made (-1) the table 0x08A7943C and the animation's push. */
SFA_FUNC(0894D0EC, punch_move_4d0ec) {
    gaddr fighter = ARG(0);
    int32_t choice = S8(fighter + F_CHOICE);
    if (choice != -1 && S8(fighter + F_IS_CPU) != 0 && (S8(fighter + F_491) & 0x10)) {
        ARG(0) = fighter; ARG(1) = 0x13; f_0894CC44(c);
        ARG(0) = fighter; f_0894D408(c);
        return;
    }
    if (S8(fighter + F_STANCE) != 0) {
        *B(fighter + F_CROUCHING) = 1;
        if (*B(fighter + F_STEP) != 0) { ARG(0) = fighter; f_0886D678(c); }
        else crouching_first(c, fighter, 0);
    } else if (choice != -1) standing_two_steps(c, fighter, 0x08A79430u);
    else { standing_two_steps(c, fighter, 0x08A7943Cu); push_forward(fighter); }
}

/* (fighter): the other move. The computer without +491's bit 4 turns it into the punch move first. By
   +192: 0 the standing two steps (far by 0x08A79448); 1, crouching, the first step (the heavy one
   without +193 sets +644), then the attack's frames; any other: 0x08864888 once 0x08862004 says so,
   else on the push with +123 set and the heavy kick (the computer: down) held the animation 0x1E
   (0x1F with +78 set), otherwise ticked. Except for +192 = 2 the animation's push follows. */
SFA_FUNC(0894D408, kick_move_4d408) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_IS_CPU) != 0 && !(S8(fighter + F_491) & 0x10)) {
        ARG(0) = fighter; ARG(1) = 0x11; f_0894CC44(c);
        ARG(0) = fighter; f_0894D0EC(c);
        return;
    }
    int32_t kind = S8(fighter + F_STANCE);
    if (kind == 0) standing_two_steps(c, fighter, 0x08A79448u);
    else if (kind == 1) {
        uint8_t step = *B(fighter + F_STEP);
        *B(fighter + F_CROUCHING) = 1;
        if (step != 0) { ARG(0) = fighter; f_0886D678(c); }
        else crouching_first(c, fighter, 1);
    } else {
        ARG(0) = fighter; f_08862004(c);
        if (c->r[2] != 0) { ARG(0) = fighter; f_08864888(c); }
        else {
            int turn = S8(fighter + 123) != 0 && S8(fighter + 76) != 0;
            if (turn) turn = S8(fighter + F_IS_CPU) != 0 ? (*H(fighter + F_STICK) & 2) != 0 : (*H(fighter + F_PRESSED) & 0x200) != 0;
            ARG(0) = fighter;
            if (turn) { ARG(1) = S8(fighter + 78) == 0 ? 0x1E : 0x1F; f_08861674(c); }
            else f_08861848(c);
        }
    }
    if (S8(fighter + F_STANCE) != 2) push_forward(fighter);
}

/* ---- more moves: a grab out of a move, follow-ups by button, guard moves, a dive -------------- */

void f_0886AC80(Cpu *c);   /* (fighter, kind): the throw check */
void f_08861A14(Cpu *c);   /* (fighter, n, 2) */
void f_0886469C(Cpu *c);   /* (fighter): it stands */
void f_08907700(Cpu *c); void f_089079C8(Cpu *c); void f_089079EC(Cpu *c);
void f_088EE9E0(Cpu *c);
void f_08863A50(Cpu *c);   /* (fighter, 1) */
void f_0890F564(Cpu *c); void f_0890FA58(Cpu *c); void f_0890F88C(Cpu *c); void f_0890F83C(Cpu *c);
void f_08936470(Cpu *c); void f_089376A8(Cpu *c); void f_089363D0(Cpu *c); void f_08934CC0(Cpu *c);
void f_08934D08(Cpu *c); void f_08936414(Cpu *c); void f_08936178(Cpu *c);
void f_0886A1E4(Cpu *c);   /* (fighter): the guard move's command */
void f_0886C9F0(Cpu *c);   /* (fighter): not in state 1 / 0 / 5 */
void f_0886C7E4(Cpu *c);   /* (fighter): the move out of a guard allowed */
void f_0886C2B4(Cpu *c);   /* (fighter): a special may start in the air */
void f_0886DD68(Cpu *c);   /* (fighter): the timings by the buttons */

#define F_GRAB_TARGET  316           /* the fighter it grabs */
#define F_SPEED_Y_     100
#define F_BRAKE_Y_     108
#define F_DIVE_HIT     (0x3A0 + 32)  /* s8 */
#define F_MARK_0       0x334

/* (fighter): with +123 = 1 its opponent becomes +316 and the throw check (0x70) is tried: when it
   passes the next step, 12.0 up falling by 0x5000 and 0x08861A14 (0x24, 2); else it stands at the
   animation's end, or is ticked. */
SFA_FUNC(089A4C18, grab_out_of_move) {
    gaddr fighter = ARG(0);
    int grab = 0;
    if (S8(fighter + F_HIT_STOPPED) == 1) {
        *W(fighter + F_OPPONENT) = *W(fighter + F_GRAB_TARGET);
        ARG(0) = fighter; ARG(1) = 0x70; f_0886AC80(c);
        grab = c->r[2] != 0;
    }
    ARG(0) = fighter;
    if (grab) {
        *B(fighter + F_STEP) = (uint8_t)(*B(fighter + F_STEP) + 1);
        *W(fighter + F_SPEED_Y_) = 0xC0000; *W(fighter + F_BRAKE_Y_) = 0xFFFFB000u;
        ARG(2) = 2; ARG(1) = 0x24; f_08861A14(c);
    } else if (S8(fighter + 75) < 0) f_0886469C(c);
    else f_08861848(c);
}

/* (fighter): a person with no attack button pressed takes 0x08907700, with a punch 0x089079C8, with a
   kick the leap 0x089079EC; the computer the same by its +193: 0, 2 the leap, others 0x089079C8. */
SFA_FUNC(08907914, follow_by_button) {
    gaddr fighter = ARG(0);
    GuestFunc next;
    if (S8(fighter + F_IS_CPU) == 0) {
        uint32_t pressed = *H(fighter + F_PRESSED);
        next = (pressed & 0x3F0) == 0 ? f_08907700 : (pressed & 0x70) ? f_089079C8 : f_089079EC;
    } else {
        int32_t k = S8(fighter + F_JUMP_FLAG);
        next = k == 0 ? f_08907700 : k == 2 ? f_089079EC : f_089079C8;
    }
    next(c);
}

/* (fighter): the computer whose plan (+491) has bit 3 takes 0x088EE9E0; else step 3 flagged,
   0x08863A50 (1), the meter by its strength, and the animation 0x12 (0x18 with +78; 3 more with +193)
   plus its strength. */
SFA_FUNC(088EE928, step_3_anim_12) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_IS_CPU) != 0 && (S8(fighter + F_491) & 8)) { ARG(0) = fighter; f_088EE9E0(c); return; }
    *B(fighter + F_STEP) = 3; *B(fighter + F_SPECIAL_FLAG) = 1;
    ARG(0) = fighter; ARG(1) = 1; f_08863A50(c);
    ARG(0) = fighter; ARG(1) = (uint32_t)(int32_t)S8(fighter + F_STRENGTH); f_0886CA2C(c);
    uint32_t base = S8(fighter + 78) == 0 ? 0x12 : 0x18;
    if (S8(fighter + F_JUMP_FLAG) != 0) base = (base + 3) & 0xFFFF;
    ARG(0) = fighter; ARG(1) = (base + (uint32_t)(int32_t)S8(fighter + F_STRENGTH)) & 0xFFFF; f_08861674(c);
}

/* The next step facing the opponent, flagged, the mark and (optionally) +123 cleared, an attack begins
   (a1 = `begin`) and the meter by the strength. */
static void next_step_begin(Cpu *c, gaddr fighter, int clear_123, int towards_arg) {
    uint8_t step = *B(fighter + F_STEP);
    int8_t towards = S8(fighter + F_TOWARDS);
    *B(fighter + F_STEP) = (uint8_t)(step + 1);
    *B(fighter + F_FACING) = (uint8_t)towards; *B(fighter + F_SPECIAL_FLAG) = 1;
    *B(fighter + F_MARK_0) = 0;
    if (clear_123) *B(fighter + F_HIT_STOPPED) = 0;
    ARG(0) = fighter; ARG(1) = towards_arg ? (uint32_t)(int32_t)towards : 1; f_08863114(c);
    ARG(0) = fighter; ARG(1) = (uint32_t)(int32_t)S8(fighter + F_STRENGTH); f_0886CA2C(c);
}

/* (fighter): the next step with an attack begun; the heavy one goes to step 2 and, for the computer
   holding forward, 0x0890FA58; everything else 0x0890F564. */
SFA_FUNC(0890F4A4, next_step_heavy_shift) {
    gaddr fighter = ARG(0);
    next_step_begin(c, fighter, 1, 1);
    ARG(0) = fighter;
    if (S8(fighter + F_STRENGTH) != 2) { f_0890F564(c); return; }
    int32_t cpu = S8(fighter + F_IS_CPU);
    *B(fighter + F_STEP) = 2;
    if (cpu != 0 && (*H(fighter + F_STICK) & 2)) f_0890FA58(c);
    else f_0890F564(c);
}

/* (fighter): the next step with an attack begun, then the animation by strength (0x0890F88C), except
   the heavy one with +567 clear: holding forward 0x0890F83C, else step 2 at 9.0 along slowing by 0.5
   with the animation 0x11. */
SFA_FUNC(0890F770, next_step_heavy_run) {
    gaddr fighter = ARG(0);
    next_step_begin(c, fighter, 0, 0);
    ARG(0) = fighter;
    if (S8(fighter + F_STRENGTH) != 2 || S8(fighter + 567) != 0) { f_0890F88C(c); return; }
    if (*H(fighter + F_STICK) & 2) { f_0890F83C(c); return; }
    *B(fighter + F_STEP) = 2;
    *W(fighter + F_SPEED_X_AT) = 0x90000; *W(fighter + F_BRAKE_X_AT) = 0xFFFF8000u;
    ARG(1) = 0x11; f_08861674(c);
}

/* (fighter): a dive's step: 0x08936470 until its hit (+0x3C0), 0x089376A8 and 0x089363D0 (3); once
   hit, the next step with +626: the low middle one (0x08934CC0) halves its speed (0x08934D08), the
   others take the animation by strength (0x08936414); before that 0x08936178 while above the floor,
   else ticked. */
SFA_FUNC(08936260, dive_step) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_DIVE_HIT) == 0) { ARG(0) = fighter; f_08936470(c); }
    ARG(0) = fighter; f_089376A8(c);
    ARG(0) = fighter; ARG(1) = 3; f_089363D0(c);
    ARG(0) = fighter;
    if (S8(fighter + F_DIVE_HIT) != 0) {
        *B(fighter + F_STEP) = (uint8_t)(*B(fighter + F_STEP) + 1);
        *B(fighter + 626) = 1;
        f_08934CC0(c);
        ARG(0) = fighter;
        if (c->r[2] != 0) f_08934D08(c);
        else f_08936414(c);
    } else if (S16(fighter + 22) < S16(fighter + 132)) f_08936178(c);
    else f_08861848(c);
}

/* A character's guard move: on its command, with +634 clear: on the ground from outside state 1 / 0 /
   5 when the move out of a guard is allowed, facing the opponent; in the air with +251 clear when a
   special may start there; then state 1 / 0 / 8 / 0 with the move and the timings by the buttons: 1;
   else 0. */
static void guard_move_unless(Cpu *c, uint32_t move, int not_from_part_5, GuestFunc before) {
    gaddr fighter = ARG(0);
    f_0886A1E4(c);
    if (c->r[2] == 0 || S8(fighter + 634) != 0) { RETURN(0); return; }
    if (not_from_part_5 && *B(fighter + 6) == 5 && S8(fighter + 193) == 0 && S8(fighter + 194) == 0) {
        RETURN(0); return;
    }
    int ok = 0;
    if (S8(fighter + F_AIR) == 0) {
        ARG(0) = fighter; f_0886C9F0(c);
        if (c->r[2] != 0) {
            ARG(0) = fighter; f_0886C7E4(c);
            if (c->r[2] != 0) { *B(fighter + F_FACING) = (uint8_t)S8(fighter + F_TOWARDS); ok = 1; }
        }
    } else if (S8(fighter + 251) == 0) { ARG(0) = fighter; f_0886C2B4(c); ok = c->r[2] != 0; }
    if (!ok) { RETURN(0); return; }
    if (before) { ARG(0) = fighter; before(c); }
    *B(fighter + 4) = 1; *B(fighter + 5) = 0; *B(fighter + 6) = 8; *B(fighter + 7) = 0;
    *B(fighter + F_SPECIAL) = (uint8_t)move;
    ARG(0) = fighter; f_0886DD68(c);
    RETURN(1);
}
static void guard_move(Cpu *c, uint32_t move) { guard_move_unless(c, move, 0, 0); }
SFA_FUNC(089B92E0, guard_move_12) { guard_move(c, 0xC); }
SFA_FUNC(089C6E10, guard_move_11) { guard_move(c, 0xB); }
/* As guard_move_11, but not from part 5 with +193 and the strength both 0. */
SFA_FUNC(089C09B8, guard_move_11_not_5) { guard_move_unless(c, 0xB, 1, 0); }
void f_089B5104(Cpu *c);   /* (fighter): before guard move 9 */
SFA_FUNC(089B5168, guard_move_9) { guard_move_unless(c, 9, 0, f_089B5104); }

/* ---- whether a fighter may start a move of its own ------------------------------------------------- */

void f_088632C4(Cpu *c);   /* (fighter): whether something stops it */
void f_0886C040(Cpu *c);   /* (fighter, kind): the move started */

#define GAME           0x08E75910u
#define BATTLE         0x092E1228u

/* (fighter): 1 when it may start (then 0x0886C040 (fighter, kind)): in state 1/1/2/0 (kind 0), or a
   player (+251 clear) on the ground in state 1/0 outside steps 7 - 9 without +702 (kind 1); +125,
   +126 and +778 are cleared, and then neither side is held (BATTLE +13 / +14), nor GAME +38, and
   0x088632C4 says nothing stops it. Else 0. */
SFA_FUNC(0886C5D0, fighter_may_start_2) {
    gaddr fighter = ARG(0);
    uint32_t s4 = *B(fighter + 4), s5 = *B(fighter + 5), s6 = *B(fighter + 6), s7 = *B(fighter + F_STEP);
    uint32_t kind;
    int ok;
    if (s4 == 1 && s5 == 1 && s6 == 2 && s7 == 0) { kind = 0; ok = 1; }
    else {
        kind = 1;
        ok = S8(fighter + 251) == 0 && S8(fighter + F_AIR) == 0 && s4 == 1 && s5 == 0
             && (s6 < 7 || s6 > 9) && S8(fighter + 702) == 0;
    }
    if (!ok) { RETURN(0); return; }
    *B(fighter + 125) = 0; *B(fighter + 126) = 0;
    *H(fighter + 778) = 0;
    if ((S8(BATTLE + 13) | S8(BATTLE + 14) | S8(GAME + 38)) != 0) { RETURN(0); return; }
    if (CALL1(f_088632C4, fighter) != 0) { RETURN(0); return; }
    CALL2(f_0886C040, fighter, kind);
    RETURN(1);
}

/* ---- the taunt that throws something --------------------------------------------------------------- */

void f_08869FEC(Cpu *c);   /* (fighter): 1 when its command is in */
void f_0886163C(Cpu *c);   /* (fighter, cue) */
void f_0887E5A4(Cpu *c);   /* (fighter, x, y): the thrown thing */

#define F_STORED       816           /* a word */
#define F_CHARACTER    338
#define F_THROWN_AT    690           /* s8: the character that threw at it */
#define F_THROWS       691
#define F_HELD_752     752           /* u16: bit 1 forward */

/* (fighter): character 0x1F's taunt, and 0xC's with choice 1: a person with nothing stored, the
   opponent not thrown at and forward held, on all three punches or its command: +691 set, the opponent
   thrown at by 0x1F, the cue 0x32 in the air (0x30 standing, 0x31 crouching) and the thing thrown at
   0x3A / 0x43 (0x2F on the ground). */
SFA_FUNC(0885CF5C, taunt_throw) {
    gaddr fighter = ARG(0), other = *W(fighter + F_OPPONENT);
    int32_t who = S8(fighter + F_CHARACTER);
    if (!(who == 0x1F || (who == 0xC && S8(fighter + F_CHOICE) == 1))) return;
    if (*W(fighter + F_STORED) != 0 || S8(other + F_THROWN_AT) != 0 || S8(fighter + F_IS_CPU) != 0
        || !(*H(fighter + F_HELD_752) & 2)) return;
    if ((*H(fighter + F_PRESSED) & 0x70) != 0x70) {
        ARG(0) = fighter; f_08869FEC(c);
        if (c->r[2] == 0) return;
    }
    *B(fighter + F_THROWS) = 1;
    *B(other + F_THROWN_AT) = 0x1F;
    uint32_t cue = 0x32, y = 0x43;
    if (S8(fighter + F_AIR) == 0) { cue = S8(fighter + F_CROUCHING) == 0 ? 0x30 : 0x31; y = 0x2F; }
    ARG(0) = fighter; ARG(1) = cue; f_0886163C(c);
    ARG(0) = fighter; ARG(1) = 0x3A; ARG(2) = y; f_0887E5A4(c);
}

/* ---- attacks that pick their move by button or distance -------------------------------------------- */

#define F_310          310
#define FAR_58274      0x08A58274u   /* u16 by strength */
#define FAR_944B4      0x08A944B4u   /* u16 by strength */
#define FAR_8B77C      0x08A8B77Cu   /* s16 by strength */
#define FAR_85976      0x08A85976u   /* u16 by strength */
#define FAR_8597C      0x08A8597Cu   /* u16 by strength, with +193 */
#define STEPS_BE80     0x08A9BE80u   /* the standing move's steps */
#define STEPS_BE88     0x08A9BE88u   /* the same with +193 */

/* Step 1, facing the opponent, flagged, and an attack begins (no meter). */
static void opening(Cpu *c, gaddr fighter) {
    *B(fighter + F_STEP) = 1;
    *B(fighter + F_FACING) = *B(fighter + F_TOWARDS);
    *B(fighter + F_SPECIAL_FLAG) = 1;
    ARG(0) = fighter; f_08863114(c);
}
static void animation(Cpu *c, gaddr fighter, uint32_t n) { ARG(0) = fighter; ARG(1) = n; f_08861674(c); }
static void meter(Cpu *c, gaddr fighter, uint32_t n) { ARG(0) = fighter; ARG(1) = n; f_0886CA2C(c); }

/* Whether the move goes one further: a person with a choice made (above 0 with `any_choice`, else 1)
   when no direction is held back; anyone else when further than the limit `far` has for the strength
   (an s16 with `signed_limit`, else a u16). */
static int one_further(gaddr fighter, int any_choice, gaddr far, int32_t strength, int signed_limit) {
    int32_t choice = S8(fighter + F_CHOICE);
    if (S8(fighter + F_IS_CPU) == 0 && (any_choice ? choice > 0 : choice == 1)) return !(*H(fighter + F_STICK) & 1);
    gaddr at = far + (uint32_t)(strength * 2);
    int32_t limit = signed_limit ? S16(at) : (int32_t)*H(at);
    return limit < S16(fighter + F_REACH);
}

/* (fighter): step 0 its first step and the animation twice the strength + 6 (one further as above,
   FAR_58274); step 1 the attack's frames. */
SFA_FUNC(0890920C, attack_start_2s6) {
    gaddr fighter = ARG(0);
    uint32_t step = *B(fighter + F_STEP);
    if (step == 1) { ARG(0) = fighter; f_0886D678(c); return; }
    if (step != 0) return;
    first_step(c, fighter);
    int32_t strength = S8(fighter + F_STRENGTH);
    uint32_t n = (uint32_t)((strength << 1) + 6);
    if (one_further(fighter, 1, FAR_58274, strength, 0)) n++;
    animation(c, fighter, n & 0xFFFF);
}

/* (fighter): step 0 the opening, the meter by 2; with forward held (+290 bit 1) the animation 0x1F and
   +310 set, else +310 cleared and 0xB for a person with choice 1 and nothing held back, otherwise 0xA
   within 49 of the opponent and 0xB further; later the attack's frames. */
SFA_FUNC(08966E24, attack_start_a_b) {
    gaddr fighter = ARG(0);
    if (*B(fighter + F_STEP) != 0) { ARG(0) = fighter; f_0886D678(c); return; }
    opening(c, fighter);
    meter(c, fighter, 2);
    uint32_t stick = *H(fighter + F_STICK);
    if (stick & 2) { animation(c, fighter, 0x1F); *B(fighter + F_310) = 1; return; }
    *B(fighter + F_310) = 0;
    uint32_t n;
    if (S8(fighter + F_IS_CPU) == 0 && S8(fighter + F_CHOICE) == 1 && (stick & 1) == 0) n = 0xB;
    else n = S16(fighter + F_REACH) < 49 ? 0xA : 0xB;
    animation(c, fighter, n);
}

/* (fighter): step 0 its first step and the animation twice the strength (one further as above,
   FAR_944B4; with no choice made 2 becomes 0x1F); later the attack's frames. */
SFA_FUNC(08983604, attack_start_2s_1f) {
    gaddr fighter = ARG(0);
    if (*B(fighter + F_STEP) != 0) { ARG(0) = fighter; f_0886D678(c); return; }
    first_step(c, fighter);
    int32_t strength = S8(fighter + F_STRENGTH);
    uint32_t n = (uint32_t)(strength << 1);
    if (one_further(fighter, 1, FAR_944B4, strength, 0)) n++;
    if (S8(fighter + F_CHOICE) == -1 && n == 2) n = 0x1F;
    animation(c, fighter, n);
}

/* (fighter): step 0 the opening, the meter by 1; with forward held the animation 0x1E (asked twice),
   else 9 for a person with choice 1 and nothing held back, otherwise 8 within 49 of the opponent and 9
   further; later the attack's frames. */
SFA_FUNC(08966D44, attack_start_8_9) {
    gaddr fighter = ARG(0);
    if (*B(fighter + F_STEP) != 0) { ARG(0) = fighter; f_0886D678(c); return; }
    opening(c, fighter);
    meter(c, fighter, 1);
    uint32_t stick = *H(fighter + F_STICK), n = 0x1E;
    if (stick & 2) animation(c, fighter, 0x1E);
    else if (S8(fighter + F_IS_CPU) == 0 && S8(fighter + F_CHOICE) == 1 && (stick & 1) == 0) n = 9;
    else n = S16(fighter + F_REACH) < 49 ? 8 : 9;
    animation(c, fighter, n);
}

/* (fighter): standing (+696 cleared), the step's handler (STEPS_BE80, STEPS_BE88 with +193); crouching
   (+696 set), step 0 its first step and the animation strength + 0xC (0xF with +193), later the
   attack's frames. */
SFA_FUNC(0899E38C, attack_by_stance_b) {
    gaddr fighter = ARG(0);
    uint32_t step = *B(fighter + F_STEP);
    if (S8(fighter + F_STANCE) == 0) {
        *B(fighter + F_CROUCHING) = 0;
        gaddr steps = S8(fighter + F_JUMP_FLAG) != 0 ? STEPS_BE88 : STEPS_BE80;
        uint32_t handler = *W(steps + (step << 2));
        ARG(0) = fighter; ARG(1) = handler;
        rt_call_indirect(c, handler);
        return;
    }
    *B(fighter + F_CROUCHING) = 1;
    if (step != 0) { ARG(0) = fighter; f_0886D678(c); return; }
    first_step(c, fighter);
    uint32_t base = S8(fighter + F_JUMP_FLAG) != 0 ? 0xF : 0xC;
    animation(c, fighter, (uint32_t)(S8(fighter + F_STRENGTH) + (int32_t)base) & 0xFFFF);
}

/* (fighter): step 0 its first step and the animation twice the strength (one further for a person
   with choice 1, else by FAR_8B77C); animation 5 with no choice made sets +310; later the attack's
   frames. */
SFA_FUNC(08966B54, attack_start_2s_310) {
    gaddr fighter = ARG(0);
    if (*B(fighter + F_STEP) != 0) { ARG(0) = fighter; f_0886D678(c); return; }
    first_step(c, fighter);
    int32_t strength = S8(fighter + F_STRENGTH);
    int32_t n = (int16_t)(strength << 1);
    if (one_further(fighter, 0, FAR_8B77C, strength, 1)) n = (int16_t)(n + 1);
    if (n == 5 && S8(fighter + F_CHOICE) == -1) *B(fighter + F_310) = 1;
    animation(c, fighter, (uint32_t)n & 0xFFFF);
}

/* (fighter): step 0 its first step and the animation twice the strength (6 more with +193; one further
   for a person with choice 1, else by FAR_85976, FAR_8597C with +193); later the attack's frames. */
SFA_FUNC(0895C18C, attack_start_2s_193) {
    gaddr fighter = ARG(0);
    if (*B(fighter + F_STEP) != 0) { ARG(0) = fighter; f_0886D678(c); return; }
    first_step(c, fighter);
    int32_t strength = S8(fighter + F_STRENGTH);
    int second = S8(fighter + F_JUMP_FLAG) != 0;
    uint32_t n = (uint32_t)((strength << 1) + (second ? 6 : 0)) & 0xFFFF;
    if (one_further(fighter, 0, second ? FAR_8597C : FAR_85976, strength, 0)) n = (n + 1) & 0xFFFF;
    animation(c, fighter, n);
}

/* ---- moves that pick by strength, distance or the stick -------------------------------------------- */

void f_0890EED0(Cpu *c); void f_0890EDD0(Cpu *c); void f_0890EE10(Cpu *c);
void f_0893BE84(Cpu *c); void f_0893C254(Cpu *c);

#define F_567          567
#define F_NEAR_3BB     0x3BB         /* s8: -1 for the near version */

/* (fighter): the next step, facing the opponent, flagged, +123 cleared, an attack begins, the meter by
   the strength; light 0x0890EED0; with +567 0x0890EDD0; medium with forward held step 2 and animation
   0x1E; else 0x0890EE10. */
SFA_FUNC(0890ECFC, move_start_0ecfc) {
    gaddr fighter = ARG(0);
    *B(fighter + F_STEP) = (uint8_t)(*B(fighter + F_STEP) + 1);
    *B(fighter + F_FACING) = (uint8_t)S8(fighter + F_TOWARDS);
    *B(fighter + F_SPECIAL_FLAG) = 1;
    *B(fighter + 123) = 0;
    CALL1(f_08863114, fighter);
    CALL2(f_0886CA2C, fighter, (uint32_t)(int32_t)S8(fighter + F_STRENGTH));
    int32_t strength = S8(fighter + F_STRENGTH);
    if (strength == 0) CALL1(f_0890EED0, fighter);
    else if (S8(fighter + F_567) != 0) CALL1(f_0890EDD0, fighter);
    else if (strength == 1 && (*H(fighter + F_STICK) & 2)) { *B(fighter + F_STEP) = 2; CALL2(f_08861674, fighter, 0x1E); }
    else CALL1(f_0890EE10, fighter);
}

/* (fighter): facing the opponent, flagged, an attack begins; the computer (or no choice made) goes by
   distance; a person picks: the next step, +0x3BB cleared, the meter by strength, then the far
   animation (far + strength), or, holding back, one more step, +0x3BB = -1 and the near one. */
static void move_far_or_near_pick(Cpu *c, GuestFunc by_distance, uint32_t far, uint32_t near) {
    gaddr fighter = ARG(0);
    *B(fighter + F_FACING) = (uint8_t)S8(fighter + F_TOWARDS);
    *B(fighter + F_SPECIAL_FLAG) = 1;
    CALL1(f_08863114, fighter);
    if (S8(fighter + F_IS_CPU) != 0 || S8(fighter + F_CHOICE) == -1) { CALL1(by_distance, fighter); return; }
    *B(fighter + F_STEP) = (uint8_t)(*B(fighter + F_STEP) + 1);
    *B(fighter + F_NEAR_3BB) = 0;
    CALL2(f_0886CA2C, fighter, (uint32_t)(int32_t)S8(fighter + F_STRENGTH));
    if (!(*H(fighter + F_STICK) & 1)) { CALL2(f_08861674, fighter, (uint32_t)(S8(fighter + F_STRENGTH) + (int32_t)far) & 0xFFFF); return; }
    *B(fighter + F_STEP) = (uint8_t)(*B(fighter + F_STEP) + 1);
    *B(fighter + F_NEAR_3BB) = 0xFF;
    CALL2(f_08861674, fighter, (uint32_t)(S8(fighter + F_STRENGTH) + (int32_t)near) & 0xFFFF);
}
SFA_FUNC(0893C060, move_pick_3c060) { move_far_or_near_pick(c, f_0893BE84, 0x3A, 0x18); }
SFA_FUNC(0893C174, move_pick_3c174) { move_far_or_near_pick(c, f_0893C254, 0x3D, 0x46); }

/* ---- a move from the buttons, and the attack's step ------------------------------------------------ */

void f_08836E60(Cpu *c);   /* (1, 3, mode) */
void f_0886BCB8(Cpu *c);   /* (fighter): its buttons */
void f_08863A9C(Cpu *c);   /* (fighter, out): the strength and kind asked for, two bytes */
void f_0886DC3C(Cpu *c);
void f_0886469C(Cpu *c);   /* (fighter): standing */
void f_08864740(Cpu *c);   /* (fighter): crouching */
void f_08876A0C(Cpu *c);   /* (fighter): 1 when the computer starts again */
void f_0886BE50(Cpu *c);
void f_0886BD68(Cpu *c); void f_0886BE08(Cpu *c); void f_0886BB1C(Cpu *c); void f_088371F8(Cpu *c);

#define F_HELD_752_MS  752           /* u16: bits 0, 1 a direction, bit 2 down */
#define F_SPECIAL_KIND 193
#define F_MOVE_LISTS   0x08A200F4u   /* by character: (standing, crouching) u16 bit lists */
#define F_CAN_ATTACK   638

static gaddr stack_take(Cpu *c, uint32_t n) { c->r[29] -= n; return c->r[29]; }
static void stack_give(Cpu *c, uint32_t n) { c->r[29] += n; }

/* (fighter): unless GAME + 57 is 3, the computer calls 0x08836E60 (1, 3, that mode). */
SFA_FUNC(088371F8, special_cue_if_chosen) {
    gaddr fighter = ARG(0);
    int32_t mode = S8(GAME + 57);
    if (mode == 3 || S8(fighter + F_IS_CPU) == 0) return;
    ARG(0) = 1; ARG(1) = 3; ARG(2) = (uint32_t)mode; f_08836E60(c);
}

/* (fighter, strength, held): 1 unless it holds a direction (outside the crouch step, +192 = 2) and its
   character's list (the crouching one when down is held) has the bit for this strength (+6 when held,
   +1 without forward). */
SFA_FUNC(0886BD68, special_not_listed) {
    gaddr fighter = ARG(0);
    uint32_t strength = ARG(1) & 0xFF, held = ARG(2) & 0xFF;
    uint32_t dirs = *H(fighter + F_HELD_752_MS);
    if ((dirs & 3) == 0 || S8(fighter + F_STANCE) == 2) { RETURN(1); return; }
    gaddr list = *W(F_MOVE_LISTS + ((uint32_t)S8(fighter + F_CHARACTER) << 2));
    uint32_t bits = *H(list + ((dirs & 4) ? 2u : 0u));
    if (held) strength = (strength + 6) & 0xFF;
    if ((dirs & 2) == 0) strength = (strength + 1) & 0xFF;
    RETURN((bits & (1u << (strength & 31))) == 0);
}

/* (fighter, buttons, strength, held): the buttons' bit for this strength (+6 crouching outside the
   crouch step, +3 held). */
SFA_FUNC(0886BE08, special_button_bit) {
    gaddr fighter = ARG(0);
    uint32_t buttons = ARG(1), strength = ARG(2) & 0xFF, held = ARG(3) & 0xFF;
    uint32_t n = (S8(fighter + F_STANCE) != 2 && (*H(fighter + F_HELD_752_MS) & 4)) ? 6 : 0;
    if (held) n += 3;
    RETURN(buttons & (1u << ((n + strength) & 31)));
}

/* (fighter): 1 when an attack starts from its buttons. Not while a side is held or the game halts, or
   when something stops it; characters 0x11 and 0x13 with no choice made need +792 bits 0 / 20 / 21
   (outside the crouch step, or without +327); it needs +123 and a button pressed. The strength and kind
   asked for come from 0x08863A9C; on the ground it needs +638, the buttons' bit and the character's
   list. Then the strength, the kind, crouching with down held, 0x088371F8 and 0x0886DC3C. */
SFA_FUNC(0886BB1C, special_from_buttons) {
    gaddr fighter = ARG(0);
    if ((S8(0x092E1228u + 13) | S8(GAME + 38)) != 0) { RETURN(0); return; }
    if (CALL1(f_088632C4, fighter) != 0) { RETURN(0); return; }
    if (S8(fighter + F_CHOICE) == -1) {
        int32_t who = S8(fighter + F_CHARACTER);
        if ((who == 0x11 || who == 0x13) && !(S8(fighter + F_STANCE) == 2 && S8(fighter + 327) != 0)
            && (*W(fighter + 792) & 0x300001u) == 0) { RETURN(0); return; }
    }
    if (S8(fighter + 123) == 0 || (*H(fighter + F_PRESSED) & 0x3F0) == 0) { RETURN(0); return; }
    uint32_t buttons = CALL1(f_0886BCB8, fighter);
    gaddr asked = stack_take(c, 0x20) + 16;
    ARG(0) = fighter; ARG(1) = asked; f_08863A9C(c);
    uint32_t strength = *B(asked), kind = *B(asked + 1);
    stack_give(c, 0x20);
    if (S8(fighter + 80) == 0) {
        if (S8(fighter + F_CAN_ATTACK) == 0) { RETURN(0); return; }
        ARG(0) = fighter; ARG(1) = buttons; ARG(2) = strength; ARG(3) = kind; f_0886BE08(c);
        if (c->r[2] == 0) { RETURN(0); return; }
        ARG(0) = fighter; ARG(1) = strength; ARG(2) = kind; f_0886BD68(c);
        if (c->r[2] == 0) { RETURN(0); return; }
    }
    *B(fighter + F_STRENGTH) = (uint8_t)strength; *B(fighter + F_SPECIAL_KIND) = (uint8_t)kind;
    *B(fighter + F_STANCE) = (*H(fighter + F_HELD_752_MS) & 4) ? 1 : 0;
    CALL1(f_088371F8, fighter);
    CALL1(f_0886DC3C, fighter);
    RETURN(1);
}

/* (fighter): the attack's frames: once it ends it stands or crouches (by +192; character 7 clears
   +0x334 first); until then the computer goes back to step 0 when 0x08876A0C says so, a person on a
   new attack from its buttons (with 0x0886BE50 first when the cue is negative), +567 = -1; ticked. */
SFA_FUNC(0886D678, attack_step) {
    gaddr fighter = ARG(0);
    if (S8(fighter + 75) < 0) {
        if (S8(fighter + F_CHARACTER) == 7) *B(fighter + 0x334) = 0;
        CALL1(S8(fighter + F_STANCE) == 0 ? f_0886469C : f_08864740, fighter);
        return;
    }
    if (S8(fighter + F_IS_CPU) != 0) {
        if (CALL1(f_08876A0C, fighter) != 0) *B(fighter + F_STEP) = 0;
    } else if ((S8(fighter + 77) < 0 && CALL1(f_0886BE50, fighter) != 0) || CALL1(f_0886BB1C, fighter) != 0) {
        *B(fighter + F_STEP) = 0; *B(fighter + 567) = 0xFF;
    }
    CALL1(f_08861848, fighter);
}

void f_088D3514(Cpu *c);   /* (fighter) */
void f_088616EC(Cpu *c);   /* (fighter, n): its animation n */

/* (fighter): special `move` flagged, facing the opponent, strength `strength`, +777 set, 0x088D3514 and
   the animation. */
static void move_start_anim(Cpu *c, uint8_t move, uint8_t strength, uint32_t animation) {
    gaddr fighter = ARG(0);
    *B(fighter + F_SPECIAL) = move;
    *B(fighter + F_FACING) = (uint8_t)S8(fighter + F_TOWARDS);
    *B(fighter + F_SPECIAL_FLAG) = 1;
    *B(fighter + F_STRENGTH) = strength;
    *B(fighter + 777) = 1;
    ARG(1) = strength ? strength : (uint32_t)(int32_t)S8(fighter + F_TOWARDS);
    ARG(0) = fighter; f_088D3514(c);
    CALL2(f_088616EC, fighter, animation);
}
SFA_FUNC(089B760C, move_start_b760c) { move_start_anim(c, 0xA, 0, 0x2C); }
SFA_FUNC(089BDE08, move_start_bde08) { move_start_anim(c, 0xD, 2, 0x44); }
SFA_FUNC(089C338C, move_start_c338c) { move_start_anim(c, 0xC, 2, 0x28); }
SFA_FUNC(089CA13C, move_start_ca13c) { move_start_anim(c, 0xD, 2, 0x3F); }

void f_08862D88(Cpu *c); void f_0886CD5C(Cpu *c); void f_0894E548(Cpu *c);

/* (fighter, character): its character becomes it; for 0x11 / 0x13 the first five words of its data
   from 0x08A793B4 / 0x08A793C8, its parts (0x0894E548) and its data's +64 / +68 = 0x0894D0EC /
   0x08948E94 or 0x0894D408 / 0x08948F7C; then 0x08862D88 and 0x0886CD5C. */
SFA_FUNC(0894CC44, fighter_change_11_13) {
    gaddr fighter = ARG(0);
    uint32_t who = ARG(1) & 0xFF;
    *B(fighter + F_CHARACTER) = (uint8_t)ARG(1);
    if (who == 0x11 || who == 0x13) {
        int first = who == 0x11;
        gaddr data = *W(fighter + 416), from = first ? 0x08A793B4u : 0x08A793C8u;
        for (uint32_t n = 0; n < 5; n++) *W(data + 4 * n) = *W(from + 4 * n);
        CALL1(f_0894E548, fighter);
        *W(*W(fighter + 416) + 64) = first ? 0x0894D0ECu : 0x0894D408u;
        *W(*W(fighter + 416) + 68) = first ? 0x08948E94u : 0x08948F7Cu;
    }
    CALL1(f_08862D88, fighter);
    CALL1(f_0886CD5C, fighter);
}

/* ---- normal attacks by stance with steps of their own; a charge used ------------------------------- */

void f_089836E0(Cpu *c); void f_08983AB4(Cpu *c);
void f_08867C30(Cpu *c);   /* (fighter, n): command n */
void f_0887C408(Cpu *c);   /* (fighter, side, n): a voice */
void f_0893202C(Cpu *c);

#define CHARGE_VOICES  0x08A6DC14u   /* s16 by the charges left */

/* (fighter): standing: without +193 step 0 its first step and the animation twice the strength + 1;
   with +193 step 0 at strength 1 with forward held is step 2 with the meter by 1 and animation 0x1E,
   else its first step and twice the strength + 6; step 1 the attack's frames; step 2 ticked, standing
   at the animation's end, else pushed along. Crouching: step 0 its first step and the strength + 0xC
   (3 more with +193); later the attack's frames. */
static void stance_steps(Cpu *c) {
    gaddr fighter = ARG(0);
    uint32_t step = *B(fighter + F_STEP);
    if (S8(fighter + F_STANCE) != 0) {
        *B(fighter + F_CROUCHING) = 1;
        if (step != 0) { CALL1(f_0886D678, fighter); return; }
        first_step(c, fighter);
        uint32_t n = (uint32_t)S8(fighter + F_STRENGTH) & 0xFFFF;
        if (S8(fighter + F_JUMP_FLAG) != 0) n = (n + 3) & 0xFFFF;
        animation(c, fighter, (n + 0xC) & 0xFFFF);
        return;
    }
    *B(fighter + F_CROUCHING) = 0;
    if (S8(fighter + F_JUMP_FLAG) == 0) {
        if (step != 0) { CALL1(f_0886D678, fighter); return; }
        first_step(c, fighter);
        animation(c, fighter, (uint32_t)((S8(fighter + F_STRENGTH) << 1) + 1) & 0xFFFF);
        return;
    }
    if (step == 0) {
        *B(fighter + F_STEP) = 1; *B(fighter + F_FACING) = *B(fighter + F_TOWARDS);
        *B(fighter + F_SPECIAL_FLAG) = 1;
        if (S8(fighter + F_STRENGTH) == 1 && (*H(fighter + F_STICK) & 2)) {
            *B(fighter + F_STEP) = 2;
            meter(c, fighter, 1);
            animation(c, fighter, 0x1E);
        } else {
            CALL1(f_08863114, fighter);
            meter(c, fighter, (uint32_t)S8(fighter + F_STRENGTH));
            animation(c, fighter, (uint32_t)((S8(fighter + F_STRENGTH) << 1) + 6) & 0xFFFF);
        }
    } else if (step == 1) CALL1(f_0886D678, fighter);
    else if (step == 2) {
        CALL1(f_08861848, fighter);
        if (S8(fighter + 75) < 0) CALL1(f_0886469C, fighter);
        else push_forward(fighter);
    }
}
SFA_FUNC(08993A60, attack_stance_steps)   { stance_steps(c); }
SFA_FUNC(0899A660, attack_stance_steps_b) { stance_steps(c); }

/* (fighter): standing 0x08983604 (0x089836E0 with +193); crouching 0x08983A38 (0x08983AB4 with +193). */
SFA_FUNC(0898358C, attack_by_stance_d) {
    gaddr fighter = ARG(0);
    int32_t second = S8(fighter + F_JUMP_FLAG);
    ARG(1) = (uint32_t)second;
    if (S8(fighter + F_STANCE) == 0) {
        *B(fighter + F_CROUCHING) = 0;
        if (second != 0) f_089836E0(c); else f_08983604(c);
    } else {
        ARG(2) = 1; *B(fighter + F_CROUCHING) = 1;
        if (second != 0) f_08983AB4(c); else f_08983A38(c);
    }
}

/* (fighter): with charges left (+0x339) and a punch pressed (or command 6), one is used: +0x334 = -1,
   step 4 and the voice for the charges left; then 0x0893202C. */
SFA_FUNC(08931C78, charge_use) {
    gaddr fighter = ARG(0);
    if (S8(fighter + 0x339) != 0) {
        int go = (*H(fighter + F_PRESSED) & 0x70) != 0;
        if (!go) { ARG(0) = fighter; ARG(1) = 6; f_08867C30(c); go = c->r[2] != 0; }
        if (go) {
            *B(fighter + 0x334) = 0xFF;
            *B(fighter + 0x339) = (uint8_t)(S8(fighter + 0x339) - 1);
            *B(fighter + F_STEP) = 4;
            CALL3(f_0887C408, fighter, (uint32_t)S8(fighter + 337), (uint32_t)(int32_t)S16(CHARGE_VOICES + (uint32_t)(S8(fighter + 0x339) * 2)));
        }
    }
    CALL1(f_0893202C, fighter);
}

/* ---- special starts with their meter: rushes by guard, a super, part characters' starts ----------- */

void f_088616EC(Cpu *c);   /* (fighter, n): its animation n of the second list */
void f_08837098(Cpu *c); void f_088370D8(Cpu *c); void f_088D34F4(Cpu *c); void f_089A3F24(Cpu *c); void f_089A3ED8(Cpu *c);
void f_08863A50(Cpu *c); void f_08863114(Cpu *c); void f_0887D144(Cpu *c); void f_089B2A64(Cpu *c);
void f_088D3180(Cpu *c);

#define F_262_MS       262
#define F_GUARD_78     78
#define F_502          502
#define F_820_MS       820           /* a word */
#define STARTS_820     0x08A85AC0u   /* u8 by the opponent's character */

static void step_on_ms(gaddr fighter) { *B(fighter + F_STEP) = (uint8_t)(*B(fighter + F_STEP) + 1); }
static void second_animation(Cpu *c, gaddr fighter, uint32_t n) { ARG(0) = fighter; ARG(1) = n; f_088616EC(c); }
static void counted(Cpu *c, gaddr fighter) { ARG(0) = fighter; f_08837098(c); }
static uint32_t plus_strength(gaddr fighter, int32_t n) { return (uint32_t)(S8(fighter + F_STRENGTH) + n) & 0xFFFF; }

/* (fighter): the next step, +262 set, the meter by 5, counted, +82 = 9, +820 = 11, guard 4,
   0x089A3F24, x still, +100 = 2 and 0x089A3ED8. */
SFA_FUNC(089A3E5C, special_charge_start) {
    gaddr fighter = ARG(0);
    step_on_ms(fighter); *B(fighter + F_262_MS) = 1;
    meter(c, fighter, 5);
    counted(c, fighter);
    *H(fighter + F_TIMER) = 9; *W(fighter + F_820_MS) = 0xB; *B(fighter + F_GUARD_78) = 4;
    ARG(0) = fighter; f_089A3F24(c);
    *W(fighter + F_SPEED_X) = 0; *W(fighter + F_SPEED_Y) = 2;
    ARG(0) = fighter; f_089A3ED8(c);
}

/* (fighter): step 3, +192 = 2, +235 set, 0x08863A50, the meter by strength and move 0x12 (0x18 with a
   guard), 3 on with +193, plus strength. */
static void rush_by_guard(Cpu *c) {
    gaddr fighter = ARG(0);
    *B(fighter + F_STEP) = 3; *B(fighter + F_STANCE) = 2; *B(fighter + F_SPECIAL_FLAG) = 1;
    ARG(0) = fighter; f_08863A50(c);
    meter(c, fighter, (uint32_t)S8(fighter + F_STRENGTH));
    uint32_t n = S8(fighter + F_GUARD_78) != 0 ? 0x18 : 0x12;
    if (S8(fighter + F_JUMP_FLAG) != 0) n += 3;
    animation(c, fighter, (n + (uint32_t)S8(fighter + F_STRENGTH)) & 0xFFFF);
}
SFA_FUNC(089095C4, rush_by_guard_a) { rush_by_guard(c); }
SFA_FUNC(0895C29C, rush_by_guard_b) { rush_by_guard(c); }

/* (fighter): step 3, +235 set, 0x08863A50, the meter by strength and move 0x12 (0x21 with no choice
   made), 6 on with a guard and 3 with +193, plus strength. */
SFA_FUNC(08983C14, rush_by_choice) {
    gaddr fighter = ARG(0);
    *B(fighter + F_STEP) = 3; *B(fighter + F_SPECIAL_FLAG) = 1;
    ARG(0) = fighter; f_08863A50(c);
    meter(c, fighter, (uint32_t)S8(fighter + F_STRENGTH));
    uint32_t n = S8(fighter + F_CHOICE) == -1 ? 0x21 : 0x12;
    if (S8(fighter + F_GUARD_78) != 0) n += 6;
    if (S8(fighter + F_JUMP_FLAG) != 0) n += 3;
    animation(c, fighter, n + (uint32_t)S8(fighter + F_STRENGTH));
}

/* (fighter): the next step, +262 / +502 set, the meter by 2, counted and animation 0x29 + strength
   (6 + strength with a choice made). */
SFA_FUNC(089A3AEC, special_by_choice) {
    gaddr fighter = ARG(0);
    step_on_ms(fighter); *B(fighter + F_262_MS) = 1; *B(fighter + F_502) = 1;
    meter(c, fighter, 2);
    counted(c, fighter);
    second_animation(c, fighter, plus_strength(fighter, S8(fighter + F_CHOICE) == 0 ? 0x29 : 6));
}

/* (fighter): a super: the next step, +696 / +260 cleared, +543 = 2, +0x53 = -1, 0x0887D144, 144 of the
   meter spent, 0x088370D8, 0x089B2A64 (8) and animation 0x31. */
SFA_FUNC(089B2214, super_start_31) {
    gaddr fighter = ARG(0);
    step_on_ms(fighter);
    *B(fighter + F_CROUCHING) = 0; *B(fighter + 543) = 2; *B(fighter + 260) = 0; *B(fighter + 0x53) = 0xFF;
    ARG(0) = fighter; f_0887D144(c);
    meter(c, fighter, 0xFFFFFF70u);
    ARG(0) = fighter; f_088370D8(c);
    ARG(0) = fighter; ARG(1) = 8; f_089B2A64(c);
    second_animation(c, fighter, 0x31);
}

/* (part character): the next step, its meter by 4, counted, animation 8 standing (special 2) or 9
   crouching, +262 set. */
SFA_FUNC(089C7CCC, part_special_stance) {
    gaddr part = ARG(0);
    step_on_ms(part);
    ARG(0) = part; ARG(1) = 4; f_088D34F4(c);
    counted(c, part);
    int standing = S8(part + F_SPECIAL) == 2;
    *B(part + F_CROUCHING) = standing ? 0 : 1;
    second_animation(c, part, standing ? 8 : 9);
    *B(part + F_262_MS) = 1;
}

/* (fighter): the next step facing the opponent, +235 set, 0x08863114, the meter by strength and move
   0xC + strength (3 on with +193, kept to a byte). */
SFA_FUNC(08905E50, special_face_list_byte) {
    gaddr fighter = ARG(0);
    step_on_ms(fighter);
    *B(fighter + F_FACING) = (uint8_t)S8(fighter + F_TOWARDS); *B(fighter + F_SPECIAL_FLAG) = 1;
    ARG(0) = fighter; f_08863114(c);
    meter(c, fighter, (uint32_t)S8(fighter + F_STRENGTH));
    int32_t n = (int8_t)(S8(fighter + F_STRENGTH) + 0xC);
    if (S8(fighter + F_JUMP_FLAG) != 0) n = (int8_t)(n + 3);
    animation(c, fighter, (uint32_t)n & 0xFFFF);
}

/* (fighter): the next step, +262 set, the meter by 8, counted, a hop (x 4.0, y 2.5 falling -0.625) in
   the air with +235 and animation 0x11. */
SFA_FUNC(0890B8D0, special_hop_11) {
    gaddr fighter = ARG(0);
    step_on_ms(fighter); *B(fighter + F_262_MS) = 1;
    meter(c, fighter, 8);
    counted(c, fighter);
    *W(fighter + F_SPEED_X) = 0x40000; *W(fighter + F_SPEED_Y) = 0x28000;
    *W(fighter + F_BRAKE_X) = 0; *W(fighter + F_BRAKE_Y) = 0xFFFF6000u;
    *B(fighter + F_SPECIAL_FLAG) = 1; *B(fighter + F_AIR) = 1;
    second_animation(c, fighter, 0x11);
}

/* (fighter): the next step, +196 / +696 / +235 cleared, +262 set (+502 too with +80), +820 by the
   opponent's character, the meter by 2, counted and animation 0x17. */
SFA_FUNC(0895DAE0, special_start_17) {
    gaddr fighter = ARG(0), other = *W(fighter + F_OPPONENT);
    step_on_ms(fighter);
    *B(fighter + 196) = 0; *B(fighter + F_CROUCHING) = 0; *B(fighter + F_SPECIAL_FLAG) = 0;
    *B(fighter + F_262_MS) = 1;
    if (S8(fighter + 80) != 0) *B(fighter + F_502) = 1;
    *W(fighter + F_820_MS) = *B(STARTS_820 + (uint32_t)(int32_t)S8(other + F_CHARACTER));
    meter(c, fighter, 2);
    counted(c, fighter);
    second_animation(c, fighter, 0x17);
}

/* (part character): the next step, its meter by 4, counted, a hop (x 5.0, y 4.0 falling -0.375) at
   strengths 0 - 2, 0x088D3180, animation 0xC + strength and +262 set. */
SFA_FUNC(089C7F98, part_special_hop_c) {
    gaddr part = ARG(0);
    step_on_ms(part);
    ARG(0) = part; ARG(1) = 4; f_088D34F4(c);
    counted(c, part);
    int32_t strength = S8(part + F_STRENGTH);
    if (strength >= 0 && strength < 3) {
        *W(part + F_SPEED_X) = 0x50000; *W(part + F_SPEED_Y) = 0x40000;
        *W(part + F_BRAKE_X) = 0; *W(part + F_BRAKE_Y) = 0xFFFFA000u;
    }
    ARG(0) = part; f_088D3180(c);
    second_animation(c, part, (uint32_t)(S8(part + F_STRENGTH) + 0xC));
    *B(part + F_262_MS) = 1;
}

/* (fighter): standing, the next step, +10 / +123 cleared, +262 set, the meter by 6, counted; in the air
   animation 0x31 + strength (+10 set), on the ground 0xD + strength. */
SFA_FUNC(0895D48C, special_air_or_ground) {
    gaddr fighter = ARG(0);
    *B(fighter + F_CROUCHING) = 0;
    step_on_ms(fighter);
    *B(fighter + 10) = 0; *B(fighter + F_HIT_STOPPED) = 0; *B(fighter + F_262_MS) = 1;
    meter(c, fighter, 6);
    counted(c, fighter);
    if (S8(fighter + F_AIR) != 0) { second_animation(c, fighter, plus_strength(fighter, 0x31)); *B(fighter + 10) = 1; }
    else second_animation(c, fighter, plus_strength(fighter, 0xD));
}

/* ---- more special starts with their meter, the meter's gain by a rate ---------------------------- */

void f_089967C8(Cpu *c); void f_0886E3CC(Cpu *c);
void f_0887C408(Cpu *c);   /* (fighter, side, n): a voice */

#define F_MARK_MS      0x334         /* +3 / +4 cleared, +5 a count */
#define SPEEDS_8328    0x08A58328u   /* x, y, x slowing, fall by strength */
#define METER_RATES    0x08A1BDFEu   /* u8 by +804: tenths */
#define F_RATE         804           /* u16 */

/* (fighter): standing, the next step, +123 cleared, +262 set, the meter by strength + 6, counted and
   animation 3 + strength. */
static void special_3_m6(Cpu *c) {
    gaddr fighter = ARG(0);
    *B(fighter + F_CROUCHING) = 0; step_on_ms(fighter); *B(fighter + F_HIT_STOPPED) = 0;
    *B(fighter + F_262_MS) = 1;
    meter(c, fighter, (uint32_t)(S8(fighter + F_STRENGTH) + 6));
    counted(c, fighter);
    second_animation(c, fighter, plus_strength(fighter, 3));
}
SFA_FUNC(0898F68C, special_3_m6_a) { special_3_m6(c); }
SFA_FUNC(08994DE4, special_3_m6_b) { special_3_m6(c); }

/* (fighter): the next step, +262 set, standing, voice 0x212, the meter by 6, counted and 0x089967C8. */
SFA_FUNC(08996760, special_voice_212) {
    gaddr fighter = ARG(0);
    step_on_ms(fighter);
    *B(fighter + F_262_MS) = 1; *B(fighter + F_CROUCHING) = 0;
    ARG(0) = fighter; ARG(1) = (uint32_t)S8(fighter + 337); ARG(2) = 0x212; f_0887C408(c);
    meter(c, fighter, 6);
    counted(c, fighter);
    ARG(0) = fighter; f_089967C8(c);
}

/* (fighter): the next step, the meter by 15 and the speeds by strength (x, y, x slowing, fall). */
SFA_FUNC(0890A3F4, special_speeds_m15) {
    gaddr fighter = ARG(0);
    step_on_ms(fighter);
    meter(c, fighter, 0xF);
    gaddr speeds = SPEEDS_8328 + ((uint32_t)S8(fighter + F_STRENGTH) << 4);
    *W(fighter + F_SPEED_X) = *W(speeds); *W(fighter + F_SPEED_Y) = *W(speeds + 4);
    *W(fighter + F_BRAKE_X) = *W(speeds + 8); *W(fighter + F_BRAKE_Y) = *W(speeds + 12);
}

/* (fighter): the next step, +235 set, facing the opponent, its mark cleared, 0x08863114, the meter by
   strength and move 0xC + strength. */
SFA_FUNC(0890F6E8, special_face_c_mark) {
    gaddr fighter = ARG(0);
    step_on_ms(fighter);
    *B(fighter + F_SPECIAL_FLAG) = 1; *B(fighter + F_FACING) = (uint8_t)S8(fighter + F_TOWARDS);
    *B(fighter + F_MARK_MS) = 0;
    ARG(0) = fighter; f_08863114(c);
    meter(c, fighter, (uint32_t)S8(fighter + F_STRENGTH));
    animation(c, fighter, plus_strength(fighter, 0xC));
}

/* (fighter): +262 set, step 1, its mark cleared, the meter by 7, counted, the mark's count 3 and
   animation 0x24 + strength. */
SFA_FUNC(08931B80, special_start_24) {
    gaddr fighter = ARG(0);
    *B(fighter + F_262_MS) = 1; *B(fighter + F_STEP) = 1; *B(fighter + F_MARK_MS) = 0;
    meter(c, fighter, 7);
    counted(c, fighter);
    *B(fighter + F_MARK_MS + 5) = 3;
    second_animation(c, fighter, plus_strength(fighter, 0x24));
}

/* (fighter, amount): with no choice made and a rate (+804), the amount scaled by the rate in tenths;
   then the meter by it. */
SFA_FUNC(0886D560, meter_gain_rated) {
    gaddr fighter = ARG(0);
    int32_t amount = (int32_t)ARG(1);
    if (S8(fighter + F_CHOICE) == -1) {
        uint32_t rate = *H(fighter + F_RATE);
        if (rate != 0) {
            int64_t scaled = (int64_t)amount * (int32_t)*B(METER_RATES + rate);
            c->lo = (uint32_t)scaled; c->hi = (uint32_t)(scaled >> 32);
            DIV(c, (uint32_t)scaled, 10);
            amount = (int32_t)c->lo;
        }
    }
    ARG(2) = (uint32_t)amount;
    meter(c, fighter, (uint32_t)amount);
}

/* (fighter): the next step, +262 set, the meter by 5, counted, a dash (8.0 slowing 0.75) and animation
   0x1C + strength. */
SFA_FUNC(08915AF8, special_dash_1c) {
    gaddr fighter = ARG(0);
    step_on_ms(fighter); *B(fighter + F_262_MS) = 1;
    meter(c, fighter, 5);
    counted(c, fighter);
    *W(fighter + F_SPEED_X) = 0x80000; *W(fighter + F_BRAKE_X) = 0xFFFF4000u;
    second_animation(c, fighter, plus_strength(fighter, 0x1C));
}

/* (fighter): +262 set, step 1, the meter by 4, counted, its mark's +3 / +4 cleared, the computer's
   strength doubled, animation 0xE. */
SFA_FUNC(08930620, special_start_e) {
    gaddr fighter = ARG(0);
    *B(fighter + F_262_MS) = 1; *B(fighter + F_STEP) = 1;
    meter(c, fighter, 4);
    counted(c, fighter);
    *B(fighter + F_MARK_MS + 4) = 0; *B(fighter + F_MARK_MS + 3) = 0;
    if (S8(fighter + F_IS_CPU) != 0) *B(fighter + F_STRENGTH) = (uint8_t)(S8(fighter + F_STRENGTH) << 1);
    second_animation(c, fighter, 0xE);
}

/* (fighter): the next step, +262 set, the meter by 7, counted, 6.0 toward its facing and animation
   0xA + strength. */
SFA_FUNC(08930E30, special_dash_a) {
    gaddr fighter = ARG(0);
    step_on_ms(fighter); *B(fighter + F_262_MS) = 1;
    meter(c, fighter, 7);
    counted(c, fighter);
    *W(fighter + F_SPEED_X) = *B(fighter + F_FACING) != 0 ? 0x60000u : 0xFFFA0000u;
    second_animation(c, fighter, plus_strength(fighter, 0xA));
}

/* (fighter): the next step, +262 set, the meter by 6, counted, a shake (8, 8), +551 cleared and
   animation 0x10 + strength. */
SFA_FUNC(08968CFC, special_start_10_cue) {
    gaddr fighter = ARG(0);
    step_on_ms(fighter); *B(fighter + F_262_MS) = 1;
    meter(c, fighter, 6);
    counted(c, fighter);
    ARG(0) = fighter; ARG(1) = 8; ARG(2) = 8; f_0886E3CC(c);
    *B(fighter + 551) = 0;
    second_animation(c, fighter, plus_strength(fighter, 0x10));
}

/* (part character): the next step, +262 set, +828 = 16, +832 = 60, its meter by 4, counted, +820 /
   +824 cleared and animation 0x12 + strength. */
SFA_FUNC(089B6204, part_special_12_hold) {
    gaddr part = ARG(0);
    step_on_ms(part); *B(part + F_262_MS) = 1;
    *W(part + 828) = 0x10; *W(part + 832) = 0x3C;
    ARG(0) = part; ARG(1) = 4; f_088D34F4(c);
    counted(c, part);
    *W(part + F_820_MS) = 0; *W(part + 824) = 0;
    second_animation(c, part, (uint32_t)(S8(part + F_STRENGTH) + 0x12));
}

/* ---- special starts by the distance or the held direction ------------------------------------- */

void f_088D3A64(Cpu *c);   /* (part, n): its level */
void f_089429CC(Cpu *c); void f_08942A68(Cpu *c);

#define BY_DISTANCE_A  0x08A9D4E0u   /* s16 by strength: the distance past which the far one */
#define BY_DISTANCE_B  0x08A9D4E6u   /* the same with +193 */

/* The next step facing the opponent, +235 set, 0x08863114 and the meter by strength. */
static void facing_start(Cpu *c, gaddr fighter) {
    step_on_ms(fighter);
    *B(fighter + F_FACING) = (uint8_t)S8(fighter + F_TOWARDS); *B(fighter + F_SPECIAL_FLAG) = 1;
    ARG(0) = fighter; f_08863114(c);
    meter(c, fighter, (uint32_t)(int32_t)S8(fighter + F_STRENGTH));
}
/* A person with choice 1 picks by the direction held; others by the distance. */
static int picks_by_hand(gaddr fighter) { return S8(fighter + F_IS_CPU) == 0 && S8(fighter + F_CHOICE) == 1; }
static void rising(gaddr fighter) { *B(fighter + F_STEP) = 2; *W(fighter + F_SPEED_Y) = 0x40000; *W(fighter + F_BRAKE_Y) = 0xFFFF8000u; }

/* (part character): the facing start, then its level: by hand 2 x strength + 6 (one more without
   forward held; at strength 2 step 3 / 4; at strength 1 holding back 0x1E rising, else step 6); else
   by strength and whether the distance is under 48 (6 / 7, 8 / 9, 0xA / 0xB; 0x1E at strength 1
   holding back). */
SFA_FUNC(089C3474, part_level_by_distance) {
    gaddr part = ARG(0);
    facing_start(c, part);
    int32_t strength = S8(part + F_STRENGTH);
    int near = S16(part + F_REACH) < 48;
    uint32_t n;
    if (picks_by_hand(part)) {
        uint32_t held = *H(part + F_STICK);
        n = (uint32_t)(strength * 2 + 6);
        if ((held & 1) == 0) { n += 1; if (strength == 2) *B(part + F_STEP) = 3; }
        else if (strength == 2) *B(part + F_STEP) = 4;
        if (strength == 1) {
            if (held & 2) { rising(part); n = 0x1E; }
            else { *B(part + F_STEP) = 6; *W(part + 828) = 0; }
        }
    } else if (strength < 0) n = 1;
    else if (strength == 0) n = near ? 6 : 7;
    else if (strength == 1) {
        if (*H(part + F_STICK) & 2) { rising(part); n = 0x1E; }
        else { *B(part + F_STEP) = 6; n = near ? 8 : 9; *W(part + 828) = 0; }
    } else if (strength == 2) { *B(part + F_STEP) = near ? 4 : 3; n = near ? 0xA : 0xB; }
    else n = 0;
    ARG(0) = part; ARG(1) = n; f_088D3A64(c);
}

/* (fighter): the facing start, then move 2 x strength (6 on with +193), one more by hand without
   forward held, else past its strength's distance. */
SFA_FUNC(089A2B88, special_by_distance_c) {
    gaddr fighter = ARG(0);
    facing_start(c, fighter);
    int32_t strength = S8(fighter + F_STRENGTH);
    int second = S8(fighter + F_JUMP_FLAG) != 0;
    int32_t far = S16((second ? BY_DISTANCE_B : BY_DISTANCE_A) + (uint32_t)(strength * 2));
    uint32_t n = (uint32_t)((strength << 1) + (second ? 6 : 0)) & 0xFFFF;
    if (picks_by_hand(fighter)) { if ((*H(fighter + F_STICK) & 1) == 0) n = (n + 1) & 0xFFFF; }
    else if (far < S16(fighter + F_REACH)) n = (n + 1) & 0xFFFF;
    animation(c, fighter, n);
}

/* (fighter): the facing start, then move 2 x strength (6 on with +193), one more by hand without
   forward held, else 65 or further away. */
SFA_FUNC(089B0554, special_by_distance_65) {
    gaddr fighter = ARG(0);
    facing_start(c, fighter);
    uint32_t twice = (uint32_t)(S8(fighter + F_STRENGTH) * 2);
    uint32_t one_more = picks_by_hand(fighter) ? (*H(fighter + F_STICK) & 1) == 0 : (int32_t)*H(fighter + F_REACH) >= 65;
    uint32_t n = S8(fighter + F_JUMP_FLAG) != 0 ? (one_more + 6) & 0xFFFF : one_more;
    animation(c, fighter, (n + twice) & 0xFFFF);
}

/* (fighter): step 1 facing the opponent, +235 set, the meter by strength, 0x08863114; with a choice
   made 0x089429CC; at strength 2 holding back step 2, a launch (18.0 along its facing slowing 0.0625,
   y 4.5 falling -0.375) and move 0x20; else 0x08942A68. */
SFA_FUNC(089428C8, special_launch_20) {
    gaddr fighter = ARG(0);
    *B(fighter + F_STEP) = 1;
    int32_t strength = S8(fighter + F_STRENGTH);
    *B(fighter + F_FACING) = (uint8_t)S8(fighter + F_TOWARDS); *B(fighter + F_SPECIAL_FLAG) = 1;
    meter(c, fighter, (uint32_t)strength);
    ARG(0) = fighter; f_08863114(c);
    ARG(0) = fighter;
    if (S8(fighter + F_CHOICE) != -1) { f_089429CC(c); return; }
    if (strength != 2 || (*H(fighter + F_STICK) & 2) == 0) { f_08942A68(c); return; }
    *B(fighter + F_STEP) = 2;
    *W(fighter + F_SPEED_Y) = 0x48000; *W(fighter + F_BRAKE_Y) = 0xFFFFA000u;
    int facing = *B(fighter + F_FACING) != 0;
    *W(fighter + F_SPEED_X) = facing ? 0x120000u : 0xFFEE0000u;
    *W(fighter + F_BRAKE_X) = facing ? 0xFFFFF000u : 0x1000u;
    animation(c, fighter, 0x20);
}

/* ---- special starts by button, distance and choice --------------------------------------------- */

#define BY_BUTTON_D_FAR 0x08A43A2Cu  /* s16 by strength */
#define BY_BUTTON_E_FAR 0x08A9BEB6u

/* The next step facing the opponent, +235 set and 0x08863114. */
static void facing_only(Cpu *c, gaddr fighter) {
    step_on_ms(fighter);
    *B(fighter + F_FACING) = (uint8_t)S8(fighter + F_TOWARDS); *B(fighter + F_SPECIAL_FLAG) = 1;
    ARG(0) = fighter; f_08863114(c);
}
/* One further: by hand without forward held, else past the strength's distance. */
static uint32_t one_more_by(gaddr fighter, gaddr far, int32_t strength) {
    if (picks_by_hand(fighter)) return (*H(fighter + F_STICK) & 1) == 0;
    return S16(far + (uint32_t)(strength * 2)) < S16(fighter + F_REACH);
}

/* (fighter): facing; holding back at strength 1 step 2, the meter by 1 and move 0x1E; with a choice
   made at strength 2 step 3, the meter by 2 and move 0x21; otherwise the meter by strength and move 2 x
   strength (one more as above; with no choice made 2 becomes 0x22 and 5 0x23). */
SFA_FUNC(088EE36C, special_by_button_d) {
    gaddr fighter = ARG(0);
    facing_only(c, fighter);
    int32_t strength = S8(fighter + F_STRENGTH);
    if (*H(fighter + F_STICK) & 2) {
        if (strength == 1) { *B(fighter + F_STEP) = 2; meter(c, fighter, 1); animation(c, fighter, 0x1E); return; }
        if (S8(fighter + F_CHOICE) != 0 && strength == 2) { *B(fighter + F_STEP) = 3; meter(c, fighter, 2); animation(c, fighter, 0x21); return; }
    }
    meter(c, fighter, (uint32_t)strength);
    strength = S8(fighter + F_STRENGTH);
    uint32_t n = ((uint32_t)(strength << 1) + one_more_by(fighter, BY_BUTTON_D_FAR, strength)) & 0xFFFF;
    if (S8(fighter + F_CHOICE) == -1) { if (n == 2) n = 0x22; else if (n == 5) n = 0x23; }
    animation(c, fighter, n);
}

/* (fighter): facing and the meter by strength; holding back at strength 1 step 2 and move 0x1E (0x1F
   with no choice made), at strength 2 step 7 and move 0x20; holding forward at strength 1 without
   choice 1 step 3 and the same 0x1E / 0x1F; otherwise move 2 x strength + 6 (one more as above). */
SFA_FUNC(0899E560, special_by_button_e) {
    gaddr fighter = ARG(0);
    facing_only(c, fighter);
    meter(c, fighter, (uint32_t)(int32_t)S8(fighter + F_STRENGTH));
    int32_t strength = S8(fighter + F_STRENGTH);
    uint32_t held = *H(fighter + F_STICK);
    int32_t choice = S8(fighter + F_CHOICE);
    uint32_t n;
    if (strength != 0 && (held & 2)) {
        if (strength != 1) { *B(fighter + F_STEP) = 7; n = 0x20; }
        else { *B(fighter + F_STEP) = 2; n = choice == -1 ? 0x1F : 0x1E; }
    } else if (strength != 0 && choice != 1 && (held & 1) && strength == 1) {
        *B(fighter + F_STEP) = 3; n = choice == -1 ? 0x1F : 0x1E;
    } else n = ((uint32_t)((strength << 1) + 6) + one_more_by(fighter, BY_BUTTON_E_FAR, strength)) & 0xFFFF;
    animation(c, fighter, n);
}

/* ---- a move by the stance it starts from -------------------------------------------------------- */

void f_0886D678(Cpu *c); void f_089013B0(Cpu *c); void f_08901688(Cpu *c); void f_089049E4(Cpu *c);
void f_08864888(Cpu *c);

#define BY_192_FAR     0x08A512BCu   /* s16 by strength */

/* Step 1 facing the opponent, +235 set, 0x08863114 and the meter by strength. */
static void begin_facing(Cpu *c, gaddr fighter) {
    *B(fighter + F_STEP) = 1;
    *B(fighter + F_FACING) = (uint8_t)S8(fighter + F_TOWARDS);
    *B(fighter + F_SPECIAL_FLAG) = 1;
    ARG(0) = fighter; f_08863114(c);
    meter(c, fighter, (uint32_t)(int32_t)S8(fighter + F_STRENGTH));
}

/* (fighter): a move by its stance (+192). Standing: step 0 begins with animation 2 x strength (6 on
   with +193), one more when far (by hand: forward not held; else past the strength's distance); later
   the attack step. Crouching: with +193 0x089013B0, else step 0 begins with animation 0xC + strength,
   later the attack step. Others, unless +199: with a hit-stop the leap 0x08901688; else 0x089049E4,
   and when that is below 0 down at the floor 0x08864888, otherwise ticked. */
SFA_FUNC(089011C0, move_by_192_011c0) {
    gaddr fighter = ARG(0);
    int32_t stance = S8(fighter + F_STANCE);
    if (stance == 0) {
        *B(fighter + F_CROUCHING) = 0;
        if (*B(fighter + F_STEP) != 0) { f_0886D678(c); return; }
        begin_facing(c, fighter);
        uint32_t n = ((S8(fighter + F_JUMP_FLAG) != 0 ? 6u : 0u) + (uint32_t)(S8(fighter + F_STRENGTH) << 1)) & 0xFFFF;
        int far = picks_by_hand(fighter) ? !(*H(fighter + F_STICK) & 1)
                                         : S16(BY_192_FAR + (uint32_t)(((int32_t)n >> 1) * 2)) < S16(fighter + F_REACH);
        animation(c, fighter, far ? (n + 1) & 0xFFFF : n);
    } else if (stance == 1) {
        *B(fighter + F_CROUCHING) = 1;
        if (S8(fighter + F_JUMP_FLAG) != 0) { ARG(0) = fighter; f_089013B0(c); }
        else if (*B(fighter + F_STEP) != 0) { ARG(0) = fighter; f_0886D678(c); }
        else { begin_facing(c, fighter); animation(c, fighter, plus_strength(fighter, 0xC)); }
    } else if (S8(fighter + 199) == 0) {
        ARG(0) = fighter;
        if (S8(fighter + F_HIT_STOPPED) != 0) { f_08901688(c); return; }
        f_089049E4(c);
        ARG(0) = fighter;
        if ((int32_t)c->r[2] < 0 && !(S16(fighter + 132) < S16(fighter + 22))) f_08864888(c);
        else f_08861848(c);
    }
}

/* ---- special starts that charge the meter ----------------------------------------------------- */

/* (fighter): the next step, +262 set, the meter by `gain`, counted and animation `base` + strength. */
static void special_start(Cpu *c, uint32_t gain, int32_t base) {
    gaddr fighter = ARG(0);
    step_on_ms(fighter); *B(fighter + F_262_MS) = 1;
    meter(c, fighter, gain);
    counted(c, fighter);
    second_animation(c, fighter, plus_strength(fighter, base));
}
SFA_FUNC(089115C4, special_start_15c4) { special_start(c, 9, 0x11); }
SFA_FUNC(08916F3C, special_start_6f3c) { special_start(c, 5, 0x1C); }
SFA_FUNC(08926C10, special_start_6c10) { special_start(c, 4, 0x2); }
SFA_FUNC(08926D48, special_start_6d48) { special_start(c, 4, 0x5); }
SFA_FUNC(0893E11C, special_start_e11c) { special_start(c, 4, 0xB); }
SFA_FUNC(0893E3B8, special_start_e3b8) { special_start(c, 6, 0xE); }
SFA_FUNC(0893E57C, special_start_e57c) { special_start(c, 6, 0x12); }

/* (fighter): animation 0x15 + strength, the meter by 7 and counted. */
SFA_FUNC(08984CF8, special_start_15_m7) {
    gaddr fighter = ARG(0);
    second_animation(c, fighter, (uint32_t)(S8(fighter + F_STRENGTH) + 0x15));
    meter(c, fighter, 7);
    counted(c, fighter);
}

/* (fighter): +262 set, step 1, the meter by 4, counted and animation 0x18. */
SFA_FUNC(088F9C14, special_start_18) {
    gaddr fighter = ARG(0);
    *B(fighter + F_262_MS) = 1; *B(fighter + F_STEP) = 1;
    meter(c, fighter, 4);
    counted(c, fighter);
    second_animation(c, fighter, 0x18);
}

/* (fighter): the next step, +262 set, the meter by 3 and animation 3. */
SFA_FUNC(08969288, special_start_3) {
    gaddr fighter = ARG(0);
    step_on_ms(fighter); *B(fighter + F_262_MS) = 1;
    meter(c, fighter, 3);
    second_animation(c, fighter, 3);
}

/* (fighter): in the air, +262 set, step 1, the meter by 6, counted, standing and animation 0x15 +
   strength. */
SFA_FUNC(08931098, special_start_air_15) {
    gaddr fighter = ARG(0);
    *B(fighter + F_AIR) = 1; *B(fighter + F_262_MS) = 1; *B(fighter + F_STEP) = 1;
    meter(c, fighter, 6);
    counted(c, fighter);
    *B(fighter + F_CROUCHING) = 0;
    second_animation(c, fighter, plus_strength(fighter, 0x15));
}

/* ---- more special starts with their meter, a throw's count, part characters' starts -------------- */

void f_089C4CFC(Cpu *c); void f_0892B188(Cpu *c); void f_0898C640(Cpu *c); void f_08821368(Cpu *c);

#define THROW_COUNT_BRAKES 0x08A85B58u   /* by strength */
#define SPEEDS_S_BF80  0x08A9BF80u   /* x, y, x slowing, fall by strength */
#define STARTS_820_87D8 0x08A987D8u  /* s16 by the opponent's character */
#define HOP_2B_X       0x08A4BB8Cu   /* by half the wait */

/* (fighter): +262 set, step 1, the meter by strength + 3, counted, animation 0x10 + strength. */
SFA_FUNC(08903518, special_start_10) {
    gaddr fighter = ARG(0);
    int32_t strength = S8(fighter + F_STRENGTH);
    *B(fighter + F_262_MS) = 1; *B(fighter + F_STEP) = 1;
    meter(c, fighter, (uint32_t)(strength + 3));
    counted(c, fighter);
    second_animation(c, fighter, plus_strength(fighter, 0x10));
}

/* (fighter): a throw counted (+196), crouching with +235, no y speed and the slowing by strength, the
   meter by 3. */
SFA_FUNC(0895E460, throw_count_meter) {
    gaddr fighter = ARG(0);
    *B(fighter + 196) = (uint8_t)(S8(fighter + 196) + 1);
    *B(fighter + F_CROUCHING) = 1; *B(fighter + F_SPECIAL_FLAG) = 1;
    uint32_t slowing = *W(THROW_COUNT_BRAKES + ((uint32_t)S8(fighter + F_STRENGTH) << 2));
    *W(fighter + F_SPEED_Y) = 0; *W(fighter + F_BRAKE_X) = slowing; *W(fighter + F_BRAKE_Y) = 0;
    ARG(1) = 3; f_0886CA2C(c);
}

/* (fighter): the next step, its mark's +3 cleared, +262 set, the meter by 5, counted, animation 5. */
SFA_FUNC(0890A140, special_start_5) {
    gaddr fighter = ARG(0);
    step_on_ms(fighter);
    *B(fighter + F_MARK_MS + 3) = 0; *B(fighter + F_262_MS) = 1;
    meter(c, fighter, 5);
    counted(c, fighter);
    second_animation(c, fighter, 5);
}

/* (fighter): standing, the next step, +262 cleared, the meter by 7, counted, animation 0x14 +
   strength. */
SFA_FUNC(0895D8D4, special_start_14_m7) {
    gaddr fighter = ARG(0);
    *B(fighter + F_CROUCHING) = 0; step_on_ms(fighter); *B(fighter + F_262_MS) = 0;
    meter(c, fighter, 7);
    counted(c, fighter);
    second_animation(c, fighter, plus_strength(fighter, 0x14));
}

/* (part character): the next step, no x slowing, its meter by 4, counted, animation `base` + strength,
   +262 set. */
static void part_special_start(Cpu *c, int32_t base) {
    gaddr part = ARG(0);
    *W(part + F_BRAKE_X) = 0; step_on_ms(part);
    ARG(0) = part; ARG(1) = 4; f_088D34F4(c);
    counted(c, part);
    second_animation(c, part, (uint32_t)(S8(part + F_STRENGTH) + base));
    *B(part + F_262_MS) = 1;
}
SFA_FUNC(089C1308, part_special_f) { part_special_start(c, 0xF); }
SFA_FUNC(089C1474, part_special_3) { part_special_start(c, 3); }

/* (part character): the next step, 0x089C4CFC (2); without +820 its meter by 4, counted and animation
   0x12 + strength, with it animation 0x15 and +644 = 2; +262 set, the wait -1. */
SFA_FUNC(089C1B18, part_special_two_way) {
    gaddr part = ARG(0);
    step_on_ms(part);
    ARG(0) = part; ARG(1) = 2; f_089C4CFC(c);
    if (*W(part + F_820_MS) == 0) {
        ARG(0) = part; ARG(1) = 4; f_088D34F4(c);
        counted(c, part);
        second_animation(c, part, (uint32_t)(S8(part + F_STRENGTH) + 0x12));
    } else { second_animation(c, part, 0x15); *B(part + 644) = 2; }
    *B(part + F_262_MS) = 1; *H(part + F_TIMER) = 0xFFFF;
}

/* (fighter): the next step, +502 / +262 set, the meter by 2, counted, animation 8 + strength. */
SFA_FUNC(088FDE34, special_start_8_502) {
    gaddr fighter = ARG(0);
    step_on_ms(fighter); *B(fighter + F_502) = 1; *B(fighter + F_262_MS) = 1;
    meter(c, fighter, 2);
    counted(c, fighter);
    second_animation(c, fighter, plus_strength(fighter, 8));
}

/* (fighter): +656 cleared, the next step, +262 set, the meter by 5, counted, animation 2 + strength. */
SFA_FUNC(08921A14, special_start_2_656) {
    gaddr fighter = ARG(0);
    *B(fighter + 656) = 0; step_on_ms(fighter); *B(fighter + F_262_MS) = 1;
    meter(c, fighter, 5);
    counted(c, fighter);
    second_animation(c, fighter, plus_strength(fighter, 2));
}

/* (fighter): step 1, 0x0892B188, +262 set, the meter by `gain`, counted, animation `base` + strength. */
static void special_after_b188(Cpu *c, uint32_t gain, int32_t base) {
    gaddr fighter = ARG(0);
    *B(fighter + F_STEP) = 1;
    ARG(0) = fighter; f_0892B188(c);
    *B(fighter + F_262_MS) = 1;
    meter(c, fighter, gain);
    counted(c, fighter);
    second_animation(c, fighter, plus_strength(fighter, base));
}
SFA_FUNC(0892B20C, special_b188_7) { special_after_b188(c, 5, 7); }
SFA_FUNC(0892B4CC, special_b188_a) { special_after_b188(c, 6, 0xA); }

/* (fighter): the next step, +262 set, a random wait of 0 - 15, 0x0898C640, the meter by 3 (1 with +836),
   counted, +828 cleared and animation 0x2A + strength. */
SFA_FUNC(0898C008, special_random_2a) {
    gaddr fighter = ARG(0);
    step_on_ms(fighter); *B(fighter + F_262_MS) = 1;
    f_08821368(c);
    *H(fighter + F_TIMER) = (uint16_t)(c->r[2] & 0xF);
    ARG(0) = fighter; f_0898C640(c);
    meter(c, fighter, *W(fighter + 836) == 0 ? 3 : 1);
    counted(c, fighter);
    *W(fighter + 828) = 0;
    second_animation(c, fighter, plus_strength(fighter, 0x2A));
}

/* (fighter): the next step, +262 set, the meter by strength + 7, counted, the speeds by strength and
   animation `strength`. */
SFA_FUNC(0899F988, special_speeds_s) {
    gaddr fighter = ARG(0);
    step_on_ms(fighter);
    *B(fighter + F_262_MS) = 1;
    meter(c, fighter, (uint32_t)(S8(fighter + F_STRENGTH) + 7));
    counted(c, fighter);
    int32_t strength = S8(fighter + F_STRENGTH);
    gaddr speeds = SPEEDS_S_BF80 + ((uint32_t)strength << 4);
    *W(fighter + F_SPEED_X) = *W(speeds); *W(fighter + F_SPEED_Y) = *W(speeds + 4);
    *W(fighter + F_BRAKE_X) = *W(speeds + 8); *W(fighter + F_BRAKE_Y) = *W(speeds + 12);
    second_animation(c, fighter, (uint32_t)strength & 0xFFFF);
}

/* (fighter): the next step, +262 set, the meter by strength + 7, counted, slowing 0.5, falling 0.375, x
   and y by strength from `jumps` and animation 4 + strength. */
static void special_jump_4(Cpu *c, gaddr jumps) {
    gaddr fighter = ARG(0);
    step_on_ms(fighter);
    *B(fighter + F_262_MS) = 1;
    meter(c, fighter, (uint32_t)(S8(fighter + F_STRENGTH) + 7));
    counted(c, fighter);
    int32_t strength = S8(fighter + F_STRENGTH);
    *W(fighter + F_BRAKE_X) = 0xFFFF8000u; *W(fighter + F_BRAKE_Y) = 0xFFFFA000u;
    gaddr jump = jumps + ((uint32_t)strength << 3);
    *W(fighter + F_SPEED_X) = *W(jump); *W(fighter + F_SPEED_Y) = *W(jump + 4);
    second_animation(c, fighter, (uint32_t)(strength + 4) & 0xFFFF);
}
SFA_FUNC(088EF520, special_jump4_a) { special_jump_4(c, 0x08A43AB0u); }
SFA_FUNC(0896368C, special_jump4_b) { special_jump_4(c, 0x08A8A8D0u); }

/* (fighter): step 0: step 1, +262 set, facing the opponent, the meter by 1, counted, animation 0x36;
   step 1: standing once the animation ends, else ticked. */
SFA_FUNC(0890C5A0, special_36) {
    gaddr fighter = ARG(0);
    uint32_t step = *B(fighter + F_STEP);
    if (step == 0) {
        *B(fighter + F_STEP) = 1; *B(fighter + F_262_MS) = 1;
        *B(fighter + F_FACING) = (uint8_t)S8(fighter + F_TOWARDS);
        meter(c, fighter, 1);
        counted(c, fighter);
        second_animation(c, fighter, 0x36);
    } else if (step == 1) {
        ARG(0) = fighter;
        if (S8(fighter + F_ANIM_ENDED) < 0) f_0886469C(c); else f_08861848(c);
    }
}

/* (fighter): step 3, 0x0892B188, then as the other rushes by guard. */
SFA_FUNC(0892A300, rush_by_guard_c) {
    gaddr fighter = ARG(0);
    *B(fighter + F_STEP) = 3;
    ARG(0) = fighter; f_0892B188(c);
    *B(fighter + F_SPECIAL_FLAG) = 1;
    ARG(0) = fighter; f_08863A50(c);
    uint32_t strength = (uint32_t)S8(fighter + F_STRENGTH) & 0xFFFF;
    meter(c, fighter, strength);
    uint32_t n = S8(fighter + F_GUARD_78) != 0 ? 0x18 : 0x12;
    if (S8(fighter + F_JUMP_FLAG) != 0) n += 3;
    animation(c, fighter, (n + strength) & 0xFFFF);
}

/* (fighter): as special_air_or_ground, with voice 0x212 before the animation. */
SFA_FUNC(089951CC, special_voice_air_or_ground) {
    gaddr fighter = ARG(0);
    step_on_ms(fighter);
    *B(fighter + F_CROUCHING) = 0; *B(fighter + 10) = 0; *B(fighter + F_HIT_STOPPED) = 0; *B(fighter + F_262_MS) = 1;
    meter(c, fighter, 6);
    counted(c, fighter);
    CALL3(f_0887C408, fighter, (uint32_t)(int32_t)S8(fighter + 337), 0x212);
    uint32_t base = 0xD;
    if (S8(fighter + F_AIR) != 0) { base = 0x31; *B(fighter + 10) = 1; }
    second_animation(c, fighter, (base + (uint32_t)S8(fighter + F_STRENGTH)) & 0xFFFF);
}

/* (fighter): the next step, +196 .. +199 / standing / +235 cleared, +262 set (+502 too with +80), +820
   by the opponent's character, the meter by 2, counted, animation 0x17. */
SFA_FUNC(08995600, special_start_17_b) {
    gaddr fighter = ARG(0), other = *W(fighter + F_OPPONENT);
    step_on_ms(fighter);
    *B(fighter + 199) = 0; *B(fighter + 198) = 0; *B(fighter + 197) = 0; *B(fighter + 196) = 0;
    *B(fighter + F_CROUCHING) = 0; *B(fighter + F_SPECIAL_FLAG) = 0;
    *B(fighter + F_262_MS) = 1;
    if (S8(fighter + 80) != 0) *B(fighter + F_502) = 1;
    *W(fighter + F_820_MS) = (uint32_t)S16(STARTS_820_87D8 + (uint32_t)(S8(other + F_CHARACTER) * 2));
    meter(c, fighter, 2);
    counted(c, fighter);
    second_animation(c, fighter, 0x17);
}

/* (fighter): the next step, +262 set, the meter by 6, counted, a hop (x by half the wait along its
   facing, y 3.0 falling -0.25) and animation 0x2B. */
SFA_FUNC(088FF3C0, special_hop_2b) {
    gaddr fighter = ARG(0);
    step_on_ms(fighter); *B(fighter + F_262_MS) = 1;
    meter(c, fighter, 6);
    counted(c, fighter);
    int32_t wait = S16(fighter + F_TIMER);
    *W(fighter + F_BRAKE_X) = 0; *W(fighter + F_BRAKE_Y) = 0xFFFFC000u; *W(fighter + F_SPEED_Y) = 0x30000;
    uint32_t speed = *W(HOP_2B_X + ((uint32_t)(wait >> 1) << 2));
    *W(fighter + F_SPEED_X) = *B(fighter + F_FACING) == 0 ? 0u - speed : speed;
    second_animation(c, fighter, 0x2B);
}

/* ---- more special starts with launches, a super by distance, starts on the gain by distance ------- */

void f_0886D468(Cpu *c); void f_0890AB14(Cpu *c);

#define AIR_19_X       0x08A454D4u   /* by strength */
#define AIR_A_X        0x08A49710u
#define JUMP_7_SPEEDS  0x08A496D8u   /* (x, y) by strength */
#define SPEEDS_3940    0x08A53940u   /* x, x slowing, y, fall by strength */
#define SPEEDS_3988    0x08A53988u
#define TURN_21_SPEEDS 0x08A5AEA8u   /* (x, slowing) by strength */
#define B188_D_X       0x08A6BB24u   /* by strength */
#define TAB_12_SPEEDS  0x08A53AC0u   /* (x, slowing) by 2 x strength */
#define DASH_20_WAITS  0x08A900BCu   /* u16 by strength */

/* (fighter): the next step, +262 set, the meter by 6, counted, +123 / +551 / the y fraction cleared, a
   hop back (x -5.0 slowing 0.1875, y 3.0 falling -0.4375) and animation 0x15 + 2 x strength. */
SFA_FUNC(0896DED0, special_hop_back_15) {
    gaddr fighter = ARG(0);
    step_on_ms(fighter); *B(fighter + F_262_MS) = 1;
    meter(c, fighter, 6);
    counted(c, fighter);
    *B(fighter + F_HIT_STOPPED) = 0; *B(fighter + 551) = 0; *H(fighter + 20) = 0;
    *W(fighter + F_SPEED_X) = 0xFFFB0000u; *W(fighter + F_BRAKE_X) = 0x3000;
    *W(fighter + F_SPEED_Y) = 0x30000; *W(fighter + F_BRAKE_Y) = 0xFFFF9000u;
    second_animation(c, fighter, (uint32_t)(S8(fighter + F_STRENGTH) * 2 + 0x15) & 0xFFFF);
}

/* (fighter): facing start (without the meter first), the meter by strength, then move 6 + 2 x strength
   (at strength 2 holding back step 4 and move 0x1E). */
SFA_FUNC(08983758, special_face_2k_6) {
    gaddr fighter = ARG(0);
    facing_only(c, fighter);
    meter(c, fighter, (uint32_t)(int32_t)S8(fighter + F_STRENGTH));
    int32_t strength = S8(fighter + F_STRENGTH);
    uint32_t n = (uint32_t)((strength << 1) + 6);
    if (strength == 2 && (*H(fighter + F_STICK) & 2)) { *B(fighter + F_STEP) = 4; n = 0x1E; }
    animation(c, fighter, n);
}

/* (fighter): a super: the next step, +552 = 2, 144 of the meter spent, the computer's strength by the
   distance (under 88 light, under 168 middle, else heavy), animation 0x31. */
SFA_FUNC(089C8CEC, super_by_distance_31) {
    gaddr fighter = ARG(0);
    step_on_ms(fighter); *B(fighter + 552) = 2;
    meter(c, fighter, 0xFFFFFF70u);
    if (S8(fighter + F_IS_CPU) != 0) {
        int32_t distance = S16(fighter + F_REACH);
        *B(fighter + F_STRENGTH) = distance < 88 ? 0 : distance < 168 ? 1 : 2;
    }
    second_animation(c, fighter, 0x31);
}

/* (fighter): in the air, +262 set, step 1, the meter by 6, counted, x by strength along its facing, the
   y fraction cleared, y 4.0 falling -0.375 and animation `base` + strength. */
static void air_special(Cpu *c, gaddr speeds, int32_t base) {
    gaddr fighter = ARG(0);
    *B(fighter + F_262_MS) = 1; *B(fighter + F_AIR) = 1; *B(fighter + F_STEP) = 1;
    meter(c, fighter, 6);
    counted(c, fighter);
    int32_t strength = S8(fighter + F_STRENGTH);
    *H(fighter + 20) = 0;
    uint32_t speed = *W(speeds + ((uint32_t)strength << 2));
    *W(fighter + F_SPEED_X) = *B(fighter + F_FACING) == 0 ? 0u - speed : speed;
    *W(fighter + F_SPEED_Y) = 0x40000; *W(fighter + F_BRAKE_Y) = 0xFFFFA000u;
    second_animation(c, fighter, (uint32_t)(strength + base) & 0xFFFF);
}
SFA_FUNC(088F3A10, air_special_19) { air_special(c, AIR_19_X, 0x19); }
SFA_FUNC(088F85E8, air_special_a) { air_special(c, AIR_A_X, 0xA); }

/* (fighter): step 1, +196 cleared, +262 set, the meter by 9, counted, x / y by strength (slowing 0.5,
   falling 0.375) and animation 7 + strength. */
SFA_FUNC(088F8094, special_jump_7) {
    gaddr fighter = ARG(0);
    *B(fighter + F_STEP) = 1; *B(fighter + 196) = 0; *B(fighter + F_262_MS) = 1;
    meter(c, fighter, 9);
    counted(c, fighter);
    int32_t strength = S8(fighter + F_STRENGTH);
    gaddr jump = JUMP_7_SPEEDS + ((uint32_t)strength << 3);
    *W(fighter + F_SPEED_X) = *W(jump); *W(fighter + F_SPEED_Y) = *W(jump + 4);
    *W(fighter + F_BRAKE_X) = 0xFFFF8000u; *W(fighter + F_BRAKE_Y) = 0xFFFFA000u;
    second_animation(c, fighter, (uint32_t)(strength + 7) & 0xFFFF);
}

/* (fighter): the next step, the speeds by strength (x, x slowing, y, fall), +262 set, the meter by
   `gain`, counted and animation `base` + strength. */
static void speeds_special(Cpu *c, gaddr table, uint32_t gain, int32_t base) {
    gaddr fighter = ARG(0);
    gaddr speeds = table + ((uint32_t)S8(fighter + F_STRENGTH) << 4);
    step_on_ms(fighter);
    *B(fighter + F_262_MS) = 1;
    *W(fighter + F_SPEED_X) = *W(speeds); *W(fighter + F_BRAKE_X) = *W(speeds + 4);
    *W(fighter + F_SPEED_Y) = *W(speeds + 8); *W(fighter + F_BRAKE_Y) = *W(speeds + 12);
    meter(c, fighter, gain);
    counted(c, fighter);
    second_animation(c, fighter, (uint32_t)(S8(fighter + F_STRENGTH) + base));
}
SFA_FUNC(08906944, speeds_special_2) { speeds_special(c, SPEEDS_3940, 9, 2); }
SFA_FUNC(08906B60, speeds_special_c) { speeds_special(c, SPEEDS_3988, 7, 0xC); }

/* (fighter): the next step, +262 set, the meter by 5, counted, x 8.0 and nothing else, a wait of 48,
   +0x34C = -0.5 and animation 0xC (0x32 with no choice made). */
SFA_FUNC(08910C54, special_dash_c) {
    gaddr fighter = ARG(0);
    step_on_ms(fighter); *B(fighter + F_262_MS) = 1;
    meter(c, fighter, 5);
    counted(c, fighter);
    *W(fighter + F_SPEED_X) = 0x80000; *W(fighter + F_BRAKE_X) = 0; *W(fighter + F_SPEED_Y) = 0; *W(fighter + F_BRAKE_Y) = 0;
    *H(fighter + F_TIMER) = 0x30;
    *W(fighter + 0x34C) = 0xFFFF8000u;
    second_animation(c, fighter, (S8(fighter + F_CHOICE) & 0x80) ? 0x32 : 0xC);
}

/* (fighter): the next step, +262 set, the meter by 2, counted, x by strength, guarding its facing,
   turned round, animation 0x21 + strength. */
SFA_FUNC(08911F7C, special_turn_21) {
    gaddr fighter = ARG(0);
    step_on_ms(fighter); *B(fighter + F_262_MS) = 1;
    meter(c, fighter, 2);
    counted(c, fighter);
    int32_t strength = S8(fighter + F_STRENGTH);
    gaddr speeds = TURN_21_SPEEDS + ((uint32_t)strength << 3);
    uint32_t facing = *B(fighter + F_FACING);
    *W(fighter + F_SPEED_X) = *W(speeds); *W(fighter + F_BRAKE_X) = *W(speeds + 4);
    *B(fighter + F_GUARD_78) = (uint8_t)facing; *B(fighter + F_FACING) = (uint8_t)(facing ^ 1);
    second_animation(c, fighter, (uint32_t)(strength + 0x21) & 0xFFFF);
}

/* The gain by distance, counted (0x088370D8) and 0x0887D144: the last first or last. */
static void gain_started(Cpu *c, gaddr fighter, int d144_first) {
    if (d144_first) { ARG(0) = fighter; f_0887D144(c); }
    ARG(0) = fighter; f_0886D468(c);
    ARG(0) = fighter; f_088370D8(c);
    if (!d144_first) { ARG(0) = fighter; f_0887D144(c); }
}

/* (fighter): the next step crouching, +543 = 2, the gain, animation 0x36 + 2 x strength. */
SFA_FUNC(08991394, start_696_2s_36b) {
    gaddr fighter = ARG(0);
    step_on_ms(fighter); *B(fighter + F_CROUCHING) = 1; *B(fighter + 543) = 2;
    gain_started(c, fighter, 1);
    second_animation(c, fighter, (uint32_t)(S8(fighter + F_STRENGTH) * 2 + 0x36) & 0xFFFF);
}

/* (fighter): step 1, the gain, 24 along its facing and animation 0x1C + 2 x strength. */
SFA_FUNC(08903BFC, start_nudge_2s_1c) {
    gaddr fighter = ARG(0);
    *B(fighter + F_STEP) = 1;
    gain_started(c, fighter, 0);
    *H(fighter + 18) = (uint16_t)(S16(fighter + 18) + (*B(fighter + F_FACING) != 0 ? 0x18 : -0x18));
    second_animation(c, fighter, (uint32_t)((S8(fighter + F_STRENGTH) << 1) + 0x1C) & 0xFFFF);
}

/* (fighter): the next step, its mark's +3 = 0x32, the gain, slowing 0.375, 0x0890AB14 and animation
   0x29 + strength. */
SFA_FUNC(0890A7D8, start_ab14_29) {
    gaddr fighter = ARG(0);
    step_on_ms(fighter); *B(fighter + F_MARK_MS + 3) = 0x32;
    gain_started(c, fighter, 0);
    *W(fighter + F_BRAKE_X) = 0xFFFFA000u;
    ARG(0) = fighter; f_0890AB14(c);
    second_animation(c, fighter, plus_strength(fighter, 0x29));
}

/* (fighter): the next step, +237 toward +81, its mark's +3 = 0x32, the gain and animation 9. */
SFA_FUNC(0890ACA0, start_237_9) {
    gaddr fighter = ARG(0);
    step_on_ms(fighter);
    *B(fighter + 237) = S8(fighter + 81) != 0 ? 1 : 0xFF;
    *B(fighter + F_MARK_MS + 3) = 0x32;
    gain_started(c, fighter, 1);
    second_animation(c, fighter, 9);
}

/* (fighter): step 1, 0x0892B188, the gain, x by strength slowing 0.5 and animation 0xD + strength. */
SFA_FUNC(0892B9D0, start_b188_tab_d) {
    gaddr fighter = ARG(0);
    *B(fighter + F_STEP) = 1;
    ARG(0) = fighter; f_0892B188(c);
    gain_started(c, fighter, 1);
    int32_t strength = S8(fighter + F_STRENGTH);
    *W(fighter + F_SPEED_X) = *W(B188_D_X + ((uint32_t)strength << 2));
    *W(fighter + F_BRAKE_X) = 0xFFFF8000u;
    second_animation(c, fighter, (uint32_t)(strength + 0xD) & 0xFFFF);
}

/* (fighter): the next step, the gain, a jump (x 5.0, y 8.5 falling -0.5625), its mark's +4 = -0.125
   and animation 0xF + strength. */
SFA_FUNC(0890723C, start_jump_f) {
    gaddr fighter = ARG(0);
    step_on_ms(fighter);
    gain_started(c, fighter, 0);
    *W(fighter + F_SPEED_X) = 0x50000; *W(fighter + F_BRAKE_X) = 0;
    *W(fighter + F_SPEED_Y) = 0x88000; *W(fighter + F_BRAKE_Y) = 0xFFFF7000u;
    *W(fighter + F_MARK_MS + 4) = 0xFFFFE000u;
    second_animation(c, fighter, (uint32_t)(S8(fighter + F_STRENGTH) + 0xF));
}

/* (fighter): the next step, +502 set, the gain, x and slowing by strength and animation 0x12 + 2 x
   strength. */
SFA_FUNC(08907558, start_502_tab_12) {
    gaddr fighter = ARG(0);
    step_on_ms(fighter); *B(fighter + F_502) = 1;
    gain_started(c, fighter, 0);
    uint32_t twice = (uint32_t)(S8(fighter + F_STRENGTH) << 1);
    gaddr speeds = TAB_12_SPEEDS + (twice << 2);
    *W(fighter + F_SPEED_X) = *W(speeds); *W(fighter + F_BRAKE_X) = *W(speeds + 4);
    second_animation(c, fighter, twice + 0x12);
}

/* (fighter): the next step, a hop (8.0 along its facing, y 2.0 falling -0.1875), the gain and
   animation 0x20 + strength. */
SFA_FUNC(08927400, start_hop_20) {
    gaddr fighter = ARG(0);
    uint32_t facing = *B(fighter + F_FACING);
    step_on_ms(fighter);
    *W(fighter + F_SPEED_X) = facing != 0 ? 0x80000u : 0xFFF80000u;
    *W(fighter + F_SPEED_Y) = 0x20000; *W(fighter + F_BRAKE_Y) = 0xFFFFD000u; *W(fighter + F_BRAKE_X) = 0;
    gain_started(c, fighter, 0);
    second_animation(c, fighter, plus_strength(fighter, 0x20));
}

/* (fighter): the next step, the gain, 6.0 slowing 0.5, +282 set, a wait by strength and animation
   0x20. */
SFA_FUNC(0897427C, start_dash_82_20) {
    gaddr fighter = ARG(0);
    step_on_ms(fighter);
    gain_started(c, fighter, 1);
    *W(fighter + F_SPEED_X) = 0x60000;
    int32_t strength = S8(fighter + F_STRENGTH);
    *W(fighter + F_BRAKE_X) = 0xFFFF8000u;
    *B(fighter + 282) = 1;
    *H(fighter + F_TIMER) = *H(DASH_20_WAITS + (uint32_t)(strength * 2));
    second_animation(c, fighter, 0x20);
}

/* (fighter): the next step, +820 set, +824 cleared, the gain by distance and 0x088370D8; in the air
   +828 set and animation 0x26, else +828 cleared and animation 3. */
SFA_FUNC(089BBCDC, start_air_or_3) {
    gaddr fighter = ARG(0);
    step_on_ms(fighter); *W(fighter + F_820_MS) = 1; *W(fighter + 824) = 0;
    ARG(0) = fighter; f_0886D468(c);
    ARG(0) = fighter; f_088370D8(c);
    int in_air = S8(fighter + F_AIR) != 0;
    *W(fighter + 828) = in_air ? 1 : 0;
    second_animation(c, fighter, in_air ? 0x26 : 3);
}

/* ---- a move's first step from its state reset ---------------------------------------------------- */

/* (fighter): state 1 / 0 / `part` / 0 with its move fields cleared (+543, +234, +123, +537, standing,
   +671) and +235 set; then `counted`. */
static void move_begun(Cpu *c, uint8_t part, GuestFunc then) {
    gaddr fighter = ARG(0);
    *B(fighter + 4) = 1; *B(fighter + 5) = 0; *B(fighter + 6) = part; *B(fighter + F_STEP) = 0;
    *B(fighter + 543) = 0; *B(fighter + 234) = 0; *B(fighter + F_HIT_STOPPED) = 0; *B(fighter + 537) = 0;
    *B(fighter + F_CROUCHING) = 0; *B(fighter + F_SPECIAL_FLAG) = 1; *B(fighter + 671) = 0;
    ARG(1) = 1;
    then(c);
}
SFA_FUNC(088D3278, move_start_8) { move_begun(c, 8, f_088370D8); }
SFA_FUNC(088D3488, move_start_7) { move_begun(c, 7, f_08837098); }

/* (fighter): +0x380 / +0x384 cleared, and +0x358 / +0x35C unless it is character 4. */
SFA_FUNC(08902314, clear_380_358) {
    gaddr fighter = ARG(0);
    *W(fighter + 0x380) = 0; *W(fighter + 0x384) = 0;
    if (S8(fighter + F_CHARACTER) != 4) { *W(fighter + 0x358) = 0; *W(fighter + 0x35C) = 0; }
}

/* ---- special starts with their launch speeds ---- */

void f_08994C34(Cpu *c); void f_0894A35C(Cpu *c); void f_0887C408(Cpu *c); void f_0890FB68(Cpu *c);
void f_088D34F4(Cpu *c); void f_089A5AEC(Cpu *c);

#define F_HOLD_491     491           /* bit 3: an air lock */
#define F_X            18            /* s16 */
#define F_Y            22            /* s16 */
#define F_FLOOR        132           /* s16 */
#define F_PART_STANCE  236
#define F_VOICE        337           /* s8 */
#define F_713          713
#define F_251          251
#define F_551          551
#define F_199          199
#define HOP_MASH_Y     0x08A790CCu   /* by strength */
#define GLIDE_6_X      0x08A8DE80u   /* by strength */
#define GLIDE_6_TIMER  0x08A8DE8Cu   /* s8 by strength */
#define GLIDE_1B       0x08A8DF3Cu   /* x, x slowing, y, fall by strength; three more with no choice */
#define JUMP_TAB_D     0x08A90058u   /* (x, y) by strength */
#define JUMP_TAB_30    0x08A901ACu
#define DASH_12_RIGHT  0x08A92604u   /* x by strength facing right */
#define DASH_12_LEFT   0x08A92610u
#define BUMP_DISTANCES 0x08A9E6F0u   /* s16 by strength */
#define SPEEDS_5A      0x08A96768u   /* x, x slowing, y, fall by strength */
#define SPEEDS_C_502   0x08A9D630u
#define SPEEDS_9_AIR   0x08A9D570u
#define SPEEDS_13_2K   0x08A515A0u

/* The strength plus `n`, not cut to 16 bits (the meter and some animations take it so). */
static uint32_t strength_plus(gaddr fighter, int32_t n) { return (uint32_t)(S8(fighter + F_STRENGTH) + n); }

/* `n` steps toward its facing. */
static void nudge_forward(gaddr fighter, int32_t n) {
    *H(fighter + F_X) = (uint16_t)(S16(fighter + F_X) + (*B(fighter + F_FACING) != 0 ? n : -n));
}

/* (fighter): locked in the air (+491 bit 3) with a guard and high enough above the floor (64, 88 when
   falling), state 1 / 0 / 7 / 0 with stance 9 and 0x08994C34; otherwise the rush by guard. */
SFA_FUNC(08993E28, rush_or_air) {
    gaddr fighter = ARG(0);
    int air = 0;
    if (S8(fighter + F_IS_CPU) != 0 && (S8(fighter + F_HOLD_491) & 8) && S8(fighter + F_AIR) != 0
        && S8(fighter + F_GUARD_78) > 0) {
        int32_t above = (int32_t)*W(fighter + F_SPEED_Y) >= 0 ? 0x40 : 0x58;
        air = S16(fighter + F_FLOOR) + above < S16(fighter + F_Y);
    }
    if (!air) { rush_by_guard(c); return; }
    *B(fighter + 4) = 1; *B(fighter + 5) = 0; *B(fighter + 6) = 7; *B(fighter + F_STEP) = 0;
    *B(fighter + F_PART_STANCE) = 9; *B(fighter + F_SPECIAL_FLAG) = 1;
    ARG(0) = fighter; f_08994C34(c);
}

/* (fighter): the next step, +262 set, the meter by strength + 7, counted, a hop (x 4.0 slowing 0.5, y by
   strength, fall 0.25), 16 toward its facing and 0x0894A35C. */
SFA_FUNC(08949F1C, special_hop_mash) {
    gaddr fighter = ARG(0);
    step_on_ms(fighter); *B(fighter + F_262_MS) = 1;
    meter(c, fighter, strength_plus(fighter, 7));
    counted(c, fighter);
    *B(fighter + F_HIT_STOPPED) = 0; *B(fighter + F_199) = 0;
    *W(fighter + F_SPEED_X) = 0x40000; *W(fighter + F_BRAKE_X) = 0xFFFF8000u; *W(fighter + F_BRAKE_Y) = 0xFFFFC000u;
    *W(fighter + F_SPEED_Y) = *W(HOP_MASH_Y + ((uint32_t)S8(fighter + F_STRENGTH) << 2));
    nudge_forward(fighter, 0x10);
    ARG(0) = fighter; f_0894A35C(c);
}

/* (fighter): the next step in the air, +262 set, the meter by 6, counted, a glide at x by strength with
   nothing else, the timer by strength and animation 6 + 2 x strength. */
SFA_FUNC(0896D5FC, special_glide_6) {
    gaddr fighter = ARG(0);
    step_on_ms(fighter); *B(fighter + F_262_MS) = 1; *B(fighter + F_AIR) = 1;
    meter(c, fighter, 6);
    counted(c, fighter);
    *B(fighter + F_551) = 0; *B(fighter + F_HIT_STOPPED) = 0;
    int32_t strength = S8(fighter + F_STRENGTH);
    *H(fighter + 20) = 0;
    *W(fighter + F_BRAKE_Y) = 0; *W(fighter + F_BRAKE_X) = 0; *W(fighter + F_SPEED_Y) = 0;
    *W(fighter + F_SPEED_X) = *W(GLIDE_6_X + ((uint32_t)strength << 2));
    *B(fighter + F_TIMER) = (uint8_t)S8(GLIDE_6_TIMER + (uint32_t)strength);
    second_animation(c, fighter, (uint32_t)((S8(fighter + F_STRENGTH) << 1) + 6) & 0xFFFF);
}

/* (fighter): the next step in the air, +262 set, the meter by 6, counted, the four speeds by strength
   (three rows on with no choice made) and animation 0x1B + 2 x strength. */
SFA_FUNC(0896E308, special_glide_1b) {
    gaddr fighter = ARG(0);
    step_on_ms(fighter); *B(fighter + F_262_MS) = 1; *B(fighter + F_AIR) = 1;
    meter(c, fighter, 6);
    counted(c, fighter);
    *B(fighter + F_551) = 0;
    int32_t strength = S8(fighter + F_STRENGTH);
    *B(fighter + F_HIT_STOPPED) = 0; *H(fighter + 20) = 0;
    uint32_t row = (uint32_t)strength + (S8(fighter + F_CHOICE) < 0 ? 3 : 0);
    gaddr speeds = GLIDE_1B + (row << 4);
    *W(fighter + F_SPEED_X) = *W(speeds); *W(fighter + F_BRAKE_X) = *W(speeds + 4);
    *W(fighter + F_SPEED_Y) = *W(speeds + 8); *W(fighter + F_BRAKE_Y) = *W(speeds + 12);
    second_animation(c, fighter, (uint32_t)(strength * 2 + 0x1B) & 0xFFFF);
}

/* (fighter, base, distance): step 1 facing the opponent, +235 set, an attack begins, the meter by
   strength; gives `base`, one more for a person with a choice made holding nothing back, or for anyone
   else further than `distance`. */
SFA_FUNC(089A5AEC, strength_bump) {
    gaddr fighter = ARG(0);
    uint32_t n = ARG(1) & 0xFFFF;
    int32_t distance = (int16_t)ARG(2);
    *B(fighter + F_SPECIAL_FLAG) = 1;
    *B(fighter + F_STEP) = 1; *B(fighter + F_FACING) = (uint8_t)S8(fighter + F_TOWARDS);
    ARG(0) = fighter; f_08863114(c);
    meter(c, fighter, (uint32_t)S8(fighter + F_STRENGTH));
    if (S8(fighter + F_IS_CPU) == 0 && S8(fighter + F_CHOICE) > 0) { if (!(*H(fighter + F_STICK) & 1)) n++; }
    else if (distance < S16(fighter + F_REACH)) n++;
    RETURN(n & 0xFFFF);
}

/* (fighter): the next step, +262 / +235 set (+713 with +251), the meter by strength + 5, counted, x
   toward its facing / y by strength from `jumps`, falling 0.5, and animation `base` + strength. */
static void special_jump_from(Cpu *c, gaddr jumps, int32_t base) {
    gaddr fighter = ARG(0);
    step_on_ms(fighter); *B(fighter + F_262_MS) = 1;
    *B(fighter + F_SPECIAL_FLAG) = 1;
    if (S8(fighter + F_251) != 0) *B(fighter + F_713) = 1;
    meter(c, fighter, strength_plus(fighter, 5));
    counted(c, fighter);
    int32_t strength = S8(fighter + F_STRENGTH);
    *W(fighter + F_BRAKE_Y) = 0xFFFF8000u; *W(fighter + F_BRAKE_X) = 0;
    gaddr jump = jumps + ((uint32_t)strength << 3);
    *W(fighter + F_SPEED_X) = *B(fighter + F_FACING) != 0 ? *W(jump) : 0u - *W(jump);
    *W(fighter + F_SPEED_Y) = *W(jump + 4);
    second_animation(c, fighter, (uint32_t)(strength + base) & 0xFFFF);
}
SFA_FUNC(08973DC0, special_jump_tab_d) { special_jump_from(c, JUMP_TAB_D, 0xD); }
SFA_FUNC(08976648, special_jump_tab_30) { special_jump_from(c, JUMP_TAB_30, 0x30); }

/* (fighter): the next step, +262 set, +696 cleared (+310 set at strength 0), the meter by strength + 4,
   counted, x by strength and facing, animation 0x12 + strength and voice 0x30. */
SFA_FUNC(0897CDEC, special_dash_voice_12) {
    gaddr fighter = ARG(0);
    step_on_ms(fighter); *B(fighter + F_262_MS) = 1;
    *B(fighter + F_CROUCHING) = 0;
    if (S8(fighter + F_STRENGTH) == 0) *B(fighter + F_310) = 1;
    meter(c, fighter, strength_plus(fighter, 4));
    counted(c, fighter);
    int32_t strength = S8(fighter + F_STRENGTH);
    gaddr dash = *B(fighter + F_FACING) != 0 ? DASH_12_RIGHT : DASH_12_LEFT;
    *W(fighter + F_SPEED_X) = *W(dash + ((uint32_t)strength << 2));
    second_animation(c, fighter, (uint32_t)(strength + 0x12) & 0xFFFF);
    ARG(0) = fighter; ARG(1) = (uint32_t)S8(fighter + F_VOICE); ARG(2) = 0x30; f_0887C408(c);
}

/* (fighter): animation 2 x strength, one further past the strength's distance (0x089A5AEC). */
SFA_FUNC(089A5A3C, special_by_distance) {
    gaddr fighter = ARG(0);
    int32_t strength = S8(fighter + F_STRENGTH);
    ARG(0) = fighter; ARG(1) = (uint32_t)(strength << 1) & 0xFFFF;
    ARG(2) = (uint32_t)S16(BUMP_DISTANCES + (uint32_t)(strength * 2));
    f_089A5AEC(c);
    animation(c, fighter, c->r[2] & 0xFFFF);
}

/* (fighter): step 3, +235 set, +192 = 2, 0x08863A50, the meter by strength; at medium strength with no
   +193 and +290 bit 2, x halved and animation 0x21, else 0x0890FB68. */
SFA_FUNC(0890FAB0, rush_or_fb68) {
    gaddr fighter = ARG(0);
    *B(fighter + F_STEP) = 3; *B(fighter + F_SPECIAL_FLAG) = 1; *B(fighter + F_STANCE) = 2;
    ARG(0) = fighter; f_08863A50(c);
    meter(c, fighter, (uint32_t)S8(fighter + F_STRENGTH));
    if (S8(fighter + F_JUMP_FLAG) != 0 || S8(fighter + F_STRENGTH) != 1 || !(*H(fighter + F_STICK) & 4)) {
        ARG(0) = fighter; f_0890FB68(c);
        return;
    }
    *W(fighter + F_SPEED_X) = (uint32_t)((int32_t)*W(fighter + F_SPEED_X) >> 1);
    animation(c, fighter, 0x21);
}

/* (fighter): the next step, +262 set and the `flags`, the meter by 6, counted, the four speeds by
   strength from `table` (x and slowing toward its facing) and animation `base` + strength. */
enum { CLEARS_696 = 1, SETS_502 = 2, SETS_AIR = 4 };
static void special_speeds_facing(Cpu *c, int flags, gaddr table, int32_t base) {
    gaddr fighter = ARG(0);
    step_on_ms(fighter); *B(fighter + F_262_MS) = 1;
    if (flags & CLEARS_696) *B(fighter + F_CROUCHING) = 0;
    if (flags & SETS_502) *B(fighter + F_502) = 1;
    if (flags & SETS_AIR) *B(fighter + F_AIR) = 1;
    meter(c, fighter, 6);
    counted(c, fighter);
    int32_t strength = S8(fighter + F_STRENGTH);
    gaddr speeds = table + ((uint32_t)strength << 4);
    int facing = *B(fighter + F_FACING) != 0;
    *W(fighter + F_SPEED_X) = facing ? *W(speeds) : 0u - *W(speeds);
    *W(fighter + F_BRAKE_X) = facing ? *W(speeds + 4) : 0u - *W(speeds + 4);
    *W(fighter + F_SPEED_Y) = *W(speeds + 8); *W(fighter + F_BRAKE_Y) = *W(speeds + 12);
    second_animation(c, fighter, (uint32_t)(strength + base) & 0xFFFF);
}
SFA_FUNC(089908B0, special_speeds_5a) { special_speeds_facing(c, CLEARS_696, SPEEDS_5A, 0x5A); }
SFA_FUNC(089A41D8, special_speeds_c_502) { special_speeds_facing(c, SETS_502, SPEEDS_C_502, 0xC); }
SFA_FUNC(089A3C0C, special_speeds_9_air) { special_speeds_facing(c, SETS_502 | SETS_AIR, SPEEDS_9_AIR, 9); }

/* (partner): the next step, a dash by strength (4.0 / 6.0 / 8.0 slowing 0.25 / 0.375 / 0.5), the timer
   cleared, its meter by 4 (0x088D34F4), counted, animation 5 + strength and +262 set. */
SFA_FUNC(089B9E3C, part_dash_5) {
    gaddr part = ARG(0);
    step_on_ms(part);
    switch (S8(part + F_STRENGTH)) {
    case 0: *W(part + F_SPEED_X) = 0x40000; *W(part + F_BRAKE_X) = 0xFFFFC000u; break;
    case 1: *W(part + F_SPEED_X) = 0x60000; *W(part + F_BRAKE_X) = 0xFFFFA000u; break;
    case 2: *W(part + F_SPEED_X) = 0x80000; *W(part + F_BRAKE_X) = 0xFFFF8000u; break;
    }
    *H(part + F_TIMER) = 0;
    ARG(0) = part; ARG(1) = 4; f_088D34F4(c);
    counted(c, part);
    second_animation(c, part, strength_plus(part, 5));
    *B(part + F_262_MS) = 1;
}

/* (fighter): step 3, +235 set, 0x08863A50, the meter by strength; animation 0x1E with a guard at light
   strength with +193 and +290 bit 2, else 0x12 (0x18 with a guard), 3 on with +193, plus strength. */
SFA_FUNC(089A2EA8, rush_by_guard_e) {
    gaddr fighter = ARG(0);
    *B(fighter + F_STEP) = 3; *B(fighter + F_SPECIAL_FLAG) = 1;
    ARG(0) = fighter; f_08863A50(c);
    meter(c, fighter, (uint32_t)S8(fighter + F_STRENGTH));
    int32_t guard = S8(fighter + F_GUARD_78), strength = S8(fighter + F_STRENGTH);
    int jump = S8(fighter + F_JUMP_FLAG) != 0;
    if (guard != 0 && strength == 0 && jump && (*H(fighter + F_STICK) & 4)) { animation(c, fighter, 0x1E); return; }
    uint32_t n = guard != 0 ? 0x18 : 0x12;
    if (jump) n += 3;
    animation(c, fighter, (n + (uint32_t)strength) & 0xFFFF);
}

/* (fighter): +262 set, step 1, the meter by strength + 7, counted, 24 toward its facing, +123 cleared,
   the four speeds by strength, the timer strength + 1 and animation 0x13 + 2 x strength. */
SFA_FUNC(0890375C, special_speeds_13_2k) {
    gaddr fighter = ARG(0);
    *B(fighter + F_262_MS) = 1; *B(fighter + F_STEP) = 1;
    meter(c, fighter, strength_plus(fighter, 7));
    counted(c, fighter);
    nudge_forward(fighter, 0x18);
    int32_t strength = S8(fighter + F_STRENGTH);
    gaddr speeds = SPEEDS_13_2K + ((uint32_t)strength << 4);
    *B(fighter + F_HIT_STOPPED) = 0;
    *W(fighter + F_SPEED_X) = *W(speeds); *W(fighter + F_BRAKE_X) = *W(speeds + 4);
    *W(fighter + F_SPEED_Y) = *W(speeds + 8); *W(fighter + F_BRAKE_Y) = *W(speeds + 12);
    *H(fighter + F_TIMER) = (uint16_t)(strength + 1);
    second_animation(c, fighter, (uint32_t)((strength << 1) + 0x13) & 0xFFFF);
}
